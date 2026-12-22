#include "types.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "game/node_ref.h"
#include <stdarg.h>
#include <stdio.h>
#include "revolution.h"
#include "engine/math.h"
#include "engine/view.h"
#include "game/character.h"
#include "game/part.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern f32  lbl_805FFCB0;       // 0x805FFCB0 (0.0f)

extern f32  lbl_805FFCB4;       // 0x805FFCB4 (1.0f)

void        EffectHandlePool_Free(u8* p, s32 h);                                          // 0x801609CC

void        fn_801C9178(u8* a, u8* b);                                          // 0x801C9178

void        EffectOwner_ReleaseList(u8* a, u8* b, u8* c);                                   // 0x801D0B48

void        NodePool_FreeItem(void* list, void* item);                                // 0x801EBA20

extern u8 gEffectHandlePool[];            // 0x8040E260

extern u8  gParticleEffectMgr[];          // 0x8047C760 (effect manager)

extern const u32 gEmitterIdHash[];         // 0x803881B4 (emitter id -> emitter hash)


void* NodeList_AllocFromFreeList(void* node);                                     // 0x801EBD2C

void  Particle_InitFromEmitter(void* item, u8* obj, f32* pos, void* fxMgr);    // 0x801CEC68

extern s32 lbl_805FB718;  // 0x805FB718

int    SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EFC

u8* ParticleEffect_Init(u8* fx, u8* desc, const f32* pos, u8* mgr);   // 0x801C7B20

const char* FormatHashString(u32 hash);                               // 0x801EB708 (hash -> name for logs)

void*  NodePool_AllocItem(void* p);                                     // 0x801EB94C

BOOL SpawnEffectAtPos(u8* mgr, u8* effect, const f32* pos, u8** owner);  // 0x801C81D8

// Builds the emitter basis for direction d (xyz, normalized here) with the reference axis +Z
// (+Y when d is nearly parallel to Z), and returns the offset  right*c0 + d*c1 + up*c2.
static Vec3 EmitterOffset(const f32* d, f32 c0, f32 c1, f32 c2) {
    Vec3 dn = Vec3Normalized(Vec3{ d[0], d[1], d[2] });
    Vec3 ref = { 0.0f, 0.0f, 1.0f };
    f32 dot = ref.x * dn.x + ref.y * dn.y + ref.z * dn.z;
    f32 dev = (f32)fabs((f64)dot) - 1.0f;
    if (dev > -0.0001f && dev < 0.0001f) ref = Vec3{ 0.0f, 1.0f, 0.0f };
    Vec3 r = { dn.y * ref.z - dn.z * ref.y, dn.z * ref.x - dn.x * ref.z, dn.x * ref.y - dn.y * ref.x };
    Vec3 u = { r.y * dn.z - r.z * dn.y, r.z * dn.x - r.x * dn.z, r.x * dn.y - r.y * dn.x };
    Vec3 o;
    o.x = 0.0f + (u.x * c2 + (r.x * c0 + dn.x * c1));
    o.y = 0.0f + (u.y * c2 + (r.y * c0 + dn.y * c1));
    o.z = 0.0f + (u.z * c2 + (r.z * c0 + dn.z * c1));
    return o;
}

// Flushes one pending slot of obj: when the flag halfword at p+valOff+4 is set, moves the
// value into the 0x380 free list (low 5 bits) and clears the flag.
static void RobotEvolution_FlushSlot(u8* obj, u8* p, s32 valOff) {
    if (*(s16*)(p + valOff + 0x4) == 0) {
        return;
    }
    s32 v = *(s32*)(p + valOff) + 0x20;
    *(s32*)(p + valOff) = v;
    *(s16*)(p + valOff + 0x4) = 0;
    *(s16*)(p + valOff + 0x6) = (s16)*(s32*)(obj + 0x380);
    *(s32*)(obj + 0x380) = v & 0x1F;
}
}

extern "C" {
// 0x800523B8
// Returns the emitter hash for effect id `effect`. Limbs 2 and 3 use a per-effect pair of hashes
// (effects 0x1E..0x26, limb 3 gets the second one); other limbs index the emitter table.
u32 EffectEmitter(void* db, s32 effect, s32 limb) {
    (void)db;
    if (limb != 3 && limb != 2) {
        if (effect == -1 || effect >= 0x28) return 0;
        return gEmitterIdHash[effect];
    }
    switch ((u32)(effect - 0x1E)) {
    case 0: return limb != 3 ? 0xCE4CC037u : 0x163C6F3Eu;
    case 1:
    case 7:
    case 8: return limb != 3 ? 0xFBDEF319u : 0xF913A97Bu;
    case 2: return limb != 3 ? 0xD55155FFu : 0x16DBEE1Fu;
    case 3: return limb != 3 ? 0xC0F0855Fu : 0x1C85365Du;
    case 4: return limb != 3 ? 0x21EC130Fu : 0xA7D952F2u;
    case 5: return limb != 3 ? 0xBACCDB01u : 0x1972162Fu;
    case 6: return limb != 3 ? 0x0C9C52B7u : 0xCF16E957u;
    default: return 0;
    }
}

// 0x8016056C
// Looks up a handle in a 32-slot table (0x1C-byte entries, slot = handle & 0x1F, entry word 0 must
// equal the handle). For a type-1 entry, copies the 3 floats of v to +0x10 and sets the dirty flag
// +0xC when they differ. Returns the entry or NULL.
u8* EffectHandlePool_Find(u8* table, s32 handle, f32* v) {
    u8* e;
    if (handle == 0) {
        e = NULL;
    } else {
        e = table + ((u32)handle & 0x1F) * 0x1C;
        if (*(u32*)e != (u32)handle) {
            e = NULL;
        }
    }
    if (e == NULL) return e;
    if (*(s16*)(e + 0x4) != 1) return e;
    if (*(f32*)(e + 0x10) == v[0] && *(f32*)(e + 0x14) == v[1] && *(f32*)(e + 0x18) == v[2]) {
        return e;
    }
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    *(f32*)(e + 0x10) = x;
    *(f32*)(e + 0x14) = y;
    *(f32*)(e + 0x18) = z;
    *(s32*)(e + 0xC) = 1;
    return e;
}

// 0x80160A28
// Flushes the four pending slots of each of the 8 entries (stride 0x70) of arg0.
// Returns arg0 unchanged.
u8* EffectHandlePool_FreeAll(u8* arg0) {
    u8* p = arg0;
    s32 i;
    for (i = 0; i < 8; i++) {
        RobotEvolution_FlushSlot(arg0, p, 0x00);
        RobotEvolution_FlushSlot(arg0, p, 0x1C);
        RobotEvolution_FlushSlot(arg0, p, 0x38);
        RobotEvolution_FlushSlot(arg0, p, 0x54);
        p += 0x70;
    }
    return arg0;
}
}

// The next two hand the object a vtable-like entry at +0x78 or +0x7C of the first word of a4.
// 0x801C3E7C
extern "C" void EffectTable_FreeTrail(s32 a3, u8* a4) {
    u8* t = *(u8**)a4;
    NodePool_FreeItem(*(u8**)(t + 0x78), a4);
}

// 0x801C3E88
extern "C" void EffectTable_FreeBeam(u8* a3, void* a4) {
    u8* t = *(u8**)a4;
    NodePool_FreeItem(*(u8**)(t + 0x7C), a4);
}

// 0x801C3E94
// Sets bits 0x2 and 0x8 of the word at +0x4 of a4.
extern "C" void EffectTable_StopTrail(s32 a3, u8* a4) {
    (void)a3;
    *(u32*)(a4 + 0x4) |= 0xAu;
}

extern "C" {
// 0x801C42A8
void EffectTrail_Restart(u8* arg0) {
    if (!(*(s32*)(arg0 + 0x4) & 1)) {
        memset(arg0 + 0xC, 0, 0x300);
        memset(arg0 + 0x30C, 0, 0x80);
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0x4) = *(s32*)(arg0 + 0x4) | 0x80;
    }
    *(f32*)(arg0 + 0x390) = lbl_805FFCB0;
    *(s32*)(arg0 + 0x4) = (*(s32*)(arg0 + 0x4) | 1) & ~2;
    *(f32*)(arg0 + 0x394) = lbl_805FFCB4;
    *(s32*)(arg0 + 0x39C) = 0;
}

// 0x801C5AAC
// Initializes an animation channel record from its source definition.
void EffectBeam_Init(u8* arg0, u8* arg1) {
    f32 zero = lbl_805FFCB0;
    f32 one = lbl_805FFCB4;
    *(s32*)(arg0 + 0x4) = 0;
    *(u8**)(arg0 + 0x0) = arg1;
    *(f32*)(arg0 + 0x8) = zero;
    *(f32*)(arg0 + 0xC) = zero;
    *(u32*)(arg0 + 0x10) = *(u32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x20) = zero;
    *(f32*)(arg0 + 0x24) = one;
    *(u32*)(arg0 + 0x28) = *(u32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x38) = one;
    *(f32*)(arg0 + 0x3C) = zero;
    u32 w = *(u32*)(arg1 + 0x4) & 0xFFFFFF;
    *(f32*)(arg0 + 0x50) = one;
    *(u32*)(arg0 + 0x40) = w;
    *(f32*)(arg0 + 0x54) = one;
    *(u32*)(arg0 + 0x58) = *(u32*)(arg1 + 0x4) & 0xFFFFFF;
}
}

// 0x801C5C60
// Sets bit 0x1 and clears bit 0x2 of the flags at +0x4.
extern "C" void EffectBeam_Start(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x4);
    flags |= 0x1u;
    flags &= ~0x2u;
    *(u32*)(a3 + 0x4) = flags;
}

extern "C" {
// Copies two float triples into the object (both current and target slots).
// 0x801C5C74
void EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b) {
    *(f32*)(obj + 0x44) = a[0];
    *(f32*)(obj + 0x14) = a[0];
    *(f32*)(obj + 0x48) = a[1];
    *(f32*)(obj + 0x18) = a[1];
    *(f32*)(obj + 0x4C) = a[2];
    *(f32*)(obj + 0x1C) = a[2];
    *(f32*)(obj + 0x5C) = b[0];
    *(f32*)(obj + 0x2C) = b[0];
    *(f32*)(obj + 0x60) = b[1];
    *(f32*)(obj + 0x30) = b[1];
    *(f32*)(obj + 0x64) = b[2];
    *(f32*)(obj + 0x34) = b[2];
}

// 0x801C7E9C
// Detaches an effect item from its manager: removes all part nodes, unlinks it, and frees its group when empty.
void EffectItem_Detach(u8* item, u8* mgr) {
    *(s32*)(item + 0x74) = 0;
    u8* list = *(u8**)(item + 0x60);
    u8* first = *(u8**)list;
    u8* cur;
    if (first != NULL) {
        cur = first + 8;
    } else {
        cur = NULL;
    }
    for (;;) {
        list = *(u8**)(item + 0x60);
        first = *(u8**)list;
        u8* head = (first == NULL) ? NULL : first + 8;
        if (head == NULL) break;
        u8* next = *(u8**)(cur - 4);
        u8* nextItem = (next != NULL) ? next + 8 : NULL;
        EffectOwner_ReleaseList(item, cur, mgr);
        cur = nextItem;
    }
    fn_801C9178(*(u8**)(mgr + 0x10), list);
    u8* owner = *(u8**)(mgr + 0x18);
    *(s32*)(mgr + 0x4) = *(s32*)(mgr + 0x4) - 1;
    u8* ownerFirst = *(u8**)(owner + 0x14);
    if (ownerFirst != NULL) {
        NodePool_FreeItem(owner, item);
        u8* group = *(u8**)(item + 0x68);
        if (group != NULL) {
            *(s32*)(group + 0x10) = *(s32*)(group + 0x10) - 1;
            **(s32**)(item + 0x6c) = 0;
            *(u8**)(item + 0x6c) = NULL;
            u8* g = *(u8**)(item + 0x68);
            if (*(s32*)(g + 0x10) == 0 && *(u8*)(g + 0x8) == 0) {
                u8* e = g;
                for (s32 i = 0; i < *(s32*)(g + 0xc); i++) {
                    u8* part = *(u8**)(e + 0x14);
                    if (part != NULL && ((*(u32*)(*(u8**)(part + 0x5c) + 0x1a8) >> 8) & 1)) {
                        EffectItem_Detach(part, mgr);
                    }
                    e += 4;
                }
                if (*(u8*)(g + 0x8) == 0) {
                    s32* slot = *(s32**)(g + 0x0);
                    if (slot != NULL) {
                        *slot = 0;
                        *(u8**)(g + 0x0) = NULL;
                    }
                    e = g;
                    for (s32 i = 0; i < *(s32*)(g + 0xc); i++) {
                        u8* part = *(u8**)(e + 0x14);
                        if (part != NULL) {
                            *(s32*)(part + 0x68) = 0;
                        }
                        e += 4;
                    }
                    e = g;
                    *(u8*)(g + 0x8) = 1;
                    for (s32 i = 0; i < *(s32*)(g + 0xc); i++) {
                        u32* part = *(u32**)(e + 0x14);
                        if (part != NULL) {
                            *part |= 4;
                        }
                        e += 4;
                    }
                    NodePool_FreeItem(*(u8**)(mgr + 0xc), g);
                    *(s32*)(mgr + 0x0) = *(s32*)(mgr + 0x0) - 1;
                }
            }
        }
    }
    if (*(s32*)(item + 0x78) != 0) {
        EffectHandlePool_Free((u8*)&(*(s32*)gEffectHandlePool), *(s32*)(item + 0x78));
        *(s32*)(item + 0x78) = 0;
    }
}

// 0x801C80E0
// Looks up the effect record with id `effect` in the manager's effect table (manager +0x1C ->
// table +0x10, count +0xC, 0xEC bytes per record, id in the first word; binary search when the
// table byte +0x14 says it is sorted, else linear) and spawns it at pos. Does nothing when the
// id is not found. (The asm returns SpawnEffectAtPos' pointer, or 0; declared void like its callers.)
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner) {
    if (effect == 0) return 0;
    u8* db = *(u8**)((u8*)fxMgr + 0x1C);
    s32 count = *(s32*)(db + 0xC);
    s32 found;
    if (*(u8*)(db + 0x14) != 0) {
        s32 lo = -1;
        s32 hi = count;
        while (hi - lo > 1) {
            s32 mid = (hi + lo) / 2;
            u32 key = *(u32*)(*(u8**)(db + 0x10) + mid * 0xEC);
            if (effect <= key) hi = mid;
            if (effect > key) lo = mid;
        }
        // The original reads the record at `hi` even when hi == count; that is guarded here.
        if (hi < count && effect == *(u32*)(*(u8**)(db + 0x10) + hi * 0xEC)) found = hi;
        else found = -1;
    } else {
        found = -1;
        for (s32 i = 0; i < count; i++) {
            if (effect == *(u32*)(*(u8**)(db + 0x10) + i * 0xEC)) {
                found = i;
                break;
            }
        }
    }
    u8* rec = NULL;
    if (found >= 0) rec = *(u8**)(db + 0x10) + found * 0xEC;
    if (rec == NULL) return 0;
    return SpawnEffectAtPos((u8*)fxMgr, (u8*)rec, pos, owner);
}

// 0x801C81D8
// Spawns an effect (a record with a count at +4 and 0x1C-byte emitter entries from +0xC) in the effect
// manager. Fails (0) when the pool limit would be exceeded. Each emitter entry gets its effect object
// (initialised by ParticleEffect_Init at pos); infinite-life emitters without an owner are refused with a log
// message. owner, when given, receives the new effect record. Returns 1 on success.
BOOL SpawnEffectAtPos(u8* mgr, u8* effect, const f32* pos, u8** owner) {
    if (effect == NULL) return 0;
    if (*(s32*)(mgr + 4) + *(s32*)(effect + 4) > **(s32**)(mgr + 0x18)) return 0;

    *(s32*)(mgr + 0) += 1;
    u8* node = (u8*)NodePool_AllocItem(*(void**)(mgr + 0xC));
    if (node == NULL) {
        *(s32*)(mgr + 0) -= 1;
        return 0;
    }
    *(u8**)(node + 4) = effect;
    s32 count = *(s32*)(effect + 4);
    *(s32*)(node + 0xC) = count;
    *(s32*)(node + 0x10) = count;
    *(u8*)(node + 8) = 0;
    *(u8***)(node + 0) = owner;

    for (s32 i = 0; i < *(s32*)(effect + 4); i++) {
        u8* desc = *(u8**)(effect + i * 0x1C + 0xC);
        f32 life = *(f32*)(desc + 0x184);
        if (!(life >= 0.0f) && owner == NULL) {
            char buf[0x230];
            SysSprintf(buf, "EmitterDesc error: %s : attempting to add infinite life emitter without an owner.",
                       FormatHashString(*(u32*)(desc + 4)));
            *(u8**)(node + 0x14 + i * 4) = NULL;
        } else {
            u8* fx = NULL;
            u8* pool = *(u8**)(mgr + 0x18);
            if (*(s32*)(mgr + 4) < *(s32*)pool) {
                fx = (u8*)NodePool_AllocItem(pool);
                if (fx != NULL) {
                    ParticleEffect_Init(fx, desc, pos, mgr);
                    *(u32*)fx |= 2;
                }
            }
            *(u8**)(node + 0x14 + i * 4) = fx;
            if (fx != NULL) {
                *(u8**)(fx + 0x68) = node;
                *(u8**)(*(u8**)(node + 0x14 + i * 4) + 0x6C) = node + 0x14 + i * 4;
                *(u8**)(*(u8**)(node + 0x14 + i * 4) + 0x70) = effect + 0xC + i * 0x1C;
            }
        }
    }
    if (owner != NULL) *owner = node;
    return 1;
}

// 0x801C83AC
// Removes an effect group (item) from the effect manager once none of its members are alive:
// notifies each member, unlinks it, clears the members' back references and drops the group.
void ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item) {
    if (item == NULL) return;
    for (s32 i = 0; i < *(s32*)(item + 0xC); i++) {
        u8* m = *(u8**)(item + 0x14 + i * 4);
        if (m != NULL) EffectItem_Detach(m, mgr);
    }
    if (*(u8*)(item + 0x8) != 0) return;
    s32* link = *(s32**)(item + 0x0);
    if (link != NULL) {
        *link = 0;
        *(s32**)(item + 0x0) = NULL;
    }
    for (s32 i = 0; i < *(s32*)(item + 0xC); i++) {
        u8* m = *(u8**)(item + 0x14 + i * 4);
        if (m != NULL) *(s32*)(m + 0x68) = 0;
    }
    NodePool_FreeItem(*(void**)(mgr + 0xC), item);
    *(s32*)(mgr + 0x0) = *(s32*)(mgr + 0x0) - 1;
}

// 0x801C85F0
// Spawns count particle effects along the segment obj+0x10 -> obj+0x20 (xyz + a 4th "w"
// channel), optionally offset by the emitter's local-space offsets in its config (+0x3C..+0x48).
// The count is re-derived from the segment length when the step would be too long.
void ParticleEffect_SpawnAlongSegment(u8* obj, s32 count, void* fxMgr) {
    u8* cfg = *(u8**)(obj + 0x5C);
    f32 inv = 1.0f / (f32)count;
    f32 pos[4] = { *(f32*)(obj + 0x10), *(f32*)(obj + 0x14), *(f32*)(obj + 0x18), *(f32*)(obj + 0x1C) };
    f32 step[4];
    for (s32 i = 0; i < 4; i++) step[i] = (*(f32*)(obj + 0x20 + i * 4) - *(f32*)(obj + 0x10 + i * 4)) * inv;

    s32 noOffset = 0;
    if (*(f32*)(cfg + 0x3C) <= 0.0001f && *(f32*)(cfg + 0x3C) >= -0.0001f &&
        *(f32*)(cfg + 0x40) <= 0.0001f && *(f32*)(cfg + 0x40) >= -0.0001f &&
        *(f32*)(cfg + 0x44) <= 0.0001f && *(f32*)(cfg + 0x44) >= -0.0001f &&
        *(f32*)(cfg + 0x48) <= 0.0001f && *(f32*)(cfg + 0x48) >= -0.0001f) {
        noOffset = 1;
    }
    if (!noOffset) {
        f32 c0 = *(f32*)(cfg + 0x3C);
        f32 c1 = *(f32*)(cfg + 0x40);
        f32 c2 = *(f32*)(cfg + 0x44);
        f32 cw = *(f32*)(cfg + 0x48);
        // end point offset along the +0x40 direction
        Vec3 oe = EmitterOffset((f32*)(obj + 0x40), c0, c1, c2);
        f32 end[4] = { oe.x + *(f32*)(obj + 0x20), oe.y + *(f32*)(obj + 0x24),
                       oe.z + *(f32*)(obj + 0x28), cw + *(f32*)(obj + 0x2C) };
        // start point offset along the +0x30 direction
        Vec3 os = EmitterOffset((f32*)(obj + 0x30), c0, c1, c2);
        pos[0] = os.x + *(f32*)(obj + 0x10);
        pos[1] = os.y + *(f32*)(obj + 0x14);
        pos[2] = os.z + *(f32*)(obj + 0x18);
        pos[3] = cw + *(f32*)(obj + 0x1C);
        f32 inv2 = 1.0f / (f32)count;
        step[0] = (end[0] - pos[0]) * inv2;
        step[1] = (end[1] - pos[1]) * inv2;
        step[2] = (end[2] - pos[2]) * inv2;
        step[3] = (end[3] - pos[3]) * inv2;
    }

    cfg = *(u8**)(obj + 0x5C);
    if (step[2] * step[2] + (step[0] * step[0] + step[1] * step[1]) > *(f32*)(cfg + 0x1D0)) {
        f32 dx = *(f32*)(obj + 0x20) - *(f32*)(obj + 0x10);
        f32 dy = *(f32*)(obj + 0x24) - *(f32*)(obj + 0x14);
        f32 dz = *(f32*)(obj + 0x28) - *(f32*)(obj + 0x18);
        f32 dw = *(f32*)(obj + 0x2C) - *(f32*)(obj + 0x1C);
        f32 l2 = dz * dz + (dx * dx + dy * dy);
        f32 len = 0.0f;
        if (l2 > 0.0f) len = sqrtf(l2);  // original: frsqrte with two Newton steps
        count = (s32)(len / *(f32*)(cfg + 0x1CC));
        f32 inv3 = 1.0f / (f32)count;
        step[0] = dx * inv3;
        step[1] = dy * inv3;
        step[2] = dz * inv3;
        step[3] = dw * inv3;
    }

    f32 sx = step[0], sy = step[1], sz = step[2], sw = step[3];
    for (s32 i = 0; i < count; i++) {
        void* item = NodeList_AllocFromFreeList(*(void**)(obj + 0x60));
        if (item == NULL) {
            s32 c = lbl_805FB718;
            lbl_805FB718 = c + 1;
            if (c % 100 == 0) lbl_805FB718 = 0;
            return;
        }
        lbl_805FB718 = 0;
        Particle_InitFromEmitter(item, obj, pos, fxMgr);
        *(s32*)(obj + 0x64) += 1;
        pos[0] = pos[0] + sx;
        pos[1] = pos[1] + sy;
        pos[2] = pos[2] + sz;
        pos[3] = pos[3] + sw;
    }
}

// 0x801C9D74
// Detaches every effect item in the manager's list (+0x18 owner, first node at +0x14).
void ParticleEffectMgr_DetachAll(u8* mgr) {
    u8* first = *(u8**)(*(u8**)(mgr + 0x18) + 0x14);
    u8* cur;
    if (first != NULL) {
        cur = first + 8;
    } else {
        cur = NULL;
    }
    while (cur != NULL) {
        u8* next = *(u8**)(cur - 4);
        u8* nextItem;
        if (next != NULL) {
            nextItem = next + 8;
        } else {
            nextItem = NULL;
        }
        EffectItem_Detach(cur, mgr);
        cur = nextItem;
    }
}

// 0x801ED130
// Frees the effect item in each of the 8 slots of every 0xC8-byte row, clearing the slot fields.
void EffectRows_FreeAllItems(u8* p) {
    s32 row = 0;
    s32 rowOff = 0;
    while (row < *(s32*)(p + 0x0)) {
        if (row >= 0 && row < *(s32*)(p + 0x0)) {
            s32 col = 0;
            s32 colOff = 0;
            do {
                u8* item = *(u8**)(*(u8**)(p + 0x4) + (colOff + rowOff) + 0x88);
                if (item != NULL) {
                    ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
                    s32 off = colOff + rowOff;
                    *(s32*)(*(u8**)(p + 0x4) + off + 0x88) = 0;
                    *(s32*)(*(u8**)(p + 0x4) + off + 0x68) = 0;
                    *(s32*)(*(u8**)(p + 0x4) + off + 0xa8) = 0;
                }
                col++;
                colOff += 4;
            } while (col < 8);
        }
        rowOff += 0xc8;
        row++;
    }
}
}

// 0x8021659C
extern "C" void EffectOnHit(void*, void*) {}

extern "C" {
void  ColorRampFade_Update(u8* p, f32 dt);                              // 0x8015F224

void  FrameFx_UpdateEvents(u8* p);                                      // 0x80160808

void  FrameFx_StepSlot(u8* mgr, s32 a, u8* slot, u8* state, f32* dt, u32 b);  // 0x8016120C (jump table)

void  WaterFx_StepHeightField(u8* p);                                      // 0x80161464

extern u8  gLightFogSettings[];   // 0x8040D500

extern f32 lbl_805FF2C4;     // 0x805FF2C4 (1.0f)

extern f32 lbl_805FF2C8;     // 0x805FF2C8 (0.0f)

extern f32 lbl_805FF350;     // 0x805FF350 (fixed step, 1/30)

s32    EffectHandlePool_Alloc(u8* p);                                               // 0x801604FC

u8* EffectHandlePool_Find(u8* table, s32 handle, f32* v);                                // 0x8016056C

u8*    EffectHandlePool_SetValue(u8* p, s32 h, f32 v);                                 // 0x8016060C

void   EffectHandlePool_AllocWithVec(u8* p, f32* v, f32 a);                                // 0x80160650
}

extern "C" {
// 0x80161A28
// Per-frame update of the effect manager: steps every active slot (0x40 slots of 0xD8 bytes)
// by dt until it finishes (state 4) or the time runs out, then advances the fixed-step counter.
void EffectManager_Update(u8* arg0, f32 dt) {
    f32 rem;
    f32 zero;

    FrameFx_UpdateEvents(gEffectHandlePool);
    *(s32*)(arg0 + 0x3614) = 0;
    zero = lbl_805FF2C8;
    u8* slot = arg0;
    for (s32 i = 0; i < 0x40; i++, slot += 0xD8) {
        if (*(s32*)(slot + 0xD0) != 0) {
            rem = dt;
            while (*(s32*)(slot + 0xD0) != 4 && rem > zero) {
                FrameFx_StepSlot(arg0, *(s32*)(slot + 0xC4), slot, slot + 0xD0, &rem, *(u8*)(slot + 0xD4));
            }
            if (*(s32*)(slot + 0xD0) == 4) {
                s32 gen = *(s32*)(slot + 0xC0) + 0x40;
                *(s32*)(slot + 0xC0) = gen;
                *(s32*)(slot + 0xD0) = 0;
                *(s32*)(slot + 0xC8) = *(s32*)(arg0 + 0x3600);
                *(s32*)(arg0 + 0x3600) = gen & 0x3F;
            }
        }
    }
    if (*(s32*)(arg0 + 0x3614) != 0) {
        *(s32*)(arg0 + 0x40BC) = 0;
    }
    if (*(s32*)(arg0 + 0x40BC) == 0) {
        f32 step = lbl_805FF2C4;
        if (step >= dt) {
            step = dt;
        }
        f32 fixed = lbl_805FF350;
        *(f32*)(arg0 + 0x40C0) = *(f32*)(arg0 + 0x40C0) + step;
        while (*(f32*)(arg0 + 0x40C0) >= fixed) {
            WaterFx_StepHeightField(arg0);
        }
    } else {
        *(f32*)(arg0 + 0x40C0) = lbl_805FF2C8;
    }
    ColorRampFade_Update(gLightFogSettings, dt);
}

// 0x801C7B20
// Initialises a particle effect instance fx from its descriptor desc (spawn position pos[4]) owned by
// manager mgr: timing/scale fields, position, a slot taken from the manager's slot ring (fx+0x60),
// optional effect handles for light (+0x78) and a pooled marker; bumps the manager's live count.
// Returns fx.
u8* ParticleEffect_Init(u8* fx, u8* desc, const f32* pos, u8* mgr) {
    *(s32*)(fx + 0x7C) = 0;
    if ((*(u32*)(desc + 0x1A8) >> 6) & 1) {
        f32 one = 1.0f;
        *(u32*)(fx + 0x0) |= 1;
        f32 d = *(f32*)(desc + 0x140);
        *(f32*)(fx + 0x50) = d;
        *(f32*)(fx + 0x54) = d;
        *(f32*)(fx + 0xC) = one / d;
        f32 e = *(f32*)(desc + 0x184) * *(f32*)(desc + 0x13C);
        f32 span = *(f32*)(desc + 0x144) - *(f32*)(desc + 0x140);
        *(f32*)(fx + 0x58) = span * (one / e);
    } else {
        *(s32*)(fx + 0x0) = 0;
        f32 d = *(f32*)(desc + 0x170);
        *(f32*)(fx + 0x50) = d;
        *(f32*)(fx + 0x54) = d;
        *(f32*)(fx + 0x58) = 0.0f;
        *(f32*)(fx + 0xC) = 1.0f / d;
    }
    *(f32*)(fx + 0x4) = *(f32*)(fx + 0xC) + *(f32*)(desc + 0x38);
    f32 life = *(f32*)(desc + 0x184);
    if (life < 0.0f) *(f32*)(fx + 0x8) = -1.0f;
    else             *(f32*)(fx + 0x8) = life + *(f32*)(desc + 0x38);

    f32 c0 = *(f32*)(desc + 0x6C);
    f32 c1 = *(f32*)(desc + 0x70);
    f32 c2 = *(f32*)(desc + 0x74);
    f32 c3 = *(f32*)(desc + 0x78);
    u32 flags = *(u32*)(fx + 0x0);
    *(f32*)(fx + 0x30) = c0;
    *(f32*)(fx + 0x34) = c1;
    *(f32*)(fx + 0x38) = c2;
    *(f32*)(fx + 0x3C) = c3;
    *(f32*)(fx + 0x40) = c0;
    *(f32*)(fx + 0x44) = c1;
    *(f32*)(fx + 0x48) = c2;
    *(f32*)(fx + 0x4C) = c3;
    f32 p0 = *(f32*)(desc + 0x2C) + pos[0];
    f32 p1 = *(f32*)(desc + 0x30) + pos[1];
    f32 p2 = *(f32*)(desc + 0x34) + pos[2];
    f32 p3 = *(f32*)(desc + 0x38) + pos[3];
    *(f32*)(fx + 0x10) = p0;
    *(f32*)(fx + 0x14) = p1;
    *(f32*)(fx + 0x18) = p2;
    *(f32*)(fx + 0x1C) = p3;
    *(f32*)(fx + 0x20) = p0;
    *(f32*)(fx + 0x24) = p1;
    *(f32*)(fx + 0x28) = p2;
    *(f32*)(fx + 0x2C) = p3;
    *(u8**)(fx + 0x5C) = desc;
    *(u32*)(fx + 0x0) = flags & ~4u;
    *(s32*)(fx + 0x64) = 0;

    // take a free slot from the manager's ring (pool at mgr+0x10: +0 size, +4 cursor, +8 used flags, +0xC ids)
    u8* pool = *(u8**)(mgr + 0x10);
    s32 idx = *(s32*)(pool + 0x4);
    s32 wrapped = 0;
    s32 id;
    for (;;) {
        if (wrapped == 1 && idx == *(s32*)(pool + 0x4)) { id = 0; break; }
        if (idx == *(s32*)(pool + 0x0)) { idx = 0; wrapped = 1; }
        s32* used = *(s32**)(pool + 0x8);
        s32 at = idx;
        if (used[at] == 0) {
            used[at] = 1;
            idx++;
            *(s32*)(pool + 0x4) = idx % *(s32*)(pool + 0x0);
            id = (*(s32**)(pool + 0xC))[at];
            break;
        }
        idx++;
    }
    *(s32*)(fx + 0x60) = id;

    if (*(f32*)(desc + 0x1B8) > 0.0f) {
        f32 v[3];
        v[0] = *(f32*)(fx + 0x10);
        v[1] = *(f32*)(fx + 0x14);
        v[2] = *(f32*)(fx + 0x18);
        EffectHandlePool_AllocWithVec(gEffectHandlePool, v, *(f32*)(desc + 0x1B8));
    }
    f32 glow = *(f32*)(desc + 0x1B4);
    if (glow > 0.0f) {
        *(s32*)(fx + 0x78) = EffectHandlePool_Alloc(gEffectHandlePool);
        f32 v[3];
        v[0] = *(f32*)(fx + 0x10);
        v[1] = *(f32*)(fx + 0x14);
        v[2] = *(f32*)(fx + 0x18);
        EffectHandlePool_Find(gEffectHandlePool, *(s32*)(fx + 0x78), v);
        EffectHandlePool_SetValue(gEffectHandlePool, *(s32*)(fx + 0x78), glow);
    } else {
        *(s32*)(fx + 0x78) = 0;
    }
    *(s32*)(fx + 0x74) = 0;
    *(s32*)(mgr + 0x4) = *(s32*)(mgr + 0x4) + 1;
    return fx;
}
}

#include "port/port.h"
#include "engine/engine.h"
#include "engine/rend.h"

extern "C" {
void ParticleEffect_SpawnAlongSegment(u8* obj, s32 count, void* fxMgr);                          // 0x801C85F0 (spawns count particles)

extern f32 lbl_805FF2B4;    // 0x805FF2B4 (0.75)

void* EventPost(s32 id, void* sender);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0

u32 fn_801F38F8(u8* a3);                             // 0x801F38F8

void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                   // 0x801C83AC

void  fn_801C849C(u8* mgr, u8* item);                   // 0x801C849C

void   ListMoveNodeToTail(u8* list, u8* node);                        // 0x801EBDF0
}

extern "C" void EffectItem_Detach(u8*, u8*);

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

// Builds the orthonormal frame (w, n, m) around the direction v (n = v normalised, w = n x up with
// up = +Z, or +Y when n is parallel to it, m = w x n) and applies it to d:
// out = w * d[0] + n * d[1] + m * d[2].
static void FrameTransform(const f32* v, const f32* d, f32* out) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 r = RSqrtRefined(len2);
        nx = v[0] * r;
        ny = v[1] * r;
        nz = v[2] * r;
    }
    f32 ux = 0.0f, uy = 0.0f, uz = 1.0f;
    f32 dot = fabsf(uz * nz + (ux * nx + uy * ny)) - 1.0f;
    if (dot > -0.0001f && dot < 0.0001f) {
        ux = 0.0f;
        uy = 1.0f;
        uz = 0.0f;
    }
    f32 wx = ny * uz - nz * uy;
    f32 wy = nz * ux - nx * uz;
    f32 wz = nx * uy - ny * ux;
    f32 mx = wy * nz - wz * ny;
    f32 my = wz * nx - wx * nz;
    f32 mz = wx * ny - wy * nx;
    out[0] = 0.0f + (mx * d[2] + (wx * d[0] + nx * d[1]));
    out[1] = 0.0f + (my * d[2] + (wy * d[0] + ny * d[1]));
    out[2] = 0.0f + (mz * d[2] + (wz * d[0] + nz * d[1]));
}

extern "C" {
// 0x80161464
// One step of the water height-field simulation: each cell's front-buffer neighbours (and
// itself) are summed into the back buffer (>>2 minus old value), then the buffers swap and
// everything is damped by 0.75. Sets the "settled" flag at +0x40BC when all heights are zero
// and decreases the timer at +0x40C0 by one fixed step.
void WaterFx_StepHeightField(u8* arg0) {
    s32 i, j, k;
    s32 acc = 0;
    s32 cur;
    f32 damp;

    for (i = 1; i < 0x13; i++) {
        u8* row = arg0 + i * 0x44;
        s32 off = 2;
        for (j = 0; j < 0x10; j++) {
            u8* p;
            u8* q;
            s32 sum;

            cur = *(s32*)(arg0 + 0x40B8);
            p = row + off + cur * 0x550;
            q = row + off + (cur ^ 1) * 0x550;
            off += 2;
            sum = *(s16*)(p + 0x3616) + *(s16*)(p + 0x361A) + *(s16*)(p + 0x35D4) + *(s16*)(p + 0x365C);
            *(s16*)(q + 0x3618) = (s16)((sum >> 2) - *(s16*)(q + 0x3618));
            acc |= sum;

            cur = *(s32*)(arg0 + 0x40B8);
            p = row + off + cur * 0x550;
            q = row + off + (cur ^ 1) * 0x550;
            sum = *(s16*)(p + 0x3616) + *(s16*)(p + 0x361A) + *(s16*)(p + 0x35D4) + *(s16*)(p + 0x365C);
            *(s16*)(q + 0x3618) = (s16)((sum >> 2) - *(s16*)(q + 0x3618));
            acc |= sum;
            off += 2;
        }
    }

    damp = lbl_805FF2B4;
    *(s32*)(arg0 + 0x40B8) ^= 1;

    for (i = 0; i < 0x14; i++) {
        u8* row = arg0 + i * 0x44;
        for (j = 0; j < 4; j++) {
            u8* base = row + j * 0x10;
            for (k = 0; k < 8; k++) {
                u8* p = base + *(s32*)(arg0 + 0x40B8) * 0x550;
                s32 v = (s32)((f32)*(s16*)(p + 0x3618 + k * 2) * damp);
                *(s16*)(p + 0x3618 + k * 2) = (s16)v;
                acc |= v;
            }
        }
        {
            u8* tail = row + 0x40 + *(s32*)(arg0 + 0x40B8) * 0x550;
            s32 v;

            v = (s32)((f32)*(s16*)(tail + 0x3618) * damp);
            *(s16*)(tail + 0x3618) = (s16)v;
            acc |= v;
            v = (s32)((f32)*(s16*)(tail + 0x361A) * damp);
            *(s16*)(tail + 0x361A) = (s16)v;
            acc |= v;
        }
    }

    *(s32*)(arg0 + 0x40BC) = (acc == 0);
    *(f32*)(arg0 + 0x40C0) = *(f32*)(arg0 + 0x40C0) - lbl_805FF350;
}
}

// 0x801C85E0
extern "C" void ParticleEffectMgr_DetachItem(u8* a3, u8* a4) { EffectItem_Detach(a4, a3); }

extern "C" {
// 0x801C9178
// Removes a node from a list. obj holds a count at +0, a table of list pointers at +0xC and
// a parallel slot table at +8. If list is found in the table, its slot is cleared and every
// node of list is removed via ListMoveNodeToTail (walking the next pointer at node+4).
void fn_801C9178(u8* obj, u8* list) {
    s32 count = *(s32*)(obj + 0x0);
    s32 found = -1;
    s32 i;
    for (i = 0; i < count; i++) {
        if (((u8**)*(u8**)(obj + 0xC))[i] == list) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        ((s32*)*(u8**)(obj + 0x8))[found] = 0;
        u8* cur = NULL;
        if (*(u8**)list != NULL) {
            cur = *(u8**)list + 8;
        }
        while (*(u8**)list != NULL) {
            u8* nextNode = *(u8**)(cur - 4);
            u8* nextCur = NULL;
            if (nextNode != NULL) {
                nextCur = nextNode + 8;
            }
            ListMoveNodeToTail(list, cur);
            cur = nextCur;
        }
    }
}

// 0x801C9260
// Emitter step for a particle emitter node (def at +0x5C). Does nothing when the node is disabled
// (flag 0x4), not active (flag 0x2 clear) or its timer at +0x4 is above zero. Otherwise works out
// how many spawn intervals (+0xC) fit in the elapsed negative time, rewinds the timer, derives the
// movement since the previous frame (corrected by frames built around the direction vectors at
// +0x40 and +0x30 unless the def offsets at +0x3C..0x48 are all near zero), scales the spawn count
// by how far the emitter moved against def+0x1E0, clamps it to 100 and the def cap (+0x1AC), spawns
// that many particles with ParticleEffect_SpawnAlongSegment and latches the current position/direction as the previous.
// arg1 (owner / fxMgr) is forwarded to ParticleEffect_SpawnAlongSegment; farg0 (dt) is unused.
void ParticleEmitter_SpawnParticles(u8* arg0, u8* arg1, f32 farg0) {
    u32 flags = *(u32*)arg0;
    if (flags & 4) return;
    f32 t = *(f32*)(arg0 + 0x4);
    if (!(t <= 0.0f)) return;
    if (!(flags & 2)) return;

    f32 negT = -t;
    f32 interval = *(f32*)(arg0 + 0xC);
    s32 n = (s32)(1.0f + negT / interval);
    u8* def = *(u8**)(arg0 + 0x5C);

    f32 delta[4];
    delta[0] = *(f32*)(arg0 + 0x10) - *(f32*)(arg0 + 0x20);
    delta[1] = *(f32*)(arg0 + 0x14) - *(f32*)(arg0 + 0x24);
    delta[2] = *(f32*)(arg0 + 0x18) - *(f32*)(arg0 + 0x28);
    delta[3] = *(f32*)(arg0 + 0x1C) - *(f32*)(arg0 + 0x2C);
    *(f32*)(arg0 + 0x4) = interval - (negT - (f32)(n - 1) * interval);

    f32 o0 = *(f32*)(def + 0x3C);
    f32 o1 = *(f32*)(def + 0x40);
    f32 o2 = *(f32*)(def + 0x44);
    f32 o3 = *(f32*)(def + 0x48);
    bool offsetZero = o0 <= 0.0001f && o0 >= -0.0001f && o1 <= 0.0001f && o1 >= -0.0001f &&
                      o2 <= 0.0001f && o2 >= -0.0001f && o3 <= 0.0001f && o3 >= -0.0001f;
    if (!offsetZero) {
        f32 d[3];
        d[0] = *(f32*)(def + 0x2C);
        d[1] = *(f32*)(def + 0x30);
        d[2] = *(f32*)(def + 0x34);
        f32 d3 = *(f32*)(def + 0x38);
        f32 prev[3];
        f32 cur[3];
        FrameTransform((f32*)(arg0 + 0x40), d, prev);
        FrameTransform((f32*)(arg0 + 0x30), d, cur);
        f32 p0 = prev[0] + *(f32*)(arg0 + 0x20);
        f32 p1 = prev[1] + *(f32*)(arg0 + 0x24);
        f32 p2 = prev[2] + *(f32*)(arg0 + 0x28);
        f32 p3 = d3 + *(f32*)(arg0 + 0x2C);
        f32 c0 = cur[0] + *(f32*)(arg0 + 0x10);
        f32 c1 = cur[1] + *(f32*)(arg0 + 0x14);
        f32 c2 = cur[2] + *(f32*)(arg0 + 0x18);
        f32 c3 = d3 + *(f32*)(arg0 + 0x1C);
        delta[0] = c0 - p0;
        delta[1] = c1 - p1;
        delta[2] = c2 - p2;
        delta[3] = c3 - p3;
    }

    f32 scale;
    f32 ref = *(f32*)(def + 0x1E0);
    if (ref == 0.0f) {
        scale = 1.0f;
    } else {
        f32 dist2 = delta[2] * delta[2] + (delta[0] * delta[0] + delta[1] * delta[1]);
        if (dist2 < ref * ref) {
            scale = 1.0f;
        } else {
            f32 dist = 0.0f;
            if (dist2 > 0.0f) dist = (f32)sqrt((f64)dist2);
            scale = dist / ref;
            if (!(scale > 1.0f)) scale = 1.0f;
        }
    }

    s32 cnt = (s32)((f32)n * scale);
    s32 cap = *(s32*)(def + 0x1AC);
    if (cap > 0) {
        s32 live = *(s32*)(arg0 + 0x64);
        if (cnt + live > cap) cnt = cap - live;
    }
    if (cnt > 0x64) cnt = 0x64;
    if (cnt < 0) cnt = 0;
    if (cnt > 0) ParticleEffect_SpawnAlongSegment(arg0, cnt, arg1);  // arg1 (owner / fxMgr) is passed through unchanged

    f32 px = *(f32*)(arg0 + 0x10);
    *(f32*)(arg0 + 0x20) = px;
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x1C);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg0 + 0x30);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg0 + 0x34);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x38);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x3C);
    if (*(s32*)(arg0 + 0x78) != 0) {
        f32 pos[3];
        pos[0] = px;
        pos[1] = *(f32*)(arg0 + 0x14);
        pos[2] = *(f32*)(arg0 + 0x18);
        EffectHandlePool_Find(gEffectHandlePool, *(s32*)(arg0 + 0x78), pos);
    }
}

// 0x801DBF3C
// Spawns effect a1 attached to an entity (only if it has no owner at +0xA8): posts event 0x6A
// (or 0x69 with the handle at +0x30) and spawns the effect at the entity (a2 = 0) or its
// state position (a2 = 1).
void SpawnAttachedParticle(void* a0, u32 a1, u32 a2) {
    u8* e = (u8*)a0;
    if (e == NULL || *(s32*)(e + 0xA8) != 0) return;
    if (fn_801F38F8(e) != 0) {
        u8* ev = (u8*)EventPost(0x6A, e);
        if (ev != NULL) {
            *(u32*)(ev + 0x4) = a1;
            *(s32*)(ev + 0x8) = 1;
            *(u32*)(ev + 0xC) = a2;
        }
    } else if (*(s32*)(e + 0x30) != -1) {
        u8* ev = (u8*)EventPost(0x69, NULL);
        if (ev != NULL) {
            *(u32*)(ev + 0x8) = a1;
            *(s32*)(ev + 0xC) = 1;
            *(s32*)(ev + 0x4) = *(s32*)(e + 0x30);
            *(u32*)(ev + 0x10) = a2;
        }
    }
    f32 pos[4];
    if (a2 == 0) {
        pos[0] = *(f32*)(e + 0x18);
        pos[1] = *(f32*)(e + 0x1C);
        pos[2] = *(f32*)(e + 0x20);
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a1, pos, (u8**)(e + 0xA8));
    } else if (a2 == 1) {
        u8* st = *(u8**)(e + 0x4);
        pos[0] = *(f32*)(st + 0x0);
        pos[1] = *(f32*)(st + 0x4);
        pos[2] = *(f32*)(st + 0x8);
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a1, pos, (u8**)(e + 0xA8));
    }
}

// 0x801DC088
// Detaches the particle effect stored at +0xA8: posts a stop event (0x6A when fn_801F38F8 says
// so, else 0x69 if the id at +0x30 is valid) and releases the effect via the manager.
void UnspawnAttachedParticle(void* a0, u32 a1) {
    u8* p = (u8*)a0;
    if (p != NULL && *(s32*)(p + 0xA8) != 0) {
        if (fn_801F38F8(p) != 0) {
            u8* ev = (u8*)EventPost(0x6A, p);
            if (ev != NULL) {
                *(s32*)(ev + 0x4) = 0;
                *(s32*)(ev + 0x8) = (a1 != 0) ? 2 : 3;
            }
        } else if (*(s32*)(p + 0x30) != -1) {
            u8* ev = (u8*)EventPost(0x69, NULL);
            if (ev != NULL) {
                *(s32*)(ev + 0x8) = 0;
                *(s32*)(ev + 0xC) = (a1 != 0) ? 2 : 3;
                *(s32*)(ev + 0x4) = *(s32*)(p + 0x30);
            }
        }
        if (a1 != 0) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(p + 0xA8));
        } else {
            fn_801C849C(gParticleEffectMgr, *(u8**)(p + 0xA8));
        }
        *(s32*)(p + 0xA8) = 0;
    }
}

// 0x801ECD1C
// Entry arg1 (0xC8-byte records) gets its item at +0x88 released via the effect manager (arg2 != 0 selects
// ParticleEffectMgr_ReleaseGroup, else fn_801C849C) and its slots cleared; if no item is held, clears the +0x68 flag.
void fn_801ECD1C(u8* arg0, s32 arg1, s32 arg2) {
    if (arg1 >= 0 && arg1 < *(s32*)arg0) {
        s32 off = arg1 * 0xC8;
        u8* rec = *(u8**)(arg0 + 0x4) + off;
        u8* item = *(u8**)(rec + 0x88);
        if (item != NULL) {
            if (arg2 != 0) {
                ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
            } else {
                fn_801C849C(gParticleEffectMgr, item);
            }
            rec = *(u8**)(arg0 + 0x4) + off;
            *(void**)(rec + 0x88) = NULL;
            *(s32*)(rec + 0x68) = 0;
            *(s32*)(rec + 0xA8) = 0;
            return;
        }
        if (*(s32*)(rec + 0x68) != 0) {
            *(s32*)(rec + 0x68) = 0;
            *(s32*)(*(u8**)(arg0 + 0x4) + off + 0xA8) = 0;
        }
    }
}
}

extern "C" {
// 0x801C37F4
void fn_801C37F4(u8* arg0) {
    *(u8*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(u8*)(arg0 + 0x28) = 0;
    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0x0) = 1;
    *(u8*)(arg0 + 0x1) = 0;
    *(u8*)(arg0 + 0x2) = 0;
    *(u8*)(arg0 + 0x3) = 0;
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x5) = 0;
    *(u8*)(arg0 + 0x6) = 1;
    *(f32*)(arg0 + 0x8) = lbl_805FFCB0;
    *(f32*)(arg0 + 0xC) = lbl_805FFCB4;
}
}
