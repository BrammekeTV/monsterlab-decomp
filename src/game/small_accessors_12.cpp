// Small field setters and clearers (real bodies, not tail calls), twelfth batch. Each one writes the
// fields at the offsets in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Callers pass the object first, then the value(s).
#include "types.h"

// 0x8001AFB4
extern "C" void fn_8001AFB4(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x24) = a4;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x42C) = 0;
    *(u8*)(a3 + 0x430) = 0;
}

// 0x8002A178
extern "C" void fn_8002A178(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x11C) = a4;
}

// 0x800359F4
extern "C" void fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
    *(f32*)(a3 + 0x8) = f3;
}

// 0x800428B8
extern "C" void fn_800428B8(u8* a3, s32 a4) {
    *(u8*)(a3 + 0xD) = (u8)a4;
}

// 0x800445B0
extern "C" void NoChargeCallback_Reset(u8* a3) {
    *(u8*)(a3 + 0x44) = 0;
    *(u8*)(a3 + 0x47) = 0;
}

// 0x8006D248
extern "C" void fn_8006D248(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x268) = a4;
}

// 0x8006FA44
extern "C" void fn_8006FA44(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a6;
    *(s32*)(a3 + 0x8) = a7;
    *(s32*)(a3 + 0xC) = a8;
    *(s32*)(a3 + 0x10) = a5;
}

// 0x80075264
extern "C" void fn_80075264(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x58) = a4;
}

// 0x8007A680
extern "C" void fn_8007A680(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a5;
}

// 0x800676D4
extern "C" void fn_800676D4(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x0);
}

// 0x8007A42C
extern "C" void fn_8007A42C(u8* a3, u8* a4, u8* a5) {
    *(f32*)(a4 + 0x0) = *(f32*)(a3 + 0x28);
    *(f32*)(a5 + 0x0) = *(f32*)(a3 + 0x24);
}
