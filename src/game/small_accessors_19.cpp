// Small field stores, flag setters, table lookups and range tests, nineteenth batch. Each function reads
// or writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Float returns are the value the PowerPC code leaves in f1.
#include "types.h"

// 0x800DE4C8
extern "C" void fn_800DE4C8(u8* a3) {
    *(u8*)(a3 + 0x18) = 1;
}

// 0x800E4260
extern "C" f32 fn_800E4260(u8* a3) {
    return *(f32*)(a3 + 0x5C);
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
