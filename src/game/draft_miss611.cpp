// Draft-fixed functions from build/drafts/draft_miss611.cpp (verified against asm).
#include "types.h"

extern "C" {

void  fn_80077210(u8* a3, u8* a4);                                  // 0x80077210 (matches leaf/auto_03_80076D38_text.cpp)
void  UIElement_SetVisibleFlag(void* el, u32 on);                   // conflicts with ai_states.cpp decl (u32 hash)

extern f32 lbl_805FD074;   // 0x805FD074 (float constant, 1.0f)
}

// Reads the first word of the object pointed to by the pointer at p+off (lwz, lwz).
static inline void* FirstWordOf(u8* p, s32 off) {
    return *(void**)(*(u8**)(p + off));
}

extern "C" {

// 0x8003CBB0
// Timed UI step: advances the timer at +4 by farg0 and, when it passes the phase limit,
// toggles the visible widget pair and advances the phase at +0x1C.
void TomatoSlapMob_Update(u8* arg0, f32 farg0) {
    *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) + farg0;
    s32 phase = *(s32*)(arg0 + 0x1C);
    f32 limit;
    if (phase & 3) {
        limit = *(f32*)(arg0 + 0x20);
    } else if (phase == 4) {
        limit = *(f32*)(arg0 + 0x24);
    } else {
        limit = *(f32*)(arg0 + 0x28);
    }
    if (*(u8*)(arg0 + 0x2C) != 0) {
        f32 t = *(f32*)(arg0 + 0x4);
        f32 end = *(f32*)(arg0 + 0x30);
        if (t >= end) {
            u8* obj = *(u8**)(arg0 + 0x8);
            u8* vt = *(u8**)(obj + 0x138);
            ((s32 (*)(void*, s32))(*(void**)(vt + 0x30)))(obj, 2);
            *(u8*)(arg0 + 0x2E) = 1;
            return;
        }
        f32 frac = t / end;
        u8* obj = *(u8**)(arg0 + 0x8);
        *(f32*)(obj + 0x8C) = lbl_805FD074 - frac;
        u8* vt = *(u8**)(obj + 0x138);
        ((s32 (*)(void*, s32, f32))(*(void**)(vt + 0x2C)))(obj, 0x20, frac);
        return;
    }
    if (*(f32*)(arg0 + 0x4) > limit) {
        *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) - limit;
        switch (*(s32*)(arg0 + 0x1C)) {
        case 1:
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x8), 0);
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0xC), 1);
            *(s32*)(arg0 + 0x1C) = 2;
            return;
        case 2:
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0xC), 0);
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x8), 1);
            *(s32*)(arg0 + 0x1C) = 1;
            return;
        case 4:
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x10), 0);
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x14), 1);
            *(s32*)(arg0 + 0x1C) = 8;
            *(u8*)(arg0 + 0x0) = 1;
            return;
        case 8:
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x14), 0);
            UIElement_SetVisibleFlag(FirstWordOf(arg0, 0x8), 1);
            *(s32*)(arg0 + 0x1C) = 1;
            return;
        default:
            return;
        }
    }
}

// 0x80076928
// Claims the next free entry of the 4-slot ring at +0 (slots are 8 bytes: busy byte at +0xC,
// value pointer at +0x10). Falls back to the pointer at +0x8 and returns 0 when none is free.
s32 SpiritDrums_ClaimStrikeSlot(u8* arg0, u8* arg1) {
    s32 var_r31 = 1;
    u8* r8 = NULL;
    u32 r6 = *(u32*)(arg0 + 0x2C);
    u32 r5 = *(u32*)(arg0 + 0x30);
    for (u32 k = 0; k < 4; k++) {
        u32 idx = (r6 + k) & 3;
        if (idx == r5) {
            break;
        }
        u8* slot = arg0 + idx * 8;
        if (*(u8*)(slot + 0xC) == 0) {
            *(u8*)(slot + 0xC) = 1;
            r8 = *(u8**)(slot + 0x10);
            break;
        }
    }
    if (r8 == NULL) {
        r8 = *(u8**)(arg0 + 0x8);
        var_r31 = 0;
    }
    fn_80077210(*(u8**)(arg1 + 0x6CC), r8);
    return var_r31;
}

}  // extern "C"
