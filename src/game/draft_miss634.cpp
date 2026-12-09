// Drafts miss634: animation blend position, clip ring walk, camera ray sweep, spawn timer, camera FOV.
#include "types.h"

typedef s32  (*FnI0)(u8* self);

extern "C" {
u32   RandomU32(void);                                      // 0x80143460
f32   Actor_GroundHeightBelow(u8* obj);                                 // 0x800DE2AC

f32   ApproachValueScaled(f32 cur, f32 target, f32 lo, f32 hi, f32 range);  // 0x801F5E94

extern u8  gScriptCtx[];          // 0x803C4298 (+0x4: object, +0x8: camera)
extern u8* gSpawnTable;            // 0x805FB188 (spawn record table)

extern f32 lbl_805FE644;            // 0x805FE644 (RandomU32 scale)

extern f32 lbl_805FE8AC;            // 0x805FE8AC
extern f32 lbl_805FE8B0;            // 0x805FE8B0 (0.0)
extern f32 lbl_805FE8B8;            // 0x805FE8B8 (1.0)
extern f32 lbl_805FE8C4;            // 0x805FE8C4
extern f32 lbl_805FE8F0;            // 0x805FE8F0
extern f32 lbl_805FE8F4;            // 0x805FE8F4
extern f32 lbl_805FE8F8;            // 0x805FE8F8
extern f32 lbl_805FE8FC;            // 0x805FE8FC
extern f32 lbl_805FE900;            // 0x805FE900
extern f32 lbl_805FE904;            // 0x805FE904
extern f32 lbl_805FE908;            // 0x805FE908
extern f32 lbl_805FE90C;            // 0x805FE90C
extern f32 lbl_805FE910;            // 0x805FE910
extern f32 lbl_805FE914;            // 0x805FE914
}

// Element of the 0x28-byte spawn record table; an index outside 0..count gives the table base.
static u8* SpawnRecAt(u8* tbl, s32 count, s32 i) {
    s32 c = (i < 0) ? 0 : ((i > count) ? count : i);
    return (i == c) ? tbl + i * 0x28 : tbl;
}

extern "C" {

// 0x800D7394
// Finds the spawn record whose handle (+0) is arg0 and gives it a random timer between its
// floats at +0xC and +0x10 (stored at +0x14), sets its flag byte (+0x20) and clears +0x24.
void SpawnTableStartRespawnTimer(u8* arg0) {
    u8* tbl = gSpawnTable;
    if (tbl == NULL) {
        return;
    }
    s32 found = -1;
    s32 n = *(s32*)(tbl + 0x320);
    for (s32 i = 0; i < n; i++) {
        u8* r = SpawnRecAt(tbl, *(s32*)(tbl + 0x320), i);
        if (arg0 == *(u8**)r) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return;
    }
    u8* t0 = gSpawnTable;
    s32 c0 = *(s32*)(t0 + 0x320);
    f32 lo = *(f32*)(SpawnRecAt(t0, c0, found) + 0xC);
    f32 hi = *(f32*)(SpawnRecAt(tbl, c0, found) + 0x10);
    u8* rec = SpawnRecAt(tbl, c0, found);
    *(f32*)(rec + 0x14) = lo + ((hi - lo) * (lbl_805FE644 * (f32)RandomU32()));
    u8* t1 = gSpawnTable;
    *(u8*)(SpawnRecAt(t1, *(s32*)(t1 + 0x320), found) + 0x20) = 1;
    u8* t2 = gSpawnTable;
    *(s32*)(SpawnRecAt(t2, *(s32*)(t2 + 0x320), found) + 0x24) = 0;
}

// 0x800E0688
// Camera field of view: picks a min/max range by the camera mode (+0xD4), scales it by the
// camera target's value (Actor_GroundHeightBelow, over 5), clamps it, blends it with the previous value
// (+0xCC) by the factor at +0xD0, converts the result to radians (+0x64) and eases the angle at
// +0x68 towards it.
void fn_800E0688(u8* arg0, f32 dt) {
    u8* cam = *(u8**)(gScriptCtx + 0x8);
    if (*(u8**)(cam + 0x2C0) == NULL) {
        return;
    }
    s32 mode = *(s32*)(arg0 + 0xD4);
    f32 lo = lbl_805FE8C4;
    f32 hi = lbl_805FE8F0;
    if (mode == 0) {
        *(f32*)(arg0 + 0x64) = lbl_805FE8AC;
    } else if (mode == 1) {
        *(f32*)(arg0 + 0x64) = lbl_805FE8F4;
        lo = lbl_805FE8F8;
        hi = lbl_805FE8FC;
    }
    u8* obj = *(u8**)(gScriptCtx + 0x4);
    if ((*(FnI0*)(*(u8**)obj + 0x7C))(obj) & 8) {
        lo = lbl_805FE900;
        hi = lo;
        *(f32*)(arg0 + 0x64) = lo;
    }
    f32 v = lo + ((Actor_GroundHeightBelow(*(u8**)(*(u8**)(gScriptCtx + 0x8) + 0x2C0)) / lbl_805FE904) * (hi - lo));
    *(f32*)(arg0 + 0x64) = v;
    if (lo < hi) {
        if (v < lo) {
        } else {
            if (v > hi) {
            } else {
                hi = v;
            }
            lo = hi;
        }
    } else {
        if (v < hi) {
        } else {
            if (v > lo) {
            } else {
                lo = v;
            }
            hi = lo;
        }
        lo = hi;
    }
    f32 t = *(f32*)(arg0 + 0xD0);
    *(f32*)(arg0 + 0x64) = lo;
    f32 blend;
    if (t >= lbl_805FE8B8) {
        blend = lbl_805FE8B0;
    } else {
        blend = lbl_805FE8B8 - t;
    }
    f32 ang = lbl_805FE908 * ((blend * *(f32*)(arg0 + 0x64)) + ((lbl_805FE8B8 - blend) * *(f32*)(arg0 + 0xCC)));
    f32 step = lbl_805FE90C * dt;
    *(f32*)(arg0 + 0x64) = ang;
    *(f32*)(arg0 + 0x68) = ApproachValueScaled(*(f32*)(arg0 + 0x68), ang, lbl_805FE910 * step, step, lbl_805FE914);
}

}  // extern "C"
