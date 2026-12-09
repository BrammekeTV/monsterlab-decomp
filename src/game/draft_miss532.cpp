#include <stdint.h>
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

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

}  // extern "C"
