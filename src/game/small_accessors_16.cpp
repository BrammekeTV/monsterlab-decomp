// Small field readers, float copies and float updates, sixteenth batch. Each function reads or writes
// the fields at the offsets in its comments of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Float returns are the value the PowerPC code loads into f1.
#include "types.h"

// 0x800C9FB8
extern "C" f32 fn_800C9FB8(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x800CA288
extern "C" f32 fn_800CA288(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x8009F5A8
extern "C" f32 fn_8009F5A8(u8* a3) {
    return *(f32*)(a3 + 0x44);
}

// 0x8008C104
// Copies the four floats at +0x26C of a4 to the start of a3.
extern "C" void fn_8008C104(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x26C);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x270);
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x274);
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x278);
}

// 0x8008C128
// Copies the first three floats of the block that a4 points at (+0x4) to the start of a3.
extern "C" void fn_8008C128(u8* a3, u8* a4) {
    u8* src = *(u8**)(a4 + 0x4);
    *(f32*)(a3 + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(a3 + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(a3 + 0x8) = *(f32*)(src + 0x8);
}

// 0x8008C8C8
extern "C" void fn_8008C8C8(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x4C0) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x4C4) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x4C8) = *(f32*)(a4 + 0x8);
}
