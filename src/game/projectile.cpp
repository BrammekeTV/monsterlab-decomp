#include <math.h>
#include <string.h>
#include "types.h"
#include "engine/math.h"
#include <stddef.h>
#include <stdint.h>
#include "game/part.h"
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void AnimActor_Update(u8* obj, f32 t);

f32  fn_8018BE30(void* obj, f32 a);

void AnimPlayerRestart(void*);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0 (really returns BOOL: tail call to SpawnEffectAtPos)

u32   RandomU32(void);                                // 0x80143460

void  Projectile_TraceImpact(u8* self);                          // 0x8006784C

extern u8 gParticleEffectMgr[];     // 0x8047C760 (effect manager)
}

typedef BOOL (*SpawnFn)(void*, u32, const f32*, u8**);

typedef s32 (*SweepFn)(u8* obj, f32* outHit, u8* shape, f32* outInfo, s32 a, s32 b, s32 c);

typedef f32 Scalar;

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

extern "C" {
void*  EventPost(s32 id, void* sender);                          // 0x801F3918

s32    PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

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

void   Projectile_ReleaseSlot(u8* arg0);                                      // 0x80007CD4

void   fn_8005263C(f32* q);                                      // 0x8005263C (quat identity)

u8*    fn_800526DC(u8* c);                                       // 0x800526DC: returns the position pointer (+4)

s32    fn_800544D8(u8* obj, s32 bit);                            // 0x800544D8: bit of the flag word at +4->+0x1C

u32    Entity_TestFlags(u8* obj, s32 mask);                           // 0x80053ACC: mask on the flag word at +4->+0x20

void   CharacterFireSlotTriggers(u8* obj, s32 slot, void* arg);                  // 0x8005379C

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

void   Projectile_ApplyVectorToChildren(u8* list, const f32* vec);                    // 0x8006680C

void   fn_80066960(u8* list);                                    // 0x80066960

s32    World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);   // 0x80138C40

void   fn_801458B0(f32* quat, f32* a, f32* b);                   // 0x801458B0

void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C

void   ParticleEffectMgr_DetachItem(u8* mgr, u8* obj);                            // 0x801C85E0

void   SoundVoiceHandle_Release(s32 handle);                                  // 0x8020A398

extern u8  gWorldState[];           // 0x803E6D00
}

typedef void  (*FnVirtDestroy)(u8* self, s32 flag);             // slot 0x18

typedef Vec3* (*FnVirtGetPoint)(u8* self, u8* pos, u8* from);   // slot 0x44

typedef void  (*FnVirtApply)(u8* self, u8* other, Vec3* v);     // slot 0x54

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

void  Entity_HandleEvent(u8* obj, u8* event);

void* EntityHandle_Resolve(void* anim, s32 a);

int   SysSprintf(char* buf, const char* fmt, ...);                      // 0x80142EFC

u8*   AnimDefFindByHandle(u8* defs, s32 idx);                                   // 0x801AC184

void* fn_80007C54(void);                                                // 0x80007C54

void  AnimActor_Reset(u8* h, void* a);                                      // 0x8018C0A8

void* AnimSet_GetSubAnim(u8* anim, s32 a);                                     // 0x801AC460

void  AnimActor_PlayClip(u8* h, void* a, s32 b, s32 c, f32 d, f32 e);          // 0x8018B2CC

s32   AnimSet_BindSubAnim(u8* p, u8* obj, u8* target);                              // 0x801AC51C
}

extern "C++" s32 gZoneResourceSize;      // 0x805FB94C

typedef s32 (*ShapeFn)(u8*, u8*);

extern "C" {
u8*    GetGlobalSettings(void);                                                            // 0x801D2BF8

void   fn_801B154C(u8* group, u32 key, ShapeFn fn, u8* arg);                               // 0x801B154C

void   fn_801B1778(void* p, s32 a);                                                        // 0x801B1778

extern f32 lbl_805FD468;              // 0x805FD468 (0.0)

extern f32 lbl_805FD480;              // 0x805FD480 (0.5)

extern f32 lbl_805FD498;              // 0x805FD498 (-1.0)
}

static const u32 kHashBase = 0xF62113D5u;   // "BAse"

extern "C" {
void QuatGetForward(Vec3* out, const Quat* q);                    // 0x801454CC

s32 Projectile_SweepZoneObjects(u8* arg0);  // 0x80068450
}

// Rotates the actor velocity (actor + 0xC0..) by the node quaternion (node + 0xC..) and moves the node
// by it, scaled per axis by arg0 + 0x8/0xC/0x10.
static void MoveNodeByActorVelocity(u8* arg0, u8* node, u8* actor) {
    f32 qx = *(f32*)(node + 0xC);
    f32 qy = *(f32*)(node + 0x10);
    f32 qz = *(f32*)(node + 0x14);
    f32 qw = *(f32*)(node + 0x18);
    f32 vx = *(f32*)(actor + 0xC0);
    f32 vy = *(f32*)(actor + 0xC4);
    f32 vz = *(f32*)(actor + 0xC8);
    f32 zero = 0.0f;
    f32 nqx = -qx;
    f32 nqy = -qy;
    f32 nqz = -qz;
    // t = q * (0, v)
    f32 t0 = ((qy * vz) + ((qw * vx) + (qx * zero))) - (qz * vy);
    f32 t3 = (((qw * zero) - (qx * vx)) - (qy * vy)) - (qz * vz);
    f32 t1 = (qz * vx) + ((qy * zero) + ((qw * vy) - (qx * vz)));
    f32 t2 = (qz * zero) + (((qw * vz) + (qx * vy)) - (qy * vx));
    // r = t * conj(q)
    f32 rx = ((t1 * nqz) + ((t3 * nqx) + (t0 * qw))) - (t2 * nqy);
    f32 ry = (t2 * nqx) + ((t1 * qw) + ((t3 * nqy) - (t0 * nqz)));
    f32 rz = (t2 * qw) + (((t3 * nqz) + (t0 * nqy)) - (t1 * nqx));
    *(f32*)(node + 0x0) = *(f32*)(node + 0x0) + (rx * *(f32*)(arg0 + 0x8));
    *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + (ry * *(f32*)(arg0 + 0xC));
    *(f32*)(node + 0x8) = *(f32*)(node + 0x8) + (rz * *(f32*)(arg0 + 0x10));
}

// Shared by the two light-prop updates: alpha byte at node + 0x38 from the actor's fade (0..1 -> 0..255).
static void SetNodeAlpha(u8* arg0) {
    f32 a = 255.0f * fn_8018BE30(*(void**)(arg0 + 0xA0), 0.0f);
    if (a >= 255.0f) a = 254.999f;
    *(u8*)(*(u8**)(arg0 + 0x4) + 0x38) = (u8)(s32)a;
}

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

// Total number of zone slots: sum of the slot counts in the global settings.
static s32 ZoneSlotTotal(void) {
    s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
    s32 b = *(s32*)(GetGlobalSettings() + 0x34);
    s32 c = *(s32*)(GetGlobalSettings() + 0x50);
    s32 sum = b + a;
    s32 d = *(s32*)(GetGlobalSettings() + 0x54);
    sum = c + sum;
    s32 e = *(s32*)(GetGlobalSettings() + 0x58);
    sum = d + sum;
    s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
    sum = e + sum;
    s32 g = *(s32*)(GetGlobalSettings() + 0x60);
    sum = f + sum;
    s32 h = *(s32*)(GetGlobalSettings() + 0x64);
    sum = g + sum;
    s32 i = *(s32*)(GetGlobalSettings() + 0x38);
    sum = h + sum;
    s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
    sum = i + sum;
    s32 k = *(s32*)(GetGlobalSettings() + 0x40);
    sum = j + sum;
    s32 l = *(s32*)(GetGlobalSettings() + 0x44);
    sum = k + sum;
    s32 m = *(s32*)(GetGlobalSettings() + 0x48);
    return m + (l + sum);
}

extern "C" {
// 0x800653F4
// Starts animation `idx` of the projectile's anim def table on its render object (creating the
// render handle at +0xA0 on first use). `playing` selects the running/stopped flag state; `restart`
// additionally clears bit 0x10 of the handle flags and kicks AnimPlayerRestart.
void ProjectileAnimate(u8* p, s32 idx, s32 playing, s32 restart) {
    u8* defs = *(u8**)(*(u8**)(p + 0x9c) + 0x48);
    void* hasRender = (*(void*(**)(u8*))(*(u8**)p + 0xc))(p);
    if (hasRender == NULL) {
        char buf[0x50];
        SysSprintf(buf, "ERROR - attempt to animate projectile (%s) without a render obj ...\n", p + 0x108);
        return;
    }
    if (defs == NULL) {
        char buf[0x50];
        SysSprintf(buf, "ERROR - attempt to animate projectile (%s) without anim def table ...\n", p + 0x108);
        return;
    }
    u8* anim = (u8*)AnimDefFindByHandle(defs, idx);
    if (anim == NULL) {
        char buf[0x50];
        SysSprintf(buf, "ERROR - unable to find anim [%d] for projectile (%s) ...\n", idx, p + 0x108);
        return;
    }
    if (*(u8**)(p + 0xa0) == NULL) {
        u8* h = (u8*)fn_80007C54();
        *(u8**)(p + 0xa0) = h;
        if (h != NULL) {
            AnimActor_Reset(*(u8**)(p + 0xa0), (*(void*(**)(u8*))(*(u8**)p + 0xc))(p));
            void* a = AnimSet_GetSubAnim(anim, *(u16*)(*(u8**)(p + 4) + 0x32));
            AnimActor_PlayClip(*(u8**)(p + 0xa0), a, 0, 0, 0.075f, 0.075f);
            AnimActor_Update(*(u8**)(p + 0xa0), 0.0f);
        }
    }
    *(u32*)(p + 0x244) &= ~2u;
    AnimSet_BindSubAnim(anim, *(u8**)(p + 0xa0), p);
    if (playing != 0) {
        u8* q = *(u8**)(p + 4);
        *(u32*)(p + 0x244) |= 1;
        *(u32*)(q + 0x2c) &= ~2u;
        *(s32*)(*(u8**)(p + 0xa0) + 0xf0) = 0;
    } else {
        u8* q = *(u8**)(p + 4);
        *(u32*)(p + 0x244) &= ~1u;
        *(u32*)(q + 0x2c) |= 2;
        *(s32*)(*(u8**)(p + 0xa0) + 0xf0) = 8;
    }
    if (restart != 0) {
        u8* h = *(u8**)(p + 0xa0);
        *(u32*)(h + 0xf0) &= ~0x10u;
        AnimPlayerRestart(*(u8**)(p + 0xa0));
    }
}

// 0x800655D8
// Updates a light prop's scene node: alpha from the actor's fade, draw flags, and (unless pinned
// by flag 4) the node position follows the actor velocity rotated by the node orientation. Ends by
// placing the attach point (+0x18) half a size above the node.
void Projectile_UpdateNode(u8* arg0, f32 dt) {
    u8* actor = *(u8**)(arg0 + 0xA0);
    if (actor == NULL || (*(s32*)(arg0 + 0x244) & 2)) return;
    AnimActor_Update(actor, dt);
    SetNodeAlpha(arg0);
    u8* node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x8000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x4000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
    if (*(s32*)(arg0 + 0x244) & 4) return;

    actor = *(u8**)(arg0 + 0xA0);
    s32 af = *(s32*)(actor + 0xF0);
    if ((af & 0x10) && !(af & 8)) {
        u8* n = *(u8**)(arg0 + 0x4);
        *(f32*)(n + 0x0) = *(f32*)(arg0 + 0xC8);
        *(f32*)(n + 0x4) = *(f32*)(arg0 + 0xCC);
        *(f32*)(n + 0x8) = *(f32*)(arg0 + 0xD0);
        AnimPlayerRestart(*(void**)(arg0 + 0xA0));
    } else {
        MoveNodeByActorVelocity(arg0, *(u8**)(arg0 + 0x4), actor);
    }
    f32 h = 0.5f * *(f32*)(arg0 + 0x14);
    u8* n = *(u8**)(arg0 + 0x4);
    f32 dxy = 0.0f * h;
    f32 dz = 1.0f * h;
    *(f32*)(arg0 + 0x18) = *(f32*)(n + 0x0) + dxy;
    *(f32*)(arg0 + 0x1C) = *(f32*)(n + 0x4) + dxy;
    *(f32*)(arg0 + 0x20) = *(f32*)(n + 0x8) + dz;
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
    if (World_SegmentQuery((u8*)gWorldState, (f32*)(arg0 + 0x1A0), from, (u8*)((f32*)hit), NULL, 0, 0) == 0) return;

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
    if (snd != NULL && !(*((u8*)snd + 5) & 1)) PlaySoundAt((u8*)snd, 0, (u8*)pos, 1);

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
        if (SpawnEffectAtVec3(gParticleEffectMgr, fx, (const f32*)(arg0 + 0x1B8), &eff) == 0) return;
        Projectile_ApplyVectorToChildren(eff, (const f32*)(arg0 + 0x1C4));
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
        Projectile_ReleaseSlot(h);
        *(s32*)(arg0 + 0xA0) = 0;
    }
    if ((s32)Entity_TestFlags(arg0, 0x04000000) == 0) {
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
        SpawnEffectAtVec3(gParticleEffectMgr, *(u32*)(rec + 0xF8), *(const f32**)(arg0 + 0x4), NULL);
        rec = *(u8**)(arg0 + 0x228);
        void* snd = *(void**)(rec + 0x110);
        if (snd != NULL && fn_800653E8(snd) == 0) {
            PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x228) + 0x110)), 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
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
                    if (SpawnEffectAtVec3(gParticleEffectMgr, fx, (const f32*)(arg0 + 0x1D0), &eff) != 0) {
                        Projectile_ApplyVectorToChildren(eff, (const f32*)&toUs);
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
                PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x228) + 0x114)), 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
            }
            fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xFC);
        } else {
            void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x118);
            if (snd != NULL && fn_800653E8(snd) == 0) {
                PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x228) + 0x118)), 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
            }
            fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0x100);
        }
        if (fx != 0) {
            u8* eff;
            if (SpawnEffectAtVec3(gParticleEffectMgr, fx, (const f32*)(arg0 + 0x1D0), &eff) != 0) {
                Projectile_ApplyVectorToChildren(eff, (const f32*)&up);
                fn_80066960(eff);
            }
        }
    } else if (fn_80066800(arg0) != 0) {
        Vec3 at;
        Vec3Assign(&at, (const Vec3*)(arg0 + 0x1B8));
        u32 fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xF4);
        if (fx != 0) {
            u8* eff;
            if (SpawnEffectAtVec3(gParticleEffectMgr, fx, (const f32*)&at, &eff) != 0) {
                Projectile_ApplyVectorToChildren(eff, (const f32*)(arg0 + 0x1C4));
                fn_80066960(eff);
            }
        }
        void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x110);
        if (snd != NULL && fn_800653E8(snd) == 0) {
            PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x228) + 0x110)), 0, (u8*)(*(void**)(arg0 + 0x4)), 1);
        }
        CharacterFireSlotTriggers(arg0, 0x11, 0);
        Vec3 at2;
        Vec3Assign(&at2, (const Vec3*)(arg0 + 0x1B8));
        (*(FnVirtApply*)(*(u8**)arg0 + 0x54))(arg0, NULL, &at2);
    } else if (*(u8**)(arg0 + 0x24C) == NULL) {
        u32 fx = *(u32*)(*(u8**)(arg0 + 0x228) + 0xF8);
        if (fx != 0) {
            SpawnEffectAtVec3(gParticleEffectMgr, fx, *(const f32**)(arg0 + 0x4), NULL);
            void* snd = *(void**)(*(u8**)(arg0 + 0x228) + 0x110);
            if (snd != NULL && fn_800653E8(snd) == 0) {
                PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x228) + 0x110)), 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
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
                ParticleEffectMgr_DetachItem(gParticleEffectMgr, *(u8**)(*(u8**)(arg0 + 0xA8) + i * 4 + 0x14));
            }
        }
        if (*(u8**)(arg0 + 0xA8) != NULL) fn_801C849C(gParticleEffectMgr, *(u8**)(arg0 + 0xA8));
        if (*(s32*)(arg0 + 0xAC) != -1) {
            SoundVoiceHandle_Release(*(s32*)(arg0 + 0xAC));
            *(s32*)(arg0 + 0xAC) = -1;
        }
    }

    (*(FnVirtDestroy*)(*(u8**)arg0 + 0x18))(arg0, 1);
    if (*(s32*)(arg0 + 0x250) != -1) {
        SoundVoiceHandle_Release(*(s32*)(arg0 + 0x250));
        *(s32*)(arg0 + 0x250) = -1;
    }
    ScopedLockDtor(&lock, -1);
}

// 0x80067C30
// Shape callback for a thrown / bouncing entity: sweeps the owner's collider against `arg0`.
// When the owner is a flagged projectile it is pushed out of the surface, reflected (with a
// little random scatter), plays its impact effect and sound; otherwise the closest hit
// point along the direction at arg1+0x0 is kept in arg1+0x18 / +0x30. Always returns 1.
s32 Projectile_SweepShapeCallback(u8* arg0, u8* arg1) {
    // Stack block 0xEC..0x120 (floats), zeroed; the sweep fills the first part.
    f32 blk[14];
    for (int i = 0; i < 14; i++) blk[i] = 0.0f;
    f32* spEC = &blk[0];
    f32* sp108 = &blk[7];   // hit position (x, y, z)
    f32 sp120 = blk[13];

    u8* obj = *(u8**)(arg1 + 0x24);
    u8* sweep = *(u8**)(obj + 0x22C);
    if ((*(SweepFn*)(*(u8**)sweep + 0x18))(sweep, sp108, arg0, spEC, 0, 0, 0) == 0) return 1;

    u8* ctx = *(u8**)(arg1 + 0x2C);
    if ((*(s32*)(*(u8**)(ctx + 0x4) + 0x1C) & 0x10) && (*(s32*)(ctx + 0x838) & 0x20000)) {
        u8* o = *(u8**)(arg1 + 0x24);
        s32 flags = *(s32*)(o + 0x244);
        if (flags & 0x10000000) return 1;
        *(s32*)(o + 0x244) = flags | 0x10000000;

        // Push the owner out along the sweep segment (start +0x14 .. end +0x20).
        u8* seg = *(u8**)(*(u8**)(arg1 + 0x24) + 0x22C);
        f32 dx = *(f32*)(seg + 0x20) - *(f32*)(seg + 0x14);
        f32 dy = *(f32*)(seg + 0x24) - *(f32*)(seg + 0x18);
        f32 dz = *(f32*)(seg + 0x28) - *(f32*)(seg + 0x1C);
        f32 lenSq = dz * dz + (dx * dx + dy * dy);
        f32 len = 0.0f;
        if (!(lenSq <= 0.0f)) len = sqrtf(lenSq);
        f32 depth = 0.05f + (((1.0f - sp120) * len) + *(f32*)(seg + 0x3C));
        if (!(len <= 0.0001f && len >= -0.0001f)) {
            f32 inv = 1.0f / len;
            dx = dx * inv * depth;
            dy = dy * inv * depth;
            dz = dz * inv * depth;
            u8* pos = *(u8**)(o + 0x4);
            *(f32*)(pos + 0x0) = *(f32*)(pos + 0x0) + dx;
            *(f32*)(pos + 0x4) = *(f32*)(pos + 0x4) + dy;
            *(f32*)(pos + 0x8) = *(f32*)(pos + 0x8) + dz;
            u8* o2 = *(u8**)(arg1 + 0x24);
            *(f32*)(o2 + 0x18) = *(f32*)(o2 + 0x18) + dx;
            *(f32*)(o2 + 0x1C) = *(f32*)(o2 + 0x1C) + dy;
            *(f32*)(o2 + 0x20) = *(f32*)(o2 + 0x20) + dz;
            u8* seg2 = *(u8**)(*(u8**)(arg1 + 0x24) + 0x22C);
            *(f32*)(seg2 + 0x14) = *(f32*)(seg2 + 0x14) + dx;
            *(f32*)(seg2 + 0x18) = *(f32*)(seg2 + 0x18) + dy;
            *(f32*)(seg2 + 0x1C) = *(f32*)(seg2 + 0x1C) + dz;
        }

        // Reflect the velocity (+0x1AC) about the contact normal and normalise it.
        u8* o3 = *(u8**)(arg1 + 0x24);
        u8* c3 = *(u8**)(arg1 + 0x2C);
        u8* p3 = *(u8**)(o3 + 0x4);
        f32 nx = *(f32*)(p3 + 0x0) - *(f32*)(c3 + 0x18);
        f32 ny = *(f32*)(p3 + 0x4) - *(f32*)(c3 + 0x1C);
        f32 nz = *(f32*)(p3 + 0x8) - *(f32*)(c3 + 0x20);
        f32 vx = *(f32*)(o3 + 0x1AC);
        f32 vy = *(f32*)(o3 + 0x1B0);
        f32 vz = *(f32*)(o3 + 0x1B4);
        f32 d = vz * nz + (vx * nx + vy * ny);
        vx = vx - (nx * 2.0f) * d;
        vy = vy - (ny * 2.0f) * d;
        vz = vz - (nz * 2.0f) * d;
        *(f32*)(o3 + 0x1AC) = vx;
        *(f32*)(o3 + 0x1B0) = vy;
        *(f32*)(o3 + 0x1B4) = vz;

        u8* o4 = *(u8**)(arg1 + 0x24);
        vx = *(f32*)(o4 + 0x1AC);
        vy = *(f32*)(o4 + 0x1B0);
        vz = *(f32*)(o4 + 0x1B4);
        f32 vlenSq = vz * vz + (vx * vx + vy * vy);
        f32 ox, oy, oz;
        if (vlenSq == 0.0f) {
            ox = oy = oz = 0.0f;
        } else {
            f32 r = 1.0f / sqrtf(vlenSq);
            ox = vx * r;
            oy = vy * r;
            oz = vz * r;
        }
        *(f32*)(o4 + 0x1AC) = ox;
        *(f32*)(o4 + 0x1B0) = oy;
        *(f32*)(o4 + 0x1B4) = oz;

        // Random scatter in [0, 0.2) per axis, then damp by 0.3 * collider factor.
        f32 rx = 2.3283064e-10f * (f32)RandomU32();
        f32 ry = 2.3283064e-10f * (f32)RandomU32();
        f32 rz = 2.3283064e-10f * (f32)RandomU32();
        u8* o5 = *(u8**)(arg1 + 0x24);
        *(f32*)(o5 + 0x1AC) = *(f32*)(o5 + 0x1AC) + rx * 0.2f;
        *(f32*)(o5 + 0x1B0) = *(f32*)(o5 + 0x1B0) + ry * 0.2f;
        *(f32*)(o5 + 0x1B4) = *(f32*)(o5 + 0x1B4) + rz * 0.2f;
        u8* o6 = *(u8**)(arg1 + 0x24);
        f32 damp = 0.3f * *(f32*)(*(u8**)(o6 + 0x228) + 0xB8);
        *(f32*)(o6 + 0x1AC) = *(f32*)(o6 + 0x1AC) * damp;
        *(f32*)(o6 + 0x1B0) = *(f32*)(o6 + 0x1B0) * damp;
        *(f32*)(o6 + 0x1B4) = *(f32*)(o6 + 0x1B4) * damp;

        u8* o7 = *(u8**)(arg1 + 0x24);
        if (*(s32*)(o7 + 0x244) & 0x800) Projectile_TraceImpact(o7);

        // Impact effect at the owner's position, oriented along the push direction (+0xD4 frame:
        // the offset from the contact context to the owner position).
        u8* o8 = *(u8**)(arg1 + 0x24);
        u32 fx = *(u32*)(*(u8**)(o8 + 0x228) + 0xF4);
        if (fx != 0) {
            u8* handle = NULL;
            f32 fpos[4];
            fpos[0] = *(f32*)(o8 + 0x1A0);
            fpos[1] = *(f32*)(o8 + 0x1A4);
            fpos[2] = *(f32*)(o8 + 0x1A8);
            fpos[3] = 0.0f;
            if (((SpawnFn)SpawnEffectAt)(gParticleEffectMgr, fx, fpos, &handle)) {
                f32 ex = nx, ey = ny, ez = nz, ew = 0.0f;
                BOOL zero = FALSE;
                if (ex <= 0.0001f && ex >= -0.0001f && ey <= 0.0001f && ey >= -0.0001f &&
                    ez <= 0.0001f && ez >= -0.0001f && ew <= 0.0001f && ew >= -0.0001f) {
                    zero = TRUE;
                }
                s32 n = *(s32*)(handle + 0xC);
                if (zero) {
                    // Degenerate direction: point the emitters along +Z.
                    for (s32 i = 0; i < n; i++) {
                        u8* e = *(u8**)(handle + i * 4 + 0x14);
                        if (e != NULL) {
                            *(f32*)(e + 0x30) = 0.0f;
                            *(f32*)(e + 0x34) = 0.0f;
                            *(f32*)(e + 0x38) = 1.0f;
                            *(f32*)(e + 0x3C) = 0.0f;
                        }
                    }
                } else {
                    for (s32 i = 0; i < n; i++) {
                        u8* e = *(u8**)(handle + i * 4 + 0x14);
                        if (e != NULL) {
                            *(f32*)(e + 0x30) = ex;
                            *(f32*)(e + 0x34) = ey;
                            *(f32*)(e + 0x38) = ez;
                            *(f32*)(e + 0x3C) = ew;
                        }
                    }
                }
                u8** slot = *(u8***)handle;
                if (slot != NULL) {
                    *(s32*)slot = 0;
                    *(u8**)handle = NULL;
                }
            }
        }

        // Impact sound / animation through the context's virtual slot 0x50.
        u8* o9 = *(u8**)(arg1 + 0x24);
        u8* def = *(u8**)(o9 + 0x228);
        u8* cx = *(u8**)(arg1 + 0x2C);
        u8* snd = *(u8**)(def + 0x14C);
        if (*(f32*)(snd + 0x48) > 0.001f) {
            s32 id = (def == NULL) ? 0xC : *(s32*)(snd + 0x4C);
            s32 cf = *(s32*)(*(u8**)(cx + 0x4) + 0x1C);
            if (cf & 0x10) {
                *(s32*)(cx + 0x60C) = *(s32*)(def + 0x8);
            } else if (cf & 0x40) {
                *(s32*)(cx + 0x1A8) = *(s32*)(def + 0x8);
            }
            (*(s32(**)(u8*, u8*, s32, s32, s32))(*(u8**)cx + 0x50))(cx, o9, id, 1, 0);
        }
    } else if (*(u8**)(arg1 + 0x30) != NULL) {
        // Keep the hit that lies closest along the direction arg1[0..2].
        u8* o = *(u8**)(arg1 + 0x24);
        f32 ax = *(f32*)(arg1 + 0x18) - *(f32*)(o + 0x1A0);
        f32 ay = *(f32*)(arg1 + 0x1C) - *(f32*)(o + 0x1A4);
        f32 az = *(f32*)(arg1 + 0x20) - *(f32*)(o + 0x1A8);
        f32 bx = sp108[0] - *(f32*)(o + 0x1A0);
        f32 by = sp108[1] - *(f32*)(o + 0x1A4);
        f32 bz = sp108[2] - *(f32*)(o + 0x1A8);
        f32 dx = *(f32*)(arg1 + 0x0);
        f32 dy = *(f32*)(arg1 + 0x4);
        f32 dz = *(f32*)(arg1 + 0x8);
        f32 dotA = az * dz + (ax * dx + ay * dy);
        f32 dotB = bz * dz + (bx * dx + by * dy);
        if (dotB < dotA) {
            *(u8**)(arg1 + 0x30) = ctx;
            *(f32*)(arg1 + 0x18) = sp108[0];
            *(f32*)(arg1 + 0x1C) = sp108[1];
            *(f32*)(arg1 + 0x20) = sp108[2];
        }
    } else {
        *(u8**)(arg1 + 0x30) = ctx;
        *(f32*)(arg1 + 0x18) = sp108[0];
        *(f32*)(arg1 + 0x1C) = sp108[1];
        *(f32*)(arg1 + 0x20) = sp108[2];
    }
    return 1;
}

// 0x80068450
// Sweeps the thrown prop's path (previous position at +0x1A0, current at def +0) against every
// zone object with the shape callback Projectile_SweepShapeCallback. The context block passed to the callback holds
// the (normalised) velocity direction, the swept sphere centre and radius, the owner (arg0),
// the object being tested and the best hit. Returns 1 and stores the hit (+0x24C, +0x14C,
// hit point at +0x1D0) unless the hit is a flagged non-hittable, else 0.
s32 Projectile_SweepZoneObjects(u8* arg0) {
    f32 ctx[16];
    u8* def = *(u8**)(arg0 + 4);
    f32 dx = *(f32*)(def + 0x0) - *(f32*)(arg0 + 0x1A0);
    f32 dy = *(f32*)(def + 0x4) - *(f32*)(arg0 + 0x1A4);
    f32 dz = *(f32*)(def + 0x8) - *(f32*)(arg0 + 0x1A8);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 len = lbl_805FD468;
    if (!(len2 <= lbl_805FD468)) len = sqrtf(len2);

    f32 vx = *(f32*)(arg0 + 0x1AC);
    f32 vy = *(f32*)(arg0 + 0x1B0);
    f32 vz = *(f32*)(arg0 + 0x1B4);
    f32 dirX, dirY, dirZ;
    f32 vlen2 = vz * vz + (vx * vx + vy * vy);
    if (lbl_805FD468 == vlen2) {
        dirX = lbl_805FD468;
        dirY = lbl_805FD468;
        dirZ = lbl_805FD468;
    } else {
        f32 inv = 1.0f / sqrtf(vlen2);
        dirX = vx * inv;
        dirY = vy * inv;
        dirZ = vz * inv;
    }

    s32 mask = 0x50;
    f32 sumX = *(f32*)(def + 0x0) + *(f32*)(arg0 + 0x1A0);
    f32 radius = *(f32*)(*(u8**)(arg0 + 0x22C) + 0x3C) + len;
    f32 sumY = *(f32*)(def + 0x4) + *(f32*)(arg0 + 0x1A4);
    f32 sumZ = *(f32*)(def + 0x8) + *(f32*)(arg0 + 0x1A8);
    // Context block (PPC layout): +0 dir, +0xC sphere centre, +0x18 hit point, +0x24 owner,
    // +0x28 radius, +0x2C tested object, +0x30 best hit.
    *(f32*)((u8*)ctx + 0x0) = dirX;
    *(f32*)((u8*)ctx + 0x4) = dirY;
    *(f32*)((u8*)ctx + 0x8) = dirZ;
    *(f32*)((u8*)ctx + 0xC) = sumX * lbl_805FD480;
    *(f32*)((u8*)ctx + 0x10) = sumY * lbl_805FD480;
    *(f32*)((u8*)ctx + 0x14) = sumZ * lbl_805FD480;
    *(f32*)((u8*)ctx + 0x18) = lbl_805FD468;
    *(f32*)((u8*)ctx + 0x1C) = lbl_805FD468;
    *(f32*)((u8*)ctx + 0x20) = lbl_805FD468;
    *(u8**)((u8*)ctx + 0x24) = arg0;
    *(f32*)((u8*)ctx + 0x28) = radius;
    *(u8**)((u8*)ctx + 0x2C) = NULL;
    *(u8**)((u8*)ctx + 0x30) = NULL;

    u8* sweep = *(u8**)(arg0 + 0x22C);
    *(f32*)(sweep + 0x20) = *(f32*)(arg0 + 0x1A0);
    *(f32*)(sweep + 0x24) = *(f32*)(arg0 + 0x1A4);
    *(f32*)(sweep + 0x28) = *(f32*)(arg0 + 0x1A8);
    u8* def2 = *(u8**)(arg0 + 4);
    sweep = *(u8**)(arg0 + 0x22C);
    *(f32*)(sweep + 0x14) = *(f32*)(def2 + 0x0);
    *(f32*)(sweep + 0x18) = *(f32*)(def2 + 0x4);
    *(f32*)(sweep + 0x1C) = *(f32*)(def2 + 0x8);

    if (*(s32*)(arg0 + 0x244) & 0x8000) {
        u8* held = *(u8**)(arg0 + 0x248);
        if (held != NULL) {
            s32 hf = *(s32*)(*(u8**)(held + 0x4) + 0x1C);
            if (hf & 0x40) {
                mask = 0x40;
            } else if (hf & 0x10) {
                mask = 0x10;
            }
        }
    }

    f32 neg1 = lbl_805FD498;
    s32 slotOff = 0;
    for (s32 i = 0; i < ZoneSlotTotal() + 1; i++, slotOff += 0x30) {
        s32 zone = -1;
        if (i == ZoneSlotTotal()) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xB0) + slotOff;
            if (*(s32*)(e + 0x4) == 6) zone = *(s32*)(e + 0x8);
        }
        if (zone < 0) continue;

        s32 off64 = 0;
        s32 off4 = 0;
        u8* zb = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        s32 total = *(s32*)(zb + 0x94) + *(s32*)(zb + 0x98);
        for (s32 j = 0; j < total; j++, off64 += 0x40, off4 += 4) {
            zb = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 nFirst = *(s32*)(zb + 0x94);
            u8* obj;
            u8* ent;
            if (j < nFirst) {
                obj = *(u8**)(*(u8**)(zb + 0x120) + off4);
                ent = *(u8**)(zb + 0x8C) + off64;
            } else {
                s32 k = j - nFirst;
                obj = *(u8**)(*(u8**)(zb + 0x12C) + k * 4);
                ent = *(u8**)(zb + 0x90) + (k << 6);
            }
            if ((mask == 0 || (*(s32*)(ent + 0x1C) & mask)) && (*(s32*)(ent + 0x20) & 2) && obj != NULL) {
                if (obj == *(u8**)(arg0 + 0x23C)) {
                    // the prop itself
                } else if ((*(s32*)(arg0 + 0x244) & 0x8000) && *(u8**)(arg0 + 0x248) != NULL &&
                           *(u8**)(arg0 + 0x248) != obj) {
                    // only the held object may be hit
                } else {
                    u8* shape = *(u8**)(obj + 0x8C);
                    if (shape != NULL) {
                        f32 ox = *(f32*)(obj + 0x18);
                        f32 oy = *(f32*)(obj + 0x1C);
                        f32 oz = *(f32*)(obj + 0x20);
                        f32 ex = *(f32*)((u8*)ctx + 0xC) - ox;
                        f32 ey = *(f32*)((u8*)ctx + 0x10) - oy;
                        f32 ez = *(f32*)((u8*)ctx + 0x14) - oz;
                        f32 rr = *(f32*)((u8*)ctx + 0x28) + *(f32*)(obj + 0x14);
                        f32 d2 = ez * ez + (ex * ex + ey * ey);
                        if (!(d2 <= rr * rr)) d2 = neg1;
                        if (neg1 != d2) {
                            if (shape != NULL && (*(s32*)(*(u8**)(obj + 0x4) + 0x20) & 0x4000)) {
                                fn_801B1778(shape, 0);
                            }
                            *(u8**)((u8*)ctx + 0x2C) = obj;
                            fn_801B154C(*(u8**)(obj + 0x8C), kHashBase, Projectile_SweepShapeCallback, (u8*)ctx);
                        }
                    }
                }
                // The asm always continues with the next entry here (the break path is dead).
            }
        }
    }

    u8* hit = *(u8**)((u8*)ctx + 0x30);
    if (hit != NULL) {
        if (((*(s32*)(*(u8**)(hit + 0x4) + 0x1C) & 0x40) && (*(s32*)(arg0 + 0x244) & 0x40)) ||
            (*(s32*)(*(u8**)(hit + 0x4) + 0x20) & 0x40000000)) {
            return 0;
        }
        *(u8**)(arg0 + 0x24C) = hit;
        *(s32*)(arg0 + 0x14C) = *(s32*)(*(u8**)(hit + 0x9C) + 0x60);
        *(f32*)(arg0 + 0x1D0) = *(f32*)((u8*)ctx + 0x18);
        *(f32*)(arg0 + 0x1D4) = *(f32*)((u8*)ctx + 0x1C);
        *(f32*)(arg0 + 0x1D8) = *(f32*)((u8*)ctx + 0x20);
        return 1;
    }
    return 0;
}

// 0x80068E28
// When arg1's header type bits (word >> 20, 7 bits) equal 1, looks up the record for its id,
// stores the position from arg1 at +0x1D0 and calls the virtual handler at vtable +0x58.
// Always finishes with Entity_HandleEvent.
void Projectile_HandleEvent(u8* arg0, u8* arg1) {
    if (((*(u32*)arg1 >> 0x14) & 0x7F) == 1) {
        u32 id = *(u32*)arg1;
        u8* rec = (u8*)EntityHandle_Resolve(&id, 1);
        *(u8**)(arg0 + 0x24C) = rec;
        if (rec != NULL) {
            u8* sub = *(u8**)(rec + 0x9C);
            if (sub != NULL) {
                *(s32*)(arg0 + 0x14C) = *(s32*)(sub + 0x60);
            }
        }
        f32 fx = *(f32*)(arg1 + 0x4);
        f32 fy = *(f32*)(arg1 + 0x8);
        f32 fz = *(f32*)(arg1 + 0xC);
        *(f32*)(arg0 + 0x1D0) = fx;
        *(f32*)(arg0 + 0x1D4) = fy;
        *(f32*)(arg0 + 0x1D8) = fz;
        // Virtual call at vtable +0x58 with f1 = y, f2 = x (z is spilled to the stack only).
        ((void (*)(u8*, f32, f32))(*(void**)(*(u8**)arg0 + 0x58)))(arg0, fy, fx);
    }
    Entity_HandleEvent(arg0, arg1);
}
}

#include "engine/rend.h"
#include "game/character.h"

extern "C++" u8* Entity_GetBoneCount(u8* ent);        // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern "C" {
void* SpawnHelper(void* owner, void* target);                         // 0x8000C478

s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6); // 0x80065200

void Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                          // 0x801B55F4

extern f32 lbl_805FEB04;                     // 0x805FEB04 (1.0f)

extern f32 lbl_805FEB0C;                     // 0x805FEB0C (0.0f)

extern f32 lbl_805FEB1C;                     // 0x805FEB1C

extern f32 lbl_805FEB50;                     // 0x805FEB50

extern f32 lbl_805FEB54;                     // 0x805FEB54

extern f32 lbl_805FEB58;                     // 0x805FEB58

extern f32 lbl_805FEB5C;                     // 0x805FEB5C

void QuatGetAxisXY(const Quat* q, Vec3* out);  // 0x801453BC

Vec3 Vec3PerpendicularRescaled(u8* a, f32* b);               // 0x80124610

u8*   fn_8018A41C(u8* p, s32 a);                           // 0x8018A41C

extern u8* gProjectileSlots[16];            // 0x803C4000 (pointer table)

extern s32 gProjectileSlotInUse[16];            // 0x803C4040 (flag table)

void fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 e);         // 0x801C4B90

void EffectBeam_MoveEndpoints(u8* obj, f32* a, f32* b);                              // 0x801C5CC0

extern u8  gScriptCtx[];   // 0x803C4298

extern f32 lbl_805FD484;     // 0x805FD484 (1.0f)
}

// Normalizes (x, y, z) into out; the zero vector stays zero (the original guards frsqrte the same way).
static inline void NormalizeOrZero(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    if (lbl_805FD468 == len2) {
        out[0] = lbl_805FD468;
        out[1] = lbl_805FD468;
        out[2] = lbl_805FD468;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

extern "C" {
// 0x80007CD4
// Finds the entry in the table of 16 slots that equals arg0 with a zero flag, releases its
// handle through fn_8018A41C and clears the flag.
void Projectile_ReleaseSlot(u8* arg0) {
    for (s32 i = 0; i < 16; i++) {
        if (arg0 == gProjectileSlots[i] && gProjectileSlotInUse[i] == 0) {
            fn_8018A41C(gProjectileSlots[i], -1);
            gProjectileSlotInUse[i] = 0;
            return;
        }
    }
}
}

// 0x800636A4
void Projectile_Set_Dead(u32 a3) {
    f32 v = lbl_805FD468;
    *(u32*)(a3 + 0x244) |= 0x80000000u;
    *(f32*)(a3 + 0x230) = v;
}

extern "C" {
// 0x8006697C
// Computes the half-extent vector at +0x188 (a perpendicular to the direction towards the player
// or towards +0x1A0 / +0x1AC, scaled by half of the value at +0xEC of the object at +0x228), then
// feeds the two points pos +/- vector to the colliders at +0x234 and +0x238.
void Projectile_ComputeHalfExtent(u8* p) {
    f32 n[3];
    f32 a[3];
    f32 hi[3];
    f32 lo[3];
    u32 flags = *(u32*)(p + 0x244);

    if (flags & 0x2000) {
        u8* pos = *(u8**)(p + 0x4);
        u8* tgt = *(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4);
        f32 px = *(f32*)(pos + 0x0);
        f32 py = *(f32*)(pos + 0x4);
        f32 pz = *(f32*)(pos + 0x8);
        a[0] = *(f32*)(tgt + 0x0) - px;
        a[1] = *(f32*)(tgt + 0x4) - py;
        a[2] = *(f32*)(tgt + 0x8) - pz;
        f32 cx, cy, cz;
        if (flags & 0x20000) {
            f32 vx = *(f32*)(p + 0x1A0) - px;
            f32 vy = *(f32*)(p + 0x1A4) - py;
            f32 vz = *(f32*)(p + 0x1A8) - pz;
            cx = a[1] * vz - a[2] * vy;
            cy = a[2] * vx - a[0] * vz;
            cz = a[0] * vy - a[1] * vx;
        } else {
            f32 wx = *(f32*)(p + 0x1AC);
            f32 wy = *(f32*)(p + 0x1B0);
            f32 wz = *(f32*)(p + 0x1B4);
            cx = a[1] * wz - a[2] * wy;
            cy = a[2] * wx - a[0] * wz;
            cz = a[0] * wy - a[1] * wx;
        }
        NormalizeOrZero(n, cx, cy, cz);
        f32 s = lbl_805FD480 * *(f32*)(*(u8**)(p + 0x228) + 0xEC);
        *(f32*)(p + 0x188) = n[0] * s;
        *(f32*)(p + 0x18C) = n[1] * s;
        *(f32*)(p + 0x190) = n[2] * s;
    } else {
        f32 zero = lbl_805FD468;
        f32 one = lbl_805FD484;
        f32 c0, c1, c2;
        if (flags & 0x20000) {
            u8* pos = *(u8**)(p + 0x4);
            f32 vx = *(f32*)(p + 0x1A0) - *(f32*)(pos + 0x0);
            f32 vy = *(f32*)(p + 0x1A4) - *(f32*)(pos + 0x4);
            f32 vz = *(f32*)(p + 0x1A8) - *(f32*)(pos + 0x8);
            // cross product of v with the axis (0, 0, 1)
            c0 = vy * one - vz * zero;
            c1 = vz * zero - vx * one;
            c2 = vx * zero - vy * zero;
        } else {
            f32 wx = *(f32*)(p + 0x1AC);
            f32 wy = *(f32*)(p + 0x1B0);
            f32 wz = *(f32*)(p + 0x1B4);
            c0 = wy * one - wz * zero;
            c1 = wz * zero - wx * one;
            c2 = wx * zero - wy * zero;
        }
        *(f32*)(p + 0x188) = c0;
        *(f32*)(p + 0x18C) = c1;
        *(f32*)(p + 0x190) = c2;
        NormalizeOrZero(n, *(f32*)(p + 0x188), *(f32*)(p + 0x18C), *(f32*)(p + 0x190));
        *(f32*)(p + 0x188) = n[0];
        *(f32*)(p + 0x18C) = n[1];
        *(f32*)(p + 0x190) = n[2];
        f32 s = lbl_805FD480 * *(f32*)(*(u8**)(p + 0x228) + 0xEC);
        *(f32*)(p + 0x188) = n[0] * s;
        *(f32*)(p + 0x18C) = n[1] * s;
        *(f32*)(p + 0x190) = n[2] * s;
    }
    u8* pos = *(u8**)(p + 0x4);
    hi[0] = *(f32*)(pos + 0x0) + *(f32*)(p + 0x188);
    hi[1] = *(f32*)(pos + 0x4) + *(f32*)(p + 0x18C);
    hi[2] = *(f32*)(pos + 0x8) + *(f32*)(p + 0x190);
    pos = *(u8**)(p + 0x4);
    lo[0] = *(f32*)(pos + 0x0) - *(f32*)(p + 0x188);
    lo[1] = *(f32*)(pos + 0x4) - *(f32*)(p + 0x18C);
    lo[2] = *(f32*)(pos + 0x8) - *(f32*)(p + 0x190);
    u8* col = *(u8**)(p + 0x234);
    if (col != NULL) {
        fn_801C4B90(col, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)col + 0x4)));
    }
    col = *(u8**)(p + 0x238);
    if (col != NULL) {
        EffectBeam_MoveEndpoints(col, hi, lo);
    }
}

// 0x800E9E54
// Computes the launch direction for a projectile hash into out (default: +Y-ish constant, or the
// location's offset for hash 0). Special hashes derive it from the owner's aim axis, from the
// target object at +0xA14, or the owner's Y axis (optionally re-oriented by Vec3PerpendicularRescaled).
void Projectile_GetLaunchDirection(f32* out, u8* ent, u8* loc, u32 hash) {
    f32 zero = lbl_805FEB0C;
    out[2] = zero;
    out[0] = zero;
    out[1] = lbl_805FEB04;
    switch (hash) {
    case 0:
    case 0xB8875711u:
        out[0] = *(f32*)(loc + 0xC);
        out[1] = *(f32*)(loc + 0x10);
        out[2] = *(f32*)(loc + 0x14);
        break;
    case 0x0CFEF9E8u:
        if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x40) {
            QuatGetAxisXY((const Quat*)(ent + 0x17C), (Vec3*)out);
            *(u8*)(ent + 0x190) += 1;
        }
        break;
    case 0xC2C3D0ACu:
        if ((*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x40) && *(s32*)(ent + 0x18C) != 0) {
            QuatGetAxisXY((const Quat*)(ent + 0x17C), (Vec3*)out);
            out[2] = zero;
            Vec3 n = Vec3Normalized(Vec3{out[0], out[1], out[2]});
            out[0] = n.x;
            out[1] = n.y;
            out[2] = lbl_805FEB04;
            Vec3 m = Vec3Normalized(Vec3{out[0], out[1], out[2]});
            out[0] = m.x;
            out[1] = m.y;
            out[2] = m.z;
            *(u8*)(ent + 0x190) += 1;
        }
        break;
    case 0x00C12F4Au:
        if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x20) {
            u8* t = *(u8**)(ent + 0xA14);
            if (t != NULL) {
                f32 vx = *(f32*)(t + 0x18) - *(f32*)(loc + 0x24);
                f32 vy = *(f32*)(t + 0x1C) - *(f32*)(loc + 0x28);
                f32 vz = *(f32*)(t + 0x20) - *(f32*)(loc + 0x2C);
                out[0] = vx;
                out[1] = vy;
                out[2] = vz;
                Vec3 n = Vec3Normalized(Vec3{vx, vy, vz});
                out[0] = n.x;
                out[1] = n.y;
                out[2] = n.z;
            }
        }
        break;
    case 0xCEFC060Eu:
        if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x20) {
            u8* t = *(u8**)(ent + 0xA14);
            if (t != NULL) {
                u8* q = *(u8**)(t + 4);
                f32 vx = *(f32*)(q + 0) - *(f32*)(loc + 0x24);
                f32 vy = *(f32*)(q + 4) - *(f32*)(loc + 0x28);
                f32 vz = *(f32*)(q + 8) - *(f32*)(loc + 0x2C);
                (void)vz;
                out[0] = vx;
                out[1] = vy;
                out[2] = zero;
                Vec3 n = Vec3Normalized(Vec3{vx, vy, zero});
                out[0] = n.x;
                out[1] = n.y;
                out[2] = lbl_805FEB04;
                Vec3 m = Vec3Normalized(Vec3{out[0], out[1], out[2]});
                out[0] = m.x;
                out[1] = m.y;
                out[2] = m.z;
            }
        }
        break;
    case 0xC9323448u: {
        Vec3 a = QuatGetAxisY((const Quat*)(*(u8**)(ent + 4) + 0xC));
        out[0] = a.x;
        out[1] = a.y;
        out[2] = a.z;
        break;
    }
    case 0x2D6C64E5u: {
        Vec3 a = QuatGetAxisY((const Quat*)(*(u8**)(ent + 4) + 0xC));
        out[0] = a.x;
        out[1] = a.y;
        out[2] = a.z;
        if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x10) {
            Vec3 b = Vec3PerpendicularRescaled(ent + 0x7A4, out);
            out[0] = b.x;
            out[1] = b.y;
            out[2] = b.z;
        }
        break;
    }
    default:
        break;
    }
}

// 0x800ECCCC
// Launches a projectile helper from self towards target: picks the start position from one of
// the locator records selected by info (or self's own position), jitters the aim direction by a
// random angle when spread is non-zero, rotates it by the helper's pitch and hands it to
// Prop_OnHit with its speed scale.
void Projectile_LaunchAtTarget(u8* arg0, void* owner, u8* target, u8* info, s32 flags1, s32 flags2, f32 spread) {
    typedef s32 (*TargetCheckFn)(void*);
    typedef u8* (*TargetPosFn)(void*, u8*, u8*);
    f32 aim[3];        // sp80
    f32 start[3];      // sp74
    f32 dir[3];        // sp5C
    f32 loc[12];       // sp90: locator record (+0x24..+0x2C = position)
    u8* helper = (u8*)SpawnHelper(owner, target);
    if (helper == NULL) return;
    u16 infoFlags = *(u16*)info;
    f32 pitch = *(f32*)(*(u8**)(helper + 0x228) + 0xD8);
    aim[0] = lbl_805FEB0C;
    aim[1] = lbl_805FEB0C;
    aim[2] = lbl_805FEB0C;
    s32 idx = (infoFlags & 1) ? (s32)*(u8*)(info + 2) : -1;
    s32 haveLoc;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(arg0)) {
            Entity_GetBoneMatrix(arg0, (u8*)loc, idx);
            haveLoc = 1;
        } else {
            haveLoc = 0;
        }
    } else {
        idx = (infoFlags & 2) ? (s32)*(u8*)(info + 2) : -1;
        if (idx != -1) {
            u8* e = *(u8**)(arg0 + 0x98) + idx * 0xC8;
            haveLoc = 1;
            for (s32 i = 0; i < 12; i++) loc[i] = *(f32*)(e + 0x38 + i * 4);
        } else {
            haveLoc = 0;
        }
    }
    if (haveLoc != 0) {
        start[0] = loc[9];
        start[1] = loc[10];
        start[2] = loc[11];
    } else {
        start[0] = *(f32*)(arg0 + 0x18);
        start[1] = *(f32*)(arg0 + 0x1C);
        start[2] = *(f32*)(arg0 + 0x20);
    }
    if (target == NULL) return;
    if ((*(TargetCheckFn*)(*(u8**)target + 0x4C))(target) != 0 &&
        !(*(u32*)(*(u8**)(target + 0x4) + 0x1C) & 0x20)) {
        return;
    }
    f32* tp = (f32*)(*(TargetPosFn*)(*(u8**)target + 0x44))(target, arg0 + 0x18, arg0);
    aim[0] = tp[0];
    aim[1] = tp[1];
    aim[2] = tp[2];
    s32 noSpread = 0;
    if (spread > lbl_805FEB54 && spread < lbl_805FEB58) noSpread = 1;
    if (noSpread == 0) {
        // random direction in the XY plane, scaled by spread
        f32 ang = lbl_805FEB0C + lbl_805FEB5C * (lbl_805FEB1C * (f32)RandomU32());
        f32 sn = sinf(lbl_805FEB50 * ang);
        f32 cs = cosf(lbl_805FEB50 * ang);
        aim[0] += cs * spread;
        aim[1] += sn * spread;
        aim[2] += lbl_805FEB0C * spread;
    }
    f32 dx = aim[0] - start[0];
    f32 dy = aim[1] - start[1];
    f32 dz = aim[2] - start[2];
    aim[0] = dx;
    aim[1] = dy;
    aim[2] = dz;
    Vec3 n;
    if (dz * dz + (dx * dx + dy * dy) == 0.0f) {
        n.x = 0.0f;
        n.y = 0.0f;
        n.z = 0.0f;
    } else {
        n = Vec3Normalized(Vec3{ dx, dy, dz });
    }
    dir[0] = n.x;
    dir[1] = n.y;
    dir[2] = n.z;
    if (pitch != lbl_805FEB0C) {
        f32 ang = lbl_805FEB50 * pitch;
        f32 cs = cosf(ang);
        f32 sn = sinf(ang);
        f32 x = dir[0];
        f32 y = dir[1];
        f32 z = dir[2];
        dir[0] = x * cs + lbl_805FEB0C * sn;
        dir[1] = y * cs + lbl_805FEB0C * sn;
        dir[2] = z * cs + lbl_805FEB04 * sn;
    }
    f32 speed = *(f32*)(*(u8**)(helper + 0x228) + 0xB8);
    dir[0] *= speed;
    dir[1] *= speed;
    dir[2] *= speed;
    Prop_OnHit(helper, (u8*)start, dir, arg0, 0, flags1 | 0x4000, flags2 | 0x4000);
}
}

extern "C" {
void Entity_Dynamic_Update(u8* p, f32 t, s32 flag);

u8* LightAttachToZoneWorld(u8* attachment);

void fn_800645AC(u8* a3, u8* a4);

void Projectile_UpdateNode(u8* arg0, f32 dt);

void Projectile_OrientToVelocity(u8* p);

void Projectile_UpdateTimer(u8* p, f32 t);

s32 fn_80065F40(u8* p);

void Projectile_Move(u8* arg0, f32 farg0);

u32 fn_80065FE4(u8* a3);

s32 Vec3IsNearZero(const f32* v);

void Projectile_ComputeHalfExtent(u8* p);
}

extern "C" {
// 0x80065D1C
// Per-frame update of a moving object: steps its timer and position, and sends the
// junction/move helpers depending on the flags at +0x244 and the timer at +0x230.
void Projectile_Update(u8* arg0, f32 dt) {
    if (Entity_TestFlags(arg0, 1) == 0) return;

    if (*(f32*)(arg0 + 0x230) <= lbl_805FD468 && !(*(u32*)(arg0 + 0x244) & 0x20000)) {
        Projectile_UpdateTimer(arg0, dt);
        return;
    }

    u8* o228 = *(u8**)(arg0 + 0x228);
    if (*(s32*)(o228 + 0xB4) == 0) fn_80065F40(arg0);

    if (fn_80065FE4(arg0) == 0) {
        *(f32*)(arg0 + 0x230) = *(f32*)(arg0 + 0x230) - dt;
    }
    Projectile_Move(arg0, dt);
    Projectile_OrientToVelocity(arg0);

    if (*(void**)(arg0 + 0x25C) != NULL) {
        u8* a = fn_800526DC(arg0);
        fn_800645AC(*(u8**)(arg0 + 0x25C), a);
        LightAttachToZoneWorld(*(u8**)(arg0 + 0x25C));
    }

    if (*(s32*)(arg0 + 0x234) != 0 || *(s32*)(arg0 + 0x238) != 0) {
        Projectile_ComputeHalfExtent(arg0);
    }

    if (*(void**)(arg0 + 0xA8) != NULL && !(*(u32*)(arg0 + 0x244) & 0x1000)) {
        Vec3 tmp;
        Vec3Sub(&tmp, *(Vec3**)(arg0 + 4), (Vec3*)(arg0 + 0x1A0));
        if (Vec3IsNearZero((const f32*)&tmp) == 0) {
            Projectile_ApplyVectorToChildren(*(u8**)(arg0 + 0xA8), (const f32*)&tmp);
        }
    }

    Vec3Copy((Vec3*)(arg0 + 0x1A0), *(Vec3**)(arg0 + 4));
    Vec3Copy((Vec3*)(arg0 + 0x18), *(Vec3**)(arg0 + 4));
    Projectile_UpdateNode(arg0, dt);
    Entity_Dynamic_Update(arg0, dt, 0);
}
}

extern "C" {
}

static const u32 kHashGoo     = 0x1B164D9Cu;  // "goo"

static const u32 kHashGrass   = 0x5F595D43u;  // "grass"

static const u32 kHashWater   = 0x0C67D66Au;  // "water"

static const u32 kHashWood    = 0x0A08F4B9u;  // "wood"

static const u32 kHashMat5    = 0xB5CE36F5u;

static const u32 kHashMetal   = 0x37363679u;  // "metal"

static const u32 kHashTile    = 0x401A44B0u;  // "tile"

static const u32 kHashDirt    = 0xAEF20C02u;  // "dirt"

static const u32 kHashMat9    = 0x1A811CBEu;

static const u32 kHashDefault = 0xDC1BFEC5u;  // "default"

extern "C" {
void  SgAnimData_Destroy(u8* p);                                      // 0x8016A2B8

void  SgAnimPlayer_Destroy(void* p);                                    // 0x8017493C

void  AnimActor_InitSlots(void* p);                                    // 0x8018A5F4

void  operator_delete(void* p);                                // 0x801D426C

extern u8* gSgMem;     // 0x805FB608 (heap-like object, free function at +4)
}

typedef void (*HeapFreeFn)(void* p, void* heap);

extern "C" {
// Releases a counted sub-object at +0x14 of o (calls SgAnimData_Destroy when its count at +0x10 reaches
// zero), clears o+0 and frees o through the heap object.
static void ReleaseHeapObject(u8* o) {
    u8* sub = *(u8**)(o + 0x14);
    if (sub != NULL) {
        s32 n = *(s32*)(sub + 0x10) - 1;
        *(s32*)(sub + 0x10) = n;
        if (n == 0) {
            SgAnimData_Destroy(sub);
        }
        *(u8**)(o + 0x14) = NULL;
    }
    *(s32*)(o + 0x0) = 0;
    (*(HeapFreeFn*)(gSgMem + 0x4))(o, gSgMem);
}
}

// 0x800645AC
extern "C" void fn_800645AC(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x20) = v0;
    *(f32*)(dst + 0x24) = v1;
    *(f32*)(dst + 0x28) = v2;
}

extern "C" {
// 0x80065F40
// Returns bit 12 of the word at +0x838 of the world block's +0x8 sub-object. The asm also computes a
// squared distance from the object's position at +0x4 to a world point, but that result is dead
// (only cr0 from the final extrwi. is used). The bit is left in cr0 in the original, not in r3.
s32 fn_80065F40(u8* p) {
    (void)p;
    u8* world = *(u8**)gWorldState;
    u32 flags = *(u32*)(*(u8**)(world + 0x8) + 0x838);
    return (s32)((flags >> 12) & 1);
}
}

// 0x80065FE4
extern "C" u32 fn_80065FE4(u8* a3) {
    return *(u32*)(a3 + 0x244) & 0x80u;
}

// 0x80066960
extern "C" void fn_80066960(u8* a3) {
    u8* p = *(u8**)(a3 + 0x0);
    if (p == 0) {
        return;
    }
    *(u32*)(p + 0x0) = 0;
    *(u32*)(a3 + 0x0) = 0;
}

extern "C" {
// 0x8006784C
// Traces a short ray along the object's velocity (+0x1AC) and, on a hit, records the ground
// material hash (+0x14C), the impact point (+0x1B8), normal (+0x1C4) and distance (+0x230).
void Projectile_TraceImpact(u8* p) {
    u32 flags = *(u32*)(p + 0x244);

    if ((flags & 0x8000) && *(s32*)(p + 0x248) != 0 && (flags & 0x10000)) return;

    {
        f32 hit[27];
        f32 start[3];
        f32 end[3];
        u8* tr;
        u8* def;
        f32 s;

        memset(hit, 0, sizeof(hit));
        *(s32*)((u8*)hit + 0x54) = 4;

        tr = *(u8**)(p + 0x4);
        start[0] = *(f32*)(tr + 0x0);
        start[1] = *(f32*)(tr + 0x4);
        start[2] = *(f32*)(tr + 0x8);
        def = *(u8**)(p + 0x228);
        s = *(f32*)(def + 0xD0);
        {
            f32 dx = *(f32*)(p + 0x1AC) * s;
            f32 dy = *(f32*)(p + 0x1B0) * s;
            f32 dz = *(f32*)(p + 0x1B4) * s;
            tr = *(u8**)(p + 0x4);
            end[0] = *(f32*)(tr + 0x0) + dx;
            end[1] = *(f32*)(tr + 0x4) + dy;
            end[2] = *(f32*)(tr + 0x8) + dz;
        }
        *(u32*)(p + 0x244) &= 0xFBFFFFFF;
        if (World_SegmentQuery((u8*)gWorldState, start, end, (u8*)hit, NULL, 0, 0) == 0) return;

        {
            u32 mat = (*(u32*)((u8*)hit + 0x48) >> 12) & 0xF;
            u32 hash;
            switch (mat) {
            case 1:  hash = kHashGoo;   break;
            case 2:  hash = kHashGrass; break;
            case 3:  hash = kHashWater; break;
            case 4:  hash = kHashWood;  break;
            case 5:  hash = kHashMat5;  break;
            case 6:  hash = kHashMetal; break;
            case 7:  hash = kHashTile;  break;
            case 8:  hash = kHashDirt;  break;
            case 9:  hash = kHashMat9;  break;
            default: hash = kHashDefault; break;
            }
            *(u32*)(p + 0x14C) = hash;
        }
        {
            f32 k = 0.1f;
            f32 ox = hit[3] * k;
            f32 oy = hit[4] * k;
            f32 oz = hit[5] * k;
            u32 f2 = *(u32*)(p + 0x244);
            *(f32*)(p + 0x1B8) = hit[0] + ox;
            *(f32*)(p + 0x1BC) = hit[1] + oy;
            *(f32*)(p + 0x1C0) = hit[2] + oz;
            *(f32*)(p + 0x1C4) = hit[3];
            *(f32*)(p + 0x1C8) = hit[4];
            *(f32*)(p + 0x1CC) = hit[5];
            *(u32*)(p + 0x244) = f2 | 0x4000000;
            *(f32*)(p + 0x230) = hit[6] * *(f32*)(*(u8**)(p + 0x228) + 0xD0);
        }
    }
}

// 0x8018A41C
// Deleting destructor: frees the three 0x24-byte slots' payloads and heap objects, then the three
// heap objects at +0x74/+0x78/+0x7C, runs the base destructor and frees p if del > 0.
u8* fn_8018A41C(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* slot = arg0;
        for (s32 i = 0; i < 3; i++, slot += 0x24) {
            if (*(u8**)(slot + 0x8) != NULL) {
                SgAnimPlayer_Destroy(*(u8**)(slot + 0x8));
                *(u8**)(slot + 0x8) = NULL;
                u8* o = *(u8**)(slot + 0x1C);
                ReleaseHeapObject(o);
                *(u8**)(slot + 0x1C) = NULL;
            }
        }
        u8* o = *(u8**)(arg0 + 0x74);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x74) = NULL;
        }
        o = *(u8**)(arg0 + 0x78);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x78) = NULL;
        }
        o = *(u8**)(arg0 + 0x7C);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x7C) = NULL;
        }
        AnimActor_InitSlots(arg0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

extern "C" {
void  BufferFree(void* p);                                    // 0x801D4980


void  fn_80006F40(void* g);                                   // 0x80006F40

void VoiceIdTable_Shutdown(s32 arg5);                                      // 0x80109AE0

void  RumbleShutdown(void);                                      // 0x801B28C4

void  MotionRecognizers_Shutdown(void);                                      // 0x801B31F0

void  NodePoolHolder_Release(void* obj);                                 // 0x801BA424

void  ParticleEffectMgr_FreePools(u8* p);                                     // 0x801C7874

void  TaskTable_Shutdown(u8* pool);                                  // 0x801E7574

extern u8   gGame[];                // 0x803B53A0

extern void* lbl_805FB6D0;          // 0x805FB6D0

extern u8*  gTaskTable;           // 0x805FB8D8 (effect pool)
}

typedef void (*VFn)(u8*);

extern "C" {
extern f32 lbl_803C56B0[];  // 0x803C56B0
}

extern "C" {
// 0x80008298
// Shuts the game session down: frees the effect pool, drains the event queue, destroys the
// per-slot records, the manager objects and the three big buffers, then clears the state flags.
void GameSession_Shutdown(void* p) {
    u8* a = (u8*)p;
    if (gTaskTable != NULL) {
        TaskTable_Shutdown(gTaskTable);
        BufferFree(gTaskTable);
        gTaskTable = NULL;
    }
    *(s32*)(a + 0x50) = 0;
    while (!(*(s32*)(a + 0x5C) < 0 || *(s32*)(a + 0x60) < 0)) {
        s32 head = *(s32*)(a + 0x5C);
        if (*(s32*)(a + 0x60) == head) {
            *(s32*)(a + 0x60) = -1;
            *(s32*)(a + 0x5C) = -1;
        } else {
            *(s32*)(a + 0x5C) = (head + 1) % *(s32*)(a + 0x64);
        }
    }
    VoiceIdTable_Shutdown(0);  // arg is the caller's leftover r5
    for (s32 i = 0; i < 16; i++) {
        if (gProjectileSlotInUse[i] == 0) fn_8018A41C(gProjectileSlots[i], -1);
        gProjectileSlotInUse[i] = 0;
    }
    BufferFree(gProjectileSlots[0]);
    memset(gProjectileSlots, 0, 0x40);

    u8* obj = *(u8**)(gScriptCtx + 0x8);
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x90))(obj);
        BufferFree(*(u8**)(gScriptCtx + 0x8));
        *(u8**)(gScriptCtx + 0x8) = NULL;
    }
    *(u8**)(gScriptCtx + 0x4) = NULL;
    if (lbl_805FB6D0 != NULL) {
        NodePoolHolder_Release(lbl_805FB6D0);
        BufferFree(lbl_805FB6D0);
        lbl_805FB6D0 = NULL;
    }
    ParticleEffectMgr_FreePools(gParticleEffectMgr);
    for (s32 off = 0xC; off <= 0x14; off += 4) {
        if (*(void**)(a + off) != NULL) {
            BufferFree(*(void**)(a + off));
            *(void**)(a + off) = NULL;
        }
    }
    RumbleShutdown();
    MotionRecognizers_Shutdown();
    fn_80006F40(gGame);
    *(s32*)(a + 0x3C) = 0;
    *(u8*)(a + 0x1C) = 0;
    *(u8*)(a + 0x1D) = 0;
    *(u8*)(a + 0x1E) = 0;
}

// 0x80069008
void fn_80069008(void) {
    lbl_803C56B0[0] = lbl_805FD468;
    lbl_803C56B0[1] = lbl_805FD484;
    lbl_803C56B0[2] = lbl_805FD468;
}
}
