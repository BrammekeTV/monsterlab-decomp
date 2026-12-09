// Small functions from draft batch miss481: cached texture release, timed sequence step,
// object destructors and flag walkers.
#include "types.h"

extern "C" {

s32   Experiment_GetGrade(void* ray);                                  // 0x80070458

}

extern "C++" f32    lbl_803473F0[];      // 0x803473F0 (f32 table indexed by Experiment_GetGrade)
extern "C++" f32    lbl_805FE47C;        // 0x805FE47C (lower clamp)
extern "C++" f32    lbl_805FE488;        // 0x805FE488 (upper clamp)

extern "C" {

// 0x800C8900
// Adds delta times the table entry for Experiment_GetGrade(p) to the float at +0 and clamps the result
// to [lbl_805FE47C, lbl_805FE488].
void fn_800C8900(u8* p, f32 delta) {
    f32 v = *(f32*)p + delta * lbl_803473F0[Experiment_GetGrade(p)];
    f32 out;
    if (v < lbl_805FE47C) {
        out = lbl_805FE47C;
    } else if (v > lbl_805FE488) {
        out = lbl_805FE488;
    } else {
        out = v;
    }
    *(f32*)p = out;
}

}  // extern "C"
