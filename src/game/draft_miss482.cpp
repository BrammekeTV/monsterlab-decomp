// Small functions from the miss482 batch (0x800A..0x801F, mixed areas).
#include "types.h"

// Script callbacks (SetPropState, UpdateCombatHUD) come from the shared header with C linkage.
extern "C" {
#include "game/script_callbacks.h"
}

extern f32 lbl_80346BD0[];          // 0x80346BD0 (per-ray-result float table)

extern f32 lbl_805FE0B0;            // 0x805FE0B0 (lower clamp)
extern f32 lbl_805FE0B8;            // 0x805FE0B8 (table divisor)
extern f32 lbl_805FE0BC;            // 0x805FE0BC (upper clamp)
extern f32 lbl_805FDD08;            // 0x805FDD08 (float constant)

typedef f32 (*VFnObjRetF32)(u8*);

extern "C" {

s32   Experiment_GetGrade(void* ray);                                         // 0x80070458

void  GrowJuice_SendEventOnce(u8* obj, u32 hash);                                  // 0x800A7D88
void  GrowJuiceHeart_UpdateStage(u8* p);                                              // 0x800B1D98
s32   GrowJuiceHeart_TestHitPoint(u8* p, u8* a4, f32* a5);                              // 0x800B1AD0

}

extern "C" {

// 0x8009C134
// Counts the wrapped range [+0x70 .. +0x6C] (both must be >= 0), and if it exceeds +0xD0, returns
// whether +0xD8 is greater than the result of the object's vtable slot 0xD0 plus lbl_805FDD08.
s32 fn_8009C134(u8* arg0, u8* arg1) {
    s32 t6 = *(s32*)(arg0 + 0x6C);
    s32 count;

    if (t6 >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 v = *(s32*)(arg0 + 0x70);
        if (v < t6) {
            v += *(s32*)(arg0 + 0x74);
        }
        count = (v - t6) + 1;
    } else {
        count = 0;
    }
    if (count > *(s32*)(arg0 + 0xD0)) {
        f32 ret = (*(VFnObjRetF32*)(*(u8**)arg1 + 0xD0))(arg1);
        return *(f32*)(arg0 + 0xD8) > (lbl_805FDD08 + ret);
    }
    return 0;
}

// 0x800B1A20
// Adds the table value for the current ray result (lbl_80346BD0 / lbl_805FE0B8) to the float at
// +0x268, clamps it to [lbl_805FE0B0, lbl_805FE0BC], then runs the two follow-up calls.
s32 fn_800B1A20(u8* arg0, u8* sphere) {
    u8* t;
    f32 v;

    t = (u8*)(intptr_t)GrowJuiceHeart_TestHitPoint(arg0, sphere, NULL); // lint:ok (returns 0/1)
    if (t != NULL) {
        v = *(f32*)(arg0 + 0x268) + (lbl_80346BD0[Experiment_GetGrade(t)] / lbl_805FE0B8);
        if (v < lbl_805FE0B0) {
            v = lbl_805FE0B0;
        } else if (v > lbl_805FE0BC) {
            v = lbl_805FE0BC;
        }
        *(f32*)(arg0 + 0x268) = v;
        GrowJuice_SendEventOnce(arg0, 0xC8F251D4U);
        GrowJuiceHeart_UpdateStage(arg0);
        return (s32)0xDC2ED9B5U;
    }
    return -1;
}

}  // extern "C"
