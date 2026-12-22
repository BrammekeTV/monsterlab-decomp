// Small functions batch (draft_miss453): assorted 0x8002-0x800C routines.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void DistanceTrackRing_Init(u8* p, u8* owner);   // 0x800C5348 (C++ linkage in small_800C.cpp)

extern "C" {

void   AstralObstacleList_PlaceRandomFree(s32 a, s32 b, u8* obj);                 // 0x8009BBCC

}

extern "C" {

// 0x8009BEC0
// Looks up the entry of the list at +0x78 for index +0x6C (valid while within the window
// [+0x70, +0x70 + +0x74)), stores it at +0x7C, and passes its value to AstralObstacleList_PlaceRandomFree.
// arg1 is forwarded to DistanceTrackRing_Init (the call takes the caller's second argument as is).
void AstralTrack_Init(u8* arg0, u8* arg1) {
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

}  // extern "C"
