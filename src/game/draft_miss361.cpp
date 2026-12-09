// Drafts miss361: vector helpers (0x801C9000, 0x801CEC30, 0x801D0084, 0x801D0114), a color
// alpha scale (0x801E3CE0), audio voice-state update (0x80201AD8), the audio manager
// constructor (0x802080B8) and a record release/teardown (0x80185A64).
#include "types.h"

extern "C" {

extern f32 lbl_805FFD54;     // 1.0f

}

extern "C" {

// 0x801C9000
// Builds a normalized direction from two points (arg0 = bounds, farg0 = scale): arg1 receives
// the difference vector, then the same vector divided by farg0 * arg0[0].
void fn_801C9000(u8* arg0, u8* arg1, f32 farg0) {
    f32 d0 = *(f32*)(arg0 + 0x20) - *(f32*)(arg0 + 0x10);
    f32 d1 = *(f32*)(arg0 + 0x24) - *(f32*)(arg0 + 0x14);
    f32 d2 = *(f32*)(arg0 + 0x28) - *(f32*)(arg0 + 0x18);
    f32 d3 = *(f32*)(arg0 + 0x2C) - *(f32*)(arg0 + 0x1C);
    f32 s;

    *(f32*)(arg1 + 0x0) = d0;
    *(f32*)(arg1 + 0x4) = d1;
    *(f32*)(arg1 + 0x8) = d2;
    *(f32*)(arg1 + 0xC) = d3;
    s = lbl_805FFD54 / (farg0 * *(f32*)(arg0 + 0x0));
    *(f32*)(arg1 + 0x0) = d0 * s;
    *(f32*)(arg1 + 0x4) = d1 * s;
    *(f32*)(arg1 + 0x8) = d2 * s;
    *(f32*)(arg1 + 0xC) = d3 * s;
}

// 0x801CEC30
// Scales the four floats of v by the float *s.
void fn_801CEC30(u8* v, u8* s) {
    f32 k = *(f32*)s;

    *(f32*)(v + 0x0) = *(f32*)(v + 0x0) * k;
    *(f32*)(v + 0x4) = *(f32*)(v + 0x4) * k;
    *(f32*)(v + 0x8) = *(f32*)(v + 0x8) * k;
    *(f32*)(v + 0xC) = *(f32*)(v + 0xC) * k;
}

}  // extern "C"
