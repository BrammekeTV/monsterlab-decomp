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

u8*    fn_8019BF64(u8* container, u32 hash);                              // 0x8019BF64

s32 fn_801AB748(u8* p, f32 v);                                       // 0x801AB748
s32    fn_801AB56C(void* h, f32 t);                                       // 0x801AB56C

f32    fn_801AB7F0(void* h);                                              // 0x801AB7F0
f32    fn_801AB818(void* h);                                              // 0x801AB818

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
