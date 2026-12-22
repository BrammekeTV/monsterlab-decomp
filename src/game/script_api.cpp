#include "types.h"
#include "game/part.h"
#include <string.h>
#include "game/character.h"
#include "game/game.h"
#include <stdint.h>
#include "game/fp_convert.h"
#include "engine/math.h"
#include <math.h>
#include "game/node_ref.h"
#include <stddef.h>
#include "revolution.h"
#include "engine/rend.h"
#include "game/script_callbacks.h"
#include <stdarg.h>
#include <stdio.h>
#include "port/port.h"
#include "port/port_mods.h"
#include "engine/engine.h"
#include <stdlib.h>
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  ExplorationPromptClear(BOOL animate);               // 0x80016EA0

u8*   LabAllocMonster(u8* inv);

void  MonsterBuildPreset(u8* m, s32 preset);

u8*   ObjDbLookup(void* db, s32 id);

u8*   ObjRefDtor(u8* ref, s32 flags);

void  PartSetHealth(PartInstance* p, s32 hp);

void  PartSetQuality(PartInstance* p, s32 q);

s32   PathGetNodeId(u8* p);                               // 0x800D56F8

s32 PathGetNodeType(void*);

s32 PathIsAtJunction(void*);  // 0x800D5924

u8*   SaveGetCurrentMonster(u8* s);

void  SessionReenable(u8* session, s32 id);

s32 WorldGetPhase(void*);  // 0x800D83A8

void  Character_ShowNodePrompt(void* c, int animate);

void  ExplorationHud_ResetPartSlots(void);

BOOL CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);

void  CharacterSetMonster(u8* c, u8* monster);

void* CharacterBuildFighter(void* c, s32 a, s32 b);

void CharacterBindNearestNode(u8* arg0);

void  ObjDbCreate(void);

s32   fn_800D3930(void* db);

u8*   ObjDbSelectGraph(void* db, s32 i);

u8*   PathSetNodeText(u8* ref, s32 text);

void  fn_800D59F4(void* pathOrRef, s32 state);

void PathSetNodeLoopEffect(u8* arg0, s32 arg1);

s32 PathSetExitBlocked(u8* arg0, s32 arg1, s32 arg2);

u8*  SpawnTableCreate(void);

extern u8   gGame[];                                      // 0x803B53A0

extern void* gObjDb;                                      // 0x805FB180

extern u8*  gSaveSystem;                                  // 0x805FBBE0

extern const char gStrIdleReg[];                         // "idlereg"
}

#define WORLD   (gGame + 0xD5F0)

#define PLAYER  (*(u8**)(gGame + 0xD614))

// Object reference record (0x404 bytes) copied onto the stack from the object database.
struct ObjRefBuf { s32 w[0x101]; };

typedef s32 (*VFn0)(void* self);

extern "C" {
void Junction_SetOccupantsEnabled(s32 arg0, s32 arg1);  // 0x800F058C

// script_callbacks.h is not included: its PlayCharacterAnimation takes u32 for the Character*.
void  PlayCharacterAnimation(Character* c, int a, u32 anim, int loop);

void  CharacterResetRace(Character* c);                                   // 0x800534C0

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

struct ScopedLock { u8 pad[4]; };

void ScopedLockCtor(void*);  // 0x801F5384

void ScopedLockDtor(void*, s32);  // 0x801F53B0

void  CharacterSetMoveInNIS(u8* ent, s32 on);                                      // 0x8005353C

u8*   World_FindObjectKind15(u32 a0);                                               // 0x800E4D7C

void* World_FindEntityType16(void);                                                 // 0x800E60BC

BOOL  Conversation_IsActiveOrPending(void);

s32   Fader_IsDone(void);                                                 // 0x801D5F6C

extern "C++" void* gEventMgr;     // 0x805FB6C8

extern u8    gNisFsmActive;  // 0x805FB0E1

extern u8    gSpecialCameraSlerping;  // 0x805FB1A1
}

#define PLAYER_ENT() (*(u8**)(gGame + 0xD614))

extern "C++" u8* Entity_GetBoneCount(u8* ent);                           // 0x801B55A8 (defined with C++ linkage; returns the locator count as an integer value)

extern "C" {

void Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                    // 0x801B55F4

s32 NodeRef_IsValid(u8* ref);                                       // 0x801ED368

BOOL NetDriver_IsServerOrOffline(void);                                         // 0x801F5220

void TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74

s32 LightningEffectTask_Callback(u8* p, void* owner, f32 dt);                            // 0x800ED944 (lightning callback)

u32 StringHash(const char* s);                                  // 0x801EB704
}

extern u8 gWorldState[];                                        // 0x803E6D00

extern const char gLightningEffectName[];                               // 0x8036045C (effect name string)

extern u32 gLightningHashCache;                                        // 0x805FB1EC (StringHash cache)

extern u8 gLightningHashCached;                                         // 0x805FB1F0 (cache valid flag)

struct StringTable;

extern StringTable* gStringTable;                // 0x805FB910

extern void* gStringTable2;               // 0x805FB90C

extern const char   gEmptyString[];              // 0x805F8200 (empty string)

extern const char   gStrNotFound[];              // 0x80354800 (string)

extern const char   gStrNotFoundUpper[];              // 0x8035480C (string)

extern "C" {
void   MonsterSetName(void* monster, const char* name);          // 0x8021C8E0

u8*    MoveEntityTask_InitRecord(u8* out, f32* from, f32* to, u32 a, u32 b, f32 duration);   // 0x801B8040

void   NodeRef_GetPosition(f32* out, u8* a1);                            // 0x801ED788
}

struct Seeker;

struct Mover;

extern "C++" {
void  PredictTargetPos(u8* self, Seeker* seeker, Mover* target, Vec3* out, f32 dt);   // 0x8000C604 (game_spawn.cpp)
}

extern "C" {
u8*   GetGlobalSettings(void);

u32   RandomU32(void);                                                 // 0x80143460

void* SpawnHelper(void* owner, s32 arg);                               // 0x8000C478

int   SysSprintf(char* buf, const char* fmt, ...);                     // 0x80142EFC

BOOL  WorldLoadLevelZones(s32 level);                                  // 0x80126AB0

s32   Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200

void  fn_80133698(u8* world, s32 zone);                                // 0x80133698

void  fn_80133840(u8* world, s32 zone);                                // 0x80133840

u32   Zone_GetMemoryBudget(s32 n);                                              // 0x801D3A84

s32   SirLoader_GetFileSize(u8* pool, const char* name, u32 hash);               // 0x801E5F48

s32   SirLoader_GetPackedFileSize(u8* pool, u8* name, s32 hash);                       // 0x801E6040

s32   SirLoader_QueueAsyncLoad(u8* pool, u8* name, u8* name2, u32 dst, u32 size, s32 hash);   // 0x801E6374

char* strcpy(char* d, const char* s);

extern "C++" u8    gIgcMode;       // 0x805FAF64

extern "C++" u32*  gZoneBase;      // 0x803C7434 (world_alloc.cpp)

extern u8   gSirLoader[];             // 0x8048A8F0

extern u8   gLevelFlags[];         // 0x80369D60: 0x20 bytes per level, name pointer at +0, hash at +4

extern const char lbl_8036A5F0[];  // 0x8036A5F0 (string)
}

static const u32 kHashEmptyLevel = 0xE4EBDBE3u;   // "empty_level"

extern "C" {
u8*    NodeRef_GetZoneObject(u32 a0);                                          // 0x801ED6E4

void   TextureRelease(void* tex);                                                              // 0x80184028

u8*    fn_80021750(void);                                                                      // 0x80021750

extern void*       gSplashScreenSlots[];        // 0x805FB208 (splash textures)

void   BufferFree(void* p);                                          // 0x801D4980

void   WaypointParamsInit(void* params, int a);                      // 0x801ED314

BOOL   ZoneIsLoaded(void* world, s32 zone);                          // 0x8012F408

void   operator_delete(void* p);                                     // 0x801D426C

void   GameDbRelease(void);                                            // 0x8005230C

void*  AiCharacterFindNearestTarget(u8* p);                                            // 0x80060A28

void   fn_801EE078(void* params, u8* path, s32 a);                   // 0x801EE078

extern u8* gLabBooksSections;                // 0x805FB248 (lab books section table pointer)

extern u8   lbl_805FB24C;                  // 0x805FB24C
}

extern "C++" s32 gZoneResourceSize;        // 0x805FB94C

typedef void (*VFn)(void* self);

typedef void (*VFnA)(void* self, s32 a);

typedef s32 (*VIntFn)(void* self);

typedef void (*MsgFn)(u8*, u8*);                                 // battle object vtable +0x10 / +0x14

extern "C++" {
f32   ComputeLobSpeed(const Vec3* from, const Vec3* to, f32 angle, f32 gravity);   // 0x80019FB0 (projectile_math.cpp)
}

extern "C" {
void*  EventPost(s32 id, void* sender);                               // 0x801F3918

void   GameFlowSignal(s32 id, s32 a, s32 b);                          // 0x8000C7F4

void   HideAlertBox(void);

void   SetResponse(u32 a3);

s32 BattleRecord_CheckCrc(u8* p, s32 kind);                                            // 0x8010A49C

void   fn_8013A4A0(s32 a, s32 b);                                     // 0x8013A4A0

void   NetSlot_SetName(u8* p);                                            // 0x8013C06C

char* Matchup_SetOpponentName(const char* src);                                            // 0x8013E3BC

void   Matchup_SetOpponentFloat0(f32 v);                                            // 0x8013E3D0

void   Matchup_SetOpponentFloat1(f32 v);                                            // 0x8013E3D8

void   Matchup_SetOpponentFloat2(f32 v);                                            // 0x8013E3E0

void   Matchup_SetOpponentFloat3(f32 v);                                            // 0x8013E3E8

void   fn_8013E41C(s32 v);                                            // 0x8013E41C

void   fn_8013E424(s32 v);                                            // 0x8013E424

void   Matchup_SetRemoteReady(s32 v);                                            // 0x8013E42C

void   Matchup_SetOpponentWaiting(s32 v);                                            // 0x8013E434

void   Matchup_SetLocalConfirmed(s32 v);                                            // 0x8013E43C

void   Matchup_SetRemotePartsReceived(s32 v);                                            // 0x8013E45C

void   Matchup_StartCleanupTimer(void);                                             // 0x80140B30

void   Net_SetConnectionFlags(s32 mask);                                         // 0x80140B7C

void   Net_ClearConnectionFlags(s32 mask);                                         // 0x80140B8C

void   StatusFlags_Set(u32 button);                                       // 0x801F5724

void   fn_801F57A4(s32 v);                                            // 0x801F57A4

void   NetMatchTimer_Stop(void);                                             // 0x801F57B8

void   fn_801F5814(s32 a);                                            // 0x801F5814

void   RngSeed(u8* p, s32 seed);                                  // 0x80220A8C

extern u8* gBattle;

extern u8  gLocalParts[];               // 0x803E69D8 (5 records of 0x10)

extern u8  gMatchupMonsterPreset[];               // 0x803F2250

extern u8  gNetPlayerData[];               // 0x80556E80 (player data block)

extern u32 gAlertPlayerWord;                 // 0x805F9030

extern s32 gMultiplayerLevel;                 // 0x805FB23C

extern s32 gMatchupRequestPending;                 // 0x805FB378

void  QuatFromMtx(Quat* out, const f32 m[12]);              // 0x801456E4
}

extern "C++" void*        SpawnHelperAttached(void* a, void* owner, void* b);   // 0x8000C508 (C++ linkage, game_spawn.cpp)

extern "C" {
extern f32         lbl_80345FC0[];           // 0x80345FC0 (3 floats)

void* ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34

void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

s32 UISetTexture(u8* el, s32 tex);                              // 0x801A11FC

void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

s32 GetConversationNameId(void);                                          // 0x800508D0

void ConversationAimCamera(void);                                         // 0x800508EC

void ConversationCameraUpdate(f32 a0);                                       // 0x80050EB0

u8* Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);                     // 0x8004EDD0

void* QuestFormatIconName(s8 arg0);                                          // 0x8011ECCC

extern u8 lbl_80347E10[];

extern f32 lbl_805FEB0C;
}

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern "C" {
void RenderObject_TeardownByType(u8* p);                                     // 0x8012F818

void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                            // 0x8012F8B8

void*  FSM_Fixup(void* p);                                          // 0x801BC574

extern u8   gCameraControlFlags[];         // 0x805FB1A4 ([0] != 0: camera frozen)
}

extern void* gLab;                      // 0x805FBBC8

extern u8   gNetChunkSizeTable[];             // 0x8036CA20 (word table, 0x50 entries)

extern "C" {
void* MemAllocDefault(u32 size);  // 0x801D4650

BOOL LabHasExperimentIngredient(u8* lab);                      // 0x802188CC

void    CharacterExplode(u8* obj);

void*   Prop_TriggerExplode(u8* obj);

void*    ScreenSetFindElement(void* set, u32 hash);                      // 0x80198F18

void PathKillNodeEffect(u8* rec, s32 junction);      // 0x800D5BD4

void SpawnTableRemove(s32 handle);                 // 0x800D7288

void   GameFlow_RequestLevelChange(u8* p, s32 a, s32 b);                                 // 0x8000B7A8

BOOL   ScreenSet_HasScreen(void* set, void* w);                                  // 0x80198C34

s32 UIScreenSet_RemoveWidget(void*, void*);  // 0x80198A8C

u8*    Task_GetById(u8* base, u16* id);                                   // 0x801E7424

BOOL   Task_IsValidId(u8* base, u16* id);                                   // 0x801E7460

extern u8   gScriptCtx[];                // 0x803C4298

extern u8*  gTaskTable;                  // 0x805FB8D8 (handle table)
}

typedef s32  (*FnS32Obj)(void*);

typedef s32 (*VFnThisS32)(void*);

extern "C" {
extern "C" s32 PortPartRows(void);   // PC port: 186, more with mod parts (port_modpatch.cpp)

void WorldSendEvent(void* world, s32 id, int a, int b, int c);                                // 0x800D87EC

void TargetListInit(void* t);                                                                 // 0x802161DC

void TargetListDecode(void* t, const u32* mask, s32 side);                                    // 0x80216240

void* TargetListDestroy(void* t, s32 del);                                                    // 0x80216200

void AiCharacterOrientBoneToTarget(u8* arg0, u8* arg1, f32 dt);                                                    // 0x800625A4
}

// Limb list filled by TargetListDecode: count sits at +0x14 (same layout as part_instance.cpp).
struct TargetListBuf {
    s32 limbs[5];
    s32 count;
};

extern "C" {
u8*   CameraMode_Construct(u8* arg0, s32 arg1);                          // 0x800DEC78

extern u8 gCIPannerVtable[];           // 0x80360200 (vtable)
}

extern void*       gVoiceSfxHandle;              // 0x805FBBAC (voice SFX handle)

extern "C" {
// StringHash constants (see tools/hashes.py).
static const u32 kHashInventory = 0xF5EF54D9u;  // "inventory"

static const u32 kHashJournal   = 0xFEE21957u;  // "Journal"

s32    PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);

void*  MemAllocCounted(s32 n);

u8*    AudioListeners_Reset(u8* v);

// Callees (prototypes copied from their definitions in other files).
void    CharacterStartReaction(void* ch);                                   // 0x8004E3D0

s32     PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);             // 0x80209E70

s32     CharacterGetPartHealth(u8* fighters, s32 slot);

void    LimbPlayReactionNamed(void* slot, s32 idx, s32 a, s32 b);
}

typedef void (*SoundGroupFn4)(void* self, u32 a1, s32 a2, s32 a3);

typedef u8* (*GetPtrFn)(void* self);

typedef void (*MonsterVoiceFn)(void* self);

extern u8 lbl_80360334[];           // 0x80360334 (level-name log format string)

typedef s32 (*Fn)(void*);

extern "C" {
void  GameLog(int level, int category, const char* fmt, ...);      // 0x8000B2F0

void  Prop_AttachProjectile(u8* a0, u32 a1, s32* a2);                         // 0x8006B808

void  Projectile_LaunchAtTarget(void* a0, u32 a1, void* a2, void* a3, s32 a4, s32 a5, f32 a6);  // 0x800ECCCC

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                 // 0x801EC880
}

extern "C++" u8 gFlag805FB948;

extern "C" {
s32    fn_801DC9B0(void* p);                                   // 0x801DC9B0

void Net_Init(void);                              // 0x801F2EE4

void   Net_SetCurrentTarget(u8* p);                                     // 0x801F5414

void   Net_SetScriptIndices(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);  // 0x801F5270

extern s32 lbl_805FBB38;

extern const char lbl_805F8EC0[];

extern const char lbl_805F8EC8[];

extern const char lbl_805F8ECC[];

extern const char lbl_805F8ED0[];

extern const char lbl_805F8ED4[];

extern const char lbl_805F8ED8[];
}

typedef void (*CamModeFn)(void*, s32);            // camera vtable + 0xC

typedef void (*CamLookFn)(void*, f32*, f32*);     // camera vtable + 0x2C

typedef void (*CamBlendFn)(void*, f32);           // camera vtable + 0x30

extern "C" {
void*  CharacterFind(s32 id);                                         // 0x800E876C

s32    PartActionStat0(PartInstance* p, u32 actionKey);               // 0x8021DBE8

s32    PartActionStat1(PartInstance* p, u32 actionKey);               // 0x8021DE10

s32    PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster);  // 0x8021E6EC (really returns f32)

void   PartDestroy(PartInstance* p, s32 del);                         // 0x8021D374

void   PartInit(PartInstance* p);                                     // 0x8021D320

void   PartSetFromDef(PartInstance* p, const PartDef* d);             // 0x8021D708

void   PartSetTier(PartInstance* p, u8 tier);                         // 0x8021DA68

void   Entity_GetOrientationAxes(void* cam, f32* a, f32* b, f32* c);                // 0x800DB370

u32    Recipes_GetSelectedTier(void);                                             // 0x80114E14

void   fn_801458B0(f32* quat, f32* a, f32* b);                        // 0x801458B0 (look-at quaternion)

extern u8 gScriptSigs[];      // 0x34 bytes per signature

s32 ScriptSound_LoopCallback(u8* arg0);                                            // 0x800EF70C (stored as a callback only)

BOOL  SavePartTierOwned(u8* s, u32 part, s32 tier);   // 0x802241F0

u8    Parts_GetSelectedPartTier(void);                              // 0x80112FFC

void   CharacterFaceDirection(Character* c, const Vec3* dir, BOOL now);  // 0x8005B650

f32    HeadingFromXY(f32 a, f32 b);                               // 0x800FB5B8
}

struct Locator;

extern "C" {
void*     WorldFindLocator(u8* world, u32 hash);

void      AiCharacterSetPersistentWaypointGoal(u8* p, u8* arg, f32 prio);

void      AiCharacterSetWaypointGoal(u8* arg0, u8* color, f32 farg0);

void      fn_8012649C(void);
}

void QueueMovie(const char* name, u32 duration);   // 0x8000F86C (C++ linkage, game_flow.cpp)

extern "C" {
const char* GetText(s32 id);                                          // 0x801401FC

void   LimbPlayReaction(void* limb, u8* reaction, BOOL special);      // 0x8004F398

void   ReactionBuildHit(void* round, u8* out, s32 side);              // 0x80214F5C

s32    NetScriptCall_Queue(u8* camera, u8* movieArgs);                        // 0x8000B0E4

void   NetScriptCall_Init(u8* out, s32 a, s32 b);                            // 0x801DFAC0

s32    NetScriptCall_GetMode(void);                                             // 0x801DFAE0

extern s32  gPlayMovieScriptIndex;           // 0x805FB1D0 (script function index of PlayMovie)
}

static const u32 kHashPlayMovie          = 0x0FBC624Au;   // "PlayMovie"

typedef u8* (*ObjGetFn)(u8*);

typedef void (*CamSetFn)(u8*, f32);

// Camera slot 0xA8 (fn_800DE49C) stores the clamped amount and returns nothing: see draft_miss14.cpp VFnRet.
typedef void (*CamSetRetFn)(u8*, f32);

extern "C" {
void fn_800446BC(void* cam, s32 v);                               // 0x800446BC

u32  fn_8010A9F4(u8* p, s32 mask);                                // 0x8010A9F4

void Rend_SetBlendSrcAlphaInvSrcAlpha(void);                                           // 0x8010AAE0

void Rend_SetTex0Wrap(u32 a, u32 b);                                   // 0x8010AB0C

void GX_DisableCopyFilter(void);                                           // 0x8010AB3C

void GX_EnableCopyFilter(void);                                           // 0x8010AB70

void Rend_LoadIdentityMatrix(void);                                           // 0x80155D70

extern u8 gCamera[];  // 0x8047C640 (camera)
}

extern "C++" void ShadowDepthWrite_Disable(void);  // 0x80154358 (C++ linkage, defined in small_8015.cpp)

extern "C" {
void AiCharacterJumpTo(u8* p, s32* a, s32 v);                                             // 0x80061A98
}

extern "C" s32 sRendDLCapacity;     // 0x805FB4C4 (vertex buffer write offset)

extern "C" s32 sRendDLBytesLeft;     // 0x805FB4CC (vertex buffer bytes left)

extern "C" u8* sRendDLCursor;     // 0x805FB4D0 (vertex buffer base)

extern "C" {
void  Rend_DrawPointStrip(u8* verts, s32 count);                                     // 0x8014DB90

void  Rend_ReserveDLBytes(s32 n);                                                    // 0x8014E3EC

void   Rend_DrawVertexArray(s32 a, s32 b, u8* quad);                                   // 0x80151644

void  Rend_DrawColoredVertices(s32 a, s32 b, u8* quad);                                   // 0x80152620

// Callees (addresses from symbols.txt / the bl targets).
typedef s32 (*VFnS32)(void* self);

void        AttachedEffects_Start(u8* p, u32 a, u32 b);                     // 0x801EC8C4

void        PathSpawnNodeEffect(u8* obj, s32 a0, f32* pos);             // 0x800D5B1C

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0

void        ControlsLock(void* player, int a);                    // 0x8004CD28

void        SoundVoice_ReleaseSound(s32 handle);                              // 0x8020A474

void         EffectTable_FreeBeam(u8* tbl, void* handle);                                   // 0x801C3E88

extern s32  gLaserLocators[];  // 0x805FB1D8 (2 entries)

extern s32  gLaserEffects[];  // 0x805FB1E0 (2 entries)

extern s32  gEffectTable;    // 0x8047C7AC

extern u8   gParticleEffectMgr[];  // 0x8047C760 (particle effect manager)

void        StatisticsBook_StepDisplay(void* p, s32 a);                    // 0x8011D69C
}

typedef void* (*HashGetFn)(void* self, u32 hash);           // vtable slot taking (object, hash)

static const u32 kHashStatistics = 0xE94C961Du;             // "Statistics"

extern "C" {
s32 TaskList_RemoveHandle(void* list, void* handle);  // 0x801E9678

void EulerToQuat(Quat* out, const Vec3* euler);

Vec3* PathGetPosition(PathFollower* p);

s32 ObjDbReleasePath(void* db, void* path, f32 a, f32 b);  // 0x800D3C60

void fn_80053550(u8* ent, s32 a);             // 0x80053550

void* CharacterSetPresetMonster(u8*, s32, s32);                      // 0x8004D968

void SpawnRecord_Init(s32* rec);                          // 0x800D6B0C (resets a spawn record)

void SpawnTableUpsert(s32* rec, f32 amount);              // 0x800D70EC (registers a spawn record)

s32 ObjDbPickFreeNodeInGroup(void* db, s32 id);                   // 0x800D4730

s32 PartGetCurrentHealth(u8* p);  // 0x8021EF68
}

typedef u8* (*GetFn)(void*);                  // object vtable +0xC: returns a sub-object

extern "C" {
void  fn_8018DEF4(void* sets);                              // 0x8018DEF4

void fn_800D816C(u8* arg0, s32 arg1);                        // 0x800D816C

void  ConversationHideHUDInfo(void);                        // 0x8004xxxx (draft_miss9.cpp)

void* CharacterSetRandomMonster(u8*, s32, s32);                           // 0x8004D7E0

extern f32 lbl_805FEB80;                   // 0.8f

extern f32 lbl_805FEB48;                   // 2.0f

void  Projectile_GetLaunchDirection(f32* out, u8* ent, u8* loc, u32 hash);    // 0x800E9E54

extern f32 lbl_805FEB04;                   // 1.0f

extern f32 lbl_805FEB1C;                   // 2^-32

extern f32 lbl_805FEB38;                   // 0.7853982f (pi/4)

u32   NodeRef_GetKind(u8* ref);                                 // 0x801ED2FC

s32   NodeRef_GetHandle(u8* ref);                                 // 0x801ED538

void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

s32   fn_800D59D4(u8* a3);                                  // 0x800D59D4

s32 NodeRef_Resolve(u8* ref);  // 0x801EDF58
}

extern "C++" {
extern u8 gFrameFx[];
}

extern "C" {
void fn_801ECD1C(u8* p, s32 idx, s32 immediate);

s32 FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);

BOOL   EntityRefreshLinks(void* entity);                               // 0x8012CDFC

void   SpawnEntity(void* a0);

s32    Zone_RegisterObject(u8* world, u8* obj, s32 a, s32 b);                  // 0x8012E420

void   fn_801B4EA4(u8* obj, s32 flag);                                 // 0x801B4EA4

u8*    TemplateTable_Find(u8* p, u32 key);                                    // 0x801DB2E4

void*  fn_801DB194(u8* tmpl);                                          // 0x801DB194
}

extern char         gAssetNameBuffer[];           // 0x803C7130 (asset name buffer)

extern "C" {
void   StickRead(s32 channel, f32* x, f32* y);                              // 0x80147704

extern f32 lbl_805FEA88;             // 0x805FEA88 (0.0)

extern f32 lbl_805FEA8C;             // 0x805FEA8C (1.0)

extern f32 lbl_805FEAA8;             // 0x805FEAA8 (-pi)

extern f32 lbl_805FEAAC;             // 0x805FEAAC (+pi)

extern f32 lbl_805FEAB0;             // 0x805FEAB0 (0.8)

extern f32 lbl_805FEAB4;             // 0x805FEAB4 (-0.5)

extern f32 lbl_805FEAB8;             // 0x805FEAB8 (0.5)

extern f32 lbl_805FEABC;             // 0x805FEABC (-0.1)

extern f32 lbl_805FEAC0;             // 0x805FEAC0 (0.1)

extern f32 lbl_805FEAC4;             // 0x805FEAC4 (180.0)

extern f32 lbl_805FEAC8;             // 0x805FEAC8 (max pitch, degrees)

extern f32 lbl_805FEACC;             // 0x805FEACC (degrees to radians)

extern f32 lbl_805FEAD0;             // 0x805FEAD0 (90.0)

extern f32 lbl_805FEAD4;             // 0x805FEAD4 (-2pi)

extern f32 lbl_805FEAD8;             // 0x805FEAD8 (+2pi)

extern f32 lbl_805FEADC;             // 0x805FEADC (25.0)

extern f32 lbl_805FEAE0;             // 0x805FEAE0 (1.5)
}

extern "C++" f32 GetSign10(u8* p);   // 0x80013F70

extern "C" {
char*  Path_GetFileName(char* s);                                          // 0x801D8ADC

u8*    TextureCache_FindByName(const char* name);                                 // 0x8016A08C

void*  IdPoolNext(void* pool);                                        // 0x801E6EB0

extern u8      gTextureSlots[];             // 0x803C75C8 (texture slot table, 0x40 bytes per slot)

extern const char gSirNameFormat[];          // 0x805F8EB8 ("%s.sir")

extern const char gStrSharedTexture[];          // 0x8036C8DC ("shared_texture")

extern u32     gNextTextureSlot;               // 0x805FB230 (next texture slot)

extern u32     gTextureSlotsInUse;               // 0x805FB234 (texture slots in use)

extern "C" u8* PortModIcon(const char* name);   // PC port
}

extern u8 lbl_8036CF40[];

extern u8  gLastRandomRoll[];        // 0x805FB1E8 (last random roll)

extern u8  gIsPlaytest[];        // 0x805FB1F4 (playtest flag)

extern s32 gSkipRenderFrames;

extern "C" s32 ChallengeTakeCountdownFlag(void);

extern "C" s32 Prop_HasAttachedProjectile(u8*);

extern "C" s32 EventTargetList_Add(u32, u32);

extern "C" s32 WiiSelector_IsActive(void);

extern "C" u32 CombatHud_CanFieldRepair(void);

extern "C" void CameraSetFov(void*, f32);

extern "C" void ChallengeLoadUI(void);

extern "C" void ChallengePlayMusic(void);

extern "C" void CharacterPlayAnimUpperBody(u8*, s32, s32);

extern "C" void Hazard_StartEffect(u8*, u32);

extern "C" void Hazard_StopEffect(u8*);

extern "C" void Prop_TrackTarget(u8*, f32);

extern "C" void SessionBegin(void*);

extern "C" void SessionStopTimer(u8*);

extern "C" void UpperBodyAnims_ClearAll(u8*, u8*);

extern "C" void ParticleEffectMgr_DetachAll(u8*);

extern u8* gBattleScene;

extern f32 gCharacterPerformanceCap;

extern f32 lbl_805FEB68;

extern u8 lbl_805FEB6C[];

extern s32 gAudioOverride;

extern s32 gSaveContinueSlot;
extern s32 gSaveCurrentSlot;
extern s32 gCurrentTutorialConversation;
extern s32 gInputGate;
extern s32 gScriptResultRegister;
extern s32 lbl_805FB420;
extern s32 lbl_805FB42C;

extern "C" u32 fn_8010720C(u32);

extern "C" void Fader_Start(u8, f32);

extern "C" void SaveQueueNotice(u8*, s32, s32);

extern "C" void HudShowConversation(void*, s32);

extern "C" void CharacterRemoveParticleEffect(u8*, s32);

extern "C" void SaveAddJournalEntry(u8*, s32, s32, s32, s32, s32);

extern "C" void SaveUpdateJournalEntryCount(u8*, s32, s32, s32);

extern "C" void SaveSetJournalEntryIcon(u8*, s32, s32);

extern "C" void SaveCompleteJournalEntryStep(u8*, s32);

extern "C" s32 SaveInitMerchantIngredients(u8*, s32);

extern "C" void SaveDoMerchantTrade(u8*);

extern "C" void SaveDebugSetRank(u8*, s32);

extern "C" s32 LoadingScreenTick(int, f32);

extern "C" void HomeButtonIcon_SetEnabled(s32);

extern "C" void ConversationHud_ShowInfo(s32);

extern "C" void fn_801DFEA8(u8*, s32, s32);

extern "C" s32 LevelVars_GetBit(u8*, u32);

extern "C" u8* fn_801DFF3C(u8*, u32, s32);

extern "C" s32 LevelVars_GetInt(u8*, u32);

extern "C" void fn_801DFF74(u8*, u32, f32);

extern "C" f32 LevelVars_GetFloat(u8*, u32);

extern "C" void LevelVars_AddToInt(u8*, s32, s32);

extern "C" void LevelVars_AddToFloat(u8*, u32, f32);

extern "C" void fn_8006EC6C(u8*, s32);

extern "C" s32 fn_8006E99C(u8*, s32, s32);

extern "C" void AiCharacterSetRival(u8*, s32, s32);

extern "C" void SetTimeoutFromPropertyImpl(u8*, s32);

extern "C" void CharacterSetTurningRate(u8*, f32);

extern "C" void IngredientSelection_SetStoredText(s32);

extern "C" s32 IngredientSelection_GetStoredText(void);

extern f32 lbl_805FEB4C;

extern "C" s32 IngredientSelection_End(void);

extern "C" s32 IngredientSelection_GetKeyIngredient(void);

extern "C" s32 IngredientSelection_GetSecondaryIngredient(void);

extern "C" s32 IngredientSelection_GetPart(void);

extern "C" s32 IngredientSelection_GetEnhancementDefect(void);

extern void* gQuestCounterState;

extern "C" u8 sSirHeader[];

extern "C" void SaveSetFlag2(u8*, u8, BOOL);

extern "C" {
void SpawnDatabaseMonsterAtNode(void* a0, u32 a1, u32 a2, s32 a3, s32 a4);  // 0x800E909C

void SpawnRandomMonsterAtNode(void* a0, u32 a1, u32 a2, s32 a3, s32 a4);  // 0x800E8B94

void Ribbon_BuildCameraFacingStrip(u8* arg0, s32 arg1);  // 0x8010ABA8

void Ribbon_BuildVertexList(u8* arg0, s32 arg1);  // 0x8010AED8

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

// Copies the 0x404-byte object reference record for a junction into a stack buffer.
static inline void CopyObjRef(u8* dst, const u8* src) {
    *(s32*)dst = *(const s32*)src;
    memcpy(dst + 4, src + 4, 0x3F8);
    *(s32*)(dst + 0x3FC) = *(const s32*)(src + 0x3FC);
    *(s32*)(dst + 0x400) = *(const s32*)(src + 0x400);
}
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

// Picks the shot template id for the shooter and spawns the projectile entity from the target's pool.
static u8* SpawnShot(u8* obj, u8* ref, u8* target) {
    s32 spawnArg = 0;
    s32 refId = *(s32*)ref;
    s32 objFlags = *(s32*)(*(u8**)(obj + 4) + 0x1C);
    if (objFlags & 0x20) {
        spawnArg = *(s32*)(obj + 0xA14);
    } else if (objFlags & 0x40) {
        *(s32*)(obj + 0x178) = refId;
        spawnArg = *(s32*)(obj + 0x18C);
        *(u8*)(obj + 0x190) = (u8)(*(u8*)(obj + 0x190) + 1);
    }
    if (spawnArg == 0) return NULL;
    return (u8*)SpawnHelper(target, spawnArg);
}

extern "C" {
// Shared tail of the conversation intro cases: when the world is in phase 2, clears the
// five fighter slots' state, un-flags the current object and the game-state flag bit.
static void ConversationIntroResetFighters(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* g = *(u8**)(gGame + 0xD614);
        if (*(u32*)(*(u8**)(g + 0x4) + 0x1C) & 0x2000) {
            u8* slot = g;
            for (s32 i = 0; i < 5; i++) {
                u8* f = *(u8**)(slot + 0xC50);
                if (f != NULL) {
                    Entity_CompositeCharacterPart_SetActive(f, 0, 0);
                }
                slot += 4;
            }
        }
        if ((*(u8*(**)(u8*))(*(u8**)g + 0xC))(g) != NULL) {
            u8* o = (*(u8*(**)(u8*))(*(u8**)g + 0xC))(g);
            *(u32*)(o + 0x8) &= 0xFFFFFFFD;
        }
        u8* st = *(u8**)(g + 0x4);
        *(u32*)(st + 0x20) &= 0xFFFFFFFD;
    }
}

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

// Lazily creates the shared voice SFX handle (gVoiceSfxHandle) on first use.
static void VoiceSfxEnsureHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

// Copies the PartDef image word by word, as the original does.
static void CopyPartDef(PartDef* dst, const PartDef* src) {
    s32 i;
    for (i = 0; i < 0x50; i++) {
        ((u8*)dst)[i] = ((const u8*)src)[i];
    }
}

// Cost shown for action 1 (second == 0) or action 2 (second != 0) of part definition a0: in the
// recipe screen the computed cost of a fresh part at the current tier, otherwise the absolute
// value of the action record's cost byte.
static ScriptValue PartActionCost(s32 a0, s32 second) {
    PartDef def;
    PartDef copy;
    PartInstance inst;
    PartAction act;
    s32 actionId;
    u8 tier;
    s32 cost;

    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDbGetDef(&def, gGameDb, a0);
        CopyPartDef(&copy, &def);
        actionId = second ? copy.action2 : copy.action1;
        act = ((PartAction*)*(u8**)(gGameDb->data + 0x430))[actionId];
        if (CurrentScreen_Recipes() != 0) {
            tier = (u8)Recipes_GetSelectedTier();
            PartInit(&inst);
            PartSetFromDef(&inst, &copy);
            PartSetTier(&inst, tier);
            cost = PartComputeActionCost(&inst, (u32)actionId, NULL);
            PartDestroy(&inst, -1);
            return cost;
        }
        cost = *(s8*)((u8*)&act + 0x10);
        return cost < 0 ? -cost : cost;
    }
    return 0;
}

// Value shown for action 1 / action 2 of part definition a0: in the recipe screen the stat of a
// fresh part (stat type 0 = PartActionStat0, 1 = PartActionStat1, otherwise 0), otherwise the
// absolute value of the action record's halfword at +0xE.
static ScriptValue PartActionValue(s32 a0, s32 second) {
    PartDef def;
    PartDef copy;
    PartInstance inst;
    PartAction act;
    s32 actionId;
    s32 statKey;
    u8 tier;
    s32 v;

    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDbGetDef(&def, gGameDb, a0);
        CopyPartDef(&copy, &def);
        actionId = second ? copy.action2 : copy.action1;
        act = ((PartAction*)*(u8**)(gGameDb->data + 0x430))[actionId];
        statKey = *(s32*)(*(u8**)(gGameDb->data + 0x8) + act.type * 0x24 + 0x8);
        if (CurrentScreen_Recipes() != 0) {
            tier = (u8)Recipes_GetSelectedTier();
            PartInit(&inst);
            PartSetFromDef(&inst, &copy);
            PartSetTier(&inst, tier);
            if (statKey == 0) {
                v = PartActionStat0(&inst, (u32)actionId);
                PartDestroy(&inst, -1);
                return v;
            }
            if (statKey == 1) {
                v = PartActionStat1(&inst, (u32)actionId);
                PartDestroy(&inst, -1);
                return v;
            }
            PartDestroy(&inst, -1);
            return 0;
        }
        v = *(s16*)((u8*)&act + 0xE);
        return v < 0 ? -v : v;
    }
    return 0;
}

// True when limb a1 is one of the limbs hit by action 1 / action 2 of part definition a0 (the
// mask comes from the action record at +0x08, the side is the part's slot).
static s32 PartActionIsTarget(s32 a0, s32 a1, s32 second) {
    PartDef def;
    PartDef copy;
    TargetListBuf list;
    PartAction act;
    u32 mask;
    s32 i;

    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDbGetDef(&def, gGameDb, a0);
        CopyPartDef(&copy, &def);
        act = ((PartAction*)*(u8**)(gGameDb->data + 0x430))[second ? copy.action2 : copy.action1];
        TargetListInit(&list);
        mask = act.unk08;
        TargetListDecode(&list, &mask, copy.slot);
        for (i = 0; i < list.count; i++) {
            if (a1 == list.limbs[i]) {
                TargetListDestroy(&list, -1);
                return 1;
            }
        }
        TargetListDestroy(&list, -1);
    }
    return 0;
}

// The character of the fighter opposing the owner of the battle object a0 (Fighter +0x1C points
// 0xC48 bytes into the character); *side receives that fighter's index.
static u8* OpponentCharacter(u8* a0, s32* side) {
    u8* o = (*(ObjGetFn*)(*(u8**)a0 + 0xCC))(a0);
    u8* c = *(u8**)(*(u8**)(o + 0x24) + 0x1C);
    if (c != NULL) c -= 0xC48;
    u8* info = (*(ObjGetFn*)(*(u8**)c + 0xF0))(c);
    s32 s = 1 - *(s32*)(info + 0x44);
    u8* t = *(u8**)(((u8**)(gBattle + 0xA00))[s] + 0x1C);
    if (t != NULL) t -= 0xC48;
    *side = s;
    return t;
}

// 1 / sqrt, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

extern "C" {
// Shared body of SpawnAttachedParticleAtChild / SpawnOneParticleAtChild. desc is a spawn descriptor:
// u16 flags at +0 (bit 1 = a child slot index follows), u8 slot index at +2, u32 at +0 copied into
// the spawned event. The effect is posted to the owner and the owner's slot at +0x94 is updated.
static void SpawnParticleOnChildSlot(void* owner, u8* desc, u32 a2) {
    if (owner == NULL) return;
    s32 idx = -1;
    if (*(u16*)desc & 0x2) idx = *(u8*)(desc + 2);
    if (idx < 0) return;
    u8* ev = (u8*)EventPost(0x1A, owner);
    if (ev != NULL) {
        *(u32*)(ev + 0x4) = a2;
        *(s32*)(ev + 0x8) = 1;
        *(u32*)(ev + 0xC) = *(u32*)desc;
    }
    AttachedEffects_Start((u8*)owner + 0x94, (u32)idx, a2);
}

// Show/hide an entity: bit 2 of the sub-object's flags (+8) and of the entity state flags (+0x20).
static void EntitySetShown(u8* e, s32 shown) {
    GetFn getSub = *(GetFn*)(*(u8**)e + 0xC);
    if (shown) {
        if (getSub(e) != NULL) {
            u8* sub = (*(GetFn*)(*(u8**)e + 0xC))(e);
            *(s32*)(sub + 0x8) |= 2;
        }
        *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 2;
    } else {
        if (getSub(e) != NULL) {
            u8* sub = (*(GetFn*)(*(u8**)e + 0xC))(e);
            *(s32*)(sub + 0x8) &= 0xFFFFFFFD;
        }
        *(s32*)(*(u8**)(e + 0x4) + 0x20) &= 0xFFFFFFFD;
    }
}
}

// Resolves the child locator selected by spec (u16 flags at +0: bit 0 = bone index in byte +2,
// bit 1 = locator-table index in byte +2) into out (0x30 bytes; position at +0x24). False if
// the index is out of range / unset.
static BOOL GetChildLocator48(u8* ent, u8* spec, u8* out) {
    u16 flags = *(u16*)spec;
    s32 idx = (flags & 1) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(ent)) {
            Entity_GetBoneMatrix(ent, out, idx);
            return 1;
        }
        return 0;
    }
    idx = (flags & 2) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        u8* r = *(u8**)(ent + 0x98) + idx * 0xC8;
        for (s32 i = 0; i < 12; i++) *(f32*)(out + i * 4) = *(f32*)(r + 0x38 + i * 4);
        return 1;
    }
    return 0;
}

// Hash of the lightning effect name, computed once and cached in gLightningHashCache.
static u32 LightningHash48(void) {
    if ((s8)gLightningHashCached == 0) {
        gLightningHashCache = StringHash(gLightningEffectName);
        gLightningHashCached = 1;
    }
    return gLightningHashCache;
}

// Wraps an angle: clamp to +-2pi, fold into +-pi, clamp again (as the camera code does inline).
static f32 WrapAngle(f32 v) {
    if (v < lbl_805FEAD4) v = lbl_805FEAD4;
    else if (v > lbl_805FEAD8) v = lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = v + lbl_805FEAD8;
    else if (v > lbl_805FEAAC) v = v - lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = lbl_805FEAA8;
    else if (v > lbl_805FEAAC) v = lbl_805FEAAC;
    return v;
}

extern "C" {
// 0x800E5550
// Constructor: base init with kind 0x10, sets the vtable, zeroes the float block, scale = 1.
void CIPanner_Construct(u8* p) {
    CameraMode_Construct(p, 0x10);
    *(f32*)(p + 0x68) = 0.0f;
    *(void**)p = gCIPannerVtable;
    *(f32*)(p + 0x6C) = 0.0f;
    *(f32*)(p + 0x70) = 0.0f;
    *(f32*)(p + 0x74) = 0.0f;
    *(f32*)(p + 0x78) = 0.0f;
    *(f32*)(p + 0x7C) = 0.0f;
    *(f32*)(p + 0x80) = 0.0f;
    *(f32*)(p + 0x84) = 0.0f;
    *(f32*)(p + 0x88) = 0.0f;
    *(f32*)(p + 0x98) = 0.0f;
    *(f32*)(p + 0x9C) = 0.0f;
    *(f32*)(p + 0xA0) = 0.0f;
    *(u8*)(p + 0xA4) = 0;
    *(s32*)(p + 0x64) = 0;
    *(s32*)(p + 0x60) = 0;
    *(s32*)(p + 0x5C) = 0;
    *(s32*)(p + 0x58) = 0;
    *(f32*)(p + 0x44) = 1.0f;
}

// 0x800E59C0
// Free-look camera update: the stick turns yaw (+0x98, wrapped to +-pi and limited to the range
// at +0x68..+0x74), pitch (+0x9C) is limited, the velocity at +0x8C..+0x94 is smoothed and
// rotated by the view orientation into the position at +0x80. outDir gets the view direction and
// outPos the position pulled back 0.8 along it. Returns 0 if the enable byte at +0x54 is clear.
s32 CIPanner_Update(u8* p, f32* outPos, f32* outDir, f32 dt) {
    if (*(u8*)(p + 0x54) == 0) return 0;
    f32 yawIn = lbl_805FEA88;
    f32 pitchIn = yawIn;
    f32 vel[3];                 // sp+0xAC, +0xB0, +0xB4 (never filled by the stick, stay 0)
    vel[0] = lbl_805FEA88;
    vel[1] = lbl_805FEA88;
    vel[2] = lbl_805FEA88;
    f32 sx, sy;                 // sy is read but unused
    StickRead(*(s32*)(gScriptCtx + 0x38) * 16 + 0xE, &sx, &sy);
    if (*(u8*)(p + 0xA4) != 0) {
        sx = (*(f32*)(p + 0x98) < *(f32*)(p + 0xA0)) ? lbl_805FEAB4 : lbl_805FEAB8;
    }
    if (sx < lbl_805FEABC || lbl_805FEAC0 < sx) {
        yawIn = sx * GetSign10(gGame + 0xC448);
    }
    f32 maxPitch = lbl_805FEAC8;
    f32 yawStep = lbl_805FEAD0 * dt;
    f32 pitchStep = dt * lbl_805FEAC4;
    yawStep = lbl_805FEACC * yawStep;
    pitchStep = lbl_805FEACC * pitchStep;
    f32 dYaw = yawStep * yawIn;
    f32 dPitch = pitchIn * pitchStep;

    // Would the new yaw leave the allowed range? Then no turning this frame.
    f32 trial = WrapAngle(*(f32*)(p + 0x98) + dYaw);
    f32 c = cosf(trial) * cosf(*(f32*)(p + 0x9C));
    f32 lo = *(f32*)(p + 0x68);
    f32 hi = *(f32*)(p + 0x74);
    s32 outOfRange = 0;
    if (hi > lo) {
        if (c < lo || c > hi) outOfRange = 1;
    } else if (hi < lo) {
        if (c > lo || c < hi) outOfRange = 1;
    } else {
        outOfRange = 1;
    }
    if (outOfRange != 0) {
        dYaw = lbl_805FEA88;
        dPitch = dYaw;
    }

    f32 oldYaw = *(f32*)(p + 0x98);
    f32 newYaw = oldYaw + dYaw;
    *(f32*)(p + 0x98) = newYaw;
    newYaw = WrapAngle(newYaw);
    *(f32*)(p + 0x98) = newYaw;
    if (*(u8*)(p + 0xA4) != 0) {
        f32 target = *(f32*)(p + 0xA0);
        if ((oldYaw > target && newYaw <= target) || (oldYaw < target && *(f32*)(p + 0x98) >= target)) {
            *(f32*)(p + 0x98) = *(f32*)(p + 0xA0);
        }
    }

    f32 pitch = *(f32*)(p + 0x9C) + dPitch;
    f32 pitchMax = lbl_805FEACC * maxPitch;
    *(f32*)(p + 0x9C) = pitch;
    if (pitch >= pitchMax) pitch = pitchMax;
    f32 pitchMin = lbl_805FEACC * -maxPitch;
    *(f32*)(p + 0x9C) = pitch;
    if (pitch <= pitchMin) pitch = pitchMin;
    *(f32*)(p + 0x9C) = pitch;

    // Smooth the velocity toward the (scaled) stick velocity.
    f32 scale = lbl_805FEADC;
    f32 blend;
    vel[0] = vel[0] * scale;
    vel[1] = vel[1] * scale;
    vel[2] = vel[2] * scale;
    blend = lbl_805FEAE0 * dt;
    for (s32 i = 0; i < 3; i++) {
        f32 cur = *(f32*)(p + 0x8C + i * 4);
        if (fabsf(vel[i]) < fabsf(cur)) {
            *(f32*)(p + 0x8C + i * 4) = vel[i];
        } else {
            *(f32*)(p + 0x8C + i * 4) = (blend * vel[i]) + ((lbl_805FEA8C - blend) * cur);
        }
    }

    f32 s1 = sinf(*(f32*)(p + 0x98));
    f32 c1 = cosf(*(f32*)(p + 0x98));
    f32 s2 = sinf(*(f32*)(p + 0x9C));
    f32 c2 = cosf(*(f32*)(p + 0x9C));
    outDir[2] = s2;
    outDir[0] = c1 * c2;
    outDir[1] = s1 * c2;

    f32 up[3];
    up[0] = lbl_805FEA88;
    up[1] = lbl_805FEA88;
    up[2] = lbl_805FEA8C;
    f32 v[3];
    v[0] = *(f32*)(p + 0x8C) * dt;
    v[1] = *(f32*)(p + 0x90) * dt;
    v[2] = *(f32*)(p + 0x94) * dt;
    f32 q[4];
    fn_801458B0(q, outDir, up);

    // Rotate v by the quaternion q (q * v * conj(q)) and add it to the position.
    f32 zero = lbl_805FEA88;
    f32 q0 = q[0], q1 = q[1], q2 = q[2], q3 = q[3];
    f32 nq0 = -q0, nq1 = -q1, nq2 = -q2;
    f32 t6 = ((q1 * v[2]) + ((q3 * v[0]) + (q0 * zero))) - (q2 * v[1]);
    f32 t5 = (q2 * v[0]) + ((q1 * zero) + ((q3 * v[1]) - (q0 * v[2])));
    f32 t3 = (((q3 * zero) - (q0 * v[0])) - (q1 * v[1])) - (q2 * v[2]);
    f32 t4 = (q2 * zero) + (((q3 * v[2]) + (q0 * v[1])) - (q1 * v[0]));
    f32 rx = ((t5 * nq2) + ((t3 * nq0) + (t6 * q3))) - (t4 * nq1);
    f32 ry = (t4 * nq0) + ((t5 * q3) + ((t3 * nq1) - (t6 * nq2)));
    f32 rz = (t4 * q3) + (((t3 * nq2) + (t6 * nq1)) - (t5 * nq0));
    f32 px = *(f32*)(p + 0x80) + rx;
    f32 py = *(f32*)(p + 0x84) + ry;
    f32 pz = *(f32*)(p + 0x88) + rz;
    *(f32*)(p + 0x84) = py;
    *(f32*)(p + 0x80) = px;
    *(f32*)(p + 0x88) = pz;

    f32 back = lbl_805FEAB0;
    outPos[0] = px - (outDir[0] * back);
    outPos[1] = py - (outDir[1] * back);
    outPos[2] = pz - (outDir[2] * back);
    return 1;
}

// 0x800E6188
// Flags the panner (+0xA4) to return to zero.
void CIPannerReturnToZero(u32 /*0x17*/ a0) {
    *(u8*)(NodeRef_GetZoneObject(a0) + 0xA4) = 1;
}
}

// 0x800E6934
void HideQuestCounter(void) {
    if (*((u8*)gQuestCounterState + 0x1D) == 0) return;
    UIEvent_SendToScreen(0xA737B200u, 0xDB1E4D0Cu);
}

// Platform tests.
// 0x800E75E0
s32 IsPS2(void) { return 0; }

// 0x800E7660
s32 IsCoopGame(void) { return 0; }

// 0x800E76A0
s32 GetDifficultyLevel(void) {
    s32 v = *(s32*)(gGame + 0x10000 - 0x3BA4);
    if (v < 0) return 1;
    if (v <= 3) return v;
    return 1;
}

// 0x800E76C8
void TestWire(u32 a3) {}

extern "C" {
// 0x800E76CC
// Identity on a pointer.
void* GetTHIS(void* a0) {
    return a0;
}

// 0x800E76D0
// Script PlayMovie: in mode 0 queues the movie whose name is the text of id a0; in mode 3
// (when NetDriver_IsServerOrOffline) builds a movie request for the PlayMovie script function and hands it to
// the camera object.
void PlayMovie(u32 /*0x11*/ a0) {
    switch (NetScriptCall_GetMode()) {
    case 0:
        QueueMovie(GetText((s32)a0), 0);
        return;
    case 3:
        if (NetDriver_IsServerOrOffline() != 0) {
            u8 request[0x18];
            if (gPlayMovieScriptIndex == 0) {
                gPlayMovieScriptIndex = fn_801DC9B0((void*)(uintptr_t)kHashPlayMovie);
            }
            NetScriptCall_Init(request, gPlayMovieScriptIndex, (s32)a0);
            NetScriptCall_Queue(gScriptCtx, request);
        }
        return;
    }
}
}

// 0x800E7860
void SkipFrameRender(s32 a3) { gSkipRenderFrames = a3; }

extern "C" {
// 0x800E7868
// Tail-calls slot 0x94 of the camera controller (level info block +4) with the controller as argument.
void WarpCamera(void) {
    u8* cam = *(u8**)(gScriptCtx + 0x4);
    (*(void (**)(u8*))(*(u8**)cam + 0x94))(cam);
}

// 0x800E7B34
// Camera shake with strengths a2/a3/a4 for objects within radius a1 of the camera node: queues
// event 0x25 when the camera is in event mode, otherwise calls the camera's three shake setters.
void PositionalCameraShake(void* a0, f32 a1, f32 a2, f32 a3, f32 a4) {
    if (NetDriver_IsServerOrOffline() == 0) return;
    u8* pos = *(u8**)((u8*)a0 + 0x4);
    u8* cam = *(u8**)(*(u8**)(gGame + 0xD614) + 0x4);
    f32 dx = *(f32*)(pos + 0x0) - *(f32*)(cam + 0x0);
    f32 dy = *(f32*)(pos + 0x4) - *(f32*)(cam + 0x4);
    f32 dz = *(f32*)(pos + 0x8) - *(f32*)(cam + 0x8);
    if (!((dz * dz) + ((dx * dx) + (dy * dy)) < (a1 * a1))) return;
    if (*(u32*)(cam + 0x20) & 0x04000000) {
        u8* ev = (u8*)EventPost(0x25, a0);
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = a2;
            *(f32*)(ev + 0x8) = a3;
            *(f32*)(ev + 0xC) = a4;
        }
    } else {
        u8* camObj = *(u8**)(gScriptCtx + 0x4);
        (*(CamSetFn*)(*(u8**)camObj + 0xA0))(camObj, a2);
        camObj = *(u8**)(gScriptCtx + 0x4);
        (*(CamSetRetFn*)(*(u8**)camObj + 0xA8))(camObj, a3);
        camObj = *(u8**)(gScriptCtx + 0x4);
        (*(CamSetFn*)(*(u8**)camObj + 0xA4))(camObj, a4);
    }
}
}

// Empty callbacks and constant returns.
// 0x800E8238
void Pause(void) {
}

// 0x800E823C
void Unpause(void) {
}

extern "C" {
// 0x800E8278
// Resets an entity for respawn: clears state flags, posts event 0x64, clears bit 2 of its
// controller flags and bumps the respawn counter (and the world counter for flagged entities).
void RespawnEntity(void* a0) {
    u8* e = (u8*)a0;
    ScopedLock lock;
    if (*(s32*)(*(u8**)(e + 0x4) + 0x20) & 3) {
        ScopedLockCtor(&lock);
        (*(void (**)(void*, s32))(*(u8**)e + 0x18))(e, 1);
        ScopedLockDtor(&lock, -1);
    }
    if (!(*(s32*)(*(u8**)(e + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x64, e);
        if (ev != NULL) *(s32*)(ev + 0x4) = 0;
    }
    if ((*(u8* (**)(void*))(*(u8**)e + 0xC))(e) != NULL) {
        u8* c = (*(u8* (**)(void*))(*(u8**)e + 0xC))(e);
        *(s32*)(c + 0x8) &= ~2;
    }
    u8* st = *(u8**)(e + 0x4);
    *(s32*)(st + 0x20) &= 0xFFFDF8FC;
    st = *(u8**)(e + 0x4);
    *(s32*)(st + 0x20) |= 0x20000;
    *(u8*)(*(u8**)(e + 0x4) + 0x35) = 0;
    st = *(u8**)(e + 0x4);
    s32 n = *(s32*)(st + 0x28);
    if (n > 0x3E8) {
        *(s32*)(st + 0x28) = n + 1;
        if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) *(s32*)(gWorldState + 0xE4) += 1;
    }
}
}

// 0x800E8424
void SetEntityHealth(void* a3, f32 f1) {
    // the entity keeps a pointer to its data at +4; the health is the float at +0x24 of that data
    u8* data = *(u8**)((u8*)a3 + 4);
    *(f32*)(data + 0x24) = f1;
}

// 0x800E8430
f32 GetEntityHealth(void* a3) {
    // the entity keeps a pointer to its data at +4; the health is the float at +0x24 of that data
    u8* data = *(u8**)((u8*)a3 + 4);
    return *(f32*)(data + 0x24);
}

// 0x800E843C
void SetEntityMaxHealth(void* a3, f32 f1) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) {
        *(f32*)((u8*)a3 + 0x5F4) = f1;
        return;
    }
    if (flags & 0x40) {
        *(f32*)((u8*)a3 + 0x158) = f1;
    }
}

extern "C" {
// 0x800E8464
// Shows or hides an entity; entities with state flag 0x2000 also toggle byte +0xC87.
void SetEntityVisibility(void* a0, s32 a1) {
    u8* e = (u8*)a0;
    if (e != NULL) EntitySetShown(e, a1 != 0);
    if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000) {
        if (a1 != 0) {
            *(u8*)(e + 0xC87) = 0;
            EntitySetShown(e, 1);
        } else {
            *(u8*)(e + 0xC87) = 1;
            EntitySetShown(e, 0);
        }
    }
}
}

// Entities and registers.
// 0x800E8600
void SetEntityAggressive(void* a3, u32 a4) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x20)) return;
    *((u8*)a3 + 0xBDF) = (a4 != 0);
}

// 0x800E862C
void SetEntitySpeed(void* a3, f32 f1) {
    if (a3 == 0) return;
    *(f32*)((u8*)a3 + 0x9F4) = f1;
}

// 0x800E863C
f32 GetEntityMaxHealth(void* a3) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) return *(f32*)((u8*)a3 + 0x5F4);
    if (flags & 0x40) return *(f32*)((u8*)a3 + 0x158);
    return lbl_805FEB0C;
}

// 0x800E8714
u32 GetCurAnimDef(u32 a3) {
    return *(u32*)(*(u8**)((u8*)(uintptr_t)a3 + 0x84) + 0x2C);
}

extern "C" {
// 0x800E8720
s32 IsEntityOfType(void* a0, u32 a1) {
    u32 n = a1 & 63;   // slw takes six bits of the shift amount; 32..63 give 0
    return n < 32 && (*(u32*)(*(u8**)((u8*)a0 + 0x4) + 0x1C) & (1U << n)) != 0;
}
}

// 0x800E8744
s32 IsEntityOfSubtype(void* a3, u32 a4) {
    u8* t = *(u8**)((u8*)a3 + 0x9C);
    u32 v = (t != 0) ? *(u32*)(t + 8) : 0;
    return v == a4;
}

extern "C" {
// 0x800E8944
// Spawns a database monster at a node of group a2 (looked up via ObjDbPickFreeNodeInGroup), returning the
// node id (0 when nothing was spawned); registers a spawn record like SpawnDatabaseMonsterAtNode.
u32 SpawnDatabseMonsterAtNodeGroup(void* a0, u32 a1, s32 a2, s32 a3, s32 a4) {
    u8* e = (u8*)a0;
    u8 rec[0x28];
    s32 node = 0;
    if ((*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) && *(s32*)(gGame + 0xFE0) == 0) {
        node = ObjDbPickFreeNodeInGroup(gObjDb, a2);
        if (node != 0) {
            SpawnDatabaseMonsterAtNode(e, a1, (u32)node, a3, a4);
            if (WorldGetPhase(gGame + 0xD5F0) == 2 && a3 >= 0 && a4 >= 0) {
                SpawnRecord_Init((s32*)rec);
                *(s32*)(rec + 0x0) = *(s32*)(e + 0x2C);
                *(u32*)(rec + 0x1C) = a1;
                *(s32*)(rec + 0x18) = -1;
                *(s32*)(rec + 0x8) = a2;
                *(f32*)(rec + 0xC) = (f32)a3;
                *(f32*)(rec + 0x10) = (f32)a4;
                *(u8*)(rec + 0x20) = 0;
                SpawnTableUpsert((s32*)rec, (f32)a3);
            }
        }
    }
    return (u32)node;
}

// 0x800E8A6C
// Spawns a random monster at a node of group a2 (looked up via ObjDbPickFreeNodeInGroup), returning the node
// id (0 when nothing was spawned); registers a spawn record like SpawnRandomMonsterAtNode.
u32 SpawnRandomMonsterAtNodeGroup(void* a0, u32 a1, s32 a2, s32 a3, s32 a4) {
    u8* e = (u8*)a0;
    u8 rec[0x28];
    s32 node = 0;
    if ((*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) && *(s32*)(gGame + 0xFE0) == 0) {
        node = ObjDbPickFreeNodeInGroup(gObjDb, a2);
        if (node != 0) {
            SpawnRandomMonsterAtNode(e, a1, (u32)node, a3, a4);
            if (WorldGetPhase(gGame + 0xD5F0) == 2 && a3 >= 0 && a4 >= 0) {
                SpawnRecord_Init((s32*)rec);
                *(s32*)(rec + 0x0) = *(s32*)(e + 0x2C);
                *(s32*)(rec + 0x1C) = -1;
                *(u32*)(rec + 0x18) = a1;
                *(s32*)(rec + 0x8) = a2;
                *(f32*)(rec + 0xC) = (f32)a3;
                *(f32*)(rec + 0x10) = (f32)a4;
                *(u8*)(rec + 0x20) = 0;
                SpawnTableUpsert((s32*)rec, (f32)a3);
            }
        }
    }
    return (u32)node;
}

// 0x800E8B94
// Places entity a0 (flagged 0x2000, when gGame+0xFE0 is 0) at node a2 of the object db: moves it
// there, clears its velocity, sets mode 3 and refreshes it with a1, and registers a spawn record
// (a3/a4 as floats) when both are non-negative in phase 2.
void SpawnRandomMonsterAtNode(void* a0, u32 a1, u32 a2, s32 a3, s32 a4) {
    u8* e = (u8*)a0;
    u8 ref[0x404];
    u8 rec[0x28];
    if (!(*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000) || *(s32*)(gGame + 0xFE0) != 0) return;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x100;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) &= 0xFFFFFF7F;
    *(s32*)(*(u8**)(e + 0x4) + 0x28) = 1;
    u8* src = ObjDbLookup(gObjDb, (s32)a2);
    memcpy(ref, src, 0x404);
    Vec3* pos = PathGetPosition((PathFollower*)ref);
    f32 x = pos->x, y = pos->y, z = pos->z;
    EventSend(gEventMgr, e, NULL, 0x337AADAAu, 0, 0, 1, 0);
    *(f32*)(e + 0xC8) = x;
    *(f32*)(e + 0xCC) = y;
    *(f32*)(e + 0xD0) = z;
    *(f32*)(e + 0xD4) = lbl_805FEB0C;
    *(f32*)(e + 0xD8) = lbl_805FEB0C;
    *(f32*)(e + 0xDC) = lbl_805FEB0C;
    u8* st = *(u8**)(e + 0x4);
    *(f32*)(st + 0x0) = x;
    *(f32*)(st + 0x4) = y;
    *(f32*)(st + 0x8) = z;
    CharacterBindNearestNode(e);
    *(s32*)(e + 0x880) = 3;
    if ((*(s32 (**)(void*))(*(u8**)e + 0xF0))(e) == 0) CharacterSetRandomMonster(e, (s32)a1, 0);
    for (s32 i = 0; i < 5; i++) {
        PartInstance* part = *(PartInstance**)(e + 0x89C + i * 4);
        if (part != NULL) PartGetCurrentHealth((u8*)part);
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 2 && a3 >= 0 && a4 >= 0) {
        SpawnRecord_Init((s32*)rec);
        *(s32*)(rec + 0x0) = *(s32*)(e + 0x2C);
        *(u32*)(rec + 0x18) = a1;
        *(s32*)(rec + 0x1C) = -1;
        *(s32*)(rec + 0x8) = 0;
        *(u32*)(rec + 0x4) = a2;
        *(f32*)(rec + 0xC) = (f32)a3;
        *(f32*)(rec + 0x10) = (f32)a4;
        *(u8*)(rec + 0x20) = 0;
        SpawnTableUpsert((s32*)rec, (f32)a3);
    }
    ObjRefDtor(ref, -1);
}

// 0x800E8E00
// Places entity a0 at node a1 of the object db (phase 2 only, when gGame+0xFE0 is 0): moves it
// there, clears its velocity and registers a spawn record (a2/a3 as floats, when both >= 0).
// Flagged (0x10) entities also get byte +0x6B8 set, path-length field +0x9D8 and (for one
// particular type) their path paused.
void SpawnMonsterAtNode(void* a0, u32 a1, s32 a2, s32 a3) {
    u8* e = (u8*)a0;
    u8 ref[0x404];
    u8 rec[0x28];
    if (WorldGetPhase(gGame + 0xD5F0) != 2) return;
    if (*(s32*)(gGame + 0xFE0) != 0) return;
    u8* src = ObjDbLookup(gObjDb, (s32)a1);
    memcpy(ref, src, 0x404);
    Vec3* pos = PathGetPosition((PathFollower*)ref);
    f32 x = pos->x, y = pos->y, z = pos->z;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x100;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) &= 0xFFFFFF7F;
    *(s32*)(*(u8**)(e + 0x4) + 0x28) = 1;
    EventSend(gEventMgr, e, NULL, 0x337AADAAu, 0, 0, 1, 0);
    *(f32*)(e + 0xC8) = x;
    *(f32*)(e + 0xCC) = y;
    *(f32*)(e + 0xD0) = z;
    *(f32*)(e + 0xD4) = lbl_805FEB0C;
    *(f32*)(e + 0xD8) = lbl_805FEB0C;
    *(f32*)(e + 0xDC) = lbl_805FEB0C;
    u8* st = *(u8**)(e + 0x4);
    *(f32*)(st + 0x0) = x;
    *(f32*)(st + 0x4) = y;
    *(f32*)(st + 0x8) = z;
    if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) {
        *(u8*)(e + 0x6B8) = 1;
        CharacterBindNearestNode(e);
        if (fn_800D59D4(ref) > 0) *(s32*)(e + 0x9D8) = fn_800D59D4(ref);
        if (*(u32*)(e + 0x6B4) == 0x0957DD45u) PathSetPaused(*(PathFollower**)(e + 0xA00), 1);
    }
    if ((*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000) &&
        (*(s32 (**)(void*))(*(u8**)e + 0xF0))(e) == 0) {
        CharacterSetPresetMonster(e, 1, 0);
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 2 && a2 >= 0 && a3 >= 0) {
        SpawnRecord_Init((s32*)rec);
        *(s32*)(rec + 0x0) = *(s32*)(e + 0x2C);
        *(s32*)(rec + 0x1C) = -1;
        *(s32*)(rec + 0x18) = -1;
        *(s32*)(rec + 0x8) = 0;
        *(u32*)(rec + 0x4) = a1;
        *(f32*)(rec + 0xC) = (f32)a2;
        *(f32*)(rec + 0x10) = (f32)a3;
        *(u8*)(rec + 0x20) = 0;
        SpawnTableUpsert((s32*)rec, (f32)a2);
    }
    ObjRefDtor(ref, -1);
}

// 0x800E909C
// Places an entity at path node a2 (only in phase 2, for flagged entities when gGame+0xFE0 is 0):
// moves it there, resets its velocity, refreshes it and registers a spawn record (a3/a4 as floats).
void SpawnDatabaseMonsterAtNode(void* a0, u32 a1, u32 a2, s32 a3, s32 a4) {
    u8* e = (u8*)a0;
    u8 ref[0x404];
    u8 rec[0x28];
    if (WorldGetPhase(gGame + 0xD5F0) != 2) return;
    if (!(*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10)) return;
    if (*(s32*)(gGame + 0xFE0) != 0) return;
    PortLog("monster spawn: node %d monster 0x%X frame %d", (s32)a2, a1, PortFrameCount());
    u8* src = ObjDbLookup(gObjDb, (s32)a2);
    memcpy(ref, src, 0x404);
    Vec3* pos = PathGetPosition((PathFollower*)ref);
    f32 x = pos->x, y = pos->y, z = pos->z;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x100;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) &= 0xFFFFFF7F;
    *(s32*)(*(u8**)(e + 0x4) + 0x28) = 1;
    EventSend(gEventMgr, e, NULL, 0x337AADAAu, 0, 0, 1, 0);
    *(f32*)(e + 0xC8) = x;
    *(f32*)(e + 0xCC) = y;
    *(f32*)(e + 0xD0) = z;
    *(f32*)(e + 0xD4) = 0.0f;
    *(f32*)(e + 0xD8) = 0.0f;
    *(f32*)(e + 0xDC) = 0.0f;
    u8* st = *(u8**)(e + 0x4);
    *(f32*)(st + 0x0) = x;
    *(f32*)(st + 0x4) = y;
    *(f32*)(st + 0x8) = z;
    CharacterBindNearestNode(e);
    if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000) {
        if ((*(s32 (**)(void*))(*(u8**)e + 0xF0))(e) == 0) CharacterSetPresetMonster(e, (s32)a1, 0);
        for (s32 i = 0; i < 5; i++) {
            PartInstance* part = *(PartInstance**)(e + 0x89C + i * 4);
            if (part != NULL) PartGetCurrentHealth((u8*)part);
        }
        if (WorldGetPhase(gGame + 0xD5F0) == 2 && a3 >= 0 && a4 >= 0) {
            SpawnRecord_Init((s32*)rec);
            *(s32*)(rec + 0x0) = *(s32*)(e + 0x2C);
            *(s32*)(rec + 0x8) = 0;
            *(s32*)(rec + 0x18) = -1;
            *(u32*)(rec + 0x1C) = a1;
            *(u32*)(rec + 0x4) = a2;
            *(f32*)(rec + 0xC) = (f32)a3;
            *(f32*)(rec + 0x10) = (f32)a4;
            *(u8*)(rec + 0x20) = 0;
            SpawnTableUpsert((s32*)rec, (f32)a3);
        }
    }
    ObjRefDtor(ref, -1);
}

// 0x800E936C
// For the player's fighter group, sets each limb's mode (3 unless CharacterGetPartHealth returns <= 0, then
// 2) on every present limb except index 1, then starts the reaction.
void PlayPlayerAttackAnimation(void) {
    u8* fighters = *(u8**)(gGame + 0xD614);
    if (fighters != NULL) {
        s32 mode = 3;
        if (CharacterGetPartHealth(fighters, 3) <= 0) mode = 2;
        for (s32 i = 0; i < 5; i++) {
            u8* limb = *(u8**)(fighters + 0xC50 + i * 4);
            if (limb != NULL && i != 1) LimbPlayReactionNamed(limb, 1, mode, 0);
        }
        CharacterStartReaction(fighters);
    }
}

// 0x800E9494
// Starts the monster's attack animation: every limb except slot 1 gets its reaction restarted with
// mode 3 (2 when the fighter's slot 3 health is 0 or less), then the character reaction starts.
void PlayMonsterAttackAnimation(u32 /*0x55*/ a0) {
    u8* fighter = (u8*)a0;
    if (fighter == NULL) return;
    s32 mode = 3;
    if (CharacterGetPartHealth(fighter, 3) <= 0) mode = 2;
    for (s32 i = 0; i < 5; i++) {
        u8* limb = *(u8**)(fighter + 0xC50 + i * 4);
        if (limb != NULL && i != 1) LimbPlayReactionNamed(limb, 1, mode, 0);
    }
    CharacterStartReaction(fighter);
}

// 0x800E959C
// No NULL check in the asm: dispatches through a0's vtable at 0xA8 with flag (a2 != 0).
void PlayEntitySoundGroupFX(void* a0, u32 a1, u32 /*0x06*/ a2) {
    (*(SoundGroupFn4*)(*(u8**)a0 + 0xA8))(a0, a1, a2 != 0, 0);
}
}

// 0x800E9638
void StopVoiceSFX(u32 a3) {
    if (a3 == 0) return;
    if (*(u8*)((u8*)(uintptr_t)a3 + 5) & 1) return;
    SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a3);
}

// 0x800E9658
void PrintTest(void) {
}

// 0x800E965C
s32 GetCurrentController(void) {
    return *(s32*)(gScriptCtx + 0x38);
}

// 0x800E96A0
s32 IsEntityInstance(void* a3, void* a4) {
    if (a3 == 0 || a4 == 0) return 0;
    return *(u32*)((u8*)a3 + 0x2C) == *(u32*)((u8*)a4 + 0x2C);
}

// Game state cells.
// 0x800E9720
void ResetSpawnDelay(void) {
    *(f32*)(gGame + 0x18) = *(f32*)(gWorldState + 8);
}

// 0x800E973C
void SetSpawnPriority(u32 a3, BOOL a4) {
    *(s32*)((u8*)(uintptr_t)a3 + 0x864) = a4;
}

extern "C" {
// 0x800E9744
void SpawnParticleAtJunction(u32 a0, u32 a1) {
    if (WorldGetPhase(gGame + 0xD5F0) != 2) return;
    u8* obj = ObjDbLookup(gObjDb, (s32)a1);
    // Copy the 0x408-byte object block (word by word) onto the stack.
    u32 words[0x102];
    for (s32 off = 0; off <= 0x400; off += 4) *(u32*)((u8*)words + off) = *(u32*)(obj + off);
    Vec3* p = PathGetPosition((PathFollower*)words);
    f32 pos[3] = { p->x, p->y, p->z };
    PathSpawnNodeEffect((u8*)words, (s32)a0, pos);
    ObjRefDtor((u8*)words, -1);
}

// 0x800E9818
// When the world is in phase 2, copies the object at a1 and runs PathKillNodeEffect on it for junction a0.
void KillParticleAtJunction(u32 a0, u32 a1) {
    s32 ref[0x101];  // 0x404-byte object copy
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* rec = ObjDbLookup(gObjDb, (s32)a1);
        for (s32 i = 0; i < 0x101; i++) ref[i] = ((s32*)rec)[i];
        PathKillNodeEffect((u8*)ref, (s32)a0);
        ObjRefDtor((u8*)ref, -1);
    }
}

// 0x800E98C8
// Spawns effect a2 at a child locator of entity a0. The spec a1 selects the locator: u16 flags at
// +0 (bit 0: bone index in byte +2, bit 1: entity locator-table index in byte +2).
void SpawnParticleAtChild(void* a0, u32 a1, u32 a2) {
    u8 loc[0x30];
    if (GetChildLocator48((u8*)a0, (u8*)(uintptr_t)a1, loc)) {
        f32 pos[4];
        pos[0] = *(f32*)(loc + 0x24);
        pos[1] = *(f32*)(loc + 0x28);
        pos[2] = *(f32*)(loc + 0x2C);
        pos[3] = lbl_805FEB0C;
        SpawnEffectAt(gParticleEffectMgr, a2, pos, 0);
    }
}
}

// 0x800E9A30
void RemoveAllParticles(void) {
    ParticleEffectMgr_DetachAll(gParticleEffectMgr);
}

extern "C" {
// 0x800E9A3C
void SpawnOneParticleAtChild(void* a0, u32 a1, u32 a2, s32 a3) {
    (void)a3;
    SpawnParticleOnChildSlot(a0, (u8*)(uintptr_t)a1, a2);
}

// 0x800E9AE4
void SpawnAttachedParticleAtChild(void* a0, u32 a1, u32 a2) {
    SpawnParticleOnChildSlot(a0, (u8*)(uintptr_t)a1, a2);
}

// 0x800E9B8C
void UnspawnAttachedParticleAtChild(void* a0, u32 a1) {
    u8* p = (u8*)(uintptr_t)a1;
    s32 idx;
    u8* ev;

    if (a0 == NULL) {
        return;
    }
    if (*(u16*)p & 2) {
        idx = *(u8*)(p + 2);
    } else {
        idx = -1;
    }
    if (idx >= 0) {
        ev = (u8*)EventPost(0x1A, a0);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = 0;
            *(s32*)(ev + 0x8) = 3;
            *(s32*)(ev + 0xC) = *(s32*)p;
        }
        fn_801ECD1C((u8*)a0 + 0x94, idx, 0);
    }
}

// 0x800E9C2C
// Spawns effect a1 at a random point on a random bone segment of entity a0: picks a bone index
// (rand % count), walks back to the nearest earlier bone whose flag bit 0 is set (else bone 0)
// and interpolates between the two positions with a uniform random fraction.
void SpawnParticleOnSkeleton(void* a0, u32 a1) {
    u8* e = (u8*)a0;
    if (*(u8**)(e + 0xA0) == NULL) return;
    s32 count = *(s32*)(**(u8***)(e + 0xA0) + 0x8);
    s32 idx = rand() % count;
    s32 parent = idx - 1;
    s32 off = parent * 8;
    s32 ctr = parent;
    u8* bones = **(u8***)(e + 0xA0);
    if (parent > 0) {
        for (;;) {
            u8* ent = *(u8**)(bones + 0xC) + off;
            if (*(u32*)(ent + 0x4) & 1) break;
            off -= 8;
            parent -= 1;
            ctr -= 1;
            if (ctr == 0) { parent = 0; break; }
        }
    } else {
        parent = 0;
    }
    u8 loc[0x30];
    Entity_GetBoneMatrix(e, loc, idx);
    f32 a[3] = {*(f32*)(loc + 0x24), *(f32*)(loc + 0x28), *(f32*)(loc + 0x2C)};
    Entity_GetBoneMatrix(e, loc, parent);
    f32 b[3] = {*(f32*)(loc + 0x24), *(f32*)(loc + 0x28), *(f32*)(loc + 0x2C)};
    f32 t = lbl_805FEB0C + lbl_805FEB04 * (lbl_805FEB1C * (f32)RandomU32());   // 0 + 1.0 * (2^-32 * r)
    f32 d0 = b[0] - a[0];
    f32 d1 = b[1] - a[1];
    f32 d2 = b[2] - a[2];
    f32 pos[4];
    pos[0] = a[0] + d0 * t;
    pos[1] = a[1] + d1 * t;
    pos[2] = a[2] + d2 * t;
    pos[3] = lbl_805FEB0C;
    SpawnEffectAt(gParticleEffectMgr, a1, pos, 0);
}

// 0x800EA3F8
// Spawns a projectile (object a2 via SpawnHelper) at a child locator of entity a0 (spec a1, as in
// SpawnParticleAtChild), aimed by Projectile_GetLaunchDirection. For two special projectile hashes the velocity is
// scaled by a lob speed computed from the target when the shooter has the matching flag.
void SpawnProjectileAtChild(void* a0, u32 a1, u32 a2, u32 a3) {
    u8* e = (u8*)a0;
    u8 loc[0x30];
    if (!GetChildLocator48(e, (u8*)(uintptr_t)a1, loc)) return;
    u8* proj = (u8*)SpawnHelper((void*)(uintptr_t)a2, 0);
    if (proj == NULL) return;
    f32 vel[4];
    Projectile_GetLaunchDirection(vel, e, loc, a3);
    if (a3 == 0xCEFC060Eu && (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x20)) {
        if (*(s32*)(e + 0xA08) & 8) {
            u8* d = *(u8**)(proj + 0x228);
            f32 speed = ComputeLobSpeed((const Vec3*)(loc + 0x24), (const Vec3*)(e + 0xB88), lbl_805FEB38, -*(f32*)(d + 0xD4));
            if (speed > lbl_805FEB0C) {
                vel[0] *= speed;
                vel[1] *= speed;
                vel[2] *= speed;
                Prop_OnHit(proj, loc + 0x24, vel, e, 0, 0x4000, 0x4000);
                return;
            }
        }
    } else if (a3 == 0xC2C3D0ACu && (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x40)) {
        u8* tgt = *(u8**)(e + 0x18C);
        f32 speed = ComputeLobSpeed((const Vec3*)(loc + 0x24), *(const Vec3**)(tgt + 0x4), lbl_805FEB38,
                                    -*(f32*)(*(u8**)(proj + 0x228) + 0xD4));
        if (speed > lbl_805FEB0C) {
            vel[0] *= speed;
            vel[1] *= speed;
            vel[2] *= speed;
            Prop_OnHit(proj, loc + 0x24, vel, e, 0, 0x4000, 0x4000);
            return;
        }
    }
    Prop_OnHit(proj, loc + 0x24, vel, e, 0, 0, 0);
}

// 0x800EA6A8
// Script callback FireShot: fires a projectile from the shooter's locator at the target with a random
// spread (a3, scaled by the difficulty) and a lead time a4 (also scaled by the difficulty).
void FireShot(void* a0, u32 /*0x30*/ a1, u32 /*0x38*/ a2, f32 a3, f32 a4) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    u8* target = (u8*)(uintptr_t)a2;
    f32 spread = a3;
    f32 lead = a4;
    f32 loc[12];
    if (gIgcMode != 0) return;
    if (ResolveLocator(obj, ref, loc) == 0) return;
    u8* shot = SpawnShot(obj, ref, target);
    if (shot == NULL) return;
    s32 diff = *(s32*)(gGame + 0xC45C);
    if (!(diff >= 0 && diff <= 3)) diff = 1;
    switch (diff) {
    case 0: lead = 1.0f + (1.25f * (lead - 1.0f)); break;
    case 1: lead = 1.0f + (lead - 1.0f); break;
    case 2: lead = 1.0f + (0.75f * (lead - 1.0f)); break;
    case 3: lead = 1.0f + (0.66f * (lead - 1.0f)); break;
    }
    f32 tgt[3];
    PredictTargetPos(target, (Seeker*)obj, *(Mover**)(shot + 0x248), (Vec3*)tgt, lead);
    diff = *(s32*)(gGame + 0xC45C);
    if (!(diff >= 0 && diff <= 3)) diff = 1;
    switch (diff) {
    case 0: spread *= 1.25f; break;
    case 2: spread *= 0.75f; break;
    case 3: spread *= 0.66f; break;
    }
    f32 ox = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    f32 oy = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    f32 oz = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    if (oz < 0.0f) oz = oz * -1.0f;
    f32 tx = tgt[0] + ox;
    f32 ty = tgt[1] + oy;
    f32 tz = tgt[2] + oz;
    f32 dx = tx - loc[9];
    f32 dy = ty - loc[10];
    f32 dz = tz - loc[11];
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    f32 dir[3];
    if (len2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    Prop_OnHit(shot, (u8*)&loc[9], dir, obj, 0, 0, 0);
}

// 0x800EAB70
// Script callback FireShotAtFeet: picks a locator on the shooter (by index or by name slot), spawns
// the projectile object and fires it at the target's feet with a random spread.
void FireShotAtFeet(void* a0, u32 /*0x30*/ a1, u32 /*0x38*/ a2, f32 a3, f32 a4) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    u8* target = (u8*)(uintptr_t)a2;
    f32 loc[12];
    if (gIgcMode != 0) return;
    u16 flags = *(u16*)ref;
    s32 idx;
    if (flags & 1) idx = *(u8*)(ref + 2);
    else idx = -1;
    s32 have;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)loc, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 idx2;
        if (flags & 2) idx2 = *(u8*)(ref + 2);
        else idx2 = -1;
        if (idx2 != -1) {
            have = 1;
            u8* src = *(u8**)(obj + 0x98) + idx2 * 0xC8;
            for (s32 i = 0; i < 12; i++) loc[i] = *(f32*)(src + 0x38 + i * 4);
        } else {
            have = 0;
        }
    }
    if (have == 0) return;
    s32 spawnArg = 0;
    s32 objFlags = *(s32*)(*(u8**)(obj + 4) + 0x1C);
    s32 refId = *(s32*)ref;
    if (objFlags & 0x20) {
        spawnArg = *(s32*)(obj + 0xA14);
    } else if (objFlags & 0x40) {
        *(s32*)(obj + 0x178) = refId;
        spawnArg = *(s32*)(obj + 0x18C);
        *(u8*)(obj + 0x190) = (u8)(*(u8*)(obj + 0x190) + 1);
    }
    u8* shot;
    if (spawnArg == 0) shot = NULL;
    else shot = (u8*)SpawnHelper(target, spawnArg);
    if (shot == NULL) return;
    f32 tgt[3];
    PredictTargetPos(target, (Seeker*)obj, *(Mover**)(shot + 0x248), (Vec3*)tgt, a4);
    f32 ox = a3 * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - a3;
    f32 oy = a3 * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - a3;
    f32 oz = a3 * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - a3;   // result is overwritten below, the RNG still advances
    (void)oz;
    tgt[0] = tgt[0] + ox;
    tgt[1] = tgt[1] + oy;
    f32 dx = tgt[0] - loc[9];
    f32 dy = tgt[1] - loc[10];
    tgt[2] = *(f32*)(*(u8**)(*(u8**)(shot + 0x248) + 4) + 0x8);
    f32 dz = tgt[2] - loc[11];
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    f32 dir[3];
    if (len2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    Prop_OnHit(shot, (u8*)&loc[9], dir, obj, 0, 0, 0);
}

// 0x800EAF14
// Script callback FireWarningShot: like FireShot but aims at a random point on a sphere-ish offset
// (radius a3, always from above) around the predicted target position, so the shot misses on purpose.
void FireWarningShot(void* a0, u32 /*0x30*/ a1, u32 /*0x38*/ a2, f32 a3, f32 a4) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    u8* target = (u8*)(uintptr_t)a2;
    f32 loc[12];
    if (gIgcMode != 0) return;
    if (ResolveLocator(obj, ref, loc) == 0) return;
    u8* shot = SpawnShot(obj, ref, target);
    if (shot == NULL) return;
    f32 tgt[3];
    PredictTargetPos(target, (Seeker*)obj, *(Mover**)(shot + 0x248), (Vec3*)tgt, a4);
    f32 rx = (1.0f * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - 1.0f;
    f32 ry = (1.0f * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - 1.0f;
    (void)RandomU32();   // third roll is discarded
    f32 rz = -1.0f;
    f32 rlen2 = (rz * rz) + ((rx * rx) + (ry * ry));
    f32 off[3];
    if (rlen2 == 0.0f) {
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(rlen2);  // original: frsqrte with two Newton steps
        off[0] = rx * inv;
        off[1] = ry * inv;
        off[2] = rz * inv;
    }
    f32 ox = off[0] * a3;
    f32 oy = off[1] * a3;
    f32 oz = off[2] * a3;
    f32 tx = tgt[0] + ox;
    f32 ty = tgt[1] + oy;
    f32 tz = tgt[2] + oz;
    f32 dx = tx - loc[9];
    f32 dy = ty - loc[10];
    f32 dz = tz - loc[11];
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    f32 dir[3];
    if (len2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    Prop_OnHit(shot, (u8*)&loc[9], dir, obj, 0, 0, 0);
}

// 0x800EB338
// Script callback LobShot: lobs a projectile from the shooter's locator at the target with a random
// spread (a3) and a lead time a4. The launch velocity comes from ComputeLobSpeed; when it is positive
// the shot is aimed horizontally and tilted up by half-pi times the target's +0xD8 value.
void LobShot(void* a0, u32 /*0x30*/ a1, u32 /*0x38*/ a2, f32 a3, f32 a4) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    u8* target = (u8*)(uintptr_t)a2;
    f32 spread = a3;
    f32 loc[12];
    if (gIgcMode != 0) return;
    if (ResolveLocator(obj, ref, loc) == 0) return;
    u8* shot = SpawnShot(obj, ref, target);
    if (shot == NULL) return;
    f32 tgt[3];
    PredictTargetPos(target, (Seeker*)obj, *(Mover**)(shot + 0x248), (Vec3*)tgt, a4);
    f32 ox = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    f32 oy = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    f32 oz = (spread * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - spread;
    f32 tx = tgt[0] + ox;
    f32 ty = tgt[1] + oy;
    f32 tz = tgt[2] + oz;
    f32 to[3];
    to[0] = tx;
    to[1] = ty;
    to[2] = tz;
    f32 d[3];
    d[0] = tx - loc[9];
    d[1] = ty - loc[10];
    d[2] = tz - loc[11];
    u8* proj = *(u8**)(shot + 0x228);
    f32 speed = ComputeLobSpeed((const Vec3*)&loc[9], (const Vec3*)to, *(f32*)(proj + 0xD8), -*(f32*)(proj + 0xD4));
    if (speed > 0.0f) {
        d[2] = 0.0f;
        f32 len2 = (d[2] * d[2]) + ((d[0] * d[0]) + (d[1] * d[1]));
        f32 n[3];
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n[0] = d[0] * inv;
            n[1] = d[1] * inv;
            n[2] = d[2] * inv;
        }
        f32 s = (f32)sinf(1.5707964f * *(f32*)(target + 0xD8));
        f32 c = (f32)cosf(1.5707964f * *(f32*)(target + 0xD8));
        f32 v[3];
        v[0] = ((n[0] * c) + 0.0f) * speed;
        v[1] = ((n[1] * c) + 0.0f) * speed;
        v[2] = ((n[2] * c) + s) * speed;
        Prop_OnHit(shot, (u8*)&loc[9], v, obj, 0, 0x4000, 0x4000);
    } else {
        f32 len2 = (d[2] * d[2]) + ((d[0] * d[0]) + (d[1] * d[1]));
        f32 n[3];
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n[0] = d[0] * inv;
            n[1] = d[1] * inv;
            n[2] = d[2] * inv;
        }
        Prop_OnHit(shot, (u8*)&loc[9], n, obj, 0, 0, 0);
    }
}

// 0x800EB860
// Script callback LobWarningShot: like LobShot but aims at a random point on a circle of radius a3
// (horizontal offset only) around the predicted target, and scales the projectile's own velocity
// vector (+0x1AC) by the lob speed, so the shot misses on purpose.
void LobWarningShot(void* a0, u32 /*0x30*/ a1, u32 /*0x38*/ a2, f32 a3, f32 a4) {
    u8* obj = (u8*)a0;
    u8* ref = (u8*)(uintptr_t)a1;
    u8* target = (u8*)(uintptr_t)a2;
    f32 radius = a3;
    f32 loc[12];
    if (gIgcMode != 0) return;
    if (ResolveLocator(obj, ref, loc) == 0) return;
    u8* shot = SpawnShot(obj, ref, target);
    if (shot == NULL) return;
    f32 tgt[3];
    PredictTargetPos(target, (Seeker*)obj, *(Mover**)(shot + 0x248), (Vec3*)tgt, a4);
    f32 rx = (1.0f * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - 1.0f;
    f32 ry = (1.0f * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - 1.0f;
    (void)RandomU32();   // third roll is discarded
    f32 rz = 0.0f;
    f32 rlen2 = (rz * rz) + ((rx * rx) + (ry * ry));
    f32 off[3];
    if (rlen2 == 0.0f) {
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(rlen2);  // original: frsqrte with two Newton steps
        off[0] = rx * inv;
        off[1] = ry * inv;
        off[2] = rz * inv;
    }
    f32 ox = off[0] * radius;
    f32 oy = off[1] * radius;
    f32 oz = off[2] * radius;
    tgt[0] = tgt[0] + ox;
    tgt[1] = tgt[1] + oy;
    tgt[2] = tgt[2] + oz;
    f32 d[3];
    d[0] = tgt[0] - loc[9];
    d[1] = tgt[1] - loc[10];
    d[2] = tgt[2] - loc[11];
    u8* proj = *(u8**)(shot + 0x228);
    f32 speed = ComputeLobSpeed((const Vec3*)&loc[9], (const Vec3*)tgt, *(f32*)(proj + 0xD8), -*(f32*)(proj + 0xD4));
    if (speed > 0.0f) {
        d[2] = 0.0f;
        f32 len2 = (d[2] * d[2]) + ((d[0] * d[0]) + (d[1] * d[1]));
        f32 n[3];
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n[0] = d[0] * inv;
            n[1] = d[1] * inv;
            n[2] = d[2] * inv;
        }
        f32 s = (f32)sinf(1.5707964f * *(f32*)(target + 0xD8));
        f32 c = (f32)cosf(1.5707964f * *(f32*)(target + 0xD8));
        f32 v[3];
        v[0] = (n[0] * c) + 0.0f;
        v[1] = (n[1] * c) + 0.0f;
        v[2] = (n[2] * c) + s;
        *(f32*)(shot + 0x1AC) = *(f32*)(shot + 0x1AC) * speed;
        *(f32*)(shot + 0x1B0) = *(f32*)(shot + 0x1B0) * speed;
        *(f32*)(shot + 0x1B4) = *(f32*)(shot + 0x1B4) * speed;
        Prop_OnHit(shot, (u8*)&loc[9], v, obj, 0, 0x4000, 0x4000);
    } else {
        f32 len2 = (d[2] * d[2]) + ((d[0] * d[0]) + (d[1] * d[1]));
        f32 n[3];
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n[0] = d[0] * inv;
            n[1] = d[1] * inv;
            n[2] = d[2] * inv;
        }
        Prop_OnHit(shot, (u8*)&loc[9], n, obj, 0, 0, 0);
    }
}

// 0x800EBE2C
// Tail call: returns the result of slot 0x4C of a0's vtable.
s32 IsDead(void* a0) {
    return (*(FnS32Obj*)(*(u8**)a0 + 0x4C))(a0);
}

// 0x800EBE74
// Turret: sets the muzzle orientation from a locator (a1: u16 flags, u8 index, u32 value stored at
// +0x178). The locator matrix (from the entity's locator list or the record at +0x98, 0xC8 each)
// is rotated by the entity's quaternion and written back as a quaternion at +0x17C.
void TurretSetMuzzle(void* a0, u32 /*0x30*/ a1) {
    u8* obj = (u8*)a0;
    u8* args = (u8*)(uintptr_t)a1;
    f32 m[12];
    s32 have;
    if (!(*(u32*)(*(u8**)(obj + 4) + 0x1C) & 0x40)) return;
    u16 flags = *(u16*)args;
    s32 idx = (flags & 1) ? *(u8*)(args + 2) : -1;
    if (idx != -1) {
        if ((intptr_t)idx < (intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)m, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 j = (flags & 2) ? *(u8*)(args + 2) : -1;
        if (j != -1) {
            u8* rec = *(u8**)(obj + 0x98) + j * 0xC8;
            have = 1;
            for (s32 k = 0; k < 12; k++) m[k] = *(f32*)(rec + 0x38 + k * 4);
        } else {
            have = 0;
        }
    }
    if (have != 0) {
        u8* ent = *(u8**)(obj + 4);
        f32 qy = *(f32*)(ent + 0x10);
        f32 qz = *(f32*)(ent + 0x14);
        f32 qx = *(f32*)(ent + 0xC);
        f32 qw = *(f32*)(ent + 0x18);
        f32 y2 = 2.0f * qy;
        f32 z2 = 2.0f * qz;
        f32 x2 = 2.0f * qx;
        f32 yy = y2 * qy;
        f32 zz = z2 * qz;
        f32 zw = z2 * qw;
        f32 xy = y2 * qx;
        f32 yw = y2 * qw;
        f32 r10 = xy - zw;
        f32 r00 = 1.0f - (yy + zz);
        f32 r01 = xy + zw;
        f32 zx = z2 * qx;
        f32 xx = x2 * qx;
        f32 r20 = zx + yw;
        f32 r02 = zx - yw;
        f32 xw = x2 * qw;
        f32 yz = z2 * qy;
        f32 r22 = 1.0f - (xx + yy);
        f32 r11 = 1.0f - (xx + zz);
        f32 r12 = yz + xw;
        f32 r21 = yz - xw;
        f32 out[12];
        out[0] = (r20 * m[2]) + ((r00 * m[0]) + (r10 * m[1]));
        out[3] = (r20 * m[5]) + ((r00 * m[3]) + (r10 * m[4]));
        out[9] = 0.0f + ((r20 * m[11]) + ((r00 * m[9]) + (r10 * m[10])));
        out[10] = 0.0f + ((r21 * m[11]) + ((r01 * m[9]) + (r11 * m[10])));
        out[11] = 0.0f + ((r22 * m[11]) + ((r02 * m[9]) + (r12 * m[10])));
        out[1] = (r21 * m[2]) + ((r01 * m[0]) + (r11 * m[1]));
        out[4] = (r21 * m[5]) + ((r01 * m[3]) + (r11 * m[4]));
        out[2] = (r22 * m[2]) + ((r02 * m[0]) + (r12 * m[1]));
        out[7] = (r21 * m[8]) + ((r01 * m[6]) + (r11 * m[7]));
        out[6] = (r20 * m[8]) + ((r00 * m[6]) + (r10 * m[7]));
        out[5] = (r22 * m[5]) + ((r02 * m[3]) + (r12 * m[4]));
        out[8] = (r22 * m[8]) + ((r02 * m[6]) + (r12 * m[7]));
        QuatFromMtx((Quat*)(obj + 0x17C), out);
        *(u32*)(obj + 0x178) = *(u32*)args;
    }
}
}

// 0x800EC344
void TurretTrackTarget(void* a3, f32 f1) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x40)) return;
    Prop_TrackTarget((u8*)a3, f1);
}

// Turrets (prop flag 0x40).
// 0x800EC35C
void TurretTargetMe(void* a3, void* a4) {
    if (a4 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a4 + 4) + 0x1C) & 0x40)) return;
    if (*(u32*)((u8*)a4 + 0x18C) != 0) return;
    *(void**)((u8*)a4 + 0x18C) = a3;
}

// 0x800EC388
void TurretNoTargetMe(void* a3, void* a4) {
    if (a4 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a4 + 4) + 0x1C) & 0x40)) return;
    if (*(void**)((u8*)a4 + 0x18C) != a3) return;
    *(u32*)((u8*)a4 + 0x18C) = 0;
}

// 0x800EC458
void CheckPoint(void* a3, void* a4) {
}

extern "C" {
// 0x800EC58C
void StopLaser(void* a0, s32 a1) {
    u8* laser = (u8*)a0;
    u32 flags0 = *(u32*)(*(u8**)(laser + 4) + 0x20);
    if ((flags0 & 0x04000000u) == 0) {
        u8* ev = (u8*)EventPost(0x28, a0);
        if (ev != NULL) *(s32*)(ev + 0x4) = a1;
    }
    u32 flags = *(u32*)(*(u8**)(laser + 4) + 0x1C);
    if (flags & 0x40u) {
        if (a1 < 0 || a1 >= 2) return;
        s32 h = gLaserEffects[a1];
        gLaserLocators[a1] = 0;
        if (h != 0) {
            EffectTable_FreeBeam((u8*)&gEffectTable, (void*)(intptr_t)h);
            gLaserEffects[a1] = 0;
        }
    } else if (flags & 0x20u) {
        if (a1 < 0 || a1 >= 2) return;
        *(s32*)(laser + a1 * 4 + 0xC2C) = 0;
        if (*(s32*)(laser + a1 * 4 + 0xC34) != 0) {
            EffectTable_FreeBeam((u8*)&gEffectTable, (void*)(intptr_t)*(s32*)(laser + a1 * 4 + 0xC34));
            *(s32*)(laser + a1 * 4 + 0xC34) = 0;
        }
    }
}
}

// 0x800EC68C
void SendQuestSignal(u32 a3) {
    WorldSendEvent(gGame + 0x10000 - 0x2A10, (s32)a3, 0, 0, 0);
}

// 0x800EC774
void SetDeflectBullets(u32 a3, s32 a4) {
    *(u8*)((u8*)(uintptr_t)a3 + 0xBDE) = (a4 != 0);
}

// 0x800EC7D4
void ForceStrafeMode(s32 a3) {
}

// 0x800EC7D8
void FreezePlayerInput(s32 a3) {
    gIgcMode = (a3 != 0);
}

// 0x800EC890
void ClearUBAnims(void* a3) {
    UpperBodyAnims_ClearAll(*(u8**)((u8*)a3 + 0xA0), (u8*)a3);
}

// 0x800ECBB4
void SendEvent(void* a3, void* a4, u32 a5, BOOL a6, BOOL a7) {
    EventSend(gEventMgr, a4, a3, a5, (int)a6, (int)a7, 1, 0);
}

// 0x800ECC30
void SetFlying(u32 a3, s32 a4) {
    u32* w = (u32*)((u8*)(uintptr_t)a3 + 0x838);
    if (a4 != 0) {
        *w |= 0x400000;
    } else {
        *w &= ~0x400000u;
    }
}

// 0x800ECCC4
void PropSetActiveTarget(u32 a3, void* a4) {
    *(void**)((u8*)(uintptr_t)a3 + 0x18C) = a4;
}

extern "C" {
// 0x800ED1CC
// Attaches a projectile: copies the s32 at a2 into a local and passes it on to Prop_AttachProjectile.
void PropAttachProjectile(u32 a0, u32 a1, u32 a2) {
    s32 sp8 = *(s32*)a2;
    Prop_AttachProjectile((u8*)a0, a1, &sp8);
}
}

// Thin wrappers.
// 0x800ED1FC
u32 PropHasAttachedProjectile(u32 a3) {  // lint:ok Prop_HasAttachedProjectile is Prop_HasAttachedProjectile in the asm
    return Prop_HasAttachedProjectile((u8*)(uintptr_t)a3);
}

extern "C" {
// 0x800ED200
// Fires a projectile at the active target. Looks up the target handle from the prop's
// sub-record (when the flag word at a2 has bit 0 clear) and stores the result back into a2.
void PropFireProjectileAtActiveTarget(u32 a0, u32 a1, u32 a2, f32 a3) {
    u8* self = (u8*)a0;
    u8* ap = (u8*)a2;
    u8* sub = *(u8**)(self + 0x4);
    u8* arr = *(u8**)(self + 0x1A0);
    u8* temp_r4 = *(u8**)(arr + (*(u8*)(sub + 0x35)) * 4);
    u32 var_r30 = a1;
    s32 var_r0;
    s32 hit;
    s32 sp8;

    if (a1 == 0) {
        var_r30 = *(u32*)(temp_r4 + 0xC4);
    }
    if ((*(u16*)ap & 1) != 0) {
        var_r0 = *(u8*)(ap + 0x2);
    } else {
        var_r0 = -1;
    }
    if (var_r0 < 0) {
        hit = (s32)(u32)AttachedEffects_FindRecord(self + 0x94, *(u32*)(temp_r4 + 0xCC));
        *(s32*)ap = 0;
        if (hit >= 0 && hit < 0x100) {
            *(u8*)(ap + 0x2) = (u8)hit;
            *(u16*)ap = (u16)((*(u16*)ap | 2) & 0xFFFE);
        }
    }
    sp8 = *(s32*)ap;
    Projectile_LaunchAtTarget(self, var_r30, *(void**)(self + 0x18C), &sp8, 0, 0, a3);
}

// 0x800ED2EC
// Explode dispatch: flag bit 0x40 on obj->sub+0x1C selects one handler, else bit 0x20 selects another.
void Explode(void* a0) {
    u32 flags = *(u32*)(*(u8**)((u8*)a0 + 0x4) + 0x1C);
    if (flags & 0x40) {
        Prop_TriggerExplode((u8*)a0);
        return;
    }
    if (flags & 0x20) {
        CharacterExplode((u8*)a0);
    }
}
}

// 0x800ED34C
void PlayerSetOverrideTarget(void* a3) {
}

// 0x800ED350
void PlayerClearOverrideTarget(void) {
}

// 0x800ED354
void PrintText(BOOL a3) {
}

// 0x800ED3F8
s32 GetLastRandomZeroToMax(void) {
    return *(s32*)gLastRandomRoll;
}

extern "C" {
// 0x800ED4F0
// Script callback AddMoveEntityTask: queues a move of entity a0 from position a1 to a2.
void AddMoveEntityTask(void* a0, u32 /*0x17*/ a1, u32 /*0x17*/ a2, f32 a3, u32 /*0x06*/ a4, u32 /*0x06*/ a5) {
    u8  tween[8];
    u8  anim[0x80];
    f32 from[3];
    f32 to[3];
    NodeRef_GetPosition(from, (u8*)a1);
    NodeRef_GetPosition(to, (u8*)a2);
    MoveEntityTask_InitRecord(anim, from, to, a4, a5, a3);
    TaskList_AddTail(tween, (u8*)a0 + 0xFC, a0, anim);
}
}

// 0x800ED58C
void PlayAnimUB(u32 a3, u32 a4, u32 a5) {
    if (a3 == 0) return;
    CharacterPlayAnimUpperBody((u8*)(uintptr_t)a3, (s32)a4, (s32)a5);
}

extern "C" {
// 0x800ED59C
// Removes the first lightning effect (matching a1 in +0x4C) from the zone's effect chain.
void RemoveLightning(void* a0, u32 a1) {
    u16 idx = 0;
    if (a0 != NULL) idx = *(u16*)(*(u8**)((u8*)a0 + 0x4) + 0x32);
    u8* tbl = *(u8**)(*(u8**)gWorldState + 0x1C8);
    u16 id = *(u16*)(tbl + idx * 0xC + 0x2);
    u32 hash = gLightningHashCache;
    u8* node = Task_GetById(gTaskTable, &id);
    while (node != NULL) {
        if ((s8)gLightningHashCached == 0) {
            hash = StringHash(gLightningEffectName);  // "Lightning"
            gLightningHashCache = hash;
            gLightningHashCached = 1;
        }
        if (*(u32*)(node + 0x64) == hash && a1 == *(u32*)(node + 0x4C)) break;
        u16 next = *(u16*)(node + 0x7A);
        u8* base = gTaskTable;
        id = next;
        if (Task_IsValidId(base, &id)) node = base + ((next & 0xFF) << 7);
        else node = NULL;
    }
    if (node != NULL) {
        u16 h = *(u16*)(node + 0x7C);
        TaskList_RemoveHandle(*(void**)(node + 0x74), &h);
    }
}

// 0x800ED6AC
// Like SpawnLightningBetweenNodes, with a random-bolt width a2 and two extra parameters a3 / a4
// stored in the descriptor at +0x34 / +0x38; hash a5 (default 0x62AECFDE).
void SpawnRandomLightningBetweenNodes(u32 a0, u32 a1, f32 a2, f32 a3, f32 a4, u32 a5) {
    u8* n0 = (u8*)(uintptr_t)a0;
    u8* n1 = (u8*)(uintptr_t)a1;
    u32 hash = a5;
    s32 z1 = NodeRef_Resolve(n1);
    s32 z0 = NodeRef_Resolve(n0);
    if (z0 != z1) return;
    if (hash == 0) hash = 0x62AECFDE;
    if (NodeRef_IsValid(n0) == 0) return;
    if (NodeRef_IsValid(n1) == 0) return;
    s32 idx = NodeRef_Resolve(n0);
    u8* owner = NULL;
    if (NodeRef_GetKind(n0) == 1) {
        s32 id = NodeRef_GetHandle(n0);
        owner = (u8*)EntityHandle_Resolve(&id, 0);
        idx = *(u16*)(*(u8**)(owner + 4) + 0x32);
    } else if (NodeRef_GetKind(n1) == 1) {
        s32 id = NodeRef_GetHandle(n1);
        owner = (u8*)EntityHandle_Resolve(&id, 0);
        idx = *(u16*)(*(u8**)(owner + 4) + 0x32);
    }
    s32 v1 = *(s32*)n1;
    s32 v0 = *(s32*)n0;
    u8 d[0x80];
    u8 out[0x28];
    memset(d, 0, 0x64);
    *(f32*)(d + 0x70) = lbl_805FEB0C;
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    *(s32*)(d + 0x74) = 0;
    *(u8*)(d + 0x7E) = 0;
    *(u8*)(d + 0x7F) = 0;
    *(s32*)(d + 0x68) = 0;
    *(void**)(d + 0x6C) = (void*)LightningEffectTask_Callback;   // callback slot (32-bit on the original)
    *(u32*)(d + 0x48) = hash;
    *(s32*)(d + 0x4C) = 0;
    *(s32*)(d + 0x08) = v0;
    *(s32*)(d + 0x0C) = v1;
    *(f32*)(d + 0x10) = lbl_805FEB0C;
    *(f32*)(d + 0x14) = lbl_805FEB0C;
    *(f32*)(d + 0x18) = lbl_805FEB04;
    *(f32*)(d + 0x1C) = lbl_805FEB0C;
    *(f32*)(d + 0x20) = lbl_805FEB0C;
    *(f32*)(d + 0x24) = lbl_805FEB0C;
    *(s32*)(d + 0x40) = 0;
    *(s32*)(d + 0x44) = 0;
    *(s32*)(d + 0x00) = 0;
    *(s32*)(d + 0x04) = 0;
    *(f32*)(d + 0x3C) = lbl_805FEB0C;
    *(f32*)(d + 0x28) = (a2 >= lbl_805FEB0C) ? a2 : lbl_805FEB0C;
    *(f32*)(d + 0x2C) = lbl_805FEB0C;
    *(f32*)(d + 0x30) = lbl_805FEB0C;
    *(f32*)(d + 0x34) = lbl_805FEB0C;
    *(f32*)(d + 0x38) = lbl_805FEB0C;
    *(s32*)(d + 0x50) = ((a2 < lbl_805FEB0C) ? 1 : 0) | 8;
    *(u32*)(d + 0x64) = LightningHash48();
    *(f32*)(d + 0x34) = a3;
    *(f32*)(d + 0x38) = a4;
    TaskList_AddTail(out, *(u8**)(*(u8**)gWorldState + 0x1C8) + idx * 0xC, owner, d);
}

// 0x800EF048
// Script callback FireLightningAtTarget: picks a locator on the object (by index or by name slot),
// then spawns a lightning effect entry (callback LightningEffectTask_Callback) in the world's effect list.
void FireLightningAtTarget(void* a0, u32 /*0x30*/ a1, u32 a2, u32 /*0x38*/ a3, f32 a4, f32 a5, u32 /*0x17*/ a6) {
    u8* obj = (u8*)a0;
    u8* rec = (u8*)(uintptr_t)a1;
    u8* ref = (u8*)(uintptr_t)a6;
    u32 hash = a2;
    u32 arg3 = a3;
    f32 loc[12];
    if (obj == NULL) return;
    u16 flags = *(u16*)rec;
    s32 idx;
    if (flags & 1) idx = *(u8*)(rec + 2);
    else idx = -1;
    s32 have;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)loc, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 idx2;
        if (flags & 2) idx2 = *(u8*)(rec + 2);
        else idx2 = -1;
        if (idx2 != -1) {
            have = 1;
            u8* src = *(u8**)(obj + 0x98) + idx2 * 0xC8;
            for (s32 i = 0; i < 12; i++) loc[i] = *(f32*)(src + 0x38 + i * 4);
        } else {
            have = 0;
        }
    }
    if (have == 0 || NodeRef_IsValid(ref) == 0) return;
    if (hash == 0) hash = 0x62AECFDEu;
    if (NetDriver_IsServerOrOffline() == 0) arg3 = 0;
    s32 refId = *(s32*)ref;
    s32 recId = *(s32*)rec;
    u32 entBuf[0x20];
    u8* ent = (u8*)entBuf;
    *(u16*)(ent + 0x78) = 0xFFFF;
    *(u16*)(ent + 0x7A) = 0xFFFF;
    *(u16*)(ent + 0x7C) = 0xFFFF;
    memset(ent, 0, 0x64);
    *(s32*)(ent + 0x64) = 0;
    *(s32*)(ent + 0x68) = 0;
    *(void**)(ent + 0x6C) = (void*)LightningEffectTask_Callback;
    *(f32*)(ent + 0x70) = 0.0f;
    *(u16*)(ent + 0x78) = 0xFFFF;
    *(u16*)(ent + 0x7A) = 0xFFFF;
    *(u16*)(ent + 0x7C) = 0xFFFF;
    *(s32*)(ent + 0x74) = 0;
    ent[0x7E] = 0;
    ent[0x7F] = 0;
    *(u32*)(ent + 0x48) = hash;
    *(s32*)(ent + 0x4C) = 0;
    *(s32*)(ent + 0x0) = recId;
    *(s32*)(ent + 0xC) = refId;
    *(f32*)(ent + 0x10) = 0.0f;
    *(f32*)(ent + 0x14) = 0.0f;
    *(f32*)(ent + 0x18) = 1.0f;
    *(f32*)(ent + 0x1C) = 0.0f;
    *(f32*)(ent + 0x20) = 0.0f;
    *(f32*)(ent + 0x24) = 0.0f;
    *(u32*)(ent + 0x44) = arg3;
    *(f32*)(ent + 0x3C) = (0.0f <= a5) ? a5 : 0.0f;
    *(s32*)(ent + 0x4) = 0;
    *(u16*)(ent + 0xA) = 0xFFFF;
    ent[0x8] = 0;
    ent[0x9] = 0;
    *(f32*)(ent + 0x28) = (a4 >= 0.0f) ? a4 : 0.0f;
    *(f32*)(ent + 0x2C) = 0.0f;
    *(f32*)(ent + 0x30) = 0.0f;
    *(f32*)(ent + 0x34) = 0.0f;
    *(f32*)(ent + 0x38) = 0.0f;
    *(s32*)(ent + 0x40) = 0;
    *(s32*)(ent + 0x50) = (a4 < 0.0f ? 1 : 0) | 4;
    if ((s8)gLightningHashCached == 0) {
        gLightningHashCache = StringHash(gLightningEffectName);
        gLightningHashCached = 1;
    }
    *(u32*)(ent + 0x64) = gLightningHashCache;
    u32 tween[8];
    f32* tw = (f32*)tween;
    tw[1] = 0.0f;
    tw[2] = 0.0f;
    tw[3] = 1.0f;
    tw[4] = 0.0f;
    tw[5] = 0.0f;
    tw[6] = 0.0f;
    u8* wl = *(u8**)(*(u8**)gWorldState + 0x1C8);
    TaskList_AddTail(tween, wl + *(u16*)(*(u8**)(obj + 4) + 0x32) * 0xC, obj, ent);
}

// 0x800EF354
// Script callback: makes enemy a0 fire lightning at the target position read from a1. Looks up (and
// caches at +0xA14) the active target object; fires only while that object's virtual slot 0x4C is 0.
void EnemyFireLightningAtActiveTarget(u32 /*0x2F*/ a0, u32 /*0x30*/ a1, u32 a2, u32 /*0x38*/ a3, f32 a4, f32 a5) {
    u8* enemy = (u8*)(uintptr_t)a0;
    if (*(void**)(enemy + 0xA14) == NULL) {
        *(void**)(enemy + 0xA14) = AiCharacterFindNearestTarget(enemy);
    }
    u8* target = *(u8**)(enemy + 0xA14);
    if (target != NULL && (*(VIntFn*)(*(u8**)target + 0x4C))(target) == 0) {
        s32 params = 0x0000FFFF;  // node reference word: kind byte 0, byte 1 = 0, halfword at +2 = 0xFFFF
        u8* pb = (u8*)&params;
        WaypointParamsInit(pb, 6);
        fn_801EE078(pb, target, 0);
        s32 sp8 = *(s32*)pb;
        s32 spC = *(s32*)(uintptr_t)a1;
        FireLightningAtTarget(enemy, (u32)(uintptr_t)&spC, a2, a3, a4, a5, (u32)(uintptr_t)&sp8);  // lint:ok header takes u32 for these pointer args
    }
}

// 0x800EF448
// Fires lightning at the active target of the prop. Only runs when the prop's target object
// (at +0x18C) exists and its virtual +0x4C check returns 0.
void PropFireLightningAtActiveTarget(u32 a0, u32 a1, u32 a2, u32 a3, f32 a4, f32 a5) {
    u8* self = (u8*)a0;
    u32 wpWord;  // node reference word (kind 0, index 0xFFFF)
    u8* wp = (u8*)&wpWord;
    s32 spC;
    s32 sp8;
    u8* obj = *(u8**)(self + 0x18C);

    if (obj != NULL && (*(Fn*)(*(u8**)obj + 0x4C))(obj) == 0) {
        wpWord = 0x0000FFFFu;
        WaypointParamsInit(wp, 6);
        fn_801EE078(wp, *(u8**)(self + 0x18C), 0);
        sp8 = *(s32*)wp;
        spC = *(s32*)a1;
        FireLightningAtTarget(self, (u32)(uintptr_t)&spC, a2, a3, a4, a5, (u32)(uintptr_t)&sp8);  // lint:ok header takes u32 for these pointer args
    }
}

// 0x800EF538
// Script callback: true when the lightning object a0 has a queued entry with the given key a1 that
// is still pending (its state at +0x40 is 0). Walks the chain of records starting at a0's slot.
u32 /*0x06*/ IsLightningQueued(void* a0, u32 a1) {
    u8* world = *(u8**)gWorldState;
    u32 slot = 0;
    if (a0 != NULL) slot = *(u16*)(*(u8**)((u8*)a0 + 0x4) + 0x32);
    u8* entry = *(u8**)(world + 0x1C8) + slot * 0xC;
    u16 h = *(u16*)(entry + 0x2);
    u32 hash = gLightningHashCache;
    u8* rec = Task_GetById(gTaskTable, &h);
    while (rec != NULL) {
        if ((s8)gLightningHashCached == 0) {
            hash = StringHash(gLightningEffectName);
            gLightningHashCache = hash;
            gLightningHashCached = 1;
        }
        if (*(u32*)(rec + 0x64) == hash && a1 == *(u32*)(rec + 0x4C)) break;
        u16 next = *(u16*)(rec + 0x7A);
        u8* table = gTaskTable;
        h = next;
        if (Task_IsValidId(table, &h)) {
            rec = table + (((u32)next & 0xFF) << 7);
        } else {
            rec = NULL;
        }
    }
    u32 r = 0;
    if (rec != NULL && *(s32*)(rec + 0x40) == 0) r = 1;
    return r;
}

// 0x800EF648
// Builds a 0x80-byte sound-queue record (a1/a2 at +0/+4, callback ScriptSound_LoopCallback at +0x6C) and
// hands it to TaskList_AddTail together with the owner's list at +0xFC.
void QueueSoundFX(void* a0, u32 a1, u32 a2) {
    u8 handle[8];
    u8 anim[0x80];

    memset(anim, 0, 0x64);
    *(u32*)(anim + 0x00) = a1;
    *(u32*)(anim + 0x04) = a2;
    *(s32*)(anim + 0x64) = 0;
    *(s32*)(anim + 0x68) = 0;
    *(void**)(anim + 0x6C) = (void*)ScriptSound_LoopCallback;
    *(f32*)(anim + 0x70) = lbl_805FEB0C;
    *(s32*)(anim + 0x74) = 0;
    *(s16*)(anim + 0x78) = -1;
    *(s16*)(anim + 0x7A) = -1;
    *(s16*)(anim + 0x7C) = -1;
    *(s8*)(anim + 0x7E) = 0;
    *(s8*)(anim + 0x7F) = 0;
    TaskList_AddTail(handle, (u8*)a0 + 0xFC, a0, anim);
}
}

// 0x800EF7E4
void RestoreCheckPoint(void) {
    SessionBegin(gGame + 0x5C8);
}

// Entity records: the type record at +4 has the flags word at +0x1C.
// 0x800EF7F4
u32 IsCharacter(void* a3) {
    return (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) >> 4) & 1;
}

// 0x800EF804
u32 IsProp(void* a3) {
    return (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) >> 6) & 1;
}

// 0x800EF814
u32 GetLastMatTypeHit(void* a3) {
    if (a3 == 0) return 0;
    if (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 2) return *(u32*)((u8*)a3 + 0x14C);
    return 0;
}

// 0x800EF844
void SetCharacterPerformanceCapToDefault(void) {
    gCharacterPerformanceCap = lbl_805FEB68;
}

// 0x800EF850
void SetCharacterPerformanceCap(f32 f1) {
    if (f1 < lbl_805FEB48) f1 = lbl_805FEB48;
    if (f1 > *(f32*)lbl_805FEB6C) f1 = *(f32*)lbl_805FEB6C;
    gCharacterPerformanceCap = f1;
}

// 0x800EF878
void MegaChunkSentCallback(u32 a3) {
}

// 0x800EF87C
void MegaChunkReceivedCallback(u32 a3) {
}

// 0x800EF96C
u32 GetLastProjectileIDHitWith(void* a3) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) return *(u32*)((u8*)a3 + 0x60C);
    if (flags & 0x40) return *(u32*)((u8*)a3 + 0x1A8);
    return 0;
}

// 0x800EFCD0
void MoveCursorToContinueButtonPS2(void) {
}

// 0x800EFE24
void LoadChallengeUI(void) {  // lint:ok ChallengeLoadUI is ChallengeLoadUI in the asm
    ChallengeLoadUI();
}

// 0x800EFE28
void PlayChallengeMusic(void) {  // lint:ok ChallengePlayMusic is ChallengePlayMusic in the asm
    ChallengePlayMusic();
}

// 0x800EFE34
void ForceTracingGame(u32 a3) {
    if (gLab == 0) return;
    *(u32*)((u8*)gLab + 0x64) = a3;
}

// 0x800EFE48
s32 IsTimerCountdown(void) {  // lint:ok ChallengeTakeCountdownFlag is ChallengeTakeCountdownFlag in the asm
    return ChallengeTakeCountdownFlag();
}

extern "C" {
// 0x800EFE50
// Calls the success-voice method (slot 0x60) of the object returned by fn_80021750.
void PlayMonsterSuccessVoice(void) {
    u8* voice = fn_80021750();
    (*(MonsterVoiceFn*)(*(u8**)(voice + 0x4) + 0x60))(voice);
}

// 0x800EFE80
// Calls the failure-voice method (slot 0x64) of the object returned by fn_80021750.
void PlayMonsterFailureVoice(void) {
    u8* voice = fn_80021750();
    (*(MonsterVoiceFn*)(*(u8**)(voice + 0x4) + 0x64))(voice);
}
}

// 0x800EFEB4
s32 StateFinished(void) {
    return 1;
}

extern "C" {
// 0x800EFEBC
s32 IsUIAnimationFinished(u32 a0) {
    s32 result = 1;
    void* set;
    void* el;

    set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        el = ScreenSetFindElement(set, a0);
        if (el != NULL && *(s32*)((u8*)el + 0x10) != 0) {
            result = 0;
        }
    }
    return result;
}

// 0x800EFF24
// Returns 1 when the value at +0xC0 of the minigame object has run out (rock crushed).
s32 CheckRockCrushed(void) {
    return *(s32*)(fn_80021750() + 0xC0) <= 0;   // cntlzw + rlwnm: zero or negative
}

// 0x800EFF54
// Plays the spray sound.
void PlaySpraySound(void) {
    VoiceSfxEnsureHandle();
    PlaySound(0xFC1935D9u, 0, 0, 0, 0, 0);
}

// 0x800F001C
// Logs the level name for a level index; does nothing for indices up to 0xFF.
void PrintLevelName(u32 a0) {
    if (a0 > 0xFF) {
        GameLog(4, 3, (const char*)lbl_80360334, a0);
    }
}
}

// 0x800F0044
u32 GetCurrentLevelId(void) {
    return fn_8010720C(*(u8*)(gScriptCtx + 0x1C));
}

// 0x800F0160
u32 GetIsPlaytest(void) {
    return (u32)*(s32*)gIsPlaytest;
}

// 0x800F0168
void set_reg(BOOL a3, s32 a4) {
    if ((u32)a3 >= 4) return;
    u8* base = *(u8**)(sSirHeader + 0xD98);
    if (base == 0) return;
    *(s32*)(base + (u32)a3 * 4 + 0x2C) = a4;
}

// 0x800F0218
void set_reg0(void* a3, s32 a4) {
    if (a3 == 0) return;
    u8* p = *(u8**)((u8*)a3 + 0xA4);
    if (p == 0) return;
    u8* q = *(u8**)p;
    if (q == 0) return;
    *(s32*)(q + 0x2C) = a4;
}

// 0x800F02FC
void LockCurrentJunctionPath(BOOL a3, u32 a4) {
    u8* p = *(u8**)(gGame + 0x10000 - 0x29EC);
    if (p == 0) return;
    PathSetExitBlocked(*(u8**)(p + 0xA00), (s32)a3, (s32)a4);
}

// 0x800F032C
void UnlockCurrentJunctionPath(BOOL a3) {
    u8* p = *(u8**)(gGame + 0x10000 - 0x29EC);
    if (p == 0) return;
    PathSetExitBlocked(*(u8**)(p + 0xA00), (s32)a3, 0);
}

extern "C" {
// 0x800F0358
// Locks a junction's path (via its object reference) while exploring.
void LockJunctionPath(u32 a0, BOOL a1, u32 a2) {
    (void)a2;
    if (WorldGetPhase(WORLD) == 2) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, (s32)a0);
        PathSetExitBlocked((u8*)&ref, a1, 1);
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800F040C
// Unlocks a junction's path (via its object reference) while exploring.
void UnlockJunctionPath(u32 a0, BOOL a1) {
    if (WorldGetPhase(WORLD) == 2) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, (s32)a0);
        PathSetExitBlocked((u8*)&ref, a1, 0);
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800F070C
// Sets the state of the junction the player's character is currently on.
void SetCurrentJunctionState(u32 /*0x06*/ a0) {
    s32 state = a0 != 0;
    u8* chr = PLAYER;
    if ((*(u32*)(*(u8**)(chr + 4) + 0x1C) & 0x10) && *(u8**)(chr + 0xA00) != NULL) {
        fn_800D59F4(*(u8**)(chr + 0xA00), state);
        if (a0 == 0 && PathGetNodeType(*(u8**)(chr + 0xA00)) == 2) {
            s32 id = PathGetNodeId(*(u8**)(chr + 0xA00));
            if (id != 0) SessionReenable(gGame + 0x5C8, id);
        }
        Junction_SetOccupantsEnabled(PathGetNodeId(*(u8**)(chr + 0xA00)), state);
    }
}

// 0x800F07D0
// Sets a junction's state; refreshes the player's prompt if the player stands on it.
void SetJunctionState(u32 a0, u32 /*0x06*/ a1) {
    s32 state = a1 != 0;
    if (gObjDb != NULL) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, (s32)a0);
        if (a1 == 0 && PathGetNodeType((u8*)&ref) == 2 && a0 != 0) {
            SessionReenable(gGame + 0x5C8, (s32)a0);
        }
        fn_800D59F4(&ref, state);
        u8* chr = PLAYER;
        if ((*(u32*)(*(u8**)(chr + 4) + 0x1C) & 0x10) && chr != NULL) {
            u8* path = *(u8**)(chr + 0xA00);
            if (path != NULL && a0 == (u32)PathGetNodeId(path)) {
                if (a1 != 0) Character_ShowNodePrompt(chr, 0);
                else ExplorationPromptClear(0);
            }
        }
        Junction_SetOccupantsEnabled((s32)a0, (s32)a1);
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800F0924
// Sets a junction's text; refreshes the player's prompt if the player stands on it.
void SetJunctionText(u32 a0, u32 /*0x11*/ a1) {
    if (WorldGetPhase(WORLD) == 2) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, (s32)a0);
        PathSetNodeText((u8*)&ref, (s32)a1);
        u8* chr = PLAYER;
        if (chr != NULL && a0 == (u32)PathGetNodeId(*(u8**)(chr + 0xA00))) {
            Character_ShowNodePrompt(chr, 0);
        }
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800F0A08
// Clears a junction's text; clears the prompt if the player stands on it.
void ClearJunctionText(u32 a0) {
    if (WorldGetPhase(WORLD) == 2) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, (s32)a0);
        PathSetNodeText((u8*)&ref, 0);
        u8* chr = PLAYER;
        if (chr != NULL && a0 == (u32)PathGetNodeId(*(u8**)(chr + 0xA00))) {
            ExplorationPromptClear(0);
        }
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800F0B48
// Script callback ActivateCurrentJunction: when the player's path follower stands on a junction
// (or a0 forces it), sends the event for the node type (8, 2, 4 or 16) to the player.
void ActivateCurrentJunction(u32 /*0x06*/ a0) {
    u8* player = *(u8**)(gGame + 0xD614);
    void* path = *(void**)(player + 0xA00);
    if (path == NULL) return;
    if (!PathIsAtJunction(path) && a0 == 0) return;
    u32 ev;
    switch (PathGetNodeType(*(void**)(player + 0xA00))) {
    case 8:  ev = 0xD0354B85; break;
    case 2:  ev = 0x74027504; break;
    case 4:  ev = 0x8AD54581; break;
    case 16: ev = 0x06B0A31C; break;
    default: return;
    }
    EventSend(gEventMgr, player, NULL, ev, 0, 0, 0, 0);
}

// 0x800F0C7C
// Maps the script's exploration area value to a save-block slot and queues it at save + 0x104.
void ExplorationPreInit(u32 /*0x4A*/ a0) {
    s32 v = -1;
    ObjDbCreate();
    SpawnTableCreate();
    switch ((s32)a0) {
    case 0: v = 0; break;
    case 1: v = 1; break;
    case 2: v = 2; break;
    case 3: v = 3; break;
    case 4: v = 5; break;
    case 5: v = 6; break;
    }
    if (gSaveSystem != NULL) *(s32*)(gSaveSystem + 0x104) = v;
}

// 0x800F0D20
// Exploration start: commits the queued area, enables every junction at a path junction, and when
// the player is an animated character prepares the monster party (full health) and idle animation.
void ExplorationInit(void) {
    ExplorationHud_ResetPartSlots();
    if (gSaveSystem != NULL) {
        s32 queued = *(s32*)(gSaveSystem + 0x104);
        if (queued != -1) {
            s32 old = *(s32*)(gSaveSystem + 0x108);
            *(s32*)(gSaveSystem + 0x10C) = old;
            *(s32*)(gSaveSystem + 0x108) = queued;
            *(s32*)(gSaveSystem + 0x104) = -1;
            if (old == -1) *(s32*)(gSaveSystem + 0x10C) = *(s32*)(gSaveSystem + 0x108);
        }
    }
    if (gObjDb != NULL) {
        for (u32 i = 0; i < (u32)fn_800D3930(gObjDb); i++) {
            ObjRefBuf ref = *(ObjRefBuf*)ObjDbSelectGraph(gObjDb, (s32)i);
            if (PathIsAtJunction((u8*)&ref) != 0) PathSetNodeLoopEffect((u8*)&ref, 1);
            ObjRefDtor((u8*)&ref, -1);
        }
    }
    if (*(s32*)(gGame + 0xFE0) == 0) {
        u8* chr = PLAYER;
        if (chr != NULL && (*(u32*)(*(u8**)(chr + 4) + 0x1C) & 0x2000)) {
            if (*(s32*)(gSaveSystem + 0x10E8) == 0) {
                u8* m = LabAllocMonster(gSaveSystem + 0xA30);
                if (m != NULL) {
                    MonsterBuildPreset(m, 0);
                    *(u8*)(m + 0x4A) = 1;
                    for (s32 i = 0; i < 5; i++) {
                        PartInstance* p = *(PartInstance**)(m + 4 + i * 4);
                        if (p != NULL) {
                            PartSetQuality(p, 100);
                            PartSetHealth(p, PartGetMaxHealth(p));
                        }
                    }
                }
            }
            if ((*(VFn0*)(*(u8**)chr + 0xF0))(chr) == 0) {
                u8* m = SaveGetCurrentMonster(gSaveSystem);
                for (s32 i = 0; i < 5; i++) {
                    PartInstance* p = *(PartInstance**)(m + 4 + i * 4);
                    if (p != NULL) PartSetHealth(p, PartGetMaxHealth(p));
                }
                CharacterSetMonster(chr, m);
                CharacterBuildFighter(chr, 0, 0);
            }
            CharacterBindNearestNode(chr);
            CharacterPlayLimbAnim(chr, gStrIdleReg, 1, 1);
        }
    }
}

// 0x800F10DC
// Switches an entity's NIS move mode on/off and sends the matching event.
void SetEntityMoveInNIS(void* a0, u32 /*0x06*/ a1) {
    u8* ent = (u8*)a0;
    if (ent != NULL && (*(s32*)(*(u8**)(ent + 0x4) + 0x1C) & 0x10)) {
        if ((s32)a1 != 0) {
            CharacterSetMoveInNIS(ent, 1);
            u8* path = *(u8**)(ent + 0xA00);
            if (gNisFsmActive != 0) {
                if (path != NULL && PathAtWaypoint((PathFollower*)path) != 0) {
                    EventSend(gEventMgr, ent, NULL, 0x33EE55C6u, 0, 0, 0, 0);
                    return;
                }
                EventSend(gEventMgr, ent, NULL, 0xF4D7ABu, 0, 0, 0, 0);
            }
        } else {
            CharacterSetMoveInNIS(ent, 0);
            if (gNisFsmActive != 0) {
                EventSend(gEventMgr, ent, NULL, 0x4F9213C1u, 0, 0, 0, 0);
            }
        }
    }
}
}

// 0x800F11E4
void EnableFieldRepair(u32 a3) {
    if (gSaveSystem == 0) return;
    *(u8*)(gSaveSystem + 0xA25) = (a3 != 0);
}

extern "C" {
// 0x800F1204
// Sets an entity's AI mode (+0x87C), sub-mode (+0x880) and parameter (+0x888) from a command hash.
void SetEntityMovementAI(void* a0, u32 a1, u32 a2) {
    u8* ent = (u8*)a0;
    if (ent != NULL && (*(s32*)(*(u8**)(ent + 0x4) + 0x1C) & 0x10)) {
        switch ((s32)a1) {
        case 0x1C765CF4:
            *(s32*)(ent + 0x87C) = 0;
            *(s32*)(ent + 0x888) = 0;
            return;
        case (s32)0xE6BE4FBE:
            *(s32*)(ent + 0x87C) = 1;
            *(s32*)(ent + 0x880) = 3;
            *(s32*)(ent + 0x888) = 0;
            return;
        case (s32)0xB7DEA2AC:
            *(s32*)(ent + 0x87C) = 3;
            *(s32*)(ent + 0x888) = 0;
            return;
        case 0x655CDA89:
            *(u32*)(ent + 0x888) = a2;
            *(s32*)(ent + 0x87C) = 4;
            return;
        case (s32)0x90E9F6B6:
            *(u32*)(ent + 0x888) = a2;
            *(s32*)(ent + 0x87C) = 3;
            return;
        case (s32)0xF2DBEE2B:
            CharacterResetRace((Character*)ent);
            *(s32*)(ent + 0x880) = 0;
            *(s32*)(ent + 0x87C) = 1;
            return;
        case 0x10A62FEB:
            CharacterResetRace((Character*)ent);
            *(s32*)(ent + 0x880) = 2;
            *(s32*)(ent + 0x87C) = 1;
            return;
        case 0x662A3DA3:
            CharacterResetRace((Character*)ent);
            *(s32*)(ent + 0x880) = 1;
            *(s32*)(ent + 0x87C) = 1;
            break;
        }
    }
}
}

// Enemy and hazard timers.
// 0x800F1384
void SetEnemyIdleTime(void* a3, f32 f1) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x20)) return;
    *(f32*)((u8*)a3 + 0xC44) = f1;
}

extern "C" {
// 0x800F139C
// Distance (truncated to int) from the player to the position of the given junction.
s32 GetPlayerDistanceToJunction(u32 a0) {
    s32 result = 0;
    u8* player = PLAYER_ENT();
    u8 ref[0x404];
    u8* src = ObjDbLookup(gObjDb, (s32)a0);
    CopyObjRef(ref, src);
    if (player != NULL && WorldGetPhase(gGame + 0xD5F0) == 2) {
        Vec3* pos = PathGetPosition((PathFollower*)ref);
        f32* pp = *(f32**)(player + 0x4);
        f32 dx = pp[0] - pos->x;
        f32 dy = pp[1] - pos->y;
        f32 dz = pp[2] - pos->z;
        result = (s32)SqrtGuard(dz * dz + (dx * dx + dy * dy));
    }
    ObjRefDtor(ref, -1);
    return result;
}

// 0x800F17B4
// True when no game event / cutscene / conversation is active.
u32 /*0x06*/ CheckNoGameEventsActive(void) {
    u32 result = 1;
    u8* a = World_FindObjectKind15(0);   // asm passes caller's leftover r3 (callback has no args)
    u8* b = (u8*)World_FindEntityType16();
    if (Conversation_IsActiveOrPending() != 0 || Fader_IsDone() == 0 ||
        (a != NULL && *(u8*)(a + 0x54) != 0 && WorldGetPhase(gGame + 0xD5F0) != 6) ||
        (b != NULL && *(u8*)(b + 0xA4) != 0) || gSpecialCameraSlerping != 0) {
        result = 0;
    }
    return result;
}

// 0x800F18BC
// Makes the player's path follower take an exit, restores speed and plays the explore anim.
void MovePlayerDirection(BOOL a0) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* player = PLAYER_ENT();
        PathTakeExit(*(PathFollower**)(player + 0xA00), a0, 1);
        PathSetSpeed(*(PathFollower**)(player + 0xA00), *(f32*)(player + 0x9F4));
        PlayCharacterAnimation((Character*)player, 1u, 0xF5770040u, 1u);   // "explore1"
        ExplorationPromptClear(0);
    }
}
}

// 0x800F1A10
void InitPreloadFader(s32 a3) {
    Fader_Start(a3 != 0, lbl_805FEB04);
}

extern "C" {
// 0x800F1A88
// Tail call: if the target is non-null, calls its virtual at +0x58 on it.
void KillProp(u32 a0) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (obj == NULL) return;
    (*(void (**)(u8*))(*(u8**)obj + 0x58))(obj);
}

// 0x800F1AA4
// Activates an entity: if flagged 0x200000 call its vtable slot 0x14 under a scoped lock,
// otherwise set flag 0x800; always clears flag 0x80.
void ActivateEntity(void* a0) {
    u8* ent = (u8*)a0;
    if (ent != NULL) {
        u8* data = *(u8**)(ent + 0x4);
        s32 flags = *(s32*)(data + 0x20);
        if (flags & 0x200000) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(void (**)(void*, s32))(*(u8**)ent + 0x14))(ent, 1);
            ScopedLockDtor(&lock, -1);
        } else {
            *(s32*)(data + 0x20) = flags | 0x800;
        }
        *(s32*)(*(u8**)(ent + 0x4) + 0x20) &= 0xFFFFFF7F;
    }
}

// 0x800F1B98
// Moves an enemy to the position of the path junction with the given id (only in phase 2).
void SetEnemyToJunction(void* a0, u32 a1) {
    u8* e = (u8*)a0;
    u8 ref[0x404];
    if (e == NULL || WorldGetPhase(gGame + 0xD5F0) != 2) return;
    u8* rec = ObjDbLookup(gObjDb, (s32)a1);
    memcpy(ref, rec, 0x404);
    Vec3* pos = PathGetPosition((PathFollower*)ref);
    f32 x = pos->x, y = pos->y, z = pos->z;
    u8* st = *(u8**)(e + 0x4);
    *(f32*)(st + 0x0) = x;
    *(f32*)(st + 0x4) = y;
    *(f32*)(st + 0x8) = z;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x8000;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x10000000;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x4000;
    *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x10000000;
    ObjDbReleasePath(gObjDb, *(void**)(e + 0xA00), y, x);
    fn_80053550(e, 0);
    CharacterBindNearestNode(e);
    ObjRefDtor(ref, -1);
}

// 0x800F2974
ScriptValue PartAction1GetCost(s32 a0) {
    return PartActionCost(a0, 0);
}

// 0x800F2B48
ScriptValue PartAction1GetValue(s32 a0) {
    return PartActionValue(a0, 0);
}

// 0x800F3094
s32 PartAction1GetIsTarget(s32 a0, s32 a1) {
    return PartActionIsTarget(a0, a1, 0);
}

// 0x800F35C4
ScriptValue PartAction2GetCost(s32 a0) {
    return PartActionCost(a0, 1);
}

// 0x800F3928
ScriptValue PartAction2GetValue(s32 a0) {
    return PartActionValue(a0, 1);
}

// 0x800F3AF4
s32 PartAction2GetTarget1(s32 a0) {
    TargetListBuf list;
    if (a0 >= 0 && a0 < PortPartRows()) {
        DecodePartActionTargets(a0, 1, &list);
        if (list.count > 0) {
            s32 limb = list.limbs[0];
            TargetListDestroy(&list, -1);
            return limb;
        }
        TargetListDestroy(&list, -1);
    }
    return -1;
}

// 0x800F3BF0
s32 PartAction2GetTarget2(s32 a0) {
    TargetListBuf list;
    if (a0 >= 0 && a0 < PortPartRows()) {
        DecodePartActionTargets(a0, 1, &list);
        if (list.count > 1) {
            s32 limb = list.limbs[1];
            TargetListDestroy(&list, -1);
            return limb;
        }
        TargetListDestroy(&list, -1);
    }
    return -1;
}

// 0x800F3CEC
s32 PartAction2GetIsTarget(s32 a0, s32 a1) {
    return PartActionIsTarget(a0, a1, 1);
}

// 0x800F3E04
// Does the part have an enhancement? On the recipe/parts screens the matching enhancement
// entry only counts if the player owns the part at the screen's selected tier.
s32 PartHasEnhancement(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        s32 enhancement = def.unk20;
        for (s32 i = 0; i < 0x9C; i++) {
            u8* entry = *(u8**)(gGameDb->data + 0x6C18) + i * 0x24;
            if (*(s32*)(entry + 0x20) != a0) continue;
            if (CurrentScreen_Recipes() != 0) {
                if (SavePartTierOwned(gSaveSystem, i, (u8)Recipes_GetSelectedTier()) == 0) return 0;
            } else if (CurrentScreen_Parts() == 1) {
                if (SavePartTierOwned(gSaveSystem, i, Parts_GetSelectedPartTier()) == 0) return 0;
            }
            if (enhancement != -1) return 1;
        }
    }
    return 0;
}
}

// 0x800F4558
s32 CanDoFieldRepair(void) {
    return CombatHud_CanFieldRepair();
}

// Save and journal wrappers.
// 0x800F49AC
void ShowQuestCompleteEvent(u32 a3) {  // lint:ok the callee is SaveQueueNotice in the asm
    SaveQueueNotice(gSaveSystem, 3, (s32)a3);
}

// 0x800F49BC
u32 HasActiveQuest(void) {
    s32 v = *(s32*)(gGame + 0x10000 - 0x29E0);
    if (v == 0) v = *(s32*)(gGame + 0x10000 - 0x2A10);
    return v != 0;
}

// 0x800F4A70
void EndQuestTimer(void) {
    SessionStopTimer(gGame + 0x5C8);
}

// 0x800F4F94
void SetAnimatedCamera(void* a3) {
    if (a3 == 0) return;
    if (gBattleScene == 0) return;
    *(void**)(gBattleScene + 0x4D4) = a3;
}

// 0x800F58F4
void RestoreFOV(void) {
    CameraSetFov(gCamera, *(f32*)(gGame + 0x20));
}

// 0x800F5A48
u32 GetPerformFieldRepair(void) {
    if (*(s32*)(gGame + 0xFE0) != 0) return 0;
    if (*(s32*)(gSaveSystem + 0xA1C) == 0) return 0;
    return 1;
}

// 0x800F5E44
u32 IsCombatWon(void) {
    if (gBattle == 0) return 1;
    return *(s32*)(gBattle + 0xA4C) == *(s32*)(gBattle + 0xA00);
}

// 0x800F6048
u32 CheckLastMonsterKilled(u32 a3) {
    return *(u32*)(gSaveSystem + 0x134) == a3;
}

// 0x800F6060
void prop_selected(void) {
}

// 0x800F6064
void AddCastleCamera(u32 a3, u32 a4) {  // lint:ok EventTargetList_Add result is not used by the callers in the asm
    EventTargetList_Add(a3, a4);
}

extern "C" {
// 0x800F6068
// Points the camera at the locator pair (from hash a0, to hash a1) and sets its zoom a2.
void SetFixedCamera(u32 a0, u32 a1, f32 a2) {
    u8* from = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, a0);
    u8* to = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, a1);
    if (from != NULL && to != NULL) {
        u8* cam = *(u8**)(gScriptCtx + 4);
        (*(void (**)(u8*, s32))(*(u8**)cam + 0xC))(cam, 6);
        (*(void (**)(u8*, u8*, u8*))(*(u8**)cam + 0x2C))(cam, from + 8, to + 8);
        (*(void (**)(u8*, f32))(*(u8**)cam + 0x30))(cam, a2);
    }
}

// 0x800F6134
// Pans the camera to junction a0 during the exploration phase: aims it 12.5 units back along the
// camera's current view direction from the junction's path position, then blends over a1.
void PanCameraToJunction(u32 a0, f32 a1) {
    u32 rec[0x101];
    f32 camUp[3];
    f32 view[3];
    f32 camAux[3];
    f32 dir[3];
    f32 eye[3];
    f32 pos[3];
    Vec3* pp;
    u8* src;
    u8* cam;
    f32 len2;
    f32 inv;
    s32 i;

    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        src = ObjDbLookup(gObjDb, (s32)a0);
        for (i = 0; i < 0x101; i++) {
            rec[i] = *(u32*)(src + i * 4);
        }
        pp = PathGetPosition((PathFollower*)rec);
        pos[0] = pp->x;
        pos[1] = pp->y;
        pos[2] = pp->z;
        cam = *(u8**)(gScriptCtx + 4);
        Entity_GetOrientationAxes(cam, camUp, view, camAux);
        len2 = (view[2] * view[2]) + ((view[0] * view[0]) + (view[1] * view[1]));
        if (len2 == 0.0f) {
            dir[2] = 0.0f;
            dir[1] = 0.0f;
            dir[0] = 0.0f;
        } else {
            inv = 1.0f / sqrtf(len2);
            dir[0] = view[0] * inv;
            dir[1] = view[1] * inv;
            dir[2] = view[2] * inv;
        }
        view[0] = dir[0] * 12.5f;
        view[1] = dir[1] * 12.5f;
        view[2] = dir[2] * 12.5f;
        eye[0] = pos[0] - view[0];
        eye[1] = pos[1] - view[1];
        eye[2] = pos[2] - view[2];
        cam = *(u8**)(gScriptCtx + 4);
        (*(CamModeFn*)(*(u8**)cam + 0xC))(cam, 6);
        cam = *(u8**)(gScriptCtx + 4);
        (*(CamLookFn*)(*(u8**)cam + 0x2C))(cam, eye, pos);
        cam = *(u8**)(gScriptCtx + 4);
        (*(CamBlendFn*)(*(u8**)cam + 0x30))(cam, a1);
        ObjRefDtor((u8*)rec, -1);
    }
}

// 0x800F63F4
// Restores the normal camera when the world is in phase 2 (copies the saved value and blends
// over 1.5 s); phases 1 and 7 call the short camera reset instead.
void SetNormalCamera(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        *(s32*)(*(u8**)(gScriptCtx + 8) + 0x2C0) = *(s32*)(gGame + 0xD614);
        u8* cam = *(u8**)(gScriptCtx + 4);
        (*(void (**)(u8*))(*(u8**)cam + 0x10))(cam);
        (*(void (**)(u8*, f32))(*(u8**)cam + 0x30))(cam, 1.5f);   // 1.5f (lbl_805FEB74, value assumed)
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1 || WorldGetPhase(gGame + 0xD5F0) == 7) {
        fn_8012649C();
    }
}

// 0x800F64B4
void VariableToNormalCamera(f32 a0) {
    u8* obj;

    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        *(s32*)(*(u8**)(gScriptCtx + 0x8) + 0x2C0) = *(s32*)(gGame + 0xD614);
        obj = *(u8**)(gScriptCtx + 0x4);
        ((void (*)(void*))(*(void**)(*(u8**)obj + 0x10)))(obj);
        obj = *(u8**)(gScriptCtx + 0x4);
        ((void (*)(void*, f32))(*(void**)(*(u8**)obj + 0x30)))(obj, a0);
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        fn_8012649C();
    }
}

// 0x800F65E8
// Switches the camera object to mode 6 and aims it along the vector from target+0x80 to
// target+0x98: positions it 0.8 units behind the start point and sets its blend time to 2.0.
void TransitionToRopeCamera(void) {
    u8* cam = *(u8**)(gScriptCtx + 4);
    (*(void (**)(void*, s32))(*(u8**)cam + 0xC))(cam, 6);
    u8* t = *(u8**)(gScriptCtx + 8);
    f32 dx = *(f32*)(t + 0x98) - *(f32*)(t + 0x80);
    f32 dy = *(f32*)(t + 0x9C) - *(f32*)(t + 0x84);
    f32 dz = *(f32*)(t + 0xA0) - *(f32*)(t + 0x88);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 dir[3];
    if (lbl_805FEB0C == len2) {
        dir[0] = dir[1] = dir[2] = lbl_805FEB0C;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = dx * inv;
        dir[1] = dy * inv;
        dir[2] = dz * inv;
    }
    f32 k = lbl_805FEB80;
    f32 back[3] = {dir[0] * k, dir[1] * k, dir[2] * k};
    f32 pos[3];
    pos[0] = *(f32*)(t + 0x80) - back[0];
    pos[1] = *(f32*)(t + 0x84) - back[1];
    pos[2] = *(f32*)(t + 0x88) - back[2];
    cam = *(u8**)(gScriptCtx + 4);
    // Slot 0x2C also receives two Vec3 by value on the stack: `back` then `dir`.
    (*(void (**)(void*, f32*, u8*, const f32*, const f32*))(*(u8**)cam + 0x2c))(cam, pos, t + 0x98, back, dir);
    cam = *(u8**)(gScriptCtx + 4);
    (*(void (**)(void*, f32))(*(u8**)cam + 0x30))(cam, lbl_805FEB48);
}

// 0x800F6774
// Walks every loaded zone's entity list; for each CIAnimatedProp (type 0xCC05AC21) clears byte
// +0x54 and resets the camera object (slots 0x10, 0x14(0), 0x94, 0x24(world+8 id), 0x50(0)).
void StopUsingAnimatedCamera(void) {
    for (s32 z = 0; z <= *(s32*)(*(u8**)gWorldState + 0x4); z++) {
        if (ZoneIsLoaded(gWorldState, z)) {
            u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
            for (s32 i = 0; i < *(u8*)(zone + 0xAC); i++) {
                u8* ent = *(u8**)(*(u8**)(zone + 0xA8) + i * 4);
                if (*(u32*)(ent + 0x4) == 0xCC05AC21u) {  // "CIAnimatedProp"
                    *(u8*)(ent + 0x54) = 0;
                    u8* cam = *(u8**)(gScriptCtx + 4);
                    (*(void (**)(void*))(*(u8**)cam + 0x10))(cam);
                    cam = *(u8**)(gScriptCtx + 4);
                    (*(void (**)(void*, s32))(*(u8**)cam + 0x14))(cam, 0);
                    cam = *(u8**)(gScriptCtx + 4);
                    (*(void (**)(void*))(*(u8**)cam + 0x94))(cam);
                    cam = *(u8**)(gScriptCtx + 4);
                    (*(void (**)(void*, s32))(*(u8**)cam + 0x24))(cam, *(s32*)(*(u8**)(*(u8**)gWorldState + 0x8) + 0x4));
                    cam = *(u8**)(gScriptCtx + 4);
                    (*(void (**)(void*, s32))(*(u8**)cam + 0x50))(cam, 0);
                }
            }
        }
    }
}

// 0x800F68A8
// Script callback: clears byte +0x54 of every object in every loaded zone's object list.
void DisableAllCameraInfluenceInZone(void) {
    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            for (s32 i = 0; i < *(u8*)(res + 0xAC); i++) {
                u8* obj = *(u8**)(*(u8**)(res + 0xA8) + i * 4);
                if (obj != NULL) {
                    *(u8*)(obj + 0x54) = 0;
                }
            }
        }
    }
}

// 0x800F695C
// Starts a cutscene (NIS) state machine: flushes the screen sets, optionally switches the world
// to mode a0 and hides the conversation HUD, then (in exploration phase 2) wakes every entity
// that supports it with the 0x4F9213C1 event.
void StartNISFSM(u32 a0) {
    if (*(s32*)(gGame + 0xFE0) == 0 || WorldGetPhase(gGame + 0xD5F0) == 6) {
        fn_8018DEF4(gScreenSets);
        if (a0 != 0) {
            fn_800D816C(gGame + 0xD5F0, (s32)a0);
            gNisFsmActive = 1;
            ConversationHideHUDInfo();
        }
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            for (s32 i = 0; i < 0x20; i++) {
                u8* e = *(u8**)(gGame + 0x140 + i * 4);
                if (e != NULL && (*(s32 (**)(void*))(*(u8**)e + 0x4C))(e) == 0) {
                    e = *(u8**)(gGame + 0x140 + i * 4);
                    if ((*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) && *(u8*)(e + 0x895) == 0) {
                        EventSend(gEventMgr, e, NULL, 0x4F9213C1u, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
}

// 0x800F6B00
// Sends the pause event to every exploration character (gGame + 0x140, 0x20 slots) that is an
// ordinary character, has flag 0x10 on its definition and is not already paused (+0x895).
void PauseAllExplorationCharacters(void) {
    u8** slot = (u8**)(gGame + 0x140);
    for (s32 i = 0; i < 0x20; i++, slot++) {
        u8* ch = *slot;
        if (ch != NULL && (*(VFnThisS32*)(*(u8**)ch + 0x4C))(ch) == 0) {
            u8* c = *slot;
            if ((*(u32*)(*(u8**)(c + 0x4) + 0x1C) & 0x10) && *(u8*)(c + 0x895) == 0) {
                EventSend(gEventMgr, c, NULL, 0x4F9213C1u, 0, 0, 0, 0);
            }
        }
    }
}

// 0x800F6D48
void StartWiiInputGame(void) {
    ControlsLock(*(u8**)(gGame + 0xD614), 1);
    for (s32 i = 0; i < 0x20; i++) {
        u8* obj = *(u8**)(gGame + 0x140 + i * 4);
        if (obj == NULL) continue;
        if ((*(VFnS32*)(*(u8**)obj + 0x4C))(obj) != 0) continue;
        u8* def = *(u8**)(obj + 0x4);
        if ((*(u32*)(def + 0x1C) & 0x10) == 0) continue;
        if (*(u8*)(obj + 0x895) != 0) continue;
        EventSend(gEventMgr, obj, NULL, 0x4F9213C1u, 0, 0, 0, 0);
    }
    ExplorationPromptClear(0);
    UIScreen_Push(0xAA7F5A69u);
}
}

// 0x800F7634
void PushFSM(u32 a3) {
    HudShowConversation(*(void**)(gGame + 0x10000 - 0x29CC), (s32)a3);
}

// 0x800F764C
void PopFSM(void) {
    *(u8*)(*(u8**)(gGame + 0x10000 - 0x29CC) + 0x430) = 1;
}

extern "C" {
// 0x800F76DC
// Shows or hides the player avatar (entity gGame+0xD614) and its five attachments (+0xC50..).
void SetPlayerAvatarRenderFlag(u32 a0) {
    u8* e = *(u8**)(gGame + 0xD614);
    if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x2000) {
        u8* p = e;
        for (s32 i = 0; i < 5; i++, p += 4) {
            if (*(s32*)(p + 0xC50) != 0) Entity_CompositeCharacterPart_SetActive(*(u8**)(p + 0xC50), a0 != 0, 0);
        }
    }
    EntitySetShown(e, a0 != 0);
}

// 0x800F7808
// Script callback (type 0x67): freezes the camera when a0 > 0 (signed).
void FreezeCamera(u32 a0) {
    gCameraControlFlags[0] = (s32)a0 > 0;
}

// 0x800F781C
void SpawnCoffinProjectile(void) {
    u8* game = *(u8**)(gGame + 0xD614);
    u8* pos = *(u8**)(game + 0x4);
    f32 x = *(f32*)(pos + 0x0);
    f32 y = *(f32*)(pos + 0x4);
    f32 z = *(f32*)(pos + 0x8);
    f32 top = 25.0f + z;
    f32 a[3] = { x, y, top };
    f32 b[3] = { x - x, y - y, z - top };
    SpawnHelperAttached(a, (void*)(uintptr_t)*(s32*)(*(u8**)gWorldState + 0x74), b);
}
}

// 0x800F78EC
void* GetPlayerAvatarEntity(void) {
    return *(void**)(gGame + 0x10000 - 0x29EC);
}

extern "C" {
// 0x800F7938
// Plays the intro for a conversation type: cases 0/1 reset the fighters and call
// ConversationCameraUpdate, case 2/4/default call ConversationAimCamera, case 3 sets the portrait texture of the
// conversation screen from a (key -> row) table, case 5 does nothing.
void Wii_PlayConversationIntro(BOOL a0) {
    switch (a0) {
    case 0:
    case 1:
        ConversationIntroResetFighters();
        ConversationCameraUpdate(lbl_805FEB0C);
        break;
    case 2:
    case 4:
        ConversationIntroResetFighters();
        ConversationAimCamera();
        break;
    case 3: {
        s32 tbl[22];
        memcpy(tbl, lbl_80347E10, 0x58);
        s32 row = 0xD;
        for (s32 i = 0; i < 0xB;) {
            if ((u32)tbl[i * 2] == (u32)GetConversationNameId()) {
                row = tbl[i * 2 + 1];
                break;
            }
            i++;
        }
        u8* ent = *(u8**)(gGameDb->data + 0x8930) + row * 8;
        s32 tex = (s32)(intptr_t)QuestFormatIconName(*(s8*)(ent + 0x4));  // lint:ok 32-bit slot
        void* set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            void* w = ScreenSetFindWidget(set, 0xBEF77BAEu);
            if (w != NULL) {
                void* c = UIWidgetFindChild(w, 0x5881687Au);
                if (c != NULL) {
                    UISetTexture((u8*)c, tex);
                }
            }
            UIEvent_SendToScreen(0x240C8EE2u, 0xBEF77BAEu);
        }
        break;
    }
    case 5:
        break;
    default:
        ConversationAimCamera();
        break;
    }
    u8* o = (u8*)World_FindEntityType16();
    if (o != NULL) {
        *(u8*)(o + 0x54) = 0;
    }
}

// 0x800F7D98
void Wii_StartConversationFX(BOOL a0) {
    f32 v1[7];
    f32 v2[6];

    if (a0 == 0) {
        v1[0] = 0.0f;
        v1[1] = 0.0f;
        v1[2] = 0.0f;
        v1[3] = 1.0f;
        v1[4] = 1.0f;
        v1[5] = 0.0f;
        v1[6] = 20.01f;
        FrameFx_StartEffect(gFrameFx, 4, 0, v1);
        v2[0] = 1.0f;
        v2[1] = 0.041666668f;
        v2[2] = 1.0f;
        v2[3] = 1.0f;
        v2[4] = 1.0f;
        v2[5] = 0.8f;
        FrameFx_StartEffect(gFrameFx, 0x10, 0, v2);
    }
}
}

// 0x800F826C
void SetCastleAccess(u32 a3, u32 a4) {
    SaveSetFlag2(gSaveSystem, (u8)a3, a4 != 0);
}

extern "C" {
// 0x800F8344
// Teleports the character with id a0 to (a1, a2, a3): writes the position and a look-at
// quaternion (forward +Z, up +Y) into its sub-record at +0x4 and flags it as moved.
void MoveEntityToLocation(u32 a0, f32 a1, f32 a2, f32 a3) {
    f32 up[3];
    f32 fwd[3];
    f32 q[4];
    u8* ent;
    u8* rec;

    ent = (u8*)CharacterFind((s32)a0);
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    fwd[2] = 1.0f;
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    fn_801458B0(q, up, fwd);
    rec = *(u8**)(ent + 0x4);
    *(f32*)(rec + 0x0) = a1;
    *(f32*)(rec + 0x4) = a2;
    *(f32*)(rec + 0x8) = a3;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x8000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x10000000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x4000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x10000000;
    rec = *(u8**)(ent + 0x4);
    *(f32*)(rec + 0xC) = q[0];
    *(f32*)(rec + 0x10) = q[1];
    *(f32*)(rec + 0x14) = q[2];
    *(f32*)(rec + 0x18) = q[3];
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x8000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x10000000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x4000;
    rec = *(u8**)(ent + 0x4);
    *(u32*)(rec + 0x20) |= 0x10000000;
}

// 0x800F84A8
// Sets an entity's orientation from euler angles scaled by 2/pi and flags it for update.
void RotateEntityAroundAxis(u32 a0, f32 a1, f32 a2, f32 a3) {
    Quat q;
    Vec3 euler;
    u8* ent = (u8*)CharacterFind((s32)a0);
    euler.x = a1 * 0.63661975f;
    euler.y = a2 * 0.63661975f;
    euler.z = a3 * 0.63661975f;
    EulerToQuat(&q, &euler);
    u8* st = *(u8**)(ent + 0x4);
    *(f32*)(st + 0xC) = q.x;
    *(f32*)(st + 0x10) = q.y;
    *(f32*)(st + 0x14) = q.z;
    *(f32*)(st + 0x18) = q.w;
    *(s32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x8000;
    *(s32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
    *(s32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x4000;
    *(s32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
}
}

// 0x800F85BC
u32 IsWiiSelectorActive(void) {
    return WiiSelector_IsActive();
}

// 0x800F85F4
void RemoveCharacterParticleEffect(u32 a3, u32 a4) {  // lint:ok the callee is CharacterRemoveParticleEffect in the asm
    CharacterRemoveParticleEffect((u8*)(uintptr_t)a3, a4 != 0);
}

extern "C" {
// 0x800F8824
// Rocket hit: notify the world, then send the impact event to the target stored at +0x24C.
void OnRocketImpact(void* a0) {
    if (a0 != NULL) {
        WorldSendEvent(gGame + 0xD5F0, 0x0E5396E4, 0, 0, 0);
        u8* target = *(u8**)((u8*)a0 + 0x24C);
        if (target != NULL) {
            EventSend(gEventMgr, target, NULL, 0x1F5C4DB7u, 0, 0, 0, 0);
        }
    }
}

// 0x800F88AC
// Fires a rocket at an entity: aims from the default muzzle point (or from just above the
// target when its flag bit is set) to the target's position, spawns the helper and stores the
// direction vector at +0x1AC of the spawned object.
void FireRocketAtEntity(void* a0) {
    if (a0 == NULL) return;
    u8* world = *(u8**)gWorldState;
    void* owner = *(void**)(world + 0x78);
    if (owner == NULL) return;
    u8* ent = (u8*)a0;
    u8* pos = *(u8**)(ent + 0x4);
    f32 target[3];
    f32 origin[3];
    target[0] = *(f32*)(pos + 0x0);
    target[1] = *(f32*)(pos + 0x4);
    target[2] = *(f32*)(pos + 0x8);
    origin[0] = lbl_80345FC0[0];
    origin[1] = lbl_80345FC0[1];
    origin[2] = lbl_80345FC0[2];
    if ((*(u32*)(*(u8**)(ent + 0x4) + 0x1C) >> 13) & 1) {
        origin[0] = target[0];
        origin[1] = target[1];
        origin[2] = (f32)(10.0 + (f64)target[2]);
    }
    f32 args[9];   // origin, direction, direction (passed to the spawn call as a block)
    f32 dx = target[0] - origin[0];
    f32 dy = target[1] - origin[1];
    f32 dz = target[2] - origin[2];
    args[3] = dx;
    args[4] = dy;
    args[5] = dz;
    args[6] = dx;
    args[7] = dy;
    args[8] = dz;
    args[0] = origin[0];
    args[1] = origin[1];
    args[2] = origin[2];
    u8* spawned = (u8*)SpawnHelperAttached(args, owner, target);
    if (spawned != NULL) {
        *(f32*)(spawned + 0x1AC) = args[6];
        *(f32*)(spawned + 0x1B0) = args[7];
        *(f32*)(spawned + 0x1B4) = args[8];
    }
}
}

// 0x800F8E5C
void SetHazardIdleTime(void* a3, f32 f1) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    *(f32*)((u8*)a3 + 0x274) = f1;
}

// 0x800F8E7C
void SetHazardAttackTime(void* a3, f32 f1) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    *(f32*)((u8*)a3 + 0x278) = f1;
}

// 0x800F8F10
void StartHazardEffect(void* a3, u32 a4) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    Hazard_StartEffect((u8*)a3, a4);
}

// 0x800F8F28
void StopHazardEffect(void* a3) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    Hazard_StopEffect((u8*)a3);
}

extern "C" {
// 0x800F8F40
// Script callback AddPlayerMonsterFromDatabase: allocates a lab monster from preset a0, sets its
// parts to quality 100 / full health, flags it (+0x4A) and names it from the preset name text.
void AddPlayerMonsterFromDatabase(u32 /*0x44*/ a0) {
    u8* m = LabAllocMonster(gSaveSystem + 0xA30);
    if (m != NULL) {
        MonsterBuildPreset(m, (s32)a0);
        *(u8*)(m + 0x4A) = 1;
        for (s32 i = 0; i < 5; i++) {
            PartInstance* part = *(PartInstance**)(m + 4 + i * 4);
            if (part != NULL) {
                PartSetQuality(part, 100);
                PartSetHealth(part, PartGetMaxHealth(part));
            }
        }
    }
    if (m == NULL) return;

    // The preset record (0x48 bytes) holds the name text hash at +8.
    u8* spec = *(u8**)(gGameDb->data + 0x9180) + a0 * 0x48;
    s32 id = TextIdFromHash(*(u32*)(spec + 4));
    const char* name;
    if (id == -1) {
        name = gStrNotFound;
    } else if (((u32)id & 0x80000000u) && (*(StringTable**)&gStringTable2) != NULL) {
        u8* t = (u8*)(*(StringTable**)&gStringTable2);
        const char** arr = *(const char***)(t + 0x0);
        u32 idx = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && idx < *(u32*)(t + 0xC)) name = arr[idx];
        else name = gEmptyString;
    } else {
        u8* t = (u8*)gStringTable;
        const char** arr = *(const char***)(t + 0x0);
        if (arr != NULL && (u32)id < *(u32*)(t + 0xC)) {
            name = arr[(u32)id];
        } else {
            name = gEmptyString;
            if (id == -1) name = gStrNotFoundUpper;   // unreachable: id == -1 handled above
        }
    }
    if (name != NULL) MonsterSetName(m, name);
}
}

// 0x800F90E0
s32 GetPropInstanceData(void* a3) {
    s32 r = 0;
    if (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x40) r = *(s32*)((u8*)a3 + 0x1AC);
    return r;
}

extern "C" {
// 0x800F92B0
// Distance from the entity's position (at +4 of a0) to the player's position (player at gGame+0xD614).
f32 GetDistanceToPlayer(void* a0) {
    f32 dist = 0.0f;
    u8* pos = *(u8**)((u8*)a0 + 0x4);
    u8* player = *(u8**)(gGame + 0xD614);
    u8* ppos = *(u8**)(player + 0x4);
    f32 dx, dy, dz, d2;

    dx = *(f32*)(pos + 0x0) - *(f32*)(ppos + 0x0);
    dy = *(f32*)(pos + 0x4) - *(f32*)(ppos + 0x4);
    dz = *(f32*)(pos + 0x8) - *(f32*)(ppos + 0x8);
    d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (d2 > 0.0f) {
        dist = sqrtf(d2);
    }
    return dist;
}

// 0x800F9378
// Sets the byte at +0xC85 of the object reached through a0's method at slot 0xCC and its
// +0x24 / +0x1C pointers (minus 0xC48), unless gGame flag +0x24 is set or the battle's slot at
// +0xA0C holds 3.
void PlaySwitchBackAnimation(void* a0) {
    if (gGame[0x24] != 0) return;
    u8* st = NULL;
    if (gBattle != NULL) st = *(u8**)(gBattle + 0xA0C);
    if (st == NULL || *(s32*)st != 3) {
        u8* x = (*(GetPtrFn*)(*(u8**)a0 + 0xCC))(a0);
        u8* p = *(u8**)(*(u8**)(x + 0x24) + 0x1C);
        if (p != NULL) p -= 0xC48;
        *(u8*)(p + 0xC85) = 1;
    }
}

// 0x800F942C
// Marks the opposing fighter's sustained-reaction flag (+0xC86) so its reaction keeps playing;
// only when no round is active or the round state is 0-2.
void PlaySustainedAnimation(void* a0) {
    if (*(u8*)(gGame + 0x24) != 0) return;
    if (gBattle == NULL) return;
    u8* round = *(u8**)(gBattle + 0xA0C);
    if (round == NULL || *(u32*)round <= 2U) {
        s32 side;
        u8* ch = OpponentCharacter((u8*)a0, &side);
        *(u8*)(ch + 0xC86) = 1;
    }
}

// 0x800F9550
// Plays the hit reaction on the opposing fighter's limbs once its pending-injury flag (+0xC86)
// is set, then clears the flag.
void PlayInjuredAnimation(void* a0) {
    if (*(u8*)(gGame + 0x24) != 0) return;
    if (gBattle == NULL) return;
    s32 side;
    u8* ch = OpponentCharacter((u8*)a0, &side);
    if (*(u8*)(ch + 0xC86) == 0) return;
    u8* round = *(u8**)(gBattle + 0xA0C);
    if (round != NULL) {
        u8 reactions[0x500];
        ReactionBuildHit(round, reactions, side);
        for (s32 k = 0; k < 5; k++) {
            u8** limbs = (u8**)(*(ObjGetFn*)(*(u8**)ch + 0xF0))(ch);
            u8* part = limbs[k];
            if (part != NULL) {
                u8* limb = *(u8**)(part + 0x20);
                if (limb != NULL) limb -= 0x264;
                LimbPlayReaction(limb, reactions + k * 0x100, 0);
            }
        }
        CharacterStartReaction(ch);
    }
    *(u8*)(ch + 0xC86) = 0;
}
}

// 0x800F969C
void AddJournalEntry(u32 a3, u32 a4, u32 a5, s32 a6) {  // lint:ok the callee is SaveAddJournalEntry in the asm
    SaveAddJournalEntry(gSaveSystem, (s32)a3, (s32)a4, (s32)a5, a6, 1);
}

// 0x800F96C4
void AddJournalEntryNoPopup(u32 a3, u32 a4, u32 a5, s32 a6) {  // lint:ok the callee is SaveAddJournalEntry in the asm
    SaveAddJournalEntry(gSaveSystem, (s32)a3, (s32)a4, (s32)a5, a6, 0);
}

// 0x800F96EC
void UpdateJournalEntryCount(u32 a3, s32 a4, u32 a5) {  // lint:ok the callee is SaveUpdateJournalEntryCount in the asm
    SaveUpdateJournalEntryCount(gSaveSystem, (s32)a3, a4, a5 != 0);
}

// 0x800F971C
void UpdateJournalEntryIcon(u32 a3, u32 a4) {  // lint:ok the callee is SaveSetJournalEntryIcon in the asm
    SaveSetJournalEntryIcon(gSaveSystem, (s32)a3, (s32)a4);
}

// 0x800F9730
void CompleteJournalEntryStep(u32 a3) {  // lint:ok the callee is SaveCompleteJournalEntryStep in the asm
    SaveCompleteJournalEntryStep(gSaveSystem, (s32)a3);
}

// 0x800FA504
s32 GetRewardedItemId(void) {
    if (gLab == 0) return 0;
    u8* t = *(u8**)((u8*)gLab + 0x3C);
    if (t == 0) return 0;
    return *(s32*)(t + 0xC);
}

extern "C" {
// 0x800FA52C
// Returns the experiment word at +0x78 of the lab object.
s32 GetExperimentMSP(void) {
    return *(s32*)((u8*)gLab + 0x78);
}

// 0x800FA564
// Table row (+0x8) of the chosen experiment ingredient; 0 when no ingredient is chosen.
s32 GetExperimentScienceType(void) {
    if (LabHasExperimentIngredient((u8*)gLab) != 0) {
        s32 idx = *(s32*)((u8*)gLab + 0x48);
        u8* tbl = *(u8**)(gGameDb->data + 0x3E60);
        return *(s32*)(tbl + idx * 0xC + 0x8);
    }
    return 0;
}
}

// 0x800FA5E8
u32 InitializeMerchantIngredients(s32 a3) {  // lint:ok the callee is SaveInitMerchantIngredients in the asm
    return SaveInitMerchantIngredients(gSaveSystem, a3);
}

// 0x800FA5F4
void DoTradeWithMerchant(void) {  // lint:ok the callee is SaveDoMerchantTrade in the asm
    SaveDoMerchantTrade(gSaveSystem);
}

// 0x800FA5FC
void DebugSetPlayerRank(u32 a3) {  // lint:ok the callee is SaveDebugSetRank in the asm
    SaveDebugSetRank(gSaveSystem, (s32)a3);
}

extern "C" {
// 0x800FA608
// Builds the asset name for a splash/logo screen in the static buffer gAssetNameBuffer and returns
// it: the strap screens (hashes 0x4771D601 / 0xDE7887BB) get "strapA_640x480_" / "strapB_640x480_"
// plus the language suffix chosen by `lang` (English / French / German / Italian / Spanish (US or
// EU by flag) / Dutch / jp; 6 and 7 add nothing); the logo hashes append "legal_sony",
// "logo_backbone", "logo_eidos", "legal" or "middleware_legal".
char* SplashScreen_BuildAssetName(u32 hash, u32 lang, s32 flag) {
    memset(gAssetNameBuffer, 0, 0xFF);
    if (hash == 0x4771D601u || hash == 0xDE7887BBu) {
        strcat(gAssetNameBuffer, hash == 0x4771D601u ? "strapA_640x480_" : "strapB_640x480_");
        if (lang <= 8) {
            switch (lang) {
            case 0: strcat(gAssetNameBuffer, flag != 0 ? "English_US" : "English"); break;
            case 1: strcat(gAssetNameBuffer, "French"); break;
            case 2: strcat(gAssetNameBuffer, "German"); break;
            case 3: strcat(gAssetNameBuffer, "Italian"); break;
            case 4: strcat(gAssetNameBuffer, flag != 0 ? "Spanish_US" : "Spanish_EU"); break;
            case 5: strcat(gAssetNameBuffer, "Dutch"); break;
            case 8: strcat(gAssetNameBuffer, "jp"); break;
            default: break;
            }
        }
    }
    switch ((s32)hash) {
    case (s32)0xFF773E76: strcat(gAssetNameBuffer, "legal_sony"); break;       // "SOny"
    case 0x689EF871: strcat(gAssetNameBuffer, "logo_backbone"); break;          // "Backbone"
    case 0x423D410B: strcat(gAssetNameBuffer, "logo_eidos"); break;             // "Eidos"
    case (s32)0xD4DFE3CE: strcat(gAssetNameBuffer, "legal"); break;             // "Nintendo"
    case (s32)0xA65C8B4C: strcat(gAssetNameBuffer, "middleware_legal"); break;
    default: break;
    }
    return gAssetNameBuffer;
}

// 0x800FA8F8
u32 IsSplashScreenReady(BOOL a0) {
    u32 ready = 0;

    if ((u32)a0 < 2U && gSplashScreenSlots[a0] != NULL) {
        ready = 1;
    }
    return ready;
}

// 0x800FA950
// Drops the reference on splash texture slot a0 (0 or 1), releasing it when the count hits 0.
void CleanupSplashScreen(BOOL a0) {
    if ((u32)a0 < 2) {
        u8* tex = (u8*)gSplashScreenSlots[a0];
        if (tex != NULL) {
            s32 cnt = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = cnt;
            if (cnt == 0) TextureRelease(tex);
            gSplashScreenSlots[a0] = NULL;
        }
    }
}
}

// 0x800FA9B8
void UpdateSplashScreen(void) {  // lint:ok callers ignore the result of LoadingScreenTick
    LoadingScreenTick(0, lbl_805FEB4C);
}

// 0x800FA9C4
u32 EnableMainMenuDebugOptions(void) {
    return 0;
}

// 0x800FA9CC
u32 IsFinalBuild(void) {
    return 1;
}

// 0x800FA9D4
void SetEnableHomeButton(u32 a3) {
    gAudioOverride = (a3 == 0);
}

// 0x800FA9E4
void SetEnableHomeButtonDisableIcon(u32 a3) {
    HomeButtonIcon_SetEnabled(a3 != 0);
}

// 0x800FA9FC
void SetSpecialGameEvent(u32 a3) {
    ConversationHud_ShowInfo(a3 != 0);
}

// 0x800FB468
u32 IsCurrentInteractionID(u32 a3) {
    if (gSaveSystem == 0) return 0;
    return a3 == *(u32*)(gSaveSystem + 0x130);
}

extern "C" {
// 0x800FB490
// Kills an entity: calls its virtual at +0x58, then sets the 0x80 flag on its sub-record at +0x4.
void KillEntity(void* a0) {
    u8* obj = (u8*)a0;
    if (obj != NULL) {
        SpawnTableRemove(*(s32*)(obj + 0x2C));
        (*(void (**)(u8*))(*(u8**)obj + 0x58))(obj);
        u8* sub = *(u8**)(obj + 0x4);
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x80;
    }
}

// 0x800FB4EC
void SpawnParticleAtLocator(u32 a0, u32 a1) {
    u8* world = *(u8**)gWorldState;
    s32 count = *(s32*)(world + 0x24);
    u8* list = *(u8**)(world + 0x28);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(list + i * 0x20) == a1) {
            idx = i;
            break;
        }
    }
    if (idx >= 0 && idx < count) {
        u8* e = list + idx * 0x20;
        f32 pos[4];
        pos[0] = *(f32*)(e + 0x8);
        pos[1] = *(f32*)(e + 0xC);
        pos[2] = *(f32*)(e + 0x10);
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a0, pos, 0);
    }
}

// 0x800FB66C
// Faces an entity toward (a1, a2) when its flag word (entity+0x4, +0x1C) has bit 0x10 set,
// then stores the turn angle computed by HeadingFromXY at +0xDC.
void SetEntityFacing(void* a0, f32 a1, f32 a2, u32 a3) {
    u8* ent = (u8*)a0;
    if (*(s32*)(*(u8**)(ent + 0x4) + 0x1C) & 0x10) {
        Vec3 dir;
        dir.x = a1;
        dir.y = a2;
        dir.z = lbl_805FEB0C;
        CharacterFaceDirection((Character*)a0, &dir, a3 != 0);
        *(f32*)(ent + 0xDC) = HeadingFromXY(a2, a1);
    }
}
}

// 0x800FB6EC
void ActivateListEntry(u32 a3, u32 a4) {
}

// 0x800FB6F0
u32 CheckIsCurrentCollisionEntity(void* a3) {
    return 0;
}

// 0x800FB6F8
u32 CheckIsCurrentCollisionEntityByName(u32 a3) {
    return 0;
}

// 0x800FB700
void CreateDoubleTransitionToScreen(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
}

// 0x800FB704
void CreateDoubleTransitionToFrontEndScreen(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
}

// 0x800FB708
void CreateDoubleTransitionToScreenAndSetDisplayEnvironment(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8) {
}

// 0x800FB70C
void CreateTransitionToScreen(u32 a3, u32 a4, u32 a5, u32 a6) {
}

// 0x800FB710
void DeactivateListEntry(u32 a3, u32 a4) {
}

// 0x800FB714
void DefineStateOnEnemy(u32 a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB718
void DefineStateOnEnemyByThis(void* a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB71C
void DefineStateOnPlayer(u32 a3, u32 a4, s32 a5, u32 a6, u32 a7, u32 a8) {
}

// 0x800FB720
void DefineStateOnProp(u32 a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB724
void DespawnEntity(void* a3, u32 a4) {
}

// 0x800FB728
void DespawnEntityByName(u32 a3, u32 a4) {
}

// 0x800FB72C
void DisablePlayerControls(u32 a3) {
}

// 0x800FB8A8
BOOL GetLastCombatResult(void) {
    return 0;
}

// 0x800FB8B0
void HideMessageBox(void) {
}

// 0x800FB8B4
u32 IsLastCombatResult(BOOL a3) {
    return 1;
}

// 0x800FB8BC
u32 IsPlayerOffJunction(void) {
    return 0;
}

// 0x800FB8C4
void InitPlayerData(void) {
}

// 0x800FB8C8
void PanCameraToEntity(u32 a3, f32 f1) {
}

// 0x800FB8CC
void PanCameraToPlayer(f32 f1) {
}

// 0x800FB8D0
void PauseGame(u32 a3) {
}

// 0x800FB8D4
void PlayAnimation(u32 a3, u32 a4) {
}

// 0x800FB8D8
void PlayStateOnEnemy(u32 a3, u32 a4) {
}

// 0x800FB8DC
void PlayStateOnEnemyByThis(void* a3, u32 a4) {
}

// 0x800FB8E0
void PlayStateOnPlayer(u32 a3) {
}

// 0x800FB8E4
void PlayStateOnProp(u32 a3, u32 a4) {
}

// 0x800FB8E8
void PlayStateOnPropByThis(void* a3, u32 a4) {
}

// 0x800FB8EC
void PrintHash(u32 a3) {
}

// 0x800FB8F0
void SetEntityAI(void* a3, BOOL a4, u32 a5) {
}

// 0x800FB8F4
void SetEntityCollisionOnOff(void* a3, u32 a4) {
}

// 0x800FB8F8
void SetEntityCollisionOnOffByName(u32 a3, u32 a4) {
}

// 0x800FB8FC
void SetEntityVisible(u32 a3, u32 a4) {
}

// 0x800FB900
void SetJunctionSpriteVisible(u32 a3, u32 a4, u32 a5) {
}

// 0x800FB904
void SetNodeHighlightVisible(u32 a3, u32 a4) {
}

// 0x800FB908
void SetPlayerBaseSpeed(f32 f1) {
}

// 0x800FB90C
void SetPlayerCollisionEnabled(u32 a3) {
}

// 0x800FB910
void SetPlayerMovementAI(BOOL a3, u32 a4) {
}

// 0x800FB914
void SetPlayerPathRunMode(u32 a3) {
}

// 0x800FB918
void SetTappingObjectSFX(u32 a3, u32 a4) {
}

// 0x800FB91C
void SetTappingObjectSFXByThis(void* a3, u32 a4) {
}

// 0x800FB920
void SetTappingObjectSpriteEffect(u32 a3, u32 a4) {
}

// 0x800FB924
void SetTappingObjectSpriteEffectByThis(void* a3, u32 a4) {
}

// 0x800FB928
void ShowMessageBox(u32 a3, u32 a4, u32 a5, u32 a6) {
}

// 0x800FB92C
void SpawnDatabaseMonsterAtNodeGroup(u32 a3, u32 a4, s32 a5, s32 a6, s32 a7) {
}

// 0x800FB930
void SpawnProjectileAtLocationAndFireAtTarget(u32 a3, s32 a4, s32 a5, u32 a6, s32 a7, s32 a8) {
}

// 0x800FB934
void StartEngine(u32 a3, u32 a4, u32 a5) {
}

extern "C" {
// 0x801035B4
// Script callback AltitudeGreaterThan: true when the entity altitude (+0x7D4) is above a1.
s32 AltitudeGreaterThan(u32 /*0x2F*/ a0, f32 a1) {
    return *(f32*)((u8*)a0 + 0x7D4) > a1;
}

// 0x801035C8
// True when the entity's altitude (+0x7D4) is below the given height.
s32 AltitudeLessThan(u32 /*0x2F*/ a0, f32 a1) {
    return *(f32*)((u8*)(uintptr_t)a0 + 0x7D4) < a1;
}
}

// Script properties.
// 0x801035F8
void BroadcastEventFromProperty(u32 a3, u32 a4) {
    if (a3 == 0) return;
    fn_8006EC6C((u8*)(uintptr_t)a3, (s32)a4);
}

extern "C" {
// 0x8010366C
// Health of an entity: float at +0x24 of the sub-object at +0x4, truncated to an integer.
s32 GetHealth(void* a0) {
    return (s32)*(f32*)(*(u8**)((u8*)a0 + 0x4) + 0x24);
}
}

// 0x8010368C
s32 GetIntProperty(u32 a3, u32 a4) {
    if (a3 == 0) return 0;
    return fn_8006E99C((u8*)(uintptr_t)a3, (s32)a3, (s32)a4);
}

// 0x801036A8
u32 IsCombatTutorialActive(void) {
    if (gBattle == 0) return 0;
    return *(s32*)(gBattle + 0xAD0) == 4;
}

// 0x801036D0
u32 IsCurrentTutorialConversation(s32 a3) {
    return a3 == gCurrentTutorialConversation;
}

extern "C" {
// 0x801036E4
// Copies the first word of a1 to a local and passes it to AiCharacterJumpTo. The asm leaves the third
// argument (r5) as whatever the caller had in it; 0 here.
void JumpTo(u8* a0, s32* a1) {
    s32 copy = *a1;
    AiCharacterJumpTo(a0, &copy, 0);
}

// 0x8010375C
// Forwards the value at *a1 to AiCharacterOrientBoneToTarget through a stack copy (a0 and a2 pass through).
void OrientBoneToTarget(u32 a0, s32* a1, f32 a2) {
    s32 value = *a1;
    AiCharacterOrientBoneToTarget((u8*)(intptr_t)a0, (u8*)&value, a2);  // lint:ok 32-bit handle
}

// 0x80103788
// Tail call: forwards to vtable slot 0x80 of obj (NULL obj does nothing).
void PlayAnim(void* a0, u32 a1) {
    if (a0 == NULL) return;
    ((void (*)(void*, u32))(*(void**)(*(u8**)a0 + 0x80)))(a0, a1);
}

// 0x801037A4
// Tail call: forwards to vtable slot 0x84 of obj (NULL obj does nothing).
void PlayAnimByID(void* a0, u32 a1) {
    if (a0 == NULL) return;
    ((void (*)(void*, u32))(*(void**)(*(u8**)a0 + 0x84)))(a0, a1);
}

// 0x801037C0
// Tail call: forwards to vtable slot 0x88 of obj (NULL obj does nothing).
void PlayAnimByIDLoop(void* a0, u32 a1) {
    if (a0 == NULL) return;
    ((void (*)(void*, u32))(*(void**)(*(u8**)a0 + 0x88)))(a0, a1);
}
}

// 0x801038E0
void SetCurrentTutorialConversation(s32 a3) {
    gCurrentTutorialConversation = a3;
}

// 0x801038F4
void SetGroupSize(u32 a3, s32 a4) {
    if (a3 == 0) return;
    *(s32*)((u8*)(uintptr_t)a3 + 0x208) = a4;
}

// 0x80103908
void SetInBasicTutorialFlag(void) {
    *(s32*)(gBattle + 0xAD0) = 4;
}

extern "C" {
// 0x80103920
// Reads the s32 goal at a1 and passes it to the waypoint goal setter.
void SetPersistentWaypointGoal(u32 a0, s32* a1, f32 a2) {
    s32 goal = *a1;
    AiCharacterSetPersistentWaypointGoal((u8*)(uintptr_t)a0, (u8*)&goal, a2);
}
}

// 0x8010394C
void SetRenderObjectAttachPoint(u32 a3, u32 a4) {
    *(u32*)((u8*)(uintptr_t)a3 + 0xC28) = *(u32*)(uintptr_t)a4;
}

// 0x80103958
void SetRival(u32 a3, u32 a4, s32 a5) {  // lint:ok the callee is AiCharacterSetRival in the asm
    AiCharacterSetRival((u8*)(uintptr_t)a3, (s32)a4, a5 & 0xFF);
}

// 0x80103960
void SetTimeoutFromProperty(u32 a3, u32 a4) {
    if (a3 == 0) return;
    SetTimeoutFromPropertyImpl((u8*)(uintptr_t)a3, (s32)a4);
}

// 0x80103970
void SetTurningRate(u32 a3, f32 f1) {  // lint:ok the callee is CharacterSetTurningRate in the asm
    CharacterSetTurningRate((u8*)(uintptr_t)a3, f1);
}

extern "C" {
// 0x80103978
// Reads the s32 goal at a1 and passes it to the waypoint goal setter (variant).
void SetWaypointGoal(u32 a0, s32* a1, f32 a2) {
    s32 goal = *a1;
    AiCharacterSetWaypointGoal((u8*)(uintptr_t)a0, (u8*)&goal, a2);  // lint:ok 32-bit build
}
}

// Script variable cells: the global set at gGame+0x5C8, the level set at gGame+0x6C8 and the FSM set.
// 0x80106AA8
void SetBit(u32 a3, s32 a4) {
    fn_801DFEA8(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106AC0
s32 GetBit(u32 a3) {
    return LevelVars_GetBit(gGame + 0x5C8, a3);
}

// 0x80106AD4
void SetInt(u32 a3, s32 a4) {  // lint:ok callers ignore the result of fn_801DFF3C
    fn_801DFF3C(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106AEC
s32 GetInt(u32 a3) {
    return LevelVars_GetInt(gGame + 0x5C8, (s32)a3);
}

// 0x80106B00
void SetFloat(u32 a3, f32 f1) {
    fn_801DFF74(gGame + 0x5C8, a3, f1);
}

// 0x80106B14
f32 GetFloat(u32 a3) {
    return LevelVars_GetFloat(gGame + 0x5C8, a3);
}

// 0x80106B28
void AddToInt(u32 a3, s32 a4) {
    LevelVars_AddToInt(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106B40
void AddToFloat(u32 a3, f32 f1) {
    LevelVars_AddToFloat(gGame + 0x5C8, a3, f1);
}

// 0x80107234
u32 IsLevelRoamable(void) {
    return 1;
}

// 0x8010723C
u32 IsCurrentLevel(u32 a3) {
    return 1;
}

extern "C" {
// 0x80107244
// Script callback: switches to the level whose name hash is a0 ("QUIT" selects the quit level 0x43).
// Unless it is already the current level, stops the rumble, closes the loading widget if shown and
// starts the level change.
void LoadLevel(u32 a0) {
    u8 level = 0;
    s32 found = 0;
    if (a0 == StringHash("QUIT")) {
        level = 0x43;
        found = 1;
    } else if (a0 != 0) {
        u8 i = 0;
        // 0x44 levels: the original loop runs 0x11 times over four entries each
        for (s32 n = 0; n < 0x44; n++, i++) {
            if (a0 == *(u32*)(gLevelFlags + (u32)i * 0x20 + 4)) {
                level = i;
                found = 1;
                break;
            }
        }
    }
    if (found != 0 && level != gScriptCtx[0x1C]) {
        for (s32 ch = 0; ch < 4; ch++) StopRumble(ch);
        void* set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            void* w = ScreenSetFindWidget(set, 0xBEF77BAEu);
            if (ScreenSet_HasScreen(set, w) != 0) UIScreenSet_RemoveWidget((u8*)set, (u8*)w);
        }
        GameFlow_RequestLevelChange(gScriptCtx, level, 0);
    }
}

// 0x801073DC
// Script callback: switches to the default level (forest, or the quit entry) unless it is already
// loaded; stops rumble, hides the open screen widget first.
void LoadDefaultLevel(void) {
    u32 hash = StringHash("l00_forest01");
    u8 level = 0;
    s32 found = 0;
    if (hash == StringHash("QUIT")) {
        level = 0x43;
        found = 1;
    } else if (hash != 0) {
        u8 i = 0;
        for (s32 n = 0; n < 0x44; n++) {
            if (hash == *(u32*)(gLevelFlags + ((i << 5) & 0x1FE0) + 4)) {
                level = i;
                found = 1;
                break;
            }
            i++;
        }
    }
    if (found != 0 && level != *(u8*)(gScriptCtx + 0x1C)) {
        for (s32 c = 0; c < 4; c++) StopRumble(c);
        void* sets = ScreenSetsCurrent(gScreenSets);
        if (sets != NULL) {
            void* w = ScreenSetFindWidget(sets, 0xBEF77BAEu);
            if (ScreenSet_HasScreen(sets, w) != 0) UIScreenSet_RemoveWidget(sets, w);
        }
        GameFlow_RequestLevelChange(gScriptCtx, level, 0);
    }
}

// 0x80107580
// Script callback PreloadLevel: for the level whose name hash is a0 ("QUIT" = level 0x43), picks
// the zone files ("<level>.sir" / "<level>c.sir") and preloads them for zones 0..3 into the zone
// memory slots while the pool budget lasts.
void PreloadLevel(u32 a0) {
    if (gSirLoader[0] == 0) return;
    u8 level = 0;
    s32 found = 0;
    if (a0 == StringHash("QUIT")) {
        level = 0x43;
        found = 1;
    } else if (a0 != 0) {
        u8 i = 0;
        for (s32 n = 0; n < 0x44; n++, i++) {
            if (a0 == *(u32*)(gLevelFlags + ((u32)i << 5) + 4)) {
                level = i;
                found = 1;
                break;
            }
        }
    }
    if (found == 0) return;
    u8* lvl = gLevelFlags + ((u32)level << 5);
    char sir[0x40];
    char sirc[0x40];
    WorldLoadLevelZones(0);
    SysSprintf(sir, "%s.%s", *(const char**)lvl, "sir");
    SysSprintf(sirc, "%sc.%s", *(const char**)lvl, "sir");
    u8* gs = GetGlobalSettings();
    s32 total = *(s32*)(gs + 0x6C) + *(s32*)(gs + 0x68) + *(s32*)(gs + 0x70) + *(s32*)(gs + 0x74) + *(s32*)(gs + 0x78) +
                *(s32*)(gs + 0x7C) + *(s32*)(gs + 0x80) + *(s32*)(gs + 0x84);
    u32 budget = Zone_GetMemoryBudget(total + 1);
    u32 dst = gZoneBase[total + 1];
    for (s32 pass = 0; pass < 4; pass++) {
        u32 hash = (u32)-1;
        if (pass != 0) hash = (u32)(pass - 1);
        if (hash == 2) {
            if (a0 != kHashEmptyLevel) continue;
            strcpy(sir, lbl_8036A5F0);
            hash = 0x1E0;
        }
        u8* name = (u8*)sirc;
        // PC port: a mod that replaces the level's plain file wins over the disc's packed copy.
        char plainPath[0x50], modFile[0x208];
        snprintf(plainPath, sizeof(plainPath), "streams/%s", sir);
        // PORT_PLAIN_PRELOAD (tools/playthrough.py): always the plain file, the load times the scripted run was recorded with.
        s32 size = PortModsFindFile(plainPath, modFile, sizeof(modFile), NULL) || getenv("PORT_PLAIN_PRELOAD") ? 0 : SirLoader_GetPackedFileSize(gSirLoader, name, (s32)hash);
        if (size == 0) {
            name = (u8*)sir;
            size = SirLoader_GetFileSize(gSirLoader, (const char*)name, hash);
        }
        u32 need = ((u32)size + 0x1F) & 0xFFFFFFE0u;
        if (budget < need) continue;
        if (gWorldState[4] != 0) {
            u8* g = GetGlobalSettings();
            s32 t2 = *(s32*)(g + 0x6C) + *(s32*)(g + 0x68) + *(s32*)(g + 0x70) + *(s32*)(g + 0x74) + *(s32*)(g + 0x78) +
                     *(s32*)(g + 0x7C) + *(s32*)(g + 0x80) + *(s32*)(g + 0x84);
            fn_80133840(gWorldState, t2 + 1);
            fn_80133698(gWorldState, *(s32*)(GetGlobalSettings() + 0x68) + 1);
        }
        SirLoader_QueueAsyncLoad(gSirLoader, name, (u8*)sir, dst, need, (s32)hash);
        dst += need;
        budget -= need;
    }
}

// 0x801091EC
// Formats a value into buf with one of the 0x805F8Exx formats, selected by kind (default: ED8).
s32 FormatLocalizedName(u8* buf, s32 val, s32 kind) {
    switch (kind) {
    case 1:
        return SysSprintf((char*)buf, lbl_805F8EC0, val, lbl_805F8EC8);
    case 2:
        return SysSprintf((char*)buf, lbl_805F8EC0, val, lbl_805F8ED0);
    case 3:
        return SysSprintf((char*)buf, lbl_805F8EC0, val, lbl_805F8ECC);
    case 4:
        return SysSprintf((char*)buf, lbl_805F8EC0, val, lbl_805F8ED4);
    default:
        return SysSprintf((char*)buf, lbl_805F8ED8, val);
    }
}

// 0x801094F4
// Looks up (or registers) a shared texture by name. An existing entry gets its refcount (+0x24) bumped
// and is returned; otherwise, while fewer than 0x7D0 slots are used, a new 0x40-byte slot is filled in
// (id, formatted name, hash, arg1, hash lookup result) and the old slot index is returned.
u8* SharedTexture_FindOrRegister(char* arg0, s32 arg1) {
    char buf[0x80];
    u32 hash = StringHash(arg0);
    SysSprintf(buf, gSirNameFormat, gStrSharedTexture);
    s32 found = SirLoader_GetFileSize(gSirLoader, buf, hash);
    char* name = Path_GetFileName(arg0);
    u8* tex = TextureCache_FindByName(name);
    if (tex != NULL) {
        *(s32*)(tex + 0x24) = *(s32*)(tex + 0x24) + 1;
        return tex;
    }
    // PC port: a name shared_texture.sir does not have (a mod's part has no picture on the disc) must not be
    // queued: SirLoad finds no entry and crashes. NULL makes the callers ask for their placeholder picture.
    if (found == 0) return PortModIcon(name);     // but a mod can bring the picture (port_modicon.cpp)
    if (gTextureSlotsInUse < 0x7CF) {
        void* id = IdPoolNext(gSirLoader);
        u8* slot = gTextureSlots + (gNextTextureSlot << 6);
        *(void**)slot = id;
        SysSprintf((char*)(slot + 8), name);
        u32 idx = gNextTextureSlot;
        u32 next = idx + 1;
        slot = gTextureSlots + (idx << 6);
        *(u32*)(slot + 0x38) = hash;
        *(s32*)(slot + 0x3C) = arg1;
        *(s32*)(slot + 0x4) = found;
        gTextureSlotsInUse = gTextureSlotsInUse + 1;
        gNextTextureSlot = next;
        if (next >= 0x7D0) {
            gNextTextureSlot = 1;
        }
        return (u8*)(uintptr_t)idx;
    }
    return tex;
}

// 0x80109C98
// Handles one decoded network message (type = bits 20..26 of the first word) for the game's net
// lobby: forwards the payload to the battle object, shows or hides the alert box, and adjusts the
// pad / HBM state. Returns 1 for handled types, 0 otherwise.
u32 /*0x06*/ GameNetDistributeChunkCallback(u32 /*0x18*/ a0) {
    u8* msg = (u8*)(uintptr_t)a0;   // really a message pointer (the signature table types it as a u32)
    u32 type = (*(u32*)msg >> 20) & 0x7F;
    switch (type) {
    case 9:
        return 1;
    case 50:
        BattleRecord_CheckCrc(msg + 4, (s32)type);  // r4 still holds the type in the asm
        return 1;
    case 51:
        BattleRecord_CheckCrc(msg + 4, (s32)type);  // r4 still holds the type in the asm
        if (gBattle != NULL) RngSeed(gBattle + 4, *(s32*)(msg + 4 + 0x2C));
        return 1;
    case 52: {
        u8* q = msg + 4;
        BattleRecord_CheckCrc(q, (s32)type);  // r4 still holds the type in the asm
        if (gBattle != NULL) {
            u8* base = *(u8**)(gBattle + 0xA04);
            if (base != NULL) {
                u8** slot = (u8**)(base + 0x20);
                if (slot != NULL) {
                    u8* o = *slot;
                    if (o != NULL) (*(MsgFn*)(*(u8**)o + 0x10))(o, q);
                }
            }
        }
        return 1;
    }
    case 53: {
        u8* q = msg + 4;
        BattleRecord_CheckCrc(q, (s32)type);  // r4 still holds the type in the asm
        if (gBattle != NULL) {
            u8* o = *(u8**)(gBattle + 0xA58);
            if (o != NULL) (*(MsgFn*)(*(u8**)o + 0x14))(o, q);
        }
        return 1;
    }
    case 54:
        fn_801F57A4(1);
        if (gMatchupRequestPending != 0) {
            SetResponse(0x099E8EEDu);
            HideAlertBox();
        } else {
            NetMatchTimer_Stop();
            fn_8013A4A0(*(s32*)(msg + 8), *(s32*)(msg + 0xC));
        }
        return 1;
    case 55:
        gMatchupRequestPending = 0;
        SetResponse(0xAB6207C8u);
        HideAlertBox();
        fn_801F5814(1);
        EventPost(0x48, NULL);
        return 1;
    case 56:
        SetResponse(0x099E8EEDu);
        HideAlertBox();
        return 1;
    case 57:
        GameFlowSignal(0x7514E973, 0, 0);
        return 1;
    case 58: {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        ScopedLockDtor(&lock, -1);
        return 1;
    }
    case 59:
        StatusFlags_Set(0x8000);
        return 1;
    case 60:
        StatusFlags_Set(0x1000);
        fn_801F5814(1);
        EventPost(0x48, NULL);
        return 1;
    case 61:
        (*(u32*)&gMultiplayerLevel) = *(u32*)(msg + 4);
        return 1;
    case 62:
        fn_8013E41C(*(s32*)(msg + 4));
        fn_8013E424(*(s32*)(msg + 8));
        if (gAlertPlayerWord != 0x40) {
            if ((*(u32*)(gNetPlayerData + gAlertPlayerWord * 32 + 0x35C) & 1) != 0) NetSlot_SetName(msg + 0xC);
        }
        return 1;
    case 63: {
        Matchup_SetOpponentName((const char*)(msg + 0x14));
        Matchup_SetOpponentFloat0(*(f32*)(msg + 4));
        Matchup_SetOpponentFloat1(*(f32*)(msg + 8));
        Matchup_SetOpponentFloat2(*(f32*)(msg + 0xC));
        Matchup_SetOpponentFloat3(*(f32*)(msg + 0x10));
        u8* q = msg;
        u8* dst = gLocalParts;
        for (s32 i = 0; i < 5; i++) {
            *(u32*)(dst + 0x0) = *(u32*)(q + 0x24);
            *(u8*)(dst + 0x4) = *(u8*)(q + 0x28);
            *(u8*)(dst + 0x5) = *(u8*)(q + 0x29);
            *(u32*)(dst + 0x8) = *(u32*)(q + 0x2C);
            *(u32*)(dst + 0xC) = *(u32*)(q + 0x30);
            switch (i) {
            case 0: *(u32*)(gMatchupMonsterPreset + 0x14) = *(u32*)(q + 0x24); break;
            case 1: *(u32*)(gMatchupMonsterPreset + 0x2C) = *(u32*)(q + 0x24); break;
            case 2: *(u32*)(gMatchupMonsterPreset + 0x30) = *(u32*)(q + 0x24); break;
            case 3: *(u32*)(gMatchupMonsterPreset + 0x1C) = *(u32*)(q + 0x24); break;
            case 4: *(u32*)(gMatchupMonsterPreset + 0xC) = *(u32*)(q + 0x24); break;
            }
            q += 0x10;
            dst += 0x10;
        }
        Matchup_SetRemotePartsReceived(1);
        return 1;
    }
    case 64:
        Matchup_SetRemoteReady(0);
        Matchup_SetOpponentWaiting(0);
        Matchup_SetLocalConfirmed(0);
        return 1;
    case 65:
        Matchup_SetLocalConfirmed(1);
        Net_ClearConnectionFlags(0x10);
        return 1;
    case 66:
        Matchup_SetOpponentWaiting(0);
        Matchup_SetLocalConfirmed(0);
        Net_SetConnectionFlags(0x10);
        return 1;
    case 67:
        NetSlot_SetName(msg + 4);
        return 1;
    case 68:
        return 1;
    case 69:
        fn_801F5814(1);
        Net_SetConnectionFlags(1);
        Net_ClearConnectionFlags(4);
        EventPost(0x48, NULL);
        return 1;
    case 70:
        fn_801F5814(1);
        Net_SetConnectionFlags(2);
        EventPost(0x48, NULL);
        Matchup_StartCleanupTimer();
        return 1;
    case 71:
        Net_SetConnectionFlags(4);
        return 1;
    case 72:
        StatusFlags_Set(1);
        return 1;
    case 73:
        Matchup_SetRemoteReady(1);
        return 1;
    case 74:
        fn_801F5814(1);
        StatusFlags_Set(0x4000);
        EventPost(0x48, NULL);
        return 1;
    case 75:
        fn_801F5814(1);
        SetResponse(0x0167B872u);
        HideAlertBox();
        KillMatchConnection();
        return 1;
    case 76: {
        u8* r = (u8*)EventPost(0x43, NULL);
        if (r != NULL) strcpy((char*)(r + 4), (const char*)(gNetPlayerData + 0xB40));
        return 1;
    }
    case 77:
        Net_SetConnectionFlags(8);
        return 1;
    case 78:
        StatusFlags_Set(0x1000);
        fn_801F5814(1);
        EventPost(0x48, NULL);
        return 1;
    case 79:
        SetResponse(0xAFE5DE63u);
        HideAlertBox();
        return 1;
    default:
        return 0;
    }
}
}

// 0x8010A1C4
void StartLobbyCallback(void) {
}

extern "C" {
// 0x8010A28C
// Sets the start-up flags and registers the eight hashed script names with Net_SetScriptIndices.
void Network_RegisterScriptNames(void) {
    s32 t25;
    s32 t26;
    s32 t27;
    s32 t28;
    s32 t29;
    s32 t30;
    s32 t31;
    s32 t3;

    gFlag805FB948 = 1;
    lbl_805FBB38 = 0x524D3745;
    Net_Init();
    Net_SetCurrentTarget((u8*)1);
    t25 = fn_801DC9B0((u8*)0xF200EC1E);
    t26 = fn_801DC9B0((u8*)0x5D8630F8);
    t27 = fn_801DC9B0((u8*)0x2BFC9A28);
    t28 = fn_801DC9B0((u8*)0xBCF079A0);
    t29 = fn_801DC9B0((u8*)0xCDB02413);
    t30 = fn_801DC9B0((u8*)0x3220DC3F);
    t31 = fn_801DC9B0((u8*)0x9C194337);
    t3 = fn_801DC9B0((u8*)0x8AECDF1F);
    Net_SetScriptIndices(t3, t31, t30, t29, t28, t27, t26, t25);
}

// 0x8010A634
// Script lookup into a word table of 0x50 entries; out-of-range index gives 0.
ScriptValue GameNetGetChunkSizeCallback(BOOL a0) {
    if ((u32)a0 <= 0x4FU) {
        return (ScriptValue)*(s32*)(gNetChunkSizeTable + (u32)a0 * 4);
    }
    return 0;
}

// 0x8010AA0C
// Renders one object inside the pass bracket (Rend_SetTex0Wrap), using the camera value at
// (*(p+0x34))+0x70; flag byte +0x4A picks the draw routine.
void Ribbon_Render(u8* p) {
    if (fn_8010A9F4(p + 0x30, 1) != 0) {
        s32 v = 0;
        Rend_SetBlendSrcAlphaInvSrcAlpha();
        Rend_SetTex0Wrap(1, 0);
        ShadowDepthWrite_Disable();
        Rend_LoadIdentityMatrix();
        GX_DisableCopyFilter();
        u8* sub = *(u8**)(p + 0x34);
        if (sub != NULL) {
            v = *(s32*)(sub + 0x70);
            fn_800446BC(gCamera, v);
        } else {
            fn_800446BC(gCamera, 0);
        }
        if (*(u8*)(p + 0x4A) != 0) {
            Ribbon_BuildVertexList(p, v);
        } else {
            Ribbon_BuildCameraFacingStrip(p, v);
        }
        GX_EnableCopyFilter();
        ShadowDepthWrite_Disable();
        Rend_SetTex0Wrap(1, 1);
    }
}

// 0x8010ABA8
// Builds a camera-facing ribbon strip from the path points in arg0 (0x28-byte records at +0,
// count at +0x24, half-width at +0x38): takes each segment direction, crosses it with the vector
// to the camera and offsets the point +/- width along the normalised result. Writes two
// 0x18-byte vertices per point (position, colour word, u, 0/1) into the temp vertex buffer and
// submits them with Rend_DrawPointStrip. arg1 is unused.
void Ribbon_BuildCameraFacingStrip(u8* arg0, s32 arg1) {
    s32 size = ((*(s32*)(arg0 + 0x24) * 2 * 0x18) + 0x1F) & ~0x1F;
    u8* base;
    u8* out;
    s32 i;
    s32 rec;   // byte offset into the 0x28-byte point records
    s32 uv;    // byte offset into the 0xC-byte uv/colour records

    if (sRendDLBytesLeft < size) {
        Rend_ReserveDLBytes(size);
    }
    base = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += size;
    sRendDLBytesLeft -= size;
    out = base;
    rec = 0;
    uv = 0;
    for (i = 0; i < *(s32*)(arg0 + 0x24); i++) {
        f32 dir[3];
        f32 n[3];
        f32 off[3];
        f32 plus[3];
        f32 minus[3];
        f32 to[3];
        f32 cx, cy, cz, len2;
        u8* p = *(u8**)arg0 + rec;
        u8* cur = p + 0xC;
        u8* cam;
        s32 color;

        if (i > 0) {
            dir[0] = *(f32*)(p + 0xC) - *(f32*)(p - 0x1C);
            dir[1] = *(f32*)(p + 0x10) - *(f32*)(p - 0x18);
            dir[2] = *(f32*)(p + 0x14) - *(f32*)(p - 0x14);
        } else {
            dir[0] = *(f32*)(p + 0x34) - *(f32*)(p + 0xC);
            dir[1] = *(f32*)(p + 0x38) - *(f32*)(p + 0x10);
            dir[2] = *(f32*)(p + 0x3C) - *(f32*)(p + 0x14);
        }
        cam = *(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4);
        to[0] = *(f32*)(cam + 0x0) - *(f32*)(cur + 0x0);
        to[1] = *(f32*)(cam + 0x4) - *(f32*)(cur + 0x4);
        to[2] = *(f32*)(cam + 0x8) - *(f32*)(cur + 0x8);
        cx = to[1] * dir[2] - to[2] * dir[1];
        cy = to[2] * dir[0] - to[0] * dir[2];
        cz = to[0] * dir[1] - to[1] * dir[0];
        len2 = cz * cz + (cx * cx + cy * cy);
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 r = RSqrtRefined(len2);
            n[0] = cx * r;
            n[1] = cy * r;
            n[2] = cz * r;
        }
        off[0] = n[0] * *(f32*)(arg0 + 0x38);
        off[1] = n[1] * *(f32*)(arg0 + 0x38);
        off[2] = n[2] * *(f32*)(arg0 + 0x38);
        plus[0] = *(f32*)(p + 0xC) + off[0];
        plus[1] = *(f32*)(p + 0x10) + off[1];
        plus[2] = *(f32*)(p + 0x14) + off[2];
        minus[0] = *(f32*)(p + 0xC) - off[0];
        minus[1] = *(f32*)(p + 0x10) - off[1];
        minus[2] = *(f32*)(p + 0x14) - off[2];
        if (*(u8*)(arg0 + 0x49) != 0) {
            color = *(s32*)(*(u8**)(arg0 + 0x20) + uv + 0x4);
        } else {
            u8* c = *(u8**)(arg0 + 0x34);
            color = (c != NULL) ? *(s32*)(c + 0x4) : -1;
        }
        rec += 0x28;
        *(f32*)(out + 0x0) = plus[0];
        *(f32*)(out + 0x4) = plus[1];
        *(f32*)(out + 0x8) = plus[2];
        *(s32*)(out + 0xC) = color;
        *(f32*)(out + 0x10) = *(f32*)(*(u8**)(arg0 + 0x20) + uv);
        *(f32*)(out + 0x14) = 0.0f;
        *(f32*)(out + 0x18) = minus[0];
        *(f32*)(out + 0x1C) = minus[1];
        *(f32*)(out + 0x20) = minus[2];
        *(s32*)(out + 0x24) = color;
        *(f32*)(out + 0x28) = *(f32*)(*(u8**)(arg0 + 0x20) + uv);
        *(f32*)(out + 0x2C) = 1.0f;
        uv += 0xC;
        out += 0x30;
    }
    Rend_DrawPointStrip(base, *(s32*)(arg0 + 0x24));
}

// 0x8010AED8
// Builds a vertex list from the same ribbon record as Ribbon_BuildCameraFacingStrip (no camera facing): per point
// a vertex of 0x10 bytes (colour word, position) or, when arg1 is set, 0x18 bytes (u, 0.0, colour
// word, position), and submits it with opcode 0xB0 through Rend_DrawVertexArray (arg1 != 0) or
// Rend_DrawColoredVertices.
void Ribbon_BuildVertexList(u8* arg0, s32 arg1) {
    u32 vsize = 0x10;
    s32 size;
    u8* base;
    u8* out;
    s32 i;
    s32 uv;
    s32 rec;

    if (arg1 != 0) {
        vsize = 0x18;
    }
    size = ((vsize * (*(s32*)(arg0 + 0x24) * 4) * 4) + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) {
        Rend_ReserveDLBytes(size);
    }
    base = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += size;
    sRendDLBytesLeft -= size;
    out = base;
    uv = 0;
    rec = 0;
    for (i = 0; i < *(s32*)(arg0 + 0x24); i++) {
        u8* p;
        if (vsize == 0x18) {
            *(f32*)(out + 0x0) = *(f32*)(*(u8**)(arg0 + 0x20) + uv);
            *(f32*)(out + 0x4) = 0.0f;
            if (*(u8*)(arg0 + 0x49) != 0) {
                *(s32*)(out + 0x8) = *(s32*)(*(u8**)(arg0 + 0x20) + uv + 0x4);
            } else {
                *(s32*)(out + 0x8) = *(s32*)(*(u8**)(arg0 + 0x34) + 0x4);
            }
            out += 0xC;
        } else {
            *(s32*)(out + 0x0) = *(s32*)(*(u8**)(arg0 + 0x20) + uv + 0x4);
            out += 0x4;
        }
        uv += 0xC;
        p = *(u8**)arg0 + rec;
        *(f32*)(out + 0x0) = *(f32*)(p + 0xC);
        *(f32*)(out + 0x4) = *(f32*)(p + 0x10);
        rec += 0x28;
        *(f32*)(out + 0x8) = *(f32*)(p + 0x14);
        out += 0xC;
    }
    if (arg1 != 0) {
        Rend_DrawVertexArray(0xB0, *(s32*)(arg0 + 0x24), base);
        return;
    }
    Rend_DrawColoredVertices(0xB0, *(s32*)(arg0 + 0x24), base);
}

// 0x8010B200
// Walks the segment list at arg1 (base +0, count +4, total +8) with distance farg0 scaled by
// the total, and writes the interpolated point into arg0 (stride 0x1C, duration at +0x18).
void SegmentPath_GetPointAt(f32* arg0, u8* arg1, f32 farg0) {
    f32 total = *(f32*)(arg1 + 0x8);
    s32 count = *(s32*)(arg1 + 0x4);
    u8* base = *(u8**)arg1;

    f32 t = farg0 * total;
    s32 n = 0;
    for (s32 i = 0; i < count; i++) {
        f32 d = *(f32*)(base + i * 0x1C + 0x18);
        if (t < d) {
            break;
        }
        t -= d;
        n++;
    }
    if (n == count) {
        n--;
        t = *(f32*)(base + n * 0x1C + 0x18);
    }

    u8* e = base + n * 0x1C;
    f32 dur = *(f32*)(e + 0x18);
    f32 f = t / dur;
    arg0[0] = *(f32*)(e + 0x0) + *(f32*)(e + 0xC) * f;
    arg0[1] = *(f32*)(e + 0x4) + *(f32*)(e + 0x10) * f;
    arg0[2] = *(f32*)(e + 0x8) + *(f32*)(e + 0x14) * f;
}

// 0x8010B2D8
// Builds the segment array of a path: for each pair of consecutive 0x28-byte points, stores the
// start position, the delta to the next point and the delta length; sums the lengths at +8.
void SegmentPath_Build(u8* arg0, u8* arg1) {
    s32 n = *(s32*)(arg1 + 0x24) - 1;
    *(s32*)(arg0 + 0x4) = n;
    *(void**)(arg0 + 0x0) = MemAllocDefault(n * 0x1C);
    *(f32*)(arg0 + 0x8) = 0.0f;
    s32 off = 0;
    for (s32 i = 0; i < *(s32*)(arg1 + 0x24) - 1; i++) {
        u8* p = *(u8**)arg1 + i * 0x28;
        u8* out = *(u8**)arg0 + off;
        *(f32*)(out + 0x0) = *(f32*)(p + 0xC);
        *(f32*)(out + 0x4) = *(f32*)(p + 0x10);
        *(f32*)(out + 0x8) = *(f32*)(p + 0x14);
        p = *(u8**)arg1 + i * 0x28;
        out = *(u8**)arg0 + off;
        f32 dx = *(f32*)(p + 0x34) - *(f32*)(p + 0xC);
        f32 dy = *(f32*)(p + 0x38) - *(f32*)(p + 0x10);
        f32 dz = *(f32*)(p + 0x3C) - *(f32*)(p + 0x14);
        *(f32*)(out + 0xC) = dx;
        *(f32*)(out + 0x10) = dy;
        *(f32*)(out + 0x14) = dz;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
        *(f32*)(*(u8**)arg0 + off + 0x18) = len;
        *(f32*)(arg0 + 0x8) = *(f32*)(arg0 + 0x8) + *(f32*)(*(u8**)arg0 + off + 0x18);
        off += 0x1C;
    }
}
}

// 0x8010C750
u32 CloneRenderObjectCallback(u32 a3, u32 a4) {
    return 1;
}

extern "C" {
// 0x8010C758
// Script callback (type 0x7): re-fixes the render object stored in the slot. Returns true.
u32 FixUpRenderObjectCallback(u32 a0, u32 a1) {
    RenderObject_TeardownByType(*(u8**)a0);
    return 1;
}

// 0x8010C7C0
// Script callback (type 0x7): a0 points to an object pointer; runs its virtual slot 0x10 and frees
// the buffer (the pointer is left as is). Returns true.
u32 /*0x06*/ DemolishRenderObjectCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8** slot = (u8**)(uintptr_t)a0;
    u8* obj = *slot;
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x10))(obj);
        BufferFree(obj);
    }
    return 1;
}
}

// 0x8010C810
u32 CreatePooledEntityCallback(u32 a3, u32 a4) {
    return 0;
}

extern "C" {
// 0x8010C818
// Script callback (type 0x7): a0 points to an object pointer; runs its virtual slot 0x40, frees the
// buffer and clears the pointer. Returns true.
u32 /*0x06*/ DemolishPooledEntityCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8** slot = (u8**)(uintptr_t)a0;
    u8* obj = *slot;
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x40))(obj);
        BufferFree(obj);
        *slot = NULL;
    }
    return 1;
}

// 0x8010C87C
// Script callback (type 0x7): re-fixes the pooled entity stored in the slot, if any. Returns true.
u32 FixUpPooledEntityCallback(u32 a0, u32 a1) {
    u8* ent = *(u8**)a0;
    if (ent != NULL) {
        Entity_ConstructByType(ent, 1, 0);
    }
    return 1;
}
}

// Entity pools and waypoints.
// 0x8010C8B4
u32 DeallocPooledEntityCallback(u32 a3, u32 a4) {
    *(s32*)(*(u8**)(uintptr_t)a3 + 4) = *(s32*)((u8*)(uintptr_t)a4 + 0x20);
    return 1;
}

extern "C" {
// 0x8010C8C8
// Script callback (type 0x7): re-fixes the entity's parts (kind 0, slot from +0x1C). Returns true.
u32 FixUpEntityCallback(u32 a0, u32 a1) {
    Entity_ConstructByType((u8*)a0, 0, *(s32*)((u8*)a1 + 0x1C));
    return 1;
}
}

// 0x8010C8F8
void DemolishEntityPoolCallback(u32 a3) {
    u8* p = *(u8**)((u8*)(uintptr_t)a3 + 0x20);
    if (p == 0) return;
    BufferFree(p);
}

extern "C" {
// 0x8010C90C
// Spawns an entity from the template with id `key` at pos: takes a free entity slot, registers
// it with the world, copies the template's 0x3E-byte state block (template +0x20) into the
// entity's state (entity +4), places it at pos (also stored at +0x18 and +0xC8) with unit
// scale at +8, sets the placement flags and zone id, and runs SpawnEntity. Returns the entity
// or NULL when no template/slot/registration is available. `flag` sets state bit 0x04000000
// before registering.
void* SpawnPooledEntityFromTemplate(u32 key, f32* pos, s32 flag) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    f32 px = pos[0];
    f32 py = pos[1];
    f32 pz = pos[2];
    u8* tmpl = TemplateTable_Find(*(u8**)(*(u8**)gWorldState + 0x1A4) + 0xE4, key);
    if (tmpl == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8** slot = (u8**)fn_801DB194(tmpl);
    if (slot == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8* ent = *slot;
    if (ent == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    if (flag != 0) *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x04000000u;
    *(u8***)(ent + 0xBC) = slot;
    if (Zone_RegisterObject(gWorldState, ent, *(u8*)(*(u8**)(ent + 4) + 0x34), 0) == 0) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8* src = *(u8**)(tmpl + 0x20);
    u8* dst = *(u8**)(ent + 4);
    for (s32 o = 0; o < 0x30; o += 4) *(u32*)(dst + o) = *(u32*)(src + o);
    *(u16*)(dst + 0x30) = *(u16*)(src + 0x30);
    *(u16*)(dst + 0x32) = *(u16*)(src + 0x32);
    for (s32 o = 0x34; o < 0x3E; o++) *(u8*)(dst + o) = *(u8*)(src + o);
    *(f32*)(ent + 0xC8) = px;
    *(f32*)(ent + 0xCC) = py;
    *(f32*)(ent + 0xD0) = pz;
    *(f32*)(ent + 0x18) = px;
    *(f32*)(ent + 0x1C) = py;
    *(f32*)(ent + 0x20) = pz;
    *(f32*)(ent + 0x8) = 1.0f;
    *(f32*)(ent + 0xC) = 1.0f;
    *(f32*)(ent + 0x10) = 1.0f;
    u8* st = *(u8**)(ent + 4);
    *(f32*)(st + 0x0) = px;
    *(f32*)(st + 0x4) = py;
    *(f32*)(st + 0x8) = pz;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x8000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x10000000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x4000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x10000000u;
    u8* zone = *(u8**)(gWorldState + 0xE0);
    if (zone != NULL && ZoneIsLoaded(gWorldState, *(s32*)(zone + 0x18)) != 0) {
        *(u16*)(*(u8**)(ent + 4) + 0x30) = (u16) * (s32*)(zone + 0x18);
    }
    *(u16*)(*(u8**)(ent + 4) + 0x32) = 0;
    fn_801B4EA4(ent, 0);
    EntityRefreshLinks(ent);
    SpawnEntity(ent);
    ScopedLockDtor(&lock, -1);
    return ent;
}
}

// 0x8010CC98
u32 CloneFSMCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x8010CCA0
u32 DemolishFSMCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x8010CCA8
u32 DeallocFSMPoolCallback(u32 a3, u32 a4) {
    return 1;
}

extern "C" {
// 0x8010CCB0
// Script callback (type 0x7): calls FSM_Fixup on the object two pointer levels down the slot
// (when every level is non-null). Returns true.
u32 FixupFSMPoolCallback(u32 a0, u32 a1) {
    if (a0 != 0) {
        u8** pool = *(u8***)a0;
        if (pool != NULL) {
            u8* fsm = *pool;
            if (fsm != NULL) {
                FSM_Fixup(fsm);
            }
        }
    }
    return 1;
}

// 0x8010F880
// Checks that every pointer argument of script function `id` (mask in sig+0x10, per-arg type in
// sig+0x14) refers to an object whose flag for that arg type is set. Returns 1 when all pass.
s32 Script_CheckPointerArgs(u32 arg0, s32 arg1, u8** arg2) {
    s32 ok = 1;
    u32 mask;
    u32 count;
    u32 i;
    u8* sig;
    s32 type;
    u8* obj;

    if (arg0 < 0x211U) {
        mask = *(u32*)(gScriptSigs + arg0 * 0x34 + 0x10);
    } else {
        mask = 0;
    }
    if ((u8)mask != 0) {
        ok = 1;
        if (arg0 < 0x211U) {
            count = *(u32*)(gScriptSigs + arg0 * 0x34 + 0x8);
        } else {
            count = 0;
        }
        sig = gScriptSigs + arg0 * 0x34;
        i = 0;
        while (ok != 0 && i < count) {
            if (mask & (1 << i)) {
                obj = arg2[i];
                if (obj != NULL) {
                    if (arg0 < 0x211U && i < *(u32*)(sig + 0x8)) {
                        type = *(s32*)(sig + i * 4 + 0x14);
                    } else {
                        type = 0;
                    }
                    if (type == 0xF) {
                        ok = 1;
                    } else if (type == 0x34) {
                        ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 8) & 1;
                    } else if (type < 0x34) {
                        if (type == 0x2E) {
                            ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 4) & 1;
                        } else if (type > 0x2E && type < 0x30) {
                            ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 5) & 1;
                        } else if (type > 0x30 && type < 0x33) {
                            ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 6) & 1;
                        } else {
                            ok = 0;
                        }
                    } else if (type == 0x55) {
                        ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 13) & 1;
                    } else if (type == 0x3E) {
                        ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 7) & 1;
                    } else if (type > 0x55 && type < 0x5B) {
                        ok = (*(u32*)(*(u8**)(obj + 0x4) + 0x1C) >> 6) & 1;
                    } else {
                        ok = 0;
                    }
                } else {
                    ok = 0;
                }
            }
            i++;
        }
    }
    return ok;
}

// 0x8010FB48
// Ensures the voice SFX handle gVoiceSfxHandle exists, plays sound a0 (id 6) and sound a1 (id 7),
// creating the handle again before the second play if it was cleared.
void PlayBackgroundSFX(u32 a0, u32 a1) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySoundAt((u8*)((void*)(uintptr_t)a0), 0, NULL, 6);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySoundAt((u8*)((void*)(uintptr_t)a1), 0, NULL, 7);
}

// 0x8010FBEC
// Sets the byte at +0x2E of both sound objects to a2, then plays sound a0 on channel 6 and
// sound a1 on channel 7.
void PlayBackgroundSFXWithEffect(u32 a0, u32 a1, s32 a2) {
    u8* s0 = (u8*)(uintptr_t)a0;
    u8* s1 = (u8*)(uintptr_t)a1;
    s0[0x2E] = (u8)a2;
    s1[0x2E] = (u8)a2;
    VoiceSfxEnsureHandle();
    PlaySoundAt((u8*)s0, 0, NULL, 6);
    VoiceSfxEnsureHandle();
    PlaySoundAt((u8*)s1, 0, NULL, 7);
}

// 0x8010FC98
void StopBackgroundSFX(u32 a0, u32 a1) {
    if (a0 != 0) SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a0);
    if (a1 != 0) SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a1);
}
}

// 0x8010FCE0
void StopSoundEffect(u32 a3) {
    if (a3 == 0) return;
    SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a3);
}

// 0x8010FD14
extern "C" void book_Construct(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036CF40;
}

extern "C" {
// 0x8010FD2C
// Deleting destructor: clears the word at +0x4 if set, frees if del > 0.
u8* book_Delete(u8* p, s32 del) {
    if (p != NULL) {
        if (*(s32*)(p + 0x4) != 0) *(s32*)(p + 0x4) = 0;
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x8010FE38
// Script callback: destroys the lab book section table: closes the current section's object (when a
// section is selected), releases both section objects, deletes the table and clears its pointer.
void DestroyLabBooks(void) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top != NULL) {
        s32 cur = *(s32*)top;
        if (cur != -1) {
            u8* sub = *(u8**)(*(u8**)(top + 4 + cur * 4) + 0x4);
            (*(VFn*)(*(u8**)sub + 0x10))(sub);
        }
        u8* table = *(u8**)((u8*)&gLabBooksSections);
        if (table != NULL) {
            for (s32 i = 0; i < 2; i++) {
                u8* sec = *(u8**)(table + 4 + i * 4);
                if (sec != NULL) {
                    (*(VFnA*)(*(u8**)sec + 0x8))(sec, 1);
                    *(u8**)(table + 4 + i * 4) = NULL;
                }
            }
            operator_delete(table);
        }
        *(u8**)((u8*)&gLabBooksSections) = NULL;
    }
    if (lbl_805FB24C != 0) GameDbRelease();
}

// 0x8010FF78
// Book screen switch. gLabBooksSections is a table: [0] = current index (-1 = none), then the
// screen objects at +4 + index*4. Leaving a screen calls its vfunc 0x10, entering calls 0x0C.
void SetBook(u32 a0) {
    s32 var;
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == NULL) return;
    if (a0 == kHashInventory) {
        var = 0;
    } else if (a0 == kHashJournal) {
        var = 1;
    } else {
        var = -1;
    }
    s32 old = *(s32*)top;
    if (var != old) {
        if (old != -1) {
            u8* obj = *(u8**)(top + 4 + old * 4);
            (*(void (**)(void*))(*(u8**)obj + 0x10))(obj);
        }
        *(s32*)(*(u8**)((u8*)&gLabBooksSections)) = var;
        s32 cur = *(s32*)(*(u8**)((u8*)&gLabBooksSections));
        if (cur != -1) {
            u8* obj = *(u8**)(*(u8**)((u8*)&gLabBooksSections) + 4 + cur * 4);
            (*(void (**)(void*))(*(u8**)obj + 0x0C))(obj);
        }
    }
}
}

// 0x801116FC
void LockInput(s32 a3) {
    gInputGate = a3;
}

// Ingredient selection forwards.
// 0x801124BC
void EndIngredientsSelection(void) {  // lint:ok the callee is IngredientSelection_End in the asm
    IngredientSelection_End();
}

// 0x801124C0
u32 GetSelectedKeyIngredient(void) {  // lint:ok the callee is IngredientSelection_GetKeyIngredient in the asm
    return IngredientSelection_GetKeyIngredient();
}

// 0x801124C4
u32 GetSelectedSecondaryIngredient(void) {  // lint:ok the callee is IngredientSelection_GetSecondaryIngredient in the asm
    return IngredientSelection_GetSecondaryIngredient();
}

// 0x801124C8
u32 GetSelectedPartForIngredients(void) {  // lint:ok the callee is IngredientSelection_GetPart in the asm
    return IngredientSelection_GetPart();
}

// 0x801124CC
u32 GetEnhancementDefectForIngredients(void) {  // lint:ok the callee is IngredientSelection_GetEnhancementDefect in the asm
    return IngredientSelection_GetEnhancementDefect();
}

// Ingredient selection.
// 0x801124D8
void SetStoredTextForIngredientSelection(u32 a3) {  // lint:ok the callee is IngredientSelection_SetStoredText in the asm
    IngredientSelection_SetStoredText((s32)a3);
}

// 0x801124DC
u32 GetStoredTextForIngredientSelection(void) {  // lint:ok the callee is IngredientSelection_GetStoredText in the asm
    return IngredientSelection_GetStoredText();
}

extern "C" {
// 0x801139F0
void Statistics_IncDisplay(s32 a0) {
    u8* table = *(u8**)((u8*)&gLabBooksSections);
    void* found = NULL;
    if (table != NULL) {
        u8* sub = *(u8**)(table + 0x8);
        if (sub != NULL) {
            found = ((HashGetFn)(*(void**)(*(u8**)sub + 0x28)))(sub, kHashStatistics);
        }
    }
    if (found != NULL) {
        StatisticsBook_StepDisplay(found, a0);
    }
}
}

typedef void (*ObjFn)(u8*);

extern "C" {
u8* LabBookSetA_Init(u8* arg0);

u8* LabBookSetB_Init(u8* arg0);
}

extern "C" {
// 0x800F0FBC
// Stores the castle location in the save block and signals the game flow by world phase.
void GotoCastleLocation(u32 /*0x4B*/ a0) {
    *(u32*)(*(u8**)((u8*)&gSaveSystem) + 0x104) = a0;
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        GameFlowSignal(0x06B0A31C, 0, 0);
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        GameFlowSignal(0x1D45B14E, 0, 0);
    }
}
}

// 0x800F656C
u32 IsCameraMoving(void) {
    return (u32)*(u8*)((u8*)&gSpecialCameraSlerping);
}

extern "C" {
// 0x8010FDA4
// Creates the lab book section table once (-1 counter, two sub-objects), then clears lbl_805FB24C.
void InitLabBooks(void) {
    if (gLabBooksSections == NULL) {
        u8* t = (u8*)MemAllocCounted(0xC);
        if (t != NULL) {
            *(s32*)(t + 0x0) = -1;
            *(u8**)(t + 0x4) = NULL;
            *(u8**)(t + 0x8) = NULL;
            u8* a = (u8*)MemAllocCounted(0x1C);
            if (a != NULL) {
                a = (u8*)LabBookSetA_Init(a);
            }
            *(u8**)(t + 0x4) = a;
            u8* b = (u8*)MemAllocCounted(0x20);
            if (b != NULL) {
                b = (u8*)LabBookSetB_Init(b);
            }
            *(u8**)(t + 0x8) = b;
        }
        gLabBooksSections = t;
    }
    lbl_805FB24C = 0;
}

// 0x8010FF1C
// Closes the currently open lab book (virtual slot 0x10 of the open section) and marks none open.
void CloseBooks(void) {
    u8* tbl = gLabBooksSections;
    if (tbl == NULL) return;
    s32 idx = *(s32*)tbl;
    if (idx == -1) return;
    u8* obj = *(u8**)(tbl + 4 + idx * 4);
    (*(ObjFn*)(*(u8**)obj + 0x10))(obj);
    *(s32*)gLabBooksSections = -1;
}
}

extern "C" {
u8*   GetGestureDetector(void* player, int idx);     // 0x8004CED8

void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);           // 0x801F916C

BOOL  PadButtonPressedEdge(s32 button);                       // 0x80147554

static const u32 kHashWiimoteUp    = 0x8D6D65B1u;   // "Wiimote_up"

static const u32 kHashWiimoteDown  = 0x1A9EE60Fu;   // "Wiimote_down"

static const u32 kHashWiimoteLeft  = 0x7C06915Cu;   // "Wiimote_left"

static const u32 kHashWiimoteRight = 0xAE16C01Fu;   // "Wiimote_right"

static const u32 kHashRight        = 0x439EB7A4u;   // "right"

static const u32 kHashDown         = 0x2A6A7D8Fu;   // "Down"

static const u32 kHashLeft         = 0x4CF20ADCu;   // "left"

static const u32 kHashButtonA      = 0x8FA00AE4u;   // "buttona"

void*       SpawnPooledEntityFromTemplate(u32 pool, f32* pos, s32 flag);            // 0x8010C90C

extern s32  gPooledEntitySerial;    // 0x805FB6AC
}

typedef u8*  (*GetCCFn)(void*);                                  // object vtable +0xCC

extern "C" {
s32    fn_800D5800(u8* p);                                       // 0x800D5800

s32    GameDbFindFootstepSound(GameDb* db, s32 key, s32 index);              // 0x80216700

s32    GameDb_GetLevelGroundType(GameDb* db, u32 key);                         // 0x80216754

// True when the gesture direction v equals the normalized direction (x, y, z).
static bool DirMatches(const f32* v, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 s = (f32)(1.0 / sqrt((double)len2));
        nx = x * s;
        ny = y * s;
        nz = z * s;
    }
    return v[0] == nx && v[1] == ny && v[2] == nz;
}
}

// Creates the sound context on first use.
static void EnsureSoundContext(void) {
    if (gVoiceSfxHandle == NULL) {
        void* p = MemAllocCounted(1);
        if (p != NULL) p = (void*)AudioListeners_Reset((u8*)p);
        gVoiceSfxHandle = p;
    }
}

extern "C" {
// 0x800ECA30
s32 WithinRangeOf(void* a0, u32 a1, f32 a2) {
    f32 v[3];
    u8* pos;
    f32 dx;
    f32 dy;
    f32 dz;

    NodeRef_GetPosition(v, (u8*)(uintptr_t)a1);
    pos = *(u8**)((u8*)a0 + 0x4);
    dx = *(f32*)(pos + 0x0) - v[0];
    dy = *(f32*)(pos + 0x4) - v[1];
    dz = *(f32*)(pos + 0x8) - v[2];
    return ((dx * dx + dy * dy) + dz * dz) <= (a2 * a2);
}

// 0x800ECADC
// Distance from the entity's position (at +4 of a0) to the point given by handle a1.
f32 GetDistanceTo(void* a0, u32 a1) {
    f32 ref[3];
    f32 dist = 0.0f;
    u8* pos;
    f32 dx, dy, dz, d2;

    NodeRef_GetPosition(ref, (u8*)(uintptr_t)a1);
    pos = *(u8**)((u8*)a0 + 0x4);
    dx = *(f32*)(pos + 0x0) - ref[0];
    dy = *(f32*)(pos + 0x4) - ref[1];
    dz = *(f32*)(pos + 0x8) - ref[2];
    d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (d2 > 0.0f) {
        dist = sqrtf(d2);
    }
    return dist;
}

// 0x800F5294
// Footstep sound for a character: finds the sound for the standing part's material (and the world's
// ground type), then plays it, positioned on the object except during phase 6.
void PlayFootStepSound(void* a0) {
    u8* obj = (u8*)a0;
    u8* state = (*(GetCCFn*)(*(u8**)obj + 0xCC))(obj);
    if (*(u8**)(state + 0x24) == NULL) return;

    state = (*(GetCCFn*)(*(u8**)obj + 0xCC))(obj);
    u8* slot = *(u8**)(state + 0x24);
    PartDef def;
    PartDbGetDef(&def, gGameDb, ***(s32***)(slot + 4));
    if (def.unk34 == 0xD) return;
    u32 material = (u32)def.unk3C;

    s32 ground = GameDb_GetLevelGroundType(gGameDb, *(u32*)(*(u8**)gWorldState + 0x1E4));
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        state = (*(GetCCFn*)(*(u8**)obj + 0xCC))(obj);
        u8* ch = *(u8**)(*(u8**)(state + 0x24) + 0x1C);
        if (ch != NULL) ch -= 0xC48;
        u8* link = *(u8**)(ch + 0xA00);
        if (link != NULL) {
            s32 g = fn_800D5800(link);
            if (g != -1) ground = g;
        }
    }
    if (*(s32*)((u8*)gGameDb + 0x10) != 1) return;
    if (ground == -1) return;

    u32 sound = (u32)GameDbFindFootstepSound(gGameDb, (s32)material, ground);
    if (WorldGetPhase(gGame + 0xD5F0) == 6) {
        EnsureSoundContext();
        PlaySound(sound, (s32)NULL, 0, 0, 0, 0);
        return;
    }
    EnsureSoundContext();
    PlaySound(sound, (s32)obj, 0, 0, 0, 0);
}

// 0x800F6E68
// Wii remote tutorial prompt check: reads the swipe direction (gesture detector 0) or any D-pad
// press, highlights the arrow/button element matching the requested input hash (a0), and returns 1
// if that input was performed. When any input happened, hides all prompt elements and plays the
// success / failure animation (failure also sends a world event).
u32 /*0x06*/ CheckWiiInput(u32 a0) {
    u32 result = 0;
    s32 anyInput = 0;
    void* mgr = *(void**)(gGame + 0xd614);
    f32 dir[3] = {0.0f, 0.0f, 0.0f};

    if (GetGestureDetector(mgr, 0) != NULL) {
        u8* g = GetGestureDetector(mgr, 0);
        if (*(u8*)(g + 0x90) != 0) {
            f32 f = *(f32*)(g + 0x94);
            if (f > 0.0f) *(f32*)(g + 0x8) = f;
        }
        if (*(u8*)(g + 0x90) != 0) {
            f32 tmp[3];
            MultidirectionalSpikeRecognizer_PickDirection(tmp, GetGestureDetector(mgr, 0), 0);
            anyInput = 1;
            dir[0] = tmp[0];
            dir[1] = tmp[1];
            dir[2] = tmp[2];
        } else {
            goto buttons;
        }
    } else {
buttons:
        if (PadButtonPressedEdge(4) || PadButtonPressedEdge(6) || PadButtonPressedEdge(5) || PadButtonPressedEdge(7)) anyInput = 1;
    }

    switch (a0) {
    case 0xED7EEA1Au:   // up
        UIElement_SetColor_Floats(kHashWiimoteUp, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 0.0f, 1.0f, 0.0f)) result = 1;
        break;
    case kHashRight:
        UIElement_SetColor_Floats(kHashWiimoteRight, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, -1.0f, 0.0f, 0.0f)) result = 1;
        break;
    case kHashDown:
        UIElement_SetColor_Floats(kHashWiimoteDown, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 0.0f, -1.0f, 0.0f)) result = 1;
        break;
    case kHashLeft:
        UIElement_SetColor_Floats(kHashWiimoteLeft, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 1.0f, 0.0f, 0.0f)) result = 1;
        break;
    case kHashButtonA:
        UIElement_SetColor_Floats(0xA070273Fu, 1.0f, 1.0f, 1.0f, 1.0f);
        if (WasButtonPressed(1)) result = 1;
        break;
    case 0x16A95B5Eu:
        UIElement_SetColor_Floats(0x39797685u, 1.0f, 1.0f, 1.0f, 1.0f);
        if (WasButtonPressed(2)) result = 1;
        break;
    }

    if (anyInput) {
        UIElement_SetColor_Floats(kHashWiimoteUp, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteDown, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteLeft, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteRight, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(0xA070273Fu, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(0x39797685u, 1.0f, 1.0f, 1.0f, 0.0f);
        if (result) {
            UIElement_PlayUIAnim(0x3EF26639u, 0x35231DF0u);
        } else {
            UIElement_PlayUIAnim(0x3EF26639u, 0x476CDEB7u);
            WorldSendEvent(gGame + 0xd5f0, 0xADCA036Fu, 0, 0, 0);
        }
    }
    return result;
}

// 0x800F8290
// Moves an entity to a locator's position and sets its flag word bits.
void MoveEntityToLocator(u32 a0, u32 a1) {
    u8* ent = (u8*)CharacterFind((s32)a0);
    u8* loc = (u8*)WorldFindLocator((u8*)gWorldState, a1);
    if (ent == NULL || loc == NULL) return;
    u8* obj = *(u8**)(ent + 0x4);
    *(f32*)(obj + 0x0) = *(f32*)(loc + 0x8);
    *(f32*)(obj + 0x4) = *(f32*)(loc + 0xC);
    *(f32*)(obj + 0x8) = *(f32*)(loc + 0x10);
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}

// 0x8010CBFC
void SpawnPooledEntityAt(u32 a0, u32 a1) {
    f32 pos[3];
    NodeRef_GetPosition(pos, (u8*)(uintptr_t)a1);
    u8* p = (u8*)SpawnPooledEntityFromTemplate(a0, pos, 0);
    if (p == NULL) return;
    *(s32*)(p + 0x30) = gPooledEntitySerial;
    gPooledEntitySerial = gPooledEntitySerial + 1;
    u8* ev = (u8*)EventPost(4, NULL);
    if (ev != NULL) {
        *(s32*)(ev + 0xC) = *(s32*)(p + 0x30);
        *(u32*)(ev + 0x8) = a0;
        *(u32*)(ev + 0x4) = *(u32*)(uintptr_t)a1;
    }
}
}

extern "C" {
void* fn_800D59A4(u8* ref, s32 i);
}

typedef s32 (*VFn1)(void* self, s32 a);

typedef s32 (*FnObjS32)(u8* obj);

extern "C" {
u32      Crc32_Buffer(u8* data, s32 len);                     // CRC-32

extern s32  gNetActive;

extern s32  gNetEnabled;

extern void* gNetDriver;

extern s32  gNetScriptCallMode;

u32   AlertGetLastError(void);                                  // 0x801D3F3C

void  OSLockMutex(u8* p);                                       // 0x8023A5B0

void  OSUnlockMutex(u8* p);                                       // 0x8023A68C

void  DWC_CloseAllConnectionsHard(s32 counter);                                 // 0x802E9CBC

extern u8    gConnectionLock[];      // 0x80556AB0

extern s32   gInvitedFriendCodeHi;        // 0x805FB388

extern s32   gInvitedFriendCodeLo;        // 0x805FB38C

extern s32   gConnectionNesting;        // 0x805FBB48
}

extern "C++" u32 Net_IsUiScreenPushed(void);    // 0x80141C38 (C++ linkage, small_8014.cpp)

typedef void (*VFnThisDel)(void*, s32);

extern "C" {
u8*   MotionRecognizers_GetList(void);                                          // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                                // 0x801B3378

extern u8* gEventTargetList;          // 0x805FB2E8 (list of event targets, count at +0x114)

void* MemAllocSmall(u32 size);                                  // 0x801D41CC

s32   fn_801F5E3C(void);               // 0x801F5E3C

void  fn_801F5E44(void);                                        // 0x801F5E44

void  fn_801F5E48(void* a, s32 b);                              // 0x801F5E48

void  fn_801F5E4C(void* a, s32 b);                              // 0x801F5E4C

void* WiiDriver_Construct(void* self);                                  // 0x802080B8 (constructor, returns this)

extern const char lbl_805F9828[];   // 0x805F9828 ("Receive")

extern const char gStrCreatedGameTrackerSema[];   // 0x80385FC0 ("CreatedGameTrackerSema")

extern const char gStrNetErrorManager[];   // 0x80385FD8 ("NetErrorManager")

extern u8   gEventQueueCodes[];         // 0x804DD140 (network manager block)

extern u8   gNetReceiveRing[];         // 0x804EC590 (received packet ring)

extern s32  gNetSendSequence;           // 0x805F97F8

extern s32  gNetExpectedSequence;           // 0x805F97FC

extern f32  gEventMgrTimeStep;           // 0x805FB91C

extern s32  gEventQueueCount;           // 0x805FB950

extern s32  gEventQueueFrontChanged;           // 0x805FB954

extern s32  gEventQueueSerial;           // 0x805FB958

extern u8*  gNetCurrentPacket;           // 0x805FB95C

extern void* gNetCurrentTarget;          // 0x805FB968

extern u32  gNetEmptyPacketsSkipped;           // 0x805FB96C

extern s32  gNetPacketsReceived;           // 0x805FB980

extern s32  lbl_805FB984;           // 0x805FB984

extern s32  gNetBytesReceived;           // 0x805FB988

extern s32  lbl_805FB98C;           // 0x805FB98C

extern s32  gNetAckCount;           // 0x805FB990

extern s32  gNetThrottled;           // 0x805FB994

extern s32  gNetShutdownRequested;           // 0x805FB9A8

extern s32  lbl_805FB9AC;           // 0x805FB9AC

extern u32  gEventPostCurrentSize;           // 0x805FB9B0

extern u32  gEventReceiveCurrentSize;           // 0x805FB9B4

extern s32  gEventPostTotalSize;           // 0x805FB9B8

extern u32  gEventReceiveTotalSize;           // 0x805FB9BC

extern u32  gEventPostPeakSize;           // 0x805FB9C0

extern u32  gEventReceivePeakSize;           // 0x805FB9C4

extern u32  lbl_805FB9C8;           // 0x805FB9C8

extern u32  lbl_805FB9CC;           // 0x805FB9CC

extern s32  gNetDispatchResumeIndex;           // 0x805FB9D4

extern s32  gLockDepth;           // 0x805FB9D8

extern u32  lbl_805FB9DC;           // 0x805FB9DC

extern u8   lbl_805FB9E0[];         // 0x805FB9E0 (byte flag)

extern u32  gNetSendsThisSecond;           // 0x805FB9E4

extern s32  gNetSendSecondStart;           // 0x805FB9E8

extern s32  lbl_805FB9F4;           // 0x805FB9F4

extern u8*  lbl_805FB9F8;           // 0x805FB9F8

void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC

s32 Zones_SendEventFiltered(u8* world, u32 arg, s32 a, s32 b, s32 c, s32 d);             // 0x8012EB74

extern Vec3 lbl_803E6A28;                 // 0x803E6A28

extern Vec3 lbl_803E6A38;                 // 0x803E6A38

extern Vec3 lbl_803E6AB8;                 // 0x803E6AB8

extern Vec3 lbl_803E6AC8;                 // 0x803E6AC8

extern f32 lbl_805FEC00;                  // 0x805FEC00 (float constant)

extern f32 lbl_805FEC04;                  // 0x805FEC04 (float constant)

extern f32 lbl_805FEC08;                  // 0x805FEC08 (float constant)

extern f32 lbl_805FEC0C;                  // 0x805FEC0C (float constant)

extern f32 lbl_805FECA8;                  // 0x805FECA8 (float constant)

extern f32 lbl_805FECAC;                  // 0x805FECAC (float constant)

extern f32 lbl_805FECB0;                  // 0x805FECB0 (float constant)

extern f32 lbl_805FECB4;                  // 0x805FECB4 (float constant)
}

extern "C++" f32 lbl_805FEB50;             // float constant

extern "C++" f32 lbl_805FEBAC;             // float constant

extern "C++" f32 lbl_805FEBB0;             // float constant

extern "C++" f32 lbl_805FEBB4;             // float constant

extern "C++" s32 lbl_8036CA10[];           // event id table

extern "C" {
f64     fn_8033E8EC(f64 x);                                                       // 0x8033E8EC
}

extern f32 gMatchupCleanupTimer;

extern u8  lbl_805FEFEC[];

extern s32 lbl_805FB97C;

extern s32 gEventFallbackScriptIndex;

extern s32 lbl_805F9804;

extern s32 lbl_805F9808;

extern u8  lbl_805F980C[];

extern u8  lbl_805F9810[];

extern u8  lbl_805F9814[];

extern u8  lbl_805F9818[];

extern u8  lbl_805F981C[];

extern "C" void* NodePool_AllocItem(void*);

extern "C" s32 fn_80220A2C(void);  // 0x80220A2C

extern "C" {
// 0x8004CE44
// Releases the two control locks (slots at +0xC64): unregisters each with the input manager and
// destroys it through its vtable.
void ControlsUnlock(void* player) {
    u8* p = (u8*)player;
    for (s32 i = 0; i < 2; i++) {
        u8* lock = *(u8**)(p + 0xC64 + i * 4);
        if (lock != NULL) {
            PtrArray_Remove(MotionRecognizers_GetList(), lock);
            u8* obj = *(u8**)(p + 0xC64 + i * 4);
            if (obj != NULL) (*(VFnThisDel*)(*(u8**)obj + 0x8))(obj, 1);
            *(u8**)(p + 0xC64 + i * 4) = NULL;
        }
    }
}
}

// 0x80062C38
extern "C" s32 fn_80062C38(u8* a3) {
    return *(s32*)(a3 + 0xC3C);
}

extern "C" {
// 0x8006E99C
s32 fn_8006E99C(u8* arg0, s32 arg1, s32 hash) {
    // arg1 (r4) is not read. Hashes 0x7B196480 and 0x16D9A0E9 select bit 5 of +0x1B0.
    s32 var = 0;
    if (hash == 0x7B196480 || hash == 0x16D9A0E9) {
        var = (*(u32*)(arg0 + 0x1B0) >> 5) & 1;
    }
    return var;
}

// 0x8006EC6C
void fn_8006EC6C(u8* arg0, s32 hash) {
    s32 val = 0;
    switch ((u32)hash) {
    case 0x76AB8424u:
        val = *(s32*)(arg0 + 0x168);
        break;
    case 0xD80BD679u:
        val = *(s32*)(arg0 + 0x16C);
        break;
    case 0xCCFAC817u:
        val = *(s32*)(arg0 + 0x168);
        break;
    }
    if (val == 0) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        u32 ev = *(u32*)(arg0 + 0x184 + i * 4);
        if (ev != 0) {
            if (ev + 0x69820000u == 0x2DB3u) {
                Zones_SendEventFiltered(gWorldState, (u32)val, 0, 0, 0, 0);
            } else {
                EventSendTo(gEventMgr, ev, arg0, (u32)val, 0, 0);
            }
        }
    }
}

// 0x800D816C
void fn_800D816C(u8* arg0, s32 arg1) {
    u8* hud = *(u8**)(arg0 + 0x44);

    if (*(s32*)(hud + 0x42C) == 0 && *(s32*)((u8*)(*(void**)&gSaveSystem) + 0xA1C) == 0 &&
        *(s32*)(arg0 + 0x28) != 4) {
        HudShowConversation(hud, arg1);
        return;
    }
    *(s32*)(arg0 + 0x38) = arg1;
}
}

// 0x800E567C
extern "C" f32 CIPanner_GetBlendValue(void) {
    return lbl_805FEA88;
}

extern "C" {
// 0x800F058C
// For each of the junction's 3 occupants: arg1 set -> clear the 0x80 flag (enable via vtable +0x14
// under a scoped lock if flag 0x200000 is set, else set 0x800); arg1 clear -> disable via vtable +0x18
// under a scoped lock, then set 0x80.
void Junction_SetOccupantsEnabled(s32 arg0, s32 arg1) {
    if (gObjDb != NULL) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, arg0);
        for (u8 i = 0; i < 3; i++) {
            s32 id = (s32)(intptr_t)fn_800D59A4((u8*)&ref, i);
            if (id == 0) continue;
            u8* c = (u8*)CharacterFind(id);
            if (arg1 != 0) {
                if (c != NULL) {
                    u8* def = *(u8**)(c + 4);
                    u32 flags = *(u32*)(def + 0x20);
                    if (flags & 0x200000) {
                        u8 lock[4];
                        ScopedLockCtor(lock);
                        (*(VFn1*)(*(u8**)c + 0x14))(c, 1);
                        ScopedLockDtor(lock, -1);
                    } else {
                        *(u32*)(def + 0x20) = flags | 0x800;
                    }
                    def = *(u8**)(c + 4);
                    *(u32*)(def + 0x20) &= 0xFFFFFF7F;
                }
            } else {
                if (c != NULL) {
                    u8 lock[4];
                    ScopedLockCtor(lock);
                    (*(VFn1*)(*(u8**)c + 0x18))(c, 0);
                    ScopedLockDtor(lock, -1);
                    u8* def = *(u8**)(c + 4);
                    *(u32*)(def + 0x20) |= 0x80;
                }
            }
        }
        ObjRefDtor((u8*)&ref, -1);
    }
}

// 0x800FB5B8
// Angle-like helper: y = f1, x = f2. Returns a value in a fixed set of constants or
// a value derived from fn_8033E8EC(y / x) when both magnitudes are large.
f32 HeadingFromXY(f32 y, f32 x) {
    f32 r;
    if (fabsf(x) >= lbl_805FEBAC) {
        if (fabsf(y) >= lbl_805FEBAC) {
            f32 q = (f32)fn_8033E8EC((f64)(y / x));
            if (y > lbl_805FEB0C) {
                r = -q;
            } else {
                r = lbl_805FEBB0 - q;
            }
        } else {
            r = (x > lbl_805FEB0C) ? lbl_805FEBB4 : lbl_805FEB50;
        }
    } else {
        r = (y > lbl_805FEB0C) ? lbl_805FEB0C : lbl_805FEBB0;
    }
    return r;
}

// 0x8010720C
// Returns the word at +4 of level `arg0`'s 0x20-byte level record, or 0 for ids >= 0x43.
u32 fn_8010720C(u32 arg0) {
    if (arg0 < 0x43u) {
        return *(u32*)(gLevelFlags + ((arg0 & 0xFF) << 5) + 0x4);
    }
    return 0;
}

// 0x8010A49C
// Tests the record at p against kind (0x32..0x35) and, if it matches, runs Crc32_Buffer over it.
s32 BattleRecord_CheckCrc(u8* p, s32 kind) {
    s32 match = 0;
    u32 want;
    s32 saved;
    s32 result;

    if (*(s32*)(p + 0x4) == fn_80220A2C()) {
        match = 1;
    }
    switch (kind) {
    case 0x32: want = 0x170; break;
    case 0x33:
    case 0x34: want = 0x30; break;
    case 0x35: want = 0x28; break;
    default: return 0;
    }
    result = 0;
    if (match != 0 && *(u32*)(p + 0xC) == want) {
        result = 1;
    }
    saved = *(s32*)(p + 0x14);
    *(s32*)(p + 0x14) = 0;
    Crc32_Buffer(p, (s32)want);
    *(s32*)(p + 0x14) = saved;
    return result;
}

// 0x8010A578
// Posts event lbl_8036CA10[idx]; returns the payload + 4 when idx is 0..3 and the event
// returned a payload, else NULL.
void* fn_8010A578(s32 arg0) {
    u8* e = (u8*)EventPost(lbl_8036CA10[arg0], 0);
    if (e == 0) {
        return 0;
    }
    if (arg0 >= 0 && arg0 <= 3) {
        return e + 4;
    }
    return 0;
}

// 0x8010A614
void fn_8010A614(void) {
    lbl_803E6A28.x = lbl_805FEC00;
    lbl_803E6A28.y = lbl_805FEC04;
    lbl_803E6A28.z = lbl_805FEC00;
}

// 0x8010A658
void fn_8010A658(void) {
    lbl_803E6A38.x = lbl_805FEC08;
    lbl_803E6A38.y = lbl_805FEC0C;
    lbl_803E6A38.z = lbl_805FEC08;
}

// 0x8010FCF4
void fn_8010FCF4(void) {
    lbl_803E6AB8.x = lbl_805FECA8;
    lbl_803E6AB8.y = lbl_805FECAC;
    lbl_803E6AB8.z = lbl_805FECA8;
}

// 0x8010FD84
void fn_8010FD84(void) {
    lbl_803E6AC8.x = lbl_805FECB0;
    lbl_803E6AC8.y = lbl_805FECB4;
    lbl_803E6AC8.z = lbl_805FECB0;
}

// 0x8012636C
// Appends an entry to the event-target list (gEventTargetList, count at +0x114, 8 bytes per entry at
// +0x118): looks up the two locators by hash; the entry is kept (count++) only if both exist.
s32 EventTargetList_Add(u32 hashA, u32 hashB) {
    s32 ok = 0;
    u8* t = gEventTargetList;
    void* a = (Locator*)WorldFindLocator((u8*)gWorldState, hashA);
    *(void**)(t + *(s32*)(t + 0x114) * 8 + 0x118) = a;
    t = gEventTargetList;
    void* b = (Locator*)WorldFindLocator((u8*)gWorldState, hashB);
    *(void**)(t + *(s32*)(t + 0x114) * 8 + 0x11c) = b;
    u8* list = gEventTargetList;
    s32 n = *(s32*)(list + 0x114);
    u8* entry = list + n * 8;
    if (*(u8**)(entry + 0x118) != NULL && *(u8**)(entry + 0x11c) != NULL) {
        ok = 1;
        *(s32*)(list + 0x114) = n + 1;
    }
    return ok;
}

// 0x8012649C
// Camera/pose helper: takes the two vectors of the current slot (gEventTargetList +0x118/+0x11C entries,
// +8..+0x10), lets the entity from World_FindEntityType16 offset the second by its virtual +0xC vector, then
// hands the pair to the gScriptCtx object (virtual +0x2C, +0xC(6), +0x30(1.5)) and sets flag +0x10C.
void fn_8012649C(void) {
    u8* g = gEventTargetList;
    f32 a[3], b[3];
    u8* e0 = *(u8**)(g + *(s32*)(g + 0x110) * 8 + 0x118);
    a[0] = *(f32*)(e0 + 0x8);
    a[1] = *(f32*)(e0 + 0xc);
    a[2] = *(f32*)(e0 + 0x10);
    u8* e1 = *(u8**)(g + *(s32*)(g + 0x110) * 8 + 0x11c);
    b[0] = *(f32*)(e1 + 0x8);
    b[1] = *(f32*)(e1 + 0xc);
    b[2] = *(f32*)(e1 + 0x10);
    u8* o = (u8*)World_FindEntityType16();
    if (o != NULL) {
        u8 saved = *(u8*)(o + 0x54);
        f32 off[3];
        *(u8*)(o + 0x54) = 1;
        (*(void (**)(u8*, f32*, f32*, f32))(*(u8**)o + 0xc))(o, a, off, 0.0f);
        b[0] = a[0] + off[0];
        b[1] = a[1] + off[1];
        b[2] = a[2] + off[2];
        *(u8*)(o + 0x54) = saved;
    }
    u8* q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, f32*, f32*))(*(u8**)q + 0x2c))(q, a, b);
    q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, s32))(*(u8**)q + 0xc))(q, 6);
    q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, f32))(*(u8**)q + 0x30))(q, 1.5f);
    *(u8*)(gEventTargetList + 0x10c) = 1;
}

// 0x8013A4A0
// Handles a 64-bit session id (hi, lo): if it is already in the 64-entry id table the alert
// error state decides between a retry prompt and an error event; otherwise the id is processed
// under the busy counter.
void fn_8013A4A0(s32 hi, s32 lo) {
    BOOL found = FALSE;
    u8* e = gNetPlayerData + 0x350;
    s32 i;
    for (i = 0; i < 64; i++, e += 0x20) {
        u32 eh = *(u32*)e;
        u32 el = *(u32*)(e + 4);
        if ((el | eh) != 0 && ((el ^ (u32)lo) | (eh ^ (u32)hi)) == 0) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        if ((AlertGetLastError() + 0x0A100000u == 0x817Au ||
             AlertGetLastError() + 0x76320000u == 0x136Au) &&
            Net_IsUiScreenPushed() == 0) {
            if (*(s32*)(gSaveSystem + 0x10E8) == 0) {
                fn_801F5814(1);
                StatusFlags_Set(0x400);
                EventPost(0x4B, NULL);
                return;
            }
            StatusFlags_Set(0x800);
            gInvitedFriendCodeLo = lo;
            gInvitedFriendCodeHi = hi;
            return;
        }
        EventPost(0x4F, NULL);
        Matchup_StartCleanupTimer();
        return;
    }
    OSLockMutex(gConnectionLock);
    s32 counter = gConnectionNesting;
    gConnectionNesting = counter + 1;
    DWC_CloseAllConnectionsHard(counter);
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting = gConnectionNesting - 1;
}
}

// 0x80140B30
extern "C" void Matchup_StartCleanupTimer(void) { gMatchupCleanupTimer = *(f32*)lbl_805FEFEC; }

// 0x801DB194
extern "C" void* fn_801DB194(u8* a3) {
    u8* p = *(u8**)(a3 + 4);
    if (p == 0) return 0;
    return NodePool_AllocItem(p);
}

// 0x801DFAC0
// Stores a4 at +0x0, a5 at +0x4, +0x8, +0xC and +0x10, and 0 at +0x14.
extern "C" void NetScriptCall_Init(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a5;
    *(s32*)(a3 + 0x8) = a5;
    *(s32*)(a3 + 0xC) = a5;
    *(s32*)(a3 + 0x10) = a5;
    *(s32*)(a3 + 0x14) = 0;
}

extern "C" {
// 0x801DFAE0
// Returns gNetScriptCallMode while the movie player is active and its virtual 0x34 reports ready.
s32 NetScriptCall_GetMode(void) {
    s32 active = 0;
    u8* obj;

    if (gNetActive != 0 && gNetEnabled != 0) {
        obj = (u8*)gNetDriver;
        if (obj != NULL && (*(FnObjS32*)(*(u8**)obj + 0x34))(obj) != 0) {
            active = 1;
        }
    }
    if (active != 0) {
        return gNetScriptCallMode;
    }
    return 0;
}

// 0x801F2EE4
// Network manager reset: allocates the receive buffer and the movie player once, sets up the
// semaphores and clears every queue counter.
void Net_Init(void) {
    u8* net = gEventQueueCodes;
    u8* sema = net + 0x40;
    u8* base = net + 0x20000;

    if (lbl_805FB9F8 == NULL) {
        lbl_805FB9F4 = 0x20000;
        lbl_805FB9F8 = (u8*)MemAllocSmall(0x20000U);
    }
    lbl_805FB9E0[0] = 0;
    if (gNetDriver == NULL) {
        void* player = MemAllocCounted(0xC4);
        if (player != NULL) {
            player = WiiDriver_Construct(player);
        }
        gNetDriver = player;
        (*(VFn*)(*(u8**)player + 0xC))(player);
    }
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(base - 0x1B60, lbl_805F9828, 1);
    gLockDepth = 0;
    fn_801F5E44();
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(net + 0x28, gStrNetErrorManager, 1);
    gEventQueueCount = 0;
    gEventQueueFrontChanged = 0;
    gEventQueueSerial = 0;
    gNetPacketsReceived = 0;
    lbl_805FB984 = 0;
    gNetBytesReceived = 0;
    lbl_805FB98C = 0;
    gNetActive = 1;
    gNetAckCount = 0;
    gNetCurrentPacket = NULL;
    gNetSendSequence = 1;
    gNetExpectedSequence = 1;
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(sema + 0x3C4, gStrCreatedGameTrackerSema, 1);
    *(s32*)(sema + 0x3C0) = 0;
    fn_801F5E4C(sema + 0x3C4, 0);
    // Two groups of three slots (stride 0xA0 inside a 0x1E0 block): clear the in-use bytes and
    // keep the live-slot counter at +0x3C0 from going negative.
    u8* blk = sema;
    for (s32 i = 0; i < 2; i++) {
        if (*(u8*)(blk + 0x94) != 0) {
            *(u8*)(blk + 0x94) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        if (*(u8*)(blk + 0x134) != 0) {
            *(u8*)(blk + 0x134) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        if (*(u8*)(blk + 0x1D4) != 0) {
            *(u8*)(blk + 0x1D4) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        blk += 0x1E0;
    }
    fn_801F5E48(net + 0x40 + 0x3C4, 0);
    u8* peer = net + 0x428;
    *(s32*)(peer + 0xC) = -1;
    *(s32*)(peer + 0x8) = -1;
    *(s32*)(gNetReceiveRing + 0xC) = -1;
    *(s32*)(gNetReceiveRing + 0x8) = -1;
    gNetShutdownRequested = 0;
    if (gNetActive != 0) {
        if (gLockDepth == 0) {
            fn_801F5E4C(base - 0x1B60, 6);
        }
        gNetCurrentTarget = NULL;
        if (gLockDepth == 0) {
            fn_801F5E48(base - 0x1B60, 6);
        }
    }
    lbl_805FB9AC = 0;
    gNetEmptyPacketsSkipped = 0;
    gNetDispatchResumeIndex = 0;
    gEventPostCurrentSize = 0;
    gEventReceiveCurrentSize = 0;
    gEventPostTotalSize = 0;
    gEventReceiveTotalSize = 0;
    gEventPostPeakSize = 0;
    gEventReceivePeakSize = 0;
    lbl_805FB9C8 = 0;
    lbl_805FB9CC = 0;
    u8* ringB = base - 0x1B7C;
    u8* ringA = base - 0x1B98;
    u8* misc = base - 0x1B48;
    *(s32*)ringB = 0;
    *(s32*)(ringB + 0xC) = 0;
    *(s32*)(ringB + 0x8) = 0;
    *(s32*)(ringB + 0x10) = 0;
    *(s32*)ringA = 0;
    *(s32*)(ringA + 0xC) = 0;
    *(s32*)(ringA + 0x8) = 0;
    *(s32*)(ringA + 0x10) = 0;
    gNetThrottled = 0;
    lbl_805FB9DC = 0;
    gNetSendsThisSecond = 0;
    gNetSendSecondStart = (s32)gEventMgrTimeStep;
    *(u8*)misc = 0;
    *(u8*)(misc + 0x80) = 0;
    *(s32*)(misc + 0x98) = 0;
}
}

// Stores its eight arguments into eight consecutive cells.
// 0x801F5270
extern "C" void Net_SetScriptIndices(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    gEventFallbackScriptIndex = a3;
    lbl_805F9804 = a4;
    lbl_805F9808 = a5;
    *(s32*)lbl_805F980C = a6;
    *(s32*)lbl_805F9810 = a7;
    *(s32*)lbl_805F9814 = a8;
    *(s32*)lbl_805F9818 = a9;
    *(s32*)lbl_805F981C = a10;
}

// 0x801F57A4
extern "C" void fn_801F57A4(s32 a3) { lbl_805FB97C = a3; }

// 0x80220A2C
extern "C" s32 fn_80220A2C(void) {
    return 0;
}

extern "C" {
// 0x80220A8C
// Seeds a 624-word Mersenne-twister-style state at p (seed stored at +0x9C4 if nonzero, index 0x270 at +0x9C0).
void RngSeed(u8* p, s32 seed) {
    u32 s;
    s32 i;
    if (seed != 0) *(s32*)(p + 0x9C4) = seed;
    s = *(u32*)(p + 0x9C4);
    for (i = 0; i < 0x270; i++) {
        u32 w = s & 0xFFFF0000u;
        s = s * 0x10DCDu + 1;
        w |= s >> 16;
        *(u32*)(p + i * 4) = w;
        s = s * 0x10DCDu + 1;
    }
    *(s32*)(p + 0x9C0) = 0x270;
    *(u32*)(p + 0x9C4) = s + 1;
}
}

extern "C" {
extern u8 lbl_803C70F0[];  // 0x803C70F0 (3-float record)
}

extern s32 lbl_805FB978;

extern "C" {
// 0x800E6208
void fn_800E6208(void) {
    *(f32*)(lbl_803C70F0 + 0x0) = lbl_805FEA88;
    *(f32*)(lbl_803C70F0 + 0x4) = lbl_805FEA8C;
    *(f32*)(lbl_803C70F0 + 0x8) = lbl_805FEA88;
}
}

// Non-zero when any bit of the mask is set in the flag cell.
// 0x801F56FC
extern "C" u32 StatusFlags_Test(s32 a3) { return (lbl_805FB9DC & (u32)a3) != 0; }

extern "C" {
// 0x801F5714
// Clears bits in the flag word.
void StatusFlags_Clear(u32 mask) {
    lbl_805FB9DC &= ~mask;
}
}

// 0x801F5790
extern "C" void fn_801F5790(void) {}

// 0x801F5794
extern "C" void fn_801F5794(s32 a3) {
    lbl_805FB978 = a3;
    lbl_805FB97C = 0;
}
