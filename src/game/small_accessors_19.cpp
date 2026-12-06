// Small field stores, flag setters, table lookups and range tests, nineteenth batch. Each function reads
// or writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Float returns are the value the PowerPC code leaves in f1.
#include "types.h"

// 0x8012A76C
// Sets the bits of a4 in the flags word at +0x3C.
extern "C" void fn_8012A76C(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x3C) = *(u32*)(a3 + 0x3C) | (u32)a4;
}

// 0x8012A790
extern "C" void fn_8012A790(u8* a3, u8* a4) {
    *(u32*)(a3 + 0x0) = *(u32*)(a4 + 0x0);
}

// 0x8012145C
extern "C" void fn_8012145C(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0xC) = f1;
    *(f32*)(a3 + 0x10) = f2;
    *(f32*)(a3 + 0x14) = f3;
}

// 0x80121434
extern "C" void fn_80121434(u8* a3, f32 f1, f32 f2) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
}

// 0x800DE4C8
extern "C" void fn_800DE4C8(u8* a3) {
    *(u8*)(a3 + 0x18) = 1;
}

// 0x8011D32C
extern "C" void LabBookSetB_Enable(u8* a3) {
    *(u8*)(a3 + 0x1C) = 1;
}

// 0x8012F62C
// Address of entry a4 of the table that the first word of a3 points at (four bytes per entry).
extern "C" u8* fn_8012F62C(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return table + ((u32)a4 << 2);
}

// 0x8012F63C
extern "C" u8* fn_8012F63C(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return table + ((u32)a4 << 2);
}

// 0x801330D4
// Stores a4 at +0x14 of entry a5 of the table at a3 (four bytes per entry); returns that entry.
extern "C" u32 fn_801330D4(s32 a3, s32 a4, s32 a5) {
    u8* entry = (u8*)(uintptr_t)(u32)a3 + ((u32)a5 << 2);
    *(s32*)(entry + 0x14) = a4;
    return (u32)entry;
}

// 0x8011C1F8
extern "C" u32 fn_8011C1F8(u8* a3, s32 a4) {
    return *(s32*)(a3 + 0x2DE4) == a4;
}

// 0x800B7400
// Adds f1 * f2 to the float at +0x2D8 and returns the product.
extern "C" f32 fn_800B7400(u8* a3, f32 f1, f32 f2) {
    f32 product = f1 * f2;
    *(f32*)(a3 + 0x2D8) = *(f32*)(a3 + 0x2D8) + product;
    return product;
}

// 0x800B7414
// Adds f1 * f2 to the float at +0x2D4 and returns the product.
extern "C" f32 fn_800B7414(u8* a3, f32 f1, f32 f2) {
    f32 product = f1 * f2;
    *(f32*)(a3 + 0x2D4) = *(f32*)(a3 + 0x2D4) + product;
    return product;
}

// 0x800E4260
extern "C" f32 fn_800E4260(u8* a3) {
    return *(f32*)(a3 + 0x5C);
}

// 0x800D8F90
extern "C" f32 fn_800D8F90(u8* a3) {
    f32 numerator = *(f32*)(a3 + 0x1C);
    f32 denominator = *(f32*)(a3 + 0x20);
    return numerator / denominator;
}

// 0x8008BEE8
// True when the state at +0x35C is 0x32.
extern "C" s32 fn_8008BEE8(u8* a3) {
    return *(s32*)(a3 + 0x35C) == 0x32;
}

// 0x8011CF64
// True when a4 plus the offset at +0x12EC lies in 0 .. the count at +0x1084 (exclusive).
extern "C" s32 fn_8011CF64(u8* a3, s32 a4) {
    s32 index = *(s32*)(a3 + 0x12EC) + a4;
    if (index < 0) {
        return 0;
    }
    if (index >= *(s32*)(a3 + 0x1084)) {
        return 0;
    }
    return 1;
}

// 0x8011C214
// The object at +0x25A8 of the entry the cursor at +0x259C selects; returns its word at +0x54.
extern "C" s32 fn_8011C214(u8* a3) {
    u32 index = *(u32*)(a3 + 0x259C);
    u8* entry = *(u8**)(a3 + (index << 2) + 0x25A8);
    return *(s32*)(entry + 0x54);
}

// 0x8011C108
// Entry at +0x2768 for the cursor at +0x259C when it is below the count at +0x2CA8; 0 otherwise.
extern "C" s32 fn_8011C108(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    s32 count = *(s32*)(a3 + 0x2CA8);
    if (index >= count) {
        return 0;
    }
    return *(s32*)(a3 + (index << 2) + 0x2768);
}

// 0x8003FF7C
// Copies two words of the object at the first word of the block at +0xD4 into its block, sets the flag
// at +0x88 and returns the word that was last copied.
extern "C" s32 DebugActionMenu_OnItemPicked(u8* a3) {
    u8* block = *(u8**)(a3 + 0xD4);
    u8* owner = *(u8**)(block + 0x0);
    *(s32*)(owner + 0x8C) = *(s32*)(block + 0x8);
    s32 last = *(s32*)(*(u8**)(block + 0x4) + 0x4);
    *(s32*)(owner + 0x94) = last;
    *(u8*)(owner + 0x88) = 1;
    return last;
}

// 0x8007D2C4
extern "C" s32 fn_8007D2C4(s32 a3, f32 f1) {
    (void)f1;
    return a3;
}

// 0x80106900
// True when the id a3 lies in 0x2B .. 0x5B.
extern "C" s32 fn_80106900(s32 a3) {
    u32 id = (u32)a3;
    if (id < 0x2B) {
        return 0;
    }
    if (id >= 0x5C) {
        return 0;
    }
    return 1;
}

// 0x8007C5E4
// Stores the two halfwords at +0x4 and +0x6 of the block at +0x24 of a3 into a4 and a5; returns that block.
extern "C" u8* fn_8007C5E4(u8* a3, u8* a4, u8* a5) {
    u8* block = *(u8**)(a3 + 0x24);
    *(u32*)(a4 + 0x0) = *(u16*)(block + 0x4);
    *(u32*)(a5 + 0x0) = *(u16*)(block + 0x6);
    return block;
}
