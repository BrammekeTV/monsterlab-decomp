#include <math.h>
#include <string.h>
#include "types.h"
#include "engine/math.h"
#include "revolution.h"
#include "game/clip_ring.h"
#include "game/part.h"
#include "game/fp_convert.h"
#include <stdint.h>
#include <stddef.h>
extern "C" {
#include "game/script_callbacks.h"
}

struct Locator;

extern "C" {
s32    Experiment_GetGrade(void* ray);                                       // 0x80070458

void*    WorldFindLocator(u8* world, u32 hash);                     // 0x8012AA50

u8*    MotionRecognizers_GetList(void);                                             // 0x801B3308

void   PtrListAddUnique(u8* p, u8* q);                                     // 0x801B3310

void*  MemAllocCounted(s32 n);                                            // 0x801D40E0

u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814

void   AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                    // 0x8020B1C8

extern u8 gWorldState[];                 // 0x803E6D00 (first word: world block pointer)

extern f32 lbl_803469A8[];               // table indexed by Experiment_GetGrade (clamped 0..3)

extern void* gVoiceSfxHandle;               // voice SFX handle
}

typedef u8* (*ObjVFn)(u8* self);

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VCallFn)(void* obj, s32 arg);  // vtable +0x18: per-object init call

extern "C" {
void ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

void BrazierWand_SetFlickTarget(u8* a, u8* vec);                                       // 0x8008C8C8

void BrazierBowl_Init(u8* a);                                                // 0x8008CAA4

void BrazierSymbol_ResetDisplay(u8* a);                                                // 0x8008CCC4

void fn_8008D244(u8* a, u8* b);                                         // 0x8008D244 (stores b at +0x284)

void fn_8008D24C(u8* a, u8* b);                                         // 0x8008D24C (stores b at +0x288)

void BrazierSymbol_SetKind(u8* a, u32 hash);                                      // 0x8008D6BC
}

extern "C++" s32 gZoneResourceSize;     // 0x805FB94C

static const u32 kHashCastleBowl   = 0x7279AE1Eu;  // "castle_brazier_bowlA"

static const u32 kHashCastleWand   = 0xE188D328u;  // "castle_brazier_wandA"

static const u32 kHashCastleEarth  = 0xB57069FEu;  // "castle_earth_symbolA"

static const u32 kHashCastleAir    = 0xA65DCF50u;  // "castle_air_symbolA"

static const u32 kHashCastleWater  = 0x8F25BB8Au;  // "castle_water_ballA"

static const u32 kHashCastleFire   = 0xBAA6441Fu;  // "castle_fire_ballA"

static const u32 kHashCastleGood   = 0x67B779E5u;  // "castle_good_ballA"

static const u32 kHashCastleBad    = 0xF3B2D25Eu;  // "castle_bad_symbolA"

extern "C" {
void  EulerToQuat(Quat* out, const Vec3* euler);                                // 0x80145B00

void  Quat_GetMatrixAxis(f32* out, u8* quat);                                          // 0x801455E0

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);                             // 0x80145F9C

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);                     // 0x80146180

u32   RandomU32(void);                                            // 0x80143460

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

void  fn_8008CE38(u8* p);                                         // 0x8008CE38 (leaf: sets +0x264 = 2, r3 unchanged)

void  fn_8008D25C(u8* p, u8* a);                                  // 0x8008D25C

void  fn_8008D294(u8* p, s32 a);                                  // 0x8008D294

void  fn_8008D6A0(u8* p, f32* a);                                 // 0x8008D6A0

void  fn_8008D7B0(u8* p, s32 a);                                  // 0x8008D7B0

void  fn_8008D7B8(u8* p, f32 a);                                  // 0x8008D7B8

void  fn_8008D7C0(u8* p, f32 a);                                  // 0x8008D7C0

extern s32 gBrazierSpawnSweepDirection;           // 0x805F8A04

extern f32 lbl_803467D0[];          // 0x803467D0

extern f32 lbl_803467E4[];          // 0x803467E4

extern f32 lbl_8034680C[];          // 0x8034680C

extern f32 lbl_80346820[];          // 0x80346820
}

extern "C++" void* gEventMgr;       // 0x805FB6C8

extern "C" {
void operator_delete(void* p);                                    // 0x801D426C

u8*  GameEntity_Delete(u8* p, s32 del);                                 // 0x80062CE0 (base dtor)

extern u8 gEntityBrazierWandVtable[];          // 0x8035B8F0 (vtable)

extern f32 lbl_805FD928;

extern f32 lbl_805FD944;

void ExperimentBase_Delete(u8* p, s32 a);                                             // 0x8006FAF4

u8* ScreenspacePositionDetector_Delete(u8* p, s32 del);                                            // 0x801F6238

u8* SpikeRecognizer_Delete(u8* p, s32 del);                                            // 0x801F9598

extern u8 gBrazierExperimentVtable[];                                                   // 0x8035B830 (vtable)

void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);  // 0x801BA2FC

void  ExperimentBase_Reset(u8* p);                                       // 0x80070460

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                         // 0x800712BC

extern f32 lbl_805FD954;     // 0x805FD954 (compare threshold)

void     ExperimentBase_UpdateHints(u8* p, f32 dt);                    // 0x800704AC

void  fn_8008E878(u8* a, s32 b);                                 // 0x8008E878

void  BrazierSymbol_SetFlickTarget(u8* a, u8* b);                                 // 0x8008D278

void  fn_8008D698(u8* a, s32 b);                                 // 0x8008D698

void fn_8008E5E0(u8* p, s32 a);            // 0x8008E5E0

s32 BrazierSymbol_SetOrbit(u8* h, f32 a, f32 b);   // 0x8008D234

s32 BrazierSymbol_StartOrbiting(u8* h, u8* owner, f32 a, f32 b);   // 0x8008D194

extern s32 lbl_80346908[];   // 0x80346908

extern s32 lbl_80346918[];   // 0x80346918

extern s32 lbl_80346928[];   // 0x80346928

extern s32 lbl_80346938[];   // 0x80346938

extern s32 lbl_80346948[];   // 0x80346948
}

extern s32 lbl_805F8A00;

extern "C" {
void fn_8008CAB8(s32 p);                      // 0x8008CAB8

void PtrArray_Remove(u8* p, u8* key);             // 0x801B3378

void Sound_ClearReverb(void* handle, s32 on);       // 0x8020B1D4

extern f32 lbl_805FD93C;  // 70.0

static const u32 kHashCastleWaterBallA = 0x8F25BB8Au;      // "castle_water_ballA"

static const u32 kHashCastleFireBallA = 0xBAA6441Fu;       // "castle_fire_ballA"

static const u32 kHashCastleGoodBallA = 0x67B779E5u;       // "castle_good_ballA"

static const u32 kHashCastleBadSymbolA = 0xF3B2D25Eu;      // "castle_bad_symbolA"

static const u32 kHashCastleAirSymbolA = 0xA65DCF50u;      // "castle_air_symbolA"

static const u32 kHashCastleEarthSymbolA = 0xB57069FEu;    // "castle_earth_symbolA"

static const u32 kHashCastleBrazierBowlA = 0x7279AE1Eu;    // "castle_brazier_bowlA"

static const u32 kHashCastleBrazierWandA = 0xE188D328u;    // "castle_brazier_wandA"

static const u32 kEventArg = 0x0C561960u;

void UISetProgress(void* obj, f32 t);

void* UIWidgetFindChild(void* widget, u32 hash);           // 0x80199AEC

void* ExperimentHud_FindWidget(void);                                   // 0x80070F4C

s32 UISlider_SetMinValueImpl(u8* a3, f32 f1);                           // 0x801A403C

s32 UISlider_SetMaxValueImpl(u8* a3, f32 f1);                           // 0x801A4050

s32 UISlider_SetEaseSpeed(u8* a3, f32 f1);                           // 0x801A4078

extern f32 lbl_805FD934;       // 0x805FD934 (1.0)

extern f32 lbl_805FD940;       // 0x805FD940

extern f32 lbl_805FD948;       // 0x805FD948

extern f32 lbl_805FD94C;       // 0x805FD94C

extern f32 lbl_805FD950;       // 0x805FD950
}

extern "C++" s32 gScreenWidth;   // 0x805F9388 (catch_minigame.cpp)

extern "C++" s32 gScreenHeight;

extern "C" {
// Callees.
void CameraSetMatrix(void* camera, const f32 mtx[3][4]);                // 0x801D6814

BOOL PadButtonHeld(s32 button);                                         // 0x801474EC

void UIView_BeginFrame(u8* p);                                                // 0x80009840

void FloatStoreClamped(u8* p, f32 v);                                         // 0x80070FAC

void fn_800712B4(void);                                                 // 0x800712B4

void ScreenNormToPixels(void* camData, const f32* pos3, f32* outX, f32* outY); // 0x80073A7C

void fn_8008C414(u8* cam, u8* target);                                  // 0x8008C414 (stores a pointer at +0x378)

void fn_8008D670(u8* p);                                               // 0x8008D670

s32  fn_8008D67C(u8* p);                                                // 0x8008D67C

// Data.
extern s32 lbl_803468E8[];   // 0x803468E8 (weight tables)

extern s32 lbl_803468F8[];   // 0x803468F8

extern u8  gScriptCtx[];   // 0x803C4298

extern u8  gCamera[];   // 0x8047C640 (camera)

extern void* gCurrentCamera;   // 0x805FB5F8 (current camera)

extern f32 lbl_805FD95C;     // 0x805FD95C (-7.0f)

extern f32 lbl_805FD9B4;     // 0x805FD9B4 (1.0f)

extern f32 lbl_805FD9B8;     // 0x805FD9B8 (5.0f)

extern f32 lbl_805FD9BC;     // 0x805FD9BC (100.0f)

extern f32 lbl_805FD9C0;     // 0x805FD9C0 (20.0f)
}

typedef f32 (*FloatVFn)(u8*);

typedef void (*MtxVFn)(u8*, f32 (*)[4]);

extern "C" {
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                              // 0x80209E70

int    SysSprintf(char* buf, const char* fmt, ...);                                        // 0x80142EF8

void   UISetText(void* el, const char* text, s32 a);                                       // 0x8019EFC8

void   fn_8008BA14(u8* p);                                                                 // 0x8008BA14 (caller also sets f1 = dt, unused)

void   fn_8008CABC(void);                                                                  // 0x8008CABC (leaf, ignores r3)

void   BrazierBowl_SetFireLevel(u8* p, f32 v);                                                          // 0x8008CAC0

void    fn_8008CDFC(u8* a3, u8* a4);                                                // 0x8008CDFC (a4 is a pointer, old decl s32)

void   BrazierSymbol_PushApart(u8* a, u8* b);                                                          // 0x8008E5E8 (signature from the call sites)

f32    UISlider_GetShownValue(u8* a3);                                                                // 0x801A4084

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

extern f32 lbl_805FD938;              // 0x805FD938 (0.05)

extern f32 lbl_805FD968;              // 0x805FD968 (2.3283064e-10, 1 / 2^32)

extern f32 lbl_805FD978;              // 0x805FD978 (0.02)

extern f32 lbl_805FD97C;              // 0x805FD97C (0.12)

extern f32 lbl_805FD980;              // 0x805FD980 (0.9)

extern f32 lbl_805FD9A8;   // 0x805FD9A8

extern f32 lbl_805FD9AC;   // 0x805FD9AC

void BrazierWand_SetCanCollect(u8* a, s32 b);

extern f32 lbl_803469B8[];                                        // 0x803469B8

extern f32 lbl_80346A48[];                                        // 0x80346A48
}

typedef f32 (*VCallF)(void*);

extern "C" {
void fn_800712B8(void);                                                                       // 0x800712B8

void BrazierBowl_OnSymbolsScored(u8* a, s32 b);                                                               // 0x8008CAFC

extern char lbl_8035B7B8[];  // 0x8035B7B8 (printf formats: +0x00, +0x20, +0x44)

extern char lbl_805F89FC[];  // 0x805F89FC (small string)

extern f32 lbl_803469F8[];   // 0x803469F8 (stage bonus per difficulty)

extern f32 lbl_80346A08[];   // 0x80346A08 (combo base bonus)

extern f32 lbl_80346A18[];   // 0x80346A18 (combo scale per difficulty)
}

static const u32 kHashCombo = 0x9A547EC8u;

static const u32 kHashStage = 0x15DCC5AEu;

static const u32 kEventScore = 0xA97843C1u;

extern "C" void app_PlayMusic(u32, f32);

extern "C" {
void Brazier_Clear(u8* arg0);  // 0x80087720

void Brazier_FindZoneObjects(u8* p);  // 0x80087144

void BrazierWand_InitPresets(u8* arg0);  // 0x8008B850
}

extern "C" void BrazierWand_Reset(u8* a3);  // 0x8008B9EC

extern "C" {
void Brazier_UpdateWandAim(u8* p, f32 dt);  // 0x80088004

void Brazier_UpdateHud(u8* arg0, f32 dt);  // 0x80088BC0

void BrazierWand_UpdateOrientation(u8* arg0, f32 dt);  // 0x8008BA80

void Brazier_UpdateSymbols(u8* arg0, f32 dt);  // 0x8008853C

void Brazier_ScoreSymbols(u8* p);  // 0x80089B30

s32 Brazier_FindSymbolAtWand(u8* arg0, u8** arg1);  // 0x8008928C

s32 BrazierWand_PopSymbol(u8* arg0);  // 0x8008C0B4

s32 BrazierWand_SetScreenPoint(u8* arg0, f32 farg0, f32 farg1);  // 0x8008C148

s32 BrazierWand_IsNearScreenPoint(u8* arg0, s32 arg1, s32 arg2);  // 0x8008C1BC

s32 BrazierWand_ReleaseSymbols(u8* p);  // 0x8008C2EC

s32 BrazierWand_DropSymbols(u8* p);  // 0x8008C380

s32 Brazier_SpawnSymbol(u8* arg0, s32 arg1, s32 arg2);  // 0x800893C4

s32 Brazier_PickSpawnPoint(u8* arg0);  // 0x8008A58C

void Brazier_PickSymbolKind(u8* p, s32* a, s32* b, s32* c);  // 0x8008A768

s32 Brazier_IsKindBlocked(u8* arg0, s32 arg1);  // 0x8008B264

f32 Brazier_PointsForSymbols(s32 unused, s32 n, s32 mode);  // 0x8008AC08

void BrazierWand_PlaceAtScreenPoint(u8* p, f32 x, f32 y);  // 0x8008C41C
}

// Lazily creates the shared voice SFX handle.
static inline void EnsureVoiceHandle() {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

// Flags the scene node (obj+4) as moved/rotated so it gets re-uploaded (four flag ors).
static inline void NodeMarkDirty(u8* obj) {
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
}

// Table index for an aim-ray state: 2/3/4 -> 0/1/2, 0 -> 3, other -> 0; 4 when the flag is set.
static s32 AimTableIndex(s32 flag, s32 state) {
    if (flag != 0) return 4;
    switch (state) {
    case 2: return 0;
    case 3: return 1;
    case 4: return 2;
    case 0: return 3;
    default: return 0;
    }
}

extern "C" {
// Clamp a Experiment_GetGrade result to the 0..3 table range.
static s32 ClampIdx3(s32 v) {
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

// Creates the voice SFX handle once, then switches it off.
static void ResetVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    Sound_ClearReverb(gVoiceSfxHandle, 0);
}
}

// Clamps a ray-scene result to the table index range 0..3.
static inline s32 ClampTableIndex(s32 v) {
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

// Difficulty tier: Experiment_GetGrade result clamped to 0..3 (inlined at every use).
static s32 TierClamped(void) {
    s32 i = Experiment_GetGrade(NULL);   // r3 is leftover in the asm, the callee ignores it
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

// Difficulty index (Experiment_GetGrade result, original reads no argument) clamped to 0..3.
static inline s32 DiffIdx() {
    s32 i = Experiment_GetGrade(0);
    if (i < 0) return 0;
    if (i > 3) return 3;
    return i;
}

// Clamps v between 0 and hi (hi may be negative, then the range is [hi, 0]).
static inline f32 ClampToLimit(f32 v, f32 hi) {
    if (0.0f < hi) {
        if (v < 0.0f) return 0.0f;
        if (v > hi) return hi;
        return v;
    }
    if (v < hi) return hi;
    if (v > 0.0f) return 0.0f;
    return v;
}

// Adds amt to the stage meter at offVal; on reaching the limit it is capped and, if it was below the limit
// before this step, the stage counter at offCnt ticks, the score gets the stage bonus and the stage message
// is printed. Returns 1 if the stage completed.
static s32 StageStep(u8* p, s32 amt, s32 offVal, const f32* tbl, s32 offCnt) {
    s32 wasBelow = 0;
    if (*(f32*)(p + offVal) < tbl[DiffIdx()]) wasBelow = 1;
    *(f32*)(p + offVal) = *(f32*)(p + offVal) + (f32)amt;
    if (!(*(f32*)(p + offVal) >= tbl[DiffIdx()])) return 0;
    *(f32*)(p + offVal) = tbl[DiffIdx()];
    if (!wasBelow) return 0;
    *(s32*)(p + offCnt) = *(s32*)(p + offCnt) + 1;
    *(s32*)(p + 0x4A4) = *(s32*)(*(u8**)(p + 0x354) + 0x370);
    *(f32*)(p + 0x484) = *(f32*)(p + 0x484) + lbl_803469F8[DiffIdx()];
    *(f32*)(p + 0x484) = ClampToLimit(*(f32*)(p + 0x484), lbl_803469A8[DiffIdx()]);
    *(f32*)(p + 0x4AC) = 3.0f;
    SysSprintf((char*)(p + 0x530), lbl_8035B7B8 + 0x20, (double)lbl_803469F8[DiffIdx()]);
    return 1;
}

extern "C" {
// 0x80086F00
// Deleting destructor: stores the vtable at +4, runs the base cleanups (Brazier_Clear, SpikeRecognizer_Delete on +0x730,
// ScreenspacePositionDetector_Delete on +0x3C0, ExperimentBase_Delete), then frees the object if del > 0. Returns p.
u8* Brazier_Delete(u8* p, s32 del) {
    if (p != NULL) {
        *(void**)(p + 0x4) = gBrazierExperimentVtable;
        Brazier_Clear(p);
        SpikeRecognizer_Delete(p + 0x730, -1);
        ScreenspacePositionDetector_Delete(p + 0x3C0, -1);
        ExperimentBase_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80086F84
// Init: runs the virtual setup, resolves the ten locators at +0x358.., resets the state and
// sets the difficulty-scaled value at +0x484.
void Brazier_Init(u8* self) {
    (*(ObjVFn*)(*(u8**)(self + 0x4) + 0x54))(self);
    *(Locator**)(self + 0x358) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x6991059Bu);
    *(Locator**)(self + 0x35C) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x8944EC85u);
    *(Locator**)(self + 0x360) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x19FBF114u);
    *(Locator**)(self + 0x364) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x6EFCC182u);
    *(Locator**)(self + 0x368) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xFE43DC13u);
    *(Locator**)(self + 0x36C) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x1E96350Du);
    *(Locator**)(self + 0x370) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xF7F59038u);
    *(Locator**)(self + 0x374) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xB842572Bu);
    *(Locator**)(self + 0x378) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xF0985421u);
    *(Locator**)(self + 0x37C) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x80F2A0AEu);
    Brazier_FindZoneObjects(self);
    *(f32*)(self + 0x47C) = 70.0f;
    *(f32*)(self + 0x480) = 0.0f;
    *(s32*)(self + 0x90) = 0;
    *(s32*)(self + 0x7C8) = 1;
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0x730);
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0x3C0);
    s32 d = Experiment_GetGrade(NULL);
    if (d < 0) d = 0;
    else if (d > 3) d = 3;
    *(f32*)(self + 0x484) = 0.5f * lbl_803469A8[d];
    EnsureVoiceHandle();
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
}

// 0x80087144
// Scans the zone's flagged objects (flag 0x40 in the record): picks out the castle brazier bowl/wand and the
// symbol/ball sets (up to 0x96 / 0x19 of them), initialises each and links them to the bowl and wand.
void Brazier_FindZoneObjects(u8* p) {
    s32 nSymbols = 0;
    s32 nBadSymbols = 0;
    u8* symbolSlot = p;
    u8* badSlot = p;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
    s32 recOff = 0;
    s32 ptrOff = 0;
    for (s32 i = 0; i < total; i++) {
        zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        s32 nFirst = *(s32*)(zone + 0x94);
        u8* obj;
        u8* rec;
        if (i < nFirst) {
            obj = *(u8**)(*(u8**)(zone + 0x120) + ptrOff);
            rec = *(u8**)(zone + 0x8C) + recOff;
        } else {
            s32 j = i - nFirst;
            obj = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            rec = *(u8**)(zone + 0x90) + (j << 6);
        }
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != 0) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 hash = info ? *(u32*)(info + 0x8) : 0;
            if (hash == kHashCastleBowl) {
                *(u8**)(p + 0x350) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                info = *(u8**)(obj + 0x9C);
                *(u32*)(*(u8**)(p + 0x350) + 0xF0) = info ? *(u32*)(info + 0x8) : 0;
                *(u32*)(*(u8**)(p + 0x350) + 0xF4) = 0x016A38A5;
                BrazierBowl_Init(*(u8**)(p + 0x350));
            } else if (hash == kHashCastleWand) {
                *(u8**)(p + 0x354) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                info = *(u8**)(obj + 0x9C);
                *(u32*)(*(u8**)(p + 0x354) + 0xF0) = info ? *(u32*)(info + 0x8) : 0;
                *(u32*)(*(u8**)(p + 0x354) + 0xF4) = 0x016A38A5;
                BrazierWand_InitPresets(*(u8**)(p + 0x354));
            } else if (hash == kHashCastleGood || hash == kHashCastleEarth || hash == kHashCastleFire ||
                       hash == kHashCastleAir || hash == kHashCastleWater) {
                if (nSymbols < 0x96) {
                    *(u8**)(symbolSlot + 0xF8) = obj;
                    *(u32*)(obj + 0x15C) |= 0x400000;
                    info = *(u8**)(obj + 0x9C);
                    *(u32*)(*(u8**)(symbolSlot + 0xF8) + 0xF0) = info ? *(u32*)(info + 0x8) : 0;
                    *(u32*)(*(u8**)(symbolSlot + 0xF8) + 0xF4) = 0x016A38A5;
                    BrazierSymbol_ResetDisplay(*(u8**)(symbolSlot + 0xF8));
                    info = *(u8**)(obj + 0x9C);
                    BrazierSymbol_SetKind(*(u8**)(symbolSlot + 0xF8), info ? *(u32*)(info + 0x8) : 0);
                    symbolSlot += 4;
                    nSymbols++;
                }
            } else if (hash == kHashCastleBad) {
                if (nBadSymbols < 0x19) {
                    *(u8**)(badSlot + 0x94) = obj;
                    *(u32*)(obj + 0x15C) |= 0x400000;
                    info = *(u8**)(obj + 0x9C);
                    *(u32*)(*(u8**)(badSlot + 0x94) + 0xF0) = info ? *(u32*)(info + 0x8) : 0;
                    *(u32*)(*(u8**)(badSlot + 0x94) + 0xF4) = 0x016A38A5;
                    BrazierSymbol_ResetDisplay(*(u8**)(badSlot + 0x94));
                    info = *(u8**)(obj + 0x9C);
                    BrazierSymbol_SetKind(*(u8**)(badSlot + 0x94), info ? *(u32*)(info + 0x8) : 0);
                    badSlot += 4;
                    nBadSymbols++;
                }
            } else {
                ScopedLock lock;
                *(u32*)(obj + 0x15C) |= 0x400000;
                ScopedLockCtor(&lock);
                (*(VCallFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
            }
        }
        recOff += 0x40;
        ptrOff += 4;
    }
    BrazierWand_SetFlickTarget(*(u8**)(p + 0x354), *(u8**)(p + 0x368) + 8);
    for (s32 k = 0; k < 0x96; k++) {
        u8* sym = *(u8**)(p + 0xF8 + k * 4);
        if (sym != 0) {
            fn_8008D244(sym, *(u8**)(p + 0x354));
            fn_8008D24C(*(u8**)(p + 0xF8 + k * 4), *(u8**)(p + 0x350));
        }
    }
    for (s32 k = 0; k < 0x19; k++) {
        u8* sym = *(u8**)(p + 0x94 + k * 4);
        if (sym != 0) {
            fn_8008D244(sym, *(u8**)(p + 0x354));
            fn_8008D24C(*(u8**)(p + 0x94 + k * 4), *(u8**)(p + 0x350));
        }
    }
}

// 0x8008751C
// Finds the HUD child widgets: three progress bars (+0x7F0/+0x7F4/+0x7F8, each reset to 0..100
// with its own colour) and four plain children (+0x7FC..+0x808), then clears +0x7EC.
void Brazier_FindHudWidgets(u8* arg0) {
    u8* hud = (u8*)ExperimentHud_FindWidget();
    if (hud != NULL) {
        u8* w = (u8*)UIWidgetFindChild(hud, 0x57EFBC28u);
        *(u8**)(arg0 + 0x7F0) = w;
        if (w != NULL) {
            UISlider_SetMinValueImpl(w, lbl_805FD928);
            UISlider_SetMaxValueImpl(*(u8**)(arg0 + 0x7F0), lbl_805FD944);
            UISetProgress(*(u8**)(arg0 + 0x7F0), lbl_805FD928);
            u8* w2 = *(u8**)(arg0 + 0x7F0);
            *(f32*)(w2 + 0x80) = lbl_805FD928;
            *(f32*)(w2 + 0x84) = lbl_805FD948;
            *(f32*)(w2 + 0x88) = lbl_805FD934;
            *(f32*)(w2 + 0x8C) = lbl_805FD934;
            UISlider_SetEaseSpeed(*(u8**)(arg0 + 0x7F0), lbl_805FD94C);
        }
        w = (u8*)UIWidgetFindChild(hud, 0xCEE6ED92u);
        *(u8**)(arg0 + 0x7F4) = w;
        if (w != NULL) {
            UISlider_SetMinValueImpl(w, lbl_805FD928);
            UISlider_SetMaxValueImpl(*(u8**)(arg0 + 0x7F4), lbl_805FD944);
            UISetProgress(*(u8**)(arg0 + 0x7F4), lbl_805FD928);
            u8* w2 = *(u8**)(arg0 + 0x7F4);
            *(f32*)(w2 + 0x80) = lbl_805FD934;
            *(f32*)(w2 + 0x84) = lbl_805FD934;
            *(f32*)(w2 + 0x88) = lbl_805FD940;
            *(f32*)(w2 + 0x8C) = lbl_805FD934;
            UISlider_SetEaseSpeed(*(u8**)(arg0 + 0x7F4), lbl_805FD94C);
        }
        w = (u8*)UIWidgetFindChild(hud, 0xB9E1DD04u);
        *(u8**)(arg0 + 0x7F8) = w;
        if (w != NULL) {
            UISlider_SetMinValueImpl(w, lbl_805FD928);
            UISlider_SetMaxValueImpl(*(u8**)(arg0 + 0x7F8), lbl_805FD944);
            UISetProgress(*(u8**)(arg0 + 0x7F8), lbl_805FD928);
            u8* w2 = *(u8**)(arg0 + 0x7F8);
            *(f32*)(w2 + 0x80) = lbl_805FD950;
            *(f32*)(w2 + 0x84) = lbl_805FD934;
            *(f32*)(w2 + 0x88) = lbl_805FD950;
            *(f32*)(w2 + 0x8C) = lbl_805FD934;
            UISlider_SetEaseSpeed(*(u8**)(arg0 + 0x7F8), lbl_805FD94C);
        }
        *(void**)(arg0 + 0x7FC) = UIWidgetFindChild(hud, 0x62119E68u);
        *(void**)(arg0 + 0x800) = UIWidgetFindChild(hud, 0xFB18CFD2u);
        *(void**)(arg0 + 0x804) = UIWidgetFindChild(hud, 0x8C1FFF44u);
        UIWidgetFindChild(hud, 0xA30F7B81u);  // result unused
        *(void**)(arg0 + 0x808) = UIWidgetFindChild(hud, 0x08A85674u);
    }
    *(s32*)(arg0 + 0x7EC) = 0;
}

// 0x80087720
// Resets the castle object: frees the two handles, sends the eight castle events, clears the
// slot tables and counters, and registers the two sub-records with the list at MotionRecognizers_GetList.
void Brazier_Clear(u8* arg0) {
    s32 h = *(s32*)(arg0 + 0x350);
    if (h != 0) {
        fn_8008CAB8(h);
        *(s32*)(arg0 + 0x350) = 0;
    }
    if (*(u8**)(arg0 + 0x354) != NULL) {
        BrazierWand_Reset(*(u8**)(arg0 + 0x354));
        *(s32*)(arg0 + 0x354) = 0;
    }
    EventSendTo(gEventMgr, kHashCastleWaterBallA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleFireBallA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleGoodBallA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleBadSymbolA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleAirSymbolA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleEarthSymbolA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleBrazierBowlA, NULL, kEventArg, 0, 0);
    EventSendTo(gEventMgr, kHashCastleBrazierWandA, NULL, kEventArg, 0, 0);

    // Clears 0x94..0xF4, then three blocks of 0xF8..0x1B4 (stride 0xC0), then 0x338..0x34C.
    for (s32 off = 0x94; off <= 0xF4; off += 4) *(s32*)(arg0 + off) = 0;
    u8* blk = arg0;
    for (s32 i = 0; i < 3; i++) {
        for (s32 off = 0xF8; off <= 0x1B4; off += 4) *(s32*)(blk + off) = 0;
        blk += 0xC0;
    }
    for (s32 off = 0x338; off <= 0x34C; off += 4) *(s32*)(arg0 + off) = 0;

    for (s32 off = 0x358; off <= 0x37C; off += 4) *(s32*)(arg0 + off) = 0;
    for (s32 off = 0x380; off <= 0x3A8; off += 4) *(f32*)(arg0 + off) = lbl_805FD928;
    *(s32*)(arg0 + 0x3AC) = 0;
    *(s32*)(arg0 + 0x3B0) = 0;
    *(f32*)(arg0 + 0x3B4) = lbl_805FD928;
    *(s32*)(arg0 + 0x3B8) = 0;
    *(f32*)(arg0 + 0x3BC) = lbl_805FD928;
    *(f32*)(arg0 + 0x47C) = lbl_805FD93C;
    for (s32 off = 0x480; off <= 0x490; off += 4) *(f32*)(arg0 + off) = lbl_805FD928;
    for (s32 off = 0x494; off <= 0x4A4; off += 4) *(s32*)(arg0 + off) = 0;
    *(f32*)(arg0 + 0x4AC) = lbl_805FD928;
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x730);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x3C0);
    ResetVoiceHandle();
}
}

// 0x80087ADC
extern "C" void Brazier_StartMusic(void) {
    app_PlayMusic(0x82C91C02, lbl_805FD934);
}

extern "C" {
// 0x80087AEC
// Refreshes the record's state: sends an event, then updates with the truncated float at +0x47C
// and the comparison result against lbl_805FD954.
void Brazier_Reset(u8* arg0) {
    f32 f;
    s32 r;

    ExperimentBase_Reset(arg0);
    EventSendTo(gEventMgr, 0x016A38A5U, NULL, 0xCA90298EU, 0, 0);
    f = *(f32*)(arg0 + 0x47C);
    r = (s32)f;   // fctiw rounds to nearest; (s32) truncates. Verify if this matters.
    ExperimentHudSetCountdown(arg0, r, (s32)(f < lbl_805FD954));
    Brazier_FindHudWidgets(arg0);
}

// 0x80087B70
// Per-frame update: runs the base update, the sub-update at +0x354 when that flag is set, then the tail update.
void Brazier_UpdateHints(u8* arg0, f32 farg0) {
    ExperimentBase_UpdateHints(arg0, farg0);
    Brazier_UpdateHud(arg0, farg0);
    s32 flag = *(s32*)(arg0 + 0x354);
    if (flag != 0) {
        // The flag value is still in r3 when the original calls BrazierWand_UpdateOrientation.
        BrazierWand_UpdateOrientation((u8*)(uintptr_t)flag, farg0);
    }
    Brazier_UpdateWandAim(arg0, farg0);
}
}

// 0x80087BF8
extern "C" void Brazier_RefreshHud(u8* a3) {
    Brazier_FindHudWidgets(a3);
}

extern "C" {
// 0x80087BFC
// Per-frame update of the countdown at +0x47C: at 0.5s left stops the sound, at 0 signals the
// game flow (win/lose compared against the ray-scene difficulty table), eases the drift value
// at +0x484 toward its per-difficulty limit, then runs the sub-updates.
void Brazier_UpdateGame(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x47C) - dt;
    *(f32*)(arg0 + 0x47C) = t;
    *(f32*)(arg0 + 0x480) = *(f32*)(arg0 + 0x480) + dt;
    if (t <= 0.5f && *(s32*)(*(u8**)(arg0 + 0x354) + 0x35C) != 0) {
        BrazierWand_SetCanCollect(*(u8**)(arg0 + 0x354), 0);
        Brazier_ScoreSymbols(arg0);
    }
    if (*(f32*)(arg0 + 0x47C) <= 0.0f) {
        s32 r = Experiment_GetGrade(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        if ((*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) >= lbl_803469B8[r])
            GameFlowSignal(-0x39F737BE, 0, 0);
        else
            GameFlowSignal(0x117741C3, 0, 0);
    }
    if ((*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) <= 0.0f) GameFlowSignal(0x117741C3, 0, 0);
    if (*(f32*)(arg0 + 0x47C) > 10.0f || (*(VCallF*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) < 100.0f) {
        s32 r = Experiment_GetGrade(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        *(f32*)(arg0 + 0x484) = *(f32*)(arg0 + 0x484) - dt * lbl_80346A48[r];
        r = Experiment_GetGrade(0);
        if (r < 0) r = 0;
        else if (r > 3) r = 3;
        f32 lim = lbl_803469A8[r];
        f32 cur = *(f32*)(arg0 + 0x484);
        f32 res;
        if (lim > 0.0f) {
            if (cur < 0.0f) res = 0.0f;
            else res = (cur > lim) ? lim : cur;
        } else {
            if (cur < lim) res = lim;
            else res = (cur > 0.0f) ? 0.0f : cur;
        }
        *(f32*)(arg0 + 0x484) = res;
    }
    *(s32*)(arg0 + 0x90) = 0;
    Brazier_UpdateWandAim(arg0, dt);
    Brazier_UpdateSymbols(arg0, dt);
    Brazier_UpdateHud(arg0, dt);
    f32 left = *(f32*)(arg0 + 0x47C);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(left), left < 10.0f);
}

// 0x80087F34
// Calls Brazier_Clear with both arguments, then Brazier_Init on the first.
void Brazier_ResetGame(u8* arg0, u8* arg1) {
    Brazier_Clear(arg0);
    Brazier_Init(arg0);
}

// 0x80087F68
// Ray-scene distance ratio for the record at +0x484, as a percentage clamped to 0..100.
f32 Brazier_GetMeter(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    if (idx < 0) {
        idx = 0;
    } else if (idx > 3) {
        idx = 3;
    }
    f32 v = lbl_805FD944 * (*(f32*)(arg0 + 0x484) / lbl_803469A8[idx]);
    if (v < lbl_805FD928) {
        return lbl_805FD928;
    }
    if (v > lbl_805FD944) {
        return lbl_805FD944;
    }
    return v;
}

// 0x80088004
// Per-frame update of the target-selection mode: projects the stick offset to screen coordinates
// for the camera (+0x354), picks the on-screen target (list at +0x94) or a fallback target when
// the confirm button is held, sends the select / deselect events, then updates the target scale.
// The second argument (a float) is not used.
void Brazier_UpdateWandAim(u8* p, f32 dt) {
    f32 w = (f32)gScreenWidth;
    f32 h = (f32)gScreenHeight;
    f32 half = lbl_805FD940;
    f32 sy = *(f32*)(p + 0x474) * *(f32*)(p + 0x454);
    f32 sx = *(f32*)(p + 0x470) * *(f32*)(p + 0x450);
    f32 halfH = half * h;
    f32 halfW = half * w;
    f32 screenY = halfH + halfH * sy;
    f32 screenX = halfW + halfW * sx;
    u8* cam;
    s32 pressed;
    s32 hold;

    // The original also passes ten more float registers (leftovers); the callee takes only x, y.
    BrazierWand_SetScreenPoint(*(u8**)(p + 0x354), screenX, screenY);

    pressed = 0;
    hold = 0;
    if (*(s32*)(*(u8**)(p + 0x354) + 0x264) != 1) {
        s32 pad = *(s32*)(gScriptCtx + 0x38);
        if (PadButtonHeld(pad * 16 + 0x1089) != 0 || PadButtonHeld(pad * 16 + 0x108A) != 0) {
            pressed = 1;
        } else if (PadButtonHeld(pad * 16 + 0x103A) != 0) {
            pressed = 1;
        }
    }
    if (*(u8*)(p + 0x7C0) != 0) {
        f32 v = *(f32*)(p + 0x7C4);
        if (v > lbl_805FD928) {
            *(f32*)(p + 0x738) = v;
        }
    }
    if (*(u8*)(p + 0x7C0) != 0) {
        hold = 1;
    }
    if (pressed != 0) {
        u8* found;
        u8* fallback;
        s32 hit;
        EventSend(gEventMgr, *(u8**)(p + 0x354), NULL, 0xEA13A4E7u, 0, 0, 1, 0);
        found = NULL;
        fallback = NULL;
        hit = 0;
        {
            f32 sxy[2];
            sxy[0] = lbl_805FD928;
            sxy[1] = lbl_805FD928;
            for (s32 i = 0; i < 0x19; i++) {
                u8* e = *(u8**)(p + 0x94 + i * 4);
                if (e != NULL && *(s32*)(e + 0x264) != 1) {
                    u8* ep = *(u8**)(e + 0x4);
                    f32 pos[3];
                    pos[0] = *(f32*)(ep + 0x0);
                    pos[1] = *(f32*)(ep + 0x4);
                    pos[2] = *(f32*)(ep + 0x8);
                    ScreenNormToPixels(NULL, pos, &sxy[0], &sxy[1]);
                    if (BrazierWand_IsNearScreenPoint(*(u8**)(p + 0x354), (s32)sxy[0], (s32)sxy[1]) != 0) {
                        hit = 1;
                        found = *(u8**)(p + 0x94 + i * 4);
                        break;
                    }
                }
            }
        }
        if (hit != 0) {
            if (fn_8008D67C(found) != 0) {
                fn_8008C414(*(u8**)(p + 0x354), found);
                BrazierWand_ReleaseSymbols(*(u8**)(p + 0x354));
                *(f32*)(p + 0x484) = *(f32*)(p + 0x484) + lbl_805FD95C;
                // r3 here is the (ignored) result of BrazierWand_ReleaseSymbols.
                s32 idx = ClampTableIndex(Experiment_GetGrade(NULL));
                f32 zero = lbl_805FD928;
                f32 lim = lbl_803469A8[idx];
                f32 cur = *(f32*)(p + 0x484);
                f32 res;
                if (zero < lim) {
                    if (cur < zero) {
                        res = zero;
                    } else {
                        if (cur > lim) {
                            // keep lim
                        } else {
                            lim = cur;
                        }
                        res = lim;
                    }
                } else {
                    if (cur < lim) {
                        res = lim;
                    } else {
                        if (cur > zero) {
                            // keep zero
                        } else {
                            zero = cur;
                        }
                        res = zero;
                    }
                }
                *(f32*)(p + 0x484) = res;
                fn_800712B4();
                fn_8008D670(found);
                EventSend(gEventMgr, found, NULL, 0x94662077u, 0, 0, 1, 0);
                EventSend(gEventMgr, *(u8**)(p + 0x354), NULL, 0xA221B5ACu, 0, 0, 1, 0);
            }
        } else if (Brazier_FindSymbolAtWand(p, &fallback) != 0) {
            fn_8008C414(*(u8**)(p + 0x354), fallback);
            s32 cur = *(s32*)(*(u8**)(p + 0x354) + 0x370);
            if (cur != 0) {
                s32 other = *(s32*)(fallback + 0x268);
                if (other != 0 && cur != other) {
                    u8* popped = (u8*)(intptr_t)BrazierWand_PopSymbol(*(u8**)(p + 0x354)); // lint:ok (original returns a pointer; old def returns s32)
                    if (popped != NULL) {
                        EventSend(gEventMgr, popped, NULL, 0xEEC129BFu, 0, 0, 1, 0);
                    }
                }
            }
            fn_8008D670(fallback);
            EventSend(gEventMgr, fallback, NULL, 0x94662077u, 0, 0, 1, 0);
            EventSend(gEventMgr, *(u8**)(p + 0x354), NULL, 0xA221B5ACu, 0, 0, 1, 0);
        }
    } else {
        cam = *(u8**)(p + 0x354);
        if (*(s32*)(cam + 0x264) != 1 && *(s32*)(cam + 0x35C) != 0) {
            BrazierWand_DropSymbols(cam);
        }
    }
    if (pressed == 0) {
        EventSend(gEventMgr, *(u8**)(p + 0x354), NULL, 0x13161A1Eu, 0, 0, 1, 0);
    }
    if (hold != 0) {
        Brazier_ScoreSymbols(p);
    }
    FloatStoreClamped(p, (*(FloatVFn*)(*(u8**)(p + 0x4) + 0x64))(p) / lbl_805FD944);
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
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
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
    if (ExperimentHud_FindWidget() == NULL) return;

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

// 0x8008928C
// Scans 150 pointer slots at +0xF8 for entries of type 3, projects each one through
// ScreenNormToPixels and BrazierWand_IsNearScreenPoint, and keeps in *arg1 the candidate with the larger +8 value.
// Returns 1 when *arg1 is set.
s32 Brazier_FindSymbolAtWand(u8* arg0, u8** arg1) {
    if (arg1 == NULL) {
        return 0;
    }
    f32 spC = lbl_805FD928;
    f32 sp8 = lbl_805FD928;
    f32 pos[3];   // one block: ScreenNormToPixels reads the three floats through the pointer (loose locals need not be adjacent on the PC)
    for (s32 i = 0; i < 0x96; i++) {
        u8* temp3 = *(u8**)(arg0 + 0xF8 + i * 4);
        if (temp3 != NULL && *(s32*)(temp3 + 0x264) == 3) {
            u8* temp7 = *(u8**)(temp3 + 0x4);
            pos[0] = *(f32*)(temp7 + 0x0);
            pos[1] = *(f32*)(temp7 + 0x4);
            pos[2] = *(f32*)(temp7 + 0x8);
            ScreenNormToPixels(NULL, pos, &spC, &sp8);
            if (BrazierWand_IsNearScreenPoint(*(u8**)(arg0 + 0x354), (s32)spC, (s32)sp8) != 0) {
                u8* cur = *arg1;
                if (cur == NULL) {
                    *arg1 = temp3;
                } else {
                    f32 a = *(f32*)(*(u8**)(cur + 0x4) + 0x8);
                    f32 b = *(f32*)(*(u8**)(temp3 + 0x4) + 0x8);
                    if (a > b) {
                        *arg1 = temp3;
                    }
                }
            }
        }
    }
    return (*arg1 != NULL) ? 1 : 0;
}

// 0x800893C4
// Picks an aim-ray spark from the object's slot list (0x96 or 0x19 entries), sets its target,
// speed and direction, and sends it the spawn event. Returns 0 only when no ray is ready.
s32 Brazier_SpawnSymbol(u8* arg0, s32 arg1, s32 arg2) {
    s32 slot = Brazier_PickSpawnPoint(arg0);
    if (slot == -1) return 0;
    s32 sp10 = 0;
    s32 spC = 0;
    s32 sp8 = 1;
    f32 dir[3] = { 0.0f, 0.0f, 0.0f };   // 0x20..0x28
    if (arg1 == 0) Brazier_PickSymbolKind(arg0, &sp10, &spC, &sp8);
    if (arg1 == 1) {
        if (Brazier_IsKindBlocked(arg0, arg2) == 0) return 1;
        slot = 4;
        // Sweeping angle in degrees, bounces between 60 and 120.
        if (gBrazierSpawnSweepDirection == 1) *(f32*)(arg0 + 0x3bc) = *(f32*)(arg0 + 0x3bc) + 20.0f;
        else                   *(f32*)(arg0 + 0x3bc) = *(f32*)(arg0 + 0x3bc) - 20.0f;
        f32 ang = *(f32*)(arg0 + 0x3bc);
        if (ang < 60.0f) {
            *(f32*)(arg0 + 0x3bc) = 60.0f;
            gBrazierSpawnSweepDirection = 1;
        } else if (ang > 120.0f) {
            *(f32*)(arg0 + 0x3bc) = 120.0f;
            gBrazierSpawnSweepDirection = -1;
        }
        f32 c = 4.0f * cosf(1.5707964f * (0.011111111f * *(f32*)(arg0 + 0x3bc)));
        f32 s = 4.0f * sinf(1.5707964f * (0.011111111f * *(f32*)(arg0 + 0x3bc)));
        dir[0] = c;
        dir[2] = s;
        // Poll until a matching event comes up.
        s32 done = 0;
        do {
            Brazier_PickSymbolKind(arg0, &sp10, &spC, &sp8);
            if (sp10 == 0) {
                switch (spC) {
                case 2: case 3: case 4:
                    if (spC != arg2) done = 1;
                    break;
                default: break;
                }
            } else {
                switch (sp8) {
                case 1: case 2: done = 1; break;
                default: break;
                }
            }
        } while (done == 0);
        sp8 = 3;
    }

    f32 speed = 0.0f;
    f32 spread = 0.0f;
    if (arg1 == 0) {
        s32 i = AimTableIndex(sp10, spC);
        speed = lbl_803467D0[i];
        spread = lbl_8034680C[i];
    } else if (arg1 == 1) {
        speed = 0.5f + (0.5f * (2.3283064e-10f * (f32)RandomU32()));
    }
    if (arg1 == 0) {
        f32 t = 1.0f - (*(f32*)(arg0 + 0x47c) / 70.0f);
        speed += t * (lbl_803467E4[AimTableIndex(sp10, spC)] - lbl_803467D0[AimTableIndex(sp10, spC)]);
        spread += t * (lbl_80346820[AimTableIndex(sp10, spC)] - lbl_8034680C[AimTableIndex(sp10, spC)]);
    }

    s32 base = (sp10 == 0) ? 0xf8 : 0x94;
    s32 count = (sp10 == 0) ? 0x96 : 0x19;
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(arg0 + base + i * 4);
        if (e != NULL && *(s32*)(e + 0x264) == 1 && spC == *(s32*)(e + 0x268)) {
            fn_8008D25C(e, *(u8**)(arg0 + slot * 4 + 0x358) + 8);
            fn_8008D7B0(e, sp8);
            fn_8008D7B8(e, speed);
            fn_8008D7C0(e, spread);
            fn_8008D6A0(e, dir);
            fn_8008CE38(e);
            s32 r = Experiment_GetGrade(e);
            if (r < 0) r = 0;
            else if (r > 3) r = 3;
            fn_8008D294(e, r);
            EventSend(gEventMgr, e, NULL, 0xA3B1D107u, 0, 0, 1, 0);
            return 1;
        }
    }
    return 1;
}

// 0x80089B30
// Per-tick castle score update: adds the points for the current kill to the score, advances the
// three stage meters, fires the combo bonus when all stages are full and reports the score event.
void Brazier_ScoreSymbols(u8* p) {
    u8* t = *(u8**)(p + 0x354);
    if (*(s32*)(t + 0x264) == 1) return;
    s32 amt = *(s32*)(t + 0x35C);
    if (amt == 0) return;

    f32 d = Brazier_PointsForSymbols(0, amt, *(s32*)(t + 0x370));
    *(f32*)(p + 0x484) = *(f32*)(p + 0x484) + d;
    *(f32*)(p + 0x484) = ClampToLimit(*(f32*)(p + 0x484), lbl_803469A8[DiffIdx()]);
    *(f32*)(p + 0x4AC) = 2.0f;
    SysSprintf((char*)(p + 0x4B0), lbl_8035B7B8, amt, (double)d);
    SysSprintf((char*)(p + 0x530), lbl_805F89FC);
    fn_800712B8();
    BrazierBowl_OnSymbolsScored(*(u8**)(p + 0x350), amt);

    s32 stageDone = 0;
    switch (*(s32*)(*(u8**)(p + 0x354) + 0x370)) {
    case 2:
        stageDone = StageStep(p, amt, 0x488, lbl_803469C8, 0x494);
        break;
    case 3:
        stageDone = StageStep(p, amt, 0x48C, lbl_803469D8, 0x498);
        break;
    case 4:
        stageDone = StageStep(p, amt, 0x490, lbl_803469E8, 0x49C);
        break;
    default:
        break;
    }

    if (*(u8*)(p + 0x7E4) == 0) {
        if (*(f32*)(p + 0x488) >= lbl_803469C8[DiffIdx()] &&
            *(f32*)(p + 0x48C) >= lbl_803469D8[DiffIdx()] &&
            *(f32*)(p + 0x490) >= lbl_803469E8[DiffIdx()]) {
            // all three stages full: combo bonus
            *(u8*)(p + 0x7E4) = 1;
            s32 base = DiffIdx();
            f32 scaled = *(f32*)(p + 0x47C) * lbl_80346A18[DiffIdx()];
            *(f32*)(p + 0x4AC) = 5.0f;
            f32 bonus = lbl_80346A08[base] + scaled;
            SysSprintf((char*)(p + 0x4B0), lbl_8035B7B8 + 0x44, (double)bonus);
            *(f32*)(p + 0x484) = *(f32*)(p + 0x484) + bonus;
            *(f32*)(p + 0x484) = ClampToLimit(*(f32*)(p + 0x484), lbl_803469A8[DiffIdx()]);
            *(f32*)(p + 0x488) = 0.0f;
            *(f32*)(p + 0x48C) = 0.0f;
            *(f32*)(p + 0x490) = 0.0f;
            *(u8*)(p + 0x7E4) = 0;
            *(f32*)(p + 0x7E8) = 0.12f;
            *(s32*)(p + 0x7EC) = 5;
            *(s32*)(p + 0x4A0) = *(s32*)(p + 0x4A0) + 1;
            PlaySound(kHashCombo, 0, 0, 0, 0, 0);
        } else if (stageDone != 0) {
            PlaySound(kHashStage, 0, 0, 0, 0, 0);
        }
    }

    EventSend(gEventMgr, *(void**)(p + 0x354), 0, kEventScore, 0, 0, 1, 0);
}

// 0x8008A58C
// Picks one of the ten flagged slots at +0x380 at random (clearing it), or runs the 0x3B8 counter
// when +0x90 == 1. Returns the picked index, or -1.
s32 Brazier_PickSpawnPoint(u8* arg0) {
    if (*(s32*)(arg0 + 0x90) == 1) {
        if (lbl_805F8A00 == 1) {
            s32 v = *(s32*)(arg0 + 0x3B8) + 1;
            *(s32*)(arg0 + 0x3B8) = v;
            if (v >= 9) lbl_805F8A00 = -1;
        } else {
            s32 v = *(s32*)(arg0 + 0x3B8) - 1;
            *(s32*)(arg0 + 0x3B8) = v;
            if (v <= 0) lbl_805F8A00 = 1;
        }
        return *(s32*)(arg0 + 0x3B8);
    }
    s32 count = 0;
    for (s32 i = 0; i < 10; i++) {
        if (*(f32*)(arg0 + 0x380 + i * 4) >= lbl_805FD928) count++;
    }
    if (count == 0) return -1;
    s32 pick = (s32)(RandomU32() % (u32)count);
    for (s32 i = 0; i < 10; i++) {
        f32* slot = (f32*)(arg0 + 0x380 + i * 4);
        if (*slot >= lbl_805FD928) {
            if (pick == 0) {
                *slot = lbl_805FD928;
                return i;
            }
            pick--;
        }
    }
    return -1;
}

// 0x8008A768
// Weighted random pick: rolls a number below the sum of seven table weights (each indexed by a
// ray-scene result clamped to 0..3), then walks the cumulative weights to choose which of the
// outcomes (*a, *b) = (0,0..4) or (*a, *c) = (1,1..2) to report.
void Brazier_PickSymbolKind(u8* p, s32* a, s32* b, s32* c) {
    // Experiment_GetGrade ignores its argument; later calls get the previous result in r3 (leftover).
    s32 i0 = ClampTableIndex(Experiment_GetGrade(p));
    s32 i1 = ClampTableIndex(Experiment_GetGrade(NULL));
    s32 i2 = ClampTableIndex(Experiment_GetGrade(NULL));
    s32 i3 = ClampTableIndex(Experiment_GetGrade(NULL));
    s32 i4 = ClampTableIndex(Experiment_GetGrade(NULL));
    s32 i5 = ClampTableIndex(Experiment_GetGrade(NULL));
    s32 i6 = ClampTableIndex(Experiment_GetGrade(NULL));
    u32 roll = RandomU32();
    u32 total = lbl_80346928[i2] + (lbl_80346948[i0] + lbl_80346938[i1]) +
                (lbl_80346918[i3] + lbl_80346908[i4] + (lbl_803468E8[i5] + lbl_803468F8[i6]));
    s32 r = (s32)(roll % total);

    if (r < lbl_803468E8[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 0;
        *b = 0;
        return;
    }
    r -= lbl_803468E8[ClampTableIndex(Experiment_GetGrade(NULL))];
    if (r < lbl_803468F8[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 0;
        *b = 1;
        return;
    }
    r -= lbl_803468F8[ClampTableIndex(Experiment_GetGrade(NULL))];
    if (r < lbl_80346908[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 0;
        *b = 2;
        return;
    }
    r -= lbl_80346908[ClampTableIndex(Experiment_GetGrade(NULL))];
    if (r < lbl_80346918[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 0;
        *b = 3;
        return;
    }
    r -= lbl_80346918[ClampTableIndex(Experiment_GetGrade(NULL))];
    if (r < lbl_80346928[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 0;
        *b = 4;
        return;
    }
    r -= lbl_80346928[ClampTableIndex(Experiment_GetGrade(NULL))];
    if (r < lbl_80346938[ClampTableIndex(Experiment_GetGrade(NULL))]) {
        *a = 1;
        *c = 1;
        return;
    }
    *a = 1;
    *c = 2;
}

// 0x8008AC08
// Arithmetic series sum of (b + a*i) for i in [0,n) with (a,b) picked by mode (2,3: 2.5/0.3; 4: 2.5/0.1).
// r3 is unused by the function. n == 1 returns a fixed constant. The asm's type-2/3 series branches are
// unreachable (type is only ever 0 or 1).
f32 Brazier_PointsForSymbols(s32 unused, s32 n, s32 mode) {
    f32 a = lbl_805FD928;
    f32 b = lbl_805FD928;
    f32 sum = lbl_805FD928;
    s32 type = 0;
    if (mode == 2) {
        a = lbl_805FD9A8;
        type = 1;
        b = lbl_805FD9AC;
    } else if (mode == 3) {
        a = lbl_805FD9A8;
        type = 1;
        b = lbl_805FD9AC;
    } else if (mode == 4) {
        a = lbl_805FD9A8;
        type = 1;
        b = lbl_805FD950;
    }
    if (type == 1) {
        sum = b;
        for (s32 i = 1; i < n; i++) {
            sum += b + a * (f32)i;
        }
    }
    if (n == 1) sum = lbl_805FD948;
    return sum;
}

// 0x8008B264
// Checks the ray-scene chain of up to five hits against the flag tables; returns 1 if blocked.
s32 Brazier_IsKindBlocked(u8* arg0, s32 arg1) {
    s32 c0 = ClampIdx3(Experiment_GetGrade(arg0));
    if (lbl_80346908[c0] > 0 && arg1 != 2) return 1;
    s32 c1 = ClampIdx3(Experiment_GetGrade((void*)(uintptr_t)c0));
    if (lbl_80346918[c1] > 0 && arg1 != 3) return 1;
    s32 c2 = ClampIdx3(Experiment_GetGrade((void*)(uintptr_t)c1));
    if (lbl_80346928[c2] > 0 && arg1 != 4) return 1;
    s32 c3 = ClampIdx3(Experiment_GetGrade((void*)(uintptr_t)Experiment_GetGrade((void*)(uintptr_t)c2)));
    if (lbl_80346938[c3] > 0) return 1;
    s32 c4 = ClampIdx3(Experiment_GetGrade((void*)(uintptr_t)c3));
    return lbl_80346948[c4] > 0;
}

// 0x8008B7C0
// Deleting destructor: sets its vtable and resets the state fields, then base dtor GameEntity_Delete
// and frees if del > 0.
u8* BrazierWand_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(s32*)(arg0 + 0x370) = 0;
        *(void**)arg0 = gEntityBrazierWandVtable;
        *(s32*)(arg0 + 0x264) = -1;
        *(s32*)(arg0 + 0x374) = 0;
        *(s32*)(arg0 + 0x35C) = 0;
        *(s32*)(arg0 + 0x360) = -1;
        *(s32*)(arg0 + 0x36C) = -1;
        *(s32*)(arg0 + 0x4CC) = 0;
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8008B850
// Sets up the nine preset Euler orientations (+0x454) and their quaternions (+0x37C), and resets
// the blend state.
void BrazierWand_InitPresets(u8* arg0) {
    static const f32 kEuler[27] = {
        -0.33333334f, 0.0f,  0.7777778f,
        -0.22222222f, 0.0f,  0.0f,
        -0.33333334f, 0.0f, -0.7777778f,
        -0.8888889f,  0.0f,  0.8888889f,
        -0.8888889f,  0.0f,  0.0f,
        -0.8888889f,  0.0f, -0.8888889f,
        -0.6666667f,  0.0f,  0.5f,
        -0.6666667f,  0.0f,  0.0f,
        -0.6666667f,  0.0f, -0.5f,
    };
    for (s32 i = 0; i < 9; i++) {
        f32* e = (f32*)(arg0 + 0x454 + i * 12);
        e[0] = kEuler[i * 3];
        e[1] = kEuler[i * 3 + 1];
        e[2] = kEuler[i * 3 + 2];
    }
    for (s32 i = 0; i < 9; i++) {
        EulerToQuat((Quat*)(arg0 + 0x37C + i * 0x18), (const Vec3*)(arg0 + 0x454 + i * 12));
    }
    *(s32*)(arg0 + 0x264) = 0;
    *(u8*)(arg0 + 0x290) = 0;
    *(f32*)(arg0 + 0x8) = 1.0f;
    *(f32*)(arg0 + 0xC) = 1.0f;
    *(f32*)(arg0 + 0x10) = 1.0f;
    *(u8*)(arg0 + 0x268) = 1;
}
}

// 0x8008B9EC
extern "C" void BrazierWand_Reset(u8* a3) {
    *(s32*)(a3 + 0x264) = -1;
    *(u32*)(a3 + 0x370) = 0;
    *(u32*)(a3 + 0x374) = 0;
    *(u32*)(a3 + 0x35C) = 0;
    *(s32*)(a3 + 0x360) = -1;
    *(s32*)(a3 + 0x36C) = -1;
    *(u32*)(a3 + 0x4CC) = 0;
}

extern "C" {
// 0x8008BA80
// Blends the preset orientations: weights the four nearest of the nine presets to the point
// (+0x364, +0x368) by inverse distance, slerps them into the quaternion at +0x280, advances the
// time at +0x27C and pushes the result to the node.
void BrazierWand_UpdateOrientation(u8* arg0, f32 dt) {
    f32 w[4]   = { -1.0f, -1.0f, -1.0f, -1.0f };   // squared distances of the chosen presets
    s32 idx[4] = { -1, -1, -1, -1 };               // preset index per slot
    f32 inv[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    f32 sum = 0.0f;
    s32 iMax = -1;   // slot holding the largest distance (next to replace), -1 = unknown
    s32 iMin = 0;    // slot holding the smallest distance

    for (s32 i = 0; i < 9; i++) {
        u8* e = arg0 + i * 0x18;
        f32 fy = (f32)*(s32*)(arg0 + 0x368) - *(f32*)(e + 0x390);
        f32 fx = (f32)*(s32*)(arg0 + 0x364) - *(f32*)(e + 0x38C);
        f32 fz = 0.0f;
        f32 d = (fz * fz) + ((fx * fx) + (fy * fy));
        if (i < 4 && w[i] < 0.0f) {
            sum += d;
            w[i] = d;
            idx[i] = i;
        } else {
            if (iMax == -1) {
                iMax = 0;
                iMin = 0;
                for (s32 k = 0; k < 4; k++) {
                    if (w[k] < w[iMin]) iMin = k;
                    if (w[k] > w[iMax]) iMax = k;
                }
            }
            if (iMax >= 0) {
                f32 old = w[iMax];
                if (d < old) {
                    w[iMax] = d;
                    sum = (sum - old) + d;
                    idx[iMax] = i;
                    if (d < w[iMin]) iMin = iMax;
                    iMax = -1;
                }
            }
        }
    }

    f32 acc = 0.0f;
    BOOL blend = TRUE;
    *(f32*)(arg0 + 0x280) = 0.0f;
    *(f32*)(arg0 + 0x284) = 0.0f;
    *(f32*)(arg0 + 0x288) = 0.0f;
    *(f32*)(arg0 + 0x28C) = 1.0f;
    for (s32 j = 0; j < 4; j++) {
        if (w[j] > 0.0f) {
            f32 t = w[j] / sum;
            if (t < 0.0f) t = 0.0f;
            else if (t > 1.0f) t = 1.0f;
            f32 r = 1.0f / t;
            acc += r;
            inv[j] = r;
        } else {
            // Exact hit: take that preset directly.
            blend = FALSE;
            u8* q = arg0 + idx[j] * 0x18;
            *(f32*)(arg0 + 0x280) = *(f32*)(q + 0x37C);
            *(f32*)(arg0 + 0x284) = *(f32*)(q + 0x380);
            *(f32*)(arg0 + 0x288) = *(f32*)(q + 0x384);
            *(f32*)(arg0 + 0x28C) = *(f32*)(q + 0x388);
            break;
        }
    }
    if (blend) {
        for (s32 k = 0; k < 4; k++) {
            f32 out[4];
            fn_80145F9C(out, (f32*)(arg0 + 0x280), (f32*)(arg0 + idx[k] * 0x18 + 0x37C), inv[k] / acc);
            *(f32*)(arg0 + 0x280) = out[0];
            *(f32*)(arg0 + 0x284) = out[1];
            *(f32*)(arg0 + 0x288) = out[2];
            *(f32*)(arg0 + 0x28C) = out[3];
        }
    }

    *(f32*)(arg0 + 0x27C) = *(f32*)(arg0 + 0x27C) + dt;
    *(f32*)(arg0 + 0x26C) = *(f32*)(arg0 + 0x280);
    *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x284);
    *(f32*)(arg0 + 0x274) = *(f32*)(arg0 + 0x288);
    *(f32*)(arg0 + 0x278) = *(f32*)(arg0 + 0x28C);
    f32 axis[4];
    Quat_GetMatrixAxis(axis, arg0 + 0x280);
    fn_80146180(arg0 + 0x26C, (const Vec3*)axis, 4.0f * *(f32*)(arg0 + 0x27C));

    u8* node = *(u8**)(arg0 + 0x4);
    *(f32*)(node + 0xC)  = *(f32*)(arg0 + 0x280);
    *(f32*)(node + 0x10) = *(f32*)(arg0 + 0x284);
    *(f32*)(node + 0x14) = *(f32*)(arg0 + 0x288);
    *(f32*)(node + 0x18) = *(f32*)(arg0 + 0x28C);
    NodeMarkDirty(arg0);
}
}

// 0x8008BEE8
// True when the state at +0x35C is 0x32.
extern "C" s32 BrazierWand_IsFull(u8* a3) {
    return *(s32*)(a3 + 0x35C) == 0x32;
}

extern "C" {
// 0x8008BF04
// Adds the monster arg1 to the party list (up to 50 entries at +0x294, count at +0x35C):
// rescales the existing entries' slots, appends arg1 and returns 1; 0 if full or invalid.
s32 BrazierWand_AddSymbol(u8* arg0, u8* arg1) {
    if (*(s32*)(arg0 + 0x35C) == 0x32 || arg1 == NULL || *(u8*)(arg0 + 0x268) == 0) return 0;
    s32 v = *(s32*)(arg1 + 0x268);
    if (v != 0) {
        *(s32*)(arg0 + 0x370) = v;
        if (*(s32*)(arg0 + 0x35C) > 0) *(s32*)(arg0 + 0x374) = v;
    }
    s32 cnt = *(s32*)(arg0 + 0x35C);
    f32 base = 0.4f + 0.15f * (f32)(cnt - 1);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x35C); i++)
        BrazierSymbol_SetOrbit(*(u8**)(arg0 + 0x294 + i * 4), base,
                    (4.0f * (f32)(i + 1)) / (f32)(*(s32*)(arg0 + 0x35C) + 1));
    fn_8008E5E0(arg1, 1);
    *(u8**)(arg0 + 0x294 + *(s32*)(arg0 + 0x35C) * 4) = arg1;
    BrazierSymbol_StartOrbiting(*(u8**)(arg0 + 0x294 + *(s32*)(arg0 + 0x35C) * 4), arg0, base, 4.0f);
    *(s32*)(arg0 + 0x35C) += 1;
    return 1;
}

// 0x8008C0B4
// Pops the last entry off the 4-byte list at +0x294 (count at +0x35C); when the list
// empties, moves the value at +0x370 into +0x374 and clears it.
s32 BrazierWand_PopSymbol(u8* arg0) {
    s32 count;
    u8* slot;
    s32 value;

    count = *(s32*)(arg0 + 0x35C);
    if (count <= 0) {
        return 0;
    }
    count -= 1;
    *(s32*)(arg0 + 0x35C) = count;
    slot = arg0 + count * 4;
    value = *(s32*)(slot + 0x294);
    *(s32*)(slot + 0x294) = 0;
    if (*(s32*)(arg0 + 0x35C) == 0) {
        *(s32*)(arg0 + 0x374) = *(s32*)(arg0 + 0x370);
        *(s32*)(arg0 + 0x370) = 0;
    }
    return value;
}

// 0x8008C148
// Stores two float args (as ints) at +0x364/+0x368 and forwards them to BrazierWand_PlaceAtScreenPoint.
s32 BrazierWand_SetScreenPoint(u8* arg0, f32 farg0, f32 farg1) {
    s32 x = (s32)farg0;
    s32 y = (s32)farg1;
    *(s32*)(arg0 + 0x364) = x;
    *(s32*)(arg0 + 0x368) = y;
    // r4 carries the 0x43300000 float-convert high word left over from the conversion.
    BrazierWand_PlaceAtScreenPoint(arg0, (f32)x, (f32)y);
    return 1;
}

// 0x8008C1BC
// Returns 1 when both (arg1, arg2) are within 0x1F of the stored point at +0x364 / +0x368.
s32 BrazierWand_IsNearScreenPoint(u8* arg0, s32 arg1, s32 arg2) {
    s32 dx;
    s32 dy;

    dx = arg1 - *(s32*)(arg0 + 0x364);
    if (dx < 0) {
        dx = -dx;
    }
    if (dx < 0x20) {
        dy = arg2 - *(s32*)(arg0 + 0x368);
        if (dy < 0) {
            dy = -dy;
        }
        if (dy < 0x20) {
            return 1;
        }
    }
    return 0;
}

// Ends a 3-stage sequence: each object in the table at +0x294 gets an event and a flag, then
// the state fields are cleared. Returns the element count it had on entry.
// 0x8008C204
s32 BrazierWand_FlickSymbols(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0x35C);
    u8* slot = arg0;
    s32 i = 0;
    s32 mode = 0;
    while (i < *(s32*)(arg0 + 0x35C)) {
        u8* obj = *(u8**)(slot + 0x294);
        fn_8008E878(obj, mode);
        BrazierSymbol_SetFlickTarget(obj, arg0 + 0x4C0);
        fn_8008D698(obj, (i & 1) ? 0 : 1);
        EventSend(gEventMgr, obj, NULL, 0xA97843C1u, 0, 0, 1, 0);
        mode += 2;
        slot += 4;
        i += 1;
    }
    *(s32*)(arg0 + 0x264) = 1;
    *(s32*)(arg0 + 0x35C) = 0;
    *(s32*)(arg0 + 0x370) = 0;
    *(s32*)(arg0 + 0x374) = 0;
    return count;
}

// 0x8008C2EC
// Sends event 0xEEC129BF to each target in the list at +0x294 (count at +0x35C), then clears the list state.
s32 BrazierWand_ReleaseSymbols(u8* p) {
    s32 count;
    s32 i;

    count = *(s32*)(p + 0x35C);
    i = 0;
    while (i < *(s32*)(p + 0x35C)) {
        EventSend(gEventMgr, *(u8**)(p + 0x294 + i * 4), NULL, 0xEEC129BFU, 0, 0, 1, 0);
        i += 1;
    }
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x35C) = 0;
    *(s32*)(p + 0x370) = 0;
    *(s32*)(p + 0x374) = 0;
    return count;
}

// 0x8008C380
// Same as BrazierWand_ReleaseSymbols but sends event 0x13161A1E.
s32 BrazierWand_DropSymbols(u8* p) {
    s32 count;
    s32 i;

    count = *(s32*)(p + 0x35C);
    i = 0;
    while (i < *(s32*)(p + 0x35C)) {
        EventSend(gEventMgr, *(u8**)(p + 0x294 + i * 4), NULL, 0x13161A1EU, 0, 0, 1, 0);
        i += 1;
    }
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x35C) = 0;
    *(s32*)(p + 0x370) = 0;
    *(s32*)(p + 0x374) = 0;
    return count;
}

// 0x8008C41C
// Aims the camera pick at screen point (x, y) (clamped inside a 5% / 20% margin): re-reads the
// camera matrix, bilinearly blends the two sets of four corner rays of the current camera at that
// point, and places the object's position where the blended near/far segment crosses y = 0.
void BrazierWand_PlaceAtScreenPoint(u8* p, f32 x, f32 y) {
    f32 w = (f32)gScreenWidth;
    f32 h = (f32)gScreenHeight;
    f32 xmin = (lbl_805FD9B8 * (f32)gScreenWidth) / lbl_805FD9BC;
    f32 ymin = (lbl_805FD9B8 * (f32)gScreenHeight) / lbl_805FD9BC;
    f32 xmax = w - (lbl_805FD9B8 * (f32)gScreenWidth) / lbl_805FD9BC;
    f32 ymax = h - (lbl_805FD9C0 * (f32)gScreenHeight) / lbl_805FD9BC;
    f32 mtx[3][4];
    u8* gcam;

    if (x < xmin) {
        x = xmin;
    } else if (x > xmax) {
        x = xmax;
    }
    if (y < ymin) {
        y = ymin;
    } else if (y > ymax) {
        y = ymax;
    }
    {
        u8* obj = *(u8**)(gScriptCtx + 0x4);
        (*(MtxVFn*)(*(u8**)obj + 0x38))(obj, mtx);
    }
    CameraSetMatrix(gCamera, mtx);
    UIView_BeginFrame(gScriptCtx);

    gcam = (u8*)gCurrentCamera;
    if (gcam != NULL) {
        f32 u = x / (f32)gScreenWidth;
        f32 v = lbl_805FD9B4 - y / (f32)gScreenHeight;
        f32 nu = lbl_805FD9B4 - u;
        f32 w00 = u * v;
        f32 w10 = nu * v;
        f32 nv = lbl_805FD9B4 - v;
        f32 w01 = u * nv;
        f32 w11 = nu * nv;

        // Near corner: blend of the four corner points at +0x120.. .
        f32 d0 = *(f32*)(gcam + 0x12C) * w00;
        f32 a0 = *(f32*)(gcam + 0x120) * w10;
        f32 d1 = *(f32*)(gcam + 0x130) * w00;
        f32 a1 = *(f32*)(gcam + 0x124) * w10;
        f32 g0 = *(f32*)(gcam + 0x138) * w01;
        f32 a2 = *(f32*)(gcam + 0x128) * w10;
        f32 d2 = *(f32*)(gcam + 0x134) * w00;
        f32 j0 = *(f32*)(gcam + 0x144) * w11;
        f32 j1 = *(f32*)(gcam + 0x148) * w11;
        f32 j2 = *(f32*)(gcam + 0x14C) * w11;
        f32 g1 = *(f32*)(gcam + 0x13C) * w01;
        f32 g2 = *(f32*)(gcam + 0x140) * w01;
        f32 nx = (d0 + a0) + g0 + j0;
        f32 ny = (d1 + a1) + g1 + j1;
        f32 nz = (d2 + a2) + g2 + j2;

        // Far corner: blend of the four corner points at +0x150.. .
        f32 p2 = *(f32*)(gcam + 0x15C) * w00;
        f32 m0 = *(f32*)(gcam + 0x150) * w10;
        f32 m1 = *(f32*)(gcam + 0x154) * w10;
        f32 q1 = *(f32*)(gcam + 0x160) * w00;
        f32 m2 = *(f32*)(gcam + 0x158) * w10;
        f32 s0 = *(f32*)(gcam + 0x168) * w01;
        f32 r1 = *(f32*)(gcam + 0x164) * w00;
        f32 s1 = *(f32*)(gcam + 0x16C) * w01;
        f32 s2 = *(f32*)(gcam + 0x170) * w01;
        f32 v1 = *(f32*)(gcam + 0x174) * w11;
        f32 v2 = *(f32*)(gcam + 0x178) * w11;
        f32 v3 = *(f32*)(gcam + 0x17C) * w11;
        f32 fx = ((p2 + m0) + s0) + v1;
        f32 fy = ((q1 + m1) + s1) + v2;
        f32 fz = ((r1 + m2) + s2) + v3;

        f32 ay = fabsf(ny);
        f32 by = fabsf(fy);
        f32 dx = fx - nx;
        f32 dy = fy - ny;
        f32 dz = fz - nz;
        f32 t = ay / (ay + by);
        u8* pos = *(u8**)(p + 0x4);
        *(f32*)(pos + 0x0) = nx + dx * t;
        *(f32*)(pos + 0x4) = ny + dy * t;
        *(f32*)(pos + 0x8) = nz + dz * t;
        pos = *(u8**)(p + 0x4);
        *(u32*)(pos + 0x20) = *(u32*)(pos + 0x20) | 0x8000;
        pos = *(u8**)(p + 0x4);
        *(u32*)(pos + 0x20) = *(u32*)(pos + 0x20) | 0x10000000;
        pos = *(u8**)(p + 0x4);
        *(u32*)(pos + 0x20) = *(u32*)(pos + 0x20) | 0x4000;
        pos = *(u8**)(p + 0x4);
        *(u32*)(pos + 0x20) = *(u32*)(pos + 0x20) | 0x10000000;
    }
}
}

extern "C" {
void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                  // 0x800690D4 (base ctor)

u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  Brazier_Init(u8* self);                                          // 0x80086F84

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                                      // 0x801F61AC

u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                     // 0x801F9544

void GameFlowSignal(s32 id, s32 arg1, s32 arg2);            // 0x8000C7F4
}

extern "C" s32 BrazierWand_FlickSymbols(u8*);

extern "C" s32 BrazierWand_AddSymbol(u8*, u8*);

extern "C" void BrazierSymbol_UpdateRising(u8*, f32);

extern "C" void BrazierSymbol_UpdateOrbiting(u8*, f32);

extern "C" void BrazierSymbol_UpdateMovingBack(u8*, f32);

extern "C" {
// 0x80086BE8
// Constructor for an experiment object (vtable gBrazierExperimentVtable): base setup, two controller-bound
// sub-objects (+0x3C0, +0x730), a large zeroed state block (+0x94..+0x34F), default 320x240 / 1.0
// and 0.05 float fields, then the follow-up init.
u8* Brazier_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 8);
    *(s32*)(arg0 + 0x90) = 0;
    *(void**)(arg0 + 0x4) = (void*)gBrazierExperimentVtable;
    *(s32*)(arg0 + 0x350) = 0;
    *(s32*)(arg0 + 0x354) = 0;
    *(f32*)(arg0 + 0x3A8) = 0.0f;
    *(s32*)(arg0 + 0x3AC) = 0;
    *(s32*)(arg0 + 0x3B0) = 0;
    *(f32*)(arg0 + 0x3B4) = 0.0f;
    *(s32*)(arg0 + 0x3B8) = 0;
    *(f32*)(arg0 + 0x3BC) = 0.0f;
    ScreenspacePositionDetector_Construct(arg0 + 0x3C0, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x494) = 0;
    *(f32*)(arg0 + 0x484) = 0.0f;
    *(f32*)(arg0 + 0x488) = 0.0f;
    *(f32*)(arg0 + 0x48C) = 0.0f;
    *(f32*)(arg0 + 0x490) = 0.0f;
    *(s32*)(arg0 + 0x498) = 0;
    *(s32*)(arg0 + 0x49C) = 0;
    *(s32*)(arg0 + 0x4A0) = 0;
    *(s32*)(arg0 + 0x4A4) = 0;
    *(s32*)(arg0 + 0x4A8) = 5;
    *(f32*)(arg0 + 0x4AC) = 0.0f;
    SpikeRecognizer_Construct(arg0 + 0x730, *(s32*)(gScriptCtx + 0x38));
    *(u8*)(arg0 + 0x7E4) = 0;
    *(f32*)(arg0 + 0x7E8) = 0.0f;
    *(s32*)(arg0 + 0x7EC) = 0;
    for (s32 o = 0x80C; o <= 0x828; o += 4) *(s32*)(arg0 + o) = 0;
    *(f32*)(arg0 + 0x82C) = 320.0f;
    *(f32*)(arg0 + 0x830) = 240.0f;
    *(f32*)(arg0 + 0x834) = 1.0f;
    for (s32 o = 0x94; o < 0x350; o += 4) *(s32*)(arg0 + o) = 0;
    for (s32 o = 0; o < 10; o++) {
        *(s32*)(arg0 + 0x358 + o * 4) = 0;
        *(f32*)(arg0 + 0x380 + o * 4) = 0.05f;
    }
    Brazier_Init(arg0);
    fn_80075264(arg0, 0x378);
    *(s32*)(arg0 + 0x8) = 0x29D;
    *(s32*)(arg0 + 0xC) = 0x29E;
    *(u32*)(arg0 + 0x30) = 0xF0A517D5u;
    *(u32*)(arg0 + 0x34) = 0x69AC466Fu;
    return arg0;
}
}

// 0x80087BD4
extern "C" void Brazier_OnIntroExit(void) {
    EventSendTo(gEventMgr, 0x016A38A5, (void*)0, 0xF15918A6, 0, 0);
}

// 0x80087EAC
extern "C" void Brazier_BeginSuccess(u8* a3) {
    f32 t0 = lbl_805FD928;
    *(f32*)(a3 + 0x8c) = t0;
}

extern "C" {
// 0x80087EB8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FD934, signals the game flow.
void Brazier_UpdateSuccess(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FD934) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}
}

// 0x80087EF0
extern "C" void Brazier_BeginFailure(u8* a3) {
    f32 t0 = lbl_805FD928;
    *(f32*)(a3 + 0x8c) = t0;
}

extern "C" {
// 0x80087EFC
// Adds dt to the timer at +0x8c; when it reaches lbl_805FD940, signals the game flow.
void Brazier_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FD940) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}
}

// 0x80087FF4
extern "C" f32 Brazier_GetScore(u8* a3) {
    return *(f32*)(a3 + 0x484);
}

extern "C" {
// 0x8008B430
// Constructor: base ctor, vtable, then the 3x3 grid of slot positions (screen layout with 5% side
// margins, 5% top and 20% bottom) and their orientation quats from nine Euler triples.
u8* BrazierWand_Construct(u8* arg0, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(arg0, a, params, b);
    *(void**)arg0 = gEntityBrazierWandVtable;
    *(s32*)(arg0 + 0x264) = -1;
    *(u8*)(arg0 + 0x268) = 1;
    *(f32*)(arg0 + 0x26C) = 0.0f;
    *(f32*)(arg0 + 0x270) = 0.0f;
    *(f32*)(arg0 + 0x274) = 0.0f;
    *(f32*)(arg0 + 0x278) = 1.0f;
    *(f32*)(arg0 + 0x27C) = 0.0f;
    *(f32*)(arg0 + 0x280) = 0.0f;
    *(f32*)(arg0 + 0x284) = 0.0f;
    *(f32*)(arg0 + 0x288) = 0.0f;
    *(f32*)(arg0 + 0x28C) = 1.0f;
    *(u8*)(arg0 + 0x290) = 0;
    *(s32*)(arg0 + 0x35C) = 0;
    *(s32*)(arg0 + 0x360) = -1;
    *(s32*)(arg0 + 0x364) = 0;
    *(s32*)(arg0 + 0x368) = 0;
    *(s32*)(arg0 + 0x36C) = -1;
    *(s32*)(arg0 + 0x370) = 0;
    *(s32*)(arg0 + 0x374) = 0;
    *(s32*)(arg0 + 0x378) = 0;
    *(s32*)(arg0 + 0x4CC) = 0;

    f32 W = (f32)gScreenWidth;
    f32 H = (f32)gScreenHeight;
    f32 L = (5.0f * W) / 100.0f;
    f32 R = (5.0f * W) / 100.0f;
    f32 T = (5.0f * H) / 100.0f;
    f32 B = (20.0f * H) / 100.0f;
    f32 cw = ((W - L) - R) / 3.0f;
    f32 ch = ((H - T) - B) / 3.0f;
    f32 halfw = cw * 0.5f;
    f32 halfh = ch * 0.5f;
    f32 col0 = L + halfw;
    f32 col1 = halfw + (L + cw);
    f32 col2 = halfw + (L + (2.0f * cw));
    f32 row0 = T + halfh;
    f32 row1 = halfh + (T + ch);
    f32 row2 = halfh + (T + (2.0f * ch));
    // slot i: quat at +0x37C + i * 0x18, screen position (x, y) at +0x38C + i * 0x18
    *(f32*)(arg0 + 0x38C) = col0;  *(f32*)(arg0 + 0x390) = row0;
    *(f32*)(arg0 + 0x3A4) = col1;  *(f32*)(arg0 + 0x3A8) = row0;
    *(f32*)(arg0 + 0x3BC) = col2;  *(f32*)(arg0 + 0x3C0) = row0;
    *(f32*)(arg0 + 0x3D4) = col0;  *(f32*)(arg0 + 0x3D8) = row1;
    *(f32*)(arg0 + 0x3EC) = col1;  *(f32*)(arg0 + 0x3F0) = row1;
    *(f32*)(arg0 + 0x404) = col2;  *(f32*)(arg0 + 0x408) = row1;
    *(f32*)(arg0 + 0x41C) = col0;  *(f32*)(arg0 + 0x420) = row2;
    *(f32*)(arg0 + 0x434) = col1;  *(f32*)(arg0 + 0x438) = row2;
    *(f32*)(arg0 + 0x44C) = col2;  *(f32*)(arg0 + 0x450) = row2;

    // Euler angle triples (x, y, z) at +0x454 + i * 0xC
    static const f32 kEuler[9][3] = {
        { -0.33333334f, 0.0f, 0.7777778f },
        { -0.22222222f, 0.0f, 0.0f },
        { -0.33333334f, 0.0f, -0.7777778f },
        { -0.8888889f, 0.0f, 0.8888889f },
        { -0.8888889f, 0.0f, 0.0f },
        { -0.8888889f, 0.0f, -0.8888889f },
        { -0.6666667f, 0.0f, 0.5f },
        { -0.6666667f, 0.0f, 0.0f },
        { -0.6666667f, 0.0f, -0.5f },
    };
    for (s32 i = 0; i < 9; i++) {
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x0) = kEuler[i][0];
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x4) = kEuler[i][1];
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x8) = kEuler[i][2];
    }
    for (s32 i = 0; i < 9; i++) {
        EulerToQuat((Quat*)(arg0 + 0x37C + i * 0x18), (const Vec3*)(arg0 + 0x454 + i * 0xC));
    }
    return arg0;
}
}

// 0x8008C8EC
void BrazierWandFlickSymbols(void* a3) {  // lint:ok BrazierWand_FlickSymbols is BrazierWand_FlickSymbols in the asm
    BrazierWand_FlickSymbols((u8*)a3);
}

// 0x8008C8F0
void BrazierWandUpdateMoving(void* a3) {  // lint:ok the callee is BrazierWand_UpdateOrientation in the asm
    BrazierWand_UpdateOrientation((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// Brazier minigame.
// 0x8008C9CC
void BrazierWandSetIdle(void* a3) { *(s32*)((u8*)a3 + 0x264) = 0; }

// Brazier symbols.
// 0x8008E880
void BrazierSymbolUpdateRising(void* a3) {  // lint:ok the callee is BrazierSymbol_UpdateRising in the asm
    BrazierSymbol_UpdateRising((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008E890
void BrazierSymbolUpdateOrbiting(void* a3) {  // lint:ok the callee is BrazierSymbol_UpdateOrbiting in the asm
    BrazierSymbol_UpdateOrbiting((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008E8B8
void BrazierSymbolDestroyed(void* a3) { *(s32*)((u8*)a3 + 0x264) = 7; }

// 0x8008EB38
s32 BrazierSymbolAddSymbolToWand(void* a3) {
    u8* w = *(u8**)((u8*)a3 + 0x284);
    if (w == 0) return 0;
    return BrazierWand_AddSymbol(w, (u8*)a3);
}

// 0x8008EC20
void BrazierSymbolUpdateMovingBack(void* a3) {  // lint:ok the callee is BrazierSymbol_UpdateMovingBack in the asm
    BrazierSymbol_UpdateMovingBack((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008EC30
void BrazierSymbolSetSymbolOccupied(void* a3) { *(s32*)((u8*)a3 + 0x264) = 2; }

// Brazier, Reactor, GrowJuice and Stitching.
// 0x8008EC3C
s32 BrazierSymbolIsReadyToMoveBack(void* a3) {
    s32 v = *(s32*)((u8*)a3 + 0x2D8);
    if (v > 0) {
        *(s32*)((u8*)a3 + 0x2D8) = v - 1;
        return *(s32*)((u8*)a3 + 0x2D8);
    }
    *(s32*)((u8*)a3 + 0x2D8) = 0;
    return *(s32*)((u8*)a3 + 0x2D8);
}

// 0x8008ED10
s32 BrazierSymbolIsThrowTrailAttached(void* a3) { return *((u8*)a3 + 0x310); }

extern "C" {
// 0x8008BA14
// Bumps the counter at +0x4CC, clears the flag at +0x264 when set, then sends an event to gEventMgr
// (tail call) if the state at +0x35C is 0x32.
void fn_8008BA14(u8* arg0) {
    s32 flag;
    s32 ok;

    *(s32*)(arg0 + 0x4CC) = *(s32*)(arg0 + 0x4CC) + 1;
    flag = *(s32*)(arg0 + 0x264);
    if (flag == 1) {
        *(s32*)(arg0 + 0x264) = 0;
    }
    ok = (*(s32*)(arg0 + 0x35C) == 0x32);
    if (ok == 0) {
        return;
    }
    EventSend(gEventMgr, arg0, NULL, 0x4C3FEC1Cu, 0, 0, 1, 0);
}
}

// 0x8008C8C8
extern "C" void BrazierWand_SetFlickTarget(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x4C0) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x4C4) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x4C8) = *(f32*)(a4 + 0x8);
}

// 0x8008C8E4
extern "C" void BrazierWand_SetCanCollect(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x268) = (u8)a4;
}

// 0x8008CABC
extern "C" void fn_8008CABC(void) {}
