// PC port: the mod tool's model view (include/port/port_modtool.h, docs/concepts/mod-tools.md).
//
// Finding the meshes of a zone image: a batch (docs/loader.md, "Batches of mesh parts") holds at +0x18 the
// distance to its display list and at +0x24 the list's size; Sg_DrawRecordedMesh calls that list. Every list of the game
// starts with the CP writes of its vertex format and array addresses (as tools/mods/blackhole/build_mod.py writes
// one), so a list is read on its own. The array addresses are physical (0x1xxxxxxx); the zone's Wii address comes
// from the meshes: a mesh part {material, batch} (mesh +0x70) points at a batch, so the address that makes the most
// batch pointers land on batches is the zone's.
//
// The view draws the triangles with the first texture of each batch's material, lit from the camera, without the
// skeleton's matrices: a skinned part shows its pieces in their bones' spaces.
#ifdef _WIN32
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <math.h>
#include <string.h>
#include <algorithm>
#include <array>
#include <set>
#include <unordered_map>
#include <unordered_set>

#include "port/port_modtool.h"

#pragma comment(lib, "d3dcompiler.lib")

BOOL PortGxDecodeTexture(const u8* src, u32 w, u32 h, u32 fmt, const u8* tlut, u32 tlutFmt, u32* out);   // port_gfx_d3d11.cpp
u32  PortGxTextureBytes(u32 w, u32 h, u32 fmt);

namespace {

inline u32 Be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
inline u16 Be16(const u8* p) { return (u16)(p[0] << 8 | p[1]); }

u32 CompSize(u32 fmt) { return fmt == 0 || fmt == 1 ? 1 : fmt == 2 || fmt == 3 ? 2 : fmt == 4 ? 4 : 0; }
u32 ColorSize(u32 fmt) { static const u8 k[8] = {2, 3, 4, 2, 3, 4, 0, 0}; return k[fmt & 7]; }

f32 Comp(const u8* p, u32 fmt, u32 frac) {
    switch (fmt) {
        case 0: return (f32)p[0] / (f32)(1u << frac);
        case 1: return (f32)(s8)p[0] / (f32)(1u << frac);
        case 2: return (f32)Be16(p) / (f32)(1u << frac);
        case 3: return (f32)(s16)Be16(p) / (f32)(1u << frac);
        case 4: { u32 v = Be32(p); f32 f; memcpy(&f, &v, 4); return f; }
    }
    return 0;
}

u32 Color(const u8* p, u32 fmt) {   // RGBA8 in memory order (r lowest)
    auto rgba = [](u32 r, u32 g, u32 b, u32 a) { return r | g << 8 | b << 16 | a << 24; };
    switch (fmt) {
        case 0: { u32 c = Be16(p); u32 r = c >> 11, g = c >> 5 & 63, b = c & 31; return rgba(r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2, 255); }
        case 1: case 2: return rgba(p[0], p[1], p[2], 255);
        case 3: { u32 c = Be16(p); return rgba((c >> 12) * 17, (c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17); }
        case 4: { u32 c = (u32)p[0] << 16 | p[1] << 8 | p[2]; auto e = [](u32 v) { return v << 2 | v >> 4; };
                  return rgba(e(c >> 18), e(c >> 12 & 63), e(c >> 6 & 63), e(c & 63)); }
        case 5: return rgba(p[0], p[1], p[2], p[3]);
    }
    return 0xFFFFFFFFu;
}

struct Decoder {
    const u8* z;
    u32 size, base;
    u32 cp[256];
    const std::vector<MtLight>* lights = NULL;               // draws in these ranges go to lightOut[k]
    std::vector<std::vector<MtVert>>* lightOut = NULL;

    // The bytes of array `n`'s element `idx`, or NULL outside the zone.
    const u8* Elem(u32 n, u32 idx, u32 bytes) const {
        u32 addr = (cp[0xA0 + n] | 0x80000000u) - base;
        u64 at = (u64)addr + (u64)idx * cp[0xB0 + n];
        return at + bytes <= size ? z + at : NULL;
    }

    // One draw's vertices (TRUE) into tri-list form; FALSE when the list does not read as GX commands.
    bool Draw(u32 op, const u8*& p, const u8* end, std::vector<MtVert>* out, u32* skipped) {
        if (p + 2 > end) return false;
        u32 vat = op & 7, prim = op & 0xF8, count = Be16(p);
        p += 2;
        u32 lo = cp[0x50], hi = cp[0x60], a = cp[0x70 + vat], b = cp[0x80 + vat], c = cp[0x90 + vat];
        u32 posFmt = a >> 1 & 7, posCnt = a & 1 ? 3 : 2, posFrac = a >> 4 & 31;
        u32 nrmFmt = a >> 10 & 7, nbt = a >> 9 & 1, nrm3 = a >> 31;
        u32 c0Fmt = a >> 14 & 7, c1Fmt = a >> 18 & 7;
        u32 texCnt[8], texFmt[8], texFrac[8];
        texCnt[0] = a >> 21 & 1; texFmt[0] = a >> 22 & 7; texFrac[0] = a >> 25 & 31;
        texCnt[1] = b & 1; texFmt[1] = b >> 1 & 7; texFrac[1] = b >> 4 & 31;
        texCnt[2] = b >> 9 & 1; texFmt[2] = b >> 10 & 7; texFrac[2] = b >> 13 & 31;
        texCnt[3] = b >> 18 & 1; texFmt[3] = b >> 19 & 7; texFrac[3] = b >> 22 & 31;
        texCnt[4] = b >> 27 & 1; texFmt[4] = b >> 28 & 7; texFrac[4] = c & 31;
        texCnt[5] = c >> 5 & 1; texFmt[5] = c >> 6 & 7; texFrac[5] = c >> 9 & 31;
        texCnt[6] = c >> 14 & 1; texFmt[6] = c >> 15 & 7; texFrac[6] = c >> 18 & 31;
        texCnt[7] = c >> 23 & 1; texFmt[7] = c >> 24 & 7; texFrac[7] = c >> 27 & 31;
        u32 mPos = lo >> 9 & 3, mNrm = lo >> 11 & 3, mC0 = lo >> 13 & 3, mC1 = lo >> 15 & 3;
        std::vector<MtVert> v(count);
        for (u32 i = 0; i < count; i++) {
            MtVert& x = v[i];
            memset(&x, 0, sizeof(x));
            x.rgba = 0xFFFFFFFFu;
            x.n[1] = 1;
            u32 mtx = (lo & 1) + ((lo >> 1 & 1) + (lo >> 2 & 1) + (lo >> 3 & 1) + (lo >> 4 & 1) + (lo >> 5 & 1) + (lo >> 6 & 1) + (lo >> 7 & 1) + (lo >> 8 & 1));
            if (p + mtx > end) return false;
            p += mtx;                                        // matrix indices: the skeleton is not applied
            auto attr = [&](u32 mode, u32 n, u32 bytes, const u8** at) -> bool {
                *at = NULL;
                if (mode == 0) return true;
                if (mode == 1) { if (p + bytes > end) return false; *at = p; p += bytes; return true; }
                u32 isz = mode == 2 ? 1 : 2;
                if (p + isz > end) return false;
                u32 idx = isz == 1 ? p[0] : Be16(p);
                p += isz;
                *at = Elem(n, idx, bytes);
                return true;
            };
            const u8* q;
            if (!attr(mPos, 0, CompSize(posFmt) * posCnt, &q)) return false;
            if (q) for (u32 k = 0; k < posCnt; k++) x.p[k] = Comp(q + k * CompSize(posFmt), posFmt, posFrac);
            if (mNrm) {
                u32 nfr = nrmFmt == 1 ? 6 : nrmFmt == 3 ? 14 : 0, one = CompSize(nrmFmt) * 3;
                u32 bytes = one * (nbt ? 3 : 1);
                if (nbt && nrm3 && mNrm >= 2) {              // three indices, one per vector
                    for (int k = 0; k < 3; k++) { const u8* r; if (!attr(mNrm, 1, one, &r)) return false; if (k == 0) q = r; }
                } else if (!attr(mNrm, 1, bytes, &q)) return false;
                if (q) for (u32 k = 0; k < 3; k++) x.n[k] = Comp(q + k * CompSize(nrmFmt), nrmFmt, nfr);
            }
            if (!attr(mC0, 2, ColorSize(c0Fmt), &q)) return false;
            if (q) x.rgba = Color(q, c0Fmt);
            if (!attr(mC1, 3, ColorSize(c1Fmt), &q)) return false;
            for (u32 t = 0; t < 8; t++) {
                u32 mode = hi >> (2 * t) & 3, n = texCnt[t] ? 2 : 1;
                if (!attr(mode, 4 + t, CompSize(texFmt[t]) * n, &q)) return false;
                if (q && t == 0) for (u32 k = 0; k < n; k++) x.uv[k] = Comp(q + k * CompSize(texFmt[0]), texFmt[0], texFrac[0]);
            }
        }
        switch (prim) {
            case 0x80: for (u32 i = 0; i + 3 < count; i += 4) { const MtVert* q4 = &v[i]; out->insert(out->end(), {q4[0], q4[1], q4[2], q4[0], q4[2], q4[3]}); } break;
            case 0x90: for (u32 i = 0; i + 2 < count; i += 3) out->insert(out->end(), {v[i], v[i + 1], v[i + 2]}); break;
            case 0x98: for (u32 i = 0; i + 2 < count; i++) {
                           if (i & 1) out->insert(out->end(), {v[i + 1], v[i], v[i + 2]});
                           else out->insert(out->end(), {v[i], v[i + 1], v[i + 2]});
                       } break;
            case 0xA0: for (u32 i = 1; i + 1 < count; i++) out->insert(out->end(), {v[0], v[i], v[i + 1]}); break;
            default: (*skipped)++; break;                    // lines, line strips, points
        }
        return true;
    }

    bool List(u32 off, u32 bytes, std::vector<MtVert>* out, u32* skipped) {
        memset(cp, 0, sizeof(cp));
        const u8* p = z + off;
        const u8* end = p + bytes;
        while (p < end) {
            u32 op = *p++;
            if (op == 0x00 || op == 0x48) continue;                         // NOP, invalidate vertex cache
            if (op == 0x08) { if (p + 5 > end) return false; cp[p[0]] = Be32(p + 1); p += 5; continue; }
            if (op == 0x10) { if (p + 4 > end) return false; u32 n = Be16(p) + 1u; p += 4 + 4 * n; continue; }
            if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38 || op == 0x61) { p += 4; continue; }
            if (op == 0x40) { p += 8; continue; }
            if (op >= 0x80 && op < 0xC0) {
                u32 at = (u32)(p - 1 - z);
                std::vector<MtVert>* to = out;
                for (size_t k = 0; lights && k < lights->size(); k++)
                    if (at >= (*lights)[k].first && at < (*lights)[k].end) to = &(*lightOut)[k];
                if (!Draw(op, p, end, to, skipped)) return false;
                continue;
            }
            return false;
        }
        return true;
    }
};

bool LooksLikeList(const u8* z, u32 size, u32 l) {
    if (l + 24 > size) return false;
    for (int k = 0; k < 4; k++)
        if (z[l + k * 6] != 0x08 || (z[l + k * 6 + 1] >> 4) < 5 || (z[l + k * 6 + 1] >> 4) > 0xB) return false;
    return true;
}

}  // namespace

extern "C" {
const char* AnimSetName(s32 id);      // 0x8020E370: a body type's name ("sharedhead", ...)
const char* ReactionName(s32 id);     // 0x8020E310: an action's name ("Chomp", ...)
}

// A monster part's zone carries the part's animations (sets of other names, a level's characters, are skipped): an animation set {+0x00 names, +0x04 u16 counts, +0x0C the
// entries (0x44 bytes: +0x2C name hash, +0x34 the set, +0x38 index into the clip list), +0x10 the clip list, +0x1C
// how many clips}. A name is "<limb>_<animset>_<action>", or with the part it is worn with in front,
// "<limb>_<animset>_s_<limb>_<animset>_<action>" (ReactionBuildOne), lower case; the hash does not care about case.
static u32 NameHash(const char* s) {
    static u32 table[256];
    if (!table[1])
        for (u32 n = 0; n < 256; n++) {
            u32 c = n;
            for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[n] = c;
        }
    u32 c = ~0u;
    for (; *s; s++) c = table[(u8)(c ^ (u8)(*s >= 'a' && *s <= 'z' ? *s - 32 : *s))] ^ (c >> 8);
    return ~c;
}

static void AnimNames(std::unordered_map<u32, std::string>* wanted) {
    static const char* const kLimbs[5] = {"head", "legs", "leftarm", "rightarm", "torso"};
    std::vector<std::string> own, actions;
    for (const char* l : kLimbs)
        for (s32 i = 0; i < 21; i++) own.push_back(std::string(l) + "_" + AnimSetName(i));
    for (s32 i = 0; i < 146; i++) actions.push_back(ReactionName(i));
    actions.push_back("hanging");
    for (std::string& a : actions) for (char& c : a) if (c >= 'A' && c <= 'Z') c += 32;
    char name[160];
    for (size_t m = 0; m <= own.size(); m++)          // the last round: no main part in front
        for (const std::string& o : own)
            for (const std::string& a : actions) {
                if (m < own.size()) snprintf(name, sizeof(name), "%s_s_%s_%s", own[m].c_str(), o.c_str(), a.c_str());
                else snprintf(name, sizeof(name), "%s_%s", o.c_str(), a.c_str());
                auto it = wanted->find(NameHash(name));
                if (it != wanted->end() && it->second.empty()) it->second = name;
            }
}

static void ScanAnims(const u8* z, u32 size, MtZone* out) {
    const u32 base = out->base;
    auto in = [&](u32 addr, u64 bytes) { return addr >= base && (u64)(addr - base) + bytes <= size; };
    for (u32 s = 0; s + 0x20 <= size; s += 4) {
        const u32 n = Be32(z + s + 0x1C), counts = Be32(z + s + 4), defs = Be32(z + s + 0x0C), list = Be32(z + s + 0x10);
        if (n == 0 || n > 4096 || !in(counts, 2) || !in(defs, 0x44) || !in(list, (u64)n * 4) || Be32(z + defs - base + 0x34) != base + s) continue;
        const u32 total = Be16(z + counts - base);
        if (!in(defs, (u64)total * 0x44)) continue;
        std::unordered_map<u32, std::string> wanted;
        for (u32 i = 0; i < total; i++) wanted[Be32(z + defs - base + i * 0x44 + 0x2C)];
        AnimNames(&wanted);
        bool limbs = false;                 // a monster part's: names of the limbs' pattern (a level's characters have others)
        for (const auto& w : wanted) limbs = limbs || !w.second.empty();
        if (!limbs) continue;
        for (u32 i = 0; i < total; i++) {
            const u8* d = z + defs - base + i * 0x44;
            const u32 index = Be32(d + 0x38);
            if (index >= n) continue;
            const u32 clip = Be32(z + list - base + index * 4);
            if (!in(clip, 0x30)) continue;
            MtAnim a;
            a.name = wanted[Be32(d + 0x2C)];
            if (a.name.empty()) { char hex[16]; snprintf(hex, sizeof(hex), "#%08X", Be32(d + 0x2C)); a.name = hex; }
            a.clip = clip - base;
            u32 bits = Be32(z + a.clip + 0x20);
            memcpy(&a.length, &bits, 4);
            out->anims.push_back(a);
        }
        std::sort(out->anims.begin(), out->anims.end(), [](const MtAnim& a, const MtAnim& b) { return a.name < b.name; });
        return;
    }
}

// The models of a level zone's entities. An entity's scene object (+0x90) is of type 3 (+0x04) and names the entity
// (+0x48); it has +0x54 models at +0x58, of which +0x50 is the one the game moves. The entity starts at +0xC8, turned
// by +0xD4 (three angles, about x, then y, then z).
static void ScanEntities(const u8* z, u32 size, MtZone* out) {
    const u32 base = out->base;
    auto in = [&](u32 a, u32 n) { return !(a & 3) && a >= base && (u64)(a - base) + n <= size; };
    auto fl = [&](u32 o) { const u32 v = Be32(z + o); f32 f; memcpy(&f, &v, 4); return f; };
    std::set<std::array<int, 7>> spots;
    for (u32 e = 0; (u64)e + 0xE0 <= size; e += 4) {
        const u32 object = Be32(z + e + 0x90);
        if (!in(object, 0x60)) continue;
        const u8* o = z + (object - base);
        const u32 count = Be32(o + 0x54), now = Be32(o + 0x50), list = Be32(o + 0x58);
        if (Be32(o + 4) != 3 || Be32(o + 0x48) != base + e || !count || count > 64 || now >= count || !in(list, count * 4)) continue;
        const u32 item = Be32(z + (list - base) + now * 4);
        if (!in(item, 0xC4) || !in(Be32(z + (item - base) + 4), 0x30) || !in(Be32(z + (item - base) + 0x10), 0x70)) continue;
        MtEntityModel m = {base + e, object, item - base, {}, true};
        f32 at[6];
        bool sane = true;
        for (int k = 0; k < 6; k++) { at[k] = fl(e + 0xC8 + k * 4); sane = sane && at[k] > -1e5f && at[k] < 1e5f; }
        if (!sane) continue;
        const f32 a = cosf(at[3]), b = sinf(at[3]), c = cosf(at[4]), d = sinf(at[4]), g = cosf(at[5]), h = sinf(at[5]);
        const f32 r[9] = {c * g, c * h, -d, b * d * g - a * h, b * d * h + a * g, b * c, a * d * g + b * h, a * d * h - b * g, a * c};
        memcpy(m.m, r, sizeof(r));
        memcpy(m.m + 9, at, 3 * sizeof(f32));
        std::array<int, 7> spot;
        for (int k = 0; k < 6; k++) spot[k] = (int)floorf(at[k] * 50 + 0.5f);
        spot[6] = (int)(fl(Be32(z + (item - base) + 0x10) - base + 0x2C) * 50);
        m.shown = spots.insert(spot).second;
        out->entities.push_back(m);
    }
}

bool MtZoneScan(const u8* z, u32 size, MtZone* out, const std::vector<MtLight>* lights) {
    *out = MtZone();
    // Batches: a record whose +0x18 leads to a list of the zone and +0x24 is its size (32-byte multiples, as GX wants).
    std::unordered_map<u32, std::pair<u32, u32>> at;          // list -> batch, size
    for (u32 b = 0; b + 0x28 <= size; b += 4) {
        u32 d = Be32(z + b + 0x18), n = Be32(z + b + 0x24);
        if (!d || d >= size - b || ((b + d) & 31) || !n || (n & 31) || n > size - (b + d)) continue;
        if (!at.count(b + d) && LooksLikeList(z, size, b + d)) at[b + d] = {b, n};
    }
    if (at.empty()) { out->error = "no display list found"; return false; }
    // The zone's address: the one that makes mesh parts point at batches.
    std::unordered_map<u32, std::vector<u32>> words;           // pointer-looking word -> where it stands
    for (u32 p = 0; p + 4 <= size; p += 4) { u32 w = Be32(z + p); if (w >= 0x90000000u && w < 0x94000000u) words[w].push_back(p); }
    u32 first = at.begin()->first, arr = 0;
    for (u32 k = 0; k < 0x60 && first + k + 6 <= size; k += 6)
        if (z[first + k] == 0x08 && z[first + k + 1] == 0xA0) { arr = Be32(z + first + k + 2) | 0x80000000u; break; }
    // Candidates: a pointer word minus a batch's offset (for a few batches), with the first list's position array
    // inside the zone; the one that the most batches agree with wins.
    std::vector<u32> batchOffs;
    for (auto& kv : at) batchOffs.push_back(kv.second.first);
    std::sort(batchOffs.begin(), batchOffs.end());
    std::unordered_set<u32> cands;
    for (size_t i = 0; i < batchOffs.size() && i < 4; i++)
        for (auto& kv : words) {
            u32 c = kv.first - batchOffs[i];
            if (arr && c <= arr && arr - c < size && !(c & 0x1F)) cands.insert(c);
        }
    int best = -1;
    for (u32 c : cands) {
        int score = 0;
        for (size_t i = 0; i < batchOffs.size() && i < 256; i++) {
            auto it = words.find(c + batchOffs[i]);
            if (it == words.end()) continue;
            score++;
            for (u32 p : it->second) {                       // a mesh part {material, batch}: the material is marked 0x53
                u32 m = p >= 4 ? Be32(z + p - 4) - c : ~0u;
                if (m + 4 <= size && Be32(z + m) == 0x53) { score += 2; break; }
            }
        }
        if (score > best || (score == best && c < out->base)) { best = score; out->base = c; }
    }
    if (best <= 0) { out->error = "the zone's address was not found (no mesh points at a batch)"; return false; }
    // Materials: the word before a batch pointer in a mesh's part list.
    std::unordered_map<u32, u32> material;                     // batch -> material
    std::vector<u32> partAt;                                    // where a mesh part {material, batch} stands
    for (u32 p = 4; p + 4 <= size; p += 4) {
        u32 w = Be32(z + p) - out->base, m = Be32(z + p - 4) - out->base;
        if (w < size && m + 0x40 <= size && Be32(z + m) == 0x53 && at.count(w + Be32(z + w + 0x18))) { material[w] = m; partAt.push_back(p - 4); }
    }
    Decoder dec;
    dec.z = z; dec.size = size; dec.base = out->base;
    std::vector<std::vector<MtVert>> lightVerts(lights ? lights->size() : 0);
    dec.lights = lights;
    dec.lightOut = &lightVerts;
    std::vector<std::pair<u32, std::pair<u32, u32>>> lists(at.begin(), at.end());
    std::sort(lists.begin(), lists.end());
    for (auto& kv : lists) {
        MtBatch b = {};
        b.list = kv.first; b.batch = kv.second.first; b.size = kv.second.second;
        auto m = material.find(b.batch);
        b.material = m != material.end() ? m->second : ~0u;
        b.texture = ~0u;
        if (b.material != ~0u) {
            u32 t = Be32(z + b.material + 0x1C) - out->base;
            if (t + 0x24 <= size) b.texture = t;
        }
        b.light = -1;
        b.first = (u32)out->verts.size();
        for (auto& lv : lightVerts) lv.clear();
        if (!dec.List(b.list, b.size, &out->verts, &b.skipped)) out->verts.resize(b.first);   // not a list after all
        b.count = (u32)out->verts.size() - b.first;
        if (!b.count) continue;
        out->batches.push_back(b);
        u32 parent = (u32)out->batches.size() - 1;
        for (size_t k = 0; k < lightVerts.size(); k++) {       // its draws of light, as batches of their own
            if (lightVerts[k].empty()) continue;
            MtBatch l = b;
            l.light = (int)k;
            l.parent = parent;
            l.texture = ~0u;                                    // `texture` is where the pixels lie: find the header that has them
            for (u32 q = 0x1C; q + 8 <= size && l.texture == ~0u; q += 4)
                if (Be32(z + q) == out->base + (*lights)[k].texture && Be16(z + q - 0x1C + 8) && Be16(z + q - 0x1C + 8) <= 4096) l.texture = q - 0x1C;
            l.first = (u32)out->verts.size();
            out->verts.insert(out->verts.end(), lightVerts[k].begin(), lightVerts[k].end());
            l.count = (u32)lightVerts[k].size();
            out->batches.push_back(l);
        }
    }
    if (out->batches.empty()) { out->error = "no display list could be read"; return false; }
    if (lights) for (const MtLight& l : *lights) out->lightScroll.push_back({l.scroll[0], l.scroll[1]});
    // Scene items: an item points at its mesh (+0x10) and its matrix (+0x04: nine floats of rotation and scale, then
    // the position; Sg_QueueModel); the mesh lists its parts {material, batch} (+0x6C count, +0x70) and a scale (+0x54).
    std::unordered_map<u32, size_t> batchIndex;
    for (size_t i = 0; i < out->batches.size(); i++) if (out->batches[i].light < 0) batchIndex[out->batches[i].batch] = i;
    std::unordered_set<u32> meshes;
    for (u32 e : partAt)
        for (u32 i = 0; i < 64 && e >= 0x70 + 8 * i; i++) {
            u32 m = e - 0x70 - 8 * i, n = Be32(z + m + 0x6C);
            if (n <= i || n > 256 || m + 0x70 + 8 * n > size) continue;
            bool all = true;
            for (u32 k = 0; k < n && all; k++) all = batchIndex.count(Be32(z + m + 0x74 + 8 * k) - out->base) != 0;
            if (all) { meshes.insert(m); break; }
        }
    for (u32 m : meshes) { out->meshAt.push_back(m); out->meshPlaced.push_back(false); }
    std::sort(out->meshAt.begin(), out->meshAt.end());
    std::vector<std::pair<u32, u32>> meshSpans, listSpans;        // first and last byte + 1 of the meshes and display lists, sorted
    for (u32 m : out->meshAt) meshSpans.push_back({m, m + 0x70 + 8 * Be32(z + m + 0x6C)});
    for (const MtBatch& b : out->batches) if (b.light < 0) listSpans.push_back({b.list, b.list + b.size});
    std::sort(listSpans.begin(), listSpans.end());
    auto inside = [](const std::vector<std::pair<u32, u32>>& spans, u32 at, u32 n) {
        auto next = std::lower_bound(spans.begin(), spans.end(), std::make_pair(at + n, 0u));   // the first that begins behind it
        return next != spans.begin() && (next - 1)->second > at;
    };
    u32 local = (u32)out->verts.size();
    if (!lights) ScanEntities(z, size, out);
    std::unordered_map<u32, const MtEntityModel*> ofEntity;
    for (const MtEntityModel& e : out->entities) ofEntity[e.item] = &e;
    std::vector<bool> placed(out->batches.size(), false);
    for (u32 q = 0x10; q + 4 <= size; q += 4) {
        u32 m = Be32(z + q) - out->base;
        if (!meshes.count(m)) continue;
        u32 item = q - 0x10, mtx = Be32(z + item + 4) - out->base;
        if (mtx + 48 > size) continue;
        // Any word of the file can happen to be a mesh's address: two in a display list of graveyard_level are. No item
        // lies in a display list or a mesh, and none has its matrix inside a mesh.
        if (inside(listSpans, item, 0xC4) || inside(meshSpans, mtx, 48) || inside(meshSpans, item, 0xC4)) continue;
        f32 r[12];
        for (int k = 0; k < 12; k++) { u32 v = Be32(z + mtx + 4 * k); memcpy(&r[k], &v, 4); }
        f32 scale;
        { u32 v = Be32(z + m + 0x54); memcpy(&scale, &v, 4); }
        if (!(scale > 0 && scale < 1000)) scale = 1;
        bool sane = true;
        for (f32 x : r) sane = sane && x == x && x > -1e6f && x < 1e6f;
        if (!sane) continue;
        auto entity = ofEntity.find(item);
        f32 file[12];
        memcpy(file, r, sizeof(file));
        if (entity != ofEntity.end()) memcpy(r, entity->second->m, sizeof(r));
        u32 n = Be32(z + m + 0x6C);
        const size_t firstVert = out->verts.size();
        for (u32 k = 0; k < n; k++) {
            size_t bi = batchIndex[Be32(z + m + 0x74 + 8 * k) - out->base];
            const MtBatch& b = out->batches[bi];
            MtDraw dr = {(u32)bi, (u32)out->verts.size(), b.count};
            for (u32 j = b.first; j < b.first + b.count; j++) {
                MtVert v = out->verts[j];
                f32 x = v.p[0] * scale, y = v.p[1] * scale, zz = v.p[2] * scale;
                v.p[0] = x * r[0] + y * r[3] + zz * r[6] + r[9];
                v.p[1] = x * r[1] + y * r[4] + zz * r[7] + r[10];
                v.p[2] = x * r[2] + y * r[5] + zz * r[8] + r[11];
                f32 nx = v.n[0], ny = v.n[1], nz = v.n[2];
                v.n[0] = nx * r[0] + ny * r[3] + nz * r[6];
                v.n[1] = nx * r[1] + ny * r[4] + nz * r[7];
                v.n[2] = nx * r[2] + ny * r[5] + nz * r[8];
                out->verts.push_back(v);
            }
            out->draws.push_back(dr);
            placed[bi] = true;
            for (size_t li = bi + 1; li < out->batches.size() && out->batches[li].light >= 0 && out->batches[li].parent == bi; li++) {
                const MtBatch& lb = out->batches[li];
                MtDraw ld = {(u32)li, (u32)out->verts.size(), lb.count};
                for (u32 j = lb.first; j < lb.first + lb.count; j++) {
                    MtVert v = out->verts[j];
                    f32 x = v.p[0] * scale, y = v.p[1] * scale, zz = v.p[2] * scale;
                    v.p[0] = x * r[0] + y * r[3] + zz * r[6] + r[9];
                    v.p[1] = x * r[1] + y * r[4] + zz * r[7] + r[10];
                    v.p[2] = x * r[2] + y * r[5] + zz * r[8] + r[11];
                    out->verts.push_back(v);
                }
                out->draws.push_back(ld);
                placed[li] = true;
            }
        }
        out->items++;
        out->itemAt.push_back(item);
        f32 box[6] = {1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
        for (size_t j = firstVert; j < out->verts.size(); j++)
            for (int k = 0; k < 3; k++) {
                f32 c = out->verts[j].p[k];
                if (entity != ofEntity.end()) {               // the level editor edits the matrix of the file: the box is where that puts it
                    c = file[9 + k];
                    for (int i = 0; i < 3; i++)
                        for (int n2 = 0; n2 < 3; n2++) c += (out->verts[j].p[n2] - r[9 + n2]) * r[i * 3 + n2] * file[i * 3 + k];
                }
                if (c < box[k]) box[k] = c;
                if (c > box[k + 3]) box[k + 3] = c;
            }
        out->itemBox.insert(out->itemBox.end(), box, box + 6);
        for (size_t k = 0; k < out->meshAt.size(); k++) if (out->meshAt[k] == m) out->meshPlaced[k] = true;
    }
    ScanAnims(z, size, out);
    // Not placed by an item with a matrix (most of a level: its items have none and stand at the origin): in its mesh's scale.
    std::vector<f32> scales(out->batches.size(), 1.0f);
    for (u32 m : out->meshAt) {
        f32 scale;
        { u32 v = Be32(z + m + 0x54); memcpy(&scale, &v, 4); }
        if (scale > 0 && scale < 1000)
            for (u32 k = 0, n = Be32(z + m + 0x6C); k < n; k++) scales[batchIndex[Be32(z + m + 0x74 + 8 * k) - out->base]] = scale;
    }
    for (size_t i = 0; i < out->batches.size(); i++) {
        if (placed[i]) continue;
        const MtBatch& b = out->batches[i];
        const f32 scale = b.light >= 0 ? scales[b.parent] : scales[i];
        MtDraw dr = {(u32)i, b.first, b.count};
        if (scale != 1.0f) {
            dr.first = (u32)out->verts.size();
            for (u32 j = b.first; j < b.first + b.count; j++) {
                MtVert v = out->verts[j];
                for (f32& c : v.p) c *= scale;
                out->verts.push_back(v);
            }
        }
        out->draws.push_back(dr);
    }
    std::stable_sort(out->draws.begin(), out->draws.end(), [&](const MtDraw& a, const MtDraw& b) {
        return (out->batches[a.batch].light >= 0 ? 1 : 0) < (out->batches[b.batch].light >= 0 ? 1 : 0); });   // light after the solid things
    (void)local;
    for (int k = 0; k < 3; k++) { out->lo[k] = 1e30f; out->hi[k] = -1e30f; }
    for (const MtDraw& dr : out->draws)
        for (u32 j = dr.first; j < dr.first + dr.count; j++) {
            const MtVert& v = out->verts[j];
        for (int k = 0; k < 3; k++) { if (v.p[k] < out->lo[k]) out->lo[k] = v.p[k]; if (v.p[k] > out->hi[k]) out->hi[k] = v.p[k]; }
        }
    return true;
}

bool MtBatchTexture(const u8* z, u32 size, const MtZone& zn, const MtBatch& b, std::vector<u32>* rgba, u32* w, u32* h) {
    return MtTextureAt(z, size, zn.base, b.texture, rgba, w, h);
}

bool MtTextureAt(const u8* z, u32 size, u32 base, u32 texture, std::vector<u32>* rgba, u32* w, u32* h) {
    if (texture == ~0u || texture + 0x24 > size) return false;
    const u8* t = z + texture;                                  // a texture header (docs/loader.md, SirTexture)
    u32 tw = Be16(t + 8), th = Be16(t + 10), fmt = t[0x14], tl = t[0x15] & 3;
    u32 data = Be32(t + 0x1C) - base, pal = Be32(t + 0x20);
    struct { u32 base; } zn = {base};
    u32 bytes = PortGxTextureBytes(tw, th, fmt);
    if (!tw || !th || tw > 4096 || th > 4096 || data >= size || bytes > size - data) return false;
    const u8* tlut = NULL;
    std::vector<u8> padded;
    if (fmt == 8 || fmt == 9 || fmt == 10) {
        u32 po = pal - zn.base, pb = fmt == 8 ? 32 : fmt == 9 ? 512 : 0x8000;
        if (!pal || po >= size) return false;
        padded.assign(z + po, z + po + (pb < size - po ? pb : size - po));
        padded.resize(pb, 0);
        tlut = padded.data();
    }
    rgba->assign((size_t)tw * th, 0);
    if (!PortGxDecodeTexture(z + data, tw, th, fmt, tlut, tl, rgba->data())) return false;
    *w = tw; *h = th;
    return true;
}

// ---------------------------------------------------------------------------------------- view
struct MtView {
    ID3D11Device* dev = NULL;
    ID3D11VertexShader* vs = NULL;
    ID3D11PixelShader* ps = NULL;
    ID3D11InputLayout* layout = NULL;
    ID3D11Buffer* cb = NULL;
    ID3D11Buffer* vb = NULL;
    u32 vbCount = 0;
    const void* vbKey = NULL;
    int vbOnly = -2;
    ID3D11RasterizerState* solid = NULL;
    ID3D11RasterizerState* wire = NULL;
    ID3D11DepthStencilState* depth = NULL;
    ID3D11DepthStencilState* depthTest = NULL;              // light: tested, not written
    ID3D11BlendState* add = NULL;
    ID3D11SamplerState* sampler = NULL;
    ID3D11Texture2D* color = NULL;
    ID3D11RenderTargetView* rtv = NULL;
    ID3D11ShaderResourceView* out = NULL;
    ID3D11Texture2D* ztex = NULL;
    ID3D11DepthStencilView* dsv = NULL;
    u32 w = 0, h = 0;
    ID3D11ShaderResourceView* white = NULL;
    ID3D11Texture2D* upTex = NULL;                         // the game view's picture (MtViewUpload)
    ID3D11ShaderResourceView* upSrv = NULL;
    u32 upW = 0, upH = 0;
    std::unordered_map<u32, ID3D11ShaderResourceView*> textures;   // texture offset -> picture (for vbKey)
};

namespace {

const char* kShader = R"(
cbuffer C : register(b0) { row_major float4x4 mvp; float4 eye; float4 flags; float4 uvOff; };
Texture2D tex : register(t0);
SamplerState smp : register(s0);
struct VI { float3 p : POSITION; float3 n : NORMAL; float2 uv : TEXCOORD; float4 c : COLOR; };
struct VO { float4 p : SV_Position; float3 n : NORMAL; float2 uv : TEXCOORD; float4 c : COLOR; float3 w : POS; };
VO vs(VI i) { VO o; o.p = mul(float4(i.p, 1), mvp); o.n = i.n; o.uv = i.uv + uvOff.xy; o.c = i.c; o.w = i.p; return o; }
float4 ps(VO i) : SV_Target {
    float3 l = normalize(eye.xyz - i.w);
    float lit = 0.35 + 0.65 * abs(dot(normalize(i.n), l));
    float4 t = flags.x > 0.5 ? tex.Sample(smp, i.uv) : float4(1, 1, 1, 1);
    if (flags.y > 0.5) return float4(0.9, 0.9, 0.95, 1);
    if (flags.z > 0.5) return float4(t.rgb * i.c.rgb * 2, 1);    // light: picture x vertex colour x 2, added
    return float4(t.rgb * i.c.rgb * lit, 1);
}
)";

struct Consts { f32 mvp[16]; f32 eye[4]; f32 flags[4]; f32 uvOff[4]; };

void Release(IUnknown* p) { if (p) p->Release(); }

void Mul(const f32* a, const f32* b, f32* o) {   // row vectors: o = a * b
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) {
        f32 s = 0;
        for (int k = 0; k < 4; k++) s += a[r * 4 + k] * b[k * 4 + c];
        o[r * 4 + c] = s;
    }
}

}  // namespace

// The orbit camera: around the middle of the box of what is shown (the whole zone as its items place it, or one batch).
void MtOrbit(const MtZone& zn, int only, const MtCamera& cam, f32* eye, f32* mid, f32* nearZ, f32* farZ) {
    f32 lo[3], hi[3];
    for (int k = 0; k < 3; k++) { lo[k] = 1e30f; hi[k] = -1e30f; }
    std::vector<MtDraw> what;
    if (only >= 0 && only < (int)zn.batches.size()) what.push_back(MtDraw{(u32)only, zn.batches[only].first, zn.batches[only].count});
    else what = zn.draws;
    for (const MtDraw& b : what)
        for (u32 j = b.first; j < b.first + b.count; j++)
            for (int k = 0; k < 3; k++) { f32 c = zn.verts[j].p[k]; if (c < lo[k]) lo[k] = c; if (c > hi[k]) hi[k] = c; }
    f32 r = 0;
    for (int k = 0; k < 3; k++) { mid[k] = (lo[k] + hi[k]) * 0.5f; r += (hi[k] - lo[k]) * (hi[k] - lo[k]); }
    r = sqrtf(r) * 0.5f;
    if (!(r >= 1e-4f)) { r = 1; mid[0] = mid[1] = mid[2] = 0; }
    const f32 whole = r;
    if (cam.pivotRadius > 0) { r = cam.pivotRadius; for (int k = 0; k < 3; k++) mid[k] = cam.pivot[k]; }
    f32 d = r * cam.dist;
    const f32 side = d * cosf(cam.pitch) * sinf(cam.yaw), front = d * cosf(cam.pitch) * cosf(cam.yaw), high = d * sinf(cam.pitch);
    eye[0] = mid[0] + side;
    eye[1] = mid[1] + (cam.zUp ? -front : high);
    eye[2] = mid[2] + (cam.zUp ? high : front);
    *nearZ = d - r * 1.5f > r * 0.01f ? d - r * 1.5f : r * 0.01f;
    *farZ = d + (cam.pivotRadius > 0 ? whole * 3.0f : r * 1.5f);
    if (cam.pivotRadius > 0) *nearZ = r * 0.05f < 0.15f ? r * 0.05f : 0.15f;
}

void MtOrbitAxes(const MtCamera& cam, const f32* eye, const f32* mid, f32* right, f32* up, f32* back) {
    for (int k = 0; k < 3; k++) back[k] = eye[k] - mid[k];
    f32 l = sqrtf(back[0] * back[0] + back[1] * back[1] + back[2] * back[2]);
    for (int k = 0; k < 3; k++) back[k] /= l;
    right[0] = cam.zUp ? -back[1] : back[2];                    // the world's up x back
    right[1] = cam.zUp ? back[0] : 0;
    right[2] = cam.zUp ? 0 : -back[0];
    l = sqrtf(right[0] * right[0] + right[1] * right[1] + right[2] * right[2]);
    if (l < 1e-6f) { right[0] = 1; right[1] = right[2] = 0; l = 1; }
    for (int k = 0; k < 3; k++) right[k] /= l;
    for (int k = 0; k < 3; k++) up[k] = back[(k + 1) % 3] * right[(k + 2) % 3] - back[(k + 2) % 3] * right[(k + 1) % 3];
}

void MtLookFrom(MtCamera* cam, const f32* eye, const f32* target) {
    f32 dir[3];
    for (int k = 0; k < 3; k++) dir[k] = target[k] - eye[k];
    const f32 l = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    if (!(l > 1e-3f)) return;
    const f32 d = l < 2 ? 2 : l > 12 ? 12 : l;
    for (int k = 0; k < 3; k++) { dir[k] /= l; cam->pivot[k] = eye[k] + dir[k] * d; }
    cam->pivotRadius = d;
    cam->dist = 1;
    cam->pitch = asinf(-dir[cam->zUp ? 2 : 1]);
    cam->yaw = atan2f(-dir[0], cam->zUp ? dir[1] : -dir[2]);
    cam->pitch = cam->pitch > 1.5f ? 1.5f : cam->pitch < -1.5f ? -1.5f : cam->pitch;
}

MtSight::MtSight(const MtZone& z) : zone(z) {
    for (const MtDraw& d : z.draws) {
        f32 b[6] = {1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
        for (u32 j = d.first; j < d.first + d.count; j++)
            for (int k = 0; k < 3; k++) {
                const f32 c = z.verts[j].p[k];
                if (c < b[k]) b[k] = c;
                if (c > b[k + 3]) b[k + 3] = c;
            }
        boxes.insert(boxes.end(), b, b + 6);
    }
}

f32 MtSight::Hit(const f32* from, const f32* dir, f32 reach, int* draw) const {
    f32 best = reach;
    bool hit = false;
    for (size_t i = 0; i < zone.draws.size(); i++) {
        const f32* b = &boxes[i * 6];
        f32 in = 0, out = best;
        for (int k = 0; k < 3 && in <= out; k++) {
            if (fabsf(dir[k]) < 1e-6f) { if (from[k] < b[k] || from[k] > b[k + 3]) out = -1; continue; }
            f32 a = (b[k] - from[k]) / dir[k], c = (b[k + 3] - from[k]) / dir[k];
            if (a > c) std::swap(a, c);
            if (a > in) in = a;
            if (c < out) out = c;
        }
        if (in > out) continue;
        const MtDraw& d = zone.draws[i];
        for (u32 j = d.first; j + 2 < d.first + d.count; j += 3) {   // Moeller-Trumbore
            const f32 *p = zone.verts[j].p, *q = zone.verts[j + 1].p, *r = zone.verts[j + 2].p;
            const f32 e[3] = {q[0] - p[0], q[1] - p[1], q[2] - p[2]}, g[3] = {r[0] - p[0], r[1] - p[1], r[2] - p[2]};
            const f32 h[3] = {dir[1] * g[2] - dir[2] * g[1], dir[2] * g[0] - dir[0] * g[2], dir[0] * g[1] - dir[1] * g[0]};
            const f32 det = e[0] * h[0] + e[1] * h[1] + e[2] * h[2];
            if (det < 1e-9f) continue;                              // from behind (a front runs counterclockwise here), or along it
            const f32 s[3] = {from[0] - p[0], from[1] - p[1], from[2] - p[2]};
            const f32 u = (s[0] * h[0] + s[1] * h[1] + s[2] * h[2]) / det;
            if (u < 0 || u > 1) continue;
            const f32 o[3] = {s[1] * e[2] - s[2] * e[1], s[2] * e[0] - s[0] * e[2], s[0] * e[1] - s[1] * e[0]};
            const f32 v = (dir[0] * o[0] + dir[1] * o[1] + dir[2] * o[2]) / det;
            if (v < 0 || u + v > 1) continue;
            const f32 t = (g[0] * o[0] + g[1] * o[1] + g[2] * o[2]) / det;
            if (!(t > 0 && t < best)) continue;
            best = t;
            hit = true;
            if (draw) *draw = (int)i;
        }
    }
    return hit ? best : -1;
}

int MtSight::Score(const f32* eye, const f32* target, f32 reach, bool fine, f32* filled) const {
    MtCamera cam;
    cam.zUp = true;
    f32 right[3], up[3], back[3];
    std::unordered_set<int> seen;
    MtOrbitAxes(cam, eye, target, right, up, back);
    const int across = fine ? 16 : 10, down = fine ? 9 : 6;
    int hits = 0;
    for (int y = 0; y < down; y++)
        for (int x = 0; x < across; x++) {
            const f32 sx = ((x + 0.5f) / across * 2 - 1) * 0.72f, sy = ((y + 0.5f) / down * 2 - 1) * 0.42f;
            f32 dir[3];
            for (int k = 0; k < 3; k++) dir[k] = -back[k] + right[k] * sx + up[k] * sy;
            const f32 l = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            for (f32& c : dir) c /= l;
            int draw = -1;
            if (Hit(eye, dir, reach, &draw) > 2) { seen.insert(draw); hits++; }
        }
    *filled = (f32)hits / (across * down);
    return (int)seen.size();
}

ID3D11ShaderResourceView* MtViewUpload(MtView* v, ID3D11DeviceContext* ctx, const u32* rgba, u32 w, u32 h) {
    if (!v || !w || !h) return NULL;
    if (v->upW != w || v->upH != h) {
        Release(v->upSrv); Release(v->upTex); v->upSrv = NULL; v->upTex = NULL;
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(v->dev->CreateTexture2D(&td, NULL, &v->upTex))) return NULL;
        v->dev->CreateShaderResourceView(v->upTex, NULL, &v->upSrv);
        v->upW = w; v->upH = h;
    }
    ctx->UpdateSubresource(v->upTex, 0, NULL, rgba, w * 4, 0);
    return v->upSrv;
}

MtView* MtViewCreate(ID3D11Device* dev) {
    MtView* v = new MtView;
    v->dev = dev;
    ID3DBlob* code = NULL;
    ID3DBlob* err = NULL;
    if (SUCCEEDED(D3DCompile(kShader, strlen(kShader), NULL, NULL, NULL, "vs", "vs_4_0", 0, 0, &code, &err))) {
        dev->CreateVertexShader(code->GetBufferPointer(), code->GetBufferSize(), NULL, &v->vs);
        D3D11_INPUT_ELEMENT_DESC el[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        dev->CreateInputLayout(el, 4, code->GetBufferPointer(), code->GetBufferSize(), &v->layout);
        code->Release();
    }
    Release(err); err = NULL;
    if (SUCCEEDED(D3DCompile(kShader, strlen(kShader), NULL, NULL, NULL, "ps", "ps_4_0", 0, 0, &code, &err))) {
        dev->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), NULL, &v->ps);
        code->Release();
    }
    Release(err);
    D3D11_BUFFER_DESC bd = {};
    bd.ByteWidth = sizeof(Consts); bd.Usage = D3D11_USAGE_DYNAMIC; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER; bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    dev->CreateBuffer(&bd, NULL, &v->cb);
    D3D11_RASTERIZER_DESC rd = {};
    rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE;
    dev->CreateRasterizerState(&rd, &v->solid);
    rd.FillMode = D3D11_FILL_WIREFRAME;
    dev->CreateRasterizerState(&rd, &v->wire);
    D3D11_DEPTH_STENCIL_DESC dd = {};
    dd.DepthEnable = TRUE; dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; dd.DepthFunc = D3D11_COMPARISON_LESS;
    dev->CreateDepthStencilState(&dd, &v->depth);
    dd.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    dev->CreateDepthStencilState(&dd, &v->depthTest);
    D3D11_BLEND_DESC bl = {};
    bl.RenderTarget[0].BlendEnable = TRUE;
    bl.RenderTarget[0].SrcBlend = bl.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    bl.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    bl.RenderTarget[0].SrcBlendAlpha = bl.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
    bl.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    bl.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    dev->CreateBlendState(&bl, &v->add);
    D3D11_SAMPLER_DESC sd = {};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP; sd.MaxLOD = D3D11_FLOAT32_MAX;
    dev->CreateSamplerState(&sd, &v->sampler);
    return v;
}

static void DropTarget(MtView* v) {
    Release(v->out); Release(v->rtv); Release(v->color); Release(v->dsv); Release(v->ztex);
    v->out = NULL; v->rtv = NULL; v->color = NULL; v->dsv = NULL; v->ztex = NULL;
    v->w = v->h = 0;
}

static void DropTextures(MtView* v) {
    for (auto& kv : v->textures) Release(kv.second);
    v->textures.clear();
}

void MtViewDestroy(MtView* v) {
    if (!v) return;
    DropTarget(v);
    DropTextures(v);
    Release(v->vs); Release(v->ps); Release(v->layout); Release(v->cb); Release(v->vb);
    Release(v->upSrv); Release(v->upTex);
    Release(v->solid); Release(v->wire); Release(v->depth); Release(v->depthTest); Release(v->add); Release(v->sampler);
    delete v;
}

static ID3D11ShaderResourceView* Picture(MtView* v, const u8* z, u32 size, const MtZone& zn, const MtBatch& b) {
    auto it = v->textures.find(b.texture);
    if (it != v->textures.end()) return it->second;
    std::vector<u32> rgba;
    u32 w, h;
    ID3D11ShaderResourceView* srv = NULL;
    if (MtBatchTexture(z, size, zn, b, &rgba, &w, &h)) {
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_IMMUTABLE; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sd = {rgba.data(), w * 4, 0};
        ID3D11Texture2D* t = NULL;
        if (SUCCEEDED(v->dev->CreateTexture2D(&td, &sd, &t))) { v->dev->CreateShaderResourceView(t, NULL, &srv); t->Release(); }
    }
    v->textures[b.texture] = srv;
    return srv;
}

void MtViewForget(MtView* v) { if (v) v->vbKey = NULL; }

ID3D11ShaderResourceView* MtViewDraw(MtView* v, ID3D11DeviceContext* ctx, const void* key, const u8* z, u32 size, const MtZone& zn,
                                     int only, u32 w, u32 h, const MtCamera& cam) {
    if (!v || !v->vs || !v->ps || !v->layout || zn.verts.empty() || !w || !h) return NULL;
    if (v->w != w || v->h != h) {
        DropTarget(v);
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1;
        td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(v->dev->CreateTexture2D(&td, NULL, &v->color))) return NULL;
        v->dev->CreateRenderTargetView(v->color, NULL, &v->rtv);
        v->dev->CreateShaderResourceView(v->color, NULL, &v->out);
        td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(v->dev->CreateTexture2D(&td, NULL, &v->ztex))) return NULL;
        v->dev->CreateDepthStencilView(v->ztex, NULL, &v->dsv);
        v->w = w; v->h = h;
    }
    if (v->vbKey != key) { DropTextures(v); v->vbOnly = -2; }
    if (v->vbKey != key || v->vbOnly != only) {          // the triangles of the zone, once
        Release(v->vb); v->vb = NULL;
        D3D11_BUFFER_DESC bd = {};
        bd.ByteWidth = (UINT)(zn.verts.size() * sizeof(MtVert)); bd.Usage = D3D11_USAGE_IMMUTABLE; bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        D3D11_SUBRESOURCE_DATA sd = {zn.verts.data(), 0, 0};
        if (FAILED(v->dev->CreateBuffer(&bd, &sd, &v->vb))) return NULL;
        v->vbKey = key;
        v->vbOnly = only;
    }
    std::vector<MtDraw> what;
    if (only >= 0 && only < (int)zn.batches.size()) what.push_back(MtDraw{(u32)only, zn.batches[only].first, zn.batches[only].count});
    else what = zn.draws;
    f32 eye[3], mid[3], n, f;
    MtOrbit(zn, only, cam, eye, mid, &n, &f);
    f32 xs[3], ys[3], fz[3];                             // mirrored: x to the left, z into the picture
    MtOrbitAxes(cam, eye, mid, xs, ys, fz);
    for (int k = 0; k < 3; k++) { xs[k] = -xs[k]; fz[k] = -fz[k]; }
    f32 view[16] = {xs[0], ys[0], fz[0], 0, xs[1], ys[1], fz[1], 0, xs[2], ys[2], fz[2], 0,
                    -(xs[0] * eye[0] + xs[1] * eye[1] + xs[2] * eye[2]), -(ys[0] * eye[0] + ys[1] * eye[1] + ys[2] * eye[2]),
                    -(fz[0] * eye[0] + fz[1] * eye[1] + fz[2] * eye[2]), 1};
    f32 t = 1.0f / tanf(0.4f), a = (f32)w / h;
    f32 proj[16] = {t / a, 0, 0, 0, 0, t, 0, 0, 0, 0, f / (f - n), 1, 0, 0, -n * f / (f - n), 0};
    Consts c = {};
    Mul(view, proj, c.mvp);
    for (int k = 0; k < 3; k++) c.eye[k] = eye[k];
    D3D11_MAPPED_SUBRESOURCE ms;
    f32 clear[4] = {0.11f, 0.12f, 0.14f, 1};
    ctx->ClearRenderTargetView(v->rtv, clear);
    ctx->ClearDepthStencilView(v->dsv, D3D11_CLEAR_DEPTH, 1.0f, 0);
    ctx->OMSetRenderTargets(1, &v->rtv, v->dsv);
    D3D11_VIEWPORT vp = {0, 0, (f32)w, (f32)h, 0, 1};
    ctx->RSSetViewports(1, &vp);
    ctx->RSSetState(cam.wire ? v->wire : v->solid);
    ctx->OMSetDepthStencilState(v->depth, 0);
    ctx->OMSetBlendState(NULL, NULL, 0xFFFFFFFFu);
    ctx->IASetInputLayout(v->layout);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    UINT stride = sizeof(MtVert), off = 0;
    ctx->IASetVertexBuffers(0, 1, &v->vb, &stride, &off);
    ctx->VSSetShader(v->vs, NULL, 0);
    ctx->PSSetShader(v->ps, NULL, 0);
    ctx->VSSetConstantBuffers(0, 1, &v->cb);
    ctx->PSSetConstantBuffers(0, 1, &v->cb);
    ctx->PSSetSamplers(0, 1, &v->sampler);
    for (const MtDraw& b : what) {
        const MtBatch& mb = zn.batches[b.batch];
        ID3D11ShaderResourceView* pic = cam.textured ? Picture(v, z, size, zn, mb) : NULL;
        c.flags[0] = pic ? 1.0f : 0.0f;
        c.flags[1] = cam.wire ? 1.0f : 0.0f;
        c.flags[2] = mb.light >= 0 && !cam.wire ? 1.0f : 0.0f;
        c.uvOff[0] = c.uvOff[1] = 0;
        if (mb.light >= 0 && zn.lightScroll.size() > (size_t)mb.light) {
            c.uvOff[0] = fmodf(zn.lightScroll[mb.light].first * cam.time, 1.0f);
            c.uvOff[1] = fmodf(zn.lightScroll[mb.light].second * cam.time, 1.0f);
        }
        ctx->OMSetBlendState(c.flags[2] > 0 ? v->add : NULL, NULL, 0xFFFFFFFFu);
        ctx->OMSetDepthStencilState(c.flags[2] > 0 ? v->depthTest : v->depth, 0);
        if (SUCCEEDED(ctx->Map(v->cb, 0, D3D11_MAP_WRITE_DISCARD, 0, &ms))) { memcpy(ms.pData, &c, sizeof(c)); ctx->Unmap(v->cb, 0); }
        ctx->PSSetShaderResources(0, 1, &pic);
        ctx->Draw(b.count, b.first);
    }
    ID3D11ShaderResourceView* none = NULL;
    ctx->PSSetShaderResources(0, 1, &none);
    ctx->OMSetBlendState(NULL, NULL, 0xFFFFFFFFu);
    ctx->OMSetRenderTargets(0, NULL, NULL);
    return v->out;
}
#endif
