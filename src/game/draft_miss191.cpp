#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*      RenderObjectWorld_FromLightList(u8* a);                                 // 0x801842C8
void     RenderObjectWorld_RemoveLight(u8* a, u8* b);                          // 0x80184590

extern u8   lbl_8047D348[];
extern void* gCurrentCamera;

extern u8   lbl_805FB810;

}

extern "C" {

// 0x801D6D78
// Fills lbl_8047D348 with the negated/copied floats of the matrix at gCurrentCamera and returns it.
u8* fn_801D6D78(void) {
    u8* src;
    u8* d;

    if (lbl_805FB810 == 0) {
        lbl_805FB810 = 1;
    }
    src = (u8*)gCurrentCamera;
    d = lbl_8047D348;
    *(f32*)(d + 0x0) = -*(f32*)(src + 0x0);
    *(f32*)(d + 0x4) = -*(f32*)(src + 0x4);
    *(f32*)(d + 0x8) = -*(f32*)(src + 0x8);
    *(f32*)(d + 0xC) = *(f32*)(src + 0xC);
    *(f32*)(d + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(d + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(d + 0x18) = -*(f32*)(src + 0x18);
    *(f32*)(d + 0x1C) = -*(f32*)(src + 0x1C);
    *(f32*)(d + 0x20) = -*(f32*)(src + 0x20);
    *(f32*)(d + 0x24) = *(f32*)(src + 0x24);
    *(f32*)(d + 0x28) = *(f32*)(src + 0x28);
    *(f32*)(d + 0x2C) = *(f32*)(src + 0x2C);
    return d;
}

// 0x801DAA74
// If the owner pointer at a+0x4C matches the owner of b's node (+0x48) and the node type at
// +0x10 is 1 or 2, calls RenderObjectWorld_RemoveLight on them.
void fn_801DAA74(u8* a, u8* b) {
    u8* owner;
    u8* node;
    s16 type;

    owner = *(u8**)(a + 0x4C);
    if (owner == NULL) {
        return;
    }
    node = *(u8**)(b + 0x48);
    if (node == NULL) {
        return;
    }
    if (RenderObjectWorld_FromLightList(*(u8**)(node + 0xC)) != owner) {
        return;
    }
    type = *(s16*)(node + 0x10);
    if (type == 1 || type == 2) {
        RenderObjectWorld_RemoveLight(owner, node);
    }
}

}  // extern "C"
