// Mixed 0x8009xxxx-0x800Bxxxx functions: spawn helper, aim/guide updates, HUD update, spawn-at.
#include "game/clip_ring.h"
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern u8* gTrackedActor;                     // 0x805FB120 (tracked actor)

extern "C" {

void  MtxFromLocatorRotation(f32 out[12], const void* rot);   // 0x80143CA8
u32   RandomU32(void);                                         // 0x80143460
s32   Experiment_GetGrade(void* ray);                                 // 0x80070458 (ignores its argument)

s32   fn_80099AD8(void);                                       // 0x80099AD8

u8*   TrackPieceGroups_PickFreeInEntry(u8* a0);                                     // 0x800C2028
u32   TrackPieceGroups_GetEntry(u8* a3, s32 a4);                             // 0x800C2618 (really returns a pointer)

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);    // 0x80146180 (rotate quat about axis)

f32   fn_8033F200(f32 a, f32 b);                               // 0x8033F200 (fmod)

extern s32 lbl_803463B8[];   // 0x803463B8
extern f32 lbl_803463C8[];   // 0x803463C8
extern f32 lbl_803463D8[];   // 0x803463D8
extern f32 lbl_803463E8[];   // 0x803463E8

extern u8  gScriptCtx[];   // 0x803C4298
extern f32 lbl_805FDCCC;     // 0.0f
extern f64 lbl_805FDCD8;     // 2*pi as a double
extern f32 lbl_805FDCE0;     // 1.0f
extern f32 lbl_805FDCE4;     // 2^-32
extern f32 lbl_805FDCE8;     // 2*pi
extern f32 lbl_805FDCEC;     // 2/pi
extern s32 lbl_805FDD04;     // 0x805FDD04

extern f32 lbl_805FDF18;     // 0.0f
extern f32 lbl_805FDF1C;     // 1.0f

extern f32 lbl_805FDF90;     // 0.01f

}

typedef u8* (*SpawnFn)(u8*);

typedef void (*SlotFn_v)(u8*);
typedef void (*SlotFn_vv)(u8*, f32*, f32*);

typedef void (*SlotFn_f)(u8*, f32);

typedef void (*QueryFn_p)(u8*);
typedef void (*QueryFn_pp)(f32*, u8*);

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

extern "C" {

// 0x8009B7A8
// Spawns (or reuses) a spawn-pool object for the current difficulty, orients it with a random
// yaw and stores the rotation matrix (+0x270) and yaw (+0x2B4, relative to the entry in arg1).
u8* fn_8009B7A8(u8* arg0, u8* arg1) {
    f32 yaw = lbl_805FDCCC;
    s32 reuse = 0;
    // Identity 3x4 matrix (the original also initialises several unused unit vectors).
    f32 m[12];
    m[0] = lbl_805FDCE0; m[1] = lbl_805FDCCC; m[2] = lbl_805FDCCC;
    m[3] = lbl_805FDCCC; m[4] = lbl_805FDCE0; m[5] = lbl_805FDCCC;
    m[6] = lbl_805FDCCC; m[7] = lbl_805FDCCC; m[8] = lbl_805FDCE0;
    m[9] = lbl_805FDCCC; m[10] = lbl_805FDCCC; m[11] = lbl_805FDCCC;

    if (fn_80099AD8() == 0) {
        s32 limit = *(s32*)(arg1 + 0x8);
        reuse = (lbl_803463B8[Experiment_GetGrade(NULL)] - 1) <= limit;
    }

    u8* obj;
    if (reuse == 0) {
        s32 kind;
        f32 r = lbl_805FDCE4 * (f32)RandomU32();
        if (r > lbl_803463C8[Experiment_GetGrade(NULL)]) {
            r = lbl_805FDCE4 * (f32)RandomU32();
            kind = (r < lbl_803463E8[Experiment_GetGrade(NULL)]) ? 5 : 4;
            s32 steps = lbl_805FDD04;
            f32 step = lbl_805FDCE8 / (f32)steps;
            yaw = step * (f32)(s32)(RandomU32() % (u32)steps);
        } else {
            r = lbl_805FDCE4 * (f32)RandomU32();
            kind = (r < lbl_803463D8[Experiment_GetGrade(NULL)]) ? 3 : 2;
        }
        obj = TrackPieceGroups_PickFreeInEntry((u8*)(uintptr_t)TrackPieceGroups_GetEntry(arg0, kind));
        f32 rot[3];
        rot[0] = lbl_805FDCCC;
        rot[1] = lbl_805FDCEC * yaw;
        rot[2] = lbl_805FDCCC;
        MtxFromLocatorRotation(m, rot);
        // Fall back to the pool entries from index 2 on until one yields an object.
        for (s32 i = 2; i < *(s32*)(arg0 + 0x4) && obj == NULL; i++) {
            obj = TrackPieceGroups_PickFreeInEntry((u8*)(uintptr_t)TrackPieceGroups_GetEntry(arg0, i));
        }
    } else {
        obj = (*(SpawnFn*)(*(u8**)(arg0 + 0xC) + 0x18))(arg0);
    }

    for (s32 i = 0; i < 12; i++) {
        *(f32*)(obj + 0x270 + i * 4) = m[i];
    }

    // Ring-buffer style lookup of the entry at index arg1+0x6C (inlined range check).
    s32 idx = *(s32*)(arg1 + 0x6C);
    u8* elem;
    s32 invalid = 1;
    if (idx >= 0 && *(s32*)(arg1 + 0x70) >= 0) invalid = 0;
    if (invalid == 0) {
        s32 lo = idx;
        s32 ok;
        s32 count;
        if (idx < 0 || !(idx < (count = *(s32*)(arg1 + 0x74)))) {
            ok = 0;
        } else {
            s32 hi = *(s32*)(arg1 + 0x70);
            if (hi < idx) {
                if (idx <= hi) lo = idx + count;
                hi += count;
            }
            ok = 0;
            if (!(idx > lo) && !(lo > hi)) ok = 1;
        }
        u8* slot = ok ? (*(u8**)(arg1 + 0x78) + idx * 4) : NULL;
        *(u8**)(arg1 + 0x7C) = slot;
        elem = slot ? *(u8**)slot : NULL;
    } else {
        elem = NULL;
    }
    *(f32*)(obj + 0x2B4) = fn_8033F200(yaw + *(f32*)(elem + 0x2B4), (f32)lbl_805FDCD8);
    return obj;
}

// 0x800AA2D0
// Rotates the two aim quats (+0x6F4, +0x704) about Z by the angle change (arg 3, f1 unused),
// recomputes both end points from their Y axes and moves the tracked actor towards them.
void GrowJuice_RotateAim(u8* arg0, f32 dt, f32 angle) {
    f32 p98[3];
    f32 p8c[3];
    p98[0] = *(f32*)(arg0 + 0x6D0) + lbl_805FDF18;
    p98[1] = *(f32*)(arg0 + 0x6D4) + lbl_805FDF18;
    p98[2] = *(f32*)(arg0 + 0x6D8) + *(f32*)(arg0 + 0x6E4);
    p8c[0] = *(f32*)(arg0 + 0x6D0) + lbl_805FDF18;
    p8c[1] = *(f32*)(arg0 + 0x6D4) + lbl_805FDF18;
    p8c[2] = *(f32*)(arg0 + 0x6D8) + *(f32*)(arg0 + 0x6F0);

    f32 diff = angle - *(f32*)(arg0 + 0x720);
    if (fabsf(diff) > lbl_805FDF18) {
        Vec3 axisA = { lbl_805FDF18, lbl_805FDF18, lbl_805FDF1C };
        fn_80146180(arg0 + 0x6F4, &axisA, diff);
        Vec3 axisB = { lbl_805FDF18, lbl_805FDF18, lbl_805FDF1C };
        fn_80146180(arg0 + 0x704, &axisB, diff);
    }
    *(f32*)(arg0 + 0x720) = angle;

    Vec3 d1 = QuatGetAxisY((const Quat*)(arg0 + 0x6F4));
    f32 len1 = *(f32*)(arg0 + 0x714);
    p98[0] = p98[0] + d1.x * len1;
    p98[1] = p98[1] + d1.y * len1;
    p98[2] = p98[2] + d1.z * len1;

    Vec3 d2 = QuatGetAxisY((const Quat*)(arg0 + 0x704));
    f32 len2 = *(f32*)(arg0 + 0x718);
    f32 e0 = p8c[0] + d2.x * len2;
    f32 e1 = p8c[1] + d2.y * len2;
    f32 e2 = p8c[2] + d2.z * len2;
    p8c[0] = e0;
    p8c[1] = e1;
    p8c[2] = e2;

    if (gTrackedActor != NULL) {
        f32 dx = *(f32*)(arg0 + 0x6D0) - p98[0];
        f32 dy = *(f32*)(arg0 + 0x6D4) - p98[1];
        f32 dz = *(f32*)(arg0 + 0x6D8) - p98[2];
        u8* t = *(u8**)(gTrackedActor + 4);
        *(f32*)(t + 0x0) = e0 + dx * lbl_805FDF90;
        *(f32*)(t + 0x4) = e1 + dy * lbl_805FDF90;
        *(f32*)(t + 0x8) = e2 + dz * lbl_805FDF90;
        MarkXformDirty(*(u8**)(gTrackedActor + 4));
    }

    u8* a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_vv*)(*(u8**)a + 0x2C))(a, p8c, p98);
    a = *(u8**)(gScriptCtx + 8);
    (*(SlotFn_f*)(*(u8**)a + 0x98))(a, lbl_805FDF18);
}

}  // extern "C"
