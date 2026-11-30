// Small field accessors and setters (real bodies, not tail calls), seventh batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x801CB954
extern "C" u8* fn_801CB954(u8* a3) {
    return a3 + 0x24;
}

// 0x801CBD30
extern "C" f32 fn_801CBD30(u8* a3) {
    return *(f32*)(a3 + 0x1B0);
}

// 0x801CBD38
extern "C" s32 fn_801CBD38(u8* a3) {
    return *(s32*)(a3 + 0x1D4);
}

// 0x801CC8E4
extern "C" u8* fn_801CC8E4(u8* a3) {
    return a3 + 0x10;
}

// 0x801CC8EC
extern "C" u8* fn_801CC8EC(u8* a3) {
    return a3 + 0x20;
}

// 0x801CE2BC
extern "C" void fn_801CE2BC(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x801CE2C4
extern "C" f32 fn_801CE2C4(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x801CE2CC
extern "C" f32 fn_801CE2CC(u8* a3) {
    return *(f32*)(a3 + 0x184);
}

// 0x801CE308
extern "C" void fn_801CE308(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x801CE310
extern "C" f32 fn_801CE310(u8* a3) {
    return *(f32*)(a3 + 0x4);
}

// 0x801CE318
extern "C" f32 fn_801CE318(u8* a3) {
    return *(f32*)(a3 + 0x188);
}

// 0x801CE320
extern "C" f32 fn_801CE320(u8* a3) {
    return *(f32*)(a3 + 0x9C);
}

// 0x801CE398
extern "C" f32 fn_801CE398(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801CE3A8
extern "C" f32 fn_801CE3A8(u8* a3) {
    return *(f32*)(a3 + 0xA0);
}

// 0x801CE478
extern "C" f32 fn_801CE478(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801CE6D0
extern "C" f32 fn_801CE6D0(u8* a3) {
    return *(f32*)(a3 + 0x190);
}

// 0x801CE718
extern "C" u8* fn_801CE718(u8* a3) {
    return a3 + 0x1C;
}

// 0x801CE764
extern "C" void fn_801CE764(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x9C) = f1;
}

// 0x801CE414
extern "C" u8* fn_801CE414(u8* a3) {
    return a3 + 0xFC;
}

// 0x801CE41C
extern "C" u8* fn_801CE41C(u8* a3) {
    return a3 + 0x50;
}

// 0x801CE53C
extern "C" u8* fn_801CE53C(u8* a3) {
    return a3 + 0x60;
}

// 0x801CFEE4
extern "C" u8* fn_801CFEE4(u8* a3) {
    return a3 + 0x9C;
}

// 0x801CFEEC
extern "C" u8* fn_801CFEEC(u8* a3) {
    return a3 + 0xAC;
}

// 0x801E5478
extern "C" void fn_801E5478(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x24) = a4;
}

// 0x801E5480
extern "C" void fn_801E5480(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x28) = a4;
}

// 0x801EE38C
extern "C" s32 fn_801EE38C(u8* a3) {
    return *(s32*)(a3 + 0x8);
}

// 0x801EE4FC
extern "C" s32 fn_801EE4FC(u8* a3) {
    return *(s32*)(a3 + 0x4);
}

// 0x801EE504
extern "C" s32 fn_801EE504(u8* a3) {
    return *(s32*)(a3 + 0x8);
}

// 0x801FA0A0
extern "C" void fn_801FA0A0(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xF8) = f1;
}

// 0x80208904
extern "C" u32 fn_80208904(u8* a3) {
    return *(u8*)(a3 + 0x8);
}
