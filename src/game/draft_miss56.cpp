// Decompiled functions from the miss56 batch (0x8002xxxx - 0x8018xxxx): script registrars,
// welding/experiment helpers, menu and effect objects.
#include "game/clip_ring.h"
#include "types.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   RegisterScriptFunc(const char* name, s32 type, void* fn);   // 0x801DC91C

s32   RaySceneTest(void* ray);                                      // 0x80070458 (ignores its argument)

int   SysSprintf(char* buf, const char* fmt, ...);

void  fn_800C6D98(u8* slot, u8* owner, u8* e);                      // 0x800C6D98
void  fn_800C6CE4(u8* slot, u8* owner, u8* e);                      // 0x800C6CE4
void  fn_800C6E48(u8* slot, u8* owner, u8* e);                      // 0x800C6E48
void  fn_800C5FC8(u8* e);                                           // 0x800C5FC8
void  fn_800712B8(void);                                            // 0x800712B8
u8*   fn_800C407C(u8* p, s32 a, void* params, s32 b);               // 0x800C407C (base ctor)
void* memset(void* p, int c, size_t n);
s32   fn_800CD4E8(u8* p);                                            // 0x800CD4E8
s32   fn_800CD744(u8* p);                                           // 0x800CD744
s32   fn_801EC880(u8* p, u32 hash);                                 // 0x801EC880
u32   StringHash(const char* s);                                    // 0x801EB704
f32   Stitching_Objects_ScoreStaple(u8* a, u8* b, u8* flag);                          // 0x800C8118
u8*   fn_800C73EC(u8* h);                                           // 0x800C73EC
BOOL  fn_801B50B0(void* unused, u8* obj);                           // 0x801B50B0
f64   fn_8033F1F4(f64 x);                                           // 0x8033F1F4 (arc-cosine-like, f64 in/out)
void  fn_8017493C(void* p);                                         // 0x8017493C
void fn_8016A2B8(u8* p);                                            // 0x8016A2B8
void  fn_8018A5F4(void* p);                                         // 0x8018A5F4

void  fn_800690D4(u8* p, s32 a, void* params, s32 b);               // 0x800690D4 (base ctor)

u8*   fn_8006FBDC(void);                                            // 0x8006FBDC

u32   MachineIsOn(void);
s32   IsFull(void);
s32   IsNewlyFull(void);
s32   IsSpinning(void);
s32   NeedWheelSound(void);
s32   StoppedSpinning(void);
void  HighlightSelected(void);
void  FieldRepairParticleOn(void);
void  FieldRepairParticleUpdate(void);
void  FieldRepairParticleOff(void);
void  PlayHealthRecoverySound(void);
s32 WeldingOverPlate(u8* arg0);
void  WeldingGunOffUpdate(ScriptCtx* a0);
void  WeldingGunOnUpdate(ScriptCtx* a0);
s32   WeldingOverTrench(ScriptCtx* a0);
s32   WeldingOverDangerZone(void);
void  WeldingResetShakeCount(u8* a3);
void  WeldingUpdateShake(u8* a3);
void  WeldingResetOverheatCounter(u8* a3);
void  StartWeldLightingEffect(u8* a3);
void  StartBrokenGunLightingEffect(u8* a3);
void  StopWeldLightingEffect(u8* a3);
void  WeldingGunHeatDecrease(u8* a3);
}

extern u8    lbl_8035D6D0[];        // 0x8035D6D0 (vtable)
extern u8    lbl_8035D3C0[];        // 0x8035D3C0 (vtable)

extern "C++" s32 gZoneResourceSize;    // 0x805FB94C
extern f32   lbl_803473D0[];
extern f32   lbl_803473C0[];
extern u8    lbl_8035F258[];        // 0x8035F258 (vtable)
extern u8*   lbl_805FB608;           // 0x805FB608 (heap-like object, free function at +4)
extern u8    gWorldState[];         // 0x803E6D00 (+0xC = frame delta)

extern "C" {

// 0x8002D400
// Registers the script callbacks of this minigame (type 0x1D = query, 0x4E = action).
s32 fn_8002D400(void) {
    RegisterScriptFunc("MachineIsOn", 0x1d, (void*)MachineIsOn);
    RegisterScriptFunc("IsFull", 0x1d, (void*)IsFull);
    RegisterScriptFunc("IsNewlyFull", 0x1d, (void*)IsNewlyFull);
    RegisterScriptFunc("IsSpinning", 0x1d, (void*)IsSpinning);
    RegisterScriptFunc("NeedWheelSound", 0x1d, (void*)NeedWheelSound);
    RegisterScriptFunc("StoppedSpinning", 0x1d, (void*)StoppedSpinning);
    RegisterScriptFunc("HighlightSelected", 0x4e, (void*)HighlightSelected);
    RegisterScriptFunc("FieldRepairParticleOn", 0x4e, (void*)FieldRepairParticleOn);
    RegisterScriptFunc("FieldRepairParticleUpdate", 0x4e, (void*)FieldRepairParticleUpdate);
    RegisterScriptFunc("FieldRepairParticleOff", 0x4e, (void*)FieldRepairParticleOff);
    return RegisterScriptFunc("PlayHealthRecoverySound", 0x4e, (void*)PlayHealthRecoverySound);
}

// 0x8007919C
// Registers the script callbacks of this minigame (type 0x1D = query, 0x4E = action).
s32 fn_8007919C(void) {
    RegisterScriptFunc("WeldingGunOffUpdate", 0x4e, (void*)WeldingGunOffUpdate);
    RegisterScriptFunc("WeldingGunOnUpdate", 0x4e, (void*)WeldingGunOnUpdate);
    RegisterScriptFunc("WeldingOverPlate", 0x1d, (void*)WeldingOverPlate);
    RegisterScriptFunc("WeldingOverTrench", 0x1d, (void*)WeldingOverTrench);
    RegisterScriptFunc("WeldingOverDangerZone", 0x1d, (void*)WeldingOverDangerZone);
    RegisterScriptFunc("WeldingResetShakeCount", 0x4e, (void*)WeldingResetShakeCount);
    RegisterScriptFunc("WeldingUpdateShake", 0x4e, (void*)WeldingUpdateShake);
    RegisterScriptFunc("WeldingResetOverheatCounter", 0x4e, (void*)WeldingResetOverheatCounter);
    RegisterScriptFunc("StartWeldLightingEffect", 0x4e, (void*)StartWeldLightingEffect);
    RegisterScriptFunc("StartBrokenGunLightingEffect", 0x4e, (void*)StartBrokenGunLightingEffect);
    RegisterScriptFunc("StopWeldLightingEffect", 0x4e, (void*)StopWeldLightingEffect);
    return RegisterScriptFunc("WeldingGunHeatDecrease", 0x4e, (void*)WeldingGunHeatDecrease);
}

typedef u8* (*GetObjFn)(u8* self);

// 0x800A610C
// Constructor: base ctor, then runs twice with two successive vtables (lbl_8035D6D0 then
// lbl_8035D3C0): sets flags |= 0x600000 at +0x15C, hides the vtable-slot-0xC object and clears
// bit 1 (first pass also bit 0) of the flags at +0x20 of the object at +4.
void* fn_800A610C(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    fn_800690D4(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = lbl_8035D6D0;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* v = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(v + 0x8) &= 0xFFFFFFFD;
    }
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) &= ~3u;
    *(void**)arg0 = lbl_8035D3C0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* v = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(v + 0x8) &= 0xFFFFFFFD;
    }
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) &= 0xFFFFFFFD;
    return arg0;
}

typedef void (*VCallSelf)(u8* self);

// 0x800B20A4
// Swept sphere test: moves arg1 (previous position +0x20.., current +0x14.., radius +0x3C)
// against every sphere (centre +0x14.., radius +0x3C, skipping those with +0xC != 0) of every
// group in the list at +0x8C of arg0 (groups: +0x28 count, +0x24 items; list: +0x10 count,
// +0xC groups). Returns 1 on a hit with t <= 1 and writes the hit sphere centre to arg2
// (if non-null); otherwise zeroes arg2 and returns 0.
s32 fn_800B20A4(u8* arg0, u8* arg1, f32* arg2) {
    f32 dx = *(f32*)(arg1 + 0x14) - *(f32*)(arg1 + 0x20);
    f32 dy = *(f32*)(arg1 + 0x18) - *(f32*)(arg1 + 0x24);
    f32 dz = *(f32*)(arg1 + 0x1C) - *(f32*)(arg1 + 0x28);
    u8* list = *(u8**)(arg0 + 0x8C);
    if (list != NULL) {
        u32 nGroups = *(u32*)(list + 0x10);
        for (u32 gi = 0; gi < nGroups; gi++) {
            u8* group = *(u8**)(*(u8**)(list + 0xC) + gi * 4);
            if (group == NULL) continue;
            u32 nItems = *(u32*)(group + 0x28);
            for (u32 k = 0; k < nItems; k++) {
                u8* item = *(u8**)(*(u8**)(group + 0x24) + k * 4);
                if (*(s32*)(item + 0xC) != 0) continue;
                f32 px = *(f32*)(item + 0x14) - *(f32*)(arg1 + 0x20);
                f32 py = *(f32*)(item + 0x18) - *(f32*)(arg1 + 0x24);
                f32 pz = *(f32*)(item + 0x1C) - *(f32*)(arg1 + 0x28);
                f32 rr = *(f32*)(item + 0x3C) + *(f32*)(arg1 + 0x3C);
                f32 c = ((pz * pz) + ((px * px) + (py * py))) - (rr * rr);
                f32 vx = 0.0f - dx;
                f32 vy = 0.0f - dy;
                f32 vz = 0.0f - dz;
                f32 t = 0.0f;
                BOOL ok;
                if (c < 0.0f) {
                    ok = 1;   // already overlapping at the start: t = 0
                } else {
                    f32 a = (vz * vz) + ((vx * vx) + (vy * vy));
                    if (a < 0.0001f) {
                        ok = 0;
                    } else {
                        f32 b = (vz * pz) + ((vx * px) + (vy * py));
                        if (b >= 0.0f) {
                            ok = 0;
                        } else {
                            f32 disc = (b * b) - (a * c);
                            if (disc < 0.0f) {
                                ok = 0;
                            } else {
                                f32 root = 0.0f;
                                if (!(disc <= 0.0f)) {
                                    root = (f32)sqrt((double)disc);  // original: frsqrte + 2 Newton steps
                                }
                                ok = 1;
                                t = (-b - root) / a;
                            }
                        }
                    }
                }
                if (ok && t <= 1.0f) {
                    if (arg2 != NULL) {
                        arg2[0] = *(f32*)(item + 0x14);
                        arg2[1] = *(f32*)(item + 0x18);
                        arg2[2] = *(f32*)(item + 0x1C);
                    }
                    return 1;
                }
            }
        }
    }
    if (arg2 != NULL) {
        arg2[0] = 0.0f;
        arg2[1] = 0.0f;
        arg2[2] = 0.0f;
    }
    return 0;
}

// 0x800C76F4
// Registers the zone's pickup objects with arg0 by their type hash (*(*(e+0x9C)+8)): three
// kinds go into the 0x14-byte-entry tables at +0x7E4 (count at +0x1788), +0x14 (+0x1784) and
// +0xFB4 (+0x178C); the last kind also latches its position (+0x268..) and scales it by 1.0.
void Stitching_Objects_Register(u8* arg0) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
        for (s32 j = 0; j < *(s32*)(zone + 0x98); j++) {
            u8* e = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            u8* info = *(u8**)(e + 0x9C);
            s32 hash = info != NULL ? *(s32*)(info + 8) : 0;
            switch (hash) {
                case 0x7679BB8A:
                    fn_800C6D98(arg0 + *(s32*)(arg0 + 0x1788) * 0x14 + 0x7E4, arg0, e);
                    *(s32*)(arg0 + 0x1788) = *(s32*)(arg0 + 0x1788) + 1;
                    break;
                case 0x7D4CAD3F:
                    *(u32*)(e + 0xF0) = 0xD9D1E8B2u;
                    fn_800C5FC8(e);
                    fn_800C6CE4(arg0 + *(s32*)(arg0 + 0x1784) * 0x14 + 0x14, arg0, e);
                    *(s32*)(arg0 + 0x1784) = *(s32*)(arg0 + 0x1784) + 1;
                    break;
                case (s32)0xA2D827D5:
                    fn_800C6E48(arg0 + *(s32*)(arg0 + 0x178C) * 0x14 + 0xFB4, arg0, e);
                    *(s32*)(arg0 + 0x178C) = *(s32*)(arg0 + 0x178C) + 1;
                    *(u32*)(e + 0x15C) |= 0x400000;
                    if (*(u8*)(e + 0x264) == 0) {
                        *(f32*)(e + 0x268) = *(f32*)(e + 0x8);
                        *(f32*)(e + 0x26C) = *(f32*)(e + 0xC);
                        *(f32*)(e + 0x270) = *(f32*)(e + 0x10);
                        *(u8*)(e + 0x264) = 1;
                    }
                    *(f32*)(e + 0x8) = *(f32*)(e + 0x268) * 1.0f;
                    *(f32*)(e + 0xC) = *(f32*)(e + 0x26C) * 1.0f;
                    *(f32*)(e + 0x10) = *(f32*)(e + 0x270) * 1.0f;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x8000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x10000000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x4000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x10000000;
                    break;
            }
        }
    }
}

// 0x800C8A74
// Recomputes the fill fraction p[1] (+0x4) from the two contributions p[2] (+0x8) and p[3] (+0xC),
// each scaled by a per-difficulty table (clamped to 0..1; -1 when both are 0), triggers
// fn_800712B8 when either has reached its limit, then accumulates p[3] + p[0] + p[2] into
// p[0] clamped to 0..100.
void Stitching_Score_Recompute(f32* p) {
    if (p[2] == 0.0f && p[3] == 0.0f) {
        p[1] = -1.0f;
    } else if (p[3] == 0.0f) {
        p[1] = p[2] / lbl_803473D0[RaySceneTest(NULL)];
    } else if (p[2] == 0.0f) {
        f32 t = (0.5f * p[3]) / lbl_803473C0[RaySceneTest(NULL)];
        p[1] = t;
        p[1] = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    } else {
        f32 t0 = (0.5f * p[2]) / lbl_803473D0[RaySceneTest(NULL)];
        f32 t = t0 + ((0.5f * p[3]) / lbl_803473C0[RaySceneTest(NULL)]);
        p[1] = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    }
    if (p[2] >= 0.75f * lbl_803473D0[RaySceneTest(NULL)] || p[3] >= lbl_803473C0[RaySceneTest(NULL)]) {
        fn_800712B8();
    }
    f32 sum = p[3] + (p[0] + p[2]);
    p[0] = sum < 0.0f ? 0.0f : (sum > 100.0f ? 100.0f : sum);
}

// 0x800C8C8C
// Constructor: base ctor, then sets the vtable (lbl_8035F258), clears two fields and sets up the
// 0x4B-slot ring container at +0x468 (head/tail -1, capacity 0x4B, slots at +0x480) plus 50
// zeroed words at +0x39C.
void* fn_800C8C8C(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    fn_800C407C(arg0, arg1, arg2, arg3);
    *(s32*)(arg0 + 0x394) = 0;
    *(void**)arg0 = lbl_8035F258;
    *(s32*)(arg0 + 0x398) = 0;
    u8* slot = arg0 + 0x480;
    for (s32 i = 0; i < 0x4B; i++, slot += 4) {
        memset(slot, 0, 4);
    }
    *(u8**)(arg0 + 0x478) = arg0 + 0x480;
    *(s32*)(arg0 + 0x474) = 0x4B;
    *(s32*)(arg0 + 0x470) = -1;
    *(s32*)(arg0 + 0x46C) = -1;
    *(s32*)(arg0 + 0x468) = 0;
    for (s32 off = 0x39C; off <= 0x460; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    return arg0;
}

// 0x800C954C
// Collects the guide ids of the staple tile: for each difficulty letter ('e','m','h','x' from
// the data bytes lbl_805FE4C0..3) up to RaySceneTest(), looks up
// "staple_tile_%02d_%c_guide_%02d" for guide 1..*(+0x94) in the table at +0x94 and stores every
// found index at +0x2A4 (count in +0x394).
void Stitching_Tile_CollectGuides(u8* arg0) {
    if (fn_800CD4E8(arg0) != 0) return;
    if (fn_800CD744(arg0) != 0) return;
    static const char kLetters[4] = {'e', 'm', 'h', 'x'};
    char buf[0x40];
    *(s32*)(arg0 + 0x394) = 0;
    for (s32 i = 0; i < RaySceneTest(NULL) + 1; i++) {
        for (s32 j = 1; j <= *(s32*)(arg0 + 0x94); j++) {
            SysSprintf(buf, "staple_tile_%02d_%c_guide_%02d", *(s32*)(arg0 + 0x398), (s8)kLetters[i], j);
            s32 idx = fn_801EC880(arg0 + 0x94, StringHash(buf));
            if (idx > -1) {
                *(s32*)(arg0 + 0x2A4 + *(s32*)(arg0 + 0x394) * 4) = idx;
                *(s32*)(arg0 + 0x394) = *(s32*)(arg0 + 0x394) + 1;
            }
        }
    }
}

// 0x800CC3E8
// If a target id is set (+0x268): measures it with Stitching_Objects_ScoreStaple(id +0x264, target, &flag), stores
// the distance (+0x278) and a "far/blocked" byte (+0x27C = 0 only when dist >= 0.75 and flag 0),
// then looks the target object up, reparents it (fn_801B50B0), raises its flag bit 0, copies
// its +0xCC float into its y position and clears the target id.
void Stitching_Reticle_FireStapleImpl(u8* arg0) {
    fn_8006FBDC();
    if (*(s32*)(arg0 + 0x268) != 0) {
        u8 flag = 0;
        f64 d = Stitching_Objects_ScoreStaple((u8*)(intptr_t)*(s32*)(arg0 + 0x264), (u8*)(intptr_t)*(s32*)(arg0 + 0x268), &flag);
        f32 df = (f32)d;
        *(f32*)(arg0 + 0x278) = (f32)d;
        if (df >= 0.75f && flag == 0) {
            *(u8*)(arg0 + 0x27C) = 0;
        } else {
            *(u8*)(arg0 + 0x27C) = 1;
        }
        u8* obj = fn_800C73EC((u8*)(intptr_t)*(s32*)(arg0 + 0x268));
        if (obj != NULL) {
            fn_801B50B0(arg0, obj);
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x1;
            u8* p = *(u8**)(obj + 4);
            f32 y = *(f32*)(obj + 0xCC);
            f32 x = *(f32*)(p + 0x0);
            f32 z = *(f32*)(p + 0x8);
            *(f32*)(p + 0x0) = x;
            *(f32*)(p + 0x4) = y;
            *(f32*)(p + 0x8) = z;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
        }
        *(s32*)(arg0 + 0x268) = 0;
    }
}

// 0x80145F9C
// Quaternion slerp: out = slerp(a, b, t). Takes the shorter arc (negates b when dot < 0) and
// falls back to a linear blend when the quaternions are nearly parallel.
void fn_80145F9C(f32* arg0, f32* arg1, f32* arg2, f32 farg0) {
    f32 t = farg0;
    f32 bx = arg2[0], by = arg2[1], bz = arg2[2], bw = arg2[3];
    f32 dot = (arg1[3] * bw) + ((arg1[2] * bz) + ((arg1[0] * bx) + (arg1[1] * by)));
    f32 q[4];
    if (dot < 0.0f) {
        q[0] = -bx;
        q[1] = -by;
        q[2] = -bz;
        q[3] = -bw;
        dot = -dot;
    } else {
        q[0] = bx;
        q[1] = by;
        q[2] = bz;
        q[3] = bw;
    }
    f32 s0, s1 = t;
    if ((1.0f - dot) > 0.0001f) {
        f32 c = dot;
        if (c < -1.0f) c = -1.0f;
        else if (c > 1.0f) c = 1.0f;
        f32 k = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        f32 inv = 1.0f / sinf(1.5707964f * k);
        s0 = inv * sinf(1.5707964f * ((1.0f - t) * k));
        s1 = inv * sinf(1.5707964f * (t * k));
    } else {
        s0 = 1.0f - t;
    }
    arg0[0] = (s0 * arg1[0]) + (s1 * q[0]);
    arg0[1] = (s0 * arg1[1]) + (s1 * q[1]);
    arg0[2] = (s0 * arg1[2]) + (s1 * q[2]);
    arg0[3] = (s0 * arg1[3]) + (s1 * q[3]);
}

typedef void (*FreeFn)(void* p, void* heap);

// Releases a pooled slot object: drops the refcount of its resource at +0x14 (calling
// fn_8016A2B8 when it reaches 0), clears the slot and frees it through the heap object.
static void FreeSlotObj(u8* obj) {
    u8* res = *(u8**)(obj + 0x14);
    if (res != NULL) {
        s32 rc = *(s32*)(res + 0x10) - 1;
        *(s32*)(res + 0x10) = rc;
        if (rc == 0) fn_8016A2B8(res);
        *(s32*)(obj + 0x14) = 0;
    }
    *(s32*)obj = 0;
    (*(FreeFn*)(lbl_805FB608 + 4))(obj, lbl_805FB608);
}

// Finds the index of the 8-byte entry whose first word is key in the table tbl (count at +8,
// entries at *(tbl+0xC)); -1 if there is none or tbl is NULL.
static s32 FindTableKey(u8* tbl, u32 key) {
    if (tbl == NULL) return -1;
    s32 n = *(s32*)(tbl + 8);
    for (s32 i = 0; i < n; i++) {
        if (*(u32*)(*(u8**)(tbl + 0xC) + i * 8) == key) return i;
    }
    return -1;
}

// 0x8018C0A8
// Resets the three 0x24-byte slots (each with an owned object at +0x1C, notified through
// fn_8017493C) and the three objects at +0x74/+0x78/+0x7C, runs fn_8018A5F4, stores arg1 at
// +0x70, then (after releasing the slots again) looks up the table at *(+0x70)+0x4C and caches the
// indices of the entries with keys 0x8AF38396 (+0xA0) and 0xBD126405 (+0xA4).
void fn_8018C0A8(u8* arg0, u8* arg1) {
    for (s32 i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 0x24;
        if (*(s32*)(slot + 8) != 0) {
            fn_8017493C(*(void**)(slot + 8));
            *(s32*)(slot + 8) = 0;
            FreeSlotObj(*(u8**)(slot + 0x1C));
            *(s32*)(slot + 0x1C) = 0;
        }
    }
    for (s32 off = 0x74; off <= 0x7C; off += 4) {
        u8* o = *(u8**)(arg0 + off);
        if (o != NULL) {
            FreeSlotObj(o);
            *(s32*)(arg0 + off) = 0;
        }
    }
    fn_8018A5F4(arg0);
    *(u8**)(arg0 + 0x70) = arg1;
    *(s32*)(arg0 + 0) = 0;
    for (s32 i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 0x24;
        if (*(s32*)(slot + 8) != 0) {
            fn_8017493C(*(void**)(slot + 8));
            *(s32*)(slot + 8) = 0;
            FreeSlotObj(*(u8**)(slot + 0x1C));
            *(s32*)(slot + 0x1C) = 0;
        }
    }
    u8* tbl = *(u8**)(*(u8**)(arg0 + 0x70) + 0x4C);   // fn_801DA7C0(*(arg0+0x70))
    *(u8**)arg0 = tbl;
    *(s32*)(arg0 + 0xA0) = FindTableKey(tbl, 0x8AF38396u);
    *(s32*)(arg0 + 0xA4) = FindTableKey(*(u8**)arg0, 0xBD126405u);
}

}  // extern "C"
