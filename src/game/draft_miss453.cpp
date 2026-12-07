// Small functions batch (draft_miss453): assorted 0x8002-0x800C routines.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void DistanceTrackRing_Init(u8* p, u8* owner);   // 0x800C5348 (C++ linkage in small_800C.cpp)

extern "C" {

extern f32 lbl_805FDEA8;           // float constant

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

}  // extern "C"
