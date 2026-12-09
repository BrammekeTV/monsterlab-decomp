// Tiny functions 0x800CC0E8-0x800DF550: each one writes a default 3-float vector into a
// 0x10-byte global (x = f1 constant, y = f0 constant, z = f1 constant). The float constants
// are read from .sdata2 exactly as the asm loads them.
#include "types.h"

extern "C" {

extern f32 lbl_805FE5B0;  // 0x805FE5B0 (float constant)
extern f32 lbl_805FE5B4;  // 0x805FE5B4 (float constant)

extern f32 lbl_805FE640;  // 0x805FE640 (float constant)
extern f32 lbl_805FE654;  // 0x805FE654 (float constant)

extern f32 lbl_805FE698;  // 0x805FE698 (float constant)
extern f32 lbl_805FE69C;  // 0x805FE69C (float constant)

extern f32 lbl_805FE7F8;  // 0x805FE7F8 (float constant)
extern f32 lbl_805FE808;  // 0x805FE808 (float constant)

extern f32 lbl_803C6F30[];  // 0x803C6F30 (3-float vector)

extern f32 lbl_803C6F90[];  // 0x803C6F90 (3-float vector)

extern f32 lbl_803C6FC0[];  // 0x803C6FC0 (3-float vector)

extern f32 lbl_803C7020[];  // 0x803C7020 (3-float vector)
}

extern "C" {

// 0x800D02A0
// Resets the default vector lbl_803C6F30.
void fn_800D02A0(void) {
    lbl_803C6F30[0] = lbl_805FE5B0;
    lbl_803C6F30[1] = lbl_805FE5B4;
    lbl_803C6F30[2] = lbl_805FE5B0;
}

// 0x800D7F04
// Resets the default vector lbl_803C6F90.
void fn_800D7F04(void) {
    lbl_803C6F90[0] = lbl_805FE640;
    lbl_803C6F90[1] = lbl_805FE654;
    lbl_803C6F90[2] = lbl_805FE640;
}

// 0x800DB350
// Resets the default vector lbl_803C6FC0.
void fn_800DB350(void) {
    lbl_803C6FC0[0] = lbl_805FE69C;
    lbl_803C6FC0[1] = lbl_805FE698;
    lbl_803C6FC0[2] = lbl_805FE69C;
}

// 0x800DF550
// Resets the default vector lbl_803C7020.
void fn_800DF550(void) {
    lbl_803C7020[0] = lbl_805FE7F8;
    lbl_803C7020[1] = lbl_805FE808;
    lbl_803C7020[2] = lbl_805FE7F8;
}

}  // extern "C"
