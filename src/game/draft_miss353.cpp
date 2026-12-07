// Bolt/rope particle effect builders and the effect-spawner init (0x801Bxxxx, 0x801Cxxxx, 0x801Exxxx).
#include <string.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

u32   RandomU32(void);                                              // 0x80143460

void  ScalarMul(f32* out, const f32* a, const f32* b);              // 0x80058214
void  ScalarSet(f32* out, f32 v);                                   // 0x80053250
void  ScalarZero(f32* out);                                         // 0x80055E2C

void  Vec3AddTo(Vec3* v, const Vec3* d);                            // 0x800544FC
void  Vec3Copy(Vec3* out, const Vec3* v);                           // 0x80052640

void  Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);        // 0x80053224

void  fn_80052638(void);                                         // 0x80052638 (empty leaf)
void  fn_8005263C(f32* q);                                          // 0x8005263C (quat identity)

void  fn_80054484(Vec3* out, const Vec3* a, const Vec3* b);         // 0x80054484
void   fn_800544B8(f32* out, f32* a, f32* b);                        // 0x800544B8 (out = a - b)
void  fn_800544CC(f32* out);                                        // 0x800544CC (out = 1.0f)
void  QuatRotateVec3(u8* out, u8* q, u8* v);                           // 0x80054650
void  ScalarCopy(u8* out, u8* in);                                 // 0x80054840 (copy float)
f32   fn_800548EC(u8* p);                                           // 0x800548EC

void  fn_800636A0(void);                                            // 0x800636A0 (no-op scalar ctor)

void  fn_80082F0C(u8* a3, f32 f1);                                  // 0x80082F0C

void  fn_80139684(u8* world, f32* pos, f32* out, f32 t);            // 0x80139684

void  fn_8016EB0C(u8* a3, f32 f1, f32 f2);                          // 0x8016EB0C

void  LightningBolt_Setup(u8* bolt, f32* a, f32* b);                        // 0x801BD278

void   fn_801CD680(f32* a, f32* b);                                  // 0x801CD680 (a += b)

u8*   fn_801D6D78(void);                                            // 0x801D6D78 (camera record)
u8*   fn_801EB94C(void* p);                                         // 0x801EB94C (allocates from the pool in p)
u32   Color_ScaleAlpha(u32 color, s32 a);                                // 0x801E3CE0 (scales color alpha by (a+1)/256)
void  fn_801E3A30(u8* obj, f32* m);                                 // 0x801E3A30
void  fn_801E3CCC(u8* out, f32 v);                                  // 0x801E3CCC
s32   SegmentVsTriangles(f32* boxMin, f32* boxMax, u8* shapes, s32 count, f32* out);  // 0x801E41E4
f64   fn_8033F20C(f64 x, f64 y);                                    // 0x8033F20C (pow)

extern u8  gWorldState[];       // 0x803E6D00
extern u8  gCollectedTriangles[];      // 0x803EA0D0 (array of 0x48-byte collision shapes)

extern s32 lbl_8048A830[];      // 0x8048A830 (16 corner masks, built by fn_801E40DC)
extern u8  lbl_8048A870[];      // 0x8048A870 (54 corner indices, built by fn_801E40DC)
extern s32 lbl_805FB330;        // 0x805FB330
extern s8  lbl_805FB8B0;        // 0x805FB8B0 (init guard)
extern f32 lbl_805FB8B4;        // 0x805FB8B4
extern s8  lbl_805FB8B8;        // 0x805FB8B8 (init guard)
extern f32 lbl_805FB8BC;        // 0x805FB8BC
extern s8  lbl_805FB8C0;        // 0x805FB8C0 (init guard)
extern f32 lbl_805FB8C4;        // 0x805FB8C4
}

extern "C" {

// 0x801BCD88
// Midpoint displacement of the bolt's points between indices lo and hi (points are 0xC bytes
// apart from +0x4C): the middle point is the average of the ends plus a random offset in
// +-(scale * obj[0x34] * proto[0x4C]), then both halves recurse with a quarter of the scale.
void Lightning_DisplaceBolt(u8* obj, s32 lo, s32 hi, f32 scale) {
    s32 span = hi - lo;
    s32 mid = lo + ((s32)(((u32)span >> 31) + span) >> 1);
    if (span <= 1) return;

    u8* ph = obj + hi * 0xC;
    u8* pl = obj + lo * 0xC;
    f32 amp = scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
    f32 sx = *(f32*)(pl + 0x4C) + *(f32*)(ph + 0x4C);
    f32 sy = *(f32*)(pl + 0x50) + *(f32*)(ph + 0x50);
    f32 sz = *(f32*)(pl + 0x54) + *(f32*)(ph + 0x54);
    f32 hx = sx * 0.5f;
    f32 hy = sy * 0.5f;
    f32 hz = sz * 0.5f;
    f32 ox = (amp * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp;
    f32 oy = (amp * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp;
    u8* pm = obj + mid * 0xC;
    f32 r = 2.0f * (2.3283064e-10f * (f32)RandomU32());
    *(f32*)(pm + 0x4C) = hx + ox;
    *(f32*)(pm + 0x50) = hy + oy;
    f32 oz = (amp * r) - amp;
    *(f32*)(pm + 0x54) = hz + oz;
    if (span <= 2) return;

    // Lower half (lo..mid).
    s32 span2 = mid - lo;
    s32 mid2 = lo + ((s32)(((u32)span2 >> 31) + span2) >> 1);
    if (span2 > 1) {
        f32 ax = *(f32*)(pl + 0x4C) + *(f32*)(pm + 0x4C);
        f32 ay = *(f32*)(pl + 0x50) + *(f32*)(pm + 0x50);
        f32 az = *(f32*)(pl + 0x54) + *(f32*)(pm + 0x54);
        f32 amp2 = 0.5f * scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
        f32 bx = ax * 0.5f;
        f32 by = ay * 0.5f;
        f32 bz = az * 0.5f;
        f32 px = (amp2 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp2;
        f32 py = (amp2 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp2;
        u8* pq = obj + mid2 * 0xC;
        f32 r2 = 2.0f * (2.3283064e-10f * (f32)RandomU32());
        *(f32*)(pq + 0x4C) = bx + px;
        *(f32*)(pq + 0x50) = by + py;
        *(f32*)(pq + 0x54) = bz + ((amp2 * r2) - amp2);
        if (span2 > 2) {
            Lightning_DisplaceBolt(obj, lo, mid2, 0.5f * (0.5f * scale));
            Lightning_DisplaceBolt(obj, mid2, mid, 0.5f * (0.5f * scale));
        }
    }

    // Upper half (mid..hi).
    s32 span3 = hi - mid;
    s32 mid3 = mid + ((s32)(((u32)span3 >> 31) + span3) >> 1);
    if (span3 > 1) {
        u8* pm2 = obj + mid * 0xC;
        f32 ax = *(f32*)(pm + 0x4C) + *(f32*)(ph + 0x4C);
        f32 ay = *(f32*)(pm2 + 0x50) + *(f32*)(ph + 0x50);
        f32 az = *(f32*)(pm2 + 0x54) + *(f32*)(ph + 0x54);
        f32 amp3 = 0.5f * scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
        f32 bx = ax * 0.5f;
        f32 by = ay * 0.5f;
        f32 bz = az * 0.5f;
        f32 px = (amp3 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp3;
        f32 py = (amp3 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp3;
        u8* pq = obj + mid3 * 0xC;
        f32 r3 = 2.0f * (2.3283064e-10f * (f32)RandomU32());
        *(f32*)(pq + 0x4C) = bx + px;
        *(f32*)(pq + 0x50) = by + py;
        *(f32*)(pq + 0x54) = bz + ((amp3 * r3) - amp3);
        if (span3 > 2) {
            Lightning_DisplaceBolt(obj, mid, mid3, 0.5f * (0.5f * scale));
            Lightning_DisplaceBolt(obj, mid3, hi, 0.5f * (0.5f * scale));
        }
    }
}

// 0x801BEDBC
// Constructor of a bolt: sizes the point list from the prototype (2 + sum of 2^i for i below
// proto[0x30], at most 0x21), sets the end points, a color gradient along the 0x30-byte vertices
// (faded ends, 0x7F alpha next to them), and builds up to 6 child bolts (each with a random life)
// while the depth is below proto[0x38]. `parent` is read only for its word at +0x28.
// Returns the bolt.
u8* LightningBolt_Construct(u8* obj, u8* proto, f32* from, f32* to, u32 depth, u8* parent) {
    *(u8**)obj = proto;
    *(f32*)(obj + 0x1F4) = 0.0f;
    *(s32*)(obj + 0x38) = 2;
    *(f32*)(obj + 0x1F8) = 0.0f;
    *(s32*)(obj + 0x3C) = 0;
    *(u8*)(obj + 0x44) = 0;
    *(u8*)(obj + 0x45) = 0;
    if (parent != NULL) {
        *(s32*)(obj + 0x1FC) = *(s32*)(parent + 0x28);
    } else {
        *(s32*)(obj + 0x1FC) = 0;
    }

    for (u32 i = 0; i < *(u32*)(proto + 0x30); i++) {
        f32 p = (f32)fn_8033F20C(2.0, (f64)(f32)i);
        *(s32*)(obj + 0x38) = *(s32*)(obj + 0x38) + (s32)p;
    }
    if (*(u32*)(obj + 0x38) > 0x21) {
        *(s32*)(obj + 0x38) = 0x21;
    }

    // Clear the point list.
    {
        u8* q = obj;
        for (u32 i = 0; i < *(u32*)(obj + 0x38); i++) {
            *(f32*)(q + 0x4C) = 0.0f;
            *(f32*)(q + 0x50) = 0.0f;
            *(f32*)(q + 0x54) = 0.0f;
            q += 0xC;
        }
    }
    u32 count = *(u32*)(obj + 0x38);
    *(f32*)(obj + 0x4C) = from[0];
    u8* last = obj + (count - 1) * 0xC;
    *(f32*)(obj + 0x50) = from[1];
    *(f32*)(obj + 0x54) = from[2];
    *(f32*)(last + 0x4C) = to[0];
    *(f32*)(last + 0x50) = to[1];
    *(f32*)(last + 0x54) = to[2];

    // Copy the first camera vector, then the second record's vector, and negate both x parts.
    f32* cam = (f32*)fn_801D6D78();
    *(f32*)(obj + 0x1D8) = cam[0];
    *(f32*)(obj + 0x1DC) = cam[1];
    *(f32*)(obj + 0x1E0) = cam[2];
    cam = (f32*)fn_801D6D78();
    *(f32*)(obj + 0x1E4) = cam[3];
    *(f32*)(obj + 0x1E8) = cam[4];
    *(f32*)(obj + 0x1EC) = cam[5];
    *(f32*)(obj + 0x1D8) = -1.0f * *(f32*)(obj + 0x1D8);
    *(f32*)(obj + 0x1E4) = -1.0f * cam[3];

    // Vertex list (0x30 bytes each): position along the bolt in +0/+0x18, color in +8/+0x20.
    u32 n = *(u32*)(obj + 0x38);
    for (u32 i = 0; i < n; i++) {
        f32 t = (f32)i / (f32)(n - 1);
        u8* v = *(u8**)(obj + 0x48) + i * 0x30;
        u32 col = ((u32)proto[5] << 16) | ((u32)proto[4] << 24) | ((u32)proto[6] << 8) | (u32)proto[7];
        *(u32*)(v + 0x8) = col;
        *(u32*)(v + 0x20) = col;
        *(f32*)(v + 0x0) = t;
        *(f32*)(v + 0x4) = 0.0f;
        *(f32*)(v + 0x18) = t;
        *(f32*)(v + 0x1C) = 1.0f;
    }
    u32 faded = ((u32)proto[4] << 24) | ((u32)proto[5] << 16) | ((u32)proto[6] << 8);
    u32 half = faded | 0x7F;
    u8* verts = *(u8**)(obj + 0x48);
    *(u32*)(verts + 0x8) = faded;
    *(u32*)(verts + 0x20) = faded;
    verts = *(u8**)(obj + 0x48) + (*(s32*)(obj + 0x38) - 1) * 0x30;
    *(u32*)(verts + 0x8) = faded;
    *(u32*)(verts + 0x20) = faded;
    verts = *(u8**)(obj + 0x48);
    *(u32*)(verts + 0x38) = half;
    *(u32*)(verts + 0x50) = half;
    verts = *(u8**)(obj + 0x48) + (*(s32*)(obj + 0x38) - 2) * 0x30;
    *(u32*)(verts + 0x8) = half;
    *(u32*)(verts + 0x20) = half;

    *(u32*)(obj + 0x1F0) = depth;
    if (depth < *(u32*)(proto + 0x38) && *(s32*)(proto + 0x34) != 0) {
        u8* slot = obj;
        for (u32 i = 0; i < 6; i++) {
            if (i < (u32)(*(s32*)(proto + 0x34) - (*(s32*)(obj + 0x1F0) - 1))) {
                u8* child = NULL;
                if (proto != NULL) {
                    if (*(s32*)(proto + 0x60) != 0) {
                        child = NULL;
                    } else {
                        child = fn_801EB94C(*(void**)(proto + 0x68));
                        if (child != NULL) {
                            LightningBolt_Construct(child, proto, from, to, depth + 1, NULL);
                            LightningBolt_Setup(child, from, to);
                        }
                    }
                }
                *(u8**)(slot + 0x4) = child;
                if (child != NULL) {
                    u32 pts = *(u32*)(obj + 0x38);
                    f32 hi = 0.75f * (f32)pts;
                    f32 lo = 1.0f + (0.25f * (f32)pts);
                    *(s32*)(slot + 0x1C) = (s32)(lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32())));
                } else {
                    *(s32*)(slot + 0x1C) = -1;
                }
            } else {
                *(u8**)(slot + 0x4) = NULL;
                *(s32*)(slot + 0x1C) = -1;
            }
            slot += 4;
        }
    } else {
        for (u32 i = 0; i < 6; i++) {
            *(u8**)(obj + 0x4 + i * 4) = NULL;
            *(s32*)(obj + 0x1C + i * 4) = -1;
        }
    }
    return obj;
}

// 0x801E361C
// Builds the 16 vertices (0x18 bytes each from +0x50: position, color, u, v) of a 4x4 patch
// from the object's size (+0x38, +0x3C) and orientation: corner vectors are rotated and moved
// to the object position (+0xC), then interpolated across the grid with the shared scalars
// (lazily initialised: 1/3, 1/3, 1.0).
void fn_801E361C(u8* obj) {
    f32 sp140[4];
    Vec3 sp130, sp124, sp118, sp10C, sp100, spF4, spE8;
    Vec3 spDC, spD0, spC4;
    Vec3 spB8, spAC, spA0, sp94;
    Vec3 sp88, sp7C, sp70, sp64, sp58, sp4C, sp40, sp34, sp28;
    f32 sp24, sp10, spC, sp8;
    f32 sp14, sp1C, sp18, sp20;

    if (lbl_805FB8B0 == 0) {
        ScalarSet(&lbl_805FB8B4, 0.33333334f);
        lbl_805FB8B0 = 1;
    }
    if (lbl_805FB8B8 == 0) {
        ScalarSet(&lbl_805FB8BC, 0.33333334f);
        lbl_805FB8B8 = 1;
    }
    if (lbl_805FB8C0 == 0) {
        fn_800544CC(&lbl_805FB8C4);
        lbl_805FB8C0 = 1;
    }
    fn_8005263C(sp140);
    fn_801E3A30(obj, sp140);
    fn_8016EB0C((u8*)&sp130, -0.5f * *(f32*)(obj + 0x38), -0.5f * *(f32*)(obj + 0x3C));
    fn_80082F0C((u8*)&spDC, *(f32*)(obj + 0x38));
    fn_80054484(&sp124, &sp130, &spDC);
    fn_801E3CCC((u8*)&spD0, *(f32*)(obj + 0x3C));
    fn_80054484(&sp118, &sp130, &spD0);
    fn_801E3CCC((u8*)&spC4, *(f32*)(obj + 0x3C));
    fn_80054484(&sp10C, &sp124, &spC4);
    ScalarZero(&sp24);
    fn_80052638();
    fn_80052638();
    fn_80052638();
    fn_800636A0();
    fn_800636A0();
    fn_800636A0();
    fn_800636A0();
    QuatRotateVec3((u8*)&spB8, (u8*)sp140, (u8*)&sp130);
    Vec3Copy(&sp130, &spB8);
    Vec3AddTo(&sp130, (Vec3*)(obj + 0xC));
    QuatRotateVec3((u8*)&spAC, (u8*)sp140, (u8*)&sp124);
    Vec3Copy(&sp124, &spAC);
    Vec3AddTo(&sp124, (Vec3*)(obj + 0xC));
    QuatRotateVec3((u8*)&spA0, (u8*)sp140, (u8*)&sp118);
    Vec3Copy(&sp118, &spA0);
    Vec3AddTo(&sp118, (Vec3*)(obj + 0xC));
    QuatRotateVec3((u8*)&sp94, (u8*)sp140, (u8*)&sp10C);
    Vec3Copy(&sp10C, &sp94);
    Vec3AddTo(&sp10C, (Vec3*)(obj + 0xC));
    u32 color = Color_ScaleAlpha(*(u32*)(obj + 0x48), 0x7F);

    u8* rowFirst = obj + 0x50;
    s32 row = 0;
    s32 rowBytes = 0;
    do {
        u8* rowLast = obj + (row + 3) * 0x18 + 0x50;
        ScalarMul(&sp10, &sp24, &lbl_805FB8B4);
        ScalarCopy((u8*)&sp14, (u8*)&sp10);
        fn_800544B8(&spC, &lbl_805FB8C4, &sp14);
        ScalarCopy((u8*)&sp1C, (u8*)&spC);
        Vec3MulScalar(&sp70, &sp118, &sp14);
        Vec3MulScalar(&sp7C, &sp130, &sp1C);
        fn_80054484(&sp88, &sp7C, &sp70);
        Vec3Copy(&sp100, &sp88);
        Vec3MulScalar(&sp4C, &sp10C, &sp14);
        Vec3MulScalar(&sp58, &sp124, &sp1C);
        fn_80054484(&sp64, &sp58, &sp4C);
        Vec3Copy(&spF4, &sp64);
        *(f32*)(rowFirst + 0x10) = 0.0f;
        *(f32*)(rowFirst + 0x14) = fn_800548EC((u8*)&sp14);
        *(u32*)(rowFirst + 0xC) = color;
        Vec3Copy((Vec3*)rowFirst, &sp100);
        *(f32*)(rowLast + 0x10) = 1.0f;
        *(f32*)(rowLast + 0x14) = fn_800548EC((u8*)&sp14);
        *(u32*)(rowLast + 0xC) = color;
        Vec3Copy((Vec3*)rowLast, &spF4);
        ScalarCopy((u8*)&sp18, (u8*)&lbl_805FB8BC);
        s32 k = 1;
        u8* v = obj + rowBytes + 0x18;
        do {
            fn_801CD680(&sp18, &lbl_805FB8BC);
            fn_800544B8(&sp8, &lbl_805FB8C4, &sp18);
            ScalarCopy((u8*)&sp20, (u8*)&sp8);
            Vec3MulScalar(&sp28, &spF4, &sp18);
            Vec3MulScalar(&sp34, &sp100, &sp20);
            fn_80054484(&sp40, &sp34, &sp28);
            Vec3Copy(&spE8, &sp40);
            *(f32*)(v + 0x60) = fn_800548EC((u8*)&sp18);
            *(f32*)(v + 0x64) = fn_800548EC((u8*)&sp14);
            *(u32*)(v + 0x5C) = color;
            Vec3Copy((Vec3*)(obj + (row + k) * 0x18 + 0x50), &spE8);
            k++;
            v += 0x18;
        } while (k < 3);
        rowFirst += 0x60;
        row += 4;
        rowBytes += 0x60;
        fn_801CD680(&sp24, &lbl_805FB8C4);
    } while (row < 0x10);
}

// 0x801E3CFC
// Moves the 16 corner points (0x18 bytes each from +0x50) of a box with half extents obj+0x18..
// against the world: first sweeps the box with fn_80139684, then for every corner still flagged
// in obj[0x4C] (bits 0x3FFFF; 0x400000 skips everything, 0x200000 skips the sweep once) tests
// the corner's small box against the collision shapes and either moves the corner by the
// resolved offset or clears that corner's mask bits.
void fn_801E3CFC(u8* obj) {
    f32 off[3];
    f32 ext[3];
    f32 boxMin[3];
    f32 boxMax[3];
    // The query record of fn_80139684 (0x6C bytes, as in fn_800D91A8): sixteen floats cleared, 0 at +0x50, 4 at
    // +0x54, five zero words from +0x58. The sweep writes up to +0x4C and reads the two words; three floats here
    // let it write over the neighbouring locals on the PC. The first three floats are the resolved offset.
    u8 rec[0x6C];
    f32* out = (f32*)rec;

    *(u32*)(obj + 0x4C) = *(u32*)(obj + 0x4C) | 0x3FFFF;
    if ((*(u32*)(obj + 0x4C) & 0x400000) != 0) return;

    f32 ex = *(f32*)(obj + 0x18);
    f32 ey = *(f32*)(obj + 0x1C);
    f32 ez = *(f32*)(obj + 0x20);
    f32 s = -*(f32*)(obj + 0x30);
    off[0] = ex * s;
    off[1] = ey * s;
    off[2] = ez * s;
    ext[0] = ex * 2.0f;
    ext[1] = ey * 2.0f;
    ext[2] = ez * 2.0f;
    for (s32 o = 0x00; o < 0x40; o += 4) *(f32*)(rec + o) = 0.0f;
    *(s32*)(rec + 0x50) = 0;
    *(s32*)(rec + 0x54) = 4;
    for (s32 o = 0x58; o < 0x6C; o += 4) *(s32*)(rec + o) = 0;
    if ((*(u32*)(obj + 0x4C) & 0x200000) == 0) {
        f32 pos[3];
        pos[0] = *(f32*)(obj + 0xC) - off[0];
        pos[1] = *(f32*)(obj + 0x10) - off[1];
        pos[2] = *(f32*)(obj + 0x14) - off[2];
        fn_80139684(gWorldState, pos, out, *(f32*)(obj + 0x40));
    } else {
        *(u32*)(obj + 0x4C) = *(u32*)(obj + 0x4C) & 0xFFDFFFFF;
    }

    u8* corner = obj;
    s32* mask = lbl_8048A830;
    for (s32 i = 0; i < 0x10 && (*(u32*)(obj + 0x4C) & 0x3FFFF) != 0; i++) {
        f32 cx = *(f32*)(corner + 0x50);
        f32 cy = *(f32*)(corner + 0x54);
        f32 cz = *(f32*)(corner + 0x58);
        boxMax[0] = cx + ext[0];
        boxMax[1] = cy + ext[1];
        boxMax[2] = cz + ext[2];
        boxMin[0] = cx - ext[0];
        boxMin[1] = cy - ext[1];
        boxMin[2] = cz - ext[2];
        if (SegmentVsTriangles(boxMin, boxMax, gCollectedTriangles, lbl_805FB330, out) != 0) {
            *(f32*)(corner + 0x50) = out[0] + off[0];
            *(f32*)(corner + 0x54) = out[1] + off[1];
            *(f32*)(corner + 0x58) = out[2] + off[2];
        } else {
            *(u32*)(obj + 0x4C) = *(u32*)(obj + 0x4C) & ~(u32)*mask;
        }
        corner += 0x18;
        mask++;
    }
}

// 0x801E3FA8
// Packs the corner indices (3 bytes per set bit of obj[0x4C]) into obj+0x1D0 and stores the
// count at +0x208. All 18 bits set copies the whole 54-byte table (count 0x12); none leaves it empty.
void fn_801E3FA8(u8* obj) {
    u32 bits = *(u32*)(obj + 0x4C) & 0x3FFFF;
    if (bits == 0x3FFFF) {
        *(s32*)(obj + 0x208) = 0x12;
        memcpy(obj + 0x1D0, lbl_8048A870, 0x36);
        return;
    }
    *(s32*)(obj + 0x208) = 0;
    if (bits == 0) return;

    u8* src = lbl_8048A870;
    s32 bit = 0;
    for (s32 i = 0; i < 9; i++) {
        if ((*(u32*)(obj + 0x4C) & (1u << bit)) != 0) {
            s32 n = *(s32*)(obj + 0x208);
            *(u8*)(obj + 0x1D0 + n * 3) = src[0];
            *(u8*)(obj + 0x1D1 + n * 3) = src[1];
            *(u8*)(obj + 0x1D2 + n * 3) = src[2];
            *(s32*)(obj + 0x208) = n + 1;
        }
        bit++;
        if ((*(u32*)(obj + 0x4C) & (1u << bit)) != 0) {
            s32 n = *(s32*)(obj + 0x208);
            *(u8*)(obj + 0x1D0 + n * 3) = src[3];
            *(u8*)(obj + 0x1D1 + n * 3) = src[4];
            *(u8*)(obj + 0x1D2 + n * 3) = src[5];
            *(s32*)(obj + 0x208) = n + 1;
        }
        src += 6;
        bit++;
    }
}

// 0x801E40DC
// Builds the corner tables: for 3 groups of 3 steps it writes 6 corner indices per step into
// lbl_8048A870 (54 bytes) and ORs the step's two mask bits into the 16 corner masks lbl_8048A830.
void fn_801E40DC(void) {
    u8* out = lbl_8048A870;
    s32 bitBase = 0;
    s8 v0 = 0;
    for (s32 g = 0; g < 3; g++) {
        s8 v = v0;
        for (s32 k = 0; k < 3; k++) {
            u32 b0 = 1u << bitBase;
            u32 b1 = 1u << (bitBase + 1);
            u32 i0 = (u8)v;
            u32 i1 = (u8)(v + 1);
            u32 i4 = (u8)(v + 4);
            u32 i5 = (u8)(v + 5);
            out[0] = (u8)v;
            lbl_8048A830[i0] |= b0;
            out[1] = (u8)(v + 1);
            lbl_8048A830[i1] |= b0;
            out[2] = (u8)(v + 4);
            lbl_8048A830[i4] |= b0;
            lbl_8048A830[i4] |= b1;
            out[3] = (u8)(v + 4);
            lbl_8048A830[i1] |= b1;
            out[4] = (u8)(v + 1);
            out[5] = (u8)(v + 5);
            out += 6;
            lbl_8048A830[i5] |= b1;
            bitBase += 2;
            v++;
        }
        v0 += 4;
    }
}

}  // extern "C"
