// Mixed helpers (0x8007xxxx - 0x8016xxxx): level object-table scans, MIDI/wavetable file loading,
// GX capture-layer rendering, and a few small record setups.
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

void LightFogParams_Init(u8* p);                                                // 0x8015EB3C

extern f32 lbl_805FF228;                // 0x805FF228
extern f32 lbl_805FF22C;                // 0x805FF22C
extern f32 lbl_805FF250;                // 0x805FF250

}

extern "C" {

// 0x801601DC
// Initialises a camera/light record: copies the 10 floats at +0x78 to +0x118, the bytes at +0/+1 and 29
// floats at +4..+0x74 to +0xA0/+0xA1/+0xA4.., and sets the default state fields.
void fn_801601DC(u8* p) {
    LightFogParams_Init(p);
    for (s32 i = 0; i < 10; i++) {
        *(f32*)(p + 0x118 + i * 4) = *(f32*)(p + 0x78 + i * 4);
    }
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 29; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x14C) = lbl_805FF228;
    *(f32*)(p + 0x150) = lbl_805FF228;
    *(s32*)(p + 0x140) = 1;
    *(f32*)(p + 0x154) = lbl_805FF250;
    *(s32*)(p + 0x144) = 0;
    *(f32*)(p + 0x158) = lbl_805FF22C;
}

}  // extern "C"
