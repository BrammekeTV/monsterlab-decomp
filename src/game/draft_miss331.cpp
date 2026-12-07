// Spike / lightning helper objects around 0x800D02C0 and 0x800ED944.
#include "types.h"
#include <math.h>

extern "C" {
u32   RandomU32(void);                                                      // 0x80143460
void* SpawnHelper(void* owner, s32 arg);                                    // 0x8000C478

s32   Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200

void  fn_801B55F4(u8* obj, u8* out, s32 idx);                               // 0x801B55F4
void* EntityHandle_Resolve(void* anim, s32 a);                                       // 0x801B7198
u8*   Lightning_CreateStrand(u8* list, s32 a, u8* b, u8* c, s32 d, s32 e);             // 0x801BE620 (spawns a list entry, returns it)
void  LightningTree_Free(u8* list, u8* item);                                      // 0x801BF398 (removes an entry from the list)
s32   NodeRef_IsValid(u8* ref);                                                 // 0x801ED368
s32   fn_801ED538(u8* ref);                                                 // 0x801ED538
void  NodeRef_GetPosition(f32* out, u8* ref);                                       // 0x801ED788

}

extern "C++" u8* fn_801B55A8(u8* ent);   // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern u8 gEffectEntryList[];   // 0x8047C790 (effect entry list)

static const f32 kU32ToUnit = 2.3283064e-10f;   // 1 / 2^32

// Normalizes (x, y, z) into out; a zero-length vector gives (0, 0, 0).
static void Normalize3(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = (z * z) + ((x * x) + (y * y));
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

// Reads a locator's 12 floats (+0x38..+0x64 of a 0xC8-byte record, or from the object's locator
// table) for the reference stored at p+off (flags u16, index byte at off+2). False if invalid.
static bool FetchLocator(u8* world, u8* p, s32 off, f32* out) {
    u16 fl = *(u16*)(p + off);
    s32 idx = (fl & 1) ? *(u8*)(p + off + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(world)) {
            fn_801B55F4(world, (u8*)out, idx);
            return true;
        }
        return false;
    }
    idx = (fl & 2) ? *(u8*)(p + off + 2) : -1;
    if (idx == -1) return false;
    u8* rec = *(u8**)(world + 0x98) + idx * 0xC8;
    for (s32 i = 0; i < 12; i++) out[i] = *(f32*)(rec + 0x38 + i * 4);
    return true;
}

// Refreshes the beam's start (+0x10) and end (+0x1C) points from the things it is attached to.
// Returns 2 = keep going, 3 = finished.
static s32 UpdateBeamEnds(u8* p) {
    u8* world = *(u8**)(p + 0x68);
    if (world != NULL && (*(u32*)(*(u8**)(world + 4) + 0x20) & 3) == 0) return 3;

    u32 flags = *(u32*)(p + 0x50);
    f32 v[3];
    if (flags & 8) {
        // Both ends come from two references (+8 and +0xC).
        if (!NodeRef_IsValid(p + 8)) return 3;
        if (!NodeRef_IsValid(p + 0xC)) return 3;
        NodeRef_GetPosition(v, p + 8);
        *(f32*)(p + 0x10) = v[0];
        *(f32*)(p + 0x14) = v[1];
        *(f32*)(p + 0x18) = v[2];
        NodeRef_GetPosition(v, p + 0xC);
        *(f32*)(p + 0x1C) = v[0];
        *(f32*)(p + 0x20) = v[1];
        *(f32*)(p + 0x24) = v[2];
        return 2;
    }
    if (world == NULL) return 3;

    f32 loc[12] = {};
    if (!FetchLocator(world, p, 0, loc)) return 3;
    *(f32*)(p + 0x10) = loc[9];
    *(f32*)(p + 0x14) = loc[10];
    *(f32*)(p + 0x18) = loc[11];

    flags = *(u32*)(p + 0x50);
    if (flags & 2) {
        // End point from a second locator.
        if (!FetchLocator(world, p, 4, loc)) return 3;
        *(f32*)(p + 0x1C) = loc[9];
        *(f32*)(p + 0x20) = loc[10];
        *(f32*)(p + 0x24) = loc[11];
        return 2;
    }
    if (!(flags & 4)) return 3;

    // End point from a reference (+0xC), nudged by the target's height and a random sideways jitter.
    if (!NodeRef_IsValid(p + 0xC)) return 3;
    NodeRef_GetPosition(v, p + 0xC);
    *(f32*)(p + 0x1C) = v[0];
    *(f32*)(p + 0x20) = v[1];
    *(f32*)(p + 0x24) = v[2];

    s32 id = fn_801ED538(p + 0xC);
    u8* target = (u8*)EntityHandle_Resolve(&id, 0);
    if (target != NULL && (*(u32*)(*(u8**)(target + 4) + 0x1C) & 0x10)) {
        f32 drop = -*(f32*)(target + 0x7D4);
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + 0.0f;
        *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + 0.0f;
        *(f32*)(p + 0x24) = *(f32*)(p + 0x24) + drop;
    }

    f32 spread = *(f32*)(p + 0x3C);
    if (spread > 0.0f) {
        f32 jx = 0.1f + 0.9f * (kU32ToUnit * (f32)RandomU32());
        f32 jy = 0.1f + 0.9f * (kU32ToUnit * (f32)RandomU32());
        switch (RandomU32() & 3) {
        case 1: jx = -jx; break;
        case 2: jy = -jy; break;
        case 3: jx = -jx; jy = -jy; break;
        default: break;
        }
        f32 n[3];
        Normalize3(n, jx, jy, 0.0f);
        f32 dx = n[0] * spread;
        f32 dy = n[1] * spread;
        f32 dz = n[2] * spread;
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + dx;
        *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + dy;
        *(f32*)(p + 0x24) = *(f32*)(p + 0x24) + dz;
    }
    return 2;
}

// Removes the beam's list entry (+0x40) if it has one.
static void DropBeamEntry(u8* p) {
    u8* ent = *(u8**)(p + 0x40);
    if (ent != NULL) {
        LightningTree_Free(gEffectEntryList, ent);
        *(u8**)(p + 0x40) = NULL;
    }
}

extern "C" {

// 0x800ED944
// Per-frame update of a lightning/beam effect (callback of the effect entry); state byte at +0x7F:
// 0x08 keep, 0x10 follow the endpoints and spawn the beam entry, 0x20 follow the endpoints with a
// periodic re-spawn (and a hit on the target), 0x40 remove the entry, 0x80/other finished.
// Returns 2 (keep updating) or 3 (finished).
// The pool calls it as (entry, owner, dt) (dt in f1 on the Wii). The owner argument must be in the
// signature: without it `dt` reads the owner pointer on x86 and the respawn timer never advances.
s32 LightningEffectTask_Callback(u8* p, void* /*owner*/, f32 dt) {
    switch (*(u8*)(p + 0x7F)) {
    case 0x08:
        return 2;

    case 0x10: {
        s32 status = UpdateBeamEnds(p);
        if (status != 3) {
            u8* ent = Lightning_CreateStrand(gEffectEntryList, *(s32*)(p + 0x48), p + 0x10, p + 0x1C, 0, 0);
            *(u8**)(p + 0x40) = ent;
            if (ent == NULL) status = 3;
        } else {
            *(u8**)(p + 0x40) = NULL;
        }
        return status;
    }

    case 0x20: {
        u32 flags = *(u32*)(p + 0x50);
        if (!(flags & 1) && *(f32*)(p + 0x70) >= *(f32*)(p + 0x28)) {
            // Strike: hit the target along the beam.
            void* owner = *(void**)(p + 0x44);
            if (owner != NULL) {
                void* shot = SpawnHelper(owner, 0);
                if (shot != NULL) {
                    f32 dx = *(f32*)(p + 0x1C) - *(f32*)(p + 0x10);
                    f32 dy = *(f32*)(p + 0x20) - *(f32*)(p + 0x14);
                    f32 dz = *(f32*)(p + 0x24) - *(f32*)(p + 0x18);
                    f32 dir[3];
                    Normalize3(dir, dx, dy, dz);
                    Prop_OnHit((u8*)shot, p + 0x1C, dir, *(u8**)(p + 0x68), 0, 0, 0);
                }
            }
            if (*(f32*)(p + 0x38) != 0.0f || *(f32*)(p + 0x34) != 0.0f) {
                // Re-roll the time until the next respawn between +0x34 and +0x38 and drop the old entry.
                if (*(u8**)(p + 0x40) != NULL) {
                    LightningTree_Free(gEffectEntryList, *(u8**)(p + 0x40));
                    *(u8**)(p + 0x40) = NULL;
                    f32 hi = *(f32*)(p + 0x38);
                    f32 lo = *(f32*)(p + 0x34);
                    *(f32*)(p + 0x2C) = lo + (hi - lo) * (kU32ToUnit * (f32)RandomU32());
                }
                f32 t = *(f32*)(p + 0x30) + dt;
                *(f32*)(p + 0x30) = t;
                if (t > *(f32*)(p + 0x2C)) {
                    *(f32*)(p + 0x30) = 0.0f;
                    *(f32*)(p + 0x70) = 0.0f;
                    *(u8**)(p + 0x40) = Lightning_CreateStrand(gEffectEntryList, *(s32*)(p + 0x48), p + 0x10, p + 0x1C, 0, 0);
                }
                return 2;
            }
            DropBeamEntry(p);
            return 3;
        }

        if (*(u8**)(p + 0x40) == NULL) return 3;
        if (UpdateBeamEnds(p) == 3) {
            DropBeamEntry(p);
            return 3;
        }
        // Move the live beam entry's first and last points to the new endpoints.
        u8* ent = *(u8**)(p + 0x40);
        *(f32*)(ent + 0x4C) = *(f32*)(p + 0x10);
        *(f32*)(ent + 0x50) = *(f32*)(p + 0x14);
        *(f32*)(ent + 0x54) = *(f32*)(p + 0x18);
        u8* ent2 = *(u8**)(p + 0x40);
        u8* last = ent2 + (*(s32*)(ent2 + 0x38) - 1) * 0xC;
        *(f32*)(last + 0x4C) = *(f32*)(p + 0x1C);
        *(f32*)(last + 0x50) = *(f32*)(p + 0x20);
        *(f32*)(last + 0x54) = *(f32*)(p + 0x24);
        return 2;
    }

    case 0x40:
        DropBeamEntry(p);
        return 3;

    default:
        return 3;
    }
}

}
