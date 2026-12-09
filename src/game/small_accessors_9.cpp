// Small field accessors and setters (real bodies, not tail calls), fifth batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x8021D310
extern "C" u32 fn_8021D310(u8* a3) {
    return *(u8*)(a3 + 0x49);
}

// 0x8021D318
extern "C" u32 fn_8021D318(u8* a3) {
    return *(u8*)(a3 + 0x48);
}

// 0x8021EE94
extern "C" u32 fn_8021EE94(u8* a3) {
    return *(u8*)(a3 + 0x2C);
}
