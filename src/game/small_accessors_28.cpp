// Small float functions of the "vector copy / store" kind and plain int cell accessors, tenth round of leaves.
// The vector copies, sums and stores only put a value into memory: the PowerPC leaves some float in f1 that
// nobody reads, so they are `void` here (an `f32` result would stay on the x87 stack of the Win32 build, see
// small_float_leftover.cpp). Every copy reads all its source words before it writes. Pointers are 32-bit in
// the Win32 build. The int cells keep their lbl_ names: nothing in the code that touches them names them yet.
#include "types.h"

extern s32 gBattleSceneMode;
extern u8 lbl_805F8F20[];
extern s32 lbl_805FAF90;
extern u8* lbl_805FB010;
extern s32 lbl_805FB0D8;
extern u8 lbl_805FB128[];
extern u8* lbl_805FB134;
extern u8 lbl_805FB140[];
extern s32 lbl_805FB26C;
extern s32 lbl_805FB270;
extern s32 lbl_805FB274;
extern s32 lbl_805FB278;
extern u8 lbl_805FB28C[];
extern s32 lbl_805FB438;
extern u8 lbl_805FB650[];
extern u8* lbl_805FB800;
extern s32 lbl_805FB9EC;
extern f32 lbl_805FD300;
extern f32 lbl_805FD304;
extern f32 lbl_805FD800;
extern f32 lbl_805FDA28;
extern u8 lbl_805FE478[];
extern f32 lbl_805FE47C;
extern f32 lbl_805FFD54;

// 0x800531E4
extern "C" void QuatCopy(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x80082A50
extern "C" void fn_80082A50(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x8015EC78
extern "C" void View_8015EC78(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x8015FD0C
extern "C" void fn_8015FD0C(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x801D0058
extern "C" void fn_801D0058(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x80082F44
extern "C" void fn_80082F44(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x30) = v0;
    *(f32*)(dst + 0x34) = v1;
    *(f32*)(dst + 0x38) = v2;
    *(f32*)(dst + 0x3C) = v3;
}

// 0x801D0200
extern "C" void fn_801D0200(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x30) = v0;
    *(f32*)(dst + 0x34) = v1;
    *(f32*)(dst + 0x38) = v2;
    *(f32*)(dst + 0x3C) = v3;
}

// 0x801D0538
extern "C" void fn_801D0538(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x70) = v0;
    *(f32*)(dst + 0x74) = v1;
    *(f32*)(dst + 0x78) = v2;
    *(f32*)(dst + 0x7C) = v3;
}

// 0x801D055C
extern "C" void fn_801D055C(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = v0;
    *(f32*)(dst + 0x14) = v1;
    *(f32*)(dst + 0x18) = v2;
    *(f32*)(dst + 0x1C) = v3;
}

// 0x801D08A4
extern "C" void fn_801D08A4(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x20) = v0;
    *(f32*)(dst + 0x24) = v1;
    *(f32*)(dst + 0x28) = v2;
    *(f32*)(dst + 0x2C) = v3;
}

// 0x801D0974
extern "C" void fn_801D0974(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x80) = v0;
    *(f32*)(dst + 0x84) = v1;
    *(f32*)(dst + 0x88) = v2;
    *(f32*)(dst + 0x8C) = v3;
}

// 0x800553C0
extern "C" void Mtx34SetTranslation(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x24) = v0;
    *(f32*)(dst + 0x28) = v1;
    *(f32*)(dst + 0x2C) = v2;
}

// 0x800567FC
extern "C" void fn_800567FC(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x3C) = v0;
    *(f32*)(dst + 0x40) = v1;
    *(f32*)(dst + 0x44) = v2;
}

// 0x80056818
extern "C" void fn_80056818(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x48) = v0;
    *(f32*)(dst + 0x4C) = v1;
    *(f32*)(dst + 0x50) = v2;
}

// 0x800645AC
extern "C" void fn_800645AC(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x20) = v0;
    *(f32*)(dst + 0x24) = v1;
    *(f32*)(dst + 0x28) = v2;
}

// 0x80082F20
extern "C" void View_80082F20(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x800CA900
extern "C" void fn_800CA900(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x8016C290
extern "C" void Camera_8016C290(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x801CCFC4
extern "C" void Session_801CCFC4(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0xC) = v0;
    *(f32*)(dst + 0x10) = v1;
    *(f32*)(dst + 0x14) = v2;
}

// 0x8002C428
extern "C" void fn_8002C428(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x4);
    f32 v1 = *(f32*)(src + 0x8);
    f32 v2 = *(f32*)(src + 0xC);
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x800544B8
extern "C" void Session_800544B8(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a - *(f32*)b;
}

// 0x801CE78C
extern "C" void fn_801CE78C(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a + *(f32*)b;
}

// 0x8016F784
extern "C" void fn_8016F784(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a / *(f32*)b;
}

// 0x801CD680
extern "C" void Session_801CD680(u8* dst, u8* a) {
    *(f32*)dst = *(f32*)dst + *(f32*)a;
}

// 0x801CD694
extern "C" void Session_801CD694(u8* dst, u8* a) {
    *(f32*)dst = *(f32*)dst * *(f32*)a;
}

// 0x80058BD4
extern "C" void Session_80058BD4(u8* dst, u8* a) {
    *(f32*)dst = lbl_805FD304 / *(f32*)a;
}

// 0x80053208
extern "C" void fn_80053208(u8* dst) {
    f32 v = lbl_805FD300;
    f32 w = lbl_805FD304;
    *(f32*)(dst + 0x8) = v;
    *(f32*)(dst + 0x4) = v;
    *(f32*)dst = v;
    *(f32*)(dst + 0xC) = w;
}

// 0x80082BE0
extern "C" void View_80082BE0(u8* dst, u8* src) {
    f32 v0 = *(f32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 w = lbl_805FD800;
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = w;
}

// 0x80082114
extern "C" void fn_80082114(u8* a3) {
    *(f32*)(a3 + 0x274) = lbl_805FD800;
}

// 0x800C8300
extern "C" void fn_800C8300(u8* a3) {
    f32 v = lbl_805FE47C;
    f32 w = *(f32*)lbl_805FE478;
    *(f32*)(a3 + 0x4) = v;
    *(f32*)a3 = w;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0x10) = v;
}

// 0x800C6A0C
extern "C" void fn_800C6A0C(u8* a3, u8* a4) {
    f32 x = *(f32*)a4;
    f32 z = *(f32*)(a4 + 0x8);
    f32 y = *(f32*)(a3 + 0xCC);
    *(f32*)(a3 + 0x26C) = x;
    *(f32*)(a3 + 0x274) = z;
    *(f32*)(a3 + 0x270) = y;
}

// 0x8016F75C
extern "C" void fn_8016F75C(u8* dst, u8* a, u8* b, u8* c) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)b;
    f32 z = *(f32*)c;
    *(f32*)dst = x;
    *(f32*)(dst + 0x4) = y;
    *(f32*)(dst + 0x8) = z;
}

// 0x800CA98C
extern "C" void fn_800CA98C(u8* dst, u8* src) {
    f32 v0 = *(f32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    u32 w = *(u32*)(src + 0xC);
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(u32*)(dst + 0xC) = w;
}

// 0x801D7900
extern "C" void fn_801D7900(u8* dst, u8* src) {
    u32 w = *(u32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(u32*)dst = w;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x801CE740
extern "C" void fn_801CE740(u8* dst, u8* a, u8* b) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)(a + 0x4);
    f32 z = *(f32*)(a + 0x8);
    f32 w = *(f32*)b;
    *(f32*)dst = x;
    *(f32*)(dst + 0x4) = y;
    *(f32*)(dst + 0x8) = z;
    *(f32*)(dst + 0xC) = w;
}

// 0x80160030
extern "C" void fn_80160030(u8* dst, u8* a) {
    f32 s = *(f32*)a + *(f32*)(a + 0x4);
    s = *(f32*)(a + 0x8) + s;
    s = *(f32*)(a + 0xC) + s;
    *(f32*)dst = s;
}

// 0x8016F718
extern "C" void fn_8016F718(u8* dst, u8* a) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)(a + 0x4);
    f32 z = *(f32*)(a + 0x8);
    *(f32*)dst = z * z + (x * x + y * y);
}

// 0x8007A3F4
extern "C" void fn_8007A3F4(u8* a3, u8* out1, u8* out2) {
    f32 v0 = *(f32*)(a3 + 0xC);
    f32 v1 = *(f32*)(a3 + 0x10);
    f32 v2 = *(f32*)(a3 + 0x14);
    f32 v3 = *(f32*)(a3 + 0x18);
    *(f32*)out1 = v0;
    *(f32*)(out1 + 0x4) = v1;
    *(f32*)out2 = v2;
    *(f32*)(out2 + 0x4) = v3;
}

// 0x8007C5B4
extern "C" void fn_8007C5B4(u8* a3, u8* out1, u8* out2) {
    f32 v0 = *(f32*)(a3 + 0x28);
    f32 v1 = *(f32*)(a3 + 0x2C);
    f32 v2 = *(f32*)(a3 + 0x30);
    f32 v3 = *(f32*)(a3 + 0x34);
    *(f32*)out1 = v0;
    *(f32*)(out1 + 0x4) = v1;
    *(f32*)out2 = v2;
    *(f32*)(out2 + 0x4) = v3;
}

// 0x8008CDFC
extern "C" void fn_8008CDFC(u8* a3, u8* a4) {
    if (a4 != 0) *(u8**)(a3 + 0x27C) = a4;
    if (*(s32*)(a3 + 0x26C) == 3) *(f32*)(a3 + 0x2B4) = *(f32*)(a3 + 0x2B4) * lbl_805FDA28;
}

// 0x801C911C
extern "C" void fn_801C911C(u8* a3, u8* out, f32 f1) {
    f32 span = *(f32*)(a3 + 0x8) - *(f32*)(a3 + 0x4);
    *(f32*)out = span;
    f32 scale = f1 * *(f32*)a3;
    *(f32*)out = span * (lbl_805FFD54 / scale);
}

// 0x80022608
extern "C" s32 fn_80022608(void) {
    return lbl_805FAF90;
}

// 0x8003E39C
extern "C" u8* Session_8003E39C(void) {
    return *(u8**)&lbl_805FB010;
}

// 0x80041A8C
extern "C" s32 BattleScene_GetMode(void) {
    return gBattleSceneMode;
}

// 0x800508D0
extern "C" s32 fn_800508D0(void) {
    return lbl_805FB0D8;
}

// 0x80070448
extern "C" s32 fn_80070448(void) {
    return *(s32*)lbl_805FB128;
}

// 0x80074D48
extern "C" s32 fn_80074D48(void) {
    return *(s32*)&lbl_805FB134;
}

// 0x80078BB0
extern "C" u8* fn_80078BB0(void) {
    return *(u8**)lbl_805FB140;
}

// 0x80119FF4
extern "C" s32 IngredientSelection_GetRecipe(void) {
    return *(s32*)lbl_805F8F20;
}

// 0x80119FFC
extern "C" s32 IngredientSelection_GetKeyIngredient(void) {
    return lbl_805FB26C;
}

// 0x8011A004
extern "C" s32 IngredientSelection_GetSecondaryIngredient(void) {
    return lbl_805FB270;
}

// 0x8011A00C
extern "C" s32 IngredientSelection_GetPart(void) {
    return lbl_805FB274;
}

// 0x8011A014
extern "C" s32 IngredientSelection_GetEnhancementDefect(void) {
    return lbl_805FB278;
}

// 0x8011A044
extern "C" s32 IngredientSelection_GetStoredText(void) {
    return *(s32*)lbl_805FB28C;
}

// 0x80140CE0
extern "C" s32 fn_80140CE0(void) {
    return lbl_805FB438;
}

// 0x8018C8E4
extern "C" u8* fn_8018C8E4(void) {
    return *(u8**)lbl_805FB650;
}

// 0x801D66B4
extern "C" u8* Session_801D66B4(void) {
    return *(u8**)&lbl_805FB800;
}

// 0x801F38F0
extern "C" s32 fn_801F38F0(void) {
    return lbl_805FB9EC;
}

// 0x80070450
extern "C" void fn_80070450(s32 a3) {
    *(s32*)lbl_805FB128 = a3;
}

// 0x8011A03C
extern "C" void IngredientSelection_SetStoredText(s32 a3) {
    *(s32*)lbl_805FB28C = a3;
}

// 0x8018C8EC
extern "C" void fn_8018C8EC(s32 a3) {
    *(s32*)lbl_805FB650 = a3;
}

// 0x801D66BC
extern "C" void fn_801D66BC(s32 a3) {
    *(s32*)&lbl_805FB800 = a3;
}

// 0x801F38E8
extern "C" void fn_801F38E8(s32 a3) {
    lbl_805FB9EC = a3;
}
