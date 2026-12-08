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
s32  fn_801C08CC(u8* a, u8* b, u8* c, u8* d);                                             // 0x801C08CC

s32  fn_801C098C(u8* a, u8* b, u8* c, u8* d, u8* e, f32* out0, f32* out1);                // 0x801C098C

s32  OBBoxOverlapsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, u8* f);                               // 0x801C10B4

s32  RayVsAABBox(u8* a, u8* b, u8* c, u8* d, s32* n, f32* pos, f32* dist);                // 0x801C19F4

s32  fn_801C1E04(u8* a, u8* b, u8* c, u8* d, s32* n, f32* pos, f32* dist);                // 0x801C1E04

s32  SegmentVsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, s32* n, f32* pos, f32* dist);         // 0x801C217C

s32  RayVsOBBox(u8* a, u8* b, u8* c, u8* d, u8* e, s32* n, f32* pos, f32* dist);         // 0x801C26A8

s32  RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);                // 0x801C2C60

s32  fn_801C3074(u8* a, u8* b, u8* c, f32 r);                                             // 0x801C3074

s32  fn_801C3170(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);                // 0x801C3170

typedef s32 (*ShapeFn)(u8*, u8*);
}

extern u8 lbl_80383B60[];

extern "C" {
void operator_delete(void* p);

extern f32 lbl_805FFAB8;         // 0x805FFAB8 (float threshold)

void  CollisionShape_BuildWorldTransform(u8* a, u8* b, u8* out, f32 x, f32 y);  // 0x801ACD08

extern f32 lbl_805FFAC0;                         // 0x805FFAC0 (float constant, 1/3)

extern u8 lbl_80383A88[];

extern "C" s32 gCurrentMemPool;

extern f32 lbl_805FFABC;          // 0x805FFABC

extern f32 lbl_805FFAC4;          // 0x805FFAC4

void  MtxFromLocatorRotation(f32 out[12], const void* rot);          // 0x80143CA8

void  fn_801443B0(f32* m);                                           // 0x801443B0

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

s32    fn_801ADB44(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1);   // 0x801ADB44

s32    fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1);     // 0x801AE544

s32    SegmentVsAabb(u8* p0, u8* p1, u8* center, u8* half, u8* out, f32 margin);   // 0x801AE9AC

s32    SegmentVsObb(u8* a, u8* b, u8* c, u8* h, u8* m, u8* out, f32 margin); // 0x801AEE84

s32    fn_801AF770(u8* c, u8* a, u8* b, u8* out, f32 r0, f32 r1); // 0x801AF770 (r7 is overwritten inside)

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
        *(void**)arg0 = lbl_80383B60;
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
    *(void**)arg0 = lbl_80383B60;
    if (gCurrentMemPool != -1) {
        (*(void (**)(u8*, u8*, s32))(*(u8**)arg0 + 0xC))(arg0, src, n);
    }
    *(void**)arg0 = lbl_80383A88;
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
        return fn_801ADB44(arg2 + 0x14, arg0 + 0x14, a, arg4, arg5, *(f32*)(arg2 + 0x3C), *(f32*)(arg0 + 0x3C));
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
// primitives through fn_801C08CC/19F4/1E04/098C. Returns nonzero on contact. arg5 (r8) is not used.
s32 CollisionPrimitive_AABBox_Collide(u8* arg0, f32* arg1, u8* arg2, f32* arg3, s32 arg4, s32 arg5, s32 arg6) {
    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        return fn_801C08CC(arg0 + 0x14, arg0 + 0x3C, arg2 + 0x14, arg2 + 0x3C) != 0;
    case 7:
        return fn_801C098C(arg2 + 0x14, arg2 + 0x6C, arg2 + 0x3C, arg0 + 0x14, arg0 + 0x3C,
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
        if (fn_801C1E04(arg0 + 0x14, arg0 + 0x3C, arg2 + 0x3C, arg2 + 0x48, &n, pos, dist) != 0) {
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
        return fn_801C08CC(arg0 + 0x14, arg0 + 0x3C, arg1 + 0x14, arg1 + 0x3C) != 0;
    case 7:
        return fn_801C098C(arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C, arg0 + 0x14, arg0 + 0x3C, sp14, sp8);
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
        if (unit == 0) fn_801443B0(M);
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
        return fn_801C098C(a + 0x14, a + 0x6C, a + 0x3C, c + 0x14, c + 0x3C, (f32*)((u8*)o1 + 0xC), (f32*)((u8*)o2 + 0xC));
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
        return fn_801C098C(arg0 + 0x14, arg0 + 0x6C, arg0 + 0x3C, arg1 + 0x14, arg1 + 0x3C, sp14, sp8);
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
        if (fn_801C1E04(arg2 + 0x14, arg2 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp10, sp60, sp28) != 0) {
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
        return fn_801C1E04(arg1 + 0x14, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &spC, sp38, sp18);
    case 7:
        return RayVsOBBox(arg1 + 0x14, arg1 + 0x6C, arg1 + 0x3C, arg0 + 0x3C, arg0 + 0x48, &sp8, sp20, sp10);
    case 0:
        return fn_801C3074(arg1 + 0x14, arg0 + 0x3C, arg0 + 0x48, *(f32*)(arg1 + 0x3C));
    default:
        return 0;
    }
}
}

extern "C" {
s32  fn_801C1960(f32* tmin, f32* tmax, f32 dir, f32 dist);  // 0x801C1960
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

    if (fn_801C1960(&tmin, &tmax, q0, -p0 - *(f32*)(arg1 + 0x0)) != 0 &&
        fn_801C1960(&tmin, &tmax, -q0, p0 - *(f32*)(arg1 + 0x0)) != 0) {
        ok0 = 1;
    }
    if (ok0 != 0 && fn_801C1960(&tmin, &tmax, q1, -p1 - *(f32*)(arg1 + 0x4)) != 0) ok1 = 1;
    if (ok1 != 0 && fn_801C1960(&tmin, &tmax, -q1, p1 - *(f32*)(arg1 + 0x4)) != 0) ok2 = 1;
    if (ok2 != 0 && fn_801C1960(&tmin, &tmax, q2, -p2 - *(f32*)(arg1 + 0x8)) != 0) ok3 = 1;
    if (ok3 != 0 && fn_801C1960(&tmin, &tmax, -q2, p2 - *(f32*)(arg1 + 0x8)) != 0) ok4 = 1;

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
