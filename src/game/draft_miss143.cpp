// Misc decompiled functions (batch miss143): zone-slot refresh, world segment query, matchup/options
// per-frame timers, axis-angle matrix, basis orthonormalisation, 4bpp texture upload, GX viewport
// setup and render-target palette tables.
#include <math.h>

#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "revolution.h"

extern "C" {
#include "game/script_callbacks.h"
}

// C++ linkage, as in small_8015.cpp which defines them.
void fn_8015A2E8(u8* p, u32 unused4, u32 flush);                       // 0x8015A2E8

extern "C" {
u8*   GetGlobalSettings(void);
void  MatchupSetReady(BOOL ready);
void* ScreenSetFindWidget(void* set, u32 hash);                       // 0x80198E34
void  Vec3Copy(Vec3* out, const Vec3* v);
void  Vec3Dot(f32* out, const Vec3* a, const Vec3* b);
BOOL  ScalarLess(const f32* a, const f32* b);
void  ScalarZero(f32* out);

void  Vec3CrossNormalized(Vec3* out, const Vec3* a, const Vec3* b);           // 0x8005A244 (cross)
BOOL  fn_80058BE8(const f32* a, const f32* b);                        // 0x80058BE8 (a < b)
void  fn_800636A0(void);                                              // 0x800636A0 (no-op scalar ctor)
void  Vec3NormalizeGetLength(Vec3* out, const Vec3* v, f32* len);                // 0x800676E0 (normalize, length out)

s32   PathSegment_Advance(u8* hit, u8* query);                                // 0x80138A88 (query callback)

BOOL  fn_80142358(void);                                              // 0x80142358

void  fn_80144F78(u8* out, u8* in);                                   // 0x80144F78 (fabs)
BOOL  PadButtonPressedEdge(s32 button);                                        // 0x80147554

u8*   fn_8015A210(u8* p, s32 a, s32* out, s32 b);                     // 0x8015A210

void  fn_8016BB04(u8* shape, f32* a, f32* b, void* cb, u8* q);        // 0x8016BB04
void  fn_8016C2AC(u8* shape, f32* a, f32* b, void* cb, u8* q);        // 0x8016C2AC
BOOL  ScreenSet_HasScreen(void* set, void* w);                                // 0x80198C34

BOOL  StatusFlags_Test(s32 flags);                                         // 0x801F56FC
void  StatusFlags_Clear(s32 flags);                                         // 0x801F5714
void  StatusFlags_Set(u32 button);                                        // 0x801F5724
s32   HomeButtonIcon_Show(f32 x, f32 y);                                      // 0x801FCA38

extern u8      gWorldState[];       // 0x803E6D00

extern u8      gRenderTargetTables[];      // 0x80401C30 (three pointers to 256-entry colour tables)
extern u8      lbl_8040ACB0[];      // 0x8040ACB0

extern s32     sZoneBudget;        // 0x805FB30C (world object count)
extern f32     sMatchupCountdown;        // 0x805FB410 (matchup countdown)
extern u8      sMatchupCountdownOn;        // 0x805FB414 (matchup ready flag)

extern s32     lbl_805FB42C;        // 0x805FB42C
extern u8      lbl_805FB43C;        // 0x805FB43C

extern u8      lbl_805FB518[];      // 0x805FB518
extern f32     gFrameTime;        // 0x805FB918 (frame time step)

extern void*   lbl_805FB964;        // 0x805FB964 (movie player)
extern s32     gAudioOverride;        // 0x805FBA30 (home button icon state)
extern f32     gScreenWidthScale;        // 0x805FBA80
extern f32     lbl_806002D8;        // 0x806002D8
}

extern "C++" void* gScreenSets;     // 0x805FB654

static const u32 kHashMultiplayerScreen = 0x8D7C9EE0u;  // "UI_MSA_Multiplayer"
static const u32 kHashWidget = 0x28DCC9E9u;             // widget on the multiplayer screen

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// True when the button or pad combination that cancels the matchup countdown is pressed.
static inline BOOL MatchupCancelPressed(void) {
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) return 1;
    if ((StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0) return 1;
    return 0;
}

extern "C" {

// 0x80138C40
// Segment query from p0 to p1 against the collision shapes of the active world objects (type 6
// slots within the settings range). Fills `out` (if given) with the nearest hit record and returns
// whether anything was hit. arg3 supplies the filter masks at +0x50/+0x54.
s32 World_SegmentQuery(u8* unused0, f32* p0, f32* p1, u8* out, u8* unused4, s32 flag, s32 unused6) {
    u8 q[0x6C];
    s32 hit = 0;
    f32 dx = p0[0] - p1[0];
    f32 dy = p0[1] - p1[1];
    f32 dz = p0[2] - p1[2];

    for (s32 k = 0; k < 0x6C; k++) q[k] = 0;
    *(s32*)(q + 0x50) = *(s32*)(out + 0x50);
    *(s32*)(q + 0x54) = *(s32*)(out + 0x54);
    *(f32*)(q + 0x18) = 1.1f;

    if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f &&
        dz <= 0.0001f && dz >= -0.0001f) {
        return 0;
    }

    for (s32 i = 0; i < sZoneBudget; i++) {
        u8* obj = (*(u8***)(gWorldState + 0xD4))[i];
        if (obj == NULL) continue;
        BOOL inRange = 0;
        if (i >= 0) {
            s32 sum = GS(0x4C);
            sum = GS(0x34) + sum;
            sum = GS(0x50) + sum;
            sum = GS(0x54) + sum;
            sum = GS(0x58) + sum;
            sum = GS(0x5C) + sum;
            sum = GS(0x60) + sum;
            sum = GS(0x64) + sum;
            sum = GS(0x38) + sum;
            sum = GS(0x3C) + sum;
            sum = GS(0x40) + sum;
            sum = GS(0x44) + sum;
            sum = GS(0x48) + sum;
            if (i < sum) inRange = 1;
        }
        BOOL isType6 = inRange ? (*(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 4) == 6) : 0;
        if (!isType6) continue;

        obj = (*(u8***)(gWorldState + 0xD4))[i];
        u8* shape = *(u8**)(obj + 0x4C);
        if (*(s32*)(shape + 0x1C) == 0) continue;
        *(u8**)(q + 0x4C) = obj;
        if (flag != 0) {
            fn_8016C2AC(*(u8**)(shape + 0x1C), p0, p1, (void*)PathSegment_Advance, q);
        } else {
            fn_8016BB04(*(u8**)(shape + 0x1C), p0, p1, (void*)PathSegment_Advance, q);
        }
        if (*(f32*)(q + 0x18) < 1.1f) {
            hit = 1;
            if (out != NULL) {
                *(s32*)(out + 0x48) = *(s32*)(q + 0x48);
                *(f32*)(out + 0x00) = *(f32*)(q + 0x00);
                *(f32*)(out + 0x04) = *(f32*)(q + 0x04);
                *(f32*)(out + 0x08) = *(f32*)(q + 0x08);
                *(f32*)(out + 0x0C) = *(f32*)(q + 0x0C);
                *(f32*)(out + 0x10) = *(f32*)(q + 0x10);
                *(f32*)(out + 0x14) = *(f32*)(q + 0x14);
                *(f32*)(out + 0x18) = *(f32*)(q + 0x18);
            }
        }
    }
    return hit;
}

// 0x80140D3C
// Per-frame options/multiplayer screen update: saves pending option changes, tracks the
// multiplayer screen's widget state, and runs the matchup-ready countdown.
void OptionsScreen_Update(void) {
    if (lbl_805FB42C == 0) return;

    if (lbl_805FB964 != NULL && *(u8*)((u8*)lbl_805FB964 + 0xB1) != 0) {
        SaveManager_SaveOptions();
        *(u8*)((u8*)lbl_805FB964 + 0xB1) = 0;
    }
    void* set = *(void**)((u8*)gScreenSets + 0x88);
    if (set != NULL && *(u32*)set == kHashMultiplayerScreen) {
        StatusFlags_Set(0x20);
        void* w = ScreenSetFindWidget(set, kHashWidget);
        if (w != NULL) {
            lbl_805FB43C = (u8)ScreenSet_HasScreen(set, w);
        }
    } else {
        StatusFlags_Clear(0x20);
        lbl_805FB43C = 0;
    }
    if (gAudioOverride == 1 && PadButtonPressedEdge(0x108B) != 0) {
        HomeButtonIcon_Show(gScreenWidthScale, lbl_806002D8);
    }
    if (IsShowingError() != 0 || MatchupCancelPressed()) {
        if (sMatchupCountdownOn != 0) {
            MatchupSetReady(0);
        }
    }
    if (sMatchupCountdownOn != 0 && sMatchupCountdown > 0.0f) {
        f32 t = sMatchupCountdown - gFrameTime;
        sMatchupCountdown = t;
        if (t <= 0.0f) {
            sMatchupCountdown = 0.0f;
        }
    }
}

// 0x80144C60
// Normalises three basis vectors (at +0, +0xC, +0x18) and re-orthogonalises them with cross
// products, keeping the two best-aligned axes: the axis with the smallest |dot of the other two|
// is rebuilt last. Writes the result back.
void Basis_Orthonormalize(f32* basis) {
    Vec3 v0, v1, v2, tmp;
    f32 len0, len1, len2;
    f32 z0, z1, z2;
    f32 d0, d1, d2;
    f32 a0, a1, a2;

    fn_800636A0();
    fn_800636A0();
    fn_800636A0();
    Vec3NormalizeGetLength(&v0, (Vec3*)basis, &len0);
    Vec3NormalizeGetLength(&v1, (Vec3*)(basis + 3), &len1);
    Vec3NormalizeGetLength(&v2, (Vec3*)(basis + 6), &len2);
    ScalarZero(&z0);
    if (fn_80058BE8(&len0, &z0) != 0) {
        ScalarZero(&z1);
        if (fn_80058BE8(&len1, &z1) != 0) {
            ScalarZero(&z2);
            if (fn_80058BE8(&len2, &z2) != 0) {
                Vec3Dot(&d0, &v1, &v2);
                fn_80144F78((u8*)&a0, (u8*)&d0);
                Vec3Dot(&d1, &v2, &v0);
                fn_80144F78((u8*)&a1, (u8*)&d1);
                Vec3Dot(&d2, &v0, &v1);
                fn_80144F78((u8*)&a2, (u8*)&d2);
                if (ScalarLess(&a0, &a1) != 0) {
                    if (ScalarLess(&a0, &a2) != 0) {
                        Vec3CrossNormalized(&tmp, &v1, &v2);
                        Vec3Copy(&v0, &tmp);
                        Vec3CrossNormalized(&tmp, &v0, &v1);
                        Vec3Copy(&v2, &tmp);
                    } else {
                        Vec3CrossNormalized(&tmp, &v0, &v1);
                        Vec3Copy(&v2, &tmp);
                        Vec3CrossNormalized(&tmp, &v2, &v0);
                        Vec3Copy(&v1, &tmp);
                    }
                } else if (ScalarLess(&a1, &a2) != 0) {
                    Vec3CrossNormalized(&tmp, &v2, &v0);
                    Vec3Copy(&v1, &tmp);
                    Vec3CrossNormalized(&tmp, &v1, &v2);
                    Vec3Copy(&v0, &tmp);
                } else {
                    Vec3CrossNormalized(&tmp, &v0, &v1);
                    Vec3Copy(&v2, &tmp);
                    Vec3CrossNormalized(&tmp, &v2, &v0);
                    Vec3Copy(&v1, &tmp);
                }
            } else {
                Vec3CrossNormalized(&tmp, &v0, &v1);
                Vec3Copy(&v2, &tmp);
                Vec3CrossNormalized(&tmp, &v2, &v0);
                Vec3Copy(&v1, &tmp);
            }
        } else {
            Vec3CrossNormalized(&tmp, &v2, &v0);
            Vec3Copy(&v1, &tmp);
            Vec3CrossNormalized(&tmp, &v1, &v2);
            Vec3Copy(&v0, &tmp);
        }
    } else {
        Vec3CrossNormalized(&tmp, &v1, &v2);
        Vec3Copy(&v0, &tmp);
        Vec3CrossNormalized(&tmp, &v0, &v1);
        Vec3Copy(&v2, &tmp);
    }
    Vec3Copy((Vec3*)basis, &v0);
    Vec3Copy((Vec3*)(basis + 3), &v1);
    Vec3Copy((Vec3*)(basis + 6), &v2);
}

// 0x80156F70
// Fills the selected 256-entry colour table (opaque black base) with a ramp on one channel:
// table 0 steps the low byte, table 1 the next byte, table 2 the third byte. Does nothing when
// `enable` is 0.
u32* ColorTable_FillRamp(s32 table, s32 enable) {
    u32* p = *(u32**)(gRenderTargetTables + table * 4);   // returned in every case
    if (enable == 0) return p;
    if (table < 0 || table > 2) return p;
    u32 step = (table == 0) ? 1u : (table == 1) ? 0x100u : 0x10000u;
    u32 v = 0xFF000000u;
    for (s32 n = 0; n < 256; n++) {
        p[n] = v;
        v += step;
    }
    return p;
}

// 0x80157324
// Converts the three 256-entry colour tables (ARGB-style words) into the uploaded palette
// blocks: swaps the red and blue bytes and forces alpha to 0xFF, then flushes each block.
void Palette_ConvertTables(void) {
    s32 sp8;
    u8** tables = (u8**)gRenderTargetTables;
    u8* block = lbl_8040ACB0 + (*(u32*)lbl_805FB518 & 1) * 0x60;
    for (s32 t = 0; t < 3; t++) {
        u32* d = (u32*)fn_8015A210(block, 0, &sp8, 6);
        u32* s = (u32*)tables[t];
        for (s32 n = 0; n < 256; n++) {
            u32 x = s[n];
            // Texture data is in console byte order on every platform: alpha, then the low,
            // middle and third byte of the table entry.
            u8* o = (u8*)&d[n];
            o[0] = 0xFF;
            o[1] = (u8)x;
            o[2] = (u8)(x >> 8);
            o[3] = (u8)(x >> 16);
        }
        fn_8015A2E8(block, 0, 1);
        block += 0x20;
    }
}

}  // extern "C"
