// Small UI, fader and vector/quaternion helpers: fader done query, quat-to-matrix,
// matrix-times-vector, cross/normalize, scale, UI particle effect alloc and scan, UI pool init/free.
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
void BufferFree(void* p);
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
extern u8* gAnimSetTable;           // 0x805FB698 (anim set table)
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

// 0x800553DC
// Quaternion (x, y, z, w) to 3x4 rotation matrix.
void QuatToMtx34(f32* arg0, u8* arg1) {
    f32 x = arg0[0];
    f32 y = arg0[1];
    f32 z = arg0[2];
    f32 w = arg0[3];
    f32* m = (f32*)arg1;

    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
    m[0] = 1.0f - ((2.0f * y) * y + (2.0f * z) * z);
    m[1] = (2.0f * y) * x + (2.0f * z) * w;
    m[2] = (2.0f * z) * x - (2.0f * y) * w;
    m[3] = (2.0f * y) * x - (2.0f * z) * w;
    m[4] = 1.0f - ((2.0f * x) * x + (2.0f * z) * z);
    m[5] = (2.0f * y) * z + (2.0f * x) * w;
    m[6] = (2.0f * z) * x + (2.0f * y) * w;
    m[7] = (2.0f * y) * z - (2.0f * x) * w;
    m[8] = 1.0f - ((2.0f * x) * x + (2.0f * y) * y);
}

// 0x80055828
// Transforms vector v by the 3x4 matrix mtx (translation in elements 9..11) into out.
void Mtx34TransformPoint(f32* out, u8* mtx, const Vec3* v) {
    f32* m = (f32*)mtx;
    f32 vx = v->x;
    f32 vy = v->y;
    f32 vz = v->z;

    out[0] = m[9] + (m[6] * vz + (m[0] * vx + m[3] * vy));
    out[1] = m[10] + (m[7] * vz + (m[1] * vx + m[4] * vy));
    out[2] = m[11] + (m[8] * vz + (m[2] * vx + m[5] * vy));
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

// 0x801ABD58
// Frees the anim set table and clears its pointer.
void AnimSetTable_Free(void) {
    BufferFree(gAnimSetTable);
    gAnimSetTable = NULL;
}

}  // extern "C"
