// Small functions that return a float or write one, ninth round of leaves: constant getters (each returns the
// value of its small-data cell), a few scalings and clamps, wrappers that hand a field of the object on to a
// float getter, and float setters for four sbss cells. Pointers are 32-bit in the Win32 build. Several of the
// getters have no caller in the decompiled code yet, so their meaning stays open.
#include <math.h>
#include "types.h"

extern "C" {
f32 fn_8007CFA4(u8* p);   // 0x8007CFA4
f32 fn_8007CFAC(u8* p);   // 0x8007CFAC
f32 fn_8007CFD8(u8* p);   // 0x8007CFD8
f32 fn_800B1D90(u8* p);   // 0x800B1D90
f32 fn_800BF870(u8* p);   // 0x800BF870
f32 fn_800C8A5C(u8* p);   // 0x800C8A5C
f32 fn_8010C194(u8* p);   // 0x8010C194
f32 MonsterRateAttack(u8* m);
f32 MonsterRateDefence(u8* m);
f32 MonsterRateEnergy(u8* m);
f32 MonsterRateHealth(u8* m);
f32 MonsterRateMadness(u8* m);
f32 PlayerRankFraction(void);
}

extern f32 lbl_805F97F0;
extern f32 lbl_805F98C4;
extern f32 lbl_805F98C8;
extern f32 lbl_805FB060;
extern u8 lbl_805FB140[];
extern f32 lbl_805FB174;
extern u8 lbl_805FB398[];
extern u8 lbl_805FB39C[];
extern u8 lbl_805FB3A0[];
extern u8 lbl_805FB3A4[];
extern f32 lbl_805FC8BC;
extern f32 lbl_805FC8C8;
extern u8 lbl_805FC8D4[];
extern f32 lbl_805FD5D8;
extern u8 lbl_805FD630[];
extern f32 lbl_805FD750;
extern u8 lbl_805FD958[];
extern f32 lbl_805FDB38;
extern f32 lbl_805FDB60;
extern u8 lbl_805FDC64[];
extern f32 lbl_805FDE08;
extern f32 lbl_805FDF18;
extern f32 lbl_805FDF1C;
extern f32 lbl_805FE230;
extern f32 lbl_805FE244;
extern u8 lbl_805FE268[];
extern f32 lbl_805FE488;
extern f32 lbl_805FE5B0;
extern f32 lbl_805FE5B4;
extern f32 lbl_805FE5B8;
extern f32 lbl_805FE70C;
extern f32 lbl_805FE7C4;
extern f32 lbl_805FE8B0;
extern f32 lbl_805FE9A0;
extern f32 lbl_805FE9D0;
extern f32 lbl_805FE9D8;
extern f32 lbl_805FE9E0;
extern f32 lbl_805FEA54;
extern f32 lbl_805FEA88;
extern f32 lbl_805FECE0;
extern f32 lbl_805FF228;
extern f32 lbl_805FF22C;

// 0x80020458
extern "C" f32 fn_80020458(void) {
    return lbl_805FC8BC;
}

// 0x80071BA0
extern "C" f32 fn_80071BA0(void) {
    return lbl_805FD5D8;
}

// 0x800747B4
extern "C" f32 fn_800747B4(void) {
    return *(f32*)lbl_805FD630;
}

// 0x80087FFC
extern "C" f32 fn_80087FFC(void) {
    return *(f32*)lbl_805FD958;
}

// 0x80094FA0
extern "C" f32 fn_80094FA0(void) {
    return lbl_805FDB38;
}

// 0x8009A644
extern "C" f32 fn_8009A644(void) {
    return *(f32*)lbl_805FDC64;
}

// 0x8009EC28
extern "C" f32 fn_8009EC28(void) {
    return lbl_805FDE08;
}

// 0x8009F59C
extern "C" f32 fn_8009F59C(void) {
    return lbl_805FDE08;
}

// 0x800A9B94
extern "C" f32 fn_800A9B94(void) {
    return lbl_805FDF1C;
}

// 0x800BB650
extern "C" f32 fn_800BB650(void) {
    return lbl_805FE244;
}

// 0x800D0290
extern "C" f32 fn_800D0290(void) {
    return lbl_805FE5B0;
}

// 0x800D0298
extern "C" f32 fn_800D0298(void) {
    return lbl_805FE5B4;
}

// 0x800D33D8
extern "C" f32 fn_800D33D8(void) {
    return lbl_805FE5B8;
}

// 0x800DC504
extern "C" f32 fn_800DC504(void) {
    return lbl_805FE70C;
}

// 0x800DC50C
extern "C" f32 fn_800DC50C(void) {
    return lbl_805FE70C;
}

// 0x800DEF90
extern "C" f32 fn_800DEF90(void) {
    return lbl_805FE7C4;
}

// 0x800E2DEC
extern "C" f32 fn_800E2DEC(void) {
    return lbl_805FE8B0;
}

// 0x800E36C4
extern "C" f32 fn_800E36C4(void) {
    return lbl_805FE9A0;
}

// 0x800E37AC
extern "C" f32 fn_800E37AC(void) {
    return lbl_805FE9D0;
}

// 0x800E3894
extern "C" f32 fn_800E3894(void) {
    return lbl_805FE9D8;
}

// 0x800E3C64
extern "C" f32 fn_800E3C64(void) {
    return lbl_805FE9E0;
}

// 0x800E4BF4
extern "C" f32 fn_800E4BF4(void) {
    return lbl_805FEA54;
}

// 0x800E567C
extern "C" f32 fn_800E567C(void) {
    return lbl_805FEA88;
}

// 0x8013E3FC
extern "C" f32 fn_8013E3FC(void) {
    return *(f32*)lbl_805FB398;
}

// 0x8013E404
extern "C" f32 fn_8013E404(void) {
    return *(f32*)lbl_805FB39C;
}

// 0x8013E40C
extern "C" f32 fn_8013E40C(void) {
    return *(f32*)lbl_805FB3A0;
}

// 0x8013E414
extern "C" f32 fn_8013E414(void) {
    return *(f32*)lbl_805FB3A4;
}

// 0x801F0650
extern "C" f32 fn_801F0650(void) {
    return lbl_805F97F0;
}

// 0x801FFC48
extern "C" f32 fn_801FFC48(void) {
    return lbl_805F98C4;
}

// 0x801FFF1C
extern "C" f32 fn_801FFF1C(void) {
    return lbl_805F98C8;
}

// 0x8013E3D0
extern "C" void fn_8013E3D0(f32 f1) {
    *(f32*)lbl_805FB398 = f1;
}

// 0x8013E3D8
extern "C" void fn_8013E3D8(f32 f1) {
    *(f32*)lbl_805FB39C = f1;
}

// 0x8013E3E0
extern "C" void fn_8013E3E0(f32 f1) {
    *(f32*)lbl_805FB3A0 = f1;
}

// 0x8013E3E8
extern "C" void fn_8013E3E8(f32 f1) {
    *(f32*)lbl_805FB3A4 = f1;
}


// The next two functions are the same code at two addresses: with the divisor field at +0x58 equal to the
// first constant (zero) the result is that constant, otherwise (second constant * field +0x5C) / divisor.
// 0x8002146C
extern "C" f32 fn_8002146C(u8* a3) {
    f32 zero = lbl_805FC8C8;
    f32 div = *(f32*)(a3 + 0x58);
    if (zero == div) return zero;
    return (*(f32*)lbl_805FC8D4 * *(f32*)(a3 + 0x5C)) / div;
}

// 0x80021490
extern "C" f32 fn_80021490(u8* a3) {
    f32 zero = lbl_805FC8C8;
    f32 div = *(f32*)(a3 + 0x58);
    if (zero == div) return zero;
    return (*(f32*)lbl_805FC8D4 * *(f32*)(a3 + 0x5C)) / div;
}

// Value in [low +0x40, high +0x44] comes back unchanged, anything else (or NaN) gives the constant.
// 0x8002030C
extern "C" f32 fn_8002030C(u8* a3, f32 f1) {
    if (!(f1 >= *(f32*)(a3 + 0x40))) return lbl_805FC8BC;
    if (f1 <= *(f32*)(a3 + 0x44)) return f1;
    return lbl_805FC8BC;
}

// 0x8007CF94
extern "C" f32 fn_8007CF94(u8* a3) {
    return *(f32*)(a3 + 0x14) / lbl_805FD750;
}

// 0x80094F88
extern "C" f32 fn_80094F88(u8* a3) {
    return lbl_805FDB60 * *(f32*)(a3 + 0x35C);
}

// 0x800C8A64
extern "C" f32 fn_800C8A64(u8* a3) {
    return *(f32*)a3 / lbl_805FE488;
}

// Clamps *src into [lbl_805FF22C, lbl_805FF228] (NaN gives the low bound), stores the result and returns it.
// 0x8015FD74
extern "C" f32 fn_8015FD74(u8* a3, u8* a4) {
    f32 v = *(f32*)a4;
    f32 r;
    if (!(v >= lbl_805FF22C)) r = lbl_805FF22C;
    else if (v <= lbl_805FF228) r = v;
    else r = lbl_805FF228;
    *(f32*)a3 = r;
    return r;
}

// Smaller of two floats (the second when they compare equal), stored and returned.
// 0x801CE720
extern "C" f32 fn_801CE720(u8* a3, u8* a4, u8* a5) {
    f32 a = *(f32*)a4;
    f32 b = *(f32*)a5;
    f32 r = (a >= b) ? b : a;
    *(f32*)a3 = r;
    return r;
}

// Larger of two floats (the second when they compare equal), stored and returned.
// 0x801CE76C
extern "C" f32 fn_801CE76C(u8* a3, u8* a4, u8* a5) {
    f32 a = *(f32*)a4;
    f32 b = *(f32*)a5;
    f32 r = (a <= b) ? b : a;
    *(f32*)a3 = r;
    return r;
}

// 0x8004182C
extern "C" void fn_8004182C(f32 f1) {
    lbl_805FB060 = lbl_805FB060 + f1;
}

// 0x800AE3A8
extern "C" void fn_800AE3A8(f32 f1) {
    lbl_805FB174 = lbl_805FB174 - f1;
}

// 0x801F0658
extern "C" void fn_801F0658(f32 f1) {
    lbl_805F97F0 = fabsf(f1);
}

// The wrappers below hand a field of their object on to a float getter.
// 0x80079190
extern "C" f32 fn_80079190(void) {
    return fn_8007CF94(*(u8**)(*(u8**)lbl_805FB140 + 0x760));
}

// 0x80079FBC
extern "C" f32 fn_80079FBC(u8* a3) {
    return fn_8007CFA4(*(u8**)(a3 + 0x760));
}

// 0x80079FC4
extern "C" f32 fn_80079FC4(u8* a3) {
    return fn_8007CFAC(*(u8**)(a3 + 0x760));
}

// 0x80079FCC
extern "C" f32 fn_80079FCC(u8* a3) {
    return fn_8007CFD8(*(u8**)(a3 + 0x760));
}

// Without the sub-record at +0x94 the constant comes back.
// 0x800A9B7C
extern "C" f32 fn_800A9B7C(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x94);
    if (sub == 0) return lbl_805FDF18;
    return fn_800B1D90(sub);
}

// 0x800BB620
extern "C" f32 fn_800BB620(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x238);
    if (sub == 0) return *(f32*)lbl_805FE268;
    return fn_800BF870(sub);
}

// 0x800BB638
extern "C" f32 fn_800BB638(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x238);
    if (sub == 0) return lbl_805FE230;
    return fn_800BF870(sub);
}

// 0x800C4488
extern "C" f32 fn_800C4488(u8* a3) {
    return fn_8010C194(a3 + 0xD8);
}

// 0x800CF714
extern "C" f32 fn_800CF714(u8* a3) {
    return fn_800C8A5C(a3 + 0xF4);
}

// The next six read the monster (or player) record at +0x20 and rate it; with no record they give one constant.
// 0x801173A0
extern "C" f32 fn_801173A0(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateAttack(m);
}

// 0x801173B8
extern "C" f32 fn_801173B8(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateDefence(m);
}

// 0x801173D0
extern "C" f32 fn_801173D0(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateEnergy(m);
}

// 0x801173E8
extern "C" f32 fn_801173E8(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateHealth(m);
}

// 0x80117400
extern "C" f32 fn_80117400(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateMadness(m);
}

// The original passes the record on in r3 but PlayerRankFraction takes no argument.
// 0x80117418
extern "C" f32 fn_80117418(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return PlayerRankFraction();
}

// 0x8020B05C
extern "C" f32 AudioGetMusicVolume(void) {
    return fn_801FFC48();
}

// 0x8020B154
extern "C" f32 fn_8020B154(void) {
    return fn_801FFF1C();
}
