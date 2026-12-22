// Small out-of-line vector/scalar helpers used by the character movement code (the original
// C++ math classes, not inlined by the compiler). Vectors are 3 floats; "scalars" are a single
// float wrapped in a struct.
// Original: 0x80052640 - 0x80058240 (auto_03_80052504_text.s)
#include <math.h>

#include "types.h"
#include "engine/math.h"

typedef f32 Scalar;

static inline f32 Rsqrt(f32 v) { return 1.0f / sqrtf(v); }

extern "C" {

// 0x80052640
void Vec3Copy(Vec3* out, const Vec3* v) { out->x = v->x; out->y = v->y; out->z = v->z; }

// 0x800531A8
void Vec3SetZero(Vec3* out) { out->x = out->y = out->z = 0.0f; }

// 0x80053224
void Vec3MulScalar(Vec3* out, const Vec3* v, const Scalar* s) {
    out->x = v->x * *s; out->y = v->y * *s; out->z = v->z * *s;
}

// 0x80053250
void ScalarSet(Scalar* out, f32 v) { *out = v; }

// 0x80053324
void Vec3Negate(Vec3* out, const Vec3* v) { out->x = -v->x; out->y = -v->y; out->z = -v->z; }

// 0x80053354
void Vec3Assign(Vec3* out, const Vec3* v) { out->x = v->x; out->y = v->y; out->z = v->z; }

// 0x80053370
void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b) {
    out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z;
}

// 0x800533B0
BOOL ScalarLess(const Scalar* a, const Scalar* b) { return *a < *b; }

// 0x800544FC
void Vec3AddTo(Vec3* v, const Vec3* d) { v->x += d->x; v->y += d->y; v->z += d->z; }

// 0x8005461C
void Vec3SubFrom(Vec3* v, const Vec3* d) { v->x -= d->x; v->y -= d->y; v->z -= d->z; }

// 0x80054828
f32 Vec3GetX(const Vec3* v) { return v->x; }
// 0x80054830
f32 Vec3GetY(const Vec3* v) { return v->y; }
// 0x80054838
f32 Vec3GetZ(const Vec3* v) { return v->z; }

// 0x800549A0
void Vec3SetZ(Vec3* v, f32 z) { v->z = z; }

// 0x800549A8
void Vec3SetUnitZ(Vec3* v) { v->x = v->y = 0.0f; v->z = 1.0f; }

// 0x800549C0
void Vec3Dot(Scalar* out, const Vec3* a, const Vec3* b) { *out = a->x * b->x + a->y * b->y + a->z * b->z; }

// 0x80054A3C
void Vec3ScaleBy(Vec3* v, const Scalar* s) { v->x *= *s; v->y *= *s; v->z *= *s; }

// 0x80054A90
f32 Vec3LengthSqOf(const Vec3* v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

// 0x80055D9C
void Vec3NormalizeTo(Vec3* out, const Vec3* v) {
    f32 sq = v->z * v->z + (v->x * v->x + v->y * v->y);
    if (sq == 0.0f) {
        out->x = out->y = out->z = 0.0f;
        return;
    }
    f32 r = Rsqrt(sq);
    out->x = v->x * r; out->y = v->y * r; out->z = v->z * r;
}

// 0x80055E2C
void ScalarZero(Scalar* out) { *out = 0.0f; }

// 0x80057128
void Vec3Length(Scalar* out, const Vec3* v) {
    f32 sq = v->z * v->z + (v->x * v->x + v->y * v->y);
    *out = sq <= 0.0f ? 0.0f : Rsqrt(sq) * sq;
}

// 0x80058214
void ScalarMul(Scalar* out, const Scalar* a, const Scalar* b) { *out = *a * *b; }

// 0x80058230
void Vec3SetX(Vec3* v, f32 x) { v->x = x; }
// 0x80058238
void Vec3SetY(Vec3* v, f32 y) { v->y = y; }

// 0x80058240
f32 FloatAbs(f32 v) { return fabsf(v); }

// 0x8005824C
// (point - origin) in the frame of the 3x3 rotation `m` (rows at +0, +0xC, +0x18).
void Vec3ToLocal(Vec3* out, const Vec3* point, const Vec3* origin, const f32 m[9]) {
    f32 dx = point->x - origin->x, dy = point->y - origin->y, dz = point->z - origin->z;
    out->x = m[2] * dz + (m[0] * dx + m[1] * dy);
    out->y = m[5] * dz + (m[3] * dx + m[4] * dy);
    out->z = m[8] * dz + (m[6] * dx + m[7] * dy);
}

// 0x80058324
// Rotate `v` by the transpose of `m` (local -> world) and normalise.
void Vec3RotateNormalized(Vec3* out, const Vec3* v, const f32 m[9]) {
    f32 x = m[6] * v->z + (m[0] * v->x + m[3] * v->y);
    f32 y = m[7] * v->z + (m[1] * v->x + m[4] * v->y);
    f32 z = m[8] * v->z + (m[2] * v->x + m[5] * v->y);
    out->x = x; out->y = y; out->z = z;
    f32 sq = z * z + (x * x + y * y);
    Vec3 n = { 0.0f, 0.0f, 0.0f };
    if (sq != 0.0f) {
        f32 r = Rsqrt(sq);
        n.x = x * r; n.y = y * r; n.z = z * r;
    }
    *out = n;
}

// 0x8005844C
void Vec3Rotate(Vec3* out, const f32 m[9], const Vec3* v) {
    f32 x = v->x, y = v->y, z = v->z;
    out->x = m[6] * z + (m[0] * x + m[3] * y);
    out->y = m[7] * z + (m[1] * x + m[4] * y);
    out->z = m[8] * z + (m[2] * x + m[5] * y);
}

}  // extern "C"

#include "engine/rend.h"
#include "revolution.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "engine/view.h"
#include "game/character.h"
#include "game/part.h"
#include "game/node_ref.h"
#include "port/port.h"
#include "engine/engine.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
f32  cosf(f32 x);                                           // 0x8033EC98 (MSL)

f32  sinf(f32 x);                                           // 0x8033F0A4 (MSL)

f64   fn_8033E8EC(f64 x);                                       // 0x8033E8EC

f64   fn_8033F1F8(f64 x);                                       // 0x8033F1F8

u32  RandomU32(void);

extern f32 lbl_805FFE38;     // lower bound for the zero test

extern f32 lbl_805FFE40;     // RandomU32 scale

extern f32 lbl_805FFE50;     // upper bound for the zero test

void operator_delete(void* p);

void* MemAllocCounted(s32 n);                                               // 0x801D40E0

s32   fn_80336BF8(u8* file, const char* fmt, ...);                      // 0x80336BF8

void  fn_8033B09C(void);                                                // 0x8033B09C

extern u8   __files[];              // 0x803B4978

// Affine concatenation of two 4x3 row-major matrices (3 rotation rows + a translation row):
// out = a * b.
static void ConcatMtx43(f32* out, const f32* a, const f32* b) {
    s32 r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            f32 v = a[r * 3 + 0] * b[0 * 3 + c] + a[r * 3 + 1] * b[1 * 3 + c] +
                    a[r * 3 + 2] * b[2 * 3 + c];
            if (r == 3) v = v + b[9 + c];
            out[r * 3 + c] = v;
        }
    }
}

// Angle of (x, y) in half-turns: atan(y/x) * 2/pi, shifted by -2 for the lower half-plane.
static f32 HalfTurns(f32 x, f32 y) {
    f32 a = 1.0f;
    if (x != 0.0f) a = 0.63661975f * (f32)fn_8033E8EC((f64)(y / x));
    if (x < 0.0f) a -= 2.0f;
    else if (x == 0.0f && y < 0.0f) a -= 2.0f;
    return a;
}
}

// Clamps v between lo and hi; the bounds may be given in either order.
static inline f32 ClampPair(f32 v, f32 lo, f32 hi) {
    if (lo < hi) {
        if (v < lo) return lo;
        if (v > hi) return hi;
        return v;
    }
    if (v < hi) return hi;
    if (v > lo) return lo;
    return v;
}

// Uniform random in [0, 1].
static inline f32 Rand01(void) {
    return 2.3283064e-10f * (f32)RandomU32();
}

// Uniform random in [-amp, amp].
static inline f32 RandSpread(f32 amp) {
    return amp * (2.0f * Rand01()) - amp;
}

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static inline f32 RSqrtRefined(f32 x) {
    return (f32)(1.0 / sqrt((f64)x));
}

// Clamp x to the range between a and b (either order).
static inline f32 ClampAny(f32 x, f32 a, f32 b) {
    if (a < b) {
        if (x < a) return a;
        if (x > b) return b;
        return x;
    }
    if (x < b) return b;
    if (x > a) return a;
    return x;
}

// min(a, b) as the PPC fcmpo/bge sequence gives it (b when a >= b; a when unordered).
static f32 VecMinF(f32 a, f32 b) {
    return (a >= b) ? b : a;
}

// max(a, b) as the PPC fcmpo/ble sequence gives it (b when a <= b; a when unordered).
static f32 VecMaxF(f32 a, f32 b) {
    return (a <= b) ? b : a;
}

// 0x8003107C
extern "C" void Vec2Array_Init(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
}

extern "C" {
// 0x80031090
void Vec2Array_Delete(u8* arg0, s32 arg1) {
    u8* inner;

    if (arg0 != NULL) {
        *(s32*)(arg0 + 0x4) = 0;
        inner = *(u8**)arg0;
        if (inner != NULL) {
            operator_delete(inner);
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
}

// 0x800311E8
// vector<Vec2>::push_back for the container {data, size, capacity} (8-byte elements). Grows by
// about 1.6x/1.5x when full, with the MSL "vector length error" / allocation checks.
void Vec2Array_PushBack(u8* vec, f32* pt) {
    f32 x = pt[0], y = pt[1];
    u32 size = *(u32*)(vec + 4);
    u32 cap = *(u32*)(vec + 8);
    if (size < cap) {
        u8* data = *(u8**)(vec + 0);
        *(u32*)(vec + 4) = size + 1;
        *(f32*)(data + size * 8) = x;
        *(f32*)(data + size * 8 + 4) = y;
        return;
    }
    if (0x1FFFFFFFu - cap < 1u) {
        fn_80336BF8(__files + 0xA0, "vector length error");
        fn_8033B09C();
    }
    u32 need = (*(u32*)(vec + 4) + 1) - *(u32*)(vec + 8);
    u32 oldcap = *(u32*)(vec + 8);
    if (need > 0x1FFFFFFFu - oldcap) {
        fn_80336BF8(__files + 0xA0, "vector length error");
        fn_8033B09C();
    }
    u32 newcap;
    if (oldcap < 0x0AAAAAAAu) {
        u32 g = (((oldcap + 1) * 4) - (oldcap + 1)) / 5;
        newcap = oldcap + (g < need ? need : g);
    } else if (oldcap < 0x15555554u) {
        u32 g = (oldcap + 1) >> 1;
        newcap = oldcap + (g < need ? need : g);
    } else {
        newcap = 0x1FFFFFFFu;
    }
    if (newcap > 0x1FFFFFFFu) {
        fn_80336BF8(__files + 0xA0, "vector length error");
        fn_8033B09C();
    }
    u8* nd = (u8*)MemAllocCounted((s32)(newcap * 8));
    if (nd == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    u32 sz = *(u32*)(vec + 4);
    u8* old = *(u8**)(vec + 0);
    *(f32*)(nd + sz * 8) = x;
    *(f32*)(nd + sz * 8 + 4) = y;
    for (u32 i = 0; i < sz; i++) {
        *(f32*)(nd + i * 8) = *(f32*)(old + i * 8);
        *(f32*)(nd + i * 8 + 4) = *(f32*)(old + i * 8 + 4);
    }
    *(u32*)(vec + 4) = 0;
    *(u8**)(vec + 0) = nd;
    *(u32*)(vec + 8) = newcap;
    *(u32*)(vec + 4) = sz + 1;
    if (old != NULL) operator_delete(old);
}

// 0x80054530
// Quaternion product: out = a * b (components 0..2 are xyz, 3 is w).
void QuatMultiply(f32* out, f32* a, f32* b) {
    f32 ax = a[0], ay = a[1], az = a[2], aw = a[3];
    f32 bx = b[0], by = b[1], bz = b[2], bw = b[3];
    out[3] = aw * bw - ax * bx - ay * by - az * bz;
    out[0] = ay * bz + (aw * bx + ax * bw) - az * by;
    out[1] = az * bx + (ay * bw + (aw * by - ax * bz));
    out[2] = az * bw + (aw * bz + ax * by) - ay * bx;
}
}

// Math.
// 0x800545EC
extern "C" f64 QuatConjugate(u8* a3, u8* a4) {
    f32 x = *(f32*)a4, z = *(f32*)(a4 + 8), y = *(f32*)(a4 + 4), w = *(f32*)(a4 + 12);
    f64 nx = -x, nz = -z, ny = -y;
    *(f32*)a3 = (f32)nx;
    *(f32*)(a3 + 4) = (f32)ny;
    *(f32*)(a3 + 8) = (f32)nz;
    *(f32*)(a3 + 12) = w;
    return nz;
}

extern "C" {
// 0x80054650
// Quaternion-style product: out = q * (v, 0) * conj(q) (rotates v by q), writes xyz of the result.
void QuatRotateVec3(u8* out, u8* q, u8* v) {
    f32 qx = *(f32*)(q + 0x0);
    f32 qy = *(f32*)(q + 0x4);
    f32 qz = *(f32*)(q + 0x8);
    f32 qw = *(f32*)(q + 0xC);
    f32 vx = *(f32*)(v + 0x0);
    f32 vy = *(f32*)(v + 0x4);
    f32 vz = *(f32*)(v + 0x8);
    f32 nx = -qx;
    f32 ny = -qy;
    f32 nz = -qz;

    f32 tx = ((qy * vz) + ((qw * vx) + (qx * 0.0f))) - (qz * vy);
    f32 tw = (((qw * 0.0f) - (qx * vx)) - (qy * vy)) - (qz * vz);
    f32 ty = (qz * vx) + ((qy * 0.0f) + ((qw * vy) - (qx * vz)));
    f32 tz = (qz * 0.0f) + (((qw * vz) + (qx * vy)) - (qy * vx));

    *(f32*)(out + 0x0) = ((ty * nz) + ((tw * nx) + (tx * qw))) - (tz * ny);
    *(f32*)(out + 0x4) = (tz * nx) + ((ty * qw) + ((tw * ny) - (tx * nz)));
    *(f32*)(out + 0x8) = (tz * qw) + (((tw * nz) + (tx * ny)) - (ty * nx));
}

// 0x8005484C
// Normalizes a 4-component vector in place.
void QuatNormalize(f32* q) {
    f32 len2 = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    f32 inv = 1.0f / sqrtf(len2);
    q[0] = q[0] * inv;
    q[1] = q[1] * inv;
    q[2] = q[2] * inv;
    q[3] = q[3] * inv;
}
}

// 0x800553C0
extern "C" void Mtx34SetTranslation(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x24) = v0;
    *(f32*)(dst + 0x28) = v1;
    *(f32*)(dst + 0x2C) = v2;
}

extern "C" {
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

// 0x801243B8
// Rotates vec3 *in by the 3x3 basis stored column-wise in the matrix (columns at +0x0, +0xC and
// +0x18). When the second column points almost straight down (-m[5] > 0.9) the second and
// third columns are swapped (third negated) to avoid a degenerate basis.
void MtxMultVec(const f32* m, const Vec3* in, Vec3* out) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    f32 d = (m[5] * -1.0f) + ((m[3] * -0.0f) + (m[4] * -0.0f));

    if (d > 0.9f) {
        out->x = ((-m[3]) * z) + ((m[0] * x) + (m[6] * y));
        out->y = ((-m[4]) * z) + ((m[1] * x) + (m[7] * y));
        out->z = ((-m[5]) * z) + ((m[2] * x) + (m[8] * y));
        return;
    }
    out->x = (m[6] * z) + ((m[0] * x) + (m[3] * y));
    out->y = (m[7] * z) + ((m[1] * x) + (m[4] * y));
    out->z = (m[8] * z) + ((m[2] * x) + (m[5] * y));
}

// 0x80124610
// Component of b perpendicular to a, rescaled to |b|: normalize(a x (b x a)) * |b|. Returns b
// unchanged when the perpendicular direction degenerates (a parallel to b).
Vec3 Vec3PerpendicularRescaled(const f32* a, const f32* b) {
    f32 ax = a[0], ay = a[1], az = a[2];
    f32 bx = b[0], by = b[1], bz = b[2];
    f32 cx = by * az - bz * ay;   // b x a
    f32 cy = bz * ax - bx * az;
    f32 cz = bx * ay - by * ax;
    f32 dx = ay * cz - az * cy;   // a x c
    f32 dy = az * cx - ax * cz;
    f32 dz = ax * cy - ay * cx;
    f32 nx, ny, nz;
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    if (len2 == 0.0f) {
        nz = 0.0f;
        ny = 0.0f;
        nx = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        nx = dx * inv;
        ny = dy * inv;
        nz = dz * inv;
    }
    f32 n2 = (nx * nx + ny * ny) + nz * nz - 0.0f;
    if (n2 > -0.0001f && n2 < 0.0001f) {
        return Vec3{ b[0], b[1], b[2] };
    }
    f32 blen2 = (b[0] * b[0] + b[1] * b[1]) + b[2] * b[2];
    f32 blen = 0.0f;
    if (!(blen2 <= 0.0f)) blen = blen2 * (1.0f / sqrtf(blen2));
    return Vec3{ nx * blen, ny * blen, nz * blen };
}

// 0x80143CA8
// Builds the rotation matrix Rx * Ry * Rz from three locator rotation values (each is a
// multiple of a quarter turn: angle = pi/2 * value).
void MtxFromLocatorRotation(f32 out[12], const void* rot) {
    const f32* r = (const f32*)rot;
    f32 mx[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 my[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 mz[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 tmp[12];

    f32 a = 1.5707964f * r[0];
    f32 c = cosf(a);
    f32 sn = sinf(a);
    mx[4] = c;
    mx[5] = sn;
    mx[7] = -sn;
    mx[8] = c;

    a = 1.5707964f * r[1];
    c = cosf(a);
    sn = sinf(a);
    my[0] = c;
    my[6] = sn;
    my[2] = -sn;
    my[8] = c;

    a = 1.5707964f * r[2];
    c = cosf(a);
    sn = sinf(a);
    mz[0] = c;
    mz[4] = c;
    mz[1] = sn;
    mz[3] = -sn;

    ConcatMtx43(tmp, my, mz);
    ConcatMtx43(out, mx, tmp);
}

// 0x80144624
// Builds a rotation matrix (3x3 rows of 4 floats, last column and last row zero) for a rotation of
// `angle` quarter-turns around the unit axis.
void Mtx3FromAxisAngle(u8* mtx, const Vec3* axis, f32 angle) {
    f32 t = 1.5707964f * angle;
    f32 c = (f32)cosf(t);
    f32 s = (f32)sinf(t);
    f32 x = axis->x;
    f32 z = axis->z;
    f32 omc = 1.0f - c;
    f32 y = axis->y;
    *(f32*)(mtx + 0x24) = 0.0f;
    *(f32*)(mtx + 0x28) = 0.0f;
    *(f32*)(mtx + 0x2C) = 0.0f;
    f32 xy = omc * (x * y);
    *(f32*)(mtx + 0x20) = c + z * z * omc;
    f32 sz = s * z;
    f32 xz = omc * (x * z);
    *(f32*)(mtx + 0x00) = c + x * x * omc;
    f32 sy = s * y;
    *(f32*)(mtx + 0x10) = c + y * y * omc;
    *(f32*)(mtx + 0x04) = xy + sz;
    f32 yz = omc * (y * z);
    *(f32*)(mtx + 0x0C) = xy - sz;
    f32 sx = s * x;
    *(f32*)(mtx + 0x08) = xz - sy;
    *(f32*)(mtx + 0x18) = xz + sy;
    *(f32*)(mtx + 0x14) = yz + sx;
    *(f32*)(mtx + 0x1C) = yz - sx;
}

// 0x801449A4
// Converts a 3x3 rotation matrix (9 floats, row-major) into three normalised angles out[0..2];
// returns 1 normally, 0 in the two singular cases (m[2] <= -1 or m[2] >= 1).
s32 Mtx3ToAngles(f32* m, f32* out) {
    f32 a, b, c;
    if (m[2] < 1.0f) {
        if (m[2] > -1.0f) {
            f32 t = -m[2];
            f32 s;
            a = HalfTurns(m[0], m[1]);
            if (t < -1.0f) s = -1.0f;
            else if (t > 1.0f) s = 1.0f;
            else s = t;
            b = 0.63661975f * (f32)fn_8033F1F8((f64)s);
            c = HalfTurns(m[8], m[5]);
            out[0] = c;
            out[1] = b;
            out[2] = a;
            return 1;
        }
        a = HalfTurns(m[6], m[3]);
        out[0] = 0.0f;
        out[1] = 1.0f;
        out[2] = -a;
        return 0;
    }
    a = HalfTurns(-m[6], -m[3]);
    out[0] = 0.0f;
    out[1] = -1.0f;
    out[2] = a;
    return 0;
}

// 0x801452A8
// Y axis (second column) of the rotation quaternion. (The original also builds the full matrix
// in dead stack slots.)
Vec3 QuatGetAxisY(const Quat* q) {
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    f32 x2 = 2.0f * x;
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    f32 xx = x2 * x;
    f32 zz = z2 * z;
    f32 xw = x2 * w;
    f32 zy = z2 * y;
    f32 yx = y2 * x;
    f32 zw = z2 * w;
    Vec3 r;
    r.z = zy + xw;
    r.y = 1.0f - (xx + zz);
    r.x = yx - zw;
    return r;
}

// 0x801453BC
// Writes the quaternion's rotated Y-axis-ish column: (x, y, z) = (2yx-2zw, 1-2x^2-2z^2, 2zy+2xw).
void QuatGetAxisXY(Quat* q, Vec3* out) {
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    f32 x2 = 2.0f * x, y2 = 2.0f * y, z2 = 2.0f * z;
    out->z = z2 * y + x2 * w;
    out->y = 1.0f - (x2 * x + z2 * z);
    out->x = y2 * x - z2 * w;
}

// 0x801454CC
// Writes the quaternion's rotated forward vector: (1-2y^2-2z^2, 2yx+2zw, 2zx-2yw).
void QuatGetForward(Vec3* out, Quat* q) {
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    f32 x2 = 2.0f * x, y2 = 2.0f * y, z2 = 2.0f * z;
    out->x = 1.0f - (y2 * y + z2 * z);
    out->z = z2 * x - y2 * w;
    out->y = y2 * x + z2 * w;
}

// 0x801455E0
// Writes three components of a rotation-matrix row/column from quaternion q (x,y,z,w) to out.
void Quat_GetMatrixAxis(f32* out, u8* q) {
    f32 x = *(f32*)(q + 0x0);
    f32 y = *(f32*)(q + 0x4);
    f32 z = *(f32*)(q + 0x8);
    f32 w = *(f32*)(q + 0xC);
    f32 x2 = 2.0f * x;
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    out[1] = z2 * y - x2 * w;
    out[0] = z2 * x + y2 * w;
    out[2] = 1.0f - (x2 * x + y2 * y);
}

// 0x801456E4
// Quaternion from a rotation matrix (3x4 row-major floats at m); result normalized.
void QuatFromMtx(Quat* out, f32* m) {
    f32 m0 = m[0], m4 = m[4], m8 = m[8];
    f32 tr = m8 + (m0 + m4);
    f32 w, x, y, z;
    if (tr > 0.0f) {
        x = m[5] - m[7];
        w = 1.0f + tr;
        y = m[6] - m[2];
        z = m[1] - m[3];
    } else if (m8 > m0 && m8 > m4) {
        w = m[1] - m[3];
        z = 1.0f + ((m8 - m0) - m4);
        x = m[6] + m[2];
        y = m[7] + m[5];
    } else if (m4 > m0) {
        w = m[6] - m[2];
        y = 1.0f + ((m4 - m8) - m0);
        z = m[5] + m[7];
        x = m[3] + m[1];
    } else {
        w = m[5] - m[7];
        x = 1.0f + ((m0 - m4) - m8);
        y = m[1] + m[3];
        z = m[2] + m[6];
    }
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    f32 len2 = w * w + (z * z + (x * x + y * y));
    // asm: frsqrte plus two Newton steps; 1/sqrtf equals it to float precision
    f32 inv = (f32)(1.0 / sqrt((double)len2));
    out->x = x * inv;
    out->y = y * inv;
    out->z = z * inv;
    out->w = w * inv;
}

// 0x80145EE8
// Builds a quaternion from an axis and an angle: w = cos(half angle), xyz = sin(half angle) * axis.
void QuatFromAxisAngle(Quat* arg0, const Vec3* arg1, f32 farg0) {
    f32 temp_f31 = 1.5707964f * (0.5f * farg0);
    f32 temp_f30 = (f32)cosf(temp_f31);
    f32 temp_f0 = (f32)sinf(temp_f31);

    arg0->w = temp_f30;
    arg0->x = temp_f0 * arg1->x;
    arg0->y = temp_f0 * arg1->y;
    arg0->z = temp_f0 * arg1->z;
}
}

// 0x8015FD0C
extern "C" void Vec4Copy(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x8015FD30
// Sets the four floats of a3 to the float at a4.
extern "C" void Vec4SetAll(u8* a3, u8* a4) {
    f32 v = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x0) = v;
    *(f32*)(a3 + 0x4) = v;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0xC) = v;
}

extern "C" {
// 0x8015FDA4
// out = a + b, component-wise over a 4-float vector.
void Vec4Sum(u8* out, u8* a, u8* b) {
    *(f32*)(out + 0x0) = *(f32*)(a + 0x0) + *(f32*)(b + 0x0);
    *(f32*)(out + 0x4) = *(f32*)(a + 0x4) + *(f32*)(b + 0x4);
    *(f32*)(out + 0x8) = *(f32*)(a + 0x8) + *(f32*)(b + 0x8);
    *(f32*)(out + 0xC) = *(f32*)(a + 0xC) + *(f32*)(b + 0xC);
}

// 0x8015FDE8
// out = a * s, scaling a 4-float vector by a float scalar.
void Vec4MulScalar(u8* out, u8* a, f32* s) {
    f32 k = *s;
    *(f32*)(out + 0x0) = *(f32*)(a + 0x0) * k;
    *(f32*)(out + 0x4) = *(f32*)(a + 0x4) * k;
    *(f32*)(out + 0x8) = *(f32*)(a + 0x8) * k;
    *(f32*)(out + 0xC) = *(f32*)(a + 0xC) * k;
}

// 0x8015FE20
// Component-wise vec4 multiply: out = a * b (all products are read before the stores).
void Vec4Mul(u8* out, u8* a, u8* b) {
    f32 p0 = *(f32*)(a + 0x0) * *(f32*)(b + 0x0);
    f32 p1 = *(f32*)(a + 0x4) * *(f32*)(b + 0x4);
    f32 p2 = *(f32*)(a + 0x8) * *(f32*)(b + 0x8);
    f32 p3 = *(f32*)(a + 0xC) * *(f32*)(b + 0xC);
    *(f32*)(out + 0x0) = p0;
    *(f32*)(out + 0x4) = p1;
    *(f32*)(out + 0x8) = p2;
    *(f32*)(out + 0xC) = p3;
}

// 0x8015FE64
// Component-wise vec4 min: out = min(a, b).
void Vec4Min(u8* out, u8* a, u8* b) {
    *(f32*)(out + 0x0) = VecMinF(*(f32*)(a + 0x0), *(f32*)(b + 0x0));
    *(f32*)(out + 0x4) = VecMinF(*(f32*)(a + 0x4), *(f32*)(b + 0x4));
    *(f32*)(out + 0x8) = VecMinF(*(f32*)(a + 0x8), *(f32*)(b + 0x8));
    *(f32*)(out + 0xC) = VecMinF(*(f32*)(a + 0xC), *(f32*)(b + 0xC));
}

// 0x8015FED8
// out = a - b, component-wise over a 4-float vector.
void Vec4Sub(u8* out, u8* a, u8* b) {
    *(f32*)(out + 0x0) = *(f32*)(a + 0x0) - *(f32*)(b + 0x0);
    *(f32*)(out + 0x4) = *(f32*)(a + 0x4) - *(f32*)(b + 0x4);
    *(f32*)(out + 0x8) = *(f32*)(a + 0x8) - *(f32*)(b + 0x8);
    *(f32*)(out + 0xC) = *(f32*)(a + 0xC) - *(f32*)(b + 0xC);
}

// 0x8015FF1C
// Component-wise vec4 max: out = max(a, b).
void Vec4Max(u8* out, u8* a, u8* b) {
    *(f32*)(out + 0x0) = VecMaxF(*(f32*)(a + 0x0), *(f32*)(b + 0x0));
    *(f32*)(out + 0x4) = VecMaxF(*(f32*)(a + 0x4), *(f32*)(b + 0x4));
    *(f32*)(out + 0x8) = VecMaxF(*(f32*)(a + 0x8), *(f32*)(b + 0x8));
    *(f32*)(out + 0xC) = VecMaxF(*(f32*)(a + 0xC), *(f32*)(b + 0xC));
}

// 0x8015FF90
// Truncates the four floats of in to ints (fctiwz) and stores them to out.
void Vec4ToInts(u8* in, s32* out) {
    f32 f0 = *(f32*)(in + 0x0);
    f32 f1 = *(f32*)(in + 0x4);
    f32 f2 = *(f32*)(in + 0x8);
    f32 f3 = *(f32*)(in + 0xC);
    out[0] = (s32)f0;
    out[1] = (s32)f1;
    out[2] = (s32)f2;
    out[3] = (s32)f3;
}

// 0x8015FFEC
// a += b, component-wise over a 4-float vector.
void Vec4AddTo(u8* a, u8* b) {
    *(f32*)(a + 0x0) = *(f32*)(a + 0x0) + *(f32*)(b + 0x0);
    *(f32*)(a + 0x4) = *(f32*)(a + 0x4) + *(f32*)(b + 0x4);
    *(f32*)(a + 0x8) = *(f32*)(a + 0x8) + *(f32*)(b + 0x8);
    *(f32*)(a + 0xC) = *(f32*)(a + 0xC) + *(f32*)(b + 0xC);
}

// 0x8016F798
// Componentwise minimum of arg1 and arg2 written to arg0.
void Vec3_MinInto(f32* arg0, f32* arg1, f32* arg2) {
    arg0[0] = (arg1[0] < arg2[0]) ? arg1[0] : arg2[0];
    arg0[1] = (arg1[1] < arg2[1]) ? arg1[1] : arg2[1];
    arg0[2] = (arg1[2] < arg2[2]) ? arg1[2] : arg2[2];
}

// 0x8016F7F0
// Componentwise maximum of arg1 and arg2 written to arg0.
void Vec3_MaxInto(f32* arg0, f32* arg1, f32* arg2) {
    arg0[0] = (arg1[0] > arg2[0]) ? arg1[0] : arg2[0];
    arg0[1] = (arg1[1] > arg2[1]) ? arg1[1] : arg2[1];
    arg0[2] = (arg1[2] > arg2[2]) ? arg1[2] : arg2[2];
}

// 0x8019C6DC
// Component-wise scales the three vector slots of arg0 by the float triple arg1.
void Mtx33ScaleRows(u8* arg0, const f32* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * arg1[0];
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) * arg1[1];
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) * arg1[2];
}

// 0x8019C71C
// Composes two 3x4 matrices (rows of 3 floats + translation row): this = other * this.
// Layout: floats 0..8 rotation rows, 9..11 translation.
void Mtx34Concat(u8* arg0, u8* arg1) {
    f32 a0 = *(f32*)(arg0 + 0x00), a1 = *(f32*)(arg0 + 0x04), a2 = *(f32*)(arg0 + 0x08);
    f32 a3 = *(f32*)(arg0 + 0x0C), a4 = *(f32*)(arg0 + 0x10), a5 = *(f32*)(arg0 + 0x14);
    f32 a6 = *(f32*)(arg0 + 0x18), a7 = *(f32*)(arg0 + 0x1C), a8 = *(f32*)(arg0 + 0x20);
    f32 a9 = *(f32*)(arg0 + 0x24), a10 = *(f32*)(arg0 + 0x28), a11 = *(f32*)(arg0 + 0x2C);

    f32 b0 = *(f32*)(arg1 + 0x00), b3 = *(f32*)(arg1 + 0x0C), b1 = *(f32*)(arg1 + 0x04);
    f32 b4 = *(f32*)(arg1 + 0x10), b6 = *(f32*)(arg1 + 0x18), b7 = *(f32*)(arg1 + 0x1C);
    f32 b9 = *(f32*)(arg1 + 0x24), b10 = *(f32*)(arg1 + 0x28);

    f32 n9  = b9 + ((b6 * a11) + ((b0 * a9) + (b3 * a10)));
    f32 n0  = (b6 * a2) + ((b0 * a0) + (b3 * a1));
    f32 n10 = b10 + ((b7 * a11) + ((b1 * a9) + (b4 * a10)));
    f32 n3  = (b6 * a5) + ((b0 * a3) + (b3 * a4));
    f32 n6  = (b6 * a8) + ((b0 * a6) + (b3 * a7));
    f32 n1  = (b7 * a2) + ((b1 * a0) + (b4 * a1));
    f32 n4  = (b7 * a5) + ((b1 * a3) + (b4 * a4));
    f32 n7  = (b7 * a8) + ((b1 * a6) + (b4 * a7));

    f32 b2 = *(f32*)(arg1 + 0x08);
    f32 b5 = *(f32*)(arg1 + 0x14);
    *(f32*)(arg0 + 0x00) = n0;
    f32 b8 = *(f32*)(arg1 + 0x20);
    *(f32*)(arg0 + 0x04) = n1;
    *(f32*)(arg0 + 0x10) = n4;
    *(f32*)(arg0 + 0x18) = n6;
    *(f32*)(arg0 + 0x1C) = n7;
    *(f32*)(arg0 + 0x0C) = n3;
    f32 n2 = (b8 * a2) + ((b2 * a0) + (b5 * a1));
    *(f32*)(arg0 + 0x24) = n9;
    *(f32*)(arg0 + 0x28) = n10;
    *(f32*)(arg0 + 0x08) = n2;
    f32 n5 = (b8 * a5) + ((b2 * a3) + (b5 * a4));
    f32 n11 = *(f32*)(arg1 + 0x2C) + ((b8 * a11) + ((b2 * a9) + (b5 * a10)));
    f32 n8 = (b8 * a8) + ((b2 * a6) + (b5 * a7));
    *(f32*)(arg0 + 0x14) = n5;
    *(f32*)(arg0 + 0x20) = n8;
    *(f32*)(arg0 + 0x2C) = n11;
}

// 0x801CE3D0
void Vec4MulComponents(u8* arg0, u8* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) * *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x8) = *(f32*)(arg0 + 0x8) * *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0xC) * *(f32*)(arg1 + 0xC);
}

// 0x801CE54C
// Clamps the four floats at arg1 into the range [*arg2, *arg3] (either order) and stores them at arg0.
void Vec4ClampBetween(f32* arg0, f32* arg1, f32* arg2, f32* arg3) {
    arg0[0] = ClampPair(arg1[0], *arg2, *arg3);
    arg0[1] = ClampPair(arg1[1], *arg2, *arg3);
    arg0[2] = ClampPair(arg1[2], *arg2, *arg3);
    arg0[3] = ClampPair(arg1[3], *arg2, *arg3);
}
}

// 0x801CE740
extern "C" void Vec4FromVec3AndW(u8* dst, u8* a, u8* b) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)(a + 0x4);
    f32 z = *(f32*)(a + 0x8);
    f32 w = *(f32*)b;
    *(f32*)dst = x;
    *(f32*)(dst + 0x4) = y;
    *(f32*)(dst + 0x8) = z;
    *(f32*)(dst + 0xC) = w;
}

extern "C" {
// 0x801CFEF4
// Random vec4 uniformly between the vec4 at arg1 (min) and arg2 (max): out = min + (max - min) * rand.
void Vec4RandomBetween(u8* arg0, u8* arg1, u8* arg2) {
    f32 hi0 = *(f32*)(arg2 + 0x0);
    f32 lo0 = *(f32*)(arg1 + 0x0);
    f32 hi1 = *(f32*)(arg2 + 0x4);
    f32 lo1 = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x0) = lo0 + (hi0 - lo0) * Rand01();
    f32 hi2 = *(f32*)(arg2 + 0x8);
    f32 lo2 = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0x4) = lo1 + (hi1 - lo1) * Rand01();
    f32 hi3 = *(f32*)(arg2 + 0xC);
    f32 lo3 = *(f32*)(arg1 + 0xC);
    *(f32*)(arg0 + 0x8) = lo2 + (hi2 - lo2) * Rand01();
    *(f32*)(arg0 + 0xC) = lo3 + (hi3 - lo3) * Rand01();
}

// 0x801D0084
// Returns 1 if all four floats of v are in [lbl_805FFE50, lbl_805FFE38], i.e. near zero
// (each is tested "<= lbl_805FFE38" and then ">= lbl_805FFE50"; a failed test returns 0).
s32 Vec4IsNearZero(u8* v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 x = *(f32*)(v + i * 4);
        if (!(x <= lbl_805FFE38) || !(x >= lbl_805FFE50)) {
            return 0;
        }
    }
    return 1;
}

// 0x801D0114
// Fills the three floats of v with random values in [lo, hi).
void Vec3RandomRange(u8* v, f32 lo, f32 hi) {
    *(f32*)(v + 0x0) = lo + ((hi - lo) * (lbl_805FFE40 * (f32)RandomU32()));
    *(f32*)(v + 0x4) = lo + ((hi - lo) * (lbl_805FFE40 * (f32)RandomU32()));
    *(f32*)(v + 0x8) = lo + ((hi - lo) * (lbl_805FFE40 * (f32)RandomU32()));
}

// 0x801D022C
// Fills a 4-float vector with uniform randoms in [lo, hi].
void Vec4RandomRange(u8* out, f32 lo, f32 hi) {
    *(f32*)(out + 0x0) = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
    *(f32*)(out + 0x4) = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
    *(f32*)(out + 0x8) = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
    *(f32*)(out + 0xC) = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
}
}

// 0x801D0338
extern "C" f32 Vec4GetX(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801D0368
extern "C" void Vec4SetX(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x801D0370
extern "C" f32 Vec4GetY(u8* a3) {
    return *(f32*)(a3 + 0x4);
}

// 0x801D0378
extern "C" void Vec4SetY(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x801D0380
extern "C" f32 Vec4GetZ(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x801D0388
extern "C" void Vec4SetZ(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

extern "C" {
// 0x801D0398
// Fills a 4-float vector with uniform randoms in [-r, +r] where r is the matching float of arg1.
void Vec4RandomSpread(u8* out, u8* range) {
    f32 r;
    r = *(f32*)(range + 0x0);
    *(f32*)(out + 0x0) = (r * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - r;
    r = *(f32*)(range + 0x4);
    *(f32*)(out + 0x4) = (r * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - r;
    r = *(f32*)(range + 0x8);
    *(f32*)(out + 0x8) = (r * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - r;
    r = *(f32*)(range + 0xC);
    *(f32*)(out + 0xC) = (r * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - r;
}
}

// 0x801D04B8
extern "C" void Vec4SetW(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

// 0x801D0530
extern "C" f32 Vec4GetW(u8* a3) {
    return *(f32*)(a3 + 0xC);
}

extern "C" {
// 0x801D0580
// Random vec4 in +-arg2[i], plus the offset vec4 at arg1+0x10, each component clamped to [farg0, farg1].
void Vec4RandomSpreadClamped(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1) {
    f32 x = RandSpread(*(f32*)(arg2 + 0x0));
    *(f32*)(arg0 + 0x0) = x;
    f32 y = RandSpread(*(f32*)(arg2 + 0x4));
    *(f32*)(arg0 + 0x4) = y;
    f32 z = RandSpread(*(f32*)(arg2 + 0x8));
    *(f32*)(arg0 + 0x8) = z;
    f32 w = RandSpread(*(f32*)(arg2 + 0xC));
    *(f32*)(arg0 + 0xC) = w;
    x += *(f32*)(arg1 + 0x10);
    *(f32*)(arg0 + 0x0) = x;
    y += *(f32*)(arg1 + 0x14);
    *(f32*)(arg0 + 0x4) = y;
    z += *(f32*)(arg1 + 0x18);
    *(f32*)(arg0 + 0x8) = z;
    w += *(f32*)(arg1 + 0x1C);
    *(f32*)(arg0 + 0xC) = w;
    f32 cx = ClampAny(x, farg0, farg1);
    f32 cy = ClampAny(y, farg0, farg1);
    f32 cz = ClampAny(z, farg0, farg1);
    f32 cw = ClampAny(w, farg0, farg1);
    *(f32*)(arg0 + 0x0) = cx;
    *(f32*)(arg0 + 0x4) = cy;
    *(f32*)(arg0 + 0x8) = cz;
    *(f32*)(arg0 + 0xC) = cw;
}

// 0x801D09B0
// Random vec4 in [-1, 1]; the xyz part is then normalised (zero stays zero).
void Vec4RandomUnit(u8* arg0, u8* arg1) {
    f32 rx = -1.0f + 2.0f * Rand01();
    *(f32*)(arg0 + 0x0) = rx;
    f32 ry = -1.0f + 2.0f * Rand01();
    *(f32*)(arg0 + 0x4) = ry;
    f32 rz = -1.0f + 2.0f * Rand01();
    *(f32*)(arg0 + 0x8) = rz;
    f32 x = *(f32*)(arg0 + 0x0);
    f32 y = *(f32*)(arg0 + 0x4);
    f32 z = *(f32*)(arg0 + 0x8);
    f32 len2 = z * z + (x * x + y * y);
    *(f32*)(arg0 + 0xC) = -1.0f + 2.0f * Rand01();
    f32 nx = 0.0f, ny = 0.0f, nz = 0.0f;
    if (len2 != 0.0f) {
        f32 inv = RSqrtRefined(len2);
        nx = x * inv;
        ny = y * inv;
        nz = z * inv;
    }
    *(f32*)(arg0 + 0x0) = nx;
    *(f32*)(arg0 + 0x4) = ny;
    *(f32*)(arg0 + 0x8) = nz;
}
}

extern f32 lbl_805FF0EC;

extern f32 lbl_805FF0E4;

extern f32 lbl_805FF618;

extern "C" {
// 0x80144F8C
// Rotates the matrix rows' column pairs (1,2) of a 3x4 matrix by angle*(pi/2) (rotation about X).
void Mtx43RotateX(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m4 = *(f32*)(m + 0x4), m10 = *(f32*)(m + 0x10), m1c = *(f32*)(m + 0x1C);
    f32 m8 = *(f32*)(m + 0x8), m14 = *(f32*)(m + 0x14), m20 = *(f32*)(m + 0x20);
    f32 m28 = *(f32*)(m + 0x28), m2c = *(f32*)(m + 0x2C);
    *(f32*)(m + 0x4)  = c * m4 - s * m8;
    *(f32*)(m + 0x10) = c * m10 - s * m14;
    *(f32*)(m + 0x1C) = c * m1c - s * m20;
    *(f32*)(m + 0x28) = c * m28 - s * m2c;
    *(f32*)(m + 0x8)  = s * m4 + c * m8;
    *(f32*)(m + 0x14) = s * m10 + c * m14;
    *(f32*)(m + 0x20) = s * m1c + c * m20;
    *(f32*)(m + 0x2C) = s * m28 + c * m2c;
}

// 0x80145094
// Rotates a 3x4 matrix by angle*(pi/2) about Y (mixes columns 0 and 2 of rows 0..2 / column 3).
void Mtx43RotateY(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m8 = *(f32*)(m + 0x8), m0 = *(f32*)(m + 0x0), mc = *(f32*)(m + 0xC);
    f32 ns = -s;
    f32 m14 = *(f32*)(m + 0x14), m20 = *(f32*)(m + 0x20), m18 = *(f32*)(m + 0x18);
    f32 m24 = *(f32*)(m + 0x24), m2c = *(f32*)(m + 0x2C);
    *(f32*)(m + 0xC)  = c * mc + s * m14;
    *(f32*)(m + 0x0)  = c * m0 + s * m8;
    *(f32*)(m + 0x8)  = ns * m0 + c * m8;
    *(f32*)(m + 0x18) = c * m18 + s * m20;
    *(f32*)(m + 0x24) = c * m24 + s * m2c;
    *(f32*)(m + 0x14) = ns * mc + c * m14;
    *(f32*)(m + 0x20) = ns * m18 + c * m20;
    *(f32*)(m + 0x2C) = ns * m24 + c * m2c;
}

// 0x801451A0
// Rotates a 3x4 matrix by angle*(pi/2) about Z (mixes columns 0 and 1).
void Mtx43RotateZ(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m0 = *(f32*)(m + 0x0), mc = *(f32*)(m + 0xC), m18 = *(f32*)(m + 0x18);
    f32 m4 = *(f32*)(m + 0x4), m10 = *(f32*)(m + 0x10), m1c = *(f32*)(m + 0x1C);
    f32 m24 = *(f32*)(m + 0x24), m28 = *(f32*)(m + 0x28);
    *(f32*)(m + 0x0)  = c * m0 - s * m4;
    *(f32*)(m + 0xC)  = c * mc - s * m10;
    *(f32*)(m + 0x18) = c * m18 - s * m1c;
    *(f32*)(m + 0x24) = c * m24 - s * m28;
    *(f32*)(m + 0x4)  = s * m0 + c * m4;
    *(f32*)(m + 0x10) = s * mc + c * m10;
    *(f32*)(m + 0x1C) = s * m18 + c * m1c;
    *(f32*)(m + 0x28) = s * m24 + c * m28;
}
}

// 0x8014879C
extern "C" void Vec4SetOnes(u8* a3) {
    f32 t0 = lbl_805FF0EC;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x8) = t0;
    *(f32*)(a3 + 0xc) = t0;
}

// 0x801487B4
extern "C" void Vec4SetZero(u8* a3) {
    f32 t0 = lbl_805FF0E4;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x8) = t0;
    *(f32*)(a3 + 0xc) = t0;
}

// 0x8016EB0C
extern "C" void Vec3FromXY(u8* a3, f32 f1, f32 f2) {
    f32 t0 = lbl_805FF618;
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
    *(f32*)(a3 + 0x8) = t0;
}

extern "C" {
f32    sqrtf(f32 x);                                    // MSL

extern f32 lbl_805FFDF0;
}

extern f32 lbl_805FD304;

// 0x800544B8
extern "C" void ScalarSub(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a - *(f32*)b;
}

// 0x800544CC
extern "C" void ScalarSetOne(u8* a3) {
    f32 t0 = lbl_805FD304;
    *(f32*)(a3 + 0x0) = t0;
}

// 0x80054840
extern "C" void ScalarCopy(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x800548EC
extern "C" f32 ScalarGet(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x80058BD4
extern "C" void ScalarReciprocal(u8* dst, u8* a) {
    *(f32*)dst = lbl_805FD304 / *(f32*)a;
}

// 0x80144F78
// Stores the absolute value of the float at a4 in a3.
extern "C" void ScalarAbs(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = fabsf(*(f32*)(a4 + 0x0));
}

// 0x8016EB24
extern "C" void ScalarNegate(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = -*(f32*)(a4 + 0x0);
}

extern "C" {
// 0x8016F740
// Returns 1 when *a >= *b (fcmpo, then cror eq,gt,eq), 0 otherwise.
s32 ScalarGreaterEqual(f32* a, f32* b) {
    return (s32)(*a >= *b);
}
}

// 0x8016F784
extern "C" void ScalarDiv(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a / *(f32*)b;
}

// Smaller of two floats (the second when they compare equal), stored and returned.
// 0x801CE720
extern "C" f32 ScalarMin(u8* a3, u8* a4, u8* a5) {
    f32 a = *(f32*)a4;
    f32 b = *(f32*)a5;
    f32 r = (a >= b) ? b : a;
    *(f32*)a3 = r;
    return r;
}

// Larger of two floats (the second when they compare equal), stored and returned.
// 0x801CE76C
extern "C" f32 ScalarMax(u8* a3, u8* a4, u8* a5) {
    f32 a = *(f32*)a4;
    f32 b = *(f32*)a5;
    f32 r = (a <= b) ? b : a;
    *(f32*)a3 = r;
    return r;
}

// 0x801CE78C
extern "C" void ScalarAdd(u8* dst, u8* a, u8* b) {
    *(f32*)dst = *(f32*)a + *(f32*)b;
}

extern "C" {
// 0x801CE7A0
void ScalarSqrt(f32* arg0, f32* arg1) {
    f32 x = *arg1;
    f32 r = lbl_805FFDF0;
    if (x > lbl_805FFDF0) {
        r = sqrtf(x);
    }
    *arg0 = r;
}
}

extern "C" {
void fn_801458B0(f32* quat, f32* a, f32* b);                 // 0x801458B0

extern u8 gSpecialCameraSlerping;         // 0x805FB1A1
}

extern "C" {
// 0x800DD3D4
// Copies the transform (7 floats from src+0..0x18), stores its axis-Y and the two points,
// normalises the direction arg2 - arg1 and builds the quaternion from it into arg0+0x1A0.
void GameCamera_SlerpToLookAt(u8* arg0, u8* arg1, u8* arg2) {
    u8* src = *(u8**)(arg0 + 0x4);
    Vec3 ax;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len2;
    f32 inv;
    f32 vz[3];

    *(f32*)(arg0 + 0x1B0) = *(f32*)(src + 0x0);
    *(f32*)(arg0 + 0x1B4) = *(f32*)(src + 0x4);
    *(f32*)(arg0 + 0x1B8) = *(f32*)(src + 0x8);
    *(f32*)(arg0 + 0x1C8) = *(f32*)(src + 0xC);
    *(f32*)(arg0 + 0x1CC) = *(f32*)(src + 0x10);
    *(f32*)(arg0 + 0x1D0) = *(f32*)(src + 0x14);
    *(f32*)(arg0 + 0x1D4) = *(f32*)(src + 0x18);
    ax = QuatGetAxisY((const Quat*)(src + 0xC));
    *(f32*)(arg0 + 0x1BC) = ax.x;
    *(f32*)(arg0 + 0x1C0) = ax.y;
    *(f32*)(arg0 + 0x1C4) = ax.z;
    *(f32*)(arg0 + 0x188) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x18C) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x190) = *(f32*)(arg1 + 0x8);
    dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
    dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
    dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
    len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    inv = 1.0f / sqrtf(len2);
    *(f32*)(arg0 + 0x194) = dx * inv;
    *(f32*)(arg0 + 0x198) = dy * inv;
    *(f32*)(arg0 + 0x19C) = dz * inv;
    vz[0] = 0.0f;
    vz[1] = 0.0f;
    vz[2] = 1.0f;
    fn_801458B0((f32*)(arg0 + 0x1A0), (f32*)(arg0 + 0x194), vz);
    gSpecialCameraSlerping = 1;
}
}
