// Small field accessors (real bodies, not tail calls). Each one reads a field of the object
// passed in, or returns the address of a sub-block inside it, at the offset named in its
// comment. The object is passed as an address (the Win32 build's pointers are 32-bit).
#include "types.h"

// 0x8000B888
extern "C" u32 fn_8000B888(u8* a3) {
    // Bit 0 of the flags word at +0x148.
    return *(u32*)(a3 + 0x148) & 1;
}

// 0x8000B894
extern "C" u32 fn_8000B894(u8* a3) {
    // Bit 1 of the flags word at +0x148.
    return (*(u32*)(a3 + 0x148) >> 1) & 1;
}

// 0x8000B8B8
extern "C" u32 fn_8000B8B8(u8* a3) {
    // True when bits 2..4 of the flags word at +0x148 are all clear.
    return (*(u32*)(a3 + 0x148) & 0x1C) == 0;
}

// 0x8000B8CC
extern "C" s32 fn_8000B8CC(u8* a3) {
    return *(s32*)(a3 + 0x150);
}

// 0x8000C30C
extern "C" s32 fn_8000C30C(u8* a3) {
    return *(s32*)(a3 + 0x15C);
}

// 0x8001B094
extern "C" s32 fn_8001B094(u8* a3) {
    return *(s32*)(a3 + 0x42C);
}

// 0x800217A8
extern "C" s32 fn_800217A8(u8* a3) {
    return *(s32*)(a3 + 0x7C);
}

// 0x8002C614
extern "C" u8* fn_8002C614(u8* a3) {
    return a3 + 0x1C;
}

// 0x8003CF14
extern "C" u8* fn_8003CF14(u8* a3) {
    // The block pointer at +8, moved to its +0x68 sub-block.
    return *(u8**)(a3 + 8) + 0x68;
}

// 0x8004B584
extern "C" u8* fn_8004B584(u8* a3) {
    return a3 + 0x6D8;
}

// 0x8004CB10
extern "C" s32 fn_8004CB10(u8* a3) {
    return *(s32*)(a3 + 0xC4C);
}

// 0x8004E8CC
extern "C" s32 fn_8004E8CC(u8* a3) {
    return *(s32*)(a3 + 0x268);
}

// 0x800505A8
extern "C" u8* fn_800505A8(u8* a3) {
    return a3 + 0x1C8;
}

// 0x800526DC
extern "C" u8* fn_800526DC(u8* a3) {
    return *(u8**)(a3 + 4);
}

// 0x80053410
extern "C" u8* fn_80053410(u8* a3) {
    return a3 + 0x8C;
}

// 0x800554D4
extern "C" u8* fn_800554D4(u8* a3) {
    return a3 + 0xC;
}

// 0x80054A88
extern "C" u8 fn_80054A88(u8* a3) {
    return *(u8*)(a3 + 0x430);
}

// 0x80058228
extern "C" s32 fn_80058228(u8* a3) {
    return *(s32*)(a3 + 0xC);
}

// 0x8005E120
extern "C" u8* fn_8005E120(u8* a3) {
    return a3 + 0x18;
}

// 0x80062C38
extern "C" s32 fn_80062C38(u8* a3) {
    return *(s32*)(a3 + 0xC3C);
}

// 0x800655D0
extern "C" u8* fn_800655D0(u8* a3) {
    return a3 + 0x9C;
}

// 0x80067844
extern "C" u8* fn_80067844(u8* a3) {
    return *(u8**)(a3 + 0x5C);
}

// 0x8006C664
extern "C" s32 fn_8006C664(u8* a3) {
    return *(s32*)(a3 + 0x224);
}

// 0x8006FBFC
extern "C" s32 fn_8006FBFC(u8* a3) {
    return *(s32*)(a3 + 0x68);
}

// 0x8007B318
extern "C" s32 fn_8007B318(u8* a3) {
    return *(s32*)(a3 + 0x290);
}

// 0x8007C11C
extern "C" s32 fn_8007C11C(u8* a3) {
    return *(s32*)(a3 + 0x29C);
}

// 0x8007C5D8
extern "C" s32 fn_8007C5D8(u8* a3) {
    // Two hops: the pointer at +4 names a block whose +4 word is the value.
    u8* block = *(u8**)(a3 + 4);
    return *(s32*)(block + 4);
}

// 0x8008294C
extern "C" s32 fn_8008294C(u8* a3) {
    return *(s32*)(a3 + 0x29C);
}

// 0x80082B88
extern "C" s32 fn_80082B88(u8* a3) {
    return *(s32*)(a3 + 0x2A0);
}

// 0x80082F3C
extern "C" u8* fn_80082F3C(u8* a3) {
    return a3 + 0x1BC;
}
