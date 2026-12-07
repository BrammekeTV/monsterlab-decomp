// Small field accessors and setters (real bodies, not tail calls), sixth batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x801D007C
extern "C" u8* fn_801D007C(u8* a3) {
    return a3 + 0x2C;
}

// 0x801D010C
extern "C" u8* fn_801D010C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801D0224
extern "C" u8* fn_801D0224(u8* a3) {
    return a3 + 0x30;
}

// 0x801D0390
extern "C" s32 fn_801D0390(u8* a3) {
    return *(s32*)(a3 + 0x19C);
}

// 0x801D0504
extern "C" u8* fn_801D0504(u8* a3) {
    return a3 + 0x6C;
}

// 0x801D0954
extern "C" f32 fn_801D0954(u8* a3) {
    return *(f32*)(a3 + 0x180);
}

// 0x801D096C
extern "C" void fn_801D096C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x98) = a4;
}

// 0x801D09A0
extern "C" void fn_801D09A0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x90) = a4;
}

// 0x801D09A8
extern "C" s32 fn_801D09A8(u8* a3) {
    return *(s32*)(a3 + 0x1EC);
}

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
