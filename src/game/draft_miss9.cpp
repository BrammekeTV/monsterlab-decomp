// Miscellaneous functions from the ninth "missing" draft batch: UI element animation player
// attach/reset/update, UI state-machine stepper (HudUpdateScreens), render display-list flush,
// prop animation start, input-button masks, small light/anim helpers and the UI debug log/alloc.
#include <stdarg.h>
#include <stdio.h>

#include "types.h"
#include "engine/rend.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*UIVisFn)(void*);                             // UI element (+0x138) vtable +0x10
typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30
typedef void (*UIColorFn)(void*, s32, f32, f32, f32, f32);  // UI element (+0x138) vtable +0x2C with colour

extern "C" {

void   fn_80142ED0(u8* base, s32 size);                                   // 0x80142ED0 (DCFlushRange)

void   AnimTrack_ResolveKeyPointers(u8* p);                                                // 0x8016A3F8
void   AnimTrack_SeekKeys(u8* p);                                                // 0x8016A43C
void   AnimTrack_Sample(u8* p);                                                // 0x8016A788
u8*    fn_801842C8(u8* a);                                                // 0x801842C8
void   fn_80184590(u8* a, u8* b);                                         // 0x80184590

u8*    fn_8019BF64(u8* container, u32 hash);                              // 0x8019BF64

s32 fn_801AB748(u8* p, f32 v);                                       // 0x801AB748
s32    fn_801AB56C(void* h, f32 t);                                       // 0x801AB56C

f32    fn_801AB7F0(void* h);                                              // 0x801AB7F0
f32    fn_801AB818(void* h);                                              // 0x801AB818

extern u8*  gSgMem;            // 0x805FB608 (global object pointer)
extern "C" u8   sRendDLs[];              // 0x80401108 (display-list records, 0x94 bytes each)
extern u8   sRendDLRecords[];        // 0x80401ADC (submit records, 0x14 bytes each)
extern s32  gViewportIndex;          // 0x805FB4BC (display list being recorded)
extern s32  gViewportCount;          // 0x805FB4C0 (1 while recording)
extern s32  sRendDLCapacity;            // 0x805FB4C4 (display-list capacity)
extern s32  gFrameBudget;            // 0x805FB4C8 (bytes still needing a cache flush start here)
extern s32  sRendDLBytesLeft;            // 0x805FB4CC
extern u8*  sRendDLCursor;            // 0x805FB4D0 (display-list write cursor)
extern s32  sRendDeferSubmit;            // 0x805FB4D4 (defer-submit flag)
extern s32  sRendDeferHead;            // 0x805FB4D8 (defer queue head)
extern s32  sRendDeferCount;            // 0x805FB4DC (defer queue count)
extern s32  sRendKeepDLs;            // 0x805FB4E0 (keep-display-lists flag)
extern s32  sRendKeptDLCount;            // 0x805FB4E8 (kept display-list count)
extern s32  sRendDLBalance;            // 0x805FB4EC (display-list balance)

extern f32  lbl_80376BD8[];          // 0x80376BD8 (vec3)
}

extern "C" {

// 0x8019BC80
// Resets the animation player of a UI element: with flag set it rewinds the player (to its end
// time when the current time is >= 0, otherwise to 0) and re-evaluates it; always runs the
// element's vtable +0x10 afterwards. Returns 0.
s32 fn_8019BC80(u8* arg0, u32 arg1) {
    u8* player = *(u8**)(arg0 + 0x10);
    if (player != NULL) {
        if (arg1 != 0) {
            if (fn_801AB818(player) >= 0.0f) {
                f32 end = fn_801AB7F0(*(u8**)(arg0 + 0x10));
                fn_801AB748(*(u8**)(arg0 + 0x10), end);
            } else {
                fn_801AB748(*(u8**)(arg0 + 0x10), 0.0f);
            }
            fn_801AB56C(*(u8**)(arg0 + 0x10), 0.0f);
        }
        (*(UIVisFn*)(*(u8**)(arg0 + 0x138) + 0x10))(arg0);
    }
    return 0;
}

// 0x80122E88
// Maps a button id (0..16) to its input bit mask; other ids give 0.
u32 fn_80122E88(u32 button) {
    u32 mask = 0;
    switch (button) {
    case 1:  mask |= 0x40; break;
    case 2:  mask |= 0x80; break;
    case 3:  mask |= 0x100; break;
    case 4:  mask |= 0x200; break;
    case 5:  mask |= 0x1; break;
    case 6:  mask |= 0x2; break;
    case 7:  mask |= 0x4; break;
    case 8:  mask |= 0x8; break;
    case 9:  mask |= 0x20; break;
    case 10: mask |= 0x10; break;
    case 11: mask |= 0x800; break;
    case 12: mask |= 0x400; break;
    case 13: mask |= 0x3C0; break;
    case 14: mask |= 0xF; break;
    case 15: mask |= 0x30; break;
    case 16: mask |= 0xFFF; break;
    default: break;
    }
    return mask;
}

// 0x8014DE68
// Ends the display list being recorded (flushes its unflushed tail, submits or queues it), advances
// to the next of the 17 display lists (draining the deferred queue when no list is free) and
// begins recording into it. Does nothing when no list is being recorded.
// (The original passes the render-thread object &gRendThreadState as a hidden first argument to the
// Rend* thread calls; the repo's prototypes drop it.)
void Rend_NextDisplayList(void) {
    if (gViewportCount == 0) {
        return;
    }
    RendDLEnd((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    s32 unflushed = 0x24000 - gFrameBudget;
    if (unflushed != 0) {
        fn_80142ED0(RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94)) + gFrameBudget, unflushed);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount += 1;
    } else {
        RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14), sRendKeepDLs == 0);
    }
    gViewportCount = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    gFrameBudget = 0;
    sRendDLBytesLeft = 0;
    if (sRendKeepDLs != 0) {
        sRendKeptDLCount += 1;
    }
    gViewportIndex = gViewportIndex + 1;
    if (gViewportIndex >= 0x11) {
        gViewportIndex = 0;
    }
    if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
        RendThreadSync();
        while (sRendDeferCount > 0) {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendDeferHead * 0x14), sRendKeepDLs == 0);
            sRendDeferHead = sRendDeferHead + 1;
            if (sRendDeferHead >= 0x11) {
                sRendDeferHead = 0;
            }
            sRendDeferCount = sRendDeferCount - 1;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
    RendWaitFreeDL();
    RendDLBegin((RendDL*)(sRendDLs + gViewportIndex * 0x94), (RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14));
    gViewportCount = 1;
    sRendDLCapacity = 0x24000;
    gFrameBudget = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    sRendDLBalance -= 1;
}

// 0x80172E84
// Light/plane helper: dot = n . (obj +0x44 vec3) with n = lbl_80376BD8. When |dot| <= 0.0001 the
// vec3 at +0x2C is zeroed, otherwise it is set to (obj +0x54 vec3) / dot.
void fn_80172E84(u8* arg0) {
    f32 x = *(f32*)(arg0 + 0x44);
    f32 y = *(f32*)(arg0 + 0x48);
    f32 z = *(f32*)(arg0 + 0x4C);
    f32 px = x * lbl_80376BD8[0];
    f32 py = y * lbl_80376BD8[1];
    f32 pz = z * lbl_80376BD8[2];
    f32 dot = pz + (px + py);
    if (dot <= 0.0001f && dot >= -0.0001f) {
        *(f32*)(arg0 + 0x2C) = 0.0f;
        *(f32*)(arg0 + 0x30) = 0.0f;
        *(f32*)(arg0 + 0x34) = 0.0f;
        return;
    }
    f32 inv = 1.0f / dot;
    f32 a = *(f32*)(arg0 + 0x54) * inv;
    f32 b = *(f32*)(arg0 + 0x58) * inv;
    f32 c = *(f32*)(arg0 + 0x5C) * inv;
    *(f32*)(arg0 + 0x2C) = a;
    *(f32*)(arg0 + 0x30) = b;
    *(f32*)(arg0 + 0x34) = c;
}

// 0x80173164
// Releases an object: runs fn_80184590 on the owner found by fn_801842C8(+0xC) (if any), clears
// the first word and calls the callback at +4 of the global object gSgMem with (p, global).
void fn_80173164(void* p) {
    u8* arg0 = (u8*)p;
    u8* owner = fn_801842C8(*(u8**)(arg0 + 0xC));
    if (owner != NULL) {
        fn_80184590(owner, arg0);
    }
    *(s32*)arg0 = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
}

// 0x8018C3D0
// Restarts the animation referenced by *(p) +0x14: sets its time to 0 (wrapped into the clip
// length at clip +0x20), clears +0x1C and runs the three follow-up updates (the first one only
// when the new time went backwards).
void AnimPlayerRestart(void* p) {
    u8* anim = *(u8**)(*(u8**)p + 0x14);
    if (anim != NULL) {
        f32 t = 0.0f;
        f32 oldT = *(f32*)(anim + 0x24);
        // The original first wraps up with `while (t < t)` (never runs), then down into the clip length.
        u8* clip = *(u8**)(anim + 0x14);
        while (t > *(f32*)(clip + 0x20)) {
            t -= *(f32*)(clip + 0x20);
        }
        *(f32*)(anim + 0x24) = t;
        *(s32*)(anim + 0x1C) = 0;
        if ((f32)t < oldT) {
            AnimTrack_ResolveKeyPointers(anim);
        }
        AnimTrack_SeekKeys(anim);
        AnimTrack_Sample(anim);
    }
}

// 0x8018DEF4
// Clears the tint of two child widgets (0x0517EA02, 0x9C1EBBB8) of the screen set at +0x7C to
// (0,0,0,0) and hides a third (0x382C6918).
void fn_8018DEF4(u8* arg0) {
    u8* set = *(u8**)(arg0 + 0x7C);
    if (set != NULL) {
        u8* w = fn_8019BF64(set, 0x0517EA02u);
        if (w != NULL) {
            fn_8019BC80(w, 0);
            *(f32*)(w + 0x80) = 0.0f;
            *(f32*)(w + 0x84) = 0.0f;
            *(f32*)(w + 0x88) = 0.0f;
            *(f32*)(w + 0x8C) = 0.0f;
            (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
        }
        w = fn_8019BF64(*(u8**)(arg0 + 0x7C), 0x9C1EBBB8u);
        if (w != NULL) {
            fn_8019BC80(w, 0);
            *(f32*)(w + 0x80) = 0.0f;
            *(f32*)(w + 0x84) = 0.0f;
            *(f32*)(w + 0x88) = 0.0f;
            *(f32*)(w + 0x8C) = 0.0f;
            (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
        }
        w = fn_8019BF64(*(u8**)(arg0 + 0x7C), 0x382C6918u);
        if (w != NULL) {
            (*(UIFlagFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
        }
    }
}

// 0x801B94F8
// Input-bit mask for button id (0..22): ids 1..16 give the same mask as fn_80122E88; ids 17..22
// pick a record index (0, 8, 4, 0xC, 0x14, 0x10 for ids 17..22; word at obj + idx * 12 + 0x1C) whose
// value is OR-ed in. Other ids give 0.
u32 InputButtonMask(void* obj, u32 flags) {
    u32 mask = 0;
    s32 rec = 0x41;
    switch (flags) {
    case 1:  mask |= 0x40; break;
    case 2:  mask |= 0x80; break;
    case 3:  mask |= 0x100; break;
    case 4:  mask |= 0x200; break;
    case 5:  mask |= 0x1; break;
    case 6:  mask |= 0x2; break;
    case 7:  mask |= 0x4; break;
    case 8:  mask |= 0x8; break;
    case 9:  mask |= 0x20; break;
    case 10: mask |= 0x10; break;
    case 11: mask |= 0x800; break;
    case 12: mask |= 0x400; break;
    case 13: mask |= 0x3C0; break;
    case 14: mask |= 0xF; break;
    case 15: mask |= 0x30; break;
    case 16: mask |= 0xFFF; break;
    case 17: rec = 0; break;
    case 18: rec = 8; break;
    case 19: rec = 4; break;
    case 20: rec = 0xC; break;
    case 21: rec = 0x14; break;
    case 22: rec = 0x10; break;
    default: break;
    }
    if (rec != 0x41) {
        mask |= *(u32*)((u8*)obj + rec * 12 + 0x1C);
    }
    return mask;
}

}  // extern "C"
