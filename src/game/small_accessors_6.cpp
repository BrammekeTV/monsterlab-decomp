// Small field accessors and setters (real bodies, not tail calls). Each one reads or writes
// the field at the offset in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x800B1F80
extern "C" void fn_800B1F80(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x264) = a4;
}
