// Mixed functions: staple-tile spin pick (0x800C98F8), level-intro camera setup (0x800CEB8C),
// free-look stick camera (0x800DF7C4), 3D text queue (0x80121508), UI tint pass (0x801A0200),
// collision contact dispatch (0x801AFC98).
#include <string.h>

#include "types.h"
#include "game/clip_ring.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                              // 0x80143460
s32   Experiment_GetGrade(void* ray);                                      // 0x80070458

void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);    // 0x80145EE8

f64   fn_8033F1F4(f64 x);                                           // 0x8033F1F4 (MSL acos)
u8*   Stitching_PathRing_FindSegmentStart(u8* a, f32* pos, u8* obj);                        // 0x800C965C (r3 unused by the callee)

extern f32 lbl_80347420[];        // 0x80347420
extern f32 lbl_80347430[];        // 0x80347430

extern f32 lbl_805FE4B8;          // 0x805FE4B8 (float constants, see asm)
extern f32 lbl_805FE4BC;          // 0x805FE4BC
extern f32 lbl_805FE4D8;          // 0x805FE4D8
extern f32 lbl_805FE4DC;          // 0x805FE4DC
extern f32 lbl_805FE4E0;          // 0x805FE4E0
extern f32 lbl_805FE4E4;          // 0x805FE4E4

}

static const u32 kHashStapleTile01A = 0xBB2F4E0Bu;   // "staple_tile_01A"
static const u32 kHashStapleTile02A = 0x90021DC8u;   // "staple_tile_02A"

typedef void (*VFnOutObj)(f32* out, u8* obj);

// Square root that returns 0 for zero/negative input (the original's frsqrte path).
static inline f32 SqrtOrZero(f32 x) {
    return x > lbl_805FE4B8 ? sqrtf(x) : lbl_805FE4B8;
}

extern "C" {

// 0x800C98F8
// Re-aims a staple tile's orientation: measures the angle between the +X axis and the vector at
// the hit entry +0xC, turns it into a spin about +Y (random direction, extra random wobble for
// the two staple_tile kinds), writes the new quaternion into the entity and sets its dirty flags.
void Stitching_Tile_ReaimStaple(u8* arg0, u8* arg1, u8* arg2) {
    if (arg1 == NULL) return;

    f32 dir = (RandomU32() & 1) ? lbl_805FE4BC : lbl_805FE4D8;

    u8* cur = *(u8**)(arg1 + 0x4);
    f32 pos[3];
    pos[0] = *(f32*)(cur + 0x0);
    pos[1] = *(f32*)(cur + 0x4);
    pos[2] = *(f32*)(cur + 0x8);
    u8* hit = Stitching_PathRing_FindSegmentStart(arg0, pos, arg2);
    if (hit == NULL) return;

    cur = *(u8**)(arg1 + 0x4);
    Quat q;
    q.x = *(f32*)(cur + 0xC);
    q.y = *(f32*)(cur + 0x10);
    q.z = *(f32*)(cur + 0x14);
    q.w = *(f32*)(cur + 0x18);

    // Reference vector (1, 0, 0) against the vector at hit+0xC.
    f32 ax = lbl_805FE4BC, ay = lbl_805FE4B8, az = lbl_805FE4B8;
    f32 bx = *(f32*)(hit + 0xC);
    f32 by = *(f32*)(hit + 0x10);
    f32 bz = *(f32*)(hit + 0x14);

    f32 lenA = SqrtOrZero(az * az + (ax * ax + ay * ay));
    f32 lenB = SqrtOrZero(bz * bz + (bx * bx + by * by));
    f32 dot = az * bz + (ax * bx + ay * by);

    f32 turn = lbl_805FE4B8;
    f32 prod = lenA * lenB;
    if (!(prod <= lbl_805FE4B8)) {
        f32 c = dot / prod;
        if (c < lbl_805FE4D8) c = lbl_805FE4D8;
        else if (c > lbl_805FE4BC) c = lbl_805FE4BC;
        turn = lbl_805FE4DC * (f32)fn_8033F1F4((f64)c);
    }
    f32 angle = lbl_805FE4BC - turn;
    if (bz < lbl_805FE4B8) angle = -angle;

    u8* info = *(u8**)(arg0 + 0x9C);
    s32 kind = (info != NULL) ? *(s32*)(info + 0x8) : 0;
    if (kind == (s32)kHashStapleTile01A || kind == (s32)kHashStapleTile02A) {
        // Experiment_GetGrade is called with leftover register values (0xBB2F0000/0x90020000 then the
        // previous result); pass 0.
        s32 i0 = Experiment_GetGrade(NULL);
        f32 lo = lbl_805FE4E0 * lbl_80347420[i0];
        s32 i1 = Experiment_GetGrade(NULL);
        f32 hi = lbl_805FE4E0 * lbl_80347430[i1];
        f32 jitter = lo + (hi - lo) * (lbl_805FE4E4 * (f32)RandomU32());
        angle += jitter * ((dir < lbl_805FE4B8) ? lbl_805FE4BC : lbl_805FE4D8);
    }

    Vec3 axis;
    axis.x = lbl_805FE4B8;
    axis.y = lbl_805FE4BC;
    axis.z = lbl_805FE4B8;
    QuatFromAxisAngle(&q, &axis, angle);

    u8* o = *(u8**)(arg1 + 0x4);
    *(f32*)(o + 0xC) = q.x;
    *(f32*)(o + 0x10) = q.y;
    *(f32*)(o + 0x14) = q.z;
    *(f32*)(o + 0x18) = q.w;
    o = *(u8**)(arg1 + 0x4);
    *(u32*)(o + 0x20) |= 0x8000;
    o = *(u8**)(arg1 + 0x4);
    *(u32*)(o + 0x20) |= 0x10000000;
    o = *(u8**)(arg1 + 0x4);
    *(u32*)(o + 0x20) |= 0x4000;
    o = *(u8**)(arg1 + 0x4);
    *(u32*)(o + 0x20) |= 0x10000000;
}

}  // extern "C"
