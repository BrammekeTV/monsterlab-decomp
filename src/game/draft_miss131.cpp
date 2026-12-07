// Small UI, fader and vector/quaternion helpers: fader done query, quat-to-matrix,
// matrix-times-vector, cross/normalize, scale, UI particle effect alloc and scan, UI pool init/free.
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

void* MemAllocDefault(u32 size);

u8* NodePool_Construct(void* p, s32 a4, s32 a5, s32 a6, s32 a7);

s32 fn_801AB7E8(u8* a3);
s32 UIAnimPlayer_BindTracks(u8* arg0, u8* arg1);
void UIAnimPlayer_SeekTracks(void* a0, void* a1);

extern u8 gFaderInitialized;            // 0x805FB7F0 (fader initialized)
extern f32 gFaderElapsed;           // 0x805FB7F4 (fader elapsed)
extern f32 gFaderDuration;           // 0x805F960C (fader duration)
extern u8* gUIAnimPlayerPoolA;           // 0x805FB68C (UI pool A)
extern u8* gUIAnimPlayerPoolB;           // 0x805FB690 (UI pool B)
extern u8* gUIAnimPlayerPoolC;           // 0x805FB694 (UI pool C)

}

extern "C" {

// 0x801D5F6C
// Returns 1 when the fader is not running or its elapsed time has reached the duration.
s32 Fader_IsDone(void) {
    if (gFaderInitialized == 0) {
        return 1;
    }
    return (gFaderElapsed >= gFaderDuration) ? 1 : 0;
}

// 0x801ABA2C
// Lazily creates the three UI element pools.
void UIAnimPlayer_CreatePools(void) {
    if (gUIAnimPlayerPoolA == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolA = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x38, 0x10, 0x40, 0);
        }
    }
    if (gUIAnimPlayerPoolB == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolB = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x30, 0x10, 0x140, 0);
        }
    }
    if (gUIAnimPlayerPoolC == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolC = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x14, 0x10, 0x40, 0);
        }
    }
}

// 0x801ABCEC
// Runs the UI element update, then the owner hook when flag 4 is set.
void UIAnimPlayer_Start(void* h, void* owner) {
    UIAnimPlayer_BindTracks((u8*)h, (u8*)owner);
    if (fn_801AB7E8((u8*)h) & 4) {
        UIAnimPlayer_SeekTracks(h, owner);
    }
}

}  // extern "C"
