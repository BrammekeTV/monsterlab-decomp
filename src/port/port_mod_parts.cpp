// Mods that add a monster part (mods\<mod>\parts\*.part, made by tools/mods/<mod>/build_mod.py; docs/modding.md).
//
// A new part is a new row of the part table whose model is a "template" part of the player's own disc with
// the mod's geometry and pictures written over it in memory:
//   - the row and the names come from the mod's patches/*.json (the part "<mod>:head", port_modpatch.cpp): a
//     copy of the template's row with its own model number, so its model key is new;
//   - the level's part list gets two entries for the new key (one per fighter) that name the template's zones;
//   - when a template zone is in memory and the new part is the one in use there, the mod's blocks are
//     written over the zone and the zone's name hash becomes the new key's; when the template itself is in
//     use again, the bytes that were there are put back. A zone is read from disc only when another one took
//     its place, so this is checked every frame and not only at the read;
//   - the player is given the part after their first monster (port_modgrant.cpp);
//   - a .part file that is changed or added while the game runs is read again (PortModPartsReload): the template's
//     bytes go back, the new blocks are written over the zone, and the next frame draws the new model;
//   - a part can have draws of light (glowing gas, beams): the port draws those itself, see "draws of light" below.
// Nothing here runs unless an enabled mod has a parts folder.
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "port/port.h"
#include "port/port_gx.h"
#include "port/port_modapi.h"
#include "port/port_modpatch.h"
#include "port/port_mods.h"
#include "game/part.h"

extern "C" {
u8*  GetWorldParams(void);                                            // 0x801F06FC: the world's parameter block; **(+8) is the level header
u32  StringHash(const char* s);                                    // 0x80347E68 table: CRC-32 of the upper-cased name
s32  RoundGetAttacker(void* round);                                // 0x80214F48
extern u8* gBattle;                                                 // 0x805FBBB8
}

namespace {

struct Block { u32 kind, off, size; const u8* data; };
struct Light {                      // a block of kind 2, as it stands in the file (tools/mods/blackhole/build_mod.py)
    u32 first, end;                 // the range of the zone its draw commands lie in
    u32 flags;                      // 1: a billboard
    u32 texture;                    // where its picture lies in the zone
    u32 matrix;                     // the position matrix index its vertices name
    f32 centre[3], axis[3];         // a billboard's middle, and the direction its y follows
    f32 scroll[2];                  // turns of the picture per second
    f32 gain;
};
struct FxGroup {                    // a group of an attack's effect (block of kind 3, tools/mods/blackhole/build_mod.py)
    u32 mode;                       // 0 solid, 1 light (added to the frame)
    u32 flags;                      // 1 billboard, 2 impact (shown from timeline[3])
    f32 scroll[2], centre[3];
    u32 firstStrip, strips;
};
struct FxHead {
    u32 vertexBytes, strips, groups, textureBytes;
    f32 timeline[6];                // frames at 60/s: wind-up end, grow from, grow to, impact from, fire end, recover end
    f32 headScroll[2];              // the head lights' scroll at the end of the wind-up
    f32 origin[3];                  // the effect's start in the space of the head's matrix
    f32 length;                     // how far its +z reaches (stretched to the opponent)
};
struct Fx {                         // an attack's effect
    u32 slot;                       // the part's attack it belongs to (1 or 2)
    FxHead h;
    const FxGroup* group;
    const u32* strip;               // {offset in `verts`, vertices}
    const u8* verts;                // big-endian GX vertices: f32 xyz, u8 rgba, f32 st
    u8* texture;                    // its picture, 32-byte aligned (C heap), named by a texture register through sFxTex
    u8* raw;
    s32 texSlot;
    f32 impactRadius;               // how far the impact's vertices reach from its middle (effect units)
    const struct FxAnimHead* anim;  // its block of kind 5 (NULL: none): how each group moves and when it shows
    const struct FxAnimGroup* animGroup;
};
// A block of kind 5 animates an attack's effect (the block of kind 3 of the same slot): per group when it shows, how it
// fades, grows, spins and pulses, where it sits (on the beam, at the effect's start or on the opponent) and whether it
// is drawn as particles; for the whole effect a shake of the camera and a flash of the picture. Frames at 60/s from the
// effect's start, as its timeline. Groups it does not name are drawn as without it.
struct FxAnimHead {
    u32 entries;
    u32 flags;                      // 1: the solid groups are drawn after the light (over it), not before
    f32 shake[4];                   // from, to (frames), strength (a share of the picture's height), shakes per second
    f32 flash[6];                   // from, peak, to (frames), red, green, blue (0-1: added to the picture at the peak)
};
struct FxAnimGroup {
    u32 group;                      // the group of the block of kind 3
    u32 anchor;                     // 0 on the beam (stretched to the opponent), 1 at the effect's start, 2 on the opponent
    u32 particles;                  // 0: the group as it is; n: n copies of its first strip (offsets in the screen's plane)
    u32 motion;                     // particles: 0 spiral in, 1 along the beam, 2 burst out
    f32 show[2];                    // frames: shown from, to
    f32 fade[2];                    // frames to fade in after show[0] and out before show[1]
    f32 scale[2];                   // its size at show[0] and at show[1] (eased between)
    f32 spin;                       // turns per second about its z (a billboard: in the screen's plane)
    f32 pulse[2];                   // brightness wobble: per second, depth (0-1)
    f32 bright;                     // brightness
    f32 life;                       // particles: frames one lives
    f32 radius[2];                  // particles: distance from the anchor at birth and at death (effect units)
    f32 size[2];                    // particles: size at birth and at death
    f32 turns;                      // particles: turns about the anchor over one life
    u32 seed;
};
#define FX_MAX_PARTICLES 512
// A block of kind 4 is the animation of one of the part's attacks: keys for bones of the limb that wears the part, played
// by the port over what the game's clip makes of them (tools/mods/blackhole/build_mod.py writes it). Its frames are at
// 60/s with 0 at the attack's impact (when the opponent is hit), so it fits whatever clip carries the attack.
struct AnimKey { f32 frame, rot[3], move[3]; };     // turn in degrees about the bone's own x, y, z (in that order); move along them
struct AnimTrack { u32 bone, firstKey, keys; };     // the bone's number in the limb's skeleton, its keys (in frame order)
struct AnimHead {
    u32 tracks, keys;
    u32 flags;                      // 1: the limb keeps the pose it has when the attack starts (only the mod's keys move it)
    f32 blend;                      // frames to blend in at the start and out at the end
};
struct Anim {                       // an attack's animation
    u32 slot;                       // the part's attack (1 or 2)
    AnimHead h;
    const AnimTrack* track;
    const AnimKey* key;
    f32 first, last;                // the first and last key's frame
};
struct Pack {                       // one .part file (host memory: read again by every run)
    char key[32];
    char mod[64];
    u32  templateHash, zone[2], zoneSize, defIdOff;
    std::vector<Block> blocks;
    std::vector<Light> lights;
    std::vector<Fx> fx;
    std::vector<Anim> anims;
    std::vector<Block> fxAnims;     // blocks of kind 5, until they are given to their effect
    u32  hash;                    // of "<key>_geoA": what the part list and the zone are asked for
    u8*  backup[2];                 // the template's bytes under the blocks, per fighter zone
    u8*  file;                      // the .part file's bytes: the blocks point into them
    u32  fileSize, fileHash;        // to see whether a reload has anything new
};
// Where each zone of shared_parts.sir was last read to, so a part added while the game runs finds its template.
struct ZoneRead { s32 number; u8* at; u32 size; };
#define MAX_ZONE_READS 64
std::vector<Pack> sPacks;
BOOL sScanned;

struct ListEntry { s32 users; u32 hash; u32 obj; s32 zone; };      // an entry of the level's part list

}  // namespace

// What a savestate must hold: the list the game now points at lies in PortHostAlloc memory, these say so.
PORT_SAVED_BEGIN
#define MAX_PACKS 8
static s32        sRow[MAX_PACKS];            // the part's row in the part table, 0 = it has none
static ListEntry* sEntries[MAX_PACKS];        // the pack's two list entries
static u8**       sListCopy;                  // the level's list with our entries behind it
static u32        sListCap;
static u8*        sZoneAt[MAX_PACKS][2];      // where the template zone lies while it is in memory
static u8         sZoneIsMod[MAX_PACKS][2];   // the mod's blocks are written over it
static ZoneRead   sZoneReads[MAX_ZONE_READS];
PORT_SAVED_END

namespace {

u32 Rd32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }

u32 HashBytes(const u8* d, u32 n) {
    u32 h = 0x811C9DC5u;
    for (u32 i = 0; i < n; i++) h = (h ^ d[i]) * 0x01000193u;
    return h;
}

// Pictures of the effects, as texture registers name them: address FX_ALIAS + slot * FX_SLOT + offset (phys 0x0C000000
// is not memory on the console). The pictures lie in the C heap, out of the savestates.
#define FX_ALIAS 0x0C000000u
#define FX_SLOT  0x00100000u
#define MAX_FX_TEX 32
u8* sFxTex[MAX_FX_TEX];

void FreeFx(Pack& p) {
    for (Fx& f : p.fx) {
        if (f.texSlot >= 0) sFxTex[f.texSlot] = NULL;
        free(f.raw);
    }
    p.fx.clear();
}

// A block of kind 3: checks it, and copies its picture to a place a texture register can name.
BOOL ParseFx(const Block& b, Pack* p) {
    Fx f = {};
    f.slot = b.off;
    f.texSlot = -1;
    if (b.size < sizeof(FxHead) || (f.slot != 1 && f.slot != 2)) return FALSE;
    memcpy(&f.h, b.data, sizeof(FxHead));
    const u64 need = sizeof(FxHead) + (u64)f.h.groups * sizeof(FxGroup) + (u64)f.h.strips * 8 + f.h.vertexBytes + f.h.textureBytes;
    if (need != b.size || f.h.textureBytes != 0xAAC0 || f.h.vertexBytes % 24 || !f.h.groups || !(f.h.length > 0)) return FALSE;
    f.group = (const FxGroup*)(b.data + sizeof(FxHead));
    f.strip = (const u32*)(f.group + f.h.groups);
    f.verts = (const u8*)(f.strip + 2 * f.h.strips);
    for (u32 i = 0; i < f.h.groups; i++)
        if (f.group[i].mode > 1 || (u64)f.group[i].firstStrip + f.group[i].strips > f.h.strips) return FALSE;
    for (u32 i = 0; i < f.h.strips; i++)
        if (f.strip[2 * i + 1] < 3 || (u64)f.strip[2 * i] + f.strip[2 * i + 1] * 24ull > f.h.vertexBytes || f.strip[2 * i] % 24) return FALSE;
    for (u32 gi = 0; gi < f.h.groups; gi++) {
        if (!(f.group[gi].flags & 2)) continue;
        for (u32 si = f.group[gi].firstStrip; si < f.group[gi].firstStrip + f.group[gi].strips; si++)
            for (u32 vi = 0; vi < f.strip[2 * si + 1]; vi++) {
                const u8* v = f.verts + f.strip[2 * si] + vi * 24;
                f32 x, y;
                u32 w = (u32)v[0] << 24 | (u32)v[1] << 16 | (u32)v[2] << 8 | v[3]; memcpy(&x, &w, 4);
                w = (u32)v[4] << 24 | (u32)v[5] << 16 | (u32)v[6] << 8 | v[7]; memcpy(&y, &w, 4);
                const f32 r = sqrtf(x * x + y * y);
                if (r > f.impactRadius && r < 1e6f) f.impactRadius = r;
            }
    }
    for (int i = 0; i < MAX_FX_TEX && f.texSlot < 0; i++) if (!sFxTex[i]) f.texSlot = i;
    f.raw = (u8*)malloc(f.h.textureBytes + 32);
    if (f.texSlot < 0 || !f.raw) { free(f.raw); return FALSE; }
    f.texture = (u8*)(((uintptr_t)f.raw + 31) & ~(uintptr_t)31);
    memcpy(f.texture, f.verts + f.h.vertexBytes, f.h.textureBytes);
    sFxTex[f.texSlot] = f.texture;
    p->fx.push_back(f);
    return TRUE;
}

// A block of kind 4: checks it (the keys stay in the file's bytes).
BOOL ParseAnim(const Block& b, Pack* p) {
    Anim a = {};
    a.slot = b.off;
    if (b.size < sizeof(AnimHead) || (a.slot != 1 && a.slot != 2)) return FALSE;
    memcpy(&a.h, b.data, sizeof(AnimHead));
    if (!a.h.tracks || !a.h.keys || a.h.tracks > 64 || a.h.keys > 4096 || !(a.h.blend >= 0)) return FALSE;
    if (sizeof(AnimHead) + (u64)a.h.tracks * sizeof(AnimTrack) + (u64)a.h.keys * sizeof(AnimKey) != b.size) return FALSE;
    a.track = (const AnimTrack*)(b.data + sizeof(AnimHead));
    a.key = (const AnimKey*)(a.track + a.h.tracks);
    a.first = 1e9f; a.last = -1e9f;
    for (u32 i = 0; i < a.h.tracks; i++) {
        const AnimTrack& t = a.track[i];
        if (t.bone > 63 || !t.keys || (u64)t.firstKey + t.keys > a.h.keys) return FALSE;
        for (u32 k = 0; k < t.keys; k++) {
            const f32 f = a.key[t.firstKey + k].frame;
            if (!(f > -10000 && f < 10000) || (k && f < a.key[t.firstKey + k - 1].frame)) return FALSE;
            if (f < a.first) a.first = f;
            if (f > a.last) a.last = f;
        }
    }
    p->anims.push_back(a);
    return TRUE;
}

// A block of kind 5, once all blocks are read: checks it and gives it to the effect of its slot.
BOOL ParseFxAnim(const Block& b, Pack* p) {
    if (b.size < sizeof(FxAnimHead) || (b.off != 1 && b.off != 2)) return FALSE;
    const FxAnimHead* h = (const FxAnimHead*)b.data;
    if (h->entries > 64 || sizeof(FxAnimHead) + (u64)h->entries * sizeof(FxAnimGroup) != b.size) return FALSE;
    Fx* fx = NULL;
    for (Fx& f : p->fx) if (f.slot == b.off) fx = &f;
    if (!fx || fx->anim) return FALSE;
    const FxAnimGroup* g = (const FxAnimGroup*)(h + 1);
    for (u32 i = 0; i < h->entries; i++) {
        const FxAnimGroup& e = g[i];
        if (e.group >= fx->h.groups || e.anchor > 2 || e.particles > FX_MAX_PARTICLES || e.motion > 2) return FALSE;
        if (!(e.show[1] > e.show[0]) || !(e.fade[0] >= 0) || !(e.fade[1] >= 0) || (e.particles && !(e.life > 0))) return FALSE;
        if (e.particles && fx->strip[2 * fx->group[e.group].firstStrip + 1] > 8) return FALSE;   // a particle is one small strip
    }
    fx->anim = h;
    fx->animGroup = g;
    return TRUE;
}

BOOL ParsePack(const char* mod, const char* path, Pack* out) {
    FILE* f = fopen(path, "rb");
    if (!f) return FALSE;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8* d = (u8*)malloc(n > 0 ? n : 1);                            // lives as long as the pack: the blocks point into it
    BOOL ok = d && n >= 0x104 && fread(d, 1, n, f) == (size_t)n && !memcmp(d, "MLP1", 4) && (Rd32(d + 4) == 1 || Rd32(d + 4) == 2);
    fclose(f);
    Pack p = {};
    if (ok) {
        memcpy(p.key, d + 8, 31);
        snprintf(p.mod, sizeof(p.mod), "%s", mod);
        p.templateHash = Rd32(d + 0x30);   // +0x28, +0x2C and the names at +0x44 are not used: patches/*.json has them
        p.zone[0] = Rd32(d + 0x34); p.zone[1] = Rd32(d + 0x38); p.zoneSize = Rd32(d + 0x3C); p.defIdOff = Rd32(d + 0x40);
        u32 count = Rd32(d + 0x104), o = 0x108;
        for (u32 i = 0; ok && i < count; i++) {
            if (o + 12 > (u32)n) { ok = FALSE; break; }
            Block b = { Rd32(d + o), Rd32(d + o + 4), Rd32(d + o + 8), d + o + 12 };
            o += 12 + ((b.size + 3) & ~3u);
            if (o > (u32)n || b.kind > 5) { ok = FALSE; break; }
            if (b.kind == 5) {
                p.fxAnims.push_back(b);
                continue;
            }
            if (b.kind == 4) {
                if (!ParseAnim(b, &p)) { ok = FALSE; break; }
                continue;
            }
            if (b.kind == 3) {
                if (!ParseFx(b, &p)) { ok = FALSE; break; }
                continue;
            }
            if (b.kind == 2) {
                Light l;
                if (b.size != sizeof(l)) { ok = FALSE; break; }
                memcpy(&l, b.data, sizeof(l));
                if (l.first >= l.end || l.end > p.zoneSize || l.texture >= p.zoneSize || l.matrix > 63) { ok = FALSE; break; }
                p.lights.push_back(l);
                continue;
            }
            if (b.kind == 0 && (b.off > p.zoneSize || b.size > p.zoneSize - b.off)) ok = FALSE;
            for (u32 k = 0; b.kind == 1 && k + 8 <= b.size; k += 8)
                if (Rd32(b.data + k) + 4 > p.zoneSize || Rd32(b.data + k + 4) >= p.zoneSize) ok = FALSE;
            p.blocks.push_back(b);
        }
        if (p.defIdOff + 4 > p.zoneSize) ok = FALSE;
        for (const Block& b : p.fxAnims) if (ok && !ParseFxAnim(b, &p)) ok = FALSE;
        p.fxAnims.clear();
    }
    if (!ok) { fprintf(stderr, "[port] mods: %s: %s is not a part file this version reads; ignored\n", mod, path); FreeFx(p); free(d); return FALSE; }
    char name[64];
    snprintf(name, sizeof(name), "%s_geoA", p.key);
    p.hash = StringHash(name);
    p.file = d;
    p.fileSize = (u32)n;
    p.fileHash = HashBytes(d, (u32)n);
    *out = p;
    return TRUE;
}

void LogPack(const Pack& p) {
    u32 moving = 0;
    for (const Fx& f : p.fx) moving += f.anim ? 1 : 0;
    PortLog("mods: %s draws the part %s over the zones %u and %u of shared_parts.sir (%u light(s), %u attack effect(s) (%u animated), "
            "%u attack animation(s))", p.mod, p.key, p.zone[0], p.zone[1], (u32)p.lights.size(), (u32)p.fx.size(), moving,
            (u32)p.anims.size());
}

BOOL LoadPack(const char* mod, const char* path) {
    Pack p = {};
    if (!ParsePack(mod, path, &p)) return FALSE;
    sPacks.push_back(p);
    LogPack(p);
    return TRUE;
}

// Calls f(mod, path) for every .part file of the enabled mods, in load order.
template <class F> void EachPartFile(F f) {
    if (gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        char pattern[MAX_PATH + 96];
        if ((u32)snprintf(pattern, sizeof(pattern), "%s\\%s\\parts\\*.part", PortModsDir(), m->name) >= sizeof(pattern)) continue;
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            char path[MAX_PATH + 96];
            if ((u32)snprintf(path, sizeof(path), "%s\\%s\\parts\\%s", PortModsDir(), m->name, fd.cFileName) < sizeof(path))
                f(m->name, path);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

void Scan(void) {
    if (sScanned) return;
    sScanned = TRUE;
    EachPartFile([](const char* mod, const char* path) { if (sPacks.size() < MAX_PACKS) LoadPack(mod, path); });
}

// The bytes a block covers: kind 0 its own range, kind 1 the words it sets.
template <class F> void EachRange(const Block& b, F f) {
    if (b.kind == 0) f(b.off, b.size, b.data);
    else if (b.kind == 1) for (u32 k = 0; k + 8 <= b.size; k += 8) f(Rd32(b.data + k), 4u, b.data + k + 4);
}

u32 BackupSize(const Pack& p) {
    u32 n = 4;
    for (const Block& b : p.blocks) EachRange(b, [&](u32, u32 size, const u8*) { n += size; });
    return n;
}

// Keeps the template's bytes (zone as read and converted) so they can be put back.
void TakeBackup(Pack& p, int k, const u8* zone) {
    if (!p.backup[k]) p.backup[k] = (u8*)malloc(BackupSize(p));
    u8* out = p.backup[k];
    if (!out) return;
    memcpy(out, zone + p.defIdOff, 4); out += 4;
    for (const Block& b : p.blocks) EachRange(b, [&](u32 off, u32 size, const u8*) { memcpy(out, zone + off, size); out += size; });
}

// PORT_MODPART_SHOW=1 (tests): the new part's model is drawn wherever its template is in use, so a savestate
// of a fight with the template shows it without a visit to the lab. The zone keeps the template's name.
BOOL TestShow(void) {
    static int on = -1;
    if (on < 0) on = getenv("PORT_MODPART_SHOW") != NULL;
    return on;
}

void WriteBlocks(const Pack& p, u8* zone) {
    for (const Block& b : p.blocks) {
        if (b.kind == 0) memcpy(zone + b.off, b.data, b.size);
        else if (b.kind == 1) for (u32 i = 0; i + 8 <= b.size; i += 8) {         // an address inside the display list: big-endian, as the console has it
            u32 a = ((u32)(uintptr_t)zone + Rd32(b.data + i + 4)) & 0x3FFFFFFFu;
            u8* w = zone + Rd32(b.data + i);
            w[0] = (u8)(a >> 24); w[1] = (u8)(a >> 16); w[2] = (u8)(a >> 8); w[3] = (u8)a;
        }
    }
}

void SetIdentity(Pack& p, int pi, int k, BOOL mod) {
    u8* zone = sZoneAt[pi][k];
    if (!zone || sZoneIsMod[pi][k] == (u8)mod) return;
    if (mod) {
        if (Rd32(zone + p.defIdOff) != p.templateHash) {            // another disc version, or not the zone we think
            PortLog("mods: %s: zone %u is not the template of %s (name hash %08x); the part is not drawn", p.mod, p.zone[k], p.key, Rd32(zone + p.defIdOff));
            sZoneAt[pi][k] = NULL;
            return;
        }
        TakeBackup(p, k, zone);
        WriteBlocks(p, zone);
        if (!TestShow()) memcpy(zone + p.defIdOff, &p.hash, 4);
    } else {
        const u8* in = p.backup[k];
        if (!in) { PortLog("mods: %s: the template of %s cannot be put back in zone %u (loaded from a state); it shows the mod's model until the zone is read again", p.mod, p.key, p.zone[k]); return; }
        memcpy(zone + p.defIdOff, in, 4); in += 4;
        for (const Block& b : p.blocks) EachRange(b, [&](u32 off, u32 size, const u8*) { memcpy(zone + off, in, size); in += size; });
    }
    sZoneIsMod[pi][k] = (u8)mod;
    PortLog("mods: %s: zone %u now holds %s", p.mod, p.zone[k], mod ? p.key : "its own part");
}

// While a level is being read its header can name a list that is not in memory or not converted yet, so every
// pointer is checked to be readable before it is followed (the last region asked about is remembered: the
// entries lie together).
BOOL InMemory(const void* p, u32 size) {
    static uintptr_t lo, hi;
    uintptr_t a = (uintptr_t)p;
    if (!p || a + size < a) return FALSE;
    if (a >= lo && a + size <= hi) return TRUE;
    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery(p, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !mbi.Protect) return FALSE;
    lo = (uintptr_t)mbi.BaseAddress; hi = lo + mbi.RegionSize;
    return a + size <= hi;
}

// The level's part list: {users, name hash, object, zone} by pointer, at +0x44 of the level header, count at +0x48.
void AddToList(Pack& p, int pi) {
    u8* params = GetWorldParams();
    u8** pp = params ? *(u8***)(params + 8) : NULL;
    u8* level = pp && InMemory(pp, 4) ? *pp : NULL;
    if (!level || !InMemory(level, 0x4C)) return;
    ListEntry** list = *(ListEntry***)(level + 0x44);
    s32 count = *(s32*)(level + 0x48);
    if (!list || count <= 0 || count > 4000 || !InMemory(list, (u32)count * 4)) return;
    for (s32 i = 0; i < count; i++) if (list[i] && !InMemory(list[i], sizeof(ListEntry))) return;
    if (!list[0] || list[count - 1] == NULL || (u32)list[0]->zone > 0xFFFF || (u32)list[0]->users > 0xFFFF) return;   // not converted yet
    s32 tmpl = -1, mine = -1;
    for (s32 i = 0; i < count; i++) {
        if (!list[i]) continue;
        if (tmpl < 0 && list[i]->hash == p.templateHash && list[i]->zone == (s32)p.zone[0]) tmpl = i;
        if (mine < 0 && list[i]->hash == p.hash) mine = i;
    }
    if (tmpl < 0 || tmpl + 1 >= count || !list[tmpl + 1]) return;   // a level without parts
    if (mine < 0) {
        if (!sEntries[pi]) sEntries[pi] = (ListEntry*)PortHostAlloc(2 * sizeof(ListEntry));
        if ((u8**)list != sListCopy) {
            // The level's own array is full: ours is a copy with room behind it. (A second pack adds to the same copy.)
            if (!sListCopy || sListCap < (u32)count + 2 * MAX_PACKS) {
                sListCap = (u32)count + 2 * MAX_PACKS;
                sListCopy = (u8**)PortHostAlloc(sListCap * sizeof(u8*));
            }
            if (!sListCopy || !sEntries[pi]) return;
            memcpy(sListCopy, list, count * sizeof(u8*));
            list = (ListEntry**)sListCopy;
            *(ListEntry***)(level + 0x44) = list;
        }
        if (!sEntries[pi] || (u32)count + 2 > sListCap) return;
        for (int k = 0; k < 2; k++) {
            sEntries[pi][k].users = 0;
            sEntries[pi][k].hash = p.hash;
            sEntries[pi][k].obj = list[tmpl + k]->obj;
            sEntries[pi][k].zone = list[tmpl + k]->zone;
            list[count + k] = &sEntries[pi][k];
        }
        *(s32*)(level + 0x48) = count + 2;
        PortLog("mods: %s: part %s added to the level's part list (entries %d and %d, zones %d and %d)", p.mod, p.key, count, count + 1,
                sEntries[pi][0].zone, sEntries[pi][1].zone);
        return;
    }
    // The game gives a list entry its object when the zones are set up: ours follow the template's.
    for (int k = 0; k < 2; k++) if (sEntries[pi]) { sEntries[pi][k].obj = list[tmpl + k]->obj; sEntries[pi][k].zone = list[tmpl + k]->zone; }
    // Which of the two the zone must show now.
    for (int k = 0; k < 2; k++) {
        if (!sEntries[pi] || !sZoneAt[pi][k]) continue;
        if (sEntries[pi][k].users > 0 || (TestShow() && list[tmpl + k]->users > 0)) SetIdentity(p, pi, k, TRUE);
        else if (list[tmpl + k]->users > 0) SetIdentity(p, pi, k, FALSE);
    }
}

// ------------------------------------------------------------------ draws of light
// A pack's blocks of kind 2 name draw commands of its display list that are light and not a surface (the black
// hole's disc, halo and beam). The game would draw them with the template's material; the port takes them out of
// the stream (PortGxFilter) and draws them itself when the scene is complete, just before the frame buffer is
// copied: with a copy of the registers as they were at the draw, changed to one stage "picture x vertex colour x 2",
// added to the frame buffer, unlit, both sides, depth tested and not written, no fog, the picture scrolling. A
// billboard light gets a position matrix that keeps the bone's place and size and faces the camera.
// The game draws a model more than once per scene (a second pass over the same list): only the first is taken, the
// others are dropped. A pass that does not have the pack's picture bound (a silhouette) gets nothing.
struct LightDraws {
    PortGx regs;
    PortGxLayout layout;
    const Light* light;
    const u8* zone;
    u32 last;                       // zone offset of the last draw taken
    u32 n;
    struct { u32 prim, count; const u8* data; } draw[24];
};
#define MAX_LIGHT_DRAWS 12
LightDraws* sLights;                // the draws waiting for the end of the scene
u32 sLightCount, sLightSerial;

// The scroll of each light of each pack and fighter zone, summed up frame by frame (NULL: from the frame count).
#define MAX_LIGHTS 8
f64 sPhase[MAX_PACKS][2][MAX_LIGHTS][2];
BOOL sPhaseOn;

void LightRegs(PortGx* r, const Light& l, u32 map, const f64* phase) {
    const u32 sampler = (map < 4 ? 0x80 : 0xA0) + (map & 3);
    r->bp[0x00] = (r->bp[0x00] & ~0x7FC7Fu) | 1 | (1 << 4);          // 1 texture coordinate, 1 colour, 1 stage, no culling, no indirect stage
    r->bp[0x28] = (r->bp[0x28] & ~0xFFFu) | map | (1 << 6);           // stage 0: this map, coordinate 0, colour channel 0
    r->bp[0xC0] = 0xF8AF | (1 << 19) | (1 << 20);                      // colour = picture x vertex colour, x 2, clamped
    r->bp[0xC1] = 0xFFD0 | (1 << 19);                                  // alpha = the vertex's (not used)
    r->bp[0xF3] = (7 << 16) | (7 << 19);                               // no alpha test
    r->bp[0x41] = (r->bp[0x41] & 4) | 1 | (1 << 3) | (1 << 5) | (1 << 8);   // added to the picture; its alpha stays
    r->bp[0x40] = 1 | (3 << 1);                                        // depth: tested, not written
    r->bp[0x10] = 0;
    r->bp[0xF1] &= ~(7u << 21);                                        // no fog
    r->bp[sampler] = (r->bp[sampler] & ~0xFu) | 5;                     // the picture repeats
    r->xf[0x09] = 1; r->xf[0x3F] = 1;
    r->xf[0x0E] = 1; r->xf[0x10] = 1;                                  // colour and alpha: the vertex's, no lights
    r->xf[0x40] = 5 << 7;                                              // coordinate 0: the vertex's first, through texture matrix 60
    r->xf[0x50] = 60; r->xf[0x12] |= 1;                                // and post matrix 60: the scroll
    r->cp[0x30] = (r->cp[0x30] & ~(0x3Fu << 6)) | (60u << 6);
    const f32 t = (f32)PortFrameCount() / 60.0f;
    f32 su = l.scroll[0] * t, sv = l.scroll[1] * t;
    if (phase) { su = (f32)phase[0]; sv = (f32)phase[1]; }           // an attack's wind-up changes the speed: kept summed up
    su -= floorf(su); sv -= floorf(sv);
    const f32 ident[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    memcpy(&r->xfMem[60 * 4], ident, sizeof(ident));
    f32* post = &r->xfMem[0x500 + 60 * 4];
    memcpy(post, ident, sizeof(ident));
    post[3] = su; post[7] = sv;
    if (l.flags & 1) {
        // The bone's matrix (model to view, rows of 4): the billboard keeps where `centre` lands and the bone's size.
        // Its z points from there at the eye (not along the view: at the side of the screen that is another direction,
        // and a tilted ring would look flatter or steeper there), its y is `axis` as the eye sees it, or the screen's
        // up if there is none.
        f32* m = &r->xfMem[(l.matrix & 63) * 4];
        f32 c[3], up[3], x[3], y[3], z[3];
        for (int i = 0; i < 3; i++) c[i] = m[i * 4] * l.centre[0] + m[i * 4 + 1] * l.centre[1] + m[i * 4 + 2] * l.centre[2] + m[i * 4 + 3];
        for (int i = 0; i < 3; i++) up[i] = m[i * 4] * l.axis[0] + m[i * 4 + 1] * l.axis[1] + m[i * 4 + 2] * l.axis[2];
        const f32 s = sqrtf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);
        if (up[0] * up[0] + up[1] * up[1] + up[2] * up[2] < 0.0025f * s * s) { up[0] = 0; up[1] = 1; up[2] = 0; }
        f32 len = sqrtf(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
        if (len > 1e-6f) { z[0] = -c[0] / len; z[1] = -c[1] / len; z[2] = -c[2] / len; } else { z[0] = 0; z[1] = 0; z[2] = 1; }
        x[0] = up[1] * z[2] - up[2] * z[1]; x[1] = up[2] * z[0] - up[0] * z[2]; x[2] = up[0] * z[1] - up[1] * z[0];
        len = sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
        if (len > 1e-4f) { x[0] /= len; x[1] /= len; x[2] /= len; } else { x[0] = 1; x[1] = 0; x[2] = 0; }   // seen along the axis
        y[0] = z[1] * x[2] - z[2] * x[1]; y[1] = z[2] * x[0] - z[0] * x[2]; y[2] = z[0] * x[1] - z[1] * x[0];
        const f32 bill[12] = {s * x[0], s * y[0], s * z[0], c[0], s * x[1], s * y[1], s * z[1], c[1], s * x[2], s * y[2], s * z[2], c[2]};
        memcpy(m, bill, sizeof(bill));
    }
    // Registers of our own: nothing the renderer kept for the game's may be taken for these, nor the other way round.
    sLightSerial++;
    r->bpGen = (r->bpGen ^ 0x80000000u) + sLightSerial; r->xfGen = (r->xfGen ^ 0x80000000u) + sLightSerial;
    r->xfMtxGen = (r->xfMtxGen ^ 0x80000000u) + sLightSerial; r->xfLightGen = (r->xfLightGen ^ 0x80000000u) + sLightSerial;
}

// ------------------------------------------------------------------ attack effects
// A block of kind 3 is the effect of one of the part's attacks (the black hole's Singularity Beam). The game tells the
// port each frame of an attack exchange which attack plays (AttackSequence_Update -> PortModPartsAttack); when it is
// that attack of the mod's part, the effect runs on its own timeline (frames at 60/s from the start): the head's
// draws of light scroll faster over the wind-up, the effect grows along +z, the impact shows, and it fades out.
// It is drawn with the registers of the head's own draws of light (projection, viewport, the head's matrix, the
// head's picture slot with the effect's picture in it), when the scene is complete. Effect space: the head's units,
// origin at the effect's origin in the head's matrix space, x right, y up, z forward; z is turned at the opponent
// and stretched to reach them, wherever the animation turns the head (the template has no animation of a beam).
struct FxRun {
    const void* seq;                // the exchange that started it
    int pack, fx, side;             // whose effect, and which fighter wears the part
    s32 start;                      // PortFrameCount() at its frame 0 (may lie ahead: it starts so its impact meets the game's)
    s32 lastTick;                   // the last frame an exchange told us its attack (a new one may reuse the address)
    BOOL on;
    f32 target[3], size;            // where the opponent was last seen (view space), and how big (the box's width)
    s32 seenAt;                     // PortFrameCount() then
    BOOL haveTarget, warned;
};
FxRun sFx;
// The attack's animation, while it plays: the limb's animation actor (+0xA0 of the limb's object) and its keys.
#define MAX_BONES 64
struct AnimRun {
    const u8* actor;
    int pack, anim;
    s32 begin, impact;              // PortFrameCount() at the exchange's start and at its impact
    BOOL on, haveBase;
    f32 base[MAX_BONES][7];         // the limb's pose when the attack started (position, quaternion x y z w)
};
AnimRun* sAnim;
struct FxCaptured {                 // the registers of the head's first draw of light in this scene
    PortGx regs;
    u32 map, matrix;
    s32 foeParity;                  // the opponent's parts lie in the zones of shared_parts.sir of this parity
    BOOL have;
};
FxCaptured* sFxCap;
// Where the opponent is in view space: the box around the places of the matrices of their draws in this scene, per projection
// (their shadows and silhouettes are drawn with other ones; only those with the head's own projection count).
#define FX_PROJ 4
struct FxFoe { u32 proj[2]; f32 lo[3], hi[3]; u32 n; } sFoe[FX_PROJ];

f32 FxFrame(void) { return (f32)(PortFrameCount() - sFx.start); }

// Frames at 60/s from the exchange's start to its impact: the game's clip of the timed fighter is at `frame` (30/s, 1 at
// its start) and hits at `hitFrame`. Without a clip (the part has none of that attack, "Animation for Head not present")
// the game hits at once.
s32 FramesToImpact(s32 frame, s32 hitFrame) {
    if (hitFrame <= 0 || frame <= 0 || frame > hitFrame) return 0;
    return (hitFrame - frame) * 2;
}

// An attack animation's track at frame `f`: the turn (degrees) and move between the two keys around it, held before the
// first and after the last.
void AnimSample(const Anim& a, const AnimTrack& t, f32 f, f32 rot[3], f32 move[3]) {
    const AnimKey* k = a.key + t.firstKey;
    u32 i = 0;
    while (i + 1 < t.keys && k[i + 1].frame <= f) i++;
    const AnimKey& p = k[i];
    const AnimKey& q = k[i + 1 < t.keys ? i + 1 : i];
    f32 u = q.frame > p.frame ? (f - p.frame) / (q.frame - p.frame) : 0;
    u = u < 0 ? 0 : u > 1 ? 1 : u;
    u = u * u * (3 - 2 * u);                                            // eased between keys
    for (int c = 0; c < 3; c++) {
        rot[c] = p.rot[c] + (q.rot[c] - p.rot[c]) * u;
        move[c] = p.move[c] + (q.move[c] - p.move[c]) * u;
    }
}

void QuatMul(const f32 a[4], const f32 b[4], f32 o[4]) {               // x y z w
    const f32 r[4] = {a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1], a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0],
                      a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3], a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2]};
    memcpy(o, r, sizeof(r));
}

// A pose record (position, quaternion) turned by `rot` in its own axes and moved by `move` along them.
void AnimApply(f32 pose[7], const f32 rot[3], const f32 move[3]) {
    f32 q[4];
    memcpy(q, pose + 3, sizeof(q));
    for (int c = 0; c < 3; c++) {
        if (rot[c] == 0) continue;
        const f32 h = rot[c] * 3.14159265f / 360.0f;
        f32 d[4] = {0, 0, 0, cosf(h)};
        d[c] = sinf(h);
        QuatMul(q, d, q);
    }
    // move: along the bone's axes as its pose had them (q before the turn), into its parent's space
    const f32* o = pose + 3;
    const f32 x = o[0], y = o[1], z = o[2], w = o[3];
    const f32 m[9] = {1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w),
                      2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w),
                      2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)};
    for (int r = 0; r < 3; r++) pose[r] += m[r * 3] * move[0] + m[r * 3 + 1] * move[1] + m[r * 3 + 2] * move[2];
    memcpy(pose + 3, q, sizeof(q));
}

// `a` moved towards `b` by `w` (positions straight, quaternions the short way round, normalised).
void PoseBlend(f32 a[7], const f32 b[7], f32 w) {
    for (int c = 0; c < 3; c++) a[c] += (b[c] - a[c]) * w;
    const f32 dot = a[3] * b[3] + a[4] * b[4] + a[5] * b[5] + a[6] * b[6];
    const f32 sb = dot < 0 ? -w : w;
    f32 len = 0;
    for (int c = 3; c < 7; c++) { a[c] = a[c] * (1 - w) + b[c] * sb; len += a[c] * a[c]; }
    len = sqrtf(len);
    if (len > 1e-6f) for (int c = 3; c < 7; c++) a[c] /= len;
}

f32 Clamp01(f32 v) { return v < 0 ? 0 : v > 1 ? 1 : v; }

// The scroll of the head's lights at frame `f` of the effect: eased up to h.headScroll over the wind-up, held while
// it fires, eased back over the recover.
void FxHeadScroll(const FxHead& h, const Light& l, f32 f, f32 out[2]) {
    f32 w = 0;
    if (f < h.timeline[0]) { w = Clamp01(f / h.timeline[0]); w *= w; }
    else if (f < h.timeline[4]) w = 1;
    else if (f < h.timeline[5]) { const f32 u = Clamp01((f - h.timeline[4]) / (h.timeline[5] - h.timeline[4])); w = 1 - (1 - (1 - u) * (1 - u)); }
    for (int i = 0; i < 2; i++) out[i] = l.scroll[i] + (h.headScroll[i] - l.scroll[i]) * w;
}

void FxCapture(const PortGx* g, int pi, int k, const Light& l, u32 map) {
    if (!sFx.on || sFx.pack != pi || sFx.side != k || (sFxCap && sFxCap->have)) return;
    if (!sFxCap) sFxCap = (FxCaptured*)calloc(1, sizeof(FxCaptured));
    if (!sFxCap) return;
    sFxCap->regs = *g;
    sFxCap->map = map;
    sFxCap->matrix = l.matrix & 63;
    sFxCap->have = TRUE;
}

// Every draw while an effect runs: one of the opponent's (its display list lies in a zone of shared_parts.sir of the
// other fighter: the zones of a part come in pairs, one per fighter, so their numbers' parity tells the fighters apart).
// The place of the draw's position matrix is a point of their body; the middle of the box around a scene's is where to
// aim (the middle of their body: an average would go to the legs, which have the most bones).
void FxSample(const PortGx* g, const PortGxLayout* layout, const u8* data) {
    if (!sFx.on || sFx.pack >= (int)sPacks.size()) return;
    const s32 parity = (s32)(sPacks[sFx.pack].zone[sFx.side] & 1) ^ 1;
    BOOL foe = FALSE;
    for (const ZoneRead& z : sZoneReads)
        if (z.at && (z.number & 1) == parity && data >= z.at && data < z.at + z.size) { foe = TRUE; break; }
    if (!foe) return;
    const u32 idx = (layout->attr[0].mode == 1 ? data[layout->attr[0].offset] : g->cp[0x30]) & 63;
    const f32* m = &g->xfMem[idx * 4];
    const u32 proj[2] = {g->xf[0x20], g->xf[0x22]};
    for (int i = 0; i < FX_PROJ; i++) {
        FxFoe& f = sFoe[i];
        if (f.n && memcmp(f.proj, proj, sizeof(proj))) continue;
        memcpy(f.proj, proj, sizeof(proj));
        for (int k = 0; k < 3; k++) {
            const f32 v = m[3 + 4 * k];
            if (!f.n || v < f.lo[k]) f.lo[k] = v;
            if (!f.n || v > f.hi[k]) f.hi[k] = v;
        }
        f.n++;
        return;
    }
}

// Where the opponent was drawn in this scene with projection `g`'s, in view space: the middle of the box around all their
// parts, and the box's size across the picture (`size`, may be NULL). FALSE: not drawn.
BOOL FxFoePlace(const PortGx* g, f32 out[3], f32* size) {
    const u32 proj[2] = {g->xf[0x20], g->xf[0x22]};
    for (int i = 0; i < FX_PROJ; i++)
        if (sFoe[i].n && !memcmp(sFoe[i].proj, proj, sizeof(proj))) {
            for (int k = 0; k < 3; k++) out[k] = 0.5f * (sFoe[i].lo[k] + sFoe[i].hi[k]);
            // the box is of their bones' places: their top bone is below the top of them, their feet bones on the floor,
            // and the legs have the most bones: the chest is well above the box's middle
            out[1] += 0.3f * (sFoe[i].hi[1] - sFoe[i].lo[1]);
            if (size) {
                const f32 w = sFoe[i].hi[0] - sFoe[i].lo[0], h = sFoe[i].hi[1] - sFoe[i].lo[1];
                *size = sqrtf(w * w + h * h);
            }
            return TRUE;
        }
    return FALSE;
}

// The effect's matrix (effect space to view, rows of 4) for the head's matrix `m` (rows of 4), the target `t` (view
// space) and how far it has grown: +z from the origin at the target, stretched to reach it; x stays level with the
// screen. FALSE when it cannot be aimed.
BOOL FxAim(const FxHead& h, const f32* m, const f32* t, f32 grow, f32 out[12]) {
    f32 c[3], x[3], y[3], z[3];
    const f32 up[3] = {0, 1, 0};
    const f32 s = sqrtf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);
    if (!(s > 1e-6f)) return FALSE;
    for (int i = 0; i < 3; i++) c[i] = m[i * 4] * h.origin[0] + m[i * 4 + 1] * h.origin[1] + m[i * 4 + 2] * h.origin[2] + m[i * 4 + 3];
    for (int i = 0; i < 3; i++) z[i] = t[i] - c[i];
    const f32 dist = sqrtf(z[0] * z[0] + z[1] * z[1] + z[2] * z[2]);
    if (!(dist > 1e-4f)) return FALSE;
    for (int i = 0; i < 3; i++) z[i] /= dist;
    x[0] = up[1] * z[2] - up[2] * z[1]; x[1] = up[2] * z[0] - up[0] * z[2]; x[2] = up[0] * z[1] - up[1] * z[0];
    f32 len = sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    if (len < 1e-4f) { x[0] = 1; x[1] = 0; x[2] = 0; len = 1; }          // shot straight up or down
    for (int i = 0; i < 3; i++) x[i] /= len;
    y[0] = z[1] * x[2] - z[2] * x[1]; y[1] = z[2] * x[0] - z[0] * x[2]; y[2] = z[0] * x[1] - z[1] * x[0];
    const f32 stretch = grow * dist / (s * h.length);                    // d / length: the tip lands on the target
    for (int i = 0; i < 3; i++) {
        out[i * 4] = s * x[i]; out[i * 4 + 1] = s * y[i]; out[i * 4 + 2] = s * stretch * z[i]; out[i * 4 + 3] = c[i];
    }
    return TRUE;
}

// A number 0..1 from two (the particles' own randomness, the same every run).
f32 Hash01(u32 a, u32 b) {
    u32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12; h *= 0x297A2D39u; h ^= h >> 15;
    return (f32)(h & 0xFFFFFF) / 16777216.0f;
}

f32 Smooth01(f32 u) { u = Clamp01(u); return u * u * (3 - 2 * u); }

// How bright an animated group is at frame `f` (0: not shown): faded in and out, pulsing.
f32 FxGroupLevel(const FxAnimGroup& e, f32 f) {
    if (f < e.show[0] || f >= e.show[1]) return 0;
    f32 w = 1;
    if (e.fade[0] > 0 && (f - e.show[0]) / e.fade[0] < w) w = (f - e.show[0]) / e.fade[0];
    if (e.fade[1] > 0 && (e.show[1] - f) / e.fade[1] < w) w = (e.show[1] - f) / e.fade[1];
    const f32 p = e.pulse[1] * (0.5f - 0.5f * cosf(6.2831853f * e.pulse[0] * f / 60.0f));
    return Smooth01(w) * (1 - p) * e.bright;
}

f32 FxGroupScale(const FxAnimGroup& e, f32 f) {
    return e.scale[0] + (e.scale[1] - e.scale[0]) * Smooth01((f - e.show[0]) / (e.show[1] - e.show[0]));
}

// The flash's and the shake's strength at frame `f` of {from, peak or to, to}: up straight, down eased.
f32 FxEnvelope(f32 from, f32 peak, f32 to, f32 f) {
    if (!(to > from) || f < from || f >= to) return 0;
    if (f < peak) return Clamp01((f - from) / (peak - from));
    const f32 u = Clamp01((f - peak) / (to - peak));
    return (1 - u) * (1 - u);
}

// Vertices of effects are read by the renderer later in the frame: they live in an arena emptied once a frame.
u8* FxScratch(u32 bytes) {
    static std::vector<u8> arena;
    static u32 used, frame = ~0u;
    if (arena.empty()) arena.resize(4u << 20);
    if (frame != (u32)PortFrameCount()) { frame = (u32)PortFrameCount(); used = 0; }
    if (bytes > arena.size()) return NULL;
    if (used + bytes > arena.size()) used = 0;
    u8* p = &arena[used];
    used += (bytes + 31) & ~31u;
    return p;
}

f32 RdBeF(const u8* p) { u32 w = (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; f32 v; memcpy(&v, &w, 4); return v; }
void WrBeF(u8* p, f32 v) { u32 w; memcpy(&w, &v, 4); p[0] = (u8)(w >> 24); p[1] = (u8)(w >> 16); p[2] = (u8)(w >> 8); p[3] = (u8)w; }

// A group drawn as particles: copies of its first strip (offsets in the screen's plane) around its anchor, each with a
// life of its own, as a triangle list in view space. `m` is the anchor's matrix (effect space to view), `beam` the aim
// (for particles that travel along it), `len` the effect's length. Returns the vertex count written to `out`.
u32 FxParticles(const Fx& fx, const FxAnimGroup& e, f32 f, f32 level, const f32* m, const f32* beam, u8* out) {
    const FxGroup& gr = fx.group[e.group];
    const u8* tv = fx.verts + fx.strip[2 * gr.firstStrip];
    const u32 tn = fx.strip[2 * gr.firstStrip + 1];
    const f32 L = sqrtf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);      // effect units to view units at the anchor
    const f32 age0 = f - e.show[0];
    u32 n = 0;
    for (u32 k = 0; k < e.particles; k++) {
        const f32 h0 = Hash01(e.seed, k * 4), h1 = Hash01(e.seed, k * 4 + 1), h2 = Hash01(e.seed, k * 4 + 2), h3 = Hash01(e.seed, k * 4 + 3);
        f32 a = age0 + h0 * e.life;
        if (a < 0) continue;
        const f32 p = fmodf(a, e.life) / e.life;
        const f32 env = sinf(3.14159265f * p);
        const f32 ang = 6.2831853f * (h1 + e.turns * p);
        f32 c[3];
        if (e.motion == 1) {                                            // along the beam, from its start to the opponent
            const f32 r = e.radius[0] + (e.radius[1] - e.radius[0]) * h2;
            const f32 v[3] = {r * cosf(ang), r * sinf(ang), p * fx.h.length};
            for (int i = 0; i < 3; i++) c[i] = beam[i * 4] * v[0] + beam[i * 4 + 1] * v[1] + beam[i * 4 + 2] * v[2] + beam[i * 4 + 3];
        } else {                                                        // about the anchor, in the screen's plane
            const f32 u = e.motion == 0 ? Smooth01(p) : 1 - (1 - p) * (1 - p);
            const f32 r = (e.radius[0] + (e.radius[1] - e.radius[0]) * u) * (0.75f + 0.5f * h2) * L;
            c[0] = m[3] + r * cosf(ang); c[1] = m[7] + r * sinf(ang); c[2] = m[11];
        }
        const f32 size = (e.size[0] + (e.size[1] - e.size[0]) * p) * L;
        const f32 rot = 6.2831853f * (h3 + e.spin * f / 60.0f), cr = cosf(rot), sr = sinf(rot);
        const f32 bright = env * level * (0.6f + 0.8f * h3);
        for (u32 t = 0; t + 2 < tn; t++)                                // the strip as triangles
            for (u32 j = 0; j < 3; j++) {
                const u8* s = tv + (t + j) * 24;
                u8* d = out + n * 24;
                const f32 ox = RdBeF(s), oy = RdBeF(s + 4);
                WrBeF(d, c[0] + (ox * cr - oy * sr) * size);
                WrBeF(d + 4, c[1] + (ox * sr + oy * cr) * size);
                WrBeF(d + 8, c[2]);
                for (int ch = 0; ch < 3; ch++) { const f32 v = s[12 + ch] * bright; d[12 + ch] = (u8)(v > 255 ? 255 : v); }
                d[15] = s[15];
                memcpy(d + 16, s + 16, 8);
                n++;
            }
    }
    return n;
}

// A full-screen flash, added to the scene (before the 2D layer is drawn over it).
void FxFlash(const PortGx* game, const f32 rgb[3], f32 level) {
    PortDraw2D d;
    PortDraw2DBegin(&d, game, 0);
    d.regs.bp[0x41] = (d.regs.bp[0x41] & 4) | 1 | (1 << 3) | (1 << 5) | (1 << 8);   // added to the picture
    u8 c[4];
    for (int i = 0; i < 3; i++) { const f32 v = rgb[i] * level * 255.0f; c[i] = (u8)(v > 255 ? 255 : v < 0 ? 0 : v); }
    c[3] = 255;
    const f32 x0 = -1000, x1 = 1640, y0 = -100, y1 = 580;              // wider than any screen: the 2D layer is narrowed in 16:9
    const PortVert2D v[6] = {{x0, y0, {c[0], c[1], c[2], c[3]}}, {x1, y0, {c[0], c[1], c[2], c[3]}}, {x1, y1, {c[0], c[1], c[2], c[3]}},
                             {x0, y0, {c[0], c[1], c[2], c[3]}}, {x1, y1, {c[0], c[1], c[2], c[3]}}, {x0, y1, {c[0], c[1], c[2], c[3]}}};
    PortDraw2DTris(&d, v, 6);
}

void FxDraw(void) {
    f32 target[3];
    f32 size = 0;
    const BOOL seen = sFxCap && sFxCap->have && FxFoePlace(&sFxCap->regs, target, &size);
    memset(sFoe, 0, sizeof(sFoe));                                      // the next scene samples again
    if (!sFxCap || !sFxCap->have) return;
    sFxCap->have = FALSE;
    if (!sFx.on || sFx.pack >= (int)sPacks.size() || sFx.fx >= (int)sPacks[sFx.pack].fx.size()) return;
    const Fx& fx = sPacks[sFx.pack].fx[sFx.fx];
    const FxHead& h = fx.h;
    const f32 f = FxFrame();
    if (f < (fx.anim ? 0 : h.timeline[1]) || f >= h.timeline[5]) return;
    const f32 grow = Clamp01((f - h.timeline[1]) / (h.timeline[2] > h.timeline[1] ? h.timeline[2] - h.timeline[1] : 1));
    const f32 fade = f < h.timeline[4] ? 1.0f : 1.0f - Clamp01((f - h.timeline[4]) / (h.timeline[5] - h.timeline[4]));
    f32 aim[12];
    const f32* head = &sFxCap->regs.xfMem[sFxCap->matrix * 4];
    if (seen) {                                                         // kept a moment: a scene that misses them still aims
        memcpy(sFx.target, target, sizeof(target));
        sFx.size = size;
        sFx.seenAt = PortFrameCount();
        sFx.haveTarget = TRUE;
    } else if (sFx.haveTarget && PortFrameCount() - sFx.seenAt <= 3) {  // (not longer: the camera may have cut)
        memcpy(target, sFx.target, sizeof(target));
    } else {                                                            // not seen: straight ahead of the head
        for (int i = 0; i < 3; i++)
            target[i] = head[i * 4] * h.origin[0] + head[i * 4 + 1] * (h.origin[1] + 2 * h.length) + head[i * 4 + 2] * h.origin[2] + head[i * 4 + 3];
        if (!sFx.warned) PortLog("mods: the attack effect does not see the opponent; it aims straight ahead");
        sFx.warned = TRUE;
    }
    if (!FxAim(h, head, target, grow > 0.02f ? grow : 0.02f, aim)) return;
    // The impact covers the opponent: scaled from its own size up to most of the box around them.
    const f32 s = sqrtf(aim[0] * aim[0] + aim[4] * aim[4] + aim[8] * aim[8]);
    f32 cover = 1;
    if (sFx.haveTarget && fx.impactRadius > 0 && s > 1e-6f) cover = 0.5f * sFx.size / (s * fx.impactRadius);
    cover = cover < 1 ? 1 : cover > 8 ? 8 : cover;
    // Animated groups at the effect's start or on the opponent: the aim without the stretch (one effect unit is the head's
    // there), and on the opponent one effect unit is half their size.
    f32 still[12], onFoe[12];
    memcpy(still, aim, sizeof(aim));
    const f32 zl = sqrtf(aim[2] * aim[2] + aim[6] * aim[6] + aim[10] * aim[10]);
    if (zl > 1e-9f) for (int i = 0; i < 3; i++) still[i * 4 + 2] = aim[i * 4 + 2] * s / zl;
    f32 foeUnit = sFx.haveTarget && s > 1e-6f ? 0.5f * sFx.size / s : 2.0f;
    // never more than about a quarter of the picture's height: an opponent near the camera would get it all
    const f32 dist = target[2] < 0 ? -target[2] : target[2];
    foeUnit = foeUnit < 0.5f ? 0.5f : foeUnit > 40 ? 40 : foeUnit;
    if (s > 1e-6f && foeUnit > 0.16f * dist / s) foeUnit = 0.16f * dist / s;
    for (int i = 0; i < 12; i++) onFoe[i] = (i & 3) == 3 ? 0 : still[i] * foeUnit;
    for (int i = 0; i < 3; i++) onFoe[i * 4 + 3] = target[i];
    const u8* verts = fx.verts;
    // Solid groups first (light in front of them adds to them), or with the block of kind 5's flag 1 last: drawn over
    // the light, a dark solid shows as a void through the glow.
    const int solidPass = fx.anim && (fx.anim->flags & 1) ? 1 : 0;
    for (int pass = 0; pass < 2; pass++)
        for (u32 gi = 0; gi < h.groups; gi++) {
            const FxGroup& gr = fx.group[gi];
            if ((int)gr.mode != (pass == solidPass ? 0 : 1)) continue;
            // PORT_FX_ONLY (tests): draw only the groups listed by number ("3,5"; "none": no group, no flash, no shake)
            static const char* only = getenv("PORT_FX_ONLY");
            if (only) {
                BOOL listed = FALSE;
                for (const char* q = only; *q;) {
                    char* e2;
                    const long v = strtol(q, &e2, 10);
                    if (e2 == q) break;
                    listed |= v == (long)gi;
                    q = *e2 == ',' ? e2 + 1 : e2;
                }
                if (!listed) continue;
            }
            const FxAnimGroup* e = NULL;
            for (u32 i = 0; fx.anim && i < fx.anim->entries; i++) if (fx.animGroup[i].group == gi) e = &fx.animGroup[i];
            f32 level = fade, sc = 1;
            if (e) {
                level = FxGroupLevel(*e, f);
                sc = FxGroupScale(*e, f);
            } else if (f < h.timeline[1] || ((gr.flags & 2) && f < h.timeline[3])) continue;
            if (!(level > 0.002f)) continue;
            static PortGx r;
            r = sFxCap->regs;
            f32* mx = &r.xfMem[sFxCap->matrix * 4];
            const u32 anchor = e ? e->anchor : 0;
            memcpy(mx, anchor == 1 ? still : anchor == 2 ? onFoe : aim, sizeof(aim));
            if (e && anchor == 2)                                       // its centre lands on the opponent
                for (int i = 0; i < 3; i++) mx[i * 4 + 3] -= mx[i * 4] * gr.centre[0] + mx[i * 4 + 1] * gr.centre[1] + mx[i * 4 + 2] * gr.centre[2];
            if (!e && (gr.flags & 2))                                   // the impact: bigger across, its place stays
                for (int i = 0; i < 3; i++) { mx[i * 4] *= cover; mx[i * 4 + 1] *= cover; }
            if (e) for (int i = 0; i < 3; i++) {                       // its size: across the beam, all ways elsewhere
                mx[i * 4] *= sc; mx[i * 4 + 1] *= sc;
                if (anchor) mx[i * 4 + 2] *= sc;
            }
            f32 anchorM[12];
            memcpy(anchorM, mx, sizeof(anchorM));
            const BOOL parts = e && e->particles;
            Light l = {};
            l.flags = parts ? 0 : gr.flags & 1;
            l.matrix = sFxCap->matrix;
            memcpy(l.centre, gr.centre, sizeof(l.centre));
            const f64 phase[2] = {gr.scroll[0] * f / 60.0, gr.scroll[1] * f / 60.0};
            LightRegs(&r, l, sFxCap->map, phase);
            if (e && e->spin != 0 && !parts) {                          // turned about its z
                const f32 a = 6.2831853f * e->spin * f / 60.0f, ca = cosf(a), sa = sinf(a);
                for (int i = 0; i < 3; i++) {
                    const f32 x = mx[i * 4], y = mx[i * 4 + 1];
                    mx[i * 4] = ca * x + sa * y; mx[i * 4 + 1] = -sa * x + ca * y;
                }
            }
            if (parts) {                                                // particles are made in view space
                static const f32 kIdent[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
                memcpy(mx, kIdent, sizeof(kIdent));
            }
            const u32 m = sFxCap->map, base = (m < 4 ? 0x80 : 0xA0) + (m & 3);
            r.bp[base + 8] = (r.bp[base + 8] & 0xFF000000u) | 255 | (255 << 10) | (14u << 20);   // 256x256 CMPR
            r.bp[base + 0x14] = (r.bp[base + 0x14] & 0xFF000000u) | ((FX_ALIAS + (u32)fx.texSlot * FX_SLOT) >> 5);
            r.cp[0x30] = (r.cp[0x30] & ~0x3Fu) | sFxCap->matrix;          // no matrix index in the vertices
            r.cp[0x50] = (1u << 9) | (1u << 13);                         // position and colour in the vertex
            r.cp[0x60] = 1;                                              // and one texture coordinate
            r.cp[0x70] = 1 | (4u << 1) | (1u << 13) | (5u << 14) | (1u << 21) | (4u << 22);   // xyz f32, RGBA8, st f32
            r.xf[0x08] = 1 | (1u << 4);                                  // one colour, no normal, one texture coordinate
            if (gr.mode == 0) {                                          // solid: blended by its alpha (the fade), writes depth
                r.bp[0x41] = (r.bp[0x41] & 4) | 1 | (1 << 3) | (5 << 5) | (4 << 8);
                r.bp[0x40] = 1 | (3 << 1) | (1 << 4);
            }
            PortGxLayout layout;
            PortGxVertexLayout(&r, 0, &layout);
            if (parts) {
                const u32 tn = fx.strip[2 * gr.firstStrip + 1];
                u8* out = FxScratch(e->particles * (tn - 2) * 3 * 24);
                const u32 n = out ? FxParticles(fx, *e, f, level, anchorM, aim, out) : 0;
                if (n >= 3) PortGxDraw(&r, 0x90, &layout, n, out);
                continue;
            }
            for (u32 si = gr.firstStrip; si < gr.firstStrip + gr.strips; si++) {
                const u32 n = fx.strip[2 * si + 1];
                u8* d = FxScratch(n * 24);
                if (!d) continue;
                memcpy(d, verts + fx.strip[2 * si], n * 24);
                for (u32 vi = 0; vi < n; vi++) {
                    u8* c = d + vi * 24 + 12;
                    if (gr.mode == 0) c[3] = (u8)(c[3] * (level > 1 ? 1 : level));
                    else for (int ch = 0; ch < 3; ch++) { const f32 v = c[ch] * level; c[ch] = (u8)(v > 255 ? 255 : v); }
                }
                PortGxDraw(&r, 0x98, &layout, n, d);
            }
        }
    if (fx.anim && !getenv("PORT_FX_ONLY")) {
        const FxAnimHead& a = *fx.anim;
        const f32 fl = FxEnvelope(a.flash[0], a.flash[1], a.flash[2], f);
        if (fl > 0.002f) FxFlash(&sFxCap->regs, &a.flash[3], fl);
        const f32 sh = FxEnvelope(a.shake[0], a.shake[0], a.shake[1], f) * a.shake[2] * 2;
        if (sh > 0) {
            const f32 t = 6.2831853f * a.shake[3] * f / 60.0f;
            PortGfxShake(sh * sinf(t + 0.3f) * 0.6f, sh * sinf(1.37f * t + 1.1f));
        }
    }
}

BOOL LightTake(const PortGx* g, u32 prim, const PortGxLayout* layout, u32 count, const u8* data) {
    if (sFx.on) FxSample(g, layout, data);
    for (size_t pi = 0; pi < sPacks.size(); pi++) {
        const Pack& p = sPacks[pi];
        for (int k = 0; k < 2; k++) {
            const u8* zone = sZoneAt[pi][k];
            if (!zone || !sZoneIsMod[pi][k] || data < zone || data >= zone + p.zoneSize) continue;
            const u32 off = (u32)(data - zone);
            for (const Light& l : p.lights) {
                if (off < l.first || off >= l.end) continue;
                LightDraws* d = NULL;
                for (u32 i = 0; i < sLightCount; i++) if (sLights[i].light == &l && sLights[i].zone == zone) d = &sLights[i];
                if (d) {
                    if (off <= d->last || d->n >= 24) return TRUE;  // the list again in this scene, or more strips than we keep
                } else {
                    u32 map = 8;
                    for (u32 m = 0; m < 8; m++)
                        if (PortGxHostPtr((g->bp[(m < 4 ? 0x80 : 0xA0) + (m & 3) + 0x14] & 0xFFFFFF) << 5) == zone + l.texture) { map = m; break; }
                    if (map == 8 || sLightCount >= MAX_LIGHT_DRAWS) return TRUE;
                    if (!sLights) sLights = (LightDraws*)calloc(MAX_LIGHT_DRAWS, sizeof(LightDraws));
                    if (!sLights) return TRUE;
                    d = &sLights[sLightCount++];
                    d->regs = *g; d->layout = *layout; d->light = &l; d->zone = zone; d->n = 0;
                    const size_t li = (size_t)(&l - &p.lights[0]);
                    LightRegs(&d->regs, l, map, sPhaseOn && pi < MAX_PACKS && li < MAX_LIGHTS ? sPhase[pi][k][li] : NULL);
                    FxCapture(g, (int)pi, k, l, map);
                }
                d->last = off;
                d->draw[d->n].prim = prim; d->draw[d->n].count = count; d->draw[d->n].data = data;
                d->n++;
                return TRUE;
            }
        }
    }
    return FALSE;
}

void LightFlush(void) {
    const u32 n = sLightCount;
    sLightCount = 0;
    FxDraw();                       // the solid part of an effect first: the light added after it is hidden where it is behind
    for (u32 i = 0; i < n; i++)
        for (u32 k = 0; k < sLights[i].n; k++)
            PortGxDraw(&sLights[i].regs, sLights[i].draw[k].prim, &sLights[i].layout, sLights[i].draw[k].count, sLights[i].draw[k].data);
}
const PortGxFilter kLightFilter = {LightTake, LightFlush};

// Reads the part files once; a pack with light has the port look at the draws from then on.
void Ready(void) {
    if (sScanned) return;
    Scan();
    for (const Pack& p : sPacks) if (!p.lights.empty()) PortGxSetFilter(&kLightFilter);
}

}  // namespace

// The mod tool's game view (port_modtool_game.cpp): the zone at `zone` is the .part's model (its blocks already
// written over the template), so its draws of light are taken and drawn as in the game. NULL path: no part.
void PortModPartsToolView(const char* partPath, u8* zone) {
    sScanned = TRUE;
    sPacks.clear();
    sLightCount = 0;
    memset(sZoneAt, 0, sizeof(sZoneAt));
    memset(sZoneIsMod, 0, sizeof(sZoneIsMod));
    if (partPath && LoadPack("modtool", partPath) && !sPacks.back().lights.empty()) {
        sZoneAt[0][0] = zone;
        sZoneIsMod[0][0] = 1;
        PortGxSetFilter(&kLightFilter);
    } else {
        PortGxSetFilter(NULL);
    }
}

// The game database is converted: the mods' part files are read now, so the log names them at the start.
void PortModPartsApplyData(u8* globalHdr) {
    (void)globalHdr;
    Ready();
}

namespace {

// Gives pack `pi` the template zones that are in memory already.
void FindZones(int pi) {
    const Pack& p = sPacks[pi];
    for (int k = 0; k < 2; k++) {
        sZoneAt[pi][k] = NULL;
        sZoneIsMod[pi][k] = 0;
        for (const ZoneRead& z : sZoneReads)
            if (z.at && z.number == (s32)p.zone[k] && z.size >= p.zoneSize && Rd32(z.at + p.defIdOff) == p.templateHash) sZoneAt[pi][k] = z.at;
    }
}

// A pack whose file changed. The template's bytes go back first, then the new blocks are written.
void ReplacePack(int pi, Pack& next) {
    Pack& p = sPacks[pi];
    BOOL was[2], stuck[2];
    for (int k = 0; k < 2; k++) {
        was[k] = sZoneAt[pi][k] && sZoneIsMod[pi][k];
        stuck[k] = was[k] && !p.backup[k];          // loaded from a state: the template's bytes are not known
        if (was[k] && !stuck[k]) SetIdentity(p, pi, k, FALSE);
    }
    const BOOL moved = p.zone[0] != next.zone[0] || p.zone[1] != next.zone[1] || p.templateHash != next.templateHash;
    for (int k = 0; k < 2; k++) free(p.backup[k]);
    FreeFx(p);
    free(p.file);
    p = next;
    if (moved) FindZones(pi);
    for (int k = 0; k < 2; k++) {
        u8* zone = sZoneAt[pi][k];
        if (!zone || !was[k] || moved) continue;
        if (stuck[k]) {                             // write over the old model; bytes only the old one changed stay
            WriteBlocks(p, zone);
            memcpy(zone + p.defIdOff, TestShow() ? &p.templateHash : &p.hash, 4);
        } else {
            SetIdentity(p, pi, k, TRUE);
        }
    }
}

}  // namespace

// The mods folder changed (port_modreload.cpp): reads .part files that are new or different. A part whose file is
// gone, or whose mod was switched off, keeps its model until the game is restarted. The number of parts read.
int PortModPartsReload(void) {
    if (!sScanned) return 0;
    sLightCount = 0;                                // draws of light kept from this frame point into the packs
    int count = 0;
    EachPartFile([&](const char* mod, const char* path) {
        Pack next = {};
        if (!ParsePack(mod, path, &next)) return;   // half written, or not a part: what was read before stays
        int pi = -1;
        for (size_t i = 0; i < sPacks.size(); i++)
            if (!strcmp(sPacks[i].mod, next.mod) && !strcmp(sPacks[i].key, next.key)) pi = (int)i;
        if (pi >= 0 && sPacks[pi].fileSize == next.fileSize && sPacks[pi].fileHash == next.fileHash) { free(next.file); return; }
        if (pi >= 0) {
            ReplacePack(pi, next);
        } else {
            if (sPacks.size() >= MAX_PACKS) { PortLog("mods: %s: more than %d parts; %s is not read", mod, MAX_PACKS, next.key); free(next.file); return; }
            pi = (int)sPacks.size();
            sPacks.push_back(next);
            sRow[pi] = 0;
            sEntries[pi] = NULL;
            FindZones(pi);
        }
        LogPack(sPacks[pi]);
        if (!sPacks[pi].lights.empty()) PortGxSetFilter(&kLightFilter);
        PortLog("mods: part %s read again", sPacks[pi].key);
        count++;
    });
    return count;
}

// A zone of shared_parts.sir was read to `zone` and converted.
void PortModPartsZoneRead(s32 number, u8* zone, u32 size) {
    Ready();
    int slot = -1;
    for (int i = 0; i < MAX_ZONE_READS; i++) {      // zones that lay where this one now does are gone
        ZoneRead& z = sZoneReads[i];
        if (z.at && zone < z.at + z.size && z.at < zone + size) z.at = NULL;
        if (!z.at && slot < 0) slot = i;
    }
    if (slot >= 0) { sZoneReads[slot].number = number; sZoneReads[slot].at = zone; sZoneReads[slot].size = size; }
    for (size_t pi = 0; pi < sPacks.size(); pi++) {
        Pack& p = sPacks[pi];
        for (int k = 0; k < 2; k++) {
            if (number == (s32)p.zone[k]) {
                if (size < p.zoneSize) {                            // the blocks were checked against the size the pack names
                    PortLog("mods: %s: zone %d is %u bytes, the template of %s has %u; the part is not drawn", p.mod, number, size, p.key, p.zoneSize);
                    continue;
                }
                sZoneAt[pi][k] = zone;
                sZoneIsMod[pi][k] = 0;
                PortLog("mods: %s: zone %d read to %p (%u bytes), %s in use there", p.mod, number, zone, size,
                        sEntries[pi] && sEntries[pi][k].users > 0 ? p.key : "the template");
                if (sEntries[pi] && sEntries[pi][k].users > 0) SetIdentity(p, (int)pi, k, TRUE);
            } else if (sZoneAt[pi][k] && zone < sZoneAt[pi][k] + p.zoneSize && sZoneAt[pi][k] < zone + size) {
                sZoneAt[pi][k] = NULL;                              // another part's zone took its place
                sZoneIsMod[pi][k] = 0;
            }
        }
    }
}

// Once per frame.
void PortModPartsFrame(void) {
    Ready();
    for (size_t pi = 0; pi < sPacks.size(); pi++) {
        if (sRow[pi] <= 0) {                         // known once the game database is patched
            char id[96];
            snprintf(id, sizeof(id), "%s:head", sPacks[pi].mod);
            s32 row = PortModPartIndex(id);
            if (row >= 0) sRow[pi] = row;
            else if (!TestShow()) continue;         // (a state made without the mod has no row: the test switch shows the model all the same)
        }
        if (!gGameDb || !gGameDb->data) continue;   // the row is known before the game has its database pointer
        AddToList(sPacks[pi], (int)pi);
    }
    // The scroll of the draws of light, summed up: an attack's effect changes the speed of its head's.
    const f32 f = FxFrame();
    if (sFx.on && (sFx.pack >= (int)sPacks.size() || sFx.fx >= (int)sPacks[sFx.pack].fx.size() ||
                   f >= sPacks[sFx.pack].fx[sFx.fx].h.timeline[5])) {
        sFx.on = FALSE;
        PortLog("mods: attack effect done at frame %d of it", (int)f);
    }
    for (size_t pi = 0; pi < sPacks.size() && pi < MAX_PACKS; pi++)
        for (int k = 0; k < 2; k++)
            for (size_t li = 0; li < sPacks[pi].lights.size() && li < MAX_LIGHTS; li++) {
                const Light& l = sPacks[pi].lights[li];
                f32 sc[2] = {l.scroll[0], l.scroll[1]};
                if (sFx.on && sFx.pack == (int)pi && sFx.side == k) FxHeadScroll(sPacks[pi].fx[sFx.fx].h, l, f, sc);
                for (int i = 0; i < 2; i++) {
                    f64& ph = sPhase[pi][k][li][i];
                    ph += sc[i] / 60.0;
                    ph -= floor(ph);
                }
            }
    sPhaseOn = TRUE;
}

// AttackSequence_Update, every frame of an attack exchange: the attacker's action (+0x30 of its side of the round), the
// limb it attacks with (+0x38), the frame of the timed fighter's clip (30/s) and the frame it hits at. When that limb is
// a mod's part and the action is one of its attacks with an effect or an animation, they start (once per exchange),
// timed so that their impact comes when the game's does: the beam lands as the opponent is hit, whatever clip carries
// the attack.
extern "C" void PortModPartsAttack(const void* seq, const u8* round, s32 attacker, s32 frame, s32 hitFrame) {
    if (!gBattle || !round || attacker < 0 || attacker > 1 || !gGameDb || !gGameDb->data) return;
    const u8* rec = round + attacker * 0x38;
    const s32 action = *(const s32*)(rec + 0x30), limb = *(const s32*)(rec + 0x38);
    u8* const* fighters = (u8* const*)(gBattle + 0xA00);
    if (limb < 0 || limb > 4 || !fighters[0] || !fighters[1]) return;
    u8* part = ((u8**)fighters[attacker])[limb];
    if (!part || !*(s32**)part) return;
    const s32 row = **(s32**)part;
    for (size_t pi = 0; pi < sPacks.size() && pi < MAX_PACKS; pi++) {
        if (sRow[pi] <= 0 || sRow[pi] != row) continue;
        PartDef def;
        PartDbGetDef(&def, gGameDb, row);
        const Pack& pk = sPacks[pi];
        int fi = -1, ai = -1;
        for (size_t i = 0; i < pk.fx.size(); i++) if (action == (pk.fx[i].slot == 1 ? def.action1 : def.action2)) fi = (int)i;
        for (size_t i = 0; i < pk.anims.size(); i++) if (action == (pk.anims[i].slot == 1 ? def.action1 : def.action2)) ai = (int)i;
        if (fi < 0 && ai < 0) return;
        const BOOL fresh = sFx.seq != seq || PortFrameCount() - sFx.lastTick > 2;
        sFx.lastTick = PortFrameCount();
        if (!fresh) return;                                 // this exchange's effect and animation have started already
        sFx.seq = seq;
        const s32 impact = PortFrameCount() + FramesToImpact(frame, hitFrame);
        if (fi >= 0) {
            sFx.pack = (int)pi; sFx.fx = fi; sFx.side = attacker;
            sFx.start = impact - (s32)pk.fx[fi].h.timeline[3];
            sFx.on = TRUE;
            sFx.haveTarget = sFx.warned = FALSE;
            int hit = 0;                                    // the opponent's parts it hits (the round's damage records)
            for (int i = 0; i < 5; i++) if (*(u8* const*)(round + (1 - attacker) * 0x38 + 4 + i * 4)) hit++;
            PortLog("mods: %s: attack %u's effect starts (fighter %d, action %d, impact in %d frames, %d of the opponent's parts hit)",
                    pk.key, pk.fx[fi].slot, attacker, action, impact - PortFrameCount(), hit);
        }
        u8* obj = InMemory(part + 0x20, 4) ? *(u8**)(part + 0x20) : NULL;
        u8* actor = obj && InMemory(obj - 0x264 + 0xA0, 4) ? *(u8**)(obj - 0x264 + 0xA0) : NULL;
        if (ai >= 0 && actor && (sAnim || (sAnim = (AnimRun*)calloc(1, sizeof(AnimRun))) != NULL)) {
            sAnim->actor = actor; sAnim->pack = (int)pi; sAnim->anim = ai;
            sAnim->begin = PortFrameCount(); sAnim->impact = impact;
            sAnim->on = TRUE; sAnim->haveBase = FALSE;
            PortLog("mods: %s: attack %u's animation starts (%u bone(s))", pk.key, pk.anims[ai].slot, pk.anims[ai].h.tracks);
        }
        return;
    }
}

// AnimActor_Update, just before the bones' matrices are made from the pose: while an attack's animation plays, its limb's
// pose gets the mod's keys (over the pose it had at the start, or over the clip's), blended in and out.
extern "C" void PortModPartsPose(u8* actor) {
    if (!sAnim || !sAnim->on || actor != sAnim->actor || sAnim->pack >= (int)sPacks.size() ||
        sAnim->anim >= (int)sPacks[sAnim->pack].anims.size()) return;
    const Anim& a = sPacks[sAnim->pack].anims[sAnim->anim];
    u8* obj = *(u8**)actor;
    u8* m = obj ? *(u8**)(obj + 0x14) : NULL;
    if (!m || *(s32*)(m + 4) != 0) return;                              // not a pose of positions and quaternions
    const s32 n = *(s32*)(m + 0x10) < MAX_BONES ? *(s32*)(m + 0x10) : MAX_BONES;
    f32* pose = (f32*)(m + *(s32*)(m + 8));                             // 7 floats (0x1C bytes) a bone
    const f32 t = (f32)(PortFrameCount() - sAnim->impact);
    const f32 end = a.last > a.first ? a.last : a.first + 1;
    if (t > end) { sAnim->on = FALSE; return; }
    if ((a.h.flags & 1) && !sAnim->haveBase) {
        for (s32 i = 0; i < n; i++) memcpy(sAnim->base[i], pose + i * 7, 7 * sizeof(f32));
        sAnim->haveBase = TRUE;
    }
    const f32 b = a.h.blend > 0 ? a.h.blend : 1;
    f32 w = Clamp01((f32)(PortFrameCount() - sAnim->begin) / b);
    const f32 wOut = Clamp01((end - t) / b);
    if (wOut < w) w = wOut;
    for (s32 i = 0; i < n; i++) {
        f32 want[7];
        memcpy(want, (a.h.flags & 1) ? sAnim->base[i] : pose + i * 7, sizeof(want));
        for (u32 ti = 0; ti < a.h.tracks; ti++) {
            if ((s32)a.track[ti].bone != i) continue;
            f32 rot[3], move[3];
            AnimSample(a, a.track[ti], t, rot, move);
            AnimApply(want, rot, move);
        }
        PoseBlend(pose + i * 7, want, w);
    }
}

// An effect's picture, as a texture register names it.
u8* PortModPartsHostPtr(u32 phys) {
    phys &= 0x3FFFFFFF;
    if (phys < FX_ALIAS || phys >= FX_ALIAS + MAX_FX_TEX * FX_SLOT) return NULL;
    u8* t = sFxTex[(phys - FX_ALIAS) / FX_SLOT];
    return t ? t + (phys - FX_ALIAS) % FX_SLOT : NULL;
}

// An effect aimed: a head 2 units up and 4 units in front of the eye, turned a quarter round (its +z to the left);
// two draws of the opponent (in a zone of the other fighter's parity) around (3, 1, -4), and one with another
// projection (a shadow) that must not count. The tip must land on the opponent whatever way the head looks.
int PortSelfTestModParts(void) {
    FxHead h = {};
    h.origin[1] = 0.5f;
    h.length = 2.0f;
    const f32 head[12] = {0, 0, -0.5f, 0,  0, 0.5f, 0, 2.0f,  0.5f, 0, 0, -4.0f};   // scale 0.5, at (0, 2, -4), +z to -x
    Pack p = {};
    p.zone[0] = 23; p.zone[1] = 24;
    sPacks.push_back(p);
    const FxRun keepRun = sFx;
    ZoneRead keepZone = sZoneReads[MAX_ZONE_READS - 1];
    static u8 foeZone[64];
    sZoneReads[MAX_ZONE_READS - 1] = {24, foeZone, sizeof(foeZone)};
    sFx = {}; sFx.on = TRUE; sFx.pack = (int)sPacks.size() - 1; sFx.side = 0;
    memset(sFoe, 0, sizeof(sFoe));
    static PortGx g;
    memset(&g, 0, sizeof(g));
    PortGxLayout layout = {};
    g.xf[0x20] = 0x3F800000u;
    g.cp[0x30] = 3;                                                  // position matrix 3
    const f32 places[3][3] = {{2.5f, 1, -4}, {3.5f, 1, -4}, {0, -9, 0}};
    for (int i = 0; i < 3; i++) {
        if (i == 2) g.xf[0x20] = 0x40000000u;                        // another projection: a shadow
        g.xfMem[3 * 4 + 3] = places[i][0]; g.xfMem[3 * 4 + 7] = places[i][1]; g.xfMem[3 * 4 + 11] = places[i][2];
        FxSample(&g, &layout, foeZone + 8);
    }
    g.xf[0x20] = 0x3F800000u;
    f32 target[3], m[12];
    f32 size = 0;
    BOOL ok = FxFoePlace(&g, target, &size) && FxAim(h, head, target, 1.0f, m) && fabsf(size - 1) < 1e-4f;
    f32 tip[3], tail[3];
    for (int i = 0; i < 3; i++) {
        tip[i] = m[i * 4 + 2] * h.length + m[i * 4 + 3];
        tail[i] = m[i * 4 + 3];
    }
    ok = ok && fabsf(tail[1] - 2.25f) < 1e-4f && fabsf(tip[0] - 3) < 1e-4f && fabsf(tip[1] - 1) < 1e-4f &&
         fabsf(tip[2] + 4) < 1e-4f && fabsf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8] - 0.25f) < 1e-4f;
    sPacks.pop_back();
    sFx = keepRun;
    sZoneReads[MAX_ZONE_READS - 1] = keepZone;
    memset(sFoe, 0, sizeof(sFoe));
    f32 sc[2];
    Light l = {};
    l.scroll[0] = 0.04f;
    h.timeline[0] = 12; h.timeline[4] = 60; h.timeline[5] = 75; h.headScroll[0] = 0.15f;
    FxHeadScroll(h, l, 30, sc);
    ok = ok && fabsf(sc[0] - 0.15f) < 1e-6f;
    FxHeadScroll(h, l, 80, sc);
    ok = ok && fabsf(sc[0] - 0.04f) < 1e-6f;
    // The impact comes when the game's does: a clip at frame 1 that hits at 48 is 94 frames (60/s) away; no clip, at once.
    ok = ok && FramesToImpact(1, 48) == 94 && FramesToImpact(0, 48) == 0 && FramesToImpact(50, 48) == 0 && FramesToImpact(5, -1) == 0;
    // An animation's keys: half way between a rest key and one turned a quarter about z and moved 1 along x.
    static const AnimKey keys[2] = {{0, {0, 0, 0}, {0, 0, 0}}, {10, {0, 0, 90}, {1, 0, 0}}};
    static const AnimTrack track = {2, 0, 2};
    Anim an = {};
    an.h.tracks = 1; an.h.keys = 2; an.track = &track; an.key = keys;
    f32 rot[3], move[3], pose[7] = {0, 0, 0, 0, 0, 0, 1};
    AnimSample(an, track, 5, rot, move);
    ok = ok && fabsf(rot[2] - 45) < 1e-3f && fabsf(move[0] - 0.5f) < 1e-4f;
    AnimSample(an, track, 20, rot, move);                               // held after the last key
    ok = ok && fabsf(rot[2] - 90) < 1e-3f && fabsf(move[0] - 1) < 1e-4f;
    AnimSample(an, track, 5, rot, move);
    AnimApply(pose, rot, move);
    ok = ok && fabsf(pose[0] - 0.5f) < 1e-4f && fabsf(pose[5] - sinf(3.14159265f / 8)) < 1e-4f && fabsf(pose[6] - cosf(3.14159265f / 8)) < 1e-4f;
    const f32 rest[7] = {0, 0, 0, 0, 0, 0, 1};
    PoseBlend(pose, rest, 1);
    ok = ok && fabsf(pose[0]) < 1e-5f && fabsf(pose[6] - 1) < 1e-5f;
    // An animated group: shown 10-50, fading in over 10 and out over 20, growing 1 -> 3.
    FxAnimGroup e = {};
    e.show[0] = 10; e.show[1] = 50; e.fade[0] = 10; e.fade[1] = 20; e.scale[0] = 1; e.scale[1] = 3; e.bright = 2;
    ok = ok && FxGroupLevel(e, 5) == 0 && fabsf(FxGroupLevel(e, 15) - 1) < 1e-4f && fabsf(FxGroupLevel(e, 25) - 2) < 1e-4f &&
         fabsf(FxGroupLevel(e, 40) - 1) < 1e-4f && FxGroupLevel(e, 50) == 0 && fabsf(FxGroupScale(e, 30) - 2) < 1e-4f;
    // Flash and shake: straight up to the peak, eased down, nothing outside.
    ok = ok && FxEnvelope(10, 12, 20, 11) == 0.5f && FxEnvelope(10, 12, 20, 12) == 1 && fabsf(FxEnvelope(10, 12, 20, 16) - 0.25f) < 1e-5f &&
         FxEnvelope(10, 12, 20, 9) == 0 && FxEnvelope(10, 12, 20, 20) == 0 && Hash01(3, 4) == Hash01(3, 4) && Hash01(3, 4) < 1;
    // Particles: two copies of a unit quad (4 vertices -> 2 triangles each) bursting out from an anchor at (1, 2, -5).
    static u8 quad[4 * 24];
    for (int v = 0; v < 4; v++) {
        WrBeF(quad + v * 24, (v & 1) ? 1.0f : -1.0f); WrBeF(quad + v * 24 + 4, (v & 2) ? 1.0f : -1.0f); WrBeF(quad + v * 24 + 8, 0);
        quad[v * 24 + 12] = quad[v * 24 + 13] = quad[v * 24 + 14] = 200; quad[v * 24 + 15] = 255;
    }
    static const u32 quadStrip[2] = {0, 4};
    FxGroup qg = {};
    qg.mode = 1; qg.strips = 1;
    Fx pf = {};
    pf.group = &qg; pf.strip = quadStrip; pf.verts = quad; pf.h.length = 2;
    FxAnimGroup pe = {};
    pe.particles = 2; pe.motion = 2; pe.show[0] = 0; pe.show[1] = 100; pe.scale[0] = pe.scale[1] = 1; pe.bright = 1;
    pe.life = 20; pe.radius[0] = 0; pe.radius[1] = 1; pe.size[0] = pe.size[1] = 0.1f; pe.seed = 9;
    const f32 at[12] = {1, 0, 0, 1,  0, 1, 0, 2,  0, 0, 1, -5};
    static u8 pv[2 * 6 * 24];
    const u32 pn = FxParticles(pf, pe, 30, 1, at, at, pv);
    ok = ok && pn == 12;
    for (u32 v = 0; ok && v < pn; v++) {
        const f32 dx = RdBeF(pv + v * 24) - 1, dy = RdBeF(pv + v * 24 + 4) - 2;
        ok = sqrtf(dx * dx + dy * dy) < 1.25f * 1 + 0.15f && RdBeF(pv + v * 24 + 8) == -5;   // within the radius (+ jitter, size)
    }
    PortLog(ok ? "selftest modparts: ok (an attack effect aimed at the opponent and timed to its impact, the head's scroll eased, an attack animation's keys, "
                 "an effect's groups faded, grown and drawn as particles, its flash and shake)"
               : "selftest modparts: failed");
    return ok ? 0 : 1;
}
#endif
