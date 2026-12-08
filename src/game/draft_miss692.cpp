// Small functions batch (miss692): stick/timer update, ring-list lookups, event helpers,
// AI-state reset helpers and the 0x800B59E8 / 0x800B5B54 list builders.
#include "types.h"

struct ScopedLock { u8 pad[4]; };

extern "C" {

void* CharacterFind(s32 id);                                    // 0x800E876C

u32   RandomU32(void);                                          // 0x80143460
s32   Experiment_GetGrade(void* ray);                                  // 0x80070458
void  ScopedLockCtor(ScopedLock* l);                           // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                // 0x801F53B0

void* UIWidgetFindChild(void* widget, u32 hash);               // 0x80199AEC

void  ExperimentBase_Reset(u8* p);                                      // 0x80070460
void* ExperimentHud_FindWidget(void);                                       // 0x80070F4C
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                        // 0x800712BC
s32   ReactorLeakDirectionOctant(f32* pos);                                   // 0x80097064
void  ReactorLeak_SetLeakEffect(u8* obj, s32 mode);                          // 0x800980C8
void  ReactorHeart_SetTargetLeak(u8* p, u8* b);                               // 0x800995AC (asm passes a pointer)
void  ReactorHeart_SetMagnetLight(u8* p, u8* effect);                          // 0x80099874 (asm passes a pointer)
void  ReactorHeart_SetRollAngle(u8* obj, f32 angle);                         // 0x800998E4
void* AstralRift_FindFollowCamera(u8* p);                                      // 0x8009A47C

s32   fn_800C2628(s32 a, s32 b);                               // 0x800C2628

u8*   NISCamera_GetProp(u8* p);                                      // 0x800E4BFC
void  fn_800E4CB0(u8* p);                                      // 0x800E4CB0
u8*   World_FindObjectKind15(u32 p);                                      // 0x800E4D7C (asm passes a pointer; decl in small_800Ec.cpp says u32)
s32   UISlider_SetMinValueImpl(u8* a3, f32 f1);                             // 0x801A403C
s32   UISlider_SetMaxValueImpl(u8* a3, f32 f1);                             // 0x801A4050

extern f32 lbl_805FDB6C;
extern f32 lbl_805FDB70;
extern f32 lbl_805FDB74;

extern f32 lbl_805FDC50;
extern f32 lbl_805FDC68;

extern const f32 lbl_803462E8[];

extern s32 lbl_80346A68[];

}

extern "C" {

// Hash of UI widget "astral_rift_meter".
static const u32 kHashAstralRiftMeter = 0xEB3D5086u;   // "astral_rift_meter"
// Hash of character "astral_intro".
static const u32 kHashAstralIntro = 0x6D235EC6u;       // "astral_intro"

// Looks up the entry for the index at +0x6C in the table at +0x78 (count +0x74, span +0x70).
// Stores the entry pointer at +0x7C and returns the entry value, or 0 when out of range.
static s32 RingLookupEntry(u8* p) {
    s32 idx = *(s32*)(p + 0x6C);
    s32 val = 0;

    if (idx >= 0 && *(s32*)(p + 0x70) >= 0) {
        s32 len = *(s32*)(p + 0x74);
        s32 hi = *(s32*)(p + 0x70);
        s32 pos = idx;
        s32 inRange = 0;

        if (idx < len) {
            if (hi < idx) {
                if (idx <= hi) {
                    pos = idx + len;
                }
                hi += len;
            }
            inRange = (idx <= pos && pos <= hi);
        }
        if (inRange) {
            u8* entry = *(u8**)(p + 0x78) + idx * 4;
            *(u8**)(p + 0x7C) = entry;
            if (entry != NULL) {
                val = *(s32*)entry;
            }
        } else {
            *(u8**)(p + 0x7C) = NULL;
        }
    }
    return val;
}

// Returns 1 when the span length from +0x6C fits the limit at +0xD0, else 0.
// 0x8009BFE4
s32 fn_8009BFE4(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 count = 0;

    if (fn_800C2628(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        count = (last - *(s32*)(p + 0x6C)) + 1;
    }
    return (count <= *(s32*)(p + 0xD0));
}

// 0x8009F730
s32 fn_8009F730(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 arg = 1;
    s32 cnt = 0;

    if (fn_800C2628(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        arg = last - *(s32*)(p + 0x6C);
        cnt = arg + 1;
    }
    if (cnt > lbl_80346A68[Experiment_GetGrade((void*)(intptr_t)arg)]) {
        return 0;
    }
    return 1;
}

// Refreshes the HUD widget, then resets the child block at +0x54 and the character state.
// 0x8009A65C
void AstralRift_Reset(u8* p) {
    f32 f;
    void* hud;
    u8* w;
    u8* o;
    u8* q;
    u8* o3;
    ScopedLock lk;

    ExperimentBase_Reset(p);
    f = *(f32*)(p + 0x8C);
    ExperimentHudSetCountdown(p, (s32)f, (s32)(f <= lbl_805FDC68));
    hud = ExperimentHud_FindWidget();
    if (hud != NULL) {
        w = (u8*)UIWidgetFindChild(hud, kHashAstralRiftMeter);
        UISlider_SetMaxValueImpl(w, lbl_803462E8[Experiment_GetGrade((void*)(intptr_t)UISlider_SetMinValueImpl(w, lbl_805FDC50))]);
    }
    o = (u8*)AstralRift_FindFollowCamera(p);
    *(u8*)(o + 0x54) = 0;
    q = World_FindObjectKind15((u32)o);
    *(u8*)(q + 0x54) = 1;
    o = NISCamera_GetProp(q);
    (*(void (**)(void*))(*(u8**)o + 0x10))(o);
    fn_800E4CB0(q);
    o = NISCamera_GetProp(q);
    *(s32*)(o + 0x15C) &= ~1;
    o3 = (u8*)CharacterFind((s32)kHashAstralIntro);
    ScopedLockCtor(&lk);
    (*(void (**)(void*, s32))(*(u8**)o3 + 0x14))(o3, 1);
    ScopedLockDtor(&lk, -1);
    (*(void (**)(void*, u32))(*(u8**)o3 + 0x84))(o3, 0x3B03C373u);
    (*(void (**)(void*, f32))(*(u8**)o3 + 0x90))(o3, lbl_805FDC50);
}

// 0x80096BDC
void fn_80096BDC(u8* p) {
    f32 pos[3];
    u32 n;
    u32 idx;
    u8* e;
    u8* src;
    u8* cur;
    s32 slot;
    u32 t;
    u32 sgn;
    u32 r0;
    u32 bucket;

    n = *(u32*)(p + 0x1B4);
    do {
        idx = RandomU32() % n;
        e = *(u8**)(p + 0x9C + idx * 4);
    } while (e == NULL || e == *(u8**)(p + 0x1D8) || *(u8*)(e + 0x26E) == 0);

    src = *(u8**)(e + 0x4);
    pos[0] = *(f32*)(src + 0x0);
    pos[1] = *(f32*)(src + 0x4);
    pos[2] = *(f32*)(src + 0x8);
    slot = ReactorLeakDirectionOctant(pos);
    ReactorHeart_SetRollAngle(*(u8**)(p + 0x90), lbl_805FDB6C + (lbl_805FDB70 * (f32)slot) * lbl_805FDB74);

    // Table index (slot + 4) mod 8, computed with the sign fixup the compiler emitted.
    t = (u32)(slot + 4);
    sgn = t >> 31;
    r0 = (t << 29) - sgn;
    bucket = ((r0 << 3) | (r0 >> 29)) + sgn;
    ReactorHeart_SetMagnetLight(*(u8**)(p + 0x90), *(u8**)(p + 0x194 + bucket * 4));

    ReactorHeart_SetTargetLeak(*(u8**)(p + 0x90), e);
    cur = *(u8**)(p + 0x1D8);
    if (cur != NULL) {
        ReactorLeak_SetLeakEffect(cur, 0);
        *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
    }
    *(u8**)(p + 0x1D8) = NULL;
    *(u8*)(p + 0x370) = 0;
}

}  // extern "C"
