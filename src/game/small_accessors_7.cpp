// Small field accessors and setters (real bodies, not tail calls), third batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x800CA91C
extern "C" void fn_800CA91C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x800CA924
extern "C" void fn_800CA924(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x800CA92C
extern "C" void fn_800CA92C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x800CD018
extern "C" void fn_800CD018(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x7D0) = f1;
}

// 0x800D83B0
extern "C" s32 fn_800D83B0(u8* a3) {
    return *(s32*)(a3 + 0x2C);
}

// 0x800D9180
extern "C" void fn_800D9180(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x18) = f1;
}

// 0x800DE4B8
extern "C" void fn_800DE4B8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x10) = f1;
}

// 0x800DE4C0
extern "C" void fn_800DE4C0(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

// 0x800DE4E4
extern "C" u32 fn_800DE4E4(u8* a3) {
    return *(u8*)(a3 + 0x64);
}

// 0x800DE4EC
extern "C" void fn_800DE4EC(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x64) = (u8)a4;
}

// 0x800DE4F4
extern "C" s32 fn_800DE4F4(u8* a3) {
    return *(s32*)(a3 + 0x1F8);
}

// 0x800E3C6C
extern "C" f32 fn_800E3C6C(u8* a3) {
    return *(f32*)(a3 + 0x58);
}

// 0x801179C0
extern "C" s32 fn_801179C0(u8* a3) {
    return *(s32*)(a3 + 0x38);
}

// 0x80117ABC
extern "C" s32 fn_80117ABC(u8* a3) {
    return *(s32*)(a3 + 0x2C);
}

// 0x80118F3C
extern "C" s32 fn_80118F3C(u8* a3) {
    return *(s32*)(a3 + 0x28);
}

// 0x801191C0
extern "C" u32 fn_801191C0(u8* a3) {
    return *(u8*)(a3 + 0x14D8);
}

// 0x801195F8
extern "C" void fn_801195F8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14C4) = a4;
}

// 0x8011BA74
extern "C" void fn_8011BA74(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2CCC) = a4;
}

// 0x8011BB20
extern "C" s32 fn_8011BB20(u8* a3) {
    return *(s32*)(a3 + 0x2CAC);
}

// 0x8011C20C
extern "C" void fn_8011C20C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2DE4) = a4;
}

// 0x8011D030
extern "C" void fn_8011D030(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x1330) = a4;
}

// 0x8011E9B0
extern "C" void fn_8011E9B0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x3C) = a4;
}

// 0x8011F1D8
extern "C" s32 fn_8011F1D8(u8* a3) {
    return *(s32*)(a3 + 0x30);
}

// 0x8012A754
extern "C" u8* fn_8012A754(u8* a3) {
    return *(u8**)(a3 + 0x24);
}

// 0x8012CDF0
extern "C" u32 fn_8012CDF0(u8* a3) {
    return *(u8*)(a3 + 0x121);
}
