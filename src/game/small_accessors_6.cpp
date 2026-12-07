// Small field accessors and setters (real bodies, not tail calls). Each one reads or writes
// the field at the offset in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x800B1D90
extern "C" f32 GrowJuiceHeart_GetLevel(u8* a3) {
    return *(f32*)(a3 + 0x268);
}

// 0x800B1F80
extern "C" void fn_800B1F80(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x264) = a4;
}

// 0x800B1F88
extern "C" void fn_800B1F88(u8* a3) {
    *(s32*)(a3 + 0x264) = 0;
}

// 0x800B5B44
extern "C" f32 fn_800B5B44(u8* a3) {
    return *(f32*)(a3 + 0x2C);
}

// 0x800B5B4C
extern "C" s32 fn_800B5B4C(u8* a3) {
    return *(s32*)(a3 + 0);
}

// 0x800B66D0
extern "C" s32 fn_800B66D0(u8* a3) {
    return *(s32*)(a3 + 0x2B8);
}

// 0x800B66D8
extern "C" void fn_800B66D8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2C0) = a4;
}

// 0x800B6848
extern "C" s32 fn_800B6848(u8* a3) {
    return *(s32*)(a3 + 0x2B4);
}

// 0x800B68B8
extern "C" f32 fn_800B68B8(u8* a3) {
    return *(f32*)(a3 + 0x2C4);
}

// 0x800B7198
extern "C" f32 fn_800B7198(u8* a3) {
    return *(f32*)(a3 + 0x2A0);
}

// 0x800B71A0
extern "C" f32 fn_800B71A0(u8* a3) {
    return *(f32*)(a3 + 0x29C);
}

// 0x800B7380
extern "C" f32 fn_800B7380(u8* a3) {
    return *(f32*)(a3 + 0x2D0);
}

// 0x800B7388
extern "C" f32 fn_800B7388(u8* a3) {
    return *(f32*)(a3 + 0x2CC);
}

// 0x800B7464
extern "C" f32 fn_800B7464(u8* a3) {
    return *(f32*)(a3 + 0x2F4);
}

// 0x800B964C
extern "C" s32 fn_800B964C(u8* a3) {
    return *(s32*)(a3 + 0x278);
}

// 0x800B990C
extern "C" void fn_800B990C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2A0) = f1;
}

// 0x800B998C
extern "C" u8 fn_800B998C(u8* a3) {
    return *(u8*)(a3 + 0x2A8);
}

// 0x800B9994
extern "C" void fn_800B9994(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2A4) = f1;
}

// 0x800B9A78
extern "C" u8 fn_800B9A78(u8* a3) {
    return *(u8*)(a3 + 0x2A9);
}

// 0x800C9244
extern "C" u8* fn_800C9244(u8* a3) {
    return *(u8**)(a3 + 0x2A0);
}
