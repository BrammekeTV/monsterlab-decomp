// Small checks, field stores, table counters and constant-return slots, twenty-fifth batch. Each function reads or
// writes the fields at the offsets in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Checks return 1 when the bytes match and 0 otherwise, as the PowerPC code does.
#include "types.h"

// 0x80220A2C
extern "C" s32 fn_80220A2C(void) {
    return 0;
}

// 0x801B6E8C
extern "C" s32 fn_801B6E8C(void) {
    return 1;
}

// 0x801F5E3C
extern "C" s32 fn_801F5E3C(void) {
    return 1;
}

// 0x80196E7C
// Stores a4 at +0x8. When a4 is 0 the word at +0x4 is stored instead. Returns 0.
extern "C" s32 fn_80196E7C(u8* a3, s32 a4) {
    s32 value = a4;
    if (a4 == 0) {
        value = *(s32*)(a3 + 0x4);
    }
    *(s32*)(a3 + 0x8) = value;
    return 0;
}

// 0x801DFAC0
// Stores a4 at +0x0, a5 at +0x4, +0x8, +0xC and +0x10, and 0 at +0x14.
extern "C" void fn_801DFAC0(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a5;
    *(s32*)(a3 + 0x8) = a5;
    *(s32*)(a3 + 0xC) = a5;
    *(s32*)(a3 + 0x10) = a5;
    *(s32*)(a3 + 0x14) = 0;
}

// 0x80119600
// Returns 1 when a4 plus four times the word at +0x30 lies in [0, the word at +0xD58), else 0.
extern "C" s32 fn_80119600(u8* a3, s32 a4) {
    s32 slot = a4 + *(s32*)(a3 + 0x30) * 4;
    if (slot < *(s32*)(a3 + 0xD58) && slot >= 0) {
        return 1;
    }
    return 0;
}

// 0x801B41F0
// Returns the word that the pointer at +0x4 refers to, or 0 when that pointer is NULL.
extern "C" s32 fn_801B41F0(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    if (obj != 0) {
        return *(s32*)obj;
    }
    return 0;
}

// 0x801F5248
// Returns 1 when the word at +0x4 is 6, else 0.
extern "C" u32 fn_801F5248(u8* a3) {
    return *(s32*)(a3 + 0x4) == 6 ? 1u : 0u;
}

// 0x80208CA8
// Returns 1 when the byte at +0x8 is 0 or the word at +0x4 is 6, else 0.
extern "C" s32 fn_80208CA8(u8* a3) {
    if (*(u8*)(a3 + 0x8) == 0 || *(s32*)(a3 + 0x4) == 6) {
        return 1;
    }
    return 0;
}

// 0x801F59F0
// Returns the address a3 + 0x18 when 0x18 is below the word at +0x10 (unsigned), else NULL.
extern "C" u8* fn_801F59F0(u8* a3) {
    if (0x18u < *(u32*)(a3 + 0x10)) {
        return a3 + 0x18;
    }
    return 0;
}

// 0x8020415C
// Clears the words at +0x8C, +0x90, +0x94, +0x98, +0x9C, +0xB4, +0xB8 and +0xBC, and sets the word at +0xA0 to 2.
extern "C" void fn_8020415C(u8* a3) {
    *(s32*)(a3 + 0xB4) = 0;
    *(s32*)(a3 + 0xB8) = 0;
    *(s32*)(a3 + 0x9C) = 0;
    *(s32*)(a3 + 0xA0) = 2;
    *(s32*)(a3 + 0x8C) = 0;
    *(s32*)(a3 + 0x94) = 0;
    *(s32*)(a3 + 0x90) = 0;
    *(s32*)(a3 + 0x98) = 0;
    *(s32*)(a3 + 0xBC) = 0;
}

// 0x8020418C
// Clears the words at +0x0, +0x4, +0xC and +0x110 and the bytes at +0xFC, +0xFD and +0xFE.
extern "C" void fn_8020418C(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0xC) = 0;
    *(u8*)(a3 + 0xFC) = 0;
    *(u8*)(a3 + 0xFD) = 0;
    *(u8*)(a3 + 0xFE) = 0;
    *(s32*)(a3 + 0x110) = 0;
}

// 0x80216C60
// Sets the words at +0x0 and +0xA8 to -1 and clears the bytes at +0x8, +0x9 and +0xA.
extern "C" void fn_80216C60(u8* a3) {
    *(s32*)(a3 + 0x0) = -1;
    *(s32*)(a3 + 0xA8) = -1;
    *(u8*)(a3 + 0x8) = 0;
    *(u8*)(a3 + 0x9) = 0;
    *(u8*)(a3 + 0xA) = 0;
}
