// Small field accessors and setters (real bodies, not tail calls), fifth batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x8021D310
extern "C" u8 fn_8021D310(u8* a3) {
    return *(u8*)(a3 + 0x49);
}

// 0x8021D318
extern "C" u8 fn_8021D318(u8* a3) {
    return *(u8*)(a3 + 0x48);
}

// 0x8021EE94
extern "C" u8 fn_8021EE94(u8* a3) {
    return *(u8*)(a3 + 0x2C);
}

// 0x8021EFE8
extern "C" u8 fn_8021EFE8(u8* a3) {
    return *(u8*)(a3 + 0x1F);
}

// 0x8021F9B8
extern "C" s32 fn_8021F9B8(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

// 0x8021FF94
extern "C" void fn_8021FF94(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14) = a4;
}

// 0x8021FF9C
extern "C" void fn_8021FF9C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x18) = a4;
}

// 0x80220170
extern "C" s32 fn_80220170(u8* a3) {
    return *(s32*)(a3 + 0x5070);
}

// 0x80222994
extern "C" s32 fn_80222994(u8* a3) {
    return *(s32*)(a3 + 0x6AC);
}

// 0x802239C8
extern "C" s32 fn_802239C8(u8* a3) {
    return *(s32*)(a3 + 0x11C);
}

// 0x80226C24
extern "C" s32 fn_80226C24(u8* a3) {
    return *(s32*)(a3 + 0x6B4);
}

// 0x80226C2C
extern "C" s32 fn_80226C2C(u8* a3) {
    return *(s32*)(a3 + 0x6B8);
}

// 0x802285FC
extern "C" s32 fn_802285FC(u8* a3) {
    return *(s32*)(a3 + 0xA00);
}

// 0x80229028
extern "C" s32 fn_80229028(u8* a3) {
    return *(s32*)(a3 + 0x9D4);
}

// 0x80229544
extern "C" s32 fn_80229544(u8* a3) {
    return *(s32*)(a3 + 0x9D8);
}

// 0x8022A904
extern "C" s32 fn_8022A904(u8* a3) {
    return *(s32*)(a3 + 0x9E0);
}

// 0x8022AE68
extern "C" s32 fn_8022AE68(u8* a3) {
    return *(s32*)(a3 + 0x9E4);
}

// 0x8022B384
extern "C" s32 fn_8022B384(u8* a3) {
    return *(s32*)(a3 + 0x9E8);
}

// 0x8022B8A0
extern "C" s32 fn_8022B8A0(u8* a3) {
    return *(s32*)(a3 + 0x9EC);
}

// 0x8022BDD4
extern "C" s32 fn_8022BDD4(u8* a3) {
    return *(s32*)(a3 + 0x9F0);
}

// 0x8022C7E8
extern "C" s32 fn_8022C7E8(u8* a3) {
    return *(s32*)(a3 + 0x9F8);
}

// 0x8022CD2C
extern "C" s32 fn_8022CD2C(u8* a3) {
    return *(s32*)(a3 + 0x9FC);
}

// 0x8022DE84
extern "C" s32 fn_8022DE84(u8* a3) {
    return *(s32*)(a3 + 0x9D0);
}

// 0x8022E430
extern "C" s32 fn_8022E430(u8* a3) {
    return *(s32*)(a3 + 0x740);
}

// 0x8022E438
extern "C" s32 fn_8022E438(u8* a3) {
    return *(s32*)(a3 + 0x73C);
}

// 0x80213150
extern "C" void BattleSetIntroOutro(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA34) = a4;
}

// 0x80213810
extern "C" void BattleSetPresenter(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA38) = a4;
}

// 0x802186D0
extern "C" void fn_802186D0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x54) = a4;
}

// 0x80220168
extern "C" u8* fn_80220168(u8* a3) {
    return a3 + 0x406C;
}
