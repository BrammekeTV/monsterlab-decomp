// Small pointer steps, flag updates, field stores and no-op slots, twenty-third batch. Each function reads or
// writes the fields at the offsets in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Slots with no work return 0 (or 1), as the PowerPC code does.
#include "types.h"

// 0x801A2538
extern "C" s32 fn_801A2538(void) {
    return 0;
}

// 0x801A2540
extern "C" s32 fn_801A2540(void) {
    return 0;
}

// 0x801A2E84
extern "C" s32 fn_801A2E84(void) {
    return 0;
}

// 0x801A2E8C
extern "C" s32 fn_801A2E8C(void) {
    return 0;
}

// 0x801A3908
extern "C" s32 fn_801A3908(void) {
    return 0;
}

// 0x801A511C
extern "C" s32 fn_801A511C(void) {
    return 0;
}

// 0x801A81D8
extern "C" s32 fn_801A81D8(void) {
    return 0;
}

// 0x801A8AF4
extern "C" s32 fn_801A8AF4(void) {
    return 0;
}

// 0x801CBCDC
// Returns the address 8 bytes past the pointer stored 4 bytes before a4, or 0 when that pointer is NULL.
extern "C" u32 fn_801CBCDC(s32 a3, u8* a4) {
    (void)a3;
    u8* block = *(u8**)(a4 - 0x4);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
    return 0;
}

// 0x801D949C
// Updates the flags at +0x8: bit 0x10 moves to bit 0x20 (set when 0x10 was set, cleared otherwise), then
// bit 0x10 is cleared.
extern "C" void fn_801D949C(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x8);
    if ((flags & 0x10u) != 0) {
        flags |= 0x20u;
    } else {
        flags &= ~0x20u;
    }
    flags &= ~0x10u;
    *(u32*)(a3 + 0x8) = flags;
}

// 0x801DA7C0
// Returns the word at +0x4C.
extern "C" s32 fn_801DA7C0(u8* a3) {
    return *(s32*)(a3 + 0x4C);
}

// 0x801E29C8
// Returns bit 0x2 of the word at +0x0.
extern "C" u32 fn_801E29C8(u8* a3) {
    return *(u32*)(a3 + 0x0) & 0x2u;
}

// 0x801E2368
// Returns 1 when the low byte of the word at +0x0 is 1, else 0.
extern "C" u32 fn_801E2368(u8* a3) {
    return (*(u32*)(a3 + 0x0) & 0xFFu) == 1u ? 1u : 0u;
}

// 0x801EE144
// Clears the words at +0x4, +0x8, +0xC and +0x10 and the byte at +0x0.
extern "C" void fn_801EE144(u8* a3) {
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x10) = 0;
    *(u8*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0xC) = 0;
}

// 0x801F0050
// Clears the word at +0x8.
extern "C" void fn_801F0050(u8* a3) {
    *(s32*)(a3 + 0x8) = 0;
}
