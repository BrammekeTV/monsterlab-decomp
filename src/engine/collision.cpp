#include "types.h"
#include <math.h>
#include <string.h>
#include "game/part.h"
#include <stdint.h>
#include "engine/math.h"
#include "game/fp_convert.h"
#include "game/clip_ring.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32  BoxesOverlap(u8* a, u8* b, u8* c, u8* d);                                             // 0x801C08CC

s32  OrientedBoxesOverlap(u8* a, u8* b, u8* c, u8* d, u8* e, f32* out0, f32* out1);                // 0x801C098C

s32  OBBoxOverlapsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, u8* f);                               // 0x801C10B4

s32  RayVsAABBox(u8* a, u8* b, u8* c, u8* d, s32* n, f32* pos, f32* dist);                // 0x801C19F4

s32  RayBoxIntersect(u8* a, u8* b, u8* c, u8* d, s32* n, f32* pos, f32* dist);                // 0x801C1E04

s32  SegmentVsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, s32* n, f32* pos, f32* dist);         // 0x801C217C

s32  RayVsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, s32* n, f32* pos, f32* dist);         // 0x801C26A8

s32  RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);                // 0x801C2C60

s32  PointNearRay(u8* a, u8* b, u8* c, f32 r);                                             // 0x801C3074

s32  fn_801C3170(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);                // 0x801C3170

typedef s32 (*ShapeFn)(u8*, u8*);
}

extern u8 gCollisionPrimitiveVtable[];

extern "C" {
void operator_delete(void* p);

extern f32 lbl_805FFAB8;         // 0x805FFAB8 (float threshold)

void  CollisionShape_BuildWorldTransform(u8* a, u8* b, u8* out, f32 x, f32 y);  // 0x801ACD08

extern f32 lbl_805FFAC0;                         // 0x805FFAC0 (float constant, 1/3)

extern u8 gCollisionPrimitiveSphereVtable[];

extern "C" s32 gCurrentMemPool;

extern f32 lbl_805FFABC;          // 0x805FFABC

extern f32 lbl_805FFAC4;          // 0x805FFAC4

void  MtxFromLocatorRotation(f32 out[12], const void* rot);          // 0x80143CA8

void  Mat3_Orthonormalize(f32* m);                                           // 0x801443B0

extern f32 lbl_805FFAC8;  // 0x805FFAC8 (+epsilon)

extern f32 lbl_805FFAE0;  // 0x805FFAE0 (-epsilon)

extern f32 lbl_805FFAE8;  // 0x805FFAE8 (rotation scale)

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

s32    SphereSphere_GetContact(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1);   // 0x801ADB44

s32    fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1);     // 0x801AE544

s32    SegmentVsAabb(u8* p0, u8* p1, u8* center, u8* half, u8* out, f32 margin);   // 0x801AE9AC

s32    SegmentVsObb(u8* a, u8* b, u8* c, u8* h, u8* m, u8* out, f32 margin); // 0x801AEE84

s32    SweepSphereVsSphere(u8* c, u8* a, u8* b, u8* out, f32 r0, f32 r1); // 0x801AF770 (r7 is overwritten inside)

void Quat_GetMatrixAxis(f32* out, u8* quat);

void* CollisionPrimitive_Delete(u8* arg0, s32 arg1);  // 0x801ACCA0

// Copies a hit (position vec3 + distance) into a result record.
// The sweep routines report up to two hits: positions f32[6], ray parameters f32[2].
static void StoreHit(u8* dst, const f32* pos, f32 dist) {
    *(f32*)(dst + 0x0) = pos[0];
    *(f32*)(dst + 0x4) = pos[1];
    *(f32*)(dst + 0x8) = pos[2];
    *(f32*)(dst + 0x18) = dist;
}
}

extern "C" {
// 0x8009D6B8
// Deleting destructor: CollisionPrimitive_Delete (mode 0) on arg0, frees arg0 when arg1 > 0.
u8* CollisionPrimitive_Sphere_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        CollisionPrimitive_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801ACC48
// Initialises the record from the source object arg1 (fields +0, +4, +8) and the int arg2.
void CollisionPrimitive_Init(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x2c) = *(s32*)(arg1 + 0x4);
    *(s32*)(arg0 + 0xc) = *(s32*)(arg1 + 0x0);
    *(u8**)(arg0 + 0x8) = arg1;
    *(u8**)(arg0 + 0x30) = *(u8**)(arg1 + 0x8);
    *(s32*)(arg0 + 0x10) = arg2;
    *(f32*)(arg0 + 0x14) = lbl_805FFAB8;
    *(f32*)(arg0 + 0x18) = lbl_805FFAB8;
    *(f32*)(arg0 + 0x1c) = lbl_805FFAB8;
    *(s32*)(arg0 + 0x34) = -1;
    *(u8*)(arg0 + 0x38) = 1;
}

// 0x801ACCA0
// Deleting destructor: sets the vtable, frees the object when arg1 > 0, returns the object.
void* CollisionPrimitive_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = gCollisionPrimitiveVtable;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801ACFC4
// Constructor-style init: sets the vtable, runs the virtual init (slot 0xC, CollisionPrimitive_Init) when the global is set,
// then sets the four float fields. The init takes (this, source, n): the callers load both for the init call
// they make themselves right after, and the registers are still set when this function reaches its own call.
void* CollisionPrimitive_Construct(u8* arg0, u8* src, s32 n) {
    *(void**)arg0 = gCollisionPrimitiveVtable;
    if (gCurrentMemPool != -1) {
        (*(void (**)(u8*, u8*, s32))(*(u8**)arg0 + 0xC))(arg0, src, n);
    }
    *(void**)arg0 = gCollisionPrimitiveSphereVtable;
    if (gCurrentMemPool != -1) {
        *(f32*)(arg0 + 0x20) = lbl_805FFAB8;
        *(f32*)(arg0 + 0x24) = lbl_805FFAB8;
        *(f32*)(arg0 + 0x28) = lbl_805FFAB8;
        *(f32*)(arg0 + 0x3C) = lbl_805FFAB8;
    }
    return arg0;
}

// 0x801AD050
// Per-frame update of the object's position/velocity block (+0x14..+0x28) and its attached
// rigid-body transform (+0x10); the tag word at +0x2C selects which correction runs.
void CollisionPrimitive_Sphere_UpdateTransform(u8* arg0, s32 arg1) {
    u8 outBuf[0x30];
    f32 nrm[3];
    u8* r4;

    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x1C);
    u8* obj = *(u8**)(arg0 + 0x8);
    CollisionShape_BuildWorldTransform(arg0, obj + 0xC, outBuf, *(f32*)(arg0 + 0x18), *(f32*)(arg0 + 0x14));
    *(f32*)(arg0 + 0x14) = *(f32*)(outBuf + 0x24);
    r4 = *(u8**)(arg0 + 0x10);
    *(f32*)(arg0 + 0x18) = *(f32*)(outBuf + 0x28);
    *(f32*)(arg0 + 0x1C) = *(f32*)(outBuf + 0x2C);
    *(f32*)(arg0 + 0x3C) = *(f32*)(obj + 0x24) * (lbl_805FFAC0 * (*(f32*)(r4 + 0x8) + *(f32*)(r4 + 0xC) + *(f32*)(r4 + 0x10)));

    if (*(s32*)(arg0 + 0x2C) == 0x7F20C9C6) {
        *(f32*)(r4 + 0x18) = *(f32*)(arg0 + 0x14);
        *(f32*)(r4 + 0x1C) = *(f32*)(arg0 + 0x18);
        *(f32*)(r4 + 0x20) = *(f32*)(arg0 + 0x1C);
        f32 k = *(f32*)(arg0 + 0x3C);
        u8* b = *(u8**)(*(u8**)(arg0 + 0x10) + 0x4);
        f32 bv[3];
        bv[0] = *(f32*)(b + 0x0);
        bv[1] = *(f32*)(b + 0x4);
        bv[2] = *(f32*)(b + 0x8);
        Quat_GetMatrixAxis(nrm, b + 0xC);
        f32 px = *(f32*)(arg0 + 0x14);
        f32 py = *(f32*)(arg0 + 0x18);
        f32 pz = *(f32*)(arg0 + 0x1C);
        f32 dotP = (nrm[0] * px) + ((nrm[1] * py) + (nrm[2] * pz));
        f32 dotB = (nrm[0] * bv[0]) + ((nrm[1] * bv[1]) + (nrm[2] * bv[2]));
        f32 lam = -((dotP - dotB) - k);
        *(f32*)(arg0 + 0x14) = px + nrm[0] * lam;
        *(f32*)(arg0 + 0x18) = py + nrm[1] * lam;
        *(f32*)(arg0 + 0x1C) = pz + nrm[2] * lam;
    }
    if (*(s32*)(arg0 + 0x2C) == 0x0D5F8BC9) {
        u8* r3 = *(u8**)(arg0 + 0x10);
        *(f32*)(r3 + 0x18) = *(f32*)(arg0 + 0x14);
        *(f32*)(r3 + 0x1C) = *(f32*)(arg0 + 0x18);
        *(f32*)(r3 + 0x20) = *(f32*)(arg0 + 0x1C);
    }
    if (arg1 != 0) {
        *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x14);
        *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x18);
        *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x1C);
    }
}

// 0x801AD248
// Collision test dispatch on the shape type at arg2+0xC (0 sphere-like, 4/7 oriented shapes,
// 5/6 segment/capsule tests). arg6 selects which out buffer (arg3 or arg1) the result goes to.
s32 CollisionPrimitive_Sphere_Collide(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, u8* arg5, s32 arg6) {
    Vec3 sp5C;
    Vec3 sp50[2];  // up to two hits
    Vec3 sp44;
    Vec3 sp38[2];
    Vec3 sp2C;
    Vec3 sp20;
    f32 sp18[2];
    f32 sp10[2];
    s32 spC;
    s32 sp8;
    u8* var_r30 = arg3;
    u8* a;
    u8* b;

    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        if (arg6 == 0) var_r30 = arg1;
        // Vec3Assign returns void; the original passes the leftover r3 (= &sp2C) on.
        Vec3Assign(&sp2C, (Vec3*)(arg2 + 0x3C));
        return fn_801AD47C(arg2 + 0x14, (u8*)&sp2C, arg0 + 0x14, var_r30, arg4, *(f32*)(arg0 + 0x3C));
    case 7:
        if (arg6 == 0) var_r30 = arg1;
        // Vec3Assign leftover r3 (= &sp20) is the second argument.
        Vec3Assign(&sp20, (Vec3*)(arg2 + 0x6C));
        return BoxBoxPenetration(arg2 + 0x14, (u8*)&sp20, arg2 + 0x3C, arg0 + 0x14, var_r30, arg4, *(f32*)(arg0 + 0x3C));
    case 0:
        a = (arg6 != 0) ? arg3 : arg1;
        return SphereSphere_GetContact(arg2 + 0x14, arg0 + 0x14, a, arg4, arg5, *(f32*)(arg2 + 0x3C), *(f32*)(arg0 + 0x3C));
    case 5:
        fn_80052638();
        fn_80052638();
        b = fn_801ADF54(arg2);
        a = fn_801ADF4C(arg2);
        if (RayVsSphere(*(f32*)(arg0 + 0x3C), arg0 + 0x14, a, b, &spC, &sp50[0].x, sp18) != 0) {
            if (spC > 0) {
                Vec3Copy((Vec3*)arg3, &sp50[0]);
                *(f32*)(arg3 + 0x18) = sp18[0];
            }
            return 1;
        }
        return 0;
    case 6:
        fn_80052638();
        fn_80052638();
        b = fn_801ADF64(arg2);
        a = fn_801ADF5C(arg2);
        if (fn_801C3170(*(f32*)(arg0 + 0x3C), arg0 + 0x14, a, b, &sp8, &sp38[0].x, sp10) != 0) {
            if (sp8 > 0) {
                Vec3Copy((Vec3*)arg3, &sp38[0]);
                *(f32*)(arg3 + 0x18) = sp10[0];
            }
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

// 0x801ADF6C
// Collision-shape overlap test of shape a against shape b (both with centre at +0x14 and radius
// at +0x3C). When a is a capsule (segment +0x14..+0x20, longer than its radius) and b is a sphere
// (type 0 at +0xC), the closest point on the segment decides. Otherwise dispatches on b's type:
// 0 sphere, 3 plane, 4 axis-aligned box, 7 oriented box.
s32 CollisionPrimitive_Sphere_Overlaps(u8* a, u8* b) {
    f32 dx = *(f32*)(a + 0x14) - *(f32*)(a + 0x20);
    f32 dy = *(f32*)(a + 0x18) - *(f32*)(a + 0x24);
    f32 dz = *(f32*)(a + 0x1c) - *(f32*)(a + 0x28);
    f32 ra = *(f32*)(a + 0x3c);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    if (len2 > ra * ra && *(s32*)(b + 0xc) == 0) {
        f32 wx = *(f32*)(b + 0x14) - *(f32*)(a + 0x20);
        f32 wy = *(f32*)(b + 0x18) - *(f32*)(a + 0x24);
        f32 wz = *(f32*)(b + 0x1c) - *(f32*)(a + 0x28);
        f32 t = (wz * dz + (wx * dx + wy * dy)) / len2;
        f32 px = *(f32*)(a + 0x20) + dx * t;
        f32 py = *(f32*)(a + 0x24) + dy * t;
        f32 pz = *(f32*)(a + 0x28) + dz * t;
        if (t < lbl_805FFAB8) {
            px = *(f32*)(a + 0x20);
            py = *(f32*)(a + 0x24);
            pz = *(f32*)(a + 0x28);
        } else if (t > lbl_805FFABC) {
            px = *(f32*)(a + 0x14);
            py = *(f32*)(a + 0x18);
            pz = *(f32*)(a + 0x1c);
        }
        f32 qx = *(f32*)(b + 0x14) - px;
        f32 qy = *(f32*)(b + 0x18) - py;
        f32 qz = *(f32*)(b + 0x1c) - pz;
        f32 rs = *(f32*)(b + 0x3c) + ra;
        if (qz * qz + (qx * qx + qy * qy) - rs * rs <= lbl_805FFAB8) return 1;
    }
    switch (*(s32*)(b + 0xc)) {
    case 4: {
        f32 ex = *(f32*)(a + 0x14) - *(f32*)(b + 0x14);
        f32 ey = *(f32*)(a + 0x18) - *(f32*)(b + 0x18);
        f32 ez = *(f32*)(a + 0x1c) - *(f32*)(b + 0x1c);
        f32 r = *(f32*)(a + 0x3c);
        if ((r + *(f32*)(b + 0x3c)) - fabsf(ex) < lbl_805FFAB8) return 0;
        if ((r + *(f32*)(b + 0x40)) - fabsf(ey) < lbl_805FFAB8) return 0;
        return !((r + *(f32*)(b + 0x44)) - fabsf(ez) < lbl_805FFAB8);
    }
    case 7: {
        f32 ex = *(f32*)(a + 0x14) - *(f32*)(b + 0x14);
        f32 ey = *(f32*)(a + 0x18) - *(f32*)(b + 0x18);
        f32 ez = *(f32*)(a + 0x1c) - *(f32*)(b + 0x1c);
        f32 r = *(f32*)(a + 0x3c);
        f32 p0 = *(f32*)(b + 0x44) * ez + (*(f32*)(b + 0x3c) * ex + *(f32*)(b + 0x40) * ey);
        f32 p1 = *(f32*)(b + 0x50) * ez + (*(f32*)(b + 0x48) * ex + *(f32*)(b + 0x4c) * ey);
        f32 p2 = *(f32*)(b + 0x5c) * ez + (*(f32*)(b + 0x54) * ex + *(f32*)(b + 0x58) * ey);
        if ((r + *(f32*)(b + 0x6c)) - fabsf(p0) < lbl_805FFAB8) return 0;
        if ((r + *(f32*)(b + 0x70)) - fabsf(p1) < lbl_805FFAB8) return 0;
        return !((r + *(f32*)(b + 0x74)) - fabsf(p2) < lbl_805FFAB8);
    }
    case 0: {
        f32 ex = *(f32*)(a + 0x14) - *(f32*)(b + 0x14);
        f32 ey = *(f32*)(a + 0x18) - *(f32*)(b + 0x18);
        f32 ez = *(f32*)(a + 0x1c) - *(f32*)(b + 0x1c);
        f32 rs = *(f32*)(b + 0x3c) + *(f32*)(a + 0x3c);
        return ez * ez + (ex * ex + ey * ey) - rs * rs <= lbl_805FFAB8;
    }
    case 3: {
        f32 ex = *(f32*)(a + 0x14) - *(f32*)(b + 0x14);
        f32 ey = *(f32*)(a + 0x18) - *(f32*)(b + 0x18);
        f32 ez = *(f32*)(a + 0x1c) - *(f32*)(b + 0x1c);
        f32 ra2 = *(f32*)(a + 0x3c);
        f32 rs = ra2 + *(f32*)(b + 0x3c);
        if (ez * ez + (ex * ex + ey * ey) - rs * rs > lbl_805FFAB8) return 0;
        f32 dist = *(f32*)(b + 0x48) * ez + (ex * *(f32*)(b + 0x40) + ey * *(f32*)(b + 0x44));
        return dist <= ra2;
    }
    default:
        return 0;
    }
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
            return SweepSphereVsSphere((u8*)&cB14, (u8*)&cA20, (u8*)&cA14, out, *(f32*)(b + 0x3C), *(f32*)(a + 0x3C));
        }
        return SphereSphere_GetContact(b + 0x14, a + 0x14, (e != 0) ? out : alt, flag, d, *(f32*)(b + 0x3C), *(f32*)(a + 0x3C));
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

// 0x801AFA0C
// Saves the current point at +0x14/+0x18/+0x1C into +0x20..+0x28, computes a new point from
// the record at +8 through CollisionShape_BuildWorldTransform, and updates +0x3C..+0x48. When del != 0 the new point is
// also written back to +0x20..+0x28.
void CollisionPrimitive_Hemisphere_UpdateTransform(u8* p, s32 del) {
    u8 out[0x30];  // CollisionShape_BuildWorldTransform writes its point at out+0x24..+0x2C

    *(f32*)(p + 0x20) = *(f32*)(p + 0x14);
    *(f32*)(p + 0x24) = *(f32*)(p + 0x18);
    *(f32*)(p + 0x28) = *(f32*)(p + 0x1C);
    CollisionShape_BuildWorldTransform(p, *(u8**)(p + 0x8) + 0xC, out, *(f32*)(p + 0x18), *(f32*)(p + 0x14));

    u8* q = *(u8**)(p + 0x8);
    u8* t = *(u8**)(p + 0x10);
    *(f32*)(p + 0x14) = *(f32*)(out + 0x24);
    *(f32*)(p + 0x18) = *(f32*)(out + 0x28);
    *(f32*)(p + 0x1C) = *(f32*)(out + 0x2C);
    *(f32*)(p + 0x40) = *(f32*)(q + 0x40);
    *(f32*)(p + 0x44) = *(f32*)(q + 0x44);
    *(f32*)(p + 0x48) = *(f32*)(q + 0x48);
    *(f32*)(p + 0x3C) = *(f32*)(q + 0x24) * (lbl_805FFAC0 * (*(f32*)(t + 0x10) + (*(f32*)(t + 0x8) + *(f32*)(t + 0xC))));
    if (del != 0) {
        *(f32*)(p + 0x20) = *(f32*)(out + 0x24);
        *(f32*)(p + 0x24) = *(f32*)(out + 0x28);
        *(f32*)(p + 0x28) = *(f32*)(out + 0x2C);
    }
}

// 0x801AFADC
// Sphere/plane test between two objects: returns 0 when the object at arg1 has +0xC set or when
// the centre distance is larger than the radius sum; otherwise returns 1 when the dot product of
// the offset with the plane vector at arg0 +0x40..+0x48 is at or below arg1 +0x3C.
s32 CollisionPrimitive_Hemisphere_Overlaps(u8* arg0, u8* arg1) {
    if (*(s32*)(arg1 + 0xC) != 0) return 0;
    f32 dx = *(f32*)(arg1 + 0x14) - *(f32*)(arg0 + 0x14);
    f32 dy = *(f32*)(arg1 + 0x18) - *(f32*)(arg0 + 0x18);
    f32 dz = *(f32*)(arg1 + 0x1C) - *(f32*)(arg0 + 0x1C);
    f32 rs = *(f32*)(arg1 + 0x3C) + *(f32*)(arg0 + 0x3C);
    f32 d2 = (dx * dx + dy * dy) + dz * dz;
    if (d2 - rs * rs > lbl_805FFAB8) return 0;
    f32 dot = dz * *(f32*)(arg0 + 0x48) + (dx * *(f32*)(arg0 + 0x40) + dy * *(f32*)(arg0 + 0x44));
    return (dot <= *(f32*)(arg1 + 0x3C)) ? 1 : 0;
}

// 0x801AFBBC
// Updates the transform block at arg0: copies the current position (+0x14..+0x1C) to +0x20..+0x28,
// computes the new vector through CollisionShape_BuildWorldTransform, and scales the vector from the owner at +0x8 by
// the average of the three values at +0x8..+0x10 of the record at +0x10. When arg1 != 0 it also
// stores the new position to +0x20..+0x28.
void CollisionPrimitive_AABBox_UpdateTransform(u8* arg0, s32 arg1) {
    u8 frame[0x48];
    u8* t3;
    u8* t4;
    f32 f8, f7, f6, k, s, s2, m;

    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x1C);
    CollisionShape_BuildWorldTransform(arg0, *(u8**)(arg0 + 0x8) + 0xC, frame + 0x18,
                *(f32*)(arg0 + 0x18), *(f32*)(arg0 + 0x14));
    f8 = *(f32*)(frame + 0x3C);
    f7 = *(f32*)(frame + 0x40);
    f6 = *(f32*)(frame + 0x44);
    t4 = *(u8**)(arg0 + 0x10);
    *(f32*)(arg0 + 0x14) = f8;
    t3 = *(u8**)(arg0 + 0x8);
    *(f32*)(arg0 + 0x18) = f7;
    *(f32*)(arg0 + 0x1C) = f6;
    k = lbl_805FFAC0;
    s = *(f32*)(t4 + 0x8) + *(f32*)(t4 + 0xC);
    s2 = *(f32*)(t4 + 0x10) + s;
    m = k * s2;
    *(f32*)(arg0 + 0x3C) = *(f32*)(t3 + 0x28) * m;
    *(f32*)(arg0 + 0x40) = *(f32*)(t3 + 0x2C) * m;
    *(f32*)(arg0 + 0x44) = *(f32*)(t3 + 0x30) * m;
    if (arg1 != 0) {
        *(f32*)(arg0 + 0x20) = f8;
        *(f32*)(arg0 + 0x24) = f7;
        *(f32*)(arg0 + 0x28) = f6;
    }
}

// 0x801AFC98
// Collision test of shape A (arg0) against shape C (arg2), dispatched on the type at C+0xC:
// 0 = box vs box (axis of least overlap, written as a contact to out1 or out2), 4/5/6/7 = other
// primitives through BoxesOverlap/19F4/1E04/098C. Returns nonzero on contact. arg5 (r8) is not used.
s32 CollisionPrimitive_AABBox_Collide(u8* arg0, f32* arg1, u8* arg2, f32* arg3, s32 arg4, s32 arg5, s32 arg6) {
    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        return BoxesOverlap(arg0 + 0x14, arg0 + 0x3C, arg2 + 0x14, arg2 + 0x3C) != 0;
    case 7:
        return OrientedBoxesOverlap(arg2 + 0x14, arg2 + 0x6C, arg2 + 0x3C, arg0 + 0x14, arg0 + 0x3C,
                           arg3 + 0x3, arg1 + 0x3);
    case 0: {
        f32 dx = *(f32*)(arg2 + 0x14) - *(f32*)(arg0 + 0x14);
        f32 dy = *(f32*)(arg2 + 0x18) - *(f32*)(arg0 + 0x18);
        f32 dz = *(f32*)(arg2 + 0x1C) - *(f32*)(arg0 + 0x1C);
        f32 hx = *(f32*)(arg0 + 0x3C);
        f32 hy = *(f32*)(arg0 + 0x40);
        f32 hz = *(f32*)(arg0 + 0x44);
        f32 hc = *(f32*)(arg2 + 0x3C);
        f32 ovx = (hc + hx) - fabsf(dx);
        f32 ovy;
        f32 ovz;
        if (ovx < lbl_805FFAB8) return 0;
        ovy = (hc + hy) - fabsf(dy);
        if (ovy < lbl_805FFAB8) return 0;
        ovz = (hc + hz) - fabsf(dz);
        if (ovz < lbl_805FFAB8) return 0;
        if (ovz > lbl_805FFAB8) arg4 = 0;

        f32 nx, ny, nz, depth;
        if (fabsf(ovx) < fabsf(ovy)) {
            if (arg4 != 0 || fabsf(ovx) < fabsf(ovz)) {
                // X axis
                depth = fabsf(ovx);
                ny = lbl_805FFAB8;
                nz = ny;
                nx = (dx < ny) ? lbl_805FFAC4 : lbl_805FFABC;
            } else {
                // Z axis
                depth = fabsf(ovz);
                nx = lbl_805FFAB8;
                ny = nx;
                nz = (dz < nx) ? lbl_805FFAC4 : lbl_805FFABC;
            }
        } else if (arg4 != 0 || fabsf(ovy) < fabsf(ovz)) {
            // Y axis
            depth = fabsf(ovy);
            nx = lbl_805FFAB8;
            nz = nx;
            ny = (dy < nx) ? lbl_805FFAC4 : lbl_805FFABC;
        } else {
            // Z axis
            depth = fabsf(ovz);
            nx = lbl_805FFAB8;
            ny = nx;
            nz = (dz < nx) ? lbl_805FFAC4 : lbl_805FFABC;
        }

        f32 px = *(f32*)(arg0 + 0x14) + nx * depth;
        f32 py = *(f32*)(arg0 + 0x18) + ny * depth;
        f32 pz = *(f32*)(arg0 + 0x1C) + nz * depth;
        f32* out = (arg6 != 0) ? arg3 : arg1;
        out[0] = px;
        out[1] = py;
        out[2] = pz;
        out[3] = nx;
        out[4] = ny;
        out[5] = nz;
        out[6] = depth;
        return 1;
    }
    case 5: {
        s32 n;
        f32 pos[6];  // up to two hits
        f32 dist[2];
        if (RayVsAABBox(arg0 + 0x14, arg0 + 0x3C, arg2 + 0x3C, arg2 + 0x48, &n, pos, dist) != 0) {
            if (n > 0) {
                arg3[0] = pos[0];
                arg3[1] = pos[1];
                arg3[2] = pos[2];
                arg3[6] = dist[0];
            }
            return 1;
        }
        return 0;
    }
    case 6: {
        s32 n;
        f32 pos[6];  // up to two hits
        f32 dist[2];
        if (RayBoxIntersect(arg0 + 0x14, arg0 + 0x3C, arg2 + 0x3C, arg2 + 0x48, &n, pos, dist) != 0) {
            if (n > 0) {
                arg3[0] = pos[0];
                arg3[1] = pos[1];
                arg3[2] = pos[2];
                arg3[6] = dist[0];
            }
            return 1;
        }
        return 0;
    }
    default:
        return 0;
    }
}

// 0x801B00EC
// Does this shape overlap the other (dispatch on the other shape type)? Type 0 defers to its virtual (+0x1C).
s32 CollisionPrimitive_AABBox_Overlaps(u8* arg0, u8* arg1) {
    f32 sp14[3];
    f32 sp8[3];
    switch (*(s32*)(arg1 + 0xC)) {
    case 4:
        return BoxesOverlap(arg0 + 0x14, arg0 + 0x3C, arg1 + 0x14, arg1 + 0x3C) != 0;
    case 7:
        return OrientedBoxesOverlap(arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C, arg0 + 0x14, arg0 + 0x3C, sp14, sp8);
    case 0:
        return (*(ShapeFn*)(*(u8**)arg1 + 0x1C))(arg1, arg0);
    default:
        return 0;
    }
}

// 0x801B01A8
// Recomputes the object's matrix (+0x3C, 4x3): the locator rotation of its definition (obj+8)
// concatenated with the matrix from CollisionShape_BuildWorldTransform, new position at +0x14, scale at +0x6C.
// If snap is set the previous position (+0x20) is also set to the new one.
void CollisionPrimitive_OBBox_UpdateTransform(u8* obj, s32 snap) {
    *(f32*)(obj + 0x20) = *(f32*)(obj + 0x14);
    *(f32*)(obj + 0x24) = *(f32*)(obj + 0x18);
    *(f32*)(obj + 0x28) = *(f32*)(obj + 0x1C);
    f32 B[12];
    // f1/f2 are the +0x18/+0x14 values loaded for the copy above and still live at the call
    CollisionShape_BuildWorldTransform(obj, *(u8**)(obj + 0x8) + 0xC, (u8*)B, *(f32*)(obj + 0x18), *(f32*)(obj + 0x14));
    u8* def = *(u8**)(obj + 0x8);
    *(f32*)(obj + 0x14) = B[9];
    *(f32*)(obj + 0x18) = B[10];
    *(f32*)(obj + 0x1C) = B[11];
    f32 rot[3];
    rot[0] = *(f32*)(def + 0x34) * lbl_805FFAE8;
    rot[1] = *(f32*)(def + 0x38) * lbl_805FFAE8;
    rot[2] = *(f32*)(def + 0x3C) * lbl_805FFAE8;
    MtxFromLocatorRotation((f32*)(obj + 0x3C), rot);
    f32* M = (f32*)(obj + 0x3C);
    f32 A[12];
    for (s32 i = 0; i < 12; i++) A[i] = M[i];
    // M = A * B (3x3 part); translation row = B.t + A.t * B
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 0; j < 3; j++) {
            M[i * 3 + j] = (B[6 + j] * A[i * 3 + 2]) + ((B[j] * A[i * 3 + 0]) + (B[3 + j] * A[i * 3 + 1]));
        }
    }
    for (s32 j = 0; j < 3; j++) {
        M[9 + j] = B[9 + j] + ((B[6 + j] * A[11]) + ((B[j] * A[9]) + (B[3 + j] * A[10])));
    }
    u8* sc = *(u8**)(obj + 0x10);
    f32 avg = lbl_805FFAC0 * (*(f32*)(sc + 0x10) + (*(f32*)(sc + 0x8) + *(f32*)(sc + 0xC)));
    s32 unit = 0;
    if (avg > lbl_805FFAE0 && avg < lbl_805FFAC8) unit = 1;
    if (unit == 0) {
        unit = 0;
        f32 dev = lbl_805FFAC0 * (*(f32*)(sc + 0x10) + (*(f32*)(sc + 0x8) + *(f32*)(sc + 0xC))) - lbl_805FFABC;
        if (dev > lbl_805FFAE0 && dev < lbl_805FFAC8) unit = 1;
        if (unit == 0) Mat3_Orthonormalize(M);
    }
    u8* sc2 = *(u8**)(obj + 0x10);
    u8* def2 = *(u8**)(obj + 0x8);
    *(f32*)(obj + 0x6C) = *(f32*)(def2 + 0x28) * *(f32*)(sc2 + 0x8);
    *(f32*)(obj + 0x70) = *(f32*)(def2 + 0x2C) * *(f32*)(sc2 + 0xC);
    *(f32*)(obj + 0x74) = *(f32*)(def2 + 0x30) * *(f32*)(sc2 + 0x10);
    if (snap != 0) {
        *(f32*)(obj + 0x20) = *(f32*)(obj + 0x14);
        *(f32*)(obj + 0x24) = *(f32*)(obj + 0x18);
        *(f32*)(obj + 0x28) = *(f32*)(obj + 0x1C);
    }
}

// 0x801B0644
// Collision test between shape a and shape c, dispatched on c's shape type (+0xC): 0 = box vs
// sphere-like (separating-axis test, fills the contact normal at +0xC, depth at +0x18 and the
// contact point at +0 of o1, or of o2 when useSecond), 4/5/6/7 = the specialised queries.
// flag is cleared by the box test when the z overlap is positive. The r8 argument is unused.
// Returns 1 on contact.
s32 CollisionPrimitive_OBBox_Collide(u8* a, f32* o1, u8* c, f32* o2, s32 flag, s32 unused, s32 useSecond) {
    switch (*(s32*)(c + 0xC)) {
    case 0: {
        f32 dx = *(f32*)(c + 0x14) - *(f32*)(a + 0x14);
        f32 dy = *(f32*)(c + 0x18) - *(f32*)(a + 0x18);
        f32 dz = *(f32*)(c + 0x1C) - *(f32*)(a + 0x1C);
        f32 px = (*(f32*)(a + 0x44) * dz) + ((*(f32*)(a + 0x3C) * dx) + (*(f32*)(a + 0x40) * dy));
        f32 py = (*(f32*)(a + 0x50) * dz) + ((*(f32*)(a + 0x48) * dx) + (*(f32*)(a + 0x4C) * dy));
        f32 pz = (*(f32*)(a + 0x5C) * dz) + ((*(f32*)(a + 0x54) * dx) + (*(f32*)(a + 0x58) * dy));
        f32 size = *(f32*)(c + 0x3C);
        f32 ox = (size + *(f32*)(a + 0x6C)) - fabsf(px);
        if (!(ox >= 0.0001f)) return 0;
        f32 oy = (size + *(f32*)(a + 0x70)) - fabsf(py);
        if (!(oy >= 0.0001f)) return 0;
        f32 oz = (size + *(f32*)(a + 0x74)) - fabsf(pz);
        if (!(oz >= 0.0001f)) return 0;
        if (oz > 0.0f) flag = 0;
        // Axis of least penetration.
        s32 axis;
        if (fabsf(ox) < fabsf(oy)) {
            axis = (flag != 0 || fabsf(ox) < fabsf(oz)) ? 0 : 2;
        } else {
            axis = (flag != 0 || fabsf(oy) < fabsf(oz)) ? 1 : 2;
        }
        f32 n[3] = { 0.0f, 0.0f, 0.0f };
        f32 depth;
        if (axis == 0) {
            depth = fabsf(ox);
            n[0] = px < 0.0f ? -1.0f : 1.0f;
        } else if (axis == 1) {
            depth = fabsf(oy);
            n[1] = py < 0.0f ? -1.0f : 1.0f;
        } else {
            depth = fabsf(oz);
            n[2] = pz < 0.0f ? -1.0f : 1.0f;
        }
        // Normal to world space.
        f32 wx = (*(f32*)(a + 0x54) * n[2]) + ((*(f32*)(a + 0x3C) * n[0]) + (*(f32*)(a + 0x48) * n[1]));
        f32 wy = (*(f32*)(a + 0x58) * n[2]) + ((*(f32*)(a + 0x40) * n[0]) + (*(f32*)(a + 0x4C) * n[1]));
        f32 wz = (*(f32*)(a + 0x5C) * n[2]) + ((*(f32*)(a + 0x44) * n[0]) + (*(f32*)(a + 0x50) * n[1]));
        f32 wlen2 = (wz * wz) + ((wx * wx) + (wy * wy));
        f32 ux, uy, uz;
        if (wlen2 == 0.0f) {
            ux = uy = uz = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(wlen2);   // original: frsqrte with two Newton steps
            ux = wx * inv;
            uy = wy * inv;
            uz = wz * inv;
        }
        f32* t = useSecond != 0 ? o2 : o1;
        t[3] = ux;
        t[4] = uy;
        t[5] = uz;
        t[6] = depth;
        f32 cx = t[3] * depth;
        f32 cy = t[4] * depth;
        f32 cz = t[5] * depth;
        t[0] = *(f32*)(c + 0x14) + cx;
        t[1] = *(f32*)(c + 0x18) + cy;
        t[2] = *(f32*)(c + 0x1C) + cz;
        return 1;
    }
    case 4:
        return OrientedBoxesOverlap(a + 0x14, a + 0x6C, a + 0x3C, c + 0x14, c + 0x3C, (f32*)((u8*)o1 + 0xC), (f32*)((u8*)o2 + 0xC));
    case 5: {
        s32 n;
        f32 pos[6];  // up to two hits
        f32 dist[2];
        if (SegmentVsOBBox(a + 0x14, a + 0x6C, a + 0x3C, c + 0x3C, c + 0x48, &n, pos, dist) != 0) {
            if (n > 0) {
                o2[0] = pos[0];
                o2[1] = pos[1];
                o2[2] = pos[2];
                o2[6] = dist[0];
            }
            return 1;
        }
        return 0;
    }
    case 6: {
        s32 n;
        f32 pos[6];  // up to two hits
        f32 dist[2];
        if (RayVsOBBox(a + 0x14, a + 0x6C, a + 0x3C, c + 0x3C, c + 0x48, &n, pos, dist) != 0) {
            if (n > 0) {
                o2[0] = pos[0];
                o2[1] = pos[1];
                o2[2] = pos[2];
                o2[6] = dist[0];
            }
            return 1;
        }
        return 0;
    }
    case 7:
        return OBBoxOverlapsOBBox(a + 0x14, a + 0x6C, a + 0x3C, c + 0x14, c + 0x6C, c + 0x3C);
    default:
        return 0;
    }
}

// 0x801B0D7C
// Same overlap test with the shape roles swapped (type 0 defers to its virtual +0x1C).
s32 CollisionPrimitive_OBBox_Overlaps(u8* arg0, u8* arg1) {
    f32 sp14[3];
    f32 sp8[3];
    switch (*(s32*)(arg1 + 0xC)) {
    case 0:
        return (*(ShapeFn*)(*(u8**)arg1 + 0x1C))(arg1, arg0);
    case 4:
        return OrientedBoxesOverlap(arg0 + 0x14, arg0 + 0x6C, arg0 + 0x3C, arg1 + 0x14, arg1 + 0x3C, sp14, sp8);
    case 7:
        return OBBoxOverlapsOBBox(arg0 + 0x14, arg0 + 0x6C, arg0 + 0x3C, arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C);
    default:
        return 0;
    }
}

// 0x801B0ED4
// Sweep test against the other shape; on a hit with count > 0 writes the hit into arg3 (if arg6) or arg1.
s32 CollisionPrimitive_LineSeg_Collide(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 sp60[6];
    f32 sp48[6];
    f32 sp30[6];
    f32 sp28[2];
    f32 sp20[2];
    f32 sp18[2];
    s32 sp10;
    s32 spC;
    s32 sp8;
    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        if (RayVsAABBox(arg2 + 0x14, arg2 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp10, sp60, sp28) != 0) {
            if (arg6 != 0) {
                if (sp10 > 0) StoreHit(arg3, sp60, sp28[0]);
            } else if (sp10 > 0) {
                StoreHit(arg1, sp60, sp28[0]);
            }
            return 1;
        }
        return 0;
    case 7:
        if (SegmentVsOBBox(arg2 + 0x14, arg2 + 0x6C, arg2 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &spC, sp48, sp20) != 0) {
            if (arg6 != 0) {
                if (spC > 0) StoreHit(arg3, sp48, sp20[0]);
            } else if (spC > 0) {
                StoreHit(arg1, sp48, sp20[0]);
            }
            return 1;
        }
        return 0;
    case 0:
        if (RayVsSphere(*(f32*)(arg2 + 0x3C), arg2 + 0x14, arg0 + 0x3C, arg0 + 0x48, &sp8, sp30, sp18) != 0) {
            if (arg6 != 0) {
                if (sp8 > 0) StoreHit(arg3, sp30, sp18[0]);
            } else if (sp8 > 0) {
                StoreHit(arg1, sp30, sp18[0]);
            }
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

// 0x801B111C
// Same sweep test without writing a hit record: returns the callee result.
s32 CollisionPrimitive_LineSeg_Overlaps(u8* arg0, u8* arg1) {
    f32 sp60[6];
    f32 sp48[6];
    f32 sp30[6];
    f32 sp28[2];
    f32 sp20[2];
    f32 sp18[2];
    s32 sp10;
    s32 spC;
    s32 sp8;
    switch (*(s32*)(arg1 + 0xC)) {
    case 4:
        return RayVsAABBox(arg1 + 0x14, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp10, sp60, sp28);
    case 7:
        return SegmentVsOBBox(arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &spC, sp48, sp20);
    case 0:
        return RayVsSphere(*(f32*)(arg1 + 0x3C), arg1 + 0x14, arg0 + 0x3C, arg0 + 0x48, &sp8, sp30, sp18);
    default:
        return 0;
    }
}

// 0x801B1250
// Variant of CollisionPrimitive_LineSeg_Collide using the second family of sweep routines.
s32 CollisionPrimitive_Ray_Collide(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 sp60[6];
    f32 sp48[6];
    f32 sp30[6];
    f32 sp28[2];
    f32 sp20[2];
    f32 sp18[2];
    s32 sp10;
    s32 spC;
    s32 sp8;
    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        if (RayBoxIntersect(arg2 + 0x14, arg2 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp10, sp60, sp28) != 0) {
            if (arg6 != 0) {
                if (sp10 > 0) StoreHit(arg3, sp60, sp28[0]);
            } else if (sp10 > 0) {
                StoreHit(arg1, sp60, sp28[0]);
            }
            return 1;
        }
        return 0;
    case 7:
        if (RayVsOBBox(arg2 + 0x14, arg2 + 0x6C, arg2 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &spC, sp48, sp20) != 0) {
            if (arg6 != 0) {
                if (spC > 0) StoreHit(arg3, sp48, sp20[0]);
            } else if (spC > 0) {
                StoreHit(arg1, sp48, sp20[0]);
            }
            return 1;
        }
        return 0;
    case 0:
        if (fn_801C3170(*(f32*)(arg2 + 0x3C), arg2 + 0x14, arg0 + 0x3C, arg0 + 0x48, &sp8, sp30, sp18) != 0) {
            if (arg6 != 0) {
                if (sp8 > 0) StoreHit(arg3, sp30, sp18[0]);
            } else if (sp8 > 0) {
                StoreHit(arg1, sp30, sp18[0]);
            }
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

// 0x801B1498
// Same as CollisionPrimitive_LineSeg_Overlaps using the second family of sweep routines (type 0 uses the 4-arg form).
s32 CollisionPrimitive_Ray_Overlaps(u8* arg0, u8* arg1) {
    f32 sp38[6];
    f32 sp20[6];
    f32 sp18[2];
    f32 sp10[2];
    s32 spC;
    s32 sp8;
    switch (*(s32*)(arg1 + 0xC)) {
    case 4:
        return RayBoxIntersect(arg1 + 0x14, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &spC, sp38, sp18);
    case 7:
        return RayVsOBBox(arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp8, sp20, sp10);
    case 0:
        return PointNearRay(arg1 + 0x14, arg0 + 0x3C, arg0 + 0x48, *(f32*)(arg1 + 0x3C));
    default:
        return 0;
    }
}
}

extern "C" {
s32  RaySlabClip(f32* tmin, f32* tmax, f32 dir, f32 dist);  // 0x801C1960
}

extern "C++" {
extern f32   lbl_805FFC70;  // 0x805FFC70 (0.0f)

extern f32   lbl_805FFC74;  // 0x805FFC74 (1.0f)
}

extern "C" {
extern f32 lbl_805FFAE4;  // 0x805FFAE4 (tiny direction epsilon)
}

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

extern "C" {
// 0x801AE9AC
// Slab test of the segment p0 -> p1 against the box (center +/- half) grown by margin. On a hit
// fills out: +0 hit point, +0xC reversed direction, +0x18 remaining distance. Returns 1 on a hit.
s32 SegmentVsAabb(u8* p0, u8* p1, u8* center, u8* half, u8* out, f32 margin) {
    f32 o[3], d[3], mn[3], mx[3], dir[3];
    for (s32 i = 0; i < 3; i++) {
        o[i] = *(f32*)(p0 + i * 4);
        d[i] = *(f32*)(p1 + i * 4) - o[i];
        f32 c = *(f32*)(center + i * 4);
        f32 h = *(f32*)(half + i * 4);
        mn[i] = c - h;
        mx[i] = c + h;
    }
    f32 len2 = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    f32 len = lbl_805FFAB8;
    if (len2 == lbl_805FFAB8) {
        dir[0] = lbl_805FFAB8;
        dir[1] = lbl_805FFAB8;
        dir[2] = lbl_805FFAB8;
    } else {
        if (len2 > lbl_805FFAB8) len = sqrtf(len2);
        f32 inv = lbl_805FFABC / len;
        dir[0] = d[0] * inv;
        dir[1] = d[1] * inv;
        dir[2] = d[2] * inv;
    }
    for (s32 i = 0; i < 3; i++) {
        mn[i] -= margin;
        mx[i] += margin;
    }
    s32 neg[3];
    for (s32 i = 0; i < 3; i++) neg[i] = dir[i] < lbl_805FFAB8 ? 1 : 0;
    for (s32 i = 0; i < 3; i++) {
        if (lbl_805FFAB8 == dir[i]) dir[i] = lbl_805FFAE4;
    }
    f32 inv[3] = { lbl_805FFABC / dir[0], lbl_805FFABC / dir[1], lbl_805FFABC / dir[2] };
    f32 b[6] = { mn[0], mn[1], mn[2], mx[0], mx[1], mx[2] };
    f32 tminX = (b[3 * neg[0] + 0] - o[0]) * inv[0];
    f32 tmaxX = (b[3 * (1 - neg[0]) + 0] - o[0]) * inv[0];
    f32 tmaxY = (b[3 * (1 - neg[1]) + 1] - o[1]) * inv[1];
    f32 tminY = (b[3 * neg[1] + 1] - o[1]) * inv[1];
    if (tminX > tmaxY || tminY > tmaxX) return 0;
    f32 tmin = tminX;
    if (tminY > tmin) tmin = tminY;
    f32 tmax = tmaxX;
    if (tmaxY < tmax) tmax = tmaxY;
    f32 tmaxZ = (b[3 * (1 - neg[2]) + 2] - o[2]) * inv[2];
    f32 tminZ = (b[3 * neg[2] + 2] - o[2]) * inv[2];
    if (tmin > tmaxZ || tminZ > tmax) return 0;
    if (tminZ > tmin) tmin = tminZ;
    f32 t = tmin;
    *(f32*)(out + 0x0) = o[0] + dir[0] * t;
    *(f32*)(out + 0x4) = o[1] + dir[1] * t;
    *(f32*)(out + 0x8) = o[2] + dir[2] * t;
    *(f32*)(out + 0xC) = -dir[0];
    *(f32*)(out + 0x10) = -dir[1];
    *(f32*)(out + 0x14) = -dir[2];
    *(f32*)(out + 0x18) = (lbl_805FFABC - t) * len;
    if (t > -margin && t < len + margin) return 1;
    return 0;
}

// 0x801AEE84
// Segment vs. oriented box. The segment a..b and box centre c are in world space, m is the 3x3
// box orientation (rows at +0, +0xC, +0x18), h the box half extents, margin a slab expansion.
// out receives the hit position (+0), the world normal (+0xC) and the remaining length (+0x18).
// Returns 1 on a hit inside (-margin, length + margin).
s32 SegmentVsObb(u8* a, u8* b, u8* c, u8* h, u8* m, u8* out, f32 margin) {
#define E(i) (*(f32*)(m + (i) * 4))
    f32 d0x = *(f32*)(a + 0x0) - *(f32*)(c + 0x0);
    f32 d0y = *(f32*)(a + 0x4) - *(f32*)(c + 0x4);
    f32 d1x = *(f32*)(b + 0x0) - *(f32*)(c + 0x0);
    f32 d0z = *(f32*)(a + 0x8) - *(f32*)(c + 0x8);
    f32 d1y = *(f32*)(b + 0x4) - *(f32*)(c + 0x4);
    f32 d1z = *(f32*)(b + 0x8) - *(f32*)(c + 0x8);
    // Segment ends in box space.
    f32 l0x = (E(2) * d0z) + ((E(0) * d0x) + (E(1) * d0y));
    f32 l0y = (E(5) * d0z) + ((E(3) * d0x) + (E(4) * d0y));
    f32 l0z = (E(8) * d0z) + ((E(6) * d0x) + (E(7) * d0y));
    f32 l1x = (E(2) * d1z) + ((E(0) * d1x) + (E(1) * d1y));
    f32 l1y = (E(5) * d1z) + ((E(3) * d1x) + (E(4) * d1y));
    f32 l1z = (E(8) * d1z) + ((E(6) * d1x) + (E(7) * d1y));
    f32 dx = l1x - l0x;
    f32 dy = l1y - l0y;
    f32 dz = l1z - l0z;
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    f32 hx = *(f32*)(h + 0x0), hy = *(f32*)(h + 0x4), hz = *(f32*)(h + 0x8);
    f32 box[6];   // min xyz, max xyz
    box[0] = 0.0f - hx;
    box[1] = 0.0f - hy;
    box[2] = 0.0f - hz;
    box[3] = 0.0f + hx;
    box[4] = 0.0f + hy;
    box[5] = 0.0f + hz;
    f32 len = 0.0f;
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        if (len2 > 0.0f) len = len2 * (1.0f / sqrtf(len2));   // original: frsqrte with two Newton steps
        f32 inv = 1.0f / len;
        nx = dx * inv;
        ny = dy * inv;
        nz = dz * inv;
    }
    box[0] -= margin;
    box[1] -= margin;
    box[2] -= margin;
    box[3] += margin;
    box[4] += margin;
    box[5] += margin;
    s32 xneg = nx < 0.0f;
    s32 yneg = ny < 0.0f;
    s32 zneg = nz < 0.0f;
    if (nx == 0.0f) nx = 0.00001f;
    if (ny == 0.0f) ny = 0.00001f;
    if (nz == 0.0f) nz = 0.00001f;
    f32 ix = 1.0f / nx;
    f32 iy = 1.0f / ny;
    f32 iz = 1.0f / nz;
    s32 hit = 0;
    do {
        // Slab test, x then y then z; a negative direction swaps near and far planes.
        f32 txEnter = (box[xneg * 3 + 0] - l0x) * ix;
        f32 txExit = (box[(1 - xneg) * 3 + 0] - l0x) * ix;
        f32 tyExit = (box[(1 - yneg) * 3 + 1] - l0y) * iy;
        f32 tyEnter = (box[yneg * 3 + 1] - l0y) * iy;
        if (txEnter > tyExit || tyEnter > txExit) break;
        if (tyEnter > txEnter) txEnter = tyEnter;
        if (tyExit < txExit) txExit = tyExit;
        f32 tzExit = (box[(1 - zneg) * 3 + 2] - l0z) * iz;
        f32 tzEnter = (box[zneg * 3 + 2] - l0z) * iz;
        if (txEnter > tzExit || tzEnter > txExit) break;
        if (tzEnter > txEnter) txEnter = tzEnter;
        f32 t = txEnter;
        f32 px = l0x + (nx * t);
        f32 py = l0y + (ny * t);
        f32 pz = l0z + (nz * t);
        *(f32*)(out + 0xC) = -nx;
        *(f32*)(out + 0x10) = -ny;
        *(f32*)(out + 0x14) = -nz;
        *(f32*)(out + 0x0) = px;
        *(f32*)(out + 0x4) = py;
        *(f32*)(out + 0x8) = pz;
        *(f32*)(out + 0x18) = (1.0f - t) * len;
        if (t > -margin && t < len + margin) hit = 1;
    } while (0);

    // Rotate the normal and the hit position back to world space (this also runs on a miss,
    // using whatever out holds).
    f32 ox = *(f32*)(out + 0xC), oy = *(f32*)(out + 0x10), oz = *(f32*)(out + 0x14);
    f32 vx = (E(6) * oz) + ((E(0) * ox) + (E(3) * oy));
    f32 vy = (E(7) * oz) + ((E(1) * ox) + (E(4) * oy));
    f32 vz = (E(8) * oz) + ((E(2) * ox) + (E(5) * oy));
    f32 vlen2 = (vz * vz) + ((vx * vx) + (vy * vy));
    f32 wx, wy, wz;
    if (vlen2 == 0.0f) {
        wx = wy = wz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(vlen2);   // original: frsqrte with two Newton steps
        wx = vx * inv;
        wy = vy * inv;
        wz = vz * inv;
    }
    *(f32*)(out + 0xC) = wx;
    *(f32*)(out + 0x10) = wy;
    *(f32*)(out + 0x14) = wz;
    f32 qx = *(f32*)(out + 0x0), qy = *(f32*)(out + 0x4), qz = *(f32*)(out + 0x8);
    f32 rx = (E(6) * qz) + ((E(0) * qx) + (E(3) * qy));
    f32 ry = (E(7) * qz) + ((E(1) * qx) + (E(4) * qy));
    f32 rz = (E(8) * qz) + ((E(2) * qx) + (E(5) * qy));
    *(f32*)(out + 0x0) = rx + *(f32*)(c + 0x0);
    *(f32*)(out + 0x4) = ry + *(f32*)(c + 0x4);
    *(f32*)(out + 0x8) = rz + *(f32*)(c + 0x8);
#undef E
    return hit;
}

// 0x801C217C
// Slab test of a swept segment (arg3 + t*arg4, t in [0,1]) against an oriented box
// (center arg0, half extents arg1, axes arg2). Writes hit count (0..2) to *arg5, entry/exit
// points to arg6[0..5] and entry/exit t to arg7[0..1]. Returns nonzero if the segment intersects.
s32 SegmentVsOBBox(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, s32* arg5, f32* arg6, f32* arg7) {
    f32 d0 = *(f32*)(arg3 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 d1 = *(f32*)(arg3 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 d2 = *(f32*)(arg3 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 v0 = *(f32*)(arg4 + 0x0);
    f32 v1 = *(f32*)(arg4 + 0x4);
    f32 v2 = *(f32*)(arg4 + 0x8);
    f32 tmin = lbl_805FFC70;
    f32 tmax = lbl_805FFC74;
    f32 p0 = d2 * *(f32*)(arg2 + 0x8) + (d0 * *(f32*)(arg2 + 0x0) + d1 * *(f32*)(arg2 + 0x4));
    f32 p1 = d2 * *(f32*)(arg2 + 0x14) + (d0 * *(f32*)(arg2 + 0xC) + d1 * *(f32*)(arg2 + 0x10));
    f32 p2 = d2 * *(f32*)(arg2 + 0x20) + (d0 * *(f32*)(arg2 + 0x18) + d1 * *(f32*)(arg2 + 0x1C));
    f32 q0 = v2 * *(f32*)(arg2 + 0x8) + (v0 * *(f32*)(arg2 + 0x0) + v1 * *(f32*)(arg2 + 0x4));
    f32 q1 = v2 * *(f32*)(arg2 + 0x14) + (v0 * *(f32*)(arg2 + 0xC) + v1 * *(f32*)(arg2 + 0x10));
    f32 q2 = v2 * *(f32*)(arg2 + 0x20) + (v0 * *(f32*)(arg2 + 0x18) + v1 * *(f32*)(arg2 + 0x1C));
    s32 ok0 = 0, ok1 = 0, ok2 = 0, ok3 = 0, ok4 = 0;
    s32 hit;

    if (RaySlabClip(&tmin, &tmax, q0, -p0 - *(f32*)(arg1 + 0x0)) != 0 &&
        RaySlabClip(&tmin, &tmax, -q0, p0 - *(f32*)(arg1 + 0x0)) != 0) {
        ok0 = 1;
    }
    if (ok0 != 0 && RaySlabClip(&tmin, &tmax, q1, -p1 - *(f32*)(arg1 + 0x4)) != 0) ok1 = 1;
    if (ok1 != 0 && RaySlabClip(&tmin, &tmax, -q1, p1 - *(f32*)(arg1 + 0x4)) != 0) ok2 = 1;
    if (ok2 != 0 && RaySlabClip(&tmin, &tmax, q2, -p2 - *(f32*)(arg1 + 0x8)) != 0) ok3 = 1;
    if (ok3 != 0 && RaySlabClip(&tmin, &tmax, -q2, p2 - *(f32*)(arg1 + 0x8)) != 0) ok4 = 1;

    hit = 0;
    if (ok4 != 0 && (tmin != lbl_805FFC70 || tmax != lbl_805FFC74)) hit = 1;

    if (hit != 0) {
        if (tmin > lbl_805FFC70) {
            if (tmax < lbl_805FFC74) {
                *arg5 = 2;
                arg6[0] = *(f32*)(arg3 + 0x0) + *(f32*)(arg4 + 0x0) * tmin;
                arg6[1] = *(f32*)(arg3 + 0x4) + *(f32*)(arg4 + 0x4) * tmin;
                arg6[2] = *(f32*)(arg3 + 0x8) + *(f32*)(arg4 + 0x8) * tmin;
                arg6[3] = *(f32*)(arg3 + 0x0) + *(f32*)(arg4 + 0x0) * tmax;
                arg6[4] = *(f32*)(arg3 + 0x4) + *(f32*)(arg4 + 0x4) * tmax;
                arg6[5] = *(f32*)(arg3 + 0x8) + *(f32*)(arg4 + 0x8) * tmax;
                arg7[0] = tmin;
                arg7[1] = tmax;
                return hit;
            }
            *arg5 = 1;
            arg6[0] = *(f32*)(arg3 + 0x0) + *(f32*)(arg4 + 0x0) * tmin;
            arg6[1] = *(f32*)(arg3 + 0x4) + *(f32*)(arg4 + 0x4) * tmin;
            arg6[2] = *(f32*)(arg3 + 0x8) + *(f32*)(arg4 + 0x8) * tmin;
            arg7[0] = tmin;
            return hit;
        }
        if (tmax < lbl_805FFC74) {
            *arg5 = 1;
            arg6[0] = *(f32*)(arg3 + 0x0) + *(f32*)(arg4 + 0x0) * tmax;
            arg6[1] = *(f32*)(arg3 + 0x4) + *(f32*)(arg4 + 0x4) * tmax;
            arg6[2] = *(f32*)(arg3 + 0x8) + *(f32*)(arg4 + 0x8) * tmax;
            arg7[0] = tmax;
            return hit;
        }
        *arg5 = 0;
        return hit;
    }
    *arg5 = 0;
    return hit;
}

// 0x801E41E4
// Sweeps the segment org -> end against `count` triangles (0x48 bytes each: three vertices at
// +0x18, +0x0, +0xC). Keeps the nearest hit with t < 1: writes hit point (+0), normal (+0xC),
// t (+0x18) and the triangle's tag (+0x44 -> +0x48) to out. Returns 1 on a hit.
s32 SegmentVsTriangles(f32* org, f32* end, u8* tri, s32 count, f32* out) {
    f32 dx = end[0] - org[0];
    f32 dy = end[1] - org[1];
    f32 dz = end[2] - org[2];
    f32 hitPosX = 0.0f, hitPosY = 0.0f, hitPosZ = 0.0f;
    f32 hitNX = 0.0f, hitNY = 0.0f, hitNZ = 0.0f;
    f32 bestT = 1.1f;
    s32 hitTag = 0;

    do {
        f32 v0x = *(f32*)(tri + 0x18);
        f32 v0y = *(f32*)(tri + 0x1C);
        f32 v0z = *(f32*)(tri + 0x20);
        f32 ax = *(f32*)(tri + 0x0) - v0x;
        f32 ay = *(f32*)(tri + 0x4) - v0y;
        f32 az = *(f32*)(tri + 0x8) - v0z;
        f32 bx = *(f32*)(tri + 0xC) - v0x;
        f32 by = *(f32*)(tri + 0x10) - v0y;
        f32 bz = *(f32*)(tri + 0x14) - v0z;

        // h = d x a
        f32 hx = dy * az - dz * ay;
        f32 hy = dz * ax - dx * az;
        f32 hz = dx * ay - dy * ax;
        f32 det = (bz * hz) + ((bx * hx) + (by * hy));

        if (det > 0.00000001f) {
            f32 sx = org[0] - v0x;
            f32 sy = org[1] - v0y;
            f32 sz = org[2] - v0z;
            f32 eps = det * 0.00001f;
            f32 negEps = -eps;
            f32 hiLim = det + eps;
            f32 u = (sz * hz) + ((sx * hx) + (sy * hy));
            if (u >= negEps && u <= hiLim) {
                // q = s x b
                f32 qx = sy * bz - sz * by;
                f32 qy = sz * bx - sx * bz;
                f32 qz = sx * by - sy * bx;
                f32 v = (dz * qz) + ((dx * qx) + (dy * qy));
                if (v >= negEps && (u + v) <= hiLim) {
                    f32 t = ((az * qz) + ((ax * qx) + (ay * qy))) * (1.0f / det);
                    if (t >= 0.0f && t <= 1.0f) {
                        // Triangle normal (b x a), normalised.
                        f32 nx = by * az - bz * ay;
                        f32 ny = bz * ax - bx * az;
                        f32 nz = bx * ay - by * ax;
                        f32 len2 = (nz * nz) + ((nx * nx) + (ny * ny));
                        f32 n0, n1, n2;
                        if (len2 == 0.0f) {
                            n0 = 0.0f;
                            n1 = 0.0f;
                            n2 = 0.0f;
                        } else {
                            f32 inv = RSqrtRefined(len2);
                            n0 = nx * inv;
                            n1 = ny * inv;
                            n2 = nz * inv;
                        }
                        if (t < bestT) {
                            // Degenerate normal falls back to +Z.
                            if (n0 <= 0.0001f && n0 >= -0.0001f && n1 <= 0.0001f && n1 >= -0.0001f &&
                                n2 <= 0.0001f && n2 >= -0.0001f) {
                                n0 = 0.0f;
                                n1 = 0.0f;
                                n2 = 1.0f;
                            }
                            hitPosX = org[0] + dx * t;
                            hitPosY = org[1] + dy * t;
                            hitPosZ = org[2] + dz * t;
                            hitNX = n0;
                            hitNY = n1;
                            hitNZ = n2;
                            bestT = t;
                            hitTag = *(s32*)(tri + 0x44);
                        }
                    }
                }
            }
        }
        count -= 1;
        tri += 0x48;
    } while (count > 0);

    if (bestT <= 1.0f) {
        out[0] = hitPosX;
        out[1] = hitPosY;
        out[2] = hitPosZ;
        out[3] = hitNX;
        out[4] = hitNY;
        out[5] = hitNZ;
        out[6] = bestT;
        *(s32*)((u8*)out + 0x48) = hitTag;
        return 1;
    }
    return 0;
}
}

#include "revolution.h"
#include "game/character.h"
#include "game/node_ref.h"
#include <stddef.h>
#include <stdlib.h>

typedef s32 (*VFn2)(u8*, u8*);

typedef u8   (*CastFn)(u8*, u8*, u8*, u8*, s32, s32, s32);       // ray query vtable +0x14

extern "C" {
extern f32 lbl_805FE794;  // initial "distance" (large)

extern f32 lbl_805FE79C;  // 1.0f

void  BufferFree(void* p);                                        // 0x801D4980

extern u8   lbl_8035FDE0[];        // 0x8035FDE0 (vtable)

extern f32 lbl_805FD300;     // 0x805FD300 (float 0.0)

void   QuatFromMtx(Quat* out, const f32 m[12]);                  // 0x801456E4

extern u8  jumptable_803597C0[];    // 0x803597C0 (+0x40: four Vec3 corner points)

extern f32 gCollisionRefPoints[12];        // 0x803C5498 (four Vec3 points, transformed in place)

extern f32 lbl_803C54C8[3];         // 0x803C54C8

extern f32 lbl_805FB108;            // 0x805FB108

extern f32 lbl_805FB10C;            // 0x805FB10C

extern u8  lbl_805FB110;            // 0x805FB110

void Vec3AddTo(Vec3* v, const Vec3* d);                             // 0x800544FC

void Vec3Rotate(Vec3* out, const f32 m[9], const Vec3* v);          // 0x8005844C

void fn_800526D0(u8* out);                                          // 0x800526D0 (matrix identity)

u8*  Mtx43_GetTranslation(u8* mtx);                                          // 0x800526D4 (matrix translation)

void Mtx34Copy(u8* dst, const u8* src);                           // 0x8005535C

void  Mtx34SetTranslation(u8* mtx, const Vec3* v);                           // 0x800553C0

void QuatToMtx34(f32* q, u8* mtx);                                  // 0x800553DC (quat to matrix)

void fn_800554DC(u8* out, const u8* a, const u8* b);                // 0x800554DC

void Mtx43SetIdentity(u8* out);                                          // 0x800557B4

void Mtx34TransformPoint(f32* out, u8* mtx, const Vec3* v);                 // 0x80055828

s32  Skeleton_FindBoneByHash(u8* p, s32 key);                                   // 0x8018BDE0

u8*  fn_8018C39C(u8* p, s32 idx);                                   // 0x8018C39C

void* fn_801DA798(void* p);                                         // 0x801DA798

u8*  fn_801ACF80(u8* obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);                                          // 0x801ACF80 (vtable thunk, slot 0x10; returns a pointer)

void Mtx_ScaleDiagonal(u8* arg0, u8* arg1);                               // 0x801ACF90

extern f32 lbl_805FFC78;   // 0x805FFC78 (float constant)

extern f32 lbl_805FFC7C;   // 0x805FFC7C (float constant)

extern f32 lbl_805FFC80;   // 0x805FFC80 (float constant, zero)

extern f32 lbl_805FFC98;   // 0x805FFC98 (float constant, one)

s32 PointVsTaperedCapsule(u8* self, void* p_, f32* a, f32* b, f32* out, f32 r, f32 s0, f32 s1);  // 0x800DE780
}

// Returns the entry of list (array at +0xC, count at +0x10) whose id at +0x8 equals id, or NULL.
static u8* ListFindById(u8* list, u32 id) {
    u32 n = *(u32*)(list + 0x10);
    for (u32 i = 0; i < n; i++) {
        u8* arr = *(u8**)(list + 0xC);
        u8* e = *(u8**)(arr + i * 4);
        if (e != NULL && *(u32*)(e + 0x8) == id) {
            return *(u8**)(arr + i * 4);
        }
    }
    return NULL;
}

// Returns the i-th shape of a body, or NULL when out of range.
static u8* BodyShape(u8* body, u32 i) {
    if (i >= *(u32*)(body + 0x28)) return NULL;
    return *(u8**)(*(u8**)(body + 0x24) + i * 4);
}

// Shared tail of the body getters: first shape of the found entry, only if its +0xC is zero.
static void* FirstShapeIfFree(u8* found) {
    u8* shape;
    if (found == NULL) return NULL;
    if (*(u32*)(found + 0x28) == 0) {
        shape = NULL;
    } else {
        shape = **(u8***)(found + 0x24);
    }
    if (shape == NULL) return NULL;
    if (*(s32*)(shape + 0xC) != 0) return NULL;
    return shape;
}

extern "C" {
static f32 Sqrt213(f32 v) { return v <= 0.0f ? 0.0f : sqrtf(v); }
}

extern "C" {
// 0x80054B48
// Places a collision shape's four reference points (gCollisionRefPoints) in the world: builds a 3x3
// matrix plus translation from the shape record arg1 (kind 4: axis-aligned box, kind 7: oriented
// box with rotation matrix at +0x3C and half extents at +0x6C, else identity), transforms the
// points by it, stores the shape position (arg0) and the two extra floats.
void CollisionShape_PlaceRefPoints(u8* arg0, u8* arg1, f32 farg0, f32 farg1) {
    const f32* tbl = (const f32*)(jumptable_803597C0 + 0x40);
    for (s32 i = 0; i < 12; ++i) gCollisionRefPoints[i] = tbl[i];

    f32 m[12];   // 3x3 matrix (row-major, 9 floats) followed by the translation
    switch (*(s32*)(arg1 + 0xC)) {
    case 4: {
        f32 sx = *(f32*)(arg1 + 0x3C) * 2.0f;
        f32 sy = *(f32*)(arg1 + 0x40) * 2.0f;
        f32 sz = *(f32*)(arg1 + 0x44) * 2.0f;
        m[0] = sx;   m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = sy;   m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = sz;
        m[9] = *(f32*)(arg1 + 0x14);
        m[10] = *(f32*)(arg1 + 0x18);
        m[11] = *(f32*)(arg1 + 0x1C);
        break;
    }
    case 7: {
        f32 sx = *(f32*)(arg1 + 0x6C) * 2.0f;
        f32 sy = *(f32*)(arg1 + 0x70) * 2.0f;
        f32 sz = *(f32*)(arg1 + 0x74) * 2.0f;
        Quat q;
        QuatFromMtx(&q, (const f32*)(arg1 + 0x3C));
        f32 qx2 = 2.0f * q.x;
        f32 qy2 = 2.0f * q.y;
        f32 qz2 = 2.0f * q.z;
        f32 xx = qx2 * q.x, xw = qx2 * q.w;
        f32 yy = qy2 * q.y, yw = qy2 * q.w, yx = qy2 * q.x;
        f32 zz = qz2 * q.z, zy = qz2 * q.y, zx = qz2 * q.x, zw = qz2 * q.w;
        // rotation matrix rows, each row i then scaled by the extent s_i
        m[0] = (1.0f - (yy + zz)) * sx;
        m[1] = (yx + zw) * sx;
        m[2] = (zx - yw) * sx;
        m[3] = (yx - zw) * sy;
        m[4] = (1.0f - (xx + zz)) * sy;
        m[5] = (zy + xw) * sy;
        m[6] = (zx + yw) * sz;
        m[7] = (zy - xw) * sz;
        m[8] = (1.0f - (xx + yy)) * sz;
        m[9] = *(f32*)(arg1 + 0x14);
        m[10] = *(f32*)(arg1 + 0x18);
        m[11] = *(f32*)(arg1 + 0x1C);
        break;
    }
    default:
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
        m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
        break;
    }

    for (s32 i = 0; i < 4; ++i) {
        f32* p = gCollisionRefPoints + i * 3;
        f32 x = p[0], y = p[1], z = p[2];
        p[0] = m[9] + (m[6] * z + (m[0] * x + m[3] * y));
        p[1] = m[10] + (m[7] * z + (m[1] * x + m[4] * y));
        p[2] = m[11] + (m[8] * z + (m[2] * x + m[5] * y));
    }

    lbl_803C54C8[0] = *(f32*)(arg0 + 0x0);
    lbl_803C54C8[1] = *(f32*)(arg0 + 0x4);
    lbl_803C54C8[2] = *(f32*)(arg0 + 0x8);
    lbl_805FB110 = 1;
    lbl_805FB108 = farg0;
    lbl_805FB10C = farg1;
}

// 0x80055CD8
// Zeroes a ray-hit record: float fields to 0.0, flag words to 0, and the word at +0x54 to 7.
void RayHitInit(u8* arg0) {
    *(s32*)(arg0 + 0x58) = 0;
    *(f32*)(arg0 + 0x0) = lbl_805FD300;
    *(f32*)(arg0 + 0x4) = lbl_805FD300;
    *(f32*)(arg0 + 0x8) = lbl_805FD300;
    *(f32*)(arg0 + 0xC) = lbl_805FD300;
    *(f32*)(arg0 + 0x10) = lbl_805FD300;
    *(f32*)(arg0 + 0x14) = lbl_805FD300;
    *(f32*)(arg0 + 0x18) = lbl_805FD300;
    *(f32*)(arg0 + 0x1C) = lbl_805FD300;
    *(f32*)(arg0 + 0x20) = lbl_805FD300;
    *(f32*)(arg0 + 0x24) = lbl_805FD300;
    *(f32*)(arg0 + 0x28) = lbl_805FD300;
    *(f32*)(arg0 + 0x2C) = lbl_805FD300;
    *(f32*)(arg0 + 0x30) = lbl_805FD300;
    *(f32*)(arg0 + 0x34) = lbl_805FD300;
    *(f32*)(arg0 + 0x38) = lbl_805FD300;
    *(f32*)(arg0 + 0x3C) = lbl_805FD300;
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    *(s32*)(arg0 + 0x64) = 0;
    *(s32*)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0x50) = 0;
    *(s32*)(arg0 + 0x54) = 7;
}
}

// 0x80055D64
extern "C" void RayQuerySetStart(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x3C) = *(f32*)a4;
    *(f32*)(a3 + 0x40) = *(f32*)(a4 + 4);
    *(f32*)(a3 + 0x44) = *(f32*)(a4 + 8);
}

// 0x800DE5B4
extern "C" void SphereGraph_Construct(u8* a3) {
    *(void**)(a3 + 16) = lbl_8035FDE0;
    if (gCurrentMemPool == -1) return;
    *(s32*)a3 = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 12) = 0;
}

extern "C" {
// 0x800DE5E4
// Buffer object destructor: installs the base vtable, frees the two buffers (+4, +0xC), clears the
// fields and deletes the object when del > 0. Returns the object.
u8* SphereGraph_Delete(u8* p, s32 del) {
    if (p != NULL) {
        void* buf = *(void**)(p + 0x4);
        *(u8**)(p + 0x10) = lbl_8035FDE0;
        if (buf != NULL) BufferFree(buf);
        void* buf2 = *(void**)(p + 0xC);
        if (buf2 != NULL) BufferFree(buf2);
        *(s32*)(p + 0x0) = 0;
        *(s32*)(p + 0x8) = 0;
        *(void**)(p + 0x4) = NULL;
        *(void**)(p + 0xC) = NULL;
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800DE678
// Tests every segment (a byte pair of node indices at +0xC, count at +8, nodes of 0x14 bytes at
// +4) with PointVsTaperedCapsule and keeps the hit with the smallest distance (float at +4 of the 5-float
// result block `best`, preset to 9999). Returns 1 if any segment hit.
s32 SphereGraph_TestSegments(u8* self, void* arg1, f32* best, f32 dt) {
    f32 hit[5];
    s32 found = 0;
    best[1] = 9999.0f;
    for (s32 i = 0; i < *(s32*)(self + 0x8); i++) {
        u8* nodes = *(u8**)(self + 0x4);
        u8* idx = *(u8**)(self + 0xC) + i * 2;
        u8* nodeA = nodes + idx[0] * 0x14;
        u8* nodeB = nodes + idx[1] * 0x14;
        if (PointVsTaperedCapsule(self, arg1, (f32*)(nodeA + 4), (f32*)(nodeB + 4), hit, dt,
                        *(f32*)(nodeA + 0x10), *(f32*)(nodeB + 0x10)) != 0 &&
            hit[1] < best[1]) {
            found = 1;
            best[0] = hit[0];
            best[1] = hit[1];
            best[2] = hit[2];
            best[3] = hit[3];
            best[4] = hit[4];
        }
    }
    return found;
}

// 0x800DE780
// Point-vs-tapered-capsule test: segment a..b with radius lerping from r+s0 to r+s1. Finds the
// closest point on the segment to p; if p is inside the radius there, writes out[1] = distance and
// out[0] = radius - distance (penetration), out[2..4] = segment direction. The end caps are
// tested too (the larger-radius end first). Returns 0 for a degenerate segment, else 1.
s32 PointVsTaperedCapsule(u8* self, void* p_, f32* a, f32* b, f32* out, f32 r, f32 s0, f32 s1) {
    f32* p = (f32*)p_;
    f32 lo = s0 + r;
    f32 hi = s1 + r;
    out[1] = lbl_805FE794;
    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 wx = p[0] - a[0];
    f32 wy = p[1] - a[1];
    f32 wz = p[2] - a[2];
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    if (len2 == 0.0f) return 0;
    out[2] = dx;
    out[3] = dy;
    out[4] = dz;
    f32 t = (wz * dz + (wx * dx + wy * dy)) / len2;
    f32 rad;
    f32 cx, cy, cz;
    if (t < 0.0f) {
        rad = lo;
        cx = a[0];
        cy = a[1];
        cz = a[2];
    } else if (t > lbl_805FE79C) {
        rad = hi;
        cx = b[0];
        cy = b[1];
        cz = b[2];
    } else {
        cx = a[0] + dx * t;
        cy = a[1] + dy * t;
        cz = a[2] + dz * t;
        rad = lo + (hi - lo) * t;
    }
    f32 qx = p[0] - cx;
    f32 qy = p[1] - cy;
    f32 qz = p[2] - cz;
    f32 q2 = qz * qz + (qx * qx + qy * qy);
    if (q2 < rad * rad && q2 < out[1] * out[1]) {
        f32 d = Sqrt213(q2);
        out[1] = d;
        out[0] = rad - d;
    }
    if (lo > hi) {
        f32 vx = a[0] - p[0];
        f32 vy = a[1] - p[1];
        f32 vz = a[2] - p[2];
        f32 k = r + lo;
        if ((vz * vz + (vx * vx + vy * vy)) - k * k <= 0.0f) {
            f32 ex = p[0] - a[0];
            f32 ey = p[1] - a[1];
            f32 ez = p[2] - a[2];
            f32 d = Sqrt213(ez * ez + (ex * ex + ey * ey));
            if (d < out[1]) {
                out[1] = d;
                out[0] = lo - d;
            }
        }
    } else {
        f32 vx = b[0] - p[0];
        f32 vy = b[1] - p[1];
        f32 vz = b[2] - p[2];
        f32 k = r + hi;
        if ((vz * vz + (vx * vx + vy * vy)) - k * k <= 0.0f) {
            f32 ex = p[0] - b[0];
            f32 ey = p[1] - b[1];
            f32 ez = p[2] - b[2];
            f32 d = Sqrt213(ez * ez + (ex * ex + ey * ey));
            if (d < out[1]) {
                out[1] = d;
                out[0] = hi - d;
            }
        }
    }
    return 1;
}

// 0x801ACD08
// Builds the world transform arg2 for the attachment object arg0 at point arg1: when the owner
// (+0x10) has a bone cache the bone matrix (looked up once by the hash at +0x30 and cached at +0x34)
// is applied to arg1 and composed with the owner's matrix; otherwise a transform from the owner's
// position plus the rotated offset is built. The two float arguments are not used by the asm.
void CollisionShape_BuildWorldTransform(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1) {
    u8 m1E0[0x30];
    u8 m1B0[0x30];
    u8 m180[0x30];
    u8 m150[0x30];
    u8 m120[0x30];
    u8 mF0[0x30];
    u8 mC0[0x30];
    u8 m90[0x30];
    u8 m60[0x30];
    u8 m30[0x30];
    Vec3 v20;
    Vec3 v14;
    Vec3 v8;
    u8* bone;

    if (*(s32*)(arg0 + 0x34) == -1) {
        s32 key = *(s32*)(arg0 + 0x30);
        if (key != 0) {
            *(s32*)(arg0 + 0x34) = Skeleton_FindBoneByHash(fn_801ACF80(*(u8**)(arg0 + 0x10), 0, 0, 0, 0, 0, 0, 0), key);
        }
    }
    bone = NULL;
    if (*(s32*)(arg0 + 0x34) != -1 && fn_801ACF80(*(u8**)(arg0 + 0x10), 0, 0, 0, 0, 0, 0, 0) != NULL) {
        bone = fn_8018C39C(fn_801ACF80(*(u8**)(arg0 + 0x10), 0, 0, 0, 0, 0, 0, 0), *(s32*)(arg0 + 0x34));
    }
    if (bone != NULL) {
        fn_800526D0(m1E0);
        if (bone != NULL) {
            const u8* owner;
            Mtx34Copy(m1E0, bone);
            Mtx34TransformPoint((f32*)&v20, m1E0, (const Vec3*)arg1);
            Mtx34SetTranslation(m1E0, &v20);
            u8* skin = *(u8**)(*(u8**)(arg0 + 0x10) + 0x90);
            if (skin != NULL) {
                owner = (const u8*)fn_801DA798(skin);
            } else {
                owner = arg2;
                fn_800526D0(m1B0);
                fn_800526D0(m180);
                Mtx43SetIdentity(mF0);
                Mtx34Copy(m180, mF0);
                Mtx_ScaleDiagonal(m180, *(u8**)(arg0 + 0x10) + 8);
                QuatToMtx34((f32*)(*(u8**)(*(u8**)(arg0 + 0x10) + 0x4) + 0xC), m1B0);
                fn_800554DC(mC0, m180, m1B0);
                Mtx34Copy(arg2, mC0);
                Mtx34SetTranslation(arg2, *(Vec3**)(*(u8**)(arg0 + 0x10) + 0x4));
            }
            fn_800554DC(m90, m1E0, owner);
            Mtx34Copy(arg2, m90);
        }
    } else {
        u8* skin = *(u8**)(*(u8**)(arg0 + 0x10) + 0x90);
        if (skin != NULL) {
            Mtx34Copy(arg2, (const u8*)fn_801DA798(skin));
            Vec3Rotate(&v14, (const f32*)arg2, (const Vec3*)arg1);
            Vec3AddTo((Vec3*)Mtx43_GetTranslation(arg2), &v14);
            return;
        }
        fn_800526D0(m150);
        fn_800526D0(m120);
        Mtx43SetIdentity(m60);
        Mtx34Copy(m120, m60);
        Mtx_ScaleDiagonal(m120, *(u8**)(arg0 + 0x10) + 8);
        QuatToMtx34((f32*)(*(u8**)(*(u8**)(arg0 + 0x10) + 0x4) + 0xC), m150);
        fn_800554DC(m30, m120, m150);
        Mtx34Copy(arg2, m30);
        Vec3Copy((Vec3*)Mtx43_GetTranslation(arg2), *(Vec3**)(*(u8**)(arg0 + 0x10) + 0x4));
        Vec3Rotate(&v8, (const f32*)arg2, (const Vec3*)arg1);
        Vec3AddTo((Vec3*)Mtx43_GetTranslation(arg2), &v8);
    }
}

// 0x801AD6AC
// Box-vs-box penetration test: offset b-a is projected on the axes in rot (three rows of 3 floats at
// +0, +0xC, +0x18) and compared with the half-extents in ext plus margin. On overlap writes the
// hit point (+0), contact normal (+0xC) and depth (+0x18) to out and returns 1.
s32 BoxBoxPenetration(u8* a, u8* ext, u8* rot, u8* b, u8* out, s32 flag, f32 margin) {
    f32 dx = *(f32*)(b + 0x0) - *(f32*)(a + 0x0);
    f32 dy = *(f32*)(b + 0x4) - *(f32*)(a + 0x4);
    f32 dz = *(f32*)(b + 0x8) - *(f32*)(a + 0x8);
    f32 pen[3];
    f32 proj[3];
    proj[0] = *(f32*)(rot + 0x8) * dz + (*(f32*)(rot + 0x0) * dx + *(f32*)(rot + 0x4) * dy);
    proj[1] = *(f32*)(rot + 0x14) * dz + (*(f32*)(rot + 0xc) * dx + *(f32*)(rot + 0x10) * dy);
    proj[2] = *(f32*)(rot + 0x20) * dz + (*(f32*)(rot + 0x18) * dx + *(f32*)(rot + 0x1c) * dy);
    pen[0] = (margin + *(f32*)(ext + 0x0)) - fabsf(proj[0]);
    if (pen[0] < lbl_805FFAC8) return 0;
    pen[1] = (margin + *(f32*)(ext + 0x4)) - fabsf(proj[1]);
    if (pen[1] < lbl_805FFAC8) return 0;
    pen[2] = (margin + *(f32*)(ext + 0x8)) - fabsf(proj[2]);
    if (pen[2] < lbl_805FFAC8) return 0;
    if (pen[2] > lbl_805FFAB8) flag = 0;
    // Pick the axis of least penetration; it becomes the unit axis vector in pen[].
    f32 depth;
    if (fabsf(pen[0]) < fabsf(pen[1])) {
        if (flag != 0 || fabsf(pen[0]) < fabsf(pen[2])) {
            depth = fabsf(pen[0]);
            pen[1] = lbl_805FFAB8;
            pen[2] = lbl_805FFAB8;
            pen[0] = (proj[0] < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        } else {
            depth = fabsf(pen[2]);
            pen[0] = lbl_805FFAB8;
            pen[1] = lbl_805FFAB8;
            pen[2] = (proj[2] < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        }
    } else if (flag != 0 || fabsf(pen[1]) < fabsf(pen[2])) {
        depth = fabsf(pen[1]);
        pen[0] = lbl_805FFAB8;
        pen[2] = lbl_805FFAB8;
        pen[1] = (proj[1] < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
    } else {
        depth = fabsf(pen[2]);
        pen[0] = lbl_805FFAB8;
        pen[1] = lbl_805FFAB8;
        pen[2] = (proj[2] < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
    }
    // World-space normal = rot^T * axis, then normalised (original: frsqrte with two Newton steps).
    f32 nx = *(f32*)(rot + 0x18) * pen[2] + (*(f32*)(rot + 0x0) * pen[0] + *(f32*)(rot + 0xc) * pen[1]);
    f32 ny = *(f32*)(rot + 0x1c) * pen[2] + (*(f32*)(rot + 0x4) * pen[0] + *(f32*)(rot + 0x10) * pen[1]);
    f32 nz = *(f32*)(rot + 0x20) * pen[2] + (*(f32*)(rot + 0x8) * pen[0] + *(f32*)(rot + 0x14) * pen[1]);
    f32 len2 = nz * nz + (nx * nx + ny * ny);
    f32 ux, uy, uz;
    if (lbl_805FFAB8 == len2) {
        ux = uy = uz = lbl_805FFAB8;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        ux = nx * inv;
        uy = ny * inv;
        uz = nz * inv;
    }
    *(f32*)(out + 0xc) = ux;
    *(f32*)(out + 0x10) = uy;
    *(f32*)(out + 0x14) = uz;
    *(f32*)(out + 0x18) = depth;
    *(f32*)(out + 0x0) = *(f32*)(b + 0x0) + ux * depth;
    *(f32*)(out + 0x4) = *(f32*)(b + 0x4) + uy * depth;
    *(f32*)(out + 0x8) = *(f32*)(b + 0x8) + uz * depth;
    return 1;
}

// 0x801B1840
// Finds the entry with id 0x7F20C9C6 (hash not resolved) in the list and returns its first shape.
void* PhysicsBodyGet(void* handle) {
    return FirstShapeIfFree(ListFindById((u8*)handle, 0x7F20C9C6u));
}

// 0x801B18E4
// Same as PhysicsBodyGet for the entry with id 0xF62113D5 ("Base").
void* PhysicsBodyGetBase(u8* list) {
    return FirstShapeIfFree(ListFindById(list, 0xF62113D5u));
}

// 0x801B19C4
// Hit test between two named parts lists. a/b: +0xC array of record pointers, +0x10 count (u32),
// record +8 holds its name hash; the chosen records have +0x1C (enabled byte), +0x20 flags (bit 1 =
// write result), +0x24 part pointer array, +0x28 part count, +4 owner record whose +8 is an id.
// Each enabled part (+0x38 byte != 0) of a is tested against each of b with the part's vfunc 0x14
// (part, &hitA, other, &hitB, c, d, e). The 0x6C-byte hit record layout (outA/outB and locals):
// +0..+0x18 seven f32 (+0x18 = distance), +0x1C..+0x3C nine f32, +0x50 s32, +0x54 s32 = 7,
// +0x58 part, +0x5C owner id, +0x60 owner, +0x64 list record, +0x68 other part.
// Returns 1 on the first pair that collides (results written to outA/outB), else 0.
s32 PhysicsBodyListsCollide(u8* a, u32 hashA, u8* b, u32 hashB, u8* outA, u8* outB, s32 c, s32 d, u8 e) {
    u8* ra = NULL;
    for (u32 i = 0; i < *(u32*)(a + 0x10); i++) {
        u8* rec = *(u8**)(*(u8**)(a + 0xC) + i * 4);
        if (rec != NULL && hashA == *(u32*)(rec + 8)) {
            ra = rec;
            break;
        }
    }
    if (ra == NULL || *(u8*)(ra + 0x1C) == 0) {
        return 0;
    }
    u8* rb = NULL;
    for (u32 i = 0; i < *(u32*)(b + 0x10); i++) {
        u8* rec = *(u8**)(*(u8**)(b + 0xC) + i * 4);
        if (rec != NULL && hashB == *(u32*)(rec + 8)) {
            rb = rec;
            break;
        }
    }
    if (rb == NULL || ra == rb || *(u8*)(rb + 0x1C) == 0) {
        return 0;
    }
    u32 countA = *(u32*)(ra + 0x28);
    u32 countB = *(u32*)(rb + 0x28);
    s32 hit = 0;
    for (u32 ia = 0; ia < countA; ia++) {
        u8* pa = ia >= *(u32*)(ra + 0x28) ? NULL : *(u8**)(*(u8**)(ra + 0x24) + ia * 4);
        if (pa == NULL || *(u8*)(pa + 0x38) == 0) {
            continue;
        }
        for (u32 ib = 0; ib < countB; ib++) {
            u8* pb = ib >= *(u32*)(rb + 0x28) ? NULL : *(u8**)(*(u8**)(rb + 0x24) + ib * 4);
            if (pb == NULL || *(u8*)(pb + 0x38) == 0) {
                continue;
            }
            u32 hitA[0x6C / 4];
            u32 hitB[0x6C / 4];
            u8* hA = (u8*)hitA;
            u8* hB = (u8*)hitB;
            for (s32 k = 0; k <= 0x18; k += 4) {
                *(f32*)(hA + k) = 0.0f;
                *(f32*)(hB + k) = 0.0f;
            }
            for (s32 k = 0x1C; k <= 0x3C; k += 4) {
                *(f32*)(hA + k) = 0.0f;
                *(f32*)(hB + k) = 0.0f;
            }
            *(s32*)(hA + 0x50) = 0;
            *(s32*)(hA + 0x54) = 7;
            *(s32*)(hB + 0x50) = 0;
            *(s32*)(hB + 0x54) = 7;
            for (s32 k = 0x58; k <= 0x68; k += 4) {
                *(s32*)(hA + k) = 0;
                *(s32*)(hB + k) = 0;
            }
            typedef s32 (*TestFn)(u8*, u8*, u8*, u8*, s32, s32, u8);
            TestFn test = *(TestFn*)(*(u8**)pa + 0x14);
            if (test(pa, hA, pb, hB, c, d, e) == 0) {
                continue;
            }
            if ((*(u32*)(ra + 0x20) & 2) && (hit == 0 || *(f32*)(hA + 0x18) < *(f32*)(outA + 0x18))) {
                *(u32*)(outA + 0x5C) = *(u32*)(*(u8**)(rb + 4) + 8);
                *(u8**)(outA + 0x58) = pa;
                *(u8**)(outA + 0x60) = *(u8**)(rb + 4);
                *(u8**)(outA + 0x64) = rb;
                *(u8**)(outA + 0x68) = pb;
                for (s32 k = 0; k <= 0x18; k += 4) {
                    *(f32*)(outA + k) = *(f32*)(hA + k);
                }
            }
            if ((*(u32*)(rb + 0x20) & 2) && (hit == 0 || *(f32*)(hB + 0x18) < *(f32*)(outB + 0x18))) {
                *(u32*)(outB + 0x5C) = *(u32*)(*(u8**)(ra + 4) + 8);
                *(u8**)(outB + 0x58) = pb;
                *(u8**)(outB + 0x60) = *(u8**)(ra + 4);
                *(u8**)(outB + 0x64) = ra;
                *(u8**)(outB + 0x68) = pa;
                for (s32 k = 0; k <= 0x18; k += 4) {
                    *(f32*)(outB + k) = *(f32*)(hB + k);
                }
            }
            hit = 1;
            break;
        }
        if (hit != 0) {
            break;
        }
    }
    return hit;
}

// 0x801B1DD4
// Tests body idA (in listA) against body idB (in listB) shape by shape through the shape vtable
// (slot 0x1C). On a hit fills the contact records outA/outB (when the body has flag 2) and returns 1.
s32 PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit) {
    s32 res = 0;
    u8* a = ListFindById(listA, idA);
    if (a == NULL || *(u8*)(a + 0x1C) == 0) return 0;
    u8* b = ListFindById(listB, idB);
    if (b == NULL || a == b || *(u8*)(b + 0x1C) == 0) return 0;

    u32 na = *(u32*)(a + 0x28);
    u32 nb = *(u32*)(b + 0x28);
    for (u32 i = 0; i < na; i++) {
        u8* x = BodyShape(a, i);
        if (x == NULL || *(u8*)(x + 0x38) == 0) continue;
        for (u32 j = 0; j < nb; j++) {
            u8* y = BodyShape(b, j);
            if (y == NULL || *(u8*)(y + 0x38) == 0) continue;
            if ((*(VFn2*)(*(u8**)x + 0x1C))(x, y) == 0) continue;
            if (*(u32*)(a + 0x20) & 2) {
                *(u32*)(outA + 0x5C) = *(u32*)(*(u8**)(b + 0x4) + 0x8);
                *(u8**)(outA + 0x58) = x;
                *(u8**)(outA + 0x60) = *(u8**)(b + 0x4);
                *(u8**)(outA + 0x64) = b;
                *(u8**)(outA + 0x68) = y;
            }
            if (*(u32*)(b + 0x20) & 2) {
                *(u32*)(outB + 0x5C) = *(u32*)(*(u8**)(a + 0x4) + 0x8);
                *(u8**)(outB + 0x58) = y;
                *(u8**)(outB + 0x60) = *(u8**)(a + 0x4);
                *(u8**)(outB + 0x64) = a;
                *(u8**)(outB + 0x68) = x;
            }
            res = 1;
            if (*(f32*)(b + 0x18) > limit) return 1;
            break;
        }
        if (res != 0) return res;
    }
    return res;
}

// 0x801B203C
// Casts the ray query q through the object list of a world: finds the world entry whose hash (+0x8)
// equals `filter`, then runs the query's virtual test (vtable +0x14) against each active object of
// that entry. A hit fills `hit` / `hit2` (hit entity, entry, object). For query types 5 and 6 the
// closest hit (smallest depth at +0x18) is kept and the search continues over all objects.
BOOL RayQueryCast(u8* q, void* world, u32 filter, u8* hit, u8* hit2) {
    u8* w = (u8*)world;
    if (w == NULL) return 0;
    u8* entry = NULL;
    s32 n = *(s32*)(w + 0x10);
    for (s32 i = 0; i < n; i++) {
        u8* e = *(u8**)(*(u8**)(w + 0xC) + i * 4);
        if (e != NULL && filter == *(u32*)(e + 0x8)) {
            entry = *(u8**)(*(u8**)(w + 0xC) + i * 4);
            break;
        }
    }
    if (entry == NULL || *(u8*)(entry + 0x1C) == 0) return 0;
    BOOL result = 0;
    if (q == NULL) return 0;
    if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u) {
        *(f32*)(hit + 0x18) = 10000000.0f;
    }
    u32 count = *(u32*)(entry + 0x28);
    u32 save[27] = { 0 };   // copy of the hit record while the next object is tested
    for (u32 i = 0; i < count; i++) {
        u8* obj;
        if (i >= *(u32*)(entry + 0x28)) obj = NULL;
        else obj = *(u8**)(*(u8**)(entry + 0x24) + i * 4);
        if (obj == NULL || *(u8*)(obj + 0x38) == 0) continue;
        if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u) memcpy(save, hit, 0x6C);
        if ((*(CastFn*)(*(u8**)q + 0x14))(q, hit, obj, hit2, 0, 0, 0) == 0) continue;
        if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u && *(f32*)(hit + 0x18) > *(f32*)&save[6]) {
            memcpy(hit, save, 0x6C);   // not closer than the previous hit: restore it
        }
        result = 1;
        *(s32*)(hit + 0x5C) = *(s32*)(*(u8**)(entry + 0x4) + 0x8);
        *(u8**)(hit + 0x58) = q;
        *(u8**)(hit + 0x60) = *(u8**)(entry + 0x4);
        *(u8**)(hit + 0x64) = entry;
        *(u8**)(hit + 0x68) = obj;
        *(u8**)(hit2 + 0x5C) = NULL;
        *(u8**)(hit2 + 0x58) = obj;
        *(u8**)(hit2 + 0x60) = NULL;
        *(u8**)(hit2 + 0x64) = NULL;
        *(u8**)(hit2 + 0x68) = q;
        s32 type = *(s32*)(q + 0xC);
        if (type != 6 && type != 5) break;
    }
    return result;
}

// 0x801C10B4
// Oriented-box overlap test (separating axis theorem, 15 axes). Arguments are the two boxes as
// (centre vec3, half extents vec3, 3x3 axis matrix of floats, rows = box axes). Returns 1 when the
// boxes overlap, 0 as soon as a separating axis is found.
s32 OBBoxOverlapsOBBox(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, u8* arg5) {
    const f32* pa = (const f32*)arg0;  // centre A
    const f32* ea = (const f32*)arg1;  // half extents A
    const f32* ra = (const f32*)arg2;  // axes A
    const f32* pb = (const f32*)arg3;  // centre B
    const f32* eb = (const f32*)arg4;  // half extents B
    const f32* rb = (const f32*)arg5;  // axes B

    // cIJ = axisA_I . axisB_J, aIJ = |cIJ|, tAI / tBJ = centre offset projected on axis.
    f32 c00 = ra[2] * rb[2] + (ra[0] * rb[0] + ra[1] * rb[1]);
    f32 c01 = ra[2] * rb[5] + (ra[0] * rb[3] + ra[1] * rb[4]);
    f32 c02 = ra[2] * rb[8] + (ra[0] * rb[6] + ra[1] * rb[7]);
    f32 t0 = pb[0] - pa[0];
    f32 t1 = pb[1] - pa[1];
    f32 t2 = pb[2] - pa[2];
    f32 a00 = fabsf(c00);
    f32 a01 = fabsf(c01);
    f32 a02 = fabsf(c02);
    f32 ta0 = ra[2] * t2 + (ra[0] * t0 + ra[1] * t1);
    if (fabsf(ta0) > a02 * eb[2] + (a00 * eb[0] + a01 * eb[1]) + ea[0]) return 0;

    f32 c10 = ra[5] * rb[2] + (ra[3] * rb[0] + ra[4] * rb[1]);
    f32 c11 = ra[5] * rb[5] + (ra[3] * rb[3] + ra[4] * rb[4]);
    f32 c12 = ra[5] * rb[8] + (ra[3] * rb[6] + ra[4] * rb[7]);
    f32 a10 = fabsf(c10);
    f32 a11 = fabsf(c11);
    f32 a12 = fabsf(c12);
    f32 ta1 = ra[5] * t2 + (ra[3] * t0 + ra[4] * t1);
    if (fabsf(ta1) > a12 * eb[2] + (a10 * eb[0] + a11 * eb[1]) + ea[1]) return 0;

    f32 c20 = ra[8] * rb[2] + (ra[6] * rb[0] + ra[7] * rb[1]);
    f32 c21 = ra[8] * rb[5] + (ra[6] * rb[3] + ra[7] * rb[4]);
    f32 c22 = ra[8] * rb[8] + (ra[6] * rb[6] + ra[7] * rb[7]);
    f32 a20 = fabsf(c20);
    f32 a21 = fabsf(c21);
    f32 a22 = fabsf(c22);
    f32 ta2 = ra[8] * t2 + (ra[6] * t0 + ra[7] * t1);
    if (fabsf(ta2) > a22 * eb[2] + (a20 * eb[0] + a21 * eb[1]) + ea[2]) return 0;

    // Axes of B.
    f32 tb0 = rb[2] * t2 + (rb[0] * t0 + rb[1] * t1);
    if (fabsf(tb0) > a20 * ea[2] + (a00 * ea[0] + a10 * ea[1]) + eb[0]) return 0;
    f32 tb1 = rb[5] * t2 + (rb[3] * t0 + rb[4] * t1);
    if (fabsf(tb1) > a21 * ea[2] + (a01 * ea[0] + a11 * ea[1]) + eb[1]) return 0;
    f32 tb2 = rb[8] * t2 + (rb[6] * t0 + rb[7] * t1);
    if (fabsf(tb2) > a22 * ea[2] + (a02 * ea[0] + a12 * ea[1]) + eb[2]) return 0;

    // Cross products of axes (A_I x B_J).
    if (fabsf(ta2 * c10 - ta1 * c20) > (a20 * ea[1] + a10 * ea[2]) + (a02 * eb[1] + a01 * eb[2])) return 0;
    if (fabsf(ta2 * c11 - ta1 * c21) > (a21 * ea[1] + a11 * ea[2]) + (a02 * eb[0] + a00 * eb[2])) return 0;
    if (fabsf(ta2 * c12 - ta1 * c22) > (a22 * ea[1] + a12 * ea[2]) + (a01 * eb[0] + a00 * eb[1])) return 0;
    if (fabsf(ta0 * c20 - ta2 * c00) > (a20 * ea[0] + a00 * ea[2]) + (a12 * eb[1] + a11 * eb[2])) return 0;
    if (fabsf(ta0 * c21 - ta2 * c01) > (a21 * ea[0] + a01 * ea[2]) + (a12 * eb[0] + a10 * eb[2])) return 0;
    if (fabsf(ta0 * c22 - ta2 * c02) > (a22 * ea[0] + a02 * ea[2]) + (a11 * eb[0] + a10 * eb[1])) return 0;
    if (fabsf(ta1 * c00 - ta0 * c10) > (a10 * ea[0] + a00 * ea[1]) + (a22 * eb[1] + a21 * eb[2])) return 0;
    if (fabsf(ta1 * c01 - ta0 * c11) > (a11 * ea[0] + a01 * ea[1]) + (a22 * eb[0] + a20 * eb[2])) return 0;
    f32 lhs = fabsf(ta1 * c02 - ta0 * c12);
    f32 rhs = (a12 * ea[0] + a02 * ea[1]) + (a21 * eb[0] + a20 * eb[1]);
    return !(lhs > rhs);
}

// 0x801C19F4
// Clips the ray c + d*t against the box centred at a with half extents b (via RaySlabClip per axis
// slab). Writes the number of hits (0..2) to *n, the hit points to pos (3 floats each) and their
// ray parameters to dist.
s32 RayVsAABBox(u8* a, u8* b, u8* c, u8* d, s32* n, f32* pos, f32* dist) {
    f32 vx = *(f32*)(c + 0x0) - *(f32*)(a + 0x0);
    f32 vy = *(f32*)(c + 0x4) - *(f32*)(a + 0x4);
    f32 vz = *(f32*)(c + 0x8) - *(f32*)(a + 0x8);
    f32 dx = *(f32*)(d + 0x0), dy = *(f32*)(d + 0x4), dz = *(f32*)(d + 0x8);
    f32 tmin = lbl_805FFC70;
    f32 tmax = lbl_805FFC74;
    s32 ok = 0;
    if (RaySlabClip(&tmin, &tmax, dx, -vx - *(f32*)(b + 0x0)) != 0 &&
        RaySlabClip(&tmin, &tmax, -dx, vx - *(f32*)(b + 0x0)) != 0 &&
        RaySlabClip(&tmin, &tmax, dy, -vy - *(f32*)(b + 0x4)) != 0 &&
        RaySlabClip(&tmin, &tmax, -dy, vy - *(f32*)(b + 0x4)) != 0 &&
        RaySlabClip(&tmin, &tmax, dz, -vz - *(f32*)(b + 0x8)) != 0 &&
        RaySlabClip(&tmin, &tmax, -dz, vz - *(f32*)(b + 0x8)) != 0) {
        ok = 1;
    }
    s32 hit = ok && (tmin != lbl_805FFC70 || tmax != lbl_805FFC74);
    if (hit) {
        if (tmin > lbl_805FFC70) {
            if (tmax < lbl_805FFC74) {
                *n = 2;
                pos[0] = *(f32*)(c + 0x0) + dx * tmin;
                pos[1] = *(f32*)(c + 0x4) + dy * tmin;
                pos[2] = *(f32*)(c + 0x8) + dz * tmin;
                pos[3] = *(f32*)(c + 0x0) + dx * tmax;
                pos[4] = *(f32*)(c + 0x4) + dy * tmax;
                pos[5] = *(f32*)(c + 0x8) + dz * tmax;
                dist[0] = tmin;
                dist[1] = tmax;
            } else {
                *n = 1;
                pos[0] = *(f32*)(c + 0x0) + dx * tmin;
                pos[1] = *(f32*)(c + 0x4) + dy * tmin;
                pos[2] = *(f32*)(c + 0x8) + dz * tmin;
                dist[0] = tmin;
            }
        } else if (tmax < lbl_805FFC74) {
            *n = 1;
            pos[0] = *(f32*)(c + 0x0) + dx * tmax;
            pos[1] = *(f32*)(c + 0x4) + dy * tmax;
            pos[2] = *(f32*)(c + 0x8) + dz * tmax;
            dist[0] = tmax;
        } else {
            *n = 0;
        }
    } else {
        *n = 0;
    }
    return hit;
}

// 0x801C26A8
// Clips the ray d + e*t against an oriented box: a is the box centre, b the half extents, c the 3x3
// rotation (rows at +0, +0xC, +0x18). The ray is brought into box space and clipped slab by slab.
// Writes the number of hits (0..2) to *n, hit points to pos and ray parameters to dist.
s32 RayVsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, s32* n, f32* pos, f32* dist) {
    f32 mx = *(f32*)(d + 0x0) - *(f32*)(a + 0x0);
    f32 my = *(f32*)(d + 0x4) - *(f32*)(a + 0x4);
    f32 mz = *(f32*)(d + 0x8) - *(f32*)(a + 0x8);
    f32 r00 = *(f32*)(c + 0x00), r01 = *(f32*)(c + 0x04), r02 = *(f32*)(c + 0x08);
    f32 r10 = *(f32*)(c + 0x0C), r11 = *(f32*)(c + 0x10), r12 = *(f32*)(c + 0x14);
    f32 r20 = *(f32*)(c + 0x18), r21 = *(f32*)(c + 0x1C), r22 = *(f32*)(c + 0x20);
    f32 ex = *(f32*)(e + 0x0), ey = *(f32*)(e + 0x4), ez = *(f32*)(e + 0x8);
    f32 lmx = mx * r00 + my * r01 + mz * r02;
    f32 ldx = ex * r00 + ey * r01 + ez * r02;
    f32 lmy = mx * r10 + my * r11 + mz * r12;
    f32 ldy = ex * r10 + ey * r11 + ez * r12;
    f32 lmz = mx * r20 + my * r21 + mz * r22;
    f32 ldz = ex * r20 + ey * r21 + ez * r22;
    f32 tmin = lbl_805FFC7C;
    f32 tmax = lbl_805FFC78;
    s32 ok = 0;
    if (RaySlabClip(&tmin, &tmax, ldx, -lmx - *(f32*)(b + 0x0)) != 0 &&
        RaySlabClip(&tmin, &tmax, -ldx, lmx - *(f32*)(b + 0x0)) != 0 &&
        RaySlabClip(&tmin, &tmax, ldy, -lmy - *(f32*)(b + 0x4)) != 0 &&
        RaySlabClip(&tmin, &tmax, -ldy, lmy - *(f32*)(b + 0x4)) != 0 &&
        RaySlabClip(&tmin, &tmax, ldz, -lmz - *(f32*)(b + 0x8)) != 0 &&
        RaySlabClip(&tmin, &tmax, -ldz, lmz - *(f32*)(b + 0x8)) != 0) {
        ok = 1;
    }
    s32 hit = ok && (tmin != lbl_805FFC7C || tmax != lbl_805FFC78);
    if (hit) {
        if (tmin >= lbl_805FFC70) {
            *n = 2;
            pos[0] = *(f32*)(d + 0x0) + ex * tmin;
            pos[1] = *(f32*)(d + 0x4) + ey * tmin;
            pos[2] = *(f32*)(d + 0x8) + ez * tmin;
            pos[3] = *(f32*)(d + 0x0) + ex * tmax;
            pos[4] = *(f32*)(d + 0x4) + ey * tmax;
            pos[5] = *(f32*)(d + 0x8) + ez * tmax;
            dist[0] = tmin;
            dist[1] = tmax;
        } else {
            *n = 1;
            pos[0] = *(f32*)(d + 0x0) + ex * tmax;
            pos[1] = *(f32*)(d + 0x4) + ey * tmax;
            pos[2] = *(f32*)(d + 0x8) + ez * tmax;
            dist[0] = tmax;
        }
    } else {
        *n = 0;
    }
    return hit;
}

// 0x801C2C60
// Ray/sphere test: sphere centre a, radius r; ray origin b, direction c. Writes the number of hits
// (0..2, only roots with t <= 1 and a hit in front) to *n, optionally the hit points (pos) and ray
// parameters (dist). Returns 1 if the ray hits.
s32 RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist) {
    f32 mx = *(f32*)(b + 0x0) - *(f32*)(a + 0x0);
    f32 my = *(f32*)(b + 0x4) - *(f32*)(a + 0x4);
    f32 mz = *(f32*)(b + 0x8) - *(f32*)(a + 0x8);
    f32 dx = *(f32*)(c + 0x0), dy = *(f32*)(c + 0x4), dz = *(f32*)(c + 0x8);
    f32 A = dx * dx + dy * dy + dz * dz;
    f32 B = mx * dx + my * dy + mz * dz;
    f32 C = mx * mx + my * my + mz * mz - r * r;
    f32 disc = B * B - A * C;
    f32 zero = lbl_805FFC80;
    if (disc < zero) {
        *n = 0;
        return 0;
    }
    if (disc > zero) {
        f32 sq = sqrtf(disc);
        f32 t0 = (-B - sq) * (lbl_805FFC98 / A);
        f32 t1 = (-B + sq) * (lbl_805FFC98 / A);
        if (t0 > lbl_805FFC98 || t1 < lbl_805FFC80) {
            *n = 0;
            return 0;
        }
        if (t0 >= lbl_805FFC80) {
            if (t1 > lbl_805FFC98) {
                *n = 1;
                if (dist) dist[0] = t0;
                if (pos) {
                    pos[0] = *(f32*)(b + 0x0) + dx * t0;
                    pos[1] = *(f32*)(b + 0x4) + dy * t0;
                    pos[2] = *(f32*)(b + 0x8) + dz * t0;
                }
                return 1;
            }
            *n = 2;
            if (dist) { dist[0] = t0; dist[1] = t1; }
            if (pos) {
                pos[0] = *(f32*)(b + 0x0) + dx * t0;
                pos[1] = *(f32*)(b + 0x4) + dy * t0;
                pos[2] = *(f32*)(b + 0x8) + dz * t0;
                pos[3] = *(f32*)(b + 0x0) + dx * t1;
                pos[4] = *(f32*)(b + 0x4) + dy * t1;
                pos[5] = *(f32*)(b + 0x8) + dz * t1;
            }
            return 1;
        }
        *n = 1;
        if (dist) dist[0] = t1;
        if (pos) {
            pos[0] = *(f32*)(b + 0x0) + dx * t1;
            pos[1] = *(f32*)(b + 0x4) + dy * t1;
            pos[2] = *(f32*)(b + 0x8) + dz * t1;
        }
        return 1;
    }
    // Tangent ray: single root.
    if (A == zero) {
        *n = 0;
        return 0;
    }
    f32 t = -B / A;
    if (zero <= t && t <= lbl_805FFC98) {
        *n = 1;
        if (dist) dist[0] = t;
        if (pos) {
            pos[0] = *(f32*)(b + 0x0) + dx * t;
            pos[1] = *(f32*)(b + 0x4) + dy * t;
            pos[2] = *(f32*)(b + 0x8) + dz * t;
        }
        return 1;
    }
    *n = 0;
    return 0;
}
}

typedef s32  (*FnHit)(u8* self, f32* out, u8* shape, f32* hit, s32 a, s32 b, s32 c);  // slot +0x14

typedef void (*FnShapeInit)(u8* self, s32* kind, s32 a, s32 b);                       // slot +0xC

extern "C" {
// 0x801B0E34: defined elsewhere with a single argument (src/engine/draft_801Bb.cpp); the caller in
// CollisionShapes_SweepSegment passes four (this, &kind, 0, 0).
u8*   fn_801B0E34(u8* self, u8* src, s32 n);       // 0x801B0E34 (r4/r5 go on to its init call)

extern f32 lbl_805FE6F0;            // 0x805FE6F0 (0.0)

extern f32 lbl_805FE6F8;            // 0x805FE6F8 (1e20)
}

static inline f32 Rsqrt(f32 v) { return 1.0f / sqrtf(v); }

extern "C" {
// 0x800DB490
// Sweeps the segment a..b (a shape-query object of kind 5) against every sub-shape of every
// shape in arg2 (shape array at +0xC, count at +0x10; sub-shapes at +0x24, count at +0x28) and
// returns the smallest hit distance, 1e20 when nothing is hit.
f32 CollisionShapes_SweepSegment(f32* a, f32* b, u8* arg2) {
    u8 query[0x54];
    s32 kind[3] = { 5, 0, 0 };   // the init reads three words: shape kind 5, then two zero words (stack +0xC4..+0xCC)
    f32 zero = lbl_805FE6F0;
    f32 best = lbl_805FE6F8;
    u8* shape;
    u32 i;
    u32 j;
    fn_801B0E34(query, (u8*)kind, 0);
    (*(FnShapeInit*)(*(u8**)query + 0xC))(query, kind, 0, 0);
    f32 ax = a[0];
    f32 ay = a[1];
    f32 az = a[2];
    *(f32*)(query + 0x3C) = ax;
    *(f32*)(query + 0x40) = ay;
    *(f32*)(query + 0x44) = az;
    *(f32*)(query + 0x48) = b[0] - ax;
    *(f32*)(query + 0x4C) = b[1] - ay;
    *(f32*)(query + 0x50) = b[2] - az;
    u32 count = *(u32*)(arg2 + 0x10);
    for (i = 0; i < count; i++) {
        if (i >= *(u32*)(arg2 + 0x10)) {
            shape = NULL;
        } else {
            shape = ((u8**)*(u8**)(arg2 + 0xC))[i];
        }
        if (shape == NULL) {
            continue;
        }
        f32 nearest = lbl_805FE6F8;
        for (j = 0; j < *(u32*)(shape + 0x28); j++) {
            f32 hit[7];
            f32 out[7];
            for (s32 k = 0; k < 7; k++) {
                hit[k] = zero;
                out[k] = zero;
            }
            u8* sub;
            if (j >= *(u32*)(shape + 0x28)) {
                sub = NULL;
            } else {
                sub = ((u8**)*(u8**)(shape + 0x24))[j];
            }
            if ((*(FnHit*)(*(u8**)sub + 0x14))(sub, out, query, hit, 0, 0, 0) != 0 && hit[6] < nearest) {
                nearest = hit[6];
            }
        }
        if (!(best < nearest)) {
            best = nearest;
        }
    }
    CollisionPrimitive_Delete(query, 0);
    return best;
}

// 0x801443B0
// Gram-Schmidt: orthonormalises the three row vectors of the 3x3 matrix at m (rows at +0, +0xC,
// +0x18), keeping row 0's direction.
void Mat3_Orthonormalize(f32* m) {
    f32 x0 = m[0], y0 = m[1], z0 = m[2];
    f32 inv0 = 1.0f / sqrtf(z0 * z0 + (x0 * x0 + y0 * y0));  // original: frsqrte, two Newton steps
    x0 *= inv0;
    y0 *= inv0;
    z0 *= inv0;
    f32 d1 = z0 * m[5] + (x0 * m[3] + y0 * m[4]);
    m[0] = x0;
    m[1] = y0;
    m[2] = z0;
    f32 x1 = m[3] - x0 * d1;
    f32 y1 = m[4] - y0 * d1;
    f32 z1 = m[5] - z0 * d1;
    m[3] = x1;
    m[4] = y1;
    m[5] = z1;
    f32 inv1 = 1.0f / sqrtf(z1 * z1 + (x1 * x1 + y1 * y1));
    f32 d2 = z0 * m[8] + (x0 * m[6] + y0 * m[7]);
    f32 x2 = m[6] - x0 * d2;
    f32 y2 = m[7] - y0 * d2;
    f32 z2 = m[8] - z0 * d2;
    m[6] = x2;
    m[7] = y2;
    m[8] = z2;
    x1 *= inv1;
    y1 *= inv1;
    z1 *= inv1;
    m[3] = x1;
    m[4] = y1;
    m[5] = z1;
    f32 d3 = z1 * z2 + (x1 * x2 + y1 * y2);
    x2 -= x1 * d3;
    y2 -= y1 * d3;
    z2 -= z1 * d3;
    m[6] = x2;
    m[7] = y2;
    m[8] = z2;
    f32 inv2 = 1.0f / sqrtf(z2 * z2 + (x2 * x2 + y2 * y2));
    m[6] = x2 * inv2;
    m[7] = y2 * inv2;
    m[8] = z2 * inv2;
}

// 0x801ACF80
// Vtable thunk: calls slot 0x10 of the object's vtable with all arguments passed on (tail jump).
u8* fn_801ACF80(u8* obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    typedef u8* (*Fn)(u8*, s32, s32, s32, s32, s32, s32, s32);
    return (*(Fn*)(*(u8**)obj + 0x10))(obj, a1, a2, a3, a4, a5, a6, a7);
}

// 0x801ACF90
// Component-wise scale of the three floats at +0x0, +0x10, +0x20 by arg1[0], arg1[1], arg1[2].
void Mtx_ScaleDiagonal(u8* arg0, u8* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) * *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) * *(f32*)(arg1 + 0x8);
}

// 0x801AD47C
s32 fn_801AD47C(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, f32 farg0) {
    s32 useAxis = arg4;
    f32 dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 ox = (farg0 + *(f32*)(arg1 + 0x0)) - fabsf(dx);
    if (ox < lbl_805FFAB8) {
        return 0;
    }
    f32 oy = (farg0 + *(f32*)(arg1 + 0x4)) - fabsf(dy);
    if (oy < lbl_805FFAB8) {
        return 0;
    }
    f32 oz = (farg0 + *(f32*)(arg1 + 0x8)) - fabsf(dz);
    if (oz < lbl_805FFAB8) {
        return 0;
    }
    if (oz > lbl_805FFAB8) {
        useAxis = 0;
    }

    // Pick the axis of least penetration; nx/ny/nz is the push direction, m the depth.
    f32 m;
    f32 nx;
    f32 ny;
    f32 nz;
    if (fabsf(ox) < fabsf(oy)) {
        if (useAxis != 0 || fabsf(ox) < fabsf(oz)) {
            m = fabsf(ox);
            nx = (dx < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
            ny = lbl_805FFAB8;
            nz = lbl_805FFAB8;
        } else {
            m = fabsf(oz);
            nx = lbl_805FFAB8;
            ny = lbl_805FFAB8;
            nz = (dz < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        }
    } else {
        if (useAxis != 0 || fabsf(oy) < fabsf(oz)) {
            m = fabsf(oy);
            nx = lbl_805FFAB8;
            ny = (dy < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
            nz = lbl_805FFAB8;
        } else {
            m = fabsf(oz);
            nx = lbl_805FFAB8;
            ny = lbl_805FFAB8;
            nz = (dz < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        }
    }

    f32 px = *(f32*)(arg0 + 0x0) + nx * m;
    f32 py = *(f32*)(arg0 + 0x4) + ny * m;
    f32 pz = *(f32*)(arg0 + 0x8) + nz * m;
    *(f32*)(arg3 + 0x0) = px;
    *(f32*)(arg3 + 0x4) = py;
    *(f32*)(arg3 + 0x8) = pz;
    *(f32*)(arg3 + 0xC) = nx;
    *(f32*)(arg3 + 0x10) = ny;
    *(f32*)(arg3 + 0x14) = nz;
    *(f32*)(arg3 + 0x18) = m;
    return 1;
}

// 0x801ADB44
// Moves from point a toward point b until the distance equals farg0 + farg1 (R). Returns 0 when b
// is farther than R, 1 otherwise (also 1 for coincident points, writing nothing). out+0x18 gets
// R - distance. Without an axis (arg3 == 0) out gets the point on the a->b line at distance R
// from b and out+0xC the unit direction; with an axis arg4 the direction is the component of
// a->b perpendicular to it and the point is placed from b along that direction.
// (sqrt is frsqrte + two Newton steps in the original; sqrtf matches to float precision.)
s32 SphereSphere_GetContact(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1) {
    f32 R = farg0 + farg1;
    f32 d[3];
    f32 n[3];
    f32 len;
    s32 tiny = 0;

    d[0] = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    d[1] = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    d[2] = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 d2 = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    f32 diff = d2 - R * R;
    if (d2 <= lbl_805FFAC8 && d2 >= lbl_805FFAE0) {
        tiny = 1;
    }
    if (tiny != 0) {
        return 1;
    }
    if (!(diff <= lbl_805FFAB8)) {
        return 0;
    }

    f32 l2 = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    if (lbl_805FFAB8 == l2) {
        n[0] = lbl_805FFAB8;
        n[1] = lbl_805FFAB8;
        n[2] = lbl_805FFAB8;
    } else {
        f32 inv = (f32)(1.0 / sqrt((f64)l2));
        n[0] = d[0] * inv;
        n[1] = d[1] * inv;
        n[2] = d[2] * inv;
    }
    len = lbl_805FFAB8;
    f32 l2b = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    if (!(l2b <= lbl_805FFAB8)) {
        len = (f32)sqrt((f64)l2b);
    }
    f32 gap = R - len;
    *(f32*)(arg2 + 0x18) = gap;
    if (arg3 != 0) {
        f32 ax = *(f32*)(arg4 + 0x0);
        f32 ay = *(f32*)(arg4 + 0x4);
        f32 az = *(f32*)(arg4 + 0x8);
        f32 dot = d[2] * az + (d[0] * ax + d[1] * ay);
        f32 px = ax * dot;
        f32 py = ay * dot;
        f32 pz = az * dot;
        f32 qx = d[0] - px;
        f32 qy = d[1] - py;
        f32 qz = d[2] - pz;
        f32 q2 = qz * qz + (qx * qx + qy * qy);
        f32 plen = lbl_805FFAB8;
        if (!(q2 <= lbl_805FFAB8)) {
            plen = (f32)sqrt((f64)q2);
        }
        if (lbl_805FFAB8 != plen) {
            qx /= plen;
            qy /= plen;
            qz /= plen;
        }
        f32 h2 = R * R - dot * dot;
        f32 h = lbl_805FFAB8;
        if (!(h2 <= lbl_805FFAB8)) {
            h = (f32)sqrt((f64)h2);
        }
        *(f32*)(arg2 + 0xC) = qx;
        *(f32*)(arg2 + 0x10) = qy;
        *(f32*)(arg2 + 0x14) = qz;
        f32 t = -plen + h;
        f32 ox = qx * t;
        f32 oy = qy * t;
        f32 oz = qz * t;
        *(f32*)(arg2 + 0x0) = *(f32*)(arg1 + 0x0) + ox;
        *(f32*)(arg2 + 0x4) = *(f32*)(arg1 + 0x4) + oy;
        *(f32*)(arg2 + 0x8) = *(f32*)(arg1 + 0x8) + oz;
    } else {
        f32 ox = n[0] * gap;
        f32 oy = n[1] * gap;
        f32 oz = n[2] * gap;
        *(f32*)(arg2 + 0x0) = *(f32*)(arg0 + 0x0) + ox;
        *(f32*)(arg2 + 0x4) = *(f32*)(arg0 + 0x4) + oy;
        *(f32*)(arg2 + 0x8) = *(f32*)(arg0 + 0x8) + oz;
        *(f32*)(arg2 + 0xC) = n[0];
        *(f32*)(arg2 + 0x10) = n[1];
        *(f32*)(arg2 + 0x14) = n[2];
    }
    return 1;
}
}

// 0x801ADF4C
extern "C" u8* fn_801ADF4C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801ADF54
extern "C" u8* fn_801ADF54(u8* a3) {
    return a3 + 0x48;
}

// 0x801ADF5C
// Returns the address of the block at +0x3C.
extern "C" u8* fn_801ADF5C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801ADF64
// Returns the address of the block at +0x48.
extern "C" u8* fn_801ADF64(u8* a3) {
    return a3 + 0x48;
}

extern "C" {
// 0x801AE544
// Tests the segment between arg0 and arg1 against a plane: returns 0 when the squared
// distance is over (farg0 + farg1)^2, else 1 when the dot with the plane normal arg2 is <= farg0.
s32 fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1) {
    f32 sum = farg0 + farg1;
    f32 dx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 distSq = dx * dx + dy * dy + dz * dz - sum * sum;
    if (distSq > lbl_805FFAB8) {
        return 0;
    }
    f32 dot = dx * *(f32*)(arg2 + 0x0) + dy * *(f32*)(arg2 + 0x4) + dz * *(f32*)(arg2 + 0x8);
    return (dot <= farg0) ? 1 : 0;
}

// 0x801AF770
// Sweeps a sphere (radius farg0 + farg1) from arg1 toward arg2 against arg0; on a hit writes the
// contact point (arg3+0), the unit normal (arg3+0xC) and the fraction (arg3+0x18). Returns 0 when
// both candidate fractions lie outside [0,1].
s32 SweepSphereVsSphere(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32 farg0, f32 farg1) {
    f32 dist[2];    // sp10
    s32 count;      // sp8
    f32 pos[6];     // sp58 (two candidate contact points)
    f32 delta[3];   // sp48

    delta[0] = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
    delta[1] = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
    delta[2] = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
    s32 hit = fn_801C3170(farg0 + farg1, arg0, arg1, (u8*)delta, &count, pos, dist);
    if (hit != 0) {
        f32* pp;
        f32 dd;
        if (count > 1) {
            if (dist[0] < dist[1]) {
                pp = pos;
                dd = dist[0];
            } else {
                pp = pos + 3;
                dd = dist[1];
            }
        } else {
            pp = pos;
            dd = dist[0];
        }
        *(f32*)(arg3 + 0x0) = pp[0];
        *(f32*)(arg3 + 0x4) = pp[1];
        *(f32*)(arg3 + 0x8) = pp[2];
        f32 nx = pp[0] - *(f32*)(arg0 + 0x0);
        f32 ny = pp[1] - *(f32*)(arg0 + 0x4);
        f32 nz = pp[2] - *(f32*)(arg0 + 0x8);
        *(f32*)(arg3 + 0xC) = nx;
        *(f32*)(arg3 + 0x10) = ny;
        *(f32*)(arg3 + 0x14) = nz;
        *(f32*)(arg3 + 0x18) = dd;

        f32 ax = *(f32*)(arg3 + 0xC);
        f32 ay = *(f32*)(arg3 + 0x10);
        f32 az = *(f32*)(arg3 + 0x14);
        f32 len2 = (az * az) + ((ax * ax) + (ay * ay));
        f32 n[3];
        if (len2 == 0.0f) {
            n[2] = 0.0f;
            n[1] = 0.0f;
            n[0] = 0.0f;
        } else {
            f32 r = Rsqrt(len2);
            n[0] = ax * r;
            n[1] = ay * r;
            n[2] = az * r;
        }
        *(f32*)(arg3 + 0xC) = n[0];
        *(f32*)(arg3 + 0x10) = n[1];
        *(f32*)(arg3 + 0x14) = n[2];
        if ((dist[0] < 0.0f || dist[0] > 1.0f) && (dist[1] < 0.0f || dist[1] > 1.0f)) hit = 0;
    }
    return hit;
}

// Returns 1 if two boxes (centres arg0/arg2, half extents arg1/arg3) overlap.
// 0x801C08CC
s32 BoxesOverlap(u8* arg0, u8* arg1, u8* arg2, u8* arg3) {
    f32 ax = fabsf(*(f32*)(arg0 + 0x0) - *(f32*)(arg2 + 0x0));
    f32 ay = fabsf(*(f32*)(arg0 + 0x4) - *(f32*)(arg2 + 0x4));
    f32 az = fabsf(*(f32*)(arg0 + 0x8) - *(f32*)(arg2 + 0x8));
    f32 sx = *(f32*)(arg1 + 0x0) + *(f32*)(arg3 + 0x0);
    f32 sy = *(f32*)(arg1 + 0x4) + *(f32*)(arg3 + 0x4);
    f32 sz = *(f32*)(arg1 + 0x8) + *(f32*)(arg3 + 0x8);
    s32 r = 0;
    if (sx >= ax && sy >= ay && sz >= az) r = 1;
    return r;
}

// Separating-axis overlap test of two oriented boxes. arg0/arg3 are the box centres, arg1/arg4
// their half extents, arg2 the 3x3 rotation of box B relative to A (rows at +0/+0xC/+0x18).
// Returns 1 when they overlap; arg6 receives the normalised centre delta and arg5 its negation
// (both optional).
// 0x801C098C
s32 OrientedBoxesOverlap(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, f32* arg5, f32* arg6) {
    f32 dx = *(f32*)(arg3 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 dy = *(f32*)(arg3 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 dz = *(f32*)(arg3 + 0x8) - *(f32*)(arg0 + 0x8);

    // Rotation of box B relative to A (rows) and the extents of A (arg1) / B (arg4).
    f32 a0 = *(f32*)(arg2 + 0x0), a1 = *(f32*)(arg2 + 0x4), a2 = *(f32*)(arg2 + 0x8);
    f32 b0 = *(f32*)(arg2 + 0xC), b1 = *(f32*)(arg2 + 0x10), b2 = *(f32*)(arg2 + 0x14);
    f32 c0 = *(f32*)(arg2 + 0x18), c1 = *(f32*)(arg2 + 0x1C), c2 = *(f32*)(arg2 + 0x20);
    f32 ex = *(f32*)(arg4 + 0x0), ey = *(f32*)(arg4 + 0x4), ez = *(f32*)(arg4 + 0x8);
    f32 hx = *(f32*)(arg1 + 0x0), hy = *(f32*)(arg1 + 0x4), hz = *(f32*)(arg1 + 0x8);

    f32 fa0 = fabsf(a0), fa1 = fabsf(a1), fa2 = fabsf(a2);
    f32 fb0 = fabsf(b0), fb1 = fabsf(b1), fb2 = fabsf(b2);
    f32 fc0 = fabsf(c0), fc1 = fabsf(c1), fc2 = fabsf(c2);

    // Delta projected on the three axes of B.
    f32 pa = a2 * dz + (a0 * dx + a1 * dy);
    if (fabsf(pa) > (fa2 * ez + (fa0 * ex + fa1 * ey)) + hx) return 0;
    f32 pb = b2 * dz + (b0 * dx + b1 * dy);
    if (fabsf(pb) > (fb2 * ez + (fb0 * ex + fb1 * ey)) + hy) return 0;
    f32 cz = c2 * dz;
    f32 pc = cz + (c0 * dx + c1 * dy);
    if (fabsf(pc) > (fc2 * ez + (fc0 * ex + fc1 * ey)) + hz) return 0;

    // Axes of A.
    if (fabsf(dx) > (fc0 * hz + (fa0 * hx + fb0 * hy)) + ex) return 0;
    if (fabsf(dy) > (fc1 * hz + (fa1 * hx + fb1 * hy)) + ey) return 0;
    if (fabsf(dz) > (fc2 * hz + (fa2 * hx + fb2 * hy)) + ez) return 0;

    // Cross-product axes.
    if (fabsf(pc * b0 - pb * c0) > (fc0 * hy + fb0 * hz) + (fa2 * ey + fa1 * ez)) return 0;
    if (fabsf(pc * b1 - pb * c1) > (fc1 * hy + fb1 * hz) + (fa2 * ex + fa0 * ez)) return 0;
    if (fabsf(pc * b2 - pb * c2) > (fc2 * hy + fb2 * hz) + (fa1 * ex + fa0 * ey)) return 0;
    if (fabsf(pa * c0 - pc * a0) > (fc0 * hx + fa0 * hz) + (fb2 * ey + fb1 * ez)) return 0;
    if (fabsf(pa * c1 - pc * a1) > (fc1 * hx + fa1 * hz) + (fb2 * ex + fb0 * ez)) return 0;
    if (fabsf(pa * c2 - pc * a2) > (fc2 * hx + fa2 * hz) + (fb1 * ex + fb0 * ey)) return 0;
    if (fabsf(pb * a0 - pa * b0) > (fb0 * hx + fa0 * hy) + (fc2 * ey + fc1 * ez)) return 0;
    if (fabsf(pb * a1 - pa * b1) > (fb1 * hx + fa1 * hy) + (fc2 * ex + fc0 * ez)) return 0;
    if (fabsf(pb * a2 - pa * b2) > (fb2 * hx + fa2 * hy) + (fc1 * ex + fc0 * ey)) return 0;

    if (arg5 != NULL || arg6 != NULL) {
        f32 nx, ny, nz;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        if (len2 == 0.0f) {
            nx = 0.0f; ny = 0.0f; nz = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            nx = dx * inv; ny = dy * inv; nz = dz * inv;
        }
        if (arg6 != NULL) {
            arg6[0] = nx; arg6[1] = ny; arg6[2] = nz;
        }
        if (arg5 != NULL) {
            arg5[0] = -nx; arg5[1] = -ny; arg5[2] = -nz;
        }
    }
    return 1;
}

// Slab clip helper: narrows the [*arg0, *arg1] parameter range by the constraint
// farg0 * t >= farg1; returns 0 if the range becomes empty.
// 0x801C1960
s32 RaySlabClip(f32* arg0, f32* arg1, f32 farg0, f32 farg1) {
    if (farg0 > lbl_805FFC70) {
        if (farg1 > farg0 * *arg1) return 0;
        if (farg1 > farg0 * *arg0) *arg0 = farg1 / farg0;
        return 1;
    }
    if (farg0 < lbl_805FFC70) {
        if (farg1 > farg0 * *arg0) return 0;
        if (farg1 > farg0 * *arg1) *arg1 = farg1 / farg0;
        return 1;
    }
    return farg1 <= lbl_805FFC70;
}

// Ray vs axis-aligned box: box centre a with half extents e, ray origin b, direction c. Clips the
// parameter range [0, FLT_MAX] with the six slabs (RaySlabClip). *n = 2 (entry and exit, entry
// > 0), 1 (origin inside: only the exit) or 0; dist[] gets the parameters and pos[] the points.
// Returns 1 on a hit.
// 0x801C1E04
s32 RayBoxIntersect(u8* a, u8* e, u8* b, u8* c, s32* n, f32* pos, f32* dist) {
    f32 tmin = 0.0f;
    f32 tmax = 3.4028235e38f;
    f32 dx = *(f32*)(b + 0x0) - *(f32*)(a + 0x0);
    f32 dy = *(f32*)(b + 0x4) - *(f32*)(a + 0x4);
    f32 dz = *(f32*)(b + 0x8) - *(f32*)(a + 0x8);
    f32 cx = *(f32*)(c + 0x0);
    f32 cy = *(f32*)(c + 0x4);
    f32 cz = *(f32*)(c + 0x8);
    s32 ok = 0;
    if (RaySlabClip(&tmin, &tmax, cx, -dx - *(f32*)(e + 0x0)) &&
        RaySlabClip(&tmin, &tmax, -cx, dx - *(f32*)(e + 0x0)) &&
        RaySlabClip(&tmin, &tmax, cy, -dy - *(f32*)(e + 0x4)) &&
        RaySlabClip(&tmin, &tmax, -cy, dy - *(f32*)(e + 0x4)) &&
        RaySlabClip(&tmin, &tmax, cz, -dz - *(f32*)(e + 0x8)) &&
        RaySlabClip(&tmin, &tmax, -cz, dz - *(f32*)(e + 0x8))) {
        ok = 1;
    }
    s32 hit = 0;
    if (ok && (tmin != 0.0f || tmax != 3.4028235e38f)) {
        hit = 1;
    }
    if (!hit) {
        *n = 0;
        return hit;
    }
    if (tmin > 0.0f) {
        *n = 2;
        pos[0] = *(f32*)(b + 0x0) + cx * tmin;
        pos[1] = *(f32*)(b + 0x4) + cy * tmin;
        pos[2] = *(f32*)(b + 0x8) + cz * tmin;
        pos[3] = *(f32*)(b + 0x0) + cx * tmax;
        pos[4] = *(f32*)(b + 0x4) + cy * tmax;
        pos[5] = *(f32*)(b + 0x8) + cz * tmax;
        dist[0] = tmin;
        dist[1] = tmax;
    } else {
        *n = 1;
        pos[0] = *(f32*)(b + 0x0) + cx * tmax;
        pos[1] = *(f32*)(b + 0x4) + cy * tmax;
        pos[2] = *(f32*)(b + 0x8) + cz * tmax;
        dist[0] = tmax;
    }
    return hit;
}

// Like PointNearSegment but for a ray (no end clamp): 1 if point arg0 is within farg0 of arg1 + t*arg2, t >= 0.
// 0x801C3074
s32 PointNearRay(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    f32 dx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 vx = *(f32*)(arg2 + 0x0);
    f32 vy = *(f32*)(arg2 + 0x4);
    f32 vz = *(f32*)(arg2 + 0x8);
    f32 dot = dz * vz + (dx * vx + dy * vy);
    if (!(dot <= lbl_805FFC80)) {
        f32 len2 = vz * vz + (vx * vx + vy * vy);
        f32 t = dot / len2;
        dx = dx - vx * t;
        dy = dy - vy * t;
        dz = dz - vz * t;
    }
    return (dz * dz + (dx * dx + dy * dy)) <= farg0 * farg0;
}

// Ray vs sphere: sphere centre a, ray origin b, direction c, radius r. *n = number of hits
// (0, 1 or 2) with ray parameters in dist[] (if non-null) and hit points in pos[] (if non-null,
// 3 floats each). Only hits with t >= 0 count. Returns 1 if any.
// 0x801C3170
s32 fn_801C3170(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist) {
    f32 r2 = r * r;
    f32 dx = *(f32*)(b + 0x0) - *(f32*)(a + 0x0);
    f32 dy = *(f32*)(b + 0x4) - *(f32*)(a + 0x4);
    f32 dz = *(f32*)(b + 0x8) - *(f32*)(a + 0x8);
    f32 cx = *(f32*)(c + 0x0);
    f32 cy = *(f32*)(c + 0x4);
    f32 cz = *(f32*)(c + 0x8);
    f32 qa = cz * cz + (cx * cx + cy * cy);
    f32 qb = dz * cz + (dx * cx + dy * cy);
    f32 qc = (dz * dz + (dx * dx + dy * dy)) - r2;
    f32 disc = qb * qb - qa * qc;
    if (disc < 0.0f) {
        *n = 0;
        return 0;
    }
    if (disc > 0.0f) {
        f32 root = sqrtf(disc);  // original: frsqrte with two Newton steps
        f32 inv = 1.0f / qa;
        f32 nb = -qb;
        f32 t1 = (nb - root) * inv;
        f32 t2 = (nb + root) * inv;
        if (t1 >= 0.0f) {
            *n = 2;
            if (dist) {
                dist[0] = t1;
                dist[1] = t2;
            }
            if (pos) {
                pos[0] = *(f32*)(b + 0x0) + cx * t1;
                pos[1] = *(f32*)(b + 0x4) + cy * t1;
                pos[2] = *(f32*)(b + 0x8) + cz * t1;
                pos[3] = *(f32*)(b + 0x0) + cx * t2;
                pos[4] = *(f32*)(b + 0x4) + cy * t2;
                pos[5] = *(f32*)(b + 0x8) + cz * t2;
            }
            return 1;
        }
        if (t2 >= 0.0f) {
            *n = 1;
            if (dist) {
                dist[0] = t2;
            }
            if (pos) {
                pos[0] = *(f32*)(b + 0x0) + cx * t2;
                pos[1] = *(f32*)(b + 0x4) + cy * t2;
                pos[2] = *(f32*)(b + 0x8) + cz * t2;
            }
            return 1;
        }
        *n = 0;
        return 0;
    }
    f32 t = -qb / qa;
    if (t >= 0.0f) {
        *n = 1;
        if (dist) {
            dist[0] = t;
        }
        if (pos) {
            pos[0] = *(f32*)(b + 0x0) + cx * t;
            pos[1] = *(f32*)(b + 0x4) + cy * t;
            pos[2] = *(f32*)(b + 0x8) + cz * t;
        }
        return 1;
    }
    *n = 0;
    return 0;
}
}

extern "C" {
extern f32 lbl_805FE6F4;  // 0x805FE6F4 (float constant)

extern f32 lbl_805FE798;  // 0x805FE798 (float constant)

extern f32 lbl_803C6FD0[];  // 0x803C6FD0 (3-float vector)

extern f32 lbl_803C6FF0[];  // 0x803C6FF0 (3-float vector)
}

extern "C" {
// 0x800DB984
// Resets the default vector lbl_803C6FD0.
void fn_800DB984(void) {
    lbl_803C6FD0[0] = lbl_805FE6F0;
    lbl_803C6FD0[1] = lbl_805FE6F4;
    lbl_803C6FD0[2] = lbl_805FE6F0;
}

// 0x800DEC08
// Resets the default vector lbl_803C6FF0.
void fn_800DEC08(void) {
    lbl_803C6FF0[0] = lbl_805FE798;
    lbl_803C6FF0[1] = lbl_805FE79C;
    lbl_803C6FF0[2] = lbl_805FE798;
}
}
