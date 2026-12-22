// Drafted functions (round 444): sphere sweep test vs. objects, follow-the-target movement,
// closest point on a triangle, free-look camera stick control.
#include "engine/math.h"

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
Vec3  QuatGetAxisY(const Quat* q);
void  QuatGetForward(Vec3* out, const Quat* q);              // 0x801454CC

void  StickRead(s32 channel, f32* x, f32* y);                // 0x80147704

u8*   Experiment_ApplyLevelCamera(void);                                     // 0x80073454 (camera/frustum block; planes at +0xC0)

f32   AngleShortestDelta(f32 a, f32 b);                             // 0x800DB844
void  FollowCamera_SetState(u8* p, s32 mode);                          // 0x800E03F0
void  FollowCamera_AvoidScenery(u8* p);                                    // 0x800E084C
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);  // 0x80146180
f32   ApproachValueScaled(f32 cur, f32 target, f32 lo, f32 hi, f32 range);   // 0x801F5E94
void  ApproachPointScaled(f32* out, const f32* cur, const f32* target, f32 lo, f32 hi, f32 range);   // 0x801F5F28
f64   fn_8033F1F4(f64 x);                                    // 0x8033F1F4 (MSL acos)
f64   fn_8033F1F8(f64 x);                                    // 0x8033F1F8 (MSL asin)

extern u8  gGame[];          // 0x803B53A0
extern u8  gScriptCtx[];   // 0x803C4298 (+0x38: pad channel)
extern f32 gCameraCollisionRadius;     // 0x805FB194
}
extern "C++" f32 GetSign10(u8* p);       // 0x80013F70
extern "C++" f32 GetSignFlip11(u8* p);   // 0x80013F54
extern "C++" void* gEventMgr;   // 0x805FB6C8

extern "C" {

}   // extern "C"

// Marks the object's transform changed (four flag ORs in the original).
static void MarkMoved(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

static Vec3 NormalizeOrZero(f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    if (len2 == 0.0f) return Vec3{ 0.0f, 0.0f, 0.0f };
    f32 inv = 1.0f / sqrtf(len2);   // original: frsqrte with two Newton steps
    return Vec3{ x * inv, y * inv, z * inv };
}

// Angle between two vectors as a fraction of a half turn (acos * 2/pi); 0 if either is zero.
static f32 AngleFrac(const Vec3& a, const Vec3& b) {
    f32 la2 = a.z * a.z + (a.x * a.x + a.y * a.y);
    f32 la = (la2 <= 0.0f) ? 0.0f : sqrtf(la2);
    f32 lb2 = b.z * b.z + (b.x * b.x + b.y * b.y);
    f32 lb = (lb2 <= 0.0f) ? 0.0f : sqrtf(lb2);
    f32 den = la * lb;
    if (den <= 0.0f) return 0.0f;
    f32 c = (a.z * b.z + (a.x * b.x + a.y * b.y)) / den;
    if (c < -1.0f) c = -1.0f; else if (c > 1.0f) c = 1.0f;
    return 0.63661975f * (f32)fn_8033F1F4((f64)c);
}

extern "C" {

// 0x800C60C0
// Moves the object's transform (arg0+4) toward a target point. Mode 0: sends an event once the
// position is inside all six camera planes' complement test. Mode 2: steps along the object's
// Y axis, turning its orientation toward the target; arrives (mode 3) within one step.
void Stitching_Bug_UpdateMove(u8* arg0, f32 dt) {
    if (dt == 0.0f) return;
    s32 mode = *(s32*)(arg0 + 0x268);
    if (mode == 0) {
        u8* t = *(u8**)(arg0 + 4);
        f32 px = *(f32*)(t + 0);
        f32 py = *(f32*)(t + 4);
        f32 pz = *(f32*)(t + 8);
        const u8* plane = Experiment_ApplyLevelCamera() + 0xc0;
        for (s32 i = 0; i < 6; i++, plane += 0x10) {
            f32 d = pz * *(f32*)(plane + 8) + (px * *(f32*)(plane + 0) + py * *(f32*)(plane + 4));
            if (d > *(f32*)(plane + 0xc)) return;
        }
        EventSend(gEventMgr, arg0, NULL, 0x2FA77194u, 0, 0, 0, 0);
    } else if (mode == 2) {
        u8* t = *(u8**)(arg0 + 4);
        f32 speed = *(f32*)(arg0 + 0x264);
        f32 step = speed * dt;
        f32 dx = *(f32*)(arg0 + 0x26c) - *(f32*)(t + 0);
        f32 dy = *(f32*)(arg0 + 0x270) - *(f32*)(t + 4);
        f32 dz = *(f32*)(arg0 + 0x274) - *(f32*)(t + 8);
        if (dz * dz + (dx * dx + dy * dy) < step * step) {
            // Within one step: snap to the target and report arrival.
            *(f32*)(t + 0) = *(f32*)(arg0 + 0x26c);
            *(f32*)(t + 4) = *(f32*)(arg0 + 0x270);
            *(f32*)(t + 8) = *(f32*)(arg0 + 0x274);
            MarkMoved(*(u8**)(arg0 + 4));
            EventSend(gEventMgr, arg0, NULL, 0x0453A5B1u, 0, 0, 0, 0);
            *(s32*)(arg0 + 0x268) = 3;
            return;
        }
        Quat q;
        q.x = *(f32*)(t + 0xc);
        q.y = *(f32*)(t + 0x10);
        q.z = *(f32*)(t + 0x14);
        q.w = *(f32*)(t + 0x18);
        Vec3 axis = QuatGetAxisY(&q);
        Vec3 n = NormalizeOrZero(axis.x, axis.y, axis.z);
        f32 mx = n.x * speed * dt;
        f32 my = n.y * speed * dt;
        f32 mz = n.z * speed * dt;
        (void)my;   // Y keeps the value from +0xCC
        u8* t2 = *(u8**)(arg0 + 4);
        *(f32*)(t2 + 0) = *(f32*)(t2 + 0) + mx;
        *(f32*)(t2 + 4) = *(f32*)(arg0 + 0xcc);
        *(f32*)(t2 + 8) = *(f32*)(t2 + 8) + mz;
        MarkMoved(*(u8**)(arg0 + 4));
        Vec3 dir = NormalizeOrZero(dx, dy, dz);
        // Angle between the facing axis and the direction to the target, limited per step.
        f32 ang = AngleFrac(n, dir);
        if (ang > -0.0001f && ang < 0.0001f) return;
        Vec3 fwd;
        QuatGetForward(&fwd, &q);
        f32 side = AngleFrac(fwd, dir);
        f32 lim = (f32)(4.000000096857548 * (f64)dt);
        f32 turn;
        if (lim > 0.0f) {
            turn = (ang < 0.0f) ? 0.0f : (ang > lim ? lim : ang);
        } else {
            turn = (ang < lim) ? lim : (ang > 0.0f ? 0.0f : ang);
        }
        if (side >= 1.0f) turn *= -1.0f;
        Vec3 up = { 0.0f, 1.0f, 0.0f };
        fn_80146180(&q, &up, turn);
        u8* t3 = *(u8**)(arg0 + 4);
        *(f32*)(t3 + 0xc) = q.x;
        *(f32*)(t3 + 0x10) = q.y;
        *(f32*)(t3 + 0x14) = q.z;
        *(f32*)(t3 + 0x18) = q.w;
        MarkMoved(*(u8**)(arg0 + 4));
    }
}

}   // extern "C"

// Clamps to +-2pi, wraps into +-pi, clamps to +-pi.
static f32 WrapAngle(f32 a) {
    if (a < -6.2831855f) a = -6.2831855f; else if (a > 6.2831855f) a = 6.2831855f;
    if (a < -3.1415927f) a += 6.2831855f;
    else if (a > 3.1415927f) a -= 6.2831855f;
    if (a < -3.1415927f) a = -3.1415927f; else if (a > 3.1415927f) a = 3.1415927f;
    return a;
}

// Limits the shortest-angle step toward `to` to maxStep.
static f32 LimitedStep(f32 from, f32 to, f32 maxStep) {
    f32 d = AngleShortestDelta(from, to);
    if (fabsf(d) > maxStep) d *= maxStep / fabsf(d);
    return d;
}

extern "C" {

// 0x800E0C70
// Free-look camera update: either eases the yaw (+0x4C/+0x58) to the target yaw, or reads the
// stick and steers yaw/pitch (+0x5C/+0x64/+0x68); then derives the look vector (+0xC, +0x98).
void fn_800E0C70(u8* arg0, f32 dt) {
    if (*(u8*)(arg0 + 0x60) != 0) {
        f32 step = AngleShortestDelta(*(f32*)(arg0 + 0x58), *(f32*)(arg0 + 0x5c));
        f32 lim = 5.0f * dt;
        if (fabsf(step) > lim) {
            step *= lim / fabsf(step);
        } else if (fabsf(AngleShortestDelta(*(f32*)(arg0 + 0x4c), *(f32*)(arg0 + 0x5c))) < 0.017453292f) {
            *(u8*)(arg0 + 0x60) = 0;
            FollowCamera_SetState(arg0, 0);
        }
        f32 v = *(f32*)(arg0 + 0x58) + step;
        *(f32*)(arg0 + 0x58) = v;
        v = WrapAngle(v);
        *(f32*)(arg0 + 0x58) = v;
        *(f32*)(arg0 + 0x4c) = v;
    } else {
        f32 sx, sy;
        StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xe, &sx, &sy);
        sx = (sx < 0.0f) ? -(sx * sx) : sx * sx;
        sy = (sy < 0.0f) ? -(sy * sy) : sy * sy;
        f32 ix = sx, iy = sy, iz = 0.0f;
        f32 l2 = (0.0f * 0.0f) + (ix * ix + iy * iy);
        if (l2 > 1.0f) {
            f32 inv = 1.0f / sqrtf(l2);   // original: frsqrte with two Newton steps
            ix *= inv; iy *= inv; iz *= inv;
        }
        f32 s10 = ix * GetSign10(gGame + 0xc448);
        f32 tx = 3.0f * s10;
        f32 ty = 3.0f * (-iy * GetSignFlip11(gGame + 0xc448));
        f32 target[3] = { tx, ty, 0.0f };
        f32 cx = *(f32*)(arg0 + 0xa4);
        f32 cy = *(f32*)(arg0 + 0xa8);
        f32 cz = *(f32*)(arg0 + 0xac);
        bool fast = false;
        if (cz * cz + (cx * cx + cy * cy) > tx * tx + ty * ty + 0.0f * 0.0f) fast = true;
        else if (cz * 0.0f + (cx * tx + cy * ty) < 0.0f) fast = true;
        f32 cur[3] = { cx, cy, cz };
        f32 out[3];
        if (fast) ApproachPointScaled(out, cur, target, 8.0f * dt, 20.0f * dt, 0.5f);
        else      ApproachPointScaled(out, cur, target, 2.5f * dt, 5.0f * dt, 0.5f);
        *(f32*)(arg0 + 0xa4) = out[0];
        *(f32*)(arg0 + 0xa8) = out[1];
        *(f32*)(arg0 + 0xac) = out[2];

        f32 v = *(f32*)(arg0 + 0x5c) + dt * *(f32*)(arg0 + 0xa4);
        *(f32*)(arg0 + 0x5c) = v;
        *(f32*)(arg0 + 0x5c) = WrapAngle(v);

        f32 pitch = *(f32*)(arg0 + 0x64) + dt * *(f32*)(arg0 + 0xa8);
        *(f32*)(arg0 + 0x64) = pitch;
        if (pitch < -1.0471976f) pitch = -1.0471976f; else if (pitch > 1.0471976f) pitch = 1.0471976f;
        *(f32*)(arg0 + 0x64) = pitch;

        v = *(f32*)(arg0 + 0x5c) + *(f32*)(arg0 + 0x50) * dt;
        *(f32*)(arg0 + 0x5c) = v;
        *(f32*)(arg0 + 0x5c) = WrapAngle(v);

        f32 yaw = *(f32*)(arg0 + 0x4c) + LimitedStep(*(f32*)(arg0 + 0x4c), *(f32*)(arg0 + 0x5c), 5.0f * dt);
        *(f32*)(arg0 + 0x4c) = yaw;
        *(f32*)(arg0 + 0x4c) = WrapAngle(yaw);

        s32 m = *(s32*)(arg0 + 0x54);
        bool decay = false;
        if (m == 0) decay = true;
        else if (m == 1 && *(f32*)(arg0 + 0x50) < 0.0f) decay = true;
        else if (m == 2 && *(f32*)(arg0 + 0x50) > 0.0f) decay = true;
        if (decay) {
            f32 lim = 30.0f * dt;
            *(f32*)(arg0 + 0x50) = ApproachValueScaled(*(f32*)(arg0 + 0x50), 0.0f, 0.5f * lim, lim, 2.0f);
        } else {
            f32 r = *(f32*)(arg0 + 0x50);
            if (r < -2.0f) r = -2.0f; else if (r > 2.0f) r = 2.0f;
            *(f32*)(arg0 + 0x50) = r;
        }

        f32 p = *(f32*)(arg0 + 0x68) + LimitedStep(*(f32*)(arg0 + 0x68), *(f32*)(arg0 + 0x64), 5.0f * dt);
        *(f32*)(arg0 + 0x68) = p;
        *(f32*)(arg0 + 0x68) = WrapAngle(p);
    }

    f32 s = sinf(*(f32*)(arg0 + 0x4c));
    f32 c = cosf(*(f32*)(arg0 + 0x4c));
    f32 vx = c, vy = s, vz = 0.0f;
    f32 lookDot = 0.0f * *(f32*)(arg0 + 0xc0) + (c * *(f32*)(arg0 + 0xb8) + s * *(f32*)(arg0 + 0xbc));
    f32 elev = *(f32*)(arg0 + 0x68) + 0.6f * (f32)fn_8033F1F8((f64)lookDot);
    f32 ce = cosf(elev);
    vx *= ce; vy *= ce; vz *= ce;
    f32 r = *(f32*)(arg0 + 0x70);
    vx *= r;
    vy *= r;
    vz = -sinf(elev) * r;
    Vec3 n = NormalizeOrZero(vx, vy, vz);
    *(f32*)(arg0 + 0xc) = *(f32*)(arg0 + 0x24) - vx;
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x28) - vy;
    *(f32*)(arg0 + 0x14) = *(f32*)(arg0 + 0x2c) - vz;
    *(f32*)(arg0 + 0x98) = n.x;
    *(f32*)(arg0 + 0x9c) = n.y;
    *(f32*)(arg0 + 0xa0) = n.z;
    FollowCamera_AvoidScenery(arg0);
}

}   // extern "C"
