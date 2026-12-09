// Small functions from the miss461 batch (checked against the asm).
#include "types.h"

extern "C" {

extern u8  lbl_805FBB34;            // 0x805FBB34 (flag byte)

// 0x802085C8
// Copies the record arg1 (0x95 bytes) into arg0 at +0xC, sets arg0+4 = 1, copies the word at
// arg1+0x98 and float at arg1+0x9C to +0xA4 / +0xA8, and sets lbl_805FBB34. Returns 1.
s32 fn_802085C8(u8* arg0, u8* arg1) {
    lbl_805FBB34 = 1;
    *(s32*)(arg0 + 0x4) = 1;
    for (s32 i = 0; i < 0x95; i++) {
        arg0[0xC + i] = arg1[i];
    }
    *(s32*)(arg0 + 0xA4) = *(s32*)(arg1 + 0x98);
    *(f32*)(arg0 + 0xA8) = *(f32*)(arg1 + 0x9C);
    return 1;
}

}  // extern "C"
