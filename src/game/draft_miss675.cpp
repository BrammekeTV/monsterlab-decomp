// Drafted functions (round 675): free-look camera update, lab part list builder, UI text/element
// updates (0x8019CF58, 0x801A05E4), collision dispatcher by shape type, recorded-path peak scan.
#include "engine/math.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   BufferFree(void* p);                                                 // 0x801D4980

void   StickRead(s32 channel, f32* x, f32* y);                              // 0x80147704

void   fn_801458B0(f32* quat, f32* a, f32* b);                              // 0x801458B0
u8*    fn_801483BC(s32 idx);                                                // 0x801483BC

void   ThrowRecognizer_FindPeak(u8* ring, u8* out);                                      // 0x801F76D4 (ring scan, fills 0x1C-byte result)
void*  MemAllocDefault(u32 size);                                           // 0x801D4650

void   Vec3Copy(Vec3* out, const Vec3* v);                                  // 0x80052640
void   Vec3Assign(Vec3* out, const Vec3* v);                                // 0x80053354
void   Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);                    // 0x80053370
f32    Vec3LengthSqOf(const Vec3* v);                                       // 0x80054A90
void   fn_80052638(void);                                                // 0x80052638 (empty leaf)
u8*    fn_801ADF4C(u8* a3);                                                 // 0x801ADF4C
u8*    fn_801ADF54(u8* a3);                                                 // 0x801ADF54
u8*    fn_801ADF5C(u8* a3);                                                 // 0x801ADF5C
u8*    fn_801ADF64(u8* a3);                                                 // 0x801ADF64
s32    fn_801AD47C(u8* a, u8* b, u8* c, u8* out, s32 flag, f32 margin);     // 0x801AD47C
s32    BoxBoxPenetration(u8* a, u8* ext, u8* rot, u8* b, u8* out, s32 flag, f32 margin);   // 0x801AD6AC
s32    fn_801ADB44(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1);   // 0x801ADB44
s32    fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1);     // 0x801AE544
s32    SegmentVsAabb(u8* p0, u8* p1, u8* center, u8* half, u8* out, f32 margin);   // 0x801AE9AC
s32    SegmentVsObb(u8* a, u8* b, u8* c, u8* h, u8* m, u8* out, f32 margin); // 0x801AEE84
s32    fn_801AF770(u8* c, u8* a, u8* b, u8* out, f32 r0, f32 r1); // 0x801AF770 (r7 is overwritten inside)
s32    RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);   // 0x801C2C60
s32    fn_801C3170(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);   // 0x801C3170

extern u8        gGame[];            // 0x803B53A0
extern u8        lbl_803C4298[];     // 0x803C4298 (+0x38: pad channel)

extern const char gStrNotFoundUpper[];    // 0x8035480C ("NOT FOUND")

extern f32 lbl_805FEA88;             // 0x805FEA88 (0.0)
extern f32 lbl_805FEA8C;             // 0x805FEA8C (1.0)
extern f32 lbl_805FEAA8;             // 0x805FEAA8 (-pi)
extern f32 lbl_805FEAAC;             // 0x805FEAAC (+pi)
extern f32 lbl_805FEAB0;             // 0x805FEAB0 (0.8)
extern f32 lbl_805FEAB4;             // 0x805FEAB4 (-0.5)
extern f32 lbl_805FEAB8;             // 0x805FEAB8 (0.5)
extern f32 lbl_805FEABC;             // 0x805FEABC (-0.1)
extern f32 lbl_805FEAC0;             // 0x805FEAC0 (0.1)
extern f32 lbl_805FEAC4;             // 0x805FEAC4 (180.0)
extern f32 lbl_805FEAC8;             // 0x805FEAC8 (max pitch, degrees)
extern f32 lbl_805FEACC;             // 0x805FEACC (degrees to radians)
extern f32 lbl_805FEAD0;             // 0x805FEAD0 (90.0)
extern f32 lbl_805FEAD4;             // 0x805FEAD4 (-2pi)
extern f32 lbl_805FEAD8;             // 0x805FEAD8 (+2pi)
extern f32 lbl_805FEADC;             // 0x805FEADC (25.0)
extern f32 lbl_805FEAE0;             // 0x805FEAE0 (1.5)

extern f32 lbl_806001AC;             // 0x806001AC (1.0)
extern f32 lbl_806001C0;             // 0x806001C0 (0.0)
}

extern "C++" f32 GetSign10(u8* p);   // 0x80013F70

// Wraps an angle: clamp to +-2pi, fold into +-pi, clamp again (as the camera code does inline).
static f32 WrapAngle(f32 v) {
    if (v < lbl_805FEAD4) v = lbl_805FEAD4;
    else if (v > lbl_805FEAD8) v = lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = v + lbl_805FEAD8;
    else if (v > lbl_805FEAAC) v = v - lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = lbl_805FEAA8;
    else if (v > lbl_805FEAAC) v = lbl_805FEAAC;
    return v;
}

extern "C" {

// 0x800E59C0
// Free-look camera update: the stick turns yaw (+0x98, wrapped to +-pi and limited to the range
// at +0x68..+0x74), pitch (+0x9C) is limited, the velocity at +0x8C..+0x94 is smoothed and
// rotated by the view orientation into the position at +0x80. outDir gets the view direction and
// outPos the position pulled back 0.8 along it. Returns 0 if the enable byte at +0x54 is clear.
s32 CIPanner_Update(u8* p, f32* outPos, f32* outDir, f32 dt) {
    if (*(u8*)(p + 0x54) == 0) return 0;
    f32 yawIn = lbl_805FEA88;
    f32 pitchIn = yawIn;
    f32 vel[3];                 // sp+0xAC, +0xB0, +0xB4 (never filled by the stick, stay 0)
    vel[0] = lbl_805FEA88;
    vel[1] = lbl_805FEA88;
    vel[2] = lbl_805FEA88;
    f32 sx, sy;                 // sy is read but unused
    StickRead(*(s32*)(lbl_803C4298 + 0x38) * 16 + 0xE, &sx, &sy);
    if (*(u8*)(p + 0xA4) != 0) {
        sx = (*(f32*)(p + 0x98) < *(f32*)(p + 0xA0)) ? lbl_805FEAB4 : lbl_805FEAB8;
    }
    if (sx < lbl_805FEABC || lbl_805FEAC0 < sx) {
        yawIn = sx * GetSign10(gGame + 0xC448);
    }
    f32 maxPitch = lbl_805FEAC8;
    f32 yawStep = lbl_805FEAD0 * dt;
    f32 pitchStep = dt * lbl_805FEAC4;
    yawStep = lbl_805FEACC * yawStep;
    pitchStep = lbl_805FEACC * pitchStep;
    f32 dYaw = yawStep * yawIn;
    f32 dPitch = pitchIn * pitchStep;

    // Would the new yaw leave the allowed range? Then no turning this frame.
    f32 trial = WrapAngle(*(f32*)(p + 0x98) + dYaw);
    f32 c = cosf(trial) * cosf(*(f32*)(p + 0x9C));
    f32 lo = *(f32*)(p + 0x68);
    f32 hi = *(f32*)(p + 0x74);
    s32 outOfRange = 0;
    if (hi > lo) {
        if (c < lo || c > hi) outOfRange = 1;
    } else if (hi < lo) {
        if (c > lo || c < hi) outOfRange = 1;
    } else {
        outOfRange = 1;
    }
    if (outOfRange != 0) {
        dYaw = lbl_805FEA88;
        dPitch = dYaw;
    }

    f32 oldYaw = *(f32*)(p + 0x98);
    f32 newYaw = oldYaw + dYaw;
    *(f32*)(p + 0x98) = newYaw;
    newYaw = WrapAngle(newYaw);
    *(f32*)(p + 0x98) = newYaw;
    if (*(u8*)(p + 0xA4) != 0) {
        f32 target = *(f32*)(p + 0xA0);
        if ((oldYaw > target && newYaw <= target) || (oldYaw < target && *(f32*)(p + 0x98) >= target)) {
            *(f32*)(p + 0x98) = *(f32*)(p + 0xA0);
        }
    }

    f32 pitch = *(f32*)(p + 0x9C) + dPitch;
    f32 pitchMax = lbl_805FEACC * maxPitch;
    *(f32*)(p + 0x9C) = pitch;
    if (pitch >= pitchMax) pitch = pitchMax;
    f32 pitchMin = lbl_805FEACC * -maxPitch;
    *(f32*)(p + 0x9C) = pitch;
    if (pitch <= pitchMin) pitch = pitchMin;
    *(f32*)(p + 0x9C) = pitch;

    // Smooth the velocity toward the (scaled) stick velocity.
    f32 scale = lbl_805FEADC;
    f32 blend;
    vel[0] = vel[0] * scale;
    vel[1] = vel[1] * scale;
    vel[2] = vel[2] * scale;
    blend = lbl_805FEAE0 * dt;
    for (s32 i = 0; i < 3; i++) {
        f32 cur = *(f32*)(p + 0x8C + i * 4);
        if (fabsf(vel[i]) < fabsf(cur)) {
            *(f32*)(p + 0x8C + i * 4) = vel[i];
        } else {
            *(f32*)(p + 0x8C + i * 4) = (blend * vel[i]) + ((lbl_805FEA8C - blend) * cur);
        }
    }

    f32 s1 = sinf(*(f32*)(p + 0x98));
    f32 c1 = cosf(*(f32*)(p + 0x98));
    f32 s2 = sinf(*(f32*)(p + 0x9C));
    f32 c2 = cosf(*(f32*)(p + 0x9C));
    outDir[2] = s2;
    outDir[0] = c1 * c2;
    outDir[1] = s1 * c2;

    f32 up[3];
    up[0] = lbl_805FEA88;
    up[1] = lbl_805FEA88;
    up[2] = lbl_805FEA8C;
    f32 v[3];
    v[0] = *(f32*)(p + 0x8C) * dt;
    v[1] = *(f32*)(p + 0x90) * dt;
    v[2] = *(f32*)(p + 0x94) * dt;
    f32 q[4];
    fn_801458B0(q, outDir, up);

    // Rotate v by the quaternion q (q * v * conj(q)) and add it to the position.
    f32 zero = lbl_805FEA88;
    f32 q0 = q[0], q1 = q[1], q2 = q[2], q3 = q[3];
    f32 nq0 = -q0, nq1 = -q1, nq2 = -q2;
    f32 t6 = ((q1 * v[2]) + ((q3 * v[0]) + (q0 * zero))) - (q2 * v[1]);
    f32 t5 = (q2 * v[0]) + ((q1 * zero) + ((q3 * v[1]) - (q0 * v[2])));
    f32 t3 = (((q3 * zero) - (q0 * v[0])) - (q1 * v[1])) - (q2 * v[2]);
    f32 t4 = (q2 * zero) + (((q3 * v[2]) + (q0 * v[1])) - (q1 * v[0]));
    f32 rx = ((t5 * nq2) + ((t3 * nq0) + (t6 * q3))) - (t4 * nq1);
    f32 ry = (t4 * nq0) + ((t5 * q3) + ((t3 * nq1) - (t6 * nq2)));
    f32 rz = (t4 * q3) + (((t3 * nq2) + (t6 * nq1)) - (t5 * nq0));
    f32 px = *(f32*)(p + 0x80) + rx;
    f32 py = *(f32*)(p + 0x84) + ry;
    f32 pz = *(f32*)(p + 0x88) + rz;
    *(f32*)(p + 0x84) = py;
    *(f32*)(p + 0x80) = px;
    *(f32*)(p + 0x88) = pz;

    f32 back = lbl_805FEAB0;
    outPos[0] = px - (outDir[0] * back);
    outPos[1] = py - (outDir[1] * back);
    outPos[2] = pz - (outDir[2] * back);
    return 1;
}

// 0x801AE608
// Collision dispatch by the shape type at b+0xC (0..7): picks the swept-sphere / box / capsule
// test for sphere a (centre +0x14 to +0x20, radius +0x3C) against shape b. `outside` is set when
// a's travel segment is longer than its radius. Types 1 and 2 (and anything above 7) report no
// hit. alt replaces out when e is zero.
s32 CollisionPrimitive_Sphere_CollideSwept(u8* a, u8* alt, u8* b, u8* out, s32 flag, u8* d, s32 e) {
    Vec3 seg;
    Vec3Sub(&seg, (Vec3*)(a + 0x14), (Vec3*)(a + 0x20));
    s32 outside = 0;
    f32 r = *(f32*)(a + 0x3C);
    if (Vec3LengthSqOf(&seg) > r * r) outside = 1;
    switch (*(u32*)(b + 0xC)) {
    case 0: {
        if (outside != 0) {
            if (e == 0) out = alt;
            Vec3 cA14, cA20, cB14;
            Vec3Assign(&cA14, (Vec3*)(a + 0x14));
            Vec3Assign(&cA20, (Vec3*)(a + 0x20));
            Vec3Assign(&cB14, (Vec3*)(b + 0x14));
            return fn_801AF770((u8*)&cB14, (u8*)&cA20, (u8*)&cA14, out, *(f32*)(b + 0x3C), *(f32*)(a + 0x3C));
        }
        return fn_801ADB44(b + 0x14, a + 0x14, (e != 0) ? out : alt, flag, d, *(f32*)(b + 0x3C), *(f32*)(a + 0x3C));
    }
    case 3:
        return fn_801AE544(a + 0x14, b + 0x14, b + 0x40, *(f32*)(a + 0x3C), *(f32*)(b + 0x3C));
    case 4: {
        if (outside != 0) {
            if (e == 0) out = alt;
            Vec3 cB3C, cB14, cA14, cA20;
            Vec3Assign(&cB3C, (Vec3*)(b + 0x3C));
            Vec3Assign(&cB14, (Vec3*)(b + 0x14));
            Vec3Assign(&cA14, (Vec3*)(a + 0x14));
            Vec3Assign(&cA20, (Vec3*)(a + 0x20));
            // The asm also passes r8 = flag; SegmentVsAabb does not read it.
            return SegmentVsAabb((u8*)&cA20, (u8*)&cA14, (u8*)&cB14, (u8*)&cB3C, out, *(f32*)(a + 0x3C));
        }
        if (e == 0) out = alt;
        Vec3 cB3C;
        Vec3Assign(&cB3C, (Vec3*)(b + 0x3C));
        return fn_801AD47C(b + 0x14, (u8*)&cB3C, a + 0x14, out, flag, *(f32*)(a + 0x3C));
    }
    case 5: {
        Vec3 pos[2];
        s32 n;
        f32 dist[2];
        fn_80052638();
        fn_80052638();
        u8* c = fn_801ADF54(b);
        u8* bb = fn_801ADF4C(b);
        if (RayVsSphere(*(f32*)(a + 0x3C), a + 0x14, bb, c, &n, (f32*)pos, dist) != 0) {
            if (n > 0) {
                Vec3Copy((Vec3*)out, &pos[0]);
                *(f32*)(out + 0x18) = dist[0];
            }
            return 1;
        }
        return 0;
    }
    case 6: {
        Vec3 pos[2];
        s32 n;
        f32 dist[2];
        fn_80052638();
        fn_80052638();
        u8* c = fn_801ADF64(b);
        u8* bb = fn_801ADF5C(b);
        if (fn_801C3170(*(f32*)(a + 0x3C), a + 0x14, bb, c, &n, (f32*)pos, dist) != 0) {
            if (n > 0) {
                Vec3Copy((Vec3*)out, &pos[0]);
                *(f32*)(out + 0x18) = dist[0];
            }
            return 1;
        }
        return 0;
    }
    case 7: {
        if (outside != 0) {
            if (e == 0) out = alt;
            Vec3 cB6C, cA14, cA20;
            Vec3Assign(&cB6C, (Vec3*)(b + 0x6C));
            Vec3Assign(&cA14, (Vec3*)(a + 0x14));
            Vec3Assign(&cA20, (Vec3*)(a + 0x20));
            // The asm also passes r9 = flag; SegmentVsObb does not read it.
            return SegmentVsObb((u8*)&cA20, (u8*)&cA14, b + 0x14, (u8*)&cB6C, b + 0x3C, out, *(f32*)(a + 0x3C));
        }
        if (e == 0) out = alt;
        Vec3 cB6C;
        Vec3Assign(&cB6C, (Vec3*)(b + 0x6C));
        return BoxBoxPenetration(b + 0x14, (u8*)&cB6C, b + 0x3C, a + 0x14, out, flag, *(f32*)(a + 0x3C));
    }
    default:
        return 0;
    }
}

// Result of ThrowRecognizer_FindPeak (peak scan over a ring of floats), 0x1C bytes.
struct RingScan {
    s32 i0;
    f32 f4;
    s32 i8;
    s32 iC;
    f32 f10;
    s32 i14;
    f32 f18;
};

// Fetches the track point `idx` (stride 0x84, ring of capacity +0xC starting at +0x10) into v[5]
// (x, y, z, w, extra): fields +0xC..+0x1C normally, +0x68..+0x78 when the mode at +0x98 is set.
static void TrackPoint(u8* q, s32 idx, s32 mode, f32* v, u8** recOut) {
    s32 cap = *(s32*)(q + 0xC);
    u8* rec = *(u8**)(q + 0x4) + (((*(s32*)(q + 0x10) + idx) % cap) * 0x84);
    if (mode == 0) {
        v[0] = *(f32*)(rec + 0xC);
        v[1] = *(f32*)(rec + 0x10);
        v[2] = *(f32*)(rec + 0x14);
        v[3] = *(f32*)(rec + 0x18);
        v[4] = *(f32*)(rec + 0x1C);
    } else {
        v[0] = *(f32*)(rec + 0x68);
        v[1] = *(f32*)(rec + 0x6C);
        v[2] = *(f32*)(rec + 0x70);
        v[3] = *(f32*)(rec + 0x74);
        v[4] = *(f32*)(rec + 0x78);
    }
    if (recOut != NULL) *recOut = rec;
}

// 0x801F79E4
// Scans the recorded track (newest to oldest). While recording (+0xF8) it appends height (v[2])
// and v[1] to two sample rings (+0xFC / +0x110) until the height drops below the limit at +0xB0;
// once recording stopped it classifies the peaks into bucket indices and sets +0x90 / +0xA8 from
// their weighted sum. Otherwise it looks for a downward crossing and starts a new recording
// (re-creating the sample rings), pre-filling them from the next 99 points.
void ThrowRecognizer_Recognize(u8* p) {
    u8* q = fn_801483BC(*(s32*)(p + 0x4));
    for (s32 i = *(s32*)(q + 0x14) - 1; i >= 0; i--) {
        f32 cur[5];
        u8* curRec;
        TrackPoint(q, i, *(s32*)(p + 0x98), cur, &curRec);
        if (*(u8*)(p + 0xF8) != 0) {
            f32 h = cur[2];
            if (h >= *(f32*)(p + 0xB0)) {
                s32 pushed;
                s32 n = *(s32*)(p + 0x100);
                if (n >= *(s32*)(p + 0xFC)) {
                    pushed = 0;
                } else {
                    pushed = 1;
                    *(f32*)(*(u8**)(p + 0x10C) + (*(s32*)(p + 0x104) + n) * 4) = h;
                    *(s32*)(p + 0x100) = *(s32*)(p + 0x100) + 1;
                }
                if (pushed == 0) *(u8*)(p + 0xF8) = 0;
                s32 n2 = *(s32*)(p + 0x11C) + 1;
                s32 cap2 = *(s32*)(p + 0x118);
                *(s32*)(p + 0x11C) = n2;
                if (n2 < cap2) *(f32*)(*(u8**)(p + 0x120) + (cap2 - n2) * 4) = cur[1];
            } else {
                *(u8*)(p + 0xF8) = 0;
            }
            if (*(u8*)(p + 0xF8) != 0) continue;

            RingScan s1, s2;
            ThrowRecognizer_FindPeak(p + 0xFC, (u8*)&s1);
            ThrowRecognizer_FindPeak(p + 0x110, (u8*)&s2);
            s32 bucketF;
            if (s1.f4 >= *(f32*)(p + 0xDC)) bucketF = 3;
            else if (s1.f4 >= *(f32*)(p + 0xD8)) bucketF = 2;
            else if (s1.f4 >= *(f32*)(p + 0xD4)) bucketF = 1;
            else bucketF = 0;
            s32 bucketC;
            if (s1.i8 >= *(s32*)(p + 0xE8)) bucketC = 3;
            else if (s1.i8 >= *(s32*)(p + 0xE4)) bucketC = 2;
            else if (s1.i8 >= *(s32*)(p + 0xE0)) bucketC = 1;
            else bucketC = 0;
            s32 bucketD;
            if (s1.i0 >= *(s32*)(p + 0xD0)) bucketD = 3;
            else if (s1.i0 >= *(s32*)(p + 0xCC)) bucketD = 2;
            else if (s1.i0 >= *(s32*)(p + 0xC8)) bucketD = 1;
            else bucketD = 0;
            f32 negPeak = -s2.f18;
            s32 bucketE;
            if (negPeak >= *(f32*)(p + 0xF4)) bucketE = 3;
            else if (negPeak >= *(f32*)(p + 0xF0)) bucketE = 2;
            else if (negPeak >= *(f32*)(p + 0xEC)) bucketE = 1;
            else bucketE = 0;
            f32 sum = ((f32)bucketF * *(f32*)(p + 0xBC)) + ((f32)bucketC * *(f32*)(p + 0xC0));
            sum = ((f32)bucketD * *(f32*)(p + 0xB8)) + sum;
            sum = ((f32)bucketE * *(f32*)(p + 0xC4)) + sum;
            s32 score = (s32)lrintf(sum);
            if (score != 0) {
                *(u8*)(p + 0x90) = 1;
                *(s32*)(p + 0xA8) = score - 1;
            }
        } else {
            f32 nxt[5];
            TrackPoint(q, i + 1, *(s32*)(p + 0x98), nxt, NULL);
            f32 zero = lbl_806001C0;
            f32 one = lbl_806001AC;
            f32 dn = (zero * nxt[2]) + ((zero * nxt[0]) + (one * nxt[1]));
            f32 dc = (zero * cur[2]) + ((zero * cur[0]) + (one * cur[1]));
            s32 dir;
            if (dn > zero && dc <= zero) dir = -1;
            else if (dn < zero && dc >= zero) dir = 1;
            else dir = 0;
            if (dir != -1) continue;

            f32 prevH = cur[2];
            if (!(prevH >= *(f32*)(p + 0xAC))) continue;
            if (*(u8*)(p + 0xB4) != 0 && !(*(f32*)(curRec + 0x58) < zero)) continue;

            // (Re)create the two sample rings: 200 heights (+0xFC, buffer +0x10C) and 4 values.
            if (*(void**)(p + 0x10C) != NULL) {
                if (*(s32*)(p + 0xFC) + *(s32*)(p + 0x104) != 0x190) {
                    BufferFree(*(void**)(p + 0x10C));
                    *(void**)(p + 0x10C) = NULL;
                    *(s32*)(p + 0xFC) = 0;
                    *(s32*)(p + 0x100) = 0;
                    *(s32*)(p + 0x104) = 0;
                    *(s32*)(p + 0x108) = 0;
                }
            }
            *(s32*)(p + 0xFC) = 0xC8;
            *(s32*)(p + 0x100) = 0;
            *(s32*)(p + 0x104) = 0xC8;
            *(s32*)(p + 0x108) = 0;
            if (*(void**)(p + 0x10C) == NULL) *(void**)(p + 0x10C) = MemAllocDefault(0x640);
            if (*(void**)(p + 0x120) != NULL) {
                if (*(s32*)(p + 0x110) + *(s32*)(p + 0x118) != 8) {
                    BufferFree(*(void**)(p + 0x120));
                    *(void**)(p + 0x120) = NULL;
                    *(s32*)(p + 0x110) = 0;
                    *(s32*)(p + 0x114) = 0;
                    *(s32*)(p + 0x118) = 0;
                    *(s32*)(p + 0x11C) = 0;
                }
            }
            *(s32*)(p + 0x110) = 4;
            *(s32*)(p + 0x114) = 0;
            *(s32*)(p + 0x118) = 4;
            *(s32*)(p + 0x11C) = 0;
            if (*(void**)(p + 0x120) == NULL) *(void**)(p + 0x120) = MemAllocDefault(0x20);

            // Pre-fill from the following points while the height keeps falling.
            for (s32 j = i + 1; j < i + 0x64; j++) {
                f32 pt[5];
                TrackPoint(q, j, *(s32*)(p + 0x98), pt, NULL);
                if (prevH >= pt[2] && pt[2] >= *(f32*)(p + 0xAC)) {
                    s32 n3 = *(s32*)(p + 0x108) + 1;
                    s32 cap3 = *(s32*)(p + 0x104);
                    *(s32*)(p + 0x108) = n3;
                    if (n3 < cap3) *(f32*)(*(u8**)(p + 0x10C) + (cap3 - n3) * 4) = pt[2];
                    s32 n4 = *(s32*)(p + 0x11C) + 1;
                    s32 cap4 = *(s32*)(p + 0x118);
                    *(s32*)(p + 0x11C) = n4;
                    if (n4 < cap4) *(f32*)(*(u8**)(p + 0x120) + (cap4 - n4) * 4) = pt[1];
                    prevH = pt[2];
                } else {
                    *(u8*)(p + 0xF8) = 1;
                    break;
                }
            }
        }
    }
}

}  // extern "C"
