// Mixed functions: staple-tile spin pick (0x800C98F8), level-intro camera setup (0x800CEB8C),
// free-look stick camera (0x800DF7C4), 3D text queue (0x80121508), UI tint pass (0x801A0200),
// collision contact dispatch (0x801AFC98).
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                              // 0x80143460
s32   Experiment_GetGrade(void* ray);                                      // 0x80070458
u32   PadGetHeld(s32 chan);                                         // 0x801B9B98
void  StickRead(s32 channel, f32* x, f32* y);                       // 0x80147704
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);    // 0x80145EE8
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);         // 0x80146180 (rotate quat about axis)
f64   fn_8033F1F4(f64 x);                                           // 0x8033F1F4 (MSL acos)
u8*   Stitching_PathRing_FindSegmentStart(u8* a, f32* pos, u8* obj);                        // 0x800C965C (r3 unused by the callee)
void* Stitching_FindCamera(void);                                            // 0x800CF71C
void  Stitching_Camera_Reset(u8* p);                                           // 0x800D0174 (resets the pos/quat at p+0x58)
void  Stitching_Flicker_Update(u8* p, f32 x);                                    // 0x800CFDCC

extern u8   gGame[];              // 0x803B53A0

extern u8   gScriptCtx[];       // 0x803C4298 (+0x4/+0x8: objects with vtables, +0x38: pad channel, +0x3C: flags)

extern f32 lbl_80347290[];        // 0x80347290
extern s32 lbl_803472A0[];        // 0x803472A0
extern f32 lbl_803472B0[];        // 0x803472B0
extern f32 lbl_803472C0[];        // 0x803472C0
extern f32 lbl_803472D0[];        // 0x803472D0
extern f32 lbl_803472E0[];        // 0x803472E0
extern f32 lbl_80347420[];        // 0x80347420
extern f32 lbl_80347430[];        // 0x80347430

extern f32 lbl_805FE4B8;          // 0x805FE4B8 (float constants, see asm)
extern f32 lbl_805FE4BC;          // 0x805FE4BC
extern f32 lbl_805FE4D8;          // 0x805FE4D8
extern f32 lbl_805FE4DC;          // 0x805FE4DC
extern f32 lbl_805FE4E0;          // 0x805FE4E0
extern f32 lbl_805FE4E4;          // 0x805FE4E4
extern f32 lbl_805FE558;          // 0x805FE558
extern f32 lbl_805FE574;          // 0x805FE574
extern f32 lbl_805FE578;          // 0x805FE578
extern f32 lbl_805FE57C;          // 0x805FE57C
extern f32 lbl_805FE580;          // 0x805FE580
extern f32 lbl_805FE594;          // 0x805FE594
extern f32 lbl_805FE598;          // 0x805FE598
extern f32 lbl_805FE830;          // 0x805FE830
extern f32 lbl_805FE850;          // 0x805FE850
extern f32 lbl_805FE854;          // 0x805FE854
extern f32 lbl_805FE858;          // 0x805FE858
extern f32 lbl_805FE860;          // 0x805FE860
extern f32 lbl_805FE864;          // 0x805FE864
extern f32 lbl_805FE868;          // 0x805FE868
extern f32 lbl_805FE86C;          // 0x805FE86C
extern f32 lbl_805FE870;          // 0x805FE870
extern f32 lbl_805FE874;          // 0x805FE874
extern f32 lbl_805FE878;          // 0x805FE878
extern f32 lbl_805FE87C;          // 0x805FE87C
extern f32 lbl_805FE880;          // 0x805FE880

}

extern "C++" f32 GetSign10(u8* p);              // 0x80013F70
extern "C++" f32 GetSignFlip11(u8* p);          // 0x80013F54

static const u32 kHashStapleTile01A = 0xBB2F4E0Bu;   // "staple_tile_01A"
static const u32 kHashStapleTile02A = 0x90021DC8u;   // "staple_tile_02A"

typedef void (*VFnObjInt)(u8* obj, s32 a);
typedef void (*VFnObjFloat)(u8* obj, f32 x);
typedef void (*VFnObjVec)(u8* obj, f32* a);
typedef void (*VFnObjVec2)(u8* obj, f32* a, f32* b);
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

// 0x800CEB8C
// Sets up the camera/helper object for a level: resets the entry found by Stitching_FindCamera, rolls the
// random orbit parameters (+0x90 flag, +0x94 spin speed, +0x98 distance), positions the camera
// from the helper at arg0+0x3020 and stores the resulting position/orientation back.
void Stitching_SetupCamera(u8* arg0) {
    u8* cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnObjInt*)(*(u8**)cam + 0x50))(cam, 0);
    (*(VFnObjInt*)(*(u8**)cam + 0xC))(cam, 6);

    u8* entry = (u8*)Stitching_FindCamera();
    Stitching_Camera_Reset(entry);

    f32 zero = lbl_805FE558;
    f32 one = lbl_805FE598;
    Quat q;
    q.x = zero;
    q.y = zero;
    q.z = zero;
    q.w = one;
    Vec3 axis;
    axis.x = zero;
    axis.y = one;
    axis.z = zero;
    fn_80146180(&q, &axis, zero);
    *(f32*)(entry + 0x58) = zero;
    *(f32*)(entry + 0x5C) = zero;
    *(f32*)(entry + 0x60) = zero;
    *(f32*)(entry + 0x64) = q.x;
    *(f32*)(entry + 0x68) = q.y;
    *(f32*)(entry + 0x6C) = q.z;
    *(f32*)(entry + 0x70) = q.w;

    *(f32*)(arg0 + 0xA0) = lbl_805FE558;
    *(f32*)(arg0 + 0x9C) = lbl_805FE558;

    // Experiment_GetGrade gets leftover register contents as its argument; pass 0.
    if (lbl_803472A0[Experiment_GetGrade(NULL)] != 0) {
        *(u8*)(arg0 + 0x90) = 1;
        f32 a = lbl_803472C0[Experiment_GetGrade(NULL)];
        f32 b = lbl_803472B0[Experiment_GetGrade(NULL)];
        f32 r = lbl_805FE574 * (f32)RandomU32();
        *(f32*)(arg0 + 0x94) = lbl_805FE578 * (b + (a - b) * r);
        if (RandomU32() & 1) {
            *(f32*)(arg0 + 0x94) = *(f32*)(arg0 + 0x94) * lbl_805FE57C;
        }
        f32 c = lbl_803472E0[Experiment_GetGrade(NULL)];
        f32 d = lbl_803472D0[Experiment_GetGrade(NULL)];
        f32 r2 = lbl_805FE574 * (f32)RandomU32();
        *(f32*)(arg0 + 0x98) = d + (c - d) * r2;
    } else {
        *(u8*)(arg0 + 0x90) = 0;
        *(f32*)(arg0 + 0x98) = lbl_805FE580;
    }

    u8* helper = arg0 + 0x3020;
    u8* helperVt = *(u8**)(arg0 + 0x30F4);   // vtable of the embedded helper object
    f32 scale = lbl_805FE558 * lbl_80347290[Experiment_GetGrade(NULL)];
    (*(VFnObjFloat*)(helperVt + 0x1C))(helper, scale);

    f32 look[3];
    look[0] = lbl_805FE558;
    look[1] = lbl_805FE594;
    look[2] = lbl_805FE558;
    (*(VFnObjFloat*)(helperVt + 0x20))(helper, lbl_805FE558);
    f32 off[3];
    (*(VFnOutObj*)(helperVt + 0x24))(off, helper);
    look[0] = look[0] + off[0];
    look[1] = look[1] + off[1];
    look[2] = look[2] + off[2];

    cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnObjVec2*)(*(u8**)cam + 0x2C))(cam, look, off);
    (*(VFnObjVec*)(*(u8**)cam + 0x1C))(cam, look);
    u8* cam2 = *(u8**)(gScriptCtx + 0x8);
    (*(VFnObjFloat*)(*(u8**)cam2 + 0x98))(cam2, lbl_805FE558);

    Stitching_Flicker_Update(arg0 + 0x90, lbl_805FE558);

    u8* entry2 = (u8*)Stitching_FindCamera();
    Quat q2;
    q2.x = lbl_805FE558;
    q2.y = lbl_805FE558;
    q2.z = lbl_805FE558;
    q2.w = lbl_805FE598;
    Vec3 axis2;
    axis2.x = lbl_805FE558;
    axis2.y = lbl_805FE598;
    axis2.z = lbl_805FE558;
    fn_80146180(&q2, &axis2, *(f32*)(arg0 + 0xA0));
    *(f32*)(entry2 + 0x58) = look[0];
    *(f32*)(entry2 + 0x5C) = look[1];
    *(f32*)(entry2 + 0x60) = look[2];
    *(f32*)(entry2 + 0x64) = q2.x;
    *(f32*)(entry2 + 0x68) = q2.y;
    *(f32*)(entry2 + 0x6C) = q2.z;
    *(f32*)(entry2 + 0x70) = q2.w;
    cam2 = *(u8**)(gScriptCtx + 0x8);
    (*(VFnObjFloat*)(*(u8**)cam2 + 0x98))(cam2, lbl_805FE558);
}

// 0x800DF7C4
// Free-look camera step: reads the pad stick, turns it into yaw/pitch deltas (or, with the other
// held buttons, into a pan velocity), clamps yaw to +-pi and pitch to +-85 degrees, and blends
// the pan velocity at +0x20..+0x28 toward the target.
void FreeLookCamera_ReadInput(u8* arg0, f32 dt) {
    f32 yawIn = lbl_805FE830;
    f32 pitchIn = yawIn;
    f32 pan[3];
    pan[0] = lbl_805FE830;   // sp10
    pan[1] = lbl_805FE830;   // sp14
    pan[2] = lbl_805FE830;   // sp18
    f32 sx, sy;              // stick x (spC), y (sp8)

    s32 chan = *(s32*)(gScriptCtx + 0x38);
    StickRead(chan * 16 + 0xE, &sx, &sy);

    if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x10) {
        yawIn = sx * GetSign10(gGame + 0xC448);
        pitchIn = -sy * GetSignFlip11(gGame + 0xC448);
    } else if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x20) {
        pan[0] = sx;
        pan[1] = lbl_805FE830;
        pan[2] = sy;
    } else if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x100) {
        s32 xDead = 0;
        if (sx > lbl_805FE860 && sx < lbl_805FE864) xDead = 1;
        bool skip = false;
        if (xDead != 0) {
            s32 yDead = 0;
            if (sy > lbl_805FE860 && sy < lbl_805FE864) yDead = 1;
            if (yDead != 0) skip = true;
        }
        if (!skip) {
            // Dominant stick axis becomes a +-1 step.
            s32 stepX = 0;
            s32 stepY = 0;
            if (fabsf(sx) > fabsf(sy)) {
                stepX = (sx > lbl_805FE830) ? 1 : -1;
            } else {
                stepY = (sy > lbl_805FE830) ? 1 : -1;
            }
            pan[0] = (f32)stepX + pan[0];
            pan[1] = (f32)stepY + pan[1];
        }
    } else {
        s32 xDead = 0;
        if (sx > lbl_805FE860 && sx < lbl_805FE864) xDead = 1;
        bool skip = false;
        if (xDead != 0) {
            s32 yDead = 0;
            if (sy > lbl_805FE860 && sy < lbl_805FE864) yDead = 1;
            if (yDead != 0) skip = true;
        }
        if (!skip) {
            yawIn = sx * GetSign10(gGame + 0xC448);
            pitchIn = -sy * GetSignFlip11(gGame + 0xC448);
        }
    }

    f32 t = lbl_805FE870 * (dt * lbl_805FE868);

    // Yaw (+0xC): add, clamp to +-2pi, wrap into +-pi, clamp again.
    f32 yaw = *(f32*)(arg0 + 0xC) + yawIn * t;
    *(f32*)(arg0 + 0xC) = yaw;
    f32 y1;
    if (yaw < lbl_805FE874) y1 = lbl_805FE874;
    else if (yaw > lbl_805FE878) y1 = lbl_805FE878;
    else y1 = yaw;
    if (y1 < lbl_805FE850) y1 = y1 + lbl_805FE878;
    else if (y1 > lbl_805FE858) y1 = y1 - lbl_805FE878;
    f32 y2;
    if (y1 < lbl_805FE850) y2 = lbl_805FE850;
    else if (y1 > lbl_805FE858) y2 = lbl_805FE858;
    else y2 = y1;

    // Pitch (+0x10): add, clamp to +-(85 degrees).
    f32 pitch = *(f32*)(arg0 + 0x10) + pitchIn * t;
    *(f32*)(arg0 + 0xC) = y2;
    f32 maxPitch = lbl_805FE870 * lbl_805FE86C;
    *(f32*)(arg0 + 0x10) = pitch;
    if (pitch >= maxPitch) pitch = maxPitch;
    f32 p2 = pitch;
    *(f32*)(arg0 + 0x10) = pitch;
    f32 minPitch = lbl_805FE870 * -lbl_805FE86C;
    if (!(p2 > minPitch)) p2 = minPitch;

    f32 cur = *(f32*)(arg0 + 0x20);
    f32 scaled0 = pan[0] * lbl_805FE87C;
    *(f32*)(arg0 + 0x10) = p2;
    pan[0] = scaled0;
    f32 blend = lbl_805FE880 * dt;
    pan[1] = pan[1] * lbl_805FE87C;
    pan[2] = pan[2] * lbl_805FE87C;
    if (fabsf(scaled0) < fabsf(cur)) {
        *(f32*)(arg0 + 0x20) = scaled0;
    } else {
        *(f32*)(arg0 + 0x20) = blend * scaled0 + (lbl_805FE854 - blend) * cur;
    }

    cur = *(f32*)(arg0 + 0x24);
    if (fabsf(pan[1]) < fabsf(cur)) {
        *(f32*)(arg0 + 0x24) = pan[1];
    } else {
        *(f32*)(arg0 + 0x24) = blend * pan[1] + (lbl_805FE854 - blend) * cur;
    }

    cur = *(f32*)(arg0 + 0x28);
    if (fabsf(pan[2]) < fabsf(cur)) {
        *(f32*)(arg0 + 0x28) = pan[2];
    } else {
        *(f32*)(arg0 + 0x28) = blend * pan[2] + (lbl_805FE854 - blend) * cur;
    }
}

}  // extern "C"
