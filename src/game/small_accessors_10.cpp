// Small field accessors and setters (real bodies, not tail calls), sixth batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x801DA344
extern "C" void fn_801DA344(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x48) = a4;
}

// 0x801DA750
extern "C" void fn_801DA750(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x50) = a4;
}

// 0x801DA780
extern "C" s32 fn_801DA780(u8* a3) {
    return *(s32*)(a3 + 0x54);
}
