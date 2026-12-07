// Brain toss minigame functions in 0x8008xxxx (brain chunk spawning, aim/swing helpers, ctor/dtor).
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {

void  ScopedLockCtor(ScopedLock* l);                                                          // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                                               // 0x801F53B0

f32   fn_8033F1FC(f32 y, f32 x);                                                              // 0x8033F1FC

extern u8    gWorldState[];        // 0x803E6D00

extern f32   lbl_803464E4[];       // 0x803464E4

extern f32   gBrainChunkGravity[];       // 0x803C6990 (gravity vector)

}

typedef void (*SetFlagFn)(u8*, s32);

static const f32 kHalfPi = 1.5707964f;
static const f32 kTwoOverPi = 0.63661975f;

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

// Finds the first entry of the gWorldState list (count +0x24, base +0x28, 0x20 bytes each) whose
// first word is 0xAAE1A370; NULL if none.
static inline u8* FindTurntableLocator(void) {
    u8* list = *(u8**)gWorldState;
    s32 count = *(s32*)(list + 0x24);
    u8* base = *(u8**)(list + 0x28);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(base + i * 0x20) == 0xAAE1A370u) {
            idx = i;
            break;
        }
    }
    if (idx >= 0 && idx < *(s32*)(list + 0x24)) return base + idx * 0x20;
    return NULL;
}

extern "C" {

// 0x80081004
// Computes a target position at the turntable locator, offset backwards along a direction that is
// blended between the vectors at +0x9C (cos) and +0x90 (sin) of obj by the angle t, scaled by
// table[idx] * obj[+0xB4]. Writes (x, y, 0) to out.
void BrainToss_GetRingPoint(u8* out, u8* obj, s32 idx, f32 t) {
    *(f32*)(out + 0x8) = 0.0f;
    f32 dist = lbl_803464E4[idx] * *(f32*)(obj + 0xB4);
    *(f32*)(out + 0x4) = 0.0f;
    *(f32*)(out + 0x0) = 0.0f;
    f32 c = cosf(kHalfPi * (kTwoOverPi * t));
    f32 cx = *(f32*)(obj + 0x9C) * c;
    f32 cy = *(f32*)(obj + 0xA0) * c;
    f32 cz = *(f32*)(obj + 0xA4) * c;
    f32 s = sinf(kHalfPi * (kTwoOverPi * t));
    f32 dx = *(f32*)(obj + 0x90) * s + cx;
    f32 dy = *(f32*)(obj + 0x94) * s + cy;
    f32 dz = *(f32*)(obj + 0x98) * s + cz;
    u8* loc = FindTurntableLocator();
    f32 px = dx * dist;
    f32 py = dy * dist;
    f32 pz = dz * dist;
    f32 ox = *(f32*)(loc + 0x8) - px;
    f32 oy = *(f32*)(loc + 0xC) - py;
    f32 oz = *(f32*)(loc + 0x10) - pz;
    *(f32*)(out + 0x8) = oz;
    *(f32*)(out + 0x0) = ox;
    *(f32*)(out + 0x4) = oy;
    *(f32*)(out + 0x8) = 0.0f;
}

// 0x80081210
// Angle (scaled by 2/pi * pi/2) of the vector from p to the turntable locator, measured with the
// two axes at +0x90 and +0x9C of obj.
f32 BrainToss_GetAngleTo(u8* obj, u8* p) {
    u8* loc = FindTurntableLocator();
    f32 dx = *(f32*)(loc + 0x8) - *(f32*)(p + 0x0);
    f32 ax = *(f32*)(obj + 0x90);
    f32 ay = *(f32*)(obj + 0x94);
    f32 dy = *(f32*)(loc + 0xC) - *(f32*)(p + 0x4);
    f32 bx = *(f32*)(obj + 0x9C);
    f32 by = *(f32*)(obj + 0xA0);
    f32 az = *(f32*)(obj + 0x98);
    f32 bz = *(f32*)(obj + 0xA4);
    f32 dz = *(f32*)(loc + 0x10) - *(f32*)(p + 0x8);
    f32 ang = fn_8033F1FC(dz * az + (dx * ax + dy * ay), dz * bz + (dx * bx + dy * by));
    return kHalfPi * (kTwoOverPi * ang);
}

// 0x80081F04
// Sets up a toss: precomputes the launch velocity (+0x298..) from start (+0x280) to end (+0x28C)
// over time +0x278 under gravity, solves the quadratic for the flight time stored at +0x27C.
void BrainChunk_SetupToss(u8* obj) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(SetFlagFn*)(*(u8**)obj + 0x14))(obj, 1);
    ScopedLockDtor(&lock, -1);
    f32 half = 0.5f;
    f32 zero = 0.0f;
    f32 speed = *(f32*)(obj + 0x2B0);
    f32 dur = *(f32*)(obj + 0x278);
    f32 half_speed = half * speed;
    *(f32*)(obj + 0x274) = zero;
    *(f32*)(obj + 0x270) = *(f32*)(gWorldState + 0x8);
    *(s32*)(obj + 0x2B8) = 0;
    f32 invDur = 1.0f / dur;
    f32 sy0 = *(f32*)(obj + 0x288);
    half_speed = half_speed * dur;
    f32 k = dur * half_speed;
    f32 sx0 = *(f32*)(obj + 0x280);
    f32 sy1 = *(f32*)(obj + 0x284);
    f32 gx = gBrainChunkGravity[0] * k;
    f32 gy = gBrainChunkGravity[1] * k;
    f32 gz = gBrainChunkGravity[2] * k;
    f32 z0 = sy0 - zero;
    f32 ex = *(f32*)(obj + 0x28C);
    f32 ey = *(f32*)(obj + 0x290);
    f32 ez = *(f32*)(obj + 0x294);
    f32 py = gy + sy1;
    f32 px = gx + sx0;
    f32 s2 = *(f32*)(obj + 0x2B0);
    f32 pz = gz + sy0;
    f32 ddx = ex - px;
    f32 ddy = ey - py;
    f32 vx = ddx * invDur;
    f32 ddz = ez - pz;
    f32 vy = ddy * invDur;
    f32 vz = ddz * invDur;
    *(f32*)(obj + 0x298) = vx;
    *(f32*)(obj + 0x29C) = vy;
    *(f32*)(obj + 0x2A0) = vz;
    f32 a = s2 * (half * gBrainChunkGravity[2]);
    f32 disc = vz * vz - 4.0f * a * z0;
    f32 root = SqrtGuard(disc);
    f32 nb = -vz;
    f32 den = 2.0f * a;
    f32 t1 = (nb + root) / den;
    f32 t2 = (nb - root) / den;
    if (t1 <= t2) t1 = t2;
    *(f32*)(obj + 0x27C) = t1;
    *(f32*)(obj + 0x2A4) = zero;
    *(f32*)(obj + 0x2A8) = zero;
    *(f32*)(obj + 0x2AC) = 20.0f;
}

}  // extern "C"
