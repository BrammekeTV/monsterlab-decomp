#include "types.h"

extern "C" {

extern "C++" void DistanceTrackRing_Clear(u8* p);          // 0x800C537C (small_800C.cpp defines it outside extern "C")
void ExWorldTrackItem_Init(u8* p);                       // 0x800C5F44

extern f32 lbl_805FDDD0;                       // 0x805FDDD0
}

extern "C" {

// 0x8009BFB0
void fn_8009BFB0(u8* arg0) {
    DistanceTrackRing_Clear(arg0);
    *(s32*)(arg0 + 0xE0) = 0;
}

// 0x8009E22C
void AstralPickUp_Init(u8* arg0) {
    ExWorldTrackItem_Init(arg0);
    *(f32*)(arg0 + 0x298) = lbl_805FDDD0;
}

// 0x801ACF90
// Component-wise scale of the three floats at +0x0, +0x10, +0x20 by arg1[0], arg1[1], arg1[2].
void fn_801ACF90(u8* arg0, u8* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) * *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) * *(f32*)(arg1 + 0x8);
}

// 0x80090648
// Returns the signed word at +0x7F4 converted to float.
f32 RobotEvolution_GetScore(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0x7F4);
}

}  // extern "C"
