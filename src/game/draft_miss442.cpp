// Character/physics helpers in 0x8005xxxx-0x8006xxxx: collision-shape corner transform, character
// velocity integration, ground (platform) tracking, the per-frame movement step and the
// character teardown.
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

typedef f32 Scalar;
struct ScopedLock { u8 pad[4]; };   // as in props.cpp

extern "C" {

void*  EventPost(s32 id, void* sender);                          // 0x801F3918
s32    PlaySoundAt(void* sound, int a, const void* pos, int b);  // 0x80209ABC
void   QuatFromMtx(Quat* out, const f32 m[12]);                  // 0x801456E4

void   ScalarSet(Scalar* out, f32 v);
void   ScalarZero(Scalar* out);                                  // 0x80055E2C
void   ScopedLockCtor(ScopedLock* l);                            // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                 // 0x801F53B0

void   Vec3Assign(Vec3* out, const Vec3* v);                     // 0x80053354
void   Vec3Copy(Vec3* out, const Vec3* v);                       // 0x80052640
f32    Vec3LengthSqOf(const Vec3* v);                            // 0x80054A90
void   Vec3MulScalar(Vec3* out, const Vec3* v, const Scalar* s); // 0x80053224
void   Vec3NormalizeTo(Vec3* out, const Vec3* v);                // 0x80055D9C
void   Vec3SetUnitZ(Vec3* v);                                    // 0x800549A8
void   Vec3SetZ(Vec3* v, f32 z);
void   Vec3SetZero(Vec3* out);                                   // 0x800531A8
void   Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);         // 0x80053370
void   fn_80007CD4(u8* arg0);                                      // 0x80007CD4
void   fn_8005263C(f32* q);                                      // 0x8005263C (quat identity)
u8*    fn_800526DC(u8* c);                                       // 0x800526DC: returns the position pointer (+4)
s32    fn_800544D8(u8* obj, s32 bit);                            // 0x800544D8: bit of the flag word at +4->+0x1C
s32    fn_80053ACC(u8* obj, s32 mask);                           // 0x80053ACC: mask on the flag word at +4->+0x20
void   CharacterFireSlotTriggers(u8* obj, s32 slot, s32 arg);                  // 0x8005379C
void   QuatRotateVec3(u8* out, u8* q, u8* v);                       // 0x80054650
s32    fn_80054988(u8* word, s32 mask);                          // 0x80054988: *word & mask

u8*    fn_8005E128(u8* a3);                                      // 0x8005E128
void   fn_800636A0(void);                                        // 0x800636A0
s32    SpawnEffectAtVec3(void* fxMgr, u32 effect, const f32* v, u8** out);   // 0x80064568
void   fn_800651E4(const f32* src, f32* dst);                    // 0x800651E4
s32    fn_800651C8(u8* obj, s32 mask);                           // 0x800651C8
s32    fn_800653E8(void* sound);                                 // 0x800653E8
u8**   fn_800655D0(u8* obj);                                     // 0x800655D0: address of the field at +0x9C
s32    fn_80066800(u8* c);                                       // 0x80066800
s32    FloatNearlyEqual(f32 a, f32 b);                                // 0x800676AC
void   fn_800676D4(Vec3* out, const Scalar* s);                  // 0x800676D4
void   Vec3NormalizeGetLength(f32* out, const f32* in, f32* outLength);     // 0x800676E0
s32    fn_800677A0(const f32* v);                                // 0x800677A0
f32    RandomFloatRange(f32 lo, f32 hi);                              // 0x800677D0
u8*    fn_80067844(u8* e);                                       // 0x80067844 (leaf: pointer at +0x5C)
void   fn_80067BB0(u8* obj, u8* item, s32 a2, void* a3, f32 t);  // 0x80067BB0
void   fn_8006680C(u8* list, const f32* vec);                    // 0x8006680C
void   fn_80066960(u8* list);                                    // 0x80066960
s32    Projectile_SweepZoneObjects(u8* c);                                       // 0x80068450
s32    fn_80138C40(void* world, f32* a, f32* b, f32* hit, void* p, s32 c, s32 d);   // 0x80138C40

void   fn_801458B0(f32* quat, f32* a, f32* b);                   // 0x801458B0

void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C
void   fn_801C85E0(u8* mgr, u8* obj);                            // 0x801C85E0

void   fn_8020A398(s32 handle);                                  // 0x8020A398

extern u8  gWorldState[];           // 0x803E6D00
extern u8  jumptable_803597C0[];    // 0x803597C0 (+0x40: four Vec3 corner points)
extern f32 lbl_803C5498[12];        // 0x803C5498 (four Vec3 points, transformed in place)
extern f32 lbl_803C54C8[3];         // 0x803C54C8
extern u8  lbl_8047C760[];          // 0x8047C760 (effect manager)
extern f32 lbl_805FB108;            // 0x805FB108
extern f32 lbl_805FB10C;            // 0x805FB10C
extern u8  lbl_805FB110;            // 0x805FB110

}

typedef void  (*FnVirtDestroy)(u8* self, s32 flag);             // slot 0x18
typedef Vec3* (*FnVirtGetPoint)(u8* self, u8* pos, u8* from);   // slot 0x44
typedef void  (*FnVirtApply)(u8* self, u8* other, Vec3* v);     // slot 0x54

// v scaled to unit length; a zero vector stays zero.
static void NormalizeInPlace3(f32* v) {
    f32 l2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (l2 == 0.0f) {
        v[0] = v[1] = v[2] = 0.0f;
        return;
    }
    f32 inv = 1.0f / sqrtf(l2);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

extern "C" {

// 0x80054B48
// Places a collision shape's four reference points (lbl_803C5498) in the world: builds a 3x3
// matrix plus translation from the shape record arg1 (kind 4: axis-aligned box, kind 7: oriented
// box with rotation matrix at +0x3C and half extents at +0x6C, else identity), transforms the
// points by it, stores the shape position (arg0) and the two extra floats.
void fn_80054B48(u8* arg0, u8* arg1, f32 farg0, f32 farg1) {
    const f32* tbl = (const f32*)(jumptable_803597C0 + 0x40);
    for (s32 i = 0; i < 12; ++i) lbl_803C5498[i] = tbl[i];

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
        f32* p = lbl_803C5498 + i * 3;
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

}  // extern "C"

extern "C" {

// Surface kind (hit +0x48 bits 12..15) to surface hash stored at +0x14C.
static const u32 kSurfaceHash[16] = {
    0xDC1BFEC5u,   // "default"
    0x1B164D9Cu,   // "gOo"
    0x5F595D43u,   // "grass"
    0x0C67D66Au,   // "water"
    0x0A08F4B9u,   // "wood"
    0xB5CE36F5u,
    0x37363679u,   // "metal"
    0x401A44B0u,   // "TILE"
    0xAEF20C02u,   // "dirt"
    0x1A811CBEu,
    0xDC1BFEC5u, 0xDC1BFEC5u, 0xDC1BFEC5u, 0xDC1BFEC5u, 0xDC1BFEC5u, 0xDC1BFEC5u,
};

// 0x80065FF0
// Per-frame character movement: applies gravity-like acceleration (+0x1B4), moves the position
// by the velocity (+0x1AC) (with an ease-in curve while +0x220/+0x224 are active), snaps to a
// stored point when Projectile_SweepZoneObjects says so, then, unless moving is blocked, ray-tests the new
// position against the world. On a hit the character is pushed out along the surface normal,
// the surface hash is recorded, and (when bounce bit 0x100 is set) the velocity is reflected
// off the normal, scaled and a hit effect is spawned.
void Projectile_Move(u8* arg0, f32 farg0) {
    u8* rec = *(u8**)(arg0 + 0x228);
    f32 gravity = *(f32*)(rec + 0xD4);
    if (gravity != 0.0f && !(*(u32*)(arg0 + 0x244) & 0x04000000)) {
        *(f32*)(arg0 + 0x1B4) = gravity * farg0 + *(f32*)(arg0 + 0x1B4);
    }

    u32 flags = *(u32*)(arg0 + 0x244);
    if (flags & 0x80) return;

    if (flags & 0x20) {
        // Eased move: a sine ramp of the +0x230 timer blends in the +0x210 vector.
        f32 t = *(f32*)(arg0 + 0x230);
        if (!(t > 0.0f)) t = 0.0f;
        f32 s = sinf(1.5707964f * (3.1415927f * (t * *(f32*)(arg0 + 0x224))));
        f32 rest = *(f32*)(arg0 + 0x220) - t;
        f32 w = *(f32*)(arg0 + 0x21C) * s;
        f32 vx = *(f32*)(arg0 + 0x1AC) * rest;
        f32 vy = *(f32*)(arg0 + 0x1B0) * rest;
        f32 vz = *(f32*)(arg0 + 0x1B4) * rest;
        f32 wx = *(f32*)(arg0 + 0x210) * w;
        f32 wy = *(f32*)(arg0 + 0x214) * w;
        f32 wz = *(f32*)(arg0 + 0x218) * w;
        f32* pos = *(f32**)(arg0 + 0x4);
        pos[0] = (*(f32*)(arg0 + 0x194) + vx) + wx;
        pos[1] = (*(f32*)(arg0 + 0x198) + vy) + wy;
        pos[2] = (*(f32*)(arg0 + 0x19C) + vz) + wz;
    } else {
        f32 t = *(f32*)(arg0 + 0x230);
        f32 step = (t >= 0.0f) ? farg0 : farg0 + t;
        f32* pos = *(f32**)(arg0 + 0x4);
        pos[0] = pos[0] + *(f32*)(arg0 + 0x1AC) * step;
        pos[1] = pos[1] + *(f32*)(arg0 + 0x1B0) * step;
        pos[2] = pos[2] + *(f32*)(arg0 + 0x1B4) * step;
    }

    if (!(*(u32*)(arg0 + 0x244) & 0x8) && Projectile_SweepZoneObjects(arg0) != 0) {
        *(f32*)(arg0 + 0x230) = 0.0f;
        f32* pos = *(f32**)(arg0 + 0x4);
        pos[0] = *(f32*)(arg0 + 0x1D0);
        pos[1] = *(f32*)(arg0 + 0x1D4);
        pos[2] = *(f32*)(arg0 + 0x1D8);
        *(u32*)(arg0 + 0x244) &= 0xFBFFFFFF;
    }

    flags = *(u32*)(arg0 + 0x244);
    if (flags & 0x800) return;
    if ((flags & 0x8000) && *(s32*)(arg0 + 0x248) != 0) return;
    if (flags & 0x10000) return;

    u8 hit[0x6C];
    memset(hit, 0, sizeof(hit));
    *(s32*)(hit + 0x54) = 4;
    f32 from[3];
    f32* cur = *(f32**)(arg0 + 0x4);
    from[0] = cur[0];
    from[1] = cur[1];
    from[2] = cur[2];
    if (fn_80138C40(gWorldState, (f32*)(arg0 + 0x1A0), from, (f32*)hit, NULL, 0, 0) == 0) return;

    // Surface the character is touching.
    *(u32*)(arg0 + 0x14C) = kSurfaceHash[(*(u32*)(hit + 0x48) >> 12) & 0xF];

    // Stand 0.1 above the hit point along the normal.
    const f32* hp = (const f32*)hit;
    f32 ox = hp[3] * 0.1f;
    f32 oy = hp[4] * 0.1f;
    f32 oz = hp[5] * 0.1f;
    f32* pos = *(f32**)(arg0 + 0x4);
    pos[0] = hp[0] + ox;
    pos[1] = hp[1] + oy;
    pos[2] = hp[2] + oz;

    pos = *(f32**)(arg0 + 0x4);
    u32 fl = *(u32*)(arg0 + 0x244) | 0x04000000;
    rec = *(u8**)(arg0 + 0x228);
    *(f32*)(arg0 + 0x1B8) = pos[0];
    *(f32*)(arg0 + 0x1BC) = pos[1];
    *(f32*)(arg0 + 0x1C0) = pos[2];
    *(f32*)(arg0 + 0x1C4) = hp[3];
    *(f32*)(arg0 + 0x1C8) = hp[4];
    *(f32*)(arg0 + 0x1CC) = hp[5];
    *(u32*)(arg0 + 0x244) = fl;

    void* snd = *(void**)(rec + 0x10C);
    if (snd != NULL && !(*((u8*)snd + 5) & 1)) PlaySoundAt(snd, 0, pos, 1);

    fl = *(u32*)(arg0 + 0x244);
    if (fl & 0x100) {
        // Bounce: reflect the velocity about the surface normal, keep its direction and give it
        // the record's rebound speed (+0xB8) times 0.75.
        f32 vx = *(f32*)(arg0 + 0x1AC);
        f32 vy = *(f32*)(arg0 + 0x1B0);
        f32 vz = *(f32*)(arg0 + 0x1B4);
        f32 nx = *(f32*)(arg0 + 0x1C4);
        f32 ny = *(f32*)(arg0 + 0x1C8);
        f32 nz = *(f32*)(arg0 + 0x1CC);
        f32 dot = vz * nz + (vx * nx + vy * ny);
        *(u32*)(arg0 + 0x244) = fl & 0xFBFFFFFF;
        f32 rx = vx - (nx * 2.0f) * dot;
        f32 ry = vy - (ny * 2.0f) * dot;
        f32 rz = vz - (nz * 2.0f) * dot;
        f32 r[3] = { rx, ry, rz };
        NormalizeInPlace3(r);
        rec = *(u8**)(arg0 + 0x228);
        f32 speed = 0.75f * *(f32*)(rec + 0xB8);
        *(f32*)(arg0 + 0x1AC) = r[0] * speed;
        *(f32*)(arg0 + 0x1B0) = r[1] * speed;
        *(f32*)(arg0 + 0x1B4) = r[2] * speed;

        u32 fx = *(u32*)(rec + 0xF4);
        if (fx == 0) return;
        u8* eff;
        if (SpawnEffectAtVec3(lbl_8047C760, fx, (const f32*)(arg0 + 0x1B8), &eff) == 0) return;
        fn_8006680C(eff, (const f32*)(arg0 + 0x1C4));
        fn_80066960(eff);
    } else if (fl & 0x10) {
        *(f32*)(arg0 + 0x1AC) = 0.0f;
        *(f32*)(arg0 + 0x1B0) = 0.0f;
        *(f32*)(arg0 + 0x1B4) = 0.0f;
    } else {
        *(f32*)(arg0 + 0x230) = 0.0f;
    }
}

// 0x80066E54
// Character teardown (the body of the destructor): releases the sound handle, posts the "died"
// event with the final position, plays the despawn effect and sound for the situation the
// character is in (hit by something, in its death state, attached, or plain), frees the effect
// list and handles, then calls virtual slot 0x18 (delete).
void Projectile_Destroy(u8* arg0) {
    u8* h = *(u8**)(arg0 + 0xA0);
    if (h != NULL) {
        fn_80007CD4(h);
        *(s32*)(arg0 + 0xA0) = 0;
    }
    if (fn_80053ACC(arg0, 0x04000000) == 0) {
        u8* ev = (u8*)EventPost(1, *(void**)(arg0 + 0x24C));
        if (ev != NULL) {
            if (*(u8**)(arg0 + 0x24C) != NULL) {
                fn_800651E4((const f32*)(arg0 + 0x1D0), (f32*)(ev + 4));
            } else if (fn_80066800(arg0) != 0) {
                fn_800651E4((const f32*)(arg0 + 0x1B8), (f32*)(ev + 4));
            } else {
                fn_800651E4(*(const f32**)(arg0 + 0x4), (f32*)(ev + 4));
            }
            *(s32*)(ev + 0x10) = *(s32*)(arg0 + 0x30);
        }
    }

    ScopedLock lock;
    ScopedLockCtor(&lock);
    CharacterFireSlotTriggers(arg0, 5, 0);

    if (fn_80054988(arg0 + 0x244, 0x10) != 0) {
        u8* rec = *(u8**)(arg0 + 0x228);
        SpawnEffectAtVec3(lbl_8047C760, *(u32*)(rec + 0xF8), *(const f32**)(arg0 + 0x4), NULL);
        rec = *(u8**)(arg0 + 0x228);
        void* snd = *(void**)(rec + 0x110);
        if (snd != NULL && fn_800653E8(snd) == 0) {
            PlaySoundAt(*(void**)(*(u8**)(arg0 + 0x228) + 0x110), 0, *(void**)(arg0 + 0x4), 0);
        }
    } else if (*(u8**)(arg0 + 0x24C) != NULL) {
        Vec3 up;                         // 0x120
        Vec3SetUnitZ(&up);
        u8* other = *(u8**)(arg0 + 0x24C);
        if (fn_800651C8(other, 0x50) != 0) {
            s8 kind = (s8) * (s16*)(*(u8**)(*(u8**)(arg0 + 0x228) + 0x14C) + 0x54);
            Vec3Copy((Vec3*)fn_800526DC(arg0), (const Vec3*)(arg0 + 0x1D0));
            Vec3Copy((Vec3*)fn_8005E128(arg0), (const Vec3*)(arg0 + 0x1D0));

            Vec3 impulse;                // 0x114
            Vec3SetZero(&impulse);
            u8* rec = *(u8**)(arg0 + 0x228);
            if (FloatNearlyEqual(*(f32*)(rec + 0xDC), 0.0f) == 0) {
                Vec3 v, vn, scaled;
                Scalar sc;
                Vec3Assign(&v, (const Vec3*)(arg0 + 0x1AC));
                Vec3NormalizeTo(&vn, &v);
                Vec3Copy(&v, &vn);
                ScalarSet(&sc, *(f32*)(*(u8**)(arg0 + 0x228) + 0xDC));
                Vec3MulScalar(&scaled, &v, &sc);
                Vec3Copy(&impulse, &scaled);
                Vec3SetZ(&impulse, 0.0f);
            }

            // Pushed by the player: a small (0.075 scaled) shove along the velocity.
            u8* player = *(u8**)(*(u8**)gWorldState + 8);
            if (*(u8**)(arg0 + 0x24C) == player && *(u8**)(arg0 + 0x23C) != NULL &&
                fn_800544D8(*(u8**)(arg0 + 0x23C), 4) != 0 && *(s32*)(*(u8**)(arg0 + 0x24C) + 0x78C) == 1) {
                Scalar k;
                Vec3 shove;
                ScalarSet(&k, 0.075f);
                Vec3MulScalar(&shove, (const Vec3*)(arg0 + 0x1AC), &k);
                Vec3Copy(&impulse, &shove);
                kind = 3;
            }

            u8* myField = *fn_800655D0(arg0);
            if (fn_800544D8(*(u8**)(arg0 + 0x24C), 4) != 0) {
                u8* otherField = *fn_800655D0(*(u8**)(arg0 + 0x24C));
                s32 idx = *(s32*)(otherField + 0x1EC);
                if (idx != -1) {
                    Vec3Copy(&impulse, (const Vec3*)(*(u8**)(myField + 0x14C) + idx * 0xC));
                    f32 rot[4];                  // 0xF8
                    fn_8005263C(rot);
                    if (Vec3LengthSqOf((const Vec3*)(arg0 + 0x1AC)) < 0.010000001f) {
                        Vec3 fwd, delta;
                        Vec3SetUnitZ(&fwd);
                        u8* selfAnchor = fn_8005E128(arg0);
                        u8* selfPos = fn_800526DC(arg0);
                        u8* o = *(u8**)(arg0 + 0x24C);
                        Vec3* otherPt = (*(FnVirtGetPoint*)(*(u8**)o + 0x44))(o, selfPos, arg0);
                        Vec3Sub(&delta, otherPt, (const Vec3*)selfAnchor);
                        fn_801458B0(rot, (f32*)&delta, (f32*)&fwd);
                    } else {
                        Vec3 dir, dirN, fwd;
                        Scalar zero;
                        Vec3Assign(&dir, (const Vec3*)(arg0 + 0x1AC));
                        ScalarZero(&zero);
                        fn_800676D4(&dir, &zero);
                        Vec3NormalizeTo(&dirN, &dir);
                        Vec3Copy(&dir, &dirN);
                        Vec3SetUnitZ(&fwd);
                        fn_801458B0(rot, (f32*)&dir, (f32*)&fwd);
                    }
                    Vec3 rotated;
                    QuatRotateVec3((u8*)&rotated, (u8*)rot, (u8*)&impulse);
                    Vec3Copy(&impulse, &rotated);
                }
            }

            u8* item = *(u8**)(*(u8**)(arg0 + 0x228) + 0x14C);
            fn_80067BB0(arg0, *(u8**)(arg0 + 0x24C), kind, &impulse, *(f32*)(item + 0x48));

            // Let the other entity react at our position.
            Vec3 myPos;
            Vec3Assign(&myPos, (const Vec3*)(arg0 + 0x1D0));
            (*(FnVirtApply*)(*(u8**)arg0 + 0x54))(arg0, *(u8**)(arg0 + 0x24C), &myPos);

            // Effect direction: from the other entity's point towards us, flattened.
            u8* o = *(u8**)(arg0 + 0x24C);
            Vec3* otherPt = (*(FnVirtGetPoint*)(*(u8**)o + 0x44))(o, fn_800526DC(arg0), arg0);
            Vec3 otherPos, toUs, toUsN;
            Vec3Assign(&otherPos, otherPt);
            Vec3Sub(&toUs, (const Vec3*)(arg0 + 0x1D0), &otherPos);
            Vec3SetZ(&toUs, 0.0f);
            f32 len;
            fn_800636A0();
            Vec3NormalizeGetLength((f32*)&toUsN, (const f32*)&toUs, &len);
            Vec3Copy(&toUs, &toUsN);
            if (fn_800677A0(&len) != 0) {
                Vec3 unitZ;
                Vec3SetUnitZ(&unitZ);
                Vec3Copy(&toUs, &unitZ);
            } else {
                Vec3 flat;
                Vec3SetZ(&toUs, RandomFloatRange(0.25f, 0.5f));
                Vec3NormalizeTo(&flat, &toUs);
                Vec3Copy(&toUs, &flat);
            }

            u8* oth = *(u8**)(arg0 + 0x24C);
            if (*(u8**)(oth + 0x9C) != NULL &&
                (fn_800544D8(oth, 5) == 0 || *(u8*)(*(u8**)(arg0 + 0x24C) + 0xBDE) == 0) &&
                (fn_800544D8(*(u8**)(arg0 + 0x24C), 4) == 0 || fn_80054988(oth + 0x838, 0x20000) == 0)) {
                u32 fx = *(u32*)(*(u8**)(*(u8**)(arg0 + 0x24C) + 0x9C) + 0x28);
                if (fx != 0) {
                    u8* eff;
                    if (SpawnEffectAtVec3(lbl_8047C760, fx, (const f32*)(arg0 + 0x1D0), &eff) != 0) {
                        fn_8006680C(eff, (const f32*)&toUs);
                        fn_80066960(eff);
                    }
                }
            }
        }

        // Sound and effect for a hit by the player or by something else.
        u8* player = *(u8**)(*(u8**)gWorldState + 8);
        u32 fx;
        if (*(u8**)(arg0 + 0x24C) == player) {
            void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x114);
            if (snd != NULL && fn_800653E8(snd) == 0) {
                PlaySoundAt(*(void**)(*(u8**)(arg0 + 0x228) + 0x114), 0, *(void**)(arg0 + 0x4), 0);
            }
            fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xFC);
        } else {
            void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x118);
            if (snd != NULL && fn_800653E8(snd) == 0) {
                PlaySoundAt(*(void**)(*(u8**)(arg0 + 0x228) + 0x118), 0, *(void**)(arg0 + 0x4), 0);
            }
            fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0x100);
        }
        if (fx != 0) {
            u8* eff;
            if (SpawnEffectAtVec3(lbl_8047C760, fx, (const f32*)(arg0 + 0x1D0), &eff) != 0) {
                fn_8006680C(eff, (const f32*)&up);
                fn_80066960(eff);
            }
        }
    } else if (fn_80066800(arg0) != 0) {
        Vec3 at;
        Vec3Assign(&at, (const Vec3*)(arg0 + 0x1B8));
        u32 fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xF4);
        if (fx != 0) {
            u8* eff;
            if (SpawnEffectAtVec3(lbl_8047C760, fx, (const f32*)&at, &eff) != 0) {
                fn_8006680C(eff, (const f32*)(arg0 + 0x1C4));
                fn_80066960(eff);
            }
        }
        void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x110);
        if (snd != NULL && fn_800653E8(snd) == 0) {
            PlaySoundAt(*(void**)(*(u8**)(arg0 + 0x228) + 0x110), 0, *(void**)(arg0 + 0x4), 1);
        }
        CharacterFireSlotTriggers(arg0, 0x11, 0);
        Vec3 at2;
        Vec3Assign(&at2, (const Vec3*)(arg0 + 0x1B8));
        (*(FnVirtApply*)(*(u8**)arg0 + 0x54))(arg0, NULL, &at2);
    } else if (*(u8**)(arg0 + 0x24C) == NULL) {
        u32 fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xF8);
        if (fx != 0) {
            SpawnEffectAtVec3(lbl_8047C760, fx, *(const f32**)(arg0 + 0x4), NULL);
            void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x110);
            if (snd != NULL && fn_800653E8(snd) == 0) {
                PlaySoundAt(*(void**)(*(u8**)(arg0 + 0x228) + 0x110), 0, *(void**)(arg0 + 0x4), 0);
            }
        }
    }

    // Release the attached effect list and its handle.
    if (*(u8**)(arg0 + 0xA8) != NULL) {
        for (s32 i = 0; ; ++i) {
            u8* list = *(u8**)(arg0 + 0xA8);
            if (list == NULL || i >= *(s32*)(list + 0xC)) break;
            u8* item = *(u8**)(*(u8**)(arg0 + 0xA8) + i * 4 + 0x14);
            if (item != NULL && *(s32*)(fn_80067844(item) + 0x1D4) == 0) {
                fn_801C85E0(lbl_8047C760, *(u8**)(*(u8**)(arg0 + 0xA8) + i * 4 + 0x14));
            }
        }
        if (*(u8**)(arg0 + 0xA8) != NULL) fn_801C849C(lbl_8047C760, *(u8**)(arg0 + 0xA8));
        if (*(s32*)(arg0 + 0xAC) != -1) {
            fn_8020A398(*(s32*)(arg0 + 0xAC));
            *(s32*)(arg0 + 0xAC) = -1;
        }
    }

    (*(FnVirtDestroy*)(*(u8**)arg0 + 0x18))(arg0, 1);
    if (*(s32*)(arg0 + 0x250) != -1) {
        fn_8020A398(*(s32*)(arg0 + 0x250));
        *(s32*)(arg0 + 0x250) = -1;
    }
    ScopedLockDtor(&lock, -1);
}

}  // extern "C"
