#include "types.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "game/part.h"
#include <string.h>
#include "game/node_ref.h"
#include "engine/math.h"
#include "game/clip_ring.h"
#include "game/character.h"
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFlagFn)(void* self, s32 flag);

extern "C" {
f32   PortUiRatioFrom3D(f32 r);                                       // PC port (port_gfx_d3d11.cpp): widescreen
void* ScreenSetFindElement(void* set, u32 hash);                     // 0x80198F18

void* ScreenSetsCurrent(void* sets);                                 // 0x8018D1E4

void  UIPlayAnim(void* el, u32 anim);                                // 0x8019BE40

s32   BattleHud_SetActionLabel(s32 side);                                         // 0x80048CB4

extern s32 gBattleHudSideHasTurn[];           // 0x805FB0B0

extern const u32 gBattleHudElementHashes[];     // 0x805F8630 (HUD element hashes)

extern const u32 gBattleHudAnimHashes[];     // 0x80358A08 (HUD animation hashes)
}

extern void* gScreenSets;            // 0x805FB654

static const u32 kHashHudScreen = 0x1B66AC94u;       // "UI_MSA_Combat_HUD"

extern "C" {
void*  EventPost(s32 id, void* sender);                              // 0x801F3918

void   StatusFlags_Clear(s32 flags);                                       // 0x801F5714

void   fn_801F5814(s32 a);                                           // 0x801F5814

extern s32  gCombatPartZoneLoaded[];                // 0x803C4E28 (combat part zone-loaded flags)

extern s32  gCombatPartZonesExpected;                  // 0x805FB038 (number of combat part zones)
}

typedef s32  (*VGetIntFn)(void* obj);                 // vtable +0x34 / +0xBC

extern "C" {
void  BattleSetFighter(u8* b, s32 side, u8* f, u32 owner);                      // 0x80212E84

void* CharacterFind(s32 id);                                                    // 0x800E876C

void  FighterStatsSetOwner(u8* stats, u32 owner);                                  // 0x80213F84

void  app_PlayMusic(u32 hash, f32 vol);

s32   Battle_IsBossFight(void);                                                        // 0x8003F8D4

void  fn_80041874(u8* p);                                                       // 0x80041874

u8*   StepListener_Init(u8* p, s32 a2);                                               // 0x800418E0

void  BattleIntroOutro_Init(u8* p);                                                       // 0x80041AB4

u8* CombatOMatic_Init(u8* p);                                                     // 0x80042C38

void DebugCombatOMaticOptionsMenu(u8* p);                                                        // 0x80042E04

void* CombatOMatic_GetChargeCallback(void* a0, s32 idx, s32 kind);                                 // 0x80043910

void  HudPowerMeter_Construct(u8* p);                                                       // 0x800445E4

u8*   HudPowerMeter_Delete(u8* p, s32 del);                                              // 0x800445F4

void  fn_80044C58(u8* p);                                                       // 0x80044C58

u8*   fn_80044C7C(u8* p, s32 del);                                              // 0x80044C7C

void* CombatHudState_AddRef(void);                                                        // 0x80044F54

u8*   AttackSequence_Init(u8* p);                                                       // 0x800497F4

void  BattlePresenter_Init(u8* p);                                                       // 0x8004AC68

void  FreeNodeList(u8* p);                                                       // 0x801B4160

void* MemAllocCounted(s32 n);                                                       // 0x801D40E0

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8

extern u8  gScriptCtx[];         // 0x803C4298

extern u8* gCombatOMaticOwners[];       // 0x803C51D8

extern u8  gInputLock[];         // 0x8047C7D8

extern s32 gBattleSceneMode;           // 0x805F8538

extern s32 gNextCombatType;           // 0x805FB028

extern void* gCombatOMatic;         // 0x805FB058

extern u8  gCombatOMaticOwnerToggled[];         // 0x805FB070

extern void* gNetDriver;           // 0x805FB964

extern s32 gNetActive;           // 0x805FB970

extern s32 gNetEnabled;           // 0x805FB974
}

extern "C++" u8*   gBattle;                // 0x805FBBB8

extern "C" {
char* StrCopy(char* dst, const char* src);
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
typedef void (*ObjVFn)(void* obj, s32 arg);         // virtual call taking one int argument

typedef void (*ObjVFnF)(void* obj, s32 a, f32 b);   // virtual call (int, float)

typedef void (*ObjVFnD)(void* obj, f32 a);          // virtual call taking a float

typedef void (*ObjVFnU)(void* obj, u32 arg);        // virtual call taking a hash

typedef u8* (*GetFn)(void* obj);                    // virtual getter returning a pointer

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70

u32   StringHash(const char* s);                                      // 0x801EB704

void  ScopedLockCtor(ScopedLock* l);                                  // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                       // 0x801F53B0

void* ChoiceDestroy(void* c, s32 del);                                // 0x8020F394

void  BattleAiPickAction(void* choice, u8* stats);                    // 0x802147E0

void  ReactionBuildRecover(u8* out, void* fighter);                   // 0x802159C4

void  LimbPlayReaction(void* limb, u8* reaction, BOOL special);       // 0x8004F398

void  CharacterStartReaction(void* ch);                               // 0x8004E3D0

u32   Battle_GetBossCameraAnim(void);                                              // 0x8003F858

void  CombatHud_RefreshFighters(void);                                              // 0x8004504C

void  CombatHud_DisableBrokenLimbWidgets(void);                                              // 0x8004784C

void  fn_800E75E8(s32 a);                                             // 0x800E75E8

s32   PadButtonPressedEdge(s32 button);                                        // 0x80147554

s32   FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);                    // 0x8016195C

f32   fn_8018BE30(void* obj, f32 a);                                  // 0x8018BE30

extern u8 gFrameFx[];           // 0x8040E5F0 (frame effects object)

extern s32 lbl_805F8560;            // 0x805F8560

extern s32 lbl_805F8564;            // 0x805F8564

extern s32 lbl_805F8568;            // 0x805F8568

extern s32 lbl_805F856C;            // 0x805F856C

extern s32 lbl_805F8570;            // 0x805F8570

extern s32 lbl_805F8574;            // 0x805F8574

extern u8* gBattleScene;            // 0x805FB014 (battle camera object)

extern u8 gVictoryShotStarted;             // 0x805FB068

extern u8 gGame[];                  // 0x803B53A0

extern "C" {
s32 LimbPlayAnimHash(u8* arg0, u32 arg1, s32 arg2);  // 0x8004EED0
}

// Subobject at +0x1C of a fighter back to its character base (the subobject sits 0xC48 into it).
static u8* FighterBase(u8* fighter) {
    u8* sub = *(u8**)(fighter + 0x1C);
    if (sub != NULL) sub -= 0xC48;
    return sub;
}

// Calls virtual `slot` of obj with argument 1 while holding a scoped lock.
static void LockedVirtual1(u8* obj, s32 slot) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(ObjVFn*)(*(u8**)obj + slot))(obj, 1);
    ScopedLockDtor(&lock, -1);
}

void  ReactionBuild(u8* out, s32 a, void* fighter, const char* anim);   // 0x80215648

void  ReactionBuildForAction(char* out, s32 limb, void** fighter, s32 action);   // 0x802157A0

const char* ReactionName(s32 id);                          // 0x8020E310

char* fn_80338BC0(char* s, const char* sub);               // 0x80338BC0


extern const char lbl_805F8578[];       // 0x805F8578 (string)

extern const char lbl_80358778[];       // 0x80358778 (string)

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0

void  operator_delete(void* p);                                                 // 0x801D426C

u8*   BattleScene_DeletingDtor(u8* p, s32 del);                                              // 0x80041880

void  CombatOMatic_Delete(u8* p, s32 del);                                              // 0x80042CC0

void  CombatHudState_Release(void);                                                        // 0x80044FA4

extern f32  lbl_805FD228;               // 0x805FD228

u8*   LimbStatusDestroy(u8* obj, s32 del);                // 0x802149AC

void  CameraSetMatrix(void* camera, const f32 mtx[3][4]);           // 0x801D6814

int   SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EF8

void  UIView_BeginFrame(u8* p);                                           // 0x80009840

void  ScreenText_Queue(char* text, s32 x, s32 y, s32 a, s32 b, s32 c, f32 d, f32 e);  // 0x80121508 (signature from asm)

void  View_ProjectPointRatios(f32* out, u8* view, const f32* pos);              // 0x8016F854

extern s32   gScreenHeight;         // 0x805F938C

extern s32   gScreenWidth;          // 0x805F9388

extern "C" u8    sSirHeader[];        // 0x803C2A20

extern u8    gCamera[];        // 0x8047C640 (camera)

extern void* gCurrentCamera;          // 0x805FB5F8 (current camera)

extern const char lbl_805F853C[];   // 0x805F853C ("%d")

extern f32 lbl_805FD118;            // 0.0

extern f32 lbl_805FD120;            // 3.0

extern f32 lbl_805FD124;            // 15.0

extern f32 lbl_805FD128;            // 40.0

void* AbilityEffect(void* db, s32 ability);                      // 0x8021679C

u32   EffectEmitter(void* db, s32 effect, s32 limb);             // 0x800523B8

s32   RoundGetAttacker(void* round);                             // 0x80214F48

void* Battle_GetAttackCameraAnim(void);                                         // 0x8003F7DC (returns an id)

extern const u32 kAbilityEffects[];   // 0x80388258

extern char gSysBuildInfo[];           // 0x803C5358 (debug text buffer)

extern const char lbl_80358C68[];     // 0x80358C68 (debug format strings)

extern const char lbl_805F8698[];     // 0x805F8698 (debug format string)

extern f32 lbl_805FD22C;   // 0.25

extern f32 lbl_805FD230;   // 2.0
}

extern "C" {
u8*   FighterFromStats(u8* stats);                            // 0x80213F8C

s32   FighterStatsGet(u8* stats, s32 i);                      // 0x80213FB8

u8**  FighterStatsGetPart(u8* stats, s32 slot);               // 0x80213FE0

s32   PartGetBattleEnergy(const PartInstance* torso, u8** limbs);  // 0x8021ED90

extern const char gStrNotFound[];   // 0x80354800 "Not found"

extern const char gStrNotFoundUpper[];   // 0x8035480C "NOT FOUND"

extern const char gEmptyString[];   // 0x805F8200 (empty string)

extern f32  gBattleTotalCombatTime;           // 0x805FB05C

extern f32  gBattleTotalAnimationTime;           // 0x805FB060

extern f32  gBattleLastCombatTime;           // 0x805FB064

extern f32  lbl_805FD138;           // 0x805FD138

extern f32  lbl_805FD13C;           // 0x805FD13C
}

struct StringTable;

extern "C++" StringTable* gStringTable;   // 0x805FB910

extern "C++" void* gStringTable2;  // 0x805FB90C

typedef void (*VFn2)(u8* obj, s32 a);                       // vtable slot: (obj, mask)

typedef u8* (*VFnPtr)(u8* obj);                             // vtable slot returning a pointer

extern "C" {
void BattleReset(u8* b);                                        // 0x80025AE4 (battle_core)

u32 PadGetButtons(s32 chan);                                    // 0x801B9B40

void BattleRoster_CopyActiveNames(void);                                         // 0x8003D7A8

void* CombatContext_Get(void);                                        // 0x8003E39C

void BattleTimer_Reset(void);                                         // 0x8004183C

u8* Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);                     // 0x8004EDD0

extern s32 lbl_805F8580;            // 0x805F8580

extern s32 lbl_805F8584;            // 0x805F8584

extern u8 gBattleMirrorY;             // 0x805FB1C0

extern u8 gBattleMirrorX;             // 0x805FB1C1

extern u8* gSaveSystem;            // 0x805FBBE0 (save block pointer)

extern f32 lbl_805FD150;            // 0x805FD150 (0.0f)

extern f32 lbl_805FD160;            // 0x805FD160 (threshold)

void* AbilityEffectForLimb(void* db, s32 ability, s32 limb);      // 0x802167E4

void RoundNoteAbility(void* round, s32 side, s32 limb, s32 ability);

s32 fn_802152E4(void* round, s32 side, s32 limb);                 // 0x802152E4

void BattleScene_NextMode(u8* p);  // 0x80040F44
}

extern "C" void BattleAddListener(u8* a3, s32 a4);  // 0x80213130

extern "C" void BattleSetIntroOutro(u8* a3, s32 a4);  // 0x80213150

extern "C" void BattleSetPresenter(u8* a3, s32 a4);  // 0x80213810

extern "C" {
void BattleScene_DrawFloatingNumbers(u8* arg0, f32 farg0);  // 0x800410AC

void BattleScene_DrawDebugStatus(u8* arg0, f32 dt);  // 0x800412DC
}

extern "C" void FighterStatsGetChoice(u8* a3, u8* a4);  // 0x80041810

extern "C" {
void FighterPlayActionReactions(u8* arg0, u8* arg1, u8* arg2, s32 arg3);  // 0x80042364

void FighterPlayReaction(u8* arg0, s32* arg1, s32 arg2, u8* arg3, s32 arg4);  // 0x80042408
}

extern "C" {
// 0x8003CF40
// Script callback: true when every combat part zone slot (gCombatPartZonesExpected of them) is loaded.
u32 /*0x06*/ CombatPartZonesAreLoaded(void) {
    for (s32 i = 0; i < gCombatPartZonesExpected; i++) {
        if (gCombatPartZoneLoaded[i] == 0) return 0;
    }
    return 1;
}

// 0x80040824
// Battle scene constructor: two element arrays, then the camera/target slot tables cleared.
u8* BattleScene_Init(u8* arg0) {
    __construct_array((u8*)arg0, (void (*)(void))fn_80044C58, (void (*)(void*, s32))((void (*)(void))fn_80044C7C), 0x148, 2);
    __construct_array((u8*)(arg0 + 0x290), (void (*)(void))HudPowerMeter_Construct, (void (*)(void*, s32))((void (*)(void))HudPowerMeter_Delete), 0xBC, 2);
    *(s32*)(arg0 + 0x4EC) = 2;
    *(s32*)(arg0 + 0x408) = 0;
    *(s32*)(arg0 + 0x4D4) = 0;
    *(s32*)(arg0 + 0x4D8) = 4;
    *(s32*)(arg0 + 0x4DC) = 0;
    *(u8*)(arg0 + 0x4E0) = 0;
    *(f32*)(arg0 + 0x4E4) = 0.0f;
    *(u8*)(arg0 + 0x4E8) = 0;
    *(s32*)(arg0 + 0x4F0) = 0;
    *(s32*)(arg0 + 0x4F4) = -1;
    // Ten slots: a position (3 floats), a count and a timer each.
    for (s32 k = 0; k < 10; k++) {
        *(f32*)(arg0 + 0x40C + k * 12) = 0.0f;
        *(f32*)(arg0 + 0x410 + k * 12) = 0.0f;
        *(f32*)(arg0 + 0x414 + k * 12) = 0.0f;
        *(s32*)(arg0 + 0x484 + k * 4) = 0;
        *(f32*)(arg0 + 0x4AC + k * 4) = 0.0f;
    }
    return arg0;
}

// 0x80040A08
// Destructor for the object at arg0: releases the two held pointers, tears down two arrays,
// then frees arg0 if arg1 > 0.
void* BattleScene_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (*(void**)(arg0 + 0x408) != NULL) {
            BattleScene_DeletingDtor(*(u8**)(arg0 + 0x408), 1);
            *(void**)(arg0 + 0x408) = NULL;
        }
        if (gCombatOMatic != NULL) {
            CombatOMatic_Delete((u8*)gCombatOMatic, 1);
            gCombatOMatic = NULL;
        }
        CombatHudState_Release();
        *(s32*)(arg0 + 0x4D4) = 0;
        __destroy_arr(arg0 + 0x290, (void (*)(void*, s32))HudPowerMeter_Delete, 0xBC, 2);
        __destroy_arr(arg0, (void (*)(void*, s32))fn_80044C7C, 0x148, 2);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x80040ACC
// Starts the battle scene: registers both fighters, builds the battle helper objects, binds the
// stats owners and HUD records, picks the music.
void BattleScene_Start(u8* arg0, u8* arg1, u8* arg2) {
    gBattleSceneMode = 8;
    *(s32*)(gBattle + 0xAD0) = gNextCombatType;
    BattleSetFighter(gBattle, 0, arg1, 0);
    BattleSetFighter(gBattle, 1, arg2, 0);

    u8* n = (u8*)MemAllocCounted(0x10);
    if (n != NULL) n = StepListener_Init(n, 1);
    BattleAddListener(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)MemAllocCounted(0x24);
    if (n != NULL) BattleIntroOutro_Init(n);
    BattleSetIntroOutro(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)MemAllocCounted(0x48);
    if (n != NULL) n = AttackSequence_Init(n);
    BattleAddListener(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)MemAllocCounted(0x18);
    if (n != NULL) BattlePresenter_Init(n);
    BattleSetPresenter(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)MemAllocCounted(1);
    if (n != NULL) fn_80041874(n);
    *(u8**)(arg0 + 0x408) = n;

    n = (u8*)MemAllocCounted(0x264);
    if (n != NULL) CombatOMatic_Init(n);
    gCombatOMatic = n;
    DebugCombatOMaticOptionsMenu(n);  // r3 = the new 0x264 object

    for (s32 i = 0; i < 2; i++) {
        FighterStatsSetOwner(((u8**)(gBattle + 0xA00))[i] + 0x20,
                             (u32)(gCombatOMaticOwnerToggled[i] == 0 ? gCombatOMaticOwners[i * 2] : gCombatOMaticOwners[i * 2 + 1]));
        ((void**)(gBattle + 0xA54))[i] = NULL;
        ((void**)(gBattle + 0xA54))[i] = CombatOMatic_GetChargeCallback(gCombatOMatic, i, gCombatOMaticOwnerToggled[i] != 0);
    }

    u8* ch = (u8*)CharacterFind(0x01AE9B07);
    *(u8**)(arg0 + 0x4D4) = ch;
    *(u32*)(ch + 0x15C) |= 0x400000;
    FreeNodeList(gInputLock);

    u8* f0 = ((u8**)(gBattle + 0xA00))[0];
    ((void**)(gBattle + 0xA54))[0] = NULL;
    if (gScriptCtx[0x1C] == 1) {
        FighterStatsSetOwner(f0 + 0x20, (u32)gCombatOMaticOwners[1]);
        ((void**)(gBattle + 0xA54))[0] = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 1);
    } else {
        FighterStatsSetOwner(f0 + 0x20, (u32)gCombatOMaticOwners[4]);
        ((void**)(gBattle + 0xA54))[0] = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 0);
    }

    u8* f1 = ((u8**)(gBattle + 0xA00))[1];
    ((void**)(gBattle + 0xA54))[1] = NULL;
    BOOL alt = FALSE;
    if (gNetActive != 0 && gNetEnabled != 0 && (*(u8**)&gNetDriver) != NULL &&
        (*(VGetIntFn*)(*(u8**)(*(u8**)&gNetDriver) + 0x34))((*(u8**)&gNetDriver)) != 0) {
        alt = TRUE;
    }
    if (alt) {
        FighterStatsSetOwner(f1 + 0x20, (u32)gCombatOMaticOwners[5]);
        ((void**)(gBattle + 0xA54))[1] = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 2);
    } else {
        FighterStatsSetOwner(f1 + 0x20, (u32)gCombatOMaticOwners[3]);
        ((void**)(gBattle + 0xA54))[1] = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 1);
    }

    *(void**)(arg0 + 0x4F0) = CombatHudState_AddRef();
    if (gScriptCtx[0x1C] == 0x1D) BattleScene_NextMode(arg0);
    if (Battle_IsBossFight() != 0) {
        app_PlayMusic(0x06BE5C73u, 1.0f);
    } else {
        app_PlayMusic(0x98A15A88u, 1.0f);
    }
}

// 0x80040E4C
// Per-frame HUD update: fires BattleScene_NextMode for the special level states, then calls the HUD
// update for the current HUD mode (8 or 7), then the common update.
void BattleScene_Update(u8* arg0, f32 farg0) {
    u8* g = gScriptCtx;

    if ((*(u8*)(g + 0x1C) == 0x1D || *(u8*)(g + 0x1C) == 0x36) &&
        PadButtonPressedEdge(*(s32*)(g + 0x38) * 0x10 + 0x108D) != 0) {
        BattleScene_NextMode(arg0);
    }
    if ((u32)gBattleSceneMode == 8U) {
        UpdateCombatHUD(farg0);
    } else if ((u32)gBattleSceneMode == 7U) {
        BattleScene_DrawDebugStatus(arg0, farg0);
    }
    BattleScene_DrawFloatingNumbers(arg0, farg0);
}

// 0x80040F44
// Battle HUD owner refresh: finds the lowest set bit (1, 2, 4) in gBattleSceneMode and clears it; for
// bit 2 it rebuilds both fighters' owner/HUD slots. With no bit set it marks all three bits and
// rebinds both fighters to the default owners.
void BattleScene_NextMode(u8* p) {
    s32 flags = gBattleSceneMode;
    u32 bit = 1;
    while (bit < 7) {
        if (flags & bit) {
            gBattleSceneMode = gBattleSceneMode & ~bit;
            if (bit == 2) {
                *(u8**)(gBattle + 0xA54) = NULL;
                *(u8**)(gBattle + 0xA58) = NULL;
                FreeNodeList(gInputLock);
                FighterStatsSetOwner(*(u8**)(gBattle + 0xA00) + 0x20, (u32)gCombatOMaticOwners[4]);
                *(void**)(gBattle + 0xA54) = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 0);
                FighterStatsSetOwner(*(u8**)(gBattle + 0xA04) + 0x20, (u32)gCombatOMaticOwners[3]);
                *(void**)(gBattle + 0xA58) = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 1);
            }
            return;
        }
        bit <<= 1;
    }
    gBattleSceneMode = 7;
    FighterStatsSetOwner(*(u8**)(gBattle + 0xA00) + 0x20, (u32)gCombatOMaticOwners[0]);
    FighterStatsSetOwner(*(u8**)(gBattle + 0xA04) + 0x20, (u32)gCombatOMaticOwners[2]);
    for (s32 i = 0; i < 2; i++) {
        *(u8**)(gBattle + 0xA54 + i * 4) = NULL;
        *(void**)(gBattle + 0xA54 + i * 4) = CombatOMatic_GetChargeCallback(gCombatOMatic, i, 0);
    }
}

// 0x800410AC
// Draws the floating score numbers: 2 groups x 5 slots, each with a timer (+0x4AC) and a value
// (+0x484); shown at the projected screen position, rising as the timer (3..0) runs down.
void BattleScene_DrawFloatingNumbers(u8* arg0, f32 farg0) {
    u8 savedFlag = sSirHeader[0x820];
    sSirHeader[0x820] = 1;
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 5; j++) {
            f32 timer = *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC);
            if (timer > lbl_805FD118) {
                f32 rise = lbl_805FD120 - timer;
                f32 mtx[12];
                u8* obj = *(u8**)(gScriptCtx + 4);
                typedef void* (*MtxFn)(void*, f32*);
                (*(MtxFn*)(*(u8**)obj + 0x38))(obj, mtx);
                CameraSetMatrix(gCamera, (const f32(*)[4])mtx);
                UIView_BeginFrame(gScriptCtx);
                f32 pos[3];                         // View_ProjectPointRatios writes three ratios
                View_ProjectPointRatios(pos, (u8*)gCurrentCamera, (const f32*)(arg0 + i * 0x3C + j * 0xC + 0x40C));
                s32 sx = (s32)((f32)gScreenWidth * PortUiRatioFrom3D(pos[0]));   // PC port: widescreen (port_gfx_d3d11.cpp)
                s32 sy = (s32)((f32)gScreenHeight * pos[1]) - (s32)(lbl_805FD124 * rise);
                char buf[64];
                SysSprintf(buf, lbl_805F853C, *(s32*)(arg0 + i * 0x14 + j * 4 + 0x484));
                ScreenText_Queue(buf, sx, sy, -1, 1, 0, lbl_805FD128, lbl_805FD118);
                *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC) = *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC) - farg0;
            }
        }
    }
    sSirHeader[0x820] = savedFlag;
}

// 0x800412DC
// Battle debug overlay: for both fighters prints the chosen action, energy / stat numbers and
// for each of the five part slots the part name with tier, defIndex / defect and a damage value;
// then three timers (round, total combat, total animation, last combat).
void BattleScene_DrawDebugStatus(u8* arg0, f32 dt) {
    char buf[0x100];
    u8 saved = sSirHeader[0x820];
    sSirHeader[0x820] = 1;

    SysSprintf(buf, "ROUND: %d", *(s32*)(gBattle + 0xA10));
    ScreenText_Queue(buf, 0x140, 0x32, (s32)0xFF00FFFF, 1, 0, lbl_805FD138, lbl_805FD118);

    for (s32 f = 0; f < 2; f++) {
        s32 yRow = f * 0x1E;
        s32 xCol = f * 0x10E;
        s32 dmgOff = f * 0x38;
        s32 xBlk = f * 0x12C;

        u8* stats = *(u8**)(gBattle + f * 4 + 0xA00) + 0x20;
        s32 choice[3];
        FighterStatsGetChoice((u8*)choice, stats);
        s32 id = choice[0];
        ChoiceDestroy(choice, -1);
        if (id == -1) continue;

        // The action table entry (0x14 bytes) is also copied twice onto the stack here
        // (dead struct temporaries); only its +4 field (action type) is used.
        u8* act = *(u8**)(gGameDb->data + 0x430) + id * 0x14;
        strcpy(buf, ReactionName(*(s32*)(act + 4)));
        ScreenText_Queue(buf, 0x12C, yRow + 0x64, -1, 1, 0, lbl_805FD13C, lbl_805FD118);

        u8* torso = *(u8**)*(u8**)(FighterFromStats(stats) + 0x10);
        s32 energy = PartGetBattleEnergy((const PartInstance*)torso, (u8**)FighterFromStats(stats));
        SysSprintf(buf, "%d / %d", FighterStatsGet(stats, 3), energy);
        ScreenText_Queue(buf, xCol + 0xB9, 0x3C, -1, 1, 1, lbl_805FD128, lbl_805FD118);
        SysSprintf(buf, "%d", FighterStatsGet(stats, 1));
        ScreenText_Queue(buf, xCol + 0x87, 0x3C, -1, 1, 1, lbl_805FD128, lbl_805FD118);

        for (s32 j = 0; j < 5; j++) {
            s32 yPart = j * 0x14;
            u8** slotp = *(u8***)(FighterFromStats(stats) + j * 4);
            if (slotp != NULL) {
                u8* inst = *slotp;
                u8** gp = FighterStatsGetPart(stats, j);
                PartDef def;
                PartDbGetDef(&def, gGameDb, *(s32*)inst);
                // (the 0x50-byte definition is copied once more on the stack; only +4 is read)
                s32 tid = TextIdFromHash(def.tierName[0]);
                const char* name;
                if ((u32)(tid + 0x10000) == 0xFFFF) {
                    name = gStrNotFound;
                } else if ((tid & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
                    u8* t2 = (u8*)(*(StringTable**)&gStringTable2);
                    u8* arr = *(u8**)t2;
                    if (arr != NULL && (u32)(tid & 0x7FFFFFFF) < *(u32*)(t2 + 0xC)) {
                        name = *(const char**)(arr + ((u32)tid << 2));
                    } else if ((u32)((tid & 0x7FFFFFFF) + 0x10000) == 0xFFFF) {
                        name = gStrNotFoundUpper;
                    } else {
                        name = gEmptyString;
                    }
                } else {
                    u8* t1 = (u8*)gStringTable;
                    u8* arr = *(u8**)t1;
                    if (arr != NULL && (u32)tid < *(u32*)(t1 + 0xC)) {
                        name = *(const char**)(arr + ((u32)tid << 2));
                    } else if ((u32)(tid + 0x10000) == 0xFFFF) {
                        name = gStrNotFoundUpper;
                    } else {
                        name = gEmptyString;
                    }
                }
                SysSprintf(buf, "%s (%d)", name, (s32)PartGetTier((const PartInstance*)inst));
                ScreenText_Queue(buf, xBlk + 0x78, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
                u8* cur = *gp;
                SysSprintf(buf, "%d / %d", *(s32*)cur, *(s32*)(cur + 4));
                ScreenText_Queue(buf, xBlk + 0xC8, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
            }

            // Damage dealt to this slot (negated), 0 when the hit record chain is missing.
            s32 dmg = 0;
            u8* hits = *(u8**)(gBattle + 0xA0C);
            if (hits != NULL) {
                u8* h = *(u8**)(hits + dmgOff + j * 4 + 4);
                if (h != NULL) {
                    u8** q = *(u8***)(h + 4);
                    if (q != NULL) {
                        dmg = -**(s32**)q;
                    }
                }
            }
            SysSprintf(buf, "%d", dmg);
            ScreenText_Queue(buf, xBlk + 0xF0, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
        }
    }

    gBattleTotalCombatTime = gBattleTotalCombatTime + dt;
    SysSprintf(buf, "Total combat time: %.0f", (f64)gBattleTotalCombatTime);
    ScreenText_Queue(buf, 0x1A4, 0x64, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);
    SysSprintf(buf, "Total animation time: %.0f", (f64)gBattleTotalAnimationTime);
    ScreenText_Queue(buf, 0x1A4, 0x78, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);
    SysSprintf(buf, "Last combat time: %.0f", (f64)gBattleLastCombatTime);
    ScreenText_Queue(buf, 0x1A4, 0x8C, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);

    sSirHeader[0x820] = saved;
}
}

// 0x80041810
extern "C" void FighterStatsGetChoice(u8* a3, u8* a4) {
    u32 first = *(u32*)(a4 + 0x18);
    u8 second = *(u8*)(a4 + 0x1c);
    u32 third = *(u32*)(a4 + 0x20);
    *(u32*)(a3 + 0x0) = first;
    *(u8*)(a3 + 0x4) = second;
    *(u32*)(a3 + 0x8) = third;
}

// 0x80041A8C
extern "C" s32 BattleScene_GetMode(void) {
    return gBattleSceneMode;
}

extern "C" {
// 0x80041B74
// Per-frame update of the battle intro: both fighters play their recover reaction, the intro
// camera animation (+0x18) runs, then a sequence of AI-chosen intro actions and camera cuts plays
// for each side (state at +0x10). Pressing the skip button during the intro jumps both fighters
// straight to their final pose. Returns 1 when the intro is finished.
s32 BattleIntroOutro_TickIntro(u8* c, f32 dt) {
    s32 choiceA[3];
    s32 choiceB[3];
    s32 result = 0;

    CombatHud_DisableBrokenLimbWidgets();
    gVictoryShotStarted = 0;

    if (UIScreen_Is_Pushed(0x3AB51700u) != 0 &&
        PadButtonPressedEdge(*(s32*)(gScriptCtx + 0x38) * 16 + 0x1089) != 0) {
        // Skip button: finish both fighters' intro immediately.
        GameFlowSignal((s32)0xF15918A6u, 0, 0);
        SendNISSignal(0xF15918A6u);
        *(s32*)(gBattleScene + 0x4F4) = 1;
        *(u8*)(gGame + 0x24) = 0;

        u8* fighter = *(u8**)(gBattle + 0xA00);
        u8* base = FighterBase(fighter);
        LockedVirtual1(base, 0x14);
        base = FighterBase(fighter);
        (*(ObjVFnF*)(*(u8**)base + 0x20))(base, 0, 0.0f);
        FighterPlayReaction(c, &lbl_805F8560, 0x30, fighter, 1);

        fighter = *(u8**)(gBattle + 0xA04);
        base = FighterBase(fighter);
        LockedVirtual1(base, 0x14);
        base = FighterBase(fighter);
        (*(ObjVFnF*)(*(u8**)base + 0x20))(base, 0, 0.0f);
        FighterPlayReaction(c, &lbl_805F8564, 0x30, fighter, 1);

        u32 camAnim = Battle_GetBossCameraAnim();
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, camAnim);
        CombatHud_RefreshFighters();
        return 1;
    }

    f32 t = *(f32*)(c + 4) + dt;
    *(f32*)(c + 4) = t;
    if (*(u8*)(c + 0xB) == 0 && t >= 0.0) {
        // Start of the intro: both fighters play the recover reaction on all five limbs.
        for (s32 side = 0; side < 2; side++) {
            u8 recover[5 * 0x100];
            u8* fighter = *(u8**)(gBattle + 0xA00 + side * 4);
            ReactionBuildRecover(recover, fighter);
            for (s32 i = 0; i < 5; i++) {
                u8* limb = *(u8**)(fighter + i * 4);
                if (limb != NULL) {
                    u8* part = *(u8**)(limb + 0x20);
                    if (part != NULL) part -= 0x264;
                    LimbPlayReaction(part, recover + i * 0x100, 1);
                }
            }
            CharacterStartReaction(FighterBase(fighter));
        }
        u8* cam = *(u8**)(gBattleScene + 0x4D4);
        *(u8**)(c + 0x1C) = cam;
        *(u8**)(c + 0x18) = (*(GetFn*)(*(u8**)cam + 0x10))(cam);
        CIAnimatedPropEnableByID(*(u32*)(*(u8**)(c + 0x1C) + 0x2C), 0x36013FB2u);
        u8* hud = *(u8**)(gScriptCtx + 4);
        (*(ObjVFnD*)(*(u8**)hud + 0x98))(hud, 0.0f);
        PlaySound(0xB9B09F83u, 0, 0, 0, 0, 0);
        *(u8*)(c + 0xB) = 1;
    }

    if (*(u8*)(c + 0xB) != 0) {
        if (fn_8018BE30(*(u8**)(c + 0x18), 0.0f) >= 1.0f) *(u8*)(c + 0xC) = 1;
    }

    if (!(*(f32*)(c + 4) >= 0.0f)) return 0;
    if (*(u8*)(c + 0xC) == 0) return 0;

    u8* fighterA = *(u8**)(gBattle + 0xA00);
    u8* fighterB = *(u8**)(gBattle + 0xA04);
    BattleAiPickAction(choiceA, fighterA + 0x20);
    BattleAiPickAction(choiceB, fighterB + 0x20);

    // Part (limb object) each side's AI picked.
    u8* pickA = *(u8**)(fighterA + choiceA[2] * 4);
    u8* partA = (pickA != NULL) ? *(u8**)(pickA + 0x20) : NULL;
    if (partA != NULL) partA -= 0x264;
    u8* pickB = *(u8**)(fighterB + choiceB[2] * 4);
    u8* partB = (pickB != NULL) ? *(u8**)(pickB + 0x20) : NULL;
    if (partB != NULL) partB -= 0x264;

    if (*(s32*)(c + 0x10) == 0) *(u8**)(c + 0x14) = (*(GetFn*)(*(u8**)partA + 0x10))(partA);
    if (*(u8*)(c + 0xA) == 0) {
        *(u8*)(gGame + 0x24) = 1;
        *(u8*)(c + 0xA) = 1;
    }

    s32 state = *(s32*)(c + 0x10);
    if (state == 3 || state == 7 || fn_8018BE30(*(u8**)(c + 0x14), 0.1f) >= 1.0f) {
        *(s32*)(c + 0x10) = state + 1;
    } else if (*(u8*)(c + 9) != 0 && state < 8) {
        ChoiceDestroy(choiceB, -1);
        ChoiceDestroy(choiceA, -1);
        return 0;
    }

    switch (*(u32*)(c + 0x10)) {
    case 0: {
        *(s32*)(gBattleScene + 0x4F4) = 0;
        FrameFx_StartEffect(gFrameFx, 3, 0, NULL);
        CombatHud_RefreshFighters();
        u32 h = StringHash("combat3_monster2");
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, h);
        FighterPlayActionReactions(c, (u8*)choiceA, fighterA, 0);
        u8* base = FighterBase(fighterB);
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(ObjVFn*)(*(u8**)base + 0x18))(base, 1);
        ScopedLockDtor(&lock, -1);
        *(u8*)(c + 9) = 1;
        fn_800E75E8(0);
        break;
    }
    case 1:
        FighterPlayReaction(c, &lbl_805F8568, 0x1D, fighterA, 0);
        break;
    case 2:
        break;
    case 3: {
        FrameFx_StartEffect(gFrameFx, 3, 0, NULL);
        u32 h = StringHash("combat2_monster1");
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, h);
        FighterPlayReaction(c, &lbl_805F856C, 0x30, fighterA, 1);
        break;
    }
    case 4: {
        LockedVirtual1(FighterBase(fighterB), 0x14);
        {
            u8* base = FighterBase(fighterA);
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(ObjVFn*)(*(u8**)base + 0x18))(base, 1);
            ScopedLockDtor(&lock, -1);
        }
        *(u8**)(c + 0x14) = (*(GetFn*)(*(u8**)partB + 0x10))(partB);
        FighterPlayActionReactions(c, (u8*)choiceB, fighterB, 0);
        break;
    }
    case 5:
        FighterPlayReaction(c, &lbl_805F8570, 0x1D, fighterB, 0);
        break;
    case 6: {
        LockedVirtual1(FighterBase(fighterA), 0x14);
        u32 camAnim = Battle_GetBossCameraAnim();
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, camAnim);
        f32 shake[3];
        shake[0] = 3.0f;
        shake[1] = 0.02f;
        shake[2] = 0.2f;
        FrameFx_StartEffect(gFrameFx, 3, 0, shake);
        *(f32*)(c + 4) = 0.0f;
        break;
    }
    case 7:
        FighterPlayReaction(c, &lbl_805F8574, 0x30, fighterB, 1);
        // falls through to the end-of-intro check
    default:
        if (*(f32*)(c + 4) < 1.7f) {
            ChoiceDestroy(choiceB, -1);
            ChoiceDestroy(choiceA, -1);
            return 0;
        }
        GameFlowSignal((s32)0xF15918A6u, 0, 0);
        SendNISSignal(0xF15918A6u);
        result = 1;
        *(s32*)(gBattleScene + 0x4F4) = 1;
        *(u8*)(gGame + 0x24) = 0;
        break;
    }

    ChoiceDestroy(choiceB, -1);
    ChoiceDestroy(choiceA, -1);
    return result;
}

// 0x80042364
// Plays the hit reaction on each of the five limbs of the fighter (arg2 holds the five limb
// pointers, the character pointer sits at +0x1C), then starts the character's reaction.
void FighterPlayActionReactions(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    u8 sp8[0x500];
    ReactionBuildForAction((char*)sp8, *(s32*)(arg1 + 0x8), (void**)arg2, *(s32*)(arg1 + 0x0));
    for (s32 i = 0; i < 5; i++) {
        u8* limb = ((u8**)arg2)[i];
        if (limb != NULL) {
            u8* obj = *(u8**)(limb + 0x20);
            if (obj != NULL) {
                obj -= 0x264;
            }
            LimbPlayReaction(obj, sp8 + i * 0x100, arg3);
        }
    }
    u8* ch = *(u8**)(arg2 + 0x1C);
    if (ch != NULL) {
        ch -= 0xC48;
    }
    CharacterStartReaction(ch);
}

// 0x80042408
// Like FighterPlayActionReactions, but the reaction name comes from the id at *arg1 and action 0x30 uses the
// "idleintro" name. The name buffer lives inside the reaction buffer at +0x100 (element 1).
void FighterPlayReaction(u8* arg0, s32* arg1, s32 arg2, u8* arg3, s32 arg4) {
    u8 sp8[0x500];
    ReactionBuild(sp8, *arg1, arg3, ReactionName(arg2));
    if (arg2 == 0x30) {
        strcpy(fn_80338BC0((char*)(sp8 + 0x100), lbl_805F8578), lbl_80358778);
    }
    for (s32 i = 0; i < 5; i++) {
        u8* limb = ((u8**)arg3)[i];
        if (limb != NULL) {
            u8* obj = *(u8**)(limb + 0x20);
            if (obj != NULL) {
                obj -= 0x264;
            }
            LimbPlayReaction(obj, sp8 + i * 0x100, arg4);
        }
    }
    u8* ch = *(u8**)(arg3 + 0x1C);
    if (ch != NULL) {
        ch -= 0xC48;
    }
    CharacterStartReaction(ch);
}

// 0x800424DC
// Battle intro state step. State at +0x10: 0 = first-fighter intro (sound / voice cue), 1 = second
// fighter reaction setup, 2 = idle, otherwise finish: pick the result flag for the save block,
// signal the game flow and call the owner's virtual slot 0x18. Returns 1 when done.
s32 BattleIntroOutro_TickOutro(u8* arg0) {
    if (gScriptCtx[0x1C] == 0x1D) {
        if (PadGetButtons(*(s32*)(gScriptCtx + 0x38)) != 0) {
            *(f32*)(arg0 + 0x4) = lbl_805FD150;
            BattleTimer_Reset();
            BattleReset(gBattle);
            return 1;
        }
        return 0;
    }
    if (arg0[0xD] != 0) {
        *(s32*)(arg0 + 0x10) = 3;
    }
    u8* fighterB = *(u8**)(gBattle + 0xA4C);
    u8* other = *(u8**)(gBattle + 0xA00);
    if (other == fighterB) {
        other = *(u8**)(gBattle + 0xA04);
    }
    u8* anim = *(u8**)(arg0 + 0x14);
    u8* fighterA = *(u8**)(gBattle + 0xA00);
    bool advanced = false;
    if (anim != NULL) {
        if (fn_8018BE30(anim, lbl_805FD150) >= lbl_805FD160) {
            *(s32*)(arg0 + 0x10) = *(s32*)(arg0 + 0x10) + 1;
            advanced = true;
        }
    }
    if (!advanced) {
        if (arg0[0x9] != 0 && *(s32*)(arg0 + 0x10) < 3) {
            return 0;
        }
    }
    s32 state = *(s32*)(arg0 + 0x10);
    if (state >= 0 && state < 3) {
        if (state == 0) {
            u8* inner = *(u8**)(other + 0x10);
            u8* subject = (inner != NULL) ? *(u8**)(inner + 0x20) : NULL;
            if (subject != NULL) subject -= 0x264;
            if (gBattle[0xA5C] != 0) {
                Entity_CompositeCharacterPart_SetActive(subject, 0, 0);
                PlaySound(0xA34660C4u, 0, 0, 0, 0, 0);
            } else if (other == fighterA) {
                u8* hud = *(u8**)(arg0 + 0x1C);
                (*(VFn2*)(*(u8**)hud + 0x84))(hud, 0x0B8025EF);
                PlaySound(0xA34660C4u, 0, 0, 0, 0, 0);
            }
            arg0[0x9] = 1;
            *(s32*)(arg0 + 0x10) = *(s32*)(arg0 + 0x10) + 1;
            state = 1;
        }
        if (state == 1) {
            u8* inner = *(u8**)(fighterB + 0x10);
            u8* subject = (inner != NULL) ? *(u8**)(inner + 0x20) : NULL;
            if (subject != NULL) subject -= 0x264;
            *(u8**)(arg0 + 0x14) = (*(VFnPtr*)(*(u8**)subject + 0x10))(subject);
            if (Battle_IsBossFight() != 0 && fighterB == *(u8**)(gBattle + 0xA04)) {
                FighterPlayReaction(arg0, &lbl_805F8580, 0x24, fighterB, 0);
            } else {
                gBattleMirrorX = 0;
                FighterPlayReaction(arg0, &lbl_805F8584, 0x34, fighterB, 0);
            }
            gBattleMirrorY = (fighterB != *(u8**)(gBattle + 0xA00));
            if (fighterB == fighterA) {
                PlaySound(0xA71D3E8Eu, 0, 0, 0, 0, 0);
            }
            *(f32*)(arg0 + 0x4) = lbl_805FD150;
        }
        return 0;
    }
    arg0[0x8] = (fighterB == *(u8**)(gBattle + 0xA00));
    u8 final = gBattle[0xA5C];
    if (CombatContext_Get() != NULL) {
        CombatContext_Get();
        BattleRoster_CopyActiveNames();
    }
    if (arg0[0x8] != 0) {
        *(s32*)(gSaveSystem + 0x138) = (final == 0) ? 0 : 3;
    } else {
        *(s32*)(gSaveSystem + 0x138) = (final == 0) ? 1 : 2;
    }
    fn_800E75E8(1);
    GameFlowSignal(0xBB234A92, 0, 0);
    (*(VFn2*)(*(u8**)arg0 + 0x18))(arg0, 0);
    return 1;
}

// 0x80048BF4
// Starts the HUD turn-marker animation for the side when its state changes (only on the combat HUD).
void BattleHudSetTurn(s32 side, BOOL on) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    if (*(u32*)set != kHashHudScreen) return;
    void* el = ScreenSetFindElement(set, gBattleHudElementHashes[side]);
    if (el != NULL && on != gBattleHudSideHasTurn[side] && (on == 1 || BattleHud_SetActionLabel(side) != 0)) {
        gBattleHudSideHasTurn[side] = on;
        UIPlayAnim(el, gBattleHudAnimHashes[side * 2 + on]);
    }
}

// 0x8004AD24
// Attack start: sets the camera animation (boss or normal), records the attacker and, for each
// of the two fighters, looks up the chosen action/limb, flags which side reacts and spawns the
// ability particle effect on the limb. Most of the body is debug text output (SysSprintf).
void BattlePresenter_BeginRound(u8* arg0, s32* arg1) {
    SysSprintf(gSysBuildInfo, lbl_80358C68);
    *(f32*)(arg0 + 0x8) = lbl_805FD22C;
    if (Battle_IsBossFight() != 0) {
        PlayBossCameraAnimation((u32)(uintptr_t)Battle_GetAttackCameraAnim());  // lint:ok id, not a pointer
    } else {
        PlayCameraAnimation((u32)(uintptr_t)Battle_GetAttackCameraAnim());  // lint:ok id, not a pointer
    }
    *(s32*)(arg0 + 0x10) = RoundGetAttacker(arg1);
    *(u8*)(arg0 + 0x14) = 1;
    if (*arg1 != 6) {
        for (s32 i = 0; i < 2; i++) {
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x10);
            u8* fighter = ((u8**)(gBattle + 0xA00))[i];
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x20, fighter);
            u8* choiceSrc = fighter + 0x20;
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x38, choiceSrc);
            s32 choice[3];
            FighterStatsGetChoice((u8*)choice, choiceSrc);
            s32 limbIdx = choice[2];
            ChoiceDestroy(choice, -1);
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x38, choiceSrc);
            u8* limb = ((u8**)fighter)[limbIdx];
            if (limb == NULL) continue;
            s32 choice2[3];
            FighterStatsGetChoice((u8*)choice2, choiceSrc);
            s32 actionIdx = choice2[0];
            ChoiceDestroy(choice2, -1);
            u8* db = *(u8**)((u8*)gGameDb + 0xC);
            s32 ability = *(s32*)(*(u8**)(limb + 0x28) + 0x20);
            u8* action = *(u8**)(db + 0x430) + actionIdx * 0x14;
            u8* type = *(u8**)(db + 0x8) + *(s32*)(action + 0x4) * 0x24;
            s32 statKey = *(s32*)(type + 0x8);
            if (statKey == 0 && *(u8*)(arg0 + 0x6) == 0 && ability == 0xF && *(s32*)(arg0 + 0x10) == i) {
                *(u8*)(arg0 + i + 0x4) = 1;
                *(u8*)(arg0 + 0x6) = 1;
            }
            if ((statKey == 1 || i == *(s32*)(arg0 + 0x10)) && ability == 0xA) {
                *(u8*)(arg0 + i + 0x4) = 1;
            }
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x50);
            if (*(u8*)(arg0 + i + 0x4) == 0) continue;
            if (*(f32*)(arg0 + 0x8) < lbl_805FD230) *(f32*)(arg0 + 0x8) = lbl_805FD230;
            if (ability == -1 || ability >= 0x10) continue;
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x60);
            u8* rec = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x3610) + ability * 0x24;
            s32 effect = *(s32*)(rec + 0x10);
            if (effect == -1 || effect >= 0x2A9) continue;
            s32 effectId = *(s32*)((u8*)AbilityEffect(gGameDb, ability) + 0xC);
            s32 limbSlot = *(s32*)((u8*)AbilityEffect(gGameDb, ability) + 0x8);
            u32 emitter = EffectEmitter(gGameDb, effectId, limbSlot);
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x70);
            u8* fx = ((u8**)((u8**)(gBattle + 0xA00))[i])[limbSlot];
            if (fx != NULL) {
                u8* target = *(u8**)(fx + 0x20);
                if (target != NULL) target -= 0x264;
                PlayAttachedParticleEffectAtEmitter(target, kAbilityEffects[effect], emitter);
            }
        }
    }
    *(f32*)(arg0 + 0xC) = lbl_805FD228;
    SysSprintf(gSysBuildInfo, lbl_805F8698);
}

// 0x8004B0E4
// End-of-battle-turn ability cleanup for both sides: removes the per-limb ability particle
// effects, and when a limb's counter is positive (and no turn lock) notes ability 7 and
// plays its effect.
void BattlePresenter_EndRound(u8* arg0, s32* arg1) {
    SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x80);
    *(u8*)(arg0 + 0x14) = 0;
    for (s32 side = 0; side < 2; side++) {
        s32 noted = 0;
        s32* cnt = arg1 + side * 5;
        void* round = 0;
        for (s32 limb = 0; limb < 5; limb++) {
            round = *(void**)(gBattle + 0xA0C);
            u8* obj = (*(u8***)(gBattle + 0xA00 + side * 4))[limb];
            if (obj != 0) {
                SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x8C);
                u8* emitterObj = *(u8**)(obj + 0x20);
                if (emitterObj != 0) emitterObj -= 0x264;
                s32 ab = fn_802152E4(round, side, limb);
                if (ab != -1 && ab < 0x10) {
                    u8* rec = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x3610) + ab * 0x24;
                    u32 eff = kAbilityEffects[*(s32*)(rec + 0x10)];
                    u8* e = (u8*)AbilityEffectForLimb(gGameDb, ab, limb);
                    RemoveSpecificAttachedParticleEffectAtEmitter(
                        emitterObj, eff, EffectEmitter(gGameDb, *(s32*)(e + 0xC), limb));
                }
            }
            if (cnt[limb] > 0 && *(s32*)(gBattle + 0xA4C) == 0) {
                SysSprintf(gSysBuildInfo, lbl_80358C68 + 0x98);
                noted = 1;
                RoundNoteAbility(round, side, limb, 7);
                BattleHudSetTurn(side, 0);
                if (*(f32*)(arg0 + 0x8) < 1.0f) *(f32*)(arg0 + 0x8) = 1.0f;
            }
        }
        if (noted != 0) {
            SysSprintf(gSysBuildInfo, lbl_80358C68 + 0xA4);
            s32 effect = *(s32*)((u8*)AbilityEffect(gGameDb, 7) + 0xC);
            s32 limb = *(s32*)((u8*)AbilityEffect(gGameDb, 7) + 0x8);
            u32 em = EffectEmitter(gGameDb, effect, limb);
            u8* tbl = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x3610);
            u8* obj = (*(u8***)(gBattle + 0xA00 + side * 4))[limb];
            if (obj != 0) {
                u8* emitterObj = *(u8**)(obj + 0x20);
                if (emitterObj != 0) emitterObj -= 0x264;
                PlayAttachedParticleEffectAtEmitter(emitterObj, kAbilityEffects[*(s32*)(tbl + 0x10C)], em);
            }
        }
    }
    CombatHud_RefreshFighters();
    *(u8*)(arg0 + 0x6) = 0;
    SysSprintf(gSysBuildInfo, lbl_805F8698);
}

// 0x8004B3E0
// Advances the timer at +0xC by farg0 while it is below the limit at +0x8; returns 0 while running.
// Once the timer is done, clears the flag bytes at +4/+5 and returns 1. The turn flag (+0x14) ends the turn.
s32 BattlePresenter_Tick(u8* arg0, f32 farg0) {
    f32 cur = *(f32*)(arg0 + 0xC);
    if (*(f32*)(arg0 + 0x8) > cur) {
        f32 next = cur + farg0;
        *(f32*)(arg0 + 0xC) = next;
        if (next >= lbl_805FD228 && *(u8*)(arg0 + 0x14) != 0) {
            BattleHudSetTurn(*(s32*)(arg0 + 0x10), 0);
        }
        return 0;
    }
    if (*(u8*)(arg0 + 0x14) != 0) {
        BattleHudSetTurn(*(s32*)(arg0 + 0x10), 0);
    }
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x5) = 0;
    return 1;
}

// 0x8013FE28
// Cancels the current battle: StatusFlags_Clear(1), posts event 0x4E, then fn_801F5814(1).
void CancelBattle(void) {
    StatusFlags_Clear(1);
    EventPost(0x4E, NULL);
    fn_801F5814(1);
}

// 0x8020E668
void FighterDeleteSlotLink(u8* arg0, s32 arg1, s32 arg2) {
    u8* a = *(u8**)(arg0 + arg2 * 4);
    u8* b = *(u8**)(arg0 + arg1 * 4);
    u8* slot;
    u8* cb;
    u8* cc;

    if (a == NULL || b == NULL) {
        return;
    }
    slot = b + arg2 * 4;
    cb = *(u8**)(a + 0x8);
    cc = *(u8**)(slot + 0xC);
    if (cc != NULL) {
        (*(VFlagFn*)(*(u8**)cc + 0x8))(cc, 1);
    }
    if (cb != NULL) {
        (*(VFlagFn*)(*(u8**)cb + 0x8))(cb, 1);
    }
    *(u8**)(a + 0x8) = NULL;
    *(u8**)(slot + 0xC) = NULL;
}

// 0x8020E864
// Releases the object at +0x8 (vtable slot 0x8 with arg 1, then clears it), releases the five objects in
// the +0xC slot array the same way, calls LimbStatusDestroy on the sub-block at +0x28 and deletes the object when arg1 > 0.
void FighterSlot_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* p = *(u8**)(arg0 + 0x8);
        if (p != NULL) {
            (*(void (**)(u8*, s32))(*(u8**)p + 0x8))(p, 1);
            *(void**)(arg0 + 0x8) = NULL;
        }
        p = *(u8**)(arg0 + 0x8);
        if (p != NULL) {
            (*(void (**)(u8*, s32))(*(u8**)p + 0x8))(p, 1);
        }
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)(arg0 + 0xC + i * 4);
            if (obj != NULL) {
                (*(void (**)(u8*, s32))(*(u8**)obj + 0x8))(obj, 1);
                *(void**)(arg0 + 0xC + i * 4) = NULL;
            }
        }
        LimbStatusDestroy(arg0 + 0x28, -1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
}
}

// 0x80212E10
// Returns 1 when the word at +0xA00 equals the word at +0xA4C, else 0.
extern "C" u32 BattleFirstFighterWon(u8* a3) {
    return *(s32*)(a3 + 0xA00) == *(s32*)(a3 + 0xA4C) ? 1u : 0u;
}

// 0x80213130
// Stores a4 in slot [count] of the list at +0xA1C, where count is the word at +0xA30, then counts up by one. The
// store can land on the counter itself (slot 5 is the word at +0xA30), and the original then counts up from that
// word as it now stands, so the count is read again after the store.
extern "C" void BattleAddListener(u8* a3, s32 a4) {
    s32 count = *(s32*)(a3 + 0xA30);
    *(s32*)(a3 + 0xA1C + count * 4) = a4;
    *(s32*)(a3 + 0xA30) = *(s32*)(a3 + 0xA30) + 1;
}

// 0x80213150
extern "C" void BattleSetIntroOutro(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA34) = a4;
}

// 0x80213810
extern "C" void BattleSetPresenter(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA38) = a4;
}

extern "C" {
// 0x802207A0
// Appends a copy of text to a fixed-capacity string list (capacity +4, count +8, strings +0xC).
// Returns FALSE when the list is full.
BOOL BattleLogAdd(void* log, const char* text) {
    u8* l = (u8*)log;
    s32 count = *(s32*)(l + 0x8);
    if (count == *(s32*)(l + 0x4)) return 0;
    StrCopy(((char**)*(u8**)(l + 0xC))[count], text);
    *(s32*)(l + 0x8) = *(s32*)(l + 0x8) + 1;
    return 1;
}
}

#include "revolution.h"
#include "engine/engine.h"
#include "engine/rend.h"
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

extern "C" {
void* MemAllocSmall(u32 size);                                       // 0x801D41CC

void  MemFreeSmall(void* p);                                         // 0x801D4340

extern u8 gXMidiSongReaderVtable[];            // 0x80389160 (vtable)

void MidiTrack_Step(u8* p, u32* ticks);

extern u32 lbl_803497F0[];                                      // 0x803497F0 (CRC32 table)

void AttachedEffects_ReleaseAll(u8* p, s32 flag);                         // 0x801ED050

f32   FieldRepairGetHealthPoints(s32 slot);                                         // 0x8002D524

void  Character_AttachLimbs(u8* chr);                                          // 0x8004B938

void  Character_DetachLimbs(u8* chr);                                          // 0x8004BA50

void  fn_8004C710(u8* chr, s32 a, s32 b);                            // 0x8004C710

void  CharacterRepairPart(u8* fighters, s32 slot, s32 delta);                // 0x8004E060

s32   CharacterGetPartHealth(u8* fighters, s32 slot);                           // 0x8004E2A4

s32   CharacterGetPartMaxHealth(u8* fighters, s32 slot);                           // 0x8004E2C4

u32   CharacterHasPart(u8* fighters, s32 slot);                           // 0x8004E2E4

void  Game_SetTimeScale(f32 t);                                            // 0x801F0658

u8*   GameDb_FindPartLimbRow(GameDb* db, s32 key);                              // 0x80216658

void  SaveCountFullFieldRepairs(u8* save, s32 n);                                  // 0x80229030

extern const s32 gLimbEmitterIds[];     // 0x80347A60 (limb index -> emitter id)

extern const u32 gEmitterIdHash[];     // 0x803881B4 (emitter id -> emitter)
}

// Defined in progress.cpp with C++ linkage.
struct SaveProgress;

extern "C++" {
u32  SaveGetFieldRepairRecord(SaveProgress* s);                      // 0x8022954C

void SaveSetFieldRepairRecord(SaveProgress* s, u32 points);          // 0x80229554
}

typedef u8* (*VFnP)(u8*);

extern "C" {
void  QuatGetForward(Vec3* out, const Quat* q);                 // 0x801454CC

void  Quat_GetMatrixAxis(f32* out, u8* quat);                          // 0x801455E0

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                             // 0x801EC880

void  AttachedEffects_Start(u8* p, u32 a, u32 b);                         // 0x801EC8C4

extern u32  lbl_8035916C[];                                     // 0x8035916C

extern Vec3 lbl_803475D0;                                       // 0x803475D0

s32    World_RecordZoneResource(u8* world, u8* obj, s32 a);                       // 0x8012E7B0

void   AnimActor_Destroy(void* p);                                         // 0x8018A78C

void   EntityPart_FreeBuffer(u8* p);                                           // 0x801EC03C

extern u8   gWorldState[];                 // 0x803E6D00 (first word: pointer to the world block)
}

typedef void (*VFn)(void* self);

typedef void* (*VGetFn)(void* self);

typedef s32 (*VIntFn)(void* self);

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

void  XIBasePart_Construct(u8* a3);                              // 0x8020EA84
}

extern u8 gCompositeCharacterPartVtable[];

typedef u8*  (*GetObjFn)(u8*);                                   // object vtable +0xC / +0xCC / +0x10

extern "C" {
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0

s32    WorldGetPhase(void* world);                                    // 0x800D83A8

s32    fn_800D5800(u8* p);                                            // 0x800D5800

void   fn_80146180(void* quat, const Vec3* axis, f32 angle);          // 0x80146180 (rotate quat about axis)

BOOL   Entity_Detach(void* unused, u8* obj);                            // 0x801B50B0

void   AttachedEffects_RemoveById(u8* p, s32 idx, u32 a, s32 immediate);             // 0x801ECDE8

BOOL   FighterPartIsBroken(u8** slot);                                        // 0x80212E28

s32    GameDb_GetLevelGroundType(GameDb* db, u32 key);                              // 0x80216754

extern u8  gParticleEffectMgr[];               // 0x8047C760 (effect manager)

extern s32 gLookAtTarget;                 // 0x805FB1C4

void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                            // 0x8012F8B8

void    BattleListener_Init(u8* p, s32 a2);

extern u8  gCompositeCharacterCombatCBVtable[];      // 0x80358C28 (vtable)

extern f32 lbl_805FD200;        // 0x805FD200

extern u8 gXBaseGestureCallbackVtable[];   // 0x80388EB0 (vtable)

extern const char lbl_80388E98[];  // 0x80388E98 (string)
}

typedef void (*FnVoidObjPtr)(void*, void*);

extern u8          gPartSlotNames[];            // 0x80388D28 (part slot names)

extern "C" {
u8* FighterSlot_Init(u8* p, u8* a, u8* b);

void   TargetListDecode(void* t, const u32* mask, s32 side);          // 0x80216240

void*  TargetListDestroy(void* t, s32 del);                           // 0x80216200

void   TargetListInit(void* t);                                       // 0x802161DC

u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814

s32    GameDbFindStrikeSound(GameDb* db, s32 a, s32 b);                         // 0x802166AC

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)
}

typedef u8* (*ObjGetFn)(u8*);

// Lazily creates the voice SFX handle (inlined in the original).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

extern "C" {
extern "C++" void SessionSetTimer(u8* session, f32 seconds, u8 flag);   // 0x80012C2C (session.cpp)

char*  BattleRoleLabel(s32 idx, u8* buf);                      // 0x80040F20

char*  BattleSideLabel(s32 idx, u8* buf);                      // 0x80040EFC

s32    BattleScene_GetMode(void);                                  // 0x80041A8C

extern u8 gSgPassTypeFuncs[];                    // 0x80348F38 (overlay dispatch table)

void* fn_801DA758(void* v);                  // 0x801DA758

void FieldRepairSetHealthPoints(s32 idx, f32 ratio, u32 extra);  // 0x8002D508
}

typedef void (*OverlayFn)(void*, s32, u32);   // overlay table (gSgPassTypeFuncs) +0x24: (target, id, float bits)

extern "C" {
extern u8   gPrescriptedChoices[];             // 0x8055CAB0 (choice table)
}

extern u8   gXBaseActionSelectionCallbackVtable[];                // 0x80388E80 (vtable)

extern "C" {
void  PartAnimKey(char* buf, s32 a, s32 b);             // 0x802152FC

char* strcat(char* dst, const char* src);               // 0x80338898

void* PartResource_Acquire(u32 hash, s32 a, s32 b);              // 0x8003DB78

void* GetWorldParams(void);                                // 0x801F06FC

void  fn_801DB398(u8* a, u32 hash, u8* b);     // 0x801DB398

void  FighterSlot_Delete(u8* p, s32 del);                      // 0x8020E864

extern s32 gCombatPartZonesRequested;            // 0x805FB034

extern u8 gIsBossFight;           // 0x805FB030
}

extern "C++" s32 gZoneResourceSize; // 0x805FB94C

extern "C" {
void BattleHudSetTurn(s32 side, BOOL on);                         // 0x80048BF4

void BattleListener_Done(u8* p);                                          // 0x8020F290

extern f32 lbl_805FB0C8;           // 0x805FB0C8

extern f32 lbl_805FD220;           // 0x805FD220

const char* AnimSetName(s32 id);


u8*   Limb_DeletingDtor(u8* p, s32 del);                  // 0x8020EA94

u8*   GameEntity_Delete(u8* p, s32 del);                  // 0x80062CE0

void  ReactionBuildForActionRow(char* out, s32 limb, void* fighter, s32 action);  // 0x8021570C

extern const char* const gReactionSlotNames[];   // 0x80389058 (reaction slot name table)

void Prop_Teardown(u8* p);
}

typedef void (*VFnObjF32)(u8*, f32);

extern "C" {
void Prop_Despawn(u8* p, s32 a1);

void Prop_Update(u8* p, f32 delta);

void EffectRows_FreeAllItems(u8* p);

void AttachedEffects_CopyFrom(u8* arg0, u8* arg1);          // 0x801EBFBC

void RenderObjectModel_CopyTracks(u8* dst, u8* src, s32 mode);          // 0x801DA5F4

void AnimActor_Reset(u8* h, void* a);       // 0x8018C0A8

void AnimActor_PlayClip(u8* obj, u8* entry, s32 a, s32 b, f32 c, f32 d);   // 0x8018B2CC

void AnimActor_Update(u8* obj, f32 t);       // 0x8018A948

void EntityUpdate(void* entity);        // 0x80010298

extern f32 lbl_805FD11C;

extern f32 lbl_805FD140;

extern f32 lbl_805FD144;

extern f32 lbl_805FD148;

extern f32 lbl_805FD14C;

extern f32 lbl_803C4F30[4];

extern f32 lbl_803C4F40[4];

extern f32 lbl_803C4F50[4];

extern u8 lbl_803C5328[];  // 0x803C5328 (3-float record)

extern u8 lbl_803C5338[];  // 0x803C5338 (3-float record)

extern u8 lbl_803C5348[];  // 0x803C5348 (3-float record)

extern f32 lbl_805FD1F0;  // 0x805FD1F0

extern f32 lbl_805FD1F4;  // 0x805FD1F4

extern f32 lbl_805FD1F8;  // 0x805FD1F8

extern f32 lbl_805FD1FC;  // 0x805FD1FC

extern f32 lbl_805FD204;  // 0x805FD204
}

typedef u8*  (*GetCCFn)(void*);                                  // object vtable +0xCC

extern "C" {
u8**   FighterGetSlot(u8* f, s32 i);                                   // 0x8020E794

s32    PartMatchup(s32 defA, s32 defB);                                // 0x80213988

void   SelectedAction_GetChoice(u8* out);                                           // 0x80047230 (fills the chosen-action record)

s32    CombatHud_GetSelectedPart(void);                                              // 0x8004935C (selected part slot)
}

extern s32          lbl_80347DF8[];           // 0x80347DF8 (five words, default 3)

extern "C" {
struct TargetList5 { s32 limbs[5]; s32 count; };
}

// Virtual call through the vtable of obj (slot at +off), taking no arguments besides obj.
static u8* CallVirtualRet(u8* obj, s32 off) {
    return ((u8* (*)(u8*))(*(void**)(*(u8**)obj + off)))(obj);
}

extern "C++" void fn_801B503C(u8* p);   // 0x801B503C (defined in small_801Bb.cpp, C++ linkage)

extern "C" {
s32      fn_801DA780(u8* a3);

u8*      fn_801DA788(u8* a3, s32 i);

extern f32 lbl_805FD270;     // 0x805FD270

extern f32 lbl_805FD274;     // 0x805FD274
}

typedef void (*VFnIdx)(void*, u32);                               // vtable slot with a u32 argument

extern "C" {
void  __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8

extern u8  lbl_8055CA08[];

s32 AnimSetFindClip(void* set, s32 anim);                              // 0x801AC2FC

u8* AnimSetGetClip(void* set, s32 index);                              // 0x801AC164

void ReactionBuildHit(void* round, u8* out, s32 side);                 // 0x80214F5C
}

extern "C++" u8 gBattleAnims;           // 0x805F8598

extern "C" {
void fn_80050164(u8* a0, u8* ctx);                                 // 0x80050164

s32  Prop_Reset(u8* p, s32 a1, s32 a2);                           // 0x80069180 (returns GameEntity_Reset's result, see Entity_Reset: 1)

typedef s32 (*VFn_i)(u8*);

typedef s32 (*VFn_ii)(u8*, s32);

typedef u8* (*VFn_pf)(u8*, u8*, f32);

void   ReactionBuildNamed(char* out, s32 limb, void* fighter, s32 reaction);   // 0x802156B0

void   PropPlayAnim(void* prop, int a, int b, BOOL once);                 // 0x80069350

void   AnimPlayer_SetTimeFraction(u8* p, f32 t);                                         // 0x8018BEA4

const char* LimbEnumName(s32 idx);                                         // 0x8020E3D8

s32    fn_80336BF8(u8* file, const char* fmt, ...);                       // 0x80336BF8

extern u8   __files[];               // 0x803B4978
}

extern s32 kLimbParentSlots[];            // 0x80349620 (s32 table)

extern u8 gXPresetActionSelectionCallbackVtable[];             // 0x80388EE8 (vtable)

extern const char lbl_80388EC8[];     // 0x80388EC8 (string copied into the object)

// Debug hook globals (C++ linkage, like the other lbl_ globals). Null in retail builds.
extern void* gDebugRecordAllocHook;   // 0x805FBBD0 (allocator hook, called with r3 passed through)

extern void* gDebugRecordFinishHook;   // 0x805FBBD4 (finish hook, called with r3/r4 passed through)

extern u8 gNetBattleIsGuest[];

extern "C" {
void LimbStartFall(u8* self, s32 flag);  // 0x8004F3E4

void PlayAttachedParticleEffectAtEmitter(void* a0, u32 a1, u32 a2);  // 0x800F4C9C

void PlayCameraAnimation(u32 a0);  // 0x800F4EB4

s32 LimbPlayNamedAnim(void* obj, const char* name, s32 arg2);  // 0x8004F0DC
}

extern "C" void MidiTrack_Rewind(u8* a3);  // 0x8021FF78

extern "C" {
// 0x8003DCE0
// Releases the object returned by vtable slot 0xCC (clearing the back reference at +0x268), then
// either notifies the zone resource (flag bit 0 of +0xB8) or decrements the use count of the
// matching entry in the list owned by GetWorldParams().
void LimbRelease(u8* obj) {
    if (obj == NULL) return;
    typedef u8* (*GetFn)(u8*);
    u8* h = (*(GetFn*)(*(u8**)obj + 0xCC))(obj);
    if (h != NULL) {
        *(s32*)(obj + 0x268) = 0;
        FighterSlot_Delete(h, 1);
    }
    if (*(u32*)(obj + 0xB8) & 1) {
        u8* world = *(u8**)gWorldState;
        fn_801DB398(*(u8**)(world + 0x1A4) + gZoneResourceSize + 0xE4, 0x2C733C94u, obj);
        return;
    }
    u8* list = **(u8***)((u8*)GetWorldParams() + 0x8);
    for (s32 i = 0; i < *(s32*)(list + 0x48); i++) {
        u8** tbl = *(u8***)(list + 0x44);
        if (tbl[i] != NULL) {
            u8* link = *(u8**)(obj + 0x9C);
            u32 key = link != NULL ? *(u32*)(link + 0x8) : 0;
            u8* ent = tbl[i];
            if (*(u32*)(ent + 0x4) == key && *(s32*)ent > 0) {
                *(s32*)ent = *(s32*)ent - 1;
            }
        }
    }
}

// 0x8003DDE8
// Looks up the geometry/prop entry for a part kind: builds the part key + "_geo" (+ "_lr"),
// finds it through CharacterFind (bo00 parts, "_propgroup1") or PartResource_Acquire. When missing,
// logs the key and falls back to a hard-coded hash per kind (0..4) for PartResource_Acquire.
void* LimbSpawnForPart(void* unused, s32 kind, s32 arg2, s32 lowRes, s32 arg4) {
    char key[0x80];
    char msg[0x108];
    u32 hash;
    void* r;
    PartAnimKey(key, kind, arg2);
    if (lowRes != 0) strcat(key, "_lr");
    strcat(key, "_geo");
    if (fn_80338BC0(key, "bo00") != NULL) {
        strcat(key, "_propgroup1");
        hash = StringHash(key);
        r = CharacterFind((s32)hash);
        gCombatPartZoneLoaded[gCombatPartZonesRequested++] = 1;
        ((u8*)&gIsBossFight)[0] = 1;
    } else {
        strcat(key, "A");
        hash = StringHash(key);
        r = PartResource_Acquire(hash, arg4, lowRes);
    }
    if (r == NULL) {
        SysSprintf(msg, "The part list is missing a part it should have - %s\n", key);
        switch (kind) {
        case 0: hash = lowRes ? 0xE1EA69ADu : 0x4473EF72u; break;  // p_hd_sha001[_lr]_geoA
        case 1: hash = lowRes ? 0x00ECE0A0u : 0xB0FA15BCu; break;  // p_lg_ski001[_lr]_geoA
        case 2: hash = lowRes ? 0x4E809A74u : 0x3743614Fu; break;  // p_la_fee001[_lr]_geoA
        case 3: hash = lowRes ? 0x6E9930BBu : 0xB3D7695Du; break;  // p_ra_gun003[_lr]_geoA
        case 4: hash = lowRes ? 0xAF41A96Cu : 0xA39A0B94u; break;  // p_to_bul001[_lr]_geoA
        default: break;
        }
        r = PartResource_Acquire(hash, arg4, lowRes);
    }
    return r;
}
}

// 0x8004182C
extern "C" void BattleTimer_AddAnimationTime(f32 f1) {
    gBattleTotalAnimationTime = gBattleTotalAnimationTime + f1;
}

extern "C" {
// 0x80041854
// Sets the vector at lbl_803C4F30 to (c0, c1, c0).
void fn_80041854(void) {
    lbl_803C4F30[0] = lbl_805FD118;
    lbl_803C4F30[1] = lbl_805FD11C;
    lbl_803C4F30[2] = lbl_805FD118;
}
}

// 0x80041874
extern "C" void fn_80041874(u8* a3) {
    *(u8*)(a3 + 0x0) = 0;
}

extern "C" {
// 0x800418C0
// Sets the vector at lbl_803C4F40 to (c0, c1, c0).
void fn_800418C0(void) {
    lbl_803C4F40[0] = lbl_805FD140;
    lbl_803C4F40[1] = lbl_805FD144;
    lbl_803C4F40[2] = lbl_805FD140;
}

// 0x80041994
// Per-frame menu check: when no pad button is held, BattleScene_GetMode() bit 0 is set and the byte at
// +0xC is nonzero, refreshes the two name buffers for both sides (with the side flag at sSirHeader+0x820
// forced to 1); otherwise calls the object's slot-0x14 update.
void StepListener_Update(u8* arg0) {
    u8 buf0[0x100];
    u8 buf1[0x100];
    if (PadGetButtons(*(s32*)(gScriptCtx + 0x38)) != 0 || !(BattleScene_GetMode() & 1) || *(u8*)(arg0 + 0xC) == 0) {
        (*(void (**)(u8*))(*(u8**)arg0 + 0x14))(arg0);
        return;
    }
    u8* round = *(u8**)(arg0 + 0x4);
    u8 saved = *(u8*)(sSirHeader + 0x820);
    s32 i = 0;
    *(u8*)(sSirHeader + 0x820) = 1;
    do {
        s32 isAttacker = (RoundGetAttacker(round) == i);
        BattleRoleLabel(isAttacker, buf0);
        BattleSideLabel(i, buf1);
        i += 1;
    } while (i < 2);
    *(u8*)(sSirHeader + 0x820) = saved;
}

// 0x80041A94
// Sets the vector at lbl_803C4F50 to (c0, c1, c0).
void fn_80041A94(void) {
    lbl_803C4F50[0] = lbl_805FD148;
    lbl_803C4F50[1] = lbl_805FD14C;
    lbl_803C4F50[2] = lbl_805FD148;
}

// 0x800496BC
// Sets the record {a, b, a} from two constants.
void fn_800496BC(void) {
    f32 a = lbl_805FD1F0;
    f32 b = lbl_805FD1F4;
    *(f32*)(lbl_803C5328 + 0x0) = a;
    *(f32*)(lbl_803C5328 + 0x4) = b;
    *(f32*)(lbl_803C5328 + 0x8) = a;
}

// 0x800497D4
// Sets the record {a, b, a} from two constants.
void fn_800497D4(void) {
    f32 a = lbl_805FD1F8;
    f32 b = lbl_805FD1FC;
    *(f32*)(lbl_803C5338 + 0x0) = a;
    *(f32*)(lbl_803C5338 + 0x4) = b;
    *(f32*)(lbl_803C5338 + 0x8) = a;
}

// Resets an object to its default state (vtable, flags, counters).
// 0x800497F4
u8* AttackSequence_Init(u8* arg0) {
    BattleListener_Init(arg0, 3);
    *(void**)(arg0 + 0x00) = gCompositeCharacterCombatCBVtable;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 4;
    *(u8*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x3C) = lbl_805FD200;
    *(f32*)(arg0 + 0x40) = lbl_805FD200;
    *(u8*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x0C) = -1;
    *(u8*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x10) = -1;
    *(u8*)(arg0 + 0x15) = 0;
    for (s32 i = 0x21; i <= 0x2E; i++) *(u8*)(arg0 + i) = 1;
    for (s32 i = 0x2F; i <= 0x38; i++) *(u8*)(arg0 + i) = 0;
    return arg0;
}

// 0x8004A5D4
// Battle intro: resets the attack-sequence record, builds each side's hit reaction names, finds the
// longest matching clip per side (+0xC), picks the side that has to take the hit (+0x18/+0x1C), and
// when battle anims are on plays the hit reaction on the victim and the recover reaction on the
// other fighter. Finishes by updating the turn HUD.
void AttackSequence_Begin(u8* arg0) {
    u8 hit[0x500];     // 5 reaction names of 0x100 bytes
    u8 recover[0x500];
    u8 choice[12];     // local choice record (s32 +0, u8 +4, s32 +8)
    s32 sideVals[2] = {4, 4};

    *(u8*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x3C) = 0.0f;
    *(f32*)(arg0 + 0x40) = 0.0f;
    for (s32 i = 0x21; i <= 0x2E; i++) {
        *(u8*)(arg0 + i) = 0;
    }
    *(s32*)(arg0 + 0x18) = 0;
    u8* round = *(u8**)(arg0 + 4);
    gBattleMirrorY = 0;
    gBattleMirrorX = 0;
    u8* entry = round;
    for (s32 side = 0; side < 2; side++) {
        *(s32*)(choice + 0) = *(s32*)(entry + 0x30);
        *(u8*)(choice + 4) = *(u8*)(entry + 0x34);
        s32 v = *(s32*)(entry + 0x38);
        *(s32*)(choice + 8) = v;
        sideVals[side] = v;
        ReactionBuildHit(round, hit, side);
        u8** team = *(u8***)(gBattle + side * 4 + 0xA00);
        if (fn_80338BC0((char*)(hit + 0x400), "idle") != NULL) {
            *(u8*)(arg0 + 0x14 + side) = 1;
        } else {
            *(u8*)(arg0 + 0x14 + side) = 0;
        }
        *(s32*)(arg0 + 0xC + side * 4) = -1;
        for (s32 j = 0; j < 5; j++) {
            u8* limbObj = team[j];
            if (limbObj != NULL) {
                u8* limb = *(u8**)(limbObj + 0x20);
                if (limb != NULL) {
                    limb -= 0x264;
                }
                u8* anim = *(u8**)(limb + 0x9C);
                s32 clip = -1;
                if (anim != NULL && *(void**)(anim + 0x48) != NULL) {
                    s32 idx = AnimSetFindClip(*(void**)(anim + 0x48), (s32)StringHash((const char*)(hit + j * 0x100)));
                    if (idx >= 0) {
                        clip = *(s32*)(AnimSetGetClip(*(void**)(anim + 0x48), idx) + 0x28);
                    }
                }
                if (clip > *(s32*)(arg0 + 0xC + side * 4)) {
                    *(s32*)(arg0 + 0xC + side * 4) = clip;
                }
            }
        }
        ChoiceDestroy(choice, -1);
        entry += 0x38;
    }
    *(s32*)(arg0 + 0x1C) = sideVals[0];
    if (*(s32*)(arg0 + 0x10) > *(s32*)(arg0 + 0xC)) {
        *(s32*)(arg0 + 0x18) = 1;
        *(s32*)(arg0 + 0x1C) = sideVals[1];
    }
    u8* cam = *(u8**)(gBattleScene + 0x4D4);
    if (cam != NULL) {
        if ((*(s32 (**)(u8*))(*(u8**)cam + 0x10))(cam) != 0) {
            (*(void (**)(u8*, void*))(*(u8**)cam + 0x84))(cam, Battle_GetAttackCameraAnim());
        }
    }
    if (RoundGetAttacker(round) == 1) {
        gBattleMirrorY = 1;
    }
    if (gBattleAnims != 0) {
        s32 loser = *(s32*)(arg0 + 0x18);
        u8** victims = *(u8***)(gBattle + loser * 4 + 0xA00);
        ReactionBuildHit(round, hit, loser);
        for (s32 j = 0; j < 5; j++) {
            u8* limbObj = victims[j];
            if (limbObj != NULL) {
                u8* limb = *(u8**)(limbObj + 0x20);
                if (limb != NULL) {
                    limb -= 0x264;
                }
                LimbPlayReaction(limb, hit + j * 0x100, 0);
            }
        }
        u8* ch = *(u8**)((u8*)victims + 0x1C);
        if (ch != NULL) {
            ch -= 0xC48;
        }
        CharacterStartReaction(ch);
        u8** winners = *(u8***)(gBattle + (1 - *(s32*)(arg0 + 0x18)) * 4 + 0xA00);
        ReactionBuildRecover(recover, winners);
        for (s32 j = 0; j < 5; j++) {
            u8* limbObj = winners[j];
            if (limbObj != NULL) {
                u8* limb = *(u8**)(limbObj + 0x20);
                if (limb != NULL) {
                    limb -= 0x264;
                }
                LimbPlayReaction(limb, recover + j * 0x100, 1);
            }
        }
        ch = *(u8**)((u8*)winners + 0x1C);
        if (ch != NULL) {
            ch -= 0xC48;
        }
        CharacterStartReaction(ch);
    }
    BattleHudSetTurn(RoundGetAttacker(round), 0);
}

// 0x8004A94C
// Resets the battle HUD turn state: keeps the larger of the stored timer and the global maximum,
// zeroes the timers and flags, then calls BattleListener_Done.
void AttackSequence_Finish(u8* arg0) {
    f32 t = *(f32*)(arg0 + 0x3C);
    BattleTimer_AddAnimationTime(t);
    BattleHudSetTurn(0, 1);
    BattleHudSetTurn(1, 1);
    t = *(f32*)(arg0 + 0x3C);
    if ((lbl_805FB0C8 < t) && (t < lbl_805FD220)) {
        lbl_805FB0C8 = t;
    }
    *(u8*)(arg0 + 0x44) = 0;
    *(f32*)(arg0 + 0x3C) = lbl_805FD200;
    *(f32*)(arg0 + 0x40) = lbl_805FD200;
    gBattleMirrorY = 0;
    gBattleMirrorX = 0;
    gLookAtTarget = 0;
    BattleListener_Done(arg0);
}


// 0x8004AC48
// Sets the record {a, b, a} from two constants.
void fn_8004AC48(void) {
    f32 a = lbl_805FD200;
    f32 b = lbl_805FD204;
    *(f32*)(lbl_803C5348 + 0x0) = a;
    *(f32*)(lbl_803C5348 + 0x4) = b;
    *(f32*)(lbl_803C5348 + 0x8) = a;
}

// 0x8004E594
// Finds the two underscores in a name like "x_NAME_y" and returns the index of the animation set whose
// three-letter name matches the characters after the first one (-1 when not found).
s32 LimbNameAnimSetIndex(u8* arg0) {
    char* s = (char*)arg0;
    if (strchr(s, 0x5F) == NULL || strchr(strchr(s, 0x5F) + 1, 0x5F) == NULL) {
        return -1;
    }
    char* tail = strchr(strchr(s, 0x5F) + 1, 0x5F);
    for (s32 i = 0; i < 0x15; i++) {
        const char* name = AnimSetName(i);
        if ((s8)tail[1] == (s8)name[0] && (s8)tail[2] == (s8)name[1] && (s8)tail[3] == (s8)name[2]) {
            return i;
        }
    }
    return -1;
}

// 0x8004E684
// Init for the object: runs the base init, resets the vtable pair and the float/flag fields,
// and if the child at +4 exists, sets bit 0x1000 on it and its state byte to 0xC.
u8* Entity_CompositeCharacterPart_Construct(u8* p, s32 a, u8* b, s32 c) {
    u8* child;

    Entity_Prop_Construct(p, a, b, c);
    XIBasePart_Construct(p + 0x264);
    child = *(u8**)(p + 0x4);
    *(void**)(p + 0x0) = gCompositeCharacterPartVtable;
    *(void**)(p + 0x264) = gCompositeCharacterPartVtable + 0xBC;
    *(s32*)(p + 0x268) = 0;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 1.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(u8*)(p + 0x28C) = 0;
    *(u8*)(p + 0x38E) = 0;
    *(u8*)(p + 0x38F) = 1;
    *(f32*)(p + 0x390) = 0.0f;
    *(u8*)(p + 0x394) = 0;
    *(f32*)(p + 0x398) = 0.0f;
    *(f32*)(p + 0x39C) = 0.0f;
    *(f32*)(p + 0x3A0) = 0.0f;
    *(f32*)(p + 0x3A4) = 0.0f;
    *(f32*)(p + 0x3A8) = 0.0f;
    *(f32*)(p + 0x3AC) = 0.0f;
    if (child != NULL) {
        *(s32*)(child + 0x1C) |= 0x1000;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 0xC;
    }
    return p;
}

// 0x8004E778
u8* Entity_Prop_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8004E7D4
// Resets the object's vtable and sub-object at +0x264, releases the sub-object at +0x268 through FighterSlot_Delete,
// clears its links and frees the object when arg1 > 0. Returns the object.
u8* Limb_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* temp5 = *(u8**)(arg0 + 0x268);
        *(u8**)(arg0 + 0x0) = (u8*)gCompositeCharacterPartVtable;
        *(u8**)(arg0 + 0x264) = (u8*)gCompositeCharacterPartVtable + 0xBC;
        if (temp5 != NULL) {
            FighterSlot_Delete(temp5, 1);
        }
        Limb_DeletingDtor(arg0 + 0x264, 0);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8004E874
// Releases the object at +0x268 (if any), runs Prop_Teardown and clears the byte at +0x28C.
void Entity_CompositeCharacterPart_Teardown(u8* arg0) {
    u8* temp_r0;

    temp_r0 = *(u8**)(arg0 + 0x268);
    if (temp_r0 != 0) {
        FighterSlot_Delete(temp_r0, 1);
        *(s32*)(arg0 + 0x268) = 0;
    }
    Prop_Teardown(arg0);
    *(u8*)(arg0 + 0x28C) = 0;
}
}

// 0x8004E8CC
extern "C" s32 fn_8004E8CC(u8* a3) {
    return *(s32*)(a3 + 0x268);
}

extern "C" {
// 0x8004E8E8
// Once per entity (flag +0x38E): plays the three ability effects of its first part at the
// matching emitters when the game db flag at +0x10 is 1.
void Entity_CompositeCharacterPart_PlayAbilityEffects(u8* arg0) {
    typedef u8* (*GetPart)(u8*);
    #define PART() ((*(GetPart*)(*(u8**)arg0 + 0xCC))(arg0))
    if (*(u8*)(arg0 + 0x38F) != 0 && PART() != 0 && *(void**)PART() != NULL && *(u8*)(arg0 + 0x38E) == 0) {
        u8* list = GameDb_FindPartLimbRow(gGameDb, **(s32**)PART());
        if (list != NULL && *(s32*)((u8*)gGameDb + 0x10) == 1) {
            u8* e = list;
            for (s32 i = 0; i < 3; i++, e += 4) {
                if (*(s32*)(e + 0x4) != -1 && *(s32*)(e + 0x10) != -1) {
                    u32 em = EffectEmitter(gGameDb, *(s32*)(e + 0x10), *(s32*)(PART() + 0x4));
                    PlayAttachedParticleEffectAtEmitter(arg0, kAbilityEffects[*(s32*)(e + 0x4)], em);
                }
            }
        }
        *(u8*)(arg0 + 0x38E) = 1;
    }
    #undef PART
}

// 0x8004EA38
s32 fn_8004EA38(u8* arg0, s32 arg1, u8* arg2) {
    AttachedEffects_ReleaseAll(arg0 + 0x94, arg1);  // asm also passes r5 (unused); returns whatever is left in r3
    *(u8*)(arg0 + 0x38E) = 0;
    return 0;
}

// 0x8004EA70
// Activates/resets an object: runs the base reset (Prop_Reset), then either starts the idle
// animation (when virtual 0xCC says so) or runs virtual 0x18 under a scoped lock, clears the
// motion vectors, and re-arms every type-1 entry of the sub-lists with fn_80050164.
s32 Entity_CompositeCharacterPart_Reset(u8* arg0, s32 arg1, s32 arg2) {
    ScopedLock lock;
    f32 pos[3];

    s32 res = Prop_Reset(arg0, arg1, arg2);
    if ((*(VFn_i*)(*(u8**)arg0 + 0xCC))(arg0) != 0) {
        if (*(u8*)(arg0 + 0x28C) != 0) {
            LimbPlayNamedAnim(arg0, (const char*)(arg0 + 0x28D), *(u8*)(arg0 + 0x38D));
        }
    } else {
        ScopedLockCtor(&lock);
        (*(VFn_ii*)(*(u8**)arg0 + 0x18))(arg0, 0);
        ScopedLockDtor(&lock, -1);
        *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x80;
    }
    if (res != 0) *(u32*)(arg0 + 0x15C) |= 0x200000;

    *(f32*)(arg0 + 0x26C) = 0.0f;
    u8* st = *(u8**)(arg0 + 4);
    *(f32*)(arg0 + 0x270) = 0.0f;
    *(f32*)(arg0 + 0x274) = 0.0f;
    *(f32*)(arg0 + 0x280) = 0.0f;
    *(f32*)(arg0 + 0x278) = 0.0f;
    *(f32*)(arg0 + 0x27C) = 0.0f;
    *(f32*)(arg0 + 0x284) = 1.0f;
    *(f32*)(arg0 + 0x288) = 1.0f;
    pos[2] = 0.0f;
    *(u32*)(st + 0x20) &= ~1u;
    pos[1] = 0.0f;
    pos[0] = 0.0f;

    // f1 (0.0f) is a leftover register here; the callee's third argument is not set by the caller.
    u8* lst = (*(VFn_pf*)(*(u8**)arg0 + 0xC))(arg0, st, 0.0f);
    for (s32 i = 0; i < fn_801DA780(lst); i++) {
        u8* grp = *(u8**)(fn_801DA788(lst, i) + 0x10);
        for (s32 j = 0; j < *(s32*)(grp + 0x6C); j++) {
            u8* e = *(u8**)(grp + 0x70 + j * 8);
            if (e != NULL && *(u8*)(e + 0xC) == 1) {
                fn_80050164(arg0, e);
            }
        }
    }
    return res;
}

// 0x8004ED00
void Entity_CompositeCharacterPart_Despawn(u8* arg0, s32 arg1) {
    Prop_Despawn(arg0, arg1);
    if (arg1 != 0) {
        EffectRows_FreeAllItems(arg0 + 0x94);
        *(u8*)(arg0 + 0x38E) = 0;
    }
}

// 0x8004ED50
void Entity_CompositeCharacterPart_Update(u8* arg0, f32 farg0) {
    Prop_Update(arg0, farg0);
    (*(VFnObjF32*)(*(u8**)arg0 + 0x74))(arg0, farg0);
}

// 0x8004EDA0
s32 Entity_HasChild(u8* arg0, u32 arg1) {
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        if (*(u32*)(node + 0x4) == arg1) {
            return 1;
        }
        node = *(u8**)(node + 0x8);
    }
    return 0;
}

// 0x8004EDD0
// Sets or clears the active flag (byte +0x38F): when set, marks the two linked objects; when clear, unmarks
// them, calls AttachedEffects_ReleaseAll with the sub-block at +0x94 and zeroes +0x38E. Returns the +0x4 object after setting bit 0x8000.
u8* Entity_CompositeCharacterPart_SetActive(u8* arg0, s32 arg1, s32 arg2) {
    *(u8*)(arg0 + 0x38F) = (u8)arg1;
    if ((u8)arg1 != 0) {
        if ((*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0) != NULL) {
            u8* temp3 = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
            *(s32*)(temp3 + 0x8) = *(s32*)(temp3 + 0x8) | 2;
        }
        u8* temp4 = *(u8**)(arg0 + 0x4);
        *(s32*)(temp4 + 0x20) = *(s32*)(temp4 + 0x20) | 2;
        Entity_CompositeCharacterPart_PlayAbilityEffects(arg0);
    } else {
        if ((*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0) != NULL) {
            u8* temp3 = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
            *(s32*)(temp3 + 0x8) = *(s32*)(temp3 + 0x8) & ~2;
        }
        u8* temp5 = *(u8**)(arg0 + 0x4);
        *(s32*)(temp5 + 0x20) = *(s32*)(temp5 + 0x20) & ~2;
        AttachedEffects_ReleaseAll(arg0 + 0x94, arg2);
        *(u8*)(arg0 + 0x38E) = 0;
    }
    u8* temp = *(u8**)(arg0 + 0x4);
    *(s32*)(temp + 0x20) = *(s32*)(temp + 0x20) | 0x8000;
    return temp;
}


// 0x8004F020
// Looks up the action at index *arg1 (20-byte entries of the game database), asks the owner (vtable 0xCC)
// for the fighter, formats the action's name with ReactionBuildForActionRow, hashes it and forwards to LimbPlayAnimHash.
s32 LimbPlayActionAnim(u8* arg0, u8* arg1, s32 arg2) {
    u8* actions = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x430);
    u8* entry = actions + *(s32*)arg1 * 0x14;
    s32 w0 = *(s32*)(entry + 0x0);
    s32 w1 = *(s32*)(entry + 0x4);
    s32 w2 = *(s32*)(entry + 0x8);
    s32 w3 = *(s32*)(entry + 0xC);
    void* fighter = (*(void* (**)(u8*, s32, s32, s32, s32, u8*))(*(u8**)arg0 + 0xCC))(arg0, w3, w2, w1, w0, entry);
    char name[0x40];
    ReactionBuildForActionRow(name, *(s32*)(arg1 + 0x8), fighter, w0);
    u32 hash = StringHash(name);
    return LimbPlayAnimHash(arg0, hash, arg2);
}

// 0x8004F0DC
// Builds the animation name for a reaction slot: finds which prefix from the slot-name table
// occurs in `name`; if it is the object's own slot (+4 of vcall 0xCC), uses `name` as is,
// otherwise composes "<slot>_<animset>_s_<name>" and passes the hash to LimbPlayAnimHash.
s32 LimbPlayNamedAnim(void* obj, const char* name, s32 arg2) {
    u8* o = (u8*)obj;
    s32 found = -1;
    for (s32 i = 0; i < 5; i++) {
        if (fn_80338BC0((char*)name, (char*)gReactionSlotNames[i]) != NULL) found = i;
    }
    typedef u8* (*GetFn)(u8*);
    GetFn get = *(GetFn*)(*(u8**)o + 0xcc);
    s32 slotIdx = *(s32*)(get(o) + 4);
    char buf[0x90];
    if (found != slotIdx) {
        u8* a = get(o);
        if (a == NULL || *(s32*)a == 0) return 0;
        s32 kind = **(s32**)get(o);
        s32 setIdx;
        if (kind != -1) {
            PartDef def;
            PartDbGetDef(&def, gGameDb, kind);
            setIdx = def.unk34;
        } else if (strchr((char*)o + 0x108, '_') == NULL ||
                   strchr(strchr((char*)o + 0x108, '_') + 1, '_') == NULL) {
            setIdx = -1;
        } else {
            char* us = strchr(strchr((char*)o + 0x108, '_') + 1, '_');
            setIdx = 0;
            for (;;) {
                const char* nm = AnimSetName(setIdx);
                if ((s8)us[1] == (s8)nm[0] && (s8)us[2] == (s8)nm[1] && (s8)us[3] == (s8)nm[2]) break;
                setIdx++;
                if (setIdx >= 0x15) {
                    setIdx = -1;
                    break;
                }
            }
        }
        const char* animName = AnimSetName(setIdx);
        SysSprintf(buf, "%s_%s_s_%s", gReactionSlotNames[slotIdx], animName, name);
    } else {
        SysSprintf(buf, "%s", name);
    }
    return LimbPlayAnimHash(o, StringHash(buf), arg2);
}


// 0x8004F3E4
// Starts a thrown/pulled effect for the owner: stores the flag, then computes the target
// position (+0x398) from the owner's up axis, a forward-scaled offset and the distance to the
// target, stores the normalized reference direction (+0x3A4) and kicks the emitter effect.
void LimbStartFall(u8* self, s32 flag) {
    *(u8*)(self + 0x394) = (u8)flag;
    *(f32*)(self + 0x390) = 0.0f;
    *(u32*)(self + 0x15C) |= 1;
    if (flag == 0) return;

    u8* owner = (*(VFnP*)(*(u8**)self + 0xCC))(self);
    u8* node = *(u8**)(*(u8**)(owner + 0x24) + 0x1C);
    if (node != NULL) node -= 0xC48;
    u8* xf = *(u8**)(node + 4);
    f32 x0 = *(f32*)(xf + 0x0);
    f32 y0 = *(f32*)(xf + 0x4);
    f32 z0 = *(f32*)(xf + 0x8);
    Vec3 up = QuatGetAxisY((const Quat*)(xf + 0xC));
    f32 ux = -up.x * 2.0f;
    f32 uy = -up.y * 2.0f;
    f32 uz = -up.z * 2.0f;
    f32 dz0 = *(f32*)(*(u8**)(self + 0x4) + 0x8) - z0;
    f32 climb = 0.0f;
    if (dz0 >= climb) climb = dz0;
    f32 k = 3.0f + 0.2f * climb;
    f32 q[3];
    Quat_GetMatrixAxis(q, *(u8**)(node + 4) + 0xC);
    f32 qx = q[0] * k;
    f32 qy = q[1] * k;
    f32 qz = q[2] * k;
    u8* tgt = *(u8**)(self + 0x4);
    f32 dx = *(f32*)(tgt + 0x0) - x0;
    f32 dy = *(f32*)(tgt + 0x4) - y0;
    f32 dz = *(f32*)(tgt + 0x8) - z0;
    Vec3 fwd;
    QuatGetForward(&fwd, (const Quat*)(*(u8**)(node + 4) + 0xC));
    f32 along = ((fwd.z * dz) + ((fwd.x * dx) + (fwd.y * dy))) * 5.0f;
    Vec3 fwd2;
    QuatGetForward(&fwd2, (const Quat*)(*(u8**)(node + 4) + 0xC));
    f32 fy = fwd2.y * along;
    f32 fz = fwd2.z * along;
    f32 fx = fwd2.x * along;
    f32 rx = ux + qx;
    f32 ry = uy + qy;
    f32 rz = uz + qz;
    *(f32*)(self + 0x398) = rx + fx;
    *(f32*)(self + 0x39C) = ry + fy;
    *(f32*)(self + 0x3A0) = rz + fz;
    *(f32*)(self + 0x3A4) = lbl_803475D0.x;
    *(f32*)(self + 0x3A8) = lbl_803475D0.y;
    *(f32*)(self + 0x3AC) = lbl_803475D0.z;
    Vec3 dir = Vec3Normalized(lbl_803475D0);
    u8* fxs = self + 0x94;
    *(f32*)(self + 0x3A4) = dir.x;
    *(f32*)(self + 0x3A8) = dir.y;
    *(f32*)(self + 0x3AC) = dir.z;
    u8* owner2 = (*(VFnP*)(*(u8**)self + 0xCC))(self);
    s32 h = (s32)(u32)AttachedEffects_FindRecord(fxs, lbl_8035916C[*(s32*)(owner2 + 4)]);
    if (h >= 0) AttachedEffects_Start(fxs, (u32)h, 0x5F73A0E4u);
}

// 0x8004F774
// Per-frame fall of a limb that has been knocked off (flag at +0x394): integrates the stored velocity
// (+0x398 with gravity on z), bounces off the ground (speed damped by 0.75 / 0.4), spins the limb and
// counts down the effect timer in the limb's parent record. Returns 1 when that timer runs out. While
// the limb has not been knocked off it only waits for the hit marker and notifies the character.
BOOL LimbUpdateFall(void* limb, f32 dt) {
    u8* l = (u8*)limb;
    *(f32*)(l + 0x390) = *(f32*)(l + 0x390) + dt;
    u8* holder = (*(GetObjFn*)(*(u8**)l + 0xCC))(l);
    s32 emitter = *(s32*)(holder + 4);
    if (*(f32*)(l + 0x390) > 0.09375f) Game_SetTimeScale(1.0f);
    if (*(u8*)(l + 0x394) == 0) {
        void* obj = (*(GetObjFn*)(*(u8**)l + 0x10))(l);
        if (fn_8018BE30(obj, 0.0f) == 1.0f) {
            void* ch;
            if (*(u32*)(*(u8**)(*(u8**)(*(u8**)(l + 0x268) + 0x24) + 0x1C) + 0x2C) == 0x9C2CDBD4u) {
                ch = CharacterFind((s32)0x4F8EC8A8);
            } else {
                ch = CharacterFind((s32)0xD6879912);
            }
            if (ch != NULL) Entity_Detach(ch, l);
            Game_SetTimeScale(1.0f);
            return 1;
        }
    }
    if (*(u8*)(l + 0x394) == 0) return 0;

    u8* d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x8000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x4000;
    f32 vz = *(f32*)(l + 0x3A0) - (9.0f * dt);
    f32 sx = *(f32*)(l + 0x398) * dt;
    *(u32*)(l + 0x15C) = *(u32*)(l + 0x15C) | 0x400000;
    *(f32*)(l + 0x3A0) = vz;
    f32 sy = *(f32*)(l + 0x39C) * dt;
    d = *(u8**)(l + 4);
    f32 sz = vz * dt;
    f32 px = *(f32*)(d + 0x0) + sx;
    f32 py = *(f32*)(d + 0x4) + sy;
    f32 pz = *(f32*)(d + 0x8) + sz;

    u8* g = (*(GetObjFn*)(*(u8**)l + 0xCC))(l);
    u8* gp = *(u8**)(*(u8**)(g + 0x24) + 0x1C);
    if (gp != NULL) gp -= 0xC48;
    u8* ground = *(u8**)(gp + 4);
    f32 floorZ = 0.25f + *(f32*)(ground + 0x8);
    if (pz < floorZ) {
        f32 nvz = -*(f32*)(l + 0x3A0);
        f32 vx = *(f32*)(l + 0x398);
        f32 vy = *(f32*)(l + 0x39C);
        *(f32*)(l + 0x3A0) = nvz;
        pz = (1.4f * floorZ) - (0.4f * pz);
        *(f32*)(l + 0x398) = 0.75f * vx;
        *(f32*)(l + 0x39C) = 0.75f * vy;
        *(f32*)(l + 0x3A0) = 0.4f * nvz;
    }

    d = *(u8**)(l + 4);
    *(f32*)(d + 0x0) = px;
    *(f32*)(d + 0x4) = py;
    *(f32*)(d + 0x8) = pz;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x8000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x10000000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x4000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x10000000;
    d = *(u8**)(l + 4);
    f32 q[4];
    q[0] = *(f32*)(d + 0xC);
    q[1] = *(f32*)(d + 0x10);
    q[2] = *(f32*)(d + 0x14);
    q[3] = *(f32*)(d + 0x18);
    fn_80146180(q, (const Vec3*)(l + 0x3A4), 3.0f * dt);
    d = *(u8**)(l + 4);
    *(f32*)(d + 0xC) = q[0];
    *(f32*)(d + 0x10) = q[1];
    *(f32*)(d + 0x14) = q[2];
    *(f32*)(d + 0x18) = q[3];
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x8000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x10000000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x4000;
    d = *(u8**)(l + 4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x10000000;

    // Count the timer in the parent record's fourth float (+0x44) down, clamped at zero.
    u8* rec = (*(GetObjFn*)(*(u8**)l + 0xC))(l);
    f32 ra = *(f32*)(rec + 0x38);
    f32 rb = *(f32*)(rec + 0x3C);
    f32 rc = *(f32*)(rec + 0x40);
    f32 left = *(f32*)(rec + 0x44) - dt;
    f32 stored = left;
    if (left < 0.0f) stored = 0.0f;
    rec = (*(GetObjFn*)(*(u8**)l + 0xC))(l);
    *(f32*)(rec + 0x38) = ra;
    *(f32*)(rec + 0x3C) = rb;
    *(f32*)(rec + 0x40) = rc;
    *(f32*)(rec + 0x44) = stored;
    BOOL done = (left < 0.0f);
    if (done) {
        gLookAtTarget = 0;
        s32 idx = (s32)(u32)AttachedEffects_FindRecord(l + 0x94, lbl_8035916C[emitter]);
        if (idx >= 0) AttachedEffects_RemoveById(l + 0x94, idx, 0x5F73A0E4u, 0);
        *(u8*)(l + 0x38F) = 0;
        if ((*(GetObjFn*)(*(u8**)l + 0xC))(l) != NULL) {
            u8* r = (*(GetObjFn*)(*(u8**)l + 0xC))(l);
            *(u32*)(r + 8) = *(u32*)(r + 8) & 0xFFFFFFFDu;
        }
        d = *(u8**)(l + 4);
        *(u32*)(d + 0x20) = *(u32*)(d + 0x20) & 0xFFFFFFFDu;
        AttachedEffects_ReleaseAll(l + 0x94, 0);
        *(u8*)(l + 0x38E) = 0;
        d = *(u8**)(l + 4);
        *(u32*)(d + 0x20) = *(u32*)(d + 0x20) | 0x8000;
    }
    return done;
}

// 0x8004FCB4
// Copies the state (+0x9C, +0x94 list, colour/param block +0xC8..+0xF8) from arg1 into arg0 and
// refreshes arg0's model instance. Returns 1.
s32 Entity_CompositeCharacterPart_CopyState(u8* arg0, u8* arg1) {
    typedef u8* (*VFn0)(u8*);
    typedef void (*VFn20)(u8*, s32, f32);
    if (arg1 != NULL) {
        *(s32*)(arg0 + 0x9C) = *(s32*)(arg1 + 0x9C);
        if (*(s32*)(arg1 + 0x94) > 0) AttachedEffects_CopyFrom(arg0 + 0x94, arg1 + 0x94);
        if (*(s32*)(arg0 + 0x90) != 0) {
            u8* m = (*(VFn0*)(*(u8**)arg1 + 0xC))(arg1);
            if (m != 0) RenderObjectModel_CopyTracks(*(u8**)(arg0 + 0x90), m, 1);
            for (s32 o = 0xC8; o <= 0xE8; o += 4) *(f32*)(arg0 + o) = *(f32*)(arg1 + o);
            for (s32 o = 0xEC; o <= 0xF8; o += 4) *(s32*)(arg0 + o) = *(s32*)(arg1 + o);
            AnimActor_Reset(*(u8**)(arg0 + 0xA0), (*(VFn0*)(*(u8**)arg0 + 0xC))(arg0));
            u8* h = *(u8**)(arg1 + 0xA0);
            AnimActor_PlayClip(*(u8**)(arg0 + 0xA0), *(u8**)(*(u8**)(*(u8**)h + 0x14) + 0x14), 0, 0, 0.075f, 0.075f);
            AnimActor_Update(*(u8**)(arg0 + 0xA0), 0.0f);
            *(s32*)(arg0 + 0xB8) |= 4;
            EntityUpdate(arg0);
            (*(VFn20*)(*(u8**)arg0 + 0x20))(arg0, 0, 0.0f);
        }
    }
    return 1;
}

// 0x8004FE40
// Script callback (type 0x7): re-fixes the entity part (kind 1). Returns true.
u32 FixUpEntityPartCallback(u32 a0, u32 a1) {
    Entity_ConstructByType((u8*)a0, 1, 0);
    return 1;
}

// 0x8004FE6C
// Script callback (type 0x7): releases an entity part: lets its sub-object (virtual slot 0xC) run
// its slot 0x10, frees the list at +0x94 when it has entries and the buffer at +0xA0. Returns true.
u32 /*0x06*/ DeallocEntityPartCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8* obj = (u8*)(uintptr_t)a0;
    if ((*(VIntFn*)(*(u8**)obj + 0xC))(obj) != 0) {
        u8* sub = (u8*)(*(VGetFn*)(*(u8**)obj + 0xC))(obj);
        (*(VFn*)(*(u8**)sub + 0x10))(sub);
    }
    if (*(s32*)(obj + 0x94) > 0) {
        EntityPart_FreeBuffer(obj + 0x94);
    }
    u8* buf = *(u8**)(obj + 0xA0);
    if (buf != NULL) {
        AnimActor_Destroy(buf);
    }
    return 1;
}

// 0x8004FEF8
// Zone-unload callback for an entity part: releases its list entry at +0x94 if any, and removes
// the object from the world if it has one at +4. Always returns 1.
u32 EntityPartZoneUnloadCallback(u8* a0, void* a1) {
    if (*(s32*)(a0 + 0x94) > 0) {
        EntityPart_FreeBuffer(a0 + 0x94);
    }
    if (*(void**)(a0 + 0x4) != NULL) {
        World_RecordZoneResource(gWorldState, a0, 1);
        *(void**)(a0 + 0x4) = NULL;
    }
    return 1;
}

// 0x8004FF60
// Script callback (type 0x7): if the part has a record at +4, detaches it from the world and clears
// it. Returns true.
u32 /*0x06*/ DemolishEntityPartCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (*(s32*)(obj + 0x4) != 0) {
        World_RecordZoneResource(gWorldState, obj, 0);
        *(s32*)(obj + 0x4) = 0;
    }
    return 1;
}

// 0x8004FFB4
void* LimbCreateSlot(u8* arg0, u8* arg1) {
    void* r = MemAllocCounted(0x40);
    if (r != NULL) {
        u8* b = arg0;
        if (arg0 != NULL) {
            b = arg0 + 0x264;
        }
        r = FighterSlot_Init((u8*)r, arg1, b);
    }
    *(void**)(arg0 + 0x268) = r;
    return r;
}

// 0x80050014
// Walks the child list of obj (vtable slots +0xCC, +0xC) and resets the per-entry
// floats of each child, then calls fn_801B503C on obj.
void fn_80050014(u8* obj) {
    f32 f30 = lbl_805FD274;
    u8* t = CallVirtualRet(obj, 0xCC);
    if (t != NULL) {
        u8* t2 = *(u8**)(t + 0x24);
        if (t2 != NULL) {
            u8* t3 = *(u8**)(t2 + 0x1C);
            if (t3 != NULL) {
                t3 -= 0xC48;
            }
            if (t3 != NULL) {
                u8* t4 = CallVirtualRet(t3, 0xC);
                f30 = *(f32*)(t4 + 0x44);
            }
        }
    }
    u8* sub = CallVirtualRet(obj, 0xC);
    f32 f1 = *(f32*)(sub + 0x44);
    f32 f5 = f30 * f1;
    f32 f31 = f5 - lbl_805FD274;
    f30 = lbl_805FD270;
    s32 idx = 0;
    while (idx < fn_801DA780(sub)) {
        u8* e = fn_801DA788(sub, idx);
        *(f32*)(e + 0x7C) = f30;
        idx += 1;
        *(f32*)(e + 0x80) = f30;
        *(f32*)(e + 0x84) = f30;
        *(f32*)(e + 0x88) = f31;
    }
    fn_801B503C(obj);
}

// 0x800F4564
// Picks the matchup result for the action chosen by SelectedAction_GetChoice against the opponent's parts:
// returns 2 when the action type is 1 or no targets decode, 3 when the targets give mixed
// matchup results (a value other than 3 that differs from the first), else the first result
// (0..2 per target from PartMatchup, 3 when unset).
s32 SelectedAction_GetRPSResult(void) {
    u8 choice[12];
    SelectedAction_GetChoice(choice);
    u8* db = gGameDb->data;
    s32 actionIdx = *(s32*)choice;
    u8* action = *(u8**)(db + 0x430) + actionIdx * 0x14;
    u8** fighters = (u8**)(gBattle + 0xA00);
    u8* mine = fighters[0];
    u8* opp = fighters[0];
    if (opp == mine) opp = fighters[1];
    u8* atype = *(u8**)(db + 0x8) + *(s32*)(action + 4) * 0x24;
    u8* myPart = *(u8**)(((u8**)mine)[CombatHud_GetSelectedPart()]);
    if (*(s32*)(atype + 8) == 1) {
        ChoiceDestroy(choice, -1);
        return 2;
    }
    TargetList5 list;
    TargetListInit(&list);
    u32 mask = *(u32*)(action + 8);
    TargetListDecode(&list, &mask, CombatHud_GetSelectedPart());
    s32 count = list.count;
    if (count == 0) {
        TargetListDestroy(&list, -1);
        ChoiceDestroy(choice, -1);
        return 2;
    }
    s32 result[5];
    for (s32 i = 0; i < 5; i++) result[i] = lbl_80347DF8[i];
    for (s32 k = 0; k < count; k++) {
        s32 slot = list.limbs[k];
        if (FighterPartIsBroken(FighterGetSlot(opp, slot))) slot = 4;
        s32 m = PartMatchup(*(s32*)myPart, ***(s32***)(((u8**)opp) + slot));
        if (m < 3 && m >= 0) result[k] = m;
    }
    s32 first = result[0];
    for (s32 k = 1; k < count; k++) {
        if (result[k] != 3 && result[k] != first) {
            TargetListDestroy(&list, -1);
            ChoiceDestroy(choice, -1);
            return 3;
        }
    }
    TargetListDestroy(&list, -1);
    ChoiceDestroy(choice, -1);
    return result[0];
}

// 0x800F47DC
u32 IsSelectedActionRPSGood(void) {
    return SelectedAction_GetRPSResult() == 0;
}

// 0x800F4804
u32 IsSelectedActionRPSNeutral(void) {
    return (SelectedAction_GetRPSResult() - 2) == 0;
}

// 0x800F4830
u32 IsSelectedActionRPSBad(void) {
    return (SelectedAction_GetRPSResult() - 1) == 0;
}

// 0x800F485C
u32 IsSelectedActionRPSMixed(void) {
    return (SelectedAction_GetRPSResult() - 3) == 0;
}

// 0x800F49E8
void StartQuestTimer(s32 a0, u32 a1) {
    // The original converts a0 to a float with the 2^52 magic-number trick; that is exact for s32.
    SessionSetTimer(gGame + 0x5C8, (f32)a0, (a1 != 0) ? 1 : 0);
}

// 0x800F4B08
// Spawns an effect at the position of object a0 (its +0x4 pointer) plus the offset (a2, a3, a4).
void PlayParticleEffectAtOffsetFromFeet(void* a0, u32 a1, f32 a2, f32 a3, f32 a4) {
    if (a0 != NULL) {
        u8* feet = *(u8**)((u8*)a0 + 0x4);
        f32 pos[4];
        pos[0] = *(f32*)(feet + 0x0) + a2;
        pos[1] = *(f32*)(feet + 0x4) + a3;
        pos[2] = *(f32*)(feet + 0x8) + a4;
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a1, pos, 0);
    }
}


// 0x800F4C9C
// Plays a particle effect (a1) on one of the object's emitters (hash a2), unless the object is a
// battle fighter flagged 0x1000 whose slot is reported busy by FighterPartIsBroken.
void PlayAttachedParticleEffectAtEmitter(void* a0, u32 a1, u32 a2) {
    u8* obj = (u8*)a0;
    if (obj == NULL) return;
    if ((*(u32*)(*(u8**)(obj + 4) + 0x1C) & 0x1000) &&
        (*(GetCCFn*)(*(u8**)obj + 0xCC))(obj) != NULL && gBattle != NULL &&
        FighterPartIsBroken((u8**)((*(GetCCFn*)(*(u8**)obj + 0xCC))(obj) + 0x28))) {
        return;
    }
    u8* emitters = obj + 0x94;
    s32 idx = (s32)(u32)AttachedEffects_FindRecord(emitters, a2);
    if (idx >= 0) AttachedEffects_Start(emitters, (u32)idx, a1);
}

// 0x800F4EB4
// During a battle (and outside the state that blocks it) asks the camera controller of the global
// object (+0x4D4, vtable slot 0x84) to play the camera animation a0.
void PlayCameraAnimation(u32 a0) {
    if (gBattle != NULL && *(u8*)(gGame + 0x24) == 0) {
        if (Battle_IsBossFight() != 0 && *(s32*)(gBattleScene + 0x4F4) == 1) return;
        u8* g = gBattleScene;
        u8* cam = NULL;
        if (g != NULL) cam = *(u8**)(g + 0x4D4);
        if (cam != NULL) (*(VFnIdx*)(*(u8**)cam + 0x84))(cam, a0);
    }
}

// 0x800F4FFC
// Plays the strike sound of an attack: looks up the attacker's part and the target part from
// the current round, and plays the sound that GameDbFindStrikeSound finds for the pair of part values.
void PlayStrikeSoundFX(void* a0) {
    struct Choice { s32 action; u8 flag; u8 pad[3]; s32 target; };
    struct TargetList { s32 ids[5]; s32 count; };
    Choice choice;
    TargetList targets;
    PartDef attackerDef;
    PartDef targetDef;
    u32 mask;

    if (gBattle == NULL) return;
    u8* round = *(u8**)(gBattle + 0xA0C);
    if (round == NULL) return;
    if (*(u32*)round > 2U) return;
    s32 attacker = RoundGetAttacker(round);
    u8* rec = *(u8**)(gBattle + 0xA0C) + attacker * 0x38;
    choice.action = *(s32*)(rec + 0x30);
    choice.flag = *(u8*)(rec + 0x34);
    s32 target = *(s32*)(rec + 0x38);
    choice.target = target;
    if (target == -1) {
        ChoiceDestroy(&choice, -1);
        return;
    }
    u8** attackerParts = (u8**)((u8**)(gBattle + 0xA00))[attacker];
    u8* attackerPart;
    if (attackerParts == NULL || (attackerPart = attackerParts[target]) == NULL) {
        ChoiceDestroy(&choice, -1);
        return;
    }
    PartDbGetDef(&attackerDef, gGameDb, **(s32**)attackerPart);
    u8* actions = *(u8**)(gGameDb->data + 0x430);
    TargetListInit(&targets);
    mask = *(u32*)(actions + choice.action * 0x14 + 0x8);
    TargetListDecode(&targets, &mask, target);
    s32 first = targets.ids[0];
    if (first == -1) {
        TargetListDestroy(&targets, -1);
        ChoiceDestroy(&choice, -1);
        return;
    }
    u8** targetParts = (u8**)((u8**)(gBattle + 0xA00))[1 - attacker];
    u8* targetPart;
    if (targetParts == NULL || (targetPart = targetParts[first]) == NULL) {
        TargetListDestroy(&targets, -1);
        ChoiceDestroy(&choice, -1);
        return;
    }
    PartDbGetDef(&targetDef, gGameDb, **(s32**)targetPart);
    if (*(s32*)((u8*)gGameDb + 0x10) == 1) {
        u32 sound = (u32)GameDbFindStrikeSound(gGameDb, attackerDef.unk3C, targetDef.unk28);
        EnsureVoiceSfx();
        PlaySound(sound, 0, 0, 0, 0, 0);
    }
    TargetListDestroy(&targets, -1);
    ChoiceDestroy(&choice, -1);
}

// 0x800F548C
// Plays the footstep effect for a fighter: decides from two body points (hashes 0x14/0x19 of the
// emitter table) which side of the facing axis the step is on, then spawns the ability effect of the
// current ground type at that emitter.
void PlayFootStepEffect(void* a0) {
    u8* p = (u8*)a0;
    u8* ents = p + 0x94;
    u32 hashB = gEmitterIdHash[0x14];
    s32 idxA = (s32)(u32)AttachedEffects_FindRecord(ents, gEmitterIdHash[0x19]);
    s32 idxB = (s32)(u32)AttachedEffects_FindRecord(ents, hashB);
    s32 side = -1;
    if (idxA < 0 || idxB < 0) return;

    u8* body = *(u8**)(p + 4);
    u8* table = *(u8**)(ents + 4);
    f32 cx = *(f32*)(body + 0x0);
    f32 cy = *(f32*)(body + 0x4);
    f32 cz = *(f32*)(body + 0x8);
    u8* eB = table + idxB * 0xC8;
    u8* eA = table + idxA * 0xC8;
    f32 d1x = *(f32*)(eA + 0x5C) - cx;
    f32 d1y = *(f32*)(eA + 0x60) - cy;
    f32 d1z = *(f32*)(eA + 0x64) - cz;
    f32 d2x = *(f32*)(eB + 0x5C) - cx;
    f32 d2y = *(f32*)(eB + 0x60) - cy;
    f32 d2z = *(f32*)(eB + 0x64) - cz;
    Vec3 ax1 = QuatGetAxisY((const Quat*)(*(u8**)(p + 4) + 0xC));
    f32 dot1 = (ax1.z * d1z) + ((ax1.x * d1x) + (ax1.y * d1y));
    Vec3 ax2 = QuatGetAxisY((const Quat*)(*(u8**)(p + 4) + 0xC));
    f32 dot2 = (ax2.z * d2z) + ((ax2.x * d2x) + (ax2.y * d2y));
    if (dot1 > dot2) {
        side = 0x19;
    } else if (dot2 > dot1) {
        side = 0x14;
    }

    s32 ground = GameDb_GetLevelGroundType(gGameDb, *(u32*)(*(u8**)gWorldState + 0x1E4));
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* obj = (*(GetObjFn*)(*(u8**)p + 0xCC))(p);
        u8* t = *(u8**)(*(u8**)(obj + 0x24) + 0x1C);
        if (t != NULL) t -= 0xC48;
        u8* u = *(u8**)(t + 0xA00);
        if (u != NULL) {
            s32 v = fn_800D5800(u);
            if (v != -1) ground = v;
        }
    }
    if (*(s32*)((u8*)gGameDb + 0x10) != 1) return;
    if (ground == -1) ground = 0;
    s32 ev = *(s32*)(*(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x46B0) + ground * 0xC + 8);
    u32 emitter = gEmitterIdHash[side];
    u32 effect = (ev != -1) ? kAbilityEffects[ev] : kAbilityEffects[0x166];
    if (p == NULL) return;
    if ((*(u32*)(*(u8**)(p + 4) + 0x1C) & 0x1000) != 0) {
        u8* o = (*(GetObjFn*)(*(u8**)p + 0xCC))(p);
        if (o != NULL && gBattle != NULL) {
            u8* o2 = (*(GetObjFn*)(*(u8**)p + 0xCC))(p);
            if (FighterPartIsBroken((u8**)(o2 + 0x28)) != 0) return;
        }
    }
    s32 idx = (s32)(u32)AttachedEffects_FindRecord(p + 0x94, emitter);
    if (idx < 0) return;
    u8* e = *(u8**)(p + 0x94 + 4) + idx * 0xC8;
    f32 pos[4];
    pos[0] = *(f32*)(e + 0x5C);
    pos[1] = *(f32*)(e + 0x60);
    pos[2] = *(f32*)(e + 0x64);
    pos[3] = 0.0f;
    SpawnEffectAt(gParticleEffectMgr, effect, pos, 0);
}


// 0x800F5AF0
// For each of the five field-repair slots passes health/max-health to FieldRepairSetHealthPoints (0 when max is 0).
void SetupFieldRepairHealthPoints(void) {
    u8* e = *(u8**)(gGame + 0xD614);
    if (e != NULL && (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000)) {
        for (s32 i = 0; i < 5; i++) {
            f32 cur = (f32)CharacterGetPartHealth(e, i);
            f32 max = (f32)CharacterGetPartMaxHealth(e, i);
            u32 extra = CharacterHasPart(e, i);
            if (max != 0.0f) FieldRepairSetHealthPoints(i, cur / max, extra);
            else FieldRepairSetHealthPoints(i, 0.0f, extra);
        }
    }
}

// 0x800F5C1C
// Field repair: for each of the 5 limbs, changes its health by (current - max * factor), clamped to
// [-max, 0]; the total health lost is recorded as the field repair record. Reaching the factor on
// every limb awards the field repair save flag.
void AssignFieldRepairHealthPointsToPlayer(void) {
    s32 allRepaired = 1;
    u32 total = 0;
    u8* fighters = *(u8**)(gGame + 0xD614);
    if (fighters != NULL && (*(s32*)(*(u8**)(fighters + 4) + 0x1C) & 0x2000)) {
        for (s32 i = 0; i < 5; i++) {
            if (CharacterHasPart(fighters, i) == 0) continue;
            s32 cur = CharacterGetPartHealth(fighters, i);
            f32 maxHp = (f32)CharacterGetPartMaxHealth(fighters, i);
            f32 repaired = maxHp * FieldRepairGetHealthPoints(i);
            s32 delta = (s32)((f32)cur - repaired);
            s32 lo = (s32)(-maxHp);
            s32 change;
            if (delta < lo) {
                change = lo;
            } else {
                change = delta > 0 ? 0 : delta;
            }
            CharacterRepairPart(fighters, i, change);
            total -= (u32)change;
            if (repaired < maxHp) allRepaired = 0;
        }
    }
    if (allRepaired != 0) SaveCountFullFieldRepairs(gSaveSystem, 1);
    if (SaveGetFieldRepairRecord((SaveProgress*)gSaveSystem) < total) {
        SaveSetFieldRepairRecord((SaveProgress*)gSaveSystem, total);
    };
}

// 0x8020E7B4
// Name of part slot `slot` from the string table gPartSlotNames (4-byte entries).
const char* PartSlotName(s32 slot) {
    return (const char*)(uintptr_t)*(u32*)(gPartSlotNames + slot * 4);
}

// 0x8020E7C8
// Looks up kLimbParentSlots[idx]; idx -1 gives -1.
s32 Limb_GetParentSlot(s32 arg0) {
    if (arg0 == -1) {
        return -1;
    }
    return kLimbParentSlots[arg0];
}

// 0x8020F27C
// Stores listener->+4 = round, then tail call to slot 0x10 of the listener's vtable.
void ListenerStart(u8* listener, void* round) {
    *(void**)(listener + 0x4) = round;
    (*(FnVoidObjPtr*)(*(u8**)listener + 0x10))(listener, round);
}
}

// 0x8020F2F4
extern "C" s32 fn_8020F2F4(void) {
    return 1;
}

// 0x8020F2FC
extern "C" s32 fn_8020F2FC(void) {
    return 1;
}

// 0x8020F364
extern "C" s32 fn_8020F364(void) {
    return 1;
}

// 0x8020F384
// Stores a4 at +0x0, the low byte of a5 at +0x4 and a6 at +0x8.
extern "C" void fn_8020F384(u8* a3, s32 a4, s32 a5, s32 a6) {
    *(s32*)(a3 + 0x0) = a4;
    *(u8*)(a3 + 0x4) = (u8)a5;
    *(s32*)(a3 + 0x8) = a6;
}

extern "C" {
// 0x8020F3D4
// Callback object constructor: sets the vtable, the owner (+8), clears two flag bytes and
// names the callback with a placeholder string.
u8* SelectionCallback_Init(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x8) = arg1;
    *(u8*)(arg0 + 0x4) = 0;
    *(void**)arg0 = gXBaseActionSelectionCallbackVtable;
    *(u8*)(arg0 + 0x5) = 0;
    StrCopy((char*)(arg0 + 0xC), "NAME THIS CALLBACK!!!");
    return arg0;
}

// 0x8020F42C
// Deleting destructor of the callback object: frees it when del > 0.
u8* SelectionCallback_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}

// 0x8020F46C
// Copies the word at +0x0 of a4 to +0x38 of the object that the pointer at +0x8 of a3 refers to, the byte at +0x4
// of a4 to +0x3C and the word at +0x8 of a4 to +0x40; then sets the byte at +0x4 of a3 to 1.
extern "C" void SelectionCallback_SetChoice(u8* a3, u8* a4) {
    u8* target = *(u8**)(a3 + 0x8);
    *(s32*)(target + 0x38) = *(s32*)(a4 + 0x0);
    *(u8*)(target + 0x3C) = *(u8*)(a4 + 0x4);
    *(s32*)(target + 0x40) = *(s32*)(a4 + 0x8);
    *(u8*)(a3 + 0x4) = 1;
}

extern "C" {
// Resets the object at arg0 (vtable, timers, 0x1C..0x30 floats) and registers its slots.
// 0x8020F498
void ChargeCallback_Init(u8* arg0, s32 arg1) {
    *(void**)arg0 = gXBaseGestureCallbackVtable;
    *(u8*)(arg0 + 0x44) = 0;
    *(u8*)(arg0 + 0x45) = 0;
    *(u8*)(arg0 + 0x46) = 0;
    StrCopy((char*)(arg0 + 0x4), lbl_80388E98);
}

// 0x8020F4F0
// Deleting-destructor stub: frees p if del > 0; returns p.
u8* ChargeCallback_Delete(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}
}

// 0x8020F530
// Sets the byte at +0x44 to 1. Returns the byte at +0x46 when the byte at +0x45 was set before, else 0.
extern "C" s32 ChargeCallback_Poll(u8* a3) {
    u8 was = *(u8*)(a3 + 0x45);
    *(u8*)(a3 + 0x44) = 1;
    if (was != 0) {
        return *(u8*)(a3 + 0x46);
    }
    return 0;
}

// 0x8020F554
// Clears the byte at +0x44.
extern "C" void ChargeCallback_Reset(u8* a3) {
    *(u8*)(a3 + 0x44) = 0;
}

extern "C" {
// 0x8020F564
// Runs SelectionCallback_Init on the object, installs its vtable at gXPresetActionSelectionCallbackVtable and copies a name string to +0xC.
u8* PrescriptedSelection_Init(u8* arg0, s32 arg1) {
    SelectionCallback_Init(arg0, arg1);
    *(void**)arg0 = gXPresetActionSelectionCallbackVtable;
    StrCopy((char*)(arg0 + 0xC), lbl_80388EC8);
    return arg0;
}

// 0x8020F5B0
// Deleting destructor: base dtor SelectionCallback_Delete on arg0, frees it if arg1 > 0. Returns arg0.
u8* PrescriptedSelection_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        SelectionCallback_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8020F608
// Builds a choice record from the table at gPrescriptedChoices (row from the object's type at +0x44, column from the
// battle turn at gBattle+0xA10 mod 7), commits it through SelectionCallback_SetChoice, then destroys the temporary.
void PrescriptedSelection_Update(u8* arg0) {
    u8 choice[12];
    s32 row = *(s32*)(*(u8**)(arg0 + 0x8) + 0x44) * 0x54;
    s32 col = ((*(s32*)(gBattle + 0xA10) - 1) % 7) * 0xC;
    u8* entry = gPrescriptedChoices + row + col;

    *(s32*)(choice + 0x0) = *(s32*)entry;
    choice[0x4] = *(u8*)(entry + 0x4);
    *(s32*)(choice + 0x8) = *(s32*)(entry + 0x8);
    SelectionCallback_SetChoice(arg0, choice);
    ChoiceDestroy(choice, -1);
}

// 0x8020F6A4
void PrescriptedChoices_StaticInit(void) {
    // (object offset from base, size, limb); handle = object offset - 0xA8.
    static const s32 kChoice[14][3] = {
        {0xA8, 0x68, 2},  {0xB4, 0x68, 3},  {0xC0, 0xDC, 4},  {0xCC, 0xBA, 1},
        {0xD8, 0x136, 0}, {0xE4, 0x68, 3},  {0xF0, 0x136, 0}, {0xFC, 0x68, 2},
        {0x108, 0x68, 3}, {0x114, 0xDC, 4}, {0x120, 0xBA, 1}, {0x12C, 0x136, 0},
        {0x138, 0x68, 3}, {0x144, 0x136, 0},
    };
    u8* base = lbl_8055CA08;
    for (s32 i = 0; i < 14; i++) {
        u8* obj = base + kChoice[i][0];
        fn_8020F384(obj, kChoice[i][1], 0, kChoice[i][2]);
        __register_global_object(obj, (void (*)(void*))ChoiceDestroy, base + (kChoice[i][0] - 0xA8));
    }
}

// 0x80214F50
// Returns 1 when the field at +0x7C is 0, otherwise 0 (1 - value, for a flag that is 0 or 1).
s32 fn_80214F50(u8* arg0) {
    return 1 - *(s32*)(arg0 + 0x7C);
}

// Returns 1 unless the entry at self + arg1*0x14 + arg2*4 + 0x80 is -1 (the bit trick
// tests for an all-ones value: 0 when t == -1, else 1).
// 0x80215274
s32 Round_HasAbility(u8* arg0, s32 arg1, s32 arg2) {
    s32 t = *(s32*)(arg0 + arg1 * 0x14 + arg2 * 4 + 0x80);
    return (s32)(((u32)((-1 - t) | (t + 1))) >> 31);
}
}

// 0x8021EFE8
extern "C" u32 fn_8021EFE8(u8* a3) {
    return *(u8*)(a3 + 0x1F);
}

// 0x8021F32C
// Clears the word at +0x1000.
extern "C" u8* MidiEventList_Init(u8* a3) {
    *(s32*)(a3 + 0x1000) = 0;
    return a3;
}

extern "C" {
// 0x8021F338
// Appends a pointer to the list at a0 (pointers from +0, count at +0x1000).
void MidiEventList_Append(u8* arg0, u8* arg1) {
    s32 n = *(s32*)(arg0 + 0x1000);
    *(u8**)(arg0 + n * 4) = arg1;
    *(s32*)(arg0 + 0x1000) = n + 1;
}

// 0x8021F350
u8* MidiEventList_Get(u8* p, s32 idx) {
    return *(u8**)(p + idx * 4);
}
}

// 0x8021F35C
// Clears the word at +0x1000.
extern "C" void MidiEventList_Clear(u8* a3) {
    *(s32*)(a3 + 0x1000) = 0;
}

extern "C" {
// 0x8021F368
// Binds the sequence data (arg1) and builds the table of chunk pointers at +8
// (each chunk: u32 size at +4, payload follows an 8 byte header).
u8* MidiFile_Construct(u8* arg0, u8* arg1) {
    u8* chunk = arg1;
    *(u8**)(arg0 + 0x4) = arg1;
    *(void**)(arg0 + 0x8) = MemAllocSmall(*(u16*)(arg1 + 0xA) * 4);
    for (u16 i = 0; i < *(u16*)(*(u8**)(arg0 + 0x4) + 0xA); i++) {
        chunk = chunk + *(s32*)(chunk + 0x4) + 8;
        *(u8**)(*(u8**)(arg0 + 0x8) + (u32)(i * 4)) = chunk;
    }
    return arg0;
}

// 0x8021F3F0
// Destructor: frees the buffer at +0x8 and frees the object itself when del > 0. Returns p.
u8* MidiFile_Delete(u8* p, s32 del) {
    if (p != NULL) {
        MemFreeSmall(*(void**)(p + 0x8));
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}
}

// 0x8021F448
// Returns the halfword at +0xA of the object that the pointer at +0x4 refers to.
extern "C" u32 MidiFile_GetTrackCount(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0xA);
}

// 0x8021F454
// Returns the halfword at +0xC of the object that the pointer at +0x4 refers to, without its top bit.
extern "C" u32 MidiFile_GetDivision(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0xC) & 0x7FFFu;
}

extern "C" {
// 0x8021F464
// Returns the pointer stored at index arg1 of the table pointed to by +0x8.
u8* MidiFile_GetChunk(u8* arg0, s32 arg1) {
    u8* base = *(u8**)(arg0 + 0x8);
    return *(u8**)(base + arg1 * 4);
}

// 0x8021F644
// Deleting destructor: frees the track array (+4, allocated 0x10 before), name table (+8)
// and length table (+0xC), then the object itself if del > 0.
u8* XMidiSongReader_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        u8* tracks = *(u8**)(arg0 + 0x4);
        *(u8**)(arg0 + 0x1C) = gXMidiSongReaderVtable;
        if (tracks != 0) {
            MemFreeSmall(tracks - 0x10);
        }
        void* names = *(void**)(arg0 + 0x8);
        if (names != 0) {
            MemFreeSmall(names);
        }
        void* lens = *(void**)(arg0 + 0xC);
        if (lens != 0) {
            MemFreeSmall(lens);
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}


// 0x8021F7C0
// Passes the pointer at +0 to MidiFile_GetDivision and returns its low 16 bits.
u32 XMidiSongReader_GetDivision(u8* arg0) {
    return (u16)MidiFile_GetDivision(*(u8**)arg0);
}


// 0x8021F94C
// Stores (u16)MidiFile_GetDivision(*arg0) * farg0 as an unsigned int at +0x10.
void XMidiSongReader_SetLeadIn(u8* arg0, f32 farg0) {
    u32 v = MidiFile_GetDivision(*(u8**)arg0) & 0xFFFFu;
    f32 prod = farg0 * (f32)v;
    *(u32*)(arg0 + 0x10) = FloatToU32(prod);   // __cvt_fp2unsigned clamps
}
}

// 0x8021F9B8
extern "C" s32 fn_8021F9B8(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

extern "C" {
// 0x8021F9C0
// Track reader constructor: binds the track data, event callback (arg3) and user pointer (arg4).
u8* MidiTrack_Construct(u8* arg0, u8* arg1, s32 arg2, void* arg3, void* arg4) {
    *(u8**)(arg0 + 0x0) = arg1;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = arg2;
    *(s32*)(arg0 + 0x10) = 0;
    *(void**)(arg0 + 0x14) = arg3;
    *(void**)(arg0 + 0x18) = arg4;
    *(u8*)(arg0 + 0x1C) = 0;
    u8* track = MidiFile_GetChunk(arg1, arg2);
    *(u8**)(arg0 + 0x4) = track;
    *(u8**)(arg0 + 0x8) = track + 8;
    *(s32*)(arg0 + 0x10) = 0;
    *(void**)(arg0 + 0x14) = arg3;
    *(void**)(arg0 + 0x18) = arg4;
    *(s32*)(arg0 + 0xC) = arg2;
    return arg0;
}
}

// 0x8021FA80
// Returns 1 when the first byte is 0xFF and the second byte is 3, else 0.
extern "C" s32 MidiEvent_IsTrackName(u8* a3) {
    if (*(u8*)(a3 + 0x0) == 0xFF && *(u8*)(a3 + 0x1) == 0x3) {
        return 1;
    }
    return 0;
}

// 0x8021FAA8
// Returns 1 when the high nibble of the first byte is 9 and the third byte is not 0, else 0.
extern "C" s32 MidiEvent_IsNoteOn(u8* a3) {
    if ((*(u8*)(a3 + 0x0) >> 4) == 0x9 && *(u8*)(a3 + 0x2) != 0) {
        return 1;
    }
    return 0;
}

// 0x8021FAD4
// Returns 1 when the first byte is 0xFF and the second byte is 0x51, else 0.
extern "C" s32 MidiEvent_IsTempo(u8* a3) {
    if (*(u8*)(a3 + 0x0) == 0xFF && *(u8*)(a3 + 0x1) == 0x51) {
        return 1;
    }
    return 0;
}

// 0x8021FB28
extern "C" s32 MidiEvent_RejectAll(void) {
    return 0;
}

extern "C" {
// 0x8021FCF4
// Returns the byte length of the event's data after its status byte(s): 3 for note/CC/pitch
// (8x-Bx, Ex), 2 for program/pressure (Cx-Dx), VLQ-prefixed length for meta (FF) and sysex (F0).
s32 MidiEvent_GetDataLength(u8* arg0, u8* ev) {
    u32 hi = *ev >> 4;
    if (hi == 0xE) {
        return 3;
    }
    if (hi < 0xE) {
        if (hi >= 0xC) {
            return 2;
        }
        if (hi >= 8) {
            return 3;
        }
    }
    u8 status = *ev;
    if (status == 0xFF || status == 0xF0) {
        u8* p = ev + (status == 0xFF ? 2 : 1);
        u32 len = 0;
        u8 b;
        while ((b = *p) & 0x80) {
            p += 1;
            len = (len | (b & 0x7F)) << 7;
        }
        len |= b & 0x7F;
        return (s32)((p + 1 + len) - ev);
    }
    return 0;
}

// 0x8021FEFC
// Initialises a cursor block: stores the source (arg1), the entry from MidiFile_GetChunk(arg1, arg2) at +0x4,
// +0x8 = entry + 8, zeroes +0x10 and stores arg3, arg4 and arg2. Returns the entry.
u8* MidiTrack_Init(u8* arg0, u8* arg1, s32 arg2, u8* arg3, s32 arg4) {
    u8* temp;

    *(u8**)arg0 = arg1;
    temp = MidiFile_GetChunk(arg1, arg2);
    *(u8**)(arg0 + 0x4) = temp;
    *(u8**)(arg0 + 0x8) = temp + 8;
    *(s32*)(arg0 + 0x10) = 0;
    *(u8**)(arg0 + 0x14) = arg3;
    *(s32*)(arg0 + 0x18) = arg4;
    *(s32*)(arg0 + 0xC) = arg2;
    return temp;
}
}

// 0x8021FF78
// Clears the word at +0x10 and the byte at +0x1C, and sets the word at +0x8 to the word at +0x4 plus 8.
extern "C" void MidiTrack_Rewind(u8* a3) {
    *(s32*)(a3 + 0x10) = 0;
    *(s32*)(a3 + 0x8) = *(s32*)(a3 + 0x4) + 8;
    *(u8*)(a3 + 0x1C) = 0;
}

// 0x8021FF94
extern "C" void fn_8021FF94(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14) = a4;
}

// 0x8021FF9C
extern "C" void fn_8021FF9C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x18) = a4;
}

extern "C" {
// 0x80220094
// Deleting destructor: base dtor XMidiSongReader_Delete on arg0, frees it if arg1 > 0. Returns arg0.
u8* XSpiritDrumSongReader_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        XMidiSongReader_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x802200EC
// Clears the four 0x1004-byte slots starting at +0x5C, then the block at +0x406C.
void XSpiritDrumSongReader_ClearEvents(u8* arg0) {
    u8* slot = arg0 + 0x5C;
    for (s32 i = 0; i < 4; i++) {
        MidiEventList_Clear(slot);
        slot += 0x1004;
    }
    MidiEventList_Clear(arg0 + 0x406C);
}
}

// 0x8022015C
// Returns the byte at +0x1C of the object that the pointer at +0x50 refers to.
extern "C" u32 XSpiritDrumSongReader_IsFinished(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x50);
    return *(u8*)(obj + 0x1C);
}

// 0x80220168
extern "C" u8* XSpiritDrumSongReader_GetMainEvents(u8* a3) {
    return a3 + 0x406C;
}

// 0x80220170
extern "C" s32 XSpiritDrumSongReader_GetRowCounter(u8* a3) {
    return *(s32*)(a3 + 0x5070);
}

// 0x80220178
// Counts the word at +0x5070 up by one.
extern "C" void XSpiritDrumSongReader_AdvanceRowCounter(u8* a3) {
    *(s32*)(a3 + 0x5070) = *(s32*)(a3 + 0x5070) + 1;
}

extern "C" {
// 0x80220890
// CRC32 (reflected, table at lbl_803497F0) over `len` bytes; 0 if buf is null.
u32 Crc32_Buffer(const u8* buf, s32 len) {
    u32 crc = 0xFFFFFFFFu;
    if (buf == 0) return 0;
    if (len > 0) {
        s32 i;
        for (i = 0; i < len; i++) {
            crc = (crc >> 8) ^ lbl_803497F0[(crc ^ buf[i]) & 0xFF];
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

// 0x802209CC
// Tail call to memset.
void* fn_802209CC(void* dst, s32 val, u32 n) {
    return memset(dst, val, n);
}
}

// 0x802209D0
extern "C" void DebugRecord_SetAllocHook(s32 a3) {
    *(s32*)&gDebugRecordAllocHook = a3;
}

extern "C" {
// 0x802209D8
// Debug record allocator: forwards to the hook in gDebugRecordAllocHook, or returns NULL when none is set.
void* DebugRecord_Alloc(s32 kind) {
    if (gDebugRecordAllocHook == nullptr) {
        return nullptr;
    }
    return ((void* (*)(s32))gDebugRecordAllocHook)(kind);
}

// 0x802209F4
// Debug record finish: forwards (data, len) to the hook in gDebugRecordFinishHook when one is set.
void DebugRecord_Finish(u8* data, s32 len) {
    if (gDebugRecordFinishHook != nullptr) {
        ((void (*)(u8*, s32))gDebugRecordFinishHook)(data, len);
    }
}
}

// 0x80220A0C
extern "C" void NetBattle_SetIsGuest(s32 a3) {
    *(u8*)gNetBattleIsGuest = (u8)a3;
}

// 0x8003F8D4
extern "C" s32 Battle_IsBossFight(void) { return ((u8*)&gIsBossFight)[0]; }

// 0x80220A14
extern "C" u32 NetBattle_IsGuest(void) { return gNetBattleIsGuest[0]; }

extern u8  lbl_80600610[];

extern u8  lbl_80600614[];

// 0x8021529C
extern "C" s32 Round_GetAbility(u8* a3, s32 a4, s32 a5) { return *(s32*)(a3 + a4 * 20 + a5 * 4 + 0x80); }

// 1 unless the high nibble of the first byte is 9 and the byte at +2 is zero.
// 0x8021FAFC
extern "C" s32 MidiEvent_IsNotSilentNoteOn(u8* a3) {
    if ((a3[0] >> 4) != 9) return 1;
    if (a3[2] != 0) return 1;
    return 0;
}

// 0x8022014C
extern "C" u8* XSpiritDrumSongReader_GetRowEvents(u8* a3, s32 a4) { return a3 + a4 * 4100 + 92; }

// 0x80220974
extern "C" s32 fn_80220974(f32 f1) {
    if (!(*(f32*)lbl_80600610 < f1)) return 0;
    if (!(f1 < *(f32*)lbl_80600614)) return 0;
    return 1;
}

extern "C" void BattleOnListenerDone(u8*, u32);

extern "C" s32  AttachedEffects_HasEffect(u8*, u32);

extern u8 gXCharacterPartAttachmentVtable[];

extern u8 gXBaseCombatCallbackVtable[];

extern u8 gXBaseBeginAndEndCombatCallbackVtable[];

extern u8 gXBaseBeginAndEndCombatRoundCallbackVtable[];

extern "C" s32 MidiEvent_RejectAll(void);

// 0x8005015C
extern "C" s32 LimbHasEffect(u8* a3, s32 a4) { return AttachedEffects_HasEffect(a3 + 0x94, a4); }

// Round, effect, lab reward, part and save records.
// 0x8020E650
extern "C" void FighterSlotSetLink(s32 a3, u8* a4, s32 a5, u8* a6, s32 a7) {
    *(s32*)(a4 + *(s32*)(a6 + 4) * 4 + 0xC) = a5;
    *(s32*)(a6 + 8) = a7;
}

// Battle listeners and object bases.
// 0x8020E9CC
extern "C" void LimbLink_BaseInit(u8* a3, s32 a4) {
    *(s32*)(a3 + 4) = a4;
    *(void**)a3 = gXCharacterPartAttachmentVtable;
}

// 0x8020F228
extern "C" void BattleListener_Init(u8* a3, s32 a4) {
    *(s32*)(a3 + 8) = a4;
    *(void**)a3 = gXBaseCombatCallbackVtable;
}

// 0x8020F290
extern "C" void BattleListener_Done(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    BattleOnListenerDone(gBattle, (u32)a3);
}

// 0x8020F2A4
extern "C" void BattleIntroOutro_BaseInit(u8* a3) { *(void**)a3 = gXBaseBeginAndEndCombatCallbackVtable; }

// 0x8020F30C
extern "C" void BattlePresenter_BaseInit(u8* a3) { *(void**)a3 = gXBaseBeginAndEndCombatRoundCallbackVtable; }

// 0x802152CC
extern "C" void RoundNoteEffectEnd(u8* a3, s32 a4, s32 a5, s32 a6) { *(s32*)(a3 + a4 * 0x14 + a5 * 4 + 0xA8) = a6; }

// 0x80216304
extern "C" u8* EffectInit(u8* a3, s32 a4, s32 a5) {
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = a5;
    return a3;
}

// 0x80216360
extern "C" void EffectTick(u8* a3) { *(s32*)(a3 + 4) -= 1; }

// 0x8021FA50
extern "C" void fn_8021FA50(u8* a3) {
    *(s32*)a3 = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    *(void**)(a3 + 20) = (void*)MidiEvent_RejectAll;
    *(s32*)(a3 + 24) = 0;
    a3[28] = 0;
}

extern "C" {
void ZoneLog(void* loader, const char* fmt, ...);

u8* StoredSelection_Init(u8* p, s32 a2);                                // 0x800496DC (constructor, returns p)

void CharacterAttachSpawnedLimbs(u8* p);                                          // 0x8004DD30

extern u8 gSirLoader[];                 // 0x8048A8F0

extern u8* gStoredFighterA;

extern u8* gStoredFighterB;

extern u8 gStoredFightersReapplied;

void   fn_8003EA7C(u8* p);                                          // 0x8003EA7C

void   fn_801719DC(void* p);                                        // 0x801719DC

extern s32  gSavedAttachedValues[];        // 0x803C4E60 (saved per-object values, float bits)

extern s32  gSavedAttachedIndex;          // 0x805FB054 (index into gSavedAttachedValues)
}

// Per-type dispatch slots (table + type*4 + off): 0x30 reads a value, 0x24 writes one.
typedef s32  (*SlotGetFn)(u8* obj, s32 id);

typedef void (*SlotSetFn)(u8* obj, s32 id, s32 val);

typedef void (*GetMtxFn)(u8* cam, f32* out);

#define SLOT_GET(type) (*(SlotGetFn*)(gSgPassTypeFuncs + (u32)(type) * 4 + 0x30))

#define SLOT_SET(type) (*(SlotSetFn*)(gSgPassTypeFuncs + (u32)(type) * 4 + 0x24))

static const s32 kOneBits = 0x3F800000;   // 1.0f

extern "C++" {
extern u8 gCameraControlFlags[];

extern void* gCombatContext;

extern u8 gCombatContextVtable[];
}

extern "C" {
u8* BattleCtor(u8* b);

void* WorldFindLocator(u8* world, u32 hash);

void BattleScene_Update(u8* p, f32 dt);                   // 0x80040E4C

void BattleUpdate(u8* b, f32 dt);     // 0x80210060 (battle_object.cpp, C++ linkage)
}

typedef void (*PropSetFn)(u8*, s32, u32);  // dispatch table entry: set property (object, id, float bits)

extern "C" {
BOOL  PadButtonHeld(s32 button);                              // 0x801474EC

u32    Prop_IsHighlighted(u8* obj);                                   // 0x8006C65C

void  fn_801458B0(f32* quat, f32* a, f32* b);                 // 0x801458B0

extern s32  gBattleDebugCameraAngles[];         // 0x803C4E50 (debug angle table, degrees)

extern u8   lbl_805FB044;           // 0x805FB044

extern s32  lbl_805FB048;           // 0x805FB048

extern s32  gBattleDebugCameraAxis;           // 0x805FB04C

extern u8   lbl_805FB050;           // 0x805FB050

extern u8   lbl_805FB051;           // 0x805FB051

extern f32  lbl_805FD098;           // 0x805FD098

extern f32  lbl_805FD0B4;           // 0x805FD0B4

extern f32  lbl_805FD0B8;           // 0x805FD0B8
}

extern "C" BOOL StatusFlags_Test(s32);

extern u8 lbl_80358630[];

extern u8 lbl_8035863C[];

extern u8 lbl_80358648[];

extern u8 lbl_80358654[];

// First pass over an entity's attached list (0x70 + n*8): type 1 entries are handled by
// fn_8003EA7C, type 0 entries read their slot-5 value into gSavedAttachedValues and are set to 1.0.
static void SaveAndSetAttached(u8* info) {
    u32 count = *(u32*)(info + 0x6C);
    gSavedAttachedIndex = 0;
    for (u32 j = 0; j < count; j++) {
        u8* e = *(u8**)(info + j * 8 + 0x70);
        u8 type = *(u8*)(e + 0xC);
        switch (type) {
        case 1:
            fn_8003EA7C(e);
            break;
        case 0:
            if (e != NULL) {
                gSavedAttachedValues[gSavedAttachedIndex] = SLOT_GET(type)(*(u8**)(e + 0x8), 5);
                SLOT_SET(*(u8*)(e + 0xC))(*(u8**)(e + 0x8), 5, kOneBits);
                gSavedAttachedIndex += 1;
            }
            break;
        }
    }
}

// Second pass: type 1 entries have their slot-0x3C value decremented, type 0 entries get the
// saved slot-5 value written back.
static void RestoreAttached(u8* info) {
    u32 count = *(u32*)(info + 0x6C);
    gSavedAttachedIndex = 0;
    for (u32 j = 0; j < count; j++) {
        u8* e = *(u8**)(info + j * 8 + 0x70);
        u8 type = *(u8*)(e + 0xC);
        switch (type) {
        case 1:
            if (e != NULL) {
                s32 v = SLOT_GET(type)(*(u8**)(e + 0x8), 0x3C);
                SLOT_SET(*(u8*)(e + 0xC))(*(u8**)(e + 0x8), 0x3C, v - 1);
            }
            break;
        case 0:
            if (e != NULL) {
                SLOT_SET(*(u8*)(e + 0xC))(*(u8**)(e + 0x8), 5, gSavedAttachedValues[gSavedAttachedIndex]);
                gSavedAttachedIndex += 1;
            }
            break;
        }
    }
}

// Renders one entry (12-float transform block at entry+4) of a model object: squashes the
// transform to a point (z = height + 0.025), saves/resets the object's own rotation, sets up the
// camera matrix and lets the attached list draw, then restores everything.
static void RenderEntry(u8* obj, s32 i, f32 height) {
    u8* entry = fn_801DA788(obj, i);
    u8* xf = *(u8**)(entry + 0x4);
    f32 saved[12];
    for (s32 k = 0; k < 12; k++) saved[k] = ((f32*)xf)[k];
    *(f32*)(xf + 0x8)  = 0.0001f;
    *(f32*)(xf + 0x14) = 0.0001f;
    *(f32*)(xf + 0x20) = 0.0001f;
    *(f32*)(xf + 0x2C) = 0.025f + height;
    u8* info = *(u8**)(fn_801DA788(obj, i) + 0x10);
    SaveAndSetAttached(info);
    f32 sx = *(f32*)(obj + 0x38);
    f32 sy = *(f32*)(obj + 0x3C);
    f32 sz = *(f32*)(obj + 0x40);
    f32 sw = *(f32*)(obj + 0x44);
    *(f32*)(obj + 0x38) = 0.0f;
    *(f32*)(obj + 0x3C) = 0.0f;
    *(f32*)(obj + 0x40) = 0.0f;
    *(f32*)(obj + 0x44) = 1.0f;
    f32 mtx[3][4];
    u8* cam = *(u8**)(gScriptCtx + 0x4);
    (*(GetMtxFn*)(*(u8**)cam + 0x38))(cam, &mtx[0][0]);
    CameraSetMatrix(gCamera, mtx);
    UIView_BeginFrame(gScriptCtx);
    fn_801719DC(entry);
    RestoreAttached(info);
    *(f32*)(obj + 0x38) = sx;
    *(f32*)(obj + 0x3C) = sy;
    *(f32*)(obj + 0x40) = sz;
    *(f32*)(obj + 0x44) = sw;
    for (s32 k = 0; k < 12; k++) ((f32*)xf)[k] = saved[k];
}

// Fighter slot pointer -> its owning object (sub-object at +0x20 is embedded 0x264 bytes in).
static u8* SubToObj(u8* p) {
    u8* s = (p != NULL) ? *(u8**)(p + 0x20) : NULL;
    return (s != NULL) ? s - 0x264 : NULL;
}

extern "C" {
// 0x8003D4B0
void CombatContext_Construct(void) {
    u8* temp;
    u8* var;
    u8* old;

    gCameraControlFlags[1] = 1;
    if (gScriptCtx[0x1C] != 0x1C) {
        temp = (u8*)MemAllocCounted(4);
        if (temp != NULL) {
            *(void**)temp = (void*)gCombatContextVtable;
            old = (u8*)gCombatContext;
            if (old != NULL) {
                ((void (*)(void*, s32))(*(void**)(*(u8**)old + 0x8)))(old, 1);
                gCombatContext = NULL;
            }
            var = (u8*)MemAllocCounted(0xB04);
            if (var != NULL) {
                var = BattleCtor(var);
            }
            gBattle = var;
            gCombatContext = temp;
        }
    }
    WorldFindLocator((u8*)gWorldState, 0x834C7963u);
    WorldFindLocator((u8*)gWorldState, 0xAAE1A370u);
}

// 0x8003E0A4
// Re-applies the two stored fighters (gStoredFighterA / gStoredFighterB) to the battle when the level
// state is 0x1C: logs a broken torso slot, repairs its HP, creates fresh fighter owner objects
// (0x5C bytes), then clears the pending list at gCombatPartZoneLoaded and the counters.
void Battle_ReapplyStoredFighters(void) {
    u8* sub = *(u8**)(gStoredFighterA + 0x1C);
    if (sub != NULL) sub -= 0xC48;
    CharacterAttachSpawnedLimbs(sub);
    sub = *(u8**)(gStoredFighterB + 0x1C);
    if (sub != NULL) sub -= 0xC48;
    CharacterAttachSpawnedLimbs(sub);
    if (gBattle != NULL && gScriptCtx[0x1C] == 0x1C) {
        BattleSetFighter(gBattle, 0, gStoredFighterA, 0);
        BattleSetFighter(gBattle, 1, gStoredFighterB, 0);
        u8** slot = FighterGetSlot(gStoredFighterB, 4);
        if (slot == NULL) {
            ZoneLog(gSirLoader, "Torso Missing combat Info!!!!\n");
        } else if (*(s32*)*slot <= 0) {
            ZoneLog(gSirLoader, "Torso combat Info HP < 0!!!!\n");
            ZoneLog(gSirLoader, "Part HP %d\n", *(s32*)(*slot + 0x0));
            ZoneLog(gSirLoader, "Part Quality %d\n", *(s32*)(*slot + 0x10));
            ZoneLog(gSirLoader, "Part Enhancement %x\n", *(s32*)(*slot + 0x20));
            ZoneLog(gSirLoader, "Part Defect %x\n", *(s32*)(*slot + 0x24));
            ZoneLog(gSirLoader, "Part KnockedOff %d\n", *(s32*)(*slot + 0x28));
            *(s32*)*slot = *(s32*)(*slot + 4);
        }
        u8* owner = (u8*)MemAllocCounted(0x5C);
        if (owner != NULL) owner = StoredSelection_Init(owner, (s32)(intptr_t)gStoredFighterA);  // lint:ok 32-bit slot
        FighterStatsSetOwner(gStoredFighterA + 0x20, (u32)owner);
        owner = (u8*)MemAllocCounted(0x5C);
        if (owner != NULL) owner = StoredSelection_Init(owner, (s32)(intptr_t)gStoredFighterB);  // lint:ok 32-bit slot
        FighterStatsSetOwner(gStoredFighterB + 0x20, (u32)owner);
    }
    gStoredFightersReapplied = 1;
    for (s32 i = 0; i < gCombatPartZonesExpected; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesRequested = 0;
    gCombatPartZonesExpected = 0;
}

// 0x8003E560
// Debug camera/angle tweaking for fighter slot `idx` (pad buttons 0x1086/0x1087/0x1088 cycle and
// nudge gBattleDebugCameraAngles angles, 0x1085 reads the axis), then for each of the five entries of the
// fighter table feeds the resulting Y axis and the world's two vectors into the parts' hit
// records (property ids 0x135-0x137 and 0x13A-0x13C) when the world flag word has both low bits.
// Always returns 0.
s32 Battle_DebugTweakCamera(s32 idx) {
    if (lbl_805FB044 != 0) return 0;

    u8** table = *(u8***)(gBattle + idx * 4 + 0xA00);
    if (lbl_805FB050 != 0) {
        if (PadButtonHeld(0x1086)) {
            if (!(lbl_805FB048 & 0x1086)) {
                lbl_805FB048 |= 0x1086;
                gBattleDebugCameraAxis = (gBattleDebugCameraAxis + 1) % 4;
            }
        } else {
            lbl_805FB048 &= ~0x1086;
        }
        if (PadButtonHeld(0x1087)) {
            s32 k = gBattleDebugCameraAxis;
            gBattleDebugCameraAngles[k] = (gBattleDebugCameraAngles[k] + 1) % 360;
        }
        if (PadButtonHeld(0x1088)) {
            s32 k = gBattleDebugCameraAxis;
            gBattleDebugCameraAngles[k] = (gBattleDebugCameraAngles[k] - 1) % 360;
        }
    }

    u8* owner = table[7];   // +0x1C
    if (owner == NULL) return 0;
    owner -= 0xC48;
    f32 angX = *(f32*)(owner + 0xE0);
    f32 angY = *(f32*)(owner + 0xE4);

    f32 zero = lbl_805FD098;
    f32 one = lbl_805FD0B4;
    Quat q;
    Vec3 up = { zero, one, zero };
    Vec3 fwd = { zero, zero, one };
    fn_801458B0((f32*)&q, (f32*)&fwd, (f32*)&up);
    Vec3 axisX = { one, zero, zero };
    fn_80146180(&q, &axisX, lbl_805FD0B8 * ((f32)gBattleDebugCameraAngles[idx + 2] + angX));
    Vec3 axisY = { zero, one, zero };
    fn_80146180(&q, &axisY, lbl_805FD0B8 * ((f32)gBattleDebugCameraAngles[idx] + angY));
    if (lbl_805FB050 != 0 && PadButtonHeld(0x1085)) {
        QuatGetAxisY(&q);
    }

    u8* world = *(u8**)gWorldState;
    if (*(s32*)(world + 0x1A7C) < 1) return 0;

    f32 v1[3], v0[3];
    v1[0] = *(f32*)(world + 0x204);
    v1[1] = *(f32*)(world + 0x208);
    v1[2] = *(f32*)(world + 0x20C);
    v0[0] = *(f32*)(world + 0x1F8);
    v0[1] = *(f32*)(world + 0x1FC);
    v0[2] = *(f32*)(world + 0x200);

    for (s32 e = 0; e < 5; e++) {
        u8* slot = table[e];
        u8* fighter = slot != NULL ? *(u8**)(slot + 0x20) : NULL;
        if (fighter != NULL) fighter -= 0x264;
        if (fighter == NULL || Prop_IsHighlighted(fighter) != 0) continue;

        u8* list = (*(ObjGetFn*)(*(u8**)fighter + 0xC))(fighter);
        for (s32 a = 0; a < fn_801DA780(list); a++) {
            Vec3 dir = QuatGetAxisY(&q);
            u8* rec = fn_801DA788(list, a);
            *(f32*)(rec + 0xA4) = dir.x;
            *(f32*)(rec + 0xA8) = dir.y;
            *(f32*)(rec + 0xAC) = dir.z;
            if (lbl_805FB051 != 0 || (*(u32*)(world + 0xA20) & 3) != 3) continue;

            s32 off = 0;
            for (s32 p = 0; p < *(s32*)(*(u8**)(fn_801DA788(list, a) + 0x10) + 0x6C); p++) {
                u8* part = *(u8**)(*(u8**)(fn_801DA788(list, a) + 0x10) + off + 0x70);
                if (part != NULL && *(u8*)(part + 0xC) == 1) {
                    f32 vals[6] = { v0[0], v0[1], v0[2], v1[0], v1[1], v1[2] };
                    static const s32 ids[6] = { 0x135, 0x136, 0x137, 0x13A, 0x13B, 0x13C };
                    for (s32 k = 0; k < 6; k++) {
                        // property value goes in r5 as the raw float bits
                        u32 bits = *(u32*)&vals[k];
                        (*(PropSetFn*)(gSgPassTypeFuncs + *(u8*)(part + 0xC) * 4 + 0x24))(*(u8**)(part + 8), ids[k], bits);
                    }
                }
                off += 8;
            }
        }
    }
    return 0;
}

// 0x8003F1B8
// Same as Entity_DrawCollapsedModel for each of the five fighters of battle side arg0, using the height of
// fighter 1 for every entry.
void BattleSide_DrawCollapsedModels(s32 arg0) {
    u8* rec = *(u8**)(gBattle + 0xA00 + arg0 * 4);
    if (rec == NULL) return;
    if (*(s32*)(rec + 0x1C) == 0) return;
    f32 height = *(f32*)(*(u8**)(SubToObj(*(u8**)(rec + 0x4)) + 0x4) + 0x8);
    for (s32 f = 0; f < 5; f++) {
        u8* self = SubToObj(*(u8**)(rec + f * 4));
        if (self == NULL) continue;
        u8* obj = (*(GetObjFn*)(*(u8**)self + 0xC))(self);
        f32 w = *(f32*)(obj + 0x44);
        if (w <= 0.0001f && w >= -0.0001f) continue;
        for (s32 i = 0; i < fn_801DA780(obj); i++) {
            RenderEntry(obj, i, height);
        }
    }
}

// 0x8003F700
// Per-frame battle update: runs the battle update and the two Battle_DebugTweakCamera calls while a battle
// exists, and the camera update when the battle camera object is set.
// Virtual (CombatContext vtable gCombatContextVtable, slot 0xC; called as (context, dt) by fn at draft_miss192.cpp): the
// PowerPC code never reads r3, but the context pointer is an argument all the same.
void CombatContext_Update(void* context, f32 farg0) {
    (void)context;
    if (gBattle != NULL) {
        BattleUpdate(gBattle, farg0);
        Battle_DebugTweakCamera(0);
        Battle_DebugTweakCamera(1);
    }
    if (gBattleScene != NULL) {
        BattleScene_Update(gBattleScene, farg0);
    }
}
}

// Battle labels and HUD.
// 0x80040EFC
extern "C" char* BattleSideLabel(s32 a3, u8* a4) {
    if (a3 != 0) return strcpy((char*)a4, (char*)lbl_8035863C);
    return strcpy((char*)a4, (char*)lbl_80358630);
}

// 0x80040F20
extern "C" char* BattleRoleLabel(s32 a3, u8* a4) {
    if (a3 == 0) return strcpy((char*)a4, (char*)lbl_80358654);
    return strcpy((char*)a4, (char*)lbl_80358648);
}

// 0x8004E8D4
extern "C" char* LimbSetPendingAnim(u8* a3, u8* a4, s32 a5) {
    a3[0x38D] = (u8)a5;
    a3[0x28C] = 1;
    return strcpy((char*)(a3 + 0x28D), (char*)a4);
}

// 0x800F455C
u32 CombatTestOn(void) {
    return 0;
}

// 0x800F5ED8
void CombatPanelAnimComplete(void) {
    if (gBattleScene == 0) return;
    *(u8*)(gBattleScene + 0x4E8) = 1;
}

// 0x80140AE4
BOOL BattleRequestNoMonsters(void) {
    return StatusFlags_Test(0x400);
}

// 0x80140AF4
BOOL BattleRequestOk(void) {
    return StatusFlags_Test(0x800);
}

extern "C" {
void  PartSetDef(PartInstance* p, s32 def);                            // 0x8021D43C

void  PartSetDefect(u8* p, s32 d);                                     

void  PartSetEnhancement(u8* p, s32 e);

void  PartSetHealth(PartInstance* p, s32 hp);

void  PartSetQuality(PartInstance* p, s32 q);

void  PartSetTier(PartInstance* p, u8 tier);

s32   SpecPower(const u8* spec);                                       // 0x8021B25C

u8*     MonsterCtor(u8* m);

void    PartInit(PartInstance* p);                                      // 0x8021D320

void    PartDestroy(PartInstance* p, s32 del);                          // 0x8021D374

extern u8  gXNonInventoryMonsterVtable[];      // 0x80388DC0 (vtable)

void  PartCopy(const PartInstance* src, PartInstance* dst);

static const u32 kHashNormal = 0xD17DAF62u;               // "normal"
}

extern "C++" {
extern s32 kBossLevels[];

extern void* kBossAttackCameraAnims[];
}

extern "C" {
// 0x8003F75C
// Maps a combat type hash to its index in gNextCombatType (normal, 1, 2, 3). Unknown hashes do nothing.
void SetNextCombatType(u32 a0) {
    switch (a0) {
    case kHashNormal:
        gNextCombatType = 0;
        break;
    case 0x463377A0u:
        gNextCombatType = 2;
        break;
    case 0x7EDD0A3Du:
        gNextCombatType = 1;
        break;
    case 0xAFB915F6u:
        gNextCombatType = 3;
        break;
    }
}

// 0x8003F7DC
void* Battle_GetAttackCameraAnim(void) {
    void* result = NULL;
    s32 i;

    if (gBattle == NULL) {
        return NULL;
    }
    if (((u8*)&gIsBossFight)[0] != 0) {
        for (i = 0; i < 6; i++) {
            if ((s32)gScriptCtx[0x1C] == kBossLevels[i]) {
                result = kBossAttackCameraAnims[i];
                break;
            }
        }
    }
    if (result == NULL) {
        return (void*)(uintptr_t)0x0B8025EFu;
    }
    return result;
}
}

// 0x80041990
extern "C" void fn_80041990(void) {}

// 0x8020E710
extern "C" void fn_8020E710(void) {}

extern "C" {
// Writes the object's vtable and part array, then runs its virtual slot 0xC.
// 0x8020EAD4
u8* XNonInventoryMonster_Construct(u8* arg0) {
    MonsterCtor(arg0);
    *(void**)arg0 = gXNonInventoryMonsterVtable;
    __construct_array((u8*)(arg0 + 0x4C), (void (*)(void))PartInit, (void (*)(void*, s32))((void (*)(void))PartDestroy), 0x30, 5);
    (*(void (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
    return arg0;
}

// 0x8020EBB8
// Copies a monster's name and its five parts from src into dst (part slots at dst+4).
void MonsterCopyName(u8* dst, u8* src) {
    *(u16*)(dst + 0x20) = *(u16*)(src + 0x20);
    u32 i = 0;
    for (; i < *(u16*)(dst + 0x20); i++) {
        *(u16*)(dst + 0x22 + i * 2) = *(u16*)(src + 0x22 + i * 2);
    }
    *(u16*)(dst + 0x22 + i * 2) = 0;
    *(s32*)(dst + 0x18) = *(s32*)(src + 0x18);
    *(s32*)(dst + 0x1C) = *(s32*)(src + 0x1C);
    *(u8*)(dst + 0x48) = *(u8*)(src + 0x48);
    *(u8*)(dst + 0x49) = *(u8*)(src + 0x49);
    *(u8*)(dst + 0x4A) = *(u8*)(src + 0x4A);
    *(s32*)(dst + 0x44) = *(s32*)(src + 0x44);
    for (u32 p = 0; p < 5; p++) {
        PartInstance* sp = (PartInstance*)(src + 0x4C + p * 0x30);
        PartInstance* dp = (PartInstance*)(dst + 0x4C + p * 0x30);
        PartCopy(sp, dp);
        ((void**)(dst + 4))[p] = (*(s32*)dp != -1) ? (void*)dp : NULL;
    }
}

// 0x8020ECB0
// Copies a part record: count and u16 table at +0x20/+0x22, scalar fields, and five part slots
// (each slot copies the part into the 0x30-byte block at +0x4C, or is cleared to -1 / NULL).
void OwnedMonster_Copy(u8* arg0, u8* arg1) {
    u32 i = 0;
    s32 k;

    *(u16*)(arg0 + 0x20) = *(u16*)(arg1 + 0x20);
    while (i < *(u16*)(arg0 + 0x20)) {
        *(u16*)(arg0 + 0x22 + i * 2) = *(u16*)(arg1 + 0x22 + i * 2);
        i++;
    }
    *(u16*)(arg0 + 0x22 + i * 2) = 0;
    *(s32*)(arg0 + 0x18) = *(s32*)(arg1 + 0x18);
    *(s32*)(arg0 + 0x1C) = *(s32*)(arg1 + 0x1C);
    *(u8*)(arg0 + 0x48) = *(u8*)(arg1 + 0x48);
    *(u8*)(arg0 + 0x49) = *(u8*)(arg1 + 0x49);
    *(u8*)(arg0 + 0x4A) = *(u8*)(arg1 + 0x4A);
    *(s32*)(arg0 + 0x44) = *(s32*)(arg1 + 0x44);
    for (k = 0; k < 5; k++) {
        u8* srcPart = *(u8**)(arg1 + 0x4 + k * 4);
        u8* dstPart = arg0 + 0x4C + k * 0x30;
        if (srcPart != NULL) {
            PartCopy((const PartInstance*)srcPart, (PartInstance*)dstPart);
            *(u8**)(arg0 + 0x4 + k * 4) = dstPart;
        } else {
            *(s32*)(arg0 + 0x4C + k * 0x30) = -1;
            *(u8**)(arg0 + 0x4 + k * 4) = NULL;
        }
    }
}

// 0x8020EDF0
// Initializes the five part slots of an opponent record from a spec: calls virtual +0xC first,
// fills each slot's inline PartInstance (def, quality, tier, defect, enhancement), sets every
// part to full health, then copies the id, the two flags and the spec power.
void Opponent_InitPartSlots(u8* dst, u8* src) {
    struct SlotSrc { u8 def, quality, tier, defect, enh; };
    static const SlotSrc kSlots[5] = {
        {0x14, 0x35, 0x3F, 0x20, 0x44},
        {0x2C, 0x42, 0x41, 0x24, 0x43},
        {0x30, 0x38, 0x37, 0x10, 0x39},
        {0x1C, 0x34, 0x36, 0x18, 0x40},
        {0x0C, 0x3D, 0x3C, 0x28, 0x3E},
    };
    typedef void (*Fn)(u8*);
    (*(Fn*)(*(u8**)dst + 0xC))(dst);
    for (s32 i = 0; i < 5; i++) {
        const SlotSrc& s = kSlots[i];
        if (*(s32*)(src + s.def) != -1) {
            u8* inst = dst + 0x4C + i * 0x30;
            *(u8**)(dst + 4 + i * 4) = inst;
            PartSetDef((PartInstance*)inst, *(s32*)(src + s.def));
            PartSetQuality(*(PartInstance**)(dst + 4 + i * 4), *(s8*)(src + s.quality));
            PartSetTier(*(PartInstance**)(dst + 4 + i * 4), *(u8*)(src + s.tier));
            PartSetDefect(*(u8**)(dst + 4 + i * 4), *(s32*)(src + s.defect));
            if (*(u8*)(src + s.enh) != 0) {
                PartDef def;
                PartDbGetDef(&def, gGameDb, *(s32*)(src + s.def));
                PartSetEnhancement(*(u8**)(dst + 4 + i * 4), def.unk20);
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        PartInstance* p = *(PartInstance**)(dst + 4 + i * 4);
        if (p != NULL && p->defIndex != -1) {
            PartSetHealth(*(PartInstance**)(dst + 4 + i * 4), PartGetMaxHealth(p));
        }
    }
    *(s32*)(dst + 0x44) = *(s32*)(src + 0x8);
    *(u8*)(dst + 0x48) = (*(u8*)(src + 0x3A) == 0);
    *(u8*)(dst + 0x49) = (*(u8*)(src + 0x3B) == 0);
    *(s32*)(dst + 0x18) = SpecPower(src);
}
}

// 0x8020F304
extern "C" void fn_8020F304(void) {}

// 0x8020F308
extern "C" void fn_8020F308(void) {}

// 0x8020F35C
extern "C" void fn_8020F35C(void) {}

// 0x8020F360
extern "C" void fn_8020F360(void) {}

// 0x8020F494
extern "C" void fn_8020F494(void) {}

// 0x8020F560
extern "C" void fn_8020F560(void) {}

extern "C" {
void  UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8

s32   fn_80214F50(u8* p);                                       // 0x80214F50

s32   Round_HasAbility(u8* round, s32 side, s32 i);                  // 0x80215274

s32   Round_GetAbility(u8* round, s32 side, s32 i);                  // 0x8021529C

extern u32 gBattleHudActionLabelHashes[];      // 0x805F8628 (HUD element hashes, one per side)

void  MonsterBuildPreset(u8* m, s32 preset);

BOOL  IsOnlineBattle(void);

s32   PartGetCurrentHealth(u8* p);

s32   PartGetMaxHealth(PartInstance* p);

s8    PartGetQuality(const PartInstance* p);

u8*   MonsterDtor(u8* m, s32 del);

u8*   SaveGetCurrentMonster(u8* s);

void  Battle_StoreTemplateFighters(u8* a);                               // 0x8003D964

extern s8 gStoredFightersSetUp;             // 0x805FB025

void  CharacterSetMonster(u8* c, u8* monster);              // 0x8004D760

void* CharacterBuildFighter(void* c, s32 a, s32 b);           // 0x8004DAF8

void Battle_StoreFighters(u8* arg0, u8* arg1, u8* arg2);  // 0x8003E000
}

// Localized string for a text hash (as inlined in the HUD callbacks): "Not found" when the hash is
// unknown, otherwise the entry of the matching string table (empty string when out of range).
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return "Not found";
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        if (arr != NULL && ((u32)id & 0x7FFFFFFFu) < *(u32*)((u8*)gStringTable2 + 0xC)) {
            return arr[(u32)id & 0x7FFFFFFFu];
        }
        return "";
    }
    const char** arr = *(const char***)((u8*)gStringTable + 0x0);
    if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) return arr[id];
    if (id == -1) return "NOT FOUND";
    return "";
}

extern "C" {
// 0x8003D580
// Resets the combat part-load bookkeeping, then restores every part of the two combatants to
// full health (the second record only in online battles) and continues in Battle_StoreFighters. When there
// is no current battle (indices at gGame+0xD62C/0xD630 negative) it builds a preset monster 4
// (field +0x44 = 6) to compare against the saved one, or calls Battle_StoreTemplateFighters without a saved monster.
void Battle_SetupStoredFighters(u8* arg) {
    (*(s32*)&gStoredFighterA) = 0;
    (*(s32*)&gStoredFighterB) = 0;
    ((u8*)&gIsBossFight)[0] = 0;
    gCombatPartZonesExpected = 10;
    for (s32 i = 0; i < 10; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesRequested = 0;
    gStoredFightersSetUp = 1;
    s32 idxA = *(s32*)(gGame + 0xD62C);
    s32 idxB = *(s32*)(gGame + 0xD630);
    if (idxA >= 0 && idxB >= 0) {
        u8* recB = gGame + 0xAB98 + idxB * 0x13C;
        PartInstance* torso = *(PartInstance**)(recB + 0x14);
        u8* recA = gGame + 0xAB98 + idxA * 0x13C;
        if (!IsOnlineBattle()) {
            if (torso == NULL) {
                ZoneLog(gSirLoader, "Inventory Torso Missing!!!!\n");
            } else if (PartGetCurrentHealth((u8*)torso) <= 0) {
                ZoneLog(gSirLoader, "Inventory Torso HP < 0!!!!\n");
                ZoneLog(gSirLoader, "Inventory Torso Max HP %d\n", PartGetMaxHealth(torso));
                ZoneLog(gSirLoader, "Inventory Torso Quality %d\n", (s32)PartGetQuality(torso));
            }
        }
        for (s32 k = 0; k < 5; k++) {
            PartInstance* p = *(PartInstance**)(recB + 0x4 + k * 4);
            if (p != NULL) PartSetHealth(p, PartGetMaxHealth(p));
            if (IsOnlineBattle()) {
                PartInstance* q = *(PartInstance**)(recA + 0x4 + k * 4);
                if (q != NULL) PartSetHealth(q, PartGetMaxHealth(q));
            }
        }
        Battle_StoreFighters(arg, recA, recB);
        return;
    }
    if (SaveGetCurrentMonster(gSaveSystem) == NULL) {
        Battle_StoreTemplateFighters(arg);
        return;
    }
    u8 mon[0x68];
    MonsterCtor(mon);
    MonsterBuildPreset(mon, 4);
    *(s32*)(mon + 0x44) = 6;
    Battle_StoreFighters(arg, SaveGetCurrentMonster(gSaveSystem), mon);
    MonsterDtor(mon, -1);
}

// 0x8003E000
// Looks up two fixed characters, binds each to its arg with CharacterSetMonster and stores the results in gStoredFighterA/20.
void Battle_StoreFighters(u8* arg0, u8* arg1, u8* arg2) {
    u8* c1 = (u8*)CharacterFind((s32)0x9C2CDBD4u);
    u8* c2 = (u8*)CharacterFind((s32)0xE9A6975Bu);
    CharacterSetMonster(c1, arg1);
    (*(void**)&gStoredFighterA) = CharacterBuildFighter(c1, 0, 0);
    CharacterSetMonster(c2, arg2);
    (*(void**)&gStoredFighterB) = CharacterBuildFighter(c2, 0, 1);
}

// 0x80048CB4
// Fills the combat HUD action label of one side: the name of the selected action's item when one of
// its slots is usable (kind 5 or 7), otherwise a generic "no action" text; returns 1 when set.
s32 BattleHud_SetActionLabel(s32 side) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL || *(u32*)set != 0x1B66AC94u) return 0;   // "UI_MSA_Combat_HUD"
    u8* el = (u8*)ScreenSetFindElement(set, gBattleHudActionLabelHashes[side]);
    if (el == NULL) return 0;
    u8* round = *(u8**)(gBattle + 0xA0C);
    u8 choice[12];
    FighterStatsGetChoice(choice, *(u8**)(gBattle + 0xA00 + side * 4) + 0x20);
    s32 actionIdx = *(s32*)choice;
    ChoiceDestroy(choice, -1);
    u8* data = gGameDb->data;
    u8* selected = *(u8**)(gBattle + 0xA4C);
    u8* act = *(u8**)(data + 0x430) + actionIdx * 0x14;
    u8* type = *(u8**)(data + 0x8) + *(s32*)(act + 0x4) * 0x24;
    s32 statKey = *(s32*)(type + 0x8);
    u32 nameHash = *(u32*)(type + 0x10);
    if (selected != NULL && selected != *(u8**)(gBattle + 0xA00 + side * 4) && statKey != 5) return 0;
    for (s32 i = 0; i < 5; i++) {
        if (Round_HasAbility(round, side, i) != 0) {
            u8* rec = *(u8**)(data + 0x3610) + Round_GetAbility(round, side, i) * 0x24;
            s32 kind = *(s32*)rec;
            if (kind == 7 || kind == 5) {
                UISetText(el, TextFromHash(*(u32*)(rec + 0x4)), 1);
                return 1;
            }
        }
    }
    s32 mode = *(s32*)round;
    if (((u32)(mode - 6) <= 1u && statKey != 3 && statKey != 5) || side == fn_80214F50(round)) {
        if (mode == 7) {
            if (statKey == 2) mode = 4;
            else if (statKey == 1) mode = 5;
        }
        s32 ok = 0;
        u8* ch = *(u8**)(gBattle + 0xA00 + RoundGetAttacker(round) * 4) + 0x20;
        u8 c2[12];
        FighterStatsGetChoice(c2, ch);
        s32 has = Round_HasAbility(round, RoundGetAttacker(round), *(s32*)(c2 + 8));
        ChoiceDestroy(c2, -1);
        if (has != 0) {
            u8 c3[12];
            FighterStatsGetChoice(c3, ch);
            u8* rec = *(u8**)(data + 0x3610) + Round_GetAbility(round, RoundGetAttacker(round), *(s32*)(c3 + 8)) * 0x24;
            s32 kind = *(s32*)rec;
            ChoiceDestroy(c3, -1);
            if (kind != 5) ok = 1;
        }
        if (ok != 0) {
            u8 c4[12];
            FighterStatsGetChoice(c4, ch);
            u8* rec = *(u8**)(data + 0x3610) + Round_GetAbility(round, RoundGetAttacker(round), *(s32*)(c4 + 8)) * 0x24;
            u32 hash = *(u32*)(rec + 0x4);
            ChoiceDestroy(c4, -1);
            UISetText(el, TextFromHash(hash), 1);
            return 1;
        }
        switch (mode) {
        case 4: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x570u); return 1;
        case 5: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x56Fu); return 1;
        case 3: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x572u); return 1;
        default: return 0;
        }
    }
    if (side == RoundGetAttacker(round) && *(u8*)(round + RoundGetAttacker(round) + 0x74) == 0) {
        UISetText(el, TextFromHash(nameHash), 1);
        return 1;
    }
    return 0;
}
}

extern "C" {
void*  LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);   // 0x8003DDE8

void*  LimbCreateSlot(u8* id, u8* part);                         // 0x8004FFB4
}

extern "C" {
// 0x8003DFCC
// Builds the part for the given args and registers it (forwarding the caller's own arguments).
void* LimbSpawnWithSlot(u8* part, s32 slot, s32 def, s32 flag, s32 a) {
    return LimbCreateSlot((u8*)(LimbSpawnForPart(part, slot, def, flag, a)), (u8*)part);
}
}

extern "C" {
void    BufferFree(void* p);                                            // 0x801D4980

void*   MemAllocDefault(u32 size);                                      // 0x801D4650

typedef s32 (*TblGetFn)(void* obj, s32 key);

typedef void (*TblSetFn)(void* obj, s32 key, s32 val);

void* memcpy(void* d, const void* s, size_t n);

void* HashTableFind(void* table, u32 hash);                             // 0x801DB32C

u8* XNonInventoryMonster_Construct(u8* arg0);                                             // 0x8020EAD4

void  Opponent_InitPartSlots(u8* dst, u8* src);                                    // 0x8020EDF0

void  OwnedMonster_Delete(u8* p, s32 del);                                      // 0x8020EB44

void  fn_80133698(void* world, s32 zone);                               // 0x80133698

s32   ZoneLoadAsync(void* world, s32 zone, int a, void (*done)(void*, void*), s32 arg);   // 0x80132098

void  CombatPartZone_MarkLoaded(void* a, void* b);                                    // 0x8003DB60

s32   Entity_CompositeCharacterPart_CopyState(u8* obj, u8* other);                                    // 0x8004FCB4

extern s32  lbl_805F84E0;           // 0x805F84E0

extern s32  lbl_805F84E4;           // 0x805F84E4

extern s32  lbl_805F84E8;           // 0x805F84E8

extern s32  lbl_805FB03C;           // 0x805FB03C

extern s32  lbl_805FB040;           // 0x805FB040
}

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern ScriptFunc gScriptFuncs[];

extern "C" {
void NodePool_FreeItem(void* list, void* item);

extern u8 lbl_803C53C8[];  // 0x803C53C8 (3-float record)

extern u8  lbl_80388D70[];           // 0x80388D70 (table of 4-byte pointers)
}

typedef void (*OverlaySetFn)(void*, s32, u32);   // gSgPassTypeFuncs + type*4 + 0x24

typedef s32 (*OverlayGetFn)(void*, s32);         // gSgPassTypeFuncs + type*4 + 0x30

extern "C" {
u8*     fn_80007A8C(u8* p, s32 del);             // 0x80007A8C (global object dtor)

void    fn_80052504(u8* p);                      // 0x80052504

u8*     SaveCtor(u8* s);                         // 0x80222228

u8*     LabConstruct(u8* a);               // 0x8021818C

void    fn_800D7F24(u8* p);                      // 0x800D7F24

extern u8    lbl_803C29D8[];                     // 12-byte float vector

extern u8    lbl_803B5390[];                     // global object handle

extern f32   lbl_805FC600;                       // float constant (0.0)

extern f32   lbl_805FC604;                       // float constant (1.0)
}

extern "C" s32 fn_8004E8CC(u8*);

extern "C" u8*  Limb_Delete(u8*, s32);                           // 0x8004E7D4

extern u8 lbl_80388DB0[];

static inline u32 F32Bits(f32 f) {
    u32 r;
    memcpy(&r, &f, 4);
    return r;
}

extern "C" {
// 0x80007814
// Init of the global game-state block gGame: clears the state words and the 256-entry
// table at +0x1C4, sets the global float vector, builds the two sub-object tables and
// registers the global object destructor.
void Game_InitState(void) {
    s32 i;
    u8* base = gGame + 0x5C8;

    *(u8*)(gGame + 0x13C) = 0;
    for (i = 0x140; i <= 0x1BC; i += 4) *(s32*)(gGame + i) = 0;
    *(f32*)(lbl_803C29D8 + 0) = lbl_805FC600;
    *(f32*)(lbl_803C29D8 + 4) = lbl_805FC604;
    *(f32*)(lbl_803C29D8 + 8) = lbl_805FC600;
    *(u8*)(gGame + 0x1C0) = 0;
    for (i = 0; i < 255; i++) *(s32*)(gGame + 0x1C4 + i * 4) = 0; // asm clears 255 entries (index u8-wrapped), the 256th is left alone

    for (u8* p = gGame + 0xA918; p < gGame + 0xAB48; p += 0x1C) fn_80052504(p);
    __construct_array(gGame + 0xAB98, (void (*)(void))XNonInventoryMonster_Construct, (void (*)(void*, s32))OwnedMonster_Delete, 0x13C, 0x14);
    SaveCtor(base + 0xBEA8);
    *(s32*)(base + 0xBE94) = 1;
    LabConstruct(gGame + 0xD570); // asm also passes base+0x10000 in r4 (ignored by callee)
    fn_800D7F24(gGame + 0xD5F0);
    __register_global_object(gGame, (void (*)(void*))fn_80007A8C, lbl_803B5390);
}

// 0x8003D964
// Builds two 0x13C-byte records from the game-db template at (db+0xC)->+0x9180 + 0xD8 (0x48 bytes
// each; the first with five fields overridden by globals), tags both with 6 at +0x44, hands
// them to Battle_StoreFighters and destroys them.
void Battle_StoreTemplateFighters(u8* obj) {
    u8 a[0x13C];
    u8 b[0x13C];
    u8 t1[0x48];
    u8 t2[0x48];
    XNonInventoryMonster_Construct(a);
    XNonInventoryMonster_Construct(b);
    u8* tmpl = *(u8**)(gGameDb->data + 0x9180);
    memcpy(t1, tmpl + 0xd8, 0x48);
    *(s32*)(t1 + 0x14) = lbl_805F84E0;
    *(s32*)(t1 + 0x1c) = lbl_805FB03C;
    *(s32*)(t1 + 0x30) = lbl_805FB040;
    *(s32*)(t1 + 0x2c) = lbl_805F84E8;
    *(s32*)(t1 + 0x0c) = lbl_805F84E4;
    memcpy(t2, tmpl + 0xd8, 0x48);
    Opponent_InitPartSlots(a, t1);
    *(s32*)(a + 0x44) = 6;
    Opponent_InitPartSlots(b, t2);
    *(s32*)(b + 0x44) = 6;
    Battle_StoreFighters(obj, a, b);
    OwnedMonster_Delete(b, -1);
    OwnedMonster_Delete(a, -1);
}

// 0x8003DB78
// Looks up the resource-table entry whose +4 equals `hash` (searching from index 0, or index `a`
// when b == 0), claims it (count++ at +0), and for b == 0 kicks off an async zone load.
// Returns the entry's object, or the hashed fallback when only a busy entry was found.
void* PartResource_Acquire(u32 hash, s32 a, s32 b) {
    u8* obj = NULL;
    s32 busy = 0;
    s32 idx = 0;
    u8* q = **(u8***)((u8*)GetWorldParams() + 8);
    s32 n = *(s32*)(q + 0x48);
    for (s32 i = 0; i < n; i++) {
        u8* ent = *(u8**)(*(u8**)(q + 0x44) + i * 4);
        if (ent != NULL && hash == *(u32*)(ent + 4)) {
            if (b == 0) idx += a;
            u8* slot = *(u8**)(*(u8**)(q + 0x44) + idx * 4);
            s32 cnt = *(s32*)slot;
            if (cnt <= 0) {
                *(s32*)slot = cnt + 1;
                u8* e2 = *(u8**)(*(u8**)(q + 0x44) + idx * 4);
                obj = *(u8**)(e2 + 8);
                if (b == 0) {
                    s32 zone = *(s32*)(e2 + 0xc);
                    fn_80133698(gWorldState, zone);
                    gCombatPartZoneLoaded[gCombatPartZonesRequested] = 0;
                    ZoneLoadAsync(gWorldState, zone, 1, CombatPartZone_MarkLoaded, gCombatPartZonesRequested);
                    gCombatPartZonesRequested += 1;
                }
            } else {
                busy = *(s32*)(slot + 8);
            }
            break;
        }
        idx++;
    }
    if (obj == NULL && busy != 0) {
        u8* zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + gZoneResourceSize;
        obj = (u8*)HashTableFind(zr + 0xe4, 0x2c733c94u);
        Entity_CompositeCharacterPart_CopyState(obj, (u8*)(intptr_t)busy);
    }
    return obj;
}

// 0x8003EA7C
// Initialises the 26-byte record slot for a new entry: bumps the count at key 0x3C, then writes
// the default values of the per-entry keys through the type's setter table.
void fn_8003EA7C(u8* arg0) {
    if (arg0 != NULL) {
        u8* tbl = gSgPassTypeFuncs + *(u8*)(arg0 + 0xC) * 4;
        s32 n = (*(TblGetFn*)(tbl + 0x30))(*(void**)(arg0 + 0x8), 0x3C);
        s32 base;
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), 0x3C, n + 1);
        base = n * 0x1A;
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x158, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x160, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x161, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x162, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x163, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x164, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x165, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x15C, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x169, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16A, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16B, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16C, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16D, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16E, 6);
    }
}
}

// 0x80044C58
extern "C" void fn_80044C58(u8* a3) {
    *(u8*)(a3 + 0x13C) = 0;
    *(s32*)(a3 + 0x144) = 0;
    *(u8*)(a3 + 0x13D) = 0;
    *(u8*)(a3 + 0x13E) = 0;
    *(u8*)(a3 + 0x13F) = 0;
    *(u8*)(a3 + 0x140) = 0;
    *(u8*)(a3 + 0x141) = 0;
}

// 0x8004FE38
u32 CreateEntityPartCallback(u32 a3, u32 a4) { return 0; }

extern "C" {
// 0x80050164
// Resets the widget record chain through the per-type dispatch table: bumps the entry counter
// (id 0x3C) and clears/initializes the fields of the new entry, unless the last entry already is
// the terminator pattern (7,0,6,7 -> nothing to do; 7,7,7,0 -> keep the counter).
// `arg0` is unused; `ctx` holds the object handle (+8) and its dispatch type (+0xC).
void fn_80050164(u8* arg0, u8* ctx) {
    void* obj = *(void**)(ctx + 8);
    u8 type = *(u8*)(ctx + 0xC);
    s32 n = (*(OverlayGetFn*)(gSgPassTypeFuncs + type * 4 + 0x30))(obj, 0x3C);
    if (n == 0) return;
    s32 base = (n - 1) * 0x1A;
    s32 a = (*(OverlayGetFn*)(gSgPassTypeFuncs + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16B);
    s32 b = (*(OverlayGetFn*)(gSgPassTypeFuncs + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16C);
    s32 c = (*(OverlayGetFn*)(gSgPassTypeFuncs + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16D);
    s32 d = (*(OverlayGetFn*)(gSgPassTypeFuncs + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16E);
#define SETF(id, v) (*(OverlaySetFn*)(gSgPassTypeFuncs + *(u8*)(ctx + 0xC) * 4 + 0x24))(*(void**)(ctx + 8), (id), (v))
    if (a == 7 && b == 0 && c == 6 && d == 7) return;
    if (!(a == 7 && b == 7 && c == 7 && d == 0)) {
        SETF(0x3C, n + 1);
        base = n * 0x1A;
        SETF(base + 0x158, 0);
        SETF(base + 0x160, 0);
        SETF(base + 0x161, 0);
        SETF(base + 0x162, 0xF);
        SETF(base + 0x163, 0xF);
        SETF(base + 0x164, 0xF);
        SETF(base + 0x165, 0);
    }
    SETF(base + 0x15C, 0x16);
    SETF(base + 0x169, 0);
    SETF(base + 0x16A, 0);
    SETF(base + 0x16B, 7);
    SETF(base + 0x16C, 0);
    SETF(base + 0x16D, 6);
    SETF(base + 0x16E, 7);
    SETF(0x13E, 1);
    SETF(0x13F, 0);
    SETF(0x140, 0);
    SETF(0x141, 0);
    SETF(0x142, F32Bits(lbl_805FD274));
#undef SETF
}
}

// 0x80050588
extern "C" s32 fn_80050588(void) {
    return 0;
}

// 0x80050590
extern "C" s32 fn_80050590(void) {
    return 0;
}

// 0x80050598
extern "C" s32 fn_80050598(void) {
    return 0;
}

// 0x800505A0
extern "C" s32 fn_800505A0(void) {
    return 0;
}

// 0x800505A8
extern "C" u8* fn_800505A8(u8* a3) {
    return a3 + 0x1C8;
}

// 0x800505B0
extern "C" void fn_800505B0(u8* a3) {
    *(u32*)(a3 + 0x15C) |= 0x400000u;
}

extern "C" {
// 0x800505C0
// Sets the record {a, b, a} from two constants.
void fn_800505C0(void) {
    f32 a = lbl_805FD270;
    f32 b = lbl_805FD274;
    *(f32*)(lbl_803C53C8 + 0x0) = a;
    *(f32*)(lbl_803C53C8 + 0x4) = b;
    *(f32*)(lbl_803C53C8 + 0x8) = a;
}
}

// 0x800505E0
extern "C" s32 fn_800505E0(u8* a3) {
    u8* t0 = a3 + -612;
    return (s32)(fn_8004E8CC(t0));
}

// 0x800505E8
extern "C" u8* Thunk_Limb_Delete(u8* a3, s32 a4) { return Limb_Delete(a3 - 0x264, a4); }  // lint:ok Limb_Delete is Limb_Delete in the asm

extern "C" {
// 0x801DB398
void fn_801DB398(u8* arg0, u32 arg1, u8* arg2) {
    u32 count = *(u32*)(arg0 + 0x4);
    u8* table = *(u8**)arg0;
    u8* hit = NULL;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(table + i * 0x2C) == arg1) {
            hit = table + i * 0x2C;
            break;
        }
    }
    if (hit != NULL && *(u8**)(hit + 0x4) != NULL) {
        s32 script = *(s32*)(hit + 0x14);
        if (script != -1) {
            ScriptFunc* e = &gScriptFuncs[script];
            ((void (*)(u8*, u8*, ScriptFunc*))e->fn)(arg2, hit, e);
        }
        NodePool_FreeItem(*(u8**)(hit + 0x4), arg2);
    }
}

// Replaces the array in arg0 with a copy of arg1's entries (0xC8 bytes each).
// 0x801EBFBC
void AttachedEffects_CopyFrom(u8* arg0, u8* arg1) {
    s32 n;

    if (*(s32*)(arg0 + 0) > 0) {
        *(s32*)(arg0 + 0) = 0;
        BufferFree(*(void**)(arg0 + 4));
        *(void**)(arg0 + 4) = NULL;
    }
    n = *(s32*)(arg1 + 0);
    *(s32*)(arg0 + 0) = n;
    *(void**)(arg0 + 4) = MemAllocDefault(n * 0xC8);
    memcpy(*(void**)(arg0 + 4), *(void**)(arg1 + 4), *(s32*)(arg0 + 0) * 0xC8);
}

// 0x8020EA20
// Returns entry arg1 (the second argument; the first is unused) of the pointer table at lbl_80388D70.
void* fn_8020EA20(s32 unused, s32 arg1) {
    return *(void**)(lbl_80388D70 + arg1 * 4);
}
}

// 0x8020EA84
extern "C" void XIBasePart_Construct(u8* a3) { *(void**)a3 = lbl_80388DB0; }

extern "C++" {
extern u32 kBossCameraAnims[];
}

extern "C" {
extern f32 lbl_803C4EE0[4];

extern f32 lbl_803C51B8[4];
}

extern "C" {
// 0x8003F858
u32 Battle_GetBossCameraAnim(void) {
    u32 result = 0;
    s32 i;

    if (gBattle == NULL) {
        return 0;
    }
    if (((u8*)&gIsBossFight)[0] != 0) {
        for (i = 0; i < 6; i++) {
            if ((s32)gScriptCtx[0x1C] == kBossLevels[i]) {
                result = kBossCameraAnims[i];
                break;
            }
        }
    }
    if (result == 0) {
        return 0x38EE8A9Cu;
    }
    return result;
}
}

// 0x8003F8DC
s32 GetCombatWinner(void) { return *(s32*)(gBattle + 0xA4C) != *(s32*)(gBattle + 0xA00); }

extern "C" {
// 0x8003F8FC
// Sets the vector at lbl_803C4EE0 to (c0, c1, c0).
void fn_8003F8FC(void) {
    lbl_803C4EE0[0] = lbl_805FD098;
    lbl_803C4EE0[1] = lbl_805FD0B4;
    lbl_803C4EE0[2] = lbl_805FD098;
}

// 0x80042BF8
// Sets the vector at lbl_803C51B8 to (c0, c1, c0).
void fn_80042BF8(void) {
    lbl_803C51B8[0] = lbl_805FD150;
    lbl_803C51B8[1] = lbl_805FD160;
    lbl_803C51B8[2] = lbl_805FD150;
}
}
