// PC port: a top-down picture of the level the player is in (include/port/port_modapi.h, "a top-down picture of the
// level"; docs/modding.md, "A minimap"). No original code.
//
// The level's file is read once on the game's thread when a picture is asked for (the disc is not thread safe); a
// worker thread then finds the meshes of the level's own zone with the mod tool's reader (MtZoneScan: every batch where
// the zone's scene items place it, and the rest as they are, in world units, z up), decodes their textures (MtBatchTexture) and draws the
// triangles from straight above: an orthographic camera over the asked-for area, a z-buffer that keeps the highest
// surface, the texture times the vertex colour with a fixed sun, at twice the size and then scaled down. The picture is
// kept, with a copy as an RGBA8 GX texture at an address of its own (PortTerrainHostPtr) that the renderer reads like
// any texture, until another level or area is asked for. Nothing of the game's memory is read or written by the worker.
#ifdef _WIN32
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <chrono>
#include <vector>

#include "port/port.h"
#include "port/port_modapi.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"
#include "port/sir_loader.h"

namespace {

const u32 kAlias = 0x1C000000u;          // the texture's address (texture registers hold 24 bits of address >> 5)
const u32 kMaxSide = 1024;

struct Picture {
    std::string level;
    u32 w = 0, h = 0;
    f32 lo[2] = {0, 0}, hi[2] = {0, 0};
    std::vector<u32> rgba;
    std::vector<f32> height;             // the top surface's z per pixel (-1e30: nothing)
    std::vector<u32> tile;               // the clouds' repeating tile (rgba), tileSide x tileSide pixels over tileSpan units
    u32 tileSide = 0;
    f32 tileSpan = 0;
};

// The game's thread: the picture shown, and what was asked for last.
struct Shown {
    Picture pic;
    std::vector<u8> gx;                  // the GX texture, 32-byte aligned inside
    u8* gxAt = NULL;
    u32 serial = 0;
} sShown;
PortTerrainAsk sAsked;
bool sHaveAsk;

// Between the threads. On the heap and never freed: a worker may still run while the process exits.
std::mutex& LockOf(void) { static std::mutex* m = new std::mutex; return *m; }   // made on first use (see Cloud)
#define sLock LockOf()
bool sBusy, sDone;                        // a worker runs / its picture waits to be taken
Picture& ResultOf(void) { static Picture* p = new Picture; return *p; }
#define sResult ResultOf()
std::atomic<u32> sCancel;                 // the ask the worker should still draw (a newer one stops it early)

f32 Clamp01(f32 v) { return v < 0 ? 0 : v > 1 ? 1 : v; }

// ------------------------------------------------------------------ drawing
struct Tex { std::vector<u32> rgba; u32 w = 0, h = 0; bool seeThrough = false; };

struct Raster {
    u32 W, H;
    f32 lo[2], hi[2], sx, sy;             // world -> raster pixels
    f32 zCut, bright = 1.15f;
    std::vector<f32> depth;
    std::vector<u32> colour;
    // What the ceiling cuts away, lowest first: shown where nothing is under the ceiling (cliff tops, high ground).
    std::vector<f32> overDepth;
    std::vector<u32> overColour;
    bool blendPass = false;               // the second pass: see-through surfaces (water) over what is under them
    bool vertexLight = false;
};

void DrawTri(Raster& r, const MtVert* v, const Tex* tex) {
    f32 X[3], Y[3];
    f32 zmin = 1e30f;
    for (int i = 0; i < 3; i++) {
        X[i] = (v[i].p[0] - r.lo[0]) * r.sx;
        Y[i] = (r.hi[1] - v[i].p[1]) * r.sy;
        zmin = std::min(zmin, v[i].p[2]);
    }
    if (zmin > r.zCut && (r.blendPass || r.overDepth.empty())) return;
    const f32 area = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
    if (fabsf(area) < 1e-6f) return;
    int x0 = (int)floorf(std::min({X[0], X[1], X[2]})), x1 = (int)ceilf(std::max({X[0], X[1], X[2]}));
    int y0 = (int)floorf(std::min({Y[0], Y[1], Y[2]})), y1 = (int)ceilf(std::max({Y[0], Y[1], Y[2]}));
    if (x1 < 0 || y1 < 0 || x0 >= (int)r.W || y0 >= (int)r.H) return;
    x0 = std::max(x0, 0); y0 = std::max(y0, 0);
    x1 = std::min(x1, (int)r.W - 1); y1 = std::min(y1, (int)r.H - 1);
    // A fixed sun from the upper left; walls (steep faces) darker. The face's normal, turned up.
    f32 ax = v[1].p[0] - v[0].p[0], ay = v[1].p[1] - v[0].p[1], az = v[1].p[2] - v[0].p[2];
    f32 bx = v[2].p[0] - v[0].p[0], by = v[2].p[1] - v[0].p[1], bz = v[2].p[2] - v[0].p[2];
    f32 nx = ay * bz - az * by, ny = az * bx - ax * bz, nz = ax * by - ay * bx;
    const f32 nl = sqrtf(nx * nx + ny * ny + nz * nz);
    if (nl <= 0) return;
    nx /= nl; ny /= nl; nz /= nl;
    if (nz < 0) { nx = -nx; ny = -ny; nz = -nz; }
    const f32 sun = Clamp01(nx * -0.42f + ny * 0.42f + nz * 0.80f);
    const f32 shade = (0.55f + 0.55f * sun) * (nz < 0.3f ? 0.7f : 1.0f);
    const f32 inv = 1.0f / area;
    for (int y = y0; y <= y1; y++) {
        const f32 py = y + 0.5f;
        for (int x = x0; x <= x1; x++) {
            const f32 px = x + 0.5f;
            f32 w0 = ((X[1] - px) * (Y[2] - py) - (X[2] - px) * (Y[1] - py)) * inv;
            f32 w1 = ((X[2] - px) * (Y[0] - py) - (X[0] - px) * (Y[2] - py)) * inv;
            f32 w2 = 1 - w0 - w1;
            if (w0 < 0 || w1 < 0 || w2 < 0) continue;
            const f32 z = w0 * v[0].p[2] + w1 * v[1].p[2] + w2 * v[2].p[2];
            const size_t at = (size_t)y * r.W + x;
            const bool over = z > r.zCut;
            if (over) {
                if (r.blendPass || r.overDepth.empty() || (r.overColour[at] && z >= r.overDepth[at])) continue;
            } else if (r.blendPass ? (r.colour[at] && z < r.depth[at] - 0.05f) : (r.colour[at] && z <= r.depth[at])) continue;
            f32 c[4] = {1, 1, 1, 1};
            if (tex && tex->w) {
                const f32 u = w0 * v[0].uv[0] + w1 * v[1].uv[0] + w2 * v[2].uv[0];
                const f32 t = w0 * v[0].uv[1] + w1 * v[1].uv[1] + w2 * v[2].uv[1];
                int tx = (int)floorf(u * tex->w) % (int)tex->w, ty = (int)floorf(t * tex->h) % (int)tex->h;
                if (tx < 0) tx += tex->w;
                if (ty < 0) ty += tex->h;
                const u8* s = (const u8*)&tex->rgba[(size_t)ty * tex->w + tx];
                if (!tex->seeThrough && s[3] < 100) continue;          // cut-out leaves, fences
                c[0] = s[0] / 255.0f; c[1] = s[1] / 255.0f; c[2] = s[2] / 255.0f; c[3] = s[3] / 255.0f;
            }
            const u8* a = (const u8*)&v[0].rgba;
            const u8* b = (const u8*)&v[1].rgba;
            const u8* d = (const u8*)&v[2].rgba;
            u32 out = 0xFF000000u;
            const bool textured = tex && tex->w;
            for (int k = 0; k < 3; k++) {
                f32 vc = (w0 * a[k] + w1 * b[k] + w2 * d[k]) / 255.0f;
                vc = textured ? (r.vertexLight ? std::min(1.25f, vc * 2.0f) : 1.0f) : std::max(0.35f, vc);
                const f32 o = Clamp01(c[k] * vc * shade * r.bright);
                out |= (u32)(o * 255.0f + 0.5f) << (8 * k);
            }
            if (over) { r.overColour[at] = out; r.overDepth[at] = z; continue; }
            if (r.blendPass) {
                // Over what is under it, as see-through as its picture (a little more solid: from above, water is
                // looked at at a steep angle and the game's shading makes it bright).
                const f32 al = Clamp01(c[3] * 1.4f + 0.35f);
                if (!r.colour[at]) { r.colour[at] = out; r.depth[at] = z; continue; }
                const u8* o = (const u8*)&out;
                u8* g = (u8*)&r.colour[at];
                for (int k = 0; k < 3; k++) g[k] = (u8)(g[k] + (o[k] - g[k]) * al + 0.5f);
                r.depth[at] = std::max(r.depth[at], z);
                continue;
            }
            r.colour[at] = out;
            r.depth[at] = z;
        }
    }
}

// Draws one zone image into the raster. FALSE when it has no meshes (textures, sound, other sections).
bool DrawZone(Raster& r, const u8* zone, u32 size, u32 ask) {
    MtZone z;
    if (!MtZoneScan(zone, size, &z, NULL)) return false;
    std::unordered_map<u32, Tex> texes;                         // by the texture's offset in the zone
    if (getenv("PORT_TERRAIN_LOG")) {
        size_t placed = 0;
        for (const MtDraw& dr : z.draws) placed += dr.first != z.batches[dr.batch].first;
        PortLog("terrain: zone of %u bytes: %zu batches, %zu draws (%zu placed), %u items, box %.0f %.0f %.0f .. %.0f %.0f %.0f; area %.0f %.0f .. %.0f %.0f, cut at z %.1f",
                size, z.batches.size(), z.draws.size(), placed, z.items, z.lo[0], z.lo[1], z.lo[2], z.hi[0], z.hi[1], z.hi[2],
                r.lo[0], r.lo[1], r.hi[0], r.hi[1], r.zCut);
    }
    // A mesh no item places is drawn at the origin, scaled by the mesh's scale (+0x54; fn_80170C28: Rend_SetUniformScale);
    // the village's ground is such a mesh, at 1.27. Its batches' vertices as stored are unscaled.
    auto be32 = [&](u32 at) { return (u32)zone[at] << 24 | (u32)zone[at + 1] << 16 | (u32)zone[at + 2] << 8 | zone[at + 3]; };
    std::unordered_map<u32, f32> shellScale;                    // batch offset -> scale
    for (size_t i = 0; i < z.meshAt.size(); i++) {
        const u32 m = z.meshAt[i];
        if (z.meshPlaced[i] || m + 0x74 > size) continue;
        u32 bits = be32(m + 0x54);
        f32 sc;
        memcpy(&sc, &bits, 4);
        if (!(sc > 0 && sc < 1000)) continue;
        const u32 n = be32(m + 0x6C);
        for (u32 k = 0; k < n && k < 256 && m + 0x78 + 8 * k <= size; k++) shellScale[be32(m + 0x74 + 8 * k) - z.base] = sc;
    }
    for (const MtDraw& dr : z.draws) {
        if (sCancel.load() != ask) return true;
        const MtBatch& b = z.batches[dr.batch];
        if (b.light >= 0) continue;                             // glows
        const Tex* tex = NULL;
        if (b.texture != ~0u) {
            auto it = texes.find(b.texture);
            if (it == texes.end()) {
                Tex t;
                if (!MtBatchTexture(zone, size, z, b, &t.rgba, &t.w, &t.h)) t.w = t.h = 0;
                // See-through (water, glass): much of it neither clear nor solid. Cut-outs are one or the other.
                size_t mid = 0;
                for (u32 c : t.rgba) { const u32 al = c >> 24; mid += al > 24 && al < 230; }
                t.seeThrough = t.w && mid * 4 > t.rgba.size();
                it = texes.emplace(b.texture, std::move(t)).first;
            }
            tex = &it->second;
        }
        if ((tex && tex->seeThrough) != r.blendPass) continue;
        auto sc = dr.first == b.first ? shellScale.find(b.batch) : shellScale.end();
        if (sc == shellScale.end() || sc->second == 1.0f) {
            for (u32 j = 0; j + 3 <= dr.count; j += 3) DrawTri(r, &z.verts[dr.first + j], tex);
            continue;
        }
        for (u32 j = 0; j + 3 <= dr.count; j += 3) {
            MtVert v[3] = {z.verts[dr.first + j], z.verts[dr.first + j + 1], z.verts[dr.first + j + 2]};
            for (MtVert& q : v) for (f32& c : q.p) c *= sc->second;
            DrawTri(r, v, tex);
        }
    }
    return true;
}

// ------------------------------------------------------------------ clouds
// Cumulus seen from above over all the player never goes near: beyond a smooth outline around the paths they walk
// (`cloudClear` game units around every path, rounded so it bends like a coastline), and over everything the level
// does not model. The clouds are puffs (spheres, flattened): big ones deep in, small ones at the edge, which may reach
// `cloudBorder` game units over the clear part. They are lit from the upper left (`cloudColor` lit, `cloudShadow` in
// shade) and cast a soft shadow on the ground. The puffs repeat as a tile `kTileCells` big ones wide, so on the Map
// screen they go on beyond the picture the same (PortTerrainCloud).
u32 CloudHash(int x, int y, u32 salt) {
    u32 h = (u32)x * 374761393u + (u32)y * 668265263u + salt * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}
f32 CloudRand(int x, int y, u32 salt) { return (CloudHash(x, y, salt) & 0xFFFF) / 65535.0f; }

// Smooth value noise, 0..1, over cells of `cell` game units; with `wrap` > 0 it repeats every `wrap` cells.
f32 CloudNoise(f32 x, f32 y, f32 cell, u32 salt, int wrap = 0) {
    x /= cell; y /= cell;
    int ix = (int)floorf(x), iy = (int)floorf(y);
    f32 fx = x - ix, fy = y - iy;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    auto at = [&](int i, int j) {
        if (wrap > 0) { i %= wrap; j %= wrap; if (i < 0) i += wrap; if (j < 0) j += wrap; }
        return CloudRand(i, j, salt);
    };
    const f32 a = at(ix, iy), b = at(ix + 1, iy), c = at(ix, iy + 1), d = at(ix + 1, iy + 1);
    const f32 top = a + (b - a) * fx, bottom = c + (d - c) * fx;
    return top + (bottom - top) * fy;
}

// A chamfer distance (game units, `unit` a pixel) to the nearest pixel at 0.
void Chamfer(std::vector<f32>& d, int W, int H, f32 unit) {
    const f32 c1 = unit, c2 = unit * 1.41421f;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            f32& o = d[(size_t)y * W + x];
            if (x > 0) o = fminf(o, d[(size_t)y * W + x - 1] + c1);
            if (y > 0) {
                o = fminf(o, d[(size_t)(y - 1) * W + x] + c1);
                if (x > 0) o = fminf(o, d[(size_t)(y - 1) * W + x - 1] + c2);
                if (x + 1 < W) o = fminf(o, d[(size_t)(y - 1) * W + x + 1] + c2);
            }
        }
    for (int y = H - 1; y >= 0; y--)
        for (int x = W - 1; x >= 0; x--) {
            f32& o = d[(size_t)y * W + x];
            if (x + 1 < W) o = fminf(o, d[(size_t)y * W + x + 1] + c1);
            if (y + 1 < H) {
                o = fminf(o, d[(size_t)(y + 1) * W + x] + c1);
                if (x + 1 < W) o = fminf(o, d[(size_t)(y + 1) * W + x + 1] + c2);
                if (x > 0) o = fminf(o, d[(size_t)(y + 1) * W + x - 1] + c2);
            }
        }
}

// A box blur of radius `r` pixels, `passes` times (three: close to a Gaussian of about r). With wrap, around the edges.
void Blur(std::vector<f32>& f, int W, int H, int r, int passes, bool wrap) {
    if (r < 1) return;
    std::vector<f32> t(f.size());
    const f32 k = 1.0f / (2 * r + 1);
    for (int p = 0; p < passes; p++) {
        for (int dir = 0; dir < 2; dir++) {
            const int n = dir ? H : W, lines = dir ? W : H;
            for (int l = 0; l < lines; l++) {
                auto at = [&](int i) -> f32& {
                    if (wrap) { i %= n; if (i < 0) i += n; } else i = i < 0 ? 0 : i >= n ? n - 1 : i;
                    return dir ? f[(size_t)i * W + l] : f[(size_t)l * W + i];
                };
                f32 sum = 0;
                for (int i = -r; i <= r; i++) sum += at(i);
                for (int i = 0; i < n; i++) {
                    (dir ? t[(size_t)i * W + l] : t[(size_t)l * W + i]) = sum * k;
                    sum += at(i + r + 1) - at(i - r);
                }
            }
            f.swap(t);
        }
    }
}

struct Puff { f32 x, y, r; };
const int kTileCells = 6;                  // the tile: this many big puffs' sizes wide

// The tile's puffs (in [0, span)): three sizes, as many of each as cover it a few times over.
std::vector<Puff> TilePuffs(f32 S, f32 span) {
    std::vector<Puff> out;
    const struct { f32 r, perArea; } kSizes[3] = {{1.0f, 2.5f}, {0.56f, 5.7f}, {0.3f, 12.2f}};   // per (S x S) of tile
    for (int s = 0; s < 3; s++) {
        const int count = (int)(kSizes[s].perArea * (span / S) * (span / S) / 1.0f);
        for (int i = 0; i < count; i++)
            out.push_back({CloudRand(i, s, 61) * span, CloudRand(i, s, 62) * span, S * kSizes[s].r * (0.7f + 0.6f * CloudRand(i, s, 63))});
    }
    return out;
}

// Stamps a puff's height (game units) into `h` (W x H pixels, `px` per unit, pixel (0, 0) at world lo x, hi y);
// with wrap the field repeats. `lift`: added to its height (deep ones are a little taller).
void StampPuff(std::vector<f32>& h, int W, int H, f32 px, f32 cx, f32 cy, f32 r, f32 lift, bool wrap) {
    const f32 rp = r * px;
    const int x0 = (int)floorf(cx - rp), x1 = (int)ceilf(cx + rp), y0 = (int)floorf(cy - rp), y1 = (int)ceilf(cy + rp);
    for (int y = y0; y <= y1; y++) {
        int yy = y;
        if (wrap) { yy %= H; if (yy < 0) yy += H; } else if (y < 0 || y >= H) continue;
        for (int x = x0; x <= x1; x++) {
            int xx = x;
            if (wrap) { xx %= W; if (xx < 0) xx += W; } else if (x < 0 || x >= W) continue;
            const f32 dx = x + 0.5f - cx, dy = y + 0.5f - cy, d2 = dx * dx + dy * dy;
            if (d2 >= rp * rp) continue;
            const f32 z = sqrtf(rp * rp - d2) / px * 0.55f + lift;
            f32& o = h[(size_t)yy * W + xx];
            if (z > o) o = z;
        }
    }
}

// Heights to colour and cover: small detail, a little blur, the light (upper left), between shadow and colour.
// `noiseAt(x, y)`: the world point of a pixel's centre for the detail noise.
void ShadeClouds(const PortTerrainAsk& a, std::vector<f32>& h, int W, int H, f32 px, bool wrap, int wrapCells,
                 const std::function<void(int, int, f32*, f32*)>& worldOf, std::vector<u32>* colour, std::vector<f32>* cover) {
    const f32 S = a.cloudScale;
    const f32 cell = wrap ? S * kTileCells / wrapCells : S * 0.375f;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            f32& o = h[(size_t)y * W + x];
            if (o <= 0) continue;
            f32 wx, wy;
            worldOf(x, y, &wx, &wy);
            const f32 n = 0.55f * CloudNoise(wx, wy, cell, 71, wrap ? wrapCells : 0) + 0.3f * CloudNoise(wx, wy, cell * 0.5f, 72, wrap ? wrapCells * 2 : 0) +
                          0.15f * CloudNoise(wx, wy, cell * 0.25f, 73, wrap ? wrapCells * 4 : 0);
            o += (n - 0.5f) * 0.1f * S;
        }
    Blur(h, W, H, std::max(1, (int)(0.045f * S * px + 0.5f)), 2, wrap);
    colour->assign((size_t)W * H, 0);
    cover->assign((size_t)W * H, 0);
    u8 mid[3];
    for (int k = 0; k < 3; k++) mid[k] = (u8)(a.cloudShadow[k] + (a.cloudColor[k] - a.cloudShadow[k]) * 0.78f);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            auto at = [&](int i, int j) {
                if (wrap) { i = (i % W + W) % W; j = (j % H + H) % H; } else { i = std::min(std::max(i, 0), W - 1); j = std::min(std::max(j, 0), H - 1); }
                return h[(size_t)j * W + i];
            };
            const f32 z = at(x, y);
            const f32 c = Clamp01(z / (0.045f * S));
            if (c <= 0) continue;
            const f32 gx = (at(x + 1, y) - at(x - 1, y)) * 0.5f * px, gy = (at(x, y + 1) - at(x, y - 1)) * 0.5f * px;
            const f32 nz = 1.0f / sqrtf(gx * gx + gy * gy + 1), nx = -gx * nz, ny = -gy * nz;
            const f32 l = Clamp01(nx * -0.45f + ny * -0.45f + nz * 0.77f);
            const f32 t = Clamp01((0.7f * l + 0.3f * Clamp01(z / (0.6f * S)) - 0.28f) / 0.62f);
            u32 out = 0xFF000000u;
            for (int k = 0; k < 3; k++) {
                const f32 v = t < 0.5f ? a.cloudShadow[k] + (mid[k] - a.cloudShadow[k]) * t * 2 : mid[k] + (a.cloudColor[k] - mid[k]) * (t * 2 - 1);
                out |= (u32)(v + 0.5f) << (8 * k);
            }
            (*colour)[(size_t)y * W + x] = out;
            (*cover)[(size_t)y * W + x] = c;
        }
}

// The repeating tile, at the raster's pixels per unit (`px`).
void BuildCloudTile(const PortTerrainAsk& a, f32 px, Picture* pic) {
    const f32 S = a.cloudScale, span = S * kTileCells;
    const int side = std::min(1024, std::max(16, (int)ceilf(span * px)));
    const f32 p = side / span;
    std::vector<f32> h((size_t)side * side, 0);
    for (const Puff& q : TilePuffs(S, span)) StampPuff(h, side, side, p, q.x * p, q.y * p, q.r, S * 0.11f, true);
    std::vector<f32> cover;
    // (rows run down: row 0 is the tile's top, world y span; the noise is the tile's own, wrapped)
    ShadeClouds(a, h, side, side, p, true, kTileCells * 3, [&](int x, int y, f32* wx, f32* wy) { *wx = (x + 0.5f) / p; *wy = span - (y + 0.5f) / p; },
                &pic->tile, &cover);
    for (size_t i = 0; i < pic->tile.size(); i++)
        if (!pic->tile[i]) pic->tile[i] = 0xFF000000u | a.cloudShadow[0] | a.cloudShadow[1] << 8 | a.cloudShadow[2] << 16;
    pic->tileSide = side;
    pic->tileSpan = span;
}

u32 TileAt(const Picture& p, f32 x, f32 y) {
    f32 u = fmodf(x, p.tileSpan), v = fmodf(p.tileSpan - fmodf(y, p.tileSpan), p.tileSpan);   // rows run down
    if (u < 0) u += p.tileSpan;
    if (v < 0) v += p.tileSpan;
    const u32 i = std::min(p.tileSide - 1, (u32)(u / p.tileSpan * p.tileSide)), j = std::min(p.tileSide - 1, (u32)(v / p.tileSpan * p.tileSide));
    return p.tile[(size_t)j * p.tileSide + i];
}

// The clouds over the raster. `keep`: the paths (segments x0 y0 x1 y1). Returns the share of the picture they cover.
f32 DrawClouds(Raster& r, const PortTerrainAsk& a, const std::vector<f32>& keep, u32 SS, Picture* pic, f32 zoom) {
    if (!(a.cloudScale > 0) || a.cloudOpacity <= 0) return 0;
    const f32 S = a.cloudScale;
    const int PW = (int)pic->w, PH = (int)pic->h;
    const f32 unit = 1.0f / zoom;                               // game units per picture pixel
    auto toPic = [&](f32 wx, f32 wy, f32* x, f32* y) { *x = (wx - r.lo[0]) * zoom; *y = (r.hi[1] - wy) * zoom; };
    // 1. How far each picture pixel is from the paths.
    std::vector<f32> d((size_t)PW * PH, 1e9f);
    for (size_t s = 0; s + 4 <= keep.size(); s += 4) {
        f32 ax, ay, bx, by;
        toPic(keep[s], keep[s + 1], &ax, &ay);
        toPic(keep[s + 2], keep[s + 3], &bx, &by);
        const int steps = 1 + (int)(2 * std::max(fabsf(bx - ax), fabsf(by - ay)));
        for (int i = 0; i <= steps; i++) {
            const int x = (int)(ax + (bx - ax) * i / steps), y = (int)(ay + (by - ay) * i / steps);
            if (x >= 0 && y >= 0 && x < PW && y < PH) d[(size_t)y * PW + x] = 0;
        }
    }
    Chamfer(d, PW, PH, unit);
    // 2. The clear part: near the paths, rounded (a blur of that, cut at a third), and only where the level is modelled
    // (that rounded too, a little inside).
    std::vector<f32> g((size_t)PW * PH), m((size_t)PW * PH);
    for (size_t i = 0; i < g.size(); i++) g[i] = keep.empty() ? 1.0f : d[i] <= a.cloudClear ? 1.0f : 0.0f;
    Blur(g, PW, PH, std::max(1, (int)(a.cloudClear * 0.8f * zoom + 0.5f)), 3, false);
    for (int y = 0; y < PH; y++)
        for (int x = 0; x < PW; x++) {
            u32 n = 0;
            for (u32 j = 0; j < SS; j++) for (u32 i = 0; i < SS; i++) n += r.colour[(size_t)(y * SS + j) * r.W + x * SS + i] != 0;
            m[(size_t)y * PW + x] = (f32)n / (SS * SS);
        }
    Blur(m, PW, PH, std::max(1, (int)(2.5f * zoom + 0.5f)), 3, false);
    // 3. Game units out of the clear part (negative: into it), the edge wandering by up to `wander` units.
    std::vector<f32> in((size_t)PW * PH), out((size_t)PW * PH);
    for (size_t i = 0; i < g.size(); i++) {
        const bool clear = g[i] > 0.32f && m[i] > 0.85f;
        in[i] = clear ? 1e9f : 0;
        out[i] = clear ? 0 : 1e9f;
    }
    Chamfer(in, PW, PH, unit);
    Chamfer(out, PW, PH, unit);
    const f32 wander = S * 0.35f;
    std::vector<f32> sd((size_t)PW * PH);
    for (int y = 0; y < PH; y++)
        for (int x = 0; x < PW; x++) {
            const size_t i = (size_t)y * PW + x;
            const f32 wx = r.lo[0] + (x + 0.5f) * unit, wy = r.hi[1] - (y + 0.5f) * unit;
            const f32 n = 0.65f * CloudNoise(wx, wy, S * 1.2f, 81) + 0.35f * CloudNoise(wx, wy, S * 0.5f, 82);
            sd[i] = (out[i] > 0 ? out[i] : -in[i]) + (n - 0.5f) * 2 * wander;
        }
    // Never near where the player walks: nothing of the clouds within `hard` game units of a path or a point.
    const f32 hard = keep.empty() ? 0 : a.cloudClear * 0.7f;
    auto pathAt = [&](f32 wx, f32 wy) {
        f32 x, y;
        toPic(wx, wy, &x, &y);
        const int ix = (int)floorf(x), iy = (int)floorf(y);
        if (ix < 0 || iy < 0 || ix >= PW || iy >= PH) return 1e9f;
        return d[(size_t)iy * PW + ix];
    };
    auto sdAt = [&](f32 wx, f32 wy) {
        f32 x, y;
        toPic(wx, wy, &x, &y);
        const int ix = (int)floorf(x), iy = (int)floorf(y);
        if (ix < 0 || iy < 0 || ix >= PW || iy >= PH) return 1e9f;   // beyond the picture: all clouds
        return sd[(size_t)iy * PW + ix];
    };
    // 4. The puffs over the raster: the tile's, where they would not reach more than `border` over the clear part.
    BuildCloudTile(a, r.sx, pic);
    const int W = (int)r.W, H = (int)r.H;
    const f32 px = r.sx, span = pic->tileSpan;
    std::vector<f32> h((size_t)W * H, 0);
    const std::vector<Puff> puffs = TilePuffs(S, span);
    const int tx0 = (int)floorf((r.lo[0] - S * 2) / span), tx1 = (int)floorf((r.hi[0] + S * 2) / span);
    const int ty0 = (int)floorf((r.lo[1] - S * 2) / span), ty1 = (int)floorf((r.hi[1] + S * 2) / span);
    for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++)
            for (const Puff& q : puffs) {
                // (the tile's rows run down from its top, world y (ty + 1) * span)
                const f32 wx = tx * span + q.x, wy = (ty + 1) * span - q.y;
                if (wx + q.r < r.lo[0] || wx - q.r > r.hi[0] || wy + q.r < r.lo[1] || wy - q.r > r.hi[1]) continue;
                const f32 s0 = sdAt(wx, wy);
                if (q.r - s0 > a.cloudBorder || (!keep.empty() && pathAt(wx, wy) - q.r < hard)) continue;
                StampPuff(h, W, H, px, (wx - r.lo[0]) * px, (r.hi[1] - wy) * px, q.r, S * 0.11f * Clamp01(s0 / (S * 0.75f)), false);
            }
    std::vector<u32> colour;
    std::vector<f32> cover;
    ShadeClouds(a, h, W, H, px, false, 0, [&](int x, int y, f32* wx, f32* wy) { *wx = r.lo[0] + (x + 0.5f) / px; *wy = r.hi[1] - (y + 0.5f) / px; },
                &colour, &cover);
    // 5. Over the ground: the clouds' soft shadow (down and right of them), then the clouds; deep in, and where
    // nothing is modelled, wholly.
    std::vector<f32> shadow((size_t)W * H, 0);
    const int off = (int)(S * 0.22f * px);
    for (int y = off; y < H; y++)
        for (int x = off; x < W; x++) shadow[(size_t)y * W + x] = cover[(size_t)(y - off) * W + x - off];
    Blur(shadow, W, H, std::max(1, (int)(S * 0.15f * px)), 3, false);
    size_t covered = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            const size_t i = (size_t)y * W + x;
            const int pxi = std::min(x / (int)SS, PW - 1), pyi = std::min(y / (int)SS, PH - 1);
            f32 c = cover[i];
            if (sd[(size_t)pyi * PW + pxi] > S * 0.5f) c = 1;
            u32 cloud = colour[i];
            if (!cloud) {
                const f32 wx = r.lo[0] + (x + 0.5f) / px, wy = r.hi[1] - (y + 0.5f) / px;
                cloud = c > 0 ? TileAt(*pic, wx, wy) : 0;
            }
            u32& o = r.colour[i];
            if (!o) {                                           // nothing modelled: nothing to see through to
                if (cloud) { o = cloud; covered++; }
                continue;
            }
            if (hard > 0) {                                     // fading out before the paths
                const f32 wx = r.lo[0] + (x + 0.5f) / px, wy = r.hi[1] - (y + 0.5f) / px;
                const f32 near = Clamp01((pathAt(wx, wy) - hard) / (hard * 0.3f));
                c *= near;
                shadow[i] *= near;
            }
            u8* g8 = (u8*)&o;
            const f32 k = 0.45f * shadow[i];
            for (int q = 0; q < 3; q++) g8[q] = (u8)(g8[q] * (1 - k));
            if (c <= 0) continue;
            const f32 al = c * a.cloudOpacity;
            const u8* k8 = (const u8*)&cloud;
            for (int q = 0; q < 3; q++) g8[q] = (u8)(g8[q] + (k8[q] - g8[q]) * al + 0.5f);
            covered++;
        }
    return (f32)covered / ((f32)W * H);
}

void Work(PortTerrainAsk ask, std::vector<u8> file, std::vector<f32> keep, u32 id) {
    const auto t0 = std::chrono::steady_clock::now();
    Picture pic;
    pic.level = ask.level;
    const f32 spanX = std::max(ask.hi[0] - ask.lo[0], 1.0f), spanY = std::max(ask.hi[1] - ask.lo[1], 1.0f);
    f32 zoom = ask.zoom;
    const u32 maxSide = std::min(std::max(ask.maxSize, 64u), kMaxSide);
    if (std::max(spanX, spanY) * zoom > maxSide) zoom = maxSide / std::max(spanX, spanY);
    pic.w = std::max(16u, ((u32)ceilf(spanX * zoom) + 3) & ~3u);
    pic.h = std::max(16u, ((u32)ceilf(spanY * zoom) + 3) & ~3u);
    // The area grows to whole pixels, around its middle.
    const f32 mx = (ask.lo[0] + ask.hi[0]) * 0.5f, my = (ask.lo[1] + ask.hi[1]) * 0.5f;
    pic.lo[0] = mx - pic.w * 0.5f / zoom; pic.hi[0] = mx + pic.w * 0.5f / zoom;
    pic.lo[1] = my - pic.h * 0.5f / zoom; pic.hi[1] = my + pic.h * 0.5f / zoom;
    const u32 SS = 2;
    Raster r;
    r.W = pic.w * SS; r.H = pic.h * SS;
    memcpy(r.lo, pic.lo, sizeof(r.lo)); memcpy(r.hi, pic.hi, sizeof(r.hi));
    r.sx = r.W / (pic.hi[0] - pic.lo[0]); r.sy = r.H / (pic.hi[1] - pic.lo[1]);
    r.zCut = ask.top + ask.ceiling;
    r.bright = 1.15f * (ask.brightness > 0 ? ask.brightness : 1);
    r.depth.assign((size_t)r.W * r.H, -1e30f);
    r.colour.assign((size_t)r.W * r.H, 0);
    r.overDepth.assign((size_t)r.W * r.H, 1e30f);
    r.overColour.assign((size_t)r.W * r.H, 0);
    r.vertexLight = true;                                         // the level's light, baked into its vertex colours
    int zones = 0;
    const s32 count = SirContainerSectionCount(file.data(), (u32)file.size());
    for (s32 i = 0; i < count && sCancel.load() == id; i++) {
        SirSection s = {};
        // Type 1: the level's own zone (the map); type 0 is what all levels share around it (sky, distant scenery).
        if (!SirContainerSection(file.data(), (u32)file.size(), i, &s) || s.type < 1 || s.size < 0x100) continue;
        const u8* sec = file.data() + s.offset;
        if (!memcmp(sec, "SG21WI00", 8)) continue;               // a texture of its own
        zones += DrawZone(r, sec, s.size, id) ? 1 : 0;
    }
    // See-through surfaces (water) over everything else, then what the ceiling cut away where nothing is under it.
    r.blendPass = true;
    for (s32 i = 0; i < count && sCancel.load() == id; i++) {
        SirSection s = {};
        if (!SirContainerSection(file.data(), (u32)file.size(), i, &s) || s.type < 1 || s.size < 0x100) continue;
        const u8* sec = file.data() + s.offset;
        if (!memcmp(sec, "SG21WI00", 8)) continue;
        DrawZone(r, sec, s.size, id);
    }
    r.blendPass = false;
    for (size_t i = 0; i < r.colour.size(); i++)
        if (!r.colour[i] && r.overColour[i]) { r.colour[i] = r.overColour[i]; r.depth[i] = r.overDepth[i]; }
    if (sCancel.load() != id) { std::lock_guard<std::mutex> g(sLock); sBusy = false; return; }
    const auto tc = std::chrono::steady_clock::now();
    const f32 clouds = DrawClouds(r, ask, keep, SS, &pic, zoom);
    if (ask.cloudScale > 0)
        PortLog("terrain: %s: clouds over %.0f%% of the picture (%.0f ms)", ask.level, clouds * 100,
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - tc).count());
    // Scaled down; alpha: how much of the pixel had geometry. The outer pixels stay empty (clamped edges show nothing).
    pic.rgba.assign((size_t)pic.w * pic.h, 0);
    pic.height.assign((size_t)pic.w * pic.h, -1e30f);
    // (with clouds the edge is clouds too: they go on beyond the picture, so its edge must not show)
    const u32 e = clouds > 0 ? 0 : 1;
    for (u32 y = e; y + e < pic.h; y++)
        for (u32 x = e; x + e < pic.w; x++) {
            u32 sum[3] = {0, 0, 0}, n = 0;
            for (u32 j = 0; j < SS; j++)
                for (u32 i = 0; i < SS; i++) {
                    const size_t at = (size_t)(y * SS + j) * r.W + x * SS + i;
                    const u32 c = r.colour[at];
                    if (!c) continue;
                    pic.height[(size_t)y * pic.w + x] = std::max(pic.height[(size_t)y * pic.w + x], r.depth[at]);
                    n++;
                    for (int k = 0; k < 3; k++) sum[k] += (c >> (8 * k)) & 0xFF;
                }
            if (!n) continue;
            pic.rgba[(size_t)y * pic.w + x] = (sum[0] / n) | (sum[1] / n) << 8 | (sum[2] / n) << 16 | (n * 255 / (SS * SS)) << 24;
        }
    PortLog("terrain: %s: %u x %u pixels (%.1f per unit) of %d zones in %.0f ms", pic.level.c_str(), pic.w, pic.h, zoom, zones,
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    std::lock_guard<std::mutex> g(sLock);
    sResult = std::move(pic);
    sDone = true;
    sBusy = false;
}

void ToGx(const Picture& p, std::vector<u8>* out, u8** at) {
    out->assign((size_t)p.w * p.h * 4 + 32, 0);
    u8* d = out->data() + ((32 - ((uintptr_t)out->data() & 31)) & 31);
    *at = d;
    for (u32 ty = 0; ty < p.h; ty += 4)
        for (u32 tx = 0; tx < p.w; tx += 4)
            for (int half = 0; half < 2; half++)
                for (u32 y = 0; y < 4; y++)
                    for (u32 x = 0; x < 4; x++) {
                        const u8* c = (const u8*)&p.rgba[(size_t)(ty + y) * p.w + tx + x];
                        *d++ = half ? c[1] : c[3];
                        *d++ = half ? c[2] : c[0];
                    }
}

// A finished picture becomes the one shown (the game's thread).
void Take(void) {
    {
        std::lock_guard<std::mutex> g(sLock);
        if (!sDone) return;
        sDone = false;
        sShown.pic = std::move(sResult);
    }
    // PORT_TERRAIN_MARK: a small magenta cross into the picture under every map node, put where the picture's own
    // world -> pixel mapping has it; the minimap and the Map screen draw their node marks on top with theirs, so a
    // capture shows whether the two agree.
    if (getenv("PORT_TERRAIN_MARK")) {
        static PortMapNode nodes[1024];
        Picture& p = sShown.pic;
        const int n = PortWorldMap(nodes, 1024);
        for (int i = 0; i < n; i++) {
            const f32 fx = (nodes[i].pos[0] - p.lo[0]) / (p.hi[0] - p.lo[0]) * p.w, fy = (p.hi[1] - nodes[i].pos[1]) / (p.hi[1] - p.lo[1]) * p.h;
            const int x = (int)floorf(fx), y = (int)floorf(fy);
            for (int d = -3; d <= 3; d++) {
                if (x + d >= 0 && x + d < (int)p.w && y >= 0 && y < (int)p.h) p.rgba[(size_t)y * p.w + x + d] = 0xFFFF00FFu;
                if (y + d >= 0 && y + d < (int)p.h && x >= 0 && x < (int)p.w) p.rgba[(size_t)(y + d) * p.w + x] = 0xFFFF00FFu;
            }
        }
    }
    ToGx(sShown.pic, &sShown.gx, &sShown.gxAt);
    sShown.serial = sShown.serial + 1 ? sShown.serial + 1 : 1;
    if (const char* png = getenv("PORT_TERRAIN_PNG")) {
        PortPngWrite(png, sShown.pic.rgba.data(), sShown.pic.w, sShown.pic.h);
        PortLog("terrain: written to %s", png);
    }
}

bool SameAsk(const PortTerrainAsk& a, const PortTerrainAsk& b) {
    return !strcmp(a.level, b.level) && a.lo[0] == b.lo[0] && a.lo[1] == b.lo[1] && a.hi[0] == b.hi[0] && a.hi[1] == b.hi[1] &&
           a.top == b.top && a.ceiling == b.ceiling && a.zoom == b.zoom && a.maxSize == b.maxSize && a.brightness == b.brightness &&
           a.cloudScale == b.cloudScale && a.cloudBorder == b.cloudBorder && a.cloudOpacity == b.cloudOpacity &&
           a.cloudClear == b.cloudClear && a.keepCount == b.keepCount && a.keepHash == b.keepHash &&
           !memcmp(a.cloudColor, b.cloudColor, 4) && !memcmp(a.cloudShadow, b.cloudShadow, 4);
}

}  // namespace

void PortTerrainRequest(const PortTerrainAsk* in) {
    Take();
    PortTerrainAsk copy = *in;
    const PortTerrainAsk* ask = &copy;
    copy.keepHash = 2166136261u;                               // the paths: the same ones are the same ask
    for (size_t i = 0; i < 4 * (size_t)copy.keepCount; i++) {
        u32 bits;
        memcpy(&bits, &copy.keep[i], 4);
        copy.keepHash = (copy.keepHash ^ bits) * 16777619u;
    }
    if (!ask->level[0] || (sHaveAsk && SameAsk(*ask, sAsked))) return;
    {
        std::lock_guard<std::mutex> g(sLock);
        if (sBusy) {                                           // the one being drawn is stopped; asked again next frame
            sCancel.fetch_add(1);
            return;
        }
    }
    sAsked = *ask;
    sHaveAsk = true;
    std::vector<u8> file;
    std::string from;
    const std::string path = std::string("streams/") + ask->level + ".sir";
    if (!MtReadGameFile(path, &file, &from) || SirContainerSectionCount(file.data(), (u32)file.size()) <= 0) {
        PortLog("terrain: %s cannot be read; no picture", path.c_str());
        return;
    }
    const u32 id = sCancel.fetch_add(1) + 1;
    {
        std::lock_guard<std::mutex> g(sLock);
        sBusy = true;
    }
    std::vector<f32> keep(ask->keep, ask->keep + 4 * (size_t)ask->keepCount);
    sAsked.keep = NULL;                                        // (copied: the caller's may go)
    std::thread(Work, sAsked, std::move(file), std::move(keep), id).detach();
}

BOOL PortTerrainGet(const char* level, PortTerrain* out) {
    Take();
    memset(out, 0, sizeof(*out));
    if (!sShown.serial || !sShown.pic.w || (level && sShown.pic.level != level)) return FALSE;
    out->serial = sShown.serial;
    out->w = sShown.pic.w; out->h = sShown.pic.h;
    memcpy(out->lo, sShown.pic.lo, sizeof(out->lo)); memcpy(out->hi, sShown.pic.hi, sizeof(out->hi));
    out->rgba = sShown.pic.rgba.data();
    out->texAddr = kAlias;
    return TRUE;
}

BOOL PortTerrainHeight(f32 x, f32 y, f32* z) {
    const Picture& p = sShown.pic;
    if (!sShown.serial || !p.w || p.height.empty()) return FALSE;
    const f32 fx = (x - p.lo[0]) / (p.hi[0] - p.lo[0]) * p.w, fy = (p.hi[1] - y) / (p.hi[1] - p.lo[1]) * p.h;
    if (!(fx >= 0 && fy >= 0 && fx < p.w && fy < p.h)) return FALSE;
    const f32 h = p.height[(size_t)fy * p.w + (size_t)fx];
    if (h < -1e29f) return FALSE;
    *z = h;
    return TRUE;
}

BOOL PortTerrainCloud(f32 x, f32 y, u8 rgb[3]) {
    const Picture& p = sShown.pic;
    if (!sShown.serial || p.tile.empty()) return FALSE;
    // As soft as in the picture: its pixels average the tile's (two to a side), the Map screen blends between them.
    const f32 px = (p.hi[0] - p.lo[0]) / p.w;
    static const f32 kTap[3] = {-0.5f, 0, 0.5f}, kW[3] = {0.25f, 0.5f, 0.25f};
    f32 sum[3] = {0, 0, 0};
    for (int j = 0; j < 3; j++)
        for (int i = 0; i < 3; i++) {
            const u32 c = TileAt(p, x + kTap[i] * px, y + kTap[j] * px);
            for (int k = 0; k < 3; k++) sum[k] += kW[i] * kW[j] * ((c >> (8 * k)) & 0xFF);
        }
    for (int k = 0; k < 3; k++) rgb[k] = (u8)(sum[k] + 0.5f);
    return TRUE;
}

void PortTerrainForget(void) {
    sCancel.fetch_add(1);
    sHaveAsk = false;
}

u32 PortTerrainTextureGen(u32 addr) {
    addr &= 0x3FFFFFFF;
    if (addr != kAlias || !sShown.gxAt) return 0;
    return 0x80000000u | sShown.serial;
}

u8* PortTerrainHostPtr(u32 phys) {
    phys &= 0x3FFFFFFF;
    if (phys < kAlias || !sShown.gxAt || phys >= kAlias + (u32)sShown.pic.w * sShown.pic.h * 4) return NULL;
    return sShown.gxAt + (phys - kAlias);
}

int PortSelfTestTerrain(void) {
    // PORT_TERRAIN_TEST="<level> x0 y0 x1 y1 top" (with PORT_TERRAIN_PNG): draws that picture now (trying the look).
    if (const char* t = getenv("PORT_TERRAIN_TEST")) {
        PortTerrainAsk a = {};
        if (sscanf(t, "%47s %f %f %f %f %f", a.level, &a.lo[0], &a.lo[1], &a.hi[0], &a.hi[1], &a.top) == 6) {
            a.ceiling = 4; a.zoom = 4; a.maxSize = 512; a.brightness = 1;
            // With the minimap's clouds as they are by default (PortMapFog).
            a.cloudScale = 8; a.cloudBorder = 2.2f; a.cloudOpacity = 1; a.cloudClear = 11;
            const u8 lit[4] = {246, 244, 250, 255}, shade[4] = {112, 110, 145, 255};
            memcpy(a.cloudColor, lit, 4); memcpy(a.cloudShadow, shade, 4);
            if (getenv("PORT_TERRAIN_NO_CLOUDS")) a.cloudScale = 0;     // (the level alone)
            std::vector<u8> file;
            std::string from;
            if (MtReadGameFile(std::string("streams/") + a.level + ".sir", &file, &from)) {
                const u32 id = sCancel.load();
                // PORT_TERRAIN_KEEP: a file of path segments (x0 y0 x1 y1 per line) for the clouds' clear part.
                std::vector<f32> keep;
                if (const char* kf = getenv("PORT_TERRAIN_KEEP"))
                    if (FILE* f = fopen(kf, "r")) {
                        f32 q[4];
                        while (fscanf(f, "%f %f %f %f", &q[0], &q[1], &q[2], &q[3]) == 4) keep.insert(keep.end(), q, q + 4);
                        fclose(f);
                    }
                Work(a, std::move(file), std::move(keep), id);
                Take();
            } else PortLog("terrain: test: %s not read", a.level);
        }
    }
    // One flat textured-less square at z 0 and a roof above the ceiling over half of it.
    Raster r;
    r.W = r.H = 8;
    r.lo[0] = r.lo[1] = 0; r.hi[0] = r.hi[1] = 8;
    r.sx = r.sy = 1;
    r.zCut = 5;
    r.depth.assign(64, -1e30f);
    r.colour.assign(64, 0);
    MtVert g[6] = {};
    const f32 P[6][3] = {{0, 0, 0}, {8, 0, 0}, {8, 8, 0}, {0, 0, 0}, {8, 8, 0}, {0, 8, 0}};
    for (int i = 0; i < 6; i++) { memcpy(g[i].p, P[i], 12); g[i].rgba = 0xFF808080u; }
    DrawTri(r, g, NULL);
    DrawTri(r, g + 3, NULL);
    MtVert roof[3] = {};
    const f32 Q[3][3] = {{0, 0, 9}, {8, 0, 9}, {0, 8, 9}};
    for (int i = 0; i < 3; i++) { memcpy(roof[i].p, Q[i], 12); roof[i].rgba = 0xFFFF0000u; }
    DrawTri(r, roof, NULL);
    MtVert low[3] = {};
    const f32 L[3][3] = {{0, 0, 2}, {8, 0, 2}, {0, 8, 2}};
    for (int i = 0; i < 3; i++) { memcpy(low[i].p, L[i], 12); low[i].rgba = 0xFF0000FFu; }
    DrawTri(r, low, NULL);
    int filled = 0, high = 0;
    for (u32 c : r.colour) filled += c != 0;
    // Row 7 (world y 0..1, the bottom) column 0: the low triangle (blue, red channel 255 in byte 0) wins over the ground.
    const u32 corner = r.colour[7 * 8 + 0], far = r.colour[0 * 8 + 7];
    for (f32 d : r.depth) high += d > 5;
    const bool ok = filled == 64 && high == 0 && (corner & 0xFF) > 0x80 && (far & 0xFF) == ((far >> 8) & 0xFF);
    if (ok) PortLog("selftest terrain: ok (top-down raster, z-buffer, ceiling)");
    else PortLog("selftest terrain: failed (filled %d, above the ceiling %d, corner %08X)", filled, high, corner);
    return ok ? 0 : 1;
}
#endif
