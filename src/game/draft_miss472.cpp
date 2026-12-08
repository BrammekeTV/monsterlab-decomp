#include "types.h"

// Small functions batch (miss472): catch minigame, world/zone lookup, event sends,
// stick read, and object destructors. Written from the asm; not yet matched.

extern "C" {

extern u8 gWorldState[];                     // 0x803E6D00 (first word: world block pointer)

extern f32 lbl_805FD800;                     // 0x805FD800

}

extern "C" {

// 0x800822A8
// Resets arg0's timers (+0x274, +0x2B8), sets +0x270 from the world global, and copies
// the fifteen floats at +0x278..+0x2B0 from arg1.
void BrainChunk_CopyTossFrom(u8* arg0, u8* arg1) {
    s32 off;

    *(f32*)(arg0 + 0x274) = lbl_805FD800;
    *(f32*)(arg0 + 0x270) = *(f32*)(gWorldState + 0x8);
    *(s32*)(arg0 + 0x2B8) = 0;
    for (off = 0x278; off <= 0x2B0; off += 4) {
        *(f32*)(arg0 + off) = *(f32*)(arg1 + off);
    }
}

}  // extern "C"
