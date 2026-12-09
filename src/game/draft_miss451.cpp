// Small functions from the 0x80007xxx-0x800BDxxx range: event sends, reaction playback on the
// fighter limbs, sound triggers and a few float helpers.
#include <math.h>

#include "types.h"

extern f32 lbl_805FE6FC;                // float constant (sign flip)
extern f32 lbl_805FE700;                // float constant (pi)
extern f32 lbl_805FE704;                // float constant (2 pi)

extern "C" {

f32   DistanceTrackRing_GetRemainingInPiece(u8* p);                                  // 0x800C54A0
u8*   TrackRing_GetCurrentPiece(u8* p);                                  // 0x800C2FF0

}

extern "C" {

// 0x800544D8
// Returns 1 if bit `bit` is set in the flags word at +0x1C of the sub-object at +0x4.
u32 fn_800544D8(u8* arg0, s32 arg1) {
    u8* sub = *(u8**)(arg0 + 0x4);
    return (*(s32*)(sub + 0x1C) & (1 << arg1)) != 0;
}

// 0x800DB844
// Signed shortest angle from farg0 to farg1 (wrapped to -pi..pi).
f32 AngleShortestDelta(f32 farg0, f32 farg1) {
    f32 d = farg1 - farg0;
    if ((f32)fabs(d) >= lbl_805FE700) {
        d = lbl_805FE704 - (f32)fabs(d);
        if (farg1 > farg0) {
            d *= lbl_805FE6FC;
        }
    }
    return d;
}

// 0x80054B38
// Clears the bits in arg1 from the word at arg0.
void fn_80054B38(u8* arg0, s32 arg1) {
    *(s32*)arg0 &= ~arg1;
}

// 0x8009C1E8
// Calls virtual slot +0xD8 of the object found from arg1, passing arg0, that object and the
// float returned by DistanceTrackRing_GetRemainingInPiece(arg1).
void fn_8009C1E8(u8* arg0, u8* arg1) {
    f32 v = DistanceTrackRing_GetRemainingInPiece(arg1);
    u8* obj = TrackRing_GetCurrentPiece(arg1);
    void (*slot)(u8*, u8*, f32) = (void (*)(u8*, u8*, f32)) * (void**)(*(u8**)obj + 0xD8);
    slot(arg0, obj, v);
}

}  // extern "C"
