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

// 0x801DA7C0
// Returns the word at +0x4C.
extern "C" s32 fn_801DA7C0(u8* a3) {
    return *(s32*)(a3 + 0x4C);
}

// 0x801F0050
// Clears the word at +0x8.
extern "C" void fn_801F0050(u8* a3) {
    *(s32*)(a3 + 0x8) = 0;
}
