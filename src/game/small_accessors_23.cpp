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

// 0x801AB80C
// Stores f1 at +0x28; returns 0.
extern "C" s32 UIAnimPlayer_SetRate(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x28) = f1;
    return 0;
}

// 0x801CB95C
// Returns the address of entry [a4] of the 0x10-byte records that start at a3 + 0xC0.
extern "C" u32 fn_801CB95C(s32 a3, s32 a4) {
    return (u32)(a3 + a4 * 0x10 + 0xC0);
}

// 0x801CB96C
// Returns the address 8 bytes past the pointer at +0x14, or 0 when that pointer is NULL.
extern "C" u32 fn_801CB96C(u8* a3) {
    u8* block = *(u8**)(a3 + 0x14);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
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

// 0x801CC8AC
// Returns the address 8 bytes past the pointer at +0x0, or 0 when that pointer is NULL.
extern "C" u32 fn_801CC8AC(u8* a3) {
    u8* block = *(u8**)(a3 + 0x0);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
    return 0;
}

// 0x801CC8E0
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_801CC8E0(u8* a3) {
    return a3;
}

// 0x801CC90C
// Like fn_801CBCDC: returns the address 8 bytes past the pointer stored 4 bytes before a4, or 0 when NULL.
extern "C" u32 fn_801CC90C(s32 a3, u8* a4) {
    (void)a3;
    u8* block = *(u8**)(a4 - 0x4);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
    return 0;
}

// 0x801CBD10
// Returns 1 when the word at +0x7C of a4 equals the word at +0x24 of a3, else 0.
extern "C" u32 fn_801CBD10(u8* a3, u8* a4) {
    return *(s32*)(a4 + 0x7C) == *(s32*)(a3 + 0x24) ? 1u : 0u;
}

// 0x801CCFAC
// Stores the float at +0x4 of a4 at +0x0 of a3.
extern "C" void fn_801CCFAC(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x4);
}

// 0x801CCFB8
// Stores the float at +0x0 of a4 at +0x0 of a3.
extern "C" void fn_801CCFB8(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x801CE2D4
// Sets bit 0x4 of the flags at +0x0 when a4 is not 0, clears it otherwise.
extern "C" void fn_801CE2D4(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x0);
    if (a4 != 0) {
        flags |= 0x4u;
    } else {
        flags &= ~0x4u;
    }
    *(u32*)(a3 + 0x0) = flags;
}

// 0x801CE2FC
// Returns bit 0x4 of the word at +0x0 as 0 or 1.
extern "C" u32 fn_801CE2FC(u8* a3) {
    return (*(u32*)(a3 + 0x0) >> 2) & 0x1u;
}

// 0x801CE488
// Stores the float at +0x0 of a4 at +0xA8 of a3.
extern "C" void fn_801CE488(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a4 + 0x0);
}

// 0x801CE49C
// Returns the address of the block at +0xA8.
extern "C" u8* fn_801CE49C(u8* a3) {
    return a3 + 0xA8;
}

// 0x801CE544
// Returns the address of the block at +0x70.
extern "C" u8* fn_801CE544(u8* a3) {
    return a3 + 0x70;
}

// 0x801D050C
// Stores the float at +0x0 of a4 at +0x0 of a3.
extern "C" void fn_801D050C(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x801D0518
// Stores the float at +0x0 of a4 at +0x4 of a3.
extern "C" void fn_801D0518(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x0);
}

// 0x801D0524
// Stores the float at +0x0 of a4 at +0x8 of a3.
extern "C" void fn_801D0524(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x0);
}

// 0x801D08D0
// Stores the float at +0x0 of a4 at +0xA4 of a3.
extern "C" void fn_801D08D0(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xA4) = *(f32*)(a4 + 0x0);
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

// 0x801D9AD4
// Clears the word at +0x48 and the byte at +0x50.
extern "C" void fn_801D9AD4(u8* a3) {
    *(s32*)(a3 + 0x48) = 0;
    *(u8*)(a3 + 0x50) = 0;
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

// 0x801EBD1C
// Stores a4 at +0x4 and clears the word at +0x0.
extern "C" void fn_801EBD1C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x4) = a4;
    *(s32*)(a3 + 0x0) = 0;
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
