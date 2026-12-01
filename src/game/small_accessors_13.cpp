// Small field getters (real bodies, not tail calls), thirteenth batch. Each one reads the field at
// the offset in its comment of the object passed in as an address (the Win32 build's pointers are
// 32-bit). Flag tests return 1 or 0; masked flag reads return the masked word.
#include "types.h"

// 0x80054A74
extern "C" u32 fn_80054A74(u8* a3) {
    return *(u32*)(a3 + 0x42C) != 0;
}

// 0x80053ACC
extern "C" u32 fn_80053ACC(u8* a3, s32 a4) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (*(u32*)(sub + 0x20) & (u32)a4) != 0;
}

// 0x80054988
extern "C" u32 fn_80054988(u8* a3, s32 a4) {
    return (*(u32*)(a3 + 0x0) & (u32)a4) != 0;
}

// 0x800651C8
extern "C" u32 fn_800651C8(u8* a3, s32 a4) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (*(u32*)(sub + 0x1C) & (u32)a4) != 0;
}

// 0x8006FA5C
extern "C" u32 fn_8006FA5C(u8* a3, s32 a4) {
    return (*(u32*)(a3 + 0x10) & (u32)a4) != 0;
}

// 0x80054A30
extern "C" u32 fn_80054A30(u8* a3) {
    return *(u32*)(a3 + 0x838) & 0x08000000u;
}

// 0x80054A68
extern "C" u32 fn_80054A68(u8* a3) {
    return *(u32*)(a3 + 0x838) & 0x02000000u;
}

// 0x8007526C
extern "C" u32 fn_8007526C(u8* a3) {
    return *(u32*)(a3 + 0x5C) == 0;
}

// 0x80065FE4
extern "C" u32 fn_80065FE4(u8* a3) {
    return *(u32*)(a3 + 0x244) & 0x80u;
}

// 0x80066800
extern "C" u32 fn_80066800(u8* a3) {
    return *(u32*)(a3 + 0x244) & 0x04000000u;
}

// 0x800653E8
extern "C" u32 fn_800653E8(u8* a3) {
    return *(u8*)(a3 + 0x5) & 1u;
}

// 0x8006C65C
extern "C" u8 fn_8006C65C(u8* a3) {
    return *(u8*)(a3 + 0x220);
}

// 0x80076B9C
extern "C" u8 fn_80076B9C(u8* a3) {
    return *(u8*)(a3 + 0x26C);
}

// 0x8007C124
extern "C" u32 fn_8007C124(u8* a3) {
    return *(u8*)(a3 + 0x354);
}

// 0x80076A64
extern "C" f32 fn_80076A64(u8* a3) {
    return *(f32*)(a3 + 0x6BC);
}

// 0x8007C138
extern "C" f32 fn_8007C138(u8* a3) {
    return *(f32*)(a3 + 0x298);
}

// 0x800549F4
extern "C" f32 fn_800549F4(u8* a3) {
    return *(f32*)(a3 + 0x24);
}

// 0x8005334C
extern "C" f32 fn_8005334C(u8* a3) {
    return *(f32*)(a3 + 0x28);
}

// 0x800548EC
extern "C" f32 fn_800548EC(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x8005E128
extern "C" u8* fn_8005E128(u8* a3) {
    return a3 + 0x18;
}
