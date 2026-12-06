// Small field accessors, constant returns and table lookups, seventeenth batch. Each function reads or
// writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Constant returns give the value the PowerPC code loads into r3.
#include "types.h"

// 0x800DD564
extern "C" void fn_800DD564(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x1EC) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x1F0) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x1F4) = *(f32*)(a4 + 0x8);
}

// 0x800DD580
extern "C" void fn_800DD580(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x1D8) = f1;
    *(f32*)(a3 + 0x1DC) = f1;
}

// 0x800DE28C
// Copies two floats of a4 (+0x50, +0x54) to a3 and stores a4's +0x58 plus f1 at +0x8.
extern "C" void fn_800DE28C(u8* a3, u8* a4, f32 f1) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x50);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x54);
    *(f32*)(a3 + 0x8) = f1 + *(f32*)(a4 + 0x58);
}

// 0x800DE4FC
extern "C" void fn_800DE4FC(u8* a3, u8* a4) {
    *(u32*)(a3 + 0x1F8) = *(u32*)(a4 + 0x0);
}

// 0x800DE534
// Sets or clears the flag bit 0x4 of the flags word at +0x1F8.
extern "C" void fn_800DE534(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x1F8);
    if (a4 != 0) {
        flags |= 0x4;
    } else {
        flags &= ~0x4u;
    }
    *(u32*)(a3 + 0x1F8) = flags;
}

// 0x800C72B4
extern "C" void fn_800C72B4(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x8) = a4;
    *(s32*)(a3 + 0x10) = 2;
}

// 0x8010BB54
extern "C" void fn_8010BB54(u8* a3) {
    *(s32*)(a3 + 0xB04) = -1;
    *(s32*)(a3 + 0xB00) = -1;
}

// 0x8011BA48
// Sets the pointer at +0x259C to a4 plus four bytes per entry of the count at +0x25A0.
extern "C" void fn_8011BA48(u8* a3, s32 a4) {
    u32 count = *(u32*)(a3 + 0x25A0);
    *(u32*)(a3 + 0x259C) = (u32)a4 + (count << 2);
}

// 0x8011D670
extern "C" void StatisticsBook_Open(u8* a3) {
    *(u32*)(a3 + 0x1C) = 0;
    *(u32*)(a3 + 0x20) = 0;
    *(u32*)(a3 + 0x8) = 4;
    *(u32*)(a3 + 0x4) = 1;
}

// 0x8007D2BC
extern "C" void fn_8007D2BC(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x801191AC
extern "C" u32 fn_801191AC(u8* a3) {
    return *(u32*)(a3 + 0x28) == 1;
}

// 0x80119538
extern "C" u32 fn_80119538(u8* a3) {
    u32 count = *(u32*)(a3 + 0x30);
    return *(u32*)(a3 + 0x2C) - (count << 2);
}

// 0x80119630
extern "C" u32 fn_80119630(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0xF30);
}

// 0x80119644
extern "C" u32 fn_80119644(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0x1104);
}

// 0x80119658
extern "C" u32 fn_80119658(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0x12D8);
}

// 0x8011BA5C
extern "C" u32 fn_8011BA5C(u8* a3) {
    u32 count = *(u32*)(a3 + 0x259C);
    return count - (count << 2);
}

// 0x8011BA7C
extern "C" u32 fn_8011BA7C(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2768);
}

// 0x8011BA90
extern "C" u32 fn_8011BA90(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2928);
}

// 0x8011BAA4
extern "C" u32 fn_8011BAA4(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2AE8);
}

// 0x8011E94C
extern "C" u32 fn_8011E94C(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 0;
}

// 0x8011E95C
extern "C" u32 fn_8011E95C(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 1;
}

// 0x8011E970
extern "C" u32 fn_8011E970(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 2;
}

// 0x8011E984
extern "C" u32 fn_8011E984(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 3;
}

// 0x8011E998
extern "C" u32 fn_8011E998(u8* a3) {
    return *(u32*)(a3 + 0x20) == 0;
}

// 0x8011F1C4
extern "C" u32 fn_8011F1C4(u8* a3) {
    return *(u32*)(a3 + 0x30) != 0;
}

// 0x8010A9F4
// True when the bits of a4 overlap the word at +0x0 of a3.
extern "C" u32 fn_8010A9F4(u8* a3, s32 a4) {
    u32 both = *(u32*)(a3 + 0x0) & (u32)a4;
    return both != 0;
}

// 0x800C73B4
extern "C" s32 fn_800C73B4(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 2) {
        return *(s32*)(a3 + 0x4);
    }
    return 0;
}

// 0x800C73D0
extern "C" s32 fn_800C73D0(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 1) {
        return *(s32*)(a3 + 0x4);
    }
    return 0;
}

// 0x800C73EC
extern "C" s32 fn_800C73EC(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 3) {
        return *(s32*)(a3 + 0x4);
    }
    return 0;
}

// 0x800DE55C
// True when the state word at +0x13C is 2 and the byte at +0xC8 is clear.
extern "C" s32 fn_800DE55C(u8* a3) {
    if (*(s32*)(a3 + 0x13C) == 2 && *(u8*)(a3 + 0xC8) == 0) {
        return 1;
    }
    return 0;
}

// 0x800A43A8
// Word at +0x2E8 of entry a5 in the row a4 of the table at a3 (40-byte rows).
extern "C" s32 fn_800A43A8(s32 a3, s32 a4, s32 a5) {
    u8* base = (u8*)(uintptr_t)(u32)a3;
    u8* entry = base + (u32)a4 * 0x28 + ((u32)a5 << 2);
    return *(s32*)(entry + 0x2E8);
}

// 0x800B6328
// Stores a4 at +0x2DC of the entry a5 of the table at a3 and returns that entry's address.
extern "C" u32 fn_800B6328(s32 a3, s32 a4, s32 a5) {
    u8* entry = (u8*)(uintptr_t)(u32)a3 + ((u32)a5 << 2);
    *(s32*)(entry + 0x2DC) = a4;
    return (u32)entry;
}

// 0x800B66E0
extern "C" u32 fn_800B66E0(s32 a3, s32 a4, s32 a5) {
    u8* entry = (u8*)(uintptr_t)(u32)a3 + ((u32)a5 << 2);
    *(s32*)(entry + 0x2DC) = a4;
    return (u32)entry;
}

// 0x800D8F70
// Copies the three floats at the start of the block that a3 points at (+0x4) into a4; returns that block.
extern "C" u8* fn_800D8F70(u8* a3, u8* a4) {
    u8* src = *(u8**)(a3 + 0x4);
    *(f32*)(a4 + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(a4 + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(a4 + 0x8) = *(f32*)(src + 0x8);
    return src;
}

// 0x80056208
extern "C" s32 fn_80056208(void) {
    return 0;
}

// 0x8007A318
extern "C" s32 fn_8007A318(void) {
    return 0;
}

// 0x8007A324
extern "C" s32 fn_8007A324(void) {
    return 0;
}

// 0x8007A340
extern "C" s32 fn_8007A340(void) {
    return 0;
}

// 0x80098560
extern "C" s32 fn_80098560(void) {
    return 0;
}

// 0x8009863C
extern "C" s32 fn_8009863C(void) {
    return 1;
}

// 0x8009F594
extern "C" s32 fn_8009F594(void) {
    return 0;
}

// 0x800DE4D4
extern "C" s32 fn_800DE4D4(void) {
    return 0;
}

// 0x800DE508
extern "C" s32 fn_800DE508(void) {
    return 0;
}

// 0x800DE514
extern "C" s32 fn_800DE514(void) {
    return 0;
}

// 0x800DE584
extern "C" s32 fn_800DE584(void) {
    return 5;
}

// 0x800F5FD4
extern "C" s32 fn_800F5FD4(void) {
    return 0;
}

// 0x8010A3B8
extern "C" s32 fn_8010A3B8(void) {
    return 0;
}

// 0x8010A42C
extern "C" s32 fn_8010A42C(void) {
    return 0;
}

// 0x8011D9A0
extern "C" s32 fn_8011D9A0(u8* a3) {
    (void)a3;
    return 0;
}
