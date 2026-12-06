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
void* ScreenSetFindElement(void* set, u32 hash);                     // 0x80198F18

void* ScreenSetsCurrent(void* sets);                                 // 0x8018D1E4

void  UIPlayAnim(void* el, u32 anim);                                // 0x8019BE40

s32   fn_80048CB4(s32 side);                                         // 0x80048CB4

extern s32 lbl_805FB0B0[];           // 0x805FB0B0

extern const u32 lbl_805F8630[];     // 0x805F8630 (HUD element hashes)

extern const u32 lbl_80358A08[];     // 0x80358A08 (HUD animation hashes)
}

extern void* gScreenSets;            // 0x805FB654

static const u32 kHashHudScreen = 0x1B66AC94u;       // "UI_MSA_Combat_HUD"

extern "C" {
void*  EventPost(s32 id, void* sender);                              // 0x801F3918

void   fn_801F5714(s32 flags);                                       // 0x801F5714

void   fn_801F5814(s32 a);                                           // 0x801F5814

extern s32  lbl_803C4E28[];                // 0x803C4E28 (combat part zone-loaded flags)

extern s32  lbl_805FB038;                  // 0x805FB038 (number of combat part zones)
}

typedef s32  (*VGetIntFn)(void* obj);                 // vtable +0x34 / +0xBC

extern "C" {
void  BattleSetFighter(u8* b, s32 side, u8* f, u32 owner);                      // 0x80212E84

void* CharacterFind(s32 id);                                                    // 0x800E876C

void  FighterStatsSetOwner(u8* stats, void* owner);                                  // 0x80213F84

void  app_PlayMusic(u32 hash, f32 vol);

s32   fn_8003F8D4(void);                                                        // 0x8003F8D4

void  fn_80041874(u8* p);                                                       // 0x80041874

u8*   StepListener_Init(u8* p, s32 a2);                                               // 0x800418E0

void  BattleIntroOutro_Init(u8* p);                                                       // 0x80041AB4

u8* CombatOMatic_Init(u8* p);                                                     // 0x80042C38

void DebugCombatOMaticOptionsMenu(u8* p);                                                        // 0x80042E04

void* CombatOMatic_GetChargeCallback(void* a0, s32 idx, s32 kind);                                 // 0x80043910

void  fn_800445E4(u8* p);                                                       // 0x800445E4

u8*   fn_800445F4(u8* p, s32 del);                                              // 0x800445F4

void  fn_80044C58(u8* p);                                                       // 0x80044C58

u8*   fn_80044C7C(u8* p, s32 del);                                              // 0x80044C7C

void* CombatHudState_AddRef(void);                                                        // 0x80044F54

u8*   AttackSequence_Init(u8* p);                                                       // 0x800497F4

void  BattlePresenter_Init(u8* p);                                                       // 0x8004AC68

void  fn_801B4160(u8* p);                                                       // 0x801B4160

void* fn_801D40E0(s32 n);                                                       // 0x801D40E0

void  fn_8032F1E8(void* arr, void (*ctor)(void), void (*dtor)(void), s32 size, s32 count);  // 0x8032F1E8

extern u8  lbl_803C4298[];         // 0x803C4298

extern u8* lbl_803C51D8[];       // 0x803C51D8

extern u8  lbl_8047C7D8[];         // 0x8047C7D8

extern s32 gBattleSceneMode;           // 0x805F8538

extern s32 lbl_805FB028;           // 0x805FB028

extern void* gCombatOMatic;         // 0x805FB058

extern u8  lbl_805FB070[];         // 0x805FB070

extern u8* lbl_805FB964;           // 0x805FB964

extern s32 lbl_805FB970;           // 0x805FB970

extern s32 lbl_805FB974;           // 0x805FB974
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

u32   fn_8003F858(void);                                              // 0x8003F858

void  fn_8004504C(void);                                              // 0x8004504C

void  CombatHud_DisableBrokenLimbWidgets(void);                                              // 0x8004784C

void  fn_800E75E8(s32 a);                                             // 0x800E75E8

s32   fn_80147554(s32 button);                                        // 0x80147554

s32   fn_8016195C(void* p, s32 a, s32 b, void* c);                    // 0x8016195C

f32   fn_8018BE30(void* obj, f32 a);                                  // 0x8018BE30

extern u8 lbl_8040E5F0[];           // 0x8040E5F0 (frame effects object)

extern s32 lbl_805F8560;            // 0x805F8560

extern s32 lbl_805F8564;            // 0x805F8564

extern s32 lbl_805F8568;            // 0x805F8568

extern s32 lbl_805F856C;            // 0x805F856C

extern s32 lbl_805F8570;            // 0x805F8570

extern s32 lbl_805F8574;            // 0x805F8574

extern u8* gBattleScene;            // 0x805FB014 (battle camera object)

extern u8 lbl_805FB068;             // 0x805FB068

extern u8 gGame[];                  // 0x803B53A0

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

char* strcpy(char* d, const char* s);

extern const char lbl_805F8578[];       // 0x805F8578 (string)

extern const char lbl_80358778[];       // 0x80358778 (string)

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0

void  operator_delete(void* p);                                                 // 0x801D426C

u8*   fn_80041880(u8* p, s32 del);                                              // 0x80041880

void  CombatOMatic_Delete(u8* p, s32 del);                                              // 0x80042CC0

void  CombatHudState_Release(void);                                                        // 0x80044FA4

extern f32  lbl_805FD228;               // 0x805FD228

u8*   LimbStatusDestroy(u8* obj, s32 del);                // 0x802149AC

void  CameraSetMatrix(void* camera, const f32 mtx[3][4]);           // 0x801D6814

int   SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EF8

void  fn_80009840(u8* p);                                           // 0x80009840

void  fn_80121508(char* text, s32 x, s32 y, s32 a, s32 b, s32 c, f32 d, f32 e);  // 0x80121508 (signature from asm)

void  fn_8016F854(f32* out, u8* view, const f32* pos);              // 0x8016F854

extern s32   gScreenHeight;         // 0x805F938C

extern s32   gScreenWidth;          // 0x805F9388

extern u8    lbl_803C2A20[];        // 0x803C2A20

extern u8    lbl_8047C640[];        // 0x8047C640 (camera)

extern void* lbl_805FB5F8;          // 0x805FB5F8 (current camera)

extern const char lbl_805F853C[];   // 0x805F853C ("%d")

extern f32 lbl_805FD118;            // 0.0

extern f32 lbl_805FD120;            // 3.0

extern f32 lbl_805FD124;            // 15.0

extern f32 lbl_805FD128;            // 40.0

void* AbilityEffect(void* db, s32 ability);                      // 0x8021679C

u32   EffectEmitter(void* db, s32 effect, s32 limb);             // 0x800523B8

s32   RoundGetAttacker(void* round);                             // 0x80214F48

void* fn_8003F7DC(void);                                         // 0x8003F7DC (returns an id)

extern const u32 kAbilityEffects[];   // 0x80388258

extern char lbl_803C5358[];           // 0x803C5358 (debug text buffer)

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

extern const char lbl_80354800[];   // 0x80354800 "Not found"

extern const char lbl_8035480C[];   // 0x8035480C "NOT FOUND"

extern const char lbl_805F8200[];   // 0x805F8200 (empty string)

extern f32  lbl_805FB05C;           // 0x805FB05C

extern f32  lbl_805FB060;           // 0x805FB060

extern f32  lbl_805FB064;           // 0x805FB064

extern f32  lbl_805FD138;           // 0x805FD138

extern f32  lbl_805FD13C;           // 0x805FD13C
}

struct StringTable;

extern "C++" StringTable* gStringTable;   // 0x805FB910

extern "C++" StringTable* gStringTable2;  // 0x805FB90C

typedef void (*VFn2)(u8* obj, s32 a);                       // vtable slot: (obj, mask)

typedef u8* (*VFnPtr)(u8* obj);                             // vtable slot returning a pointer

extern "C" {
void BattleReset(u8* b);                                        // 0x80025AE4 (battle_core)

u32 PadGetButtons(s32 chan);                                    // 0x801B9B40

void fn_8003D7A8(void);                                         // 0x8003D7A8

void* fn_8003E39C(void);                                        // 0x8003E39C

void fn_8004183C(void);                                         // 0x8004183C

u8* fn_8004EDD0(u8* obj, s32 flag, s32 a2);                     // 0x8004EDD0

extern s32 lbl_805F8580;            // 0x805F8580

extern s32 lbl_805F8584;            // 0x805F8584

extern u8 lbl_805FB1C0;             // 0x805FB1C0

extern u8 lbl_805FB1C1;             // 0x805FB1C1

extern u8* lbl_805FBBE0;            // 0x805FBBE0 (save block pointer)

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
// Script callback: true when every combat part zone slot (lbl_805FB038 of them) is loaded.
u32 /*0x06*/ CombatPartZonesAreLoaded(void) {
    for (s32 i = 0; i < lbl_805FB038; i++) {
        if (lbl_803C4E28[i] == 0) return 0;
    }
    return 1;
}

// 0x80040824
// Battle scene constructor: two element arrays, then the camera/target slot tables cleared.
u8* BattleScene_Init(u8* arg0) {
    fn_8032F1E8(arg0, (void (*)(void))fn_80044C58, (void (*)(void))fn_80044C7C, 0x148, 2);
    fn_8032F1E8(arg0 + 0x290, (void (*)(void))fn_800445E4, (void (*)(void))fn_800445F4, 0xBC, 2);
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
            fn_80041880(*(u8**)(arg0 + 0x408), 1);
            *(void**)(arg0 + 0x408) = NULL;
        }
        if (gCombatOMatic != NULL) {
            CombatOMatic_Delete((u8*)gCombatOMatic, 1);
            gCombatOMatic = NULL;
        }
        CombatHudState_Release();
        *(s32*)(arg0 + 0x4D4) = 0;
        __destroy_arr(arg0 + 0x290, (void (*)(void*, s32))fn_800445F4, 0xBC, 2);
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
    *(s32*)(gBattle + 0xAD0) = lbl_805FB028;
    BattleSetFighter(gBattle, 0, arg1, 0);
    BattleSetFighter(gBattle, 1, arg2, 0);

    u8* n = (u8*)fn_801D40E0(0x10);
    if (n != NULL) n = StepListener_Init(n, 1);
    BattleAddListener(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)fn_801D40E0(0x24);
    if (n != NULL) BattleIntroOutro_Init(n);
    BattleSetIntroOutro(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)fn_801D40E0(0x48);
    if (n != NULL) n = AttackSequence_Init(n);
    BattleAddListener(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)fn_801D40E0(0x18);
    if (n != NULL) BattlePresenter_Init(n);
    BattleSetPresenter(gBattle, (s32)(intptr_t)n);  // lint:ok 32-bit slot, same truncation as the old u8* argument

    n = (u8*)fn_801D40E0(1);
    if (n != NULL) fn_80041874(n);
    *(u8**)(arg0 + 0x408) = n;

    n = (u8*)fn_801D40E0(0x264);
    if (n != NULL) CombatOMatic_Init(n);
    gCombatOMatic = n;
    DebugCombatOMaticOptionsMenu(n);  // r3 = the new 0x264 object

    for (s32 i = 0; i < 2; i++) {
        FighterStatsSetOwner(((u8**)(gBattle + 0xA00))[i] + 0x20,
                             lbl_805FB070[i] == 0 ? lbl_803C51D8[i * 2] : lbl_803C51D8[i * 2 + 1]);
        ((void**)(gBattle + 0xA54))[i] = NULL;
        ((void**)(gBattle + 0xA54))[i] = CombatOMatic_GetChargeCallback(gCombatOMatic, i, lbl_805FB070[i] != 0);
    }

    u8* ch = (u8*)CharacterFind(0x01AE9B07);
    *(u8**)(arg0 + 0x4D4) = ch;
    *(u32*)(ch + 0x15C) |= 0x400000;
    fn_801B4160(lbl_8047C7D8);

    u8* f0 = ((u8**)(gBattle + 0xA00))[0];
    ((void**)(gBattle + 0xA54))[0] = NULL;
    if (lbl_803C4298[0x1C] == 1) {
        FighterStatsSetOwner(f0 + 0x20, lbl_803C51D8[1]);
        ((void**)(gBattle + 0xA54))[0] = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 1);
    } else {
        FighterStatsSetOwner(f0 + 0x20, lbl_803C51D8[4]);
        ((void**)(gBattle + 0xA54))[0] = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 0);
    }

    u8* f1 = ((u8**)(gBattle + 0xA00))[1];
    ((void**)(gBattle + 0xA54))[1] = NULL;
    BOOL alt = FALSE;
    if (lbl_805FB970 != 0 && lbl_805FB974 != 0 && lbl_805FB964 != NULL &&
        (*(VGetIntFn*)(*(u8**)lbl_805FB964 + 0x34))(lbl_805FB964) != 0) {
        alt = TRUE;
    }
    if (alt) {
        FighterStatsSetOwner(f1 + 0x20, lbl_803C51D8[5]);
        ((void**)(gBattle + 0xA54))[1] = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 2);
    } else {
        FighterStatsSetOwner(f1 + 0x20, lbl_803C51D8[3]);
        ((void**)(gBattle + 0xA54))[1] = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 1);
    }

    *(void**)(arg0 + 0x4F0) = CombatHudState_AddRef();
    if (lbl_803C4298[0x1C] == 0x1D) BattleScene_NextMode(arg0);
    if (fn_8003F8D4() != 0) {
        app_PlayMusic(0x06BE5C73u, 1.0f);
    } else {
        app_PlayMusic(0x98A15A88u, 1.0f);
    }
}

// 0x80040E4C
// Per-frame HUD update: fires BattleScene_NextMode for the special level states, then calls the HUD
// update for the current HUD mode (8 or 7), then the common update.
void BattleScene_Update(u8* arg0, f32 farg0) {
    u8* g = lbl_803C4298;

    if ((*(u8*)(g + 0x1C) == 0x1D || *(u8*)(g + 0x1C) == 0x36) &&
        fn_80147554(*(s32*)(g + 0x38) * 0x10 + 0x108D) != 0) {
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
                fn_801B4160(lbl_8047C7D8);
                FighterStatsSetOwner(*(u8**)(gBattle + 0xA00) + 0x20, lbl_803C51D8[4]);
                *(void**)(gBattle + 0xA54) = CombatOMatic_GetChargeCallback(gCombatOMatic, 0, 0);
                FighterStatsSetOwner(*(u8**)(gBattle + 0xA04) + 0x20, lbl_803C51D8[3]);
                *(void**)(gBattle + 0xA58) = CombatOMatic_GetChargeCallback(gCombatOMatic, 1, 1);
            }
            return;
        }
        bit <<= 1;
    }
    gBattleSceneMode = 7;
    FighterStatsSetOwner(*(u8**)(gBattle + 0xA00) + 0x20, lbl_803C51D8[0]);
    FighterStatsSetOwner(*(u8**)(gBattle + 0xA04) + 0x20, lbl_803C51D8[2]);
    for (s32 i = 0; i < 2; i++) {
        *(u8**)(gBattle + 0xA54 + i * 4) = NULL;
        *(void**)(gBattle + 0xA54 + i * 4) = CombatOMatic_GetChargeCallback(gCombatOMatic, i, 0);
    }
}

// 0x800410AC
// Draws the floating score numbers: 2 groups x 5 slots, each with a timer (+0x4AC) and a value
// (+0x484); shown at the projected screen position, rising as the timer (3..0) runs down.
void BattleScene_DrawFloatingNumbers(u8* arg0, f32 farg0) {
    u8 savedFlag = lbl_803C2A20[0x820];
    lbl_803C2A20[0x820] = 1;
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 5; j++) {
            f32 timer = *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC);
            if (timer > lbl_805FD118) {
                f32 rise = lbl_805FD120 - timer;
                f32 mtx[12];
                u8* obj = *(u8**)(lbl_803C4298 + 4);
                typedef void* (*MtxFn)(void*, f32*);
                (*(MtxFn*)(*(u8**)obj + 0x38))(obj, mtx);
                CameraSetMatrix(lbl_8047C640, (const f32(*)[4])mtx);
                fn_80009840(lbl_803C4298);
                f32 pos[3];                         // fn_8016F854 writes three ratios
                fn_8016F854(pos, (u8*)lbl_805FB5F8, (const f32*)(arg0 + i * 0x3C + j * 0xC + 0x40C));
                s32 sx = (s32)((f32)gScreenWidth * pos[0]);
                s32 sy = (s32)((f32)gScreenHeight * pos[1]) - (s32)(lbl_805FD124 * rise);
                char buf[64];
                SysSprintf(buf, lbl_805F853C, *(s32*)(arg0 + i * 0x14 + j * 4 + 0x484));
                fn_80121508(buf, sx, sy, -1, 1, 0, lbl_805FD128, lbl_805FD118);
                *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC) = *(f32*)(arg0 + i * 0x14 + j * 4 + 0x4AC) - farg0;
            }
        }
    }
    lbl_803C2A20[0x820] = savedFlag;
}

// 0x800412DC
// Battle debug overlay: for both fighters prints the chosen action, energy / stat numbers and
// for each of the five part slots the part name with tier, defIndex / defect and a damage value;
// then three timers (round, total combat, total animation, last combat).
void BattleScene_DrawDebugStatus(u8* arg0, f32 dt) {
    char buf[0x100];
    u8 saved = lbl_803C2A20[0x820];
    lbl_803C2A20[0x820] = 1;

    SysSprintf(buf, "ROUND: %d", *(s32*)(gBattle + 0xA10));
    fn_80121508(buf, 0x140, 0x32, (s32)0xFF00FFFF, 1, 0, lbl_805FD138, lbl_805FD118);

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
        fn_80121508(buf, 0x12C, yRow + 0x64, -1, 1, 0, lbl_805FD13C, lbl_805FD118);

        u8* torso = *(u8**)*(u8**)(FighterFromStats(stats) + 0x10);
        s32 energy = PartGetBattleEnergy((const PartInstance*)torso, (u8**)FighterFromStats(stats));
        SysSprintf(buf, "%d / %d", FighterStatsGet(stats, 3), energy);
        fn_80121508(buf, xCol + 0xB9, 0x3C, -1, 1, 1, lbl_805FD128, lbl_805FD118);
        SysSprintf(buf, "%d", FighterStatsGet(stats, 1));
        fn_80121508(buf, xCol + 0x87, 0x3C, -1, 1, 1, lbl_805FD128, lbl_805FD118);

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
                    name = lbl_80354800;
                } else if ((tid & 0x80000000) && gStringTable2 != NULL) {
                    u8* t2 = (u8*)gStringTable2;
                    u8* arr = *(u8**)t2;
                    if (arr != NULL && (u32)(tid & 0x7FFFFFFF) < *(u32*)(t2 + 0xC)) {
                        name = *(const char**)(arr + ((u32)tid << 2));
                    } else if ((u32)((tid & 0x7FFFFFFF) + 0x10000) == 0xFFFF) {
                        name = lbl_8035480C;
                    } else {
                        name = lbl_805F8200;
                    }
                } else {
                    u8* t1 = (u8*)gStringTable;
                    u8* arr = *(u8**)t1;
                    if (arr != NULL && (u32)tid < *(u32*)(t1 + 0xC)) {
                        name = *(const char**)(arr + ((u32)tid << 2));
                    } else if ((u32)(tid + 0x10000) == 0xFFFF) {
                        name = lbl_8035480C;
                    } else {
                        name = lbl_805F8200;
                    }
                }
                SysSprintf(buf, "%s (%d)", name, (s32)PartGetTier((const PartInstance*)inst));
                fn_80121508(buf, xBlk + 0x78, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
                u8* cur = *gp;
                SysSprintf(buf, "%d / %d", *(s32*)cur, *(s32*)(cur + 4));
                fn_80121508(buf, xBlk + 0xC8, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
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
            fn_80121508(buf, xBlk + 0xF0, yPart + 0x118, -1, 1, 1, lbl_805FD13C, lbl_805FD118);
        }
    }

    lbl_805FB05C = lbl_805FB05C + dt;
    SysSprintf(buf, "Total combat time: %.0f", (f64)lbl_805FB05C);
    fn_80121508(buf, 0x1A4, 0x64, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);
    SysSprintf(buf, "Total animation time: %.0f", (f64)lbl_805FB060);
    fn_80121508(buf, 0x1A4, 0x78, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);
    SysSprintf(buf, "Last combat time: %.0f", (f64)lbl_805FB064);
    fn_80121508(buf, 0x1A4, 0x8C, (s32)0xFF00FFFF, 1, 0, lbl_805FD13C, lbl_805FD118);

    lbl_803C2A20[0x820] = saved;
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
    lbl_805FB068 = 0;

    if (UIScreen_Is_Pushed(0x3AB51700u) != 0 &&
        fn_80147554(*(s32*)(lbl_803C4298 + 0x38) * 16 + 0x1089) != 0) {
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

        u32 camAnim = fn_8003F858();
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, camAnim);
        fn_8004504C();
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
        u8* hud = *(u8**)(lbl_803C4298 + 4);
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
        fn_8016195C(lbl_8040E5F0, 3, 0, NULL);
        fn_8004504C();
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
        fn_8016195C(lbl_8040E5F0, 3, 0, NULL);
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
        u32 camAnim = fn_8003F858();
        u8* cam = *(u8**)(c + 0x1C);
        (*(ObjVFnU*)(*(u8**)cam + 0x84))(cam, camAnim);
        f32 shake[3];
        shake[0] = 3.0f;
        shake[1] = 0.02f;
        shake[2] = 0.2f;
        fn_8016195C(lbl_8040E5F0, 3, 0, shake);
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
    if (lbl_803C4298[0x1C] == 0x1D) {
        if (PadGetButtons(*(s32*)(lbl_803C4298 + 0x38)) != 0) {
            *(f32*)(arg0 + 0x4) = lbl_805FD150;
            fn_8004183C();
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
                fn_8004EDD0(subject, 0, 0);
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
            if (fn_8003F8D4() != 0 && fighterB == *(u8**)(gBattle + 0xA04)) {
                FighterPlayReaction(arg0, &lbl_805F8580, 0x24, fighterB, 0);
            } else {
                lbl_805FB1C1 = 0;
                FighterPlayReaction(arg0, &lbl_805F8584, 0x34, fighterB, 0);
            }
            lbl_805FB1C0 = (fighterB != *(u8**)(gBattle + 0xA00));
            if (fighterB == fighterA) {
                PlaySound(0xA71D3E8Eu, 0, 0, 0, 0, 0);
            }
            *(f32*)(arg0 + 0x4) = lbl_805FD150;
        }
        return 0;
    }
    arg0[0x8] = (fighterB == *(u8**)(gBattle + 0xA00));
    u8 final = gBattle[0xA5C];
    if (fn_8003E39C() != NULL) {
        fn_8003E39C();
        fn_8003D7A8();
    }
    if (arg0[0x8] != 0) {
        *(s32*)(lbl_805FBBE0 + 0x138) = (final == 0) ? 0 : 3;
    } else {
        *(s32*)(lbl_805FBBE0 + 0x138) = (final == 0) ? 1 : 2;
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
    void* el = ScreenSetFindElement(set, lbl_805F8630[side]);
    if (el != NULL && on != lbl_805FB0B0[side] && (on == 1 || fn_80048CB4(side) != 0)) {
        lbl_805FB0B0[side] = on;
        UIPlayAnim(el, lbl_80358A08[side * 2 + on]);
    }
}

// 0x8004AD24
// Attack start: sets the camera animation (boss or normal), records the attacker and, for each
// of the two fighters, looks up the chosen action/limb, flags which side reacts and spawns the
// ability particle effect on the limb. Most of the body is debug text output (SysSprintf).
void BattlePresenter_BeginRound(u8* arg0, s32* arg1) {
    SysSprintf(lbl_803C5358, lbl_80358C68);
    *(f32*)(arg0 + 0x8) = lbl_805FD22C;
    if (fn_8003F8D4() != 0) {
        PlayBossCameraAnimation((u32)(uintptr_t)fn_8003F7DC());  // lint:ok id, not a pointer
    } else {
        PlayCameraAnimation((u32)(uintptr_t)fn_8003F7DC());  // lint:ok id, not a pointer
    }
    *(s32*)(arg0 + 0x10) = RoundGetAttacker(arg1);
    *(u8*)(arg0 + 0x14) = 1;
    if (*arg1 != 6) {
        for (s32 i = 0; i < 2; i++) {
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x10);
            u8* fighter = ((u8**)(gBattle + 0xA00))[i];
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x20, fighter);
            u8* choiceSrc = fighter + 0x20;
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x38, choiceSrc);
            s32 choice[3];
            FighterStatsGetChoice((u8*)choice, choiceSrc);
            s32 limbIdx = choice[2];
            ChoiceDestroy(choice, -1);
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x38, choiceSrc);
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
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x50);
            if (*(u8*)(arg0 + i + 0x4) == 0) continue;
            if (*(f32*)(arg0 + 0x8) < lbl_805FD230) *(f32*)(arg0 + 0x8) = lbl_805FD230;
            if (ability == -1 || ability >= 0x10) continue;
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x60);
            u8* rec = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x3610) + ability * 0x24;
            s32 effect = *(s32*)(rec + 0x10);
            if (effect == -1 || effect >= 0x2A9) continue;
            s32 effectId = *(s32*)((u8*)AbilityEffect(gGameDb, ability) + 0xC);
            s32 limbSlot = *(s32*)((u8*)AbilityEffect(gGameDb, ability) + 0x8);
            u32 emitter = EffectEmitter(gGameDb, effectId, limbSlot);
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0x70);
            u8* fx = ((u8**)((u8**)(gBattle + 0xA00))[i])[limbSlot];
            if (fx != NULL) {
                u8* target = *(u8**)(fx + 0x20);
                if (target != NULL) target -= 0x264;
                PlayAttachedParticleEffectAtEmitter(target, kAbilityEffects[effect], emitter);
            }
        }
    }
    *(f32*)(arg0 + 0xC) = lbl_805FD228;
    SysSprintf(lbl_803C5358, lbl_805F8698);
}

// 0x8004B0E4
// End-of-battle-turn ability cleanup for both sides: removes the per-limb ability particle
// effects, and when a limb's counter is positive (and no turn lock) notes ability 7 and
// plays its effect.
void BattlePresenter_EndRound(u8* arg0, s32* arg1) {
    SysSprintf(lbl_803C5358, lbl_80358C68 + 0x80);
    *(u8*)(arg0 + 0x14) = 0;
    for (s32 side = 0; side < 2; side++) {
        s32 noted = 0;
        s32* cnt = arg1 + side * 5;
        void* round = 0;
        for (s32 limb = 0; limb < 5; limb++) {
            round = *(void**)(gBattle + 0xA0C);
            u8* obj = (*(u8***)(gBattle + 0xA00 + side * 4))[limb];
            if (obj != 0) {
                SysSprintf(lbl_803C5358, lbl_80358C68 + 0x8C);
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
                SysSprintf(lbl_803C5358, lbl_80358C68 + 0x98);
                noted = 1;
                RoundNoteAbility(round, side, limb, 7);
                BattleHudSetTurn(side, 0);
                if (*(f32*)(arg0 + 0x8) < 1.0f) *(f32*)(arg0 + 0x8) = 1.0f;
            }
        }
        if (noted != 0) {
            SysSprintf(lbl_803C5358, lbl_80358C68 + 0xA4);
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
    fn_8004504C();
    *(u8*)(arg0 + 0x6) = 0;
    SysSprintf(lbl_803C5358, lbl_805F8698);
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
// Cancels the current battle: fn_801F5714(1), posts event 0x4E, then fn_801F5814(1).
void CancelBattle(void) {
    fn_801F5714(1);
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
