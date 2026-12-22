#include <stdio.h>
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/math.h"
#include "game/script_callbacks.h"
#include "revolution.h"
#include "game/clip_ring.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   GrowJuiceTentacle_Sprout(void* obj, u32 hash);                    // 0x800AEE74
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VObjFn)(void* obj, s32 a);   // vtable +0x18 of a world object

extern "C" {
void  ScopedLockCtor(ScopedLock* l);                            // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                 // 0x801F53B0

void  GrowJuiceSeed_Init(u8* a, u8* b);                                // 0x800ABFA8

void  GrowJuiceLauncher_Init(u8* obj, u32 h0, u32 h1, u32 h2, s32 idx);    // 0x800ACDE0

s32   GrowJuiceLauncher_AttachToHeart(u8* a, u8* b);                                // 0x800AD130

void  GrowJuiceTentacle_Init(u8* a, u8* b);                                // 0x800AD9C4

void  GrowJuiceWeapon_Place(u8* obj, f32* pos);                           // 0x800AF6A0

s32   GrowJuiceWeapon_AddRound(u8* a, u8* b);                                // 0x800AFA54

void  GrowJuiceWeaponBase_Place(u8* obj, f32* pos);                           // 0x800B07F0

s32   GrowJuiceWeaponBase_AddRound(u8* p, u8* value);                            // 0x800B0CB4

void  GrowJuiceHeart_Init(u8* p, u8* value);                            // 0x800B154C

void  fn_800B1F80(u8* p, u8* value);                            // 0x800B1F80
}

extern u8 gWorldState[];                   // 0x803E6D00 (first word: pointer to the world block)

extern "C++" s32 gZoneResourceSize;        // 0x805FB94C

extern void* gEventMgr;             // C++ linkage

extern "C" {
void    EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);
}

#define MARK_DIRTY(a)                                           \
    do {                                                        \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x8000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x4000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
    } while (0)

extern "C" {
u8*   GameEntity_Delete(u8* p, s32 del);                              // 0x80062CE0

void  operator_delete(void* p);                                 // 0x801D426C

extern u8  gEntityGrowJuiceProjectileVtable[];   // 0x8035D950 (vtable)

extern f32 lbl_805FDF98;     // 0x805FDF98

void  ExperimentBase_UpdateHints(u8* p, f32 dt);

void  GrowJuiceSeed_Update(u8* p, f32 dt);                                           // arg0 read as a pointer slot

extern f32 lbl_805FDF18;

extern f32 lbl_805FDF50;

void  ExperimentBase_Delete(u8* p, s32 a);                                // 0x8006FAF4

u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                              // 0x801F94EC

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

extern u8  gGrowJuiceExperimentVtable[];   // 0x8035D8B8 (vtable)

void  GrowJuiceProjectile_SetupSweepBox(u8* p, u32 id);                               // 0x800AB6A0 (return type unknown)

extern f32 lbl_805FDF5C;                      // 0x805FDF5C (float constant)

extern f32 lbl_805FDF64;                      // 0x805FDF64 (float constant)

s32 GrowJuiceTentacle_SweepParts(u8* p, s32 arg1, s32 arg2);    // 0x800AEFEC

s32  Experiment_GetGrade(void* ray);
}

extern f32 lbl_80346CB0[];       // f32 table indexed by Experiment_GetGrade

extern "C" {
void  fn_801C4B90(u8* obj, f32* hi, f32* lo, s32 a, s32 b, u32 color);  // 0x801C4B90

void  EffectBeam_MoveEndpoints(u8* obj, f32* hi, f32* lo);                       // 0x801C5CC0

void  EffectTable_FreeTrail(u8* tbl, void* handle);                           // 0x801C3E7C

void   EffectTable_FreeBeam(u8* tbl, void* handle);                           // 0x801C3E88
}

extern u8    gEffectTable[];        // 0x8047C7AC (handle table)

extern "C" {
u32     RandomU32(void);                                                                 // 0x80143460

void    GrowJuiceLauncher_Trigger(s32 a, u8* b);                                                       // 0x800AD29C

extern f32 lbl_805FDFB4;     // 0x805FDFB4

void GrowJuiceSeed_Reset(u8* p);                      // 0x800AC06C

void GrowJuiceLauncher_Reset(u8* p);                      // 0x800ACE48

void GrowJuiceTentacle_Reset(u8* p);                      // 0x800ADBE0

void GrowJuiceWeapon_Reset(u8* p);                      // 0x800AF960

void GrowJuiceWeaponBase_Reset(u8* p);                      // 0x800B0B88

void GrowJuiceHeart_Reset(u8* p);                      // 0x800B1564

void fn_800B1F88(u8* p);                      // 0x800B1F88

u8* MotionRecognizers_GetList(void);                        // 0x801B3308

void PtrArray_Remove(u8* p, u8* key);             // 0x801B3378

void* MemAllocCounted(s32 n);                     // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                   // 0x80209814

void Sound_ClearReverb(void* handle, s32 on);       // 0x8020B1D4

extern void* gVoiceSfxHandle;    // 0x805FBBAC (voice SFX handle)

extern f32 lbl_80346CF0[];    // 0x80346CF0

extern f32 lbl_805FDF1C;  // 1.0

extern f32 lbl_805FDF28;  // 70.0

extern f32 lbl_805FE0B0;  // 0x805FE0B0 (0.0)

extern f32 lbl_805FE0BC;  // 0x805FE0BC (1.0)

extern f32 lbl_805FE0C4;  // 0x805FE0C4 (small epsilon)

void StickRead(s32 channel, f32* x, f32* y);               // 0x80147704

void UIWidgetPlayAnimLoop(void* widget, u32 anim, s32 count);  // 0x8019BB1C

void FloatStoreClamped(u8* p, f32 v);                            // 0x80070FAC

void ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                     // 0x800712BC

void ExperimentHudSetTwoDigitCounter(u8* p, s32 a);                            // 0x800715B8

void GrowJuice_ShowModeWidget(u8* arg0, u32 arg1);                      // 0x80071838

void GrowJuice_RotateAim(u8* self, f32 dt, f32 v);                 // 0x800AA2D0

u8* GrowJuiceProjectile_GetCollisionSphere(u8* arg0);                                 // 0x800ABD80

s32 GrowJuiceWeapon_CountFlyingRounds(u8* p);                                    // 0x800B0530

s32 GrowJuiceWeapon_GetFlyingRounds(u8* p, void** out, s32 max);               // 0x800B058C

s32 GrowJuiceWeaponBase_CountRounds(u8* p);                                    // 0x800B13B8

s32 fn_8019BC80(u8* arg0, u32 arg1);                       // 0x8019BC80

extern u8 gScriptCtx[];      // 0x803C4298

extern f32 lbl_805FDF48;       // 0x805FDF48 (10.0)

extern f32 lbl_805FDF54;       // 0x805FDF54

extern f32 lbl_805FDF58;       // 0x805FDF58

void  GrowJuice_PickFreeSpawnEntry(u8* p);                                      // 0x800AA7A8

void  GrowJuiceTentacle_DecayBerserkValue(f32 dt);                                     // 0x800AE3A8

void  GrowJuiceWeapon_AimAt(u8* arg0, u8* arg1);                         // 0x800AFF8C

void  GrowJuiceWeapon_UpdateAim(u8* p, f32 angle);                           // 0x800B0118

void  GrowJuiceWeaponBase_UpdateAim(u8* p, f32 angle);                           // 0x800B10BC

void  GrowJuiceHeart_UpdateLevel(u8* p, f32 dt);                              // 0x800B1674

void  fn_801B7020(u8* p);                                      // 0x801B7020

extern f32 lbl_80346D00[];   // 0x80346D00

extern f32 lbl_80346D10[];   // 0x80346D10

extern f32 lbl_80346D20[];   // 0x80346D20

extern f32 lbl_80346D30[];   // 0x80346D30

extern f32 lbl_805FDF80;     // 2^-32

u8*   fn_8006FBDC(void);                                           // 0x8006FBDC

u8*   Experiment_ApplyLevelCamera(void);                                           // 0x80073454

void  ScreenPointToWorldAtPoint(f32* out, u8* cam, f32* pt, f32* a, f32* b, f32 x, f32 y);   // 0x80073F58

void  GrowJuice_GetAimPoint(u8* out, u8* cam, u8* entry);                    // 0x800AA68C

void  GrowJuiceWeapon_FireChamberedRound(u8* p);                                          // 0x800AFB64

s32   GrowJuiceWeapon_PlayEmptySound(void);                                           // 0x800AFBCC (plays a sound, ignores args)

u32   GrowJuiceWeapon_HasChamberedRound(u8* p);                                          // 0x800B0104

void  GrowJuiceWeaponBase_StartReload(u8* p);                                          // 0x800B0CFC

u32   GrowJuiceWeaponBase_IsReloading(u8* p);                                          // 0x800B1464

BOOL  PadButtonPressedEdge(s32 button);                                     // 0x80147554

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                // 0x801EC880

extern f32 lbl_80346CC0[];   // 0x80346CC0

extern f32 lbl_805FDF60;     // 0.5

extern f32 lbl_805FDF68;     // -0.0001

extern f32 lbl_805FDF6C;     // 0.0001

extern f32 lbl_805FDF70;     // 0.25
}

extern s32 gScreenWidth;     // 0x805F9388

extern s32 gScreenHeight;    // 0x805F938C

typedef void (*SetFn)(u8*, s32);

extern "C" {
s32  GrowJuiceTentacle_TestRoundHit(u8* a, u8* sphere);            // 0x800AEEA8

s32  fn_800B2054(u8* p, u8* a);            // 0x800B2054

s32  GrowJuiceHeart_TestRoundHit(u8* p, u8* sphere);            // 0x800B1A20

s32  GrowJuiceLauncher_TestRoundHit(u8* p, u8* a);            // 0x800AD340

s32  GrowJuiceSeed_TestRoundHit(u8* p, u8* a);            // 0x800AC850
}

struct Locator;

extern "C" {
void*    WorldFindLocator(u8* world, u32 hash);                       // 0x8012AA50

void Prop_Update(u8* p, f32 delta);                                     // 0x8006AADC

void ExperimentBase_Reset(u8* p);                                                // 0x80070460

void fn_801458B0(f32* quat, f32* a, f32* b);                            // 0x801458B0

void PtrListAddUnique(u8* p, u8* q);                                         // 0x801B3310

void MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n);                              // 0x801F8628

void fn_801F8F34(u8* p, f32 v);                                         // 0x801F8F34

void fn_801F8FA0(u8* p, f32 v);                                         // 0x801F8FA0

void AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                        // 0x8020B1C8
}

typedef void (*FnVoidObj)(u8*);

static const u32 kHashTube1A = 0x0C46F507u;        // "grow_juice_tube1A"

static const u32 kHashTube2A = 0x276BA6C4u;        // "grow_juice_tube2A"

static const u32 kHashTube3A = 0x3E709785u;        // "grow_juice_tube3A"

static const u32 kHashTube4A = 0x71310142u;        // "grow_juice_tube4A"

static const u32 kHashTube5A = 0x682A3003u;        // "grow_juice_tube5A"

static const u32 kHashTube6A = 0x430763C0u;        // "grow_juice_tube6A"

static const u32 kHashSeedsA = 0xBA7D0996u;        // "grow_juice_seedsA"

static const u32 kHashWeaponA = 0x861FD133u;       // "grow_juice_weaponA"

static const u32 kHashGun02A = 0xBAC5C3F2u;        // "grow_juice_gun02A"

static const u32 kHashTentaclesA = 0xDCF3BBECu;    // "grow_juice_tentaclesA"

static const u32 kHashHeartA = 0x0BE4259Cu;        // "grow_juice_heartA"

static const u32 kHashGunA = 0x6D3BDFAAu;          // "grow_juice_gunA"

static const u32 kHashTentacles2A = 0x7EABE956u;   // "grow_juice_tentacles2A"

extern "C" void app_PlayMusic(u32, f32);

extern "C" void GrowJuiceHeart_AddTentacleHit(u8*);

extern f32 lbl_805FDFC0;

extern f32 lbl_805FDFC8;

extern f32 lbl_805FE03C;

extern "C" void GrowJuiceTentacle_SetVisibleComponentsImpl(u8*, u32);

extern "C" void GrowJuiceTentacle_SetStageTimeoutImpl(u8*, u32);

extern "C" {
void GrowJuice_Clear(u8* arg0);  // 0x800A8810

void GrowJuiceProjectile_Hide(u8* obj);  // 0x800AB028

void GrowJuiceProjectile_Reset(u8* arg0);  // 0x800AB0D4

void GrowJuice_TriggerRandomLauncher(u8* arg0);  // 0x800AA8C0

void GrowJuice_UpdateWeaponInput(u8* arg0, f32 dt);  // 0x800A9B9C

void GrowJuice_UpdateObjects(u8* arg0, f32 dt);  // 0x800AA094

u32 GrowJuice_TestRoundHit(u8* arg0, u8* arg1);  // 0x800AA9D4
}

extern "C" f32 GrowJuiceHeart_GetLevel(u8* a3);  // 0x800B1D90

extern "C" {
void GrowJuiceWeapon_UpdateRounds(u8* arg0, f32 dt);  // 0x800AFBEC

void GrowJuiceWeaponBase_UpdateReload(u8* arg0);  // 0x800B0D08

void GrowJuiceProjectile_ReleaseTrails(u8* arg0);  // 0x800ABA44

// Sets the four flag bits the render/update code uses on a sub-object at +0x20.
static void SetSubFlags(u8* sub) {
    *(u32*)(sub + 0x20) |= 0x8000;
    *(u32*)(sub + 0x20) |= 0x10000000;
    *(u32*)(sub + 0x20) |= 0x4000;
    *(u32*)(sub + 0x20) |= 0x10000000;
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

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

// Copies the owner's position, then its rotation, onto the attached render object `o`.
static void CopyPlacement(u8* owner, u8* o) {
    u8* src = *(u8**)(owner + 0x4);
    u8* dst = *(u8**)(o + 0x4);
    *(f32*)(dst + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(dst + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(dst + 0x8) = *(f32*)(src + 0x8);
    MarkXformDirty(dst);
    src = *(u8**)(owner + 0x4);
    dst = *(u8**)(o + 0x4);
    *(f32*)(dst + 0xC)  = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
    MarkXformDirty(dst);
}

// Entity slot i of the current zone: *obj = entity pointer, *entry = its 0x40-byte table entry.
static void ZoneEntity(s32 i, u8** obj, u8** entry) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 n = *(s32*)(zone + 0x94);
    if (i < n) {
        *obj = *(u8**)(*(u8**)(zone + 0x120) + i * 4);
        *entry = *(u8**)(zone + 0x8C) + i * 0x40;
    } else {
        *obj = *(u8**)(*(u8**)(zone + 0x12C) + (i - n) * 4);
        *entry = *(u8**)(zone + 0x90) + (i - n) * 0x40;
    }
}

// Sends an event to an entity with its "sending" flag (bit 0 at def+0x20) raised for the call.
static void SendEventGuarded(u8* obj, u32 event) {
    u8* def = *(u8**)(obj + 4);
    u32 flags = *(u32*)(def + 0x20);
    if (!(flags & 1)) {
        *(u32*)(def + 0x20) = flags | 1;
        EventSend(gEventMgr, obj, NULL, event, 0, 0, 1, 0);
        *(u32*)(*(u8**)(obj + 4) + 0x20) &= 0xFFFFFFFEu;
    } else {
        EventSend(gEventMgr, obj, NULL, event, 0, 0, 1, 0);
    }
}

extern "C" {
// 0x800A7D04
// Deleting destructor: sets vtable, tears down sub-objects at +0x21C and +0x160, then frees if del > 0.
u8* GrowJuice_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gGrowJuiceExperimentVtable;
        GrowJuice_Clear(arg0);
        DirectionalSpikeRecognizer_Delete(arg0 + 0x21C, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0x160, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800A7D88
// Sends event `hash` to obj once, guarded by bit 0 of obj->sub+0x20 (bit set while the event runs).
void GrowJuice_SendEventOnce(void* obj, u32 hash) {
    u8* o = (u8*)obj;
    u8* sub = *(u8**)(o + 0x4);
    s32 flags = *(s32*)(sub + 0x20);
    if (!(flags & 1)) {
        *(s32*)(sub + 0x20) = flags | 1;
        EventSend(gEventMgr, o, NULL, hash, 0, 0, 1, 0);
        sub = *(u8**)(o + 0x4);
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) & ~1;
        return;
    }
    EventSend(gEventMgr, o, NULL, hash, 0, 0, 1, 0);
}

// 0x800A7E20
// Sets up the two locator-defined axes (start/end points, direction quaternions, lengths) and
// then runs the common update with zero deltas.
void GrowJuice_SetupCamera(u8* arg0) {
    u8* locA = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0x834C7963u);
    u8* locB = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0xAAE1A370u);
    if (locA != NULL && locB != NULL) {
        f32 zero = 0.0f;
        f32 one = 1.0f;
        f32 vB[3];      // sp70: locB - origin
        f32 vA[3];      // sp64: locA - origin
        f32 dir[3];     // sp3C
        f32 ref[3];     // sp30
        f32 len2;

        *(f32*)(arg0 + 0x6D0) = zero;
        *(f32*)(arg0 + 0x6D4) = zero;
        *(f32*)(arg0 + 0x6D8) = zero;
        *(f32*)(arg0 + 0x6DC) = *(f32*)(locB + 0x8);
        vB[0] = *(f32*)(locB + 0x8) - zero;
        *(f32*)(arg0 + 0x6E0) = *(f32*)(locB + 0xC);
        vB[1] = *(f32*)(locB + 0xC) - zero;
        vB[2] = zero;
        *(f32*)(arg0 + 0x6E4) = *(f32*)(locB + 0x10);
        *(f32*)(arg0 + 0x6E8) = *(f32*)(locA + 0x8);
        vA[0] = *(f32*)(locA + 0x8) - zero;
        *(f32*)(arg0 + 0x6EC) = *(f32*)(locA + 0xC);
        vA[1] = *(f32*)(locA + 0xC) - zero;
        vA[2] = zero;
        *(f32*)(arg0 + 0x6F0) = *(f32*)(locA + 0x10);
        len2 = (zero * zero) + ((vA[0] * vA[0]) + (vA[1] * vA[1]));
        *(f32*)(arg0 + 0x704) = zero;
        *(f32*)(arg0 + 0x708) = zero;
        *(f32*)(arg0 + 0x70C) = zero;
        *(f32*)(arg0 + 0x710) = one;
        if (len2 == 0.0f) {
            dir[0] = zero;
            dir[1] = zero;
            dir[2] = zero;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            dir[0] = vA[0] * inv;
            dir[1] = vA[1] * inv;
            dir[2] = vA[2] * inv;
        }
        ref[0] = zero;
        ref[1] = zero;
        ref[2] = one;
        fn_801458B0((f32*)(arg0 + 0x704), dir, ref);
        len2 = (vA[2] * vA[2]) + ((vA[0] * vA[0]) + (vA[1] * vA[1]));
        f32 lenA = 0.0f;
        if (!(len2 <= 0.0f)) lenA = sqrtf(len2);
        *(f32*)(arg0 + 0x718) = lenA;

        len2 = (vB[2] * vB[2]) + ((vB[0] * vB[0]) + (vB[1] * vB[1]));
        ref[0] = zero;
        ref[1] = zero;
        ref[2] = one;
        *(f32*)(arg0 + 0x6F4) = zero;
        *(f32*)(arg0 + 0x6F8) = zero;
        *(f32*)(arg0 + 0x6FC) = zero;
        *(f32*)(arg0 + 0x700) = one;
        if (len2 == 0.0f) {
            dir[0] = zero;
            dir[1] = zero;
            dir[2] = zero;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            dir[0] = vB[0] * inv;
            dir[1] = vB[1] * inv;
            dir[2] = vB[2] * inv;
        }
        fn_801458B0((f32*)(arg0 + 0x6F4), dir, ref);
        len2 = (vB[2] * vB[2]) + ((vB[0] * vB[0]) + (vB[1] * vB[1]));
        f32 lenB = 0.0f;
        if (!(len2 <= 0.0f)) lenB = sqrtf(len2);
        *(f32*)(arg0 + 0x71C) = zero;
        *(f32*)(arg0 + 0x714) = lenB;
        *(f32*)(arg0 + 0x720) = zero;
    }
    GrowJuice_RotateAim(arg0, 0.0f, 0.0f);
}

// 0x800A81A8
// Sorts the world object's loaded props into the controller's slots by the hash at +0x9C->+8
// (each one is flagged 0x400000 and sent through its setup call), then wires the groups together.
void GrowJuice_SetupZone(u8* p) {
    u8* sub = p;      // +0xB8.. group
    u8* grp2 = p;     // +0xE0.. group
    u8* grp3 = p;     // +0x118.. group
    u8* grp4 = p;     // +0x134.. group
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
    s32 recOff = 0;
    s32 ptrOff = 0;
    for (s32 i = 0; i < total; i++) {
        zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        s32 n0 = *(s32*)(zone + 0x94);
        u8* obj;
        u8* rec;
        if (i < n0) {
            obj = *(u8**)(*(u8**)(zone + 0x120) + ptrOff);
            rec = *(u8**)(zone + 0x8C) + recOff;
        } else {
            s32 j = i - n0;
            obj = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            rec = *(u8**)(zone + 0x90) + (j << 6);
        }
        if ((*(s32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            s32 key = info != NULL ? *(s32*)(info + 0x8) : 0;
            switch (key) {
            case 0x7EABE956:
                *(u8**)(p + 0x90) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                break;
            case 0x0BE4259C:
                *(u8**)(p + 0x94) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                break;
            case 0x0C46F507:
                *(u8**)(p + 0x98) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0x98), 0x6EA76A13u, 0x18DB6703u, 0x429F3B83u, 1);
                break;
            case 0x276BA6C4:
                *(u8**)(p + 0x9C) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0x9C), 0xE83318BDu, 0x29337D9Eu, 0xDB966A39u, 2);
                break;
            case 0x3E709785:
                *(u8**)(p + 0xA0) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0xA0), 0x236FCB18u, 0x8F44762Au, 0xAC915AAFu, 3);
                break;
            case 0x71310142:
                *(u8**)(p + 0xA4) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0xA4), 0x3E6AFBA0u, 0x4AE348A4u, 0x32F5CF0Cu, 4);
                break;
            case 0x682A3003:
                *(u8**)(p + 0xA8) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0xA8), 0xF5362805u, 0xEC944310u, 0x45F2FF9Au, 5);
                break;
            case 0x430763C0:
                *(u8**)(p + 0xAC) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceLauncher_Init(*(u8**)(p + 0xAC), 0x73A25AABu, 0xDD7C598Du, 0xDCFBAE20u, 6);
                break;
            case 0x6D3BDFAA: {
                f32 v[3];
                *(u8**)(p + 0xB0) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                v[0] = *(f32*)(p + 0x6D0);
                v[1] = *(f32*)(p + 0x6D4);
                v[2] = *(f32*)(p + 0x6D8);
                GrowJuiceWeapon_Place(*(u8**)(p + 0xB0), v);
                break;
            }
            case (s32)0xBAC5C3F2: {
                f32 v[3];
                *(u8**)(p + 0xB4) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                v[0] = *(f32*)(p + 0x6D0);
                v[1] = *(f32*)(p + 0x6D4);
                v[2] = *(f32*)(p + 0x6D8);
                GrowJuiceWeaponBase_Place(*(u8**)(p + 0xB4), v);
                break;
            }
            case (s32)0x861FD133:
                *(u8**)(sub + 0xB8) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                GrowJuiceProjectile_Hide(*(u8**)(sub + 0xB8));
                sub += 4;
                break;
            case (s32)0xBA7D0996:
                *(u8**)(grp2 + 0xE0) = obj;
                grp2 += 4;
                *(u32*)(obj + 0x15C) |= 0x400000;
                break;
            case (s32)0xDCF3BBEC:
                *(u8**)(grp3 + 0x118) = obj;
                grp3 += 4;
                *(u32*)(obj + 0x15C) |= 0x400000;
                break;
            case (s32)0xF69C0A19:
                *(u8**)(grp4 + 0x134) = obj;
                grp4 += 4;
                *(u32*)(obj + 0x15C) |= 0x400000;
                break;
            default: {
                ScopedLock lock;
                *(u32*)(obj + 0x15C) |= 0x400000;
                ScopedLockCtor(&lock);
                (*(VObjFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
                break;
            }
            }
        }
        recOff += 0x40;
        ptrOff += 4;
    }
    GrowJuiceHeart_Init(*(u8**)(p + 0x94), *(u8**)(p + 0x90));
    fn_800B1F80(*(u8**)(p + 0x90), *(u8**)(p + 0x94));
    for (s32 k = 0; k < 6; k++) {
        GrowJuiceLauncher_AttachToHeart(*(u8**)(p + 0x98 + k * 4), *(u8**)(p + 0x94));
    }
    for (s32 k = 0; k < 5; k++) {
        GrowJuiceWeaponBase_AddRound(*(u8**)(p + 0xB4), *(u8**)(p + 0xB8 + k * 4));
    }
    for (s32 k = 5; k < 10; k++) {
        GrowJuiceWeapon_AddRound(*(u8**)(p + 0xB0), *(u8**)(p + 0x14 + 0xB8 + (k - 5) * 4));
    }
    u8* tmp[7];
    for (s32 k = 0; k < 7; k++) {
        GrowJuiceTentacle_Init(*(u8**)(p + 0x118 + k * 4), *(u8**)(p + 0x134 + k * 4));
        tmp[k] = *(u8**)(p + 0x118 + k * 4);
    }
    for (s32 k = 0; k < 7; k++) {
        u8* o = tmp[k];
        switch (*(s32*)(o + 0x2C)) {
        case (s32)0xC151C7F3: *(u8**)(p + 0x118) = o; break;
        case 0x58589649:      *(u8**)(p + 0x11C) = o; break;
        case (s32)0xB88D7F57: *(u8**)(p + 0x120) = o; break;
        case 0x283262C6:      *(u8**)(p + 0x124) = o; break;
        case 0x5F355250:      *(u8**)(p + 0x128) = o; break;
        case (s32)0xC63C03EA: *(u8**)(p + 0x12C) = o; break;
        case (s32)0xB13B337C: *(u8**)(p + 0x130) = o; break;
        }
    }
    u8* q = p;
    for (s32 k = 0; k < 14; k++) {
        if (k < 7) {
            GrowJuiceSeed_Init(*(u8**)(q + 0xE0), *(u8**)(q + 0x118));
        } else {
            GrowJuiceSeed_Init(*(u8**)(q + 0xE0), NULL);
        }
        q += 4;
    }
}

// 0x800A8810
// Resets the effect manager: releases every slot table (6, 10, 14 and 7 entries plus single
// handles), restores defaults and re-registers its sub-records.
void GrowJuice_Clear(u8* arg0) {
    u8* p = arg0;
    for (s32 i = 0; i < 6; i++, p += 4) {
        if (*(u8**)(p + 0x98) != NULL) {
            GrowJuiceLauncher_Reset(*(u8**)(p + 0x98));
            *(s32*)(p + 0x98) = 0;
        }
    }
    if (*(u8**)(arg0 + 0x94) != NULL) {
        GrowJuiceHeart_Reset(*(u8**)(arg0 + 0x94));
        *(s32*)(arg0 + 0x94) = 0;
    }
    if (*(u8**)(arg0 + 0x90) != NULL) {
        fn_800B1F88(*(u8**)(arg0 + 0x90));
        *(s32*)(arg0 + 0x90) = 0;
    }
    if (*(u8**)(arg0 + 0xB0) != NULL) {
        GrowJuiceWeapon_Reset(*(u8**)(arg0 + 0xB0));
        *(s32*)(arg0 + 0xB0) = 0;
    }
    if (*(u8**)(arg0 + 0xB4) != NULL) {
        GrowJuiceWeaponBase_Reset(*(u8**)(arg0 + 0xB4));
        *(s32*)(arg0 + 0xB4) = 0;
    }
    p = arg0;
    for (s32 i = 0; i < 10; i++, p += 4) {
        if (*(u8**)(p + 0xB8) != NULL) {
            GrowJuiceProjectile_Reset(*(u8**)(p + 0xB8));
            *(s32*)(p + 0xB8) = 0;
        }
    }
    p = arg0;
    for (s32 i = 0; i < 14; i++, p += 4) {
        if (*(u8**)(p + 0xE0) != NULL) {
            GrowJuiceSeed_Reset(*(u8**)(p + 0xE0));
            *(s32*)(p + 0xE0) = 0;
        }
    }
    p = arg0;
    for (s32 i = 0; i < 7; i++, p += 4) {
        if (*(s32*)(p + 0x134) != 0) *(s32*)(p + 0x134) = 0;
        if (*(u8**)(p + 0x118) != NULL) {
            GrowJuiceTentacle_Reset(*(u8**)(p + 0x118));
            *(s32*)(p + 0x118) = 0;
        }
    }
    *(s32*)(arg0 + 0x6A4) = 0;
    *(f32*)(arg0 + 0x6A0) = lbl_805FDF28;
    // The asm passes the leftover r3 (the last GrowJuiceTentacle_Reset slot or 0) as the ray argument.
    s32 idx = Experiment_GetGrade(NULL);
    f32 zero = lbl_805FDF18;
    f32 one = lbl_805FDF1C;
    *(f32*)(arg0 + 0x154) = zero;
    *(f32*)(arg0 + 0x158) = zero;
    *(f32*)(arg0 + 0x150) = lbl_80346CF0[idx];
    *(f32*)(arg0 + 0x15C) = zero;
    *(s32*)(arg0 + 0x6A8) = 0;
    // 0x6AC..0x6FC cleared, then identity-like 1.0 entries at 0x700 and 0x710. (The original also
    // fills a dead 3x4 matrix on the stack with the same pattern; omitted.)
    for (s32 off = 0x6AC; off <= 0x6FC; off += 4) *(f32*)(arg0 + off) = zero;
    *(f32*)(arg0 + 0x700) = one;
    *(f32*)(arg0 + 0x704) = zero;
    *(f32*)(arg0 + 0x708) = zero;
    *(f32*)(arg0 + 0x70C) = zero;
    *(f32*)(arg0 + 0x710) = one;
    for (s32 off = 0x714; off <= 0x724; off += 4) *(f32*)(arg0 + off) = zero;
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x160);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x21C);
    ResetVoiceHandle();
}
}

// 0x800A8AEC
extern "C" void GrowJuice_StartMusic(void) {
    app_PlayMusic(0x02DFC379, lbl_805FDF1C);
}

extern "C" {
// 0x800A8AFC
// Enter state: refreshes the common state, notifies the two children and every tube-type entity
// of the zone, and sets the +0x158 timer to 0.4.
void GrowJuice_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    f32 t = *(f32*)(arg0 + 0x6A0);
    ExperimentHudSetCountdown(arg0, (s32)t, t < 10.0f);
    ExperimentHudSetTwoDigitCounter(arg0, 0);
    GrowJuice_ShowModeWidget(arg0, 0u);
    SendEventGuarded(*(u8**)(arg0 + 0x90), 0xCA90298Eu);
    SendEventGuarded(*(u8**)(arg0 + 0x94), 0xCA90298Eu);
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 count = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
    for (s32 i = 0; i < count; i++) {
        u8* obj;
        u8* entry;
        ZoneEntity(i, &obj, &entry);
        if ((*(u32*)(entry + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = info != NULL ? *(u32*)(info + 0x8) : 0;
            switch (type) {
            case kHashTube3A:
            case kHashTube1A:
            case kHashSeedsA:
            case kHashTube2A:
            case kHashTube5A:
            case kHashTube6A:
            case kHashTube4A:
                SendEventGuarded(obj, 0xF15918A6u);
                break;
            default:
                break;
            }
        }
    }
    *(f32*)(arg0 + 0x158) = 0.4f;
}

// 0x800A8E3C
// Ticks the float at +0x158 down by dt (reset to lbl_805FDF50 when it reaches lbl_805FDF18), then updates 14 pointer slots from +0xE0.
void GrowJuice_UpdateHints(u8 * p, f32 dt) {
    f32 v;
    s32 i;

    ExperimentBase_UpdateHints(p, dt);
    v = *(f32*)(p + 0x158) - dt;
    *(f32*)(p + 0x158) = v;
    if (v <= lbl_805FDF18) {
        *(f32*)(p + 0x158) = lbl_805FDF50;
        GrowJuice_TriggerRandomLauncher(p);
    }
    i = 0;
    do {
        GrowJuiceSeed_Update(*(u8**)(p + 0xE0 + i * 4), dt);
        i += 1;
    } while (i < 0xE);
}

// 0x800A90EC
// Per-frame update of the stick-driven actor: ticks the timers at +0x6A0/+0x150, signals the
// game flow when the owner's value at vtable +0x64 runs out, applies stick input to +0x71C,
// sends contact events for the touched list, and refreshes the HUD widget at +0x6A4.
void GrowJuice_UpdateGame(u8* arg0, f32 dt) {
    f32 stickX = lbl_805FDF18;
    f32 stickY = lbl_805FDF18;
    void* list[5] = {0, 0, 0, 0, 0};
    u32 var_r31 = 1;

    f32 t = *(f32*)(arg0 + 0x6A0) - dt;
    *(f32*)(arg0 + 0x6A0) = t;
    *(f32*)(arg0 + 0x150) = *(f32*)(arg0 + 0x150) - dt;
    if (t <= lbl_805FDF18) {
        f32 v = (*(f32(**)(u8*))(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
        if (v > lbl_805FDF18) GameFlowSignal((s32)0xC608C842u, 0, 0);
        else GameFlowSignal((s32)0x117741C3u, 0, 0);
        var_r31 = 0;
    }
    if ((*(f32(**)(u8*))(*(u8**)(arg0 + 0x4) + 0x64))(arg0) <= lbl_805FDF18) {
        f32 v = (*(f32(**)(u8*))(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
        if (v > lbl_805FDF18) GameFlowSignal((s32)0xC608C842u, 0, 0);
        else GameFlowSignal((s32)0x117741C3u, 0, 0);
        var_r31 = 0;
    }

    f32 oldVal = *(f32*)(arg0 + 0x71C);
    StickRead(*(s32*)(gScriptCtx + 0x38) * 16 + 0xE, &stickX, &stickY);
    if (fabsf(stickX) >= lbl_805FDF58) {
        *(f32*)(arg0 + 0x71C) = *(f32*)(arg0 + 0x71C) + dt * (lbl_805FDF54 * stickX);
    }
    f32 newVal = *(f32*)(arg0 + 0x71C) + dt * *(f32*)(arg0 + 0x724);
    *(f32*)(arg0 + 0x71C) = newVal;
    GrowJuice_RotateAim(arg0, dt, newVal);
    GrowJuice_UpdateWeaponInput(arg0, dt);
    GrowJuice_UpdateObjects(arg0, dt);
    GrowJuice_RotateAim(arg0, dt, oldVal);

    s32 count = GrowJuiceWeapon_CountFlyingRounds(*(u8**)(arg0 + 0xB0));
    if (count > 0 && GrowJuiceWeapon_GetFlyingRounds(*(u8**)(arg0 + 0xB0), list, 5) != 0) {
        for (s32 i = 0; i < count; i++) {
            u8* item = (u8*)list[i];
            u8* obj = GrowJuiceProjectile_GetCollisionSphere(item);
            u8* src = *(u8**)(item + 0x4);
            *(f32*)(obj + 0x14) = *(f32*)(src + 0x0);
            *(f32*)(obj + 0x18) = *(f32*)(src + 0x4);
            *(f32*)(obj + 0x1C) = *(f32*)(src + 0x8);
            item = (u8*)list[i];
            *(f32*)(obj + 0x20) = *(f32*)(item + 0x27C);
            *(f32*)(obj + 0x24) = *(f32*)(item + 0x280);
            *(f32*)(obj + 0x28) = *(f32*)(item + 0x284);
            // asm passes only (self, obj); r5 and f1/f2 are leftovers
            u32 ev = GrowJuice_TestRoundHit(arg0, obj);
            if (ev != 0xFFFFFFFFu) {
                u8* target = (u8*)list[i];
                u8* data = *(u8**)(target + 0x4);
                s32 flags = *(s32*)(data + 0x20);
                if (!(flags & 1)) {
                    *(s32*)(data + 0x20) = flags | 1;
                    EventSend(gEventMgr, target, NULL, ev, 0, 0, 1, 0);
                    u8* data2 = *(u8**)(target + 0x4);
                    *(s32*)(data2 + 0x20) = *(s32*)(data2 + 0x20) & ~1;
                } else {
                    EventSend(gEventMgr, target, NULL, ev, 0, 0, 1, 0);
                }
            }
        }
    }

    f32 timer = *(f32*)(arg0 + 0x6A0);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(timer), timer < lbl_805FDF48);  // fctiw: round to nearest
    FloatStoreClamped(arg0, (*(f32(**)(u8*))(*(u8**)(arg0 + 0x4) + 0x64))(arg0) / lbl_805FDF5C);
    s32 flag = GrowJuiceWeaponBase_CountRounds(*(u8**)(arg0 + 0xB4));
    ExperimentHudSetTwoDigitCounter(arg0, flag);
    GrowJuice_ShowModeWidget(arg0, flag == 0);
    if (flag == 0 && var_r31 == 1) {
        u8* w = *(u8**)(arg0 + 0x6A4);
        if (*(s32*)(w + 0x10) == 0) {
            UIWidgetPlayAnimLoop(w, 0x607200BEu, 0xA);
        }
        w = *(u8**)(arg0 + 0x6A4);
        (*(void (**)(u8*, s32))(*(u8**)(w + 0x138) + 0x2C))(w, 2);
        return;
    }
    u8* w = *(u8**)(arg0 + 0x6A4);
    if (*(s32*)(w + 0x10) != 0) {
        fn_8019BC80(w, 1);
    }
    w = *(u8**)(arg0 + 0x6A4);
    (*(void (**)(u8*, s32))(*(u8**)(w + 0x138) + 0x30))(w, 2);
}

// 0x800A9800
// Enter state: pings every weapon/tube/tentacle entity of the zone, then resets the common state,
// sets the +0x6A0 timer to 70, starts the voice SFX and registers the two effect handles.
void GrowJuice_ResetGame(u8* arg0) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 count = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
    for (s32 i = 0; i < count; i++) {
        u8* obj;
        u8* entry;
        ZoneEntity(i, &obj, &entry);
        if ((*(u32*)(entry + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = info != NULL ? *(u32*)(info + 0x8) : 0;
            switch (type) {
            case kHashTube2A:
            case kHashTentaclesA:
            case kHashSeedsA:
            case kHashWeaponA:
            case kHashGun02A:
            case kHashTube1A:
            case kHashHeartA:
            case kHashGunA:
            case kHashTube6A:
            case kHashTube3A:
            case kHashTube5A:
            case kHashTentacles2A:
            case kHashTube4A:
                SendEventGuarded(obj, 0x9B51AA64u);
                break;
            default:
                break;
            }
        }
    }
    GrowJuice_Clear(arg0);
    (*(FnVoidObj*)(*(u8**)(arg0 + 4) + 0x54))(arg0);
    GrowJuice_SetupZone(arg0);
    *(f32*)(arg0 + 0x6A0) = 70.0f;
    *(f32*)(arg0 + 0x150) = lbl_80346CF0[Experiment_GetGrade(NULL)];
    fn_801F8F34(arg0 + 0x21C, 0.1f);
    fn_801F8FA0(arg0 + 0x21C, 0.3f);
    s8 src[3];
    src[0] = 0;
    src[1] = -1;
    src[2] = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x21C, src, 1);
    *(s32*)(arg0 + 0x2B4) = 1;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x160);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x21C);
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
}

// Returns a scaled value: GrowJuiceHeart_GetLevel of the record's +0x94 pointer times a constant,
// or a fallback constant when that pointer is NULL.
// 0x800A9B40
f32 GrowJuice_GetMeter(u8* p) {
    u8* sub = *(u8**)(p + 0x94);
    if (sub != NULL) {
        f32 scale = GrowJuiceHeart_GetLevel(sub);
        return lbl_805FDF5C * scale;
    }
    return lbl_805FDF64;
}

// 0x800A9B9C
// Per-frame update of the aimed weapon: ticks the cooldown, eases the aim offset (+0x724) toward
// its target, projects the aim point to the screen, tints the reticle and handles fire/reload input.
void GrowJuice_UpdateWeaponInput(u8* arg0, f32 dt) {
    *(f32*)(arg0 + 0x15C) = *(f32*)(arg0 + 0x15C) - dt;
    if (*(u8*)(arg0 + 0x2AC) != 0) {
        f32 v = *(f32*)(arg0 + 0x2B0);
        if (v > lbl_805FDF18) *(f32*)(arg0 + 0x224) = v;
    }
    u8 aimLocked = *(u8*)(arg0 + 0x2AC);
    if (aimLocked != 0) {
        f32 old = *(f32*)(arg0 + 0x724);
        f32 lo, hi;
        f32 v;
        if (old >= lbl_805FDF18) {
            // Experiment_GetGrade argument is a leftover register; the function ignores it.
            v = *(f32*)(arg0 + 0x724) - lbl_80346CC0[Experiment_GetGrade(NULL)];
            lo = lbl_805FDF18;
            hi = lbl_805FDF64;
        } else {
            f32 top = lbl_805FDF64;
            v = *(f32*)(arg0 + 0x724) + lbl_80346CC0[Experiment_GetGrade(NULL)];
            lo = -top;
            hi = lbl_805FDF18;
        }
        *(f32*)(arg0 + 0x724) = v;
        *(f32*)(arg0 + 0x724) = (v < lo) ? lo : ((v > hi) ? hi : v);
        f32 diff = old - *(f32*)(arg0 + 0x724);
        s32 settled = 0;
        if (diff > lbl_805FDF68 && diff < lbl_805FDF6C) settled = 1;
        if (settled == 0) aimLocked = 0;
    }

    u8* ui = *(u8**)(arg0 + 0x6A8);
    f32 halfX = *(f32*)(ui + 0x74) / lbl_805FDF54;
    f32 halfY = *(f32*)(ui + 0x78) / lbl_805FDF54;
    f32 ax = *(f32*)(arg0 + 0x1F0);
    f32 ay = *(f32*)(arg0 + 0x1F4);
    f32 hw = lbl_805FDF60 * (f32)gScreenWidth;
    f32 px = *(f32*)(arg0 + 0x210) * ax;
    f32 py = *(f32*)(arg0 + 0x214) * ay;
    f32 hh = lbl_805FDF60 * (f32)gScreenHeight;
    f32 sx = hw + hw * px;
    f32 sy = hh + hh * py;
    *(f32*)(ui + 0x68) = sx - halfX;
    *(f32*)(ui + 0x6C) = sy - halfY;
    *(f32*)(ui + 0x70) = lbl_805FDF1C;

    u8* cam = Experiment_ApplyLevelCamera();
    f32 pt[3];
    f32 hit[3];
    pt[0] = *(f32*)(arg0 + 0x6D0);
    pt[1] = *(f32*)(arg0 + 0x6D4);
    pt[2] = *(f32*)(arg0 + 0x6D8);
    ScreenPointToWorldAtPoint(hit, cam, pt, (f32*)(arg0 + 0x6B8), (f32*)(arg0 + 0x6C4), sx, sy);
    *(f32*)(arg0 + 0x6AC) = hit[0];
    *(f32*)(arg0 + 0x6B0) = hit[1];
    *(f32*)(arg0 + 0x6B4) = hit[2];

    if (*(f32*)(arg0 + 0x15C) > lbl_805FDF18) {
        // cooling down: dim reticle
        u8* t = *(u8**)(arg0 + 0x6A8);
        *(f32*)(t + 0x80) = lbl_805FDF70;
        *(f32*)(t + 0x84) = lbl_805FDF70;
        *(f32*)(t + 0x88) = lbl_805FDF70;
        *(f32*)(t + 0x8C) = lbl_805FDF1C;
    } else {
        u8* t = *(u8**)(arg0 + 0x6A8);
        *(f32*)(t + 0x80) = lbl_805FDF1C;
        *(f32*)(t + 0x84) = lbl_805FDF1C;
        *(f32*)(t + 0x88) = lbl_805FDF1C;
        *(f32*)(t + 0x8C) = lbl_805FDF1C;
        s32 pad = *(s32*)(gScriptCtx + 0x38);
        if (GrowJuiceWeapon_HasChamberedRound(*(u8**)(arg0 + 0xB0)) != 0) {
            f32 go = lbl_805FDF18;
            if (GrowJuiceWeaponBase_IsReloading(*(u8**)(arg0 + 0xB4)) == 0) {
                if (PadButtonPressedEdge(pad * 16 + 0x1039) != 0 || PadButtonPressedEdge(pad * 16 + 0x108A) != 0) go = lbl_805FDF1C;
            }
            if (go > lbl_805FDF18) GrowJuiceWeapon_FireChamberedRound(*(u8**)(arg0 + 0xB0));
        } else if (PadButtonPressedEdge(pad * 16 + 0x1039) != 0 || PadButtonPressedEdge(pad * 16 + 0x108A) != 0) {
            GrowJuiceWeapon_PlayEmptySound();   // the passed weapon pointer is ignored by the callee
        }
        pad = *(s32*)(gScriptCtx + 0x38);
        f32 go = lbl_805FDF18;
        if (PadButtonPressedEdge(pad * 16 + 0x103A) != 0 || aimLocked != 0) go = lbl_805FDF1C;
        if (go > lbl_805FDF18) GrowJuiceWeaponBase_StartReload(*(u8**)(arg0 + 0xB4));
    }
    u8* t = *(u8**)(arg0 + 0x6A8);
    (*(SetFn*)(*(u8**)(t + 0x138) + 0x2C))(t, 0x38);
}

// 0x800AA094
// Per-frame update of a guide object: ticks the 14 + 10 child parts, updates the two sub
// objects and counts down the two timers (+0x154 reroll timer, +0x158 blink timer).
void GrowJuice_UpdateObjects(u8* arg0, f32 dt) {
    for (s32 i = 0; i < 0xE; i++) {
        GrowJuiceSeed_Update(*(u8**)(arg0 + 0xE0 + i * 4), dt);
        fn_801B7020(*(u8**)(arg0 + 0xE0 + i * 4));
    }
    GrowJuiceHeart_UpdateLevel(*(u8**)(arg0 + 0x94), dt);
    GrowJuiceWeapon_UpdateAim(*(u8**)(arg0 + 0xB0), *(f32*)(arg0 + 0x71C));
    f32 pos[3];
    pos[0] = *(f32*)(arg0 + 0x6AC);
    pos[1] = *(f32*)(arg0 + 0x6B0);
    pos[2] = *(f32*)(arg0 + 0x6B4);
    GrowJuiceWeapon_AimAt(*(u8**)(arg0 + 0xB0), (u8*)pos);
    GrowJuiceWeapon_UpdateRounds(*(u8**)(arg0 + 0xB0), dt);
    GrowJuiceWeaponBase_UpdateAim(*(u8**)(arg0 + 0xB4), *(f32*)(arg0 + 0x71C));
    GrowJuiceWeaponBase_UpdateReload(*(u8**)(arg0 + 0xB4));
    for (s32 i = 0; i < 0xA; i++) {
        fn_801B7020(*(u8**)(arg0 + 0xB8 + i * 4));
    }
    GrowJuiceTentacle_DecayBerserkValue(dt);

    f32 t = *(f32*)(arg0 + 0x154) - dt;
    *(f32*)(arg0 + 0x154) = t;
    if (t <= lbl_805FDF18) {
        // Reroll the timer with a random value between two table entries.
        if (*(f32*)(arg0 + 0x150) <= lbl_805FDF18) {
            f32 hi = lbl_80346D30[Experiment_GetGrade(NULL)];
            f32 lo = lbl_80346D20[Experiment_GetGrade(NULL)];
            *(f32*)(arg0 + 0x154) = lo + (hi - lo) * (lbl_805FDF80 * (f32)RandomU32());
        } else {
            f32 hi = lbl_80346D10[Experiment_GetGrade(NULL)];
            f32 lo = lbl_80346D00[Experiment_GetGrade(NULL)];
            *(f32*)(arg0 + 0x154) = lo + (hi - lo) * (lbl_805FDF80 * (f32)RandomU32());
        }
        GrowJuice_PickFreeSpawnEntry(arg0);
    }

    f32 t2 = *(f32*)(arg0 + 0x158) - dt;
    *(f32*)(arg0 + 0x158) = t2;
    if (t2 <= lbl_805FDF18) {
        *(f32*)(arg0 + 0x158) = lbl_805FDF50;
        GrowJuice_TriggerRandomLauncher(arg0);
    }
}

// 0x800AA5A0
// Moves the value at +0x724 by the table entry selected by Experiment_GetGrade (sign from arg1),
// clamped to +-50. Also sets the field at +0x15C to 2.
void GrowJuice_KnockAim(u8* arg0, s32 arg1) {
    const f32 limit = 50.0f;
    *(f32*)(arg0 + 0x15C) = 2.0f;
    f32 sign = (arg1 != 0) ? -1.0f : 1.0f;
    s32 idx = Experiment_GetGrade(arg0);
    f32 value = *(f32*)(arg0 + 0x724) + lbl_80346CB0[idx] * sign;
    if (value < -limit) {
        value = -limit;
    } else if (value > limit) {
        value = limit;
    }
    *(f32*)(arg0 + 0x724) = value;
}
}

// 0x800AA684
extern "C" void GrowJuice_DamageHeart(u8* a3) { GrowJuiceHeart_AddTentacleHit(*(u8**)(a3 + 0x94)); }

extern "C" {
// 0x800AA8C0
// Picks one of six slot objects at random among those whose flag at +0x264 is clear, and calls GrowJuiceLauncher_Trigger on it.
void GrowJuice_TriggerRandomLauncher(u8* arg0) {
    s32 freeCount = 0;
    for (s32 k = 0; k < 6; k++) {
        if (*(s32*)(*(u8**)(arg0 + 0xFC + k * 4) + 0x264) == 0) freeCount++;
    }
    if (freeCount > 0) {
        u32 pick = RandomU32() % (u32)freeCount;
        for (s32 k = 0; k < 6; k++) {
            if (*(s32*)(*(u8**)(arg0 + 0xFC + k * 4) + 0x264) == 0) {
                if (pick == 0) {
                    GrowJuiceLauncher_Trigger(*(s32*)(arg0 + 0x98 + k * 4), *(u8**)(arg0 + 0xFC + k * 4));
                    return;
                }
                pick--;
            }
        }
    }
}

// 0x800AA9D4
// Tries each child-list in turn; returns the first result that is not -1 (or -1 if none).
u32 GrowJuice_TestRoundHit(u8* arg0, u8* arg1) {
    s32 i;
    s32 ret;

    for (i = 0; i < 7; i++) {
        ret = GrowJuiceTentacle_TestRoundHit(*(u8**)(arg0 + i * 4 + 0x118), arg1);
        if (ret != -1) {
            return (u32)ret;
        }
    }
    ret = fn_800B2054(*(u8**)(arg0 + 0x90), arg1);
    if (ret != -1) {
        return (u32)ret;
    }
    ret = GrowJuiceHeart_TestRoundHit(*(u8**)(arg0 + 0x94), arg1);
    if (ret != -1) {
        return (u32)ret;
    }
    for (i = 0; i < 6; i++) {
        ret = GrowJuiceLauncher_TestRoundHit(*(u8**)(arg0 + i * 4 + 0x98), arg1);
        if (ret != -1) {
            return (u32)ret;
        }
    }
    for (i = 0; i < 14; i++) {
        u8* o = *(u8**)(arg0 + i * 4 + 0xE0);
        if (*(s32*)(o + 0x264) == 1) {
            ret = GrowJuiceSeed_TestRoundHit(o, arg1);
            if (ret != -1) {
                return (u32)ret;
            }
        }
    }
    return 0xFFFFFFFFu;  // r3 still holds the last (-1) call result
}

// 0x800AAF7C
// Deleting destructor: sets the vtable, zeroes six floats at +0x264..+0x278, runs GrowJuiceProjectile_ReleaseTrails, base-destroys with GameEntity_Delete, frees if del > 0. Returns p.
u8* GrowJuiceProjectile_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        f32 zero = lbl_805FDF98;
        *(void**)(arg0 + 0x0) = gEntityGrowJuiceProjectileVtable;
        *(f32*)(arg0 + 0x264) = zero;
        *(f32*)(arg0 + 0x268) = zero;
        *(f32*)(arg0 + 0x26C) = zero;
        *(f32*)(arg0 + 0x270) = zero;
        *(f32*)(arg0 + 0x274) = zero;
        *(f32*)(arg0 + 0x278) = zero;
        GrowJuiceProjectile_ReleaseTrails(arg0);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800AB028
// Hides the object: runs GrowJuiceProjectile_ReleaseTrails, parks its scene record at (-0, -0, -1) and flags it dirty.
void GrowJuiceProjectile_Hide(u8* obj) {
    GrowJuiceProjectile_ReleaseTrails(obj);
    u8* rec = *(u8**)(obj + 0x4);
    *(f32*)(rec + 0x0) = -0.0f;
    *(f32*)(rec + 0x4) = -0.0f;
    *(f32*)(rec + 0x8) = -1.0f;
    MARK_DIRTY(obj);
}

// 0x800AB0D4
// Zeroes the six cached vector components (+0x264..+0x278) to lbl_805FDF98 and runs GrowJuiceProjectile_ReleaseTrails.
void GrowJuiceProjectile_Reset(u8* arg0) {
    *(f32*)(arg0 + 0x264) = lbl_805FDF98;
    *(f32*)(arg0 + 0x268) = lbl_805FDF98;
    *(f32*)(arg0 + 0x26c) = lbl_805FDF98;
    *(f32*)(arg0 + 0x270) = lbl_805FDF98;
    *(f32*)(arg0 + 0x274) = lbl_805FDF98;
    *(f32*)(arg0 + 0x278) = lbl_805FDF98;
    GrowJuiceProjectile_ReleaseTrails(arg0);
}

// 0x800AB128
// Per-frame update of a two-sided beam: computes the half-width vector perpendicular to the
// beam (towards the camera object when the +0x28C flag is set, else around the vertical axis)
// and feeds the two edge points to the attached trail (+0x290) and strip (+0x294).
void GrowJuiceProjectile_Update(u8* arg0, f32 farg0) {
    Prop_Update(arg0, farg0);
    if (*(u8**)(arg0 + 0x290) == NULL && *(u8**)(arg0 + 0x294) == NULL) return;
    f32 dx = *(f32*)(arg0 + 0x264) - *(f32*)(arg0 + 0x270);
    f32 dy = *(f32*)(arg0 + 0x268) - *(f32*)(arg0 + 0x274);
    f32 dz = *(f32*)(arg0 + 0x26C) - *(f32*)(arg0 + 0x278);
    f32 d[3];
    d[0] = dx;
    d[1] = dy;
    d[2] = dz;
    if (*(u8*)(arg0 + 0x28C) != 0) {
        u8* pos = *(u8**)(arg0 + 4);
        u8* target = *(u8**)(*(u8**)(gScriptCtx + 4) + 4);
        f32 vx = *(f32*)(target + 0x0) - *(f32*)(pos + 0x0);
        f32 vy = *(f32*)(target + 0x4) - *(f32*)(pos + 0x4);
        f32 vz = *(f32*)(target + 0x8) - *(f32*)(pos + 0x8);
        f32 cx = (vy * dz) - (vz * dy);
        f32 cy = (vz * dx) - (vx * dz);
        f32 cz = (vx * dy) - (vy * dx);
        f32 len2 = (cz * cz) + ((cx * cx) + (cy * cy));
        f32 n[3];
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            n[0] = cx * inv;
            n[1] = cy * inv;
            n[2] = cz * inv;
        }
        f32 half = 0.5f * *(f32*)(arg0 + 0x288);
        *(f32*)(arg0 + 0x298) = n[0] * half;
        *(f32*)(arg0 + 0x29C) = n[1] * half;
        *(f32*)(arg0 + 0x2A0) = n[2] * half;
    } else {
        f32 ux = 0.0f;
        f32 uy = 0.0f;
        f32 uz = 1.0f;
        f32 cx = (dy * uz) - (dz * uy);
        f32 cy = (dz * ux) - (dx * uz);
        f32 cz = (dx * uy) - (dy * ux);
        f32 n[3];
        *(f32*)(arg0 + 0x298) = cx;
        *(f32*)(arg0 + 0x29C) = cy;
        *(f32*)(arg0 + 0x2A0) = cz;
        f32 len2 = (cz * cz) + ((cx * cx) + (cy * cy));
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            n[0] = cx * inv;
            n[1] = cy * inv;
            n[2] = cz * inv;
        }
        f32 half = 0.5f * *(f32*)(arg0 + 0x288);
        *(f32*)(arg0 + 0x298) = n[0] * half;
        *(f32*)(arg0 + 0x29C) = n[1] * half;
        *(f32*)(arg0 + 0x2A0) = n[2] * half;
    }
    f32 hi[3];
    f32 lo[3];
    hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
    hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
    hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
    lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
    lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
    lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
    u8* trail = *(u8**)(arg0 + 0x290);
    if (trail != NULL) {
        fn_801C4B90(trail, hi, lo, 0, 0, *(u32*)(*(u8**)trail + 4));
    }
    u8* strip = *(u8**)(arg0 + 0x294);
    if (strip != NULL) {
        EffectBeam_MoveEndpoints(strip, hi, lo);
    }
}

// 0x800AB468
// Moves the sub-object by arg1 times a constant along the direction from the reference point at +0x270..+0x278
// (normalized), keeping the old position in +0x27C..+0x284, and sets the sub-object flags.
void GrowJuiceProjectile_Advance(u8* arg0, f32 arg1) {
    f32 dx = *(f32*)(arg0 + 0x264) - *(f32*)(arg0 + 0x270);
    f32 dy = *(f32*)(arg0 + 0x268) - *(f32*)(arg0 + 0x274);
    f32 dz = *(f32*)(arg0 + 0x26C) - *(f32*)(arg0 + 0x278);
    u8* sub = *(u8**)(arg0 + 0x4);
    f32 p0 = *(f32*)(sub + 0x0);
    f32 p1 = *(f32*)(sub + 0x4);
    f32 p2 = *(f32*)(sub + 0x8);
    f32 s = lbl_805FDFB4 * arg1;
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 nx;
    f32 ny;
    f32 nz;
    if (len2 == lbl_805FDF98) {
        nx = lbl_805FDF98;
        ny = lbl_805FDF98;
        nz = lbl_805FDF98;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        nx = dx * inv;
        ny = dy * inv;
        nz = dz * inv;
    }
    *(f32*)(arg0 + 0x27C) = p0;
    *(f32*)(arg0 + 0x280) = p1;
    *(f32*)(arg0 + 0x284) = p2;
    *(f32*)(sub + 0x0) = p0 + nx * s;
    *(f32*)(sub + 0x4) = p1 + ny * s;
    *(f32*)(sub + 0x8) = p2 + nz * s;
    SetSubFlags(*(u8**)(arg0 + 0x4));
}

// 0x800AB5F8
// Copies two vectors into the cached fields at +0x264 and +0x270..+0x284, copies arg1 into the
// transform at *(+4), sets four flag bits there, then tail-calls GrowJuiceProjectile_SetupSweepBox with id 0x48AA31F8.
void GrowJuiceProjectile_Launch(u8* arg0, u8* arg1, u8* arg2) {
    u8* sub = *(u8**)(arg0 + 0x4);
    *(f32*)(sub + 0x0) = *(f32*)(arg1 + 0x0);
    *(f32*)(sub + 0x4) = *(f32*)(arg1 + 0x4);
    *(f32*)(sub + 0x8) = *(f32*)(arg1 + 0x8);

    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000u;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000u;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000u;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000u;

    *(f32*)(arg0 + 0x264) = *(f32*)(arg2 + 0x0);
    *(f32*)(arg0 + 0x268) = *(f32*)(arg2 + 0x4);
    *(f32*)(arg0 + 0x26c) = *(f32*)(arg2 + 0x8);
    *(f32*)(arg0 + 0x270) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x274) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x278) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0x27c) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x280) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x284) = *(f32*)(arg1 + 0x8);
    GrowJuiceProjectile_SetupSweepBox(arg0, 0x48AA31F8u);
}

// 0x800ABA44
// Releases the two box-shaped handles at +0x290 / +0x294: sends the box (centre +0x27C..,
// half extents +0x298..) to the handle with fn_801C4B90 / EffectBeam_MoveEndpoints, and frees it.
void GrowJuiceProjectile_ReleaseTrails(u8* arg0) {
    f32 hi[3], lo[3];
    if (*(u8**)(arg0 + 0x290) != NULL) {
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        u8* h = *(u8**)(arg0 + 0x290);
        fn_801C4B90(h, hi, lo, 0, 0, *(u32*)(*(u8**)h + 4));
        u8* p = *(u8**)(arg0 + 4);
        hi[0] = *(f32*)(p + 0x0) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(p + 0x4) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(p + 0x8) + *(f32*)(arg0 + 0x2A0);
        p = *(u8**)(arg0 + 4);
        lo[0] = *(f32*)(p + 0x0) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(p + 0x4) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(p + 0x8) - *(f32*)(arg0 + 0x2A0);
        *(f32*)(*(u8**)(arg0 + 0x290) + 0x390) = 0.0f;
        h = *(u8**)(arg0 + 0x290);
        fn_801C4B90(h, hi, lo, 0, 0, *(u32*)(*(u8**)h + 4));
        *(f32*)(*(u8**)(arg0 + 0x290) + 0x390) = 0.0f;
        h = *(u8**)(arg0 + 0x290);
        fn_801C4B90(h, hi, lo, 0, 0, *(u32*)(*(u8**)h + 4));
        EffectTable_FreeTrail(gEffectTable, *(void**)(arg0 + 0x290));
        *(void**)(arg0 + 0x290) = NULL;
        return;
    }
    if (*(u8**)(arg0 + 0x294) != NULL) {
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        EffectBeam_MoveEndpoints(*(u8**)(arg0 + 0x294), hi, lo);
        EffectTable_FreeBeam(gEffectTable, *(void**)(arg0 + 0x294));
        *(void**)(arg0 + 0x294) = NULL;
    }
}

// 0x800AC5F8
// Turns the seed into a tentacle: sends the matching event for its state, resets the state fields,
// places it at (-0, -0, -1) and sets the object's flag bits and the +0x38..0x44 scale to 1.0.
void GrowJuiceSeed_ConvertToTentacle(void* a0_) {
    u8* a0 = (u8*)a0_;
    if (a0 == NULL) return;
    s32 state = *(s32*)(a0 + 0x268);
    if (state == 0) {
        GrowJuiceTentacle_Sprout(*(void**)(a0 + 0x2A0), 0x8EAA2203u);
    } else if (state == 1) {
        GrowJuiceTentacle_Sprout(*(void**)(a0 + 0x2A0), 0x77F143B4u);
    }
    *(s32*)(a0 + 0x264) = 0;
    u8* pos = *(u8**)(a0 + 0x4);
    *(s32*)(a0 + 0x268) = -1;
    *(f32*)(pos + 0x0) = -0.0f;
    *(f32*)(pos + 0x4) = -0.0f;
    *(f32*)(pos + 0x8) = -1.0f;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x10000000;
    u8* scale = *(u8**)(a0 + 0x90);
    *(f32*)(scale + 0x38) = 1.0f;
    *(f32*)(scale + 0x3C) = 1.0f;
    *(f32*)(scale + 0x40) = 1.0f;
    *(f32*)(scale + 0x44) = 1.0f;
}
}

// 0x800AC714
void GrowJuiceSeed_FireSeed(void* a3) {
    if (a3 == 0) return;
    *(s32*)((u8*)a3 + 0x264) = 3;
}

// 0x800AC7F0
s32 GrowJuiceSeed_HitGround(void* a3) {
    if (a3 == 0) return 0;
    f32 y = *(f32*)(*(u8**)((u8*)a3 + 4) + 8);
    if (!(y <= lbl_805FDFC0)) return 0;
    return 1;
}

// 0x800AC820
s32 GrowJuiceSeed_OffTopOfScreen(void* a3) {
    if (a3 == 0) return 0;
    f32 y = *(f32*)(*(u8**)((u8*)a3 + 4) + 8);
    if (!(y >= lbl_805FDFC8)) return 0;
    return 1;
}

// 0x800AD118
s32 GrowJuiceLauncher_GetSoundNumber(void* a3) {
    if (a3 == 0) return 0;
    return *(s32*)((u8*)a3 + 0x270);
}

// 0x800AEC04
void GrowJuiceTentacle_SetVisibleComponents(void* a3, u32 a4) {
    if (a3 == 0) return;
    GrowJuiceTentacle_SetVisibleComponentsImpl((u8*)a3, a4);
}

// 0x800AEC14
void GrowJuiceTentacle_SetStageTimeout(void* a3, u32 a4) {
    if (a3 == 0) return;
    GrowJuiceTentacle_SetStageTimeoutImpl((u8*)a3, a4);
}

// 0x800AEC24
void GrowJuiceTentacle_ClearStageTimeout(void* a3) {
    if (a3 == 0) return;
    f32 v = lbl_805FE03C;
    *((u8*)a3 + 0x364) = 0;
    *(f32*)((u8*)a3 + 0x36C) = v;
    *(f32*)((u8*)a3 + 0x368) = v;
}

// 0x800AEE44
void GrowJuiceTentacle_SetHeadSizeAsStarting(void* a3) {
    if (a3 == 0) return;
    u8* src = *(u8**)((u8*)a3 + 0x26C);
    if (src == 0) return;
    *(f32*)((u8*)a3 + 0x270) = *(f32*)(src + 8);
    *(f32*)((u8*)a3 + 0x274) = *(f32*)(src + 12);
    *(f32*)((u8*)a3 + 0x278) = *(f32*)(src + 16);
}

extern "C" {
// 0x800AEF04
// Returns 1 when GrowJuiceTentacle_SweepParts(arg0 + 0x27C, ...) is not -1, else 0.
u32 GrowJuiceTentacle_TestHitPoint(u8* arg0, s32 arg1, s32 arg2) {
    s32 t = GrowJuiceTentacle_SweepParts(arg0 + 0x27C, arg1, arg2);
    return ((u32)((-1 - t) | (t + 1))) >> 31;
}

// 0x800AFBEC
// Keeps the three attached effect objects (+0x288/+0x28C/+0x290) on the owner, spawns the queued
// effect (+0x294) into a free slot (+0x298..) and ticks the active slots.
void GrowJuiceWeapon_UpdateRounds(u8* arg0, f32 dt) {
    u8* o = *(u8**)(arg0 + 0x288);
    if (o != NULL) CopyPlacement(arg0, o);
    o = *(u8**)(arg0 + 0x28C);
    if (o != NULL) CopyPlacement(arg0, o);
    o = *(u8**)(arg0 + 0x290);
    if (o != NULL) CopyPlacement(arg0, o);

    if (*(s32*)(arg0 + 0x294) != 0) {
        for (s32 i = 0; i < 5 && *(s32*)(arg0 + 0x294) != 0; i++) {
            u8* slot = arg0 + i * 4;
            if (*(s32*)(slot + 0x298) != 0) continue;
            u8* cam = fn_8006FBDC();
            *(void**)(slot + 0x298) = *(void**)(arg0 + 0x294);
            u8* tbl = arg0 + 0x94;
            u8* entry = *(u8**)(tbl + 0x4) + (u32)AttachedEffects_FindRecord(tbl, 0xCD7726D5u) * 0xC8;
            f32 pt[3];
            f32 out[3];
            pt[0] = *(f32*)(entry + 0x5C);
            pt[1] = *(f32*)(entry + 0x60);
            pt[2] = *(f32*)(entry + 0x64);
            GrowJuice_GetAimPoint((u8*)out, cam, entry);
            GrowJuiceProjectile_Launch(*(u8**)(arg0 + 0x294), (u8*)pt, (u8*)out);
            *(void**)(arg0 + 0x294) = NULL;
        }
    }
    for (s32 i = 0; i < 5; i++) {
        u8* eff = *(u8**)(arg0 + i * 4 + 0x298);
        if (eff != NULL) GrowJuiceProjectile_Advance(eff, dt);
    }
}
}

// 0x800B0460
void GrowJuiceWeapon_LoadedIntoChamber(void* a3, void* a4) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    *(s32*)((u8*)a3 + 0x28C) = *(s32*)((u8*)a3 + 0x288);
    *(s32*)((u8*)a3 + 0x288) = 0;
}

// 0x800B0484
void GrowJuiceWeapon_RoundInFlight(void* a3, void* a4) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    *(s32*)((u8*)a3 + 0x294) = *(s32*)((u8*)a3 + 0x290);
    *(s32*)((u8*)a3 + 0x290) = 0;
}

extern "C" {
// 0x800B0D08
// Round-slot bookkeeping while the loader state (+0x298) is 1: pulls a ready round into the
// current slot, shifts the loaded rounds along, clears the state once all five are filled, then
// keeps every loaded/queued round object on the owner's transform.  (Takes no float argument.)
void GrowJuiceWeaponBase_UpdateReload(u8* arg0) {
    if (*(s32*)(arg0 + 0x298) == 1) {
        if (*(s32*)(arg0 + 0x2A0) == 0 && *(s32*)(arg0 + 0x2B4) == 0) {
            s32 first;
            if (*(s32*)(arg0 + 0x2C8) != 0) first = 0;
            else if (*(s32*)(arg0 + 0x2CC) != 0) first = 1;
            else if (*(s32*)(arg0 + 0x2D0) != 0) first = 2;
            else if (*(s32*)(arg0 + 0x2D4) != 0) first = 3;
            else if (*(s32*)(arg0 + 0x2D8) != 0) first = 4;
            else first = -1;
            u8* src = arg0 + first * 4;
            *(void**)(arg0 + 0x2B4) = *(void**)(src + 0x2C8);
            *(void**)(src + 0x2C8) = NULL;
            GrowJuice_SendEventOnce(*(void**)(arg0 + 0x2B4), 0xA61CF023u);
        }
        for (s32 s = 3; s >= 0; s--) {
            u8* q = arg0 + s * 4;
            if (*(s32*)(q + 0x2A0) != 0 && *(s32*)(q + 0x2A4) == 0 && *(s32*)(q + 0x2B8) == 0) {
                if (s + 1 == 4) GrowJuice_SendEventOnce(arg0, 0xA61CF023u);
                GrowJuice_SendEventOnce(*(void**)(q + 0x2A0), 0xA61CF023u);
                *(void**)(q + 0x2B8) = *(void**)(q + 0x2A0);
                *(void**)(q + 0x2A0) = NULL;
            }
        }
        if (*(s32*)(arg0 + 0x2A0) != 0 && *(s32*)(arg0 + 0x2A4) != 0 && *(s32*)(arg0 + 0x2A8) != 0 &&
            *(s32*)(arg0 + 0x2AC) != 0 && *(s32*)(arg0 + 0x2B0) != 0) {
            *(s32*)(arg0 + 0x298) = 0;
        }
    }
    for (s32 i = 0; i < 5; i++) {
        u8* slot = arg0 + i * 4;
        u8* round = *(u8**)(slot + 0x2A0);
        if (round != NULL && i < 4) CopyPlacement(arg0, round);
        u8* queued = *(u8**)(slot + 0x2B4);
        if (queued != NULL) CopyPlacement(arg0, queued);
    }
}
}

// 0x800B1390
void GrowJuiceWeaponBase_LoadedInSlot(void* a3, void* a4, s32 a5) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    u8* slot = (u8*)a3 + a5 * 4;
    *(s32*)(slot + 0x2B4) = 0;
    *(void**)(slot + 0x2A0) = a4;
}

extern "C" {
// 0x800B1AD0
// Sweeps the sphere of arg1 (moved from +0x20 to +0x14, radius +0x3C) against the enabled spheres
// in the lists hanging off arg0+0x8C. Returns 1 and the hit sphere centre in out, else 0 and zeros.
s32 GrowJuiceHeart_TestHitPoint(u8* arg0, u8* arg1, f32* out) {
    f32 mx = *(f32*)(arg1 + 0x14) - *(f32*)(arg1 + 0x20);
    f32 my = *(f32*)(arg1 + 0x18) - *(f32*)(arg1 + 0x24);
    f32 mz = *(f32*)(arg1 + 0x1C) - *(f32*)(arg1 + 0x28);
    u8* grp = *(u8**)(arg0 + 0x8C);
    if (grp != NULL) {
        u32 nlists = *(u32*)(grp + 0x10);
        for (u32 i = 0; i < nlists; i++) {
            u8* list = (*(u8***)(grp + 0xC))[i];
            if (list == NULL) continue;
            u32 n = *(u32*)(list + 0x28);
            for (u32 j = 0; j < n; j++) {
                u8* e = (*(u8***)(list + 0x24))[j];
                if (*(s32*)(e + 0xC) != 0) continue;
                f32 dx = *(f32*)(e + 0x14) - *(f32*)(arg1 + 0x20);
                f32 dy = *(f32*)(e + 0x18) - *(f32*)(arg1 + 0x24);
                f32 dz = *(f32*)(e + 0x1C) - *(f32*)(arg1 + 0x28);
                f32 r = *(f32*)(e + 0x3C) + *(f32*)(arg1 + 0x3C);
                f32 nx = lbl_805FE0B0 - mx;
                f32 ny = lbl_805FE0B0 - my;
                f32 nz = lbl_805FE0B0 - mz;
                f32 c = ((dz * dz) + ((dx * dx) + (dy * dy))) - (r * r);
                f32 t = lbl_805FE0B0;
                s32 ok;
                if (c < lbl_805FE0B0) {
                    ok = 1;  // already overlapping
                } else {
                    f32 a = (nz * nz) + ((nx * nx) + (ny * ny));
                    if (a < lbl_805FE0C4) {
                        ok = 0;
                    } else {
                        f32 b = (nz * dz) + ((nx * dx) + (ny * dy));
                        if (b >= lbl_805FE0B0) {
                            ok = 0;
                        } else {
                            f32 disc = (b * b) - (a * c);
                            if (disc < lbl_805FE0B0) {
                                ok = 0;
                            } else {
                                if (disc != lbl_805FE0B0) t = (f32)sqrt((f64)disc);
                                ok = 1;
                                t = (-b - t) / a;
                            }
                        }
                    }
                }
                if (ok != 0 && t <= lbl_805FE0BC) {
                    if (out != NULL) {
                        out[0] = *(f32*)(e + 0x14);
                        out[1] = *(f32*)(e + 0x18);
                        out[2] = *(f32*)(e + 0x1C);
                    }
                    return 1;
                }
            }
        }
    }
    if (out != NULL) {
        out[0] = lbl_805FE0B0;
        out[1] = lbl_805FE0B0;
        out[2] = lbl_805FE0B0;
    }
    return 0;
}
}

// 0x800B1D90
extern "C" f32 GrowJuiceHeart_GetLevel(u8* a3) {
    return *(f32*)(a3 + 0x268);
}

extern "C" {
// 0x800B1D98
// Three-state hysteresis on the float at +0x268 (state at +0x26C): rising past 0.6/0.9 steps the
// state up, falling below 0.5/0.7 steps it down; each change sends an event to both objects.
void GrowJuiceHeart_UpdateStage(u8* arg0) {
    s32 state = *(s32*)(arg0 + 0x26c);
    if (state == 0) {
        if (*(f32*)(arg0 + 0x268) >= 0.6f) {
            GrowJuice_SendEventOnce(arg0, 0x8EAA2203u);
            GrowJuice_SendEventOnce(*(void**)(arg0 + 0x264), 0x8EAA2203u);
            *(s32*)(arg0 + 0x26c) = 1;
        }
    } else if (state == 1) {
        f32 v = *(f32*)(arg0 + 0x268);
        if (v >= 0.9f) {
            GrowJuice_SendEventOnce(arg0, 0x8EAA2203u);
            GrowJuice_SendEventOnce(*(void**)(arg0 + 0x264), 0x8EAA2203u);
            *(s32*)(arg0 + 0x26c) = 2;
        } else if (v <= 0.5f) {
            GrowJuice_SendEventOnce(arg0, 0x36BCBA77u);
            GrowJuice_SendEventOnce(*(void**)(arg0 + 0x264), 0x36BCBA77u);
            *(s32*)(arg0 + 0x26c) = 0;
        }
    } else if (state == 2) {
        if (*(f32*)(arg0 + 0x268) <= 0.7f) {
            GrowJuice_SendEventOnce(arg0, 0x36BCBA77u);
            GrowJuice_SendEventOnce(*(void**)(arg0 + 0x264), 0x36BCBA77u);
            *(s32*)(arg0 + 0x26c) = 1;
        }
    }
}
}

#include <stdint.h>

extern "C" {
void* ScreenSetFindWidget(void* set, u32 hash);                     // 0x80198E34

void* ScreenSetsCurrent(void* sets);                                // 0x8018D1E4

void* UIWidgetFindChild(void* widget, u32 hash);

void* Lab_GetHudConfig(void);                                            // 0x800701A4 (jump table; per-lab-state HUD config or NULL)

extern "C++" void* gScreenSets;         // 0x805FB654

typedef void (*WFn)(void* self, s32 a);

typedef void (*SetupVFn)(void* self, f32 a, f32 b, f32 c);

u8*    ExperimentBase_Construct(u8* self, s32 type);                // 0x8006FA74 (base ctor, returns self)

void   fn_80075264(u8* p, s32 v);                      // 0x80075264

void   GrowJuice_SetupZone(u8* p);                             // 0x800A81A8

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                      // 0x801F61AC

void   DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                      // 0x801F94B0

void GameFlowSignal(s32 id, s32 arg1, s32 arg2);            // 0x8000C7F4

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);            // 0x800690D4 (base ctor)

void GrowJuice_PickRandomPose(u8* p, f32* a, f32 dt);  // 0x800AC390

void* ExperimentHud_FindWidget(void);
}

typedef s32  (*VirtIntFn)(u8*, s32);

extern "C" {
// Looks up the HUD screen widget with the given name hash if the current lab state's HUD
// config has `flag` set; NULL otherwise.
static u8* HudScreen(u32 flag, u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return NULL;
    u8* cfg = (u8*)Lab_GetHudConfig();
    if (cfg == NULL) return NULL;
    if (*(u32*)(cfg + 0x10) & flag) return (u8*)ScreenSetFindWidget(set, hash);
    return NULL;
}

// Widget vtable (pointer at +0x138): slot +0x2C show, +0x30 hide, both (widget, mode).
static inline void WidgetShow(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x2C))(w, a); }

static inline void WidgetHide(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x30))(w, a); }

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Sends event 0xC608C842 to obj. The guard bit 0 of the block at obj+4 (+0x20)
// is set while the event is sent, then cleared again when this call set it.
static void SendGuardedEvent(u8* obj) {
    u8* sub = *(u8**)(obj + 0x4);
    s32 flags = *(s32*)(sub + 0x20);

    if (!(flags & 1)) {
        *(s32*)(sub + 0x20) = flags | 1;
        EventSend(gEventMgr, obj, NULL, 0xC608C842u, 0, 0, 1, 0);
        sub = *(u8**)(obj + 0x4);
        *(s32*)(sub + 0x20) &= ~1;
    } else {
        EventSend(gEventMgr, obj, NULL, 0xC608C842u, 0, 0, 1, 0);
    }
}

// Zone record of the current world block: *(world + 0x1A4) + gZoneResourceSize.
static u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}
}

extern "C" {
// 0x80071838
// arg1 == 1 shows widget 0xA514AA6B and hides 0xF0414F47, otherwise the reverse; then hides
// 0xAEE238D4 and 0xFBB7DDF8.
void GrowJuice_ShowModeWidget(u8* arg0, u32 arg1) {
    u8* screen = HudScreen(0x4000, 0x4AD84AA2);
    if (screen == NULL) return;
    u8* a = (u8*)UIWidgetFindChild(screen, 0xF0414F47);
    u8* b = (u8*)UIWidgetFindChild(screen, 0xA514AA6B);
    if (arg1 == 1) {
        WidgetShow(b, 2);
        WidgetHide(a, 2);
    } else {
        WidgetHide(b, 2);
        WidgetShow(a, 2);
    }
    WidgetHide((u8*)UIWidgetFindChild(screen, 0xAEE238D4), 2);
    WidgetHide((u8*)UIWidgetFindChild(screen, 0xFBB7DDF8), 2);
}

// 0x800A79A0
// Constructor: base init (type 7), clears the state block, sets vtable gGrowJuiceExperimentVtable, builds the two
// sub-objects at +0x160 / +0x21C (registered with the global list), difficulty-scaled value at +0x150.
u8* GrowJuice_Construct(u8* arg0) {
    s32 i;
    s8 mask[3];
    ExperimentBase_Construct(arg0, 7);
    *(s32*)(arg0 + 0x90) = 0;
    *(void**)(arg0 + 0x4) = gGrowJuiceExperimentVtable;
    for (i = 0x94; i <= 0x15C; i += 4) *(s32*)(arg0 + i) = 0;
    ScreenspacePositionDetector_Construct(arg0 + 0x160, *(s32*)(gScriptCtx + 0x38));
    DirectionalSpikeRecognizer_Construct(arg0 + 0x21C, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(arg0 + 0x6A0) = 0.0f;
    *(s32*)(arg0 + 0x6A4) = 0;
    *(s32*)(arg0 + 0x6A8) = 0;
    for (i = 0x6AC; i <= 0x6FC; i += 4) *(f32*)(arg0 + i) = 0.0f;
    // identity-style block at +0x700, then 0,0,0 and (320, 240, 1) at +0x720..+0x734
    *(f32*)(arg0 + 0x700) = 1.0f;
    *(f32*)(arg0 + 0x704) = 0.0f;
    *(f32*)(arg0 + 0x708) = 0.0f;
    *(f32*)(arg0 + 0x70C) = 0.0f;
    *(f32*)(arg0 + 0x710) = 1.0f;
    *(f32*)(arg0 + 0x714) = 0.0f;
    *(f32*)(arg0 + 0x718) = 0.0f;
    *(f32*)(arg0 + 0x71C) = 0.0f;
    *(f32*)(arg0 + 0x720) = 0.0f;
    *(f32*)(arg0 + 0x724) = 0.0f;
    *(f32*)(arg0 + 0x728) = 0.0f;
    *(f32*)(arg0 + 0x72C) = 320.0f;
    *(f32*)(arg0 + 0x730) = 240.0f;
    *(f32*)(arg0 + 0x734) = 1.0f;
    // (the original also fills a dead stack matrix here)
    (*(SetupVFn*)(*(u8**)(arg0 + 0x4) + 0x54))(arg0, 320.0f, 1.0f, 0.0f);
    GrowJuice_SetupZone(arg0);
    *(f32*)(arg0 + 0x6A0) = 70.0f;
    *(f32*)(arg0 + 0x150) = lbl_80346CF0[Experiment_GetGrade(NULL)];
    fn_801F8F34(arg0 + 0x21C, 0.1f);
    fn_801F8FA0(arg0 + 0x21C, 0.3f);
    mask[0] = 0;
    mask[1] = -1;
    mask[2] = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x21C, mask, 1);
    *(s32*)(arg0 + 0x2B4) = 1;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x160);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x21C);
    EnsureVoiceHandle();
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
    fn_80075264(arg0, 0x37D);
    *(s32*)(arg0 + 0x8) = 0x3E4;
    *(s32*)(arg0 + 0xC) = 0x3E5;
    *(u32*)(arg0 + 0x30) = 0x2A0BD86Fu;
    *(u32*)(arg0 + 0x34) = 0xB30289D5u;
    return arg0;
}

// 0x800A8ED4
// Refreshes the two header widgets, then for each flagged zone object whose type code matches
// one of the known values sends the event (bit 0 of its flags is toggled around the send).
void GrowJuice_OnGameplayEnter(u8* p) {
    void* r18 = ExperimentHud_FindWidget();
    if (r18 != NULL) {
        *(void**)(p + 0x6A8) = UIWidgetFindChild(r18, 0x13902A64u);
        *(void**)(p + 0x6A4) = UIWidgetFindChild(r18, 0x7D3AC4FAu);
    }

    u8* zone0 = ZoneRecord();
    s32 total = *(s32*)(zone0 + 0x94) + *(s32*)(zone0 + 0x98);
    s32 off = 0;
    s32 off4 = 0;
    for (s32 i = 0; i < total; i++, off += 0x40, off4 += 4) {
        u8* z = ZoneRecord();
        u8* e;
        u8* obj;
        if (i < *(s32*)(z + 0x94)) {
            obj = *(u8**)(*(u8**)(z + 0x120) + off4);
            e = *(u8**)(z + 0x8C) + off;
        } else {
            s32 j = i - *(s32*)(z + 0x94);
            obj = *(u8**)(*(u8**)(z + 0x12C) + j * 4);
            e = *(u8**)(z + 0x90) + j * 0x40;
        }
        if ((*(u32*)(e + 0x1C) & 0x40) == 0) continue;
        if (obj == NULL) continue;

        // Type codes are compared as signed s32, as the asm does with cmpw.
        const s32 kA = 0x0BE4259C;
        const s32 kB = (s32)0xBAC5C3F2u;
        const s32 kC = (s32)0x861FD133u;
        const s32 kD = (s32)0xDCF3BBECu;
        const s32 kE = 0x7EABE956;
        const s32 kF = 0x6D3BDFAA;
        u8* o9c = *(u8**)(obj + 0x9C);
        s32 t = (o9c != NULL) ? *(s32*)(o9c + 0x8) : 0;
        bool hit;
        if (t == kA) {
            hit = true;
        } else if (t > kA) {
            hit = (t == kE) || (t < kE && t == kF);
        } else if (t == kB) {
            hit = true;
        } else if (t > kB) {
            hit = (t == kD);
        } else {
            hit = (t == kC);
        }
        if (!hit) continue;

        u8* q = *(u8**)(obj + 0x4);
        if ((*(u32*)(q + 0x20) & 1) == 0) {
            *(u32*)(q + 0x20) |= 1u;
            EventSend(gEventMgr, obj, NULL, 0xF15918A6u, 0, 0, 1, 0);
            u8* q2 = *(u8**)(obj + 0x4);
            *(u32*)(q2 + 0x20) &= ~1u;
        } else {
            EventSend(gEventMgr, obj, NULL, 0xF15918A6u, 0, 0, 1, 0);
        }
    }
    GrowJuiceWeaponBase_StartReload(*(u8**)(p + 0xB4));
}

// 0x800A9508
// Tail call: virtual slot 0x30 of the object at +0x138 of the sub-object at +0x6A4, called with (sub, 2).
s32 GrowJuice_OnGameplayExit(u8* arg0) {
    u8* sub = *(u8**)(arg0 + 0x6A4);
    return (*(VirtIntFn*)(*(u8**)(sub + 0x138) + 0x30))(sub, 2);
}

// 0x800A9520
void GrowJuice_BeginSuccess(u8* p) {
    *(f32*)(p + 0x8C) = lbl_805FDF18;
    SendGuardedEvent(*(u8**)(p + 0x90));
    SendGuardedEvent(*(u8**)(p + 0x94));
}

// 0x800A9658
// Adds dt to the timer at +0x8c; when it reaches lbl_805FDF1C, signals the game flow.
void GrowJuice_UpdateSuccess(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FDF1C) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

// 0x800A9690
void GrowJuice_BeginFailure(u8* p) {
    *(f32*)(p + 0x8C) = lbl_805FDF18;
    SendGuardedEvent(*(u8**)(p + 0x90));
    SendGuardedEvent(*(u8**)(p + 0x94));
}

// 0x800A97C8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FDF60, signals the game flow.
void GrowJuice_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FDF60) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}
}

// Without the sub-record at +0x94 the constant comes back.
// 0x800A9B7C
extern "C" f32 GrowJuice_GetScore(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x94);
    if (sub == 0) return lbl_805FDF18;
    return GrowJuiceHeart_GetLevel(sub);
}

extern "C" {
// 0x800AA7A8
// Picks one of the 7 entries whose two linked sub-objects are both inactive (random choice) and
// blends its position with a fraction of the 0x6A0 timer, then calls GrowJuice_PickRandomPose on it.
void GrowJuice_PickFreeSpawnEntry(u8* arg0) {
    s32 count = 0;
    s32 i;
    u32 target;

    for (i = 0; i < 7; i++) {
        u8* e = arg0 + i * 4;
        if (*(s32*)(*(u8**)(e + 0x118) + 0x264) == 0 && *(s32*)(*(u8**)(e + 0xE0) + 0x264) == 0) {
            count += 1;
        }
    }
    if (count > 0) {
        target = RandomU32() % (u32)count;
        for (i = 0; i < 7; i++) {
            u8* e = arg0 + i * 4;
            if (*(s32*)(*(u8**)(e + 0x118) + 0x264) == 0 && *(s32*)(*(u8**)(e + 0xE0) + 0x264) == 0) {
                if (target == 0) {
                    f32 frac = *(f32*)(arg0 + 0x6A0) / lbl_805FDF28;
                    u8* src = *(u8**)(*(u8**)(e + 0x118) + 0x4);
                    f32 pos[3];
                    pos[0] = *(f32*)(src + 0x0);
                    pos[1] = *(f32*)(src + 0x4);
                    pos[2] = *(f32*)(src + 0x8);
                    // r6 is not set before the call: passed as 0.
                    GrowJuice_PickRandomPose(*(u8**)(e + 0xE0), pos, lbl_805FDF1C - frac); /* asm also sets r5/r6/f2: unused by the callee */
                    return;
                }
                target -= 1;
            }
        }
    }
}

// 0x800AAEE8
// Constructor: base ctor, vtable gEntityGrowJuiceProjectileVtable, zeroes the float fields 0x264..0x284 and the
// integer fields 0x290/0x294. Returns the object.
void* GrowJuiceProjectile_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(f32*)(p + 0x264) = 0.0f;
    *(void**)(p + 0x0) = gEntityGrowJuiceProjectileVtable;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(s32*)(p + 0x290) = 0;
    *(s32*)(p + 0x294) = 0;
    return p;
}

// 0x800B20A4
// Swept sphere test: moves arg1 (previous position +0x20.., current +0x14.., radius +0x3C)
// against every sphere (centre +0x14.., radius +0x3C, skipping those with +0xC != 0) of every
// group in the list at +0x8C of arg0 (groups: +0x28 count, +0x24 items; list: +0x10 count,
// +0xC groups). Returns 1 on a hit with t <= 1 and writes the hit sphere centre to arg2
// (if non-null); otherwise zeroes arg2 and returns 0.
s32 GrowJuice_SweepSphereVsGroups(u8* arg0, u8* arg1, f32* arg2) {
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
}

extern "C" {
void Quat_GetMatrixAxis(f32* out, u8* quat);         // 0x801455E0

void fn_80146180(void* quat, const Vec3* axis, f32 angle);  // 0x80146180

u8* EffectTable_FindDef(u8* table, u32 key);          // 0x801C3DB8

void* EffectTable_Spawn(u8* table, u8* entry);      // 0x801C3F6C

void EffectTrail_Restart(u8* obj);                    // 0x801C42A8

void EffectBeam_Start(u8* a);                       // 0x801C5C60

void EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b);    // 0x801C5C74

extern f32 lbl_805FDF9C;  // 1.0

extern f32 lbl_805FDFB0;  // 0.5

extern f32 lbl_805FDFB8;  // 2.0

extern f32 lbl_805FDFC4;  // 1.0

extern f32 lbl_805FDFCC;

extern f32 lbl_805FDFD0;

extern f32 lbl_805FDFD4;  // 10.0

extern f32 lbl_805FDFD8;  // 35.0
}

extern u8* gTrackedActor;                     // 0x805FB120 (tracked actor)

extern "C" {
extern f32 lbl_805FDF90;     // 0.01f
}

typedef void (*SlotFn_vv)(u8*, f32*, f32*);

typedef void (*SlotFn_f)(u8*, f32);

extern "C" {
// Sets the three "moved" flags on the owner's transform record (+4), as the asm does one by one.
static void MarkMoved(u8* arg0) {
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
}
}

extern "C" {
// 0x800AA2D0
// Rotates the two aim quats (+0x6F4, +0x704) about Z by the angle change (arg 3, f1 unused),
// recomputes both end points from their Y axes and moves the tracked actor towards them.
void GrowJuice_RotateAim(u8* arg0, f32 dt, f32 angle) {
    f32 p98[3];
    f32 p8c[3];
    p98[0] = *(f32*)(arg0 + 0x6D0) + lbl_805FDF18;
    p98[1] = *(f32*)(arg0 + 0x6D4) + lbl_805FDF18;
    p98[2] = *(f32*)(arg0 + 0x6D8) + *(f32*)(arg0 + 0x6E4);
    p8c[0] = *(f32*)(arg0 + 0x6D0) + lbl_805FDF18;
    p8c[1] = *(f32*)(arg0 + 0x6D4) + lbl_805FDF18;
    p8c[2] = *(f32*)(arg0 + 0x6D8) + *(f32*)(arg0 + 0x6F0);

    f32 diff = angle - *(f32*)(arg0 + 0x720);
    if (fabsf(diff) > lbl_805FDF18) {
        Vec3 axisA = { lbl_805FDF18, lbl_805FDF18, lbl_805FDF1C };
        fn_80146180(arg0 + 0x6F4, &axisA, diff);
        Vec3 axisB = { lbl_805FDF18, lbl_805FDF18, lbl_805FDF1C };
        fn_80146180(arg0 + 0x704, &axisB, diff);
    }
    *(f32*)(arg0 + 0x720) = angle;

    Vec3 d1 = QuatGetAxisY((const Quat*)(arg0 + 0x6F4));
    f32 len1 = *(f32*)(arg0 + 0x714);
    p98[0] = p98[0] + d1.x * len1;
    p98[1] = p98[1] + d1.y * len1;
    p98[2] = p98[2] + d1.z * len1;

    Vec3 d2 = QuatGetAxisY((const Quat*)(arg0 + 0x704));
    f32 len2 = *(f32*)(arg0 + 0x718);
    f32 e0 = p8c[0] + d2.x * len2;
    f32 e1 = p8c[1] + d2.y * len2;
    f32 e2 = p8c[2] + d2.z * len2;
    p8c[0] = e0;
    p8c[1] = e1;
    p8c[2] = e2;

    if (gTrackedActor != NULL) {
        f32 dx = *(f32*)(arg0 + 0x6D0) - p98[0];
        f32 dy = *(f32*)(arg0 + 0x6D4) - p98[1];
        f32 dz = *(f32*)(arg0 + 0x6D8) - p98[2];
        u8* t = *(u8**)(gTrackedActor + 4);
        *(f32*)(t + 0x0) = e0 + dx * lbl_805FDF90;
        *(f32*)(t + 0x4) = e1 + dy * lbl_805FDF90;
        *(f32*)(t + 0x8) = e2 + dz * lbl_805FDF90;
        MarkXformDirty(*(u8**)(gTrackedActor + 4));
    }

    u8* a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_vv*)(*(u8**)a + 0x2C))(a, p8c, p98);
    a = *(u8**)(gScriptCtx + 8);
    (*(SlotFn_f*)(*(u8**)a + 0x98))(a, lbl_805FDF18);
}

// 0x800AB6A0
// Sets up a sweep box from the endpoints at +0x264/+0x270: length 2*field14, a perpendicular
// extent (normalized cross with the up vector scaled by half the length), then looks up the
// scene entry for arg1 and pushes the box corners into its collision shape.
// (The original has an unreachable first path, skipped by a branch; omitted.)
void GrowJuiceProjectile_SetupSweepBox(u8* arg0, u32 arg1) {
    f32 zero = lbl_805FDF98;
    f32 one = lbl_805FDF9C;
    f32 dx = *(f32*)(arg0 + 0x264) - *(f32*)(arg0 + 0x270);
    f32 dy = *(f32*)(arg0 + 0x268) - *(f32*)(arg0 + 0x274);
    f32 dz = *(f32*)(arg0 + 0x26C) - *(f32*)(arg0 + 0x278);
    *(f32*)(arg0 + 0x288) = lbl_805FDFB8 * *(f32*)(arg0 + 0x14);
    *(u8*)(arg0 + 0x28C) = 0;

    f32 cx = dy * one - dz * zero;
    f32 cy = dz * zero - dx * one;
    f32 cz = dx * zero - dy * zero;
    *(f32*)(arg0 + 0x298) = cx;
    *(f32*)(arg0 + 0x29C) = cy;
    *(f32*)(arg0 + 0x2A0) = cz;
    f32 len2 = cz * cz + (cx * cx + cy * cy);
    f32 nx, ny, nz;
    if (zero == len2) {
        nx = ny = nz = zero;
    } else {
        // The original refines frsqrte twice; the result is 1 / sqrt to float precision.
        f32 r = (f32)(1.0 / sqrt((f64)len2));
        nx = cx * r;
        ny = cy * r;
        nz = cz * r;
    }
    f32 half = lbl_805FDFB0 * *(f32*)(arg0 + 0x288);
    *(f32*)(arg0 + 0x298) = nx * half;
    *(f32*)(arg0 + 0x29C) = ny * half;
    *(f32*)(arg0 + 0x2A0) = nz * half;

    u8* entry = EffectTable_FindDef(gEffectTable, arg1);
    if (entry == NULL) return;
    if (*(s32*)(entry + 0x4C) != 0) {
        *(void**)(arg0 + 0x294) = EffectTable_Spawn(gEffectTable, entry);
    } else {
        *(void**)(arg0 + 0x290) = EffectTable_Spawn(gEffectTable, entry);
    }
    u8* shape = *(u8**)(arg0 + 0x290);
    if (shape != NULL) {
        f32 hi[3], lo[3];
        EffectTrail_Restart(shape);
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        shape = *(u8**)(arg0 + 0x290);
        fn_801C4B90(shape, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)shape + 4)));
        shape = *(u8**)(arg0 + 0x290);
        fn_801C4B90(shape, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)shape + 4)));
        return;
    }
    u8* shape2 = *(u8**)(arg0 + 0x294);
    if (shape2 != NULL) {
        f32 hi[3], lo[3];
        EffectBeam_Start(shape2);
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        EffectBeam_SetEndpoints(*(u8**)(arg0 + 0x294), hi, lo);
    }
}

// 0x800AC0F0
// Per-frame update of the flying object: state 1 lifts it with gravity-like drag and spins it,
// raising by the clamped height fraction; state 3 pushes it along its rotation axis.
void GrowJuiceSeed_Update(u8* arg0, f32 dt) {
    s32 state = *(s32*)(arg0 + 0x264);
    if (state == 1) {
        u8* pos = *(u8**)(arg0 + 0x4);
        s32 mode = *(s32*)(arg0 + 0x268);
        f32 px = *(f32*)(pos + 0x0);
        f32 py = *(f32*)(pos + 0x4);
        f32 pz = *(f32*)(pos + 0x8);
        f32 v = *(f32*)(arg0 + 0x26C) * dt;
        *(f32*)(arg0 + 0x294) = px;
        *(f32*)(arg0 + 0x298) = py;
        *(f32*)(arg0 + 0x29C) = pz;
        if (mode == 0) {
            v -= lbl_805FDFCC * *(f32*)(arg0 + 0x270) * dt;
        } else if (mode == 1) {
            v -= lbl_805FDFD0 * *(f32*)(arg0 + 0x270) * dt;
        }
        *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x270) + dt;
        f32 axis[3];
        axis[0] = lbl_805FDFC0;
        axis[1] = lbl_805FDFC0;
        axis[2] = lbl_805FDFC4;
        pz += v;
        fn_80146180(arg0 + 0x278, (const Vec3*)axis, *(f32*)(arg0 + 0x274) * dt);
        f32 frac = pz / lbl_805FDFD4;
        f32 clamped;
        if (frac < lbl_805FDFC0) {
            clamped = lbl_805FDFC0;
        } else if (frac > lbl_805FDFC4) {
            clamped = lbl_805FDFC4;
        } else {
            clamped = frac;
        }
        Vec3 up = QuatGetAxisY((const Quat*)(arg0 + 0x278));
        f32 ox = up.x * clamped;
        f32 oy = up.y * clamped;
        f32 oz = up.z * clamped;
        pos = *(u8**)(arg0 + 0x4);
        *(f32*)(pos + 0x0) = *(f32*)(arg0 + 0x288) + ox;
        *(f32*)(pos + 0x4) = *(f32*)(arg0 + 0x28C) + oy;
        *(f32*)(pos + 0x8) = pz + oz;
        MarkMoved(arg0);
    } else if (state == 3) {
        f32 step = lbl_805FDFD8 * dt;
        f32 dir[3];
        Quat_GetMatrixAxis(dir, *(u8**)(arg0 + 0x4) + 0xC);
        u8* pos = *(u8**)(arg0 + 0x4);
        f32 nx = *(f32*)(pos + 0x0) + dir[0] * step;
        f32 ny = *(f32*)(pos + 0x4) + dir[1] * step;
        f32 nz = *(f32*)(pos + 0x8) + dir[2] * step;
        *(f32*)(pos + 0x0) = nx;
        *(f32*)(pos + 0x4) = ny;
        *(f32*)(pos + 0x8) = nz;
        MarkMoved(arg0);
    }
}
}

#include "engine/engine.h"

extern "C" {
void* NodePool_AllocItem(void* p);                              // 0x801EB94C

void  EffectBeam_Init(u8* node, u8* src);                    // 0x801C5AAC

extern u8 lbl_805FB6F8;                                  // 0x805FB6F8

extern f32 lbl_805FFCB4;                                 // 0x805FFCB4

extern f32 lbl_805FFCB8;                                 // 0x805FFCB8

extern f32 lbl_805FFCD0;                                 // 0x805FFCD0

extern f32 lbl_805FFCD4;                                 // 0x805FFCD4

extern f32 lbl_805FFCD8;                                 // 0x805FFCD8
}

extern f32 lbl_80346BD0[];          // 0x80346BD0 (per-ray-result float table)

extern f32 lbl_805FE0B8;            // 0x805FE0B8 (table divisor)

extern "C" {

void  GrowJuiceHeart_UpdateStage(u8* p);                                              // 0x800B1D98

s32   GrowJuiceHeart_TestHitPoint(u8* p, u8* a4, f32* a5);                              // 0x800B1AD0

s32  GrowJuice_FindHitPoint(u8* p, u8* q, f32* out);  // 0x800AAAF8

s32  ClosestPointOnSegment(u8* arg0, u8* arg1, u8* arg2, f32* arg3, u8* arg4);  // 0x801C3624

void* CollisionPrimitive_Delete(u8* arg0, s32 arg1);     // 0x801ACCA0

extern u8 gCollisionPrimitiveSphereVtable[];
}

extern "C" {
// 0x800AA68C
// Writes a 3-float output vector: either the interpolated point from ClosestPointOnSegment or a stored default.
void GrowJuice_GetAimPoint(u8* arg0, u8* arg1, u8* arg2) {
    u8 blk[0x40];  // stack frame at sp+0x18: name pointer, count, floats, scratch at +0x3C
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;

    *(f32*)(arg0 + 0x8) = lbl_805FDF18;
    *(f32*)(arg0 + 0x4) = lbl_805FDF18;
    *(f32*)(arg0 + 0x0) = lbl_805FDF18;
    *(void**)(blk + 0x0) = gCollisionPrimitiveSphereVtable;
    *(s32*)(blk + 0x4) = 0;
    *(f32*)(blk + 0x3C) = *(f32*)(GrowJuiceProjectile_GetCollisionSphere(*(u8**)(arg1 + 0xB8)) + 0x3C);
    *(f32*)(blk + 0x14) = *(f32*)(arg1 + 0x6C4);
    *(f32*)(blk + 0x18) = *(f32*)(arg1 + 0x6C8);
    *(f32*)(blk + 0x1C) = *(f32*)(arg1 + 0x6CC);
    *(f32*)(blk + 0x20) = *(f32*)(arg1 + 0x6B8);
    *(f32*)(blk + 0x24) = *(f32*)(arg1 + 0x6BC);
    *(f32*)(blk + 0x28) = *(f32*)(arg1 + 0x6C0);

    if (GrowJuice_FindHitPoint(arg1, blk, (f32*)arg0) != 0) {
        sp8 = lbl_805FDF18;
        spC = lbl_805FDF18;
        sp10 = lbl_805FDF18;
        sp14 = lbl_805FDF18;
        ClosestPointOnSegment(arg0, arg1 + 0x6B8, arg1 + 0x6C4, &sp8, (u8*)&spC);
        *(f32*)(arg0 + 0x0) = spC;
        *(f32*)(arg0 + 0x4) = sp10;
        *(f32*)(arg0 + 0x8) = sp14;
    } else {
        *(f32*)(arg0 + 0x0) = *(f32*)(arg1 + 0x6AC);
        *(f32*)(arg0 + 0x4) = *(f32*)(arg1 + 0x6B0);
        *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x6B4);
    }
    CollisionPrimitive_Delete(blk, 0);
}

// 0x800B1A20
// Adds the table value for the current ray result (lbl_80346BD0 / lbl_805FE0B8) to the float at
// +0x268, clamps it to [lbl_805FE0B0, lbl_805FE0BC], then runs the two follow-up calls.
s32 GrowJuiceHeart_TestRoundHit(u8* arg0, u8* sphere) {
    u8* t;
    f32 v;

    t = (u8*)(intptr_t)GrowJuiceHeart_TestHitPoint(arg0, sphere, NULL); // lint:ok (returns 0/1)
    if (t != NULL) {
        v = *(f32*)(arg0 + 0x268) + (lbl_80346BD0[Experiment_GetGrade(t)] / lbl_805FE0B8);
        if (v < lbl_805FE0B0) {
            v = lbl_805FE0B0;
        } else if (v > lbl_805FE0BC) {
            v = lbl_805FE0BC;
        }
        *(f32*)(arg0 + 0x268) = v;
        GrowJuice_SendEventOnce(arg0, 0xC8F251D4U);
        GrowJuiceHeart_UpdateStage(arg0);
        return (s32)0xDC2ED9B5U;
    }
    return -1;
}
}

// 0x800B1F88
extern "C" void fn_800B1F88(u8* a3) {
    *(s32*)(a3 + 0x264) = 0;
}

extern "C" {
// Looks up key in the sorted table (flag at +0x20 set) or scans it linearly; returns the entry or NULL.
// 0x801C3DB8
u8* EffectTable_FindDef(u8* arg0, u32 arg1) {
    u8* base = *(u8**)(arg0 + 0x1C);
    if (*(u8*)(arg0 + 0x20) != 0) {
        s32 lo = -1;
        s32 hi = *(s32*)(arg0 + 0x18);
        while (hi - lo > 1) {
            s32 sum = hi + lo;
            s32 mid = (sum + (s32)((u32)sum >> 31)) >> 1;
            if (arg1 <= *(u32*)(base + (mid << 7))) {
                hi = mid;
            } else {
                lo = mid;
            }
        }
        if (arg1 == *(u32*)(base + (hi << 7))) {
            return base + (hi << 7);
        }
        return NULL;
    }
    s32 count = *(s32*)(arg0 + 0x18);
    for (s32 i = 0; i < count; i++) {
        if (arg1 == *(u32*)(base + (i << 7))) {
            return base + (i << 7);
        }
    }
    return NULL;
}

// 0x801C3EA4
// Looks up the entry whose first word equals `key` in a table of 0x80-byte entries
// (count at +0x18, base at +0x1C; binary search if the byte at +0x20 is set, else linear),
// then tail-calls EffectTable_Spawn(table, entry) (entry is NULL when not found).
u8* EffectTable_SpawnByHash(u8* table, s32 key) {
    u32 k = (u32)key;
    u8* entry;
    if (*(u8*)(table + 0x20) != 0) {
        s32 hi = *(s32*)(table + 0x18);
        s32 lo = -1;
        while (hi - lo > 1) {
            s32 mid = (hi + lo) / 2;
            u8* base = *(u8**)(table + 0x1C);
            if (k <= *(u32*)(base + (mid << 7))) hi = mid;
            if (k > *(u32*)(*(u8**)(table + 0x1C) + (mid << 7))) lo = mid;
        }
        entry = *(u8**)(table + 0x1C) + (hi << 7);
        if (k != *(u32*)entry) entry = NULL;
    } else {
        s32 n = *(s32*)(table + 0x18);
        s32 i;
        entry = NULL;
        for (i = 0; i < n; i++) {
            u8* base = *(u8**)(table + 0x1C);
            if (k == *(u32*)(base + i * 0x80)) {
                entry = base + (i << 7);
                break;
            }
        }
    }
    return (u8*)EffectTable_Spawn(table, entry);
}

// 0x801C3F6C
// Spawns an effect node for def: optionally randomizes the def's colour (+4) with a random unit vector,
// then allocates from the pool at +0x7C (or +0x78 for plain nodes) and initialises flags.
void* EffectTable_Spawn(u8* self, u8* def) {
    void* result = 0;
    if (def == 0) return 0;
    if (lbl_805FB6F8 != 0) {
        Vec3 r;
        r.x = lbl_805FFCB8 * (f32)RandomU32();
        r.y = lbl_805FFCB8 * (f32)RandomU32();
        r.z = lbl_805FFCB8 * (f32)RandomU32();
        Vec3 n = Vec3Normalized(r);
        s32 c[4];
        c[0] = (s32)(lbl_805FFCD0 * n.x);
        c[1] = (s32)(lbl_805FFCD0 * n.y);
        c[2] = (s32)(lbl_805FFCD0 * n.z);
        c[3] = (s32)(lbl_805FFCD0 * lbl_805FFCB4);
        for (s32 i = 0; i < 4; i++) {
            if (c[i] < 0) c[i] = 0;
            else if (c[i] > 0xFF) c[i] = 0xFF;
        }
        *(u32*)(def + 0x4) = (u32)c[0] | ((u32)c[1] << 8) | ((u32)c[2] << 16) | ((u32)c[3] << 24);
    }
    if (*(s32*)(def + 0x4C) != 0) {
        u8* node = (u8*)NodePool_AllocItem(*(void**)(def + 0x7C));
        result = node;
        if (node != 0) EffectBeam_Init(node, def);
    } else {
        u8* node = (u8*)NodePool_AllocItem(*(void**)(def + 0x78));
        result = node;
        if (node != 0) {
            *(u32*)(node + 0x4) = 0;
            *(u8**)(node + 0x0) = def;
            if (*(s32*)(def + 0x28) != 0) {
                *(u32*)(node + 0x4) |= 0x4;
            } else {
                *(u32*)(node + 0x4) &= ~0x4u;
            }
            u8* d = *(u8**)(node + 0x0);
            f32 a = *(f32*)(d + 0x40);
            f32 b = *(f32*)(d + 0x44);
            f32 e = *(f32*)(d + 0x48);
            if (e * e + (a * a + b * b) > lbl_805FFCD4) {
                *(u32*)(node + 0x4) |= 0x10;
            }
            if (fabsf(*(f32*)(*(u8**)(node + 0x0) + 0x3C)) > lbl_805FFCD8) {
                *(u32*)(node + 0x4) |= 0x20;
            }
        }
    }
    return result;
}
}
