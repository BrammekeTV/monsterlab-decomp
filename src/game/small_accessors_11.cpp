// Small field accessors and setters (real bodies, not tail calls), seventh batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x801EE38C
extern "C" s32 fn_801EE38C(u8* a3) {
    return *(s32*)(a3 + 0x8);
}

// 0x801EE4FC
extern "C" s32 fn_801EE4FC(u8* a3) {
    return *(s32*)(a3 + 0x4);
}

// 0x801EE504
extern "C" s32 fn_801EE504(u8* a3) {
    return *(s32*)(a3 + 0x8);
}

// 0x801FA0A0
extern "C" void fn_801FA0A0(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xF8) = f1;
}
