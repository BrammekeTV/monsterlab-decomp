// Small functions in 0x800C09D8 - 0x800C2028 (camera target pointer table, ray/sphere tests,
// frustum visibility flag, zone object list builders).
#include <math.h>
#include "types.h"

extern "C" {

void   operator_delete(void* p);                                      // 0x801D426C

}

extern "C" {

// 0x800C0BA4
// Deleting destructor: clears the 9 pairs of words, frees the block if del > 0.
u8* fn_800C0BA4(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(s32*)(arg0 + 0x0) = 0;
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0x10) = 0;
        *(s32*)(arg0 + 0x18) = 0;
        *(s32*)(arg0 + 0x20) = 0;
        *(s32*)(arg0 + 0x28) = 0;
        *(s32*)(arg0 + 0x30) = 0;
        *(s32*)(arg0 + 0x38) = 0;
        *(s32*)(arg0 + 0x40) = 0;
        *(s32*)(arg0 + 0x4) = 0;
        *(s32*)(arg0 + 0xC) = 0;
        *(s32*)(arg0 + 0x14) = 0;
        *(s32*)(arg0 + 0x1C) = 0;
        *(s32*)(arg0 + 0x24) = 0;
        *(s32*)(arg0 + 0x2C) = 0;
        *(s32*)(arg0 + 0x34) = 0;
        *(s32*)(arg0 + 0x3C) = 0;
        *(s32*)(arg0 + 0x44) = 0;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
