// Plain small-data cells, twelfth round of leaves: byte and int getters, float constants copied into an
// object's fields, flag cells set or tested by mask, and a few paired setters. The cells keep their lbl_
// names (nothing that reads them names them yet).
#include "types.h"

extern u8  lbl_805FB0BE;
extern u8  lbl_805F865D;
extern u8  lbl_805FB131[];
extern u8  lbl_805FB130;
extern u8  lbl_805FB260[];
extern u8  lbl_805FB2A4[];
extern u8  lbl_805FB2A8;
extern u8  lbl_805FB2B0[];
extern u8  lbl_805FB444;
extern s32 lbl_805F9234;
extern s32 lbl_805F9238;
extern void* lbl_805FB5F8;
extern u8  lbl_805FBBA0[];
extern u8  lbl_805FE338[];
extern f32 lbl_805FE558;
extern f32 lbl_805FE5B8;
extern f32 lbl_805FE47C;
extern f32 lbl_805FB424;
extern u8  lbl_805FEFEC[];
extern f32 lbl_805F9820;
extern u8  lbl_806000D0[];
extern u8  lbl_806000B4[];
extern u32 lbl_805FB9DC;
extern u8* lbl_805FB95C;
extern s32 lbl_805FBA70;
extern s32 lbl_805FB978;
extern s32 lbl_805FB97C;
extern u8  lbl_805FB47C[];
extern u8  lbl_805FB480[];
extern u32 lbl_805F98E0;
extern u8  lbl_805F90F0[];

// 0x80049364
extern "C" u8 fn_80049364(void) { return lbl_805FB0BE; }

// 0x8004936C
extern "C" u8 fn_8004936C(void) { return lbl_805F865D; }

// 0x80074D50
extern "C" u8 fn_80074D50(void) { return lbl_805FB131[0]; }

// 0x80074D58
extern "C" u8 fn_80074D58(void) { return lbl_805FB130; }

// 0x80118BD4
extern "C" u32 fn_80118BD4(void) { return lbl_805FB260[0]; }

// 0x8011AEE0
extern "C" u8 fn_8011AEE0(void) { return lbl_805FB2A4[0]; }

// 0x8011CD10
extern "C" u8 fn_8011CD10(void) { return lbl_805FB2A8; }

// 0x80120A84
extern "C" u8 fn_80120A84(void) { return lbl_805FB2B0[0]; }

// 0x80142468
extern "C" u32 fn_80142468(void) { return lbl_805FB444; }

// 0x80156A80
extern "C" s32 fn_80156A80(void) { return lbl_805F9234; }

// 0x80156A88
extern "C" s32 fn_80156A88(void) { return lbl_805F9238; }

// 0x801CB938
extern "C" s32 fn_801CB938(void) { return *(s32*)&lbl_805FB5F8; }

// 0x80208CE8
extern "C" u8* fn_80208CE8(void) { return *(u8**)lbl_805FBBA0; }

// The next two write one constant into both float fields at +0x264 and +0x268.
// 0x800BF700
extern "C" void fn_800BF700(u8* a3) {
    f32 v = *(f32*)lbl_805FE338;
    *(f32*)(a3 + 0x264) = v;
    *(f32*)(a3 + 0x268) = v;
}

// 0x800CF2EC
extern "C" void fn_800CF2EC(u8* a3) { *(f32*)(a3 + 0x8C) = lbl_805FE558; }

// The same code at a second address.
// 0x800CF500
extern "C" void fn_800CF500(u8* a3) { *(f32*)(a3 + 0x8C) = lbl_805FE558; }

// 0x800D1C80
extern "C" void fn_800D1C80(u8* a3) { *(f32*)(a3 + 0x17C) = lbl_805FE5B8; }

// The same code at a second address.
// 0x800D1CC4
extern "C" void fn_800D1CC4(u8* a3) { *(f32*)(a3 + 0x17C) = lbl_805FE5B8; }

// 0x800C8320
extern "C" void fn_800C8320(u8* a3) {
    f32 v = lbl_805FE47C;
    *(f32*)(a3 + 0xC) = v;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0x4) = v;
}

// 0x80140B30
extern "C" void fn_80140B30(void) { lbl_805FB424 = *(f32*)lbl_805FEFEC; }

// The next two pick one of two constants for the same cell.
// 0x801F57AC
extern "C" void fn_801F57AC(void) { lbl_805F9820 = *(f32*)lbl_806000D0; }

// 0x801F57B8
extern "C" void fn_801F57B8(void) { lbl_805F9820 = *(f32*)lbl_806000B4; }

// 0x801F5724
extern "C" void fn_801F5724(s32 a3) { lbl_805FB9DC = lbl_805FB9DC | (u32)a3; }

// Non-zero when any bit of the mask is set in the flag cell.
// 0x801F56FC
extern "C" u32 fn_801F56FC(s32 a3) { return (lbl_805FB9DC & (u32)a3) != 0; }

// 0x801F525C
extern "C" u32 fn_801F525C(void) { return *(s32*)&lbl_805FB95C != 0; }

// 0x801FCA24
extern "C" u32 fn_801FCA24(void) { return lbl_805FBA70 != 0; }

// 0x801F5794
extern "C" void fn_801F5794(s32 a3) {
    lbl_805FB978 = a3;
    lbl_805FB97C = 0;
}

// 0x801F57A4
extern "C" void fn_801F57A4(s32 a3) { lbl_805FB97C = a3; }

// 0x80146B18
extern "C" void fn_80146B18(s32 a3) {
    *(s32*)lbl_805FB480 = a3;
    *(s32*)lbl_805FB47C = 0;
}

// The first argument is not used.
// 0x801FFC50
extern "C" void fn_801FFC50(s32 a3, s32 a4) { lbl_805F98E0 = (u32)a4; }

// 0x80142870
extern "C" void fn_80142870(s32 a3) { *lbl_805F90F0 = (u8)a3; }
