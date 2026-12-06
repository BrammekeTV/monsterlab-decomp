// Drafts miss672: hit-sweep for the thrown prop (0x80068450), effect spawn / script event handler
// (0x800584D0, 0x8006E600), monster spawn-position pick (0x80085CF8), HUD / timer updates
// (0x8008853C, 0x80088BC0). Verified against the asm (tools/dump.sh).
#include <math.h>

#include "types.h"

extern "C" {

BOOL   GetPropCurrentState(u8* prop);                                                      // 0x8006BB24 (asm reads a pointer; old decl takes u32)
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                              // 0x80209E70
u32    RandomU32(void);                                                                    // 0x80143460
s32    RaySceneTest(void* ray);                                                            // 0x80070458 (ignores its argument)

ScriptValue SetPropState(u8* prop, u32 state, s32 a2);                                     // src/game/draft_miss2.cpp

int    SysSprintf(char* buf, const char* fmt, ...);                                        // 0x80142EF8
void   UISetProgress(void* obj, f32 t);
void   UISetText(void* el, const char* text, s32 a);                                       // 0x8019EFC8

void*  fn_80070F4C(void);                                                                  // 0x80070F4C
void   BrainToss_GetRingPoint(u8* out, u8* obj, s32 idx, f32 t);                                      // 0x80081004
void   fn_8008BA14(u8* p);                                                                 // 0x8008BA14 (caller also sets f1 = dt, unused)
void   fn_8008CABC(void);                                                                  // 0x8008CABC (leaf, ignores r3)
void   BrazierBowl_SetFireLevel(u8* p, f32 v);                                                          // 0x8008CAC0
void    fn_8008CDFC(u8* a3, u8* a4);                                                // 0x8008CDFC (a4 is a pointer, old decl s32)
void   BrazierSymbol_PushApart(u8* a, u8* b);                                                          // 0x8008E5E8 (signature from the call sites)
s32    Brazier_SpawnSymbol(u8* arg0, s32 arg1, s32 arg2);                                          // 0x800893C4

f32    UISlider_GetShownValue(u8* a3);                                                                // 0x801A4084

u8*    PhysicsBody_FindShapeByKey(u8* p, u32 key);                                                        // 0x801B161C

void*  PhysicsBodyGetBase(u8* list);                                                              // 0x801B18E4

void*  fn_801D40E0(s32 n);                                                                 // 0x801D40E0
void*  fn_80209814(void* v);                                                               // 0x80209814
f64    floor(f64 x);                                                                 // 0x8033ED6C (floor)

extern void* lbl_805FBBAC;            // 0x805FBBAC (voice SFX handle)

extern f32  lbl_803466F0[];           // 0x803466F0
extern f32  lbl_80346898[];           // 0x80346898
extern f32  lbl_803468A8[];           // 0x803468A8
extern s32  lbl_803468B8[];           // 0x803468B8
extern s32  lbl_803468C8[];           // 0x803468C8
extern f32  lbl_80346968[];           // 0x80346968
extern f32  lbl_80346978[];           // 0x80346978
extern s32  lbl_80346988[];           // 0x80346988
extern s32  lbl_80346998[];           // 0x80346998
extern f32  lbl_803469C8[];           // 0x803469C8
extern f32  lbl_803469D8[];           // 0x803469D8
extern f32  lbl_803469E8[];           // 0x803469E8
extern u32  lbl_80347D98[];           // 0x80347D98

extern f32 lbl_805FD8C8;              // 0x805FD8C8 (0.0)
extern f32 lbl_805FD8E4;              // 0x805FD8E4 (2.3283064e-10, 1 / 2^32)
extern f32 lbl_805FD8FC;              // 0x805FD8FC (2.999)
extern f32 lbl_805FD900;              // 0x805FD900 (0.9)
extern f32 lbl_805FD918;              // 0x805FD918 (10.0)
extern f32 lbl_805FD928;              // 0x805FD928 (0.0)
extern f32 lbl_805FD934;              // 0x805FD934 (1.0)
extern f32 lbl_805FD938;              // 0x805FD938 (0.05)
extern f32 lbl_805FD940;              // 0x805FD940 (0.5)
extern f32 lbl_805FD944;              // 0x805FD944 (100.0)
extern f32 lbl_805FD948;              // 0x805FD948 (0.2)
extern f32 lbl_805FD950;              // 0x805FD950 (0.1)
extern f32 lbl_805FD968;              // 0x805FD968 (2.3283064e-10, 1 / 2^32)
extern f32 lbl_805FD978;              // 0x805FD978 (0.02)
extern f32 lbl_805FD97C;              // 0x805FD97C (0.12)
extern f32 lbl_805FD980;              // 0x805FD980 (0.9)
}

static const u32 kHashLegs = 0xCB8DAE3Eu;   // "Legs"

// Difficulty tier: RaySceneTest result clamped to 0..3 (inlined at every use).
static s32 TierClamped(void) {
    s32 i = RaySceneTest(NULL);   // r3 is leftover in the asm, the callee ignores it
    if (i < 0) i = 0;
    else if (i > 3) i = 3;
    return i;
}

// HUD bar alpha: 0.1 + 0.9 * UISlider_GetShownValue(el), clamped to 0.1..1.0 (the inlined clamp calls
// UISlider_GetShownValue again for each test).
static f32 BarAlpha(u8* el) {
    f32 lo = lbl_805FD950;
    if (lbl_805FD950 + lbl_805FD980 * UISlider_GetShownValue(el) < lo) return lo;
    f32 hi = lbl_805FD934;
    if (lbl_805FD950 + lbl_805FD980 * UISlider_GetShownValue(el) > hi) return hi;
    return lbl_805FD950 + lbl_805FD980 * UISlider_GetShownValue(el);
}

extern "C" {

// 0x80085CF8
// Picks a new spawn point for a monster: random point on one of the 3 ring sectors around the
// controller at +0x264 (BrainToss_GetRingPoint), retried until it is farther than the threshold from the
// object and farther than the two "Legs" radii from its feet. Stores the point at +0x274, moves
// the def position to it (z + 10), raises def flags, and switches to the prop state from the
// table indexed by +0x284.
void BrainPowerUp_GenerateDestination(u8* arg0) {
    f32 minDist2 = lbl_803466F0[RaySceneTest(arg0)];
    u8* a28 = (u8*)PhysicsBodyGetBase(*(u8**)(arg0 + 0x8C));
    u8* sub = *(u8**)(*(u8**)(*(u8**)(arg0 + 0x264) + 0x29C) + 0x8C);
    u8* list;
    if (*(s32*)(sub + 0x10) == 0) {
        list = NULL;
    } else {
        list = *(u8**)(*(u8**)(sub + 0xC));
    }
    u8* a29 = PhysicsBody_FindShapeByKey(list, kHashLegs);
    f32 zero = lbl_805FD8C8;
    f32 zz = lbl_805FD8C8 * lbl_805FD8C8;
    f32 out[4];
    f32 len;
    f32 d2;
    u8* pos;
    do {
        f32 r = lbl_805FD8C8 + (lbl_805FD8FC * (lbl_805FD8E4 * (f32)RandomU32()));
        s32 idx = (s32)(f32)floor((f64)r);
        u8* ctl = *(u8**)(arg0 + 0x264);
        f32 hi = *(f32*)(ctl + 0xB0);
        f32 lo = -*(f32*)(ctl + 0xAC);
        f32 t = lo + ((hi - lo) * (lbl_805FD8E4 * (f32)RandomU32()));
        if (idx == 0) t = t * lbl_805FD900;
        BrainToss_GetRingPoint((u8*)out, *(u8**)(arg0 + 0x264), idx, t);
        f32 ex = *(f32*)(a29 + 0x14) - out[0];
        f32 ey = *(f32*)(a29 + 0x18) - out[1];
        f32 l2 = zz + (ex * ex + ey * ey);
        if (l2 <= zero) {
            len = zero;
        } else {
            len = sqrtf(l2);
        }
        pos = *(u8**)(arg0 + 0x4);
        f32 cx = out[0] - *(f32*)(pos + 0x0);
        f32 cy = out[1] - *(f32*)(pos + 0x4);
        f32 cz = out[2] - *(f32*)(pos + 0x8);
        d2 = cz * cz + (cx * cx + cy * cy);
    } while (d2 <= minDist2 || len < *(f32*)(a28 + 0x3C) + *(f32*)(a29 + 0x3C));

    *(f32*)(arg0 + 0x274) = out[0];
    *(f32*)(arg0 + 0x278) = out[1];
    *(f32*)(arg0 + 0x27C) = out[2];
    *(f32*)(pos + 0x0) = out[0] + lbl_805FD8C8;
    *(f32*)(pos + 0x4) = out[1] + lbl_805FD8C8;
    *(f32*)(pos + 0x8) = out[2] + lbl_805FD918;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    u32 state = lbl_80347D98[*(u32*)(arg0 + 0x284)];
    if (state != (u32)GetPropCurrentState(arg0)) {
        SetPropState(arg0, state, 0);
    }
}

// 0x8008853C
// Per-frame update of the minigame object arg0 (dt = f1): ticks the sub-objects (0x350 / 0x354 /
// the two handle tables at +0xF8 and +0x94), adds dt to the ten timers at +0x380..+0x3A4, runs
// BrazierSymbol_PushApart on every pair of handles, then drives the spawn timers: in mode 0 re-arms +0x3A8
// and spawns +0x3AC items, in mode 1 re-arms +0x3A8 and adds to the burst counter +0x3B0 (voice
// SFX), and fires queued items (+0x3B0) every 0.05 s. Sets state +0x4A8 = 5 when idle.
void Brazier_UpdateSymbols(u8* arg0, f32 dt) {
    typedef f32 (*Fn64)(u8*);

    fn_8008CABC();   // the asm passes arg0[0x350] in r3, the callee ignores it
    f32 level = (*(Fn64*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    BrazierBowl_SetFireLevel(*(u8**)(arg0 + 0x350), level);  // f1 = the virtual call's result, not reloaded
    fn_8008BA14(*(u8**)(arg0 + 0x354));
    for (s32 i = 0; i < 0x96; i++) {
        u8* h = *(u8**)(arg0 + 0xF8 + i * 4);
        if (h != NULL) fn_8008CDFC(h, NULL);
    }
    for (s32 i = 0; i < 0x19; i++) {
        u8* h = *(u8**)(arg0 + 0x94 + i * 4);
        if (h != NULL) fn_8008CDFC(h, *(u8**)(arg0 + 0x354));
    }
    *(f32*)(arg0 + 0x380) = *(f32*)(arg0 + 0x380) + dt;
    *(f32*)(arg0 + 0x384) = *(f32*)(arg0 + 0x384) + dt;
    *(f32*)(arg0 + 0x388) = *(f32*)(arg0 + 0x388) + dt;
    *(f32*)(arg0 + 0x38C) = *(f32*)(arg0 + 0x38C) + dt;
    *(f32*)(arg0 + 0x390) = *(f32*)(arg0 + 0x390) + dt;
    *(f32*)(arg0 + 0x394) = *(f32*)(arg0 + 0x394) + dt;
    *(f32*)(arg0 + 0x398) = *(f32*)(arg0 + 0x398) + dt;
    *(f32*)(arg0 + 0x39C) = *(f32*)(arg0 + 0x39C) + dt;
    *(f32*)(arg0 + 0x3A0) = *(f32*)(arg0 + 0x3A0) + dt;
    *(f32*)(arg0 + 0x3A4) = *(f32*)(arg0 + 0x3A4) + dt;
    for (s32 i = 0; i < 0x96; i++) {
        for (s32 j = 0; j < 0x96; j++) {
            u8* a = *(u8**)(arg0 + 0xF8 + i * 4);
            if (a != NULL) {
                u8* b = *(u8**)(arg0 + 0xF8 + j * 4);
                if (b != NULL) BrazierSymbol_PushApart(a, b);
            }
        }
    }
    for (s32 i = 0; i < 0x96; i++) {
        for (s32 j = 0; j < 0x19; j++) {
            u8* a = *(u8**)(arg0 + 0xF8 + i * 4);
            if (a != NULL) {
                u8* b = *(u8**)(arg0 + 0x94 + j * 4);
                if (b != NULL) BrazierSymbol_PushApart(a, b);
            }
        }
    }
    for (s32 i = 0; i < 0x19; i++) {
        for (s32 j = 0; j < 0x96; j++) {
            u8* a = *(u8**)(arg0 + 0x94 + i * 4);
            if (a != NULL) {
                u8* b = *(u8**)(arg0 + 0xF8 + j * 4);
                if (b != NULL) BrazierSymbol_PushApart(a, b);
            }
        }
    }
    for (s32 i = 0; i < 0x19; i++) {
        for (s32 j = 0; j < 0x19; j++) {
            u8* a = *(u8**)(arg0 + 0x94 + i * 4);
            if (a != NULL) {
                u8* b = *(u8**)(arg0 + 0x94 + j * 4);
                if (b != NULL) BrazierSymbol_PushApart(a, b);
            }
        }
    }

    f32 t1 = *(f32*)(arg0 + 0x3A8) - dt;
    f32 t2 = *(f32*)(arg0 + 0x3B4) - dt;
    s32 mode = *(s32*)(arg0 + 0x90);
    *(f32*)(arg0 + 0x3A8) = t1;
    *(f32*)(arg0 + 0x3B4) = t2;
    if (mode == 0 && t1 <= lbl_805FD928) {
        s32 lo = TierClamped();
        s32 hi = TierClamped();
        f32 fHi = lbl_80346978[hi];
        f32 fLo = lbl_80346968[lo];
        *(f32*)(arg0 + 0x3A8) = fLo + ((fHi - fLo) * (lbl_805FD968 * (f32)RandomU32()));
        lo = TierClamped();
        hi = TierClamped();
        s32 iHi = lbl_80346998[hi];
        s32 iLo = lbl_80346988[lo];
        f32 gHi = (f32)iHi;
        f32 gLo = (f32)iLo;
        *(s32*)(arg0 + 0x3AC) = (s32)(gLo + ((gHi - gLo) * (lbl_805FD968 * (f32)RandomU32())));
        for (s32 n = 0; n < *(s32*)(arg0 + 0x3AC); n++) {
            Brazier_SpawnSymbol(arg0, *(s32*)(arg0 + 0x90), *(s32*)(arg0 + 0x4A8));
        }
    } else if (mode == 1) {
        if (*(f32*)(arg0 + 0x3A8) <= lbl_805FD928) {
            if (*(s32*)(arg0 + 0x3B0) <= 0) {
                *(f32*)(arg0 + 0x3BC) = lbl_805FD928;
                *(s32*)(arg0 + 0x3B8) = 0;
            }
            s32 lo = TierClamped();
            s32 hi = TierClamped();
            f32 fHi = lbl_803468A8[hi];
            f32 fLo = lbl_80346898[lo];
            *(f32*)(arg0 + 0x3A8) = fLo + ((fHi - fLo) * (lbl_805FD968 * (f32)RandomU32()));
            lo = TierClamped();
            hi = TierClamped();
            s32 iHi = lbl_803468C8[hi];
            s32 iLo = lbl_803468B8[lo];
            f32 gHi = (f32)iHi;
            f32 gLo = (f32)iLo;
            *(s32*)(arg0 + 0x3B0) = *(s32*)(arg0 + 0x3B0) +
                                    (s32)(gLo + ((gHi - gLo) * (lbl_805FD968 * (f32)RandomU32())));
            if (lbl_805FBBAC == NULL) {
                void* v = fn_801D40E0(1);
                if (v != NULL) v = fn_80209814(v);
                lbl_805FBBAC = v;
            }
            PlaySound(0xE99FEADBu, 0, 0, 0, 0, 0);
        }
    }

    s32 n;
    while ((n = *(s32*)(arg0 + 0x3B0)) > 0 && *(f32*)(arg0 + 0x3B4) <= lbl_805FD928) {
        if (Brazier_SpawnSymbol(arg0, 1, *(s32*)(arg0 + 0x4A8)) != 0) {
            s32 c = *(s32*)(arg0 + 0x3B0);
            *(f32*)(arg0 + 0x3B4) = lbl_805FD938;
            *(s32*)(arg0 + 0x3B0) = c - 1;
        }
    }
    if (n <= 0 && *(s32*)(arg0 + 0x3AC) <= 0) {
        *(s32*)(arg0 + 0x4A8) = 5;
    }
}

// 0x80088BC0
// HUD update (dt = f1): ticks the flash timer at +0x7E8 / counter +0x7EC, then updates three
// bars (+0x7F0 / +0x7F4 / +0x7F8: progress from the counters at +0x488 / +0x48C / +0x490 over
// the per-tier maximums, alpha from UISlider_GetShownValue, colours green-blue / yellow / green), turns
// them white while a flash is pending, and refreshes the text fields (+0x7FC..+0x804 "%i/%i",
// +0x808 "%i").
void Brazier_UpdateHud(u8* arg0, f32 dt) {
    if (fn_80070F4C() == NULL) return;

    s32 flash = 0;
    s32 cnt = *(s32*)(arg0 + 0x7EC);
    f32 t = *(f32*)(arg0 + 0x7E8) - dt;
    *(f32*)(arg0 + 0x7E8) = t;
    if (cnt > 0) {
        if (t >= lbl_805FD978) flash = 1;
        if (*(f32*)(arg0 + 0x7E8) <= lbl_805FD928) {
            *(s32*)(arg0 + 0x7EC) = *(s32*)(arg0 + 0x7EC) - 1;
            *(f32*)(arg0 + 0x7E8) = lbl_805FD97C;
        }
    }

    if (*(u8**)(arg0 + 0x7F0) != NULL) {
        s32 i = TierClamped();
        UISetProgress(*(void**)(arg0 + 0x7F0), lbl_805FD944 * (*(f32*)(arg0 + 0x488) / lbl_803469C8[i]));
        f32 a = BarAlpha(*(u8**)(arg0 + 0x7F0));
        u8* el = *(u8**)(arg0 + 0x7F0);
        *(f32*)(el + 0x80) = lbl_805FD928;
        *(f32*)(el + 0x84) = lbl_805FD948;
        *(f32*)(el + 0x88) = lbl_805FD934;
        *(f32*)(el + 0x8C) = a;
    }
    if (*(u8**)(arg0 + 0x7F4) != NULL) {
        s32 i = TierClamped();
        UISetProgress(*(void**)(arg0 + 0x7F4), lbl_805FD944 * (*(f32*)(arg0 + 0x48C) / lbl_803469D8[i]));
        f32 a = BarAlpha(*(u8**)(arg0 + 0x7F4));
        u8* el = *(u8**)(arg0 + 0x7F4);
        *(f32*)(el + 0x80) = lbl_805FD934;
        *(f32*)(el + 0x84) = lbl_805FD934;
        *(f32*)(el + 0x88) = lbl_805FD940;
        *(f32*)(el + 0x8C) = a;
    }
    if (*(u8**)(arg0 + 0x7F8) != NULL) {
        s32 i = TierClamped();
        UISetProgress(*(void**)(arg0 + 0x7F8), lbl_805FD944 * (*(f32*)(arg0 + 0x490) / lbl_803469E8[i]));
        f32 a = BarAlpha(*(u8**)(arg0 + 0x7F8));
        u8* el = *(u8**)(arg0 + 0x7F8);
        *(f32*)(el + 0x80) = lbl_805FD950;
        *(f32*)(el + 0x84) = lbl_805FD934;
        *(f32*)(el + 0x88) = lbl_805FD950;
        *(f32*)(el + 0x8C) = a;
    }
    if (flash != 0) {
        if (*(u8**)(arg0 + 0x7F0) != NULL) {
            f32 a = BarAlpha(*(u8**)(arg0 + 0x7F0));
            u8* el = *(u8**)(arg0 + 0x7F0);
            *(f32*)(el + 0x80) = lbl_805FD934;
            *(f32*)(el + 0x84) = lbl_805FD934;
            *(f32*)(el + 0x88) = lbl_805FD934;
            *(f32*)(el + 0x8C) = a;
        }
        if (*(u8**)(arg0 + 0x7F4) != NULL) {
            f32 a = BarAlpha(*(u8**)(arg0 + 0x7F4));
            u8* el = *(u8**)(arg0 + 0x7F4);
            *(f32*)(el + 0x80) = lbl_805FD934;
            *(f32*)(el + 0x84) = lbl_805FD934;
            *(f32*)(el + 0x88) = lbl_805FD934;
            *(f32*)(el + 0x8C) = a;
        }
        if (*(u8**)(arg0 + 0x7F8) != NULL) {
            f32 a = BarAlpha(*(u8**)(arg0 + 0x7F8));
            u8* el = *(u8**)(arg0 + 0x7F8);
            *(f32*)(el + 0x80) = lbl_805FD934;
            *(f32*)(el + 0x84) = lbl_805FD934;
            *(f32*)(el + 0x88) = lbl_805FD934;
            *(f32*)(el + 0x8C) = a;
        }
    }
    if (*(u8**)(arg0 + 0x7FC) != NULL) {
        s32 i = TierClamped();
        SysSprintf((char*)(arg0 + 0x6B0), "%i/%i", (s32)*(f32*)(arg0 + 0x488), (s32)lbl_803469C8[i]);
        UISetText(*(void**)(arg0 + 0x7FC), (const char*)(arg0 + 0x6B0), 1);
    }
    if (*(u8**)(arg0 + 0x800) != NULL) {
        s32 i = TierClamped();
        SysSprintf((char*)(arg0 + 0x6B0), "%i/%i", (s32)*(f32*)(arg0 + 0x48C), (s32)lbl_803469D8[i]);
        UISetText(*(void**)(arg0 + 0x800), (const char*)(arg0 + 0x6B0), 1);
    }
    if (*(u8**)(arg0 + 0x804) != NULL) {
        s32 i = TierClamped();
        SysSprintf((char*)(arg0 + 0x6B0), "%i/%i", (s32)*(f32*)(arg0 + 0x490), (s32)lbl_803469E8[i]);
        UISetText(*(void**)(arg0 + 0x804), (const char*)(arg0 + 0x6B0), 1);
    }
    if (*(u8**)(arg0 + 0x808) != NULL) {
        SysSprintf((char*)(arg0 + 0x6B0), "%i", *(s32*)(arg0 + 0x4A0));
        UISetText(*(void**)(arg0 + 0x808), (const char*)(arg0 + 0x6B0), 0);
    }
}

}  // extern "C"
