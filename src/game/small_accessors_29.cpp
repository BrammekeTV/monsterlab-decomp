// Plain small-data cells, eleventh round of leaves: setters of one int or byte cell and functions that store a
// constant into one. The cells keep their lbl_ names (nothing that reads them names them yet). Byte setters
// store the low byte of their argument. Pointers are 32-bit in the Win32 build.
#include "types.h"

extern s32 lbl_805FAFC8;
extern s32 lbl_805FB3A8;
extern s32 lbl_805FB3AC;
extern s32 lbl_805FB3B8;
extern s32 lbl_805FB4E0;
extern s32 lbl_805FB5FC;
extern s32 lbl_805FB630;
extern s32 lbl_805FB9D0;
extern u8 lbl_805F91E0[];
extern u8 lbl_805F98B8[];
extern u8 lbl_805FB130;
extern u8 lbl_805FB131[];
extern u8 lbl_805FB291[];
extern u8 lbl_805FB3B3;
extern u8 lbl_805FB3B5;
extern u8 lbl_805FB3C4[];
extern u8 lbl_805FB3DC;
extern u8 lbl_805FB470[];
extern u8 lbl_805FB638[];
extern u8 lbl_805FB688[];
extern u8 lbl_805FB6A8[];
extern u8 lbl_805FB6E0[];
extern u8 lbl_805FB6E8[];
extern u8 lbl_805FB6F0[];
extern u8 lbl_805FB7F8[];
extern u8 lbl_805FB7FC;
extern u8 lbl_805FB868[];
extern u8 lbl_805FB86C[];
extern u8 lbl_805FB870[];
extern u8 lbl_805FB874[];
extern u8 lbl_805FB878[];
extern u8 lbl_805FB890[];
extern u8 lbl_805FB894[];
extern u8 lbl_805FB89C[];
extern u8 lbl_805FB8A0[];
extern u8 lbl_805FB908[];
extern u8 lbl_805FB9E0[];
extern u8 lbl_805FBB24[];
extern u8 lbl_805FBBD8[];
extern u8 lbl_805FBBD9[];
extern u8* lbl_805FB648;
extern u8* lbl_805FB698;
extern void* lbl_805FB498;
extern void* lbl_805FB898;
extern void* lbl_805FBBD0;

// 0x80188ED4
extern "C" void fn_80188ED4(s32 a3) {
    *(s32*)lbl_805FB638 = a3;
}

// 0x8018A3E4
extern "C" void fn_8018A3E4(s32 a3) {
    *(s32*)&lbl_805FB648 = a3;
}

// 0x801ABD48
extern "C" void fn_801ABD48(s32 a3) {
    *(s32*)lbl_805FB688 = a3;
}

// 0x801ABD50
extern "C" void fn_801ABD50(s32 a3) {
    *(s32*)&lbl_805FB698 = a3;
}

// 0x801B432C
extern "C" void fn_801B432C(s32 a3) {
    *(s32*)lbl_805FB6A8 = a3;
}

// 0x801BB3CC
extern "C" void fn_801BB3CC(s32 a3) {
    *(s32*)lbl_805FB6E0 = a3;
}

// 0x801BC868
extern "C" void fn_801BC868(s32 a3) {
    *(s32*)lbl_805FB6E8 = a3;
}

// 0x801C37EC
extern "C" void fn_801C37EC(s32 a3) {
    *(s32*)lbl_805FB6F0 = a3;
}

// 0x801D5D0C
extern "C" void fn_801D5D0C(s32 a3) {
    *(s32*)lbl_805FB7F8 = a3;
}

// 0x801DC574
extern "C" void fn_801DC574(s32 a3) {
    *(s32*)lbl_805FB86C = a3;
}

// 0x801DC57C
extern "C" void fn_801DC57C(s32 a3) {
    *(s32*)lbl_805FB868 = a3;
}

// 0x801DC584
extern "C" void fn_801DC584(s32 a3) {
    *(s32*)lbl_805FB870 = a3;
}

// 0x801DC58C
extern "C" void fn_801DC58C(s32 a3) {
    *(s32*)lbl_805FB874 = a3;
}

// 0x801DC594
extern "C" void fn_801DC594(s32 a3) {
    *(s32*)lbl_805FB878 = a3;
}

// 0x801E0318
extern "C" void fn_801E0318(s32 a3) {
    *(s32*)lbl_805FB890 = a3;
}

// 0x801E0320
extern "C" void fn_801E0320(s32 a3) {
    *(s32*)lbl_805FB894 = a3;
}

// 0x801E0328
extern "C" void fn_801E0328(s32 a3) {
    *(s32*)&lbl_805FB898 = a3;
}

// 0x801E27C8
extern "C" void fn_801E27C8(s32 a3) {
    *(s32*)lbl_805FB8A0 = a3;
}

// 0x801EFC74
extern "C" void fn_801EFC74(s32 a3) {
    *(s32*)lbl_805FB908 = a3;
}

// 0x80207164
extern "C" void fn_80207164(s32 a3) {
    *(s32*)lbl_805FBB24 = a3;
}

// 0x802209D0
extern "C" void fn_802209D0(s32 a3) {
    *(s32*)&lbl_805FBBD0 = a3;
}

// 0x8013E41C
extern "C" void fn_8013E41C(s32 a3) {
    lbl_805FB3A8 = a3;
}

// 0x8013E424
extern "C" void fn_8013E424(s32 a3) {
    lbl_805FB3AC = a3;
}

// 0x8013E434
extern "C" void fn_8013E434(s32 a3) {
    lbl_805FB3B8 = a3;
}

// 0x8013E454
extern "C" void fn_8013E454(s32 a3) {
    *(s32*)lbl_805FB3C4 = a3;
}

// 0x801467F8
extern "C" void fn_801467F8(s32 a3) {
    *(s32*)lbl_805F91E0 = a3;
}

// 0x80146800
extern "C" void fn_80146800(s32 a3) {
    *(s32*)lbl_805FB470 = a3;
}

// 0x80147988
extern "C" void fn_80147988(s32 a3) {
    *(s32*)&lbl_805FB498 = a3;
}

// 0x8013E42C
extern "C" void fn_8013E42C(s32 a3) {
    lbl_805FB3B5 = (u8)a3;
}

// 0x8013E43C
extern "C" void fn_8013E43C(s32 a3) {
    lbl_805FB3B3 = (u8)a3;
}

// 0x8013E45C
extern "C" void fn_8013E45C(s32 a3) {
    lbl_805FB3DC = (u8)a3;
}

// 0x801F5814
extern "C" void fn_801F5814(s32 a3) {
    *(u8*)lbl_805FB9E0 = (u8)a3;
}

// 0x801FC1E4
extern "C" void fn_801FC1E4(s32 a3) {
    *(u8*)lbl_805F98B8 = (u8)a3;
}

// 0x80220A0C
extern "C" void fn_80220A0C(s32 a3) {
    *(u8*)lbl_805FBBD8 = (u8)a3;
}

// 0x80220A1C
extern "C" void fn_80220A1C(s32 a3) {
    *(u8*)lbl_805FBBD9 = (u8)a3;
}

// 0x80074D60
extern "C" void fn_80074D60(s32 a3) {
    lbl_805FB130 = (u8)a3;
}

// 0x8002A8CC
extern "C" void fn_8002A8CC(void) {
    lbl_805FAFC8 = 5;
}

// 0x801704E8
extern "C" void fn_801704E8(void) {
    lbl_805FB5FC = 0;
}

// 0x8014E2D8
extern "C" void fn_8014E2D8(void) {
    lbl_805FB4E0 = 0;
}

// 0x8016DAE8
extern "C" void fn_8016DAE8(void) {
    lbl_805FB630 = -1;
}

// 0x801E27BC
extern "C" void fn_801E27BC(void) {
    *(s32*)lbl_805FB89C = 0;
}

// 0x8011A01C
extern "C" void IngredientSelection_SetErrorTransition(void) {
    *(u8*)lbl_805FB291 = 1;
}

// 0x8011A028
extern "C" void IngredientSelection_ClearErrorTransition(void) {
    *(u8*)lbl_805FB291 = 0;
}

// 0x801D65B4
extern "C" void fn_801D65B4(void) {
    lbl_805FB7FC = 1;
}

// 0x801D65C0
extern "C" void fn_801D65C0(void) {
    lbl_805FB7FC = 0;
}

// 0x80074D74
extern "C" void fn_80074D74(void) {
    *(u8*)lbl_805FB131 = 0;
}

// 0x801F5528
extern "C" void fn_801F5528(void) {
    lbl_805FB9D0 = 1;
}
