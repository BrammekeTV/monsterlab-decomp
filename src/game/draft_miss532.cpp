#include <stdint.h>
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern f32 lbl_805FFCB0;      // float constant (fn_801C37F4)
extern f32 lbl_805FFCB4;      // float constant (fn_801C37F4)

extern "C" {

}

extern "C" {

// 0x801EFFFC
// Copies the name in arg1 into a 0x40-byte stack buffer up to NUL or ']', then sets
// the flags word at +0x8 to 0x3FFFF.
void fn_801EFFFC(u8* arg0, u8* arg1) {
    u8 buf[0x40];
    u8* dst;
    u8* limit;
    u8* src;
    s8 c;

    src = arg1;
    dst = buf;
    limit = buf + 0x3F;
    for (;;) {
        c = (s8)*src;
        src += 1;
        if (c == 0 || c == 0x5D) {
            break;
        }
        *dst = (u8)c;
        dst += 1;
        if (dst >= limit) {
            break;
        }
    }
    *dst = 0;
    *(s32*)(arg0 + 0x8) = 0x3FFFF;
}

// 0x801C37F4
void fn_801C37F4(u8* arg0) {
    *(u8*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(u8*)(arg0 + 0x28) = 0;
    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0x0) = 1;
    *(u8*)(arg0 + 0x1) = 0;
    *(u8*)(arg0 + 0x2) = 0;
    *(u8*)(arg0 + 0x3) = 0;
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x5) = 0;
    *(u8*)(arg0 + 0x6) = 1;
    *(f32*)(arg0 + 0x8) = lbl_805FFCB0;
    *(f32*)(arg0 + 0xC) = lbl_805FFCB4;
}

}  // extern "C"
