// Misc engine/UI functions (batch pz1d): video projection setup, UI string tidy, anim callbacks,
// pool free-list builder, event ring copy.
#include <string.h>

#include "types.h"
#include "engine/rend.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern "C" {
void* MemAllocDefault(u32 size);                              // 0x801D4650
void* ObjAlloc(u32 size);                                     // 0x801D4414
u32   StringHash(const char* s);                              // 0x801EB704

s32 FadeToOverlayAlphaTask_Callback(u8* arg0, u8* arg1, f32 farg0);                 // 0x801B7E7C (anim callback)

extern ScriptFunc gScriptFuncs[];       // 0x80484230

extern const char gStrFadeToOverlayAlphaTask[];       // 0x80383E58 ("FadeToOverlayAlphaTask")

extern s8    lbl_805FB6C1;              // 0x805FB6C1 (hash cached flag)
extern u32   gHashFadeToOverlayAlphaTask;              // 0x80601104 (cached "FadeToOverlayAlphaTask" hash)
}

typedef void (*ScriptCbC)(u8*, u8*, u8*);

extern "C" {

// 0x801B7D5C
// Initialises a fade-to-overlay-alpha task record (0x64 bytes zeroed, flags/ids at +0x64..+0x7F),
// with start value a1, duration a2 and its reciprocal at +8 (0 if a2 <= 0); the mode at +0x10 is
// 1 if a3 != 0 else 2. Type hash "FadeToOverlayAlphaTask" is cached on first use. Returns the record.
u8* FadeToOverlayAlphaTask_InitRecord(u8* arg0, u32 a3, f32 a1, f32 a2) {
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    memset(arg0, 0, 0x64);
    f32 inv = 0.0f;
    *(u32*)(arg0 + 0x64) = 0;
    *(u32*)(arg0 + 0x68) = 0;
    *(f32*)(arg0 + 0x70) = 0.0f;
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    *(u32*)(arg0 + 0x74) = 0;
    *(u8*)(arg0 + 0x7E) = 0;
    *(u8*)(arg0 + 0x7F) = 0;
    *(void**)(arg0 + 0x6C) = (void*)FadeToOverlayAlphaTask_Callback;   // lint:ok callback slot
    *(f32*)(arg0 + 0x0) = a1;
    *(f32*)(arg0 + 0x4) = a2;
    if (a2 > 0.0f) inv = 1.0f / a2;
    *(f32*)(arg0 + 0x8) = inv;
    *(s32*)(arg0 + 0x10) = (a3 != 0) ? 1 : 2;
    if (lbl_805FB6C1 == 0) {
        gHashFadeToOverlayAlphaTask = StringHash(gStrFadeToOverlayAlphaTask);
        lbl_805FB6C1 = 1;
    }
    *(u32*)(arg0 + 0x64) = gHashFadeToOverlayAlphaTask;
    return arg0;
}

// 0x801EBAB8
// Builds the free list of a fixed-size object pool. If +0x18 is set the pool is in error state
// (+0x10 = 0x69696969). Otherwise allocates a block (ObjAlloc if +0x28 == -2, else MemAllocDefault,
// unless +0x24 already holds one), chains it at +0x1C, aligns the first slot to the element
// alignment (+8), and links `count` (+0) slots of size +4 (+8 header) into a doubly linked list.
void NodePool_Grow(u8* arg0) {
    if (*(s32*)(arg0 + 0x18) != 0) {
        *(u32*)(arg0 + 0x10) = 0x69696969;
        return;
    }
    u8* block = *(u8**)(arg0 + 0x24);
    if (block == NULL) {
        s32 cnt = *(s32*)(arg0 + 0x0);
        u32 size = cnt * 8 + *(s32*)(arg0 + 0x8) + *(s32*)(arg0 + 0x4) * cnt + 4;
        if (*(s32*)(arg0 + 0x28) == -2) {
            block = (u8*)ObjAlloc(size);
        } else {
            block = (u8*)MemAllocDefault(size);
        }
    }
    *(u8**)block = *(u8**)(arg0 + 0x1C);
    *(u8**)(arg0 + 0x1C) = block;
    s32 align = *(s32*)(arg0 + 0x8);
    u8* first = (u8*)((((uintptr_t)block + 4 + align + 7) & ~(uintptr_t)(align - 1)) - 8);
    *(u8**)(arg0 + 0x10) = first;
    *(u8**)first = NULL;
    u8* cur = *(u8**)(arg0 + 0x10);
    for (s32 i = 0; i < *(s32*)arg0 - 1; i++) {
        u8* next = cur + *(s32*)(arg0 + 0x4) + 8;
        *(u8**)(cur + 4) = next;
        *(u8**)next = cur;
        cur = *(u8**)(cur + 4);
    }
    *(u8**)(cur + 4) = NULL;
}

// 0x801EB5B0
// Anim/task callback by event type at +0x7F. Type 16: copies the vec3 at +0 and calls script
// function [+0x20] with (&vec, arg1, self); then, if the index at +0x24 is not -1, copies the
// vec4 at +0xC and calls that function with (&vec4, arg1, self); returns 1. Type 32: returns 3 if
// +0x1C > 0 and +0x70 > +0x1C, else 1. Other types return 1.
s32 fn_801EB5B0(u8* arg0, u8* arg1) {
    switch (*(u8*)(arg0 + 0x7F)) {
    case 16: {
        f32 v3[3];
        v3[0] = *(f32*)(arg0 + 0x0);
        v3[1] = *(f32*)(arg0 + 0x4);
        v3[2] = *(f32*)(arg0 + 0x8);
        ((ScriptCbC)gScriptFuncs[*(s32*)(arg0 + 0x20)].fn)((u8*)v3, arg1, arg0);
        s32 idx = *(s32*)(arg0 + 0x24);
        if (idx != -1) {
            f32 v4[4];
            v4[0] = *(f32*)(arg0 + 0xC);
            v4[1] = *(f32*)(arg0 + 0x10);
            v4[2] = *(f32*)(arg0 + 0x14);
            v4[3] = *(f32*)(arg0 + 0x18);
            ((ScriptCbC)gScriptFuncs[idx].fn)((u8*)v4, arg1, arg0);
        }
        return 1;
    }
    case 32: {
        f32 a = *(f32*)(arg0 + 0x1C);
        if (a > 0.0f && *(f32*)(arg0 + 0x70) > a) return 3;
        return 1;
    }
    default:
        return 1;
    }
}

}  // extern "C"
