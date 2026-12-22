#include "types.h"

extern "C" {

extern "C++" void DistanceTrackRing_Clear(u8* p);          // 0x800C537C (small_800C.cpp defines it outside extern "C")

}

extern "C" {

// 0x8009BFB0
void AstralTrack_Clear(u8* arg0) {
    DistanceTrackRing_Clear(arg0);
    *(s32*)(arg0 + 0xE0) = 0;
}

}  // extern "C"
