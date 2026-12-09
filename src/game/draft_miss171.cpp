// Small render-queue, UI stick, action and list helpers (draft_miss171).
// Functional rewrites checked against the asm; not byte-matching.
#include "types.h"
#include "revolution.h"

extern "C" {

void UIElement_UpdateTransform(void* obj);                                       // 0x8019C348

}

extern "C" {

// 0x8017387C
// Loads a 3-float vector from arg1's data block (offset at +8); if arg1 has a transform
// matrix (+0x1C), writes the transformed vector (3x3 rows plus translation) instead.
void fn_8017387C(f32* out, u8* arg1) {
    u8* src = *(u8**)(arg1 + 0x14);
    u8* xf = *(u8**)(arg1 + 0x1C);
    s32 off = *(s32*)(src + 0x8);
    f32 x = *(f32*)(src + off);
    f32 y = *(f32*)(src + off + 0x4);
    f32 z = *(f32*)(src + off + 0x8);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    if (xf != NULL) {
        f32 nx = *(f32*)(xf + 0x24) + ((*(f32*)(xf + 0x0) * x + *(f32*)(xf + 0xC) * y) + *(f32*)(xf + 0x18) * z);
        f32 ny = *(f32*)(xf + 0x28) + ((*(f32*)(xf + 0x4) * x + *(f32*)(xf + 0x10) * y) + *(f32*)(xf + 0x1C) * z);
        f32 nz = *(f32*)(xf + 0x2C) + ((*(f32*)(xf + 0x8) * x + *(f32*)(xf + 0x14) * y) + *(f32*)(xf + 0x20) * z);
        out[0] = nx;
        out[1] = ny;
        out[2] = nz;
    }
}

// 0x8018D534
// Callback: forwards its first argument to UIElement_UpdateTransform and returns 0.
s32 UIElement_UpdateTransformCallback(void* obj) {
    UIElement_UpdateTransform(obj);
    return 0;
}

}  // extern "C"
