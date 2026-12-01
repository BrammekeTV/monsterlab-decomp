// Small field readers, float copies and float updates, sixteenth batch. Each function reads or writes
// the fields at the offsets in its comments of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Float returns are the value the PowerPC code loads into f1.
#include "types.h"

// 0x80080FC0
extern "C" f32 fn_80080FC0(u8* a3) {
    return *(f32*)(a3 + 0x328);
}

// 0x80080FC8
extern "C" f32 fn_80080FC8(u8* a3) {
    return *(f32*)(a3 + 0x328);
}

// 0x80082A04
extern "C" f32 fn_80082A04(u8* a3) {
    return *(f32*)(a3 + 0x390);
}

// 0x80087FF4
extern "C" f32 fn_80087FF4(u8* a3) {
    return *(f32*)(a3 + 0x484);
}

// 0x800B9914
extern "C" f32 fn_800B9914(u8* a3) {
    return *(f32*)(a3 + 0x29C);
}

// 0x800C5450
extern "C" f32 fn_800C5450(u8* a3) {
    return *(f32*)(a3 + 0xD8);
}

// 0x800C9FB8
extern "C" f32 fn_800C9FB8(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x800CA288
extern "C" f32 fn_800CA288(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x800B71A8
extern "C" f32 fn_800B71A8(u8* a3) {
    return *(f32*)(a3 + 0x2F0);
}

// 0x800B7390
extern "C" f32 fn_800B7390(u8* a3) {
    return *(f32*)(a3 + 0x2D8);
}

// 0x800B7398
extern "C" f32 fn_800B7398(u8* a3) {
    return *(f32*)(a3 + 0x2D4);
}

// 0x800A23E4
extern "C" f32 fn_800A23E4(u8* a3) {
    return *(f32*)(a3 + 0xCF4);
}

// 0x8009F5A8
extern "C" f32 fn_8009F5A8(u8* a3) {
    return *(f32*)(a3 + 0x44);
}

// 0x8007CFA4
extern "C" f32 fn_8007CFA4(u8* a3) {
    return *(f32*)(a3 + 0x14);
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

// 0x8008D25C
extern "C" void fn_8008D25C(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2B8) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2BC) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2C0) = *(f32*)(a4 + 0x8);
}

// 0x8008D278
extern "C" void fn_8008D278(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2C4) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2C8) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2CC) = *(f32*)(a4 + 0x8);
}

// 0x8008D6A0
extern "C" void fn_8008D6A0(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2EC) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2F0) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2F4) = *(f32*)(a4 + 0x8);
}

// 0x80091F18
// Sets the value at +0x10 and turns on the flag byte at +0xC.
extern "C" void fn_80091F18(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x10) = f1;
    *(u8*)(a3 + 0xC) = 1;
}

// 0x800925B0
extern "C" void fn_800925B0(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x38) = f1;
    *(u8*)(a3 + 0x34) = 1;
}

// 0x80085398
// Takes f1 off the value at +0xC and sets the flag at +0xC0 of the object at +0x4.
extern "C" void fn_80085398(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = *(f32*)(a3 + 0xC) - f1;
    u8* sub = *(u8**)(a3 + 0x4);
    *(u8*)(sub + 0xC0) = 1;
}

// 0x80085414
extern "C" void fn_80085414(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = *(f32*)(a3 + 0xC) - f1;
}

// 0x800B5B20
extern "C" void fn_800B5B20(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2C) = f1;
    *(s32*)(a3 + 0x0) = 1;
}

// 0x800B79D8
extern "C" void fn_800B79D8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x264) = *(f32*)(a3 + 0x264) + f1;
}

// 0x800B7C64
extern "C" void fn_800B7C64(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x264) = *(f32*)(a3 + 0x264) + f1;
}

// 0x8008D234
// Stores the two floats (f1 at +0x290, f2 at +0x298) and returns 1.
extern "C" s32 fn_8008D234(u8* a3, f32 f1, f32 f2) {
    *(f32*)(a3 + 0x298) = f2;
    *(f32*)(a3 + 0x290) = f1;
    return 1;
}
