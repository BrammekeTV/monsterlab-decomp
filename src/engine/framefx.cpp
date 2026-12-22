#include <math.h>
#include <stdint.h>
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include <stdio.h>
#include "game/node_ref.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "game/fp_convert.h"
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {
u8*   Entity_GetBoneCount(u8* ent);                                           // 0x801B55A8 (locator count, returned as an integer value)
}

extern "C" {
void  Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                         // 0x801B55F4

u8*   fn_801D6D78(void);                                              // 0x801D6D78 (camera record: 3x3 matrix at +0, translation at +0x24)

s32   FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);                   // 0x8016195C

extern u8   gFrameFx[];         // 0x8040E5F0 (frame effects object)

void fn_80166468(void* fx, u8* p);                      // 0x80166468

void FrameFx_HeightSplat_Apply(void* fx, u8* p);                      // 0x8016834C

void fn_801630F0(void* fx, u8* p);                      // 0x801630F0

void fn_80163514(void* fx, u8* p);                      // 0x80163514

void fn_8016578C(void* fx, u8* p);                      // 0x8016578C
}

extern "C++" f32 lbl_805FF380;      // 0x805FF380 (float constant)

extern "C++" f32 lbl_805FF384;      // 0x805FF384 (float constant)

extern "C++" f32 lbl_805FF490;      // 0x805FF490 (float constant)

extern "C++" f32 lbl_805FF494;      // 0x805FF494 (float constant)

extern "C++" f32 lbl_805FF4D0;      // 0x805FF4D0 (float constant)

extern "C++" f32 lbl_805FF4D4;      // 0x805FF4D4 (float constant)

extern "C++" f32 lbl_805FF4E8;      // 0x805FF4E8 (float constant)

extern "C++" f32 lbl_805FF4EC;      // 0x805FF4EC (float constant)

extern "C++" f32 lbl_805FF530;      // 0x805FF530 (float constant)

extern "C++" f32 lbl_805FF534;      // 0x805FF534 (float constant)

extern "C++" f32 lbl_805FF590;      // 0x805FF590 (float constant)

extern "C++" f32 lbl_805FF594;      // 0x805FF594 (float constant)

extern "C" {
u32  RandomU32(void);                                           // 0x80143460

u8*  Rend_BuildScreenGrid(s32 a);                                        // 0x80156AC0

void fn_80156CD8(void);                                         // 0x80156CD8 (empty)

void ScreenGrid_GetBuffers(s32 idx, s32 flag, void* c, u32** out);          // 0x80156CDC

void fn_80156F3C(s32 idx);                                      // 0x80156F3C (empty)

typedef s32 (*TrajectoryFn)(f32* in, f32* outPos, f32* outScale);

u8* LightFog_GetCurrentParams(u8* a3);  // 0x8015ECA0

extern u8 gLightFogSettings[];

u32  HslToColor(f32 x, f32 s, f32 v);  // 0x8014B1A8 (hue -> packed RGBA, x = hue fraction)

extern f32 gHueCycleChannelWeights[4];             // 0x80376840 (per-channel weights)

void Mtx43RotateZ(u8* m, f32 angle);                              // 0x801451A0

void   fn_801604F4(u8* p);                                                      // 0x801604F4 (asm passes gLightFogSettings)

extern u8   gEffectHandlePool[];

void   LightFogSettings_Init(u8* p);                                                 // 0x801601DC

void   fn_801608C8(u8* p);                                                 // 0x801608C8
}

extern "C" void FrameFx_RequestStopAll(u8*);

extern "C" {
void FrameFx_Flash_Apply(u8* arg0, u8* arg1);  // 0x80162E4C

void FrameFx_WaveGrid_Apply(u8* arg0, u8* arg1);  // 0x80163890

void FrameFx_RadialWave_Apply(u8* mgr, u8* slot);  // 0x80166114

void FrameFx_ColorBlend_Apply(void* fx, u8* p);  // 0x801665E4

void FrameFx_ColorOverride_Apply(void* fx, u8* p);  // 0x80166C44

void FrameFx_HueCycle_Apply(void* fx, u8* p);  // 0x80168440

void FrameFx_ColorTint_Apply(void* fx, u8* p);  // 0x80168A58

void FrameFx_Vignette_Apply(u8* mgr, u8* p);  // 0x80168E6C

void FrameFx_Tint_Apply(u8* mgr, u8* p);  // 0x801692C0
}

// Resolves the locator that a script reference selects: by locator index (bit 0, via Entity_GetBoneMatrix) or by
// the slot table at obj+0x98 (bit 1, 0xC8-byte slots whose 12 floats at +0x38 are the locator).
// Returns 0 when the reference selects nothing.
static s32 ResolveLocator(u8* obj, u8* ref, f32 loc[12]) {
    u16 flags = *(u16*)ref;
    s32 idx;
    if (flags & 1) idx = *(u8*)(ref + 2);
    else idx = -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)loc, idx);
            return 1;
        }
        return 0;
    }
    s32 idx2;
    if (flags & 2) idx2 = *(u8*)(ref + 2);
    else idx2 = -1;
    if (idx2 != -1) {
        u8* src = *(u8**)(obj + 0x98) + idx2 * 0xC8;
        for (s32 i = 0; i < 12; i++) loc[i] = *(f32*)(src + 0x38 + i * 4);
        return 1;
    }
    return 0;
}

// Blend one 4-float colour slot of the effect record towards `src` by weight t.
static void BlendSlot(u32 off, const f32* src, f32 t) {
    f32 mul[4];
    for (int i = 0; i < 4; i++) mul[i] = src[i] * t;
    u8* rec = LightFog_GetCurrentParams(gLightFogSettings);
    f32 w = 1.0f - t;
    f32 res[4];
    for (int i = 0; i < 4; i++) res[i] = *(f32*)(rec + off + i * 4) * w + mul[i];
    rec = LightFog_GetCurrentParams(gLightFogSettings);
    for (int i = 0; i < 4; i++) *(f32*)(rec + off + i * 4) = res[i];
}

extern "C" {
// Apply the 3x3 part of m to 0x240 packed (x,y,z) vertices in place.
static void ApplyMtx(const f32* m, u8* v) {
    for (s32 i = 0; i < 0x240; i++, v += 0xC) {
        f32 x = *(f32*)(v + 0), y = *(f32*)(v + 4), z = *(f32*)(v + 8);
        *(f32*)(v + 0) = m[6] * z + (m[0] * x + m[3] * y);
        *(f32*)(v + 4) = m[7] * z + (m[1] * x + m[4] * y);
        *(f32*)(v + 8) = m[8] * z + (m[2] * x + m[5] * y);
    }
}

// Random float in [0,1).
static inline f32 Rand01(void) { return 2.3283064e-10f * (f32)RandomU32(); }

// Advances a 0x20-byte ring cursor (cursor at flagOff-4) when the s16 flag at flagOff is set:
// clears the flag, stores the previous ring index at flagOff+2 and sets the ring index at base+0x380 to the new cursor & 0x1F.
static void StepRingCursor(u8* rec, u8* base, s32 flagOff) {
    if (*(s16*)(rec + flagOff) != 0) {
        s32 cur = *(s32*)(rec + flagOff - 4) + 0x20;
        *(s32*)(rec + flagOff - 4) = cur;
        *(s16*)(rec + flagOff) = 0;
        *(s16*)(rec + flagOff + 2) = (s16)*(s32*)(base + 0x380);
        *(s32*)(base + 0x380) = cur & 0x1F;
    }
}
}

extern "C" {
// 0x800E7D78
// Script callback FrameFxRippleAtChild: takes the locator a1 selects, transforms its position (loc[9..11])
// by the inverse of the camera matrix (fn_801D6D78: 3x3 at +0, translation at +0x24), maps it to
// screen coordinates (0..1, y flipped) and starts the ripple frame effect there with strength a2.
void FrameFxRippleAtChild(void* a0, u32 /*0x30*/ a1, f32 a2) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    f32 loc[12];
    if (ResolveLocator(obj, ref, loc) == 0) return;
    u8* cam = fn_801D6D78();
    f32 m0 = *(f32*)(cam + 0x0), m1 = *(f32*)(cam + 0x4), m2 = *(f32*)(cam + 0x8);
    f32 m3 = *(f32*)(cam + 0xC), m4 = *(f32*)(cam + 0x10), m5 = *(f32*)(cam + 0x14);
    f32 m6 = *(f32*)(cam + 0x18), m7 = *(f32*)(cam + 0x1C), m8 = *(f32*)(cam + 0x20);
    f32 n0 = (m2 * m2) + ((m0 * m0) + (m1 * m1));
    f32 n1 = (m5 * m5) + ((m3 * m3) + (m4 * m4));
    f32 i0 = 1.0f / n0;
    f32 i1 = 1.0f / n1;
    f32 a0v = m0 * i0;   // inverse of the (row-orthogonal) matrix: each element scaled by 1 / |row|^2
    f32 a3v = m3 * i0;
    f32 a1v = m1 * i1;
    f32 a4v = m4 * i1;
    f32 a6v = m6 * i0;
    f32 a7v = m7 * i1;
    f32 n2 = (m8 * m8) + ((m6 * m6) + (m7 * m7));
    f32 i2 = 1.0f / n2;
    f32 a2v = m2 * i2;
    f32 a5v = m5 * i2;
    f32 a8v = m8 * i2;
    f32 ntx = -*(f32*)(cam + 0x24);
    f32 nty = -*(f32*)(cam + 0x28);
    f32 ntz = -*(f32*)(cam + 0x2C);
    f32 lx = loc[9], ly = loc[10], lz = loc[11];
    f32 tx = (a2v * ntz) + ((a0v * ntx) + (a1v * nty));
    f32 ty = (a5v * ntz) + ((a3v * ntx) + (a4v * nty));
    f32 tz = (a8v * ntz) + ((a6v * ntx) + (a7v * nty));
    f32 vx = tx + ((a2v * lz) + ((a0v * lx) + (a1v * ly)));
    f32 vy = ty + ((a5v * lz) + ((a3v * lx) + (a4v * ly)));
    (void)tz;
    f32 sy = 1.0f - (0.5f + (vy / ((f32)VideoGetHeight(&gVideo) - 1.0f)));
    f32 sx = 0.5f + (vx / ((f32)VideoGetWidth(&gVideo) - 1.0f));
    if (sx < 0.0f) {
        sx = 0.0f;
    } else if (sx > 1.0f) {
        sx = 1.0f;
    }
    if (sy < 0.0f) {
        sy = 0.0f;
    } else if (sy > 1.0f) {
        sy = 1.0f;
    }
    FrameFxRipple(sx, sy, a2);
}

// 0x801606A4
// Runs the trajectory callback at +0x388 for the event and spawns a frame effect (kind 9).
void FrameFx_FireEvent(u8* arg0, u8* arg1) {
    TrajectoryFn fn = *(TrajectoryFn*)(arg0 + 0x388);
    if (fn != NULL
        && (*(s16*)(arg1 + 0x4) != 1 || *(s32*)(arg1 + 0xC) != 0
            || *(s32*)(arg0 + 0x384) % 8 == *(s32*)(arg1 + 0x0) % 8)) {
        f32 in[3];
        f32 out[3];
        f32 eff[3];
        f32 scale;
        *(s32*)(arg1 + 0xC) = 0;
        in[0] = *(f32*)(arg1 + 0x10);
        in[1] = *(f32*)(arg1 + 0x14);
        in[2] = *(f32*)(arg1 + 0x18);
        if (fn(in, out, &scale) != 0) {
            f32 v;
            eff[0] = out[0];
            eff[1] = out[1];
            v = 0.001f * (scale * *(f32*)(arg1 + 0x8));
            if (*(s16*)(arg1 + 0x4) == 1) {
                v *= 2.0f * (2.3283064e-10f * (f32)RandomU32() - 0.5f);
            }
            eff[2] = v;
            FrameFx_StartEffect(gFrameFx, 9, 0, eff);
            *(s32*)(arg1 + 0xC) = 1;
        }
    }
}

// 0x80160808
// Walks the 32 records at arg0 (28 bytes each, type halfword at +4). Types 1 and 2 call
// FrameFx_FireEvent; type 2 also advances the record's word at +0 by 0x20 (wrapped to 5 bits) and
// swaps the value at arg0 + 0x380 into the record. Bumps the counter at arg0 + 0x384.
void FrameFx_UpdateEvents(u8* arg0) {
    s32 i = 0;
    u8* p = arg0;
    do {
        s16 type = *(s16*)(p + 0x4);
        if (type == 1 || type == 2) {
            FrameFx_FireEvent(arg0, p);
        }
        if (type == 2) {
            s32 next = *(s32*)p + 0x20;
            *(s32*)p = next;
            *(s16*)(p + 0x4) = 0;
            *(s16*)(p + 0x6) = (s16)*(s32*)(arg0 + 0x380);
            *(s32*)(arg0 + 0x380) = next & 0x1F;
        }
        i += 1;
        p += 0x1C;
    } while (i < 0x20);
    *(s32*)(arg0 + 0x384) += 1;
}

// 0x80160AFC
// Runs StepRingCursor over the eight 0x70-byte records at arg0 (four cursors each).
void FrameFx_StepRingCursors(u8* arg0) {
    u8* rec = arg0;
    for (s32 i = 0; i < 8; i++) {
        StepRingCursor(rec, arg0, 0x4);
        StepRingCursor(rec, arg0, 0x20);
        StepRingCursor(rec, arg0, 0x3C);
        StepRingCursor(rec, arg0, 0x58);
        rec += 0x70;
    }
}

// 0x80161398
// Per-kind update thunk: forwards the frame-effects object and record to the handler for kind.
void FrameFx_ApplySlot(u32 kind, u8* p) {
    switch (kind) {
    case 0:
    case 1:
    case 2:
        FrameFx_Flash_Apply(gFrameFx, p);
        return;
    case 3:
        fn_80166468(gFrameFx, p);
        return;
    case 4:
        FrameFx_ColorTint_Apply(gFrameFx, p);
        return;
    case 5:
    case 6:
        FrameFx_ColorBlend_Apply(gFrameFx, p);
        return;
    case 7:
        FrameFx_HueCycle_Apply(gFrameFx, p);
        return;
    case 8:
        FrameFx_WaveGrid_Apply(gFrameFx, p);
        return;
    case 9:
        FrameFx_HeightSplat_Apply(gFrameFx, p);
        return;
    case 10:
        FrameFx_RadialWave_Apply(gFrameFx, p);
        return;
    case 11:
        fn_801630F0(gFrameFx, p);
        return;
    case 12:
        fn_80163514(gFrameFx, p);
        return;
    case 13:
        FrameFx_Tint_Apply(gFrameFx, p);
        return;
    case 14:
        FrameFx_Vignette_Apply(gFrameFx, p);
        return;
    case 19:
        fn_8016578C(gFrameFx, p);
        return;
    case 20:
        FrameFx_ColorOverride_Apply(gFrameFx, p);
        return;
    default:  // 15..18 and anything above 20: nothing to do
        return;
    }
}

// 0x80162840
// Initialises a record: 64 entries (stride 0xD8 from +0xC0) with {j|0x40, j+1, 0} at +0/+8/+0x10,
// plus the tail fields, then runs LightFogSettings_Init / fn_801608C8 on the two global tables.
void FrameFx_InitRecords(u8* arg0) {
    for (s32 j = 0; j < 0x40; j++) {
        u8* e = arg0 + 0xC0 + j * 0xD8;
        *(s32*)(e + 0x0) = j | 0x40;
        *(s32*)(e + 0x8) = j + 1;
        *(s32*)(e + 0x10) = 0;
    }
    *(s32*)(arg0 + 0x35F0) = -1;
    *(s32*)(arg0 + 0x3600) = 0;
    memset(arg0 + 0x3618, 0, 0xAA0);
    *(s32*)(arg0 + 0x40B8) = 0;
    *(f32*)(arg0 + 0x40C0) = 0.0f;
    *(s32*)(arg0 + 0x40BC) = 1;
    *(s32*)(arg0 + 0x3614) = 0;
    *(s32*)(arg0 + 0x3604) = 0;
    *(s32*)(arg0 + 0x3608) = 0;
    *(s32*)(arg0 + 0x360C) = 0;
    *(s32*)(arg0 + 0x3610) = 0;
    LightFogSettings_Init(gLightFogSettings);
    fn_801608C8(gEffectHandlePool);
}

// 0x801629D0
// For each of the 16 records (0x360 bytes, four 0xD8-byte sub-entries from +0xC4): sub-entries
// that match the id and are in state 1 or 2 get their flag byte (+0x10 of the sub-entry) set.
void FrameFx_FlagById(u8* arg0, s32 arg1) {
    u8* p = arg0;
    for (s32 i = 0; i < 0x10; i++) {
        if (arg1 == *(s32*)(p + 0xC4) && (u32)(*(s32*)(p + 0xD0) - 1) <= 1u) {
            *(u8*)(p + 0xD4) = 1;
        }
        if (arg1 == *(s32*)(p + 0x19C) && (u32)(*(s32*)(p + 0x1A8) - 1) <= 1u) {
            *(u8*)(p + 0x1AC) = 1;
        }
        if (arg1 == *(s32*)(p + 0x274) && (u32)(*(s32*)(p + 0x280) - 1) <= 1u) {
            *(u8*)(p + 0x284) = 1;
        }
        if (arg1 == *(s32*)(p + 0x34C) && (u32)(*(s32*)(p + 0x358) - 1) <= 1u) {
            *(u8*)(p + 0x35C) = 1;
        }
        p += 0x360;
    }
}

// 0x80162B6C
// Returns 1 if n matches the id at +0xC4/+0x19C/+0x274/+0x34C of any of the 16 entries (stride
// 0x360) with its state (+0xD0/+0x1A8/+0x280/+0x358) in 1..3, else 0.
s32 FrameFx_IsActive(void* obj, s32 n) {
    u8* p = (u8*)obj;
    s32 i;
    for (i = 0; i < 0x10; i++) {
        if (*(s32*)(p + 0xC4) == n && (u32)(*(s32*)(p + 0xD0) - 1) <= 2U) {
            return 1;
        }
        if (*(s32*)(p + 0x19C) == n && (u32)(*(s32*)(p + 0x1A8) - 1) <= 2U) {
            return 1;
        }
        if (*(s32*)(p + 0x274) == n && (u32)(*(s32*)(p + 0x280) - 1) <= 2U) {
            return 1;
        }
        if (*(s32*)(p + 0x34C) == n && (u32)(*(s32*)(p + 0x358) - 1) <= 2U) {
            return 1;
        }
        p += 0x360;
    }
    return 0;
}

// 0x80162C28
// Sets the per-slot flag bytes (+4 after each state word equal to 1 or 2) across the 8 entries
// (stride 0x6C0) of gFrameFx, then runs the two init helpers.
void FrameFx_InitSlots(void) {
    u8* e = gFrameFx;
    s32 i;
    for (i = 0; i < 8; i++) {
        if ((u32)(*(s32*)(e + 0xD0) - 1) <= 1U) *(u8*)(e + 0xD4) = 1;
        if ((u32)(*(s32*)(e + 0x1A8) - 1) <= 1U) *(u8*)(e + 0x1AC) = 1;
        if ((u32)(*(s32*)(e + 0x280) - 1) <= 1U) *(u8*)(e + 0x284) = 1;
        if ((u32)(*(s32*)(e + 0x358) - 1) <= 1U) *(u8*)(e + 0x35C) = 1;
        if ((u32)(*(s32*)(e + 0x430) - 1) <= 1U) *(u8*)(e + 0x434) = 1;
        if ((u32)(*(s32*)(e + 0x508) - 1) <= 1U) *(u8*)(e + 0x50C) = 1;
        if ((u32)(*(s32*)(e + 0x5E0) - 1) <= 1U) *(u8*)(e + 0x5E4) = 1;
        if ((u32)(*(s32*)(e + 0x6B8) - 1) <= 1U) *(u8*)(e + 0x6BC) = 1;
        e += 0x6C0;
    }
    FrameFx_StepRingCursors(gEffectHandlePool);
    fn_801604F4(gLightFogSettings);
}

// 0x80162D70
// Slot step handler: state 1 adds dt * slot[+8] into slot[+0xC] and ends at 1, state 2 holds,
// state 3 steps slot[+0xC] back to 0 and ends in state 4. The flag (nonzero) skips to state 3.
void FrameFx_Flash_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) + *dt * *(f32*)(slot + 0x8);
        *dt = lbl_805FF380;
        if (*(f32*)(slot + 0xC) >= lbl_805FF384) {
            *(f32*)(slot + 0xC) = lbl_805FF384;
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF380;
        return;
    case 3:
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) - *dt * *(f32*)(slot + 0x8);
        *dt = lbl_805FF380;
        if (*(f32*)(slot + 0xC) <= lbl_805FF380) {
            *state = 4;
        }
        return;
    }
}

// 0x80162E4C
// Fills a 576-word buffer with a white color whose alpha is fade * level, then marks it used.
void FrameFx_Flash_Apply(u8* arg0, u8* arg1) {
    f32 fade = *(f32*)(arg1 + 0xC);
    if (fade > 0.0f) {
        f32 a = fade * *(f32*)(arg1 + 0x4);
        s32 idx = *(s32*)(arg1 + 0x0) - 1;
        u32* buf = NULL;
        u8* slot = arg0 + idx * 4;
        u32 color = 0xFFFFFFu | ((u32)(s32)(255.0f * a) << 24);
        s32 i;
        ScreenGrid_GetBuffers(idx, *(s32*)(slot + 0x3608) == 0, NULL, &buf);
        for (i = 0; i < 0x24 * 16; i++) {
            buf[i] = color;
        }
        fn_80156F3C(idx);
        *(s32*)(slot + 0x3608) = 1;
    }
}

// 0x80163778
// Fade state machine (1 -> 2 ramp up, 2 -> 3 on flag, 3 ramp down -> 4), consuming the delta.
void FrameFx_WaveGrid_Step(u8* arg0, u8* arg1, s32* arg2, f32* arg3, s32 arg4) {
    switch (*arg2) {
    case 1:
        *arg2 = 2;
        return;
    case 2: {
        f32 v;
        f32 t;
        if (arg4 != 0) {
            *arg2 = 3;
            return;
        }
        v = *(f32*)(arg1 + 0x10) + *arg3;
        *(f32*)(arg1 + 0x10) = v;
        if (v >= 1.0f) v = 1.0f;
        *(f32*)(arg1 + 0x10) = v;
        t = *(f32*)(arg1 + 0xC) + *arg3 * *(f32*)(arg1 + 0x0);
        *(f32*)(arg1 + 0xC) = t;
        *(f32*)(arg1 + 0xC) = t - (f32)(s32)t;
        *arg3 = 0.0f;
        return;
    }
    case 3:
        *(f32*)(arg1 + 0x10) = *(f32*)(arg1 + 0x10) - *arg3;
        *(f32*)(arg1 + 0xC) = *(f32*)(arg1 + 0xC) + *arg3 * *(f32*)(arg1 + 0x0);
        *arg3 = 0.0f;
        if (*(f32*)(arg1 + 0x10) <= 0.0f) {
            *arg2 = 4;
        }
        return;
    }
}

// 0x80163890
// Animates the 18x32 grid of points (x, y, w): each cell's w grows by a wave offset and
// x/y are rescaled to keep their ratio to w; alternates sign in a checkerboard.
void FrameFx_WaveGrid_Apply(u8* arg0, u8* arg1) {
    f32* p = (f32*)Rend_BuildScreenGrid(*(s32*)(arg0 + 0x3604) == 0);
    f32 ang;
    f32 c;
    f32 s;
    f32 even;
    f32 odd;
    s32 i;
    *(s32*)(arg0 + 0x3604) = 1;
    ang = 1.5707964f * (4.0f * *(f32*)(arg1 + 0xC));
    c = cosf(ang);
    s = sinf(ang);
    {
        f32 amp = *(f32*)(arg1 + 0x8);
        f32 base = *(f32*)(arg1 + 0x4);
        f32 k = *(f32*)(arg1 + 0x10);
        even = (base + s * amp) * k;
        odd = (-base - c * amp) * k;
    }
    for (i = 0; i < 0x12; i++) {
        s32 j = 0;
        s32 n;
        for (n = 0; n < 0x10; n++) {
            f32 x = p[0] / p[2];
            f32 y = p[1] / p[2];
            f32 w = p[2] + (((j ^ i) & 1) ? odd : even);
            j++;
            p[0] = x * w;
            p[1] = y * w;
            p[2] = w;
            x = p[3] / p[5];
            y = p[4] / p[5];
            w = p[5] + (((j ^ i) & 1) ? odd : even);
            j++;
            p[3] = x * w;
            p[4] = y * w;
            p[5] = w;
            p += 6;
        }
    }
    fn_80156CD8();
}

// 0x8016599C
// Random-walk wobble: steps a mode machine (+0x18: 0 pick, 1 ease, 2 random step, 3 decay)
// once per period (+0xC) of accumulated time (+0x14), then moves +0x24 toward +0x28.
void FrameFx_Wobble_RandomWalk(u8* arg0, u8* arg1, f32 dt) {
    *(f32*)(arg1 + 0x14) = *(f32*)(arg1 + 0x14) + dt;
    while (*(f32*)(arg1 + 0x14) >= *(f32*)(arg1 + 0xC)) {
        do {
            switch (*(s32*)(arg1 + 0x18)) {
            case 0:
                switch (RandomU32() & 2) {
                case 0:
                    *(s32*)(arg1 + 0x18) = 1;
                    *(f32*)(arg1 + 0x1C) = (2.0f * Rand01() - 1.0f) * 1.1f;
                    break;
                case 1: {
                    *(s32*)(arg1 + 0x18) = 2;
                    f32 v = *(f32*)(arg1 + 0x20) + Rand01() - 0.5f;
                    if (v < -1.1f) {
                        v = -1.1f;
                    } else if (v > 1.1f) {
                        v = 1.1f;
                    }
                    *(f32*)(arg1 + 0x1C) = v;
                    break;
                }
                case 2:
                    *(s32*)(arg1 + 0x18) = 3;
                    *(f32*)(arg1 + 0x1C) = 1.5f * Rand01();
                    break;
                }
                break;
            case 1: {
                f32 target = *(f32*)(arg1 + 0x1C);
                f32 v = 0.25f * target + 0.75f * *(f32*)(arg1 + 0x20);
                *(f32*)(arg1 + 0x20) = v;
                if (fabsf(v - target) < 0.01f) {
                    *(f32*)(arg1 + 0x20) = target;
                    *(s32*)(arg1 + 0x18) = 0;
                }
                break;
            }
            case 2: {
                f32 target = *(f32*)(arg1 + 0x1C);
                f32 cur = *(f32*)(arg1 + 0x20);
                f32 step = (0.15f + *(f32*)(arg1 + 0x8) * Rand01()) * *(f32*)(arg1 + 0xC);
                if (target > cur) {
                    cur = cur + step;
                    *(f32*)(arg1 + 0x20) = cur;
                    if (cur >= target) {
                        *(s32*)(arg1 + 0x18) = 0;
                    }
                } else {
                    cur = cur - step;
                    *(f32*)(arg1 + 0x20) = cur;
                    if (cur <= target) {
                        *(s32*)(arg1 + 0x18) = 0;
                    }
                }
                break;
            }
            case 3: {
                f32 period = *(f32*)(arg1 + 0xC);
                f32 v = *(f32*)(arg1 + 0x1C) - period;
                f32 r = Rand01();
                *(f32*)(arg1 + 0x1C) = v;
                *(f32*)(arg1 + 0x20) = *(f32*)(arg1 + 0x20) + *(f32*)(arg1 + 0x8) * (r - 0.5f) * period;
                if (v <= 0.0f) {
                    *(s32*)(arg1 + 0x18) = 0;
                }
                break;
            }
            }
        } while (*(s32*)(arg1 + 0x18) == 0);
        f32 cur = *(f32*)(arg1 + 0x24);
        f32 dest = *(f32*)(arg1 + 0x28);
        f32 period = *(f32*)(arg1 + 0xC);
        f32 q = 0.25f * period;
        f32 d = fabsf(cur - dest);
        *(f32*)(arg1 + 0x14) = *(f32*)(arg1 + 0x14) - period;
        if (d <= q) {
            *(f32*)(arg1 + 0x24) = dest;
            *(f32*)(arg1 + 0x28) = Rand01();
        } else if (cur > dest) {
            *(f32*)(arg1 + 0x24) = cur - q;
        } else {
            *(f32*)(arg1 + 0x24) = cur + q;
        }
    }
}

// 0x80165DB4
// Fade state machine on +0x10 (target +0x0); calls FrameFx_Wobble_RandomWalk with the elapsed time each step.
void FrameFx_Wobble_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        FrameFx_Wobble_RandomWalk(mgr, slot, *dt);
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0x10) + *dt * 1.0f;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x10) >= *(f32*)(slot + 0x0)) {
            *(f32*)(slot + 0x10) = *(f32*)(slot + 0x0);
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        FrameFx_Wobble_RandomWalk(mgr, slot, *dt);
        *dt = 0.0f;
        break;
    case 3:
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0x10) - *dt * 1.0f;
        FrameFx_Wobble_RandomWalk(mgr, slot, *dt);
        *dt = 0.0f;
        if (*(f32*)(slot + 0x10) <= 0.0f) {
            *state = 4;
        }
        break;
    default:
        break;
    }
}

// 0x80166040
// Slot step handler on the float at slot[+0], step dt * lbl_805FF494, ends at lbl_805FF494.
void FrameFx_RadialWave_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x0) = *(f32*)(slot + 0x0) + *dt * lbl_805FF494;
        *dt = lbl_805FF490;
        if (*(f32*)(slot + 0x0) >= lbl_805FF494) {
            *(f32*)(slot + 0x0) = lbl_805FF494;
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF490;
        return;
    case 3:
        *(f32*)(slot + 0x0) = *(f32*)(slot + 0x0) - *dt * lbl_805FF494;
        *dt = lbl_805FF490;
        if (*(f32*)(slot + 0x0) <= lbl_805FF490) {
            *state = 4;
        }
        return;
    }
}

// 0x80166114
// Wave mesh (0x12 rows of 0x20 points) is scaled radially from the slot amplitude *slot.
void FrameFx_RadialWave_Apply(u8* mgr, u8* slot) {
    f32* v;
    s32 i, j;

    if (*(f32*)slot > 0.0f) {
        v = (f32*)Rend_BuildScreenGrid(*(s32*)(mgr + 0x3604) == 0);
        *(s32*)(mgr + 0x3604) = 1;
        for (i = 0; i < 0x12; i++) {
            f32 y = 1.0f + (f32)(-2 * i) / 17.0f;
            f32 y2 = y * y;
            for (j = 0; j < 0x20; j++) {
                f32 x = ((f32)(j * 2) / 31.0f - 1.0f) * 1.7777778f;
                f32 l2 = x * x + y2;
                f32 len;
                f32 a = *(f32*)slot;
                f32 w = v[2];
                f32 scale = 1.0f + 1.3f * a;

                if (l2 <= 0.0f) {
                    len = 0.0f;
                } else {
                    len = (f32)sqrt((f64)l2);  // original: frsqrte with two Newton steps
                }
                v[0] = v[0] / w * (1.0f / (1.0f + a * (len * 0.75f))) * scale * w;
                v[1] = v[1] / w * (1.0f / (1.0f + a * (len * 1.0f))) * scale * w;
                v += 3;
            }
        }
        fn_80156CD8();
    }
}

// 0x80166510
// Slot step handler on the float at slot[+0x20], same shape as 0x80166040 with lbl_805FF4D4.
void FrameFx_ColorBlend_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x20) = *(f32*)(slot + 0x20) + *dt * lbl_805FF4D4;
        *dt = lbl_805FF4D0;
        if (*(f32*)(slot + 0x20) >= lbl_805FF4D4) {
            *(f32*)(slot + 0x20) = lbl_805FF4D4;
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF4D0;
        return;
    case 3:
        *(f32*)(slot + 0x20) = *(f32*)(slot + 0x20) - *dt * lbl_805FF4D4;
        *dt = lbl_805FF4D0;
        if (*(f32*)(slot + 0x20) <= lbl_805FF4D0) {
            *state = 4;
        }
        return;
    }
}

// 0x801665E4
// Effect-slot handler: when the weight t (p+0x20) is positive, blend each colour slot of
// the record towards its target by t (arg0 unused).
void FrameFx_ColorBlend_Apply(void* fx, u8* p) {
    f32 t = *(f32*)(p + 0x20);
    if (t > 0.0f) {
        f32 a[4], b[4], c[4], d[4], e[4];
        for (int i = 0; i < 4; i++) {
            a[i] = *(f32*)(p + i * 4);
            b[i] = *(f32*)(p + 0x10 + i * 4);
            c[i] = 0.3019608f;
            d[i] = 0.5882353f;
            e[i] = 0.10980392f;
        }
        BlendSlot(0x40, a, t);
        BlendSlot(0x50, a, t);
        BlendSlot(0x30, b, t);
        BlendSlot(0x60, c, t);
        BlendSlot(0x70, d, t);
        BlendSlot(0x80, e, t);
    }
}

// 0x80166BB4
// Slot handler that sets slot[+0x20] to lbl_805FF4EC (state 1) or lbl_805FF4E8 (state 3) and ends.
void FrameFx_ColorOverride_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x20) = lbl_805FF4EC;
        *dt = lbl_805FF4E8;
        *state = 2;
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF4E8;
        return;
    case 3:
        *dt = lbl_805FF4E8;
        *(f32*)(slot + 0x20) = lbl_805FF4E8;
        *state = 4;
        return;
    }
}

// 0x80166C44
// Effect-slot handler: when the weight (p+0x20) is positive, overwrite the whole colour
// record with fixed parameters and the colours stored in p (arg0 unused).
void FrameFx_ColorOverride_Apply(void* fx, u8* p) {
    if (*(f32*)(p + 0x20) > 0.0f) {
        static const f32 kQuarter3 = 0.75f;
        f32 c75[4] = {kQuarter3, kQuarter3, kQuarter3, kQuarter3};
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x04) = 1.35f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x08) = 0.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x0C) = 1.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x10) = 1.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x14) = 0.1f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x18) = 0.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x1C) = 0.01f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x20) = 1.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x24) = 0.75f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x28) = 0.0f;
        *(f32*)(LightFog_GetCurrentParams(gLightFogSettings) + 0x2C) = 0.0f;
        u8* r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x30 + i * 4) = *(f32*)(p + 0x10 + i * 4);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x40 + i * 4) = *(f32*)(p + i * 4);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x50 + i * 4) = *(f32*)(p + i * 4);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x60 + i * 4) = c75[i];
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x70 + i * 4) = c75[i];
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x80 + i * 4) = c75[i];
        r = LightFog_GetCurrentParams(gLightFogSettings);
        for (int i = 0; i < 4; i++) *(f32*)(r + 0x90 + i * 4) = 0.0f;
    }
}

// 0x8016811C
// Splats a bilinear height impulse (slot x,y in 0..1, strength slot[8] * 1000) into the four
// grid cells (s16 heights, 0x20 x 0x12) around the point, then ends the slot (state 4).
void FrameFx_HeightSplat_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    f32 fx = 31.0f * *(f32*)(slot + 0x0);
    f32 fy = 17.0f * *(f32*)(slot + 0x4);
    s32 ix = (s32)fx;
    s32 iy = (s32)fy;

    if (ix >= -1 && iy >= -1 && ix < 0x20 && iy < 0x12) {
        s32 ix1 = ix + 1;
        s32 iy1 = iy + 1;
        f32 w = 1000.0f * *(f32*)(slot + 0x8);
        f32 a = (fx - (f32)ix) * w;
        f32 bb = fy - (f32)iy;
        f32 c = w - a;
        f32 d = bb * a;
        f32 e = bb * c;
        f32 f1 = a - d;
        f32 f0 = c - e;
        u8* bank = mgr + *(s32*)(mgr + 0x40B8) * 0x550;
        s16* p;

        if (ix >= 0 && ix < 0x20 && iy >= 0 && iy < 0x12) {
            p = (s16*)(bank + iy1 * 0x44 + ix1 * 2 + 0x3618);
            *p = (s16)(*p + (s32)f0);
        }
        if (ix1 >= 0 && ix1 < 0x20 && iy >= 0 && iy < 0x12) {
            p = (s16*)(bank + iy1 * 0x44 + (ix1 + 1) * 2 + 0x3618);
            *p = (s16)(*p + (s32)f1);
        }
        if (ix >= 0 && ix < 0x20 && iy1 >= 0 && iy1 < 0x12) {
            p = (s16*)(bank + (iy1 + 1) * 0x44 + (ix + 1) * 2 + 0x3618);
            *p = (s16)(*p + (s32)e);
        }
        if (ix1 >= 0 && ix1 < 0x20 && iy1 >= 0 && iy1 < 0x12) {
            p = (s16*)(bank + (iy1 + 1) * 0x44 + (ix1 + 1) * 2 + 0x3618);
            *p = (s16)(*p + (s32)d);
        }
        *(s32*)(mgr + 0x3614) = 1;
    }
    *state = 4;
}

// 0x8016835C
// Wrapping accumulator on the float at slot[+0]: state 2 adds dt * lbl_805FF534 and keeps the
// fractional part; state 3 adds the same and moves to state 4 once the value is positive.
void FrameFx_HueCycle_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    f32 v;
    switch (*state) {
    case 1:
        *state = 2;
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        v = *(f32*)(slot + 0x0) + *dt * lbl_805FF534;
        *(f32*)(slot + 0x0) = v;
        *(f32*)(slot + 0x0) = v - (f32)(s32)v;
        *dt = lbl_805FF530;
        return;
    case 3:
        *(f32*)(slot + 0x0) = *(f32*)(slot + 0x0) + *dt * lbl_805FF534;
        *dt = lbl_805FF530;
        if ((s32)*(f32*)(slot + 0x0) > 0) {
            *state = 4;
        }
        return;
    }
}

// 0x80168440
// Effect-slot handler: builds three colours from a hue (*p, +1/3, +2/3 offsets), weights each
// channel by gHueCycleChannelWeights, normalises by the total and stores the three RGBA vectors into the
// table at +0x60/+0x70/+0x80.
void FrameFx_HueCycle_Apply(void* fx, u8* p) {
    f32 t = *(f32*)p;
    f32 h1 = 0.33333334f + t;
    f32 h2 = 0.6666667f + t;
    u32 c0 = HslToColor(t - (f32)(s32)t, 1.0f, 0.5f);
    u32 c1 = HslToColor(h1 - (f32)(s32)h1, 1.0f, 0.5f);
    u32 c2 = HslToColor(h2 - (f32)(s32)h2, 1.0f, 0.5f);

    f32 a[4], b[4], c[4];
    a[0] = 0.003921569f * (f32)(s32)(c0 & 0xFF);
    a[1] = 0.003921569f * (f32)(s32)((c0 >> 8) & 0xFF);
    a[2] = 0.003921569f * (f32)(s32)((c0 >> 16) & 0xFF);
    a[3] = 0.003921569f * (f32)(s32)(c0 >> 24);
    b[0] = 0.003921569f * (f32)(s32)(c1 & 0xFF);
    b[1] = 0.003921569f * (f32)(s32)((c1 >> 8) & 0xFF);
    b[2] = 0.003921569f * (f32)(s32)((c1 >> 16) & 0xFF);
    b[3] = 0.003921569f * (f32)(s32)(c1 >> 24);
    c[0] = 0.003921569f * (f32)(s32)(c2 & 0xFF);
    c[1] = 0.003921569f * (f32)(s32)((c2 >> 8) & 0xFF);
    c[2] = 0.003921569f * (f32)(s32)((c2 >> 16) & 0xFF);
    c[3] = 0.003921569f * (f32)(s32)(c2 >> 24);

    f32 w0 = gHueCycleChannelWeights[0];
    f32 w1 = gHueCycleChannelWeights[1];
    f32 w2 = gHueCycleChannelWeights[2];
    f32 w3 = gHueCycleChannelWeights[3];
    f32 sum = (w3 * a[3] + (w2 * a[2] + (w0 * a[0] + w1 * a[1])))
            + (w3 * b[3] + (w2 * b[2] + (w0 * b[0] + w1 * b[1])))
            + (w3 * c[3] + (w2 * c[2] + (w0 * c[0] + w1 * c[1])));
    f32 inv = 1.0f / sum;

    u8* r = LightFog_GetCurrentParams(gLightFogSettings);
    *(f32*)(r + 0x60) = a[0] * inv;
    *(f32*)(r + 0x64) = a[1] * inv;
    *(f32*)(r + 0x68) = a[2] * inv;
    *(f32*)(r + 0x6C) = a[3] * inv;
    r = LightFog_GetCurrentParams(gLightFogSettings);
    *(f32*)(r + 0x70) = b[0] * inv;
    *(f32*)(r + 0x74) = b[1] * inv;
    *(f32*)(r + 0x78) = b[2] * inv;
    *(f32*)(r + 0x7C) = b[3] * inv;
    r = LightFog_GetCurrentParams(gLightFogSettings);
    *(f32*)(r + 0x80) = c[0] * inv;
    *(f32*)(r + 0x84) = c[1] * inv;
    *(f32*)(r + 0x88) = c[2] * inv;
    *(f32*)(r + 0x8C) = c[3] * inv;
}

// 0x8016891C
// Same ramp as fn_8016633C on +0x1C/+0x20 with durations +0x14 (up/down) and +0x18 (hold; a
// non-positive hold just swallows the delta).
void FrameFx_ColorTint_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt / *(f32*)(slot + 0x14);
        *(f32*)(slot + 0x20) = *(f32*)(slot + 0x1C);
        *dt = 0.0f;
        if (*(f32*)(slot + 0x1C) >= 1.0f) {
            *(f32*)(slot + 0x1C) = 0.0f;
            *(f32*)(slot + 0x20) = 1.0f;
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *(f32*)(slot + 0x1C) = 1.0f;
            *(f32*)(slot + 0x20) = 1.0f;
            *state = 3;
            break;
        }
        if (*(f32*)(slot + 0x18) > 0.0f) {
            *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt / *(f32*)(slot + 0x18);
            *dt = 0.0f;
            if (*(f32*)(slot + 0x1C) >= 1.0f) {
                *(f32*)(slot + 0x1C) = 1.0f;
                *state = 3;
            }
        } else {
            *dt = 0.0f;
        }
        break;
    case 3:
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) - *dt / *(f32*)(slot + 0x14);
        *(f32*)(slot + 0x20) = *(f32*)(slot + 0x1C);
        *dt = 0.0f;
        if (*(f32*)(slot + 0x1C) <= 0.0f) {
            *state = 4;
        }
        break;
    default:
        break;
    }
}

// 0x80168A58
// Effect-slot handler: when p+0x20 > 0, blends the vector p[0..3] into each of the three
// colour vectors at +0x60/+0x70/+0x80 of the table, with weight k = p[4] * p[8].
void FrameFx_ColorTint_Apply(void* fx, u8* p) {
    f32 amt = *(f32*)(p + 0x20);
    if (amt > 0.0f) {
        f32 k = *(f32*)(p + 0x10) * amt;
        for (s32 off = 0x60; off <= 0x80; off += 0x10) {
            f32 add0 = *(f32*)(p + 0x0) * k;
            f32 add1 = *(f32*)(p + 0x4) * k;
            f32 add2 = *(f32*)(p + 0x8) * k;
            f32 add3 = *(f32*)(p + 0xC) * k;
            f32 keep = 1.0f - k;
            u8* r = LightFog_GetCurrentParams(gLightFogSettings);
            f32 v0 = *(f32*)(r + off + 0x0) * keep;
            f32 v1 = *(f32*)(r + off + 0x4) * keep;
            f32 v2 = *(f32*)(r + off + 0x8) * keep;
            f32 v3 = *(f32*)(r + off + 0xC) * keep;
            r = LightFog_GetCurrentParams(gLightFogSettings);
            *(f32*)(r + off + 0x0) = v0 + add0;
            *(f32*)(r + off + 0x4) = v1 + add1;
            *(f32*)(r + off + 0x8) = v2 + add2;
            *(f32*)(r + off + 0xC) = v3 + add3;
        }
    }
}

// 0x80168D64
// Phase (slot[0x20], wraps at 2*pi) advances by dt * slot[0x10]; slot[0x1c] fades in (state 1,
// until 1.0 then state 2), holds in state 2, and fades out in state 3 (until 0.0 then state 4).
// A nonzero flag in states 1/2 starts the fade-out.
void FrameFx_Vignette_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    f32 ph = *(f32*)(slot + 0x20) + *dt * *(f32*)(slot + 0x10);
    *(f32*)(slot + 0x20) = ph;
    if (ph >= 6.2831855f) {
        *(f32*)(slot + 0x20) = ph - 6.2831855f;
    }
    switch (*state) {
    case 1:
        if (b != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt * 1.0f;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x1C) >= 1.0f) {
            *(f32*)(slot + 0x1C) = 1.0f;
            *state = 2;
        }
        return;
    case 2:
        if (b != 0) {
            *state = 3;
            return;
        }
        *dt = 0.0f;
        return;
    case 3:
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) - *dt * 1.0f;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x1C) <= 0.0f) {
            *state = 4;
        }
        return;
    default:
        return;
    }
}

// 0x80168E6C
// Radial alpha vignette: alpha ramps with the vertex's aspect-corrected distance from centre
// between p[0] (alpha 0) and p[4] (full).
void FrameFx_Vignette_Apply(u8* mgr, u8* p) {
    if (!(*(f32*)(p + 0x1C) > 0.0f)) return;
    s32 idx = *(s32*)(p + 0x18) - 1;
    u8* slot = mgr + idx * 4;
    u32* col = NULL;
    u8* verts = NULL;
    ScreenGrid_GetBuffers(idx, *(s32*)(slot + 0x3608) == 0, &verts, &col);

    f32 a = 255.0f * *(f32*)(p + 0x8);
    f32 scale = a / (*(f32*)(p + 0x4) - *(f32*)(p + 0x0));
    s32 full = (s32)(a * *(f32*)(p + 0x1C));
    f32 ang = 0.63661975f * (*(f32*)(p + 0x14) * (f32)sinf(1.5707964f * (0.63661975f * *(f32*)(p + 0x20))));

    f32 m[12];
    f32 s = *(f32*)(p + 0xC);
    m[0] = 1.7777778f * s;
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 1.0f * s;
    m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 1.0f * s;
    m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
    Mtx43RotateZ((u8*)m, ang);
    m[0] *= 0.5625f;
    m[4] *= 1.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    ApplyMtx(m, verts);

    const u8* v = verts;
    u32* o = col;
    for (s32 row = 0; row < 0x12; row++) {
        for (s32 i = 0; i < 0x20; i++, v += 0xC) {
            f32 x = *(f32*)(v + 0) * 1.7777778f;
            f32 y = *(f32*)(v + 4);
            f32 d2 = x * x + y * y;
            f32 d = (d2 <= 0.0f) ? 0.0f : sqrtf(d2);
            s32 al;
            if (d < *(f32*)(p + 0x0)) al = 0;
            else if (d >= *(f32*)(p + 0x4)) al = full;
            else al = (s32)(scale * (d - *(f32*)(p + 0x0)));
            *o++ = ((u32)al << 24) | 0xFFFFFFu;
        }
    }
    fn_80156F3C(idx);
    *(s32*)(slot + 0x3608) = 1;
}

// 0x801691E4
// Slot step handler on slot[+0x18], dt divided by slot[+0] (up) or slot[+4] (down).
void FrameFx_Tint_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + (*dt / *(f32*)(slot + 0x0));
        *dt = lbl_805FF590;
        if (*(f32*)(slot + 0x18) >= lbl_805FF594) {
            *(f32*)(slot + 0x18) = lbl_805FF594;
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF590;
        return;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - (*dt / *(f32*)(slot + 0x4));
        *dt = lbl_805FF590;
        if (*(f32*)(slot + 0x18) <= lbl_805FF590) {
            *state = 4;
        }
        return;
    }
}

// 0x801692C0
// Uniform full-screen tint: every vertex colour = 0xFFFFFF with alpha 255 * p[0x18] * p[0x10].
void FrameFx_Tint_Apply(u8* mgr, u8* p) {
    f32 amt = *(f32*)(p + 0x18);
    if (!(amt > 0.0f)) return;
    s32 idx = *(s32*)(p + 0x14) - 1;
    u32 color = 0xFFFFFFu | ((u32)(s32)(255.0f * (amt * *(f32*)(p + 0x10))) << 24);

    f32 m[12];
    f32 s = *(f32*)(p + 0xC);
    m[0] = 1.7777778f * s;
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 1.0f * s;
    m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 1.0f * s;
    m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
    Mtx43RotateZ((u8*)m, 0.63661975f * *(f32*)(p + 0x8));
    m[0] *= 0.5625f;
    m[4] *= 1.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;

    u8* slot = mgr + idx * 4;
    u32* col = NULL;
    u8* verts = NULL;
    ScreenGrid_GetBuffers(idx, *(s32*)(slot + 0x3608) == 0, &verts, &col);
    ApplyMtx(m, verts);
    for (s32 i = 0; i < 0x240; i++) col[i] = color;
    fn_80156F3C(idx);
    *(s32*)(slot + 0x3608) = 1;
}

// 0x801DB748
// Plays frame effect a0; effects 0..2 are stopped as a group first, otherwise only effect a0.
void FrameFxPlay(u32 a0) {
    s32 n = (s32)a0;
    if (n >= 0 && n < 3) {
        FrameFx_FlagById(gFrameFx, 0);
        FrameFx_FlagById(gFrameFx, 1);
        FrameFx_FlagById(gFrameFx, 2);
    } else {
        FrameFx_FlagById(gFrameFx, n);
    }
    FrameFx_StartEffect(gFrameFx, n, 0, NULL);
}

// 0x801DB7E0
// Screen blur effect: level clamped to 1..3, strength to 0..1, duration to 0.1..10.
void FrameFxBlur(s32 a0, f32 a1, f32 a2) {
    struct { s32 level; f32 strength; f32 duration; } args;

    s32 level = 1;
    if (a0 >= 1) {
        level = (a0 <= 3) ? a0 : 3;
    }
    args.level = level;

    f32 strength = 0.0f;
    if (a1 >= 0.0f) {
        strength = (a1 <= 1.0f) ? a1 : 1.0f;
    }
    args.strength = strength;

    f32 duration = 0.1f;
    if (a2 >= 0.1f) {
        duration = (a2 <= 10.0f) ? a2 : 10.0f;
    }
    args.duration = duration;

    FrameFx_FlagById(gFrameFx, 0);
    FrameFx_StartEffect(gFrameFx, 0, 0, &args);
}
}

// Global sounds and effects.
// 0x801DBDB4
void FrameFxStop(u32 a3) {
    FrameFx_FlagById(gFrameFx, (s32)a3);
}

// 0x801DBDC4
void FrameFxStopAll(void) {
    FrameFx_RequestStopAll(gFrameFx);
}

#include "game/part.h"

// Helper: when the status word at p+statusOff is 1 or 2, set the byte flag at p+flagOff to 1.
static void SetFlagIfStatusOne(u8* p, u32 statusOff, u32 flagOff) {
    if ((u32)(*(s32*)(p + statusOff) - 1) <= 1u) {
        *(u8*)(p + flagOff) = 1;
    }
}

extern "C" {
// 0x80162A70
// Eight 0x6C0-byte records: where a status word is 1 or 2, sets the matching byte flag to 1.
void FrameFx_RequestStopAll(u8* arg0) {
    u8* p = arg0;
    for (s32 i = 0; i < 8; i++) {
        SetFlagIfStatusOne(p, 0xD0, 0xD4);
        SetFlagIfStatusOne(p, 0x1A8, 0x1AC);
        SetFlagIfStatusOne(p, 0x280, 0x284);
        SetFlagIfStatusOne(p, 0x358, 0x35C);
        SetFlagIfStatusOne(p, 0x430, 0x434);
        SetFlagIfStatusOne(p, 0x508, 0x50C);
        SetFlagIfStatusOne(p, 0x5E0, 0x5E4);
        SetFlagIfStatusOne(p, 0x6B8, 0x6BC);
        p += 0x6C0;
    }
}
}

// 0x80168100
// Copies the three floats of a5 to a4; a3 is unused.
extern "C" void FrameFx_HeightSplat_Init(s32 a3, u8* a4, u8* a5) {
    (void)a3;
    *(f32*)(a4 + 0x0) = *(f32*)(a5 + 0x0);
    *(f32*)(a4 + 0x4) = *(f32*)(a5 + 0x4);
    *(f32*)(a4 + 0x8) = *(f32*)(a5 + 0x8);
}

// 0x80166034
extern "C" void FrameFx_RadialWave_Init(s32 a3, u8* a4) { *(f32*)a4 = *(f32*)((u8*)&lbl_805FF490); }

// 0x80168350
extern "C" void FrameFx_HueCycle_Init(s32 a3, u8* a4) { *(f32*)a4 = *(f32*)((u8*)&lbl_805FF530); }

extern "C" {
// Per-slot state handlers called by the dispatcher (all tail calls with the arguments shifted
// down one register: slot, state, dt, flag).
void FrameFx_Flash_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80162D70

void fn_8016633C(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x8016633C

void FrameFx_ColorTint_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x8016891C

void FrameFx_ColorBlend_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80166510

void FrameFx_HueCycle_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x8016835C

void FrameFx_WaveGrid_Step(u8* mgr, u8* slot, s32* state, f32* dt, s32 b);   // 0x80163778

void FrameFx_HeightSplat_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x8016811C

void FrameFx_RadialWave_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80166040

void fn_80163010(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80163010

void fn_8016344C(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x8016344C

void FrameFx_Tint_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x801691E4

void FrameFx_Vignette_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80168D64

void fn_80166EEC(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80166EEC

void fn_80164864(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80164864

void FrameFx_FilmDust_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80163A4C

void FrameFx_Wobble_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80165DB4

void FrameFx_Flicker_Step(u8* mgr, u8* slot, u8* state, f32* dt, u32 b);   // 0x8016535C

void FrameFx_ColorOverride_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b);   // 0x80166BB4
}

extern "C" {
// 0x8016120C
// Dispatches slot type 0..0x14 to its handler (types 0-2 share one, 5-6 share one);
// anything above 0x14 does nothing.
void FrameFx_StepSlot(u8* mgr, s32 type, u8* slot, u8* state, f32* dt, u32 b) {
    switch ((u32)type) {
    case 0:
    case 1:
    case 2:  return FrameFx_Flash_Step(mgr, slot, (s32*)state, dt, b);
    case 3:  return fn_8016633C(mgr, slot, (s32*)state, dt, b);
    case 4:  return FrameFx_ColorTint_Step(mgr, slot, (s32*)state, dt, b);
    case 5:
    case 6:  return FrameFx_ColorBlend_Step(mgr, slot, (s32*)state, dt, b);
    case 7:  return FrameFx_HueCycle_Step(mgr, slot, (s32*)state, dt, b);
    case 8:  return FrameFx_WaveGrid_Step(mgr, slot, (s32*)state, dt, b);
    case 9:  return FrameFx_HeightSplat_Step(mgr, slot, (s32*)state, dt, b);
    case 10: return FrameFx_RadialWave_Step(mgr, slot, (s32*)state, dt, b);
    case 11: return fn_80163010(mgr, slot, (s32*)state, dt, b);
    case 12: return fn_8016344C(mgr, slot, (s32*)state, dt, b);
    case 13: return FrameFx_Tint_Step(mgr, slot, (s32*)state, dt, b);
    case 14: return FrameFx_Vignette_Step(mgr, slot, (s32*)state, dt, b);
    case 15: return fn_80166EEC(mgr, slot, (s32*)state, dt, b);
    case 16: return fn_80164864(mgr, slot, (s32*)state, dt, b);
    case 17: return FrameFx_FilmDust_Step(mgr, slot, (s32*)state, dt, b);
    case 18: return FrameFx_Wobble_Step(mgr, slot, (s32*)state, dt, b);
    case 19: return FrameFx_Flicker_Step(mgr, slot, state, dt, b);
    case 20: return FrameFx_ColorOverride_Step(mgr, slot, (s32*)state, dt, b);
    default: return;
    }
}
}

extern "C" {
void LightFogParams_Init(u8* p);                                                // 0x8015EB3C

extern f32 lbl_805FF228;                // 0x805FF228

extern f32 lbl_805FF22C;                // 0x805FF22C

extern f32 lbl_805FF250;                // 0x805FF250
}

extern "C++" f32 lbl_805FF3A0;      // 0x805FF3A0 (float constant)

extern "C++" f32 lbl_805FF3A4;      // 0x805FF3A4 (float constant)

extern "C++" f32 lbl_805FF500;      // 0x805FF500 (float constant)

extern "C++" f32 lbl_805FF504;      // 0x805FF504 (float constant)

extern "C" void FrameFx_InitRecords(u8*);

// 0x80156CD8
extern "C" void fn_80156CD8(void) {}

extern "C" {
// 0x801601DC
// Initialises a camera/light record: copies the 10 floats at +0x78 to +0x118, the bytes at +0/+1 and 29
// floats at +4..+0x74 to +0xA0/+0xA1/+0xA4.., and sets the default state fields.
void LightFogSettings_Init(u8* p) {
    LightFogParams_Init(p);
    for (s32 i = 0; i < 10; i++) {
        *(f32*)(p + 0x118 + i * 4) = *(f32*)(p + 0x78 + i * 4);
    }
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 29; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x14C) = lbl_805FF228;
    *(f32*)(p + 0x150) = lbl_805FF228;
    *(s32*)(p + 0x140) = 1;
    *(f32*)(p + 0x154) = lbl_805FF250;
    *(s32*)(p + 0x144) = 0;
    *(f32*)(p + 0x158) = lbl_805FF22C;
}

// 0x801608C8
// Initialises 4 x 8 sixteen-byte-ish entries (stride 0x1C) with an index/link pattern, then
// resets the trailing fields at +0x36A / +0x380..+0x388.
void fn_801608C8(u8* arg0) {
    u8* p = arg0;
    s32 n = 0;
    for (s32 blk = 0; blk < 4; blk++) {
        for (s32 k = 0; k < 8; k++) {
            *(s32*)(p + k * 0x1C + 0x0) = (n + k) | 0x20;
            *(s16*)(p + k * 0x1C + 0x4) = 0;
            *(s16*)(p + k * 0x1C + 0x6) = (s16)(n + k + 1);
        }
        n += 8;
        p += 0xE0;
    }
    *(s16*)(arg0 + 0x36A) = -1;
    *(s32*)(arg0 + 0x380) = 0;
    *(s32*)(arg0 + 0x384) = 0;
    *(s32*)(arg0 + 0x388) = 0;
}
}

// 0x80162C1C
extern "C" void FrameFx_Init(void) { FrameFx_InitRecords(gFrameFx); }

extern "C" {
// 0x8016344C
// Slot step handler on slot[+0x14], dt divided by slot[+0] (up) or slot[+4] (down).
void fn_8016344C(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) + (*dt / *(f32*)(slot + 0x0));
        *dt = lbl_805FF3A0;
        if (*(f32*)(slot + 0x14) >= lbl_805FF3A4) {
            *(f32*)(slot + 0x14) = lbl_805FF3A4;
            *state = 2;
        }
        return;
    case 2:
        *state = 3;
        return;
    case 3:
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) - (*dt / *(f32*)(slot + 0x4));
        *dt = lbl_805FF3A0;
        if (*(f32*)(slot + 0x14) <= lbl_805FF3A0) {
            *state = 4;
        }
        return;
    }
}

// 0x8016633C
// Normalized 0..1 ramp in +0xC (mirrored to +0x10): 1 ramps up over +0x4 seconds, 2 holds for
// +0x8 seconds, 3 ramps down over +0x4 to 0 (then 4).
void fn_8016633C(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) + *dt / *(f32*)(slot + 0x4);
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0xC);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) >= 1.0f) {
            *(f32*)(slot + 0xC) = 0.0f;
            *(f32*)(slot + 0x10) = 1.0f;
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *(f32*)(slot + 0xC) = 1.0f;
            *(f32*)(slot + 0x10) = 1.0f;
            *state = 3;
            break;
        }
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) + *dt / *(f32*)(slot + 0x8);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) >= 1.0f) {
            *(f32*)(slot + 0xC) = 1.0f;
            *state = 3;
        }
        break;
    case 3:
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) - *dt / *(f32*)(slot + 0x4);
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0xC);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) <= 0.0f) {
            *state = 4;
        }
        break;
    default:
        break;
    }
}

// 0x80166EEC
// Slot step handler on slot[+0x18], capped at slot[+0] (up) and stepping down to lbl_805FF500.
void fn_80166EEC(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + *dt * lbl_805FF504;
        *dt = lbl_805FF500;
        if (*(f32*)(slot + 0x18) >= *(f32*)(slot + 0x0)) {
            *(f32*)(slot + 0x18) = *(f32*)(slot + 0x0);
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF500;
        return;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - *dt * lbl_805FF504;
        *dt = lbl_805FF500;
        if (*(f32*)(slot + 0x18) <= lbl_805FF500) {
            *state = 4;
        }
        return;
    }
}

// 0x801DBBC0
void StartNISFrameFx(void) {
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
}

// 0x801DBC98
void StartNISTVStaticFrameFx(void) {
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
}
}

extern "C" {
u8* EffectHandlePool_FreeAll(u8* arg0);

void    SessionBegin(void* session);

extern u8 gGame[];

extern u8 gWorldState[];

extern "C++" u8 gFlag805FB948;

extern u8 gScriptCtx[];
}

extern "C" {
// 0x800084B8
// Clears the camera rotate flag, resets two effect objects and starts the session (or copies the world value).
void fn_800084B8(void) {
    *(s32*)(gGame + 0x5C4) = *(s32*)(gGame + 0x5C4) & ~0x2;
    ForceCameraRotateMode(0);
    EffectHandlePool_FreeAll(gEffectHandlePool);
    FrameFx_RequestStopAll(gFrameFx);
    if (gFlag805FB948 != 0) {
        u8* world = *(u8**)gWorldState;
        s32 v = *(s32*)(world + 0x8);
        u8* dst = *(u8**)(gScriptCtx + 0x8);
        *(s32*)(dst + 0x2C0) = v;
        return;
    }
    SessionBegin(gGame + 0x5C8);
}
}
