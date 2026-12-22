// Small field stores, flag setters, table lookups and range tests, nineteenth batch. Each function reads
// or writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Float returns are the value the PowerPC code leaves in f1.
#include "types.h"

// 0x800DE4C8
extern "C" void GameCamera_RequestReset(u8* a3) {
    *(u8*)(a3 + 0x18) = 1;
}

// 0x800E4260
extern "C" f32 fn_800E4260(u8* a3) {
    return *(f32*)(a3 + 0x5C);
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
