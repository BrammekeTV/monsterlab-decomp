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
std::mutex& sLock = *new std::mutex;
bool sBusy, sDone;                        // a worker runs / its picture waits to be taken
Picture& sResult = *new Picture;
std::atomic<u32> sCancel;                 // the ask the worker should still draw (a newer one stops it early)

f32 Clamp01(f32 v) { return v < 0 ? 0 : v > 1 ? 1 : v; }

// ------------------------------------------------------------------ drawing
struct Tex { std::vector<u32> rgba; u32 w = 0, h = 0; };

struct Raster {
    u32 W, H;
    f32 lo[2], hi[2], sx, sy;             // world -> raster pixels
    f32 zCut, bright = 1.15f;
    std::vector<f32> depth;
    std::vector<u32> colour;
};

void DrawTri(Raster& r, const MtVert* v, const Tex* tex) {
    f32 X[3], Y[3];
    f32 zmin = 1e30f;
    for (int i = 0; i < 3; i++) {
        X[i] = (v[i].p[0] - r.lo[0]) * r.sx;
        Y[i] = (r.hi[1] - v[i].p[1]) * r.sy;
        zmin = std::min(zmin, v[i].p[2]);
    }
    if (zmin > r.zCut) return;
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
            if (z > r.zCut) continue;
            const size_t at = (size_t)y * r.W + x;
            if (r.colour[at] && z <= r.depth[at]) continue;
            f32 c[4] = {1, 1, 1, 1};
            if (tex && tex->w) {
                const f32 u = w0 * v[0].uv[0] + w1 * v[1].uv[0] + w2 * v[2].uv[0];
                const f32 t = w0 * v[0].uv[1] + w1 * v[1].uv[1] + w2 * v[2].uv[1];
                int tx = (int)floorf(u * tex->w) % (int)tex->w, ty = (int)floorf(t * tex->h) % (int)tex->h;
                if (tx < 0) tx += tex->w;
                if (ty < 0) ty += tex->h;
                const u8* s = (const u8*)&tex->rgba[(size_t)ty * tex->w + tx];
                if (s[3] < 100) continue;                          // cut-out leaves, fences
                c[0] = s[0] / 255.0f; c[1] = s[1] / 255.0f; c[2] = s[2] / 255.0f;
            }
            // The vertex colour only where there is no texture (the level's materials use it in other ways).
            const u8* a = (const u8*)&v[0].rgba;
            const u8* b = (const u8*)&v[1].rgba;
            const u8* d = (const u8*)&v[2].rgba;
            u32 out = 0xFF000000u;
            for (int k = 0; k < 3; k++) {
                const f32 vc = tex && tex->w ? 1.0f : std::max(0.35f, (w0 * a[k] + w1 * b[k] + w2 * d[k]) / 255.0f);
                const f32 o = Clamp01(c[k] * vc * shade * r.bright);
                out |= (u32)(o * 255.0f + 0.5f) << (8 * k);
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
                it = texes.emplace(b.texture, std::move(t)).first;
            }
            tex = &it->second;
        }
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

void Work(PortTerrainAsk ask, std::vector<u8> file, u32 id) {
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
    if (sCancel.load() != id) { std::lock_guard<std::mutex> g(sLock); sBusy = false; return; }
    // Scaled down; alpha: how much of the pixel had geometry. The outer pixels stay empty (clamped edges show nothing).
    pic.rgba.assign((size_t)pic.w * pic.h, 0);
    pic.height.assign((size_t)pic.w * pic.h, -1e30f);
    for (u32 y = 1; y + 1 < pic.h; y++)
        for (u32 x = 1; x + 1 < pic.w; x++) {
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
           a.top == b.top && a.ceiling == b.ceiling && a.zoom == b.zoom && a.maxSize == b.maxSize && a.brightness == b.brightness;
}

}  // namespace

void PortTerrainRequest(const PortTerrainAsk* ask) {
    Take();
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
    std::thread(Work, *ask, std::move(file), id).detach();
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
            std::vector<u8> file;
            std::string from;
            if (MtReadGameFile(std::string("streams/") + a.level + ".sir", &file, &from)) {
                const u32 id = sCancel.load();
                Work(a, std::move(file), id);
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
