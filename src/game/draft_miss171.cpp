// Small render-queue, UI stick, action and list helpers (draft_miss171).
// Functional rewrites checked against the asm; not byte-matching.
#include "types.h"
#include "revolution.h"

extern "C" {

void UIElement_UpdateTransform(void* obj);                                       // 0x8019C348

}

extern "C" {

// 0x8018D534
// Callback: forwards its first argument to UIElement_UpdateTransform and returns 0.
s32 UIElement_UpdateTransformCallback(void* obj) {
    UIElement_UpdateTransform(obj);
    return 0;
}

}  // extern "C"
