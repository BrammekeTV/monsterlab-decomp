// Mixed 0x8009xxxx-0x800Bxxxx functions: spawn helper, aim/guide updates, HUD update, spawn-at.
#include "game/clip_ring.h"
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void  MtxFromLocatorRotation(f32 out[12], const void* rot);   // 0x80143CA8
u32   RandomU32(void);                                         // 0x80143460
s32   Experiment_GetGrade(void* ray);                                 // 0x80070458 (ignores its argument)

s32   fn_80099AD8(void);                                       // 0x80099AD8

u8*   TrackPieceGroups_PickFreeInEntry(u8* a0);                                     // 0x800C2028
u32   TrackPieceGroups_GetEntry(u8* a3, s32 a4);                             // 0x800C2618 (really returns a pointer)

f32   fn_8033F200(f32 a, f32 b);                               // 0x8033F200 (fmod)

extern s32 lbl_803463B8[];   // 0x803463B8
extern f32 lbl_803463C8[];   // 0x803463C8
extern f32 lbl_803463D8[];   // 0x803463D8
extern f32 lbl_803463E8[];   // 0x803463E8

extern f32 lbl_805FDCCC;     // 0.0f
extern f64 lbl_805FDCD8;     // 2*pi as a double
extern f32 lbl_805FDCE0;     // 1.0f
extern f32 lbl_805FDCE4;     // 2^-32
extern f32 lbl_805FDCE8;     // 2*pi
extern f32 lbl_805FDCEC;     // 2/pi
extern s32 lbl_805FDD04;     // 0x805FDD04

}

typedef u8* (*SpawnFn)(u8*);

typedef void (*SlotFn_v)(u8*);

typedef void (*QueryFn_p)(u8*);
typedef void (*QueryFn_pp)(f32*, u8*);

extern "C" {

// 0x8009B7A8
// Spawns (or reuses) a spawn-pool object for the current difficulty, orients it with a random
// yaw and stores the rotation matrix (+0x270) and yaw (+0x2B4, relative to the entry in arg1).
u8* AstralObstacleList_PickNext(u8* arg0, u8* arg1) {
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

}  // extern "C"
