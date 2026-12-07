#include "types.h"

// Small functions batch (miss472): catch minigame, world/zone lookup, event sends,
// stick read, and object destructors. Written from the asm; not yet matched.

extern "C" {

extern u8 gWorldState[];                     // 0x803E6D00 (first word: world block pointer)

extern f32 lbl_80384460[4];                  // 0x80384460 (vec4 constant)

extern f32 lbl_805FD800;                     // 0x805FD800

}

extern "C" {

// 0x801D957C
// Copies the vec4 constant at lbl_80384460 into +0x48, +0x58 (and the +0x48 slot again),
// clears the flag bits at +0x6C bit 0x80 and +0x74 bits 0xE0, and zeroes the int at +0x70.
void RenderObjectDebug_Init(u8* arg0) {
    f32 v[4];

    v[0] = lbl_80384460[0];
    v[1] = lbl_80384460[1];
    v[2] = lbl_80384460[2];
    v[3] = lbl_80384460[3];
    *(s32*)(arg0 + 0x70) = 0;
    *(u8*)(arg0 + 0x6C) = (u8)(*(u8*)(arg0 + 0x6C) & 0x7F);
    *(f32*)(arg0 + 0x58) = v[0];
    *(f32*)(arg0 + 0x5C) = v[1];
    *(f32*)(arg0 + 0x60) = v[2];
    *(f32*)(arg0 + 0x64) = v[3];
    if (!(*(u8*)(arg0 + 0x74) & 0x80)) {
        *(f32*)(arg0 + 0x48) = v[0];
        *(f32*)(arg0 + 0x4C) = v[1];
        *(f32*)(arg0 + 0x50) = v[2];
        *(f32*)(arg0 + 0x54) = v[3];
    }
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x58);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x5C);
    *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x60);
    *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x64);
    *(u8*)(arg0 + 0x74) = (u8)(*(u8*)(arg0 + 0x74) & 0x1F);
}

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
