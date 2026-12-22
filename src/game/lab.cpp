#include "types.h"
#include "engine/math.h"
#include "game/part.h"
#include <math.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include "game/node_ref.h"
#include "revolution.h"
#include "engine/rend.h"
#include "game/fp_convert.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/view.h"
#include "game/character.h"
#include "game/clip_ring.h"
#include "game/script_callbacks.h"
#include "engine/engine.h"
#include <stdlib.h>
#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void EulerToQuat(Quat* out, const Vec3* euler);                  // 0x80145B00

void fn_80146180(void* quat, const Vec3* axis, f32 angle);       // 0x80146180 (rotate quat about axis)

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);             // 0x800690D4 (base ctor)

void GrowJuice_SendEventOnce(void*, u32);  // 0x800A7D88 (send event hash to obj)

void Prop_Update(u8* p, f32 delta);                              // 0x8006AADC (base update)

void fn_801B7020(u8* p);                                         // 0x801B7020

extern u8 gEntityGrowJuiceWeaponBaseVtable[];                                        // 0x8035DE40 (vtable)

typedef void (*UpdateFn)(u8*, f32);

extern u8* gLabBooksSections;                // 0x805FB248 (lab books section table pointer)

extern u8* gSaveSystem;                 // 0x805FBBE0 (save block pointer)

void IngredientsBook_SetCurrentScience(u8* p, s32 val);         // 0x80118ED4

void PartsBook_SetCurrentScience(u8* p, s32 a);           // 0x8011BAB8

void RecipesBook_SetCurrentScience(u8* obj, s32 hash);      // 0x801208F8

void IngredientSelection_ClearPicks(void);                   // 0x80119AE0 (tail calls IngredientSelection_Refresh)

s32  RecipesBook_GetSelectedRecipeIndex(u8* p);                  // 0x80120504

u32  RecipesBook_GetSelectedTier(u8* p);                  // 0x801203C0

BOOL SavePartTierOwned(u8* s, u32 part, s32 tier);  // 0x802241F0

// StringHash constants (CRC-32 of the upper-cased name, see tools/hashes.py).
static const u32 kHashIngredients = 0xC66383A7u;  // "ingredients"

static const u32 kHashParts       = 0x9E14654Eu;  // "parts"

static const u32 kHashRecipes     = 0x9C2C1CAFu;  // "recipes"

static const u32 kHashBadges      = 0x880E941Cu;  // "badges"

static const u32 kHashStatsExperiment = 0xE94C961Du;  // queried on the +8 section (name unknown)

typedef u8* (*HashMethod)(u8* self, u32 hash);

typedef void (*FloatMethod)(u8* self, f32 v);

void IngredientsBook_SelectIngredient(u8* p, s32 a, s32 b);    // 0x80118E88

void   ReactorLeak_SetLeakEffect(u8* obj, s32 mode);                  // 0x800980C8 (returns callee's r3; leaf decl says void)

s32    Experiment_GetGrade(void* ray);                         // 0x80070458

extern f32  lbl_803471A0[];                             // 0x803471A0 (f32 table)
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
u32  RandomU32(void);                                                 // 0x80143460

void ScopedLockCtor(ScopedLock* l);                                   // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                        // 0x801F53B0

void Quat_GetMatrixAxis(f32* out, u8* quat);

void fn_801458B0(f32* quat, f32* a, f32* b);

void fn_8008C104(Quat* out, u8* obj);                                 // 0x8008C104 (copies the quat at +0x26C to out)

void fn_8008C128(Vec3* out, u8* obj);                                 // 0x8008C128 (copies the node position to out)

extern f32 lbl_80346870[];          // 0x80346870

extern f32 lbl_80346884[];          // 0x80346884
}

typedef void (*VFn)(u8*, s32);

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

extern "C++" void* gEventMgr;            // 0x805FB6C8

u32   StringHash(const char* s);                                      // 0x801EB704

u8*   fn_801DA788(u8* a3, s32 i);                                     // 0x801DA788

extern f32 lbl_80347020[];        // 0x80347020

extern f32 lbl_80347030[];        // 0x80347030

extern s32 lbl_80347170[];        // 0x80347170

extern u8  gSgPassTypeFuncs[];        // 0x80348F38 (shader/object dispatch table)

extern f32 lbl_803C6AC0[];        // 0x803C6AC0 (function-local static colour A)

extern f32 lbl_803C6AD0[];        // 0x803C6AD0 (function-local static colour B)

extern u8  lbl_805FB148;          // 0x805FB148 (init guard for lbl_803C6AC0)

extern u8  lbl_805FB149;          // 0x805FB149 (init guard for lbl_803C6AD0)
}

typedef u8*  (*GetObjFn)(u8* self);

typedef u32  (*GetBitsFn)(void* self, s32 idx, u8* entry);

extern "C" {
void*  ScreenSetFindElement(void* set, u32 hash);      // 0x80198F18

void*  ScreenSetsCurrent(void* sets);                  // 0x8018D1E4

int    SysSprintf(char* buf, const char* fmt, ...);

void*  TextureLoadShared(const char* name);                  // 0x80109330

void   section_Construct(u8* p);                             // 0x80116BE8

void   book_Init(u8* p);                             // 0x80116CA8

void   fn_80116EF0(u8* p, s32 a);                      // 0x80116EF0

ScriptValue fn_801A1208(u8* el);                       // 0x801A1208

extern u8 gIngredientsVtable[];            // 0x8036D0C8 (vtable)

extern const char* gStrIngredientIconDir;     // 0x805F8F10 ("ui/msa_ingredients/")

extern "C++" void* gScreenSets;      // 0x805FB654
}

extern u8* gRobotDoorTable[3];

extern f32 lbl_805FDB00;

extern "C" {
void operator_delete(void* p);
}

// Hashes of the 0x8008D6BC state-selector switch.
static const u32 kHashCastleGoodBallA   = 0x67B779E5u;  // "castle_good_ballA"

static const u32 kHashCastleFireBallA   = 0xBAA6441Fu;  // "castle_fire_ballA"

static const u32 kHashCastleWaterBallA  = 0x8F25BB8Au;  // "castle_water_ballA"

static const u32 kHashCastleEarthSymbol = 0xB57069FEu;  // "castle_earth_symbolA"

static const u32 kHashCastleAirSymbol   = 0xA65DCF50u;  // "castle_air_symbolA"

static const u32 kHashCastleBadSymbol   = 0xF3B2D25Eu;  // "castle_bad_symbolA"

struct StringTable;

extern "C++" StringTable* gStringTable;       // 0x805FB910

extern "C" {
u8* SharedTexture_FindOrRegister(char*, s32);  // 0x801094F4

extern void* gStringTable2;                 // 0x805FB90C

extern const char gStrNotFound[];            // 0x80354800

extern const char gStrNotFoundUpper[];            // 0x8035480C

extern const char lbl_8036D060[];            // 0x8036D060 (format strings)

extern const char lbl_805F8F14[];            // 0x805F8F14 ("%d")

extern const char gEmptyString[];            // 0x805F8200 (empty string)

void  LimbRelease(u8* p);                                   // 0x8003DCE0

void  CharacterSetLimb(u8* p, s32 idx, u8* elem);              // 0x8004C718

void  CharacterSetMonster(u8* c, u8* monster);                      // 0x8004D760

void* CharacterBuildFighter(void* c, s32 a, s32 b);                   // 0x8004DAF8

void  CharacterResolveLimbHandle(u8* p, s32 idx);                          // 0x8004DCEC

s32   fn_8004E300(void* a, s32 b);                          // 0x8004E300

u8*   Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);               // 0x8004EDD0

void* LimbCreateSlot(u8* id, u8* part);                    // 0x8004FFB4

s32   UIEntity_SwapEntity(void* obj, void* data);                   // 0x801A3010

void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

void  WorldPreUpdate(void* world);                          // 0x80130418

extern u8   gWorldState[];       // 0x803E6D00

extern s32  gCombatPartZoneLoaded[];      // 0x803C4E28 (combat part zone-loaded flags)

extern u8*  gTroublescopeState;        // 0x805FAF80 (Troublescope state)

extern s32  gCombatPartZonesRequested;        // 0x805FB034 (number of combat part zones)

extern s32  gCombatPartZonesExpected;        // 0x805FB038

extern const f32 lbl_80346020[]; // 0x80346020 (Vec3 offset)
}


// UI element virtual (table pointer at +0x138, slot +0x2C): notify the element of an event.
typedef void (*UIElemNotifyFn)(void*, s32);

extern "C" {
u32      Crc32CaseFolded(const char* s);                         // 0x80143A5C


void* MemAllocSmall(u32 size);                                    // 0x801D41CC

s32 rand(void);

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void Vec2Array_Init(u8* p);                                          // 0x8003107C

void Vec2Array_Delete(u8* p, s32 del);                                 // 0x80031090

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

u8* AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                   // 0x801F8110

void fn_801F8F34(u8* p, f32 v);                                   // 0x801F8F34

void fn_801F8FA0(u8* p, f32 v);                                   // 0x801F8FA0

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028
}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C (defined in world_alloc.cpp)

extern "C" {
extern u8 gScriptCtx[];            // level info block

extern u8 gGraveDiggingVtable[];            // vtables

extern s32 gChallengeMusicHash;

extern u8* gDiggingChallenge;
}

typedef u8*  (*VGetPtrFn)(void* obj);                 // vtable +0x10

typedef void (*VCallIntFn)(void* obj, s32 a);         // vtable +0x14 / +0x18

typedef s32  (*VGetIntFn)(void* obj);                 // vtable +0x34 / +0xBC

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);               // 0x80145EE8

void  QuatFromMtx(Quat* out, const f32 m[12]);                                  // 0x801456E4

s32   Skeleton_FindBoneByHash(u8* p, s32 key);                                              // 0x8018BDE0

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                             // 0x801EC880

extern f32 lbl_80346FC0[];         // 0x80346FC0 (float table)

extern f32 lbl_80347190[];         // 0x80347190

void    UIElement_PlayUIAnim(u32 element, u32 anim);

void    TextureRelease(void* tex);

s32     AnimSetFindClip(void* set, s32 anim);

u8*     AnimSetGetClip(void* set, s32 index);

extern f32  lbl_805FDB08;       // 0x805FDB08 (float constant)

extern u8*  gRobotTable[3];    // 0x803C6A70 (robot table)

extern u8*  gSmasherTable[3];    // 0x803C6A88 (smasher table)

void CharacterSetInCombat(Character* c, BOOL on);  // 0x8004D2B8

typedef void (*VCall213)(u8* self, s32 arg);

u8*  fn_8006FBDC(void);

void GrowJuice_KnockAim(void* p, s32 flag);            // 0x800AA5A0

void GrowJuice_DamageHeart(u8* a3);                       // 0x800AA684

void GrowJuiceProjectile_ReleaseTrails(void* p);                      // 0x800ABA44

void AttachedEffects_Start(u8* p, u32 a, u32 b);

extern u8*  gTentacleBerserk;                       // 0x805FB170 (tentacle in berserk state)

extern f32  gTentacleBerserkValue;                       // 0x805FB174 (float, tentacle berserk value)

extern f32  lbl_805FDF98;                       // 0x805FDF98

extern f32  lbl_805FDF9C;                       // 0x805FDF9C

extern f32  lbl_805FDFBC;                       // 0x805FDFBC

extern f32  lbl_805FDFC0;                       // 0x805FDFC0

extern f32  lbl_805FDFC4;                       // 0x805FDFC4

extern f32  lbl_805FE038;                       // 0x805FE038

extern f32  lbl_805FE03C;                       // 0x805FE03C

extern f32  lbl_80346C60[];                     // 0x80346C60 (float table, Experiment_GetGrade-indexed)

extern s32  lbl_80346C90[];                     // 0x80346C90 (s32 table, Experiment_GetGrade-indexed)

extern s32  lbl_80346CA0[];                     // 0x80346CA0 (s32 table, Experiment_GetGrade-indexed)

f64    fn_8033F1F4(f64 x);                                  // 0x8033F1F4 (arc-cosine-like, f64 in/out)

void   fn_8014474C(u8* src, f32* out);                      // 0x8014474C (writes 4 floats to out)

f32    fn_8018BE30(void* obj, f32 a);                       // 0x8018BE30

BOOL   Entity_Detach(void* unused, u8* obj);                  // 0x801B50B0

extern u32 lbl_80346C80[];             // 0x80346C80 (weights indexed by Experiment_GetGrade result)

extern f32 lbl_805FDB28;                                          // 0.0f

extern f32 lbl_805FDB38;                                          // -1.0f

extern f32 lbl_805FDB40;                                          // 0.25f

extern f32 lbl_805FDB64;                                          // 1.0f

extern f32 lbl_805FDB84;                                          // 2/pi

extern f32 lbl_805FDB94;                                          // 0.75f

extern f32 lbl_805FDB98;                                          // 1.25f

extern f32 lbl_805FDB9C;                                          // 1.75f

void    AttachedEffects_RemoveById(u8* p, s32 idx, u32 a, s32 immediate);

extern f32        lbl_80346C70[];
}

typedef u8* (*GetFn)(u8* obj);   // vtable +0x10 of a world object

extern "C" {
u8*   fn_8018C39C(u8* p, s32 idx);                               // 0x8018C39C

s32   Entity_AttachToBone(u8* obj, u8* target, u32 hash, f32* vec, u8 flag);  // 0x801B5338
}

#define MARK_DIRTY(a)                                           \
    do {                                                        \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x8000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x4000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
    } while (0)

extern "C" {
f64  floor(f64 x);                                    // 0x8033ED6C (floor)

// Tables at 0x803468D8 / 0x803467F8 / 0x8034685C / 0x80346848 / 0x80346834 / 0x80346958.
static const f32 kTbl803468D8[4] = { 3.0f, 2.0f, 2.0f, 1.0f };

static const f32 kTbl803467F8[5] = { 0.5f, 4.0f, 1.0f, 1.0f, 1.0f };

static const f32 kTbl8034685C[5] = { 0.25f, 0.25f, 0.25f, 0.25f, 0.25f };

static const f32 kTbl80346848[5] = { 0.5f, 1.0f, 1.0f, 1.5f, 1.5f };

static const f32 kTbl80346834[5] = { 0.2f, 1.0f, 0.5f, 1.0f, 1.0f };

static const f32 kTbl80346958[4] = { 15.0f, 5.0f, 7.5f, 8.5f };

s32 MonsterGetName(u8* m, char* out, s32 size);                     // 0x8021C968

BOOL     MonsterHasPart(u8* m, const PartInstance* p);

u8*      PartFindOwner(PartInstance* p);

s32      PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster);

u32       fn_8021EE94(u8* p);                                             // 0x8021EE94

extern char  gMonsterNameBuffer[];   // 0x803C7120 (monster name buffer)

u8*   PhysicsBody_FindShapeByKey(u8* p, u32 key);                                         // 0x801B161C

u8*   ChildNodes_FindByHash(u8* p, u32 key);                                         // 0x801B1724

extern const f32 lbl_80346A28[];     // 0x80346A28

extern const f32 lbl_80346A38[];     // 0x80346A38
}

static const u32 kHashBAse  = 0xF62113D5u;  // "BAse"

static const u32 kHashHead  = 0x91661B28u;  // "head"

static const u32 kHashNode1 = 0x49D5C738u;  // "node1"

extern "C" {
s32    PartActionStat0(PartInstance* p, u32 actionKey);                  // 0x8021DBE8

s32    PartActionStat1(PartInstance* p, u32 actionKey);                  // 0x8021DE10
}

// Virtual call through a vtable slot: (*(Fn*)(*(u8**)obj + OFF))(obj, ...)
typedef void (*FnVoidObjU32)(void*, u32);

extern "C" {
extern "C" s32 PortPartRows(void);   // PC port: 186, more with mod parts (port_modpatch.cpp)

void TargetListInit(void* t);                                                                 // 0x802161DC

void TargetListDecode(void* t, const u32* mask, s32 side);                                    // 0x80216240

void* TargetListDestroy(void* t, s32 del);                                                    // 0x80216200
}

// Limb list filled by TargetListDecode: count sits at +0x14 (same layout as part_instance.cpp).
struct TargetListBuf {
    s32 limbs[5];
    s32 count;
};

extern "C" {
void  PartAnimKey(char* out, s32 limb, s32 defId);              // 0x802152FC

char* strcat(char* dst, const char* src);

char* strcpy(char* d, const char* s);

void DiggingSpawnDirtParticles(void*, f32*, f32*);

void ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);

extern f32 lbl_805FC928;

extern f32 lbl_805FC93C;

extern f32 lbl_805FC95C;

extern f32 lbl_805FC960;

extern f32 lbl_805FC964;

extern f32 lbl_805FDB20;

extern u8 gParticleEffectMgr[];
}

typedef u8 (*ObjFn)(void* obj);  // the one override (Entity_ReactorLeakHammer_ManipulationDetected) returns a byte

extern "C" {
void ReactorLeak_ManipulateFastener(u8* p);                                           // 0x800968C4

// Callee prototypes. Definitions live in other files; types follow those definitions.
u32 LabBooks_SetSelectedRecipeItem(u8* p, s32 a4);                 // 0x8012006C (leaf/auto_03_8011F410_text.cpp)

u32 LabBooks_IsValidRecipeIndex(u8* p, s32 a4);                  // 0x8012078C

u32 LabBooks_IsRecipePopupOn(u8* p, s32 a4);                  // 0x801207B8

u32 LabBooks_SetRecipePopup(u8* p, s32 a4);                 // 0x801207D0 (leaf/auto_03_8011F410_text.cpp)

void PropPlayAnim(void* prop, int a, int b, BOOL once);  // 0x80069350

extern s32 gRobotEvolutionLastRandom;
}

#define TEXT_UNKNOWN_PART 0x475

struct StringTable {
    const char** strings;   // 0x00
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C" {
BOOL   SavePartTierSeen(u8* s, u32 part, s32 tier);                          // progress.cpp

extern u8 gGrowJuiceTentacleVtable[];          // vtable

extern f32 lbl_805FE070;           // float constant

extern f32 lbl_805FE074;           // float constant

extern f32 lbl_805FE088;           // float constant (2/pi)

u8*    GameEntity_Delete(u8* p, s32 del);                        // 0x80062CE0

// Generated leaf functions (src/leaf) and lab_books_f.cpp; they receive the page query result.
s32 LabBooks_GetKeyIngredientImage(u8* p);  // 0x80120444

s32 LabBooks_GetKeyIngredientName(u8* p);  // 0x80120474

s32 LabBooks_GetSecondaryIngredientImage(u8* p);  // 0x801204A4

s32 LabBooks_GetSecondaryIngredientName(u8* p);  // 0x801204D4

u32 LabBooks_HasSecondaryIngredient(u8* p);  // 0x801203F0

s32 PartsBook_CurrentHasSecondaryIngredient(u8* p);   // 0x8011BE4C
}

typedef s32 (*RecipeVFn)(void* obj, u32 hash);

extern "C" {
extern u8  gEntityGrowJuiceSeedVtable[];       // 0x8035DA50 (vtable)

extern u8 lbl_805FB260[];   // byte flag

extern f32 lbl_805FDC28;

extern f32 lbl_805FDC2C;

extern f32 lbl_805FDC44;
}

extern "C++" s32 gTroublescopeSlot;                   // selected slot index in the save-block table

extern "C++" u8* gTroublescopePartImage;                   // loaded part image object (refcount at +0x24)

extern "C++" s32 gTroublescopePartDef;                   // current part def index, -1 = none

extern "C" {
u8* MemAllocCounted(s32);  // 0x801D40E0 (alloc)

u8*   SaveGetCurrentMonster(u8* s);

extern const char gTroublescopeCounterFormat[];          // "%d/%d"
}

typedef void (*VFnObjF32)(u8*, f32);

extern "C" {
typedef void (*ChildDtorFn)(u8* self, s32 del);

u8* book_Delete(u8* p, s32 del);                              // 0x8010FD2C (return unused)

extern u8  gInventoryBookVtable[];   // 0x8036D158 (vtable)

extern u8  gJournalVtable[];   // 0x8036D258 (vtable)

extern f32 lbl_805FE018;

void* CharacterFind(s32 id);

void  GrowJuiceHeart_UpdateStage(u8* p);

extern f32 lbl_805FE0B0;

extern f32 lbl_805FE0B8;

extern f32 lbl_805FE0BC;

extern f32 lbl_80346BB0[];

void  MultidirectionalSpikeRecognizer_SetAxisDirections(u8* p, s8* src, s32 n);                       // 0x801F8628

extern u8  gEntityGrowJuiceWeaponVtable[];   // 0x8035DD48 (vtable)

extern f32 lbl_805FDC10;     // 0x805FDC10

extern f32 lbl_805FDC14;     // 0x805FDC14

extern f32 lbl_805FDC18;     // 0x805FDC18

u8*    section_Delete(u8* p, s32 del);                                   // 0x80116C04

u8*    fn_80116D00(u8* p, s32 del);                                   // 0x80116D00
}

extern "C++" f32   lbl_80346FD0[];             // float table (100.0f)

extern "C++" u8    gEntityBrazierBowlVtable[];             // vtable

extern "C++" u8    gEntityBrazierSymbolVtable[];             // vtable

extern "C" {
s32   BrazierWand_IsFull(u8* a);                                        // 0x8008BEE8

void  SoundVoiceHandle_Release(s32 handle);                                   // 0x8020A398

void  AttachedEffects_ReleaseRecord(u8* p, s32 idx);                               // 0x801ECFA0

f32   AnimGetFrame(void* anim, f32 fps);                         // 0x8018C014

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70

u8*   AudioListeners_Reset(u8* v);             // 0x80209814

extern void* gVoiceSfxHandle;              // 0x805FBBAC

extern s8 lbl_805FB150;                 // 0x805FB150

extern f32 lbl_803C6AF0[4];             // 0x803C6AF0

extern s32 lbl_80347150[4];             // 0x80347150

extern s32 lbl_80347160[4];             // 0x80347160
}

static const u32 kHashProjection = 0x8B9BD519u;   // "Projection"

extern f32 lbl_805FDC1C;

extern "C" {
extern u8 lbl_803C4CB8[];           // 0x803C4CB8

extern f32 lbl_805FC920;  // 0x805FC920 (float constant)

extern f32 lbl_805FC924;  // 0x805FC924 (float constant)
}

typedef void (*VCallFn)(u8*, s32);

// C++ linkage, as in the files that define them.
void RobotEvolutionExperiment_RegisterDoorScripts(void);                                          // 0x80091DAC (small_8009c.cpp)

extern "C" {
s32  RegisterScriptFunc(const char* name, s32 type, void* fn);  // 0x801DC91C

void RobotEvolutionExperiment_IntroSmasherDone(void);

void RobotEvolutionExperiment_IntroRobotShowCountdown(u8* p);

void RobotEvolutionExperiment_IntroRobotDone(void);
}

extern u8  lbl_8035BBD8[];       // robot evolution script name table

extern u8  gEntityGrowJuiceLauncherVtable[];       // object vtable

extern f32 lbl_80346BC0[];          // 0x80346BC0 (f32 table indexed by Experiment_GetGrade)

extern f32 lbl_80346BD0[];          // 0x80346BD0 (f32 table indexed by Experiment_GetGrade)

extern "C" {
s32   DiggingRockPresent(void);                                     // 0x800232D0

s32   DiggingRockIntact(void);

s32   DiggingCheckChallengeFinished(void);

void  DiggingDecrementScoop(void);

void  DiggingDecrementRock(void);

u8*   DiggingOutputTest(void);

void  PrintIdle(void);

void  DiggingSetDustCloud(void);
}

extern f32   lbl_80346BE0[];

extern f32   lbl_80346BF0[];

extern f32   lbl_80346C20[];

extern f32   lbl_80346C10[];

extern f32   lbl_80346C00[];

extern f32   lbl_80346C30[];

extern f32   lbl_80346C40[];

extern f32   lbl_80346C50[];

extern "C" {
extern u8 lbl_803C6A08[];  // 0x803C6A08 (3-float record)

extern u8 lbl_803C6A18[];  // 0x803C6A18 (3-float record)

extern u8 lbl_803C6A64[];  // 0x803C6A64 (3-float record)

extern u8 lbl_803C6A7C[];  // 0x803C6A7C (3-float record)

extern u8 lbl_803C6AE0[];  // 0x803C6AE0 (3-float record)

extern u8 lbl_803C6B00[];  // 0x803C6B00 (3-float record)

extern u8 lbl_803C6B10[];  // 0x803C6B10 (3-float record)

extern f32 lbl_805FD9B0;  // 0x805FD9B0 (float constant)

extern f32 lbl_805FD9B4;  // 0x805FD9B4 (float constant)

extern f32 lbl_805FDA08;  // 0x805FDA08 (float constant)

extern f32 lbl_805FDA14;  // 0x805FDA14 (float constant)

extern f32 lbl_805FDB04;  // 0x805FDB04 (float constant)

extern f32 lbl_805FDB0C;  // 0x805FDB0C (float constant)

extern f32 lbl_805FDBA0;  // 0x805FDBA0 (float constant)

extern f32 lbl_805FDBD8;  // 0x805FDBD8 (float constant)

extern f32 lbl_805FDC04;  // 0x805FDC04 (float constant)

extern f32 lbl_805FDC08;  // 0x805FDC08 (float constant)

extern f32 lbl_805FDC20;  // 0x805FDC20 (float constant)

extern u8 lbl_803C6C98[];

extern u8 lbl_803C6CA8[];

extern u8 lbl_803C6CB8[];

extern u8 lbl_803C6CC8[];

extern u8 lbl_803C6CD8[];

extern u8 lbl_803C6CE8[];

extern f32 lbl_805FE030;

extern f32 lbl_805FE090;

extern f32 lbl_805FE094;
}

extern "C++" const char lbl_80355A08[]; // 0x80355A08: UI name string

extern "C++" const char lbl_80355A18[]; // 0x80355A18: UI name string

extern "C" {
u8*    fn_80021750(void);            // 0x80021750: digging state object
}

// UI screen set "UI_MSA_NewDigging" and element "shovel" (resolved with tools/hashes.py).
static const u32 kSetNewDigging = 0x9A5E553Bu;

static const u32 kShovelElem = 0x0A7964E0u;

extern "C" {
s32 fn_8007B318(u8* a3);                                   // 0x8007B318

s32   fn_8006FBFC(u8* p);                                           // 0x8006FBFC

u8*   RobotEvolutionSmasherFind(u8* p);                                           // 0x80093CF0

void  RobotEvolutionExperiment_RobotReadyToLaunch(u8* obj);

void  RobotEvolutionExperiment_RobotStartFleeCycle(u8* obj);
}

// C++ linkage, as defined in small_8009c.cpp.
s32 RobotEvolutionExperiment_RobotGetLastRandom(u8* obj);

s32 RobotEvolutionExperiment_RobotIsLeft(u8* obj);

s32 RobotEvolutionExperiment_RobotIsCenter(u8* obj);

s32 RobotEvolutionExperiment_RobotIsRight(u8* obj);

s32 RobotEvolutionExperiment_RobotTaunts(u8* obj);

s32 RobotEvolutionExperiment_RobotFleesLeft(u8* obj);

s32 RobotEvolutionExperiment_RobotFleesRight(u8* obj);

s32 RobotEvolutionExperiment_RobotGameWonCheer(u8* obj);

s32 RobotEvolutionExperiment_RobotGameLostFlee(u8* obj);

s32 RobotEvolutionExperiment_RobotIsCorrectRobot(u8* obj);

extern s32 gScreenHeight;         // 0x805F938C

extern s32 gScreenWidth;          // 0x805F9388

extern u8 lbl_8035BDF0[];         // 0x8035BDF0 (robot game script name table)

typedef void (*UIVFn)(u8* self, s32 arg);

extern "C" {
extern Vec3 lbl_803E6AE8;                 // 0x803E6AE8

extern Vec3 lbl_803E6AF8;                 // 0x803E6AF8

extern Vec3 lbl_803E6B08;                 // 0x803E6B08

extern Vec3 lbl_803E6B18;                 // 0x803E6B18

extern Vec3 lbl_803E6B40;                 // 0x803E6B40

extern Vec3 lbl_803E6B50;                 // 0x803E6B50

extern Vec3 lbl_803E6B70;                 // 0x803E6B70

extern Vec3 lbl_803E6B80;                 // 0x803E6B80

extern f32 lbl_805FECC8;                  // 0x805FECC8 (float constant)

extern f32 lbl_805FECCC;                  // 0x805FECCC (float constant)

extern f32 lbl_805FECD0;                  // 0x805FECD0 (float constant)

extern f32 lbl_805FECD4;                  // 0x805FECD4 (float constant)

extern f32 lbl_805FECE0;                  // 0x805FECE0 (float constant)

extern f32 lbl_805FECE4;                  // 0x805FECE4 (float constant)

extern f32 lbl_805FECE8;                  // 0x805FECE8 (float constant)

extern f32 lbl_805FECEC;                  // 0x805FECEC (float constant)

extern f32 lbl_805FECF0;                  // 0x805FECF0 (float constant)

extern f32 lbl_805FECF4;                  // 0x805FECF4 (float constant)

extern f32 lbl_805FECF8;                  // 0x805FECF8 (float constant)

extern f32 lbl_805FECFC;                  // 0x805FECFC (float constant)

extern f32 lbl_805FED08;                  // 0x805FED08 (float constant)

extern f32 lbl_805FED0C;                  // 0x805FED0C (float constant)

extern f32 lbl_805FED10;                  // 0x805FED10 (float constant)

extern f32 lbl_805FED14;                  // 0x805FED14 (float constant)

extern f32 lbl_805FDA18;                              // 0x805FDA18 (float)

extern f32 lbl_803E6BA0[3];                           // 0x803E6BA0

extern f32 lbl_805FED28;                              // 0x805FED28 (float)

extern f32 lbl_805FED2C;                              // 0x805FED2C (float)
}

typedef void (*VcallObjInt)(u8*, s32);

extern "C" {
void     book_Construct(u8* a3);                       // 0x8010FD14 (base constructor)

u8*      CreaturesBook_Init(u8* p);                        // 0x80117090

u8*      IngredientSelection_Init(u8* p);                        // 0x801196F4

u8*      BadgesBook_Init(u8* p);                        // 0x8011C460

u8*      StatisticsBook_Init(u8* p);                        // 0x8011D5C4

u8*      QuestLogBook_Init(u8* p);                        // 0x8011EA20

s32      LightningTowerGetOnOperatingTable(void);

void     SetMonsterInventoryPos(s32 a3);
}

extern s32 gIngredientSelection;         // 0x805F8F20 (selected entry pointer, -1 when none)

extern u8 gIngredientSelectionActive;         // 0x805FB290 (byte flag)

extern f32 lbl_8034602C[];        // 0x8034602C (3 floats, position offset)

struct GameDb;

extern GameDb* gGameDb;           // 0x805FBBC0

static const u32 kHashEnhancement = 0xDCAEC94Cu;  // "Enhancement"

static const u32 kHashDefect      = 0xCA64FF01u;  // "defect"

static const u32 kHashInstalled   = 0x1C6314F7u;  // "installed"

extern "C" {
void*  IdPoolNext(void* pool);                                         // 0x801E6EB0

void   SirFinishLoad(void* loader, void** handle);                     // 0x801E6C44

void   IngredientSelection_Refresh(void);

void   TextureOwner_ReleaseSlot(u8* mgr, u8* tex);                                  // 0x8016964C

u8*    TextureCache_FindByName(const char* name);                                  // 0x8016A08C

s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2);                       // 0x8016B5E0

u8*    ChunkReader_ReadTexture(u8* obj, s32 a, const char* name);                  // 0x8016B724

s32    SirLoader_IsRequestDone(void* pool, u32* key);                              // 0x801E6BD0

void   LabSetExperimentId(u8* lab, s32 id);
}

extern u8           gSirLoader[];                // 0x8048A8F0

extern void*        gLab;                     // 0x805FBBC8

extern const char   gStrSharedTexture[];           // 0x8036C8DC (name for the ".sir" format)

extern u8           gTextureSlots[];           // 0x803C75C8 (0x7D0 records of 0x40 bytes)

extern u8           gIngredientPickFirst[];

extern u8           gIngredientPickSecond[];

extern const char   gSirNameFormat[];           // ".sir" file name format

extern const char   gIdNameFormat[];           // id-name buffer format

extern u8*          gTextureLoadBuffer;             // texture load buffer

extern u8           gTextureLoadInProgress;

extern s32          gTextureLoadSlot;

extern s32          gTextureSlotsInUse;

extern u8*          gPartsBookEnhancementImage;

extern u8*          gPartsBookDefectImage;

extern u8*          gPartsBookInstalledImage;

extern u8*          gTextureCache;             // texture manager

typedef u8* (*GetPtrFn)(void* self);

typedef u8* (*SetFloatsFn)(void* self, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);

typedef s32 (*DispatchFn)(void* obj, s32 id);

extern f32 lbl_805FDB3C;

extern f32 lbl_803470F0[];

extern f32 lbl_80347100[];

extern f32 lbl_80347110[];

extern f32 lbl_80347120[];

extern f32 lbl_80347130[];

extern f32 lbl_80347140[];

extern s32 lbl_803470A0[];

extern "C" {
s32  SaveGetCurrentQuest(u8* s);     // 0x80222994

s32  SaveGetQuestDescription(u8* s);     // 0x80226C24

s32  SaveGetNextQuestLocation(u8* s);     // 0x80226C2C
}

extern u8 gPartsBookPageVtable[];              // 0x8036D1BC (UI page vtable)

extern u8 gRecipesBookPageVtable[];              // 0x8036D348 (UI page vtable)

extern "C" {
void PartDbGetDef(PartDef* out, GameDb* db, s32 index);   // 0x80216838

s32 TextIdFromHash(u32 hash);              // 0x80120D34: -1 if unknown

f32 SegmentSegmentDistSq(u8* a, f32* b, u8* c, u8* d, f32* outT0, f32* outT1);  // 0x801BFE38

extern f32 lbl_805FE06C;       // 0x805FE06C (epsilon)

void  CatchMinigame_UpdateBase(void* g, f32 dt);                                       // 0x800224C4

void* UIAnim_FindByName(void* set, u32 hash);                                                // 0x80198F1C

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                                    // 0x801A8654

s32   UIAnimPlayer_SetRate(u8* obj, f32 rate);                                                  // 0x801AB80C

void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);                                             // 0x801F916C

extern const char lbl_80355A6C[];   // 0x80355A6C (format string)

extern f32 lbl_805FC92C;            // -1.0f

extern f32 lbl_805FC944;            // 0.5f

extern f32 lbl_805FC948;            // -0.0001f

extern f32 lbl_805FC94C;            // 0.0001f

extern f32 lbl_805FC950;            // 15.0f

extern f32 lbl_805FC954;            // 2.0f

typedef void (*VFnInt)(u8* obj, s32 a);   // second-vtable (+0x138) slots 0x2C / 0x30

typedef void (*VFnSelf)(u8* obj);

static const u32 kHashNewDigging = 0x9A5E553Bu;  // "UI_MSA_NewDigging"

static const u32 kHashTreasure   = 0x07F6F633u;  // "Treasure"

static const u32 kHashImpact     = 0x34F10781u;  // "impact"
}

typedef void (*ElemFn)(u8*, s32);          // UI element virtual (slot 0x2C / 0x30 of the table at +0x138)

extern "C" {
extern f32  lbl_805FC958;           // 0x805FC958

void  SetExperimentSoundVolume(void* owner, u32 id, f32 v);                   // 0x80070E30

extern f32 lbl_805FDB80;   // 0x805FDB80

extern f32 lbl_805FDBA8;   // 0x805FDBA8

extern f32 lbl_805FDBAC;   // 0x805FDBAC

extern f32 lbl_805FDBB0;   // 0x805FDBB0

extern f32 lbl_805FDBB4;   // 0x805FDBB4

extern f32 lbl_805FDBB8;   // 0x805FDBB8

extern f32 lbl_805FDBBC;   // 0x805FDBBC

extern f32 lbl_805FC5E0[]; // 0x805FC5E0 (two floats)

extern f32 lbl_80347080[];  // 0x80347080

extern u32 gReactorLeakMeterSounds[];  // 0x80347DA8 (3 sound ids)

extern u8        gRecipesBookTextureLoaded[];     // 0x805FB2B0

u8* Challenge_Delete(u8* p, s32 del);  // 0x800216B8, result unused here

void fn_8032F358(u8* obj, void* cb);

void PtrArray_Remove(u8* p, u8* key);

u8* ScreenspacePositionDetector_Delete(u8* p, s32 del);

u8* AxialDirectionSpikeRecognizer_Delete(u8* p, s32 del);

extern u8  gPartsBookTextureLoaded[];                  // byte flag
}

extern "C++" s32 RobotEvolutionExperiment_SmasherCheckImpactFrame(u8* obj); // small_8009c.cpp (C++ linkage)

extern "C++" s32 RobotEvolutionExperiment_SmasherHitSomething(u8* obj);     // small_8009c.cpp (C++ linkage)

extern "C" {
void  RobotEvolutionExperiment_SmasherIdling(u8* obj);         // small_8009b.cpp

void  RobotEvolutionExperiment_SmasherDropping(u8* obj);       // small_8009b.cpp

void  RobotEvolutionExperiment_SmasherRaising(u8* obj);        // small_8009b.cpp

extern u8  gSmasherCallbackNames[];          // smasher callback names

void   fn_800222F0(void);                                        // 0x800222F0

void   DiggingChallenge_BuildDirtDistances(u8* p);

void   Vec2Array_PushBack(u8* box, u8* pt);

void   HudSendEvent(void* mgr, s32 id, s32 a, s32 b);

extern const char lbl_80355A28[];   // format "Marker%c_%d"

extern const char lbl_80355A34[];   // format

extern const char lbl_80355A40[];   // format "digging_treasure_unveiled_FX_%d"

extern const char lbl_80355A60[];   // hash key string

s32 ClosestPointOnSegment(u8* arg0, u8* arg1, u8* arg2, f32* arg3, u8* arg4);
}

extern s32 lbl_80346CE0[];

extern s32 lbl_80346CD0[];

extern f32 lbl_805FDFC8;

extern f32 lbl_805FDFCC;

extern f32 lbl_805FDFD4;

extern f32 lbl_805FDFDC;

extern f32 lbl_805FDFE0;

extern f32 lbl_805FDFE4;

extern f32 lbl_805FDFE8;

extern f32 lbl_805FDFEC;

extern f32 lbl_805FDFF0;

static const u32 kHashSphereHitA = 0xE01EAA97u;

extern "C" {
extern u32  gSirInvalidHandle;       // 0x805F969C (invalid-handle sentinel)

s32    AsyncFile_QueueRead(u8* obj, void* a, void* buf, u32 size, s32 b);  // 0x801E4FE0

u8*    SirZlib_Alloc(s32 a, s32 b, s32 c);                        // 0x801E6570

s32    SirZlib_Free(void);                                       // 0x801E65A0

extern u8   gAsyncFileQueue[];        // 0x8048A8B4
}

extern f32 lbl_805FDA1C;

extern "C" {
f32 MonsterRateAttack(u8* m);

f32 MonsterRateDefence(u8* m);

f32 MonsterRateEnergy(u8* m);

f32 MonsterRateHealth(u8* m);

f32 MonsterRateMadness(u8* m);

f32 PlayerRankFraction(void);
}

extern s32 gIngredientKeyTextId;

extern s32 gIngredientSecondaryTextId;

extern s32 gIngredientPartTextId;

extern s32 lbl_805FB278;

extern u8 lbl_805FB28C[];

extern f32 lbl_805FDA28;

extern u8 gIngredientSelectionErrorTransition;

extern s32 gInputGate;        // 0x805FB25C (input gate word, written by the setter at 0x8010FDA4)

extern "C" void Challenge_UpdateHints(u8*, f32);

extern "C" void Challenge_StopTimer(u8*);

extern "C" void fn_8002238C(void);

extern "C" void fn_80022390(void);

extern "C" void Challenge_ClearResult(void);

extern "C" void fn_800223D4(void);

extern "C" void fn_800223D8(void);

extern "C" {
void fn_8001F6A4(u8* arg0);  // 0x8001F6A4

void DiggingPlayDirtFling(u8* arg0);  // 0x80024EDC
}

extern "C" void DiggingSetDirtPileFlag(u8* a3);  // 0x80024D98

extern "C" {
void DiggingResetDirtPile(u8* arg0);  // 0x80024E90

s32 DiggingShovelDirection(u8* arg0);  // 0x80024EB0

void DiggingChallenge_ShowRound(u8* arg0);  // 0x80024958

void DiggingPlayDirtFallingAnim(void);  // 0x80024FA0
}

extern "C" s32 fn_8008D254(u8* a3);  // 0x8008D254

extern "C" {
void RobotEvolutionExperiment_IntroSmasherHit(u8* arg0);  // 0x80091AE0

void RobotEvolutionExperiment_RegisterRobotScripts(void);  // 0x800921B0

s32 RobotEvolutionExperiment_RegisterSmasherScripts(void);  // 0x80093934

void RobotEvolutionRobot_HideCountdown(u8* arg0);  // 0x800928F4

void RobotEvolutionExperiment_RobotLanded(u8* arg0);  // 0x80092EA0

void RobotEvolutionExperiment_RobotReadyToPlay(u8* arg0);  // 0x80092F50

void RobotEvolutionExperiment_RobotShowAnswer(u8* self);  // 0x80092FD4

s32 RobotEvolutionExperiment_RobotGameOver(u8* arg0);  // 0x80093580

void RobotEvolutionExperiment_SmasherHit(u8* arg0);  // 0x80093E5C

void RobotEvolutionExperiment_SmasherMiss(u8* arg0);  // 0x80093F0C

s32 ReactorLeakDirectionOctant(f32* v);  // 0x80097064

void ReactorFastener_UpdatePose(u8* p);  // 0x80097BFC

void ReactorFastener_SetLeakLevel(u8* arg0, s32 arg1);  // 0x800980F8

f32 ReactorHeart_AddPressure(u8* obj, f32 v);  // 0x800999B4

void GrowJuiceHeart_AddRoundHit(u8* arg0);  // 0x800B179C

void GrowJuiceTentacle_FindNodes(u8* self);  // 0x800ADA70
}

extern "C" s32 GrowJuiceTentacle_ClearVisibleComponents(u8* a3);  // 0x800AEF38

extern "C" {
s32 GrowJuiceTentacle_AddVisibleComponent(u8* arg0, s32 arg1, s32 arg2, s32 arg3);  // 0x800AEF48

s32 GrowJuiceTentacle_AddVisibleEndComponent(u8* arg0, s32 arg1, s32 arg2);  // 0x800AEF98

s32 GrowJuiceTentacle_SweepParts(u8* arg0, u8* arg1, f32* arg2);  // 0x800AEFEC

s32 GrowJuiceTentacle_NearestPartId(u8* arg0, u8* arg1, u8* arg2);  // 0x800AF3E0

void GrowJuiceWeapon_Reset(u8* arg0);  // 0x800AF960

void* PartTextGetString(u8* out, s32 idx, u8* end);  // 0x8011AEE8

void* SirLoad(void* loader_, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138
}

extern "C" s32 IngredientSelection_GetRecipe(void);  // 0x80119FF4

extern "C" {
s32 LabBooks_HasValidRecipeOfKind(u8* unusedR3, s32 kind);  // 0x801206A0

void LabBooks_SelectRecipe(u8* arg0, s32 a1);  // 0x801207DC

s32 IngredientsBook_HasValidIngredient(u8* unused, s32 idx, s32 mode);  // 0x80118C54

void IngredientSelection_SetFromRecipe(s32 part, s32 tier);  // 0x801198A0

s32 IngredientSelection_IsActive(void);  // 0x80119B78

s32 IngredientSelection_IsFinished(void);  // 0x80119B90

void LabBooks_IncrementRecipeRow(u8* p, s32 arg1);  // 0x801205EC
}

extern "C" s32 PartsBook_CurrentKeyIngredientImage(u8* a3);  // 0x8011BE84

extern "C" s32 PartsBook_CurrentKeyIngredientName(u8* a3);  // 0x8011BEB0

extern "C" s32 PartsBook_CurrentSecondaryIngredientImage(u8* a3);  // 0x8011BEDC

extern "C" s32 PartsBook_CurrentSecondaryIngredientName(u8* a3);  // 0x8011BF08

extern "C" {
void fn_80116F08(u8* self);  // 0x80116F08
}

extern "C" void fn_802186D0(u8* a3, s32 a4);  // 0x802186D0

extern "C" {
u8* PartsBook_Init(u8* p);  // 0x8011A778

s32 PartsBook_FindRecordIndex(s32 a, s32 b, s32 c);  // 0x80120990

u8* RecipesBook_Init(u8* p);  // 0x8011F410

u32 SirLoader_BeginLoad(u8* obj, const char* name, s32 user, s32 unused, s32 key, s32 val);  // 0x801E65B8

u32 SirLoader_AllocRequest(u8* loader, void* a, void* dst, u32 b, u32 c, s32 d, s32 e, s32 f, s32 flags);  // 0x801E6934

extern "C" {
void IngredientsBook_BuildIconTextures(u8* arg0);  // 0x8011813C
}

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

// Calls the virtual slot at byte offset `off` of obj with a hash argument; returns r3.
static u8* CallVirt(u8* obj, s32 off, u32 hash) {
    HashMethod fn = *(HashMethod*)(*(u8**)obj + off);
    return fn(obj, hash);
}

// gLabBooksSections -> table pointer -> +off sub-object (NULL if the table is missing).
static u8* LabBooksSub(s32 off) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return 0;
    return *(u8**)(top + off);
}

// sub-object (+off)->vfunc[0x28](hash), or NULL when the sub-object is missing.
static u8* SubQuery(s32 off, u32 hash) {
    u8* sub = LabBooksSub(off);
    if (sub == 0) return 0;
    return CallVirt(sub, 0x28, hash);
}

// Calls vfunc[0x14](0.125f) on the object when it exists.
static void TickSub(u8* obj) {
    if (obj != 0) {
        FloatMethod fn = *(FloatMethod*)(*(u8**)obj + 0x14);
        fn(obj, 0.125f);
    }
}
}

static inline f32 Clamp01(f32 v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// Marks the object's transform (sub-object at +4) as changed: the four flag ORs the engine does after moving it.
static inline void MarkTransformDirty(u8* self) {
    *(u32*)(*(u8**)(self + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(self + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(self + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(self + 0x4) + 0x20) |= 0x10000000;
}

extern "C" {
// Appends record 'rec' (and, if it has an icon id at +0xC, its name data at +0x1C and the icon
// element) to the parallel lists at +0xD5C / +0xF30 / +0x1104 / +0x12D8 (count at +0xD58).
static void AddListEntry(u8* arg0, u8* rec, u8* el) {
    s32 n = *(s32*)(arg0 + 0xD58);
    *(u8**)(arg0 + n * 4 + 0xD5C) = rec;
    n = *(s32*)(arg0 + 0xD58);
    *(s32*)(arg0 + n * 4 + 0xF30) = *(s32*)(rec + 0xC);
    if (*(s32*)(rec + 0xC) != 0) {
        n = *(s32*)(arg0 + 0xD58);
        *(u8**)(arg0 + n * 4 + 0x1104) = rec + 0x1C;
        n = *(s32*)(arg0 + 0xD58);
        *(u8**)(arg0 + n * 4 + 0x12D8) = el;
    }
    *(s32*)(arg0 + 0xD58) = *(s32*)(arg0 + 0xD58) + 1;
}


// Finds the icon for ingredient/database entry idx of kind type (0: table 0x4F00, 1: table
// 0x5328): formats its path, retrying with the fallback format if it is not found.
static u8* IngredientIcon(s32 type, s32 idx, char* buf) {
    u8* data = gGameDb->data;
    if (type == 0) {
        u8* r = *(u8**)(data + 0x4F00) + idx * 0x10;
        SysSprintf(buf, lbl_8036D060 + 0x14, gStrIngredientIconDir, (s32)*(s8*)(r + 0xA), *(s32*)(r + 4),
                   *(s32*)(r + 0));
        u8* icon = SharedTexture_FindOrRegister(buf, 0);
        if (icon == NULL) {
            SysSprintf(buf, lbl_8036D060 + 0x2C, gStrIngredientIconDir);
            icon = SharedTexture_FindOrRegister(buf, 0);
        }
        return icon;
    }
    if (type == 1) {
        u8* r = *(u8**)(data + 0x5328) + idx * 0x18;
        SysSprintf(buf, lbl_8036D060 + 0x4C, gStrIngredientIconDir, (s32)*(s8*)(r + 0x12), *(s32*)(r + 0xC),
                   *(s32*)(r + 8), *(s32*)(r + 4), *(s32*)(r + 0));
        u8* icon = SharedTexture_FindOrRegister(buf, 0);
        if (icon == NULL) {
            SysSprintf(buf, lbl_8036D060 + 0x2C, gStrIngredientIconDir);
            icon = SharedTexture_FindOrRegister(buf, 0);
        }
        return icon;
    }
    return NULL;
}
}

// Finds the zone object whose name hash (+0x9C -> +8) equals `hash`; stores the last match in *out.
static void FindZoneObj(u8** out, u32 hash) {
    u8* rec = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
        for (s32 j = 0; j < *(s32*)(rec + 0x98); j++) {
            u8* obj = (*(u8***)(rec + 0x12C))[j];
            u8* nm = *(u8**)(obj + 0x9C);
            u32 h = nm != NULL ? *(u32*)(nm + 8) : 0;
            if (h == hash) *out = obj;
        }
    }
}

// Hamilton product a*b in the engine's operation order.
static inline Quat QuatMulRaw(const Quat& a, const Quat& b) {
    Quat r;
    r.x = ((a.y * b.z) + ((a.w * b.x) + (a.x * b.w))) - (a.z * b.y);
    r.y = (a.z * b.x) + ((a.y * b.w) + ((a.w * b.y) - (a.x * b.z)));
    r.z = (a.z * b.w) + (((a.w * b.z) + (a.x * b.y)) - (a.y * b.x));
    r.w = (((a.w * b.w) - (a.x * b.x)) - (a.y * b.y)) - (a.z * b.z);
    return r;
}

// Flags the scene node (obj+4) as moved/rotated so it gets re-uploaded (four flag ors).
static inline void NodeMarkDirty(u8* obj) {
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
}

// Angle measure between the tentacle's (negated) position vector and the (negated) vector at
// gScriptCtx->+4->+4, scaled so 90 degrees = 1 (0 when either vector is degenerate).
static f32 TentacleAimAngle(u8* a0) {
    u8* p = *(u8**)(a0 + 0x4);
    u8* q = *(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4);
    f32 ax = -*(f32*)(p + 0x0);
    f32 ay = -*(f32*)(p + 0x4);
    f32 az = -*(f32*)(p + 0x8);
    f32 bx = -*(f32*)(q + 0x0);
    f32 by = -*(f32*)(q + 0x4);
    f32 bz = -*(f32*)(q + 0x8);
    f32 lenA2 = az * az + (ax * ax + ay * ay);
    f32 dot = az * bz + (ax * bx + ay * by);
    f32 lenA = 0.0f;
    if (!(lenA2 <= 0.0f)) lenA = sqrtf(lenA2);  // original: frsqrte with two Newton steps
    f32 lenB2 = bz * bz + (bx * bx + by * by);
    f32 lenB = 0.0f;
    if (!(lenB2 <= 0.0f)) lenB = sqrtf(lenB2);
    f32 ang = 0.0f;
    f32 prod = lenA * lenB;
    if (!(prod <= 0.0f)) {
        f32 c = dot / prod;
        f32 r = -1.0f;
        if (!(c < -1.0f)) {
            r = 1.0f;
            if (!(c > 1.0f)) r = c;
        }
        f32 c2 = r;
        f32 r2 = -1.0f;
        if (!(c2 < -1.0f)) {
            r2 = 1.0f;
            if (!(c2 > 1.0f)) r2 = c2;
        }
        ang = 0.63661975f * (f32)fn_8033F1F4(r2);
    }
    return ang;
}

extern "C" {
// Table index from the state pair (+0x268 kind, +0x270 flag): 4 when the flag is set, else
// kind 2/3/4/0 -> 0/1/2/3 and anything else -> 0.
static s32 StateTableIndex(u8* p) {
    s32 idx = 4;
    if (*(s32*)(p + 0x270) == 0) {
        switch (*(s32*)(p + 0x268)) {
        case 2: idx = 0; break;
        case 3: idx = 1; break;
        case 4: idx = 2; break;
        case 0: idx = 3; break;
        default: idx = 0; break;
        }
    }
    return idx;
}
}

// Copies the 0x50-byte PartDef image, as the original does with its word loop.
static void CopyPartDef(u8* dst, const PartDef* src) {
    s32 i;
    for (i = 0; i < 0x50; i++) {
        dst[i] = ((const u8*)src)[i];
    }
}

// Shared body of InventoryPartAction1GetCost / InventoryPartAction2GetCost: absolute action cost of
// the inventory part at index a0, with the action key read from the copied def at keyOff.
static ScriptValue InventoryPartCostAbs(s32 a0, s32 keyOff) {
    PartDef def;
    u8 copy[0x50];
    PartInstance* part;
    s32 cost;
    s32 sign;

    if (a0 >= 0 && a0 < *(s32*)((u8*)gSaveSystem + 0x10EC)) {
        part = *(PartInstance**)((u8*)gSaveSystem + a0 * 4 + 0xA58);
        if (part != NULL) {
            PartDbGetDef(&def, gGameDb, part->defIndex);
            CopyPartDef(copy, &def);
            cost = PartComputeActionCost(part, *(u32*)(copy + keyOff), PartFindOwner(part));
            sign = cost >> 31;
            return (cost ^ sign) - sign;
        }
    }
    return 0;
}

// Applies the colour set for the given mode (2, 3 or 4) to the record at +0x90.
static void SetModeColor(u8* self, s32 mode) {
    u8* c = *(u8**)(self + 0x90);
    if (mode == 2) {
        *(f32*)(c + 0x38) = 0.0f;
        *(f32*)(c + 0x3C) = 0.2f;
        *(f32*)(c + 0x40) = 1.0f;
        *(f32*)(c + 0x44) = 1.0f;
    } else if (mode == 3) {
        *(f32*)(c + 0x38) = 1.0f;
        *(f32*)(c + 0x3C) = 1.0f;
        *(f32*)(c + 0x40) = 0.5f;
        *(f32*)(c + 0x44) = 1.0f;
    } else if (mode == 4) {
        *(f32*)(c + 0x38) = 0.1f;
        *(f32*)(c + 0x3C) = 1.0f;
        *(f32*)(c + 0x40) = 0.1f;
        *(f32*)(c + 0x44) = 1.0f;
    }
}


// Value of action 1 (second == 0) or action 2 (second != 0) of inventory part a0, as shown in the
// part list: stat type 0 uses PartActionStat0, type 1 PartActionStat1, anything else gives 0.
static ScriptValue InventoryPartActionValue(s32 a0, s32 second) {
    if (a0 >= 0 && a0 < *(s32*)(gSaveSystem + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(gSaveSystem + a0 * 4 + 0xA58);
        PartDef tmp;
        PartDef def;
        PartDbGetDef(&tmp, gGameDb, p->defIndex);
        def = tmp;
        u8* data = gGameDb->data;
        u8* act = *(u8**)(data + 0x430) + (second ? def.action2 : def.action1) * 0x14;
        s32 type = *(s32*)(act + 0x4);
        s32 statKey = *(s32*)(*(u8**)(data + 0x8) + type * 0x24 + 0x8);
        if (p != NULL) {
            PartDbGetDef(&tmp, gGameDb, p->defIndex);
            def = tmp;
            u32 key = (u32)(second ? def.action2 : def.action1);
            // The original converts the float left in f1 by the callee; the integer result is the same value.
            if (statKey == 0) return PartActionStat0(p, key);
            if (statKey == 1) return PartActionStat1(p, key);
        }
    }
    return 0;
}

extern "C" {
// Decodes the limbs hit by a part's action (action1, or action2 when useAction2 != 0).
// The mask comes from the action record at +0x08; the side is the part's slot.
static void DecodePartActionTargets(s32 defIndex, s32 useAction2, TargetListBuf* list) {
    PartDef def;
    PartDbGetDef(&def, gGameDb, defIndex);
    s32 actionId = useAction2 ? def.action2 : def.action1;
    PartAction* table = *(PartAction**)(gGameDb->data + 0x430);
    PartAction* rec = &table[actionId];
    u32 mask = rec->unk08;
    TargetListInit(list);
    TargetListDecode(list, &mask, def.slot);
}

// Shared tail of the lab text getters: id -1 is "not found"; ids with bit 31 come from the second table.
static const char* LabTextFromId(s32 id) {
    u32 uid = (u32)id;
    u8* strs;
    u32 idx;

    if (id == -1) {
        return gStrNotFound;
    }
    if ((uid & 0x80000000u) != 0 && (*(StringTable**)&gStringTable2) != NULL) {
        strs = *(u8**)((u8*)(*(StringTable**)&gStringTable2) + 0x0);
        if (strs != NULL) {
            idx = uid & 0x7FFFFFFFu;
            if (idx < (u32)*(s32*)((u8*)(*(StringTable**)&gStringTable2) + 0xC)) {
                return *(const char**)(strs + idx * 4);
            }
        }
        return gEmptyString;
    }
    strs = *(u8**)((u8*)gStringTable + 0x0);
    if (strs != NULL && uid < (u32)*(s32*)((u8*)gStringTable + 0xC)) {
        return *(const char**)(strs + uid * 4);
    }
    return gEmptyString;
}

}

// Resolve a text id from TextIdFromHash; bit 31 selects the secondary table.
static inline ScriptValue LookupText(s32 id) {
    if ((u32)(id + 0x10000) == 0xFFFFu) return (ScriptValue)gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = (u32)id & 0x7FFFFFFFu;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count)
            return (ScriptValue)(*(StringTable**)&gStringTable2)->strings[index];
        return (ScriptValue)gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count)
        return (ScriptValue)gStringTable->strings[(u32)id];
    if ((u32)(id + 0x10000) == 0xFFFFu) return (ScriptValue)gStrNotFoundUpper;
    return (ScriptValue)gEmptyString;
}

// Action record `index` and its type record, from the game database.
static inline const PartAction* DbAction(s32 index) {
    return &(*(PartAction**)(gGameDb->data + 0x430))[index];
}

static inline const PartActionType* DbActionType(s32 index) {
    return &(*(PartActionType**)(gGameDb->data + 0x8))[index];
}

// Resolve a text hash to its string; bit 31 of the id selects the secondary table.
static const char* PartText(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return "Not found";
    if (((u32)id & 0x80000000u) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = (u32)id & 0x7FFFFFFFu;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count) return (*(StringTable**)&gStringTable2)->strings[index];
        return "";
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) return gStringTable->strings[id];
    return "";
}

// Shared body of the Recipes_Get*/Has* script callbacks: gLabBooksSections is a stack of recipe-page
// objects (count/index at +0, objects from +4). If the "Recipes" page (hash 0x9C2C1CAF) is at
// index 1 and accepts the query, run onRecipes; else if the "parts" page (0x9E14654E) is at
// index 0, run onParts. Returns 0 when neither applies.
static inline bool RecipePageActive(u8* st, s32 idx, u32 hash) {
    if (st == NULL || *(s32*)st != idx) return false;
    void* obj = *(void**)(st + idx * 4 + 4);
    return (*(RecipeVFn*)(*(u8**)obj + 0x24))(obj, hash) != 0;
}

static inline s32 RecipePageQuery(void* obj, u32 hash) {
    if (obj == NULL) return 0;
    return (*(RecipeVFn*)(*(u8**)obj + 0x28))(obj, hash);
}

static inline u8* TsHandle(u32 h) { return (u8*)(uintptr_t)h; }

extern "C" {
// Shared body of the Troublescope_Set* selectors: st+0x4 names a record whose field at `off` is a
// part handle. gTroublescopePartDef gets that handle's def index (-1 when missing) and gTroublescopeSlot the
// position of the handle in the save-block table (+0xA58, count at +0x10EC).
static void TroublescopeSetSlot(s32 off) {
    u8* st = gTroublescopeState;
    if (st == NULL) return;
    u32 p = *(u32*)(st + 0x4);
    if (p == 0) {
        gTroublescopePartDef = -1;
        gTroublescopeSlot = 0;
        return;
    }
    u32 q = *(u32*)(TsHandle(p) + off);
    if (q == 0) {
        gTroublescopePartDef = -1;
        gTroublescopeSlot = 0;
        return;
    }
    s32 idx = *(s32*)TsHandle(q);
    gTroublescopePartDef = idx;
    gTroublescopeSlot = 0;
    if (idx == -1) return;
    u8* save = gSaveSystem;
    s32 count = *(s32*)(save + 0x10EC);
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(save + 0xA58 + i * 4) == q) gTroublescopeSlot = i;
    }
}
}

// Marks the entity record as moved (flags +0x20: 0x8000, 0x10000000, 0x4000, 0x10000000).
static void MarkMoved(u8* o) {
    *(u32*)(o + 0x20) |= 0x8000;
    *(u32*)(o + 0x20) |= 0x10000000;
    *(u32*)(o + 0x20) |= 0x4000;
    *(u32*)(o + 0x20) |= 0x10000000;
}

// Drops one reference of a texture-like object; releases it when the count (+0x24) hits zero.
static void ReleaseRef(u8* tex) {
    s32 n = *(s32*)(tex + 0x24) - 1;
    *(s32*)(tex + 0x24) = n;
    if (n == 0) TextureRelease(tex);
}

// Runs AttachedEffects_ReleaseRecord for the three effect slots of the monster record list at +0x94.
static void ClearEffectSlots(u8* list) {
    AttachedEffects_ReleaseRecord(list, (u32)AttachedEffects_FindRecord(list, 0x53B643B8u));
    AttachedEffects_ReleaseRecord(list, (u32)AttachedEffects_FindRecord(list, 0x37B4DA5Bu));
    AttachedEffects_ReleaseRecord(list, (u32)AttachedEffects_FindRecord(list, kHashProjection));
}

// Calls slot 0x2C of the table pointed to by obj+0x138.
static inline void CallSlot2C(u8* obj, s32 arg) {
    (*(UIVFn*)(*(u8**)(obj + 0x138) + 0x2c))(obj, arg);
}

// Creates the voice SFX handle gVoiceSfxHandle once (see small_801Dc.cpp).
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

extern "C" {
// Clears an id-name record: fresh pool marker, zeroed fields, name buffer reset.
static void ResetIdRecord(u8* rec) {
    *(void**)rec = IdPoolNext(gSirLoader);
    *(s32*)(rec + 0x4) = 0;
    *(s32*)(rec + 0x38) = 0;
    SysSprintf((char*)(rec + 8), gIdNameFormat);
    *(s32*)(rec + 0x3C) = 0;
}

// Moves the current id-record index forward, wrapping 0x7D0 back to 1.
static void AdvanceIdRecord(void) {
    u32 next = (u32)gTextureLoadSlot + 1;
    gTextureLoadSlot = (s32)next;
    if (next >= 0x7D0u) gTextureLoadSlot = 1;
}

// Reinterprets a 32-bit return value as a float (the dispatch call hands back raw bits).
static f32 S32BitsToF32(s32 v) {
    union { s32 i; f32 f; } u;
    u.i = v;
    return u.f;
}

// Sets the four flag bits the render/update code uses on a sub-object at +0x20.
static void SetSubFlags(u8* sub) {
    *(u32*)(sub + 0x20) |= 0x8000;
    *(u32*)(sub + 0x20) |= 0x10000000;
    *(u32*)(sub + 0x20) |= 0x4000;
    *(u32*)(sub + 0x20) |= 0x10000000;
}

// Dispatches through the table at gSgPassTypeFuncs: the object's type byte at +0xC picks the
// entry, and the function at entry+0x30 is called with (sub-object at +0x8, id).
static s32 DispatchByType(u8* d, s32 id) {
    u8* obj = *(u8**)(d + 0x8);
    u32 type = *(u8*)(d + 0xC);
    return ((DispatchFn)*(void**)(gSgPassTypeFuncs + type * 4 + 0x30))(obj, id);
}
}

// Text lookup for a TextIdFromHash result (shared by QuestLogBook_GetQuestDescription and QuestLogBook_GetNextQuestLocationString).
// -1 gives gStrNotFound; an id with bit 31 set indexes gStringTable2 (bit cleared), else gStringTable.
static const char* TextLookupById(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u8* st = (u8*)(*(StringTable**)&gStringTable2);
        const char** strings = *(const char***)st;
        if (strings != NULL) {
            u32 idx = (u32)id & 0x7FFFFFFF;
            if (idx < *(u32*)(st + 0xC)) return strings[idx];
        }
        return gEmptyString;
    }
    u8* st = (u8*)gStringTable;
    const char** strings = *(const char***)st;
    if (strings != NULL && (u32)id < *(u32*)(st + 0xC)) return strings[id];
    return gEmptyString;
}

extern "C" {
// Text lookup by id (TextIdFromHash result). -1 gives "Not found"; high bit selects gStringTable2.
static const char* TextStringFromId(s32 id) {
    if (id == -1) return gStrNotFound;
    if (((u32)id & 0x80000000u) && (*(StringTable**)&gStringTable2) != NULL) {
        u8* st = (u8*)(*(StringTable**)&gStringTable2);
        u8* arr = (u8*)(uintptr_t)*(u32*)st;
        if (arr != NULL) {
            u32 i = (u32)id & 0x7FFFFFFFu;
            if (i < *(u32*)(st + 0xC)) return (const char*)(uintptr_t)*(u32*)(arr + i * 4);
        }
        return gEmptyString;
    }
    u8* st = (u8*)gStringTable;
    u8* arr = (u8*)(uintptr_t)*(u32*)st;
    if (arr != NULL && (u32)id < *(u32*)(st + 0xC)) return (const char*)(uintptr_t)*(u32*)(arr + (u32)id * 4);
    return gEmptyString;
}

// Looks a text id up in the string tables (ids with the top bit set use the second table),
// as the inlined text lookup in the callers below does.
static const char* TextLookup(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((u32)id & 0x80000000u) {
        StringTable* t2 = (*(StringTable**)&gStringTable2);
        if (t2 != NULL) {
            if (t2->strings != NULL && ((u32)id & 0x7FFFFFFFu) < t2->count) {
                return t2->strings[(u32)id & 0x7FFFFFFFu];
            }
            return gEmptyString;
        }
    }
    StringTable* t = gStringTable;
    if (t->strings != NULL && (u32)id < t->count) return t->strings[id];
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}
}


// Cast a ray (arg1: velocity = +0x14 - +0x20) against the sphere target tgt (radius +0x3C summed with
// ray radius +0x3C). Returns 1 and the entry time in *t on a hit (t = 0 if already inside).
static s32 SphereRayTime(u8* ray, u8* tgt, f32* t) {
    f32 vx = *(f32*)(ray + 0x14) - *(f32*)(ray + 0x20);
    f32 vy = *(f32*)(ray + 0x18) - *(f32*)(ray + 0x24);
    f32 vz = *(f32*)(ray + 0x1C) - *(f32*)(ray + 0x28);
    f32 dx = *(f32*)(tgt + 0x14) - *(f32*)(ray + 0x20);
    f32 dy = *(f32*)(tgt + 0x18) - *(f32*)(ray + 0x24);
    f32 dz = *(f32*)(tgt + 0x1C) - *(f32*)(ray + 0x28);
    f32 r = *(f32*)(tgt + 0x3C) + *(f32*)(ray + 0x3C);
    f32 nx = 0.0f - vx;
    f32 ny = 0.0f - vy;
    f32 nz = 0.0f - vz;
    f32 c = ((dz * dz) + ((dx * dx) + (dy * dy))) - (r * r);
    if (c < 0.0f) {
        *t = 0.0f;
        return 1;
    }
    f32 a = (nz * nz) + ((nx * nx) + (ny * ny));
    if (a < 0.0001f) return 0;
    f32 b = (nz * dz) + ((nx * dx) + (ny * dy));
    if (b >= 0.0f) return 0;
    f32 disc = (b * b) - (a * c);
    if (disc < 0.0f) return 0;
    f32 s = 0.0f;
    if (!(disc <= 0.0f)) s = (1.0f / sqrtf(disc)) * disc;  // sqrt(disc)
    *t = (-b - s) / a;
    return 1;
}

// Walks the +0x8C reference chain (two nested single-slot links) to the target object; null if broken.
static u8* SphereTarget(u8* self) {
    u8* a = *(u8**)(self + 0x8C);
    if (a && *(u32*)(a + 0x10) == 1) {
        u8* b = **(u8***)(a + 0xC);
        if (b && *(u32*)(b + 0x28) == 1) {
            u8* c = **(u8***)(b + 0x24);
            if (*(s32*)(c + 0xC) == 0) return c;
        }
    }
    return 0;
}

extern "C" {
// Finds the smasher record whose key (+4) matches key in the 3-entry table, or NULL.
static u8* RobotEvolutionExperiment_FindSmasher(s32 key) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* rec = gSmasherTable[i];
        if (*(s32*)(rec + 0x4) == key) {
            return rec;
        }
    }
    return NULL;
}

// Spawns a smasher effect at the record's position (record +0xC holds the position block).
static void RobotEvolutionExperiment_SpawnSmasherEffect(u8* arg0, u32 effect) {
    u8* rec = RobotEvolutionExperiment_FindSmasher(*(s32*)(arg0 + 0x10));
    if (rec != NULL) {
        u8* posBlock = *(u8**)(rec + 0xC);
        f32 pos[4];
        pos[0] = *(f32*)(posBlock + 0x8);
        pos[1] = *(f32*)(posBlock + 0xC);
        pos[2] = *(f32*)(posBlock + 0x10);
        pos[3] = lbl_805FDB20;
        SpawnEffectAt(gParticleEffectMgr, effect, pos, 0);
    }
}
}

extern "C" {
// 0x8001EE48
// Creates the troublescope state (0x3C bytes) once: current monster, its index in the save's
// monster list (-1 if absent), the monster count and the "%d/%d" counter text.
void Troublescope_Init(void) {
    if (gTroublescopeState != NULL) return;
    u8* t = (u8*)MemAllocCounted(0x3C);
    if (t != NULL) *(s32*)(t + 0x4) = 0;
    gTroublescopeState = t;
    *(s32*)(t + 0x8) = 0;
    *(s32*)(gTroublescopeState + 0xC) = 0;
    *(s32*)(gTroublescopeState + 0x1C) = 0;
    *(s32*)(gTroublescopeState + 0x20) = 0;
    u8* cur = SaveGetCurrentMonster(gSaveSystem);
    *(u8**)(gTroublescopeState + 0x4) = cur;
    u8* st = gTroublescopeState;
    s32 count = *(s32*)(gSaveSystem + 0x10E8);
    s32 found = -1;
    cur = *(u8**)(st + 0x4);
    for (s32 i = 0; i < count; i++) {
        if (*(u8**)(gSaveSystem + 0xA30 + i * 4) == cur) { found = i; break; }
    }
    *(s32*)(st + 0x10) = found;
    *(s32*)(gTroublescopeState + 0x14) = *(s32*)(gTroublescopeState + 0x10);
    gTroublescopeSlot = 0;
    *(s32*)(gTroublescopeState + 0x18) = *(s32*)(gSaveSystem + 0x10E8);
    u8* s = gTroublescopeState;
    SysSprintf((char*)(s + 0x34), gTroublescopeCounterFormat, *(s32*)(s + 0x10) + 1, *(s32*)(s + 0x18));
    fn_8001F6A4(gTroublescopeState);
}

// 0x8001EF50
void Troublescope_Deinit(void) {
    u8* st = gTroublescopeState;
    if (st == NULL) return;
    if (*(u32*)(st + 0xC) != 0) {
        for (s32 i = 0; i < 5; i++) {
            u8* p = TsHandle(*(u32*)(st + 0xC));
            u8* obj = TsHandle(*(u32*)(p + 0xC50 + i * 4));
            CharacterSetLimb(p, i, NULL);
            LimbRelease(obj);
        }
    }
    *(s32*)(st + 0x4) = 0;
    *(u32*)(st + 0xC) = 0;
    operator_delete(st);
    gTroublescopeState = NULL;
}

// 0x8001EFFC
// Per-frame update of the Troublescope part picker: once every zone is loaded and no part is
// still being created, swaps the five slot entities and shows the selected monster; then, while
// the picker object is up, resolves the freshly loaded part entities and keeps the picker object
// at its own position (offset down while the object's status is 0xD).
void Troublescope_Update(void) {
    if (gTroublescopeState == NULL) return;
    if (*(s32*)(gTroublescopeState + 0x1C) == 0 && *(s32*)(gTroublescopeState + 0x20) == 0) {
        s32 ready = 1;
        s32 i;
        for (i = 0; i < gCombatPartZonesRequested; i++) {
            if (gCombatPartZoneLoaded[i] == 0) ready = 0;
        }
        if (ready) {
            u8* mgr = *(u8**)(gTroublescopeState + 0xC);
            uintptr_t w = (uintptr_t)*(void**)(mgr + 0xC6C);
            if (w != 0 && w < 0x3E8) ready = 0;
            w = (uintptr_t)*(void**)(mgr + 0xC70);
            if (w != 0 && w < 0x3E8) ready = 0;
            w = (uintptr_t)*(void**)(mgr + 0xC74);
            if (w != 0 && w < 0x3E8) ready = 0;
            w = (uintptr_t)*(void**)(mgr + 0xC78);
            if (w != 0 && w < 0x3E8) ready = 0;
            w = (uintptr_t)*(void**)(mgr + 0xC7C);
            if (w != 0 && w < 0x3E8) ready = 0;
        }
        if (ready) {
            for (i = 0; i < 5; i++) {
                u8* m = *(u8**)(gTroublescopeState + 0xC);
                u8* body = *(u8**)(m + i * 4 + 0xC50);
                CharacterSetLimb(m, i, NULL);
                LimbRelease(body);
            }
            *(u8**)(gTroublescopeState + 4) = *(u8**)(gSaveSystem + *(s32*)(gTroublescopeState + 0x10) * 4 + 0xA30);
            if (*(u8**)(gTroublescopeState + 4) != NULL) {
                CharacterSetMonster(*(u8**)(gTroublescopeState + 0xC), *(u8**)(gTroublescopeState + 4));
                CharacterBuildFighter(*(u8**)(gTroublescopeState + 0xC), 1, 0);
                gCombatPartZonesExpected = 5;
            }
            u8* obj = *(u8**)(gTroublescopeState + 8);
            if (obj != NULL) {
                UIEntity_SwapEntity(obj, *(u8**)(gTroublescopeState + 0xC));
                obj = *(u8**)(gTroublescopeState + 8);
                (*(UIElemNotifyFn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A);
            }
            *(s32*)(gTroublescopeState + 0x14) = *(s32*)(gTroublescopeState + 0x10);
        }
    }
    u8* picker = *(u8**)(gTroublescopeState + 8);
    if (picker != NULL && EntityHandle_Resolve(picker + 0x140, 0) != NULL) {
        s32 i;
        WorldPreUpdate(gWorldState);
        for (i = 0; i < gCombatPartZonesRequested; i++) {
            if (gCombatPartZoneLoaded[i] == 0) return;
        }
        for (i = 0; i < 5; i++) {
            s32 off = i * 4;
            CharacterResolveLimbHandle(*(u8**)(gTroublescopeState + 0xC), i);
            void* ent = *(void**)(*(u8**)(gTroublescopeState + 0xC) + off + 0xC6C);
            if (ent != NULL) {
                void* e = LimbCreateSlot((u8*)ent, (u8*)(*(void**)(*(u8**)(gTroublescopeState + 4) + off + 4)));
                if (e != NULL) {
                    CharacterSetLimb(*(u8**)(gTroublescopeState + 0xC), i, NULL);
                    CharacterSetLimb(*(u8**)(gTroublescopeState + 0xC), i, (u8*)e);
                    u8* body = *(u8**)(*(u8**)(gTroublescopeState + 0xC) + off + 0xC50);
                    if (body != NULL) {
                        Entity_CompositeCharacterPart_SetActive(body, 1, 0);
                        u8* body2 = *(u8**)(*(u8**)(gTroublescopeState + 0xC) + off + 0xC50);
                        *(u32*)(body2 + 0x15C) |= 0x400000;
                    }
                }
                *(void**)(*(u8**)(gTroublescopeState + 0xC) + off + 0xC6C) = NULL;
            }
        }
        for (i = 0; i < gCombatPartZonesRequested; i++) gCombatPartZoneLoaded[i] = 0;
        gCombatPartZonesRequested = 0;
        if (*(s32*)(gTroublescopeState + 0x10) == *(s32*)(gTroublescopeState + 0x14)) *(s32*)(gTroublescopeState + 0x1C) = 1;
    }
    u8* obj = *(u8**)(gTroublescopeState + 8);
    if (obj != NULL) {
        f32 x = *(f32*)(obj + 0x14);
        f32 y = *(f32*)(obj + 0x18);
        f32 z = *(f32*)(obj + 0x1C);
        void* anim = EntityHandle_Resolve(obj + 0x140, 0);
        if (anim != NULL && fn_8004E300(anim, 1) == 0xD) {
            x += lbl_80346020[0];
            y += lbl_80346020[1];
            z += lbl_80346020[2];
        }
        obj = *(u8**)(gTroublescopeState + 8);
        *(f32*)(obj + 0x68) = x;
        *(f32*)(obj + 0x6C) = y;
        *(f32*)(obj + 0x70) = z;
        obj = *(u8**)(gTroublescopeState + 8);
        (*(UIElemNotifyFn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x18);
    }
}

// 0x8001F4FC
// Moves the selection by a0 (wrapping over the part count at +0x18) and refreshes the "n/m" label.
void Troublescope_IncCreature(s32 a0) {
    u8* st = gTroublescopeState;
    if (st == NULL) return;
    *(s32*)(st + 0x14) = *(s32*)(st + 0x10);
    s32 idx = *(s32*)(st + 0x10) + a0;
    *(s32*)(st + 0x10) = idx;
    s32 count = *(s32*)(st + 0x18);
    if (idx >= count) {
        idx = idx % count;
        *(s32*)(st + 0x10) = idx;
    }
    while (idx < 0) {
        idx += *(s32*)(st + 0x18);
        *(s32*)(st + 0x10) = idx;
    }
    u8* save = gSaveSystem;
    *(u32*)(st + 0x4) = *(u32*)(save + 0xA30 + idx * 4);
    SysSprintf((char*)(st + 0x34), "%d/%d", *(s32*)(st + 0x10) + 1, *(s32*)(st + 0x18));
    *(s32*)(st + 0x1C) = 0;
    *(s32*)(st + 0x20) = 0;
}

// 0x8001F6A4
void fn_8001F6A4(u8* arg0) {
    u8* temp;
    u8* sub;

    *(void**)(arg0 + 0x8) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0x2C7D4AEAu);
    gCombatPartZoneLoaded[0] = 0;
    gCombatPartZoneLoaded[1] = 0;
    gCombatPartZoneLoaded[2] = 0;
    gCombatPartZoneLoaded[3] = 0;
    gCombatPartZoneLoaded[4] = 0;
    gCombatPartZonesExpected = 5;
    gCombatPartZonesRequested = 0;
    if (*(void**)(arg0 + 0xC) == NULL) {
        temp = (u8*)CharacterFind((s32)0x4CF9FE5B);
        *(u8**)(arg0 + 0xC) = temp;
        if (temp != NULL) {
            if (*(u8**)(arg0 + 0x4) != NULL) {
                CharacterSetMonster(temp, *(u8**)(arg0 + 0x4));
                CharacterBuildFighter(*(void**)(arg0 + 0xC), 1, 0);
                gCombatPartZonesExpected = 5;
            }
            sub = *(u8**)(arg0 + 0x8);
            if (sub != NULL) {
                UIEntity_SwapEntity(sub, *(void**)(arg0 + 0xC));
                sub = *(u8**)(arg0 + 0x8);
                ((void (*)(void*, s32))(*(void**)(*(u8**)(sub + 0x138) + 0x2C)))(sub, 0x1A);
            }
        }
        *(s32*)(arg0 + 0x20) = 1;
    }
}

// 0x8001F7BC
ScriptValue Troublescope_GetMonsterName(void) {
    u8* st = gTroublescopeState;
    if (st != NULL && *(u32*)(st + 0x4) != 0) {
        MonsterGetName(TsHandle(*(u32*)(st + 0x4)), (char*)(st + 0x24), 0x10);
        return (ScriptValue)(st + 0x24);
    }
    return 0;
}


// 0x8001FC20
void Troublescope_UnLoadPartImage(void) {
    u8* img = gTroublescopePartImage;
    if (img == NULL) return;
    s32 refs = *(s32*)(img + 0x24) - 1;
    *(s32*)(img + 0x24) = refs;
    if (refs == 0) TextureRelease(img);
    gTroublescopePartImage = NULL;
}

// 0x800232A4
s32 DiggingRockAbsent(void) {
    return *(u8*)(fn_80021750() + 0xBC) == 0;
}

// 0x80023344
s32 DiggingRockCrushed(void) {
    // Same test as DiggingRockAbsent in the original (identical asm).
    return *(u8*)(fn_80021750() + 0xBC) == 0;
}

// 0x80023414
void DiggingClearRockGraphic(void) {
    u8* p = fn_80021750();
    void* sets = ScreenSetsCurrent(gScreenSets);
    if (*(u32*)sets != kSetNewDigging) {
        return;
    }
    void* elemA = ScreenSetFindElement(sets, 0xDE8244C0u);
    void* elemB = ScreenSetFindElement(sets, 0x478B157Au);
    s32 state = *(s32*)(p + 0xE8);
    if (state == 1 || state == 3) {
        (*(void (**)(void*, s32))(*(u8**)((u8*)elemA + 0x138) + 0x30))(elemA, 2);
    } else if (state == 2) {
        (*(void (**)(void*, s32))(*(u8**)((u8*)elemB + 0x138) + 0x30))(elemB, 2);
    }
}

// 0x800234FC
void DiggingPlayThrustAnim(void) {
    u8* p = fn_80021750();
    s32 state = *(s32*)(p + 0xE8);
    if (state == 1) {
        UIElement_PlayUIAnim(kShovelElem, 0x2B13D2BDu);
    } else if (state >= 2 && state <= 4) {
        UIElement_PlayUIAnim(kShovelElem, 0xA8E25FA8u);
    }
}

// 0x800235A0
void DiggingPlayLiftAnim(void) {
    u8* p = fn_80021750();
    s32 state = *(s32*)(p + 0xE8);
    if (state == 1) {
        UIElement_PlayUIAnim(kShovelElem, 0xB324F8EFu);
    } else if (state >= 2 && state <= 4) {
        UIElement_PlayUIAnim(kShovelElem, 0x4DE8B1EAu);
    }
}

// 0x80023644
void DiggingPlayHitAnim(void) {
    u8* p = fn_80021750();
    s32 state = *(s32*)(p + 0xE8);
    if (state == 1) {
        UIElement_PlayUIAnim(kShovelElem, 0x9FB619A1u);
    } else if (state == 2 || state == 3) {
        UIElement_PlayUIAnim(kShovelElem, 0x06977454u);
    }
}

// 0x800236CC
void DiggingPlayClangAnim(void) {
    u8* p = fn_80021750();
    s32 state = *(s32*)(p + 0xE8);
    if (state == 1) {
        UIElement_PlayUIAnim(kShovelElem, 0x7272C9A6u);
    } else if (state == 2 || state == 3) {
        UIElement_PlayUIAnim(kShovelElem, 0x7AC453D4u);
    }
}

// 0x80023754
void DiggingPlayDirtAnim(void) {
    u8* p = fn_80021750();
    void* sets = ScreenSetsCurrent(gScreenSets);
    u32 h1 = StringHash(lbl_80355A08);
    void* el = ScreenSetFindElement(sets, h1);
    (*(void (**)(void*, s32))(*(u8**)((u8*)el + 0x138) + 0x2C))(el, 2);
    DiggingPlayDirtFling(p);
    u32 anim = StringHash(lbl_80355A18);
    UIElement_PlayUIAnim(h1, anim);
}

// 0x800237F8
void SetDirtPile(void) {
    DiggingSetDirtPileFlag(fn_80021750());
}

// 0x8002381C
void ResetDirtPile(void) {
    DiggingResetDirtPile(fn_80021750());
}

// 0x80023840
s32 ShovelDirection(void) {

    return DiggingShovelDirection(fn_80021750());  // r3 (the pointer) passes straight through
}

// 0x80023864
void fn_80023864(void) {
    u8* g = lbl_803C4CB8;
    *(f32*)(g + 0x0) = lbl_805FC920;
    *(f32*)(g + 0x4) = lbl_805FC924;
    *(f32*)(g + 0x8) = lbl_805FC920;
}

// 0x80023884
// Constructor of the digging-minigame controller (UI_MSA_NewDigging): clears state, sets up
// three sub-objects, picks a random target slot, finds the "diggingA" zone object.
u8* DiggingChallenge_Init(u8* p) {
    Challenge_Init(p, 0, 0x9A5E553B);
    *(s32*)(p + 0x90) = 0;
    *(void**)(p + 4) = gGraveDiggingVtable;
    *(s32*)(p + 0x94) = 0;
    *(s32*)(p + 0x98) = 0;
    *(s32*)(p + 0x9C) = 0;
    *(s32*)(p + 0xA0) = 0;
    *(s32*)(p + 0xA4) = 0;
    *(s32*)(p + 0xA8) = 0;
    *(s32*)(p + 0xB8) = 0;
    *(u8*)(p + 0xBC) = 0;
    *(s32*)(p + 0xC0) = 0;
    *(s32*)(p + 0xC4) = 0;
    *(f32*)(p + 0xC8) = 0.0f;
    *(f32*)(p + 0xCC) = 0.0f;
    *(f32*)(p + 0xD0) = 0.0f;
    *(f32*)(p + 0xD4) = 0.0f;
    *(f32*)(p + 0xD8) = 0.0f;
    *(f32*)(p + 0xDC) = 0.0f;
    *(f32*)(p + 0xE0) = 0.0f;
    *(u8*)(p + 0xE4) = 0;
    *(s32*)(p + 0xE8) = 0;
    *(s32*)(p + 0xEC) = 0;
    *(s32*)(p + 0xF4) = 0;
    *(s32*)(p + 0xF8) = 0;
    *(u8*)(p + 0xFC) = 0;
    *(u8*)(p + 0xFD) = 0;
    *(s32*)(p + 0x100) = 0;
    *(u8*)(p + 0x110) = 0;
    AxialDirectionSpikeRecognizer_Construct(p + 0x114, *(s32*)(gScriptCtx + 0x38));
    AxialDirectionSpikeRecognizer_Construct(p + 0x598, *(s32*)(gScriptCtx + 0x38));
    ScreenspacePositionDetector_Construct(p + 0xA1C, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0xAD8) = 0;
    Vec2Array_Init(p + 0xAE0);
    *(u8*)(p + 0xAEC) = 0;
    *(u8*)(p + 0xAED) = 0;
    *(s32*)(p + 0xAF0) = 0;
    *(s32*)(p + 0xAF4) = 0;
    *(s32*)(p + 0xAF8) = 0;
    *(s32*)(p + 0xAFC) = 0;
    *(u8*)(p + 0xB10) = 0;
    *(u8*)(p + 0xB11) = 0;
    (*(void**)&gDiggingChallenge) = p;
    gChallengeMusicHash = 0x6DBCBC22;
    *(void**)(p + 0xADC) = fn_8032F028(MemAllocSmall(4 * 0xC + 0x10), (void*)Vec2Array_Init, (void*)Vec2Array_Delete, 0xC, 4);
    *(s32*)(p + 0xE8) = 4;
    *(s32*)(p + 0xF8) = 0x17 / 4 + 1;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0xA1C);
    *(s32*)(p + 0x1AC) = 1;
    *(f32*)(p + 0x1B0) = 0.0f;
    *(f32*)(p + 0x1B4) = -1.0f;
    *(f32*)(p + 0x1B8) = 0.0f;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x114);
    *(s32*)(p + 0x630) = 0;
    *(f32*)(p + 0x634) = 0.0f;
    *(f32*)(p + 0x638) = -1.0f;
    *(f32*)(p + 0x63C) = 0.0f;
    *(f32*)(p + 0x62C) = 0.00001f;
    fn_801F8FA0(p + 0x598, 1e-7f);
    fn_801F8F34(p + 0x598, 0.000001f);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x598);
    u8* g = (u8*)(*(void**)&gDiggingChallenge);
    *(s32*)(g + 0xEC) = *(s32*)(g + 0xF8);
    *(s32*)(g + 0xF0) = (*(s32*)(g + 0xEC) * *(s32*)(g + 0xE8)) / 2;
    g = (u8*)(*(void**)&gDiggingChallenge);
    *(u8*)(g + 0xBC) = 0;
    *(u8*)(g + 0xBD) = 1;
    s32 r = rand();
    *(s32*)(g + 0xF4) = *(s32*)(g + 0xF0) - r % 8;
    *(s32*)(g + 0xC0) = 6;
    *(u8*)((u8*)(*(void**)&gDiggingChallenge) + 0xBC) = 0;
    g = (u8*)(*(void**)&gDiggingChallenge);
    *(s32*)(g + 0xEC) = *(s32*)(g + 0xF8);
    if (*(s32*)(g + 0xF4) == *(s32*)(g + 0xEC)) {
        *(s32*)(g + 0xEC) += 1;
    }
    FindZoneObj((u8**)(p + 0xB8), 0xC31382E0u);  // "diggingA"
    *(f32*)(p + 0x104) = 1.0f;
    *(f32*)(p + 0x108) = 0.0f;
    *(f32*)(p + 0x10C) = 0.0f;
    fn_80075264(p, 0x3CB);
    *(s32*)(p + 8) = 0x32F;
    *(s32*)(p + 0xC) = 0x330;
    *(u32*)(p + 0x30) = 0xB12612F7u;
    *(u32*)(p + 0x34) = 0x282F434Du;
    return p;
}

// 0x80023C18
// Destructor of the catch minigame object: clears its state, releases its sub-objects and
// the owned buffer, then frees the object itself when del > 0.
u8* DiggingChallenge_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = (void*)gGraveDiggingVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0xA1C);
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x114);
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x598);
        (*(void**)&gDiggingChallenge) = NULL;
        *(s32*)(arg0 + 0x90) = 0;
        *(s32*)(arg0 + 0x94) = 0;
        *(s32*)(arg0 + 0x98) = 0;
        *(s32*)(arg0 + 0x9C) = 0;
        *(s32*)(arg0 + 0xA0) = 0;
        *(s32*)(arg0 + 0xA4) = 0;
        *(s32*)(arg0 + 0xA8) = 0;
        fn_8032F358(*(u8**)(arg0 + 0xADC), (void*)Vec2Array_Delete);
        // Owned buffer at +0xAF4 (its size slot at +0xAF8 is cleared before the free).
        if (*(void**)(arg0 + 0xAF4) != NULL) {
            u8* buf = *(u8**)(arg0 + 0xAF4);
            *(s32*)(arg0 + 0xAF8) = 0;
            operator_delete(buf);
        }
        Vec2Array_Delete(arg0 + 0xAE0, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0xA1C, -1);
        AxialDirectionSpikeRecognizer_Delete(arg0 + 0x598, -1);
        AxialDirectionSpikeRecognizer_Delete(arg0 + 0x114, -1);
        Challenge_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x80023D70
extern "C" void DiggingChallenge_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

extern "C" {
// 0x80023D74
// Rebuilds the marker element pointers of the screen (3 groups of Marker%c_%d, then 10 MarkerT_%d).
void DiggingChallenge_FindMarkers(u8* arg0) {
    fn_800222F0();
    void* sets = ScreenSetsCurrent(gScreenSets);
    // The 12-byte stack copy of lbl_803476F0 made by the original is dead (the buffer is
    // overwritten by SysSprintf), so it is not reproduced.
    s32 off = 0;
    for (s32 g = 0; g < 4; g++) {
        s32 count = (g == 2) ? 7 : 6;
        for (s32 k = 0; k < count; k++) {
            char buf[0x20];
            SysSprintf(buf, lbl_80355A28, 0x41 + g, k);
            void* el = ScreenSetFindElement(sets, StringHash(buf));
            Vec2Array_PushBack(*(u8**)(arg0 + 0xADC) + off, (u8*)el + 0x68);
        }
        off += 0xC;
    }
    for (s32 k = 0; k < 10; k++) {
        char buf[0x20];
        SysSprintf(buf, lbl_80355A34, k);
        void* el = ScreenSetFindElement(sets, StringHash(buf));
        Vec2Array_PushBack(arg0 + 0xAE0, (u8*)el + 0x68);
    }
}

// 0x80023F18
// Caches the screen elements used by the treasure-dig view and copies the dust cloud transform.
void DiggingChallenge_CacheElements(u8* arg0) {
    HudSendEvent(*(void**)(*(u8**)(*(u8**)(arg0 + 0xB8) + 0xA4)), (s32)0xF15918A6, 0, 0);
    void* sets = ScreenSetsCurrent(gScreenSets);
    // The 0x80-byte stack copy of lbl_80347700 is dead (SysSprintf overwrites the buffer) and is omitted.
    for (s32 i = 0; i < 3; i++) {
        char buf[0x20];
        SysSprintf(buf, lbl_80355A40, i + 1);
        // NOTE: packed 4-byte pointer slots (stride 4 in the asm).
        *(void**)(arg0 + 0xAC + i * 4) = ScreenSetFindElement(sets, StringHash(buf));
    }
    *(void**)(arg0 + 0x90) = ScreenSetFindElement(sets, 0x0A7964E0);
    *(void**)(arg0 + 0x100) = ScreenSetFindElement(sets, 0xA5EF21B9);
    *(void**)(arg0 + 0x98) = ScreenSetFindElement(sets, 0xDE8244C0);
    *(void**)(arg0 + 0x9C) = ScreenSetFindElement(sets, 0x478B157A);
    *(void**)(arg0 + 0x94) = *(void**)(arg0 + 0x98);
    *(void**)(arg0 + 0xA0) = ScreenSetFindElement(sets, 0x43040F35);
    *(void**)(arg0 + 0xA4) = ScreenSetFindElement(sets, 0xDA0D5E8F);
    *(void**)(arg0 + 0xA8) = ScreenSetFindElement(sets, 0xAD0A6E19);
    DiggingChallenge_ShowRound(arg0);
    u32 h = StringHash(lbl_80355A60);
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), h);
    *(f32*)(arg0 + 0xC8) = *(f32*)(el + 0x80);
    *(f32*)(arg0 + 0xCC) = *(f32*)(el + 0x84);
    *(f32*)(arg0 + 0xD0) = *(f32*)(el + 0x88);
    *(f32*)(arg0 + 0xD4) = *(f32*)(el + 0x8C);
    *(f32*)(arg0 + 0xD8) = *(f32*)(el + 0x74);
    *(f32*)(arg0 + 0xDC) = *(f32*)(el + 0x78);
    *(f32*)(arg0 + 0xE0) = *(f32*)(el + 0x7C);
    DiggingChallenge_BuildDirtDistances(arg0);
}

// 0x800240E8
// Per-frame catch-pointer logic: resets the pointer object's four colour floats to 1.0, then
// sends the hit/miss events depending on whether the pointer is over the target box (mode 1) or
// idle; also steers the bounce direction at +0x104 and counts bounces at +0xAF0.
void DiggingChallenge_UpdatePointer(u8* arg0) {
    f32 v1[3];
    f32 v2[3];
    u8* ptr = *(u8**)(arg0 + 0x90);
    f32 one = lbl_805FC93C;
    *(f32*)(ptr + 0x80) = one;
    *(f32*)(ptr + 0x84) = one;
    *(f32*)(ptr + 0x88) = one;
    *(f32*)(ptr + 0x8C) = one;
    ptr = *(u8**)(arg0 + 0x90);
    if (*(s32*)(ptr + 0x10) != 0) {
        if (*(u8*)(arg0 + 0xBC) == 1) {
            u8* box = *(u8**)(arg0 + 0x94);
            f32 hw = *(f32*)(box + 0x74) * lbl_805FC944;
            f32 cx = *(f32*)(box + 0x68);
            f32 hh = *(f32*)(box + 0x78) * lbl_805FC944;
            f32 cy = *(f32*)(box + 0x6C);
            f32 px = *(f32*)(ptr + 0x68);
            s32 inside;
            if (px < cx - hw || px > cx + hw) {
                inside = 0;
            } else {
                f32 py = *(f32*)(ptr + 0x6C);
                if (py < cy - hh || py > cy + hh) inside = 0;
                else inside = 1;
            }
            if (inside != 0) {
                EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x1232869Bu, 0, 0, 1, 0);
                if (*(u8*)(arg0 + 0xAEC) != 0) *(u8*)(arg0 + 0xAEC) = 0;
            }
        }
    } else {
        if (*(u8*)(arg0 + 0xAEC) != 0) {
            EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x3EADFCE2u, 0, 0, 1, 0);
            *(u8*)(arg0 + 0xAEC) = 0;
        }
        if (*(u8*)(arg0 + 0xFC) == 0) {
            u8* cur = *(u8**)(arg0 + 0x90);
            u8* el = *(u8**)(arg0 + 0x100);
            f32 x = *(f32*)(cur + 0x68);
            f32 y = *(f32*)(cur + 0x6C);
            f32 z = *(f32*)(cur + 0x70);
            *(f32*)(el + 0x68) = x;
            *(f32*)(el + 0x6C) = y;
            *(f32*)(el + 0x70) = z - lbl_805FC93C;
            el = *(u8**)(arg0 + 0x100);
            // the asm leaves the position in f1..f3 / r5 as extra (unused) call arguments
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
            el = *(u8**)(arg0 + 0x100);
            if (*(u8*)(arg0 + 0xFD) != 0) {
                (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            } else {
                (*(VFnInt*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
            }
            s32 flags = 1;
            if (*(u8*)(arg0 + 0x1A4) != 0) {
                f32 t = *(f32*)(arg0 + 0x1A8);
                if (t > lbl_805FC928) *(f32*)(arg0 + 0x11C) = t;
            }
            if (*(u8*)(arg0 + 0x1A4) != 0) {
                MultidirectionalSpikeRecognizer_PickDirection(v1, arg0 + 0x114, 0);
                if (v1[1] < lbl_805FC928) flags = 1 | 2;
            }
            if (*(u8*)(arg0 + 0x628) != 0) {
                f32 t = *(f32*)(arg0 + 0x62C);
                if (t > lbl_805FC928) *(f32*)(arg0 + 0x5A0) = t;
            }
            if (*(u8*)(arg0 + 0x628) != 0) {
                MultidirectionalSpikeRecognizer_PickDirection(v2, arg0 + 0x598, 0);
                if (v2[0] < lbl_805FC928) flags |= 4;
                else flags |= 8;
            }
            if (flags & 2) {
                EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x23E85CACu, 0, 0, 1, 0);
                *(u8*)(arg0 + 0xAEC) = 1;
            }
            u8 active = *(u8*)(arg0 + 0xAED);
            if (active == 0 && (flags & 0xC)) {
                if (*(u8*)(arg0 + 0xBC) == 0) {
                    f32 neg = lbl_805FC92C;
                    *(f32*)(arg0 + 0x104) = *(f32*)(arg0 + 0x104) * neg;
                    *(f32*)(arg0 + 0x108) = *(f32*)(arg0 + 0x108) * neg;
                    *(f32*)(arg0 + 0x10C) = *(f32*)(arg0 + 0x10C) * neg;
                }
                f32 dir = *(f32*)(arg0 + 0x104);
                s32 nearZero = 0;
                if (dir > lbl_805FC948 && dir < lbl_805FC94C) nearZero = 1;
                if (nearZero == 0) {
                    dir = *(f32*)(arg0 + 0x104);
                    u8* p = *(u8**)(arg0 + 0x90);
                    f32 w = *(f32*)(p + 0x74);
                    if (dir < lbl_805FC928) {
                        if (w > lbl_805FC928) *(f32*)(p + 0x74) = lbl_805FC92C * w;
                    } else if (dir > lbl_805FC928 && w < lbl_805FC928) {
                        *(f32*)(p + 0x74) = lbl_805FC92C * w;
                    }
                    p = *(u8**)(arg0 + 0x90);
                    (*(VFnInt*)(*(u8**)(p + 0x138) + 0x2C))(p, 0x18);
                    EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x77CDDFC7u, 0, 0, 1, 0);
                    s32 n = *(s32*)(arg0 + 0xAF0);
                    *(u8*)(arg0 + 0xAED) = 1;
                    *(s32*)(arg0 + 0xAF0) = n + 1;
                }
            } else if (active != 0) {
                EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x4642C5DAu, 0, 0, 1, 0);
                *(u8*)(arg0 + 0xAED) = 0;
            }
        }
    }
}

// 0x80024528
// Update of the digging screen: shows/hides the Treasure and impact elements, handles the
// round state machine (+0xE8 round, +0xEC timer, +0xF4 wait), starts the next dig after a
// random delay and advances to the next round (DiggingChallenge_ShowRound) when the timer runs out.
void DiggingChallenge_Update(u8* arg0, f32 dt) {
    char buf[2000];
    DiggingChallenge_UpdatePointer(arg0);
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (*(u32*)set != kHashNewDigging) return;
    u8* treasure = (u8*)ScreenSetFindElement(set, kHashTreasure);
    ScreenSetFindElement(set, kHashImpact);
    (*(VFnInt*)(*(u8**)(treasure + 0x138) + 0x30))(treasure, 2);
    set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (*(u32*)set == kHashNewDigging) {
        u8* impact = (u8*)ScreenSetFindElement(set, kHashImpact);
        if (*(s32*)(impact + 0x10) == 0) {
            (*(VFnInt*)(*(u8**)(impact + 0x138) + 0x30))(impact, 2);
        }
    }
    if (*(s32*)(arg0 + 0xE8) <= 0) {
        (*(VFnInt*)(*(u8**)(treasure + 0x138) + 0x2C))(treasure, 2);
        if (*(u8*)(arg0 + 0xFC) == 0) {
            *(u8*)(arg0 + 0xFC) = 1;
            for (s32 i = 0; i < 3; i++) {
                u8* el = *(u8**)(arg0 + 0xAC + i * 4);
                (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
                UIParticleEffect_SetVisible(*(u8**)(arg0 + 0xAC + i * 4), 1);
            }
            EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0xC608C842u, 0, 0, 1, 0);
        }
    }
    if (*(f32*)(arg0 + 0x6C) < lbl_805FC928 && *(u8*)(arg0 + 0xFC) == 0) {
        EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x117741C3u, 0, 0, 1, 0);
    }
    if (*(u8*)(arg0 + 0xFC) != 0) return;
    CatchMinigame_UpdateBase(arg0, dt);
    (*(VFnSelf*)(*(u8**)(arg0 + 4) + 0x6C))(arg0);
    if (*(u8*)(arg0 + 0xBC) == 1) {
        EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0xD404827Eu, 0, 0, 1, 0);
    }
    if (*(s32*)(arg0 + 0xF4) <= 0 && *(u8*)(arg0 + 0xBD) == 1 && *(u8*)(arg0 + 0xBC) == 0) {
        s32 round = *(s32*)(arg0 + 0xE8);
        switch (round) {
        case 4:
            *(s32*)(arg0 + 0xC0) = 0;
            break;
        case 3: {
            u8* el = *(u8**)(arg0 + 0x98);
            *(u8*)(arg0 + 0xBC) = 1;
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            *(u8**)(arg0 + 0x94) = *(u8**)(arg0 + 0x98);
            break;
        }
        case 2: {
            u8* el = *(u8**)(arg0 + 0x9C);
            *(u8*)(arg0 + 0xBC) = 1;
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            *(u8**)(arg0 + 0x94) = *(u8**)(arg0 + 0x9C);
            break;
        }
        case 1: {
            u8* el = *(u8**)(arg0 + 0x98);
            *(u8*)(arg0 + 0xBC) = 1;
            *(f32*)(el + 0x6C) = *(f32*)(el + 0x6C) + lbl_805FC950;
            el = *(u8**)(arg0 + 0x98);
            // the asm leaves 15.0f in f1 as an extra (unused) call argument
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
            *(u8**)(arg0 + 0x94) = *(u8**)(arg0 + 0x98);
            break;
        }
        default:
            // r5 still holds the round number here; passed as the variadic argument
            SysSprintf(buf, lbl_80355A6C, round);
            break;
        }
        *(s32*)(arg0 + 0xAF0) = 0;
    }
    if (*(s32*)(arg0 + 0xC0) <= 0) {
        void* el = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), 0xBC4F008Fu);
        if (el != NULL) UIAnimPlayer_SetRate((u8*)el, lbl_805FC954);
        if (*(s32*)(*(u8**)(arg0 + 0x90) + 0x10) == 0) {
            *(u8*)(arg0 + 0xBC) = 0;
            *(u8*)(arg0 + 0xBD) = 1;
            s32 r = rand() % 8;
            *(s32*)(arg0 + 0xC0) = 6;
            *(s32*)(arg0 + 0xF4) = *(s32*)(arg0 + 0xF0) - r;
            EventSend(gEventMgr, *(void**)(arg0 + 0xB8), NULL, 0x1449C953u, 0, 0, 1, 0);
            *(s32*)(arg0 + 0xC4) = *(s32*)(arg0 + 0xC4) + 1;
        }
    }
    if (*(s32*)(arg0 + 0xEC) <= 0 && *(u8*)(arg0 + 0xBC) == 0) {
        s32 wait = *(s32*)(arg0 + 0xF8);
        *(s32*)(arg0 + 0xE8) = *(s32*)(arg0 + 0xE8) - 1;
        *(s32*)(arg0 + 0xEC) = wait;
        if (*(s32*)(arg0 + 0xF4) == wait) *(s32*)(arg0 + 0xEC) = wait + 1;
        DiggingChallenge_ShowRound(arg0);
    }
}

// 0x80024958
// Round-slot highlight: depending on the mode at +0xE8 (4/3/2/other) shows one of the slot
// elements (+0x98..+0xA8) via virtual slot 0x2C and hides the rest (slot 0x30), stores the
// selection index at +0xAD8, nudges the header element's value at +0x6C by a constant, then
// refreshes it.
void DiggingChallenge_ShowRound(u8* arg0) {
    s32 mode = *(s32*)(arg0 + 0xE8);
    u8* el;
    switch (mode) {
    case 4:
        el = *(u8**)(arg0 + 0xA0);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        el = *(u8**)(arg0 + 0xA4);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA8);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        *(s32*)(arg0 + 0xAD8) = 0;
        break;
    case 3:
        el = *(u8**)(arg0 + 0xA0);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA4);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        el = *(u8**)(arg0 + 0xA8);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0x98);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        *(s32*)(arg0 + 0xAD8) = 1;
        el = *(u8**)(arg0 + 0x90);
        *(f32*)(el + 0x6C) = lbl_805FC958 + *(f32*)(el + 0x6C);
        break;
    case 2:
        el = *(u8**)(arg0 + 0xA0);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA4);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA8);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        el = *(u8**)(arg0 + 0x9C);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        *(s32*)(arg0 + 0xAD8) = 2;
        el = *(u8**)(arg0 + 0x90);
        *(f32*)(el + 0x6C) = lbl_805FC958 + *(f32*)(el + 0x6C);
        break;
    case 1:
    case 0:
        el = *(u8**)(arg0 + 0xA0);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA4);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        el = *(u8**)(arg0 + 0xA8);
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        *(s32*)(arg0 + 0xAD8) = 3;
        el = *(u8**)(arg0 + 0x90);
        *(f32*)(el + 0x6C) = lbl_805FC958 + *(f32*)(el + 0x6C);
        break;
    default:
        break;
    }
    el = *(u8**)(arg0 + 0x90);
    (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
}
}

// 0x80024BC4
extern "C" void DiggingChallenge_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80024BC8
extern "C" void DiggingChallenge_ClearResult(void) {
    Challenge_ClearResult();
}

// 0x80024BCC
extern "C" void fn_80024BCC(void) {
    fn_80022390();
}

// 0x80024BD0
extern "C" void fn_80024BD0(void) {
    fn_800223D8();
}

// 0x80024BD4
extern "C" void fn_80024BD4(void) {
    fn_8002238C();
}

// 0x80024BD8
extern "C" void fn_80024BD8(void) {
    fn_800223D4();
}

extern "C" {
// 0x80024BDC
// Registers the script callbacks of this minigame (type 0x1D = query, 0x4E = action).
s32 RegisterDiggingScriptFuncs(void) {
    RegisterScriptFunc("DiggingRockAbsent", 0x1d, (void*)DiggingRockAbsent);
    RegisterScriptFunc("DiggingRockPresent", 0x1d, (void*)DiggingRockPresent);
    RegisterScriptFunc("DiggingRockIntact", 0x1d, (void*)DiggingRockIntact);
    RegisterScriptFunc("DiggingRockCrushed", 0x1d, (void*)DiggingRockCrushed);
    RegisterScriptFunc("DiggingCheckChallengeFinished", 0x1d, (void*)DiggingCheckChallengeFinished);
    RegisterScriptFunc("ShovelDirection", 0x1d, (void*)ShovelDirection);
    RegisterScriptFunc("DiggingDecrementScoop", 0x4e, (void*)DiggingDecrementScoop);
    RegisterScriptFunc("DiggingDecrementRock", 0x4e, (void*)DiggingDecrementRock);
    RegisterScriptFunc("DiggingClearRockGraphic", 0x4e, (void*)DiggingClearRockGraphic);
    RegisterScriptFunc("DiggingPlayThrustAnim", 0x4e, (void*)DiggingPlayThrustAnim);
    RegisterScriptFunc("DiggingPlayLiftAnim", 0x4e, (void*)DiggingPlayLiftAnim);
    RegisterScriptFunc("DiggingPlayHitAnim", 0x4e, (void*)DiggingPlayHitAnim);
    RegisterScriptFunc("DiggingPlayClangAnim", 0x4e, (void*)DiggingPlayClangAnim);
    RegisterScriptFunc("DiggingPlayDirtAnim", 0x4e, (void*)DiggingPlayDirtAnim);
    RegisterScriptFunc("DiggingOutputTest", 0x4e, (void*)DiggingOutputTest);
    RegisterScriptFunc("PrintIdle", 0x4e, (void*)PrintIdle);
    RegisterScriptFunc("SetDirtPile", 0x4e, (void*)SetDirtPile);
    RegisterScriptFunc("ResetDirtPile", 0x4e, (void*)ResetDirtPile);
    RegisterScriptFunc("DiggingSetDustCloud", 0x4e, (void*)DiggingSetDustCloud);
    return RegisterScriptFunc("DiggingPlayDirtFallingAnim", 0x4e, (void*)DiggingPlayDirtFallingAnim);
}
}

// 0x80024D98
extern "C" void DiggingSetDirtPileFlag(u8* a3) {
    *(u8*)(a3 + 0xFD) = 1;
}

extern "C" {
// 0x80024E90
// Clears the flag at +0xFD and forwards to the vfunc at 0x30 of the sub-object's vtable (arg 0x1A).
void DiggingResetDirtPile(u8* arg0) {
    *(u8*)(arg0 + 0xFD) = 0;
    u8* o = *(u8**)(arg0 + 0x100);
    VcallObjInt fn = *(VcallObjInt*)(*(u8**)(o + 0x138) + 0x30);
    fn(o, 0x1A);
}

// 0x80024EB0
// Classifies the value at +0x104 against zero: 0 if negative, 1 if positive, 2 if zero.
s32 DiggingShovelDirection(u8* arg0) {
    f32 v = *(f32*)(arg0 + 0x104);
    if (v < lbl_805FC928) {
        return 0;
    }
    if (v > lbl_805FC928) {
        return 1;
    }
    return 2;
}

// 0x80024EDC
void DiggingPlayDirtFling(u8* arg0) {
    // Two vectors handed to DiggingSpawnDirtParticles (a38 = scaled offsets, a48 = base positions).
    f32 a38[4];
    f32 a48[4];
    u8* r6 = *(u8**)(arg0 + 0x90);
    f32 f104 = *(f32*)(arg0 + 0x104);
    f32 f10 = lbl_805FC95C * f104;

    a38[0] = f104 * lbl_805FC960;
    a38[1] = *(f32*)(arg0 + 0x108) * lbl_805FC964;
    a38[2] = *(f32*)(arg0 + 0x10C) * lbl_805FC928;

    a48[0] = *(f32*)(r6 + 0x68) + f10;
    a48[1] = *(f32*)(r6 + 0x6C) + lbl_805FC928;
    a48[2] = *(f32*)(r6 + 0x70) + lbl_805FC928;
    a48[3] = lbl_805FC93C + lbl_805FC928;

    DiggingSpawnDirtParticles(arg0, a48, a38);
}

// 0x80024FA0
// Starts the dirt-fling element and plays its fall animation.
void DiggingPlayDirtFallingAnim(void) {
    f32 sp48[4];   // {x, y, 0, 1}: DiggingSpawnDirtParticles reads four floats (lbl_805FC93C = 1.0f is the fourth)
    f32 sp38[3];
    u8* g = (u8*)(*(void**)&gDiggingChallenge);
    f32 a = *(f32*)(g + 0xaac);
    f32 b = *(f32*)(g + 0xab0);
    f32 hw = 0.5f * (f32)gScreenWidth;
    f32 hh = 0.5f * (f32)gScreenHeight;
    f32 x = hw + hw * (*(f32*)(g + 0xacc) * a);
    f32 y = hh + hh * (*(f32*)(g + 0xad0) * b);
    sp48[0] = x;
    sp48[1] = y;
    sp48[2] = 0.0f;
    sp48[3] = 1.0f;
    sp38[0] = 0.0f;
    sp38[1] = 100.0f;
    sp38[2] = 0.0f;
    DiggingSpawnDirtParticles(g, sp48, sp38);
    void* gs = gScreenSets;
    u32 elem = StringHash("dirt_fling");
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gs), elem);
    CallSlot2C(el, 2);
    u32 anim = StringHash("dirt_fling_anim");
    UIElement_PlayUIAnim(StringHash("dirt_fling"), anim);
}

// 0x80077BC8
s32 WeldingOverPlate(u8* arg0) {
    return fn_8007B318(*(u8**)(arg0 + 0x10)) == 0;
}

// 0x8008C900
// Status of the brazier wand: -1 without a wand object (+0x378), 0 when it is busy (state 1),
// 3 when the owner state (+0x35C) is 0x32, 2 when the wand's target (+0x268) or the other
// target (+0x374) differs from the owner (+0x370), else 1.
s32 BrazierWandGetWandStatus(void* a0) {
    u8* p = (u8*)a0;
    if (*(u8**)(p + 0x378) == NULL) return -1;
    if (fn_8008D254(*(u8**)(p + 0x378)) == 1) return 0;
    if (fn_8008D254(*(u8**)(p + 0x378)) != 0) return -1;
    if (*(s32*)(p + 0x35C) == 0x32) return 3;
    s32 target = *(s32*)(*(u8**)(p + 0x378) + 0x268);
    if (target != 0 && target != *(s32*)(p + 0x370)) return 2;
    s32 other = *(s32*)(p + 0x374);
    if (other != 0 && other != *(s32*)(p + 0x370)) return 2;
    return 1;
}

// 0x8008C9D8
void fn_8008C9D8(void) {
    *(f32*)(lbl_803C6A08 + 0x0) = lbl_805FD9B0;
    *(f32*)(lbl_803C6A08 + 0x4) = lbl_805FD9B4;
    *(f32*)(lbl_803C6A08 + 0x8) = lbl_805FD9B0;
}

// 0x8008C9F8
void* BrazierBowl_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)p = gEntityBrazierBowlVtable;
    *(s32*)(p + 0x264) = 0;
    *(f32*)(p + 0x268) = 0.0f;
    return obj;
}

// 0x8008CA44
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* BrazierBowl_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}
}

// 0x8008CAA4
extern "C" void BrazierBowl_Init(u8* a3) {
    f32 t0 = lbl_805FDA08;
    *(s32*)(a3 + 0x264) = 0;
    *(f32*)(a3 + 0x268) = t0;
}

extern "C" {
// 0x8008CAC0
// If v differs from the stored value at +0x268, stores it and sends event 0xFCEB7453 to the event manager.
void BrazierBowl_SetFireLevel(u8* p, f32 v) {
    if (v == *(f32*)(p + 0x268)) return;
    *(f32*)(p + 0x268) = v;
    EventSend(gEventMgr, p, NULL, 0xFCEB7453u, 0, 0, 1, 0);
}

// 0x8008CB28
// Fire size class from the bowl's fire amount (+0x268): 0 up to 15, 1 up to 70, else 2.
s32 BrazierBowlGetFireSize(void* a0) {
    f32 fire = *(f32*)((u8*)a0 + 0x268);
    if (fire <= 15.0f) return 0;
    if (fire <= 70.0f) return 1;
    return 2;
}

// 0x8008CB64
// Explosion size class from the bowl's level (+0x264): 0 up to 1, 1 for 2..3, 2 from 4.
s32 BrazierBowlGetExplosionSize(void* a0) {
    s32 level = *(s32*)((u8*)a0 + 0x264);
    if (level <= 1) return 0;
    return level >= 4 ? 2 : 1;
}

// 0x8008CB90
void fn_8008CB90(void) {
    *(f32*)(lbl_803C6A18 + 0x0) = lbl_805FDA08;
    *(f32*)(lbl_803C6A18 + 0x4) = lbl_805FDA14;
    *(f32*)(lbl_803C6A18 + 0x8) = lbl_805FDA08;
}

// 0x8008CBB0
void* BrazierSymbol_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)p = gEntityBrazierSymbolVtable;
    *(s32*)(p + 0x264) = -1;
    *(s32*)(p + 0x26C) = 1;
    *(u8*)(p + 0x274) = 0;
    *(f32*)(p + 0x278) = 0.0f;
    *(s32*)(p + 0x280) = 0;
    *(s32*)(p + 0x284) = 0;
    *(s32*)(p + 0x288) = 0;
    *(f32*)(p + 0x28C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(f32*)(p + 0x29C) = 0.0f;
    *(f32*)(p + 0x2A0) = 0.0f;
    *(f32*)(p + 0x2A4) = 0.0f;
    *(f32*)(p + 0x2A8) = 0.0f;
    *(f32*)(p + 0x2AC) = 1.0f;
    *(f32*)(p + 0x2B0) = 0.0f;
    *(f32*)(p + 0x2B4) = 0.0f;
    *(u8*)(p + 0x2D0) = 0;
    *(f32*)(p + 0x2D4) = 1.0f;
    *(s32*)(p + 0x2D8) = 0;
    *(s32*)(p + 0x2DC) = 0;
    *(s32*)(p + 0x304) = 0;
    *(f32*)(p + 0x308) = 0.0f;
    *(u8*)(p + 0x310) = 0;
    return obj;
}

// 0x8008CC64
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* BrazierSymbol_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8008CCC4
// Resets the display state: scale 1 on the object, node moved to (0, -5, -5), vectors cleared.
void BrazierSymbol_ResetDisplay(u8* arg0) {
    f32 s = 1.0f;
    *(s32*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x2D0) = 0;
    if (s < 0.0f) s = 0.0f;
    if (s > 1.0f) s = 1.0f;
    *(f32*)(arg0 + 0x2D4) = s;
    u8* node = *(u8**)(arg0 + 0x4);
    *(f32*)(arg0 + 0x8) = s;
    *(f32*)(arg0 + 0xC) = s;
    *(f32*)(arg0 + 0x10) = s;
    *(f32*)(node + 0x0) = 0.0f;
    *(f32*)(node + 0x4) = -5.0f;
    *(f32*)(node + 0x8) = -5.0f;
    NodeMarkDirty(arg0);
    *(f32*)(arg0 + 0x2E0) = 0.0f;
    *(f32*)(arg0 + 0x2E4) = 0.0f;
    *(f32*)(arg0 + 0x2E8) = 0.0f;
    *(f32*)(arg0 + 0x2EC) = 0.0f;
    *(f32*)(arg0 + 0x2F0) = 0.0f;
    *(f32*)(arg0 + 0x2F4) = 0.0f;
    *(f32*)(arg0 + 0x2F8) = -1.0f;
    *(f32*)(arg0 + 0x2FC) = -1.0f;
    *(f32*)(arg0 + 0x300) = -1.0f;
    *(f32*)(arg0 + 0x2B4) = 0.0f;
    *(f32*)(arg0 + 0x2A4) = 0.0f;
    *(u8*)(arg0 + 0x310) = 0;
    if (*(u8*)(arg0 + 0x274) != 0) {
        *(f32*)(arg0 + 0x278) = 0.0f;
        *(s32*)(arg0 + 0x268) = 1;
    }
}
}

// 0x8008CDFC
extern "C" void fn_8008CDFC(u8* a3, u8* a4) {
    if (a4 != 0) *(u8**)(a3 + 0x27C) = a4;
    if (*(s32*)(a3 + 0x26C) == 3) *(f32*)(a3 + 0x2B4) = *(f32*)(a3 + 0x2B4) * lbl_805FDA28;
}

// 0x8008CE28
extern "C" void Vec3Fill(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
    *(f32*)(a3 + 0x4) = f1;
    *(f32*)(a3 + 0x0) = f1;
}

// 0x8008CE38
extern "C" void fn_8008CE38(u8* a3) {
    *(s32*)(a3 + 0x264) = 2;
}

extern "C" {
// 0x8008CE44
// Starts the experiment actor in state 3: stores kind, start scale (f1, grown by a per-kind table
// entry times the int at (+0x284)->0x35C percent), the start position, a random side sign and the
// 0.85 fade, then runs the virtual update (slot 0x14) under a scoped lock.
s32 BrazierSymbol_StartRising(u8* arg0, const f32* pos, s32 kind, f32 a, f32 b) {
    *(s32*)(arg0 + 0x264) = 3;
    *(s32*)(arg0 + 0x268) = kind;
    *(f32*)(arg0 + 0x29C) = a;
    *(f32*)(arg0 + 0x2A0) = 0.0f;
    *(f32*)(arg0 + 0x2A4) = a;
    s32 idx = 4;
    if (*(s32*)(arg0 + 0x270) == 0) {
        switch (kind) {
        case 2: idx = 0; break;
        case 3: idx = 1; break;
        case 4: idx = 2; break;
        case 0: idx = 3; break;
        default: idx = 0; break;
        }
    }
    f32 s = *(f32*)(arg0 + 0x2A4);
    *(f32*)(arg0 + 0x2A4) =
        s + ((f32)*(s32*)(*(u8**)(arg0 + 0x284) + 0x35C) * ((s * lbl_80346884[idx]) / 100.0f));
    *(f32*)(arg0 + 0x2B8) = pos[0];
    *(f32*)(arg0 + 0x2BC) = pos[1];
    *(f32*)(arg0 + 0x2C0) = pos[2];
    *(f32*)(arg0 + 0x2C4) = pos[0];
    *(f32*)(arg0 + 0x2C8) = pos[1];
    *(f32*)(arg0 + 0x2CC) = pos[2];
    if (*(s32*)(arg0 + 0x26C) == 1) {
        *(f32*)(arg0 + 0x2A8) = b;
        if (RandomU32() & 1) {
            *(f32*)(arg0 + 0x2AC) = 1.0f;
        } else {
            *(f32*)(arg0 + 0x2AC) = -1.0f;
        }
        RandomU32();  // result unused in the original
        *(f32*)(arg0 + 0x2B0) = 0.0f;
    } else {
        *(f32*)(arg0 + 0x2A8) = 0.0f;
        *(f32*)(arg0 + 0x2AC) = 1.0f;
        *(f32*)(arg0 + 0x2B0) = 0.0f;
    }
    *(f32*)(arg0 + 0x2B4) = *(f32*)(arg0 + 0x2A8);
    idx = 4;
    if (*(s32*)(arg0 + 0x270) == 0) {
        switch (*(s32*)(arg0 + 0x268)) {
        case 2: idx = 0; break;
        case 3: idx = 1; break;
        case 4: idx = 2; break;
        case 0: idx = 3; break;
        default: idx = 0; break;
        }
    }
    f32 s2 = *(f32*)(arg0 + 0x2B4);
    *(f32*)(arg0 + 0x2B4) =
        s2 + ((f32)*(s32*)(*(u8**)(arg0 + 0x284) + 0x35C) * ((s2 * lbl_80346870[idx]) / 100.0f));
    u8* node = *(u8**)(arg0 + 0x4);
    *(f32*)(node + 0x0) = *(f32*)(arg0 + 0x2B8);
    *(f32*)(node + 0x4) = *(f32*)(arg0 + 0x2BC);
    *(f32*)(node + 0x8) = *(f32*)(arg0 + 0x2C0);
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x8000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x4000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
    f32 fade = Clamp01(0.85f);
    *(f32*)(arg0 + 0x2D4) = fade;
    *(f32*)(arg0 + 0x8) = fade;
    *(f32*)(arg0 + 0xC) = fade;
    *(f32*)(arg0 + 0x10) = fade;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(VFn*)(*(u8**)arg0 + 0x14))(arg0, 1);
    ScopedLockDtor(&lock, -1);
    return 1;
}

// 0x8008D194
s32 BrazierSymbol_StartOrbiting(u8* arg0, u8* arg1, f32 farg0, f32 farg1) {
    ScopedLock lock;

    if (arg1 == NULL) {
        return 0;
    }
    *(s32*)(arg0 + 0x264) = 5;
    ScopedLockCtor(&lock);
    (*(VCallFn*)(*(u8**)arg0 + 0x14))(arg0, 1);
    ScopedLockDtor(&lock, -1);
    *(u8**)(arg0 + 0x280) = arg1;
    *(f32*)(arg0 + 0x298) = farg1;
    *(f32*)(arg0 + 0x290) = farg0;
    return 1;
}
}

// 0x8008D234
// Stores the two floats (f1 at +0x290, f2 at +0x298) and returns 1.
extern "C" s32 BrazierSymbol_SetOrbit(u8* a3, f32 f1, f32 f2) {
    *(f32*)(a3 + 0x298) = f2;
    *(f32*)(a3 + 0x290) = f1;
    return 1;
}

// 0x8008D244
extern "C" void fn_8008D244(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x284) = a4;
}

// 0x8008D24C
extern "C" void fn_8008D24C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x288) = a4;
}

// 0x8008D254
extern "C" s32 fn_8008D254(u8* a3) {
    return *(s32*)(a3 + 0x270);
}

// 0x8008D25C
extern "C" void fn_8008D25C(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2B8) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2BC) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2C0) = *(f32*)(a4 + 0x8);
}

// 0x8008D278
extern "C" void BrazierSymbol_SetFlickTarget(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2C4) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2C8) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2CC) = *(f32*)(a4 + 0x8);
}

// 0x8008D294
extern "C" void fn_8008D294(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2DC) = a4;
}

extern "C" {
// 0x8008D29C
// Re-rolls the animation mode (state at +0x268: 2, 3 or 4) when the flag at +0x274 is set, never
// repeating the current one, sets its colour, and picks a new random value at +0x278 between the
// two limits for the stored index (+0x2DC).
void BrazierSymbol_RerollAnimMode(u8* self) {
    if (*(u8*)(self + 0x274) != 0) {
        u32 cur;
        u32 r;
        s32 idx;
        f32 lo;
        f32 hi;
        f32 t;
        switch (*(s32*)(self + 0x268)) {
            case 2: cur = 0; break;
            case 3: cur = 1; break;
            case 4: cur = 2; break;
            default: cur = 10; break;
        }
        do {
            r = RandomU32() % 3;
        } while (r == cur);
        if (r == 0) {
            *(s32*)(self + 0x268) = 2;
            SetModeColor(self, 2);
        } else if (r == 1) {
            *(s32*)(self + 0x268) = 3;
            SetModeColor(self, 3);
        } else if (r == 2) {
            *(s32*)(self + 0x268) = 4;
            SetModeColor(self, 4);
        }
        idx = *(s32*)(self + 0x2DC);
        hi = lbl_80346A38[idx];
        lo = lbl_80346A28[idx];
        t = 2.3283064e-10f * (f32)RandomU32();
        *(f32*)(self + 0x278) = lo + (hi - lo) * t;
    }
}
}

// 0x8008D670
extern "C" void fn_8008D670(u8* a3) {
    f32 t0 = lbl_805FDA1C;
    *(f32*)(a3 + 0x308) = t0;
}

extern "C" {
// 0x8008D67C
// Returns 1 when the float at +0x308 is less than or equal to the threshold constant.
s32 fn_8008D67C(u8* p) {
    return *(f32*)(p + 0x308) <= lbl_805FDA18;
}
}

// 0x8008D698
extern "C" void fn_8008D698(u8* a3, s32 a4) {
    // A flag byte: only the low 8 bits of the value are stored.
    *(u8*)(a3 + 0x310) = (u8)a4;
}

// 0x8008D6A0
extern "C" void fn_8008D6A0(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x2EC) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x2F0) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x2F4) = *(f32*)(a4 + 0x8);
}

extern "C" {
// 0x8008D6BC
// Stores the state selector at +0x304 and sets the state pair at +0x268/+0x270 (and the byte
// flag at +0x274 for one selector). Unknown selectors only store the selector.
void BrazierSymbol_SetKind(u8* arg0, u32 arg1) {
    *(u32*)(arg0 + 0x304) = arg1;
    if (arg1 == kHashCastleGoodBallA) {
        *(s32*)(arg0 + 0x268) = 2;
        *(s32*)(arg0 + 0x270) = 0;
    } else if (arg1 == kHashCastleFireBallA) {
        *(s32*)(arg0 + 0x268) = 3;
        *(s32*)(arg0 + 0x270) = 0;
    } else if (arg1 == kHashCastleWaterBallA) {
        *(s32*)(arg0 + 0x268) = 4;
        *(s32*)(arg0 + 0x270) = 0;
    } else if (arg1 == kHashCastleEarthSymbol) {
        *(s32*)(arg0 + 0x268) = 0;
        *(s32*)(arg0 + 0x270) = 0;
    } else if (arg1 == kHashCastleAirSymbol) {
        *(s32*)(arg0 + 0x268) = 1;
        *(s32*)(arg0 + 0x270) = 0;
        *(u8*)(arg0 + 0x274) = 1;
    } else if (arg1 == kHashCastleBadSymbol) {
        *(s32*)(arg0 + 0x268) = 0;
        *(s32*)(arg0 + 0x270) = 1;
    }
}
}

// 0x8008D7B0
extern "C" void fn_8008D7B0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x26C) = a4;
}

// 0x8008D7B8
extern "C" void fn_8008D7B8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x29C) = f1;
}

// 0x8008D7C0
extern "C" void fn_8008D7C0(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2A8) = f1;
}

extern "C" {
// 0x8008D7C8
// Per-frame motion step of a bouncing entity (state at +0x26C): moves its position (entity->+4)
// by the current speeds, updates the bounce timers and random re-launch, and sends the
// out-of-range event when it passes z = 25.
void BrazierSymbol_UpdateRising(u8* p, f32 dt) {
    f32 x, y, z;
    f32 vz, vx;
    u8* pos;

    *(s32*)(p + 0x264) = 3;
    pos = *(u8**)(p + 0x4);
    x = *(f32*)(pos + 0x0);
    y = *(f32*)(pos + 0x4);
    z = *(f32*)(pos + 0x8);
    *(f32*)(p + 0x308) = *(f32*)(p + 0x308) - dt;

    if (*(u8*)(p + 0x274) != 0) {
        f32 t = *(f32*)(p + 0x278) - dt;
        *(f32*)(p + 0x278) = t;
        if (t <= 0.0f) {
            *(f32*)(p + 0x2A0) = 0.0f;
            *(f32*)(p + 0x2B0) = 0.0f;
            BrazierSymbol_RerollAnimMode(p);
        }
    }

    // grid cell of the position
    *(f32*)(p + 0x2F8) = (f32)(s32)(f32)floor((f64)(x / 3.5f));
    {
        f32 cz = (f32)floor((f64)(z / 3.5f));
        y = *(f32*)(p + 0x2BC);
        *(f32*)(p + 0x300) = (f32)(s32)cz;
    }

    // ramp the scale (+0x2D4) up to 0.85 and copy it to the scale vector at +8
    {
        f32 sc = *(f32*)(p + 0x2D4);
        if (sc < 0.85f) {
            f32 n = sc + 0.1f;
            *(f32*)(p + 0x2D4) = n;
            if (n >= 0.85f) *(f32*)(p + 0x2D4) = 0.85f;
            sc = *(f32*)(p + 0x2D4);
            if (sc < 0.0f) sc = 0.0f;
            if (sc > 1.0f) sc = 1.0f;
            *(f32*)(p + 0x2D4) = sc;
            *(f32*)(p + 0x8) = sc;
            *(f32*)(p + 0xC) = sc;
            *(f32*)(p + 0x10) = sc;
        }
    }

    if (*(s32*)(p + 0x26C) == 3) {
        f32 tmp[3];
        f32 v;
        if (*(f32*)(p + 0x2E8) > 0.05f) *(f32*)(p + 0x2E8) = 0.05f;
        if (*(f32*)(p + 0x2E0) > 4.0f) *(f32*)(p + 0x2E0) = 4.0f;
        {
            f32 a = *(f32*)(p + 0x2A4) + *(f32*)(p + 0x2E8);
            f32 b = *(f32*)(p + 0x2B4) + *(f32*)(p + 0x2E0);
            *(f32*)(p + 0x2A4) = a;
            *(f32*)(p + 0x2B4) = b;
        }
        *(f32*)(p + 0x2AC) = 1.0f;
        Vec3Fill((u8*)tmp, 0.0f);
        *(f32*)(p + 0x2E0) = tmp[0];
        *(f32*)(p + 0x2E4) = tmp[1];
        *(f32*)(p + 0x2E8) = tmp[2];
        v = *(f32*)(p + 0x2F4);
        if (*(f32*)(p + 0x2A4) < v) *(f32*)(p + 0x2A4) = v;
        v = *(f32*)(p + 0x2EC);
        if (fabsf(*(f32*)(p + 0x2B4)) < fabsf(v)) *(f32*)(p + 0x2B4) = v;
        if (z >= 2.0f && *(f32*)(p + 0x2A0) <= kTbl803468D8[*(s32*)(p + 0x2DC)]) {
            f32 t = *(f32*)(p + 0x2A0) + dt;
            f32 step = 3.0f * dt;
            *(f32*)(p + 0x2A0) = t;
            *(f32*)(p + 0x2A4) = *(f32*)(p + 0x2A4) - step;
            Vec3Fill((u8*)tmp, 0.0f);
            *(f32*)(p + 0x2EC) = tmp[0];
            *(f32*)(p + 0x2F0) = tmp[1];
            *(f32*)(p + 0x2F4) = tmp[2];
        } else {
            *(f32*)(p + 0x2A4) = *(f32*)(p + 0x2A4) + 3.0f * dt;
        }
        v = *(f32*)(p + 0x2A4);
        if (v < 1.0f) *(f32*)(p + 0x2A4) = 1.0f;
        else if (v > 10.0f) *(f32*)(p + 0x2A4) = 10.0f;
        v = *(f32*)(p + 0x2B4);
        if (v < -7.0f) *(f32*)(p + 0x2B4) = -7.0f;
        else if (v > 7.0f) *(f32*)(p + 0x2B4) = 7.0f;
    }

    vz = *(f32*)(p + 0x2A4) * dt;
    if (*(s32*)(p + 0x26C) != 3) {
        s32 idx = StateTableIndex(p);
        f32 t = *(f32*)(p + 0x2A0);
        f32 w = t * kTbl803467F8[idx];
        *(f32*)(p + 0x2A0) = t + dt;
        vz = vz + dt * w;
    }
    vx = dt * (*(f32*)(p + 0x2AC) * *(f32*)(p + 0x2B4));
    if (*(s32*)(p + 0x26C) != 3 && *(f32*)(p + 0x2B0) > 0.0f) {
        s32 idx = StateTableIndex(p);
        if (*(f32*)(p + 0x2B0) < kTbl8034685C[idx]) {
            idx = StateTableIndex(p);
            f32 r = *(f32*)(p + 0x2B0) / kTbl8034685C[idx];
            vx = vx * (r * r);
        }
    }
    {
        s32 state = *(s32*)(p + 0x26C);
        f32 t2 = *(f32*)(p + 0x2B0) - dt;
        z = vz + z;
        x = vx + x;
        *(f32*)(p + 0x2B0) = t2;
        if (state == 1 && t2 <= 0.0f) {
            // re-launch: random duration between the two table values, flip direction
            s32 i1 = StateTableIndex(p);
            s32 i2 = StateTableIndex(p);
            f32 lo = kTbl80346834[i1];
            f32 hi = kTbl80346848[i2];
            u32 rnd = RandomU32();
            f32 rf = 2.3283064e-10f * (f32)rnd;
            *(f32*)(p + 0x2AC) = *(f32*)(p + 0x2AC) * -1.0f;
            *(f32*)(p + 0x2B0) = (lo + (hi - lo) * rf) * (*(f32*)(p + 0x2A8) / *(f32*)(p + 0x2B4));
        } else if (state == 2) {
            f32 dir = 0.0f;
            f32 dx = *(f32*)(*(u8**)(*(u8**)(p + 0x27C) + 0x4)) - *(f32*)(*(u8**)(p + 0x4));
            if (dir != dx) {
                if (dx < dir) dir = -1.0f;
                else dir = 1.0f;
            }
            f32 old = *(f32*)(p + 0x2B0);
            *(f32*)(p + 0x2B0) = old + dt;
            *(f32*)(p + 0x2B4) = *(f32*)(p + 0x2B4) + (dir * -old) * kTbl80346958[*(s32*)(p + 0x2DC)];
        }
    }

    if (z >= 25.0f) {
        EventSend(gEventMgr, p, NULL, 0xB1108090u, 0, 0, 1, 0);
        return;
    }
    pos = *(u8**)(p + 0x4);
    *(f32*)(pos + 0x0) = x;
    *(f32*)(pos + 0x4) = y;
    *(f32*)(pos + 0x8) = z;
    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x8000u;
    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x10000000u;
    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x4000u;
    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x10000000u;
}

// 0x8008DF44
// Per-frame orbit update: in state 5 the fade (+0x2D4) drops by 0.1 per call (to 0.5, then state 6) and
// the stored angle/radius (+0x28C/+0x294) take their end values (+0x290/+0x298); then the node eases
// 20% of the way toward the point at distance radius along the rotated axis around the target.
void BrazierSymbol_UpdateOrbiting(u8* arg0, f32 dt) {
    s32 state = *(s32*)(arg0 + 0x264);
    f32 angle = *(f32*)(arg0 + 0x294);
    f32 radius = *(f32*)(arg0 + 0x28C);
    if (state == 5) {
        angle = *(f32*)(arg0 + 0x298);
        f32 fade = *(f32*)(arg0 + 0x2D4) - 0.1f;
        radius = *(f32*)(arg0 + 0x290);
        *(f32*)(arg0 + 0x294) = angle;
        *(f32*)(arg0 + 0x28C) = radius;
        *(f32*)(arg0 + 0x2D4) = fade;
        if (fade <= 0.5f) {
            *(f32*)(arg0 + 0x2D4) = 0.5f;
            *(s32*)(arg0 + 0x264) = 6;
        }
        f32 c = Clamp01(*(f32*)(arg0 + 0x2D4));
        *(f32*)(arg0 + 0x2D4) = c;
        *(f32*)(arg0 + 0x8) = c;
        *(f32*)(arg0 + 0xC) = c;
        *(f32*)(arg0 + 0x10) = c;
    } else if (state == 6) {
        angle = *(f32*)(arg0 + 0x298);
        radius = *(f32*)(arg0 + 0x290);
        *(f32*)(arg0 + 0x294) = angle;
        *(f32*)(arg0 + 0x28C) = radius;
    }
    // (the original also normalised the node position into dead locals here)

    u8* target = *(u8**)(arg0 + 0x280);
    Quat q;
    fn_8008C104(&q, target);
    Vec3 axis0 = QuatGetAxisY(&q);
    Vec3 axis1;
    Quat_GetMatrixAxis(&axis1.x, (u8*)&q);
    f32 rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 newAngle = angle + (1.0f * dt);
    fn_801458B0(rot, &axis0.x, &axis1.x);
    fn_80146180(rot, &axis1, newAngle);
    Vec3 ax = QuatGetAxisY((const Quat*)rot);
    Vec3 off;
    off.x = ax.x * radius;
    off.y = ax.y * radius;
    off.z = ax.z * radius;
    Vec3 tp;
    fn_8008C128(&tp, *(u8**)(arg0 + 0x280));
    u8* node = *(u8**)(arg0 + 0x4);
    f32 nx = *(f32*)(node + 0x0);
    f32 ny = *(f32*)(node + 0x4);
    f32 nz = *(f32*)(node + 0x8);
    f32 gx = off.x + tp.x;
    f32 dx = gx - nx;
    f32 gy = off.y + tp.y;
    f32 gz = off.z + tp.z;
    f32 dy = gy - ny;
    f32 sx = dx * 0.2f;
    f32 nxn = nx + sx;
    f32 dz = gz - nz;
    f32 sy = dy * 0.2f;
    f32 sz = dz * 0.2f;
    *(f32*)(arg0 + 0x30C) = nxn - nx;
    *(f32*)(node + 0x0) = nxn;
    *(f32*)(node + 0x4) = ny + sy;
    *(f32*)(node + 0x8) = nz + sz;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x8000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x4000;
    node = *(u8**)(arg0 + 0x4);
    *(s32*)(node + 0x20) |= 0x10000000;
}

// Returns a state code for the object at +0x284: 0 when the phase at +0x270 is not 0, 1 default,
// 2 when the two timestamps differ, 3 when the child check passes and the flag at +0x2D0 is clear.
// 0x8008E290
s32 BrazierSymbol_GetStatus(u8* arg0) {
    if (*(s32*)(arg0 + 0x270) != 0) {
        return 0;
    }
    u8* tgt = *(u8**)(arg0 + 0x284);
    if (tgt == NULL) {
        return 1;
    }
    s32 tgtVal = *(s32*)(tgt + 0x370);
    s32 cur = *(s32*)(arg0 + 0x268);
    if (cur != tgtVal && tgtVal != 0 && cur != 0) {
        return 2;
    }
    if (BrazierWand_IsFull(tgt) != 0 && *(u8*)(arg0 + 0x2D0) == 0) {
        return 3;
    }
    return 1;
}

// 0x8008E340
// Steers the object (+0x4) toward the goal at +0x2C4..+0x2CC: moves half a unit along the
// direction to the goal in Y/Z and accelerates it sideways in X (speed at +0x2B4, change of
// +-15/s, clamped to +-25). Sends event 0xC82F907B when within 0.5 of the goal in Z.
void BrazierSymbol_UpdateMovingBack(u8* arg0, f32 dt) {
    *(s32*)(arg0 + 0x264) = 8;
    u8* o = *(u8**)(arg0 + 0x4);
    f32 px = *(f32*)(o + 0x0), py = *(f32*)(o + 0x4), pz = *(f32*)(o + 0x8);
    f32 gx = *(f32*)(arg0 + 0x2C4), gy = *(f32*)(arg0 + 0x2C8), gz = *(f32*)(arg0 + 0x2CC);
    f32 dx = gx - px, dy = gy - py, dz = gz - pz;
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 nx = 0.0f, ny = 0.0f, nz = 0.0f;
    if (len2 != 0.0f) {
        f32 inv = (f32)(1.0 / sqrt((f64)len2));   // original: frsqrte with two Newton steps
        nx = dx * inv;
        ny = dy * inv;
        nz = dz * inv;
    }
    f32 tx = px + nx * 0.5f;
    f32 ty = py + ny * 0.5f;
    f32 tz = pz + nz * 0.5f;
    f32 sideways = *(f32*)(arg0 + 0x2C4) - *(f32*)(o + 0x0);
    f32 dir = 0.0f;
    if (sideways != 0.0f) dir = sideways < 0.0f ? -1.0f : 1.0f;
    f32 v = *(f32*)(arg0 + 0x2B4) + 15.0f * dir * dt;
    *(f32*)(arg0 + 0x2B4) = v;
    if (fabsf(v) > 25.0f) *(f32*)(arg0 + 0x2B4) = v < -25.0f ? -25.0f : 25.0f;
    f32 nxp = *(f32*)(arg0 + 0x2B4) * dt + tx;
    o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = nxp;
    *(f32*)(o + 0x4) = ty;
    *(f32*)(o + 0x8) = tz;
    MarkMoved(*(u8**)(arg0 + 0x4));
    if (fabsf(*(f32*)(arg0 + 0x2CC) - tz) < 0.5f) EventSend(gEventMgr, arg0, NULL, 0xC82F907Bu, 0, 0, 1, 0);
}
}

// 0x8008E5E0
extern "C" void fn_8008E5E0(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x2D0) = (u8)a4;
}

extern "C" {
// 0x8008E5E8
// Pushes two nearby living creatures (state 3) apart: when within range in the XZ plane, adds a
// normalized separation vector (scaled by 1/distance) to a's velocity at +0x2E0..+0x2E8, floor-clamped.
void BrazierSymbol_PushApart(u8* a, u8* b) {
    if (*(s32*)(a + 0x264) != 3) return;
    if (*(s32*)(b + 0x264) != 3) return;
    if (a == b) return;
    if (fabsf(*(f32*)(a + 0x2F8) - *(f32*)(b + 0x2F8)) > 1.0f) return;
    if (fabsf(*(f32*)(a + 0x300) - *(f32*)(b + 0x300)) > 1.0f) return;

    u8* pa = *(u8**)(a + 4);
    u8* pb = *(u8**)(b + 4);
    f32 dx = *(f32*)(pa + 0) - *(f32*)(pb + 0);
    f32 dz = *(f32*)(pa + 8) - *(f32*)(pb + 8);
    f32 vx = dx;
    f32 vy = 0.0f;
    f32 vz = dz;
    f32 d2 = (dz * dz) + ((dx * dx) + (0.0f * 0.0f));
    if (d2 <= 0.05f) {
        // practically on top of each other: pick a random direction
        vx = -1.0f + (2.0f * (2.3283064e-10f * (f32)RandomU32()));
        vz = 0.0f + (1.0f * (2.3283064e-10f * (f32)RandomU32()));
        d2 = (vz * vz) + ((vx * vx) + (vy * vy));
    }
    if (*(s32*)(a + 0x26C) != 3) return;
    if (!(d2 < 3.5f)) return;

    f32 n2 = (vz * vz) + ((vx * vx) + (vy * vy));
    f32 nx, ny, nz;
    if (n2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(n2);
        nx = vx * inv;
        ny = vy * inv;
        nz = vz * inv;
    }
    vz = nz / d2;
    vx = nx / d2;
    vy = ny / d2;
    f32 z = *(f32*)(a + 0x2E8) + vz;
    *(f32*)(a + 0x2E8) = z;
    *(f32*)(a + 0x2E0) = *(f32*)(a + 0x2E0) + vx;
    *(f32*)(a + 0x2E4) = *(f32*)(a + 0x2E4) + vy;
    if (z < 0.0f) *(f32*)(a + 0x2E8) = 0.0f;
}
}

// 0x8008E878
extern "C" void fn_8008E878(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2D8) = a4;
}

extern "C" {
// 0x8008E8A0
// Starts a brazier symbol rising: tail-calls BrazierSymbol_StartRising with the effect kind (+0x268), the
// position (+0x2B8) and the two floats at +0x29C / +0x2A8. The asm also loads +0x26C into r6,
// which the callee does not take.
s32 BrazierSymbolStartRising(u8* p) {
    return BrazierSymbol_StartRising(p, (const f32*)(p + 0x2B8), *(s32*)(p + 0x268), *(f32*)(p + 0x29C), *(f32*)(p + 0x2A8));
}

// 0x8008E8C8
// Resets a symbol to the unused state: scale 1, hidden at (0,-5,-5), motion fields cleared, direction -1.
void BrazierSymbolSetUnused(void* a0) {
    u8* self = (u8*)a0;
    *(s32*)(self + 0x264) = 1;
    *(u8*)(self + 0x2D0) = 0;
    *(f32*)(self + 0x2D4) = 1.0f;
    *(f32*)(self + 0x8) = 1.0f;
    *(f32*)(self + 0xC) = 1.0f;
    *(f32*)(self + 0x10) = 1.0f;
    u8* pos = *(u8**)(self + 0x4);
    *(f32*)(pos + 0x0) = 0.0f;
    *(f32*)(pos + 0x4) = -5.0f;
    *(f32*)(pos + 0x8) = -5.0f;
    MarkTransformDirty(self);
    *(f32*)(self + 0x2E0) = 0.0f;
    *(f32*)(self + 0x2E4) = 0.0f;
    *(f32*)(self + 0x2E8) = 0.0f;
    *(f32*)(self + 0x2EC) = 0.0f;
    *(f32*)(self + 0x2F0) = 0.0f;
    *(f32*)(self + 0x2F4) = 0.0f;
    *(f32*)(self + 0x2F8) = -1.0f;
    *(f32*)(self + 0x2FC) = -1.0f;
    *(f32*)(self + 0x300) = -1.0f;
    *(f32*)(self + 0x2B4) = 0.0f;
    *(f32*)(self + 0x2A4) = 0.0f;
    *(u8*)(self + 0x310) = 0;
    if (*(u8*)(self + 0x274) != 0) {
        *(f32*)(self + 0x278) = 0.0f;
        *(s32*)(self + 0x268) = 1;
    }
}

// 0x8008EA00
// Shrinks the symbol by 0.05 per call (scale +0x2D4, clamped to 0..1, applied to +8/+C/+10). Below 0.1 it
// snaps to 0.1; at or below 0.1 it sends event 0xE528A45C to itself.
void BrazierSymbolUpdateDisappearing(void* a0) {
    u8* self = (u8*)a0;
    *(s32*)(self + 0x264) = 0;
    f32 s = *(f32*)(self + 0x2D4) - 0.05f;
    if (s < 0.0f) s = 0.0f;
    if (s > 1.0f) s = 1.0f;
    *(f32*)(self + 0x2D4) = s;
    *(f32*)(self + 0x8) = s;
    *(f32*)(self + 0xC) = s;
    *(f32*)(self + 0x10) = s;
    if (s < 0.1f) {
        s = 0.1f;
        *(f32*)(self + 0x2D4) = s;
        *(f32*)(self + 0x8) = s;
        *(f32*)(self + 0xC) = s;
        *(f32*)(self + 0x10) = s;
    }
    MarkTransformDirty(self);
    if (*(f32*)(self + 0x2D4) <= 0.1f) {
        EventSend(gEventMgr, self, NULL, 0xE528A45Cu, 0, 0, 1, 0);
    }
}

// 0x8008EB58
// Starts moving back: state 8, jumps to the home object's (+0x284) position, then sets the direction
// (+0x2AC, -1/0/+1 from the sign of x distance to +0x2C4) and speed (+0x2B4 = 10 * direction).
void BrazierSymbolStartMovingBack(void* a0) {
    u8* self = (u8*)a0;
    *(s32*)(self + 0x264) = 8;
    u8* pos = *(u8**)(self + 0x4);
    u8* home = *(u8**)(*(u8**)(self + 0x284) + 0x4);
    *(f32*)(pos + 0x0) = *(f32*)(home + 0x0);
    *(f32*)(pos + 0x4) = *(f32*)(home + 0x4);
    *(f32*)(pos + 0x8) = *(f32*)(home + 0x8);
    MarkTransformDirty(self);
    f32 dir = 0.0f;
    f32 d = *(f32*)(self + 0x2C4) - *(f32*)(*(u8**)(self + 0x4) + 0x0);
    if (d != 0.0f) {
        dir = (d < 0.0f) ? -1.0f : 1.0f;
    }
    *(f32*)(self + 0x2AC) = dir;
    *(f32*)(self + 0x2B4) = 10.0f * dir;
}

// 0x8008EC64
// Maps the symbol's model hash (+0x304) to a type: ball (water 2, fire 3, earth/air symbols 4/5),
// 1 for castle_good_ballA, 0 for anything else.
s32 BrazierSymbolGetSymbolHashType(void* a0) {
    switch (*(u32*)((u8*)a0 + 0x304)) {
    case 0x67B779E5u: return 1;  // "castle_good_ballA"
    case 0x8F25BB8Au: return 2;  // "castle_water_ballA"
    case 0xBAA6441Fu: return 3;  // "castle_fire_ballA"
    case 0xB57069FEu: return 4;  // "castle_earth_symbolA"
    case 0xA65DCF50u: return 5;  // "castle_air_symbolA"
    default: return 0;           // includes 0xF3B2D25E "castle_bad_symbolA"
    }
}

// 0x8008EFE0
s32 RobotEvolutionExperiment_RegisterScripts(void) {
    RegisterScriptFunc((const char*)(lbl_8035BBD8 + 0x00), 0x4E, (void*)RobotEvolutionExperiment_IntroSmasherHit);
    RegisterScriptFunc((const char*)(lbl_8035BBD8 + 0x2C), 0x4E, (void*)RobotEvolutionExperiment_IntroSmasherDone);
    RegisterScriptFunc((const char*)(lbl_8035BBD8 + 0x58), 0x4E, (void*)RobotEvolutionExperiment_IntroRobotShowCountdown);
    RegisterScriptFunc((const char*)(lbl_8035BBD8 + 0x90), 0x4E, (void*)RobotEvolutionExperiment_IntroRobotDone);
    RobotEvolutionExperiment_RegisterDoorScripts();
    RobotEvolutionExperiment_RegisterRobotScripts();
    return RobotEvolutionExperiment_RegisterSmasherScripts();
}

// 0x80091AE0
// Smasher hit: for the slot whose part pointer matches, sends the hit event and spawns the hit effect.
void RobotEvolutionExperiment_IntroSmasherHit(u8* arg0) {
    u8* hit = RobotEvolutionSmasherFind(*(u8**)(arg0 + 0x10));
    if (hit == NULL) return;
    u8* obj = fn_8006FBDC();
    if (obj == NULL) return;
    if (fn_8006FBFC(obj) != 4) return;
    u8* base = obj;
    u8* a = obj + 0x180;
    u8* b = obj + 0xa8;
    f32 w = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        if (a == hit) {
            EventSend(gEventMgr, *(void**)(obj + 0xac), NULL, 0xD7A63AA2u, 0, 0, 1, 0);
            RobotEvolutionRobot_HideCountdown(b);
            u8* src = *(u8**)(base + 0x290);
            f32 pos[4];
            pos[0] = *(f32*)(src + 0x8);
            pos[1] = *(f32*)(src + 0xc);
            pos[2] = *(f32*)(src + 0x10);
            pos[3] = w;
            SpawnEffectAt(gParticleEffectMgr, 0xF7A1EDD6u, pos, 0);
        }
        obj += 0x48;
        b += 0x48;
        base += 4;
        a += 0x28;
    }
}
}

// 0x80091D04
extern "C" void fn_80091D04(u8* a3) {
    f32 t0 = lbl_805FDB00;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = -1;
    *(s32*)(a3 + 0x8) = -1;
    *(u8*)(a3 + 0xc) = 0;
    *(f32*)(a3 + 0x10) = t0;
}

extern "C" {
// 0x80091D28
// Releases a slot in the door table, clears the block and frees it when arg1 > 0.
void* RobotEvolutionDoor_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        s32 idx = *(s32*)(arg0 + 0x8);
        if (idx != -1) {
            gRobotDoorTable[idx] = NULL;
        }
        *(s32*)(arg0 + 0x0) = 0;
        *(s32*)(arg0 + 0x4) = -1;
        *(s32*)(arg0 + 0x8) = -1;
        *(u8*)(arg0 + 0xC) = 0;
        *(f32*)(arg0 + 0x10) = lbl_805FDB00;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80091E28
// Registers arg0 in the door table at idx and initialises its fields.
void RobotEvolutionDoor_Register(u8* arg0, s32 arg1, u8* arg2) {
    gRobotDoorTable[arg1] = arg0;
    *(void**)(arg0 + 0x0) = arg2;
    *(s32*)(arg0 + 0x8) = arg1;
}
}

// 0x80091F18
// Sets the value at +0x10 and turns on the flag byte at +0xC.
extern "C" void RobotEvolutionDoor_StartTimer(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x10) = f1;
    *(u8*)(a3 + 0xC) = 1;
}

extern "C" {
// 0x800920EC
void fn_800920EC(void) {
    *(f32*)(lbl_803C6A64 + 0x0) = lbl_805FDB00;
    *(f32*)(lbl_803C6A64 + 0x4) = lbl_805FDB04;
    *(f32*)(lbl_803C6A64 + 0x8) = lbl_805FDB00;
}

// 0x800921B0
// Registers the robot-game script callbacks (events 0x4E, queries 0x1D).
void RobotEvolutionExperiment_RegisterRobotScripts(void) {
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x00), 0x4E, (void*)RobotEvolutionExperiment_RobotReadyToLaunch);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x2C), 0x4E, (void*)RobotEvolutionExperiment_RobotLanded);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x54), 0x4E, (void*)RobotEvolutionExperiment_RobotReadyToPlay);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x80), 0x4E, (void*)RobotEvolutionExperiment_RobotShowAnswer);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0xAC), 0x4E, (void*)RobotEvolutionExperiment_RobotStartFleeCycle);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0xDC), 0x1D, (void*)RobotEvolutionExperiment_RobotGetLastRandom);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x108), 0x1D, (void*)RobotEvolutionExperiment_RobotIsLeft);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x130), 0x1D, (void*)RobotEvolutionExperiment_RobotIsCenter);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x158), 0x1D, (void*)RobotEvolutionExperiment_RobotIsRight);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x180), 0x1D, (void*)RobotEvolutionExperiment_RobotTaunts);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x1A8), 0x1D, (void*)RobotEvolutionExperiment_RobotFleesLeft);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x1D0), 0x1D, (void*)RobotEvolutionExperiment_RobotFleesRight);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x1FC), 0x1D, (void*)RobotEvolutionExperiment_RobotGameOver);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x224), 0x1D, (void*)RobotEvolutionExperiment_RobotGameWonCheer);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x250), 0x1D, (void*)RobotEvolutionExperiment_RobotGameLostFlee);
    RegisterScriptFunc((const char*)(lbl_8035BDF0 + 0x27C), 0x1D, (void*)RobotEvolutionExperiment_RobotIsCorrectRobot);
}

// 0x8009231C
// Registers arg0 in the robot table at idx, plays the UI anim and releases its texture.
void RobotEvolutionRobot_Register(u8* arg0, s32 arg1, u8* arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    gRobotTable[arg1] = arg0;
    *(s32*)(arg0 + 0x0) = arg1;
    *(void**)(arg0 + 0x4) = arg2;
    *(s32*)(arg0 + 0x8) = 0;
    if (*(void**)(arg0 + 0xC) != NULL) {
        UIElement_PlayUIAnim(*(u32*)(arg0 + 0x10), 0xB729E3E6u);
        u8* tex = *(u8**)(arg0 + 0xC);
        s32 refs = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = refs;
        if (refs == 0) {
            TextureRelease(tex);
        }
        *(void**)(arg0 + 0xC) = NULL;
    }
    *(s32*)(arg0 + 0x10) = arg3;
    *(s32*)(arg0 + 0x18) = arg4;
    *(s32*)(arg0 + 0x1C) = arg5;
    *(s32*)(arg0 + 0x20) = arg6;
    *(u8*)(arg0 + 0x34) = 0;
    *(f32*)(arg0 + 0x38) = lbl_805FDB08;
}

// 0x800923DC
// Resets a 0x48-byte slot record: clears the monster effect slots, frees the sound
// handles (+0x24/+0x28), drops the texture (+0xC) and puts all fields back to idle.
void RobotEvolutionRobot_Reset(u8* arg0) {
    u8* mon = *(u8**)(arg0 + 0x4);
    if (mon != NULL) ClearEffectSlots(mon + 0x94);
    gRobotTable[*(s32*)arg0] = NULL;
    *(s32*)(arg0 + 0x0) = -1;
    *(void**)(arg0 + 0x4) = NULL;
    *(s32*)(arg0 + 0x8) = -1;
    if (*(u8**)(arg0 + 0xC) != NULL) {
        UIElement_PlayUIAnim(*(u32*)(arg0 + 0x10), 0x3D242667u);
        ReleaseRef(*(u8**)(arg0 + 0xC));
        *(void**)(arg0 + 0xC) = NULL;
    }
    s32 h = *(s32*)(arg0 + 0x24);
    *(u32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x24) = -1;
    }
    h = *(s32*)(arg0 + 0x28);
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x28) = -1;
    }
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    *(u8*)(arg0 + 0x34) = 0;
    *(f32*)(arg0 + 0x38) = 0.0f;
    *(s32*)(arg0 + 0x44) = -1;
}
}

// 0x800925A4
extern "C" void fn_800925A4(u8* a3) {
    *(s32*)(a3 + 0x44) = -1;
}

// 0x800925B0
extern "C" void RobotEvolutionRobot_StartTimer(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x38) = f1;
    *(u8*)(a3 + 0x34) = 1;
}

extern "C" {
// 0x80092678
// Marks the slot (+0x8 = 2), notifies its monster (event 0xD7A63AA2), drops the texture and
// sound handles, and clears the monster effect slots.
void RobotEvolutionRobot_Finish(u8* arg0) {
    *(s32*)(arg0 + 0x8) = 2;
    EventSend(gEventMgr, *(u8**)(arg0 + 0x4), NULL, 0xD7A63AA2u, 0, 0, 1, 0);
    if (*(u8**)(arg0 + 0xC) != NULL) {
        UIElement_PlayUIAnim(*(u32*)(arg0 + 0x10), 0x3D242667u);
        ReleaseRef(*(u8**)(arg0 + 0xC));
        *(void**)(arg0 + 0xC) = NULL;
    }
    s32 h = *(s32*)(arg0 + 0x24);
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x24) = -1;
    }
    h = *(s32*)(arg0 + 0x28);
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x28) = -1;
    }
    u8* mon = *(u8**)(arg0 + 0x4);
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    if (mon != NULL) ClearEffectSlots(mon + 0x94);
}

// 0x800927B0
// Starts a slot: plays its UI animation and two sounds (creating the sound manager on first
// use), stores the second sound handle at +0x24 and sets the three effect slots of the monster.
void RobotEvolutionRobot_ShowCountdown(u8* arg0) {
    UIElement_PlayUIAnim(*(u32*)(arg0 + 0x10), 0x15726E29u);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xF6127B57u, 0, 0, 0, 0, 0);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    u8* mon = *(u8**)(arg0 + 0x4);
    *(s32*)(arg0 + 0x24) = PlaySound(0x7E9A2u, 0, 0, 0, 0, 0);
    if (mon != NULL) {
        u8* list = mon + 0x94;
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, 0x53B643B8u), 0x1833D84Cu);
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, 0x37B4DA5Bu), 0x1833D84Cu);
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, kHashProjection), 0xA80D43C2u);
    }
}

// 0x800928F4
void RobotEvolutionRobot_HideCountdown(u8* arg0) {
    if (*(u8**)(arg0 + 0xC) != NULL) {
        UIElement_PlayUIAnim(*(u32*)(arg0 + 0x10), 0xB729E3E6u);
        u8* tex = *(u8**)(arg0 + 0xC);
        s32 n = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = n;
        if (n == 0) {
            TextureRelease(tex);
        }
        *(u8**)(arg0 + 0xC) = NULL;
    }
    s32 h = *(s32*)(arg0 + 0x24);
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x24) = -1;
    }
    u8* sub = *(u8**)(arg0 + 0x4);
    if (sub != NULL) {
        u8* tbl = sub + 0x94;
        AttachedEffects_ReleaseRecord(tbl, (s32)(u32)AttachedEffects_FindRecord(tbl, 0x53B643B8u));
        AttachedEffects_ReleaseRecord(tbl, (s32)(u32)AttachedEffects_FindRecord(tbl, 0x37B4DA5Bu));
        AttachedEffects_ReleaseRecord(tbl, (s32)(u32)AttachedEffects_FindRecord(tbl, 0x8B9BD519u));
    }
}

// 0x80092C40
void RobotEvolution_SetResult(u8* arg0, s32 arg1) {
    if (*(s32*)(arg0 + 0x8) == 1) {
        EventSend(gEventMgr, *(void**)(arg0 + 0x4), NULL, 0xE495E9F9u, 0, 0, 1, 0);
    }
    *(s32*)(arg0 + 0x8) = (arg1 != 0) ? 4 : 5;
}

// 0x80092EA0
// Spawns the landing effect at the robot's position (robot's +0x18 sub-object, +8..+0x10).
void RobotEvolutionExperiment_RobotLanded(u8* arg0) {
    u32 key = *(u32*)(arg0 + 0x10);
    u8* e = 0;
    for (s32 i = 0; i < 3; i++) {
        if (*(u32*)(gRobotTable[i] + 4) == key) {
            e = gRobotTable[i];
            break;
        }
    }
    if (e != 0) {
        u8* fx = *(u8**)(e + 0x18);
        f32 pos[4];
        pos[0] = *(f32*)(fx + 0x8);
        pos[1] = *(f32*)(fx + 0xC);
        pos[2] = *(f32*)(fx + 0x10);
        pos[3] = lbl_805FDB08;
        SpawnEffectAt(gParticleEffectMgr, 0xF5BB8364u, pos, 0);
    }
}

// 0x80092F50
// Sets the robot's state to 1 (ready) unless it is already in state 4 or 5.
void RobotEvolutionExperiment_RobotReadyToPlay(u8* arg0) {
    u32 key = *(u32*)(arg0 + 0x10);
    u8* e = 0;
    for (s32 i = 0; i < 3; i++) {
        if (*(u32*)(gRobotTable[i] + 4) == key) {
            e = gRobotTable[i];
            break;
        }
    }
    if (e == 0) {
        return;
    }
    s32 state = *(s32*)(e + 8);
    if (state == 4 || state == 5) {
        return;
    }
    *(s32*)(e + 8) = 1;
}

// 0x80092FD4
// Reveals the robot evolution answer: finds the entry whose +4 matches this element's handle,
// plays the show-answer UI animation and sounds, and resets three animation channels.
void RobotEvolutionExperiment_RobotShowAnswer(u8* self) {
    u8* entry = NULL;
    for (s32 i = 0; i < 3; i++) {
        if (*(u32*)(gRobotTable[i] + 4) == *(u32*)(self + 0x10)) {
            entry = gRobotTable[i];
            break;
        }
    }
    if (entry == NULL) return;
    UIElement_PlayUIAnim(*(u32*)(entry + 0x10), 0x15726E29u);
    EnsureVoiceSfxHandle();
    PlaySound(0xF6127B57u, 0, 0, 0, 0, 0);
    EnsureVoiceSfxHandle();
    *(s32*)(entry + 0x24) = PlaySound(0x7E9A2u, 0, 0, 0, 0, 0);
    u8* obj = *(u8**)(entry + 0x4);
    if (obj != NULL) {
        u8* list = obj + 0x94;
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, 0x53B643B8u), 0x1833D84Cu);
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, 0x37B4DA5Bu), 0x1833D84Cu);
        AttachedEffects_Start(list, (u32)AttachedEffects_FindRecord(list, kHashProjection), 0xA80D43C2u);
    }
}

// 0x800931C8
// Picks a random index in 0..a0 that differs from the three robot-slot entries; -1 when a0 < 0.
void RobotEvolutionExperiment_RobotGetUniqueRandomZeroToMax(s32 a0) {
    u32 n;
    u32 again;
    if (a0 < 0) {
        gRobotEvolutionLastRandom = -1;
        return;
    }
    n = (u32)a0 + 1u;
    do {
        s32 r = (s32)(RandomU32() % n);
        gRobotEvolutionLastRandom = r;
        again = 0;
        if (r == *(s32*)(gRobotTable[0] + 0x44)) again = 1;
        if (r == *(s32*)(gRobotTable[1] + 0x44)) again = 1;
        if (r == *(s32*)(gRobotTable[2] + 0x44)) again = 1;
    } while (again != 0);
}

// 0x80093580
// Looks up the robot whose key (+0x10 of arg0) matches; returns 1 if its state is 4 or 5.
s32 RobotEvolutionExperiment_RobotGameOver(u8* arg0) {
    u32 key = *(u32*)(arg0 + 0x10);
    u8* e = 0;
    for (s32 i = 0; i < 3; i++) {
        if (*(u32*)(gRobotTable[i] + 4) == key) {
            e = gRobotTable[i];
            break;
        }
    }
    if (e == 0) {
        return 0;
    }
    s32 state = *(s32*)(e + 8);
    return (state == 4 || state == 5) ? 1 : 0;
}

// 0x800937C0
// Finds the robot-slot entry whose id matches a0->chr and plays its looping animation clip.
void RobotEvolutionExperiment_RobotPlayLoopingAnimSound(ScriptCtx* a0) {
    u8* found = NULL;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (*(u32*)(gRobotTable[i] + 0x4) == *(u32*)((u8*)a0 + 0x10)) {
            found = gRobotTable[i];
            break;
        }
    }
    if (found != NULL) {
        s32 anim = *(s32*)(found + 0x30);
        if (anim != 0 && (u32)anim + 0x606D0000u != 0x0000FF74u) {
            u8* prop = *(u8**)(found + 0x4);
            u8* set = *(u8**)(prop + 0x9C);
            if (set != NULL) {
                u8* clips = *(u8**)(set + 0x48);
                if (clips != NULL) {
                    s32 clip = AnimSetFindClip(clips, anim);
                    PropPlayAnim(*(void**)(found + 0x4), clip, 0, 1);
                }
            }
        }
    }
}

// 0x80093884
void fn_80093884(void) {
    *(f32*)(lbl_803C6A7C + 0x0) = lbl_805FDB08;
    *(f32*)(lbl_803C6A7C + 0x4) = lbl_805FDB0C;
    *(f32*)(lbl_803C6A7C + 0x8) = lbl_805FDB08;
}

// 0x80093934
// Registers the smasher script callbacks from the name table gSmasherCallbackNames.
s32 RobotEvolutionExperiment_RegisterSmasherScripts(void) {
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0x00), 0x4E, (void*)RobotEvolutionExperiment_SmasherIdling);
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0x28), 0x4E, (void*)RobotEvolutionExperiment_SmasherDropping);
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0x58), 0x4E, (void*)RobotEvolutionExperiment_SmasherRaising);
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0x80), 0x4E, (void*)RobotEvolutionExperiment_SmasherHit);
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0xA4), 0x4E, (void*)RobotEvolutionExperiment_SmasherMiss);
    RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0xCC), 0x1D, (void*)RobotEvolutionExperiment_SmasherCheckImpactFrame);
    return RegisterScriptFunc((const char*)(gSmasherCallbackNames + 0x100), 0x1D, (void*)RobotEvolutionExperiment_SmasherHitSomething);
}

// 0x800939EC
// Registers arg0 in the smasher table at idx and looks up the clip length of the model in arg2.
void RobotEvolutionSmasher_Register(u8* arg0, s32 arg1, u8* arg2, s32 arg3, s32 arg4) {
    gSmasherTable[arg1] = arg0;
    *(s32*)(arg0 + 0x0) = arg1;
    *(void**)(arg0 + 0x4) = arg2;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = arg3;
    *(s32*)(arg0 + 0x10) = arg4;
    *(u8*)(arg0 + 0x24) = 0;
    u8* model = *(u8**)(arg2 + 0x9C);
    if (model != NULL) {
        u8* set = *(u8**)(model + 0x48);
        if (set != NULL) {
            s32 clip = AnimSetFindClip(set, 0x51E28E95);  // hash, unresolved
            if (clip >= 0) {
                *(s32*)(arg0 + 0x20) = *(s32*)(AnimSetGetClip(*(void**)(model + 0x48), clip) + 0x28);
            }
        }
    }
}

// 0x80093A88
void RobotEvolutionSmasher_Reset(u8* arg0) {
    gSmasherTable[*(s32*)arg0] = NULL;
    u8* t14 = *(u8**)(arg0 + 0x14);
    *(s32*)(arg0 + 0x0) = -1;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = -1;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    if (t14 != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, t14);
        *(u8**)(arg0 + 0x14) = NULL;
    }
    u8* t18 = *(u8**)(arg0 + 0x18);
    if (t18 != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, t18);
        *(u8**)(arg0 + 0x18) = NULL;
    }
    *(u8*)(arg0 + 0x24) = 0;
    *(u8*)(arg0 + 0x1C) = 0;
    *(u8*)(arg0 + 0x1D) = 0;
    *(u8*)(arg0 + 0x1E) = 1;
}

// Sets the done flags at +0x1C/+0x1D once the animation frame reaches the stored frame.
// 0x80093B3C
void RobotEvolutionSmasher_Update(u8* arg0, s32 arg1, f32 farg0) {
    *(u8*)(arg0 + 0x1C) = 0;
    *(u8*)(arg0 + 0x1D) = 0;
    if (*(s32*)(arg0 + 0x8) == 1 && *(u8*)(arg0 + 0x1E) == 1) {
        u8* sub = *(u8**)(arg0 + 0x4);
        f32 frame = AnimGetFrame(*(void**)(sub + 0xA0), 30.0f);
        if (frame >= (f32)*(s32*)(arg0 + 0x20)) {
            *(u8*)(arg0 + 0x1C) = 1;
            *(u8*)(arg0 + 0x1D) = (u8)(arg1 == 0);
            *(u8*)(arg0 + 0x1E) = 0;
        }
    }
}

// 0x80093C20
void RobotEvolutionSmasher_SetHighlight(u8* arg0, s32 arg1) {
    if (*(u8*)(arg0 + 0x24) == (u32)arg1) {
        return;
    }
    if (arg1 != 0) {
        u8* src = *(u8**)(arg0 + 0x10);
        f32 pos[4];
        pos[0] = *(f32*)(src + 0x8);
        pos[1] = *(f32*)(src + 0xC);
        pos[2] = *(f32*)(src + 0x10);
        pos[3] = lbl_805FDB20;
        SpawnEffectAt(gParticleEffectMgr, 0x040EE80CU, pos, (u8**)(arg0 + 0x14));
    } else {
        u8* a = *(u8**)(arg0 + 0x14);
        if (a != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, a);
            *(u8**)(arg0 + 0x14) = NULL;
        }
        u8* b = *(u8**)(arg0 + 0x18);
        if (b != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, b);
            *(u8**)(arg0 + 0x18) = NULL;
        }
    }
    *(u8*)(arg0 + 0x24) = (u8)arg1;
}

// 0x80093E5C
// Smasher hit: spawns the hit effect at the smasher's position.
void RobotEvolutionExperiment_SmasherHit(u8* arg0) {
    RobotEvolutionExperiment_SpawnSmasherEffect(arg0, 0xF7A1EDD6u);
}

// 0x80093F0C
// Smasher miss: spawns the miss effect at the smasher's position.
void RobotEvolutionExperiment_SmasherMiss(u8* arg0) {
    RobotEvolutionExperiment_SpawnSmasherEffect(arg0, 0x1166D3AFu);
}

// 0x80096D3C
// Passes the manager (fn_8006FBDC result, still in r3) to ReactorLeak_ManipulateFastener.
void ReactorLeakManipulateFastener(void) {
    ReactorLeak_ManipulateFastener(fn_8006FBDC());
}

// 0x80096D60
// Drains the meter at +0x35C (clamped 0..1), then plays/updates/stops three zone sounds depending on which
// of three ranges the meter value is in; finally remembers the value at +0x360.
void ReactorLeak_UpdateMeterSounds(u8* p, f32 dt) {
    f32 r[6];
    f32 zero;
    f32 one;
    f32 half;
    f32 v;
    f32 lo;
    f32 hi;
    f32 mid;
    f32 d;
    s32 i;

    v = *(f32*)(p + 0x35C) - dt * lbl_80347080[Experiment_GetGrade(p)];
    *(f32*)(p + 0x35C) = v;
    if (v < lbl_805FDB28) {
        v = lbl_805FDB28;
    } else if (v > lbl_805FDB64) {
        v = lbl_805FDB64;
    }
    zero = lbl_805FDB28;
    one = lbl_805FDB64;
    half = lbl_805FDB80;
    *(f32*)(p + 0x35C) = v;
    lo = lbl_805FC5E0[0];
    hi = lbl_805FC5E0[1];
    f32 h = half * (hi - lo);
    r[0] = zero;
    r[5] = one;
    r[1] = lo + h;
    r[2] = lo - h;
    r[3] = hi + h;
    r[4] = hi - h;
    for (i = 0; i < 3; i++) {
        f32 cur = *(f32*)(p + 0x35C);
        lo = r[i * 2];
        hi = r[i * 2 + 1];
        if (cur >= lo && cur <= hi) {
            f32 prev = *(f32*)(p + 0x360);
            if (prev < lo || prev > hi) {
                PlayExperimentSound(NULL, gReactorLeakMeterSounds[i], 1);
            }
            hi = r[i * 2 + 1];
            lo = r[i * 2];
            f32 hw = half * (hi - lo);
            mid = hw + lo;
            d = *(f32*)(p + 0x35C) - mid;
            if ((i == 0 && d < zero) || (i == 2 && d > zero)) d = lbl_805FDB28;
            SetExperimentSoundVolume(NULL, gReactorLeakMeterSounds[i], one - (f32)fabs(d) / hw);
        } else {
            f32 prev = *(f32*)(p + 0x360);
            if (prev >= r[i * 2] && prev <= r[i * 2 + 1]) {
                StopExperimentSound(NULL, gReactorLeakMeterSounds[i]);
            }
        }
    }
    *(f32*)(p + 0x360) = *(f32*)(p + 0x35C);
}

// 0x80096F6C
// Takes the eight entries at +0x194 out and clears them, then puts each one back at the slot
// index that ReactorLeakDirectionOctant returns for its record position.
void ReactorLeak_SortRingSlots(u8* arg0) {
    u8* saved[8];
    s32 i;

    for (i = 0; i < 8; i++) {
        saved[i] = *(u8**)(arg0 + 0x194 + i * 4);
        *(void**)(arg0 + 0x194 + i * 4) = 0;
    }
    for (i = 0; i < 8; i++) {
        u8* p = saved[i];
        u8* rec = *(u8**)(p + 0x4);
        f32 pos[3];
        s32 idx;

        pos[0] = *(f32*)(rec + 0x0);
        pos[1] = *(f32*)(rec + 0x4);
        pos[2] = *(f32*)(rec + 0x8);
        idx = ReactorLeakDirectionOctant(pos);
        *(void**)(arg0 + 0x194 + idx * 4) = p;
    }
}

// 0x80097064
// Classifies the xz direction of a vector (y cleared) against +z into one of 8 octants: the angle
// to +z in units of pi/2 selects 0..4, mirrored (7..5) when x >= 0.
s32 ReactorLeakDirectionOctant(f32* v) {
    f32 refLen = 0.0f;
    f32 vLen = 0.0f;
    f32 deg = lbl_805FDB28;
    f32 zero = lbl_805FDB28;
    f32 one = lbl_805FDB64;

    f32 rz = zero * zero;
    f32 rLen2 = one * one + (rz + rz);
    f32 dotRef = one * v[2] + (zero * v[0] + rz);
    v[1] = zero;
    if (!(rLen2 <= zero)) refLen = sqrtf(rLen2);  // original: frsqrte with two Newton steps
    f32 vLen2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (!(vLen2 <= lbl_805FDB28)) vLen = sqrtf(vLen2);
    f32 prod = refLen * vLen;
    if (!(prod <= lbl_805FDB28)) {
        f32 c = dotRef / prod;
        f32 lo = lbl_805FDB38;
        f32 r = lo;
        if (!(c < lo)) {
            r = lbl_805FDB64;
            if (!(c > lbl_805FDB64)) r = c;
        }
        f32 c2 = r;
        r = lbl_805FDB38;
        if (!(c2 < lbl_805FDB38)) {
            r = lbl_805FDB64;
            if (!(c2 > lbl_805FDB64)) r = c2;
        }
        deg = lbl_805FDB84 * (f32)fn_8033F1F4((f64)r);
    }
    if (v[0] < lbl_805FDB28) {
        if (deg < lbl_805FDB40) return 0;
        if (deg < lbl_805FDB94) return 1;
        if (deg < lbl_805FDB98) return 2;
        if (deg < lbl_805FDB9C) return 3;
        return 4;
    }
    if (deg < lbl_805FDB40) return 0;
    if (deg < lbl_805FDB94) return 7;
    if (deg < lbl_805FDB98) return 6;
    if (deg < lbl_805FDB9C) return 5;
    return 4;
}

// 0x800972CC
// Weighted random pick over the four-stage table set; returns 0..2, or -1 for none.
s32 ReactorLeak_PickLeakLevel(u8* arg0) {
    f32 f29 = lbl_805FDB64 - (lbl_805FDB64 - (*(f32*)(arg0 + 0x358) / lbl_805FDB3C));
    s32 i0 = Experiment_GetGrade(arg0);
    if (lbl_803470A0[i0] == 2) f29 *= f29;
    s32 i1 = Experiment_GetGrade(NULL);
    f32 f30 = lbl_803470F0[i1];
    s32 i2 = Experiment_GetGrade(NULL);
    f30 = f29 * (lbl_80347120[i2] - f30);
    s32 i3 = Experiment_GetGrade(NULL);
    f32 f31 = lbl_803470F0[i3] + f30;
    s32 i4 = Experiment_GetGrade(NULL);
    f30 = lbl_80347100[i4];
    s32 i5 = Experiment_GetGrade(NULL);
    f30 = f29 * (lbl_80347130[i5] - f30);
    s32 i6 = Experiment_GetGrade(NULL);
    f32 f28 = lbl_80347100[i6] + f30;
    s32 i7 = Experiment_GetGrade(NULL);
    f30 = lbl_80347110[i7];
    s32 i8 = Experiment_GetGrade(NULL);
    f30 = f29 * (lbl_80347140[i8] - f30);
    s32 i9 = Experiment_GetGrade(NULL);
    f29 = lbl_80347110[i9] + f30;
    f32 f1 = f31 + f28;
    f32 total = f29 + f1;
    f32 r = total * (2.3283064e-10f * (f32)RandomU32());
    if (r < f31) return 0;
    if (r < f1) return 1;
    if (r < total) return 2;
    return -1;
}

// 0x80097488
// Current leak object of the reactor-leak manager (manager +0x1D8).
void* ReactorLeakGetCurrentLeak(void) {
    return *(void**)(fn_8006FBDC() + 0x1D8);
}

// 0x800974AC
// Swaps the object stored at +0x1D8 (releasing the old one into +0x1DC) and
// caches a float lookup for the new object at +0x374.
void ReactorLeak_SetCurrentLeak(u8* p, u8* obj) {
    if (*(u8**)(p + 0x1D8) != NULL) {
        ReactorLeak_SetLeakEffect(*(u8**)(p + 0x1D8), 0);
        *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
    }
    *(u8**)(p + 0x1D8) = obj;
    if (obj != NULL) {
        s32 idx = (ReactorLeak_SetLeakEffect(obj, 1), Experiment_GetGrade(NULL));
        *(f32*)(p + 0x374) = lbl_803471A0[idx];
    }
}
}

// 0x80097574
extern "C" void fn_80097574(u8* a3) {
    f32 t0 = lbl_805FDBA0;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = -1;
    *(f32*)(a3 + 0x1c) = t0;
}

extern "C" {
// 0x800975D0
// Shell record setup: owner object, the two bytes of the definition, then the shell's position
// index looked up by name ("shell_%d"); the record's last position is nudged halfway toward the
// previous flagged one.
void ReactorShell_Init(u8* p, u8* def, u8* owner, s32 idx) {
    u8 b0 = def[0];
    u8 b1 = def[1];
    *(u8**)p = owner;
    *(u8*)(p + 8) = b0;
    *(u8*)(p + 9) = b1;
    char name[16];
    SysSprintf(name, "shell_%d", idx + 1);
    u32 hash = StringHash(name);
    u8* obj = *(u8**)p;
    *(s32*)(p + 4) = Skeleton_FindBoneByHash((*(VGetPtrFn*)(*(u8**)obj + 0x10))(obj), (s32)hash);
    obj = *(u8**)p;
    s32 n = *(s32*)(p + 4);
    u8* tab = *(u8**)(*(VGetPtrFn*)(*(u8**)obj + 0x10))(obj);
    s32 sel = 0;
    for (s32 i = n - 1; i > 0; i--) {
        if (*(u32*)(*(u8**)(tab + 0xC) + i * 8 + 4) & 1) {
            sel = i;
            break;
        }
    }
    u8* base = *(u8**)(tab + 0x4);
    u8* a = base + sel * 0x30;
    u8* b = base + n * 0x30;
    f32 dx = *(f32*)(b + 0x24) - *(f32*)(a + 0x24);
    f32 dy = *(f32*)(b + 0x28) - *(f32*)(a + 0x28);
    f32 dz = *(f32*)(b + 0x2C) - *(f32*)(a + 0x2C);
    *(f32*)(b + 0x24) = *(f32*)(b + 0x24) + dx * 0.5f;
    *(f32*)(b + 0x28) = *(f32*)(b + 0x28) + dy * 0.5f;
    *(f32*)(b + 0x2C) = *(f32*)(b + 0x2C) + dz * 0.5f;
}

// 0x800977BC
// Shake effect: advances the timer at +0x1C, finds the last active entry of the owner's track list, takes the
// direction between that point and the end point, scales it by a sine mix and the highest level among the
// attached slots (+0x14 list of +8 entries, +0xC list of +9 entries), and nudges the end point by it.
void ReactorShell_UpdateShake(u8* p, f32 dt) {
    f32 dir[3];
    s32 n;
    s32 idx;
    s32 off;
    s32 maxLvl;
    u8* owner;
    u8* track;
    u8* base;
    u8* a;
    u8* b;
    u8* tgt;
    s32 cnt;
    s32 k;

    *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + dt;
    owner = *(u8**)p;
    track = *(u8**)((*(u8*(**)(u8*))(*(u8**)owner + 0x10))(owner));
    n = *(s32*)(p + 0x4);
    idx = n - 1;
    off = idx * 8;
    if (idx > 0) {
        s32 c = idx;
        s32 hit = 0;
        for (; c > 0; c--) {
            if (*(u32*)(*(u8**)(track + 0xC) + off + 4) & 1) {
                hit = 1;
                break;
            }
            off -= 8;
            idx--;
        }
        if (!hit) idx = 0;
    } else {
        idx = 0;
    }
    base = *(u8**)(track + 0x4);
    cnt = *(u8*)(p + 0x8);
    maxLvl = 0;
    a = base + idx * 0x30;
    b = base + n * 0x30;
    dir[0] = *(f32*)(b + 0x24) - *(f32*)(a + 0x24);
    dir[1] = *(f32*)(b + 0x28) - *(f32*)(a + 0x28);
    dir[2] = *(f32*)(b + 0x2C) - *(f32*)(a + 0x2C);
    for (k = 0; k < cnt; k++) {
        s32 lvl = *(u8*)(*(u8**)(p + 0x14 + k * 4) + 0x26C);
        if (lvl > maxLvl) maxLvl = lvl;
    }
    cnt = *(u8*)(p + 0x9);
    for (k = 0; k < cnt; k++) {
        s32 lvl = *(u8*)(*(u8**)(p + 0xC + k * 4) + 0x26C);
        if (lvl > maxLvl) maxLvl = lvl;
    }
    if (maxLvl > 0) {
        f32 t;
        f32 s1;
        f32 s2;
        f32 s3;
        f32 scale;
        tgt = *(u8**)(track + 0x4) + n * 0x30;
        t = *(f32*)(p + 0x1C) * lbl_805FDBA8;
        s1 = sinf(lbl_805FDBAC * t);
        s2 = sinf(lbl_805FDBAC * (lbl_805FDBB0 * (*(f32*)(p + 0x1C) * lbl_805FDBA8)));
        s3 = sinf(lbl_805FDBAC * (lbl_805FDBB4 * (*(f32*)(p + 0x1C) * lbl_805FDBA8)));
        scale = ((f32)maxLvl * (lbl_805FDBB8 * (s3 + (s1 + s2)))) * lbl_805FDBBC;
        *(f32*)(tgt + 0x24) = *(f32*)(tgt + 0x24) + dir[0] * scale;
        *(f32*)(tgt + 0x28) = *(f32*)(tgt + 0x28) + dir[1] * scale;
        *(f32*)(tgt + 0x2C) = *(f32*)(tgt + 0x2C) + dir[2] * scale;
    }
}

// 0x80097A18
// Shell instance setup: binds the owner, picks the "shell_%d_%cLoc%d" location by name ('b' or
// 's' by the virtual query at +0xBC), orients it and rolls the initial direction flag.
void ReactorFastener_Init(u8* p, u8* owner, s32 a, s32 b) {
    ScopedLock sl;
    ScopedLockCtor(&sl);
    (*(VCallIntFn*)(*(u8**)p + 0x14))(p, 1);
    ScopedLockDtor(&sl, -1);
    *(u8**)(p + 0x264) = owner;
    s32 kind = (*(VGetIntFn*)(*(u8**)p + 0xBC))(p);
    s32 c = 0x62;
    if (kind == 0) c = 0x73;
    char name[16];
    SysSprintf(name, "shell_%d_%cLoc%d", a + 1, c, b + 1);
    *(u32*)(p + 0x268) = (u32)AttachedEffects_FindRecord(owner + 0x94, StringHash(name));
    ReactorFastener_SetLeakLevel(p, 0);
    ReactorFastener_UpdatePose(p);
    f32 r = 2.3283064e-10f * (f32)RandomU32();
    *(u8*)(p + 0x26D) = r < lbl_80347190[Experiment_GetGrade(NULL)] ? 1 : 0;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = -1.0f;
    *(u8*)(p + 0x26E) = 1;
}
}

// 0x80097BCC
// Copies the three floats at +0x5C, +0x60 and +0x64 of record [index] of the table at +0x98 of the object
// that the pointer at +0x264 refers to into a3 (index is the value at +0x268, records are 0xC8 bytes).
extern "C" void ReactorFastener_GetLocatorPos(u8* a3, u8* a4) {
    s32 index = *(s32*)(a4 + 0x268);
    u8* owner = *(u8**)(a4 + 0x264);
    u8* record = *(u8**)(owner + 0x98) + index * 0xC8;
    *(f32*)(a3 + 0x0) = *(f32*)(record + 0x5C);
    *(f32*)(a3 + 0x4) = *(f32*)(record + 0x60);
    *(f32*)(a3 + 0x8) = *(f32*)(record + 0x64);
}

extern "C" {
// 0x80097BFC
// Poses the shell node: its orientation is the entry's matrix quaternion turned -1 rad about X,
// its position the entry's position pushed along the facing (forward when +0x26C is set, back
// by a small step otherwise).
void ReactorFastener_UpdatePose(u8* p) {
    u8* owner = *(u8**)(p + 0x264);
    Quat q;
    QuatFromMtx(&q, (const f32*)(*(u8**)(owner + 0x98) + *(s32*)(p + 0x268) * 0xC8 + 0x38));
    Vec3 axis = { 1.0f, 0.0f, 0.0f };
    Quat r;
    QuatFromAxisAngle(&r, &axis, -1.0f);
    q = QuatMulRaw(q, r);
    u8* node = *(u8**)(p + 0x4);
    *(f32*)(node + 0xC)  = q.x;
    *(f32*)(node + 0x10) = q.y;
    *(f32*)(node + 0x14) = q.z;
    *(f32*)(node + 0x18) = q.w;
    NodeMarkDirty(p);

    u8* ent = *(u8**)(owner + 0x98) + *(s32*)(p + 0x268) * 0xC8;
    Vec3 pos = { *(f32*)(ent + 0x5C), *(f32*)(ent + 0x60), *(f32*)(ent + 0x64) };
    Vec3 fwd;
    if (*(u8*)(p + 0x26C) != 0) {
        f32 t = (f32)*(u8*)(p + 0x26C) / (f32)lbl_80347170[Experiment_GetGrade(NULL)];
        Quat_GetMatrixAxis(&fwd.x, (u8*)&q);
        Vec3 n = Vec3Normalized(fwd);
        f32 s = 0.2f * t;
        pos.x = pos.x + n.x * s;
        pos.y = pos.y + n.y * s;
        pos.z = pos.z + n.z * s;
    } else {
        Quat_GetMatrixAxis(&fwd.x, (u8*)&q);
        Vec3 n = Vec3Normalized(fwd);
        pos.x = pos.x - n.x * 0.05f;
        pos.y = pos.y - n.y * 0.05f;
        pos.z = pos.z - n.z * 0.05f;
    }
    node = *(u8**)(p + 0x4);
    *(f32*)(node + 0x0) = pos.x;
    *(f32*)(node + 0x4) = pos.y;
    *(f32*)(node + 0x8) = pos.z;
    NodeMarkDirty(p);
}
}

// 0x800980B8
u32 ReactorFastenerIsDecoy(void* a3) {
    return (u32)*(u8*)((u8*)a3 + 0x26D);
}

// 0x800980C0
s32 ReactorFastenerAdjustmentsRequired(void* a3) {
    return (s32)*(u8*)((u8*)a3 + 0x26C);
}

extern "C" {
// 0x800980F8
// Reactor-leak seal level setter: when the level is non-zero and being set to 0, resets the timers,
// feeds the delta to ReactorHeart_AddPressure and plays the seal-off sound. Otherwise clamps the new level to the
// per-difficulty maximum, stores it, and blends the two colour constants by level/max minus the
// object's current colour (from the shader-dispatch table), writing the colour delta to the target.
void ReactorFastener_SetLeakLevel(u8* arg0, s32 arg1) {
    if (*(u8*)(arg0 + 0x26C) != 0 && arg1 == 0) {
        *(f32*)(arg0 + 0x270) = lbl_80347030[Experiment_GetGrade(NULL)];
        *(f32*)(arg0 + 0x274) = ReactorHeart_AddPressure(*(u8**)(arg0 + 0x264), lbl_80347020[Experiment_GetGrade(NULL)]);
        PlayExperimentSound(NULL, StringHash("reactor_leak_leak_seal_off_01"), 1);
    }
    s32 maxLevel = lbl_80347170[Experiment_GetGrade(NULL)];
    s32 level = arg1;
    if (level < 0) level = 0;
    else if (level > maxLevel) level = maxLevel;
    *(u8*)(arg0 + 0x26C) = (u8)level;
    *(f32*)(arg0 + 0x278) = -1.0f;
    u8* obj = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
    u8* info = *(u8**)(fn_801DA788(obj, 0) + 0x10);
    u8* node = *(u8**)(info + 0x70);
    f32 cur[4];
    for (s32 i = 0; i < 4; i++) {
        u8* ent = gSgPassTypeFuncs + *(u8*)(node + 0xC) * 4;
        u32 bits = (*(GetBitsFn*)(ent + 0x30))(*(void**)(node + 0x8), 0x135 + i, ent);
        cur[i] = *(f32*)&bits;
    }
    f32 t = (f32)*(u8*)(arg0 + 0x26C) / (f32)maxLevel;
    if ((s8)lbl_805FB148 == 0) {
        lbl_803C6AC0[0] = 0.2f;
        lbl_803C6AC0[1] = 0.2f;
        lbl_803C6AC0[2] = 0.2f;
        lbl_803C6AC0[3] = 1.0f;
        lbl_805FB148 = 1;
    }
    if ((s8)lbl_805FB149 == 0) {
        lbl_803C6AD0[0] = 1.0f;
        lbl_803C6AD0[1] = 0.7f;
        lbl_803C6AD0[2] = 0.2f;
        lbl_803C6AD0[3] = 1.0f;
        lbl_805FB149 = 1;
    }
    f32 dr = lbl_803C6AD0[0] - lbl_803C6AC0[0];
    f32 dg = lbl_803C6AD0[1] - lbl_803C6AC0[1];
    f32 db = lbl_803C6AD0[2] - lbl_803C6AC0[2];
    f32 da = lbl_803C6AD0[3] - lbl_803C6AC0[3];
    f32 r = lbl_803C6AC0[0] + dr * t;
    f32 g = lbl_803C6AC0[1] + dg * t;
    f32 b = lbl_803C6AC0[2] + db * t;
    f32 outR = r - cur[0];
    f32 outG = g - cur[1];
    f32 outB = b - cur[2];
    f32 outA = 1.0f - cur[3];
    u8* obj2 = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
    u8* dst = fn_801DA788(obj2, 0);
    *(f32*)(dst + 0x5C) = outR;
    *(f32*)(dst + 0x60) = outG;
    *(f32*)(dst + 0x64) = outB;
    *(f32*)(dst + 0x68) = outA;
    (void)da;
}
}

// 0x80098560
extern "C" s32 fn_80098560(void) {
    return 0;
}

// 0x8009863C
extern "C" s32 fn_8009863C(void) {
    return 1;
}

extern "C" {
// 0x80098644
void fn_80098644(void) {
    *(f32*)(lbl_803C6AE0 + 0x0) = lbl_805FDBA0;
    *(f32*)(lbl_803C6AE0 + 0x4) = lbl_805FDBD8;
    *(f32*)(lbl_803C6AE0 + 0x8) = lbl_805FDBA0;
}

// 0x8009875C
// Computes the four floats of the target vector from the dispatch table and writes the offset result
// (vector difference) into the sub-object at +0x5C..+0x68.
void ReactorLeak_SetRingLightColor(u8* arg0, u8* arg1) {
    u8* t = fn_801DA788((*(GetPtrFn*)(*(u8**)arg0 + 0xC))(arg0), 0);
    u8* obj = *(u8**)(t + 0x10);
    u8* d = *(u8**)(obj + 0x70);
    f32 A = S32BitsToF32(DispatchByType(d, 0x135));
    f32 B = S32BitsToF32(DispatchByType(d, 0x136));
    f32 C = S32BitsToF32(DispatchByType(d, 0x137));
    f32 D = S32BitsToF32(DispatchByType(d, 0x138));
    f32 dx = *(f32*)(arg1 + 0x0) - A;
    f32 dy = *(f32*)(arg1 + 0x4) - B;
    f32 dz = *(f32*)(arg1 + 0x8) - C;
    f32 dw = *(f32*)(arg1 + 0xC) - D;
    u8* t2 = fn_801DA788((*(SetFloatsFn*)(*(u8**)arg0 + 0xC))(arg0, dz, *(f32*)(arg1 + 0x8), dy, *(f32*)(arg1 + 0x4), dx, D), 0);
    *(f32*)(t2 + 0x5C) = dx;
    *(f32*)(t2 + 0x60) = dy;
    *(f32*)(t2 + 0x64) = dz;
    *(f32*)(t2 + 0x68) = dw;
}

// 0x800988F0
// Updates the colour fade of the HUD element: picks the target colour from the value arg1
// (red above the high threshold, orange above the low one, yellow if positive, else the
// default grey), reads the current colour through the class table gSgPassTypeFuncs (
// keys 0x135..0x138) and stores the difference at +0x5C..+0x68 of the owner part.
void ReactorLightSetLevelColour(u8* arg0, s32 arg1) {
    typedef u8* (*VGet)(u8*);
    typedef u32 (*Getter)(u8*, s32, u8*);
    if (lbl_805FB150 == 0) {
        lbl_803C6AF0[0] = 0.2f;
        lbl_803C6AF0[1] = 0.2f;
        lbl_803C6AF0[2] = 0.2f;
        lbl_803C6AF0[3] = 1.0f;
        lbl_805FB150 = 1;
    }
    f32 col[4] = {lbl_803C6AF0[0], lbl_803C6AF0[1], lbl_803C6AF0[2], lbl_803C6AF0[3]};
    s32 lvl = Experiment_GetGrade(lbl_803C6AF0);
    if (arg1 > lbl_80347160[lvl]) {
        col[0] = 1.0f; col[1] = 0.0f; col[2] = 0.0f; col[3] = 1.0f;
    } else if (arg1 > lbl_80347150[Experiment_GetGrade(NULL)]) {   // argument ignored
        col[0] = 1.0f; col[1] = 0.5f; col[2] = 0.0f; col[3] = 1.0f;
    } else if (arg1 > 0) {
        col[0] = 1.0f; col[1] = 1.0f; col[2] = 0.0f; col[3] = 1.0f;
    }
    u8* part = fn_801DA788((*(VGet*)(*(u8**)arg0 + 0xC))(arg0), 0);
    u8* q = *(u8**)(*(u8**)(part + 0x10) + 0x70);
    f32 cur[4];
    static const s32 keys[4] = {0x135, 0x136, 0x137, 0x138};
    for (s32 i = 0; i < 4; i++) {
        u8* slot = gSgPassTypeFuncs + *(u8*)(q + 0xC) * 4;
        u32 bits = (*(Getter*)(slot + 0x30))(*(u8**)(q + 0x8), keys[i], slot);
        cur[i] = *(f32*)&bits;
    }
    f32 d0 = col[0] - cur[0];
    f32 d1 = col[1] - cur[1];
    f32 d2 = col[2] - cur[2];
    f32 d3 = col[3] - cur[3];
    u8* out = fn_801DA788((*(VGet*)(*(u8**)arg0 + 0xC))(arg0), 0);
    *(f32*)(out + 0x5C) = d0;
    *(f32*)(out + 0x60) = d1;
    *(f32*)(out + 0x64) = d2;
    *(f32*)(out + 0x68) = d3;
}

// 0x80098BA0
void fn_80098BA0(void) {
    *(f32*)(lbl_803C6B00 + 0x0) = lbl_805FDC08;
    *(f32*)(lbl_803C6B00 + 0x4) = lbl_805FDC04;
    *(f32*)(lbl_803C6B00 + 0x8) = lbl_805FDC08;
}

// 0x80098BC0
// Whether the hammer saw a swing: tail call through its vtable slot +0xC4 (Entity_ReactorLeakHammer_ManipulationDetected). The callee returns a byte:
// read as a word on the PC its upper bytes were left over and every frame counted as a swing.
u32 ReactorLeakManipulationDetected(void* a0) {
    return (*(ObjFn*)(*(u8**)a0 + 0xC4))(a0);
}

// 0x80098CA8
// Resets the sub-object at +0x268 to fixed values and clears the counter at +0x300.
void Entity_ReactorLeakHammer_Init(u8* arg0) {
    s8 buf[3];

    fn_801F8F34(arg0 + 0x268, lbl_805FDC10);
    fn_801F8FA0(arg0 + 0x268, lbl_805FDC14);
    buf[0] = 0;
    buf[1] = -1;
    buf[2] = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x268, buf, 1);
    *(s32*)(arg0 + 0x300) = 0;
    *(f32*)(arg0 + 0x2FC) = lbl_805FDC18;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x268);
}

// 0x80098D60
// Returns the flag byte at +0x2f8; when set and the value at +0x2fc is above lbl_805FDC1C, copies it to +0x270.
u8 Entity_ReactorLeakHammer_ManipulationDetected(u8* p) {
    if (*(u8*)(p + 0x2f8) != 0) {
        f32 t = *(f32*)(p + 0x2fc);
        if (t > lbl_805FDC1C) *(f32*)(p + 0x270) = t;
    }
    return *(u8*)(p + 0x2f8);
}

// 0x80098D88
void fn_80098D88(void) {
    *(f32*)(lbl_803C6B10 + 0x0) = lbl_805FDC1C;
    *(f32*)(lbl_803C6B10 + 0x4) = lbl_805FDC20;
    *(f32*)(lbl_803C6B10 + 0x8) = lbl_805FDC1C;
}

// 0x80098E74
// Resets the shell timer state: index 0, a table value by difficulty at +0x298, +0x270 = 0 and
// +0x274 = 0.16.
void ReactorHeart_Init(u8* arg0) {
    s32 d = Experiment_GetGrade(NULL);
    *(s32*)(arg0 + 0x268) = 0;
    *(f32*)(arg0 + 0x298) = lbl_80346FC0[d];
    *(f32*)(arg0 + 0x270) = 0.0f;
    *(f32*)(arg0 + 0x274) = 0.16f;
}

// 0x80099078
// Resets the per-object counters and picks the 0x298 target from the Experiment_GetGrade index.
// The original also contains a block after its early branch that nothing jumps to; not reproduced.
void ReactorHeart_Reset(u8* arg0) {
    s32 i = Experiment_GetGrade(arg0);
    *(s32*)(arg0 + 0x268) = 0;
    *(f32*)(arg0 + 0x298) = lbl_80346FC0[i];
    *(f32*)(arg0 + 0x270) = lbl_805FDC28;
}

// 0x800998E4
// Builds a quaternion about a fixed axis (constants lbl_805FDC28/2C) with angle farg0 * lbl_805FDC44,
// copies it into the sub-record at +0x264 -> +0x4 and sets the flag bits 0x8000/0x10000000/0x4000.
void ReactorHeart_SetRollAngle(u8* arg0, f32 farg0) {
    Quat q;
    Vec3 axis;
    axis.x = lbl_805FDC28;
    axis.y = lbl_805FDC2C;
    axis.z = lbl_805FDC28;
    QuatFromAxisAngle(&q, &axis, lbl_805FDC44 * farg0);
    u8* rec = *(u8**)(arg0 + 0x264);
    if (rec != NULL) {
        u8* sub = *(u8**)(rec + 0x4);
        *(f32*)(sub + 0xC) = q.x;
        *(f32*)(sub + 0x10) = q.y;
        *(f32*)(sub + 0x14) = q.z;
        *(f32*)(sub + 0x18) = q.w;
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x8000;
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x10000000;
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x4000;
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x10000000;
    }
}

// Adds v to the value at +0x298 and clamps it into the [lbl_80346FC0, lbl_80346FD0] range that
// Experiment_GetGrade selects. The asm also leaves (new - old) in f1 on return; the existing
// declaration is void and callers ignore it.
// 0x800999B4
f32 ReactorHeart_AddPressure(u8* obj, f32 v) {
    f32 old = *(f32*)(obj + 0x298);
    *(f32*)(obj + 0x298) = old + v;
    s32 i1 = Experiment_GetGrade(obj);
    f32 hi = lbl_80346FD0[i1];
    // The second call receives the first result still in r3.
    s32 i2 = Experiment_GetGrade((void*)(uintptr_t)i1);
    f32 lo = lbl_80346FC0[i2];
    f32 cur = *(f32*)(obj + 0x298);
    f32 res;
    if (lo < hi) {
        if (cur < lo) {
            res = lo;
        } else if (cur > hi) {
            res = hi;
        } else {
            res = cur;
        }
    } else {
        if (cur < hi) {
            res = hi;
        } else if (cur > lo) {
            res = lo;
        } else {
            res = cur;
        }
    }
    *(f32*)(obj + 0x298) = res;
    return res - old;  // net change after clamping
}
}

// 0x80099A90
void ReactorHeartResetTimer(void* a3) {
    *(f32*)((u8*)a3 + 0x270) = lbl_805FDC28;
}

extern "C" {
// 0x800ABC80
// Hides the projectile: runs GrowJuiceProjectile_ReleaseTrails, puts its position at (-A, -A, -B) with A = lbl_805FDF98,
// B = lbl_805FDF9C, and sets bits 0x8000, 0x10000000, 0x4000, 0x10000000 in the record's flags (+0x20).
void GrowJuiceProjectile_PositionToHide(void* a0) {
    if (a0 != NULL) {
        GrowJuiceProjectile_ReleaseTrails(a0);
        u8* rec = *(u8**)((u8*)a0 + 0x4);
        *(f32*)(rec + 0x0) = -lbl_805FDF98;
        *(f32*)(rec + 0x4) = -lbl_805FDF98;
        *(f32*)(rec + 0x8) = -lbl_805FDF9C;
        *(u32*)(rec + 0x20) |= 0x8000u;
        *(u32*)(rec + 0x20) |= 0x10000000u;
        *(u32*)(rec + 0x20) |= 0x4000u;
        *(u32*)(rec + 0x20) |= 0x10000000u;
    }
}

// 0x800ABD34
// True when the squared length of the position vector (record at +0x4, floats x/y/z at +0/+4/+8)
// is at least lbl_805FDFBC.
s32 GrowJuiceProjectile_PassedFarBoundary(void* a0) {
    if (a0 != NULL) {
        u8* rec = *(u8**)((u8*)a0 + 0x4);
        f32 x = *(f32*)(rec + 0x0);
        f32 y = *(f32*)(rec + 0x4);
        f32 z = *(f32*)(rec + 0x8);
        if ((z * z) + ((x * x) + (y * y)) >= lbl_805FDFBC) {
            return 1;
        }
    }
    return 0;
}

// 0x800ABD80
// Walks +0x8C -> (type 1) -> chain of sub-objects; returns the final object if its +0xC is 0.
u8* GrowJuiceProjectile_GetCollisionSphere(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x8C);
    if (temp == NULL) {
        return NULL;
    }
    if (*(s32*)(temp + 0x10) != 1) {
        return NULL;
    }
    u8* v = *(u8**)(*(u8**)(temp + 0xC));
    if (v == NULL) {
        return NULL;
    }
    if (*(s32*)(v + 0x28) != 1) {
        return NULL;
    }
    u8* w = *(u8**)(*(u8**)(v + 0x24));
    if (*(s32*)(w + 0xC) == 0) {
        return w;
    }
    return NULL;
}

// 0x800ABDF0
void fn_800ABDF0(void) {
    f32 x = lbl_805FDF98, y = lbl_805FDF9C;
    *(f32*)(lbl_803C6C98 + 0x0) = x;
    *(f32*)(lbl_803C6C98 + 0x4) = y;
    *(f32*)(lbl_803C6C98 + 0x8) = x;
}

// 0x800ABE10
// Constructor: base ctor, vtable gEntityGrowJuiceSeedVtable, sets the state words at 0x264/0x268 to -1,
// the float fields 0x26C..0x29C to 0 (0x284 to 1), and 0x2A0 to 0. Returns the object.
void* GrowJuiceSeed_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)(p + 0x0) = gEntityGrowJuiceSeedVtable;
    *(s32*)(p + 0x264) = -1;
    *(s32*)(p + 0x268) = -1;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 1.0f;
    *(f32*)(p + 0x288) = 0.0f;
    *(f32*)(p + 0x28C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(f32*)(p + 0x29C) = 0.0f;
    *(s32*)(p + 0x2A0) = 0;
    return p;
}

// 0x800ABEC4
// Resets a 0x2A8-byte object to its base vtable and default fields, runs the base cleanup
// (GameEntity_Delete) and frees the block when del > 0. Returns the object.
u8* GrowJuiceSeed_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)(arg0 + 0x0) = gEntityGrowJuiceSeedVtable;
        *(s32*)(arg0 + 0x264) = -1;
        *(s32*)(arg0 + 0x268) = -1;
        *(f32*)(arg0 + 0x26C) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x270) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x274) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x278) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x27C) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x280) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x284) = lbl_805FDFC4;
        *(f32*)(arg0 + 0x288) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x28C) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x290) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x294) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x298) = lbl_805FDFC0;
        *(f32*)(arg0 + 0x29C) = lbl_805FDFC0;
        *(s32*)(arg0 + 0x2A0) = 0;
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x800ABFA8
// Sets the owner at +0x2A0, resets state, parks the scene record at (-0, -0, -1) and flags it dirty,
// then sets the four floats at +0x38..0x44 of the sub-record at +0x90 to 1.0.
void GrowJuiceSeed_Init(u8* obj, u8* owner) {
    *(u8**)(obj + 0x2A0) = owner;
    u8* rec = *(u8**)(obj + 0x4);
    *(s32*)(obj + 0x264) = 0;
    *(s32*)(obj + 0x268) = -1;
    *(f32*)(rec + 0x0) = -0.0f;
    *(f32*)(rec + 0x4) = -0.0f;
    *(f32*)(rec + 0x8) = -1.0f;
    MARK_DIRTY(obj);
    u8* sub = *(u8**)(obj + 0x90);
    *(f32*)(sub + 0x38) = 1.0f;
    *(f32*)(sub + 0x3C) = 1.0f;
    *(f32*)(sub + 0x40) = 1.0f;
    *(f32*)(sub + 0x44) = 1.0f;
}

// 0x800AC06C
// Resets the state block at +0x264..+0x2A0 to default values (ids -1, floats 0 or 1, counter 0).
void GrowJuiceSeed_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x264) = -1;
    *(s32*)(arg0 + 0x268) = -1;
    *(f32*)(arg0 + 0x26C) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x270) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x274) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x278) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x27C) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x280) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x284) = lbl_805FDFC4;
    *(f32*)(arg0 + 0x288) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x28C) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x290) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x294) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x298) = lbl_805FDFC0;
    *(f32*)(arg0 + 0x29C) = lbl_805FDFC0;
    *(s32*)(arg0 + 0x2A0) = 0;
}

// 0x800AC390
// Picks a random pose from the two weight tables for the hit object, updates the timing
// fields and the orientation quaternion, and reseeds the 0x288..0x2A0 vectors.
void GrowJuice_PickRandomPose(u8* p, f32* a, f32 dt) {
    s32 idx = Experiment_GetGrade(p);
    s32 w1 = lbl_80346CE0[idx];
    s32 w2 = lbl_80346CD0[idx];
    *(s32*)(p + 0x268) = 0;
    s32 sum = w2 + w1;
    if (sum != 0) {
        u32 rnd = RandomU32();
        if ((s32)(rnd % (u32)sum) < w1) {
            *(s32*)(p + 0x268) = 1;
            u8* o = *(u8**)(p + 0x90);
            *(f32*)(o + 0x38) = lbl_805FDFC4;
            *(f32*)(o + 0x3C) = lbl_805FDFC0;
            *(f32*)(o + 0x40) = lbl_805FDFC0;
            *(f32*)(o + 0x44) = lbl_805FDFC4;
        }
    }

    if (*(s32*)(p + 0x268) == 0) {
        f32 c = lbl_805FDFDC;
        *(f32*)(p + 0x26C) = c + c * dt;
    } else if (*(s32*)(p + 0x268) == 1) {
        *(f32*)(p + 0x26C) = lbl_805FDFE0 + dt;
    }

    f32 c0 = lbl_805FDFC0;
    f32 c1 = lbl_805FDFC4;
    *(f32*)(p + 0x270) = c0;
    *(f32*)(p + 0x274) = c1 + lbl_805FDFE4 * dt;
    if (RandomU32() & 1) {
        *(f32*)(p + 0x274) = *(f32*)(p + 0x274) * lbl_805FDFE8;
    }

    f32 va[3] = { c1, c0, c0 };
    f32 vb[3] = { c0, c0, c1 };
    fn_801458B0((f32*)(p + 0x278), va, vb);

    u32 rnd2 = RandomU32();
    f32 angle = c0 + lbl_805FDFF0 * (lbl_805FDFEC * (f32)rnd2);
    Vec3 axis = { c0, c0, c1 };
    fn_80146180(p + 0x278, &axis, angle);

    f32 a0 = a[0];
    f32 a1 = a[1];
    f32 a2 = a[2];
    *(f32*)(p + 0x288) = a0;
    *(f32*)(p + 0x28C) = a1;
    *(f32*)(p + 0x290) = a2;
    *(s32*)(p + 0x264) = 1;
    u8* q = *(u8**)(p + 0x4);
    *(f32*)(q + 0x0) = a0;
    *(f32*)(q + 0x4) = a1;
    *(f32*)(q + 0x8) = lbl_805FDFC8;
    *(u32*)(q + 0x20) |= 0x1000C000u;
    *(f32*)(p + 0x294) = a0;
    *(f32*)(p + 0x298) = a1;
    *(f32*)(p + 0x29C) = lbl_805FDFC8;
    GrowJuice_SendEventOnce(p, 0x027B184Eu);
}
}

// 0x800AC5EC
extern "C" void fn_800AC5EC(u8* a3) {
    *(s32*)(a3 + 0x264) = 2;
}

extern "C" {
// 0x800AC728
// Hides the seed: clears the +0x264 counter, sets +0x268 to -1, puts the position at (-C, -C, -D)
// with C = lbl_805FDFC0, D = lbl_805FDFC4, sets the same record flags as the projectile, and sets
// the four floats at +0x38..+0x44 of the sub-object at +0x90 to D.
void GrowJuiceSeed_PositionToHide(void* a0) {
    if (a0 != NULL) {
        u8* self = (u8*)a0;
        *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x268) = -1;
        u8* rec = *(u8**)(self + 0x4);
        *(f32*)(rec + 0x0) = -lbl_805FDFC0;
        *(f32*)(rec + 0x4) = -lbl_805FDFC0;
        *(f32*)(rec + 0x8) = -lbl_805FDFC4;
        *(u32*)(rec + 0x20) |= 0x8000u;
        *(u32*)(rec + 0x20) |= 0x10000000u;
        *(u32*)(rec + 0x20) |= 0x4000u;
        *(u32*)(rec + 0x20) |= 0x10000000u;
        u8* sub = *(u8**)(self + 0x90);
        *(f32*)(sub + 0x38) = lbl_805FDFC4;
        *(f32*)(sub + 0x3C) = lbl_805FDFC4;
        *(f32*)(sub + 0x40) = lbl_805FDFC4;
        *(f32*)(sub + 0x44) = lbl_805FDFC4;
    }
}

// 0x800AC850
// Sphere test of the ray arg1 against the target object of arg0. On a hit within the ray length
// (t <= 1) notifies arg0 and returns the hit hash, else -1.
s32 GrowJuiceSeed_TestRoundHit(u8* arg0, u8* arg1) {
    f32 t = 0.0f;
    u8* tgt = SphereTarget(arg0);
    if (SphereRayTime(arg1, tgt, &t) != 0 && t <= 1.0f) {
        GrowJuice_SendEventOnce(arg0, kHashSphereHitA);
        return (s32)kHashSphereHitA;
    }
    return -1;
}

// 0x800ACAAC
// Hit test of the ray against the node chain at +0x8C. Returns 1 and copies the object
// position into out when the hit lies inside the radius, else 0 and zeroes out.
s32 GrowJuiceSeed_TestHitPoint(u8* p, f32* a, f32* out) {
    // Node chain: p+0x8C -> type-1 node -> sub-node -> child at +0x24 (must have +0xC == 0).
    u8* node = NULL;
    u8* r6 = *(u8**)(p + 0x8C);
    if (r6 != NULL && *(s32*)(r6 + 0x10) == 1) {
        u8* x = *(u8**)(*(u8**)(r6 + 0xC));
        if (x != NULL && *(s32*)(x + 0x28) == 1) {
            node = *(u8**)(*(u8**)(x + 0x24));
            if (node == NULL || *(s32*)(node + 0xC) != 0) node = NULL;
        }
    }

    u8* q = *(u8**)(p + 0x4);
    f32 d[3];
    d[0] = a[5] - a[8];
    d[1] = a[6] - a[9];
    d[2] = a[7] - a[10];

    f32 q2 = *(f32*)(q + 0x8);
    f32 tt = q2 / lbl_805FDFD4;
    if (tt < lbl_805FDFC0) {
        tt = lbl_805FDFC0;
    } else if (tt > lbl_805FDFC4) {
        tt = lbl_805FDFC4;
    }

    // The asm reads the node radius unconditionally; a NULL node is read as 0 here.
    f32 nodeR = (node != NULL) ? *(f32*)(node + 0x3C) : 0.0f;
    f32 f30 = nodeR + tt;
    f32 f31 = a[15];

    f32 vA[3];
    vA[0] = *(f32*)(p + 0x288);
    vA[1] = *(f32*)(p + 0x28C);
    vA[2] = q2;

    f32 vB[3];
    vB[0] = (*(f32*)(p + 0x288) + lbl_805FDFC0) - *(f32*)(p + 0x288);
    vB[1] = (*(f32*)(p + 0x28C) + lbl_805FDFC0) - *(f32*)(p + 0x28C);
    f32 k26C = *(f32*)(p + 0x26C) * lbl_805FDFCC;
    f32 k270 = (lbl_805FDFCC * *(f32*)(p + 0x270)) * lbl_805FDFCC;
    f32 w4 = k26C - k270;
    vB[2] = (q2 + w4) - q2;

    f32 ret = SegmentSegmentDistSq((u8*)vA, vB, (u8*)(a + 8), (u8*)d, NULL, NULL);
    f32 sum = f31 + f30;
    if (ret <= sum * sum) {
        if (out != NULL) {
            out[0] = *(f32*)(q + 0x0);
            out[1] = *(f32*)(q + 0x4);
            out[2] = *(f32*)(q + 0x8);
        }
        return 1;
    }
    if (out != NULL) {
        out[0] = lbl_805FDFC0;
        out[1] = lbl_805FDFC0;
        out[2] = lbl_805FDFC0;
    }
    return 0;
}

// 0x800ACD04
void fn_800ACD04(void) {
    f32 x = lbl_805FDFC0, y = lbl_805FDFC4;
    *(f32*)(lbl_803C6CA8 + 0x0) = x;
    *(f32*)(lbl_803C6CA8 + 0x4) = y;
    *(f32*)(lbl_803C6CA8 + 0x8) = x;
}

// 0x800ACD24
// Constructor: base ctor, vtable gEntityGrowJuiceLauncherVtable, sets 0x264, 0x268, 0x26C to -1 and 0x270..0x278
// to 0. Returns the object.
void* GrowJuiceLauncher_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(s32*)(p + 0x264) = -1;
    *(void**)(p + 0x0) = gEntityGrowJuiceLauncherVtable;
    *(s32*)(p + 0x268) = -1;
    *(s32*)(p + 0x26C) = -1;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x274) = 0;
    *(s32*)(p + 0x278) = 0;
    return p;
}

// 0x800ACD80
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* GrowJuiceLauncher_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800ACDE0
// Stores the key looked up in the table at +0x94 plus three parameters.
void GrowJuiceLauncher_Init(u8* obj, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    *(s32*)(obj + 0x264) = (u32)AttachedEffects_FindRecord(obj + 0x94, arg3);
    *(u32*)(obj + 0x268) = arg1;
    *(u32*)(obj + 0x26C) = arg2;
    *(s32*)(obj + 0x270) = arg4;
}

// 0x800ACE48
void GrowJuiceLauncher_Reset(u8* arg0) {
    u8* h;
    u8* o;

    h = *(u8**)(arg0 + 0x274);
    *(s32*)(arg0 + 0x264) = -1;
    *(s32*)(arg0 + 0x268) = -1;
    *(s32*)(arg0 + 0x26C) = -1;
    *(s32*)(arg0 + 0x270) = 0;
    if (h != NULL) {
        Entity_Detach(h, arg0);
        o = *(u8**)(arg0 + 0x4);
        *(s32*)(o + 0x20) |= 1;
        *(void**)(arg0 + 0x274) = NULL;
    }
    h = *(u8**)(arg0 + 0x278);
    if (h != NULL) {
        Entity_Detach(arg0, h);
        o = *(u8**)(h + 0x4);
        *(s32*)(o + 0x20) |= 1;
        *(void**)(arg0 + 0x278) = NULL;
    }
}

// 0x800ACEEC
// Walks the list at +0xB0 and sets bit 0 of each node's inner flag word, calls the base update
// at 0x8006AADC, runs the virtual update at vtable slot 0x74, then clears bit 0 again.
void GrowJuiceLauncher_Update(u8* arg0, f32 farg0) {
    u8* n = *(u8**)(arg0 + 0xB0);
    while (n != NULL) {
        u8* c = *(u8**)(n + 0x4);
        if (c != NULL) {
            u8* d = *(u8**)(c + 0x4);
            *(s32*)(d + 0x20) |= 1;
        }
        n = *(u8**)(n + 0x8);
    }
    Prop_Update(arg0, farg0);
    (*(VFnObjF32*)(*(u8**)arg0 + 0x74))(arg0, farg0);
    n = *(u8**)(arg0 + 0xB0);
    while (n != NULL) {
        u8* c = *(u8**)(n + 0x4);
        if (c != NULL) {
            u8* d = *(u8**)(c + 0x4);
            *(s32*)(d + 0x20) &= ~1;
        }
        n = *(u8**)(n + 0x8);
    }
}

// 0x800ACFA4
// Fires the loaded seed: moves its object to the launcher's slot position, copies the orientation
// from fn_8014474C, sets the object's flag bits, signals it and releases the emitter slot.
void GrowJuiceLauncher_FireSeed(void* a0_) {
    u8* a0 = (u8*)a0_;
    if (a0 == NULL) return;
    u8* obj = *(u8**)(a0 + 0x278);
    if (obj == NULL) return;
    Entity_Detach(a0, obj);
    obj = *(u8**)(a0 + 0x278);
    u8* xf = *(u8**)(obj + 0x4);
    u8* slot = *(u8**)(a0 + 0x98) + *(s32*)(a0 + 0x264) * 0xC8;
    *(f32*)(xf + 0x0) = *(f32*)(slot + 0x5C);
    *(f32*)(xf + 0x4) = *(f32*)(slot + 0x60);
    *(f32*)(xf + 0x8) = *(f32*)(slot + 0x64);
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    f32 q[4];
    fn_8014474C(*(u8**)(a0 + 0x98) + *(s32*)(a0 + 0x264) * 0xC8 + 0x38, q);
    u8* obj2 = *(u8**)(a0 + 0x278);
    u8* xf2 = *(u8**)(obj2 + 0x4);
    *(f32*)(xf2 + 0xC) = q[0];
    *(f32*)(xf2 + 0x10) = q[1];
    *(f32*)(xf2 + 0x14) = q[2];
    *(f32*)(xf2 + 0x18) = q[3];
    *(u32*)(*(u8**)(obj2 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj2 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj2 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj2 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(*(u8**)(a0 + 0x278) + 0x4) + 0x20) |= 1;
    GrowJuice_SendEventOnce(*(void**)(a0 + 0x278), 0x2AB014A3u);
    *(void**)(a0 + 0x278) = NULL;
    AttachedEffects_Start(a0 + 0x94, (u32) * (s32*)(a0 + 0x264), 0x4A5503CEu);
}

// 0x800AD130
// Stores the target at +0x274, transforms the local origin through the matrix of the object's
// model (vtable +0x10 lookup) into a +/- position pair, raycasts from the target; on a hit (1) clears
// bit 0 of the scene flags and returns 1, else 0.
s32 GrowJuiceLauncher_AttachToHeart(u8* obj, u8* target) {
    f32 in[3];
    f32 vec[6];
    *(u8**)(obj + 0x274) = target;
    in[2] = 0.0f;
    in[1] = 0.0f;
    in[0] = 0.0f;
    u8* a = (*(GetFn*)(*(u8**)obj + 0x10))(obj);
    s32 key = Skeleton_FindBoneByHash(a, *(s32*)(obj + 0x26C));
    u8* b = (*(GetFn*)(*(u8**)obj + 0x10))(obj);
    u8* m = fn_8018C39C(b, key);
    f32 tx = *(f32*)(m + 0x24) + ((*(f32*)(m + 0x18) * in[2]) + ((*(f32*)(m + 0x0) * in[0]) + (*(f32*)(m + 0xC) * in[1])));
    f32 ty = *(f32*)(m + 0x28) + ((*(f32*)(m + 0x1C) * in[2]) + ((*(f32*)(m + 0x4) * in[0]) + (*(f32*)(m + 0x10) * in[1])));
    f32 tz = *(f32*)(m + 0x2C) + ((*(f32*)(m + 0x20) * in[2]) + ((*(f32*)(m + 0x8) * in[0]) + (*(f32*)(m + 0x14) * in[1])));
    vec[0] = -tx;
    vec[1] = -ty;
    vec[2] = -tz;
    vec[3] = tx;
    vec[4] = ty;
    vec[5] = tz;
    if (Entity_AttachToBone(*(u8**)(obj + 0x274), obj, *(u32*)(obj + 0x268), vec, 0) == 1) {
        *(u32*)(*(u8**)(obj + 0x4) + 0x20) &= 0xFFFFFFFEu;
        return 1;
    }
    return 0;
}

// 0x800AD29C
void GrowJuiceLauncher_Trigger(u8* arg0, u8* arg1) {
    f32 vec[3];
    u8* o;

    fn_800AC5EC(arg1);
    *(void**)(arg0 + 0x278) = arg1;
    vec[0] = lbl_805FE018;
    vec[1] = lbl_805FE018;
    vec[2] = lbl_805FE018;
    if (Entity_AttachToBone(arg0, *(u8**)(arg0 + 0x278), 0xF5343D32U, vec, 0U) == 1) {
        o = *(u8**)(*(u8**)(arg0 + 0x278) + 0x4);
        *(s32*)(o + 0x20) &= 0xFFFFFFFE;
    }
    GrowJuice_SendEventOnce(arg0, 0xA61CF023U);
    GrowJuice_SendEventOnce(*(u8**)(arg0 + 0x278), 0xA61CF023U);
}

// 0x800AD340
// Same sphere test as GrowJuiceSeed_TestRoundHit; on a hit (t <= 1) releases the object at +0x274 via GrowJuiceHeart_AddRoundHit
// and returns the hit hash 0xDC2ED9B5, else -1.
s32 GrowJuiceLauncher_TestRoundHit(u8* arg0, u8* arg1) {
    f32 t = 0.0f;
    u8* tgt = SphereTarget(arg0);
    s32 hit = 0;
    if (SphereRayTime(arg1, tgt, &t) != 0 && t <= 1.0f) hit = 1;
    if (hit != 0) {
        GrowJuiceHeart_AddRoundHit(*(u8**)(arg0 + 0x274));
        return (s32)0xDC2ED9B5u;
    }
    return -1;
}

// 0x800AD5A8
// Sphere test as above; returns 1 on a hit (t <= 1) and 0 otherwise. If out is given it receives the
// target position (+0x14) on a hit and zeros on a miss.
s32 GrowJuiceLauncher_TestHitPoint(u8* arg0, u8* arg1, f32* out) {
    f32 t = 0.0f;
    u8* tgt = SphereTarget(arg0);
    if (SphereRayTime(arg1, tgt, &t) != 0 && t <= 1.0f) {
        if (out != 0) {
            out[0] = *(f32*)(tgt + 0x14);
            out[1] = *(f32*)(tgt + 0x18);
            out[2] = *(f32*)(tgt + 0x1C);
        }
        return 1;
    }
    if (out != 0) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    }
    return 0;
}

// 0x800AD824
void fn_800AD824(void) {
    f32 x = lbl_805FE018, y = lbl_805FE030;
    *(f32*)(lbl_803C6CB8 + 0x0) = x;
    *(f32*)(lbl_803C6CB8 + 0x4) = y;
    *(f32*)(lbl_803C6CB8 + 0x8) = x;
}

// 0x800AD844
// Ctor: base ctor, then vtable, sentinel state and unit scale fields.
void* GrowJuiceTentacle_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gGrowJuiceTentacleVtable;
    *(s32*)(p + 0x264) = -1;
    *(u32*)(p + 0x268) = 0xC2FDDCDCu;
    *(s32*)(p + 0x26C) = 0;
    *(f32*)(p + 0x270) = 1.0f;
    *(f32*)(p + 0x274) = 1.0f;
    *(f32*)(p + 0x278) = 1.0f;
    *(s32*)(p + 0x330) = 0;
    *(f32*)(p + 0x360) = 0.0f;
    *(u8*)(p + 0x364) = 0;
    *(f32*)(p + 0x368) = 0.0f;
    *(f32*)(p + 0x36C) = 0.0f;
    return arg0;
}

// 0x800AD8D0
// Deleting destructor for the object: resets its vtable and fields, detaches the child at +0x26C,
// runs the base destructor and frees it when arg1 > 0. Returns arg0.
u8* GrowJuiceTentacle_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* child = *(u8**)(arg0 + 0x26C);
        *(void**)arg0 = gGrowJuiceTentacleVtable;
        *(s32*)(arg0 + 0x264) = -1;
        *(s32*)(arg0 + 0x330) = 0;
        if (child != NULL) {
            Entity_Detach(arg0, child);
            u8* c4 = *(u8**)(*(u8**)(arg0 + 0x26C) + 0x4);
            *(s32*)(c4 + 0x20) |= 1;
            *(void**)(arg0 + 0x26C) = NULL;
        }
        *(s32*)(arg0 + 0x330) = 0;
        *(f32*)(arg0 + 0x270) = lbl_805FE038;
        *(f32*)(arg0 + 0x274) = lbl_805FE038;
        *(f32*)(arg0 + 0x278) = lbl_805FE038;
        *(f32*)(arg0 + 0x360) = lbl_805FE03C;
        *(u8*)(arg0 + 0x364) = 0;
        *(f32*)(arg0 + 0x368) = lbl_805FE03C;
        *(f32*)(arg0 + 0x36C) = lbl_805FE03C;
        *(s32*)(arg0 + 0x330) = 0;
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x800AD9C4
// Initialises the follower: target at +0x26C, unit scale at +0x270..0x278, and raycasts to the target;
// on a hit (result 1) clears bit 0 of the target's scene flags. Then runs GrowJuiceTentacle_FindNodes.
void GrowJuiceTentacle_Init(u8* obj, u8* target) {
    f32 vec[6];
    *(s32*)(obj + 0x264) = 0;
    *(u32*)(obj + 0x268) = 0xC2FDDCDCu;
    *(s32*)(obj + 0x330) = 0;
    *(u8**)(obj + 0x26C) = target;
    *(f32*)(obj + 0x270) = 1.0f;
    *(f32*)(obj + 0x274) = 1.0f;
    *(f32*)(obj + 0x278) = 1.0f;
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    vec[4] = 1.0f;
    vec[5] = 1.0f;
    if (Entity_AttachToBone(obj, *(u8**)(obj + 0x26C), 0x5B34ECA4u, vec, 0) == 1) {
        *(u32*)(*(u8**)(*(u8**)(obj + 0x26C) + 0x4) + 0x20) &= 0xFFFFFFFEu;
    }
    GrowJuiceTentacle_FindNodes(obj);
}

// 0x800ADA70
// Clears the nine "BAse/node1" lookup slots at +0x334..+0x35C, then fills them from the model
// data: slot +0x35C from the "head" node of the model at +0x26C, the rest from node "BAse" of this
// object's own model at +0x8C.
void GrowJuiceTentacle_FindNodes(u8* self) {
    u8* other;
    u8* base;
    *(void**)(self + 0x334) = NULL;
    *(void**)(self + 0x338) = NULL;
    *(void**)(self + 0x33C) = NULL;
    *(void**)(self + 0x340) = NULL;
    *(void**)(self + 0x344) = NULL;
    *(void**)(self + 0x348) = NULL;
    *(void**)(self + 0x34C) = NULL;
    *(void**)(self + 0x350) = NULL;
    *(void**)(self + 0x354) = NULL;
    *(s32*)(self + 0x358) = 0;
    *(void**)(self + 0x35C) = NULL;
    other = *(u8**)(self + 0x26C);
    if (other != NULL) {
        u8* model = *(u8**)(other + 0x8C);
        if (model != NULL) {
            u8* b = ChildNodes_FindByHash(model, kHashBAse);
            if (b != NULL) {
                *(u8**)(self + 0x35C) = PhysicsBody_FindShapeByKey(b, kHashHead);
            }
        }
    }
    base = *(u8**)(self + 0x8C);
    if (base != NULL) {
        u8* b = ChildNodes_FindByHash(base, kHashBAse);
        if (b != NULL) {
            *(u8**)(self + 0x334) = PhysicsBody_FindShapeByKey(b, 0x3ED2F7AEu);
            *(u8**)(self + 0x338) = PhysicsBody_FindShapeByKey(b, kHashNode1);
            *(u8**)(self + 0x33C) = PhysicsBody_FindShapeByKey(b, 0xD0DC9682u);
            *(u8**)(self + 0x340) = PhysicsBody_FindShapeByKey(b, 0xA7DBA614u);
            *(u8**)(self + 0x344) = PhysicsBody_FindShapeByKey(b, 0x39BF33B7u);
            *(u8**)(self + 0x348) = PhysicsBody_FindShapeByKey(b, 0x4EB80321u);
            *(u8**)(self + 0x34C) = PhysicsBody_FindShapeByKey(b, 0xD7B1529Bu);
            *(u8**)(self + 0x350) = PhysicsBody_FindShapeByKey(b, 0xA0B6620Du);
            *(u8**)(self + 0x354) = PhysicsBody_FindShapeByKey(b, 0x30097F9Cu);
        }
    }
}

// 0x800ADBE0
// Resets the per-object state: clears the handles at +0x264 and +0x330, releases the object at +0x26C
// (sets bit 1 in the flags of the record it links to), then sets the scale floats and clears the timers.
void GrowJuiceTentacle_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x264) = -1;
    *(s32*)(arg0 + 0x330) = 0;
    if (*(u8**)(arg0 + 0x26C) != NULL) {
        Entity_Detach(arg0, *(u8**)(arg0 + 0x26C));
        u8* rec = *(u8**)(*(u8**)(arg0 + 0x26C) + 0x4);
        *(u32*)(rec + 0x20) = *(u32*)(rec + 0x20) | 1;
        *(void**)(arg0 + 0x26C) = NULL;
    }
    *(f32*)(arg0 + 0x270) = lbl_805FE038;
    *(f32*)(arg0 + 0x274) = lbl_805FE038;
    *(f32*)(arg0 + 0x278) = lbl_805FE038;
    *(f32*)(arg0 + 0x360) = lbl_805FE03C;
    *(u8*)(arg0 + 0x364) = 0;
    *(f32*)(arg0 + 0x368) = lbl_805FE03C;
    *(f32*)(arg0 + 0x36C) = lbl_805FE03C;
}

// 0x800ADC7C
void GrowJuiceTentacle_Update(u8* p, f32 dt) {
    u8* node = *(u8**)(p + 0xB0);
    u8* a;
    u8* b;

    while (node != NULL) {
        a = *(u8**)(node + 0x4);
        if (a != NULL) {
            b = *(u8**)(a + 0x4);
            *(s32*)(b + 0x20) |= 1;
        }
        node = *(u8**)(node + 0x8);
    }
    Prop_Update(p, dt);
    (*(void (**)(void*, f32))(*(u8**)p + 0x74))(p, dt);
    node = *(u8**)(p + 0xB0);
    while (node != NULL) {
        a = *(u8**)(node + 0x4);
        if (a != NULL) {
            b = *(u8**)(a + 0x4);
            *(s32*)(b + 0x20) &= ~1;
        }
        node = *(u8**)(node + 0x8);
    }
    fn_801B7020(p);
    a = *(u8**)(p + 0x26C);
    if (a != NULL) {
        fn_801B7020(a);
    }
    if (*(s32*)(p + 0x264) == 2) {
        *(f32*)(p + 0x360) = *(f32*)(p + 0x360) + dt;
    } else {
        *(f32*)(p + 0x360) = lbl_805FE03C;
    }
    if (*(u8*)(p + 0x364) != 0) {
        f32 rem = *(f32*)(p + 0x36C) - dt;
        *(f32*)(p + 0x36C) = rem;
        if (rem <= lbl_805FE03C) {
            *(u8*)(p + 0x364) = 0;
            GrowJuice_SendEventOnce(p, 0x8EAA2203u);
        }
    }
}


// 0x800AE200
// Sets the active flag (+0x364) and the gauge rate (+0x368) from a per-difficulty table
// chosen by the event hash arg1 (unresolved hashes); hash 0xC2FDDCDC clears the flag instead.
// A rate of 0 becomes 0.01; +0x36C gets a copy of the rate.
void GrowJuiceTentacle_SetStageTimeoutImpl(u8* arg0, u32 arg1) {
    *(u8*)(arg0 + 0x364) = 1;
    if (arg1 == 0xC2FDDCDCu) {
        *(u8*)(arg0 + 0x364) = 0;
    } else if (arg1 == 0xB5FAEC4Au) {
        *(f32*)(arg0 + 0x368) = lbl_80346BE0[Experiment_GetGrade(NULL)];
    } else if (arg1 == 0x2CF3BDF0u) {
        *(f32*)(arg0 + 0x368) = lbl_80346BF0[Experiment_GetGrade(NULL)];
    } else if (arg1 == 0x39214CD8u) {
        *(f32*)(arg0 + 0x368) = lbl_80346C20[Experiment_GetGrade(NULL)];
    } else if (arg1 == 0x5BF48D66u) {
        if (gTentacleBerserk == arg0) {
            *(f32*)(arg0 + 0x368) = lbl_80346C10[Experiment_GetGrade(NULL)];
        } else {
            *(f32*)(arg0 + 0x368) = lbl_80346C00[Experiment_GetGrade(NULL)];
        }
    } else if (arg1 == 0xF27D9F7Du) {
        *(f32*)(arg0 + 0x368) = lbl_80346C30[Experiment_GetGrade(NULL)];
    } else if (arg1 == 0x6B74CEC7u) {
        *(f32*)(arg0 + 0x368) = lbl_80346C40[Experiment_GetGrade(NULL)];
    } else if (arg1 == 0xF8963B63u) {
        *(f32*)(arg0 + 0x368) = lbl_80346C50[Experiment_GetGrade(NULL)];
    }
    if (*(f32*)(arg0 + 0x368) <= 0.0f) {
        *(f32*)(arg0 + 0x368) = 0.01f;
    }
    *(f32*)(arg0 + 0x36C) = *(f32*)(arg0 + 0x368);
}
}

// 0x800AE3A8
extern "C" void GrowJuiceTentacle_DecayBerserkValue(f32 f1) {
    gTentacleBerserkValue = gTentacleBerserkValue - f1;
}

extern "C" {

// 0x800AE680
// Random attack roll: weights w0 = lbl_80346C90[ray] and w1 = lbl_80346CA0[ray]; attack with
// chance w1 / (w0 + w1). Returns 1 to attack.
s32 GrowJuiceTentacle_ShouldAttackPlayer(void* a0) {
    if (a0 == NULL) {
        return 0;
    }
    s32 idx = Experiment_GetGrade(a0);
    s32 w0 = lbl_80346C90[idx];
    u32 w1 = (u32)lbl_80346CA0[Experiment_GetGrade((void*)(intptr_t)idx)];
    u32 total = (u32)w0 + w1;
    if (total != 0 && RandomU32() % total < w1) {
        return 1;
    }
    return 0;
}

// 0x800AE71C
// True when the tentacle points within 22.5 degrees of the reference direction.
s32 GrowJuiceTentacle_CheckHitPlayer(void* a0) {
    if (a0 == NULL) return 0;
    return TentacleAimAngle((u8*)a0) < 0.011111111f * 22.5f ? 1 : 0;
}

// 0x800AE960
// Berserk check: no while another tentacle is already berserk; the tentacle's float at +0x360 must
// reach lbl_80346C60[ray]; then the global gTentacleBerserkValue must be below lbl_805FE03C. Returns 1 to go berserk.
s32 GrowJuiceTentacle_ShouldGoBerserk(void* a0) {
    if (a0 == NULL) {
        return 0;
    }
    if (gTentacleBerserk != NULL) {
        return 0;
    }
    s32 idx = Experiment_GetGrade(a0);
    if (*(f32*)((u8*)a0 + 0x360) < lbl_80346C60[idx]) {
        return 0;
    }
    return !(gTentacleBerserkValue >= lbl_805FE03C);
}

// 0x800AEA00
// Player hit: when the object exists and fn_8006FBDC returns a record, calls GrowJuice_KnockAim(record, 1).
void GrowJuiceTentacle_HitPlayer(void* a0) {
    if (a0 != NULL) {
        u8* p = fn_8006FBDC();
        if (p != NULL) {
            GrowJuice_KnockAim(p, 1);
        }
    }
}

// 0x800AEA38
// Heart hit: when the object exists and fn_8006FBDC returns a record, calls GrowJuice_DamageHeart on it.
void GrowJuiceTentacle_HitHeart(void* a0) {
    if (a0 != NULL) {
        u8* p = fn_8006FBDC();
        if (p != NULL) {
            GrowJuice_DamageHeart(p);
        }
    }
}

// 0x800AEA6C
// Sends the tentacle berserk: stores it in gTentacleBerserk, sets the four floats at +0x38..+0x44 of
// its sub-object (+0x90) to (P, Q, Q, P), and does the same for its child (+0x26C), which also gets
// the 0xE2E205E8 / 0xBA5145F9 update.
void GrowJuiceTentacle_GoBerserk(void* a0) {
    gTentacleBerserk = (u8*)a0;
    u8* sub = *(u8**)((u8*)a0 + 0x90);
    *(f32*)(sub + 0x38) = lbl_805FE038;
    *(f32*)(sub + 0x3C) = lbl_805FE03C;
    *(f32*)(sub + 0x40) = lbl_805FE03C;
    *(f32*)(sub + 0x44) = lbl_805FE038;
    u8* child = *(u8**)(gTentacleBerserk + 0x26C);
    if (child != NULL) {
        u8* csub = *(u8**)(child + 0x90);
        *(f32*)(csub + 0x38) = lbl_805FE038;
        *(f32*)(csub + 0x3C) = lbl_805FE03C;
        *(f32*)(csub + 0x40) = lbl_805FE03C;
        *(f32*)(csub + 0x44) = lbl_805FE038;
        AttachedEffects_Start(child + 0x94, (u32)AttachedEffects_FindRecord(child + 0x94, 0xE2E205E8u), 0xBA5145F9u);
    }
}

// 0x800AEB10
// Ends the berserk state of the grow-juice tentacle: resets the scale of the tentacle and its
// child, retargets the child, then clears the berserk pointer and stores the ray-test value.
void GrowJuiceTentacle_RecoverFromBerserk(void* a0) {
    if (gTentacleBerserk != NULL) {
        u8* t = *(u8**)(gTentacleBerserk + 0x90);
        *(f32*)(t + 0x38) = 1.0f;
        *(f32*)(t + 0x3C) = 1.0f;
        *(f32*)(t + 0x40) = 1.0f;
        *(f32*)(t + 0x44) = 1.0f;
        u8* c = *(u8**)(gTentacleBerserk + 0x26C);
        if (c != NULL) {
            u8* t2 = *(u8**)(c + 0x90);
            *(f32*)(t2 + 0x38) = 1.0f;
            *(f32*)(t2 + 0x3C) = 1.0f;
            *(f32*)(t2 + 0x40) = 1.0f;
            *(f32*)(t2 + 0x44) = 1.0f;
            u32 h = (u32)AttachedEffects_FindRecord(c + 0x94, 0xE2E205E8u);
            AttachedEffects_RemoveById(c + 0x94, (s32)h, 0xBA5145F9u, 0);
        }
    }
    gTentacleBerserk = NULL;
    // UNCERTAIN: r3 (ray argument) is not set on every path in the asm; NULL used here.
    gTentacleBerserkValue = lbl_80346C70[Experiment_GetGrade(NULL)];
}

// 0x800AEBDC
// Tail call: if a0 and a0->+0x26C are non-NULL, calls slot 0x84 of the sub-object with a1.
void GrowJuiceTentacle_HeadPlayAnimation(void* a0, u32 a1) {
    u8* sub;
    if (a0 == NULL) {
        return;
    }
    sub = *(u8**)((u8*)a0 + 0x26C);
    if (sub == NULL) {
        return;
    }
    (*(FnVoidObjU32*)(*(u8**)sub + 0x84))(sub, a1);
}

// 0x800AEC44
// Sets the tentacle head size by blending start size (a2..a4) toward end size (a5..a7) by a
// growth factor chosen by mode a1 (1: timer ratio, 2: anim progress, else 1.0). Negative / zero
// start values default to the current size at +0x270. Result is clamped to 0.001 and written to
// the head object at +0x26C.
void GrowJuiceTentacle_SetHeadSizeGrowth(void* a0_, s32 a1, f32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7) {
    u8* a0 = (u8*)a0_;
    f32 t;
    if (a0 == NULL) return;
    if (a1 == 1) {
        if (*(u8*)(a0 + 0x364) != 0) {
            f32 x = *(f32*)(a0 + 0x36C) / *(f32*)(a0 + 0x368);
            t = 0.0f;
            if (!(x < 0.0f)) {
                t = 1.0f;
                if (!(x > 1.0f)) t = x;
            }
        } else {
            t = 0.0f;
        }
    } else if (a1 == 2) {
        u8* anim = *(u8**)(a0 + 0xA0);
        t = anim != NULL ? fn_8018BE30(anim, 0.0f) : 0.0f;
    } else {
        t = 1.0f;
    }
    f32 cx = *(f32*)(a0 + 0x270);
    f32 cy = *(f32*)(a0 + 0x274);
    f32 cz = *(f32*)(a0 + 0x278);
    if (a2 < 0.0f) a2 = cx;
    if (a3 <= 0.0f) a3 = cy;
    if (a4 < 0.0f) a4 = cz;
    f32 sx = a2 + t * (a5 - a2);
    if (!(sx > 0.001f)) sx = 0.001f;
    f32 sy = a3 + t * (a6 - a3);
    if (!(sy > 0.001f)) sy = 0.001f;
    f32 sz = a4 + t * (a7 - a4);
    if (!(sz > 0.001f)) sz = 0.001f;
    u8* head = *(u8**)(a0 + 0x26C);
    if (head != NULL) {
        *(f32*)(head + 0x8) = sx;
        *(f32*)(head + 0xC) = sy;
        *(f32*)(head + 0x10) = sz;
    }
}

// 0x800AEE74
// Calls GrowJuice_SendEventOnce on the object with the caller's hash, then sets the flag at +0x264.
void GrowJuiceTentacle_Sprout(u8* arg0, u32 arg1) {
    GrowJuice_SendEventOnce(arg0, arg1);
    *(s32*)(arg0 + 0x264) = 1;
}

// 0x800AEEA8
s32 GrowJuiceTentacle_TestRoundHit(u8* arg0, u8* sphere) {
    s32 temp_r3;

    temp_r3 = GrowJuiceTentacle_SweepParts(arg0 + 0x27C, sphere, 0);
    if ((u32)temp_r3 + 0x10000u != 0xFFFFu) {
        GrowJuice_SendEventOnce(arg0, (u32)temp_r3);
        return (s32)0xAA9BD49F;
    }
    return -1;
}
}

// 0x800AEF38
extern "C" s32 GrowJuiceTentacle_ClearVisibleComponents(u8* a3) {
    *(u32*)(a3 + 0xB4) = 0;
    return 1;
}

extern "C" {
// 0x800AEF48
// Appends an entry (three values) to the 15-slot list whose count is at +0xB4.
// Returns 1 when added, 0 when the list is full.
s32 GrowJuiceTentacle_AddVisibleComponent(u8* arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx = *(s32*)(arg0 + 0xB4);

    if (idx >= 0xF) return 0;
    *(s32*)(arg0 + idx * 4) = arg1;
    *(s32*)(arg0 + idx * 4 + 0x3C) = arg2;
    *(s32*)(arg0 + idx * 4 + 0x78) = arg3;
    *(s32*)(arg0 + 0xB4) = idx + 1;
    return 1;
}

// 0x800AEF98
// Same as GrowJuiceTentacle_AddVisibleComponent but the middle value is always 0 and the last one is arg2.
s32 GrowJuiceTentacle_AddVisibleEndComponent(u8* arg0, s32 arg1, s32 arg2) {
    s32 idx = *(s32*)(arg0 + 0xB4);

    if (idx >= 0xF) return 0;
    *(s32*)(arg0 + idx * 4) = arg1;
    *(s32*)(arg0 + idx * 4 + 0x3C) = 0;
    *(s32*)(arg0 + idx * 4 + 0x78) = arg2;
    *(s32*)(arg0 + 0xB4) = idx + 1;
    return 1;
}

// 0x800AEFEC
// Sweep test of the moving sphere arg1 (position +0x14, previous position +0x20, radius +0x3C)
// against the array of obstacles at arg0 (+0xB4 entries; each is a sphere, or a capsule when
// the second array at +0x3C holds an end point). On the first hit with entry time < 1 it returns
// GrowJuiceTentacle_NearestPartId(arg0, &pos, &dir); returns -1 when nothing is hit. arg2 (optional) receives the
// contact point.
s32 GrowJuiceTentacle_SweepParts(u8* arg0, u8* arg1, f32* arg2) {
    f32 dir[3];   // sp7C
    f32 t0 = 0.0f;
    f32 t1 = 0.0f;
    f32 seg[3];
    u8* entry = arg0;

    dir[0] = *(f32*)(arg1 + 0x14) - *(f32*)(arg1 + 0x20);
    dir[1] = *(f32*)(arg1 + 0x18) - *(f32*)(arg1 + 0x24);
    dir[2] = *(f32*)(arg1 + 0x1C) - *(f32*)(arg1 + 0x28);

    for (s32 i = 0; i < *(s32*)(arg0 + 0xB4); i++, entry += 4) {
        s32 hit;
        f32 t = lbl_805FE03C;
        u8* end = *(u8**)(entry + 0x3C);
        if (end != NULL) {
            // capsule: from the entry's first point to its end point
            t0 = lbl_805FE03C;
            t1 = lbl_805FE03C;
            u8* a = *(u8**)(entry + 0x0);
            f32 rEnd = *(f32*)(end + 0x3C);
            f32 rA = *(f32*)(a + 0x3C);
            f32 rMe = *(f32*)(arg1 + 0x3C);
            if (!(rA < rEnd)) rA = rEnd;
            seg[0] = *(f32*)(end + 0x14) - *(f32*)(a + 0x14);
            seg[1] = *(f32*)(end + 0x18) - *(f32*)(a + 0x18);
            seg[2] = *(f32*)(end + 0x1C) - *(f32*)(a + 0x1C);
            f32 d2 = SegmentSegmentDistSq(a + 0x14, seg, arg1 + 0x20, (u8*)dir, &t0, &t1);
            f32 rr = rMe + rA;
            hit = (d2 <= rr * rr);
            t = lbl_805FE03C;
            if (hit && arg2 != 0) {
                u8* p0 = *(u8**)(entry + 0x0);
                u8* p1 = *(u8**)(entry + 0x3C);
                f32 dx = *(f32*)(p1 + 0x14) - *(f32*)(p0 + 0x14);
                f32 dy = *(f32*)(p1 + 0x18) - *(f32*)(p0 + 0x18);
                f32 dz = *(f32*)(p1 + 0x1C) - *(f32*)(p0 + 0x1C);
                arg2[0] = *(f32*)(p0 + 0x14) + dx * t0;
                arg2[1] = *(f32*)(p0 + 0x18) + dy * t0;
                arg2[2] = *(f32*)(p0 + 0x1C) + dz * t0;
            }
        } else {
            // sphere: ray (arg1 start, -dir relative) against the entry's sphere
            u8* c = *(u8**)(entry + 0x0);
            f32 vx = lbl_805FE03C - dir[0];
            f32 dx = *(f32*)(c + 0x14) - *(f32*)(arg1 + 0x20);
            f32 vy = lbl_805FE03C - dir[1];
            f32 dy = *(f32*)(c + 0x18) - *(f32*)(arg1 + 0x24);
            f32 vz = lbl_805FE03C - dir[2];
            f32 dz = *(f32*)(c + 0x1C) - *(f32*)(arg1 + 0x28);
            f32 rsum = *(f32*)(c + 0x3C) + *(f32*)(arg1 + 0x3C);
            f32 cc = (dz * dz + (dx * dx + dy * dy)) - rsum * rsum;
            if (cc < 0.0f) {
                hit = 1;
            } else {
                f32 a = vz * vz + (vx * vx + vy * vy);
                if (a < lbl_805FE06C) {
                    hit = 0;
                } else {
                    f32 b = vz * dz + (vx * dx + vy * dy);
                    if (b >= 0.0f) {
                        hit = 0;
                    } else {
                        f32 disc = b * b - a * cc;
                        if (disc < 0.0f) {
                            hit = 0;
                        } else {
                            f32 s = 0.0f;
                            if (!(disc <= 0.0f)) {
                                s = sqrtf(disc);  // asm: frsqrte + two Newton steps
                            }
                            hit = 1;
                            t = (-b - s) / a;
                        }
                    }
                }
            }
            if (hit && arg2 != 0) {
                arg2[0] = *(f32*)(c + 0x14);
                arg2[1] = *(f32*)(c + 0x18);
                arg2[2] = *(f32*)(c + 0x1C);
            }
        }
        if (hit == 1 && t < lbl_805FE038) {
            f32 sweepDir[3] = { dir[0], dir[1], dir[2] };
            f32 sweepPos[3] = { *(f32*)(arg1 + 0x14), *(f32*)(arg1 + 0x18), *(f32*)(arg1 + 0x1C) };
            // asm passes (self, &pos, &dir); f1/f2/f0 are leftovers
            return GrowJuiceTentacle_NearestPartId(arg0, (u8*)sweepPos, (u8*)sweepDir);
        }
    }
    return -1;
}

// 0x800AF3E0
// Returns the id (word at +0x78+4i) of the child whose position is nearest to arg1+arg2,
// skipping entries whose id is -1. Ties at the initial distance pick the first valid entry.
s32 GrowJuiceTentacle_NearestPartId(u8* arg0, u8* arg1, u8* arg2) {
    f32 init = lbl_805FE03C;
    f32 best = init;
    s32 bestId = -1;
    f32* a1 = (f32*)arg1;
    f32* a2 = (f32*)arg2;
    s32 count = *(s32*)(arg0 + 0xB4);

    for (s32 i = 0; i < count; i++) {
        s32 id = *(s32*)(arg0 + 0x78 + 4 * i);
        if (id == -1) continue;
        u8* v = *(u8**)(arg0 + 4 * i);

        f32 buf[4] = {init, a1[0] + a2[0], a1[1] + a2[1], a1[2] + a2[2]};
        f32 out[3] = {init, init, init};
        ClosestPointOnSegment(v + 0x14, arg1, (u8*)&buf[1], &buf[0], (u8*)out);

        f32 dx = out[0] - *(f32*)(v + 0x14);
        f32 dy = out[1] - *(f32*)(v + 0x18);
        f32 dz = out[2] - *(f32*)(v + 0x1C);
        f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
        if (d2 < best || best == init) {
            bestId = id;
            best = d2;
        }
    }
    return bestId;
}

// 0x800AF548
void fn_800AF548(void) {
    f32 x = lbl_805FE03C, y = lbl_805FE038;
    *(f32*)(lbl_803C6CC8 + 0x0) = x;
    *(f32*)(lbl_803C6CC8 + 0x4) = y;
    *(f32*)(lbl_803C6CC8 + 0x8) = x;
}

// 0x800AF568
// Ctor: base ctor, then vtable and zeroed state (scale 1.0 at +0x27C).
void* GrowJuiceWeapon_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(f32*)(p + 0x264) = 0.0f;
    *(u8**)(p + 0x0) = gEntityGrowJuiceWeaponVtable;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 1.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(s32*)(p + 0x288) = 0;
    *(s32*)(p + 0x28C) = 0;
    *(s32*)(p + 0x290) = 0;
    *(s32*)(p + 0x294) = 0;
    *(s32*)(p + 0x298) = 0;
    *(s32*)(p + 0x2AC) = 0;
    *(s32*)(p + 0x29C) = 0;
    *(s32*)(p + 0x2B0) = 0;
    *(s32*)(p + 0x2A0) = 0;
    *(s32*)(p + 0x2B4) = 0;
    *(s32*)(p + 0x2A4) = 0;
    *(s32*)(p + 0x2B8) = 0;
    *(s32*)(p + 0x2A8) = 0;
    *(s32*)(p + 0x2BC) = 0;
    return arg0;
}

// 0x800AF628
// Deleting destructor: sets vtable, calls GrowJuiceWeapon_Reset, then base-dtor GameEntity_Delete, frees if del > 0.
u8* GrowJuiceWeapon_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = gEntityGrowJuiceWeaponVtable;
        GrowJuiceWeapon_Reset(arg0);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800AF6A0
// Aims the follower at pos: records pos at +0x264, builds a look-at quaternion at +0x270 from the
// direction (obj +0xC8/+0xCC minus pos), stores the distance at +0x280 and places the scene record at
// base + (quat Y axis * distance).
void GrowJuiceWeapon_Place(u8* obj, f32* pos) {
    f32 dir[3];
    f32 up[3];
    Vec3 base;
    f32 dx = *(f32*)(obj + 0xC8) - pos[0];
    f32 dy = *(f32*)(obj + 0xCC) - pos[1];
    *(f32*)(obj + 0x268) = pos[1];
    *(f32*)(obj + 0x264) = pos[0];
    *(f32*)(obj + 0x26C) = pos[2];
    f32 dz = 0.0f;
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    *(f32*)(obj + 0x270) = 0.0f;
    *(f32*)(obj + 0x274) = 0.0f;
    *(f32*)(obj + 0x278) = 0.0f;
    *(f32*)(obj + 0x27C) = 1.0f;
    if (len2 == 0.0f) {
        dir[2] = 0.0f;
        dir[1] = 0.0f;
        dir[0] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    up[1] = 0.0f;
    up[0] = 0.0f;
    up[2] = 1.0f;
    fn_801458B0((f32*)(obj + 0x270), dir, up);
    f32 dist = 0.0f;
    f32 l2 = (dx * dx) + (dy * dy) + (dz * dz);
    if (l2 > 0.0f) {
        dist = (1.0f / sqrtf(l2)) * l2;
    }
    f32 h = *(f32*)(obj + 0xD0);
    f32 angle = 0.0f - 0.0f;
    *(f32*)(obj + 0x280) = dist;
    *(f32*)(obj + 0x284) = 0.0f;
    base.x = *(f32*)(obj + 0x264) + 0.0f;
    base.y = *(f32*)(obj + 0x268) + 0.0f;
    base.z = *(f32*)(obj + 0x26C) + h;
    if ((f32)fabs(angle) > 0.0f) {
        Vec3 axis;
        axis.y = 0.0f;
        axis.x = 0.0f;
        axis.z = 1.0f;
        fn_80146180(obj + 0x270, &axis, angle);
    }
    *(f32*)(obj + 0x284) = 0.0f;
    Vec3 ax = QuatGetAxisY((const Quat*)(obj + 0x270));
    f32 len = *(f32*)(obj + 0x280);
    u8* rec = *(u8**)(obj + 0x4);
    *(f32*)(rec + 0x0) = base.x + ax.x * len;
    *(f32*)(rec + 0x4) = base.y + ax.y * len;
    *(f32*)(rec + 0x8) = base.z + ax.z * len;
    MARK_DIRTY(obj);
}

// 0x800AF960
// Resets the object's state words at +0x264..+0x2BC, copies the position from +0xC8..+0xD0 to the
// block at obj+0, and builds the quaternion at obj+0xC from the Euler angles at +0xD4..+0xDC (scaled by lbl_805FE088).
void GrowJuiceWeapon_Reset(u8* arg0) {
    f32 euler[3];
    *(f32*)(arg0 + 0x264) = lbl_805FE070;
    *(f32*)(arg0 + 0x268) = lbl_805FE070;
    *(f32*)(arg0 + 0x26C) = lbl_805FE070;
    *(f32*)(arg0 + 0x270) = lbl_805FE070;
    *(f32*)(arg0 + 0x274) = lbl_805FE070;
    *(f32*)(arg0 + 0x278) = lbl_805FE070;
    *(f32*)(arg0 + 0x27C) = lbl_805FE074;
    *(f32*)(arg0 + 0x280) = lbl_805FE070;
    *(f32*)(arg0 + 0x284) = lbl_805FE070;
    *(s32*)(arg0 + 0x288) = 0;
    *(s32*)(arg0 + 0x28C) = 0;
    *(s32*)(arg0 + 0x290) = 0;
    *(s32*)(arg0 + 0x294) = 0;
    *(s32*)(arg0 + 0x298) = 0;
    *(s32*)(arg0 + 0x2AC) = 0;
    *(s32*)(arg0 + 0x29C) = 0;
    *(s32*)(arg0 + 0x2B0) = 0;
    *(s32*)(arg0 + 0x2A0) = 0;
    *(s32*)(arg0 + 0x2B4) = 0;
    *(s32*)(arg0 + 0x2A4) = 0;
    *(s32*)(arg0 + 0x2B8) = 0;
    *(s32*)(arg0 + 0x2A8) = 0;
    *(s32*)(arg0 + 0x2BC) = 0;
    u8* obj = *(u8**)(arg0 + 0x4);
    *(f32*)(obj + 0x0) = *(f32*)(arg0 + 0xC8);
    *(f32*)(obj + 0x4) = *(f32*)(arg0 + 0xCC);
    *(f32*)(obj + 0x8) = *(f32*)(arg0 + 0xD0);
    euler[0] = *(f32*)(arg0 + 0xD4) * lbl_805FE088;
    euler[1] = *(f32*)(arg0 + 0xD8) * lbl_805FE088;
    euler[2] = *(f32*)(arg0 + 0xDC) * lbl_805FE088;
    EulerToQuat((Quat*)(*(u8**)(arg0 + 0x4) + 0xC), (const Vec3*)euler);
}

// 0x800AFA54
// Copies the source's scene position and rotation into the destination's record, flags it dirty, and
// registers dst in the first free slot of the 5-entry list at +0x2AC. Returns 1 if a slot was free.
s32 GrowJuiceWeapon_AddRound(u8* src, u8* dst) {
    u8* s = *(u8**)(src + 0x4);
    u8* d = *(u8**)(dst + 0x4);
    *(f32*)(d + 0x0) = *(f32*)(s + 0x0);
    *(f32*)(d + 0x4) = *(f32*)(s + 0x4);
    *(f32*)(d + 0x8) = *(f32*)(s + 0x8);
    MARK_DIRTY(dst);
    s = *(u8**)(src + 0x4);
    d = *(u8**)(dst + 0x4);
    *(f32*)(d + 0xC) = *(f32*)(s + 0xC);
    *(f32*)(d + 0x10) = *(f32*)(s + 0x10);
    *(f32*)(d + 0x14) = *(f32*)(s + 0x14);
    *(f32*)(d + 0x18) = *(f32*)(s + 0x18);
    MARK_DIRTY(dst);
    for (s32 i = 0; i < 5; i++) {
        if (*(u8**)(src + 0x2AC + i * 4) == NULL) {
            *(u8**)(src + 0x2AC + i * 4) = dst;
            return 1;
        }
    }
    return 0;
}

// 0x800AFB64
// Releases the pointer at +0x28C (GrowJuice_SendEventOnce on it and on this with hash 0x2AB014A3), copies it to +0x290, clears +0x28C.
void GrowJuiceWeapon_FireChamberedRound(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x28C);
    if (temp != NULL) {
        GrowJuice_SendEventOnce(temp, 0x2AB014A3u);
        GrowJuice_SendEventOnce(arg0, 0x2AB014A3u);
        *(void**)(arg0 + 0x290) = *(u8**)(arg0 + 0x28C);
    }
    *(void**)(arg0 + 0x28C) = NULL;
}

// 0x800AFF8C
// Aims the sub-object at arg1: builds a rotation quaternion from the direction and up vector and stores it at +0xC..+0x18.
void GrowJuiceWeapon_AimAt(u8* arg0, u8* arg1) {
    f32 Z = lbl_805FE070;
    f32 O = lbl_805FE074;
    u8* sub = *(u8**)(arg0 + 0x4);
    f32 dx = *(f32*)(sub + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(sub + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(sub + 0x8) - *(f32*)(arg1 + 0x8);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 dir[3];
    if (len2 == Z) {
        dir[0] = Z;
        dir[1] = Z;
        dir[2] = Z;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    f32 up[3];
    up[0] = Z;
    up[1] = Z;
    up[2] = O;
    f32 quat[4];
    quat[0] = Z;
    quat[1] = Z;
    quat[2] = Z;
    quat[3] = O;
    fn_801458B0(quat, dir, up);
    u8* sub2 = *(u8**)(arg0 + 0x4);
    *(f32*)(sub2 + 0xC) = quat[0];
    *(f32*)(sub2 + 0x10) = quat[1];
    *(f32*)(sub2 + 0x14) = quat[2];
    *(f32*)(sub2 + 0x18) = quat[3];
    SetSubFlags(*(u8**)(arg0 + 0x4));
}
}

// 0x800B0104
extern "C" u32 GrowJuiceWeapon_HasChamberedRound(u8* a3) {
    return *(u32*)(a3 + 0x28C) != 0;
}

extern "C" {
// 0x800B0118
// Rotates the aim quat (+0x270) by the angle change since last call, then places the render
// object at base position + aim Y axis * length (+0x280).
void GrowJuiceWeapon_UpdateAim(u8* p, f32 angle) {
    f32 base_z = *(f32*)(p + 0xD0);
    f32 bx = *(f32*)(p + 0x264) + 0.0f;
    f32 by = *(f32*)(p + 0x268) + 0.0f;
    f32 bz = *(f32*)(p + 0x26C) + base_z;
    f32 diff = angle - *(f32*)(p + 0x284);
    if (fabsf(diff) > 0.0f) {
        Vec3 axis = { 0.0f, 0.0f, 1.0f };
        fn_80146180(p + 0x270, &axis, diff);
    }
    *(f32*)(p + 0x284) = angle;
    Vec3 dir = QuatGetAxisY((Quat*)(p + 0x270));
    f32 len = *(f32*)(p + 0x280);
    u8* t = *(u8**)(p + 0x4);
    *(f32*)(t + 0x0) = bx + dir.x * len;
    *(f32*)(t + 0x4) = by + dir.y * len;
    *(f32*)(t + 0x8) = bz + dir.z * len;
    MarkXformDirty(*(u8**)(p + 0x4));
}

// 0x800B02C0
// Moves the first loaded round (slots +0x2AC..+0x2BC) into the chamber (+0x288): copies the
// weapon's position/rotation onto the round, clears the slot and sends the loaded event.
void GrowJuiceWeapon_LoadIntoChamber(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;

    s32 idx;
    if (*(s32*)(p + 0x2AC) != 0) idx = 0;
    else if (*(s32*)(p + 0x2B0) != 0) idx = 1;
    else if (*(s32*)(p + 0x2B4) != 0) idx = 2;
    else if (*(s32*)(p + 0x2B8) != 0) idx = 3;
    else if (*(s32*)(p + 0x2BC) != 0) idx = 4;
    else idx = -1;

    u8* slot = p + idx * 4;
    u8* src = *(u8**)(p + 0x4);
    u8* round = *(u8**)(slot + 0x2AC);
    *(u8**)(p + 0x288) = round;

    u8* dst = *(u8**)(round + 0x4);
    *(f32*)(dst + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(dst + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(dst + 0x8) = *(f32*)(src + 0x8);
    MarkXformDirty(*(u8**)(round + 0x4));

    src = *(u8**)(p + 0x4);
    round = *(u8**)(p + 0x288);
    dst = *(u8**)(round + 0x4);
    *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
    MarkXformDirty(*(u8**)(round + 0x4));

    *(u8**)(slot + 0x2AC) = NULL;
    GrowJuice_SendEventOnce(*(void**)(p + 0x288), 0x51126A4Au);
    GrowJuice_SendEventOnce(p, 0x51126A4Au);
}

// 0x800B04A8
// Round finished its flight: finds it in the in-flight slots (+0x298), clears that slot and
// puts it in the first free slot of the loaded array (+0x2AC).
void GrowJuiceWeapon_RoundDoneFlight(void* a0, void* a1) {
    u8* p = (u8*)a0;
    if (p == NULL || a1 == NULL) return;

    for (s32 i = 0; i < 5; i++) {
        if (*(void**)(p + 0x298 + i * 4) == a1) {
            *(void**)(p + 0x298 + i * 4) = NULL;
            for (s32 j = 0; j < 5; j++) {
                if (*(void**)(p + 0x2AC + j * 4) == NULL) {
                    *(void**)(p + 0x2AC + j * 4) = a1;
                    return;
                }
            }
            return;
        }
    }
}

// 0x800B058C
// Copies the non-null slot pointers at +0x298..+0x2A8 into out[]; returns 0 if out (size max) is
// too small, else 1.
s32 GrowJuiceWeapon_GetFlyingRounds(u8* p, void** out, s32 max) {
    s32 count = 0;
    for (s32 off = 0x298; off <= 0x2A8; off += 4) {
        void* v = *(void**)(p + off);
        if (v != NULL) {
            if (count >= max) return 0;
            *out++ = v;
            count++;
        }
    }
    return 1;
}

// 0x800B066C
void fn_800B066C(void) {
    f32 x = lbl_805FE070, y = lbl_805FE074;
    *(f32*)(lbl_803C6CD8 + 0x0) = x;
    *(f32*)(lbl_803C6CD8 + 0x4) = y;
    *(f32*)(lbl_803C6CD8 + 0x8) = x;
}

// 0x800B068C
// Constructor: base ctor, sets the vtable, resets the aim state (quats identity, scalars zero)
// and clears the slot arrays. Returns the object.
void* GrowJuiceWeaponBase_Construct(u8* p, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(p, a, params, b);
    *(u8**)(p + 0x0) = gEntityGrowJuiceWeaponBaseVtable;
    *(f32*)(p + 0x264) = 0.0f;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 1.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 0.0f;
    *(f32*)(p + 0x28C) = 1.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(s32*)(p + 0x298) = -1;
    *(s32*)(p + 0x2A0) = 0;
    *(s32*)(p + 0x2B4) = 0;
    *(s32*)(p + 0x2C8) = 0;
    *(s32*)(p + 0x2A4) = 0;
    *(s32*)(p + 0x2B8) = 0;
    *(s32*)(p + 0x2CC) = 0;
    *(s32*)(p + 0x2A8) = 0;
    *(s32*)(p + 0x2BC) = 0;
    *(s32*)(p + 0x2D0) = 0;
    *(s32*)(p + 0x2AC) = 0;
    *(s32*)(p + 0x2C0) = 0;
    *(s32*)(p + 0x2D4) = 0;
    *(s32*)(p + 0x2B0) = 0;
    *(s32*)(p + 0x2C4) = 0;
    *(s32*)(p + 0x2D8) = 0;
    return p;
}

// 0x800B07F0
// Variant of GrowJuiceWeapon_Place with two quaternions (+0x270 from Euler angles at +0xD4..0xDC scaled by 2/pi,
// +0x280 look-at), distance at +0x290; after placing the scene record it also copies the quaternion at
// +0x270 into the record (+0xC..0x18).
void GrowJuiceWeaponBase_Place(u8* obj, f32* pos) {
    f32 dir[3];
    f32 up[3];
    Vec3 euler;
    Vec3 base;
    f32 dx = *(f32*)(obj + 0xC8) - pos[0];
    f32 dy = *(f32*)(obj + 0xCC) - pos[1];
    *(f32*)(obj + 0x268) = pos[1];
    *(f32*)(obj + 0x264) = pos[0];
    *(f32*)(obj + 0x26C) = pos[2];
    f32 dz = 0.0f;
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    *(s32*)(obj + 0x298) = 0;
    *(f32*)(obj + 0x280) = 0.0f;
    *(f32*)(obj + 0x284) = 0.0f;
    *(f32*)(obj + 0x288) = 0.0f;
    *(f32*)(obj + 0x28C) = 1.0f;
    if (len2 == 0.0f) {
        dir[2] = 0.0f;
        dir[1] = 0.0f;
        dir[0] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    up[1] = 0.0f;
    up[0] = 0.0f;
    up[2] = 1.0f;
    fn_801458B0((f32*)(obj + 0x280), dir, up);
    f32 dist = 0.0f;
    f32 l2 = (dx * dx) + (dy * dy) + (dz * dz);
    if (l2 > 0.0f) {
        dist = (1.0f / sqrtf(l2)) * l2;
    }
    *(f32*)(obj + 0x290) = dist;
    euler.x = *(f32*)(obj + 0xD4) * 0.63661975f;
    euler.y = *(f32*)(obj + 0xD8) * 0.63661975f;
    euler.z = *(f32*)(obj + 0xDC) * 0.63661975f;
    EulerToQuat((Quat*)(obj + 0x270), &euler);
    f32 h = *(f32*)(obj + 0xD0);
    f32 angle = 0.0f - 0.0f;
    *(f32*)(obj + 0x294) = 0.0f;
    base.x = *(f32*)(obj + 0x264) + 0.0f;
    base.y = *(f32*)(obj + 0x268) + 0.0f;
    base.z = *(f32*)(obj + 0x26C) + h;
    if ((f32)fabs(angle) > 0.0f) {
        Vec3 axis;
        axis.y = 0.0f;
        axis.x = 0.0f;
        axis.z = 1.0f;
        fn_80146180(obj + 0x280, &axis, angle);
        Vec3 axis2;
        axis2.y = 0.0f;
        axis2.x = 0.0f;
        axis2.z = 1.0f;
        fn_80146180(obj + 0x270, &axis2, angle);
    }
    *(f32*)(obj + 0x294) = 0.0f;
    Vec3 ax = QuatGetAxisY((const Quat*)(obj + 0x280));
    f32 len = *(f32*)(obj + 0x290);
    u8* rec = *(u8**)(obj + 0x4);
    *(f32*)(rec + 0x0) = base.x + ax.x * len;
    *(f32*)(rec + 0x4) = base.y + ax.y * len;
    *(f32*)(rec + 0x8) = base.z + ax.z * len;
    MARK_DIRTY(obj);
    rec = *(u8**)(obj + 0x4);
    *(f32*)(rec + 0xC) = *(f32*)(obj + 0x270);
    *(f32*)(rec + 0x10) = *(f32*)(obj + 0x274);
    *(f32*)(rec + 0x14) = *(f32*)(obj + 0x278);
    *(f32*)(rec + 0x18) = *(f32*)(obj + 0x27C);
    MARK_DIRTY(obj);
}

// 0x800B0B88
// Resets the aim state, copies the placement (+0xC8 position, +0xD4 euler in quarter turns) onto
// the render object and clears the slot arrays.
void GrowJuiceWeaponBase_Reset(u8* p) {
    *(f32*)(p + 0x264) = 0.0f;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 1.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 0.0f;
    *(f32*)(p + 0x28C) = 1.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(s32*)(p + 0x298) = -1;

    u8* t = *(u8**)(p + 0x4);
    *(f32*)(t + 0x0) = *(f32*)(p + 0xC8);
    *(f32*)(t + 0x4) = *(f32*)(p + 0xCC);
    *(f32*)(t + 0x8) = *(f32*)(p + 0xD0);
    Vec3 euler;
    euler.x = *(f32*)(p + 0xD4) * 0.63661975f;
    euler.y = *(f32*)(p + 0xD8) * 0.63661975f;
    euler.z = *(f32*)(p + 0xDC) * 0.63661975f;
    EulerToQuat((Quat*)(*(u8**)(p + 0x4) + 0xC), &euler);

    *(s32*)(p + 0x2A0) = 0;
    *(s32*)(p + 0x2B4) = 0;
    *(s32*)(p + 0x2C8) = 0;
    *(s32*)(p + 0x2A4) = 0;
    *(s32*)(p + 0x2B8) = 0;
    *(s32*)(p + 0x2CC) = 0;
    *(s32*)(p + 0x2A8) = 0;
    *(s32*)(p + 0x2BC) = 0;
    *(s32*)(p + 0x2D0) = 0;
    *(s32*)(p + 0x2AC) = 0;
    *(s32*)(p + 0x2C0) = 0;
    *(s32*)(p + 0x2D4) = 0;
    *(s32*)(p + 0x2B0) = 0;
    *(s32*)(p + 0x2C4) = 0;
    *(s32*)(p + 0x2D8) = 0;
}
}

// 0x800B0CFC
extern "C" void GrowJuiceWeaponBase_StartReload(u8* a3) {
    *(s32*)(a3 + 0x298) = 1;
}

extern "C" {
// 0x800B10BC
// Two-quat variant of GrowJuiceWeapon_UpdateAim: rotates both quats (+0x280 and +0x270) by the angle change,
// positions the render object along the +0x280 Y axis (length +0x290) and copies +0x270 onto it.
void GrowJuiceWeaponBase_UpdateAim(u8* p, f32 angle) {
    f32 base_z = *(f32*)(p + 0xD0);
    f32 diff = angle - *(f32*)(p + 0x294);
    f32 bx = *(f32*)(p + 0x264) + 0.0f;
    f32 by = *(f32*)(p + 0x268) + 0.0f;
    f32 bz = *(f32*)(p + 0x26C) + base_z;
    if (fabsf(diff) > 0.0f) {
        Vec3 axis1 = { 0.0f, 0.0f, 1.0f };
        fn_80146180(p + 0x280, &axis1, diff);
        Vec3 axis2 = { 0.0f, 0.0f, 1.0f };
        fn_80146180(p + 0x270, &axis2, diff);
    }
    *(f32*)(p + 0x294) = angle;
    Vec3 dir = QuatGetAxisY((Quat*)(p + 0x280));
    f32 len = *(f32*)(p + 0x290);
    u8* t = *(u8**)(p + 0x4);
    *(f32*)(t + 0x0) = bx + dir.x * len;
    *(f32*)(t + 0x4) = by + dir.y * len;
    *(f32*)(t + 0x8) = bz + dir.z * len;
    MarkXformDirty(*(u8**)(p + 0x4));

    t = *(u8**)(p + 0x4);
    *(f32*)(t + 0xC) = *(f32*)(p + 0x270);
    *(f32*)(t + 0x10) = *(f32*)(p + 0x274);
    *(f32*)(t + 0x14) = *(f32*)(p + 0x278);
    *(f32*)(t + 0x18) = *(f32*)(p + 0x27C);
    MarkXformDirty(*(u8**)(p + 0x4));
}

// 0x800B12AC
// If a round is loaded in +0x2B0, walks the slots +0x2B0 down to +0x2A0: slot 4 moves to the first
// free spot of the +0x2C8 array; the others send an event, shift one slot up (+0x2B8 block) and clear.
void GrowJuiceWeaponBase_AttemptReload(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL || *(s32*)(p + 0x2B0) == 0) return;

    for (s32 i = 4; i >= 0; i--) {
        u8* slot = p + 0x2A0 + i * 4;
        void* round = *(void**)slot;
        if (round == NULL) continue;
        if (i == 4) {
            for (s32 j = 0; j < 5; j++) {
                if (*(s32*)(p + 0x2C8 + j * 4) == 0) {
                    *(void**)(p + 0x2C8 + j * 4) = round;
                    break;
                }
            }
            *(void**)slot = NULL;
        } else {
            if (i + 1 == 4) GrowJuice_SendEventOnce(p, 0xA61CF023u);
            GrowJuice_SendEventOnce(*(void**)slot, 0xA61CF023u);
            *(void**)(slot + 0x18) = *(void**)slot;
            *(void**)slot = NULL;
        }
    }
}

// 0x800B13B8
// Counts the non-null slots among the ten loaded/queued round slots.
s32 GrowJuiceWeaponBase_CountRounds(u8* p) {
    s32 n = 0;
    if (*(s32*)(p + 0x2A0) != 0) n = 1;
    if (*(s32*)(p + 0x2B4) != 0) n += 1;
    if (*(s32*)(p + 0x2A4) != 0) n += 1;
    if (*(s32*)(p + 0x2B8) != 0) n += 1;
    if (*(s32*)(p + 0x2A8) != 0) n += 1;
    if (*(s32*)(p + 0x2BC) != 0) n += 1;
    if (*(s32*)(p + 0x2AC) != 0) n += 1;
    if (*(s32*)(p + 0x2C0) != 0) n += 1;
    if (*(s32*)(p + 0x2B0) != 0) n += 1;
    if (*(s32*)(p + 0x2C4) != 0) n += 1;
    return n;
}
}

// 0x800B1464
extern "C" u32 GrowJuiceWeaponBase_IsReloading(u8* a3) {
    // True when the word at +0x298 is 1.
    return *(s32*)(a3 + 0x298) == 1;
}

extern "C" {
// 0x800B1478
void fn_800B1478(void) {
    f32 x = lbl_805FE090, y = lbl_805FE094;
    *(f32*)(lbl_803C6CE8 + 0x0) = x;
    *(f32*)(lbl_803C6CE8 + 0x4) = y;
    *(f32*)(lbl_803C6CE8 + 0x8) = x;
}

// 0x800B15B4
// Update: sets the dirty bit (1) on every child's render transform in the list at +0xB0, runs the
// base update and the virtual update (vtable +0x74), clears the bit again, then fn_801B7020.
void GrowJuiceHeart_Update(u8* p, f32 delta) {
    for (u8* n = *(u8**)(p + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* child = *(u8**)(n + 0x4);
        if (child != NULL) {
            u8* t = *(u8**)(child + 0x4);
            *(u32*)(t + 0x20) |= 1;
        }
    }
    Prop_Update(p, delta);
    (*(UpdateFn*)(*(u8**)p + 0x74))(p, delta);
    for (u8* n = *(u8**)(p + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* child = *(u8**)(n + 0x4);
        if (child != NULL) {
            u8* t = *(u8**)(child + 0x4);
            *(u32*)(t + 0x20) &= 0xFFFFFFFEu;
        }
    }
    fn_801B7020(p);
}

// 0x800B1674
// Advances the float at +0x268 by dt scaled from a table lookup, clamped to [lbl_805FE0B0, lbl_805FE0BC].
void GrowJuiceHeart_UpdateLevel(u8 * p, f32 dt) {
    f32 v;
    f32 clamped;

    v = *(f32*)(p + 0x268) + (dt * (lbl_80346BB0[Experiment_GetGrade(p)] / lbl_805FE0B8));
    *(f32*)(p + 0x268) = v;
    if (v < lbl_805FE0B0) {
        clamped = lbl_805FE0B0;
    } else if (v > lbl_805FE0BC) {
        clamped = lbl_805FE0BC;
    } else {
        clamped = v;
    }
    *(f32*)(p + 0x268) = clamped;
    GrowJuiceHeart_UpdateStage(p);
}

// 0x800B170C
// Adds table[Experiment_GetGrade(obj)] / 100 to the value at +0x268, clamps it to [0, 1], then
// sends the event hash 0x3C15A048 and runs GrowJuiceHeart_UpdateStage.
void GrowJuiceHeart_AddTentacleHit(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    f32 t = *(f32*)(arg0 + 0x268) + lbl_80346BC0[idx] / 100.0f;
    *(f32*)(arg0 + 0x268) = t;
    f32 v;
    if (t < 0.0f) {
        v = 0.0f;
    } else if (t > 1.0f) {
        v = 1.0f;
    } else {
        v = t;
    }
    *(f32*)(arg0 + 0x268) = v;
    GrowJuice_SendEventOnce(arg0, 0x3C15A048u);
    GrowJuiceHeart_UpdateStage(arg0);
}

// 0x800B179C
// Same as GrowJuiceHeart_AddTentacleHit with table lbl_80346BD0 and event hash 0xC8F251D4.
void GrowJuiceHeart_AddRoundHit(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    f32 t = *(f32*)(arg0 + 0x268) + lbl_80346BD0[idx] / 100.0f;
    *(f32*)(arg0 + 0x268) = t;
    f32 v;
    if (t < 0.0f) {
        v = 0.0f;
    } else if (t > 1.0f) {
        v = 1.0f;
    } else {
        v = t;
    }
    *(f32*)(arg0 + 0x268) = v;
    GrowJuice_SendEventOnce(arg0, 0xC8F251D4u);
    GrowJuiceHeart_UpdateStage(arg0);
}

// 0x800B182C
// Picks the emitter of heart a1 nearest to a0's position (or its weapon target position when the
// owner is grow_juice_weaponA) and triggers effect a2 on it.
void GrowJuiceHeart_PlayEffectNear(void* a0_, void* a1_, u32 a2) {
    u8* a0 = (u8*)a0_;
    u8* a1 = (u8*)a1_;
    if (a0 == NULL || a1 == NULL) return;
    u8* pos = *(u8**)(a0 + 0x4);
    u8* emitters = a1 + 0x94;
    u8* owner = *(u8**)(a0 + 0x9C);
    s32 best = -1;
    f32 px = *(f32*)(pos + 0x0);
    f32 py = *(f32*)(pos + 0x4);
    f32 pz = *(f32*)(pos + 0x8);
    f32 bestD = 1000000.0f;
    u32 ownerId = owner != NULL ? *(u32*)(owner + 0x8) : 0;
    if (ownerId == 0x861FD133u) {  // "grow_juice_weaponA"
        px = *(f32*)(a0 + 0x27C);
        py = *(f32*)(a0 + 0x280);
        pz = *(f32*)(a0 + 0x284);
    }
    s32 count = *(s32*)emitters;
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(emitters + 4) + i * 0xC8;
        f32 dx = *(f32*)(e + 0x5C) - px;
        f32 dy = *(f32*)(e + 0x60) - py;
        f32 dz = *(f32*)(e + 0x64) - pz;
        f32 d = dz * dz + (dx * dx + dy * dy);
        if (!(d >= bestD)) {
            best = i;
            bestD = d;
        }
    }
    if (best != -1) AttachedEffects_Start(emitters, (u32)best, a2);
}

// 0x800F1F04
// Name of the inventory part at index a0 (fallback text when the index or string table is unusable).
ScriptValue InventoryGetPartName(s32 a0) {
    PartDef def;
    u8 copy[0x50];
    PartInstance* part;
    u8* strs;

    if (a0 >= 0 && a0 < *(s32*)((u8*)gSaveSystem + 0x10EC)) {
        part = *(PartInstance**)((u8*)gSaveSystem + a0 * 4 + 0xA58);
        if (part != NULL) {
            PartDbGetDef(&def, gGameDb, part->defIndex);
            CopyPartDef(copy, &def);
            return (ScriptValue)PartTextGetString(copy, part->tier, copy + 0x4C);
        }
    }
    strs = *(u8**)gStringTable;
    if (strs != NULL && (u32)*(s32*)((u8*)gStringTable + 0xC) > 0x476U) {
        return *(s32*)(strs + 0x11D8);
    }
    return (ScriptValue)gEmptyString;
}


// 0x800F2488
// Name of the first monster (in the monster list) that has the inventory part at index a0.
ScriptValue InventoryPartGetMonsterName(s32 a0) {
    PartInstance* part;
    u8* m;
    s32 i;
    s32 off;
    s32 count;

    if (a0 >= 0 && a0 < *(s32*)((u8*)gSaveSystem + 0x10EC)) {
        part = *(PartInstance**)((u8*)gSaveSystem + a0 * 4 + 0xA58);
        if (part != NULL && fn_8021EE94((u8*)part) != 0) {
            count = *(s32*)((u8*)gSaveSystem + 0x10E8);
            off = 0;
            for (i = 0; i < count; i++) {
                m = *(u8**)((u8*)gSaveSystem + off + 0xA30);
                if (m != NULL && MonsterHasPart(m, part)) {
                    MonsterGetName(m, gMonsterNameBuffer, 0x10);
                    return (ScriptValue)gMonsterNameBuffer;
                }
                off += 4;
            }
        }
    }
    return 0;
}

// 0x800F255C
// Display name of the part's first action; "unknown part" text for an invalid part index.
ScriptValue PartGetPartAction1(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action1);
        PartActionType type = *DbActionType(act.type);
        return LookupText(TextIdFromHash(type.nameHash));
    }
    if (gStringTable->strings != NULL && gStringTable->count > TEXT_UNKNOWN_PART)
        return (ScriptValue)gStringTable->strings[TEXT_UNKNOWN_PART];
    return (ScriptValue)gEmptyString;
}

// 0x800F2734
// Is the part's first action an attack (action type kind 0)?
s32 PartIsAction1Attack(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action1);
        PartActionType type = *DbActionType(act.type);
        if ((s32)type.unk00[2] == 0) return 1;
    }
    return 0;
}

// 0x800F2854
// Is the part's first action a defense (action type kind 1)?
s32 PartIsAction1Defense(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action1);
        PartActionType type = *DbActionType(act.type);
        if ((s32)type.unk00[2] == 1) return 1;
    }
    return 0;
}

// 0x800F2A98
ScriptValue InventoryPartAction1GetCost(s32 a0) {
    return InventoryPartCostAbs(a0, 0x14);
}

// 0x800F2D14
// Script callback: value of part action 1 of inventory part a0.
ScriptValue InventoryPartAction1GetValue(s32 a0) {
    return InventoryPartActionValue(a0, 0);
}

// 0x800F2EA4
s32 PartAction1GetTarget1(s32 a0) {
    TargetListBuf list;
    if (a0 >= 0 && a0 < PortPartRows()) {
        DecodePartActionTargets(a0, 0, &list);
        if (list.count > 0) {
            s32 limb = list.limbs[0];
            TargetListDestroy(&list, -1);
            return limb;
        }
        TargetListDestroy(&list, -1);
    }
    return -1;
}

// 0x800F2FA0
s32 PartAction1GetTarget2(s32 a0) {
    TargetListBuf list;
    if (a0 >= 0) {
        DecodePartActionTargets(a0, 0, &list);
        if (list.count > 1) {
            s32 limb = list.limbs[1];
            TargetListDestroy(&list, -1);
            return limb;
        }
        TargetListDestroy(&list, -1);
    }
    return -1;
}

// 0x800F31AC
// Display name of the part's second action; "unknown part" text for an invalid part index.
ScriptValue PartGetPartAction2(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action2);
        PartActionType type = *DbActionType(act.type);
        return LookupText(TextIdFromHash(type.nameHash));
    }
    if (gStringTable->strings != NULL && gStringTable->count > TEXT_UNKNOWN_PART)
        return (ScriptValue)gStringTable->strings[TEXT_UNKNOWN_PART];
    return (ScriptValue)gEmptyString;
}

// 0x800F3384
// Is the part's second action an attack (action type kind 0)?
s32 PartIsAction2Attack(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action2);
        PartActionType type = *DbActionType(act.type);
        if ((s32)type.unk00[2] == 0) return 1;
    }
    return 0;
}

// 0x800F34A4
// Is the part's second action a defense (action type kind 1)?
s32 PartIsAction2Defense(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        PartAction act = *DbAction(def.action2);
        PartActionType type = *DbActionType(act.type);
        if ((s32)type.unk00[2] == 1) return 1;
    }
    return 0;
}

// 0x800F36E8
ScriptValue InventoryPartAction2GetCost(s32 a0) {
    return InventoryPartCostAbs(a0, 0x2C);
}

// 0x800F3798
// Script callback: value of part action 2 of inventory part a0.
ScriptValue InventoryPartAction2GetValue(s32 a0) {
    return InventoryPartActionValue(a0, 1);
}

// 0x80109600
// Polls the texture load queue for the request held in *slot. Looks for the next pending record
// (skipping idle ones), starts its load (or takes an already cached texture, storing it in *slot
// and returning 1), and when *slot holds this record's id and its load has finished, builds the
// texture, stores it in *slot and returns 1. Returns 0 while still waiting.
s32 TextureLoadQueue_Poll(void* slot) {
    u8* rec = NULL;
    if (gTextureSlotsInUse != 0) {
        for (;;) {
            rec = gTextureSlots + ((u32)gTextureLoadSlot << 6);
            BOOL idle = FALSE;
            if (*(s32*)(rec + 0x38) == 0) {
                if (*(void**)rec == IdPoolNext(gSirLoader)) idle = TRUE;
            }
            if (!idle) break;
            AdvanceIdRecord();
        }
        if (gTextureLoadInProgress == 0) {
            u8* tex = TextureCache_FindByName((const char*)(rec + 8));
            if (tex != NULL) {
                *(s32*)(tex + 0x24) = *(s32*)(tex + 0x24) + 1;
                *(u8**)slot = tex;
                ResetIdRecord(gTextureSlots + ((u32)gTextureLoadSlot << 6));
                AdvanceIdRecord();
                gTextureLoadInProgress = 0;
                gTextureSlotsInUse = gTextureSlotsInUse - 1;
                return 1;
            }
            u8* buf = gTextureLoadBuffer;
            s32 mode = *(s32*)(gTextureSlots + ((u32)gTextureLoadSlot << 6) + 0x38);
            char path[0x40];
            SysSprintf(path, gSirNameFormat, gStrSharedTexture);
            void* handle = SirLoad(gSirLoader, path, buf, 0xC0000, mode);
            gTextureLoadInProgress = 1;
            *(void**)(gTextureSlots + ((u32)gTextureLoadSlot << 6)) = handle;
        }
    }
    uintptr_t id = (uintptr_t)*(void**)slot;
    if (id > 0x7D0) return 1;
    if ((u32)gTextureLoadSlot != (u32)id) return 0;
    u32 key = *(u32*)(gTextureSlots + ((u32)gTextureLoadSlot << 6));
    if (SirLoader_IsRequestDone(gSirLoader, &key) == 0) return 0;
    u8 obj[12];
    u8* r = gTextureSlots + ((u32)gTextureLoadSlot << 6);
    CheckWiiFileVersion(obj, gTextureLoadBuffer, *(s32*)(r + 4));
    u8* tex = ChunkReader_ReadTexture(obj, 0, (const char*)(r + 8));
    *(u8**)slot = tex;
    if (tex != NULL) TextureOwner_ReleaseSlot(gTextureCache, tex);
    ResetIdRecord(gTextureSlots + ((u32)gTextureLoadSlot << 6));
    AdvanceIdRecord();
    gTextureLoadInProgress = 0;
    gTextureSlotsInUse = gTextureSlotsInUse - 1;
    return 1;
}

// 0x801098DC
// Resets slot `id` (1..0x7D0) of the id-name record table: frees a pending load if the slot's
// handle is stale, then clears the record. Always returns 0.
s32 IdNameRecord_Reset(s32 id) {
    if (id != 0 && (u32)id <= 0x7D0u) {
        u8* rec = gTextureSlots + (id << 6);
        if (*(void**)rec == IdPoolNext(gSirLoader)) {
            *(void**)rec = IdPoolNext(gSirLoader);
            *(s32*)(rec + 0x4) = 0;
            *(s32*)(rec + 0x38) = 0;
            SysSprintf((char*)(rec + 8), gIdNameFormat);
            *(s32*)(rec + 0x3C) = 0;
            gTextureSlotsInUse = gTextureSlotsInUse - 1;
        } else {
            u32 key = *(u32*)rec;
            if (SirLoader_IsRequestDone(gSirLoader, &key) == 0) {
                void* handle = *(void**)rec;
                SirFinishLoad(gSirLoader, &handle);
            }
            *(void**)rec = IdPoolNext(gSirLoader);
            *(s32*)(rec + 0x4) = 0;
            *(s32*)(rec + 0x38) = 0;
            SysSprintf((char*)(rec + 8), gIdNameFormat);
            *(s32*)(rec + 0x3C) = 0;
            gTextureSlotsInUse = gTextureSlotsInUse - 1;
            gTextureLoadInProgress = 0;
        }
    }
    return 0;
}

// 0x80109A0C
// Returns 1 when arg is greater than 2000 (unsigned), else 0.
s32 fn_80109A0C(s32 arg0) {
    return (u32)arg0 > 2000u ? 1 : 0;
}

// 0x801107A0
// Pushes the chosen science to the ingredients, parts and recipes pages.
void LabBooks_SetCurrentScience(u32 a0) {
    u8* ingredients = SubQuery(4, kHashIngredients);
    u8* parts = SubQuery(4, kHashParts);
    u8* recipes = SubQuery(8, kHashRecipes);
    if (ingredients != 0) IngredientsBook_SetCurrentScience(ingredients, (s32)a0);
    if (parts != 0) PartsBook_SetCurrentScience(parts, (s32)a0);
    if (recipes != 0) RecipesBook_SetCurrentScience(recipes, (s32)a0);
}
}

// 0x80111704
s32 CanProcessInput(void) {
    return *(s32*)((u8*)&gInputGate) == 0;
}

extern "C" {
// 0x80111714
// Per-frame tick (0.125) for the ingredients, parts, recipes, stats and badges pages.
void LabBooks_UpdateLabBooks(void) {
    TickSub(SubQuery(4, kHashIngredients));
    TickSub(SubQuery(4, kHashParts));
    TickSub(SubQuery(8, kHashRecipes));
    TickSub(SubQuery(8, kHashStatsExperiment));
    TickSub(SubQuery(8, kHashBadges));
}

// 0x80111A74
// Recipe validity check for the selected entry on the recipes page.
s32 HasValidRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes != 0) return LabBooks_HasValidRecipeOfKind(recipes, IngredientSelection_GetRecipe());
    return 0;
}

// 0x80111B08
// Selects the highlighted recipe and resets the list entry records.
void SelectRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes != 0) LabBooks_SelectRecipe(recipes, IngredientSelection_GetRecipe());
    IngredientSelection_ClearPicks();
}

// 0x80111B98
// True when the save block marks the recipe's secondary part as seen and owned at its tier.
s32 KnowsSecondaryForRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes != 0) {
        u32 part = (u32)RecipesBook_GetSelectedRecipeIndex(recipes);
        u8 tier = (u8)RecipesBook_GetSelectedTier(recipes);
        if (SavePartTierOwned(gSaveSystem, part, tier) != 0) return 1;
    }
    return 0;
}

// 0x80111C54
// True when the save block has a primary-ingredient slot (+0 == 0) with a nonzero count for
// the recipe's primary id (recipe record +0x10).
s32 HasPrimaryForRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes == 0) return 0;
    s32 idx = RecipesBook_GetSelectedRecipeIndex(recipes);
    u8* rec = *(u8**)(gGameDb->data + 0x6C18) + idx * 0x24;
    s32 want = *(s32*)(rec + 0x10);
    u8* slot = gSaveSystem + 0xBE8;
    for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
        if (*(s32*)(slot + 4) == want && *(s32*)(slot + 0) == 0 && *(u8*)(slot + 8) != 0) return 1;
    }
    return 0;
}

// 0x80111E28
// True when the recipe's secondary part is owned and the save block has a secondary-ingredient
// slot (+0 == 1) with a nonzero count for the matching ingredient index.
s32 HasSecondaryForRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes == 0) return 0;
    u32 part = (u32)RecipesBook_GetSelectedRecipeIndex(recipes);
    u8 tier = (u8)RecipesBook_GetSelectedTier(recipes);
    if (SavePartTierOwned(gSaveSystem, part, tier) == 0) return 0;
    s32 idx = RecipesBook_GetSelectedRecipeIndex(recipes);
    u8* rec = *(u8**)(gGameDb->data + 0x6C18) + idx * 0x24;
    s32 recId = *(s32*)(rec + 0x8);
    s32 recKey = *(s32*)(rec + 0x14);
    s32 found = 0x3C;
    for (s32 j = 0; j < 0x3C; j++) {
        u8* e = *(u8**)(gGameDb->data + 0x5328) + j * 0x18;
        if (*(s8*)(e + 0x13) == (s32)tier && *(s32*)(e + 0xC) == recId && *(s32*)(e + 0x8) == recKey) {
            found = j;
            break;
        }
    }
    u8* slot = gSaveSystem + 0xBE8;
    for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
        if (*(s32*)(slot + 4) == found && *(s32*)(slot + 0) == 1 && *(u8*)(slot + 8) != 0) return 1;
    }
    return 0;
}

// 0x801120EC
// True when the ingredients list has a valid key ingredient entry.
s32 HasValidKeyIngredient(void) {
    u8* ing = SubQuery(4, kHashIngredients);
    if (ing != 0) return IngredientsBook_HasValidIngredient(ing, IngredientSelection_GetRecipe(), 0);
    return 0;
}

// 0x80112178
// Selects the current entry as the key ingredient.
void SelectKeyIngredient(void) {
    u8* ing = SubQuery(4, kHashIngredients);
    if (ing != 0) IngredientsBook_SelectIngredient(ing, IngredientSelection_GetRecipe(), 0);
}

// 0x801121FC
// True when the ingredients list has a valid secondary ingredient entry.
s32 HasValidSecondaryIngredient(void) {
    u8* ing = SubQuery(4, kHashIngredients);
    if (ing != 0) return IngredientsBook_HasValidIngredient(ing, IngredientSelection_GetRecipe(), 1);
    return 0;
}

// 0x80112288
// Selects the current entry as the secondary ingredient.
void SelectSecondaryIngredient(void) {
    u8* ing = SubQuery(4, kHashIngredients);
    if (ing != 0) IngredientsBook_SelectIngredient(ing, IngredientSelection_GetRecipe(), 1);
}


// 0x801124AC
// Script callback: returns IngredientSelection_IsActive() (tail call).
s32 DoingIngredientsSelection(void) {
    return IngredientSelection_IsActive();
}

// 0x801124B0
s32 IngredientsSelectionFinished(void) {
    return IngredientSelection_IsFinished();
}


// 0x80116C88
void fn_80116C88(void) {
    lbl_803E6AE8.x = lbl_805FECC8;
    lbl_803E6AE8.y = lbl_805FECCC;
    lbl_803E6AE8.z = lbl_805FECC8;
}

// 0x80116D40
// Reads the positions of two UI elements (hashes arg1, arg2) from the current screen set into the
// record at arg0: first element's x/y/z at +0/+4/+8 (y moved to the element's lower edge
// y + h * (1 - anchor)), second element's at +0xC/+0x10/+0x14 (y at y - h * anchor), and the
// vertical distance between the two y values at +0x28.
void SliderReadTopAndBottom(u8* arg0, u32 arg1, u32 arg2) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* e1 = (u8*)ScreenSetFindElement(set, arg1);
    u8* e2 = (u8*)ScreenSetFindElement(set, arg2);
    if (e1 != NULL) {
        *(f32*)(arg0 + 0x0) = *(f32*)(e1 + 0x68);
        *(f32*)(arg0 + 0x4) = *(f32*)(e1 + 0x6C);
        *(f32*)(arg0 + 0x8) = *(f32*)(e1 + 0x70);
        *(f32*)(arg0 + 0x4) = *(f32*)(e1 + 0x78) * (1.0f - *(f32*)(e1 + 0xA0)) + *(f32*)(e1 + 0x6C);   // lbl_805FECD4 = 1.0f
    }
    if (e2 != NULL) {
        *(f32*)(arg0 + 0xC)  = *(f32*)(e2 + 0x68);
        *(f32*)(arg0 + 0x10) = *(f32*)(e2 + 0x6C);
        *(f32*)(arg0 + 0x14) = *(f32*)(e2 + 0x70);
        *(f32*)(arg0 + 0x10) = *(f32*)(e2 + 0x6C) - *(f32*)(e2 + 0x78) * *(f32*)(e2 + 0xA0);
    }
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x10) - *(f32*)(arg0 + 0x4);
}

// Sets the animation window: stores the target count at +0x24 and the step at +0x1C
// from the ratio of arg1 to arg2, then refreshes the view.
// 0x80116E54
void fn_80116E54(u8* arg0, s32 arg1, s32 arg2) {
    f32 cur = *(f32*)(arg0 + 0x28);
    *(f32*)(arg0 + 0x24) = cur;
    if (cur > 0.0f && arg2 > 0 && arg2 > arg1) {
        *(s32*)(arg0 + 0x1C) = ((arg2 - 1) / arg1) * arg1;
        *(f32*)(arg0 + 0x24) = cur * ((f32)arg1 / (f32)arg2);
    } else {
        *(s32*)(arg0 + 0x1C) = 0;
    }
    fn_80116F08(arg0);
}

// 0x80116F08
// Animates a screen element (hash at +0x18) over `total` (+0x1C) steps of progress `step`
// (+0x20): while running, its value at +0x6C is start (+4) + (end (+0x28) - base (+0x24)) * step
// / total (or final (+0x10) - base once done); with no steps it just takes start. Writes the
// element's +0x78 (base or end) and calls its vtable slot 0x2C with 0x18 to refresh it.
void fn_80116F08(u8* self) {
    if (*(u32*)(self + 0x18) == 0) return;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* el = (u8*)ScreenSetFindElement(set, *(u32*)(self + 0x18));
    if (el == NULL) return;
    s32 total = *(s32*)(self + 0x1C);
    if (total > 0) {
        s32 step = *(s32*)(self + 0x20);
        f32 base = *(f32*)(self + 0x24);
        f32 a = *(f32*)(el + 0x74);
        f32 b = *(f32*)(el + 0x7C);
        f32 delta = (*(f32*)(self + 0x28) - base) * ((f32)step / (f32)total);
        if (step < total) {
            *(f32*)(el + 0x6C) = delta + *(f32*)(self + 0x4);
        } else {
            *(f32*)(el + 0x6C) = *(f32*)(self + 0x10) - base;
        }
        *(f32*)(el + 0x74) = a;
        *(f32*)(el + 0x78) = base;
        *(f32*)(el + 0x7C) = b;
    } else {
        f32 b = *(f32*)(el + 0x7C);
        f32 end = *(f32*)(self + 0x28);
        f32 a = *(f32*)(el + 0x74);
        *(f32*)(el + 0x6C) = *(f32*)(self + 0x4);
        *(f32*)(el + 0x74) = a;
        *(f32*)(el + 0x78) = end;
        *(f32*)(el + 0x7C) = b;
    }
    (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
}

// 0x80117070
void fn_80117070(void) {
    lbl_803E6AF8.x = lbl_805FECD0;
    lbl_803E6AF8.y = lbl_805FECD4;
    lbl_803E6AF8.z = lbl_805FECD0;
}

// 0x8011712C
// Fills the monster-index block at arg0 from the current save: clears four words and +0x50, stores the
// current monster, finds its slot in the list at gSaveSystem+0xA30 (count at +0x6B8, -1 if absent),
// and stores the save word at +0x10E8 plus slot+1.
void CreaturesBook_Open(u8* p) {
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x50) = 0;
    u8* cur = SaveGetCurrentMonster(gSaveSystem);
    *(u8**)(p + 0x20) = cur;
    u8* list = gSaveSystem + 0xA30;
    s32 count = *(s32*)(list + 0x6B8);
    s32 slot = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u8**)(list + i * 4) == cur) {
            slot = i;
            break;
        }
    }
    *(s32*)(p + 0x2C) = slot;
    *(s32*)(p + 0x30) = slot;
    s32 saved = *(s32*)(gSaveSystem + 0x10E8);
    *(s32*)(p + 0x34) = saved;
    *(s32*)(p + 0x8) = saved;
    *(s32*)(p + 0x4) = slot + 1;
}

// 0x801171D4
// Releases the five slot objects at +0x28 (each detached and freed) and clears the list pointer.
void CreaturesBook_Close(u8* arg0) {
    if (*(u8**)(arg0 + 0x28) != NULL) {
        s32 i = 0;
        s32 off = 0;
        do {
            u8* list = *(u8**)(arg0 + 0x28);
            u8* el = *(u8**)(list + off + 0xC50);
            CharacterSetLimb(list, i, NULL);
            LimbRelease(el);
            i += 1;
            off += 4;
        } while (i < 5);
    }
    *(s32*)(arg0 + 0x20) = 0;
    *(void**)(arg0 + 0x28) = NULL;
}

// Advances the selected slot by arg1, wrapping it into [0, +0x34) and, when the
// slot changed, loads its value from the save block table and resets +0x38/+0x3C.
// 0x8011726C
void CreaturesBook_Step(u8* arg0, s32 arg1) {
    s32 old = *(s32*)(arg0 + 0x2C);
    s32 limit = *(s32*)(arg0 + 0x34);
    s32 cur = old + arg1;
    *(s32*)(arg0 + 0x2C) = cur;
    if (cur >= limit) {
        *(s32*)(arg0 + 0x2C) = cur % limit;
    }
    while (*(s32*)(arg0 + 0x2C) < 0) {
        *(s32*)(arg0 + 0x2C) += *(s32*)(arg0 + 0x34);
    }
    s32 idx = *(s32*)(arg0 + 0x2C);
    if (idx != old) {
        *(s32*)(arg0 + 0x20) = *(s32*)(gSaveSystem + idx * 4 + 0xA30);
        *(s32*)(arg0 + 0x4) = idx + 1;
        if (LightningTowerGetOnOperatingTable() > 0) {
            SetMonsterInventoryPos(*(s32*)(arg0 + 0x2C));
        }
        *(s32*)(arg0 + 0x38) = 0;
        *(s32*)(arg0 + 0x3C) = 0;
    }
}
}

// The next six read the monster (or player) record at +0x20 and rate it; with no record they give one constant.
// 0x801173A0
extern "C" f32 CreaturesBook_GetCurrentAttack(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateAttack(m);
}

// 0x801173B8
extern "C" f32 CreaturesBook_GetCurrentDefense(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateDefence(m);
}

// 0x801173D0
extern "C" f32 CreaturesBook_GetCurrentEnergy(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateEnergy(m);
}

// 0x801173E8
extern "C" f32 CreaturesBook_GetCurrentHP(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateHealth(m);
}

// 0x80117400
extern "C" f32 CreaturesBook_GetCurrentMadness(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return MonsterRateMadness(m);
}

// The original passes the record on in r3 but PlayerRankFraction takes no argument.
// 0x80117418
extern "C" f32 CreaturesBook_GetMaxMadness(u8* a3) {
    u8* m = *(u8**)(a3 + 0x20);
    if (m == 0) return lbl_805FECE0;
    return PlayerRankFraction();
}

extern "C" {
// 0x80117430
// Per-frame step of the character-swap sequence (owner at +0x28 holds up to 5 limb slots). Once
// all swap flags are set and no slot is mid-load (ids at +0xC6C.. are 0 or >= 1000), detaches the
// limbs, picks the new monster record and sends the owner event 0x1A. When every flag is set the
// limbs are re-created from the loaded ids, combat mode is entered and the flags are cleared.
void CreaturesBook_UpdateMonsterImage(u8* self) {
    if (*(s32*)(self + 0x38) == 0 && *(s32*)(self + 0x3C) == 0) {
        s32 ok = 1;
        for (s32 i = 0; i < gCombatPartZonesRequested; i++) {
            if (gCombatPartZoneLoaded[i] == 0) ok = 0;
        }
        if (ok != 0) {
            u8* ch = *(u8**)(self + 0x28);
            for (s32 i = 0; i < 5; i++) {
                u32 v = *(u32*)(ch + 0xC6C + i * 4);
                if (v != 0 && v < 0x3E8u) ok = 0;
            }
        }
        if (ok != 0) {
            u8* ui = *(u8**)(self + 0x24);
            if (ui != NULL) {
                UIEntity_SwapEntity(ui, NULL);
                ui = *(u8**)(self + 0x24);
                (*(VCall213*)(*(u8**)(ui + 0x138) + 0x30))(ui, 0x1A);
            }
            for (s32 i = 0; i < 5; i++) {
                u8* limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                CharacterSetLimb(*(u8**)(self + 0x28), i, NULL);
                LimbRelease(limb);
            }
            u8* mon = *(u8**)(gSaveSystem + *(s32*)(self + 0x2C) * 4 + 0xA30);
            *(u8**)(self + 0x20) = mon;
            if (mon != NULL) {
                CharacterSetMonster(*(u8**)(self + 0x28), mon);
                CharacterBuildFighter(*(u8**)(self + 0x28), 1, 0);
                gCombatPartZonesExpected = 5;
            }
            *(s32*)(self + 0x30) = *(s32*)(self + 0x2C);
        }
    }
    if (*(u8**)(self + 0x24) == NULL) return;
    WorldPreUpdate(gWorldState);
    for (s32 i = 0; i < gCombatPartZonesRequested; i++) {
        if (gCombatPartZoneLoaded[i] == 0) return;
    }
    for (s32 i = 0; i < 5; i++) {
        CharacterResolveLimbHandle(*(u8**)(self + 0x28), i);
        u8* ch = *(u8**)(self + 0x28);
        void* id = *(void**)(ch + i * 4 + 0xC6C);
        if (id != NULL) {
            u8* part = (u8*)LimbCreateSlot((u8*)id, (u8*)(*(void**)(*(u8**)(self + 0x20) + i * 4 + 4)));
            if (part != NULL) {
                CharacterSetLimb(*(u8**)(self + 0x28), i, NULL);
                CharacterSetLimb(*(u8**)(self + 0x28), i, (u8*)part);
                u8* limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                if (limb != NULL) {
                    Entity_CompositeCharacterPart_SetActive(limb, 0, 0);
                    limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                    *(u32*)(limb + 0x15C) |= 0x400000;
                }
            }
            *(void**)(*(u8**)(self + 0x28) + i * 4 + 0xC6C) = NULL;
        }
    }
    if (*(s32*)(self + 0x38) == 0) {
        u8* ui = *(u8**)(self + 0x24);
        if (ui != NULL) {
            UIEntity_SwapEntity(ui, *(u8**)(self + 0x28));
            ui = *(u8**)(self + 0x24);
            (*(VCall213*)(*(u8**)(ui + 0x138) + 0x2C))(ui, 0x18);
            *(s32*)(self + 0x50) = 3;
        }
        CharacterSetInCombat(*(Character**)(self + 0x28), 1);
    }
    if (*(s32*)(self + 0x50) > 0) {
        s32 n = *(s32*)(self + 0x50) - 1;
        *(s32*)(self + 0x50) = n;
        if (n == 0) {
            u8* ui = *(u8**)(self + 0x24);
            (*(VCall213*)(*(u8**)(ui + 0x138) + 0x2C))(ui, 2);
        }
    }
    for (s32 i = 0; i < gCombatPartZonesRequested; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesRequested = 0;
    if (*(s32*)(self + 0x2C) == *(s32*)(self + 0x30)) {
        *(s32*)(self + 0x38) = 1;
        gCombatPartZonesExpected = 0;
    }
}

// 0x80117844
// Sets up the lab monster-inventory scene: looks up the UI element 0x60B15D91 (+0x24), clears
// the five-word table gCombatPartZoneLoaded, and on first run finds the character 0xA9638202 (+0x28),
// readies it (CharacterSetMonster / CharacterBuildFighter with the monster at +0x20) and refreshes the element.
// Then, while the lightning tower reports a monster on the operating table, repositions the
// monster inventory (+0x2C).
void CreaturesBook_InitEntityData(u8* self) {
    *(void**)(self + 0x24) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0x60B15D91u);
    gCombatPartZoneLoaded[0] = 0;
    gCombatPartZoneLoaded[1] = 0;
    gCombatPartZoneLoaded[2] = 0;
    gCombatPartZoneLoaded[3] = 0;
    gCombatPartZoneLoaded[4] = 0;
    gCombatPartZonesExpected = 5;
    gCombatPartZonesRequested = 0;
    if (*(void**)(self + 0x28) == NULL) {
        void* chr = CharacterFind((s32)0xA9638202);
        *(void**)(self + 0x28) = chr;
        if (chr != NULL) {
            u8* monster = *(u8**)(self + 0x20);
            if (monster != NULL) {
                CharacterSetMonster((u8*)chr, monster);
                CharacterBuildFighter(*(void**)(self + 0x28), 1, 0);
                gCombatPartZonesExpected = 5;
            }
            u8* el = *(u8**)(self + 0x24);
            if (el != NULL) {
                UIEntity_SwapEntity(el, NULL);
                el = *(u8**)(self + 0x24);
                (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 0x1A);
            }
        }
        *(s32*)(self + 0x3C) = 1;
    }
    if (LightningTowerGetOnOperatingTable() > 0) {
        SetMonsterInventoryPos(*(s32*)(self + 0x2C));
    }
}
}

// 0x801179C0
extern "C" s32 fn_801179C0(u8* a3) {
    return *(s32*)(a3 + 0x38);
}

extern "C" {
// Moves the attached object (+0x24) to the position stored at +0x14..+0x1C,
// shifted by the table offset when its state is 0xD, then re-positions its UI node.
// 0x801179C8
void CreaturesBook_AdjustPositionForLegs(u8* arg0) {
    u8* e = *(u8**)(arg0 + 0x24);
    if (e == NULL) return;
    f32 p0 = *(f32*)(e + 0x14);
    f32 p1 = *(f32*)(e + 0x18);
    f32 p2 = *(f32*)(e + 0x1C);
    u8* anim = (u8*)EntityHandle_Resolve(e + 0x140, 0);
    if (anim != NULL && fn_8004E300(anim, 1) == 0xD) {
        p0 += lbl_8034602C[0];
        p1 += lbl_8034602C[1];
        p2 += lbl_8034602C[2];
    }
    *(f32*)(e + 0x68) = p0;
    *(f32*)(e + 0x6C) = p1;
    *(f32*)(e + 0x70) = p2;
    (*(void (**)(u8*, s32, f32, f32))(*(u8**)(e + 0x138) + 0x2C))(e, 0x18, p1, p0);
}
}

// 0x80117ABC
extern "C" s32 CreaturesBook_GetSelectedIndex(u8* a3) {
    return *(s32*)(a3 + 0x2C);
}

extern "C" {
// 0x80117AC4
void fn_80117AC4(void) {
    lbl_803E6B08.x = lbl_805FECE0;
    lbl_803E6B08.y = lbl_805FECE4;
    lbl_803E6B08.z = lbl_805FECE0;
}

// 0x80117AE4
// Constructor: base init, vtable gIngredientsVtable, clears the header, resets the 96 records of 0x20 bytes
// at +0x58 (fields: 0, -1, 0 x5), inits the sub-object at +0x14AC, and zeroes four 117-word tables
// at +0xD5C, +0xF30, +0x1104, +0x12D8.
u8* IngredientsBook_Init(u8* arg0) {
    u8* r;
    s32 i;
    section_Construct(arg0);
    *(void**)(arg0 + 0x0) = gIngredientsVtable;
    *(s32*)(arg0 + 0x1C) = -1;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x38) = 0;
    *(s32*)(arg0 + 0x3C) = -1;
    *(s32*)(arg0 + 0x40) = 0;
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x48) = 0;
    *(s32*)(arg0 + 0x4C) = 0;
    *(s32*)(arg0 + 0x50) = 0;
    for (r = arg0 + 0x58; r < arg0 + 0xD58; r += 0x20) {
        *(s32*)(r + 0x0) = 0;
        *(s32*)(r + 0x4) = -1;
        *(s32*)(r + 0x8) = 0;
        *(s32*)(r + 0xC) = 0;
        *(s32*)(r + 0x10) = 0;
        *(s32*)(r + 0x14) = 0;
        *(s32*)(r + 0x18) = 0;
    }
    book_Init(arg0 + 0x14AC);
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x14DC) = 0;
    for (i = 0; i < 117; i++) {
        *(s32*)(arg0 + 0xD5C + i * 4) = 0;
        *(s32*)(arg0 + 0xF30 + i * 4) = 0;
        *(s32*)(arg0 + 0x1104 + i * 4) = 0;
        *(s32*)(arg0 + 0x12D8 + i * 4) = 0;
    }
    return arg0;
}

// 0x80117F90
// Releases the two resource handles of each of the arg0->+0x34 records (stride 0x20):
// the texture at +0x44 and the handle at +0x48. Clears both slots afterwards.
void IngredientsBook_Close(u8* arg0) {
    s32 i;
    u8* p = arg0;

    *(s32*)(arg0 + 0x1C) = -1;
    for (i = 0; i < *(s32*)(arg0 + 0x34); i++, p += 0x20) {
        u8* t = *(u8**)(p + 0x44);
        s32 hid;
        if (t != 0) {
            s32 rc = *(s32*)(t + 0x24) - 1;
            *(s32*)(t + 0x24) = rc;
            if (rc == 0) {
                TextureRelease(t);
            }
            *(void**)(p + 0x44) = 0;
        }
        hid = *(s32*)(p + 0x48);
        if (hid != 0) {
            if (fn_80109A0C(hid) == 0) {
                IdNameRecord_Reset(hid);
            } else {
                u8* h = (u8*)(intptr_t)hid;
                s32 rc2 = *(s32*)(h + 0x24) - 1;
                *(s32*)(h + 0x24) = rc2;
                if (rc2 == 0) {
                    TextureRelease(h);
                }
            }
            *(s32*)(p + 0x48) = 0;
        }
    }
}

// 0x80118068
// Walks the 0x20-byte records at +0x48 (count at +0x34): releases the ones fn_80109A0C reports
// done, moves the first one that is live into +0x44, and tracks the last live index at +0x14DC.
void IngredientsBook_Update(u8* p) {
    u32 i;
    s32 done = 0;

    lbl_805FB260[0] = 0;
    *(s32*)(p + 0x14DC) = 0;
    for (i = 0; i < *(u32*)(p + 0x34); i++) {
        u8* e = p + i * 0x20;
        u8* slot = p + 0x48 + i * 0x20;
        s32 h = *(s32*)(e + 0x48);
        if (h != 0) {
            if (fn_80109A0C(h) == 0) {
                TextureLoadQueue_Poll(slot);
            } else if (i <= *(u32*)(p + 0x14DC)) {
                *(s32*)(e + 0x44) = h;
                *(s32*)(e + 0x48) = 0;
                lbl_805FB260[0] = 1;
            }
        }
        if (done == 0) {
            if (*(s32*)(e + 0x44) != 0) {
                *(s32*)(p + 0x14DC) = (s32)(i + 1);
            } else {
                done = 1;
            }
        }
    }
}


// 0x801186FC
// Looks up the inventory icon texture for a record: kind 0 uses the table at db+0x4F00 (0x10-byte
// entries), kind 1 the table at db+0x5328 (0x18-byte entries). Tries "<prefix>inventory_icon_%03d"
// (kind 0) / "<prefix>inventory_icon_sec_%03d" (kind 1) and falls back to the placeholder icon.
void* InventoryIcon_Lookup(u8* arg0) {
    char buf[0x100];
    u8* rec;
    void* tex;
    s32 kind = *(s32*)(arg0 + 0x0);
    if (kind == 0) {
        rec = *(u8**)(gGameDb->data + 0x4F00) + (*(s32*)(arg0 + 0x4) << 4);
        SysSprintf(buf, "%sinventory_icon_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0xA));
        tex = TextureLoadShared(buf);
        if (tex == NULL) {
            SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
            return TextureLoadShared(buf);
        }
        return tex;
    }
    if (kind == 1) {
        rec = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(arg0 + 0x4) * 0x18;
        SysSprintf(buf, "%sinventory_icon_sec_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0x12));
        tex = TextureLoadShared(buf);
        if (tex == NULL) {
            SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
            return TextureLoadShared(buf);
        }
        return tex;
    }
    return NULL;
}

// 0x80118858
// Looks up the ingredient icon texture for a record: kind 0 uses the table at db+0x4F00 (0x10-byte
// entries), kind 1 the table at db+0x5328 (0x18-byte entries). Falls back to the placeholder icon.
void* IngredientRecordLoadIcon(s32* arg0) {
    char buf[0x100];
    u8* rec;
    void* tex;
    s32 kind = arg0[0];
    if (kind == 0) {
        rec = *(u8**)(gGameDb->data + 0x4F00) + (arg0[1] << 4);
        SysSprintf(buf, "%sinventory_icon_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0xA));
        tex = SharedTexture_FindOrRegister(buf, 0);
        if (tex == NULL) {
            SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
            return SharedTexture_FindOrRegister(buf, 0);
        }
        return tex;
    }
    if (kind == 1) {
        rec = *(u8**)(gGameDb->data + 0x5328) + arg0[1] * 0x18;
        SysSprintf(buf, "%sinventory_icon_sec_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0x12));
        tex = SharedTexture_FindOrRegister(buf, 0);
        if (tex == NULL) {
            SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
            return SharedTexture_FindOrRegister(buf, 0);
        }
        return tex;
    }
    return NULL;
}

// 0x801189C4
// Inventory icon texture for table entry idx (0x10-byte rows at db+0x4F00). Falls back to the
// placeholder icon when the named one does not exist.
u8* IngredientLoadInventoryIcon(s32 idx) {
    char buf[0x100];
    u8* rec = *(u8**)(gGameDb->data + 0x4F00) + idx * 0x10;
    SysSprintf(buf, "%sinventory_icon_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0xA));
    u8* tex = SharedTexture_FindOrRegister(buf, 0);
    if (tex == NULL) {
        SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
        tex = SharedTexture_FindOrRegister(buf, 0);
    }
    return tex;
}

// Builds the inventory icon name for table entry arg0 ("%sinventory_icon_sec_%03d") and
// looks it up, falling back to the placeholder icon.
// 0x80118A6C
void* PartFormatSecondaryIconName(s32 arg0) {
    u8* data = *(u8**)((u8*)gGameDb + 0xC);
    u8* e = *(u8**)(data + 0x5328) + arg0 * 0x18;
    char buf[0x80];
    SysSprintf(buf, "%sinventory_icon_sec_%03d", gStrIngredientIconDir, (s32)*(s8*)(e + 0x12));
    void* found = TextureLoadShared(buf);
    if (found == NULL) {
        SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
        found = TextureLoadShared(buf);
    }
    return found;
}

// 0x80118B1C
// Secondary inventory icon texture for table entry idx (0x18-byte rows at db+0x5328).
u8* SecondaryIngredientLoadInventoryIcon(s32 idx) {
    char buf[0x100];
    u8* rec = *(u8**)(gGameDb->data + 0x5328) + idx * 0x18;
    SysSprintf(buf, "%sinventory_icon_sec_%03d", gStrIngredientIconDir, (s32)*(s8*)(rec + 0x12));
    u8* tex = SharedTexture_FindOrRegister(buf, 0);
    if (tex == NULL) {
        SysSprintf(buf, "%sinventory_icon_placeholder", gStrIngredientIconDir);
        tex = SharedTexture_FindOrRegister(buf, 0);
    }
    return tex;
}
}

// 0x80118C24
// Returns entry [index] of the table at +0xD5C, where index is the value at +0x2C; 0 when the index is
// negative or not below the count at +0x34.
extern "C" u8* IngredientsBook_GetSelectedCount(u8* a3) {
    s32 index = *(s32*)(a3 + 0x2C);
    if (index >= 0 && index < *(s32*)(a3 + 0x34)) {
        return *(u8**)(a3 + 0xD5C + index * 4);
    }
    return 0;
}

extern "C" {
// 0x80118C54
// Checks the save block's 0x69 owned-item slots (0xC bytes each at gSaveSystem+0xBE8: kind at
// +0, index at +4, flag byte at +8) against database entry `idx` of the 0xC-byte table at
// data+0x3E60. mode 1: true if an owned kind-1 slot's row (data+0x5328, 0x18 bytes) has the
// entry's key (+8) at +0xC. mode 0: collects the 0x24-byte rows of table data+0x6C18 whose +0xC
// is idx and true if an owned kind-0 slot's row (data+0x4F00, 0x10 bytes) starts with one of
// their +0x10 values. The first argument is unused.
s32 IngredientsBook_HasValidIngredient(u8* unused, s32 idx, s32 mode) {
    (void)unused;
    u8* data = gGameDb->data;
    u8* entry = *(u8**)(data + 0x3E60) + idx * 0xC;
    s32 key = *(s32*)(entry + 8);
    if (mode == 1) {
        u8* slot = gSaveSystem + 0xBE8;
        for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
            if (*(u8*)(slot + 8) != 0 && *(s32*)slot == 1) {
                u8* row = *(u8**)(data + 0x5328) + *(s32*)(slot + 4) * 0x18;
                if (*(s32*)(row + 0xC) == key) return 1;
            }
        }
        return 0;
    }
    if (mode != 0) return 0;
    s32 keys[0x9C];
    s32 count = 0;
    for (s32 i = 0; i < 0x9C; i++) {
        u8* row = *(u8**)(data + 0x6C18) + i * 0x24;
        keys[count] = *(s32*)(row + 0x10);
        if (idx == *(s32*)(row + 0xC)) count++;
    }
    u8* slot = gSaveSystem + 0xBE8;
    for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
        if (*(u8*)(slot + 8) != 0 && *(s32*)slot == 0) {
            u8* row = *(u8**)(data + 0x4F00) + *(s32*)(slot + 4) * 0x10;
            s32 v = *(s32*)row;
            for (s32 j = 0; j < count; j++) {
                if (v == keys[j]) return 1;
            }
        }
    }
    return 0;
}
}

// 0x80118F3C
extern "C" s32 fn_80118F3C(u8* a3) {
    return *(s32*)(a3 + 0x28);
}

extern "C" {
// 0x80118FC0
// Steps the page by `delta`: releases the two texture slots (+0x44 texture, +0x48 texture or
// pending load id) of each of the `count` (+0x34) 0x20-byte entries, then wraps the page number
// at +0x28 into 0/1, records at +0x14D8 whether it was page 1, resets +0x30, sets +4 to
// page + 1 and rebuilds with IngredientsBook_BuildIconTextures.
void IngredientsBook_IncrementType(u8* self, s32 delta) {
    u8* e = self;
    for (s32 i = 0; i < *(s32*)(self + 0x34); i++, e += 0x20) {
        u8* tex = *(u8**)(e + 0x44);
        if (tex != NULL) {
            s32 rc = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = rc;
            if (rc == 0) TextureRelease(tex);
            *(u8**)(e + 0x44) = NULL;
        }
        u8* slot = *(u8**)(e + 0x48);
        if (slot != NULL) {
            if (fn_80109A0C(*(s32*)(e + 0x48)) == 0) {
                IdNameRecord_Reset(*(s32*)(e + 0x48));
            } else {
                s32 rc = *(s32*)(slot + 0x24) - 1;
                *(s32*)(slot + 0x24) = rc;
                if (rc == 0) TextureRelease(slot);
            }
            *(u8**)(e + 0x48) = NULL;
        }
    }
    s32 page = *(s32*)(self + 0x28);
    *(s32*)(self + 0x28) = page + delta;
    *(u8*)(self + 0x14D8) = (page - 1) == 0;
    while (*(s32*)(self + 0x28) < 0) *(s32*)(self + 0x28) = *(s32*)(self + 0x28) + 2;
    s32 wrapped = *(s32*)(self + 0x28) & 1;
    *(s32*)(self + 0x30) = 0;
    *(s32*)(self + 0x28) = wrapped;
    *(s32*)(self + 4) = wrapped + 1;
    IngredientsBook_BuildIconTextures(self);
}

// Moves the window at +0x30 by 3 * arg1 entries, clamped to the list, updates the scroll
// position at +0x2C to match, then forwards the new window to the child at +0x14AC (tail call).
// 0x801190E8
void IngredientsBook_IncrementRow(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0xD58);
    s32 n = count / 4;
    if (count % 4 > 0) n += 1;
    if (n <= 0) return;
    s32 cur = *(s32*)(arg0 + 0x30);
    s32 next = cur + arg1 * 3;
    if (n > next) {
        *(s32*)(arg0 + 0x30) = (next < 0) ? 0 : next;
    }
    s32 now = *(s32*)(arg0 + 0x30);
    if (now != cur) {
        *(s32*)(arg0 + 0x2C) += (now - cur) * 4;
    }
    fn_80116EF0(arg0 + 0x14AC, now);
}
}

// 0x801191AC
extern "C" u32 IngredientsBook_ShowIngredientFilters(u8* a3) {
    return *(u32*)(a3 + 0x28) == 1;
}

// 0x801191C0
extern "C" u32 fn_801191C0(u8* a3) {
    return *(u8*)(a3 + 0x14D8);
}

extern "C" {
// 0x801191C8
// Rebuilds the visible item list: clears the four parallel lists, then collects the records
// (0x20 bytes each from +0x38, count at +0x34) that match the current filter (+0x1C / +0x20 / +0x28),
// and updates the scroll sub-object at +0x14AC with the page count (4 per page).
void IngredientsBook_RenderList_Generate(u8* arg0) {
    s32 vals[0x9C];
    s32 nvals = 0;
    s32 i;
    s32 n;
    s32 pages;
    u8* rec;
    u8* el;
    *(s32*)(arg0 + 0x2C) = -1;
    el = (u8*)fn_801A1208((u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0x40703B82u));
    memset(arg0 + 0xF30, 0, 0x1D4);
    memset(arg0 + 0xD5C, 0, 0x1D4);
    memset(arg0 + 0x1104, 0, 0x1D4);
    memset(arg0 + 0x12D8, 0, 0x1D4);
    *(s32*)(arg0 + 0xD58) = 0;
    if (*(s32*)(arg0 + 0x1C) == -1 || *(s32*)(arg0 + 0x28) == 1) {
        rec = arg0 + 0x38;
        for (i = 0; i < *(s32*)(arg0 + 0x34); i++, rec += 0x20) {
            if (*(s32*)(rec + 0x4) == *(s32*)(arg0 + 0x28) &&
                (*(s32*)(arg0 + 0x20) == 3 || *(s32*)(rec + 0x0) == *(s32*)(arg0 + 0x20) ||
                 *(s32*)(rec + 0x0) == -1)) {
                AddListEntry(arg0, rec, el);
            }
        }
    } else if (*(s32*)(arg0 + 0x28) == 0) {
        // entries (0x24 bytes) of the table at db+0x6C18 whose +0xC matches the filter at +0x1C
        for (i = 0; i < 0x9C; i++) {
            u8* ent = *(u8**)(gGameDb->data + 0x6C18) + i * 0x24;
            if (*(s32*)(arg0 + 0x1C) == *(s32*)(ent + 0xC)) {
                vals[nvals] = *(s32*)(ent + 0x10);
                nvals++;
            }
        }
        rec = arg0 + 0x38;
        for (i = 0; i < *(s32*)(arg0 + 0x34); i++, rec += 0x20) {
            if (*(s32*)(rec + 0x4) == *(s32*)(arg0 + 0x28)) {
                s32 k;
                for (k = 0; k < nvals; k++) {
                    if (*(s32*)(rec + 0x8) == vals[k]) {
                        AddListEntry(arg0, rec, el);
                        break;
                    }
                }
            }
        }
    }
    n = *(s32*)(arg0 + 0xD58);
    pages = n / 4;
    if (n % 4 > 0) pages += 1;
    fn_80116E54(arg0 + 0x14AC, 3, pages);
    fn_80116EF0(arg0 + 0x14AC, *(s32*)(arg0 + 0x30));
}
}

// 0x80119538
extern "C" u32 IngredientsBook_RenderList_GetSelectedItem(u8* a3) {
    u32 count = *(u32*)(a3 + 0x30);
    return *(u32*)(a3 + 0x2C) - (count << 2);
}

extern "C" {
// Ring-buffer scroll of the list at +0x2C by arg1 steps (modulo +0xD58), then keeps the
// visible window +0x30 in step with the new position (one slot per 4 units).
// 0x8011954C
void IngredientsBook_RenderList_IncSelectedItem(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0xD58);
    if (count <= 0) return;
    *(s32*)(arg0 + 0x2C) += arg1;
    while (*(s32*)(arg0 + 0x2C) < 0) {
        *(s32*)(arg0 + 0x2C) += count;
    }
    s32 pos = *(s32*)(arg0 + 0x2C);
    if (pos >= count) {
        pos = pos % count;
        *(s32*)(arg0 + 0x2C) = pos;
    }
    s32 idx = pos / 4;
    s32 cur = *(s32*)(arg0 + 0x30);
    if (idx < cur) {
        *(s32*)(arg0 + 0x30) = idx;
        return;
    }
    if (idx < cur + 3) return;
    while (idx >= *(s32*)(arg0 + 0x30) + 3) {
        *(s32*)(arg0 + 0x30) += 1;
    }
}
}

// 0x801195F8
extern "C" void fn_801195F8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14C4) = a4;
}

// 0x80119600
// Returns 1 when a4 plus four times the word at +0x30 lies in [0, the word at +0xD58), else 0.
extern "C" s32 IngredientsBook_IsValidIngredient(u8* a3, s32 a4) {
    s32 slot = a4 + *(s32*)(a3 + 0x30) * 4;
    if (slot < *(s32*)(a3 + 0xD58) && slot >= 0) {
        return 1;
    }
    return 0;
}

// 0x80119630
extern "C" u32 IngredientsBook_RenderList_GetTextureList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0xF30);
}

// 0x80119644
extern "C" u32 IngredientsBook_RenderList_GetNumberList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0x1104);
}

// 0x80119658
extern "C" u32 IngredientsBook_RenderList_GetIconList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x30);
    return (u32)(a3 + (index << 4) + 0x12D8);
}

// 0x801196A8
// Returns entry [index] of the 117-entry table at +0xF30, where index is the value at +0x2C; 0 when the
// index is outside 0..116.
extern "C" s32 IngredientsBook_RenderList_GetSelectedImage(u8* a3) {
    s32 index = *(s32*)(a3 + 0x2C);
    if (index >= 0 && index < 0x75) {
        return *(s32*)(a3 + 0xF30 + index * 4);
    }
    return 0;
}

extern "C" {
// 0x801196D4
void fn_801196D4(void) {
    lbl_803E6B18.x = lbl_805FECE8;
    lbl_803E6B18.y = lbl_805FECEC;
    lbl_803E6B18.z = lbl_805FECE8;
}

// 0x801198A0
// Part `part` at tier `tier` was acquired: finds the first save slot (0x69 of 0xC bytes at
// gSaveSystem+0xBE8) of kind 0 whose index equals the part row's key (+0x10 of the 0x24-byte
// row at data+0x6C18), marks it in gIngredientPickFirst (+4) when its flag byte is set and notifies the
// lab. If that part tier is then owned, finds the matching row (same tier byte, +0xC, +8 vs the
// part's +8/+0x14) among the first 0x3C rows at data+0x5328 and does the same for the kind-1
// slot with that row index in gIngredientPickSecond. Finally calls IngredientSelection_Refresh.
void IngredientSelection_SetFromRecipe(s32 part, s32 tier) {
    u8* row = *(u8**)(gGameDb->data + 0x6C18) + part * 0x24;
    s32 key = *(s32*)(row + 0x10);
    s32 i = 0;
    while (i < 0x69 && *(s32*)(gIngredientPickFirst + 4) == -1) {
        u8* slot = gSaveSystem + i * 0xC;
        if (*(s32*)(slot + 0xBEC) == key && *(s32*)(slot + 0xBE8) == 0) {
            if (*(u8*)(slot + 0xBF0) != 0) {
                *(s32*)(gIngredientPickFirst + 4) = i;
                if ((u8*)gLab != NULL) LabSetExperimentId((u8*)gLab, i);
            }
            i = 0x69;
        }
        i++;
    }
    if (*(s32*)(gIngredientPickFirst + 4) != -1 && SavePartTierOwned(gSaveSystem, (u32)part, (u8)tier) != 0) {
        s32 found = 0x3C;
        for (s32 j = 0; j < 0x3C; j++) {
            u8* r = *(u8**)(gGameDb->data + 0x5328) + j * 0x18;
            if (*(s8*)(r + 0x13) == tier && *(s32*)(r + 0xC) == *(s32*)(row + 8) &&
                *(s32*)(r + 0x8) == *(s32*)(row + 0x14)) {
                found = j;
                j = 0x3C;
            }
        }
        i = 0;
        while (i < 0x69 && *(s32*)(gIngredientPickSecond + 4) == -1) {
            u8* slot = gSaveSystem + i * 0xC;
            if (*(s32*)(slot + 0xBEC) == found && *(s32*)(slot + 0xBE8) == 1) {
                if (*(u8*)(slot + 0xBF0) != 0) {
                    *(s32*)(gIngredientPickSecond + 4) = found;
                    if ((u8*)gLab != NULL) fn_802186D0((u8*)gLab, found);
                }
                i = 0x69;
            }
            i++;
        }
    }
    IngredientSelection_Refresh();
}

// 1 when the selected-entry pointer is not the -1 sentinel.
// 0x80119B78
s32 IngredientSelection_IsActive(void) {
    return *(s32*)((u8*)&gIngredientSelection) != -1;
}

// 1 when the byte flag is not 1.
// 0x80119B90
s32 IngredientSelection_IsFinished(void) {
    return *(u8*)((u8*)&gIngredientSelectionActive) != 1;
}
}

// 0x80119FF4
extern "C" s32 IngredientSelection_GetRecipe(void) {
    return *(s32*)((u8*)&gIngredientSelection);
}

// 0x80119FFC
extern "C" s32 IngredientSelection_GetKeyIngredient(void) {
    return gIngredientKeyTextId;
}

// 0x8011A004
extern "C" s32 IngredientSelection_GetSecondaryIngredient(void) {
    return gIngredientSecondaryTextId;
}

// 0x8011A00C
extern "C" s32 IngredientSelection_GetPart(void) {
    return gIngredientPartTextId;
}

// 0x8011A014
extern "C" s32 IngredientSelection_GetEnhancementDefect(void) {
    return lbl_805FB278;
}

// 0x8011A01C
extern "C" void IngredientSelection_SetErrorTransition(void) {
    *(u8*)((u8*)&gIngredientSelectionErrorTransition) = 1;
}

// 0x8011A028
extern "C" void IngredientSelection_ClearErrorTransition(void) {
    *(u8*)((u8*)&gIngredientSelectionErrorTransition) = 0;
}

// 0x8011A03C
extern "C" void IngredientSelection_SetStoredText(s32 a3) {
    *(s32*)lbl_805FB28C = a3;
}

// 0x8011A044
extern "C" s32 IngredientSelection_GetStoredText(void) {
    return *(s32*)lbl_805FB28C;
}

extern "C" {
// 0x8011A39C
void fn_8011A39C(void) {
    lbl_803E6B40.x = lbl_805FECF0;
    lbl_803E6B40.y = lbl_805FECF4;
    lbl_803E6B40.z = lbl_805FECF0;
}

// Constructor: sets the vtable and clears the four child slots, then allocates and
// initialises the child objects (each one only if its allocation succeeded).
// 0x8011A3BC
u8* LabBookSetA_Init(u8* arg0) {
    book_Construct(arg0);
    *(u8**)arg0 = gInventoryBookVtable;
    *(s32*)(arg0 + 0x18) = -1;
    *(u8**)(arg0 + 0x8) = NULL;
    *(u8**)(arg0 + 0xC) = NULL;
    *(u8**)(arg0 + 0x10) = NULL;
    *(u8**)(arg0 + 0x14) = NULL;
    u8* p = (u8*)MemAllocCounted(0x54);
    if (p != NULL) p = CreaturesBook_Init(p);
    *(u8**)(arg0 + 0x8) = p;
    p = (u8*)MemAllocCounted(0x14E0);
    if (p != NULL) p = IngredientsBook_Init(p);
    *(u8**)(arg0 + 0xC) = p;
    p = (u8*)MemAllocCounted(0x1C);
    if (p != NULL) p = IngredientSelection_Init(p);
    *(u8**)(arg0 + 0x10) = p;
    p = (u8*)MemAllocCounted(0x2DE8);
    if (p != NULL) p = PartsBook_Init(p);
    *(u8**)(arg0 + 0x14) = p;
    return arg0;
}

// 0x8011A474
// Deleting destructor: sets the vtable to gInventoryBookVtable, calls virtual slot +0x8 (arg 1) on each of the four children at +0x8..+0x14 and clears them,
// base-destroys with book_Delete, frees if del > 0. Returns p. (Slots are 4-byte in the original layout.)
u8* LabBookSetA_Delete(u8* arg0, s32 del) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x0) = gInventoryBookVtable;
        for (s32 i = 0; i < 4; i++) {
            u8* child = *(u8**)(arg0 + 0x8 + i * 4);
            if (child != NULL) {
                (*(ChildDtorFn*)(*(u8**)child + 0x8))(child, 1);
                *(void**)(arg0 + 0x8 + i * 4) = NULL;
            }
        }
        book_Delete(arg0, 0);
        if (del > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8011A5FC
// Switches the active child: if the virtual test at vtable +0x24 returns 0, releases the
// current child (vtable +0x10), picks a new index from vtable +0x1C and enters that child (+0xC).
void LabBookSetA_OpenPage(u8* arg0, s32 arg1) {
    if (((s32 (*)(u8*, s32))(*(void**)(*(u8**)arg0 + 0x24)))(arg0, arg1) == 0) {   // the name stays in r4
        s32 cur = *(s32*)(arg0 + 0x18);
        *(u8**)(arg0 + 0x4) = NULL;
        if (cur != -1) {
            u8* old = *(u8**)(arg0 + 0x8 + cur * 4);
            ((void (*)(u8*))(*(void**)(*(u8**)old + 0x10)))(old);
        }
        s32 nxt = ((s32 (*)(u8*, s32))(*(void**)(*(u8**)arg0 + 0x1C)))(arg0, arg1);
        *(s32*)(arg0 + 0x18) = nxt;
        if (nxt != -1) {
            u8* ent = *(u8**)(arg0 + 0x8 + nxt * 4);
            *(u8**)(arg0 + 0x4) = ent;
            ((void (*)(u8*))(*(void**)(*(u8**)ent + 0xC)))(ent);
        }
    }
}

// 0x8011A758
void fn_8011A758(void) {
    lbl_803E6B50.x = lbl_805FECF8;
    lbl_803E6B50.y = lbl_805FECFC;
    lbl_803E6B50.z = lbl_805FECF8;
}

// 0x8011A778
// Constructor of a UI page: 100 rows of 0x60 bytes at +0x1C (all zero except -1 at +0x3C, +0x40
// and +0x58), then counters, a sub-object at +0x2CB4 and four 7x16-word tables cleared.
u8* PartsBook_Init(u8* p) {
    section_Construct(p);
    *(void**)p = (void*)gPartsBookPageVtable;
    for (u8* row = p + 0x1C; row < p + 0x259C; row += 0x60) {
        for (s32 i = 0; i < 0x60; i += 4) *(s32*)(row + i) = 0;
        *(s32*)(row + 0x3C) = -1;
        *(s32*)(row + 0x40) = -1;
        *(s32*)(row + 0x58) = -1;
    }
    *(s32*)(p + 0x259C) = 0;
    *(s32*)(p + 0x25A0) = 0;
    *(s32*)(p + 0x25A4) = 0;
    *(s32*)(p + 0x2CAC) = 3;
    *(s32*)(p + 0x2CB0) = 5;
    book_Init(p + 0x2CB4);
    *(s32*)(p + 0x2DE0) = 0;
    for (s32 k = 0; k < 7; k++) {
        u8* q = p + k * 0x40;
        for (s32 i = 0; i < 0x40; i += 4) {
            *(s32*)(q + 0x25A8 + i) = 0;
            *(s32*)(q + 0x2768 + i) = 0;
            *(s32*)(q + 0x2928 + i) = 0;
            *(s32*)(q + 0x2AE8 + i) = 0;
        }
    }
    return p;
}

// 0x8011AC34
// Per-slot pass over 0x60-byte entries (count at +0x25A4): moves pending handles
// (+0x20/+0x30/+0x3C) into their active fields (+0x1C/+0x2C/+0x38) once fn_80109A0C/TextureLoadQueue_Poll accept them.
void PartsBook_Update(u8* arg0) {
    u32 i;
    s32 done = 0;
    gPartsBookTextureLoaded[0] = 0;
    *(s32*)(arg0 + 0x2DE0) = 0;
    for (i = 0; i < *(u32*)(arg0 + 0x25A4); i++) {
        u8* p = arg0 + i * 0x60;
        u8* ka = arg0 + 0x20 + i * 0x60;
        u8* kb = arg0 + 0x30 + i * 0x60;
        u8* kc = arg0 + 0x3C + i * 0x60;
        s32 v = *(s32*)(p + 0x20);
        if (v != 0) {
            if (fn_80109A0C(v) == 0) {
                TextureLoadQueue_Poll(ka);
            } else if (i <= *(u32*)(arg0 + 0x2DE0)) {
                *(s32*)(p + 0x1C) = *(s32*)(p + 0x20);
                *(s32*)(p + 0x20) = 0;
                gPartsBookTextureLoaded[0] = 1;
            }
        }
        if (done == 0) {
            if (*(s32*)(p + 0x1C) != 0) {
                *(u32*)(arg0 + 0x2DE0) = i + 1;
            } else {
                done = 1;
            }
        }
        if (*(s32*)(p + 0x30) != 0 && fn_80109A0C(*(s32*)(p + 0x30)) == 0 && TextureLoadQueue_Poll(kb) != 0) {
            *(s32*)(p + 0x2C) = *(s32*)(p + 0x30);
            *(s32*)(p + 0x30) = 0;
            gPartsBookTextureLoaded[0] = 1;
        }
        if (*(s32*)(p + 0x3C) != 0 && fn_80109A0C(*(s32*)(p + 0x3C)) == 0 && TextureLoadQueue_Poll(kc) != 0) {
            *(s32*)(p + 0x38) = *(s32*)(p + 0x3C);
            *(s32*)(p + 0x3C) = 0;
            gPartsBookTextureLoaded[0] = 1;
        }
    }
}

// 0x8011AD88
// UI texture for the part in obj: "ui/msa_parts/<part key>" (+"_h" when flag is set), falling back
// to "ui/msa_parts/placeholder" when that texture is not loaded.
void* LabUI_GetPartIconTexture(u8* obj, s32 flag) {
    char name[0x100];
    char key[0x100];
    PartAnimKey(key, *(s32*)(obj + 0x18), *(s32*)(obj + 0x0));
    strcpy(name, "ui/msa_parts/");
    strcat(name, key);
    if (flag != 0) {
        strcat(name, "_h");
    }
    void* tex = TextureLoadShared(name);
    if (tex == NULL) {
        strcpy(name, "ui/msa_parts/");
        strcat(name, "placeholder");
        tex = TextureLoadShared(name);
    }
    return tex;
}

// 0x8011AE30
// Looks up the part model "ui/msa_parts/<animkey>[_h]" (highlight variant when arg1 != 0),
// falling back to "ui/msa_parts/placeholder".
void* PartLoadIconModel(PartDef* arg0, s32 arg1) {
    char key[0x100];
    char path[0x100];
    void* r;
    PartAnimKey(key, arg0->slot, arg0->index);
    strcpy(path, "ui/msa_parts/");
    strcat(path, key);
    if (arg1 != 0) strcat(path, "_h");
    r = SharedTexture_FindOrRegister(path, 0);
    if (r == NULL) {
        strcpy(path, "ui/msa_parts/");
        strcat(path, "placeholder");
        r = SharedTexture_FindOrRegister(path, 0);
    }
    return r;
}

// 0x8011AEE8
// Looks up the display text of a part-text record: picks the text hash at +4..+0x10 by idx
// (1..4, anything else uses +4), resolves it through the string tables and returns the string.
void* PartTextGetString(u8* out, s32 idx, u8* end) {
    u32 hash = *(u32*)(out + 0x4);
    switch (idx) {
        case 2: hash = *(u32*)(out + 0x8); break;
        case 3: hash = *(u32*)(out + 0xC); break;
        case 4: hash = *(u32*)(out + 0x10); break;
        default: break;
    }
    s32 id = TextIdFromHash(hash);
    if (id == -1) return (void*)gStrNotFound;
    if (((u32)id & 0x80000000u) && (*(StringTable**)&gStringTable2) != NULL) {
        u8* t = (u8*)(*(StringTable**)&gStringTable2);
        const char** arr = *(const char***)(t + 0x0);
        if (arr != NULL) {
            u32 i = (u32)id & 0x7FFFFFFFu;
            if (i < *(u32*)(t + 0xC)) return (void*)arr[i];
        }
        return (void*)gEmptyString;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x0);
    if (arr != NULL && (u32)id < *(u32*)(t + 0xC)) return (void*)arr[(u32)id];
    return (void*)gEmptyString;
}

// 0x8011B060
// Fills the part info record out for a PartInstance: icon model, tier name, health/quality/madness,
// both action names, and the first matching lab-book entry (defect and enhancement icons and text).
void PartsBook_FillRecord(PartInstance* arg0, u8* out) {
    PartDef d;
    PartDbGetDef(&d, gGameDb, arg0->defIndex);
    u8* db = gGameDb->data;
    *(u32*)(out + 0x28) = d.tierName[0];
    u32 nameHash = d.tierName[0];
    switch (PartGetTier(arg0)) {
    case 2: nameHash = d.tierName[1]; break;
    case 3: nameHash = d.tierName[2]; break;
    case 4: nameHash = d.tierName[3]; break;
    default: break;
    }
    *(const char**)(out + 0x2C) = PartText(nameHash);
    *(s32*)(out + 0x3C) = *(s32*)(*(u8**)(db + 0x7890) + d.discipline * 8);   // discipline table entry
    *(s32*)(out + 0x40) = d.slot;
    *(s32*)(out + 0x30) = PartGetMaxHealth(arg0);
    *(s32*)(out + 0x34) = PartGetQuality(arg0);
    *(s32*)(out + 0x38) = PartGetMadness(arg0);

    // Action 1 name.
    {
        u8* data = gGameDb->data;
        u8* act = *(u8**)(data + 0x430) + d.action1 * 0x14;
        s32 type = *(s32*)(act + 0x4);
        u32 hash = *(u32*)(*(u8**)(data + 0x8) + type * 0x24 + 0x10);
        *(u32*)(out + 0x44) = hash;
        *(const char**)(out + 0x48) = PartText(hash);
    }
    // Action 2 name.
    {
        u8* data = gGameDb->data;
        u8* act = *(u8**)(data + 0x430) + d.action2 * 0x14;
        s32 type = *(s32*)(act + 0x4);
        u32 hash = *(u32*)(*(u8**)(data + 0x8) + type * 0x24 + 0x10);
        *(u32*)(out + 0x4C) = hash;
        *(const char**)(out + 0x50) = PartText(hash);
    }

    // Model: "ui/msa_parts/<animkey>", falling back to the placeholder.
    char key[0x100];
    char path[0x100];
    PartAnimKey(key, d.slot, d.index);
    strcpy(path, "ui/msa_parts/");
    strcat(path, key);
    u8* icon = SharedTexture_FindOrRegister(path, 0);
    if (icon == NULL) {
        strcpy(path, "ui/msa_parts/");
        strcat(path, "placeholder");
        icon = SharedTexture_FindOrRegister(path, 0);
    }
    *(u8**)(out + 0x4) = icon;

    // Find the first lab-book entry (0x24 bytes each, 0x9C of them) for this part that was seen.
    s32 i = 0;
    s32 off = 0;
    *(s32*)(out + 0x58) = -1;
    while (i < 0x9C && *(s32*)(out + 0x58) == -1) {
        u8* rec = *(u8**)(gGameDb->data + 0x6C18) + off;
        if (*(s32*)(rec + 0x20) == arg0->defIndex && SavePartTierSeen(gSaveSystem, *(u32*)rec, PartGetTier(arg0)) != 0) {
            *(s32*)(out + 0x58) = i;
        }
        off += 0x24;
        i++;
    }
    s32 entry = *(s32*)(out + 0x58);
    *(s32*)(out + 0x1C) = 0;
    *(s32*)(out + 0x10) = 0;
    if (entry != -1) {
        u8* dbd = gGameDb->data;
        u8* rec = *(u8**)(dbd + 0x6C18) + entry * 0x24;
        u8* defect = *(u8**)(dbd + 0x4F00) + *(s32*)(rec + 0x10) * 0x10;   // defect record (0x10 bytes)
        u8* defIcon = IngredientLoadInventoryIcon(*(s32*)(rec + 0x10));
        *(u8**)(out + 0x14) = defIcon;
        if (fn_80109A0C((s32)(intptr_t)defIcon) != 0) {
            *(s32*)(out + 0x10) = *(s32*)(out + 0x14);
            *(s32*)(out + 0x14) = 0;
        }
        *(const char**)(out + 0x18) = PartText(*(u32*)(defect + 0x4));
        *(s32*)(out + 0x5C) = 0;
        if (SavePartTierOwned(gSaveSystem, *(u32*)rec, PartGetTier(arg0)) != 0) {
            s32 r = PartsBook_FindRecordIndex(*(s32*)(rec + 0x8), *(s32*)(rec + 0x14), PartGetTier(arg0));
            if (r != -1) {
                u8* enh = *(u8**)(gGameDb->data + 0x5328) + r * 0x18;   // enhancement record (0x18 bytes)
                *(s32*)(out + 0x5C) = 1;
                u8* enhIcon = SecondaryIngredientLoadInventoryIcon(r);
                *(u8**)(out + 0x20) = enhIcon;
                if (fn_80109A0C((s32)(intptr_t)enhIcon) != 0) {
                    *(s32*)(out + 0x1C) = *(s32*)(out + 0x20);
                    *(s32*)(out + 0x20) = 0;
                }
                *(const char**)(out + 0x24) = PartText(*(u32*)(enh + 0x4));
            }
        }
    }
    *(s32*)(out + 0x8) = 0;
    *(s32*)(out + 0xC) = 0;
}

// 0x8011B898
// Rebuilds the filtered list of 0x60-byte records (count at +0x25A4, from +0x1C): keeps those
// whose +0x3C matches filter A (+0x2CAC, 3 = any) and +0x40 matches filter B (+0x2CB0, 5 = any),
// storing the record pointer (+0x25A8) and its +0, +8 and +0xC values (+0x2768/+0x2928/+0x2AE8)
// per kept record, count at +0x2CA8. Then sets up the pager (+0x2CB4) for 4 records per page and
// clamps the current page (+0x25A0) to the page count.
void PartsBook_SetupRenderList(u8* self) {
    memset(self + 0x2768, 0, 0x1C0);
    memset(self + 0x2928, 0, 0x1C0);
    memset(self + 0x2AE8, 0, 0x1C0);
    *(s32*)(self + 0x2CA8) = 0;
    u8* rec = self + 0x1C;
    for (s32 i = 0; i < *(s32*)(self + 0x25A4); i++, rec += 0x60) {
        s32 fa = *(s32*)(self + 0x2CAC);
        if (!(*(s32*)(rec + 0x3C) == fa || fa == 3)) continue;
        s32 fb = *(s32*)(self + 0x2CB0);
        if (!(*(s32*)(rec + 0x40) == fb || fb == 5)) continue;
        s32 n = *(s32*)(self + 0x2CA8);
        *(u8**)(self + 0x25A8 + n * 4) = rec;
        *(s32*)(self + 0x2768 + *(s32*)(self + 0x2CA8) * 4) = *(s32*)rec;
        if (*(s32*)rec != 0) {
            *(s32*)(self + 0x2928 + *(s32*)(self + 0x2CA8) * 4) = *(s32*)(rec + 8);
            *(s32*)(self + 0x2AE8 + *(s32*)(self + 0x2CA8) * 4) = *(s32*)(rec + 0xC);
        }
        *(s32*)(self + 0x2CA8) = *(s32*)(self + 0x2CA8) + 1;
    }
    s32 count = *(s32*)(self + 0x2CA8);
    s32 pages = count / 4;
    if (count % 4 > 0) pages++;
    fn_80116E54(self + 0x2CB4, 3, pages);
    s32 cur = *(s32*)(self + 0x25A0);
    if (pages > 0) {
        if (cur < 0) cur = 0;
        else if (cur > pages) cur = pages;
    } else if (cur < pages) {
        cur = pages;
    } else if (cur > 0) {
        cur = 0;
    }
    *(s32*)(self + 0x25A0) = cur;
    fn_80116EF0(self + 0x2CB4, cur);
}
}

// 0x8011BA48
// Sets the pointer at +0x259C to a4 plus four bytes per entry of the count at +0x25A0.
extern "C" void PartsBook_RenderList_SetSelectedItem(u8* a3, s32 a4) {
    u32 count = *(u32*)(a3 + 0x25A0);
    *(u32*)(a3 + 0x259C) = (u32)a4 + (count << 2);
}

// 0x8011BA5C
extern "C" u32 PartsBook_RenderList_GetSelectedItem(u8* a3) {
    u32 count = *(u32*)(a3 + 0x259C);
    return count - (count << 2);
}

// 0x8011BA74
extern "C" void fn_8011BA74(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2CCC) = a4;
}

// 0x8011BA7C
extern "C" u32 PartsBook_GetTextureList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2768);
}

// 0x8011BA90
extern "C" u32 PartsBook_GetModificationList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2928);
}

// 0x8011BAA4
extern "C" u32 PartsBook_GetOnMonsterList(u8* a3) {
    u32 index = *(u32*)(a3 + 0x25A0);
    return (u32)(a3 + (index << 4) + 0x2AE8);
}

// 0x8011BB20
extern "C" s32 fn_8011BB20(u8* a3) {
    return *(s32*)(a3 + 0x2CAC);
}

extern "C" {
// Moves the window at +0x25A0 by 3 * arg1 entries, clamped to the list, then forwards the
// new position to the child at +0x2CB4 (tail call).
// 0x8011BDA8
void PartsBook_IncrementRow(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0x2CA8);
    s32 n = count / 4;
    if (count % 4 > 0) n += 1;
    if (n <= 0) return;
    s32 next = *(s32*)(arg0 + 0x25A0) + arg1 * 3;
    if (n > next) {
        *(s32*)(arg0 + 0x25A0) = (next < 0) ? 0 : next;
    }
    fn_80116EF0(arg0 + 0x2CB4, *(s32*)(arg0 + 0x25A0));
}
}

// 0x8011BE84
// Returns the value at +0x10 of the record in slot [index] of the pointer table at +0x25A8, where index is
// the value at +0x259C; 0 when the index is not below the count at +0x2CA8.
extern "C" s32 PartsBook_CurrentKeyIngredientImage(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    if (index < *(s32*)(a3 + 0x2CA8)) {
        u8* record = *(u8**)(a3 + 0x25A8 + index * 4);
        return *(s32*)(record + 0x10);
    }
    return 0;
}

// 0x8011BEB0
// Like PartsBook_CurrentKeyIngredientImage, but returns the value at +0x18 of the record.
extern "C" s32 PartsBook_CurrentKeyIngredientName(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    if (index < *(s32*)(a3 + 0x2CA8)) {
        u8* record = *(u8**)(a3 + 0x25A8 + index * 4);
        return *(s32*)(record + 0x18);
    }
    return 0;
}

// 0x8011BEDC
// Like PartsBook_CurrentKeyIngredientImage, but returns the value at +0x1C of the record.
extern "C" s32 PartsBook_CurrentSecondaryIngredientImage(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    if (index < *(s32*)(a3 + 0x2CA8)) {
        u8* record = *(u8**)(a3 + 0x25A8 + index * 4);
        return *(s32*)(record + 0x1C);
    }
    return 0;
}

// 0x8011BF08
// Like PartsBook_CurrentKeyIngredientImage, but returns the value at +0x24 of the record.
extern "C" s32 PartsBook_CurrentSecondaryIngredientName(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    if (index < *(s32*)(a3 + 0x2CA8)) {
        u8* record = *(u8**)(a3 + 0x25A8 + index * 4);
        return *(s32*)(record + 0x24);
    }
    return 0;
}

extern "C" {
// 0x8011BF34
// Returns the text for the current lab entry (table at +0x25A8) or the "Not found" string.
const char* PartsBook_GetSelectedName(u8* arg0) {
    s32 idx = *(s32*)(arg0 + 0x259C);

    if (idx < *(s32*)(arg0 + 0x2CA8)) {
        return *(const char**)(*(u8**)(arg0 + idx * 4 + 0x25A8) + 0x2C);
    }
    return LabTextFromId(TextIdFromHash(0x557U));
}

// 0x8011C018
// Same as PartsBook_GetSelectedName but for the entry at (arg1 + base index at +0x25A0).
const char* PartsBook_GetNameByIndex(u8* arg0, s32 arg1) {
    s32 idx = arg1 + *(s32*)(arg0 + 0x25A0) * 4;

    if (idx >= 0 && idx < *(s32*)(arg0 + 0x2CA8)) {
        return *(const char**)(*(u8**)(arg0 + idx * 4 + 0x25A8) + 0x2C);
    }
    return LabTextFromId(TextIdFromHash(0x557U));
}
}

// 0x8011C108
// Entry at +0x2768 for the cursor at +0x259C when it is below the count at +0x2CA8; 0 otherwise.
extern "C" s32 PartsBook_GetImage(u8* a3) {
    s32 index = *(s32*)(a3 + 0x259C);
    s32 count = *(s32*)(a3 + 0x2CA8);
    if (index >= count) {
        return 0;
    }
    return *(s32*)(a3 + (index << 2) + 0x2768);
}

// 0x8011C1F8
extern "C" u32 PartsBook_IsPartPopupOn(u8* a3, s32 a4) {
    return *(s32*)(a3 + 0x2DE4) == a4;
}

// 0x8011C20C
extern "C" void fn_8011C20C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2DE4) = a4;
}

// 0x8011C214
// The object at +0x25A8 of the entry the cursor at +0x259C selects; returns its word at +0x54.
extern "C" s32 PartsBook_GetSelectedRecordIndex(u8* a3) {
    u32 index = *(u32*)(a3 + 0x259C);
    u8* entry = *(u8**)(a3 + (index << 2) + 0x25A8);
    return *(s32*)(entry + 0x54);
}

extern "C" {
// 0x8011C318
// Caches the three status icon textures (elements "Enhancement", "defect", "installed") and
// fills the list rows (0x60 bytes each, count copied from the save block's +0x10EC) with the
// icon matching each owned part: +0x24 = enhancement icon if the part has an enhancement
// (+8), else defect icon if it has a defect (+4); +0x28 = installed icon when fn_8021EE94
// says the part is installed.
void PartsBook_GetInfoImages(u8* self) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* el = ScreenSetFindElement(set, kHashEnhancement);
    if (el != NULL) gPartsBookEnhancementImage = (u8*)fn_801A1208((u8*)el);
    el = ScreenSetFindElement(set, kHashDefect);
    if (el != NULL) gPartsBookDefectImage = (u8*)fn_801A1208((u8*)el);
    el = ScreenSetFindElement(set, kHashInstalled);
    if (el != NULL) gPartsBookInstalledImage = (u8*)fn_801A1208((u8*)el);
    *(s32*)(self + 0x25A4) = *(s32*)(gSaveSystem + 0x10EC);
    u8* row = self;
    for (s32 i = 0; i < *(s32*)(self + 0x25A4); i++, row += 0x60) {
        u8* part = *(u8**)(gSaveSystem + 0xA58 + i * 4);
        if (*(s32*)(part + 8) != -1) {
            *(u8**)(row + 0x24) = gPartsBookEnhancementImage;
        } else if (*(s32*)(part + 4) != -1) {
            *(u8**)(row + 0x24) = gPartsBookDefectImage;
        }
        if (fn_8021EE94(part) != 0) *(u8**)(row + 0x28) = gPartsBookInstalledImage;
    }
}

// Rebuilds the badge list at +0x1088 from the rows at +0x1C (stride 0x1C) whose kind
// matches +0x12F4 (or is 3), then re-lays out the view at +0x1318.
// 0x8011CD18
void BadgesBook_BadgeList_Generate(u8* arg0) {
    *(s32*)(arg0 + 0x12EC) = 0;
    memset(arg0 + 0x1088, 0, 0x264);
    *(s32*)(arg0 + 0x1084) = 0;
    u8* row = arg0 + 0x1C;
    s32 n = *(s32*)(arg0 + 0x12F0);
    for (s32 i = 0; i < n; ++i, row += 0x1C) {
        s32 kind = *(s32*)(arg0 + 0x12F4);
        if (kind == *(s32*)(row + 0x10) || kind == 3) {
            s32 cnt = *(s32*)(arg0 + 0x1084);
            *(u8**)(arg0 + 0x1088 + cnt * 4) = row;
            *(s32*)(arg0 + 0x1084) = cnt + 1;
        }
    }
    fn_80116E54(arg0 + 0x1318, 3, *(s32*)(arg0 + 0x1084));
    fn_80116EF0(arg0 + 0x1318, *(s32*)(arg0 + 0x12EC));
}

// 0x8011D1A0
void fn_8011D1A0(void) {
    lbl_803E6B70.x = lbl_805FED08;
    lbl_803E6B70.y = lbl_805FED0C;
    lbl_803E6B70.z = lbl_805FED08;
}

// Constructor: sets the vtable and clears the child slots, then allocates and initialises
// the four child objects (each one only if its allocation succeeded).
// 0x8011D1C0
u8* LabBookSetB_Init(u8* arg0) {
    book_Construct(arg0);
    *(u8**)arg0 = gJournalVtable;
    *(s32*)(arg0 + 0x18) = -1;
    *(u8*)(arg0 + 0x1C) = 0;
    *(u8**)(arg0 + 0x8) = NULL;
    *(u8**)(arg0 + 0xC) = NULL;
    *(u8**)(arg0 + 0x10) = NULL;
    *(u8**)(arg0 + 0x14) = NULL;
    u8* p = (u8*)MemAllocCounted(0x134C);
    if (p != NULL) p = BadgesBook_Init(p);
    *(u8**)(arg0 + 0x8) = p;
    p = (u8*)MemAllocCounted(0x50);
    if (p != NULL) p = StatisticsBook_Init(p);
    *(u8**)(arg0 + 0xC) = p;
    p = (u8*)MemAllocCounted(0x34);
    if (p != NULL) p = QuestLogBook_Init(p);
    *(u8**)(arg0 + 0x10) = p;
    p = (u8*)MemAllocCounted(0xA68C);
    if (p != NULL) p = RecipesBook_Init(p);
    *(u8**)(arg0 + 0x14) = p;
    return arg0;
}

// 0x8011D280
// Same as LabBookSetA_Delete with the vtable gJournalVtable.
u8* LabBookSetB_Delete(u8* arg0, s32 del) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x0) = gJournalVtable;
        for (s32 i = 0; i < 4; i++) {
            u8* child = *(u8**)(arg0 + 0x8 + i * 4);
            if (child != NULL) {
                (*(ChildDtorFn*)(*(u8**)child + 0x8))(child, 1);
                *(void**)(arg0 + 0x8 + i * 4) = NULL;
            }
        }
        book_Delete(arg0, 0);
        if (del > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x8011D32C
extern "C" void LabBookSetB_Enable(u8* a3) {
    *(u8*)(a3 + 0x1C) = 1;
}

extern "C" {
// 0x8011D3A0
// State update: if vfunc 0x24 on arg0 returns 0, switches the active child (slots at +0x8, index at
// +0x18, enabled byte at +0x1C) to the index returned by vfunc 0x1C(arg1), with enter/exit calls.
void LabBookSetB_OpenPage(u8* arg0, s32 arg1) {
    if (((s32(*)(u8*, s32))(*(void**)(*(u8**)arg0 + 0x24)))(arg0, arg1) != 0) {   // the name stays in r4
        return;
    }
    s32 cur = *(s32*)(arg0 + 0x18);
    *(s32*)(arg0 + 0x4) = 0;
    if (cur != 4 && cur != -1 && *(u8*)(arg0 + 0x1C) != 0) {
        u8* child = *(u8**)(arg0 + 0x8 + cur * 4);
        ((void (*)(u8*))(*(void**)(*(u8**)child + 0x10)))(child);
    }
    s32 next = ((s32(*)(u8*, s32))(*(void**)(*(u8**)arg0 + 0x1C)))(arg0, arg1);
    *(s32*)(arg0 + 0x18) = next;
    if (next != -1 && *(u8*)(arg0 + 0x1C) != 0) {
        u8* child = *(u8**)(arg0 + 0x8 + next * 4);
        ((void (*)(u8*))(*(void**)(*(u8**)child + 0xC)))(child);
        *(void**)(arg0 + 0x4) = *(void**)(arg0 + 0x8 + *(s32*)(arg0 + 0x18) * 4);
    }
}

// 0x8011D5A4
void fn_8011D5A4(void) {
    lbl_803E6B80.x = lbl_805FED10;
    lbl_803E6B80.y = lbl_805FED14;
    lbl_803E6B80.z = lbl_805FED10;
}
}

// 0x8011D670
extern "C" void StatisticsBook_Open(u8* a3) {
    *(u32*)(a3 + 0x1C) = 0;
    *(u32*)(a3 + 0x20) = 0;
    *(u32*)(a3 + 0x8) = 4;
    *(u32*)(a3 + 0x4) = 1;
}

extern "C" {
// Advances the counter at +0x1C by arg1 steps, wrapped into 0..3, and sets +4 to it + 1.
// 0x8011D69C
void StatisticsBook_StepDisplay(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x1C) += arg1;
    while (*(s32*)(arg0 + 0x1C) < 0) {
        *(s32*)(arg0 + 0x1C) += 4;
    }
    if (*(s32*)(arg0 + 0x1C) >= 4) {
        *(s32*)(arg0 + 0x1C) = *(s32*)(arg0 + 0x1C) % 4;
    }
    *(s32*)(arg0 + 0x4) = *(s32*)(arg0 + 0x1C) + 1;
}

// Returns the float stored at +8 of the table entry after the current one (0 for the last
// entry), converted to an integer.
// 0x8011D728
s32 Lab_GetNextRankScore(u8* arg0) {
    (void)arg0;
    s32 next = *(s32*)(gSaveSystem + 0x128) + 1;
    if ((u32)next == 0x32) return 0;
    u8* data = *(u8**)((u8*)gGameDb + 0xC);
    u8* e = *(u8**)(data + 0x63C8) + next * 16;
    return (s32)FloatToU32(*(f32*)(e + 0x8));
}

// 0x8011D79C
// Returns the text for the record selected by the save block index (0x128) in the game db table.
const char* Lab_GetRankName(void) {
    u8* data = *(u8**)((u8*)gGameDb + 0xC);
    u8* table = *(u8**)(data + 0x63C8);
    s32 idx = *(s32*)(gSaveSystem + 0x128);
    u8* rec = table + idx * 16;
    u32 hash = *(u32*)(rec + 0x4);

    return LabTextFromId(TextIdFromHash(hash));
}

// 0x8011D894
s32 Lab_GetRankPowerLimitScaled(u8* arg0) {
    u8* db = gGameDb->data;
    u8* save = gSaveSystem;
    u8* table = *(u8**)(db + 0x63C8);
    u8* ent = table + *(s32*)(save + 0x128) * 0x10;
    u8* extra = *(u8**)(db + 0x99D0);
    f32 scale = *(f32*)(extra + 0x194);
    f32 v = (f32)*(s16*)(ent + 0xC) * scale;
    return (s32)FloatToU32(v);
}

// 0x8011D930
s32 Lab_GetRankPowerLimit(u8* arg0) {
    u8* db = gGameDb->data;
    u8* save = gSaveSystem;
    u8* table = *(u8**)(db + 0x63C8);
    u8* ent = table + *(s32*)(save + 0x128) * 0x10;
    return (s32)*(s16*)(ent + 0xC);
}
}

// 0x8011D9A0
extern "C" s32 fn_8011D9A0(u8* a3) {
    (void)a3;
    return 0;
}

// 0x8011E94C
extern "C" u32 StatisticsBook_GetDisplayScientistStats(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 0;
}

// 0x8011E95C
extern "C" u32 StatisticsBook_GetDisplayExperimentStats(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 1;
}

// 0x8011E970
extern "C" u32 StatisticsBook_GetDisplayChallengeStats(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 2;
}

// 0x8011E984
extern "C" u32 StatisticsBook_GetDisplayCombatStats(u8* a3) {
    return *(u32*)(a3 + 0x1C) == 3;
}

// 0x8011E998
extern "C" u32 StatisticsBook_GetExperimentPage1(u8* a3) {
    return *(u32*)(a3 + 0x20) == 0;
}

// 0x8011E9B0
extern "C" void fn_8011E9B0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x3C) = a4;
}

extern "C" {
// 0x8011E9B8
void StatisticsBook_SetupExperimentSlider(u8* arg0) {
    fn_80116E54(arg0 + 0x24, 0xA, 0xC);
    fn_80116EF0(arg0 + 0x24, *(s32*)(arg0 + 0x20) * 0xA);
}

// 0x8011EDE0
// Text of the entry (0x1C bytes each, table at data + 0x8508) selected by SaveGetCurrentQuest(save).
const char* QuestLogBook_GetQuestName(u8* arg0) {
    u8* rec = *(u8**)(gGameDb->data + 0x8508) + SaveGetCurrentQuest(gSaveSystem) * 0x1C;
    return TextLookup(TextIdFromHash(*(u32*)(rec + 0x4)));
}

// 0x8011EEF4
const char* QuestLogBook_GetQuestDescription(u8* arg0) {
    return TextLookupById(TextIdFromHash(SaveGetQuestDescription(gSaveSystem)));
}

// 0x8011EFB8
s32 QuestLogBook_GetQuestJournalEntry(u8* arg0) {
    SaveGetCurrentQuest(gSaveSystem);
    return 0;
}

// 0x8011F32C
const char* QuestLogBook_GetNextQuestLocationString(u8* arg0) {
    return TextLookupById(TextIdFromHash(SaveGetNextQuestLocation(gSaveSystem)));
}

// 0x8011F3F0
// Resets the float triple lbl_803E6BA0 (same pattern as fn_8011EA00).
void fn_8011F3F0(void) {
    lbl_803E6BA0[0] = lbl_805FED28;
    lbl_803E6BA0[1] = lbl_805FED2C;
    lbl_803E6BA0[2] = lbl_805FED28;
}

// 0x8011F410
// Constructor of a UI page: 624 rows of 0x3C bytes at +0x1C, counters, a word table at
// +0x9264 cleared and a sub-object at +0xA658.
u8* RecipesBook_Init(u8* p) {
    section_Construct(p);
    *(void**)p = (void*)gRecipesBookPageVtable;
    for (u8* row = p + 0x1C; row < p + 0x925C; row += 0x3C) {
        for (s32 i = 0; i < 0x38; i += 4) *(s32*)(row + i) = 0;
        *(s32*)(row + 0xC) = -1;
        *(s32*)(row + 0x10) = -1;
        *(s32*)(row + 0x18) = -1;
        *(f32*)(row + 0x38) = 0.0f;
    }
    *(s32*)(p + 0x925C) = 0;
    *(s32*)(p + 0x9260) = 0;
    *(s32*)(p + 0xA64C) = -1;
    *(s32*)(p + 0xA650) = 3;
    *(s32*)(p + 0xA654) = 5;
    book_Init(p + 0xA658);
    for (u8* w = p + 0x9264; w < p + 0xA644; w += 4) *(s32*)w = 0;
    return p;
}

// 0x8011F570
// Deleting destructor for the object at +0xA658 (fn_80116D00 -1), base cleanup, frees if del > 0.
u8* RecipesBook_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        fn_80116D00(arg0 + 0xA658, -1);
        section_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}


// 0x8011FDC8
// Same pass as PartsBook_Update over 0x3C-byte entries (count at +0x9260, done index at +0xA684).
void RecipesBook_Update(u8* arg0) {
    u32 i;
    s32 done = 0;
    gRecipesBookTextureLoaded[0] = 0;
    *(s32*)(arg0 + 0xA684) = 0;
    for (i = 0; i < *(u32*)(arg0 + 0x9260); i++) {
        u8* p = arg0 + i * 0x3C;
        u8* ka = arg0 + 0x20 + i * 0x3C;
        u8* kb = arg0 + 0x3C + i * 0x3C;
        u8* kc = arg0 + 0x48 + i * 0x3C;
        s32 v = *(s32*)(p + 0x20);
        if (v != 0) {
            if (fn_80109A0C(v) == 0) {
                TextureLoadQueue_Poll(ka);
            } else if (i <= *(u32*)(arg0 + 0xA684)) {
                *(s32*)(p + 0x1C) = *(s32*)(p + 0x20);
                *(s32*)(p + 0x20) = 0;
                gRecipesBookTextureLoaded[0] = 1;
            }
        }
        if (done == 0) {
            if (*(s32*)(p + 0x1C) != 0) {
                *(u32*)(arg0 + 0xA684) = i + 1;
            } else {
                done = 1;
            }
        }
        if (*(s32*)(p + 0x3C) != 0 && fn_80109A0C(*(s32*)(p + 0x3C)) == 0 && TextureLoadQueue_Poll(kb) != 0) {
            *(s32*)(p + 0x38) = *(s32*)(p + 0x3C);
            *(s32*)(p + 0x3C) = 0;
            gRecipesBookTextureLoaded[0] = 1;
        }
        if (*(s32*)(p + 0x48) != 0 && fn_80109A0C(*(s32*)(p + 0x48)) == 0 && TextureLoadQueue_Poll(kc) != 0) {
            *(s32*)(p + 0x44) = *(s32*)(p + 0x48);
            *(s32*)(p + 0x48) = 0;
            gRecipesBookTextureLoaded[0] = 1;
        }
    }
}

// 0x8011FF28
// Rebuilds the visible-row list of a UI page: rows (0x3C bytes at +0x1C, count at +0x9260) whose
// +0xC / +0x10 match the filters at +0xA650 / +0xA654 (3 and 5 mean "any") are collected into
// the pointer table at +0x9264 and their first word into the table at +0x9C54, then the sub-object
// at +0xA658 is told the page count (4 per page).
void RecipesBook_SetupRenderList(u8* arg0) {
    memset(arg0 + 0x9C54, 0, 0x9F0);
    *(s32*)(arg0 + 0xA644) = 0;
    u8* row = arg0 + 0x1C;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x9260); i++, row += 0x3C) {
        s32 f1 = *(s32*)(arg0 + 0xA650);
        if (*(s32*)(row + 0xC) != f1 && f1 != 3) continue;
        s32 f2 = *(s32*)(arg0 + 0xA654);
        if (*(s32*)(row + 0x10) != f2 && f2 != 5) continue;
        s32 n = *(s32*)(arg0 + 0xA644);
        ((u8**)(arg0 + 0x9264))[n] = row;
        ((s32*)(arg0 + 0x9C54))[*(s32*)(arg0 + 0xA644)] = *(s32*)row;
        *(s32*)(arg0 + 0xA644) = *(s32*)(arg0 + 0xA644) + 1;
    }
    s32 n = *(s32*)(arg0 + 0xA644);
    s32 pages = 0;
    if (n > 0) pages = (n + 3) / 4;
    fn_80116E54(arg0 + 0xA658, 3, pages);
    fn_80116EF0(arg0 + 0xA658, *(s32*)(arg0 + 0xA648));
}

// The recipes page object (the same one RecipesBook_GetBodyPartSlotName and its neighbours work on): +0x925C is the selected
// entry, +0x9264 the pointer table of entries (+0xA644 of them), +0x9C54 their part ids, +0xA648 the page
// (four entries per page), +0xA650 the science, +0xA688 a compared id.
// 0x80120054
// Start of the current page in the part-id table.
u8* RecipesBook_GetTextureList(u8* p) { return p + 0x9C54 + *(s32*)(p + 0xA648) * 16; }

// 0x80120084
// Minus three times the selected entry (the value is only ever used as an offset step).
u32 RecipesBook_RenderList_GetSelectedItem(u8* p) { return (u32)(*(s32*)(p + 0x925C) * -3); }

// 0x80120390
// Word +0x18 of the selected entry, 0 past the end.
s32 RecipesBook_GetSelectedPartId(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x18);
}

// 0x801203F0
// Whether word +0x34 of the selected entry is non-zero (no bounds check).
u32 LabBooks_HasSecondaryIngredient(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x34) != 0;
}

// 0x80120418
// Part id of the selected entry, 0 past the end.
s32 RecipesBook_GetImage(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(p + 0x9C54 + idx * 4);
}

// The next five read one word of the selected entry (+0x1C, +0x24, +0x28, +0x30, +0x14), 0 past the end.
// 0x80120444
s32 LabBooks_GetKeyIngredientImage(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x1C);
}

// 0x80120474
s32 LabBooks_GetKeyIngredientName(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x24);
}

// 0x801204A4
s32 LabBooks_GetSecondaryIngredientImage(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x28);
}

// 0x801204D4
s32 LabBooks_GetSecondaryIngredientName(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x30);
}

// 0x80120504
s32 RecipesBook_GetSelectedRecipeIndex(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx >= *(s32*)(p + 0xA644)) return 0;
    return *(s32*)(*(u8**)(p + 0x9264 + idx * 4) + 0x14);
}

// 0x8012078C
// Whether the entry count is above the first entry of the next page (a4 plus four per page).
u32 LabBooks_IsValidRecipeIndex(u8* p, s32 a4) { return *(s32*)(p + 0xA644) > a4 + *(s32*)(p + 0xA648) * 4; }

// 0x801207B8
u32 LabBooks_IsRecipePopupOn(u8* p, s32 a4) { return *(s32*)(p + 0xA688) == a4; }

// 0x8012096C
s32 LabBooks_GetCurrentScience(u8* p) { return *(s32*)(p + 0xA650); }

// 0x8012A748
u8* Game_GetWorld(u8* p) { return p + 0xD5F0; }

// 0x8012006C
u32 LabBooks_SetSelectedRecipeItem(u8* p, s32 a4) {
    u8* b = p + 0x10000;
    *(s32*)(b - 28068) = a4 + *(s32*)(b - 22968) * 4;
    return (u32)b;
}

// 0x801207D0
u32 LabBooks_SetRecipePopup(u8* p, s32 a4) {
    u8* b = p + 0x10000;
    *(s32*)(b - 22904) = a4;
    return (u32)b;
}

// 0x80120978
void LabBooks_SetSliderTopAndBottom(u8* p, u32 a4, u32 a5) { SliderReadTopAndBottom(p + 0x10000 - 0x59A8, a4, a5); }  // lint:ok SliderReadTopAndBottom is SliderReadTopAndBottom in the asm

// 0x80120984
u32 LabBooks_SetSliderImage(u8* p, s32 a4) {
    u8* b = p + 0x10000;
    *(s32*)(b - 22928) = a4;
    return (u32)b;
}

// 0x80120098
// Name of the current filter at +0xA654: entry of the table at data + 0xC80 (8 bytes each,
// text hash at +4), or string 0x43F when the filter is 5 ("all").
const char* RecipesBook_GetBodyPartSlotName(u8* arg0) {
    s32 f = *(s32*)(arg0 + 0xA654);
    if (f != 5) {
        u8* rec = *(u8**)(gGameDb->data + 0xC80) + f * 8;
        return TextLookup(TextIdFromHash(*(u32*)(rec + 0x4)));
    }
    StringTable* t = gStringTable;
    if (t->strings != NULL && t->count > 0x43F) return t->strings[0x43F];
    return gEmptyString;
}

// 0x801201B4
const char* RecipesBook_GetSelectedName(u8* p) {
    s32 idx = *(s32*)(p + 0x925C);
    if (idx < *(s32*)(p + 0xA644)) {
        u8* entry = (u8*)(uintptr_t)*(u32*)(p + 0x9264 + idx * 4);
        return (const char*)(uintptr_t)*(u32*)(entry + 0x8);
    }
    return TextStringFromId(TextIdFromHash(0x557));
}

// 0x8012029C
const char* LabBooks_GetRecipeNameByIndex(u8* p, s32 arg1) {
    s32 idx = arg1 + *(s32*)(p + 0xA648) * 4;
    if (idx >= 0 && idx < *(s32*)(p + 0xA644)) {
        u8* entry = (u8*)(uintptr_t)*(u32*)(p + 0x9264 + idx * 4);
        return (const char*)(uintptr_t)*(u32*)(entry + 0x8);
    }
    return TextStringFromId(TextIdFromHash(0x557));
}

// 0x80120534
// Steps the cursor at +0x4 / +0xA654 by arg1 through six states (3 is skipped, 5 maps to 1).
void LabBooks_IncrementRecipeBodyPart(u8* p, s32 arg1) {
    s32 r6 = *(s32*)(p + 0xA654) + arg1;
    s32 r5 = (arg1 < 0) ? -1 : 1;
    u32 ctr = (u32)(5 - r6) / 6u;
    if (r6 < 0) {
        do {
            r6 += 6;
        } while (--ctr != 0);
    }
    if (r6 >= 6) r6 %= 6;
    if (r6 == 3) r6 += r5;
    *(s32*)(p + 0xA654) = r6;
    *(s32*)(p + 0xA648) = 0;
    *(s32*)(p + 0x4) = r6;
    if (r6 == 5) {
        *(s32*)(p + 0x4) = 1;
        return;
    }
    if (r6 < 3) {
        *(s32*)(p + 0x4) = r6 + 2;
        return;
    }
    *(s32*)(p + 0x4) = r6 + 1;
}

// 0x801205EC
// Clamps the sub-step counter at +0xA648 (ceil(count / 4) blocks, advanced by 3 * arg1) and then
// tail-calls fn_80116EF0 with the new counter.
void LabBooks_IncrementRecipeRow(u8* p, s32 arg1) {
    s32 blocks = (*(s32*)(p + 0xA644) + 3) >> 2;   // ceil(n / 4)
    if (blocks <= 0) return;
    s32 r5 = *(s32*)(p + 0xA648) + arg1 * 3;
    if (blocks > r5) {
        if (r5 < 0) r5 = 0;
        *(s32*)(p + 0xA648) = r5;
    }
    fn_80116EF0(p + 0xA658, *(s32*)(p + 0xA648));
}

// 0x801206A0
// Whether any part of the given kind (table at gGameDb->data + 0x6C18, 0x9C entries of 0x24 bytes,
// kind at +0xC) has a seen tier in the save block.
s32 LabBooks_HasValidRecipeOfKind(u8* unusedR3, s32 kind) {
    u8* table = (u8*)(uintptr_t)*(u32*)(gGameDb->data + 0x6C18);
    for (s32 part = 0; part < 0x9C; part++) {
        u8* entry = table + part * 0x24;
        if (*(s32*)(entry + 0xC) != kind) continue;
        for (s32 tier = 0; tier < 4; tier++) {
            if (SavePartTierSeen(gSaveSystem, (u32)part, tier) != 0) return 1;
        }
    }
    return 0;
}

// 0x801207DC
// Selects entry a1 of the table at data + 0x3E60 (12 bytes each): stores it at +0xA64C and its
// word +8 at +0xA650, then finds the row of the table at data + 0x6C18 (0x24 bytes, 156 rows)
// whose +0xC equals a1 and stores that part's slot at +0xA654.
void LabBooks_SelectRecipe(u8* arg0, s32 a1) {
    *(s32*)(arg0 + 0xA64C) = a1;
    *(s32*)(arg0 + 0xA650) = *(s32*)(*(u8**)(gGameDb->data + 0x3E60) + a1 * 0xC + 0x8);
    for (s32 i = 0; i < 0x9C; i++) {
        u8* row = *(u8**)(gGameDb->data + 0x6C18) + i * 0x24;
        if (*(s32*)(row + 0xC) == a1) {
            PartDef def;
            PartDbGetDef(&def, gGameDb, *(s32*)(row + 0x20));
            *(s32*)(arg0 + 0xA654) = def.slot;
        }
    }
}

// 0x80120990
// Index of the first entry in the 0x18-byte table at db+0x5328 whose word +0xC == a, word +0x8 == b
// and signed byte +0x13 == c. Returns -1 when none matches.
s32 PartsBook_FindRecordIndex(s32 a, s32 b, s32 c) {
    s32 count = *(s32*)(gGameDb->data + 0x532C);
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(gGameDb->data + 0x5328) + i * 0x18;
        if (*(s32*)(e + 0xC) == a && *(s32*)(e + 0x8) == b && *(s8*)(e + 0x13) == c) {
            return i;
        }
    }
    return -1;
}

// 0x801E6040
// Packed size (+0x10) of section `key` of the named file: the same lookup as SirLoader_GetFileSize.
// 0 when the file has no such section or the section is not packed.
s32 SirLoader_GetPackedFileSize(u8* arg0, u8* name, s32 key) {
    u8 buf[0x38];
    u8* tbl;
    u8* base;
    u32 h;
    s32 i;
    s32 n;
    s32 j;
    u8* ent = NULL;

    tbl = *(u8**)(arg0 + 0x7B4);
    memset(buf, 0, 0x38);
    i = 0;
    while (*name != 0 && i < 0x38) {
        buf[i] = *name;
        i += 1;
        name += 1;
    }
    buf[0x37] = 0;
    h = Crc32CaseFolded((const char*)buf);

    n = *(s32*)(tbl + 0x4);
    base = *(u8**)(tbl + 0x0);
    for (j = 0; j < n; j++) {
        u8* e = base + j * 0x18;
        if (*(u32*)(e + 0x0) == (u32)key && *(u32*)(e + 0xC) == h) {
            ent = e;
            break;
        }
    }
    if (ent == NULL) {
        return 0;
    }
    return *(s32*)(ent + 0x10);
}

// 0x801E6138
// Starts loading the named entry into dst. If an earlier request with the same name and flags is
// pending it is resumed (SirLoader_BeginLoad); otherwise the name is hashed and looked up in the file
// table and the load starts (SirLoader_AllocRequest).
void* SirLoad(void* loader_, const char* path, void* dst, u32 size, s32 flags) {
    u8* loader = (u8*)loader_;
    s32 sp10 = 0;
    if (*(u8*)loader != 0) {
        for (s32 i = 0; i < 8; i++) {
            if (*(s32*)(loader + 0x46C + i * 4) != 0 && (u32)flags == *(u32*)(loader + 0x42C + i * 4) &&
                strcmp((const char*)(loader + 0x22C + i * 0x40), path) == 0) {
                void* r = (void*)(uintptr_t)SirLoader_BeginLoad(loader, (const char*)(loader + 0x2C + i * 0x40), (s32)(uintptr_t)dst, size, flags,
                                      *(s32*)(loader + 0x44C + i * 4));  // lint:ok 32-bit handle
                *(s32*)(loader + 0x46C + i * 4) = 0;
                return r;
            }
        }
    } else {
        for (s32 i = 0; i < 8; i++) *(s32*)(loader + 0x46C + i * 4) = 0;
    }

    u8* tbl = *(u8**)(loader + 0x7B4);
    char name[0x38];
    memset(name, 0, sizeof(name));
    u32 n = 0;
    while (*path != 0 && n < 0x38) {
        name[n] = *path;
        n++;
        path++;
    }
    name[0x37] = 0;
    u32 hash = Crc32CaseFolded(name);

    u8* ent = NULL;
    u32 count = *(u32*)(tbl + 0x4);
    for (u32 i = 0; i < count; i++) {
        u8* e = *(u8**)(tbl + 0x0) + i * 0x18;
        if ((u32)flags == *(u32*)(e + 0x0) && hash == *(u32*)(e + 0xC)) {
            u32 cnt2 = *(u32*)(tbl + 0x10);
            sp10 = (s32)(cnt2 + 1);
            for (u32 j = 0; j < cnt2; j++) {
                if (hash == *(u32*)(*(u8**)(tbl + 0xC) + j * 0x40)) {
                    sp10 = (s32)j;
                    break;
                }
            }
            ent = e;
            break;
        }
    }
    // PC port: there is no way on from a missing entry; say which one before the crash that follows.
    if (ent == NULL) { fprintf(stderr, "[port] SirLoad: no entry '%s' hash %08x\n", name, (u32)flags); fflush(stderr); }
    s32 compressed = (*(s32*)(ent + 0x10) != 0) ? 1 : 0;
    return (void*)(uintptr_t)SirLoader_AllocRequest(loader, *(void**)(*(u8**)(loader + 0x7A8) + sp10 * 4), dst, *(u32*)(ent + 0x8),
                       *(u32*)(ent + 0x4) >> 11, compressed, *(s32*)(ent + 0x10), *(s32*)(ent + 0x14), flags);
}

// 0x801E6374
// Queues an async sir load in the first free of the 8 request slots of the loader pool (+0x46C is
// the per-slot size, 0 = free): stores the two names (0x40-byte slots at +0x2C / +0x22C), hash/flags
// (+0x42C), dst (+0x44C) and size, hashes the name, finds its table entry and starts the load with
// SirLoader_AllocRequest, keeping the returned handle in the table at +0x48C. Returns the handle, or
// gSirInvalidHandle (invalid) when all slots are busy.
s32 SirLoader_QueueAsyncLoad(u8* pool, u8* name, u8* name2, u32 dst, u32 size, s32 hash) {
    s32 slot = 0;
    for (s32 n = 0; n < 8; n++) {
        if (*(s32*)(pool + 0x46c + n * 4) == 0) {
            u32 nameOff = (u32)slot << 6;
            strcpy((char*)(pool + nameOff + 0x2c), (const char*)name);
            strcpy((char*)(pool + nameOff + 0x22c), (const char*)name2);
            u32 off4 = (u32)slot * 4;
            *(s32*)(pool + off4 + 0x42c) = hash;
            *(u32*)(pool + off4 + 0x44c) = dst;
            *(u32*)(pool + off4 + 0x46c) = size;
            u8* tbl = *(u8**)(pool + 0x7b4);
            char buf[0x38];
            memset(buf, 0, sizeof(buf));
            u32 k = 0;
            u8* src = pool + nameOff + 0x2c;
            while ((s8)*src != 0 && k < 0x38) {
                buf[k] = (char)*src;
                src++;
                k++;
            }
            buf[0x37] = 0;
            u32 h = Crc32CaseFolded(buf);
            s32 tblIdx = 0;
            u8* ent = NULL;
            u32 count = *(u32*)(tbl + 4);
            for (u32 i = 0; i < count; i++) {
                u8* e = *(u8**)tbl + i * 0x18;
                if ((u32)hash == *(u32*)e && h == *(u32*)(e + 0xc)) {
                    u32 cnt2 = *(u32*)(tbl + 0x10);
                    tblIdx = (s32)(cnt2 + 1);
                    for (u32 j = 0; j < cnt2; j++) {
                        if (h == *(u32*)(*(u8**)(tbl + 0xc) + j * 0x40)) {
                            tblIdx = (s32)j;
                            break;
                        }
                    }
                    ent = e;
                    break;
                }
            }
            s32 csize = *(s32*)(ent + 0x10);
            if (csize == 0) csize = *(s32*)(ent + 0x8);
            void* handle = (void*)(uintptr_t)SirLoader_AllocRequest(pool, *(void**)(*(u8**)(pool + 0x7a8) + tblIdx * 4), (void*)(uintptr_t)dst,
                                       (u32)csize, *(u32*)(ent + 4) >> 11, 0, 0, 0, hash);
            *(u32*)(*(u8**)(pool + 0x48c) + off4) = (u32)(uintptr_t)handle;  // lint:ok 4-byte handle slot
            return *(s32*)(*(u8**)(pool + 0x48c) + off4);
        }
        slot++;
    }
    return (s32)gSirInvalidHandle;
}

// Finds a table entry (in obj+0x7B4: entries of 0x18 bytes) whose key is `key` and whose hash
// (+0xC) equals the hash of `name`, allocates a handle from the gSirLoader slots (0x88 bytes each),
// fills it from the entry (state 1, or state 2 with the two callbacks SirZlib_Alloc/SirZlib_Free when
// the entry has a +0x10 value) and returns the handle (gSirInvalidHandle if no slot was free).
// As in the original, an entry that is not found is dereferenced (never happens in practice).
// 0x801E65B8
u32 SirLoader_BeginLoad(u8* obj, const char* name, s32 user, s32 unused, s32 key, s32 val) {
    u8* tbl = *(u8**)(obj + 0x7B4);
    char buf[0x38];
    memset(buf, 0, sizeof(buf));
    u32 i = 0;
    while (*name != 0 && i < 0x38) {
        buf[i] = *name;
        i++;
        name++;
    }
    buf[0x37] = 0;
    u32 hash = Crc32CaseFolded(buf);

    u8* ent = NULL;
    s32 idx = 0;
    u32 count = *(u32*)(tbl + 4);
    for (u32 k = 0; k < count; k++) {
        u8* e = *(u8**)tbl + k * 0x18;
        if ((u32)key == *(u32*)e && hash == *(u32*)(e + 0xC)) {
            u32 n2 = *(u32*)(tbl + 0x10);
            idx = (s32)(n2 + 1);
            for (u32 j = 0; j < n2; j++) {
                if (hash == *(u32*)(*(u8**)(tbl + 0xC) + j * 0x40)) {
                    idx = (s32)j;
                    break;
                }
            }
            ent = *(u8**)tbl + k * 0x18;
            break;
        }
    }

    // Inlined pool allocation from the ring in gSirLoader (head +0x10, tail +0x14, capacity +0x18,
    // slots +0x1C, generation counter +0x28).
    u8* slot;
    s32 cap = *(s32*)(gSirLoader + 0x18);
    if (*(s32*)(gSirLoader + 0x10) == (*(s32*)(gSirLoader + 0x14) + 1) % cap) {
        slot = NULL;
    } else {
        s32 head = *(s32*)(gSirLoader + 0x10) - 1;
        if (head < 0) {
            head = cap - 1;
        }
        *(s32*)(gSirLoader + 0x10) = head;
        if (*(s32*)(gSirLoader + 0x14) < 0) {
            *(s32*)(gSirLoader + 0x14) = head;
            *(s32*)(gSirLoader + 0x8) = 0;
        }
        s32 h2 = *(s32*)(gSirLoader + 0x10);
        s32 h3 = h2;
        s32 inRange;
        if (h2 < 0 || h2 >= *(s32*)(gSirLoader + 0x18)) {
            inRange = 0;
        } else {
            s32 tail = *(s32*)(gSirLoader + 0x14);
            if (tail < h2) {
                if (!(h2 > tail)) {
                    h3 = h2 + *(s32*)(gSirLoader + 0x18);
                }
                tail += *(s32*)(gSirLoader + 0x18);
            }
            inRange = 0;
            if (!(h2 > h3) && !(h3 > tail)) {
                inRange = 1;
            }
        }
        if (inRange) {
            slot = *(u8**)(gSirLoader + 0x1C) + h2 * 0x88;
        } else {
            slot = NULL;
        }
    }
    u32 handle = gSirInvalidHandle;
    if (slot != NULL) {
        *(s32*)(slot + 0x4) = 1;
        *(s32*)(slot + 0x70) = 0;
        *(s32*)(slot + 0x8) = 0;
        *(u32*)(slot + 0x74) = *(u32*)(gSirLoader + 0x28);
        *(u32*)(gSirLoader + 0x28) = *(u32*)(gSirLoader + 0x28) + 1;
        *(s32*)(slot + 0x84) = 0;
        if (*(u32*)(gSirLoader + 0x28) >= 0x1FFFFFFu) {
            *(u32*)(gSirLoader + 0x28) = 0;
        }
        handle = (*(u32*)(slot + 0x74) << 7) | (u32)((s32)(slot - *(u8**)(gSirLoader + 0x1C)) / 0x88);
    }

    // Handle -> record in the owner's table (obj+4), checking the generation.
    u8* rec;
    if (handle == 0xFFFFFFFFu) {
        rec = NULL;
    } else {
        rec = *(u8**)(obj + 0x4) + (handle & 0x7F) * 0x88;
        if ((handle >> 7) != *(u32*)(rec + 0x74)) {
            rec = NULL;
        }
    }
    *(s32*)(rec + 0x54) = *(s32*)(*(u8**)(obj + 0x7A8) + idx * 4);
    *(s32*)(rec + 0x58) = key;
    *(s32*)(rec + 0x5C) = user;
    *(s32*)(rec + 0x60) = *(s32*)(ent + 0x8);
    if (*(s32*)(ent + 0x10) == 0) {
        *(s32*)(rec + 0x0) = 1;
        *(s32*)(rec + 0xC) = val;
        return handle;
    }
    *(s32*)(rec + 0x0) = 2;
    *(s32*)(rec + 0x44) = *(s32*)(ent + 0x10);
    *(s32*)(rec + 0xC) = val;
    *(s32*)(rec + 0x10) = *(s32*)(ent + 0x10);
    *(s32*)(rec + 0x14) = 0;
    *(s32*)(rec + 0x18) = user;
    *(s32*)(rec + 0x1C) = *(s32*)(ent + 0x8);
    *(s32*)(rec + 0x20) = 0;
    *(void**)(rec + 0x2C) = (void*)SirZlib_Alloc;
    *(void**)(rec + 0x30) = (void*)SirZlib_Free;
    *(s32*)(rec + 0x48) = *(s32*)(ent + 0x14);
    return handle;
}

// 0x801E6934
// Takes a free slot from the 0x88-byte id pool (gSirLoader), returns its handle
// ((generation << 7) | index) and fills it with a load request: source a, destination dst,
// sizes b/c, completion callbacks SirZlib_Alloc/SirZlib_Free and, unless d is 0, e as the
// immediate size, else starts the read (AsyncFile_QueueRead).
u32 SirLoader_AllocRequest(u8* loader, void* a, void* dst, u32 b, u32 c, s32 d, s32 e, s32 f, s32 flags) {
    u8* slot;
    s32 cap = *(s32*)(gSirLoader + 0x18);
    s32 head = *(s32*)(gSirLoader + 0x10);
    if (head == (*(s32*)(gSirLoader + 0x14) + 1) % cap) {
        slot = NULL;
    } else {
        s32 nh = head - 1;
        if (nh < 0) nh = cap - 1;
        *(s32*)(gSirLoader + 0x10) = nh;
        if (*(s32*)(gSirLoader + 0x14) < 0) {
            *(s32*)(gSirLoader + 0x14) = nh;
            *(s32*)(gSirLoader + 0x8) = 0;
        }
        s32 lo = *(s32*)(gSirLoader + 0x10);
        s32 lo2 = lo;
        s32 ok;
        if (lo < 0 || lo >= *(s32*)(gSirLoader + 0x18)) {
            ok = 0;
        } else {
            s32 tail = *(s32*)(gSirLoader + 0x14);
            if (tail < lo) {
                if (lo <= tail) lo2 = lo + *(s32*)(gSirLoader + 0x18);
                tail += *(s32*)(gSirLoader + 0x18);
            }
            ok = 0;
            if (lo <= lo2 && lo2 <= tail) ok = 1;
        }
        slot = ok ? *(u8**)(gSirLoader + 0x1C) + lo * 0x88 : NULL;
    }
    u32 handle = gSirInvalidHandle;
    if (slot != NULL) {
        *(s32*)(slot + 0x4) = 1;
        *(s32*)(slot + 0x70) = 0;
        *(s32*)(slot + 0x8) = 0;
        *(u32*)(slot + 0x74) = *(u32*)(gSirLoader + 0x28);
        *(u32*)(gSirLoader + 0x28) = *(u32*)(gSirLoader + 0x28) + 1;
        *(s32*)(slot + 0x84) = 0;
        if (*(u32*)(gSirLoader + 0x28) >= 0x01FFFFFFu) *(u32*)(gSirLoader + 0x28) = 0;
        handle = (*(u32*)(slot + 0x74) << 7) | (u32)((s32)(slot - *(u8**)(gSirLoader + 0x1C)) / 0x88);
    }
    u8* p;
    if (handle == 0xFFFFFFFFu) {
        p = NULL;
    } else {
        p = *(u8**)(loader + 4) + (handle & 0x7F) * 0x88;
        if ((handle >> 7) != *(u32*)(p + 0x74)) p = NULL;
    }
    if (d == 0) e = 0;
    if (p != NULL) {
        *(s32*)(p + 0x58) = flags;
        *(s32*)(p + 0x0) = 0;
        *(void**)(p + 0x5C) = dst;
        *(u32*)(p + 0x60) = b;
        *(u32*)(p + 0x64) = b;
        *(void**)(p + 0x54) = a;
        *(u32*)(p + 0x80) = *(u32*)(loader + 0x24);
        *(u32*)(p + 0x68) = c;
        *(void**)(p + 0x18) = dst;
        *(s32*)(p + 0x10) = 0;
        *(s32*)(p + 0x1C) = 0;
        *(s32*)(p + 0x20) = 0;
        *(s32*)(p + 0x14) = 0;
        *(void**)(p + 0x2C) = (void*)SirZlib_Alloc;
        *(void**)(p + 0x30) = (void*)SirZlib_Free;
        *(s32*)(p + 0x44) = e;
        *(s32*)(p + 0x48) = f;
        *(s32*)(p + 0x4C) = 0;
        *(s32*)(p + 0x78) = 0;
        if (e == 0) {
            *(s32*)(p + 0x50) = AsyncFile_QueueRead(gAsyncFileQueue, a, dst, (*(u32*)(p + 0x60) + 0x1F) & 0xFFFFFFE0u,
                                            *(s32*)(p + 0x68));
        } else {
            *(u32*)(p + 0x7C) = *(u32*)(loader + 0x20);
            *(s32*)(p + 0x60) = e;
            *(s32*)(p + 0x78) = 0;
        }
    }
    return handle;
}
}

// 0x802186D0
extern "C" void fn_802186D0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x54) = a4;
}

// 0x802188A8
// Stores a4 at +0x48 and -1 at +0x4C.
extern "C" void LabSetExperimentIngredient(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x48) = a4;
    *(s32*)(a3 + 0x4C) = -1;
}

// 0x802188B8
// Stores a4 at +0x4C and -1 at +0x48 and +0x60.
extern "C" void LabSetChallenge(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x4C) = a4;
    *(s32*)(a3 + 0x48) = -1;
    *(s32*)(a3 + 0x60) = -1;
}

// 0x8022DE78
// Clears the word at +0x9D0.
extern "C" void SaveResetExperimentWinStreak(u8* a3) {
    *(s32*)(a3 + 0x9D0) = 0;
}

typedef u8* (*QueryFn)(u8* obj, u32 hash);

extern "C" {
void LabBooks_IncrementRecipeBodyPart(u8* obj, s32 idx);                                // 0x80120534
}

extern u8   gSirZlibHeapNext[];

extern u8   gSirZlibAllocCount[];

extern f32  lbl_805FE0B4;

// Section lookup shared by the QuestLog_* and Recipes_* callbacks:
// gLabBooksSections -> table pointer -> +8 sub-object -> vfunc 0x28(hash). NULL when a step is missing.
static u8* SectionQuery(u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    u8* obj = top ? *(u8**)(top + 0x8) : NULL;
    if (obj == NULL) {
        return NULL;
    }
    return (*(QueryFn*)(*(u8**)obj + 0x28))(obj, hash);
}

extern "C" {
// String for a text hash (or the "Not found" marker strings): the high bit of the id selects the
// second string table.
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        if ((*(StringTable**)&gStringTable2)->strings != NULL && ((u32)id & 0x7FFFFFFFu) < (*(StringTable**)&gStringTable2)->count) {
            return (*(StringTable**)&gStringTable2)->strings[(u32)id & 0x7FFFFFFFu];
        }
        return gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) {
        return gStringTable->strings[id];
    }
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}

// String 0x43F of the main string table, or empty.
static const char* TextOther(void) {
    if (gStringTable->strings != NULL && gStringTable->count > 0x43F) {
        return gStringTable->strings[0x43F];
    }
    return gEmptyString;
}
}

// 0x8008CAFC
extern "C" void BrazierBowl_OnSymbolsScored(u8* a3, s32 a4) {
    *(u32*)(a3 + 612) = a4;
    EventSend(gEventMgr, a3, (void*)0, 0xE3AB4F6A, 0, 0, 1, 0);
}

// 0x800AFBCC
extern "C" s32 GrowJuiceWeapon_PlayEmptySound(void) {
    return PlaySound(0x4486FB2F, 0, 0, 0, 0, 1);
}

// 0x800B154C
extern "C" void GrowJuiceHeart_Init(u8* a3, s32 a4) {
    f32 v = lbl_805FE0B4;
    *(s32*)(a3 + 0x264) = a4;
    *(f32*)(a3 + 0x268) = v;
    *(s32*)(a3 + 0x26C) = 0;
}

extern "C" {
// 0x80114D0C
void Recipes_IncrementBodyPart(s32 a0) {
    u8* sub = SectionQuery(kHashRecipes);
    if (sub != NULL) {
        LabBooks_IncrementRecipeBodyPart(sub, a0);
    }
}
}

// Sets the cursor (+0x20) when it is not past the limit (+0x1C), then redraws.
// 0x80116EF0
extern "C" void fn_80116EF0(u8* a3, s32 a4) {
    if (a4 > *(s32*)(a3 + 0x1C)) return;
    *(s32*)(a3 + 0x20) = a4;
    fn_80116F08(a3);
}

// 1 when the save block exists and the count at +0x10E8 is positive.
// 0x80117948
extern "C" s32 CreaturesBook_MonstersInInventory(void) {
    u8* p = gSaveSystem;
    if (p == 0) return 0;
    if (*(s32*)(p + 0x10E8) <= 0) return 0;
    return 1;
}

// 0x80118BD4
extern "C" u32 IngredientsBook_IsTextureAsyncLoaded(void) { return lbl_805FB260[0]; }

// 0x8011AEE0
extern "C" u32 PartsBook_IsTextureAsyncLoaded(void) { return gPartsBookTextureLoaded[0]; }

extern "C" {
// 0x8011BB28
// Name text of the current category (+0x2CB0) from the table at data+0xC80 (8-byte rows, hash
// at +4); category 5 returns string 0x43F of the main table instead.
const char* PartsBook_GetBodyPartSlotName(u8* self) {
    s32 cat = *(s32*)(self + 0x2CB0);
    if (cat != 5) {
        u8* row = *(u8**)(gGameDb->data + 0xC80) + cat * 8;
        return TextFromHash(*(u32*)(row + 4));
    }
    return TextOther();
}
}

// 1 when the word at +0x2CA8 is above (signed) a4 plus four times the word at +0x25A0.
// 0x8011C1D0
extern "C" u32 PartsBook_IsValidPart(u8* a3, s32 a4) {
    s32 cell = *(s32*)(a3 + 0x2CA8);
    s32 limit = a4 + *(s32*)(a3 + 0x25A0) * 4;
    return cell > limit;
}

// Step the selection in the list at +0x12EC by a4 * 3 entries when it stays inside the list, then refresh.
// 0x8011CDD4
extern "C" void BadgesBook_IncRow(u8* a3, s32 a4) {
    s32 n = *(s32*)(a3 + 0x12EC) + a4 * 3;
    if (n < 0) return;
    if (n >= *(s32*)(a3 + 0x1084)) return;
    *(s32*)(a3 + 0x12EC) = n;
    fn_80116EF0(a3 + 0x1318, n);
}

// The next two set the page (+0x20) to 0 or 1 and put the cursor at that page times 10.
// 0x8011D6F4
extern "C" void StatisticsBook_ExperimentPageUp(u8* a3) {
    *(s32*)(a3 + 0x20) = 0;
    fn_80116EF0(a3 + 0x24, 0 * 10);
}

// 0x8011D708
extern "C" void StatisticsBook_ExperimentPageDown(u8* a3) {
    *(s32*)(a3 + 0x20) = 1;
    fn_80116EF0(a3 + 0x24, 1 * 10);
}

// 0x80120A84
extern "C" u32 RecipesBook_IsTextureAsyncLoaded(void) { return gRecipesBookTextureLoaded[0]; }

// Returns the old value of the counter and decrements it; the other cell is cleared.
// 0x801E65A0
extern "C" s32 SirZlib_Free(void) {
    s32 old = *(s32*)gSirZlibAllocCount;
    *(s32*)gSirZlibHeapNext = 0;
    *(s32*)gSirZlibAllocCount = old - 1;
    return old;
}

// Record addresses: base plus index times the record size, plus a header.
// 0x80218B8C
extern "C" u8* LabGetRewardEntry(u8* a3, s32 a4) { return a3 + a4 * 12 + 12; }

// 0x802280B0
extern "C" s32 SaveGetChallengeWins(u8* a3, s32 a4) {
    if (a4 == -1) return 0;
    return *(s32*)(a3 + a4 * 4 + 0x958);
}

// 0x8022D93C
extern "C" s32 SaveGetChallengeBestScore(u8* a3, s32 a4) { return *(s32*)(a3 + a4 * 4 + 0x980); }

extern "C" void SliderReadTopAndBottom(u8*, u32, u32);

// 0x80091EE8
extern "C" void fn_80091EE8(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    EventSend(gEventMgr, *(void**)a3, 0, 0x31F1D9BFu, 0, 0, 1, 0);
}

// 0x80093BF0
extern "C" void RobotEvolutionSmasher_Start(u8* a3) {
    a3[0x1E] = 1;
    EventSend(gEventMgr, *(void**)(a3 + 4), 0, 0xD7A63AA2u, 0, 0, 1, 0);
}

// 0x800980C8
extern "C" void ReactorLeak_SetLeakEffect(u8* a3, s32 a4) {
    u8* o = *(u8**)(a3 + 0x264);
    s32 v = *(s32*)(a3 + 0x268);
    if (a4 == 0) {
        AttachedEffects_ReleaseRecord(o + 0x94, v);
        return;
    }
    AttachedEffects_Start(o + 0x94, v, 0xC32268C3u);
}

// 0x801195F0
extern "C" void IngredientsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x14AC, a4, a5); }  // lint:ok SliderReadTopAndBottom is SliderReadTopAndBottom in the asm

// 0x80119AE0
extern "C" void IngredientSelection_ClearPicks(void) {
    *(s32*)(gIngredientPickFirst + 4) = -1;
    *(s32*)(gIngredientPickSecond + 4) = -1;
    IngredientSelection_Refresh();
}

// 0x8011BA6C
extern "C" void PartsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x2CB4, a4, a5); }  // lint:ok SliderReadTopAndBottom is SliderReadTopAndBottom in the asm

// 0x8011E9A8
extern "C" void StatisticsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x24, a4, a5); }  // lint:ok SliderReadTopAndBottom is SliderReadTopAndBottom in the asm

// 0x80218AF4
extern "C" void LabOnPartReward(u8* a3, s32 a4) { *(s32*)(a3 + 0x3C) = a4; }

// 0x80218B9C
extern "C" void LabOnMSPReward(u8* a3, s32 a4) { *(s32*)(a3 + 0x44) = a4; }

// 0x80218BA4
extern "C" void LabOnDiscoveryReward(u8* a3, s32 a4, s32 a5) {
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = a5;
}

extern "C" {
BOOL   EntryAllowedAtRank(u8* e);                                     // rank gate for a lab entry

extern s32 gIngredientExperimentGrade;

extern s32 gIngredientKeyIcon;

extern s32 gIngredientSecondaryIcon;

extern void* gIngredientPartIcon;

typedef void (*VCamFn213)(u8* self);

typedef void (*VMtxFn213)(u8* self, f32* out);

typedef void* (*VObjFn213)(u8* self);

u32 WasButtonPressed(u32 button);

u32 WasEntityDrawnLastFrame(void* e);

void* World_FindEntityType16(void);

u8* fn_800E5684(u8* p);

u8* World_FindObjectKind15(u32 a0);

void View_ProjectPointRatios(f32* out, void* view, void* pos);

void UIEngine_GetCursorPosImpl(f32* out, void* sets);

f32  PortPointer3DScaleFor(const void* view);   // PC port (port_gfx_d3d11.cpp)
f32  PortPick3DWidthScale(const void* view);

extern "C" int PortModRoomsTick(void);           // PC port: mod hotspots (port_modrooms.cpp)

extern "C" int PortModRoomsHideEntities(void);

extern "C" int PortModRoomsPick(void* view, const f32* center, const f32* dir, f32 entityDist);

void Entity_GetOrientationAxes(void* cam, f32* a, f32* b, f32* c);

void* fn_801DA758(void* v);

void WorldSendEvent(void* world, s32 id, int a, int b, int c);  // 0x800D87EC

void CameraSetMatrix(void* camera, const f32 mtx[3][4]);  // 0x801D6814

void UIView_BeginFrame(u8* p);

extern u8 gGame[];

extern f32 lbl_805FEE98;  // 0.0f

extern f32 lbl_805FEE9C;  // 0.5f

extern f32 lbl_805FEEA0;  // 1.0f

extern u8 gCamera[];

extern void* gCurrentCamera;

extern u8 gSpecialCameraSlerping;

static const u32 kHashMechanist213 = 0xA2C2A850u;  // "mechanist"

void    CreaturesBook_Select(u8* p, s32 idx);                                              // 0x80117320
}

typedef u8* (*VcallObjHash)(u8*, u32);

// Hash of "creatures" (lab books section object vfunc 0x28 argument).
static const u32 kHashCreatures = 0xE5368B8Bu;

extern "C" {
extern u8 lbl_803C68B0[];                    // 0x803C68B0

extern u8 lbl_803C6900[];                    // 0x803C6900

extern u8 lbl_803C6970[];                    // 0x803C6970

extern u8 lbl_803C69E8[];                    // 0x803C69E8

extern u8 lbl_803C6A38[];                    // 0x803C6A38

extern u8 lbl_803C6AA0[];                    // 0x803C6AA0

extern u8 lbl_803C6B30[];                    // 0x803C6B30

extern u8 lbl_803C6BF0[];                    // 0x803C6BF0

extern u8 lbl_803C6C78[];                    // 0x803C6C78

extern u8 lbl_803C6D18[];                    // 0x803C6D18

extern u8 lbl_803C6D98[];                    // 0x803C6D98

extern u8 lbl_803C6F10[];                    // 0x803C6F10

extern u8 lbl_803C6F40[];                    // 0x803C6F40

BOOL  PartAllowedAtRank(void* coll, s32 defIndex, s32 tier);     // 0x802191CC
}

extern f32 lbl_805FC8B0;

extern "C" void IngredientSelection_SetErrorTransition(void);

extern "C" void IngredientSelection_ClearErrorTransition(void);

extern "C" u32 IngredientSelection_IsErrorTransition(void);

// 0x8001F5CC
f32 Troublescope_GetCurrentAttack(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateAttack(t);
}

// 0x8001F5F0
f32 Troublescope_GetCurrentDefense(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateDefence(t);
}

// 0x8001F614
f32 Troublescope_GetCurrentEnergy(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateEnergy(t);
}

// 0x8001F638
f32 Troublescope_GetCurrentHP(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateHealth(t);
}

// 0x8001F65C
f32 Troublescope_GetCurrentMadness(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateMadness(t);
}

// 0x8001F680
f32 Troublescope_GetMaxMadness(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    if (*(u8**)(gTroublescopeState + 4) == 0) return lbl_805FC8B0;
    return PlayerRankFraction();
}

// 0x8001F794
s32 Troublescope_MonstersInInventory(void) {
    if (gSaveSystem == 0) return 0;
    return *(s32*)(gSaveSystem + 0x10E8) > 0;
}

// Troublescope.
// 0x8001F80C
s32 Troublescope_GetCreatureLoaded(void) {
    if (gTroublescopeState == 0) return 0;
    return *(s32*)(gTroublescopeState + 0x1C);
}

// 0x8001F828
BOOL Troublescope_SetCurrentMonster(void) {
    u8* t = gTroublescopeState;
    if (t == 0) return 0;
    u8* inv = gSaveSystem;
    u8* e = inv + *(s32*)(t + 0x10) * 4;
    *(s32*)(inv + 0x114) = *(s32*)(e + 0xA30);
    return (BOOL)(s32)e;
}

// 0x8001F850
BOOL Troublescope_GetInventoryPosString(void) {
    if (gTroublescopeState == 0) return 0;
    return (BOOL)(s32)(gTroublescopeState + 0x34);
}

// 0x8001FB78
s32 Troublescope_GetPartID(void) { return gTroublescopePartDef; }

// 0x8001FB80
s32 Troublescope_GetPartInventoryPos(void) { return gTroublescopeSlot; }

// 0x8001FC7C
u32 Troublescope_IsMonsterLoaded(void) { return *(s32*)(gTroublescopeState + 0x1C); }

// Thin wrappers.
// 0x800237F0
extern "C" u8* DiggingOutputTest(void) { return fn_80021750(); }

extern "C" {
// 0x800701A4
// Returns the HUD config block for the current lab state (gLab+0x48, -1..11), or NULL.
void* Lab_GetHudConfig(void) {
    switch (*(s32*)((u8*)gLab + 0x48)) {
    case -1: return lbl_803C6F40;
    case 0:  return lbl_803C6970;
    case 1:  return lbl_803C6BF0;
    case 2:  return lbl_803C6AA0;
    case 3:  return lbl_803C6A38;
    case 4:  return lbl_803C6900;
    case 5:  return lbl_803C68B0;
    case 6:  return lbl_803C6B30;
    case 7:  return lbl_803C69E8;
    case 8:  return lbl_803C6F10;
    case 9:  return lbl_803C6D18;
    case 10: return lbl_803C6D98;
    case 11: return lbl_803C6C78;
    }
    return NULL;
}
}

// 0x801124D0
void IngredientSelectionSetErrorTransition(void) {  // lint:ok the callee is IngredientSelection_SetErrorTransition in the asm
    IngredientSelection_SetErrorTransition();
}

// 0x801124D4
void IngredientSelectionClearErrorTransition(void) {  // lint:ok the callee is IngredientSelection_ClearErrorTransition in the asm
    IngredientSelection_ClearErrorTransition();
}

// 0x801124E0
s32 IngredientSelectionIsErrorTransition(void) {  // lint:ok the callee is IngredientSelection_IsErrorTransition in the asm
    return IngredientSelection_IsErrorTransition();
}

extern "C" {
// 0x801132BC
// Looks up the creatures page object in the lab books section table, calls its vfunc 0x28
// with the creatures hash, and forwards arg0 to CreaturesBook_Select when a page is found.
// Returns 0 (the asm leaves r3 as whatever CreaturesBook_Select left, which callers never read).
s32 LabBooks_SelectCreature(s32 arg0) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    u8* o = (top != 0) ? *(u8**)(top + 4) : 0;
    if (o != 0) {
        VcallObjHash fn = *(VcallObjHash*)(*(u8**)o + 0x28);
        o = fn(o, kHashCreatures);
    }
    if (o != 0) {
        CreaturesBook_Select(o, arg0);
    }
    return 0;
}

// 0x80119C6C
// Refreshes the lab menu: texture/placeholder pairs for the three slots, the hit-test group,
// the rank-gated difficulty meter and the four animations selected by gIngredientExperimentGrade.
void Lab_RefreshMenu(u8* unused) {
    UIElement_SetVisibleFlag(0xFB02A3B7u, 0);
    if (gIngredientKeyIcon != 0) {
        UIImage_SetTexture(0xB6B6D325u, gIngredientKeyIcon);
        UIElement_SetVisibleFlag(0x06BE9A4Fu, 0);
    } else {
        UIElement_SetVisibleFlag(0xB6B6D325u, 0);
        UIElement_SetVisibleFlag(0x06BE9A4Fu, 1);
    }
    if (gIngredientSecondaryIcon != 0) {
        UIImage_SetTexture(0xFF3A8971u, gIngredientSecondaryIcon);
        UIElement_SetVisibleFlag(0xB2ACFB4Fu, 0);
    } else {
        UIElement_SetVisibleFlag(0xFF3A8971u, 0);
        UIElement_SetVisibleFlag(0xB2ACFB4Fu, 1);
    }
    if ((*(s32*)&gIngredientPartIcon) != 0) {
        UIImage_SetTexture(0x7F9A9D72u, (*(s32*)&gIngredientPartIcon));
        UIElement_SetVisibleFlag(0x96558200u, 0);
    } else {
        UIElement_SetVisibleFlag(0x7F9A9D72u, 0);
        UIElement_SetVisibleFlag(0x96558200u, 1);
    }
    if (gIngredientKeyIcon != 0 && gIngredientSecondaryIcon != 0) {
        UIEvent_SendToElement(0xEBFC9568u, 0x0165E8A7u);
        UIGroup_EnableHitTest(0x0165E8A7u);
    } else {
        UIEvent_SendToElement(0x7CBE0C37u, 0x0165E8A7u);
        UIGroup_DisableHitTest(0x0165E8A7u);
    }
    s32 locked = !(gLab != NULL && EntryAllowedAtRank((u8*)gLab));
    if (locked) {
        UIEvent_SendToElement(0xC86AAC8Fu, 0x7E1BF2E2u);  // 0x7E1BF2E2 = "Difficulty_Meter"
        UIElement_PlayUIAnim(0x1C74EC52u, 0x8FD4A14Fu);
    } else {
        UIEvent_SendToElement(0xE96F9947u, 0x7E1BF2E2u);
        UIElement_PlayUIAnim(0x1C74EC52u, 0xF07F4EDEu);
    }
    switch (gIngredientExperimentGrade) {
    case 0:
        UIElement_PlayUIAnim(0x89CCAE46u, 0x121736A5u);
        UIElement_PlayUIAnim(0x10C5FFFCu, 0x65A15F69u);
        UIElement_PlayUIAnim(0x67C2CF6Au, 0x65A15F69u);
        UIElement_PlayUIAnim(0xF9A65AC9u, 0x65A15F69u);
        break;
    case 1:
        UIElement_PlayUIAnim(0x89CCAE46u, 0x8B1E671Fu);
        UIElement_PlayUIAnim(0x10C5FFFCu, 0x8B1E671Fu);
        UIElement_PlayUIAnim(0x67C2CF6Au, 0x65A15F69u);
        UIElement_PlayUIAnim(0xF9A65AC9u, 0x65A15F69u);
        break;
    case 2:
        UIElement_PlayUIAnim(0x89CCAE46u, 0xFC195789u);
        UIElement_PlayUIAnim(0x10C5FFFCu, 0xFC195789u);
        UIElement_PlayUIAnim(0x67C2CF6Au, 0xFC195789u);
        UIElement_PlayUIAnim(0xF9A65AC9u, 0x65A15F69u);
        break;
    case 3:
        UIElement_PlayUIAnim(0x89CCAE46u, 0x627DC22Au);
        UIElement_PlayUIAnim(0x10C5FFFCu, 0x627DC22Au);
        UIElement_PlayUIAnim(0x67C2CF6Au, 0x627DC22Au);
        UIElement_PlayUIAnim(0xF9A65AC9u, 0x627DC22Au);
        break;
    default:
        UIElement_PlayUIAnim(0x89CCAE46u, 0x65A15F69u);
        UIElement_PlayUIAnim(0x10C5FFFCu, 0x65A15F69u);
        UIElement_PlayUIAnim(0x67C2CF6Au, 0x65A15F69u);
        UIElement_PlayUIAnim(0xF9A65AC9u, 0x65A15F69u);
        break;
    }
}

// 0x80125970
// Per-frame target picker for the lab scan reticle: restores the camera/scan state once, then
// every `self+0x140` frames projects each candidate entity (count at +0x100, pointers at +0)
// to the screen and picks the one nearest the screen centre; sends "deselect" / "select" events
// when the picked index (+0x104, 0x40 = none) changes. Button 1 confirms the current pick.
void LabScan_UpdateTargetPick(u8* self, f32 dt) {  // dt unused
    if (*(u8*)(self + 0x10C) != 0 && gSpecialCameraSlerping == 0) {
        *(u8*)(self + 0x10C) = 0;
        u8* a = (u8*)World_FindEntityType16();
        if (a != NULL) {
            *(u8*)(a + 0x54) = 1;
            fn_800E5684(a);
            u8* b = World_FindObjectKind15(0);
            if (b != NULL) *(u8*)(b + 0x54) = 0;
            u8* cam = *(u8**)(gScriptCtx + 4);
            (*(VCamFn213*)(*(u8**)cam + 0x10))(cam);
        }
    }
    u8* p = World_FindObjectKind15(0);
    if (p != NULL && *(u8*)(p + 0x54) != 0) return;
    u8* q = (u8*)World_FindEntityType16();
    if (q != NULL && *(u8*)(q + 0xA4) != 0) return;
    if (PortModRoomsTick()) return;   // PC port: a mod's hotspot was clicked

    if (*(s32*)(self + 0x104) < 0x40 && WasButtonPressed(1) != 0) {
        *(s32*)(gSaveSystem + 0x100) = 0;
        *(s32*)(self + 0x108) = *(s32*)(*(u8**)(self + *(s32*)(self + 0x104) * 4) + 0x2C);
        WorldSendEvent(gGame + 0xD5F0, (s32)0xAE2DA05Du, 0, 0, 1);
        if (*(s32*)(gSaveSystem + 0x100) == 0) {
            EventSend(gEventMgr, *(u8**)(self + *(s32*)(self + 0x104) * 4), NULL, 0x6D2D1C4Fu, 0, 0, 1, 1);
            *(s32*)(self + 0x108) = 0;
        }
        *(s32*)(self + 0x104) = 0x40;
        return;
    }
    s32 t = *(s32*)(self + 0x144) + 1;
    *(s32*)(self + 0x144) = t;
    if (t < *(s32*)(self + 0x140)) return;
    *(s32*)(self + 0x144) = 0;

    f32 mtx[3][4];
    u8* cam = *(u8**)(gScriptCtx + 4);
    (*(VMtxFn213*)(*(u8**)cam + 0x38))(cam, &mtx[0][0]);
    CameraSetMatrix(gCamera, mtx);
    UIView_BeginFrame(gScriptCtx);
    void* view = gCurrentCamera;
    f32 center[3];   // UIEngine_GetCursorPosImpl writes x, y, z
    UIEngine_GetCursorPosImpl(center, gScreenSets);
    // PC port: the cursor is placed for the narrowed 2D layer of widescreen; the projections below are of the 3D picture.
    // A widened view's pixels across are wider than its pixels down: distances across are scaled to match.
    center[0] = (f32)gScreenWidth * 0.5f + (center[0] - (f32)gScreenWidth * 0.5f) * PortPointer3DScaleFor(view);
    const f32 kx = PortPick3DWidthScale(view);

    f32 bestD = lbl_805FEE98;
    s32 best = -1;
    const s32 targets = PortModRoomsHideEntities() ? 0 : *(s32*)(self + 0x100);   // PC port: mod rooms
    for (s32 i = 0; i < targets; i++) {
        u8* e = *(u8**)(self + i * 4);
        if (WasEntityDrawnLastFrame(e) == 0) continue;
        if ((*(u32*)(*(u8**)(e + 4) + 0x20) & 2) == 0) continue;
        u8* o = (u8*)fn_801DA758((*(VObjFn213*)(*(u8**)e + 0xC))(e));
        f32 rad = *(f32*)(o + 0x20);
        f32 pos[3] = {*(f32*)(o + 0x14), *(f32*)(o + 0x18), *(f32*)(o + 0x1C)};
        if (*(u32*)(*(u8**)(e + 0x9C) + 8) == kHashMechanist213) {
            pos[0] = *(f32*)(e + 0x18);
            pos[1] = *(f32*)(e + 0x1C);
            pos[2] = lbl_805FEE9C + *(f32*)(e + 0x20);
            rad = lbl_805FEEA0;
        }
        f32 sp[3];                                   // View_ProjectPointRatios writes three ratios
        View_ProjectPointRatios(sp, view, pos);
        if (sp[0] < lbl_805FEE98) continue;
        if (sp[1] < lbl_805FEE98) continue;
        if (sp[0] > lbl_805FEEA0) continue;
        if (sp[1] > lbl_805FEEA0) continue;
        f32 va[3], vb[3], dir[3];
        Entity_GetOrientationAxes(*(u8**)(gScriptCtx + 4), va, vb, dir);
        Vec3 n = Vec3Normalized(Vec3{dir[0], dir[1], dir[2]});
        f32 off[3] = {n.x * rad, n.y * rad, n.z * rad};
        f32 pos2[3] = {pos[0] + off[0], pos[1] + off[1], pos[2] + off[2]};
        f32 sp2[3];
        View_ProjectPointRatios(sp2, view, pos2);
        f32 w = (f32)gScreenWidth;
        f32 h = (f32)gScreenHeight;
        f32 sx = w * sp[0];
        f32 dx = (sx - center[0]) * kx;
        f32 dy = h * sp[1] - center[1];
        f32 dist = dx * dx + dy * dy;
        f32 rpx = fabsf(sx - w * sp2[0]) * kx;
        if (rpx * rpx >= dist) {
            if (best == -1) {
                bestD = dist;
                best = i;
            } else if (dist < bestD) {
                best = i;
                bestD = dist;
            }
        }
    }
    {   // PC port: a mod's hotspot under the pointer, nearer than the level's target, takes the pointer from it
        f32 va[3], vb[3], dir[3];
        Entity_GetOrientationAxes(*(u8**)(gScriptCtx + 4), va, vb, dir);
        if (PortModRoomsPick(view, center, dir, best != -1 ? bestD : -1.0f)) best = -1;
    }
    s32 cur = *(s32*)(self + 0x104);
    if (best != -1) {
        if (cur == best) return;
        if (cur < 0x40) {
            EventSend(gEventMgr, *(u8**)(self + cur * 4), NULL, 0x7E57AD29u, 0, 0, 1, 1);
            *(s32*)(self + 0x104) = 0x40;
        } else {
            *(s32*)(self + 0x104) = best;
            EventSend(gEventMgr, *(u8**)(self + best * 4), NULL, 0x28BA6AC7u, 0, 0, 0, 1);
        }
    } else if (cur < 0x40) {
        EventSend(gEventMgr, *(u8**)(self + cur * 4), NULL, 0x7E57AD29u, 0, 0, 1, 1);
        *(s32*)(self + 0x104) = 0x40;
    }
}

// 0x8022EC08
// Returns 1 if the lab already holds enough other parts (list at +0xA58, count at +0x10EC) of the same
// slot type as `part` that are allowed at their tier; arm slots (2/3) count together and need two.
s32 Lab_HasEnoughPartsOfSlot(u8* lab, PartInstance* part) {
    PartDef mine, cur;
    PartDbGetDef(&mine, gGameDb, part->defIndex);
    s32 need = ((u32)(mine.slot - 2) <= 1u) ? 2 : 1;
    s32 count = *(s32*)(lab + 0x10EC);
    for (s32 i = 0; i < count; i++) {
        PartInstance* other = *(PartInstance**)(lab + 0xA58 + i * 4);
        PartDbGetDef(&cur, gGameDb, other->defIndex);
        if (part == other) continue;
        BOOL same = 0;
        if ((u32)(cur.slot - 2) <= 1u) {
            if ((u32)(mine.slot - 2) <= 1u) same = 1;
        } else if (cur.slot == mine.slot) {
            same = 1;
        }
        if (!same) continue;
        if (PartAllowedAtRank(gLab, other->defIndex, (s32)PartGetTier(other) - 1) == 0) continue;
        if (--need <= 0) return 1;
    }
    return 0;
}
}

// 0x80117264
extern "C" void fn_80117264(void) {}

// 0x80117268
extern "C" void fn_80117268(void) {}

// 0x80118138
extern "C" void fn_80118138(void) {}

// 0x80119788
extern "C" void fn_80119788(void) {}

// 0x8011978C
extern "C" void fn_8011978C(void) {}

// 0x80119790
extern "C" void fn_80119790(void) {}

// 0x80119794
extern "C" void fn_80119794(void) {}

// 0x8011A520
extern "C" void fn_8011A520(void) {}

// 0x8011A57C
extern "C" void fn_8011A57C(void) {}

// 0x8011A580
extern "C" void fn_8011A580(void) {}

// 0x8011D398
extern "C" void fn_8011D398(void) {}

// 0x8011D39C
extern "C" void fn_8011D39C(void) {}

// 0x8011D690
extern "C" void fn_8011D690(void) {}

// 0x8011D694
extern "C" void fn_8011D694(void) {}

// 0x8011D698
extern "C" void fn_8011D698(void) {}

// 0x8011FF24
extern "C" void fn_8011FF24(void) {}

// 0x8001FC68
BOOL Troublescope_GetPartImage(void) { return (*(s32*)&gTroublescopePartImage); }

extern "C" {
// 0x80024DA4
void DiggingSetDustCloud(void) {
    u32 h = StringHash(lbl_80355A60);
    void* sets = ScreenSetsCurrent(gScreenSets);
    u8* e = (u8*)ScreenSetFindElement(sets, h);
    u8* g = gDiggingChallenge;
    u8* src = *(u8**)(g + 0x90);
    *(f32*)(e + 0x68) = *(f32*)(src + 0x68);
    *(f32*)(e + 0x6C) = *(f32*)(src + 0x6C);
    *(f32*)(e + 0x80) = *(f32*)(gDiggingChallenge + 0xC8);
    *(f32*)(e + 0x84) = *(f32*)(gDiggingChallenge + 0xCC);
    *(f32*)(e + 0x88) = *(f32*)(gDiggingChallenge + 0xD0);
    *(f32*)(e + 0x8C) = *(f32*)(gDiggingChallenge + 0xD4);
    *(f32*)(e + 0x74) = *(f32*)(gDiggingChallenge + 0xD8);
    *(f32*)(e + 0x78) = *(f32*)(gDiggingChallenge + 0xDC);
    *(f32*)(e + 0x7C) = *(f32*)(gDiggingChallenge + 0xE0);
}
}

// 0x80119C58
extern "C" s32 IngredientSelection_End(void) {
    gIngredientSelection = -1;
    gIngredientSelectionActive = 0;
    return -1;
}

// 0x8011A034
extern "C" u32 IngredientSelection_IsErrorTransition(void) { return gIngredientSelectionErrorTransition; }

extern "C" {
extern f32 lbl_805FFCA0;  // 0x805FFCA0 (float constant, +epsilon)

extern f32 lbl_805FFCA4;  // 0x805FFCA4 (float constant, -epsilon)

extern f32 lbl_805FFCA8;  // 0x805FFCA8 (float constant, 0.0)

extern f32 lbl_805FFCAC;  // 0x805FFCAC (float constant, 1.0)

extern u8 lbl_803C6A28[];  // 0x803C6A28 (3-float record)
}

// 0x800237F4
extern "C" void PrintIdle(void) {}

// 0x8007B318
extern "C" s32 fn_8007B318(u8* a3) {
    return *(s32*)(a3 + 0x290);
}

extern "C" {
// 0x8008ED18
void fn_8008ED18(void) {
    *(f32*)(lbl_803C6A28 + 0x0) = lbl_805FDA18;
    *(f32*)(lbl_803C6A28 + 0x4) = lbl_805FDA1C;
    *(f32*)(lbl_803C6A28 + 0x8) = lbl_805FDA18;
}

// 0x801BFE38
// Squared distance between the lines P0 + s*D0 (P0 = arg0, D0 = arg1) and P1 + t*D1 (P1 = arg2,
// D1 = arg3), clamped to s,t in [0,1] (segments; Eberly's closest-points case analysis). The
// segment parameters of the closest points go to *arg4 (s) and *arg5 (t) when non-NULL.
f32 SegmentSegmentDistSq(u8* arg0, f32* arg1, u8* arg2, u8* arg3, f32* arg4, f32* arg5) {
    const f32 kTol = 0.000001f;   // lbl_805F9598
    f32 D0x = arg1[0], D0y = arg1[1], D0z = arg1[2];
    f32 D1x = *(f32*)(arg3 + 0), D1y = *(f32*)(arg3 + 4), D1z = *(f32*)(arg3 + 8);
    f32 dx = *(f32*)(arg0 + 0) - *(f32*)(arg2 + 0);
    f32 dy = *(f32*)(arg0 + 4) - *(f32*)(arg2 + 4);
    f32 dz = *(f32*)(arg0 + 8) - *(f32*)(arg2 + 8);

    f32 a = D0z * D0z + (D0x * D0x + D0y * D0y);          // D0.D0
    f32 b = -(D0z * D1z + (D0x * D1x + D0y * D1y));       // -D0.D1
    f32 c = D1z * D1z + (D1x * D1x + D1y * D1y);          // D1.D1
    f32 d = dz * D0z + (dx * D0x + dy * D0y);             // diff.D0
    f32 e = -(dz * D1z + (dx * D1x + dy * D1y));          // -diff.D1
    f32 f = dz * dz + (dx * dx + dy * dy);                // diff.diff
    f32 det = fabsf(a * c - b * b);
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 q, nq;

    if (det >= kTol) {
        f32 sn = b * e - c * d;
        f32 tn = b * d - a * e;
        if (sn >= 0.0f) {
            if (sn <= det) {
                if (tn >= 0.0f) {
                    if (tn <= det) {
                        // interior
                        f32 inv = 1.0f / det;
                        s = sn * inv;
                        t = tn * inv;
                        f += (s * ((2.0f * d) + ((a * s) + (b * t)))) + (t * ((2.0f * e) + ((b * s) + (c * t))));
                    } else {
                        // t > 1 edge
                        q = b + d;
                        t = 1.0f;
                        if (q >= 0.0f) {
                            s = 0.0f;
                            f += c + (2.0f * e);
                        } else {
                            nq = -q;
                            if (nq >= a) {
                                s = 1.0f;
                                f = f + (a + c) + (2.0f * (e + q));
                            } else {
                                s = nq / a;
                                f += (2.0f * e) + (c + (q * s));
                            }
                        }
                    }
                } else {
                    // t < 0 edge
                    t = 0.0f;
                    if (d >= 0.0f) {
                        s = 0.0f;
                    } else {
                        nq = -d;
                        if (nq >= a) {
                            s = 1.0f;
                            f += a + (2.0f * d);
                        } else {
                            s = nq / a;
                            f += d * s;
                        }
                    }
                }
            } else {
                // s > 1
                if (tn >= 0.0f) {
                    if (tn <= det) {
                        q = b + e;
                        s = 1.0f;
                        if (q >= 0.0f) {
                            t = 0.0f;
                            f += a + (2.0f * d);
                        } else {
                            nq = -q;
                            if (nq >= c) {
                                t = 1.0f;
                                f = f + (a + c) + (2.0f * (d + q));
                            } else {
                                t = nq / c;
                                f += (2.0f * d) + (a + (q * t));
                            }
                        }
                    } else {
                        q = b + d;
                        nq = -q;
                        if (nq <= a) {
                            t = 1.0f;
                            if (q >= 0.0f) {
                                s = 0.0f;
                                f += c + (2.0f * e);
                            } else {
                                s = nq / a;
                                f += (2.0f * e) + (c + (q * s));
                            }
                        } else {
                            q = b + e;
                            s = 1.0f;
                            if (q >= 0.0f) {
                                t = 0.0f;
                                f += a + (2.0f * d);
                            } else {
                                nq = -q;
                                if (nq >= c) {
                                    t = 1.0f;
                                    f = f + (a + c) + (2.0f * (d + q));
                                } else {
                                    t = nq / c;
                                    f += (2.0f * d) + (a + (q * t));
                                }
                            }
                        }
                    }
                } else {
                    nq = -d;
                    if (nq < a) {
                        t = 0.0f;
                        if (d >= 0.0f) {
                            s = 0.0f;
                        } else {
                            s = nq / a;
                            f += d * s;
                        }
                    } else {
                        q = b + e;
                        s = 1.0f;
                        if (q >= 0.0f) {
                            t = 0.0f;
                            f += a + (2.0f * d);
                        } else {
                            nq = -q;
                            if (nq >= c) {
                                t = 1.0f;
                                f = f + (a + c) + (2.0f * (d + q));
                            } else {
                                t = nq / c;
                                f += (2.0f * d) + (a + (q * t));
                            }
                        }
                    }
                }
            }
        } else {
            // s < 0
            if (tn >= 0.0f) {
                if (tn <= det) {
                    s = 0.0f;
                    if (e >= 0.0f) {
                        t = 0.0f;
                    } else {
                        nq = -e;
                        if (nq >= c) {
                            t = 1.0f;
                            f += c + (2.0f * e);
                        } else {
                            t = nq / c;
                            f += e * t;
                        }
                    }
                } else {
                    q = b + d;
                    if (q < 0.0f) {
                        nq = -q;
                        t = 1.0f;
                        if (nq >= a) {
                            s = 1.0f;
                            f = f + (a + c) + (2.0f * (e + q));
                        } else {
                            s = nq / a;
                            f += (2.0f * e) + (c + (q * s));
                        }
                    } else {
                        s = 0.0f;
                        if (e >= 0.0f) {
                            t = 0.0f;
                        } else {
                            nq = -e;
                            if (nq >= c) {
                                t = 1.0f;
                                f += c + (2.0f * e);
                            } else {
                                t = nq / c;
                                f += e * t;
                            }
                        }
                    }
                }
            } else {
                if (d < 0.0f) {
                    nq = -d;
                    t = 0.0f;
                    if (nq >= a) {
                        s = 1.0f;
                        f += a + (2.0f * d);
                    } else {
                        s = nq / a;
                        f += d * s;
                    }
                } else {
                    s = 0.0f;
                    if (e >= 0.0f) {
                        t = 0.0f;
                    } else {
                        nq = -e;
                        if (nq >= c) {
                            t = 1.0f;
                            f += c + (2.0f * e);
                        } else {
                            t = nq / c;
                            f += e * t;
                        }
                    }
                }
            }
        }
    } else {
        // (nearly) parallel lines
        t = 0.0f;
        if (b > 0.0f) {
            if (d >= 0.0f) {
                s = 0.0f;
            } else {
                nq = -d;
                if (nq <= a) {
                    s = nq / a;
                    f += d * s;
                } else {
                    s = 1.0f;
                    f32 qa = a + d;
                    nq = -qa;
                    if (nq >= b) {
                        t = 1.0f;
                        f = f + (a + c) + (2.0f * (e + (b + d)));
                    } else {
                        t = nq / b;
                        f = (f + (a + (2.0f * d))) + (t * ((c * t) + (2.0f * (b + e))));
                    }
                }
            }
        } else {
            nq = -d;
            if (nq >= a) {
                s = 1.0f;
                f += a + (2.0f * d);
            } else if (d <= 0.0f) {
                s = nq / a;
                f += d * s;
            } else {
                s = 0.0f;
                if (d >= -b) {
                    t = 1.0f;
                    f += c + (2.0f * e);
                } else {
                    t = nq / b;
                    f += t * ((2.0f * e) + (c * t));
                }
            }
        }
    }

    if (arg4 != NULL) *arg4 = s;
    if (arg5 != NULL) *arg5 = t;
    return fabsf(f);
}

// Closest point on the segment arg1 -> arg2 to arg0: projection as in ProjectPointOnLine, then clamped
// to the end points by t. Returns -1 if arg3 is null or the segment is degenerate.
// 0x801C3624
s32 ClosestPointOnSegment(u8* arg0, u8* arg1, u8* arg2, f32* arg3, u8* arg4) {
    s32 r = -1;
    if (arg3) {
        f32 abx = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
        f32 aby = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
        f32 abz = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
        f32 apx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
        f32 apy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
        f32 apz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
        f32 len2 = abz * abz + (abx * abx + aby * aby);
        if (len2 <= lbl_805FFCA0 && len2 >= lbl_805FFCA4) return -1;
        f32 t = (apz * abz + (apx * abx + apy * aby)) / len2;
        f32 cx = *(f32*)(arg1 + 0x0) + abx * t;
        f32 cy = *(f32*)(arg1 + 0x4) + aby * t;
        f32 cz = *(f32*)(arg1 + 0x8) + abz * t;
        *arg3 = t;
        *(f32*)(arg4 + 0x0) = cx;
        *(f32*)(arg4 + 0x4) = cy;
        *(f32*)(arg4 + 0x8) = cz;
        r = 0;
        if (*arg3 < lbl_805FFCA8) {
            *(f32*)(arg4 + 0x0) = *(f32*)(arg1 + 0x0);
            *(f32*)(arg4 + 0x4) = *(f32*)(arg1 + 0x4);
            *(f32*)(arg4 + 0x8) = *(f32*)(arg1 + 0x8);
        } else if (*arg3 > lbl_805FFCAC) {
            *(f32*)(arg4 + 0x0) = *(f32*)(arg2 + 0x0);
            *(f32*)(arg4 + 0x4) = *(f32*)(arg2 + 0x4);
            *(f32*)(arg4 + 0x8) = *(f32*)(arg2 + 0x8);
        }
    }
    return r;
}
}

// 0x8021EE94
extern "C" u32 fn_8021EE94(u8* a3) {
    return *(u8*)(a3 + 0x2C);
}

extern "C" {
// Projects point arg0 onto the infinite line arg1 -> arg2. Writes t to *arg3 (if non-null) and the
// closest point to arg4; returns -1 if the line is degenerate, else 0.
// 0x801C34CC
s32 ProjectPointOnLine(u8* arg0, u8* arg1, u8* arg2, f32* arg3, u8* arg4) {
    f32 abx = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 aby = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 abz = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 apx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 apy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 apz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 len2 = abz * abz + (abx * abx + aby * aby);
    if (len2 <= lbl_805FFCA0 && len2 >= lbl_805FFCA4) return -1;
    f32 t = (apz * abz + (apx * abx + apy * aby)) / len2;
    f32 cx = *(f32*)(arg1 + 0x0) + abx * t;
    f32 cy = *(f32*)(arg1 + 0x4) + aby * t;
    f32 cz = *(f32*)(arg1 + 0x8) + abz * t;
    if (arg3) *arg3 = t;
    *(f32*)(arg4 + 0x0) = cx;
    *(f32*)(arg4 + 0x4) = cy;
    *(f32*)(arg4 + 0x8) = cz;
    return 0;
}
}
