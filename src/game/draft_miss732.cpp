// Fixed m2c drafts (batch miss732).
#include "types.h"
#include "game/fp_convert.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern f32 lbl_803475C0[];                                        // 0x803475C0 (RGBA, 4 floats)
}

extern "C" {

void QuatGetForward(Vec3* out, const Quat* q);                    // 0x801454CC
void fn_801458B0(f32* quat, f32* a, f32* b);                      // 0x801458B0
void ExperimentBase_Reset(u8* p);                                          // 0x80070460
void ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                            // 0x800712BC
void BrainToss_BroadcastEvent(u8* p, u32 hash);
void AimMinigame_Update(u8* g);
s32 RaySceneTest(void* ray);                                      // 0x80070458 (ignores its argument)
void fn_8008C8E4(u8* a, s32 b);
void fn_80089B30(u8* p);
void fn_80088004(u8* p, f32 dt);
void fn_8008853C(u8* p, f32 dt);
void fn_80088BC0(u8* p, f32 dt);
extern f32 lbl_803464E4[];                                        // 0x803464E4
extern f32 lbl_803469A8[];                                        // 0x803469A8
extern f32 lbl_803469B8[];                                        // 0x803469B8
extern f32 lbl_80346A48[];                                        // 0x80346A48

}

extern "C++" u8 gWorldState[];                                    // 0x803E6D00

typedef void (*VCallFn)(void*, s32);
typedef f32 (*VCallF)(void*);

extern "C" {

// 0x8003C478
// Six pairs of objects: each is tinted lbl_803475C0 when within 128 units (xy) of the
// reference object at +0x924, otherwise white; then its virtual slot 0x2C is called with 0x20.
void TomatoSlap_UpdateHighlights(u8* arg0) {
    u8* ref = *(u8**)(arg0 + 0x924);
    f32 rx = *(f32*)(ref + 0x68);
    f32 ry = *(f32*)(ref + 0x6C);
    for (s32 i = 0; i < 6; i++) {
        for (s32 k = 0; k < 2; k++) {
            u8* o = *(u8**)(arg0 + (k == 0 ? 0x22C : 0x27C) + i * 4);
            f32 dx = rx - *(f32*)(o + 0x68);
            f32 dy = ry - *(f32*)(o + 0x6C);
            if (0.0f * 0.0f + (dx * dx + dy * dy) <= 16384.0f) {
                *(f32*)(o + 0x80) = lbl_803475C0[0];
                *(f32*)(o + 0x84) = lbl_803475C0[1];
                *(f32*)(o + 0x88) = lbl_803475C0[2];
                *(f32*)(o + 0x8C) = lbl_803475C0[3];
            } else {
                *(f32*)(o + 0x80) = 255.0f;
                *(f32*)(o + 0x84) = 255.0f;
                *(f32*)(o + 0x88) = 255.0f;
                *(f32*)(o + 0x8C) = 255.0f;
            }
            o = *(u8**)(arg0 + (k == 0 ? 0x22C : 0x27C) + i * 4);
            (*(VCallFn*)(*(u8**)(o + 0x138) + 0x2C))(o, 0x20);
        }
    }
}

// 0x80065974
// Orients the object (entity at +0x4) along the direction vector at +0x1AC..+0x1B4 projected
// onto the xy plane, building an up vector as direction x (0,0,1) (or the current forward if the
// direction is degenerate), then applies it with fn_801458B0 and sets the dirty flags.
void Projectile_OrientToVelocity(u8* arg0) {
    if (*(s32*)(arg0 + 0x254) == 0) return;

    f32 dx = *(f32*)(arg0 + 0x1AC);
    f32 dy = *(f32*)(arg0 + 0x1B0);
    f32 dz = *(f32*)(arg0 + 0x1B4);
    if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f && dz <= 0.0001f &&
        dz >= -0.0001f)
        return;

    f32 n[3];  // normalized direction
    f32 sum = dz * dz + (dx * dx + dy * dy);
    if (sum == 0.0f) {
        n[0] = n[1] = n[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(sum);
        n[0] = dx * inv;
        n[1] = dy * inv;
        n[2] = dz * inv;
    }

    f32 flat[3] = {n[0], n[1], 0.0f};
    f32 up[3];
    if (flat[0] <= 0.0001f && flat[0] >= -0.0001f && flat[1] <= 0.0001f && flat[1] >= -0.0001f &&
        flat[2] <= 0.0001f && flat[2] >= -0.0001f) {
        Vec3 fwd;
        QuatGetForward(&fwd, (const Quat*)(*(u8**)(arg0 + 0x4) + 0xC));
        up[0] = fwd.x;
        up[1] = fwd.y;
        up[2] = fwd.z;
    } else {
        f32 s2 = flat[2] * flat[2] + (flat[0] * flat[0] + flat[1] * flat[1]);
        f32 d[3];
        if (s2 == 0.0f) {
            d[0] = d[1] = d[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(s2);
            d[0] = flat[0] * inv;
            d[1] = flat[1] * inv;
            d[2] = flat[2] * inv;
        }
        // up = d x (0,0,1)
        up[0] = d[1] * 1.0f - d[2] * 0.0f;
        up[1] = d[2] * 0.0f - d[0] * 1.0f;
        up[2] = d[0] * 0.0f - d[1] * 0.0f;
    }
    f32 c[3];  // up x n
    c[0] = up[1] * n[2] - up[2] * n[1];
    c[1] = up[2] * n[0] - up[0] * n[2];
    c[2] = up[0] * n[1] - up[1] * n[0];
    fn_801458B0((f32*)(*(u8**)(arg0 + 0x4) + 0xC), n, c);
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
}

// 0x8007E0DC
// Aim-minigame setup: places the target entity (arg0+0x29C) at a world-state record xy
// position offset by the (cos/sin-blended) aim vector times a scale, flags it dirty, then runs
// AimMinigame_Update.
void BrainToss_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    BrainToss_BroadcastEvent(arg0, 0xCA90298Eu);
    f32 f324 = *(f32*)(arg0 + 0x324);
    ExperimentHudSetCountdown(arg0, (s32)f324, f324 <= 10.0f);
    f32 scale = lbl_803464E4[1] * *(f32*)(arg0 + 0xB4);
    f32 c = cosf(0.0f);
    f32 ax = *(f32*)(arg0 + 0x9C);
    f32 ay = *(f32*)(arg0 + 0xA0);
    f32 s = sinf(0.0f);
    f32 bx = *(f32*)(arg0 + 0x90);
    f32 by = *(f32*)(arg0 + 0x94);
    f32 vx = bx * s + ax * c;
    f32 vy = by * s + ay * c;

    // find the world-state record with hash 0xAAE1A370
    u8* ws = *(u8**)gWorldState;
    u32 count = *(u32*)(ws + 0x24);
    s32 idx = -1;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(*(u8**)(ws + 0x28) + i * 0x20) == 0xAAE1A370u) {
            idx = (s32)i;
            break;
        }
    }
    u8* rec;
    if (idx >= 0 && idx < *(s32*)(ws + 0x24)) rec = *(u8**)(ws + 0x28) + idx * 0x20;
    else rec = 0;

    u8* tgt = *(u8**)(arg0 + 0x29C);
    u8* ent = *(u8**)(tgt + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(rec + 0x8) - vx * scale;
    *(f32*)(ent + 0x4) = *(f32*)(rec + 0xC) - vy * scale;
    *(f32*)(ent + 0x8) = 0.0f;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    AimMinigame_Update(arg0);
}

// 0x80087BFC
// Per-frame update of the countdown at +0x47C: at 0.5s left stops the sound, at 0 signals the
// game flow (win/lose compared against the ray-scene difficulty table), eases the drift value
// at +0x484 toward its per-difficulty limit, then runs the sub-updates.
void fn_80087BFC(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x47C) - dt;
    *(f32*)(arg0 + 0x47C) = t;
    *(f32*)(arg0 + 0x480) = *(f32*)(arg0 + 0x480) + dt;
    if (t <= 0.5f && *(s32*)(*(u8**)(arg0 + 0x354) + 0x35C) != 0) {
        fn_8008C8E4(*(u8**)(arg0 + 0x354), 0);
        fn_80089B30(arg0);
    }
    if (*(f32*)(arg0 + 0x47C) <= 0.0f) {
        s32 r = RaySceneTest(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        if ((*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) >= lbl_803469B8[r])
            GameFlowSignal(-0x39F737BE, 0, 0);
        else
            GameFlowSignal(0x117741C3, 0, 0);
    }
    if ((*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) <= 0.0f) GameFlowSignal(0x117741C3, 0, 0);
    if (*(f32*)(arg0 + 0x47C) > 10.0f || (*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) < 100.0f) {
        s32 r = RaySceneTest(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        *(f32*)(arg0 + 0x484) = *(f32*)(arg0 + 0x484) - dt * lbl_80346A48[r];
        r = RaySceneTest(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        f32 lim = lbl_803469A8[r];
        f32 cur = *(f32*)(arg0 + 0x484);
        f32 res;
        if (lim > 0.0f) {
            if (cur < 0.0f) res = 0.0f;
            else res = (cur > lim) ? lim : cur;
        } else {
            if (cur < lim) res = lim;
            else res = (cur > 0.0f) ? 0.0f : cur;
        }
        *(f32*)(arg0 + 0x484) = res;
    }
    *(s32*)(arg0 + 0x90) = 0;
    fn_80088004(arg0, dt);
    fn_8008853C(arg0, dt);
    fn_80088BC0(arg0, dt);
    f32 left = *(f32*)(arg0 + 0x47C);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(left), left < 10.0f);
}

}  // extern "C"
