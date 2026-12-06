// Plain small-data cells and table indexers, thirteenth round of leaves: pointer-cell tests, flag cells, resets
// that zero a few cells, float constants copied to out parameters, and indexers that step by a fixed record
// size. The cells keep their lbl_ names (nothing that reads them names them yet).
#include "types.h"

extern u8*  lbl_805FB134;
extern u8   lbl_805FB06A;
extern u8   lbl_805F8C88[];
extern u8   lbl_805FB340;
extern u8   lbl_805FB9E0[];
extern u8   lbl_805FB7F0;
extern u8*  lbl_805FB728;
extern u8*  lbl_805FB72C;
extern u8*  lbl_805FB2E8;
extern u8   lbl_805FB1A0;
extern u8   lbl_805FB1A1;
extern u8   lbl_805FB1A4[];
extern u8   lbl_805FBB54[];
extern f32  lbl_805FE4B8;
extern u8   lbl_805FB580[];
extern u8   lbl_805FB590[];
extern u8   lbl_805FF490[];
extern u8   lbl_805FF530[];
extern s32  lbl_805FB124;
extern u8   lbl_805FB128[];
extern void* lbl_805FB528;
extern s32  lbl_805FB440;
extern u8   lbl_805FB444;
extern s32  lbl_805FB448;
extern s32  lbl_805FB44C;
extern u8   lbl_805FB450[];
extern u8   lbl_805FB454;
extern u8   lbl_805FB8CC[];
extern u8   lbl_805FB8D0[];
extern f32  lbl_805FE0B4;
extern f32  lbl_805FD848;
extern void* lbl_805FB704;
extern void* lbl_805FB4A0;

// Return the pointer cell when it is null or its first word is 0.
// 0x80021750
extern "C" u8* fn_80021750(void) {
    u8* p = lbl_805FB134;
    if (p == 0) return p;
    if (*(s32*)p == 0) return p;
    return 0;
}

// The same with the first word equal to 1.
// 0x8006FBDC
extern "C" u8* fn_8006FBDC(void) {
    u8* p = lbl_805FB134;
    if (p == 0) return p;
    if (*(s32*)p == 1) return p;
    return 0;
}

// 0x80042BE8
extern "C" s32 fn_80042BE8(void) {
    lbl_805FB06A = 1;
    return 1;
}

// 1 when the second argument equals the cell.
// 0x800CD7C0
extern "C" s32 fn_800CD7C0(s32 a3, s32 a4) {
    if ((u32)a4 != *(u32*)lbl_805F8C88) return 0;
    return 1;
}

// 0x80139FF0
extern "C" u32 fn_80139FF0(void) { return lbl_805FB340 == 1; }

// 0x801F581C
extern "C" u32 fn_801F581C(void) { return lbl_805FB9E0[0] == 1; }

// 0x801D659C
extern "C" void fn_801D659C(void) {
    if (lbl_805FB7F0 == 0) return;
    lbl_805FB7F0 = 0;
}

// 0x801CAD70
extern "C" void fn_801CAD70(void) {
    *(s32*)&lbl_805FB728 = 0;
    *(s32*)&lbl_805FB72C = 0;
}

// The next three read or clear fields of the object behind lbl_805FB2E8 (the first two allow a null cell).
// 0x80126354
extern "C" s32 fn_80126354(void) {
    u8* p = lbl_805FB2E8;
    if (p == 0) return 0;
    return *(s32*)(p + 0x108);
}

// 0x801265F4
extern "C" u8* fn_801265F4(void) {
    u8* p = lbl_805FB2E8;
    if (p == 0) return p;
    p[0x10C] = 0;
    return p;
}

// 0x8012670C
extern "C" s32 fn_8012670C(void) { return *(s32*)(lbl_805FB2E8 + 0x148); }

// 0x800DD8A0
extern "C" void fn_800DD8A0(u8* a3) {
    *(s32*)(a3 + 8) = 0;
    lbl_805FB1A1 = 0;
    lbl_805FB1A0 = 0;
}

// The byte at +1 of the cell lbl_805FB1A4: set (returning the cell) and get.
// 0x800DD3BC
extern "C" u8* fn_800DD3BC(s32 a3, s32 a4) {
    lbl_805FB1A4[1] = (u8)a4;
    return lbl_805FB1A4;
}

// 0x800DD3C8
extern "C" u32 fn_800DD3C8(void) { return lbl_805FB1A4[1]; }

// 0x80208A38
extern "C" void fn_80208A38(u8* a3) {
    *(s32*)(a3 + 0xB8) = 0;
    *(s32*)(a3 + 0xBC) = -1;
    *(s32*)(a3 + 0xC0) = 0;
    lbl_805FBB54[0] = 0;
}

// 0x800CAAC4
extern "C" void fn_800CAAC4(u8* a3) {
    f32 v = lbl_805FE4B8;
    a3[8] = 0;
    *(f32*)(a3 + 0) = v;
    *(f32*)(a3 + 4) = v;
    a3[9] = 0;
}

// The next three store constants through their out pointers.
// 0x8015EB28
extern "C" void fn_8015EB28(s32 a3, u8* a4, u8* a5) {
    *(f32*)a4 = *(f32*)lbl_805FB590;
    *(f32*)a5 = *(f32*)lbl_805FB580;
}

// 0x80166034
extern "C" void fn_80166034(s32 a3, u8* a4) { *(f32*)a4 = *(f32*)lbl_805FF490; }

// 0x80168350
extern "C" void fn_80168350(s32 a3, u8* a4) { *(f32*)a4 = *(f32*)lbl_805FF530; }

// 0x8007043C
extern "C" void fn_8007043C(void) { lbl_805FB124 = *(s32*)lbl_805FB128; }

// 0x80156AAC
extern "C" u8* fn_80156AAC(u8* a3) {
    *(s32*)a3 = 0x30;
    return *(u8**)&lbl_805FB528;
}

// The next two clear the same six cells; two copies at two addresses.
// 0x801420EC
extern "C" void fn_801420EC(void) {
    lbl_805FB440 = 0;
    lbl_805FB444 = 0;
    lbl_805FB448 = 0;
    lbl_805FB44C = 0;
    *(s32*)lbl_805FB450 = 0;
    lbl_805FB454 = 0;
}

// 0x80142470
extern "C" void fn_80142470(void) {
    lbl_805FB440 = 0;
    lbl_805FB444 = 0;
    lbl_805FB448 = 0;
    lbl_805FB44C = 0;
    *(s32*)lbl_805FB450 = 0;
    lbl_805FB454 = 0;
}

// Returns the old value of the counter and decrements it; the other cell is cleared.
// 0x801E65A0
extern "C" s32 fn_801E65A0(void) {
    s32 old = *(s32*)lbl_805FB8D0;
    *(s32*)lbl_805FB8CC = 0;
    *(s32*)lbl_805FB8D0 = old - 1;
    return old;
}

// 0x800B154C
extern "C" void fn_800B154C(u8* a3, s32 a4) {
    f32 v = lbl_805FE0B4;
    *(s32*)(a3 + 0x264) = a4;
    *(f32*)(a3 + 0x268) = v;
    *(s32*)(a3 + 0x26C) = 0;
}

// 0x80083770
extern "C" void fn_80083770(u8* a3, s32 a4) {
    s32 flags = *(s32*)(a3 + 0x15C);
    f32 v = lbl_805FD848;
    *(s32*)(a3 + 0x264) = a4;
    *(s32*)(a3 + 0x15C) = flags | 0x400000;
    *(f32*)(a3 + 0x268) = v;
}

// 0x80225C10
extern "C" void fn_80225C10(u8* a3, s32 a4, s32 a5, s32 a6) {
    *(s32*)(a3 + 0x144) = a6;
    *(s32*)(a3 + 0x140) = a5;
}

// Table lookups: element a4 of a word table (a4 == -1 gives 0 for the first two).
// 0x8022CD34
extern "C" s32 fn_8022CD34(u8* a3, s32 a4) {
    if (a4 == -1) return 0;
    return *(s32*)(a3 + a4 * 4 + 0x928);
}

// 0x802280B0
extern "C" s32 fn_802280B0(u8* a3, s32 a4) {
    if (a4 == -1) return 0;
    return *(s32*)(a3 + a4 * 4 + 0x958);
}

// 0x8022D93C
extern "C" s32 fn_8022D93C(u8* a3, s32 a4) { return *(s32*)(a3 + a4 * 4 + 0x980); }

// Set and get of word a4 (below 0x20) of a table that starts at +4.
// 0x801DFF3C
extern "C" u8* fn_801DFF3C(u8* a3, u32 a4, s32 a5) {
    if (a4 >= 0x20) return a3;
    u8* p = a3 + a4 * 4;
    *(s32*)(p + 4) = a5;
    return p;
}

// 0x801DFF54
extern "C" s32 fn_801DFF54(u8* a3, u32 a4) {
    if (a4 >= 0x20) return 0;
    return *(s32*)(a3 + a4 * 4 + 4);
}

// Bit 2 of the flag word clear, for a non-null object.
// 0x801F38F8
extern "C" u32 fn_801F38F8(u8* a3) {
    if (a3 != 0) return ((*(u32*)(a3 + 0xB8) >> 2) & 1) ^ 1;
    return 0;
}

// The 12-bit field at bits 16..27, sign-extended from bit 15 of the field (never set: the field is 12 bits).
// 0x801E239C
extern "C" u32 fn_801E239C(u32 a3) {
    u32 t = (a3 >> 16) & 0xFFF;
    if ((t & 0x8000) == 0) return t;
    return t | 0xFFFF0000u;
}

// 0x800D3930
extern "C" s32 fn_800D3930(u8* a3) { return *(s32*)(a3 + 0x30000 - 9000); }

// Record addresses: base plus index times the record size, plus a header.
// 0x80218B8C
extern "C" u8* fn_80218B8C(u8* a3, s32 a4) { return a3 + a4 * 12 + 12; }

// 0x8022014C
extern "C" u8* fn_8022014C(u8* a3, s32 a4) { return a3 + a4 * 4100 + 92; }

// 0x8021529C
extern "C" s32 fn_8021529C(u8* a3, s32 a4, s32 a5) { return *(s32*)(a3 + a4 * 20 + a5 * 4 + 0x80); }

// 0x802152E4
extern "C" s32 fn_802152E4(u8* a3, s32 a4, s32 a5) { return *(s32*)(a3 + a4 * 20 + a5 * 4 + 0xA8); }

// 0x801C6604
extern "C" s32 fn_801C6604(s32 a3) { return *(s32*)(*(u8**)&lbl_805FB704 + a3 * 16 + 12); }

// 0x801483BC
extern "C" u8* fn_801483BC(s32 a3) { return *(u8**)&lbl_805FB4A0 + a3 * 28; }
