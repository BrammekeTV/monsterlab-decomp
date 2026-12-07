// Functions in 0x8002xxxx: input-source set update, experiment timer object ctor/dtor/timer UI.
#include "types.h"

extern "C" {

void   InputSource_Update(u8* p);                                       // 0x8001FCA8

extern f32  lbl_805FC8C8;               // 0x805FC8C8 (0.0f)
extern f32  lbl_805FC8CC;               // 0x805FC8CC (1.0f)

// 0x8002129C
// Updates every input source in the set; flag at +4 becomes 1 when one went from 0 to positive.
void InputStageAnyPress_Update(u8* p) {
    f32 zero = lbl_805FC8C8;
    f32 one = lbl_805FC8CC;
    *(f32*)(p + 0x4) = zero;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        if (zero == *(f32*)(p + 0x50 + i * 4) && *(f32*)(p + 0x10 + i * 0xC) > zero) {
            *(f32*)(p + 0x4) = one;
        }
        *(f32*)(p + 0x50 + i * 4) = *(f32*)(p + 0x10 + i * 0xC);
    }
}

// 0x800213A4
// Updates every input source; +0 is the product of their values, +4 toggles on a rising edge.
void InputStageToggle_Update(u8* p) {
    *(f32*)(p + 0x0) = lbl_805FC8CC;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        *(f32*)(p + 0x0) = *(f32*)(p + 0x0) * *(f32*)(p + 0x10 + i * 0xC);
    }
    f32 zero = lbl_805FC8C8;
    if (zero != *(f32*)(p + 0x0) && zero == *(f32*)(p + 0x50)) {
        if (zero == *(f32*)(p + 0x4)) {
            *(f32*)(p + 0x4) = lbl_805FC8CC;
        } else {
            *(f32*)(p + 0x4) = zero;
        }
    }
    *(f32*)(p + 0x50) = *(f32*)(p + 0x0);
}

}  // extern "C"
