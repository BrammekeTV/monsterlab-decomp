// Small functions batch (draft_miss453): assorted 0x8002-0x800C routines.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void DistanceTrackRing_Init(u8* p, u8* owner);   // 0x800C5348 (C++ linkage in small_800C.cpp)

extern "C" {

extern f32 lbl_805FDEA8;           // float constant

extern f32 lbl_805FE230;           // float constant (0.0f)
extern f32 lbl_805FE238;           // float constant (1.0f)

void*  UIWidgetFindChild(void* widget, u32 hash);
void*  ExperimentHud_FindWidget(void);                                  // 0x80070F4C
void   ExperimentHudSetTwoDigitCounter(u8* p, s32 a);                          // 0x800715B8
void   MysticBrew_ShowModeWidget(u8* p, u32 a);                          // 0x800716D0

void   AstralObstacleList_PlaceRandomFree(s32 a, s32 b, u8* obj);                 // 0x8009BBCC

}

extern "C" {

// 0x8009BEC0
// Looks up the entry of the list at +0x78 for index +0x6C (valid while within the window
// [+0x70, +0x70 + +0x74)), stores it at +0x7C, and passes its value to AstralObstacleList_PlaceRandomFree.
// arg1 is forwarded to DistanceTrackRing_Init (the call takes the caller's second argument as is).
void fn_8009BEC0(u8* arg0, u8* arg1) {
    s32 r4v = 0;
    DistanceTrackRing_Init(arg0, arg1);
    s32 a = *(s32*)(arg0 + 0x6C);
    *(s32*)(arg0 + 0xE0) = 0;
    s32 var_r3 = 1;
    if (a >= 0 && *(s32*)(arg0 + 0x70) >= 0) var_r3 = 0;
    if (var_r3 == 0) {
        s32 idx = a;
        s32 var_r0 = 0;
        if (a >= 0) {
            s32 n = *(s32*)(arg0 + 0x74);
            if (a < n) {
                s32 hi = *(s32*)(arg0 + 0x70);
                if (hi < a) {
                    if (a <= hi) idx = a + n;
                    hi += n;
                }
                var_r0 = (a <= idx && idx <= hi) ? 1 : 0;
            }
        }
        s32* slot = NULL;
        if (var_r0 != 0) slot = (s32*)(*(u8**)(arg0 + 0x78)) + a;
        *(void**)(arg0 + 0x7C) = slot;
        if (slot != NULL) r4v = *slot;
    }
    AstralObstacleList_PlaceRandomFree(*(s32*)(arg0 + 0x60), r4v, arg0);
}

// 0x800A6210
// Object setup: flags the two children (+0x4 and the first virtual child), sets the prop state to 0,
// resets the scale words at +0x8..+0x10 to the default constant and sets the draw flag bits.
void BuzzsawGate_Activate(u8* arg0) {
    *(u8*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x265) = 1;
    if ((*(s32 (**)(u8*))(*(u8**)arg0 + 0xC))(arg0) != 0) {
        u8* t = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(t + 0x8) |= 2;
    }
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 2;
    *(s32*)(arg0 + 0x15C) |= 0x600000;
    SetPropState(arg0, 0u, 0);
    *(f32*)(arg0 + 0x8) = lbl_805FDEA8;
    *(f32*)(arg0 + 0xC) = lbl_805FDEA8;
    *(f32*)(arg0 + 0x10) = lbl_805FDEA8;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
}

// 0x800BA988
// Per-frame widget update: looks up the child widget at +0x478 once, updates the enable flag
// from +0x488, and writes the flag (1.0 or 0.0) into the widget's +0x8C slot, then calls its slot-0x2C update.
void MysticBrew_OnGameplayEnter(u8* arg0) {
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    void* root = ExperimentHud_FindWidget();
    if (root != NULL) {
        *(void**)(arg0 + 0x478) = UIWidgetFindChild(root, 0x13902A64u);
    }
    ExperimentHudSetTwoDigitCounter(arg0, *(s32*)(arg0 + 0x488));
    MysticBrew_ShowModeWidget(arg0, *(s32*)(arg0 + 0x488) > 0);
    u8* w = *(u8**)(arg0 + 0x478);
    if (w != NULL) {
        sp8 = *(f32*)(w + 0x80);
        spC = *(f32*)(w + 0x84);
        sp10 = *(f32*)(w + 0x88);
        sp14 = (*(s32*)(arg0 + 0x488) > 0) ? lbl_805FE238 : lbl_805FE230;
        *(f32*)(w + 0x80) = sp8;
        *(f32*)(w + 0x84) = spC;
        *(f32*)(w + 0x88) = sp10;
        *(f32*)(w + 0x8C) = sp14;
        u8* o = *(u8**)(arg0 + 0x478);
        (*(void (**)(u8*, s32, f32, f32, f32))(*(u8**)(o + 0x138) + 0x2C))(o, 0x38, sp10, spC, sp8);
    }
}

// 0x800CAAE0
// Ring buffer push: when the ring is not full (head != (tail + 1) % cap), moves the head back one
// slot, stores arg1 in that slot and returns 1; returns 0 when full or arg1 is 0.
s32 Stitching_PathRing_PushFront(u8* arg0, s32 arg1) {
    if (arg1 == 0) return 0;
    s32 cap = *(s32*)(arg0 + 0x10);
    s32 head = *(s32*)(arg0 + 0x8);
    s32* slot;
    if (head == (*(s32*)(arg0 + 0xC) + 1) % cap) {
        slot = NULL;
    } else {
        s32 nh = head - 1;
        if (nh < 0) nh = cap - 1;
        *(s32*)(arg0 + 0x8) = nh;
        if (*(s32*)(arg0 + 0xC) < 0) {
            *(s32*)(arg0 + 0xC) = nh;
            *(s32*)(arg0 + 0x0) = 0;
        }
        s32 r7 = *(s32*)(arg0 + 0x8);
        s32 r5 = r7;
        s32 ok = 0;
        if (r7 >= 0 && r7 < *(s32*)(arg0 + 0x10)) {
            s32 c = *(s32*)(arg0 + 0xC);
            if (c < r7) {
                if (r7 <= c) r5 = r7 + cap;
                c += cap;
            }
            ok = (r7 <= r5 && r5 <= c) ? 1 : 0;
        }
        slot = ok ? (s32*)(*(u8**)(arg0 + 0x14)) + r7 : NULL;
    }
    *(void**)(arg0 + 0x18) = slot;
    if (slot != NULL) {
        *slot = arg1;
        return 1;
    }
    return 0;
}

}  // extern "C"
