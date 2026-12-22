// Engine 0x801C: UI quad batcher helpers: back-to-front sort of 16-byte sprite records (0x801CAD80)
// and the two particle/billboard-quad emitters (0x801CC928, 0x801CD044) that walk an entity's list
// of nodes and append 4-vertex quads (0x60 bytes) to the shared vertex buffer.
#include <string.h>
#include "types.h"
#include "engine/math.h"

extern "C" {
u8*  ParticleEmitter_GetParticleList(u8* e);                    // 0x801CC8A4 (leaf: node list of an entity, at +0x60)
u8*  ParticleList_GetFirst(u8* list);                 // 0x801CC8AC (leaf: first node of the list, or NULL)
u8*  fn_801CC90C(u8* list, u8* node);       // 0x801CC90C (leaf: next node, or NULL)
s32  GetNodeFlagBit(u8* node, s32 bit);        // 0x801CC8C8 (node flag bit test, flags at +0x98)
s32  GetObjFlagBit(u8* obj, s32 bit);         // 0x801CC8F4 (flag bit test, flags at +0x1A8)
u8*  fn_801CC8E4(u8* node);                 // 0x801CC8E4 (leaf: node + 0x10, color floats)
u8*  fn_801CC8EC(u8* node);                 // 0x801CC8EC (leaf: node + 0x20, size/scale floats)
u8*  fn_801CBD28(u8* e);                    // 0x801CBD28 (leaf: e + 0x10)
f32  fn_801CBD30(u8* obj);                  // 0x801CBD30 (leaf: float at +0x1B0)
s32  fn_801CBD38(u8* obj);                  // 0x801CBD38 (leaf: word at +0x1D4)
s32  fn_801CCDBC(u8* obj);                  // 0x801CCDBC (leaf: word at +0x1A0)
u8*  fn_80067844(u8* e);                    // 0x80067844 (leaf: pointer at +0x5C)
void VertexBatchBegin(void);                     // 0x801CCDC4 (start a new vertex batch)
void VertexBatchEnd(void);                     // 0x801CCFE0 (commit the vertices written so far)
void ParticleQuads_DrawRange(u8* begin, u8* end);       // 0x801CA940 (draw the quads between begin and end)
void fn_801CA7B0(u32 mode);                 // 0x801CA7B0
u32  ParticleColor_PackFloats(const f32* rgba);          // 0x801CCE08 (float color -> packed color)
void PhaseToSinCosApprox(f32* angle, f32* a, f32* b);  // 0x801CCF00
void fn_801CCFAC(f32* out, f32* v);         // 0x801CCFAC (leaf: out = v[1])
void fn_801CCFB8(f32* out, f32* v);         // 0x801CCFB8 (leaf: out = v[0])
void  fn_801CCFC4(u8* vertex, Vec3* pos);    // 0x801CCFC4 (leaf: vertex position at +0xC)
s32  FloatDiffInBounds(f32* a, f32* b);           // 0x801CD648 (|a - b| <= 0.0001)
void  fn_801CD680(f32* a, f32* b);           // 0x801CD680 (leaf: a += b)
void  fn_801CD694(f32* a, f32* b);           // 0x801CD694 (leaf: a *= b)
void AngleSinCos(f32* angle, f32* cosOut, f32* sinOut);  // 0x801CD6A8
void fn_800446BC(void*, int);               // 0x800446BC
void fn_80052638(void);                  // 0x80052638 (empty leaf; the caller passes the vector)
void Vec3Add(Vec3* out, const Vec3* a, const Vec3* b);  // 0x80054484
void  ScalarSub(f32* out, f32* a, f32* b); // 0x800544B8 (leaf: out = a - b)
void ScalarSetOne(f32* out);                 // 0x800544CC (leaf: out = 1.0f)
void  ScalarReciprocal(f32* out, f32* in);        // 0x80058BD4 (leaf: out = 1.0f / in)
s32  fn_80058BE8(const f32* a, const f32* b);  // 0x80058BE8 (a > b)
s32  fn_80058C00(f32 x);                    // 0x80058C00
void Vec3NormalizeInto(Vec3* out, const Vec3* v); // 0x8005C158
void fn_800636A0(void);                     // 0x800636A0 (no-op scalar ctor)
void  fn_80082F20(u8* out, u8* v);           // 0x80082F20 (copies a Vec3)
void fn_80121434(u8* vertex, f32 u, f32 v); // 0x80121434 (vertex u/v)
f32* fn_80148D70(f32* dst, const f32* src); // 0x80148D70 (copies 4 floats, returns dst)
void fn_8016F6F0(f32* out, f32* v);         // 0x8016F6F0 (leaf: out = v[3])
s32  ScalarGreaterEqual(f32* a, f32* b);           // 0x8016F740 (leaf: a >= b)
void fn_801BB338(u8* vertex, u32 color);    // 0x801BB338
void ScalarMul(f32* out, const f32* a, const f32* b);      // 0x80058214
void ScalarSet(f32* out, f32 v);            // 0x80053250
void ScalarZero(f32* out);                  // 0x80055E2C
void Vec3AddTo(Vec3* v, const Vec3* d);     // 0x800544FC
void Vec3Assign(Vec3* out, const Vec3* v);  // 0x80053354
void Vec3Copy(Vec3* out, const Vec3* v);    // 0x80052640
void Vec3Dot(f32* out, const Vec3* a, const Vec3* b);      // 0x800549C0
void Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);  // 0x80053224
void Vec3SetZero(Vec3* out);                // 0x800531A8
void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);     // 0x80053370

extern u8   gParticleCamera[];  // 0x80478570 (camera data: axes at +0xC / +0x18, position at +0x3C)
extern u8   gCamera[];  // 0x8047C640 (camera)
extern s32  lbl_805FB720;    // 0x805FB720
extern s32  lbl_805FB724;    // 0x805FB724
extern u8*  gVertexBatchStart;    // 0x805FB728 (vertex batch start)
extern u8*  gVertexBatchCursor;    // 0x805FB72C (vertex batch write cursor)
extern s8   lbl_805FB730;    // 0x805FB730 (lbl_805FB734 initialized flag)
extern f32  lbl_805FB734;    // 0x805FB734 (fill limit, set to 4.0f on first use)
}

extern "C" {

// 0x801CC928
// Emits a billboard quad for every visible node of the entity's node list (particle-style
// sprites: position/angle in a 4-float record, size/scale in a second one), then draws the batch.
s32 ParticleEmitter_DrawQuads(u8* e) {
    u8* list = ParticleEmitter_GetParticleList(e);
    u8* node = ParticleList_GetFirst(list);
    if (node == 0) {
        gVertexBatchStart = 0;
        gVertexBatchCursor = 0;
        return 0;
    }
    u8* owner = *(u8**)(e + 0x5C);
    s32 a = fn_801CBD38(owner);
    if (lbl_805FB720 != a) {
        lbl_805FB720 = a;
        fn_800446BC(gCamera, a);
    }
    s32 b = fn_801CCDBC(owner);
    if (lbl_805FB724 != b) {
        lbl_805FB724 = b;
        fn_801CA7B0(fn_801CCDBC(owner));
    }
    VertexBatchBegin();
    u8* batchStart = gVertexBatchCursor;
    u8* batchLimit = gVertexBatchStart + 0x390;

    Vec3 origin;
    fn_80052638();
    if (GetObjFlagBit(fn_80067844(e), 0) != 0) {
        Vec3 t;
        fn_80082F20((u8*)&t, fn_801CBD28(e));
        Vec3Copy(&origin, &t);
    } else {
        Vec3 z;
        Vec3SetZero(&z);
        Vec3Copy(&origin, &z);
    }
    if (fn_80058C00(fn_801CBD30(fn_80067844(e))) == 0) {
        Vec3 t, d, nrm, m;
        f32 s;
        fn_80082F20((u8*)&t, fn_801CBD28(e));
        Vec3Sub(&d, &t, (Vec3*)(gParticleCamera + 0x3C));
        Vec3NormalizeInto(&nrm, &d);
        Vec3Copy(&d, &nrm);
        ScalarSet(&s, fn_801CBD30(fn_80067844(e)));
        Vec3MulScalar(&m, &d, &s);
        Vec3AddTo(&origin, &m);
    }
    Vec3 axisA;  // camera axis 0
    Vec3 axisB;  // camera axis 1
    Vec3Assign(&axisA, (Vec3*)(gParticleCamera + 0xC));
    Vec3Assign(&axisB, (Vec3*)(gParticleCamera + 0x18));

    while (node != 0) {
        if (GetNodeFlagBit(node, 3) == 0) {
            f32 rec[4];    // position (xyz) and rotation angle (w)
            f32 size[4];   // scale values: [0] horizontal, [1] vertical
            Vec3 pos, tmp;
            f32 angle, cs, sn, sy, sx;
            // fn_801CC8E0 is an identity leaf (returns the node)
            fn_80148D70(rec, (f32*)node);
            fn_80148D70(size, (f32*)fn_801CC8EC(node));
            u32 color = ParticleColor_PackFloats((f32*)fn_801CC8E4(node));
            fn_80082F20((u8*)&tmp, (u8*)rec);
            Vec3Add(&pos, &tmp, &origin);
            fn_800636A0();
            fn_800636A0();
            fn_8016F6F0(&angle, rec);
            PhaseToSinCosApprox(&angle, &cs, &sn);
            fn_801CCFAC(&sy, size);
            Vec3 t74, t80, t8c, offA;
            Vec3MulScalar(&t74, &axisB, &cs);
            Vec3MulScalar(&t80, &axisA, &sn);
            Vec3Sub(&t8c, &t80, &t74);
            Vec3MulScalar(&offA, &t8c, &sy);
            fn_801CCFB8(&sx, size);
            Vec3 t50, t5c, t68, offB;
            Vec3MulScalar(&t50, &axisB, &sn);
            Vec3MulScalar(&t5c, &axisA, &cs);
            Vec3Add(&t68, &t5c, &t50);
            Vec3MulScalar(&offB, &t68, &sx);
            Vec3 plus, minus;
            Vec3Add(&plus, &pos, &offB);
            Vec3Sub(&minus, &pos, &offB);
            Vec3 v;
            u8* cur;

            Vec3Sub(&v, &plus, &offA);
            cur = gVertexBatchCursor;
            fn_801CCFC4(cur, &v);
            fn_80121434(cur, 0.0f, 0.0f);
            fn_801BB338(cur, color);
            Vec3Add(&v, &plus, &offA);
            cur = gVertexBatchCursor + 0x18;
            fn_801CCFC4(cur, &v);
            fn_80121434(cur, 0.0f, 1.0f);
            fn_801BB338(cur, color);
            Vec3Sub(&v, &minus, &offA);
            cur = gVertexBatchCursor + 0x30;
            fn_801CCFC4(cur, &v);
            fn_80121434(cur, 1.0f, 0.0f);
            fn_801BB338(cur, color);
            Vec3Add(&v, &minus, &offA);
            cur = gVertexBatchCursor + 0x48;
            fn_801CCFC4(cur, &v);
            fn_80121434(cur, 1.0f, 1.0f);
            fn_801BB338(cur, color);

            gVertexBatchCursor = gVertexBatchCursor + 0x60;
            if (gVertexBatchCursor >= batchLimit) {
                VertexBatchEnd();
                ParticleQuads_DrawRange(batchStart, gVertexBatchCursor);
                gVertexBatchStart = 0;
                gVertexBatchCursor = 0;
                VertexBatchBegin();
                batchStart = gVertexBatchCursor;
                batchLimit = gVertexBatchStart + 0x390;
            }
        }
        node = fn_801CC90C(list, node);
    }
    if (gVertexBatchCursor != 0 && gVertexBatchCursor != batchStart) {
        VertexBatchEnd();
        ParticleQuads_DrawRange(batchStart, gVertexBatchCursor);
    }
    gVertexBatchStart = 0;
    gVertexBatchCursor = 0;
    return 0;
}

// 0x801CD044
// Like ParticleEmitter_DrawQuads but only for nodes in front of the plane `ref` (reference record: normal xyz
// and distance w); when `spread` > 0 it also accumulates a coverage value per node and stops
// emitting once that exceeds spread * the fill limit (4.0f).
s32 fn_801CD044(u8* e, u8* ref, f32 spread) {
    u8* list = ParticleEmitter_GetParticleList(e);
    u8* node = ParticleList_GetFirst(list);
    if (node == 0) {
        gVertexBatchStart = 0;
        gVertexBatchCursor = 0;
        return 0;
    }
    u8* owner = *(u8**)(e + 0x5C);
    s32 a = fn_801CBD38(owner);
    if (lbl_805FB720 != a) {
        lbl_805FB720 = a;
        fn_800446BC(gCamera, a);
    }
    s32 b = fn_801CCDBC(owner);
    if (lbl_805FB724 != b) {
        lbl_805FB724 = b;
        fn_801CA7B0(fn_801CCDBC(owner));
    }
    VertexBatchBegin();
    u8* batchStart = gVertexBatchCursor;
    u8* batchLimit = gVertexBatchStart + 0x390;

    Vec3 origin;
    fn_80052638();
    if (GetObjFlagBit(fn_80067844(e), 0) != 0) {
        Vec3 t;
        fn_80082F20((u8*)&t, fn_801CBD28(e));
        Vec3Copy(&origin, &t);
    } else {
        Vec3 z;
        Vec3SetZero(&z);
        Vec3Copy(&origin, &z);
    }
    if (fn_80058C00(fn_801CBD30(fn_80067844(e))) == 0) {
        Vec3 t, d, nrm, m;
        f32 s;
        fn_80082F20((u8*)&t, fn_801CBD28(e));
        Vec3Sub(&d, &t, (Vec3*)(gParticleCamera + 0x3C));
        Vec3NormalizeInto(&nrm, &d);
        Vec3Copy(&d, &nrm);
        ScalarSet(&s, fn_801CBD30(fn_80067844(e)));
        Vec3MulScalar(&m, &d, &s);
        Vec3AddTo(&origin, &m);
    }
    Vec3 axisA;  // camera axis 0
    Vec3 axisB;  // camera axis 1
    Vec3Assign(&axisA, (Vec3*)(gParticleCamera + 0xC));
    Vec3Assign(&axisB, (Vec3*)(gParticleCamera + 0x18));
    f32 coverage;
    ScalarZero(&coverage);

    while (node != 0) {
        if (GetNodeFlagBit(node, 3) == 0) {
            f32 rec[4];    // position (xyz) and rotation angle (w)
            f32 size[4];   // scale values: [0] horizontal, [1] vertical
            Vec3 pos, tmp, refDir;
            f32 dist, refW, depth, zero;
            // fn_801CC8E0 is an identity leaf (returns the node)
            fn_80148D70(rec, (f32*)node);
            fn_80082F20((u8*)&tmp, (u8*)rec);
            Vec3Add(&pos, &tmp, &origin);
            fn_80082F20((u8*)&refDir, ref);
            Vec3Dot(&dist, &pos, &refDir);
            fn_8016F6F0(&refW, (f32*)ref);
            ScalarSub(&depth, &refW, &dist);
            ScalarZero(&zero);
            if (ScalarGreaterEqual(&depth, &zero) != 0) {
                fn_80148D70(size, (f32*)fn_801CC8EC(node));
                u32 color = ParticleColor_PackFloats((f32*)fn_801CC8E4(node));
                if (spread > 0.0f) {
                    f32 minusOne;
                    ScalarSet(&minusOne, -1.0f);
                    if (FloatDiffInBounds(&depth, &minusOne) == 0) {
                        f32 one, inv, sy, sx, prod, prod2, lim, limScaled;
                        if (lbl_805FB730 == 0) {
                            ScalarSet(&lbl_805FB734, 4.0f);
                            lbl_805FB730 = 1;
                        }
                        ScalarSetOne(&one);
                        fn_801CD680(&depth, &one);
                        fn_801CD694(&depth, &depth);
                        ScalarReciprocal(&inv, &depth);
                        fn_801CCFAC(&sy, size);
                        fn_801CCFB8(&sx, size);
                        ScalarMul(&prod, &sx, &sy);
                        ScalarMul(&prod2, &prod, &inv);
                        fn_801CD680(&coverage, &prod2);
                        ScalarSet(&lim, spread);
                        ScalarMul(&limScaled, &lim, &lbl_805FB734);
                        if (fn_80058BE8(&coverage, &limScaled) != 0) {
                            // coverage exceeded the limit: stop emitting
                            break;
                        }
                    }
                }
                f32 angle, cs, sn, sy, sx;
                fn_800636A0();
                fn_800636A0();
                fn_8016F6F0(&angle, rec);
                AngleSinCos(&angle, &cs, &sn);
                fn_801CCFAC(&sy, size);
                Vec3 t74, t80, t8c, offA;
                Vec3MulScalar(&t74, &axisB, &cs);
                Vec3MulScalar(&t80, &axisA, &sn);
                Vec3Sub(&t8c, &t80, &t74);
                Vec3MulScalar(&offA, &t8c, &sy);
                fn_801CCFB8(&sx, size);
                Vec3 t50, t5c, t68, offB;
                Vec3MulScalar(&t50, &axisB, &sn);
                Vec3MulScalar(&t5c, &axisA, &cs);
                Vec3Add(&t68, &t5c, &t50);
                Vec3MulScalar(&offB, &t68, &sx);
                Vec3 plus, minus;
                Vec3Add(&plus, &pos, &offB);
                Vec3Sub(&minus, &pos, &offB);
                Vec3 v;
                u8* cur;

                Vec3Sub(&v, &plus, &offA);
                cur = gVertexBatchCursor;
                fn_801CCFC4(cur, &v);
                fn_80121434(cur, 0.0f, 0.0f);
                fn_801BB338(cur, color);
                Vec3Add(&v, &plus, &offA);
                cur = gVertexBatchCursor + 0x18;
                fn_801CCFC4(cur, &v);
                fn_80121434(cur, 0.0f, 1.0f);
                fn_801BB338(cur, color);
                Vec3Sub(&v, &minus, &offA);
                cur = gVertexBatchCursor + 0x30;
                fn_801CCFC4(cur, &v);
                fn_80121434(cur, 1.0f, 0.0f);
                fn_801BB338(cur, color);
                Vec3Add(&v, &minus, &offA);
                cur = gVertexBatchCursor + 0x48;
                fn_801CCFC4(cur, &v);
                fn_80121434(cur, 1.0f, 1.0f);
                fn_801BB338(cur, color);

                gVertexBatchCursor = gVertexBatchCursor + 0x60;
                if (gVertexBatchCursor >= batchLimit) {
                    VertexBatchEnd();
                    ParticleQuads_DrawRange(batchStart, gVertexBatchCursor);
                    gVertexBatchStart = 0;
                    gVertexBatchCursor = 0;
                    VertexBatchBegin();
                    batchStart = gVertexBatchCursor;
                    batchLimit = gVertexBatchStart + 0x390;
                }
            }
        }
        node = fn_801CC90C(list, node);
    }
    if (gVertexBatchCursor != 0 && gVertexBatchCursor != batchStart) {
        VertexBatchEnd();
        ParticleQuads_DrawRange(batchStart, gVertexBatchCursor);
    }
    gVertexBatchStart = 0;
    gVertexBatchCursor = 0;
    return 0;
}

}  // extern "C"
