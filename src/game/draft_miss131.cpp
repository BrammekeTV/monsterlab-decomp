// Small UI, fader and vector/quaternion helpers: fader done query, quat-to-matrix,
// matrix-times-vector, cross/normalize, scale, UI particle effect alloc and scan, UI pool init/free.
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

s32 fn_801AB7E8(u8* a3);
s32 UIAnimPlayer_BindTracks(u8* arg0, u8* arg1);
void UIAnimPlayer_SeekTracks(void* a0, void* a1);

}

extern "C" {

// 0x801ABCEC
// Runs the UI element update, then the owner hook when flag 4 is set.
void UIAnimPlayer_Start(void* h, void* owner) {
    UIAnimPlayer_BindTracks((u8*)h, (u8*)owner);
    if (fn_801AB7E8((u8*)h) & 4) {
        UIAnimPlayer_SeekTracks(h, owner);
    }
}

}  // extern "C"
