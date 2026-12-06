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

// 0x802285FC
extern "C" s32 fn_802285FC(u8* a3) {
    return *(s32*)(a3 + 0xA00);
}

// 0x8022CD2C
extern "C" s32 fn_8022CD2C(u8* a3) {
    return *(s32*)(a3 + 0x9FC);
}

// 0x8022DE84
extern "C" s32 fn_8022DE84(u8* a3) {
    return *(s32*)(a3 + 0x9D0);
}

// 0x802186D0
extern "C" void fn_802186D0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x54) = a4;
}

// 0x80220168
extern "C" u8* fn_80220168(u8* a3) {
    return a3 + 0x406C;
}
