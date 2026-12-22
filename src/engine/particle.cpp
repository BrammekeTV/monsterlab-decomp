#include "types.h"
#include <string.h>
#include "engine/math.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);   // 0x80145EE8

void  fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 color);  // 0x801C4B90

u32   RandomU32(void);                                                      // 0x80143460

void  MtxFromLocatorRotation(f32 out[12], const void* rot);         // 0x80143CA8

void  ScalarSet(f32* out, f32 v);                                   // 0x80053250

void  ScalarZero(f32* out);                                         // 0x80055E2C

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0

void  Vec3Copy(Vec3* out, const Vec3* v);                           // 0x80052640

f32   Vec3GetX(const Vec3* v);

f32   Vec3GetY(const Vec3* v);

f32   Vec3GetZ(const Vec3* v);

void  Vec3Length(f32* out, const Vec3* v);                          // 0x80057128

void  Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);        // 0x80053224

void  Vec3Rotate(Vec3* out, const f32 m[9], const Vec3* v);         // 0x8005844C

void  Vec3ScaleBy(Vec3* v, const f32* s);                           // 0x80054A3C

void  Vec3SetUnitZ(Vec3* v);                                        // 0x800549A8

void  fn_80052638(void);                                         // 0x80052638 (empty leaf)

void  fn_8005263C(f32* q);                                          // 0x8005263C (quat identity)

void  fn_800526D0(u8* out);                                         // 0x800526D0 (matrix identity)

void  QuatRotateVec3(u8* out, u8* q, u8* v);                           // 0x80054650

void  ScalarCopy(u8* out, u8* in);                                 // 0x80054840 (copy float)

s32   fn_80058BE8(const f32* a, const f32* b);                      // 0x80058BE8

s32   fn_80058C00(f32 x);                                           // 0x80058C00

void  fn_800636A0(void);                                            // 0x800636A0 (no-op scalar ctor)

f32   RandomFloatRange(f32 lo, f32 hi);                                  // 0x800677D0 (random in range)

u8*   fn_80067844(u8* e);                                           // 0x80067844 (leaf: pointer at +0x5C)

void   Vec4FromVec3ZeroW(u8* out, u8* v);                                  // 0x80082BE0

void   fn_80082F20(u8* out, u8* v);                                  // 0x80082F20 (copy Vec3)

void  Vec4Negate(f32* out, f32* in);                               // 0x80082F68

void  Vec3Fill(u8* vec, f32 v);                                  // 0x8008CE28

s32   Mtx3ToAngles(f32* mat, f32* out);                              // 0x801449A4

void  fn_801458B0(f32* quat, f32* a, f32* b);                       // 0x801458B0

void  fn_801467D4(void);                                            // 0x801467D4 (empty leaf)

void  Vec4SetOnes(u8* out);                                         // 0x8014879C

void   fn_8015EC78(u8* out, u8* in);                                 // 0x8015EC78 (copy vec4)

void  Vec4SetAll(u8* out, u8* in);                                 // 0x8015FD30

void  Vec4Sum(u8* out, u8* a, u8* b);                           // 0x8015FDA4 (vec4 add)

void  Vec4MulScalar(u8* out, u8* v, f32* s);                          // 0x8015FDE8 (vec4 * scalar)

void  Vec4Sub(u8* out, u8* a, u8* b);                           // 0x8015FED8 (vec4 sub)

void  Vec4AddTo(u8* a, u8* b);                                    // 0x8015FFEC (a += b, vec4)

void  fn_8016EB60(u8* v, u8* w);                                    // 0x8016EB60 (v.w = *w)

void  fn_8016F6F0(u8* out, u8* v);                                  // 0x8016F6F0 (out = v.w)

void   ScalarDiv(u8* a3, u8* a4, u8* a5);                          // 0x8016F784

u8* EffectTable_SpawnByHash(u8* table, s32 key);                              // 0x801C3EA4

void  EffectTrail_Restart(u8* obj);                                         // 0x801C42A8

void  ParticleCurve_GetFirstRate4(u8* a, u8* b, f32 t);                             // 0x801C9000

void   ParticleCurve_GetFirstRate(u8* a, u8* b, f32 t);                             // 0x801C911C

void  Basis_FromDirection(u8* obj, const f32* v, f32* out, f32 s);          // 0x801C9DF0

u8*   fn_801CBD28(u8* e);                                           // 0x801CBD28

s32   fn_801CBD38(u8* obj);                                         // 0x801CBD38

u8*   fn_801CC8E0(u8* node);                                        // 0x801CC8E0 (identity leaf)

u8*   fn_801CC8E4(u8* node);                                        // 0x801CC8E4

u8*   fn_801CC8EC(u8* node);                                        // 0x801CC8EC

s32   GetObjFlagBit(u8* obj, s32 bit);                                // 0x801CC8F4

void  Vec4ScaleBy(u8* v, u8* s);                                    // 0x801CEC30 (vec4 *= *s)

void  Vec4MulComponents(u8* a, u8* b);                                    // 0x801CE3D0

f32   Emitter_GetScale(u8* obj);                                         // 0x801CE424

u8*   fn_801CE480(u8* proto);                                       // 0x801CE480

u8*   fn_801CE49C(u8* node);                                        // 0x801CE49C

void  Vec4RandomBetween(u8* out, u8* a, u8* b);                           // 0x801CFEF4 (random vec between a and b)

u8*   fn_801D007C(u8* a);                                           // 0x801D007C

s32   Vec4IsNearZero(u8* v);                                           // 0x801D0084

u8*   fn_801D010C(u8* a);                                           // 0x801D010C

void  Vec3RandomRange(u8* v, f32 lo, f32 hi);                           // 0x801D0114

u8*   fn_801D0224(u8* a);                                           // 0x801D0224

void  Vec4RandomRange(u8* v, f32 lo, f32 hi);                           // 0x801D022C

f32   Vec4GetX(u8* a);                                           // 0x801D0338

u32   F32ToBits(f32 v);                                           // 0x801D0340 (f32 -> u32 bits)

f32   fn_801D0354(u32 bits);                                        // 0x801D0354 (u32 bits -> f32)

void  Vec4SetX(u8* a, f32 v);                                    // 0x801D0368

f32   Vec4GetY(u8* a);                                           // 0x801D0370

void  Vec4SetY(u8* a, f32 v);                                    // 0x801D0378

f32   Vec4GetZ(u8* a);                                           // 0x801D0380

void  Vec4SetZ(u8* a, f32 v);                                    // 0x801D0388

s32   fn_801D0390(u8* a);                                           // 0x801D0390

void  Vec4RandomSpread(u8* out, u8* in);                                 // 0x801D0398

void  Vec4SetW(u8* a, f32 v);                                    // 0x801D04B8

s32   fn_801D04C0(u8* p);                                           // 0x801D04C0

u8*   fn_801D0504(u8* a);                                           // 0x801D0504

void  fn_801D050C(u8* a, u8* b);                                    // 0x801D050C

void  fn_801D0518(u8* a, u8* b);                                    // 0x801D0518

void  fn_801D0524(u8* a, u8* b);                                    // 0x801D0524

f32   Vec4GetW(u8* a);                                           // 0x801D0530

void  Vec4RandomSpreadClamped(u8* out, u8* a, u8* b, f32 lo, f32 hi);           // 0x801D0580

void  fn_801D08D0(u8* a, u8* b);                                    // 0x801D08D0

f32   Particle_RandomAround(u8* p, f32 r);                                    // 0x801D08DC

f32   fn_801D0954(u8* a);                                           // 0x801D0954

void  fn_801D096C(u8* a, s32 v);                                    // 0x801D096C

void  fn_801D09A0(u8* a, s32 v);                                    // 0x801D09A0

s32   fn_801D09A8(u8* a);                                           // 0x801D09A8

void  Vec4RandomUnit(u8* a, u8* b);                                    // 0x801D09B0

extern f32 gParticleScratchMatrix[12];    // 0x8047C5B8 (scratch 3x4 matrix)

extern u8  gEffectTable[];      // 0x8047C7AC (effect table)
}

extern "C" u8* ParticleDef_GetSpinBase(u8* a3);  // 0x801CFEE4

extern "C" u8* ParticleDef_GetSpinVariance(u8* a3);  // 0x801CFEEC

extern "C" s32 ParticleDef_GetShapeKind(u8* a3);  // 0x801D0040

extern "C" u8* ParticleDef_GetSpeeds(u8* a3);  // 0x801D0048

extern "C" f32 ParticleDef_GetSpeedVariance(u8* a3);  // 0x801D0050

extern "C" void Particle_SetPosition(u8* dst, u8* src);  // 0x801D0058

extern "C" void Particle_SetVelocity(u8* dst, u8* src);  // 0x801D0200

extern "C" u8* ParticleDef_GetBoxMax(u8* a3);  // 0x801D04A8

extern "C" u8* ParticleDef_GetBoxMin(u8* a3);  // 0x801D04B0

extern "C" void Particle_SetSpin(u8* dst, u8* src);  // 0x801D0538

extern "C" void Particle_SetBaseColor(u8* dst, u8* src);  // 0x801D055C

extern "C" u8* ParticleDef_GetColorVariance(u8* a3);  // 0x801D089C

extern "C" void Particle_SetBaseSize(u8* dst, u8* src);  // 0x801D08A4

extern "C" u8* ParticleDef_GetSizeVariance(u8* a3);  // 0x801D08C8

extern "C" f32 ParticleDef_GetLifetimeVariance(u8* a3);  // 0x801D095C

extern "C" void Particle_SetLifeLeft(u8* a3, f32 f1);  // 0x801D0964

extern "C" void Particle_SetPrevPosition(u8* dst, u8* src);  // 0x801D0974

extern "C" s32 ParticleDef_GetLinkedEffect(u8* a3);  // 0x801D0998

// Float whose bits are rebuilt as ((b << 24) & 0x80000000) | b, as the original does inline when
// copying a component of a randomised vector (b = the float's bit pattern).
static f32 RebuildBits(f32 x) {
    u32 a = F32ToBits(x);
    u32 b = F32ToBits(x);
    return fn_801D0354(((a << 24) & 0x80000000u) | b);
}

extern "C" {
// 0x801C4F30
// Emits a ribbon segment through center (arg1, +0xC = angle) along the axis dir (arg2): the
// perpendicular to dir is rotated by the dir/angle quaternion and the trail gets the two end
// points center +/- rotated * scale, colored from the 4 floats in arg3 (0..1 -> RGBA bytes).
void ParticleEmitter_EmitRibbonSegment(u8* arg0, f32* arg1, f32* arg2, f32* arg3, f32 scale) {
    Vec3 center = { arg1[0], arg1[1], arg1[2] };
    Vec3 n = Vec3Normalized(*(Vec3*)arg2);

    // cross(n, +Z), normalized
    f32 cx = n.y * 1.0f - n.z * 0.0f;
    f32 cy = n.z * 0.0f - n.x * 1.0f;
    f32 cz = n.x * 0.0f - n.y * 0.0f;
    Vec3 w = Vec3Normalized(Vec3{ cx, cy, cz });

    Quat q;
    QuatFromAxisAngle(&q, &n, arg1[3]);

    // p = q * (w, 0)
    f32 px = (q.y * w.z + (q.w * w.x + q.x * 0.0f)) - q.z * w.y;
    f32 py = q.z * w.x + (q.y * 0.0f + (q.w * w.y - q.x * w.z));
    f32 pz = q.z * 0.0f + ((q.w * w.z + q.x * w.y) - q.y * w.x);
    f32 pw = ((q.w * 0.0f - q.x * w.x) - q.y * w.y) - q.z * w.z;

    // r = p * conj(q)
    f32 nqx = -q.x;
    f32 nqy = -q.y;
    f32 nqz = -q.z;
    f32 rx = (py * nqz + (pw * nqx + px * q.w)) - pz * nqy;
    f32 ry = pz * nqx + (py * q.w + (pw * nqy - px * nqz));
    f32 rz = (pz * q.w) + ((pw * nqz + px * nqy) - py * nqx);

    f32 ox = rx * scale;
    f32 oy = ry * scale;
    f32 oz = rz * scale;
    f32 p1[3] = { center.x + ox, center.y + oy, center.z + oz };
    f32 p2[3] = { center.x - ox, center.y - oy, center.z - oz };

    u32 c[4];
    for (s32 i = 0; i < 4; i++) {
        s32 v = (s32)(255.0f * arg3[i]);
        if (v < 0) v = 0;
        else if (v > 0xFF) v = 0xFF;
        c[i] = (u32)v;
    }
    fn_801C4B90(arg0, p1, p2, 0, 0, c[0] | (c[1] << 8) | (c[2] << 16) | (c[3] << 24));
}

// 0x801C9C0C
// Particle step: starts the fade (flag 0x10) once the age passes (1 - fadeStart) * lifetime, then
// advances the stored value with a randomised rate and updates the reciprocal/derived fields.
void Particle_Step(u8* arg0, f32 dt) {
    u32 flags = *(u32*)(arg0 + 0x0);
    if ((flags & 1) && !((flags >> 4) & 1)) {
        u8* cfg = *(u8**)(arg0 + 0x5C);
        f32 one = 1.0f;
        if (*(f32*)(arg0 + 0x8) < (one - *(f32*)(cfg + 0x13C)) * *(f32*)(cfg + 0x184)) {
            *(u32*)(arg0 + 0x0) = flags | 0x10;
            *(f32*)(arg0 + 0x58) = (*(f32*)(cfg + 0x148) - *(f32*)(cfg + 0x144)) *
                                   (one / (*(f32*)(cfg + 0x184) * (one - *(f32*)(cfg + 0x13C))));
        }
    }
    f32 f2 = *(f32*)(arg0 + 0x4);
    f32 f1 = -f2;
    f32 f3 = *(f32*)(arg0 + 0xC);
    f32 range = *(f32*)(*(u8**)(arg0 + 0x5C) + 0x174);
    f32 base = (f3 - (f1 - (f3 * (f1 / f3)))) - f2;
    f32 r = 2.3283064e-10f * (f32)RandomU32();
    f32 neg = -range;
    f32 cur = *(f32*)(arg0 + 0x50) + dt * *(f32*)(arg0 + 0x58);
    f32 prev = *(f32*)(arg0 + 0x4);
    *(f32*)(arg0 + 0x50) = cur;
    f32 val = (neg + (range - neg) * r) + cur;
    f32 inv = 1.0f / val;
    *(f32*)(arg0 + 0x54) = val;
    f32 nprev = -prev;
    *(f32*)(arg0 + 0xC) = inv;
    *(f32*)(arg0 + 0x4) = (inv - (nprev - (inv * (nprev / inv)))) - base;
}
}

// 0x801CE318
extern "C" f32 ParticleDef_GetLifetime(u8* a3) {
    return *(f32*)(a3 + 0x188);
}

// 0x801CE320
extern "C" f32 Particle_GetLifetime(u8* a3) {
    return *(f32*)(a3 + 0x9C);
}

// 0x801CE390
extern "C" u8* Particle_GetVelocity(u8* a3) {
    return a3 + 0x30;
}

// 0x801CE3A0
extern "C" u8* ParticleDef_GetColorCurve(u8* a3) {
    return a3 + 0xBC;
}

// 0x801CE3A8
extern "C" f32 Particle_GetLifeLeft(u8* a3) {
    return *(f32*)(a3 + 0xA0);
}

// 0x801CE3C8
extern "C" u8* Particle_GetColor(u8* a3) {
    return a3 + 0x40;
}

// 0x801CE414
extern "C" u8* ParticleDef_GetSizeCurve(u8* a3) {
    return a3 + 0xFC;
}

// 0x801CE41C
extern "C" u8* Particle_GetSize(u8* a3) {
    return a3 + 0x50;
}

// 0x801CE53C
extern "C" u8* Particle_GetRotation(u8* a3) {
    return a3 + 0x60;
}

// 0x801CE544
// Returns the address of the block at +0x70.
extern "C" u8* Particle_GetSpin(u8* a3) {
    return a3 + 0x70;
}

// 0x801CE764
extern "C" void Particle_SetLifetime(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x9C) = f1;
}

extern "C" {
// 0x801CEC68
// Initialises a freshly spawned particle `p` from its emitter `em` (proto = em's definition
// record via fn_80067844). Picks the start position/orientation by the proto's shape
// (kind 0/1: random direction around a cone/sphere, kind 2: box/point sources), derives
// velocity, color, size, life and spin from random ranges in the proto, and starts the linked
// effect (proto[0x1E8]) and sound-like object (proto[0x1EC]) if any. `fxMgr` is the effect manager.
void Particle_InitFromEmitter(u8* p, u8* em, f32* basePos, u8* fxMgr) {
    f32 sp370[16], sp340[16];
    f32 sp330[4], sp320[4], sp310[4], sp300[4];
    f32 sp2F0[4], sp2E0[4], sp2D0[4], sp2C0[4], sp2B0[4];
    f32 sp2A0[4], sp290[4], sp280[4];
    f32 sp270[4], sp260[4], sp250[4], sp240[4], sp230[4], sp220[4], sp210[4], sp200[4];
    f32 sp1F0[4], sp1E4[4], sp1D8[4], sp1CC[4], sp1C0[4], sp1B0[4], sp1A4[4], sp198[4];
    f32 sp188[4], sp17C[4], sp170[4], sp160[4], sp150[4], sp140[4], sp130[4], sp124[4];
    f32 sp118[4], sp108[4], spF8[4], spE8[4], spD8[4], spC8[4], spB8[4], spA8[4];
    f32 sp98[4], sp90, sp8C, sp88, sp84, sp80, sp7C, sp78, sp74, sp70, sp6C, sp68, sp64;
    f32 sp60, sp5C, sp58, sp54, sp50, sp4C, sp48, sp44, sp40, sp3C, sp38, sp34, sp30;
    f32 sp2C, sp28, sp24, sp20, sp1C, sp18, sp14, sp10, spC, sp8;

    u8* proto = fn_80067844(em);
    fn_800636A0();
    fn_801467D4();
    fn_801467D4();
    u8* defA = ParticleDef_GetSpinBase(proto);
    u8* defB = ParticleDef_GetSpinVariance(proto);
    fn_801467D4();
    fn_800636A0();
    Vec4Negate(sp250, (f32*)defB);
    Vec4RandomBetween((u8*)sp310, (u8*)sp250, defB);
    Vec4AddTo((u8*)sp310, defA);

    switch (ParticleDef_GetShapeKind(proto)) {
    case 1: {
        f32 f30 = ParticleDef_GetSpeedVariance(proto);
        f30 = RandomFloatRange(-ParticleDef_GetSpeedVariance(proto), f30);
        ScalarSet(&sp70, *(f32*)ParticleDef_GetSpeeds(proto) + f30);
        ScalarCopy((u8*)&sp90, (u8*)&sp70);
        if (GetObjFlagBit(proto, 0) != 0) {
            Particle_SetPosition(p, fn_801D007C(*(u8**)(em + 0x5C)));
            if (Vec4IsNearZero(fn_801D010C(*(u8**)(em + 0x5C))) == 0) {
                Vec4Sub((u8*)sp240, (u8*)basePos, fn_801CBD28(em));
                Particle_SetPosition(p, (u8*)sp240);
            }
        } else {
            Particle_SetPosition(p, (u8*)basePos);
        }
        fn_80052638();
        Vec3RandomRange((u8*)sp300, -1.0f, 1.0f);
        Vec4FromVec3ZeroW((u8*)sp230, (u8*)sp300);
        fn_8015EC78((u8*)sp330, (u8*)sp230);
        Particle_SetVelocity(p, (u8*)sp330);
        Vec3Length(&sp88, (Vec3*)Particle_GetVelocity(p));
        ScalarSet(&sp6C, 0.001f);
        if (fn_80058BE8(&sp88, &sp6C) != 0) {
            ScalarDiv((u8*)&sp68, (u8*)&sp90, (u8*)&sp88);
            Vec4ScaleBy(Particle_GetVelocity(p), (u8*)&sp68);
        } else {
            Vec3SetUnitZ((Vec3*)sp200);
            Vec4FromVec3ZeroW((u8*)sp210, (u8*)sp200);
            Vec4MulScalar((u8*)sp220, (u8*)sp210, &sp90);
            fn_8015EC78(Particle_GetVelocity(p), (u8*)sp220);
        }
        break;
    }
    case 0: {
        f32 f30 = ParticleDef_GetSpeedVariance(proto);
        f30 = RandomFloatRange(-ParticleDef_GetSpeedVariance(proto), f30);
        ScalarSet(&sp64, *(f32*)ParticleDef_GetSpeeds(proto) + f30);
        ScalarCopy((u8*)&sp90, (u8*)&sp64);
        if (GetObjFlagBit(proto, 0) != 0) {
            Particle_SetPosition(p, fn_801D007C(*(u8**)(em + 0x5C)));
            if (Vec4IsNearZero(fn_801D010C(*(u8**)(em + 0x5C))) == 0) {
                Vec4Sub((u8*)sp1F0, (u8*)basePos, fn_801CBD28(em));
                Particle_SetPosition(p, (u8*)sp1F0);
            }
        } else {
            Particle_SetPosition(p, (u8*)basePos);
        }
        Vec3Length(&sp60, (Vec3*)fn_801D0224(em));
        ScalarCopy((u8*)&sp8C, (u8*)&sp60);
        Particle_SetVelocity(p, fn_801D0224(em));
        ScalarDiv((u8*)&sp5C, (u8*)&sp90, (u8*)&sp8C);
        Vec4ScaleBy(Particle_GetVelocity(p), (u8*)&sp5C);
        f32 lo = ((f32*)ParticleDef_GetSpeeds(proto))[1];
        f32 hi = ((f32*)ParticleDef_GetSpeeds(proto))[2];
        f32 range = (hi - lo) * 1.5707964f;
        Vec3Fill((u8*)sp1E4, lo);
        Vec4FromVec3ZeroW((u8*)sp2F0, (u8*)sp1E4);
        if (range >= 0.00001f) {
            Vec4RandomRange((u8*)sp2F0, lo, hi);
            Vec4SetX((u8*)sp2F0, RebuildBits(Vec4GetX((u8*)sp2F0)));
            Vec4SetY((u8*)sp2F0, RebuildBits(Vec4GetY((u8*)sp2F0)));
            Vec4SetZ((u8*)sp2F0, RebuildBits(Vec4GetZ((u8*)sp2F0)));
        }
        ScalarSet(&sp58, 0.63661975f);
        fn_80082F20((u8*)sp1CC, (u8*)sp2F0);
        Vec3MulScalar((Vec3*)sp1D8, (Vec3*)sp1CC, &sp58);
        MtxFromLocatorRotation(gParticleScratchMatrix, sp1D8);
        fn_8016F6F0((u8*)&sp84, Particle_GetVelocity(p));
        Vec3Rotate((Vec3*)sp1C0, gParticleScratchMatrix, (Vec3*)Particle_GetVelocity(p));
        Vec3Copy((Vec3*)Particle_GetVelocity(p), (Vec3*)sp1C0);
        fn_8016EB60(Particle_GetVelocity(p), (u8*)&sp84);
        break;
    }
    case 2: {
        switch (fn_801D0390(proto)) {
        case 0: {
            Vec4RandomSpread((u8*)sp330, ParticleDef_GetBoxMax(proto));
            switch ((s32)RandomFloatRange(0.0f, 2.9f)) {
            case 0: {
                f32 a = Vec4GetX(ParticleDef_GetBoxMax(proto));
                f32 b = Vec4GetX(ParticleDef_GetBoxMin(proto));
                Vec4SetX((u8*)sp330, RebuildBits(RandomFloatRange(b, a)));
                break;
            }
            case 1: {
                f32 a = Vec4GetY(ParticleDef_GetBoxMax(proto));
                f32 b = Vec4GetY(ParticleDef_GetBoxMin(proto));
                Vec4SetY((u8*)sp330, RebuildBits(RandomFloatRange(b, a)));
                break;
            }
            case 2: {
                f32 a = Vec4GetZ(ParticleDef_GetBoxMax(proto));
                f32 b = Vec4GetZ(ParticleDef_GetBoxMin(proto));
                Vec4SetZ((u8*)sp330, RebuildBits(RandomFloatRange(b, a)));
                break;
            }
            }
            Vec4SetW((u8*)sp330, 0.0f);
            Particle_SetPosition(p, (u8*)sp330);
            break;
        }
        case 1: {
            Vec4RandomUnit((u8*)sp330, (u8*)sp320);
            u8* a = ParticleDef_GetBoxMax(proto);
            Vec4RandomBetween((u8*)sp320, ParticleDef_GetBoxMin(proto), a);
            Vec4SetX((u8*)sp320, RebuildBits(Vec4GetX((u8*)sp320)));
            Vec4SetY((u8*)sp320, RebuildBits(Vec4GetY((u8*)sp320)));
            Vec4SetZ((u8*)sp320, RebuildBits(Vec4GetZ((u8*)sp320)));
            Vec4MulComponents((u8*)sp330, (u8*)sp320);
            Vec4SetW((u8*)sp330, 0.0f);
            Particle_SetPosition(p, (u8*)sp330);
            break;
        }
        default:
            Vec4SetOnes((u8*)sp1B0);
            Vec4SetW((u8*)sp330, 0.0f);
            Particle_SetPosition(p, (u8*)sp330);
            break;
        }
        if (GetObjFlagBit(proto, 9) != 0) {
            if (fn_801D04C0(fn_801D0504(proto)) == 0) {
                fn_8005263C(sp2E0);
                Vec3SetUnitZ((Vec3*)sp198);
                fn_80082F20((u8*)sp1A4, fn_801D0224(em));
                fn_801458B0(sp2E0, sp1A4, sp198);
                fn_80082F20((u8*)sp170, fn_801CC8E0(p));
                QuatRotateVec3((u8*)sp17C, (u8*)sp2E0, (u8*)sp170);
                Vec4FromVec3ZeroW((u8*)sp188, (u8*)sp17C);
                Particle_SetPosition(p, (u8*)sp188);
            }
        }
        Vec4SetOnes((u8*)sp160);
        Particle_SetVelocity(p, (u8*)sp160);
        Vec4SetOnes((u8*)sp2D0);
        Vec4SetOnes((u8*)sp2C0);
        Vec4SetOnes((u8*)sp2B0);
        if (*(f32*)ParticleDef_GetSpeeds(proto) != 0.0f) {
            f32 f30 = ParticleDef_GetSpeedVariance(proto);
            f30 = RandomFloatRange(-ParticleDef_GetSpeedVariance(proto), f30);
            ScalarSet(&sp54, *(f32*)ParticleDef_GetSpeeds(proto) + f30);
            ScalarCopy((u8*)&sp90, (u8*)&sp54);
            Vec3Length(&sp80, (Vec3*)fn_801CC8E0(p));
            ScalarSet(&sp50, 0.001f);
            if (fn_80058BE8(&sp80, &sp50) != 0) {
                Vec3Length(&sp48, (Vec3*)fn_801CC8E0(p));
                ScalarDiv((u8*)&sp4C, (u8*)&sp90, (u8*)&sp48);
                Vec4MulScalar((u8*)sp150, fn_801CC8E0(p), &sp4C);
                fn_8015EC78((u8*)sp2D0, (u8*)sp150);
            } else {
                Vec3SetUnitZ((Vec3*)sp124);
                Vec4FromVec3ZeroW((u8*)sp130, (u8*)sp124);
                Vec4MulScalar((u8*)sp140, (u8*)sp130, &sp90);
                fn_8015EC78((u8*)sp2D0, (u8*)sp140);
            }
        }
        if (((f32*)ParticleDef_GetSpeeds(proto))[1] != 0.0f) {
            f32 f30 = ParticleDef_GetSpeedVariance(proto);
            f30 = RandomFloatRange(-ParticleDef_GetSpeedVariance(proto), f30);
            ScalarSet(&sp44, ((f32*)ParticleDef_GetSpeeds(proto))[1] + f30);
            ScalarCopy((u8*)&sp90, (u8*)&sp44);
            Vec4RandomRange((u8*)sp2C0, -1.0f, 1.0f);
            Vec4SetW((u8*)sp2C0, 0.0f);
            fn_80082F20((u8*)sp118, (u8*)sp2C0);
            Vec3Length(&sp3C, (Vec3*)sp118);
            ScalarDiv((u8*)&sp40, (u8*)&sp90, (u8*)&sp3C);
            Vec4ScaleBy((u8*)sp2C0, (u8*)&sp40);
        }
        if (((f32*)ParticleDef_GetSpeeds(proto))[2] != 0.0f) {
            f32 f30 = ParticleDef_GetSpeedVariance(proto);
            f30 = RandomFloatRange(-ParticleDef_GetSpeedVariance(proto), f30);
            ScalarSet(&sp38, ((f32*)ParticleDef_GetSpeeds(proto))[2] + f30);
            ScalarCopy((u8*)&sp90, (u8*)&sp38);
            Vec3Length(&sp30, (Vec3*)fn_801D0224(em));
            ScalarDiv((u8*)&sp34, (u8*)&sp90, (u8*)&sp30);
            Vec4MulScalar((u8*)sp108, fn_801D0224(em), &sp34);
            fn_8015EC78((u8*)sp2B0, (u8*)sp108);
        }
        Vec4Sum((u8*)spF8, (u8*)sp2D0, (u8*)sp2C0);
        fn_8015EC78(Particle_GetVelocity(p), (u8*)spF8);
        Vec4AddTo(Particle_GetVelocity(p), (u8*)sp2B0);
        fn_8016F6F0((u8*)&sp7C, fn_801CC8E0(p));
        ScalarSet(&sp2C, Emitter_GetScale(em));
        Vec3ScaleBy((Vec3*)fn_801CC8E0(p), &sp2C);
        fn_8016EB60(fn_801CC8E0(p), (u8*)&sp7C);
        if (GetObjFlagBit(proto, 0) == 0) {
            Vec4AddTo(fn_801CC8E0(p), (u8*)basePos);
        }
        break;
    }
    }

    if (fn_801CBD38(proto) != 0) {
        f32 f30 = Vec4GetX((u8*)sp310);
        Vec4SetW(Particle_GetVelocity(p), f30);
        Vec4SetW(fn_801CC8E0(p), 0.0f);
        if (Vec4GetX(defB) > 0.01f) {
            f32 ang = RandomFloatRange(0.0f, 6.2831855f);
            Vec4SetW(fn_801CC8E0(p), ang);
        }
    } else {
        fn_8015EC78(Particle_GetSpin(p), (u8*)sp310);
        Vec4SetOnes((u8*)spE8);
        fn_8015EC78(Particle_GetRotation(p), (u8*)spE8);
        if (GetObjFlagBit(proto, 10) != 0) {
            fn_800526D0((u8*)sp370);
            Basis_FromDirection(em, (f32*)fn_801D0224(em), sp370, 0.0f);
            fn_80052638();
            Mtx3ToAngles(sp370, sp2A0);
            Vec4SetX(Particle_GetRotation(p), 1.5707964f * Vec3GetX((Vec3*)sp2A0));
            Vec4SetY(Particle_GetRotation(p), 1.5707964f * Vec3GetY((Vec3*)sp2A0));
            Vec4SetZ(Particle_GetRotation(p), 1.5707964f * Vec3GetZ((Vec3*)sp2A0));
        }
        if (GetObjFlagBit(proto, 3) != 0) {
            fn_801467D4();
            Vec4RandomRange((u8*)sp290, 0.0f, 6.2831855f);
            if (fn_80058C00(Vec4GetX(defB)) != 0) {
                ScalarZero(&sp28);
                fn_801D050C((u8*)sp290, (u8*)&sp28);
            }
            if (fn_80058C00(Vec4GetY(defB)) != 0) {
                ScalarZero(&sp24);
                fn_801D0518((u8*)sp290, (u8*)&sp24);
            }
            if (fn_80058C00(Vec4GetZ(defB)) != 0) {
                ScalarZero(&sp20);
                fn_801D0524((u8*)sp290, (u8*)&sp20);
            }
            if (fn_80058C00(Vec4GetW(defB)) != 0) {
                ScalarZero(&sp1C);
                fn_8016EB60((u8*)sp290, (u8*)&sp1C);
            }
            Vec4AddTo(Particle_GetRotation(p), (u8*)sp290);
        } else if (GetObjFlagBit(proto, 4) != 0) {
            fn_800526D0((u8*)sp340);
            Basis_FromDirection(em, (f32*)Particle_GetVelocity(p), sp340, 0.0f);
            fn_80052638();
            Mtx3ToAngles(sp340, sp280);
            Vec4SetX(Particle_GetRotation(p), 1.5707964f * Vec3GetX((Vec3*)sp280));
            Vec4SetY(Particle_GetRotation(p), 1.5707964f * Vec3GetY((Vec3*)sp280));
            Vec4SetZ(Particle_GetRotation(p), 1.5707964f * Vec3GetZ((Vec3*)sp280));
            Vec4SetOnes((u8*)spD8);
            Particle_SetSpin(p, (u8*)spD8);
        }
    }

    // Color, size, life, spin ranges.
    u8* rangeB = ParticleDef_GetColorVariance(proto);
    Vec4RandomSpreadClamped((u8*)spC8, ParticleDef_GetColorCurve(proto), rangeB, 0.0f, 1.0f);
    Particle_SetBaseColor(p, (u8*)spC8);
    u8* rangeC = ParticleDef_GetSizeVariance(proto);
    Vec4RandomSpreadClamped((u8*)spB8, ParticleDef_GetSizeCurve(proto), rangeC, 0.0001f, 65535.0f);
    Particle_SetBaseSize(p, (u8*)spB8);
    if (fn_80058C00(Vec4GetW(ParticleDef_GetSizeVariance(proto))) == 0) {
        fn_8016F6F0((u8*)&sp18, ParticleDef_GetSizeVariance(proto));
        Vec4SetAll((u8*)sp270, (u8*)&sp18);
        Vec4RandomSpreadClamped((u8*)sp260, ParticleDef_GetSizeCurve(proto), (u8*)sp270, 0.0001f, 65535.0f);
        fn_8016F6F0((u8*)&sp14, (u8*)sp260);
        Vec4SetAll((u8*)spA8, (u8*)&sp14);
        Particle_SetBaseSize(p, (u8*)spA8);
    }
    f32 f30 = fn_801D0954(proto);
    sp10 = Particle_RandomAround(fn_801CE480(proto), f30);
    fn_801D08D0(p, (u8*)&sp10);
    f30 = ParticleDef_GetLifetimeVariance(proto);
    f30 = ParticleDef_GetLifetime(proto) + f30;
    f32 f31 = ParticleDef_GetLifetimeVariance(proto);
    Particle_SetLifetime(p, RandomFloatRange(ParticleDef_GetLifetime(proto) - f31, f30));
    Particle_SetLifeLeft(p, Particle_GetLifetime(p));

    f31 = Particle_GetLifeLeft(p);
    u8* t = Particle_GetColor(p);
    ParticleCurve_GetFirstRate4(ParticleDef_GetColorCurve(proto), t, f31);
    f31 = Particle_GetLifeLeft(p);
    t = Particle_GetSize(p);
    ParticleCurve_GetFirstRate4(ParticleDef_GetSizeCurve(proto), t, f31);
    f31 = Particle_GetLifeLeft(p);
    t = fn_801CE49C(p);
    ParticleCurve_GetFirstRate(fn_801CE480(proto), t, f31);

    Vec4MulComponents(Particle_GetColor(p), *(u8**)(em + 0x70) + 4);
    fn_8016F6F0((u8*)&sp78, Particle_GetVelocity(p));
    ScalarSet(&sp74, Emitter_GetScale(em));
    Vec3ScaleBy((Vec3*)Particle_GetVelocity(p), &sp74);
    fn_8016EB60(Particle_GetVelocity(p), (u8*)&sp78);
    fn_8016F6F0((u8*)&spC, Particle_GetSize(p));
    ScalarCopy((u8*)&sp78, (u8*)&spC);
    Vec3ScaleBy((Vec3*)Particle_GetSize(p), &sp74);
    fn_8016EB60(Particle_GetSize(p), (u8*)&sp78);
    Vec4MulComponents(fn_801CC8E4(p), *(u8**)(em + 0x70) + 4);
    fn_8016F6F0((u8*)&sp8, fn_801CC8EC(p));
    ScalarCopy((u8*)&sp78, (u8*)&sp8);
    Vec3ScaleBy((Vec3*)fn_801CC8EC(p), &sp74);
    fn_8016EB60(fn_801CC8EC(p), (u8*)&sp78);
    fn_801D096C(p, 0);
    Particle_SetPrevPosition(p, fn_801CC8E0(p));

    // Linked effect.
    if (ParticleDef_GetLinkedEffect(proto) != 0) {
        if (GetObjFlagBit(proto, 0) != 0) {
            u8* pos = fn_801CC8E0(p);
            Vec4Sum((u8*)sp98, fn_801CBD28(em), pos);
            if (SpawnEffectAt(fxMgr, (u32)ParticleDef_GetLinkedEffect(proto), sp98, (u8**)(p + 0x90)) == 0) {
                *(u8**)(p + 0x90) = NULL;
            }
        } else {
            u8* pos = fn_801CC8E0(p);
            if (SpawnEffectAt(fxMgr, (u32)ParticleDef_GetLinkedEffect(proto), (f32*)pos, (u8**)(p + 0x90)) == 0) {
                *(u8**)(p + 0x90) = NULL;
            }
        }
    } else {
        fn_801D09A0(p, 0);
    }
    if (*(u8**)(p + 0x90) != NULL) {
        for (s32 i = 0; i < *(s32*)(*(u8**)(p + 0x90) + 0xC); i++) {
            u8* child = *(u8**)(*(u8**)(p + 0x90) + 0x14 + i * 4);
            if (child != NULL) {
                *(s32*)(child + 0x74) = *(s32*)(em + 0x74);
            }
        }
    }

    // Linked object from the effect table.
    if (fn_801D09A8(proto) != 0) {
        u8* obj = EffectTable_SpawnByHash(gEffectTable, fn_801D09A8(proto));
        *(u8**)(p + 0x94) = obj;
        if (obj != NULL) {
            EffectTrail_Restart(obj);
        }
    } else {
        *(u8**)(p + 0x94) = NULL;
    }
}
}

// 0x801CFEE4
extern "C" u8* ParticleDef_GetSpinBase(u8* a3) {
    return a3 + 0x9C;
}

// 0x801CFEEC
extern "C" u8* ParticleDef_GetSpinVariance(u8* a3) {
    return a3 + 0xAC;
}

// 0x801D0040
extern "C" s32 ParticleDef_GetShapeKind(u8* a3) {
    return *(s32*)(a3 + 0x198);
}

// 0x801D0048
extern "C" u8* ParticleDef_GetSpeeds(u8* a3) {
    return a3 + 0x164;
}

// 0x801D0050
extern "C" f32 ParticleDef_GetSpeedVariance(u8* a3) {
    return *(f32*)(a3 + 0x17C);
}

// 0x801D0058
extern "C" void Particle_SetPosition(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x801D0200
extern "C" void Particle_SetVelocity(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x30) = v0;
    *(f32*)(dst + 0x34) = v1;
    *(f32*)(dst + 0x38) = v2;
    *(f32*)(dst + 0x3C) = v3;
}

// 0x801D04A8
extern "C" u8* ParticleDef_GetBoxMax(u8* a3) {
    return a3 + 0x5C;
}

// 0x801D04B0
extern "C" u8* ParticleDef_GetBoxMin(u8* a3) {
    return a3 + 0x4C;
}

// 0x801D0538
extern "C" void Particle_SetSpin(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x70) = v0;
    *(f32*)(dst + 0x74) = v1;
    *(f32*)(dst + 0x78) = v2;
    *(f32*)(dst + 0x7C) = v3;
}

// 0x801D055C
extern "C" void Particle_SetBaseColor(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = v0;
    *(f32*)(dst + 0x14) = v1;
    *(f32*)(dst + 0x18) = v2;
    *(f32*)(dst + 0x1C) = v3;
}

// 0x801D089C
extern "C" u8* ParticleDef_GetColorVariance(u8* a3) {
    return a3 + 0x7C;
}

// 0x801D08A4
extern "C" void Particle_SetBaseSize(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x20) = v0;
    *(f32*)(dst + 0x24) = v1;
    *(f32*)(dst + 0x28) = v2;
    *(f32*)(dst + 0x2C) = v3;
}

// 0x801D08C8
extern "C" u8* ParticleDef_GetSizeVariance(u8* a3) {
    return a3 + 0x8C;
}

// 0x801D095C
extern "C" f32 ParticleDef_GetLifetimeVariance(u8* a3) {
    return *(f32*)(a3 + 0x18C);
}

// 0x801D0964
extern "C" void Particle_SetLifeLeft(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xA0) = f1;
}

// 0x801D0974
extern "C" void Particle_SetPrevPosition(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x80) = v0;
    *(f32*)(dst + 0x84) = v1;
    *(f32*)(dst + 0x88) = v2;
    *(f32*)(dst + 0x8C) = v3;
}

// 0x801D0998
extern "C" s32 ParticleDef_GetLinkedEffect(u8* a3) {
    return *(s32*)(a3 + 0x1E8);
}

#include <math.h>

extern "C" {
f32    sinf(f32 x);                                     // MSL

extern f32 lbl_805FFD54;

extern f32 lbl_805FFE00;

extern f32    lbl_805FFA38;          // 0x805FFA38

extern f32    lbl_805FFA40;          // 0x805FFA40

f32    cosf(f32 x);                                                            // 0x8033EC98 (MSL)

void  fn_801C9B60(u8* p, f32 dt);                             // 0x801C9B60

void  ParticleEmitter_UpdateParticles(u8* node, u8* mgr, f32 dt);                           // 0x801CD790

extern s32 lbl_805FB750;                                      // 0x805FB750

extern f32 lbl_805FFE18;                                      // 0x805FFE18
}

// 0x8016EB60
extern "C" void fn_8016EB60(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x0);
}

extern "C" {
// 0x801A9114
// Calls the getter at slot +0x40 of the object at +0x138, scales the result by the float at +0x74
// and returns the absolute value.
f32 fn_801A9114(u8* arg0) {
    // The getter returns a three-float vector through its first argument (UIElement_GetParentScale, UIParticleEffect_GetParentScale); only x is used.
    // With one float here it wrote over the saved register and the return address on the PC.
    f32 sp8[3];
    u8* sub = *(u8**)(arg0 + 0x138);
    (*(void (**)(f32*, u8*))(sub + 0x40))(sp8, arg0);
    f32 v = *(f32*)(arg0 + 0x74) * sp8[0];
    if (v < lbl_805FFA38) {
        v = v * lbl_805FFA40;
    }
    return v;
}

// 0x801A9A94
// Rotates vector arg2 by the three Euler angles (quarter turns) at arg1+0x17C/0x180/0x184,
// writing xyz to arg0 and copying w.
void Emitter_RotateByEuler(f32* arg0, u8* arg1, f32* arg2) {
    f32 v[3];
    f32 c, s;
    f32 ang;
    f32 x, y, z;

    v[0] = arg2[0];
    ang = 1.5707964f * *(f32*)(arg1 + 0x17C);
    v[1] = arg2[1];
    v[2] = arg2[2];
    c = cosf(ang);
    s = sinf(ang);
    y = v[1] * c + v[2] * -s;
    z = v[2] * c + v[1] * s;
    v[2] = z;
    v[1] = y;
    ang = 1.5707964f * *(f32*)(arg1 + 0x180);
    c = cosf(ang);
    s = sinf(ang);
    z = v[2] * c + v[0] * -s;
    x = v[0] * c + v[2] * s;
    v[0] = x;
    v[2] = z;
    ang = 1.5707964f * *(f32*)(arg1 + 0x184);
    c = cosf(ang);
    s = sinf(ang);
    arg0[3] = arg2[3];
    arg0[2] = v[2];
    y = v[1] * c + v[0] * s;
    x = v[0] * c + v[1] * -s;
    arg0[1] = y;
    arg0[0] = x;
    v[1] = y;
    v[0] = x;
}

// 0x801C9000
// Builds a normalized direction from two points (arg0 = bounds, farg0 = scale): arg1 receives
// the difference vector, then the same vector divided by farg0 * arg0[0].
void ParticleCurve_GetFirstRate4(u8* arg0, u8* arg1, f32 farg0) {
    f32 d0 = *(f32*)(arg0 + 0x20) - *(f32*)(arg0 + 0x10);
    f32 d1 = *(f32*)(arg0 + 0x24) - *(f32*)(arg0 + 0x14);
    f32 d2 = *(f32*)(arg0 + 0x28) - *(f32*)(arg0 + 0x18);
    f32 d3 = *(f32*)(arg0 + 0x2C) - *(f32*)(arg0 + 0x1C);
    f32 s;

    *(f32*)(arg1 + 0x0) = d0;
    *(f32*)(arg1 + 0x4) = d1;
    *(f32*)(arg1 + 0x8) = d2;
    *(f32*)(arg1 + 0xC) = d3;
    s = lbl_805FFD54 / (farg0 * *(f32*)(arg0 + 0x0));
    *(f32*)(arg1 + 0x0) = d0 * s;
    *(f32*)(arg1 + 0x4) = d1 * s;
    *(f32*)(arg1 + 0x8) = d2 * s;
    *(f32*)(arg1 + 0xC) = d3 * s;
}

// 0x801C908C
void ParticleCurve_GetSecondRate4(u8* arg0, u8* arg1, f32 farg0) {
    *(f32*)(arg1 + 0x0) = *(f32*)(arg0 + 0x30) - *(f32*)(arg0 + 0x20);
    *(f32*)(arg1 + 0x4) = *(f32*)(arg0 + 0x34) - *(f32*)(arg0 + 0x24);
    *(f32*)(arg1 + 0x8) = *(f32*)(arg0 + 0x38) - *(f32*)(arg0 + 0x28);
    *(f32*)(arg1 + 0xC) = *(f32*)(arg0 + 0x3C) - *(f32*)(arg0 + 0x2C);
    f32 s = lbl_805FFD54 / (farg0 * (lbl_805FFD54 - *(f32*)(arg0 + 0x0)));
    *(f32*)(arg1 + 0x0) = *(f32*)(arg1 + 0x0) * s;
    *(f32*)(arg1 + 0x4) = *(f32*)(arg1 + 0x4) * s;
    *(f32*)(arg1 + 0x8) = *(f32*)(arg1 + 0x8) * s;
    *(f32*)(arg1 + 0xC) = *(f32*)(arg1 + 0xC) * s;
}
}

// 0x801C911C
extern "C" void ParticleCurve_GetFirstRate(u8* a3, u8* out, f32 f1) {
    f32 span = *(f32*)(a3 + 0x8) - *(f32*)(a3 + 0x4);
    *(f32*)out = span;
    f32 scale = f1 * *(f32*)a3;
    *(f32*)out = span * (lbl_805FFD54 / scale);
}

// 0x801C9148
extern "C" void ParticleCurve_GetSecondRate(u8* a3, u8* a4, f32 f1) {
    f32 d = *(f32*)(a3 + 12) - *(f32*)(a3 + 8);
    *(f32*)a4 = d;
    f32 r = lbl_805FFD54 - *(f32*)a3;
    *(f32*)a4 = d * (lbl_805FFD54 / (f1 * r));
}

// 0x801CE2BC
extern "C" void fn_801CE2BC(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x801CE2C4
extern "C" f32 fn_801CE2C4(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x801CE2CC
extern "C" f32 fn_801CE2CC(u8* a3) {
    return *(f32*)(a3 + 0x184);
}

// 0x801CE2D4
// Sets bit 0x4 of the flags at +0x0 when a4 is not 0, clears it otherwise.
extern "C" void fn_801CE2D4(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x0);
    if (a4 != 0) {
        flags |= 0x4u;
    } else {
        flags &= ~0x4u;
    }
    *(u32*)(a3 + 0x0) = flags;
}

// 0x801CE2FC
// Returns bit 0x4 of the word at +0x0 as 0 or 1.
extern "C" u32 fn_801CE2FC(u8* a3) {
    return (*(u32*)(a3 + 0x0) >> 2) & 0x1u;
}

// 0x801CE308
extern "C" void fn_801CE308(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x801CE310
extern "C" f32 fn_801CE310(u8* a3) {
    return *(f32*)(a3 + 0x4);
}

// 0x801CE328
extern "C" u8* fn_801CE328(u8* a3) {
    return *(u8**)(a3 + 0x90);
}

extern "C" {
// 0x801CE330
void fn_801CE330(u8* arg0, u8* arg1) {
    s32 i = 0;
    for (u8* slot = arg0; i < *(s32*)(arg0 + 0xC); slot += 4, i++) {
        u8* dst = *(u8**)(slot + 0x14);
        if (dst != NULL) {
            *(f32*)(dst + 0x10) = *(f32*)(arg1 + 0x0);
            *(f32*)(dst + 0x14) = *(f32*)(arg1 + 0x4);
            *(f32*)(dst + 0x18) = *(f32*)(arg1 + 0x8);
            *(f32*)(dst + 0x1C) = *(f32*)(arg1 + 0xC);
        }
    }
}
}

// 0x801CE380
extern "C" u8* fn_801CE380(u8* a3) {
    return *(u8**)(a3 + 0x94);
}

// 0x801CE388
extern "C" u8* fn_801CE388(u8* a3) {
    return a3 + 0x20;
}

// 0x801CE398
extern "C" f32 fn_801CE398(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

extern "C" {
// 0x801CE3B0
void fn_801CE3B0(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x98) = *(s32*)(arg0 + 0x98) | (s32)PpcSlw(1u, arg1);
}
}

// 0x801CE478
extern "C" f32 fn_801CE478(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801CE480
extern "C" u8* fn_801CE480(u8* a3) {
    return a3 + 0x14C;
}

// 0x801CE488
// Stores the float at +0x0 of a4 at +0xA8 of a3.
extern "C" void fn_801CE488(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a4 + 0x0);
}

// 0x801CE494
extern "C" u8* fn_801CE494(u8* a3) {
    return a3 + 0xA4;
}

// 0x801CE49C
// Returns the address of the block at +0xA8.
extern "C" u8* fn_801CE49C(u8* a3) {
    return a3 + 0xA8;
}

extern "C" {
// 0x801CE4A4
void fn_801CE4A4(u8* arg0, u8* arg1) {
    f32 out[4];
    f32* src;
    if (*(s32*)(arg1 + 0x74) != 0) {
        u8* obj = *(u8**)(arg1 + 0x5C);
        f32 in[4];
        in[0] = *(f32*)(obj + 0xC);
        in[1] = *(f32*)(obj + 0x10);
        in[2] = *(f32*)(obj + 0x14);
        in[3] = *(f32*)(obj + 0x18);
        Emitter_RotateByEuler((f32*)out, *(u8**)(arg1 + 0x74), in);
        src = out;
    } else {
        src = (f32*)(*(u8**)(arg1 + 0x5C) + 0xC);
    }
    *(f32*)(arg0 + 0x0) = src[0];
    *(f32*)(arg0 + 0x4) = src[1];
    *(f32*)(arg0 + 0x8) = src[2];
    *(f32*)(arg0 + 0xC) = src[3];
}
}

// 0x801CE6D0
extern "C" f32 fn_801CE6D0(u8* a3) {
    return *(f32*)(a3 + 0x190);
}

extern "C" {
// 0x801CE6D8
void fn_801CE6D8(f32* arg0, f32* arg1) {
    *arg0 = sinf(lbl_805FFE00 * *arg1);
}
}

// 0x801CE718
extern "C" u8* fn_801CE718(u8* a3) {
    return a3 + 0x1C;
}

extern "C" {
// 0x801CE7FC
// Per-frame update when the manager's +0x1C record has byte +0x20 == 0: walks the list at +0x18,
// updates nodes of the current group (+0x24) every frame or, for flagged nodes, once every 4 frames
// (at 4x dt), then runs fn_801C9B60 and advances the global phase counter 0..3.
void fn_801CE7FC(u8* p, f32 dt) {
    if (*(u8*)(*(u8**)(p + 0x1c) + 0x20) != 0) return;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x4) = 0;
    u8* link = *(u8**)(*(u8**)(p + 0x18) + 0x14);
    u8* node = link ? link + 8 : NULL;
    f32 four = lbl_805FFE18;
    while (node != NULL) {
        u8* l = *(u8**)(node - 4);
        u8* next = l ? l + 8 : NULL;
        if (*(s32*)(p + 0x24) == *(s32*)(node + 0x7c)) {
            if (!((*(u32*)(node + 0x0) >> 5) & 1)) {
                ParticleEmitter_UpdateParticles(node, p, dt);
            } else if (lbl_805FB750 == *(s32*)(p + 0x4) % 4) {
                ParticleEmitter_UpdateParticles(node, p, four * dt);
            }
        }
        node = next;
        *(s32*)(p + 0x4) = *(s32*)(p + 0x4) + 1;
    }
    fn_801C9B60(p, dt);
    lbl_805FB750 = lbl_805FB750 + 1;
    if (lbl_805FB750 == 4) lbl_805FB750 = 0;
}

// 0x801CEC30
// Scales the four floats of v by the float *s.
void Vec4ScaleBy(u8* v, u8* s) {
    f32 k = *(f32*)s;

    *(f32*)(v + 0x0) = *(f32*)(v + 0x0) * k;
    *(f32*)(v + 0x4) = *(f32*)(v + 0x4) * k;
    *(f32*)(v + 0x8) = *(f32*)(v + 0x8) * k;
    *(f32*)(v + 0xC) = *(f32*)(v + 0xC) * k;
}
}

// 0x801D007C
extern "C" u8* fn_801D007C(u8* a3) {
    return a3 + 0x2C;
}

// 0x801D010C
extern "C" u8* fn_801D010C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801D0224
extern "C" u8* fn_801D0224(u8* a3) {
    return a3 + 0x30;
}

// 0x801D0390
extern "C" s32 fn_801D0390(u8* a3) {
    return *(s32*)(a3 + 0x19C);
}

// 0x801D0504
extern "C" u8* fn_801D0504(u8* a3) {
    return a3 + 0x6C;
}

// 0x801D050C
// Stores the float at +0x0 of a4 at +0x0 of a3.
extern "C" void fn_801D050C(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x801D0518
// Stores the float at +0x0 of a4 at +0x4 of a3.
extern "C" void fn_801D0518(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x0);
}

// 0x801D0524
// Stores the float at +0x0 of a4 at +0x8 of a3.
extern "C" void fn_801D0524(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x0);
}

// 0x801D08D0
// Stores the float at +0x0 of a4 at +0xA4 of a3.
extern "C" void fn_801D08D0(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xA4) = *(f32*)(a4 + 0x0);
}

// 0x801D0954
extern "C" f32 fn_801D0954(u8* a3) {
    return *(f32*)(a3 + 0x180);
}

// 0x801D096C
extern "C" void fn_801D096C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x98) = a4;
}

// 0x801D09A0
extern "C" void fn_801D09A0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x90) = a4;
}

// 0x801D09A8
extern "C" s32 fn_801D09A8(u8* a3) {
    return *(s32*)(a3 + 0x1EC);
}
