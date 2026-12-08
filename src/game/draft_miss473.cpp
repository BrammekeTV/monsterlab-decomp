#include <stdint.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32   Experiment_GetGrade(void* ray);

extern const f32 lbl_803460C8[];
extern const f32 lbl_803460D8[];

extern f32 lbl_805FE178;
extern f32 lbl_805FFAB8;

}

extern "C" {

// 0x800B6598
// Advances the value at +0x2F4 by a ray-table step (scaled by farg0) and clamps +0x2F4 and +0x2F0.
void fn_800B6598(u8* arg0, f32 farg0, f32 farg1) {
    void* r3 = arg0;
    f32 step = farg1;
    if (farg1 == lbl_805FE178) {
        s32 idx = Experiment_GetGrade(r3);
        step = lbl_803460C8[idx];
        r3 = (void*)(uintptr_t)idx;   // the asm passes the index on as r3
    }
    f32 delta = step * farg0;
    *(f32*)(arg0 + 0x2F4) = *(f32*)(arg0 + 0x2F4) + delta;
    *(f32*)(arg0 + 0x2F0) = *(f32*)(arg0 + 0x2F0) - delta;
    s32 idx2 = Experiment_GetGrade(r3);
    if (*(f32*)(arg0 + 0x2F4) > lbl_803460D8[idx2]) {
        s32 idx3 = Experiment_GetGrade((void*)(uintptr_t)idx2);
        *(f32*)(arg0 + 0x2F4) = lbl_803460D8[idx3];
    }
    if (*(f32*)(arg0 + 0x2F0) < lbl_805FE178) {
        *(f32*)(arg0 + 0x2F0) = lbl_805FE178;
    }
}

// 0x801AE544
// Tests the segment between arg0 and arg1 against a plane: returns 0 when the squared
// distance is over (farg0 + farg1)^2, else 1 when the dot with the plane normal arg2 is <= farg0.
s32 fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1) {
    f32 sum = farg0 + farg1;
    f32 dx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 distSq = dx * dx + dy * dy + dz * dz - sum * sum;
    if (distSq > lbl_805FFAB8) {
        return 0;
    }
    f32 dot = dx * *(f32*)(arg2 + 0x0) + dy * *(f32*)(arg2 + 0x4) + dz * *(f32*)(arg2 + 0x8);
    return (dot <= farg0) ? 1 : 0;
}

}  // extern "C"
