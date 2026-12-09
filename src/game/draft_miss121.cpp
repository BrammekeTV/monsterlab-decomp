// Small functions batch miss121 (verified against asm).
#include "types.h"

// Callees and globals (prototypes match the other files that declare them).
extern "C" {

}

extern "C" {

// 0x8000B98C
// Updates the status flags at +0x14C/+0x148 from the state word at +0x150.
void fn_8000B98C(u8* p) {
    if ((u32)*(s32*)(p + 0x150) - 0x20CE0000u == 0x505Du) {
        s32 flags = *(s32*)(p + 0x14C);
        if ((flags & 4) && (flags & 0x78)) {
            *(s32*)(p + 0x14C) = flags & ~4;
        }
    }
    *(s32*)(p + 0x148) = *(s32*)(p + 0x148) | *(s32*)(p + 0x14C);
}

}  // extern "C"
