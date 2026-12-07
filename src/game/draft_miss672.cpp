// Drafts miss672: hit-sweep for the thrown prop (0x80068450), effect spawn / script event handler
// (0x800584D0, 0x8006E600), monster spawn-position pick (0x80085CF8), HUD / timer updates
// (0x8008853C, 0x80088BC0). Verified against the asm (tools/dump.sh).
#include <math.h>

#include "types.h"

extern "C" {

BOOL   GetPropCurrentState(u8* prop);                                                      // 0x8006BB24 (asm reads a pointer; old decl takes u32)

u32    RandomU32(void);                                                                    // 0x80143460
s32    Experiment_GetGrade(void* ray);                                                            // 0x80070458 (ignores its argument)

ScriptValue SetPropState(u8* prop, u32 state, s32 a2);                                     // src/game/draft_miss2.cpp

void   BrainToss_GetRingPoint(u8* out, u8* obj, s32 idx, f32 t);                                      // 0x80081004

u8*    PhysicsBody_FindShapeByKey(u8* p, u32 key);                                                        // 0x801B161C

void*  PhysicsBodyGetBase(u8* list);                                                              // 0x801B18E4

f64    floor(f64 x);                                                                 // 0x8033ED6C (floor)

extern f32  lbl_803466F0[];           // 0x803466F0

extern u32  lbl_80347D98[];           // 0x80347D98

extern f32 lbl_805FD8C8;              // 0x805FD8C8 (0.0)
extern f32 lbl_805FD8E4;              // 0x805FD8E4 (2.3283064e-10, 1 / 2^32)
extern f32 lbl_805FD8FC;              // 0x805FD8FC (2.999)
extern f32 lbl_805FD900;              // 0x805FD900 (0.9)
extern f32 lbl_805FD918;              // 0x805FD918 (10.0)

}

static const u32 kHashLegs = 0xCB8DAE3Eu;   // "Legs"

extern "C" {

// 0x80085CF8
// Picks a new spawn point for a monster: random point on one of the 3 ring sectors around the
// controller at +0x264 (BrainToss_GetRingPoint), retried until it is farther than the threshold from the
// object and farther than the two "Legs" radii from its feet. Stores the point at +0x274, moves
// the def position to it (z + 10), raises def flags, and switches to the prop state from the
// table indexed by +0x284.
void BrainPowerUp_GenerateDestination(u8* arg0) {
    f32 minDist2 = lbl_803466F0[Experiment_GetGrade(arg0)];
    u8* a28 = (u8*)PhysicsBodyGetBase(*(u8**)(arg0 + 0x8C));
    u8* sub = *(u8**)(*(u8**)(*(u8**)(arg0 + 0x264) + 0x29C) + 0x8C);
    u8* list;
    if (*(s32*)(sub + 0x10) == 0) {
        list = NULL;
    } else {
        list = *(u8**)(*(u8**)(sub + 0xC));
    }
    u8* a29 = PhysicsBody_FindShapeByKey(list, kHashLegs);
    f32 zero = lbl_805FD8C8;
    f32 zz = lbl_805FD8C8 * lbl_805FD8C8;
    f32 out[4];
    f32 len;
    f32 d2;
    u8* pos;
    do {
        f32 r = lbl_805FD8C8 + (lbl_805FD8FC * (lbl_805FD8E4 * (f32)RandomU32()));
        s32 idx = (s32)(f32)floor((f64)r);
        u8* ctl = *(u8**)(arg0 + 0x264);
        f32 hi = *(f32*)(ctl + 0xB0);
        f32 lo = -*(f32*)(ctl + 0xAC);
        f32 t = lo + ((hi - lo) * (lbl_805FD8E4 * (f32)RandomU32()));
        if (idx == 0) t = t * lbl_805FD900;
        BrainToss_GetRingPoint((u8*)out, *(u8**)(arg0 + 0x264), idx, t);
        f32 ex = *(f32*)(a29 + 0x14) - out[0];
        f32 ey = *(f32*)(a29 + 0x18) - out[1];
        f32 l2 = zz + (ex * ex + ey * ey);
        if (l2 <= zero) {
            len = zero;
        } else {
            len = sqrtf(l2);
        }
        pos = *(u8**)(arg0 + 0x4);
        f32 cx = out[0] - *(f32*)(pos + 0x0);
        f32 cy = out[1] - *(f32*)(pos + 0x4);
        f32 cz = out[2] - *(f32*)(pos + 0x8);
        d2 = cz * cz + (cx * cx + cy * cy);
    } while (d2 <= minDist2 || len < *(f32*)(a28 + 0x3C) + *(f32*)(a29 + 0x3C));

    *(f32*)(arg0 + 0x274) = out[0];
    *(f32*)(arg0 + 0x278) = out[1];
    *(f32*)(arg0 + 0x27C) = out[2];
    *(f32*)(pos + 0x0) = out[0] + lbl_805FD8C8;
    *(f32*)(pos + 0x4) = out[1] + lbl_805FD8C8;
    *(f32*)(pos + 0x8) = out[2] + lbl_805FD918;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    u32 state = lbl_80347D98[*(u32*)(arg0 + 0x284)];
    if (state != (u32)GetPropCurrentState(arg0)) {
        SetPropState(arg0, state, 0);
    }
}

}  // extern "C"
