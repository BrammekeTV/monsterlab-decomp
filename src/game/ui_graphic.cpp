#include <string.h>
#include "types.h"
#include <stdint.h>
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void        UIDebugLog(const char* fmt, ...);                                  // 0x8018D370

u8*         UIImage_Create(s32 a, s32 b, s32 c);                                   // 0x8019FA78

u8*         UISlideshow_Create(void);                                                  // 0x801A1B64

u8*         UIModel_Create(void);                                                  // 0x801A2588

u8*         UIEntity_Create(void);                                                  // 0x801A2DDC

u8*         UIParticleEffect_Create(void);                                                  // 0x801A84F8

s32   UIElement_Update(u8* p, f32 dt);

void  UIWidgetWalkTree(void* obj, void* cb, void* arg);

s32 fn_8019CE58(u8* p, void* arg);                          // 0x8019CE58 (alarm/callback target)

void operator_delete(void* p);

void UIFree(void* p);                                  // 0x8018D4CC (free)
}

extern "C" {
// 0x8019CD68
// Frees p via UIFree and returns 0.
s32 UIElementGroup_Destroy(u8* p) {
    UIFree(p);
    return 0;
}

// 0x8019CD8C
// Base UI update, then sends the flagged events (bits 0x10 / 0x20 of +0x64) through the
// object's virtual handler at +0x138 and, if any were set, queues them with UIWidgetWalkTree.
s32 UIElementGroup_Update(u8* arg0, f32 farg0) {
    s32 flags = 0;
    s32 ret = UIElement_Update(arg0, farg0);
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        flags |= 0x10;
        ((void (*)(u8*, s32))(*(void**)(*(u8**)(arg0 + 0x138) + 0x30)))(arg0, 0x10);
    }
    if (*(s32*)(arg0 + 0x64) & 0x20) {
        flags |= 0x20;
        ((void (*)(u8*, s32))(*(void**)(*(u8**)(arg0 + 0x138) + 0x30)))(arg0, 0x20);
    }
    if (flags != 0) {
        UIWidgetWalkTree(arg0, (void*)fn_8019CE58, &flags);
    }
    return ret;
}

// 0x8019CE9C
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* UIElementGroup_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x8019F9B8
// UIGraphic factory: builds the graphic of the given type (0..4) and stores the type at +0x13C.
u8* UIGraphic_Create(s32 type) {
    u8* g = NULL;
    switch (type) {
    case 0:
        g = UIImage_Create(0x20, 0x20, -0xf01);
        break;
    case 1:
        g = UIEntity_Create();
        break;
    case 2:
        g = UIModel_Create();
        break;
    case 3:
        g = UIParticleEffect_Create();
        break;
    case 4:
        g = UISlideshow_Create();
        break;
    default:
        UIDebugLog("UIGraphic : invalid type %d ...\n");
        break;
    }
    *(s32*)(g + 0x13c) = type;
    return g;
}
}

extern "C" {
// 0x8019CE58
// Calls the function pointer at +0x2C of the object stored at p+0x138 with the value *arg.
// Returns -2 when p is null, otherwise 0.
s32 fn_8019CE58(u8* p, void* arg) {
    if (p == NULL) {
        return -2;
    }
    void* fn = *(void**)(*(u8**)(p + 0x138) + 0x2C);
    ((void (*)(u8*, s32))fn)(p, *(s32*)arg);
    return 0;
}
}
