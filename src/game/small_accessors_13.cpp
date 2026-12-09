// Small field getters (real bodies, not tail calls), thirteenth batch. Each one reads the field at
// the offset in its comment of the object passed in as an address (the Win32 build's pointers are
// 32-bit). Flag tests return 1 or 0; masked flag reads return the masked word.
#include "types.h"

// 0x800651C8
extern "C" u32 fn_800651C8(u8* a3, s32 a4) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (*(u32*)(sub + 0x1C) & (u32)a4) != 0;
}

// 0x8006FA5C
extern "C" u32 fn_8006FA5C(u8* a3, s32 a4) {
    return (*(u32*)(a3 + 0x10) & (u32)a4) != 0;
}

// 0x80065FE4
extern "C" u32 fn_80065FE4(u8* a3) {
    return *(u32*)(a3 + 0x244) & 0x80u;
}

// 0x80066800
extern "C" u32 fn_80066800(u8* a3) {
    return *(u32*)(a3 + 0x244) & 0x04000000u;
}

// 0x800653E8
extern "C" u32 fn_800653E8(u8* a3) {
    return *(u8*)(a3 + 0x5) & 1u;
}
