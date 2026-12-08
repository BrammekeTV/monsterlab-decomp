// Camera / HUD / collision helpers in 0x8007xxxx - 0x800Bxxxx.
#include "game/clip_ring.h"
#include "types.h"
#include "engine/math.h"

void ReactorFastener_UpdateTimer(u8* p, f32 dt);   // 0x8009803C (C++ linkage, defined in small_8009c.cpp)

extern "C" {

void  QuatGetForward(Vec3* out, const Quat* q);                      // 0x801454CC
u32   RandomU32(void);                                               // 0x80143460
s32   Experiment_GetGrade(void* ray);                                       // 0x80070458 (takes no argument: returns a global index)
void  GameFlowSignal(s32 id, s32 a, s32 b);                          // 0x8000C7F4

void  FloatStoreClamped(u8* p, f32 v);                                     // 0x80070FAC
void  fn_800712B4(void);                                             // 0x800712B4
void  fn_800712B8(void);                                             // 0x800712B8
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                              // 0x800712BC

void  ReactorShell_UpdateShake(u8* p, f32 dt);                                    // 0x800977BC
void  ReactorLeak_SetLeakEffect(u8* p, s32 mode);                                  // 0x800980C8
void  ReactorLeak_UpdateLeakSpawner(u8* p, f32 dt);                                    // 0x80095BEC
void  ReactorLeak_UpdateRingLights(u8* p, f32 dt);                                    // 0x80096038
void  ReactorLeak_UpdateStickTimers(u8* p, f32 dt);                                    // 0x8009677C
void  fn_80096BDC(u8* p);                                            // 0x80096BDC
u8*   ReactorLeak_FindTopFastener(u8* p, s32 mode);                                 // 0x800964AC
void  ReactorLeak_UpdateMeterSounds(u8* p, f32 dt);                                    // 0x80096D60
s32   ReactorLeakDirectionOctant(f32* pos);                                         // 0x80097064
void  ReactorHeart_SetRollAngle(u8* obj, f32 angle);                               // 0x800998E4
void  ReactorHeart_SetMagnetLight(u8* p, u8* effect);                                // 0x80099874
void  ReactorHeart_SetTargetLeak(u8* p, s32 b);                                     // 0x800995AC
f32   ReactorHeart_AddPressure(u8* obj, f32 v);                                   // 0x800999B4
void  AttachedEffects_Update(u8* a, u8* b);                                     // 0x801EC080

f32   fn_800B9914(u8* obj);                                          // 0x800B9914

void  DistanceTrackRing_GetRotationAt(u8* out, u8* p, f32 t);                           // 0x800C597C
void  Quat_GetMatrixAxis(f32* out, u8* quat);                               // 0x801455E0
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);          // 0x80146180
void  fn_801B7020(u8* p);                                            // 0x801B7020
u8*   CollisionPrimitive_Construct(u8* obj, u8* src, s32 n);                          // 0x801ACFC4 (returns obj; r4/r5 go on to its init call)
void* CollisionPrimitive_Delete(u8* obj, s32 mode);                                // 0x801ACCA0

extern s32 lbl_80347150[];       // 0x80347150
extern s32 lbl_80347160[];       // 0x80347160
extern f32 lbl_80346FB0[];       // 0x80346FB0
extern f32 lbl_80347070[];       // 0x80347070
extern f32 lbl_80346FE0[];       // 0x80346FE0
extern f32 lbl_80346FF0[];       // 0x80346FF0
extern f32 lbl_80347000[];       // 0x80347000

extern f32 lbl_805FDB28;         // 0.0
extern f32 lbl_805FDB60;
extern f32 lbl_805FDB64;         // 1.0
extern f32 lbl_805FDB68;
extern f32 lbl_805FDB6C;
extern f32 lbl_805FDB70;
extern f32 lbl_805FDB74;
extern f32 lbl_805FDB78;
extern f32 lbl_805FDB7C;
extern f32 lbl_805FDD00;         // 6.0
extern f32 lbl_805FDD18;         // 0.0

extern f32 lbl_805FDD28;         // 4.0

extern f32 lbl_805FDD58;         // 0.0001
extern f32 lbl_805FDD5C;         // 100000.0
extern f32 lbl_805FE178;         // 0.0
extern f32 lbl_805FE17C;         // 1.0
extern f32 lbl_805FE180;         // 10.0
extern f32 lbl_805FE184;
extern f32 lbl_805FE188;         // 5.0
extern f32 lbl_805FE18C;
extern f32 lbl_805FE190;

// Sets the four "dirty" flag bits in the transform block's flags word (+0x20), one OR at a time.
static void MarkTransformDirty(u8* obj) {
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}

// Camera offset behind the orientation q: -p[0x2F8] along the forward vector plus -p[0x2FC]
// along the second axis, times 4, clamped to a length of 6. Writes v[0..2].
static void CameraOffset(u8* p, f32* q, f32* v) {
    f32 axis[3];
    Vec3 fwd;
    Quat_GetMatrixAxis(axis, (u8*)q);
    QuatGetForward(&fwd, (const Quat*)q);
    f32 n1 = -*(f32*)(p + 0x2F8);
    f32 n2 = -*(f32*)(p + 0x2FC);
    f32 x = (fwd.x * n1 + axis[0] * n2) * lbl_805FDD28;
    f32 y = (fwd.y * n1 + axis[1] * n2) * lbl_805FDD28;
    f32 z = (fwd.z * n1 + axis[2] * n2) * lbl_805FDD28;
    f32 len2 = z * z + (x * x + y * y);
    f32 len = lbl_805FDD18;
    if (len2 > lbl_805FDD18) len = sqrtf(len2);
    if (len > lbl_805FDD00) {
        f32 l2 = z * z + (x * x + y * y);
        f32 nx = lbl_805FDD18, ny = lbl_805FDD18, nz = lbl_805FDD18;
        if (l2 != lbl_805FDD18) {
            f32 inv = 1.0f / sqrtf(l2);
            nx = x * inv;
            ny = y * inv;
            nz = z * inv;
        }
        x = nx * lbl_805FDD00;
        y = ny * lbl_805FDD00;
        z = nz * lbl_805FDD00;
    }
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

// 0x800952D0
// Per-frame update of the experiment HUD object p: reads the vtable slot 0x64 value (as a
// percentage), raises the game-flow signals when it runs out or the timer at +0x358 expires,
// ticks the 27 sub-records at +0x384 and the objects in the list at +0x9C, and drives the
// effect state at +0x36C / +0x374 and the per-effect-level counters.
void ReactorLeak_UpdateGame(u8* p, f32 dt) {
    s32 counts[4];

    f32 v = (*(f32 (**)(u8*))(*(u8**)(p + 4) + 0x64))(p);
    FloatStoreClamped(p, v / lbl_805FDB60);
    if (v <= lbl_805FDB28) {
        GameFlowSignal(0x117741C3, 0, 0);   // hash, unresolved
        return;
    }
    f32 t = *(f32*)(p + 0x358) - dt;
    *(f32*)(p + 0x358) = t;
    if (t <= lbl_805FDB28) {
        if (v > lbl_805FDB28) GameFlowSignal((s32)0xC608C842, 0, 0);   // hash, unresolved
        else GameFlowSignal(0x117741C3, 0, 0);
    }
    f32 timer = *(f32*)(p + 0x358);
    ExperimentHudSetCountdown(p, (s32)timer, timer <= lbl_805FDB68);

    u8* rec = p + 0x384;
    for (s32 i = 0; i < 0x1B; i++) {
        ReactorShell_UpdateShake(rec, dt);
        rec += 0x20;
    }
    u8* blk = *(u8**)(p + 0x90);
    AttachedEffects_Update(blk + 0x94, blk);
    ReactorLeak_UpdateLeakSpawner(p, dt);
    for (s32 i = 0; i < *(s32*)(p + 0x1B4); i++) {
        ReactorFastener_UpdateTimer(*(u8**)(p + 0x9C + i * 4), dt);
    }
    ReactorLeak_UpdateRingLights(p, dt);
    ReactorLeak_UpdateStickTimers(p, dt);

    f32 fx = *(f32*)(p + 0x36C);
    if (fx > lbl_805FDB28) {
        fx -= dt;
        *(f32*)(p + 0x36C) = fx;
        if (*(u8*)(p + 0x370) != 0) {
            if (fx < lbl_805FDB28) {
                u8* cur = *(u8**)(p + 0x1D8);
                *(u8*)(p + 0x370) = 0;
                *(f32*)(p + 0x36C) = lbl_805FDB28;
                if (cur != NULL) {
                    ReactorLeak_SetLeakEffect(cur, 0);
                    *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
                }
                *(u8**)(p + 0x1D8) = NULL;
            }
        } else if (*(u8**)(p + 0x1D8) != NULL) {
            f32 lvl = *(f32*)(*(u8**)(p + 0x90) + 0x270);
            if (lvl >= lbl_80346FB0[Experiment_GetGrade(NULL)]) {   // r3 left over, callee takes no argument
                fn_80096BDC(p);
            }
        }
    }

    f32 cd = *(f32*)(p + 0x374);
    if (cd > lbl_805FDB28) *(f32*)(p + 0x374) = cd - dt;
    if (*(f32*)(p + 0x374) < lbl_805FDB28) {
        u8* cur = *(u8**)(p + 0x1D8);
        if (cur != NULL && (s32)*(u8*)(cur + 0x26C) > 0) {
            f32 step = lbl_80347070[Experiment_GetGrade(NULL)];   // r3 left over, callee takes no argument
            if (step > lbl_805FDB28) fn_800712B8();
            else if (step < lbl_805FDB28) fn_800712B4();
            f32 g = *(f32*)(p + 0x35C) + step;
            f32 clamped = lbl_805FDB28;
            if (g >= lbl_805FDB28) {
                clamped = lbl_805FDB64;
                if (g <= lbl_805FDB64) clamped = g;
            }
            *(f32*)(p + 0x35C) = clamped;
        }
        s32 k = (s32)(RandomU32() & 7);
        u8* found = ReactorLeak_FindTopFastener(p, 1);
        if (found != NULL) {
            f32 pos[3];
            u8* src = *(u8**)(found + 4);
            pos[0] = *(f32*)(src + 0);
            pos[1] = *(f32*)(src + 4);
            pos[2] = *(f32*)(src + 8);
            k = ReactorLeakDirectionOctant(pos);
        }
        s32 slot = *(s32*)(p + 0x1B8 + k * 4);
        f32 fk = (f32)k;
        f32 ang = lbl_805FDB6C + (lbl_805FDB70 * fk) * lbl_805FDB74;
        ReactorHeart_SetRollAngle(*(u8**)(p + 0x90), ang);
        s32 nk = (k + 4) % 8;
        ReactorHeart_SetMagnetLight(*(u8**)(p + 0x90), *(u8**)(p + 0x194 + nk * 4));
        ReactorHeart_SetTargetLeak(*(u8**)(p + 0x90), slot);
        if (*(u8**)(p + 0x1D8) != NULL) {
            ReactorLeak_SetLeakEffect(*(u8**)(p + 0x1D8), 0);
            *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
        }
        *(u8**)(p + 0x1D8) = NULL;
        *(f32*)(p + 0x374) = lbl_805FDB78;
    }

    ReactorHeart_AddPressure(*(u8**)(p + 0x90), lbl_805FDB7C * dt);

    counts[0] = counts[1] = counts[2] = counts[3] = 0;
    for (s32 i = 0; i < *(s32*)(p + 0x1B4); i++) {
        u8* o = *(u8**)(p + 0x9C + i * 4);
        s32 lvl = *(u8*)(o + 0x26C);
        s32 idx;
        if (lvl > lbl_80347160[Experiment_GetGrade(NULL)]) idx = 3;   // r3 left over, callee takes no argument
        else if (lvl > lbl_80347150[Experiment_GetGrade(NULL)]) idx = 2;
        else idx = (lvl != 0);
        counts[idx]++;
    }
    ReactorHeart_AddPressure(*(u8**)(p + 0x90), dt * ((f32)counts[1] * lbl_80346FE0[Experiment_GetGrade(NULL)]));
    ReactorHeart_AddPressure(*(u8**)(p + 0x90), dt * ((f32)counts[2] * lbl_80346FF0[Experiment_GetGrade(NULL)]));
    ReactorHeart_AddPressure(*(u8**)(p + 0x90), dt * ((f32)counts[3] * lbl_80347000[Experiment_GetGrade(NULL)]));
    ReactorLeak_UpdateMeterSounds(p, dt);
}

// 0x8009D130
// Tests whether the camera for the viewer p stays clear of the geometry of q: builds a query
// object, places it at the target position plus CameraOffset, and over every sub-shape of q's
// object list takes the smallest clearance (radius - (distance - 0.0001)). Stores it to *out
// (100000.0 when nothing was hit) and returns 1 when no shape was hit.
s32 AstralAvatar_TestClearance(u8* p, u8* q, f32* out) {
    alignas(16) u8 query[0x40];
    u8 params[0x40];
    f32 tpos[3];
    f32 rotq[4];
    f32 off[3];
    f32 hitA[7];
    f32 hitB[7];

    for (s32 i = 0; i < 0x40; i++) params[i] = 0;   // asm zeroes the used fields only
    CollisionPrimitive_Construct(query, params, 0);
    (*(void (**)(u8*, u8*, s32, s32))(*(u8**)query + 0xC))(query, params, 0, 0);

    f32 t = *(f32*)(q + 0x264);
    u8* tobj = *(u8**)(p + 0x264) + 0x9C;
    (*(void (**)(f32*, u8*, f32))(*(u8**)(tobj + 0xD4) + 0x24))(tpos, tobj, t);
    DistanceTrackRing_GetRotationAt((u8*)rotq, *(u8**)(p + 0x264) + 0x9C, t);
    CameraOffset(p, rotq, off);

    *(f32*)(query + 0x14) = tpos[0] + off[0];
    *(f32*)(query + 0x18) = tpos[1] + off[1];
    *(f32*)(query + 0x1C) = tpos[2] + off[2];
    *(f32*)(query + 0x3C) = lbl_805FDD58;
    fn_801B7020(q);

    s32 result = 1;
    u8* list = *(u8**)(q + 0x8C);
    f32 best = lbl_805FDD5C;
    for (u32 i = 0; i < *(u32*)(list + 0x10); i++) {
        u8* group = (i >= *(u32*)(list + 0x10)) ? NULL : *(u8**)(*(u8**)(list + 0xC) + i * 4);
        if (*(s32*)(group + 0x28) == 0) continue;
        for (u32 j = 0; j < *(u32*)(group + 0x28); j++) {
            for (s32 k = 0; k < 7; k++) {
                hitA[k] = lbl_805FDD18;
                hitB[k] = lbl_805FDD18;
            }
            u8* shape = (j >= *(u32*)(group + 0x28)) ? NULL : *(u8**)(*(u8**)(group + 0x24) + j * 4);
            s32 hit = (*(s32 (**)(u8*, f32*, u8*, f32*, s32, s32, s32))(*(u8**)shape + 0x14))(
                shape, hitA, query, hitB, 0, 0, 0);
            if (hit != 0) {
                result = 0;
                f32 dx = *(f32*)(shape + 0x14) - *(f32*)(query + 0x14);
                f32 dy = *(f32*)(shape + 0x18) - *(f32*)(query + 0x18);
                f32 dz = *(f32*)(shape + 0x1C) - *(f32*)(query + 0x1C);
                f32 rad = *(f32*)(shape + 0x3C);
                f32 len2 = dz * dz + (dx * dx + dy * dy);
                f32 len = lbl_805FDD18;
                if (len2 > lbl_805FDD18) len = sqrtf(len2);
                f32 clear = rad - (len - lbl_805FDD58);
                if (clear < best) best = clear;
            }
        }
    }
    *out = best;
    CollisionPrimitive_Delete(query, 0);
    return result;
}

// 0x800B6A88
// Eases the tilt angle p[0x2C4] toward the target given by p[0x29C] + p[0x2A0] (limited to
// +-0.5555556, step capped at 10), rebuilds the quaternion at p+0x27C from it about the axis
// of p+0x28C, writes it to the object at p+4 and places that object p[0x2F4] behind the pivot
// p[0x264..0x26C] along the quaternion's axis. Skipped while the mode at +0x2B4 is 3.
void ArmWrestleArm_UpdateTilt(u8* p, f32 dt) {
    if (*(s32*)(p + 0x2B4) != 3) {
        f32 a = *(f32*)(p + 0x29C);
        f32 b = *(f32*)(p + 0x2A0);
        s32 bigA = 0;
        if (fabsf(a) > fabsf(b)) bigA = 1;
        f32 speed = fabsf(*(f32*)(p + 0x29C) + *(f32*)(p + 0x2A0)) / lbl_805FE188;
        if (bigA != 0 && *(s32*)(p + 0x2FC) != -1) {
            u8* e = *(u8**)(p + 0x2DC + *(s32*)(p + 0x2FC) * 4);
            f32 diff = fabsf(*(f32*)(p + 0x2C4) - fn_800B9914(*(u8**)e));
            if (diff < (lbl_805FE184 * (lbl_805FE188 * speed)) * dt) speed = diff;
        }
        if (*(f32*)(p + 0x29C) + *(f32*)(p + 0x2A0) < lbl_805FE178) {
            if (speed > lbl_805FE180) speed = lbl_805FE180;
            f32 ang = *(f32*)(p + 0x2C4) + (lbl_805FE184 * (lbl_805FE188 * speed)) * dt;
            *(f32*)(p + 0x27C) = lbl_805FE178;
            *(f32*)(p + 0x280) = lbl_805FE178;
            *(f32*)(p + 0x284) = lbl_805FE178;
            *(f32*)(p + 0x288) = lbl_805FE17C;
            *(f32*)(p + 0x2C4) = ang;
            if (ang > lbl_805FE190) *(f32*)(p + 0x2C4) = lbl_805FE190;
            Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
            fn_80146180(p + 0x27C, &axis, *(f32*)(p + 0x2C4));
            u8* obj = *(u8**)(p + 4);
            *(f32*)(obj + 0xC) = *(f32*)(p + 0x27C);
            *(f32*)(obj + 0x10) = *(f32*)(p + 0x280);
            *(f32*)(obj + 0x14) = *(f32*)(p + 0x284);
            *(f32*)(obj + 0x18) = *(f32*)(p + 0x288);
            MarkTransformDirty(*(u8**)(p + 4));
        } else {
            if (speed > lbl_805FE180) speed = lbl_805FE180;
            f32 ang = *(f32*)(p + 0x2C4) - (lbl_805FE184 * (lbl_805FE188 * speed)) * dt;
            *(f32*)(p + 0x27C) = lbl_805FE178;
            *(f32*)(p + 0x280) = lbl_805FE178;
            *(f32*)(p + 0x284) = lbl_805FE178;
            *(f32*)(p + 0x288) = lbl_805FE17C;
            *(f32*)(p + 0x2C4) = ang;
            if (ang < lbl_805FE18C) *(f32*)(p + 0x2C4) = lbl_805FE18C;
            Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
            fn_80146180(p + 0x27C, &axis, *(f32*)(p + 0x2C4));
            u8* obj = *(u8**)(p + 4);
            *(f32*)(obj + 0xC) = *(f32*)(p + 0x27C);
            *(f32*)(obj + 0x10) = *(f32*)(p + 0x280);
            *(f32*)(obj + 0x14) = *(f32*)(p + 0x284);
            *(f32*)(obj + 0x18) = *(f32*)(p + 0x288);
            MarkTransformDirty(*(u8**)(p + 4));
        }
    }
    f32 dist = *(f32*)(p + 0x2F4);
    f32 dir[3];
    Quat_GetMatrixAxis(dir, p + 0x27C);
    u8* obj = *(u8**)(p + 4);
    *(f32*)(obj + 0) = *(f32*)(p + 0x264) - dir[0] * dist;
    *(f32*)(obj + 4) = *(f32*)(p + 0x268) - dir[1] * dist;
    *(f32*)(obj + 8) = *(f32*)(p + 0x26C) - dir[2] * dist;
    MarkTransformDirty(*(u8**)(p + 4));
}

}  // extern "C"
