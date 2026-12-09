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

}  // extern "C"
