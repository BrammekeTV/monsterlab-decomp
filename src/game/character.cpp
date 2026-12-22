#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include "engine/math.h"
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "revolution.h"
#include "engine/rend.h"
#include "game/character.h"
#include "game/node_ref.h"
#include "engine/view.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8   gAiSteerPoints[];     // 0x803C54F0 (16 records of 0x18 bytes)

extern f32  lbl_805FD3F0;       // 0x805FD3F0 (0.0f)

extern f32  lbl_805FD3F4;       // 0x805FD3F4 (100.0f)
}

extern "C++" s32   gZoneResourceSize;  // 0x805FB94C

extern "C" {
void   GameLog(int level, int category, const char* fmt, ...);   // 0x8000B2F0

const char* FormatHashString(u32 hash);                               // 0x801EB708 (hash -> name for logs)

extern u8   gWorldState[];           // 0x803E6D00 (first word: pointer to the world block)
}

typedef void (*VFn_ps)(void*, s32);

typedef void (*VFn_pss)(void*, s32, s32);

extern "C" {
struct ScopedLock { u8 pad[4]; };  // as in props.cpp

void ScopedLockCtor(ScopedLock* l);                             // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                  // 0x801F53B0

s32 fn_8004EA38(u8* arg0, s32 arg1, u8* arg2);                             // 0x8004EA38

void FighterDeleteSlotLink(u8* tbl, s32 a, s32 b);                        // 0x8020E668

s32 Limb_GetParentSlot(s32 i);                                         // 0x8020E7C8

void FighterSetSlot(u8* tbl, s32 a, u8* b);                        // 0x8020E610

void FighterSlotSetLink(u8* tbl, u8* a, void* b, u8* c, void* d);      // 0x8020E650

void* MemAllocCounted(s32 n);                                       // 0x801D40E0

u8* LimbLink_Init(u8* p, s32 a2);                            // 0x80049628

Vec3  QuatGetAxisY(const Quat* q);                                   // 0x801452A8
}

typedef u8* (*VFnP)(u8*);

typedef void (*VFnPP)(u8*, u8*);

extern "C" {
s32 PhysicsBodyListsCollide(u8* a, u32 hashA, u8* b, u32 hashB, u8* outA, u8* outB, s32 c, s32 d, u8 e);  // 0x801B19C4
}

extern "C++" f32 ComputeLobSpeed(const Vec3* from, const Vec3* to, f32 angle, f32 gravity);   // 0x80019FB0 (projectile_math.cpp)

extern "C" {
void Vec3Assign(Vec3* out, const Vec3* v);

void Vec3Copy(Vec3* out, const Vec3* v);

void Vec3NormalizeTo(Vec3* out, const Vec3* v);                       // 0x80055D9C

void Vec3SetUnitZ(Vec3* v);

void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);

void fn_8005263C(f32* q);                                             // 0x8005263C (quat identity)

void fn_800526D0(u8* out);                                            // 0x800526D0 (matrix identity)

u8*  Mtx43_GetTranslation(u8* mtx);                                            // 0x800526D4 (matrix translation)

f32  fn_800549F4(u8* obj);                                            // 0x800549F4

void Mtx34Copy(u8* dst, const u8* src);

void  Mtx34SetTranslation(u8* mtx, const Vec3* v);

void QuatToMtx34(f32* q, u8* mtx);                                    // 0x800553DC (quat to matrix)

u8*  fn_800554D4(u8* mtx);                                            // 0x800554D4

void fn_800554DC(u8* out, const u8* a, const u8* b);                  // 0x800554DC (matrix multiply)

void Mtx43SetIdentity(u8* out);

void Mtx34TransformPoint(f32* out, u8* mtx, const Vec3* v);                   // 0x80055828

s32  fn_80058C00(f32 x);                                              // 0x80058C00

void Mtx3FromAxisAngle(u8* mtx, const Vec3* axis, f32 angle);               // 0x80144624

void Skeleton_BuildBoneMatricesFrom(u8* skel, s32 idx, u8* mtx);                         // 0x80173EB0

void fn_8014474C(u8* src, f32* out);

void fn_801458B0(f32* quat, f32* a, f32* b);

void fn_80145F9C(f32* out, f32* a, f32* b, f32 t);

void* fn_801B50FC(u8* p);                                             // 0x801B50FC (returns the object's transform matrix)

u8*  WaypointRef_Resolve(u8* key);

void* fn_801DA798(void* p);

f64  fn_8033F1F4(f64 x);                                              // 0x8033F1F4 (acos)

f64  fn_8033F1F8(f64 x);                                              // 0x8033F1F8 (asin)

extern f32 gAiIdentityQuat[];          // 0x803C5670 (quat, identity once initialised)

extern u8 lbl_805FB11C;             // 0x805FB11C

s32 TriggerDoAction(void* action, void* a1, void* a2);            // 0x801E0054

void*  EntityHandle_Resolve(void* anim, s32 a);                               // 0x801B7198

extern s32 gInvalidEntityHandle;             // 0x805FB6B8

extern f32 lbl_805FD300;            // 0x805FD300 (0.0)

extern f32 lbl_805FD304;            // 0x805FD304 (1.0)

extern f32 lbl_805FD368;            // 0x805FD368 (0.5)

extern f32 lbl_805FD3D8;            // 0x805FD3D8 (0.01)

void*  ChoiceDestroy(void* c, s32 del);                                                        // 0x8020F394

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void   FighterStatsGetChoice(u8* dst, u8* src);                                                          // 0x80041810 (copy a choice)

s32    LimbPlayActionAnim(void* a, u8* choice, s32 b);                                                // 0x8004F020

void   EntityHandle_Pack(u8* anim, u8* child);                                                   // 0x801B72A0

void   fn_801BBAC0(u8* a3, s32 a4, s32 a5, s32 a6);                                            // 0x801BBAC0

extern u32         gEngineFrameCounter;          // 0x805FB854 (32-bit frame counter)

extern f32         lbl_805FD3DC;          // 8.0f
}

extern "C++" void CharacterStartIdleAction(ScriptCtx* ctx);  // 0x80016204 (C++ linkage in ai_states.cpp)

extern "C++" void* gEventMgr;     // 0x805FB6C8

typedef u8*  (*GetObjFn)(u8*);

typedef void (*ObjIntFn)(u8*, s32);

typedef void (*LockedVFn)(void* obj, s32 a);

extern "C" {
void   LimbStatusInit(u8** field, PartInstance** part);                                         // 0x80214A58

s32 PartGetCurrentHealth(u8*);  // 0x8021EF68

void   PartSetHealth(PartInstance* p, s32 hp);                                                  // 0x8021D8EC

s32    WorldGetPhase(void* world);                                                              // 0x800D83A8

void   WorldSendEvent(void* world, s32 id, int a, int b, int c);                                // 0x800D87EC

u8*    Entity_Game_Construct(u8* p, s32 type, u8* rec, s32 reset);                                                                      // 0x80062C80 (base ctor, returns this)

extern u8          gGame[];                  // 0x803B53A0

extern u8          gEntityDynamicVtable[];           // 0x80359A28 (vtable)

extern u8*         gSaveSystem;             // 0x805FBBE0 (save block pointer)

u32   StringHash(const char* s);                                 // 0x801EB704

s32  CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);      // 0x8004D3F8

void  LimbPlayReactionNamed(void* slot, s32 idx, s32 a, s32 b);            // 0x8004F310

extern const u32 gAnimNameHashes[];       // 0x80387F68 (0x92 animation name hashes)

extern const char* const lbl_80359008[];   // 0x80359008 (null-terminated animation name table)



u8*  ExperimentMachine_Construct(u8* p, s32 a, u8* b, s32 c);   // 0x80052530

void CharacterBase_Reset(u8* p, s32 a, s32 b);          // 0x800526E4

extern u8  gEntityEnemyVtable[];          // 0x80359AE8 (vtable)

extern f32 lbl_805FD3F8;            // 0x805FD3F8 (float constant)

extern f32 lbl_805FD3FC;            // 0x805FD3FC (float constant)

extern f32 lbl_805FD400;            // 0x805FD400 (float constant)

typedef u8* (*GetFn)(u8*);
}

typedef void (*FnVoidObjS32)(void*, s32);

typedef void (*FnVoidObjSlot50)(void*, void*, s32, s32, s32, f32);

extern "C" {
extern f32    lbl_805FD424;

BOOL ZoneRef_IsLoaded(u8* col);                                                                   // 0x801C6634

void ZoneSpheres_FindNearest(u8* out, u8* obj, s32 zone);                                                // 0x801C6724

void ZoneSpheres_MapIndexToZone(u8* out, u8* a, u8* b);                                                     // 0x801C6838
}

static const u32 kHashEventZoneNode = 0x30D6CC94u;

extern "C" {
const char* AnimSetName(s32 id);

s32 LimbNameAnimSetIndex(u8* p);

char* LimbSetPendingAnim(u8* a3, u8* a4, s32 a5);

int SysSprintf(char* buf, const char* fmt, ...);

void ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);

extern const char* const gReactionSlotNames[];

extern const char lbl_80358FD8[];

extern u8 gParticleEffectMgr[];

void Entity_Character_UpdateGroundContact(u8* p);                                                            // 0x800558BC

typedef void (*ObjVFn)(void* obj, s32 arg);         // virtual call taking one int argument

typedef void (*ObjVFn0)(void* obj);                 // virtual call without arguments

typedef void (*ObjVFnD)(void* obj, f32 a);          // virtual call taking a float

void  EntitySyncTransform(void* entity, int a);                       // 0x801B4F4C

void  CharacterSetMoved(u8* c);                                       // 0x800533C8

void  CharacterSetRotated(u8* c);                                     // 0x800533EC

void* PhysicsBodyGet(void* handle);                                   // 0x801B1840

f32   AnimGetLength(void* anim);                                      // 0x8018C07C

f32   AnimGetTime(void* anim);                                        // 0x8018BE78

void  ScalarSet(f32* out, f32 v);                                     // 0x80053250

void  Vec3AddTo(Vec3* v, const Vec3* d);                              // 0x800544FC

void  Vec3SubFrom(Vec3* v, const Vec3* d);                            // 0x8005461C

void  Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);          // 0x80053224

void  Vec3ScaleBy(Vec3* v, const f32* s);                             // 0x80054A3C

void  Vec3Dot(f32* out, const Vec3* a, const Vec3* b);                // 0x800549C0

void  Vec3SetZero(Vec3* out);                                         // 0x800531A8

void  Vec3SetZ(Vec3* v, f32 z);

f32   Vec3LengthSqOf(const Vec3* v);                                  // 0x80054A90

Vec3  Vec3PerpendicularRescaled(const f32* a, const f32* b);                        // 0x80124610

void  Hud_PushConversation(void* hud);                                         // 0x8001B128

void  Hud_PopConversation(u8* hud);                                           // 0x8001B164

void  fn_80052638(void);                                           // 0x80052638

void  CharacterBase_StorePosition(u8* obj);                                           // 0x8005265C

s32   fn_80053258(u8* obj);                                           // 0x80053258

void* fn_80053BF0(u8* p);                                             // 0x80053BF0

void  Vec3Add(Vec3* out, const Vec3* a, const Vec3* b);           // 0x80054484

void   ScalarSub(f32* out, f32* a, f32* b);                          // 0x800544B8

void  ScalarSetOne(f32* out);                                          // 0x800544CC

u32   fn_800544D8(u8* c, s32 bit);                                    // 0x800544D8

void  QuatMultiply(f32* out, f32* a, f32* b);                          // 0x80054530

f64   QuatConjugate(u8* out, u8* src);                                  // 0x800545EC

void  QuatRotateVec3(u8* out, u8* q, u8* v);                             // 0x80054650

void  QuatNormalize(f32* q);                                            // 0x8005484C

void  Vec3MulTo(Vec3* a, const Vec3* b);                            // 0x800549FC

u32   fn_80054A30(u8* c);                                             // 0x80054A30

u32   fn_80054A68(u8* c);                                             // 0x80054A68

u32   Hud_HasCurrentConversation(u8* c);                                             // 0x80054A74

u32    fn_80054A88(u8* c);                                             // 0x80054A88

void  fn_80054AB4(u8* obj, f32* a, f32* b, s32 c, s32 d);             // 0x80054AB4

void  ParticleEffect_SetPosition(u8* obj, const Vec3* v);                            // 0x80054AC0

void  fn_80054B38(u8* flags, s32 mask);                               // 0x80054B38

void  CharacterShowQuestGiverEffect(void* obj, s32 on);                                 // 0x800596F0

void  CharacterHideQuestGiverEffect(void* obj, s32 on);                                 // 0x8005979C

void  CharacterUpdateTargetRange(u8* c);                                             // 0x80059A88

void  CharacterUpdateEffectTimer(u8* c);                                             // 0x80059EB0

void  AnimActor_Update(u8* obj, f32 t);                                    // 0x8018A948

void  Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                         // 0x801B55F4

void  fn_801B6F34(u8* p);                                             // 0x801B6F34

u8*   EffectTable_SpawnByHash(u8* table, s32 key);                                // 0x801C3EA4

void  EffectTrail_Restart(u8* obj);                                           // 0x801C42A8

s32   AttachedEffects_HasEffect(u8* arg0, u32 key);                                 // 0x801ED1F8

s32   SaveGetCurrentQuest(u8* s);                                             // 0x80222994

extern u8 gEffectTable[];           // 0x8047C7AC

void EntityTick(void* e, f32 dt);   // world_update.cpp

BOOL   RayQueryCast(u8* q, void* world, u32 filter, u8* hit, u8* hit2);   // 0x801B203C

void   RayQueryInit(u8* q);                                      // 0x801B11DC

void   RayHitInit(u8* hit);                                      // 0x80055CD8

void   RayQuerySetStart(u8* q, const Vec3* p);                   // 0x80055D64

void   RayQuerySetDir(u8* q, const Vec3* d);                     // 0x80055D80

s32    WorldSweepGroundRay(void* world, f32* p0, f32* p1, u8* hit, s32 a, s32 b);           // 0x80139140

void*  CollisionPrimitive_Delete(u8* q, s32 arg1);                             // 0x801ACCA0
}

static const u32 kHashBAse = 0xF62113D5u;     // "BAse"

// Virtual slots used below (self pointer first).
typedef s32   (*FnVirtQuery)(u8* self);                         // slot 0x4C

extern "C" {
s32   PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);   // 0x80209ABC

u8*   AnimSet_FindActiveRecordByHash(u8* table, u32 hash, s32 key);           // 0x801ABF0C

u8*   AnimSet_FindNextRecordByHash(u8* table, u32 hash, s32 key, u8* prev); // 0x801AC024

u8*    AnimSetGetClip(void* set, s32 index);

s32    UpperBodyAnims_SetClip(u8* clip, s32 a, u8* b, s32 c, u8* obj);  // 0x801AC944

void   UpperBodyAnims_Release(u8* a, s32 b, u8* obj);                 // 0x801AC8A0

void   UpperBodyAnims_ClearAll(u8* a, u8* obj);                        // 0x801AC7F0

void   Entity_HandleEvent(u8* obj, u8* event);                    // 0x801B5D94

void  CharacterBase_Deactivate(u8* p, s32 mode);

void  EffectTable_FreeBeam(u8* tbl, void* handle);

extern u8 lbl_805FB118[];   // pointer slot

void  Impact_PlaySoundAndEffect(s32 action, void* obj, void* other, const f32* pos);          // 0x80121C90

void  LimbRelease(u8* p);                                       // 0x8003DCE0

void  Fighter_Delete(u8* p, s32 del);                              // 0x8020E59C

extern f32 lbl_805FD318;

extern f32 lbl_805FD374;

typedef s32 (*FnStep57548)(u8*, u8*, s32, s32, s32, f32);
}

typedef u8* (*VGetFn)(u8*);

extern "C" {
void  MonsterBuildPreset(u8* m, s32 preset);

void  MonsterSetName(void* monster, const char* name);

void* CharacterBuildFighter(void* c, s32 a, s32 b);               // 0x8004DAF8

extern f32 lbl_805FD25C;            // 0x805FD25C

extern f32 lbl_805FD268;            // 0x805FD268

extern const char gEmptyString[];   // 0x805F8200 (empty string)

extern const char gStrNotFound[];   // 0x80354800 (string)

extern const char gStrNotFoundUpper[];   // 0x8035480C (string)
}

struct StringTable;

extern "C++" StringTable* gStringTable;  // 0x805FB910

extern "C++" void* gStringTable2;        // 0x805FB90C

extern "C" {
void FighterSlotStoreToPart(u8* p);                                                    // 0x8020E950

void   OwnedMonster_Delete(u8* p, s32 del);                                   // 0x8020EB44

void   operator_delete(void* p);                                      // 0x801D426C
}

extern f32 lbl_805FD240;          // float constant

extern "C" {
BOOL  Entity_Detach(void* unused, u8* obj);           // 0x801B50B0

void  fn_8001AFB4(u8* p, s32 a);                                              // 0x8001AFB4

void EffectTable_StopTrail(u8* mgr, u8* obj);                                                      // 0x801C3E94

void SoundVoiceHandle_Release(s32 handle);                                                // 0x8020A398

void Entity_Teardown(u8* p);                                                     // 0x801B4520

void AttachedEffects_Update(u8* a, u8* b);                                              // 0x801EC080

s32 NodeRef_GetHandle(u8* p);                                                      // 0x801ED538

void fn_801ED554(u8* out, u8* color);                                        // 0x801ED554

void GameEntity_Update(u8* obj, f32 dt);                                             // 0x80062D38

u32   RandomU32(void);                                                  // 0x80143460

void* SpawnHelper(void* owner, void* arg);                              // 0x8000C478 (arg is a pointer here, s32 elsewhere)

s32   TextIdFromHash(u32 hash);                                         // 0x80120D34: -1 if unknown

s32   Entity_HasChild(u8* a, u8* b);                                        // 0x8004EDA0

s32   Entity_AttachToBone(u8* obj, u8* target, u32 hash, f32* vec, u8 flag);    // 0x801B5338

void  fn_801ED624(u8* out, u8* src);                                    // 0x801ED624

u32   NodeRef_GetKind(u8* a3);                                              // 0x801ED2FC

s32   World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);   // 0x80138C40

s32   PointNearSegment(u8* a, u8* b, f32* c, f32 radius);                    // 0x801C2B40

s32   Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200

extern u32  gMonsterNameCount;           // 0x805F8708 (number of monster-name strings)
}

extern "C++" void  MonsterGenerateOpponent(void* builder, s32 tmplIndex);   // 0x8021A1D0 (opponent_gen.cpp)

extern "C" {
extern u8 lbl_803C54D4[];

extern u8 gCollisionRefPoints[];

void __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c);  // 0x8032F1E8

extern f32 lbl_803C4BC8[3];   // 0x803C4BC8

extern u8 lbl_803C54E0[];  // 0x803C54E0 (3-float record)

extern f32 lbl_805FD3E8;  // 0x805FD3E8

extern f32 lbl_805FD3EC;  // 0x805FD3EC

s32 rand(void);

void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);                    // 0x801BA2FC

s32   ObjDbReleasePath(void* db, void* path, f32 a, f32 b);             // 0x800D3C60

void  fn_801B1778(void* p, s32 a);                                  // 0x801B1778

extern void* gObjDb;                // 0x805FB180

extern f32 lbl_805FD308;            // -1.0

extern f32 lbl_805FD30C;            // 0.63661975

extern f32 lbl_805FD370;            // 0.001

extern f32 lbl_805FD3C4;            // low angle threshold

extern f32 lbl_805FD3C8;            // high angle threshold

extern f32 lbl_805FD3CC;            // low angle threshold (flag)

extern f32 lbl_805FD3D0;            // high angle threshold (flag)

extern f32 lbl_805FD3D4;            // 1.25

extern f32 lbl_805FD404;     // 0x805FD404 (-1.0f)
}

typedef s32 (*IntVFn)(u8*);

typedef f32* (*PosVFn)(u8*, u8*, u8*);

extern "C" {
u8*  WaypointRef_GetRecord(u8* key);                                                                    // 0x801C6BCC

void ZoneRefList_PickNext(u8* out, u8* rec, u8* color, u8* obj);                                       // 0x801C6C80 (4th arg: object pointer in these callers)

extern f32 lbl_805FD420;        // 0x805FD420 (2/pi)

extern f32 lbl_805FFD28;        // 0x805FFD28 (minimum squared reach)

void   fn_80121EC0(u8* a, u8* b, f32* v);                                                  // 0x80121EC0 (signature from the call site)

extern f32 lbl_805FD378;              // 0x805FD378 (0.0001)

extern f32 lbl_805FD37C;              // 0x805FD37C (-0.0001)

u8*    Character_DeletingDtor(u8* p, s32 del);                              // 0x8020EA44

extern u8   gCompositeCharacterVtable[];           // 0x80359038 (vtable)
}

// Vtable / function-pointer call shapes used below.
typedef u8* (*GetRecFn)(u8* self);

extern void* gCurrentCamera;

extern u8 gSgDrawQueue[];

extern "C" {
void RendClear(int flags, int a, int b, f32 depth);

void Sg_QueueModel(u8* a, u8* b, u8* c, f32 scale);

void SgDrawQueue_Init(u8* p);

void SgDrawQueue_Flush(u8* p);

void SgDrawQueue_Free(u8* p);

s32 fn_801DA780(u8* a3);

u8* fn_801DA788(u8* a3, s32 i);

extern f32 lbl_805FD244;

extern f32 lbl_805FD248;

void Entity_TakeDamage(void* p, void* q, s32 a, s32 b, f32* vec, f32 scale);

extern u32 gWorldLockFlag;                                          // 0x805FB9A4

extern f32 lbl_80359840[];                                        // 0x80359840 (4 floats)

extern f32 lbl_80359850[];                                        // 0x80359850 (4 floats)
}

extern "C++" u8 gFlag805FB948;                                    // 0x805FB948

typedef void (*VCallFn)(void*, s32);

extern "C++" u8* Entity_GetBoneCount(u8* ent);   // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern "C" {
s32  GameEntity_Activate(u8* obj, s32 a);                                  // 0x80062EA8

typedef void (*VFn_pfff)(u8*, f32*, f32*, f32*);

u8*    ObjDbBindNearestNode(u8* db, f32* pos);                                     // 0x800D3AC4

u32    fn_800D5660(u8* a3);                                               // 0x800D5660

s32    fn_800D5680(u8* a3);                                               // 0x800D5680

s32    fn_800D56A0(u8* a3);                                               // 0x800D56A0

s32    fn_800D56C0(u8* a3);                                               // 0x800D56C0

u8*    GameEntity_Delete(u8* p, s32 del);                                       // 0x80062CE0

void CharacterSetLimb(u8*, s32, u8*);  // 0x8004C718

u8* Entity_Dynamic_Delete(u8* arg0, s32 arg1);  // 0x8005CAE8

void AiCharacter_Reset(u8* p, s32 a, s32 b);  // 0x8005D3C4

void PlayCharacterAnimation(Character* c, int a, u32 anim, int loop);  // 0x8004D604

void CharacterBase_Die(u8* arg0);  // 0x8005C480

void CharacterStartReaction(u8*);  // 0x8004E3D0

f32 CharacterSpeedFactor(u8* p);  // 0x800548F4
}

extern "C" u32 fn_80054988(u8* a3, s32 a4);  // 0x80054988

extern "C" {
void CharacterPlayListedSounds(u8* arg0);  // 0x8005A178

u8* CharacterGetGround(u8* arg0);  // 0x8005A520

void CharacterResetGroundState(u8* ch, s32 mode, s32 force);  // 0x8005BAD4

void Entity_Dynamic_Update(u8* arg0, f32 farg0, s32 arg1);  // 0x8005CB40

void CharacterTurnToTargetQuat(u8* arg0, f32 farg0);  // 0x8005B0B8

void AiCharacterTrackWaypointNode(u8* p);  // 0x8005E1B8

void AiCharacterInsertGoal(u8* arg0, u8* arg1);  // 0x8005FD4C

s32 AiGoal_PickRandomWaypoint(u8* arg0, u8* arg1);  // 0x8005E514

s32 AiGoal_PickWaypointTarget(u8* arg0, u8* arg1);  // 0x8005E694

s32 AiGoal_SteerToPoint(u8* arg0, u8* arg1);  // 0x8005E96C

s32 AiGoal_FollowWaypoints(u8* arg0, u8* arg1);  // 0x8005EED4

void* AiCharacterFindNearestTarget(u8* p);  // 0x80060A28
}

// 256-bit mask stored as four 64-bit values (high word first), highest 64 bits first.
static void MaskSet(u8* m, u32 bit) {
    u32 base;
    u32 off;
    if (bit < 0x40) { base = 0; off = 0x18; }
    else if (bit < 0x80) { base = 0x40; off = 0x10; }
    else if (bit < 0xC0) { base = 0x80; off = 0x8; }
    else { base = 0xC0; off = 0x0; }
    u64 v = (u64)1 << (bit - base);
    *(u32*)(m + off + 4) |= (u32)v;
    *(u32*)(m + off) |= (u32)(v >> 32);
}

static BOOL MaskTest(u8* m, u32 bit) {
    u32 base;
    u32 off;
    if (bit < 0x40) { base = 0; off = 0x18; }
    else if (bit < 0x80) { base = 0x40; off = 0x10; }
    else if (bit < 0xC0) { base = 0x80; off = 0x8; }
    else { base = 0xC0; off = 0x0; }
    u64 v = ((u64) * (u32*)(m + off) << 32) | *(u32*)(m + off + 4);
    return (BOOL)((v >> (bit - base)) & 1);
}

// Zeroes a 0x6C-byte contact record (the callee fills it in).
static void HitInit(u8* h) {
    for (s32 i = 0; i < 16; i++) *(f32*)(h + i * 4) = 0.0f;
    *(s32*)(h + 0x50) = 0;
    *(s32*)(h + 0x54) = 7;
    *(s32*)(h + 0x58) = 0;
    *(s32*)(h + 0x5C) = 0;
    *(s32*)(h + 0x60) = 0;
    *(s32*)(h + 0x64) = 0;
    *(u8**)(h + 0x68) = NULL;
}

// Copies one 0x20-byte slot, field by field, in the original's order.
static void SlotCopy(u8* d, const u8* s) {
    *(u32*)(d + 0x00) = *(const u32*)(s + 0x00);
    *(u32*)(d + 0x04) = *(const u32*)(s + 0x04);
    *(u8*)(d + 0x08) = *(const u8*)(s + 0x08);
    *(u8*)(d + 0x09) = *(const u8*)(s + 0x09);
    *(u16*)(d + 0x0A) = *(const u16*)(s + 0x0A);
    *(u16*)(d + 0x0E) = *(const u16*)(s + 0x0E);
    *(u8*)(d + 0x0D) = *(const u8*)(s + 0x0D);
    *(u8*)(d + 0x0C) = *(const u8*)(s + 0x0C);
    *(u32*)(d + 0x10) = *(const u32*)(s + 0x10);
    *(u32*)(d + 0x14) = *(const u32*)(s + 0x14);
    *(u32*)(d + 0x18) = *(const u32*)(s + 0x18);
    *(f32*)(d + 0x1C) = *(const f32*)(s + 0x1C);
}

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtPos(f32 x) {
    return x > 0.0f ? sqrtf(x) : 0.0f;  // original: frsqrte with two Newton steps
}

extern "C" {
static inline BOOL PartAlive(const PartInstance* p) { return p != NULL && PartGetCurrentHealth((u8*)p) > 0; }

// Resets one 0x20-byte colour-entry slot (+8 = 0xFF, rest of the colour block zeroed).
static inline void ResetColorSlot(u8* e) {
    *(u8*)(e + 0x8)  = 0xff;
    *(u8*)(e + 0x9)  = 0;
    *(u16*)(e + 0xa) = 0;
    *(u16*)(e + 0xe) = 0xffff;
    *(u8*)(e + 0xd)  = 0;
    *(u8*)(e + 0xc)  = 0;
}

// Resets one 4-byte colour slot (0xFF, 0, 0).
static inline void ResetColor4(u8* e) {
    *(u8*)(e + 0x0)  = 0xff;
    *(u8*)(e + 0x1)  = 0;
    *(u16*)(e + 0x2) = 0;
}

// Inserts a prototype entry into the 4-slot priority list at +0xB04 (sorted by the float at +0x1C),
// unless an entry with the same key (word 0) is already present with a priority >= val.
static void InsertEntry(u8* p, u32 key, f32 val) {
    u8 e[0x20];
    memset(e, 0, 0x20);
    *(u8*)(e + 0x8)  = 0xff;
    *(u8*)(e + 0x9)  = 0;
    *(u16*)(e + 0xa) = 0;
    *(u16*)(e + 0xe) = 0xffff;
    *(u8*)(e + 0xd)  = 0;
    *(u8*)(e + 0xc)  = 0;
    *(u32*)(e + 0x0) = key;
    *(f32*)(e + 0x1c) = val;
    u8* slot = p;
    for (int i = 0; i < 4; i++, slot += 0x20) {
        if (*(f32*)(slot + 0xb20) < val) {
            // shift lower-priority entries down one slot
            for (int j = 2; j >= i; j--) memcpy(p + 0xb04 + (j + 1) * 0x20, p + 0xb04 + j * 0x20, 0x20);
            memcpy(p + 0xb04 + i * 0x20, e, 0x20);
            break;
        } else if (*(u32*)(slot + 0xb04) == key) {
            break;
        }
    }
}

// Finds the first free (or matching) 8-byte slot in the table at +0xBE0 and claims it with a 0x32 value.
static void ClaimSlot(u8* p, u32 key) {
    u8* s = p;
    for (int i = 0; i < 8; i++, s += 8) {
        u32 v = *(u32*)(s + 0xbe0);
        if (v == 0 || v == key) {
            *(u32*)(p + i * 8 + 0xbe0) = key;
            *(u8*)(p + i * 8 + 0xbe4) = 0x32;
            break;
        }
    }
}

// Sets / clears bits in the flag word at +0x20 of the node (+4) of a character part.
static void PartSetFlags(u8* part, u32 mask) {
    u8* node = *(u8**)(part + 4);
    *(u32*)(node + 0x20) = *(u32*)(node + 0x20) | mask;
}

static void PartClearFlags(u8* part, u32 mask) {
    u8* node = *(u8**)(part + 4);
    *(u32*)(node + 0x20) = *(u32*)(node + 0x20) & ~mask;
}
}

// v scaled to unit length; a zero vector stays zero.
static void NormalizeInPlace3(f32* v) {
    f32 l2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (l2 == 0.0f) {
        v[0] = v[1] = v[2] = 0.0f;
        return;
    }
    f32 inv = 1.0f / sqrtf(l2);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

// Shared by CharacterBase_TrackGround: lets go of the platform the character stands on (runs the platform's
// leave actions) and resets the ground-contact fields.
static void ReleaseGround(u8* a) {
    s32 key = *(s32*)(a + 0x7B0);
    u8* plat = (u8*)EntityHandle_Resolve(&key, 0);
    if (plat != NULL) {
        if (*(void**)(plat + 0x8C) == NULL) {
            *(s32*)(a + 0x790) = 1;
            *(u32*)(a + 0x838) |= 0x02000000;
        }
        u8* h = *(u8**)(plat + 0x9C);
        if (h != NULL && ((*(u32*)(h + 0xA4) >> 27) & 0xF)) TriggerDoAction(h + 0xA4, a, plat);
        if ((*(u32*)(plat + 0x74) >> 27) & 0xF) TriggerDoAction(plat + 0x74, a, plat);
    }
    *(u8**)(a + 0x7B4) = NULL;
    *(s32*)(a + 0x7B0) = gInvalidEntityHandle;
    *(f32*)(a + 0x7B8) = 0.0f;
    *(f32*)(a + 0x7BC) = 0.0f;
    *(f32*)(a + 0x7C0) = 0.0f;
    *(f32*)(a + 0x7C4) = 0.0f;
    *(f32*)(a + 0x7C8) = 0.0f;
    *(f32*)(a + 0x7CC) = 0.0f;
    *(f32*)(a + 0x7D0) = 1.0f;
}

extern "C" {
// Inserts a 0x20-byte entry into the 4-slot priority list at p+0xB04, ordered by the f32 at
// entry+0x1C (higher first); a lower-priority tail entry is pushed down, a duplicate id is ignored.
static void HudListInsert(u8* p, const u8* e) {
    u32 id = *(u32*)e;
    f32 prio = *(f32*)(e + 0x1c);
    for (s32 i = 0; i < 4; i++) {
        u8* cur = p + 0xB04 + i * 0x20;
        if (*(f32*)(cur + 0x1c) < prio) {
            for (s32 k = 2; k >= i; k--) memcpy(p + 0xB04 + (k + 1) * 0x20, p + 0xB04 + k * 0x20, 0x20);
            memcpy(p + 0xB04 + i * 0x20, e, 0x20);
            return;
        }
        if (id == *(u32*)cur) return;
    }
}

// Calls the "is disabled/ignored" virtual (+0x4C) of an entity.
static s32 EntityVirt4C(u8* o) { return (*(s32 (**)(u8*))(*(u8**)o + 0x4c))(o); }

// Looks up the 8-slot {id, flag} table at p+0xBE0 for the entity's id (+0x9C -> +8); 0 if absent.
static u8 EntityTableFlag(u8* p, u8* o) {
    u32 id = 0;
    u8* sub = *(u8**)(o + 0x9c);
    if (sub != NULL) id = *(u32*)(sub + 8);
    for (s32 i = 0; i < 8; i++) {
        if (id == *(u32*)(p + 0xBE0 + i * 8)) return *(u8*)(p + 0xBE4 + i * 8);
    }
    return 0;
}
}

// A 4-byte waypoint key: u8, u8, u16 (copied as a unit).
static void Key4(u8* dst, const u8* src) {
    memcpy(dst, src, 4);
}

// The key at arg1+8 (the chosen waypoint) is reachable from the key at arg0+0xBA0 (the current
// one): either they match in the first two bytes or ZoneSpheres_MapIndexToZone yields a valid link.
static BOOL KeyReachable(u8* arg0, u8* arg1) {
    u8 cur[4];
    u8 dst[4];
    u8 link[4];
    u8 b0 = *(u8*)(arg1 + 0x8);
    u8 b1 = *(u8*)(arg1 + 0x9);
    if (b0 == *(u8*)(arg0 + 0xBA0) && b1 == *(u8*)(arg0 + 0xBA1)) {
        return 1;
    }
    Key4(dst, arg1 + 0x8);
    Key4(cur, arg0 + 0xBA0);
    ZoneSpheres_MapIndexToZone(link, cur, dst);
    return ZoneRef_IsLoaded(link);
}

// The script passes object addresses as integers (Win32 build: pointers are 32-bit).
static inline u8* Obj(u32 a) { return (u8*)(uintptr_t)a; }

extern "C" {
// 0x800163E0
// Resets the Vec3 global at 0x803C4BC8 to (0, 1, 0).
void fn_800163E0(void) {
    lbl_803C4BC8[0] = 0.0f;
    lbl_803C4BC8[1] = 1.0f;
    lbl_803C4BC8[2] = 0.0f;
}

// 0x8004B754
// Deleting destructor: restores the vtables, clears the 5 slot entries, frees the object at +0xC4C,
// runs the embedded destructors and frees the record if del > 0. Returns p.
u8* Character_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u8**)arg0 = gCompositeCharacterVtable;
        *(u8**)(arg0 + 0xC48) = gCompositeCharacterVtable + 0xDC;
        for (s32 i = 0; i < 5; i++) CharacterSetLimb(arg0, i, NULL);
        u8* obj = *(u8**)(arg0 + 0xC4C);
        if (obj != NULL) {
            Fighter_Delete(obj, 1);
            *(void**)(arg0 + 0xC4C) = NULL;
        }
        Character_DeletingDtor(arg0 + 0xC48, 0);
        OwnedMonster_Delete(arg0 + 0x898, -1);
        Entity_Dynamic_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x8004B87C
// Per-tick update of an entity: sets a flag on its sub-object when the state word matches, runs the
// virtual check at slot 0xF0 (re-initialising through CharacterBuildFighter when it fails), clears the timer fields.
void Character_Reset(u8* arg0, s32 arg1, s32 arg2) {
    if ((u32)(*(u32*)(arg0 + 0x2C) + 0x569D0000u) == 0x8202u) {
        u8* temp4 = *(u8**)(arg0 + 0x4);
        *(s32*)(temp4 + 0x20) = *(s32*)(temp4 + 0x20) | 0x40000000;
    }
    if (*(u8*)(arg0 + 0xC84) != 0 && (*(s32 (**)(u8*))(*(u8**)arg0 + 0xF0))(arg0) == 0) {
        CharacterBuildFighter(arg0, 0, 0);
    }
    *(u8*)(arg0 + 0xC80) = 0;
    *(f32*)(arg0 + 0xC88) = lbl_805FD240;
    *(u8*)(arg0 + 0xC81) = 0;
    AiCharacter_Reset(arg0, arg1, arg2);
}

// 0x8004B938
// For each of the 5 fighters (+0xC50 table) and each other fighter j, registers a zero-vector
// relation between their parts via Entity_AttachToBone unless Entity_HasChild reports one already exists.
void Character_AttachLimbs(u8* p) {
    f32 zero = 0.0f;
    for (s32 i = 0; i < 5; i++) {
        u8* fi = *(u8**)(p + 0xc50 + i * 4);
        if (fi == NULL) continue;
        u8* q = (u8*)(*(u8*(**)(u8*))(*(u8**)fi + 0xcc))(fi);
        u8* partA = *(u8**)(q + 0x20);
        if (partA != NULL) partA -= 0x264;
        for (s32 j = 0; j < 5; j++) {
            if (j == i) continue;
            u8* fj = *(u8**)(q + 0xc + j * 4);
            if (fj == NULL) continue;
            u8* partB = *(u8**)(*(u8**)(fj + 4) + 0x20);
            if (partB != NULL) partB -= 0x264;
            if (Entity_HasChild(partA, partB) == 0) {
                f32 v[3];
                v[2] = zero;
                v[1] = zero;
                v[0] = zero;
                const char* name = (*(const char*(**)(u8*, s32))(*(u8**)fj + 0xc))(fj, j);
                Entity_AttachToBone(partA, partB, StringHash(name), v, 0);
            }
        }
    }
}

// 0x8004BA50
// For each of the five slots at +0xC50, walks its list (vtable slot 0xCC) and calls Entity_Detach for every
// other slot's entry, passing the entry's owner object (offset 0x20 of its +0x4 block, rebased by -0x264).
void Character_DetachLimbs(u8* arg0) {
    for (s32 i = 0; i < 5; i++) {
        u8* obj = *(u8**)(arg0 + 0xC50 + i * 4);
        if (obj != NULL) {
            u8* list = (*(u8* (**)(u8*))(*(u8**)obj + 0xCC))(obj);
            for (s32 j = 0; j < 5; j++) {
                if (j != i) {
                    u8* node = *(u8**)(list + 0xC + j * 4);
                    if (node != NULL) {
                        u8* owner = *(u8**)(*(u8**)(node + 0x4) + 0x20);
                        if (owner != NULL) {
                            owner -= 0x264;
                        }
                        Entity_Detach(obj, owner);
                    }
                }
            }
        }
    }
}

// 0x8004BB64
// Scene pass: clears the screen, then for each of five slots (arg0+0xC50 + 4k) pushes the
// slot's attached records through Sg_QueueModel, and finally resets the static record.
void Entity_CompositeCharacter_DrawToTarget(u8* arg0) {
    s32 vecA[3] = {0, 0, 0};
    f32 vecB[3] = {lbl_805FD240, lbl_805FD240, lbl_805FD248};

    RendClear(4, 0, 0, lbl_805FD244);
    SgDrawQueue_Init(gSgDrawQueue);
    for (s32 k = 4; k >= 0; k--) {
        u8* r28 = *(u8**)(arg0 + 4 * k + 0xC50);
        if (r28 == NULL) continue;

        u8* rec = (*(GetRecFn*)(*(u8**)r28 + 0xC))(r28);
        s32 count = fn_801DA780(rec);
        rec = (*(GetRecFn*)(*(u8**)r28 + 0xC))(r28);
        *(s32*)(rec + 8) |= 2;

        for (s32 i = 0; i < count; i++) {
            u8* cam = (u8*)gCurrentCamera;
            u8* e = fn_801DA788((*(GetRecFn*)(*(u8**)r28 + 0xC))(r28), i);
            f32 f9 = *(f32*)(e + 0x14);
            f32 f8 = *(f32*)(e + 0x18);
            f32 f7 = *(f32*)(e + 0x1C);
            f32 f6 = *(f32*)(e + 0x20);
            f32 f5 = *(f32*)(cam + 0xD0);
            f32 f4 = *(f32*)(cam + 0xD4);
            f32 f3 = *(f32*)(cam + 0xD8);
            f32 dot = (f7 * f3) + ((f9 * f5) + (f8 * f4));
            f32 scale = (*(f32*)(cam + 0xDC) - dot) + f6;
            u8* e2 = fn_801DA788((*(GetRecFn*)(*(u8**)r28 + 0xC))(r28), i);
            Sg_QueueModel(e2, (u8*)vecA, (u8*)vecB, scale);
        }

        rec = (*(GetRecFn*)(*(u8**)r28 + 0xC))(r28);
        *(s32*)(rec + 8) &= ~2;
    }
    SgDrawQueue_Flush(gSgDrawQueue);
    SgDrawQueue_Free(gSgDrawQueue);
}

// 0x8004BE38
// Per-frame update of a multi-part character (parts at +0xC50..+0xC60; only when the node flag
// 0x200000 is set): ticks the timer at +0xC88, shows/hides the parts, runs the update virtuals,
// mirrors the node transform onto the active part, and eases the walk/run speed at +0x9F4 towards
// the pad-driven target, starting the "idlereg" / "explore1" animations when it reaches 0 / leaves 0.
void Character_Update(u8* c, s32 team, f32 dt) {
    typedef u8* (*GetFn)(void*);
    typedef u8** (*GetTableFn)(void*);
    typedef void (*BodyUpdateFn)(void*, f32);
    typedef void (*TickFn)(void*, s32, f32);

    if (!(*(u32*)(*(u8**)(c + 4) + 0x20) & 0x200000)) return;

    f32 timer = *(f32*)(c + 0xC88);
    if (timer > 0.0f) {
        timer = timer - dt;
        *(f32*)(c + 0xC88) = timer;
        if (!(timer >= 0.0f)) *(f32*)(c + 0xC88) = 0.0f;
    }
    {
        u8* node = *(u8**)(c + 4);
        *(u32*)(node + 0x20) = *(u32*)(node + 0x20) | 0x4000;
    }
    if ((*(GetFn*)(*(u8**)c + 0xC))(c) != NULL) {
        u8* p = (*(GetFn*)(*(u8**)c + 0xC))(c);
        *(u32*)(p + 8) = *(u32*)(p + 8) & ~2u;
    }

    if (*(u8*)(c + 0xC83) != 0) {
        u32 bit = (*(u32*)(*(u8**)(c + 4) + 0x20) >> 1) & 1;
        for (s32 i = 0; i < 5; i++) {
            u8* part = *(u8**)(c + 0xC50 + i * 4);
            if (part == NULL) continue;
            if (bit != 0) {
                if ((*(GetFn*)(*(u8**)part + 0xC))(part) != NULL) {
                    u8* p = (*(GetFn*)(*(u8**)part + 0xC))(part);
                    *(u32*)(p + 8) = *(u32*)(p + 8) | 2;
                }
                PartSetFlags(part, 2);
            } else {
                if ((*(GetFn*)(*(u8**)part + 0xC))(part) != NULL) {
                    u8* p = (*(GetFn*)(*(u8**)part + 0xC))(part);
                    *(u32*)(p + 8) = *(u32*)(p + 8) & ~2u;
                }
                PartClearFlags(part, 2);
            }
        }
    }

    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(c + 0xC50 + i * 4);
        if (part != NULL) PartSetFlags(part, 1);
    }

    // Base body update, vtable slot 0xF8 (Thunk_AiCharacter_Update / Thunk_CharacterBase_Update, tail calls into AiCharacter_Update /
    // CharacterBase_Update): the PowerPC passes (this, r4 = team, f1 = dt) and the targets read only this and f1.
    // Arguments are positional here, so the call is made with the targets' (this, dt) signature;
    // with (this, team, dt) they got dt = 0: no turning towards the walk direction, no animation step.
    (void)team;
    (*(BodyUpdateFn*)(*(u8**)c + 0xF8))(c, dt);

    // Active part: slot 1 if present, else slot 4.
    s32 idx = 4;
    if (*(u8**)(c + 0xC54) != NULL) idx = 1;

    // `busy`: the entry idx of the table returned by virtual +0xF0 has a nonzero field behind
    // two +0x28 hops.
    s32 busy = 0;
    if ((*(GetTableFn*)(*(u8**)c + 0xF0))(c) != NULL) {
        u8** tbl = (*(GetTableFn*)(*(u8**)c + 0xF0))(c);
        if (tbl[idx] != NULL) {
            tbl = (*(GetTableFn*)(*(u8**)c + 0xF0))(c);
            if (tbl[idx] + 0x28 != NULL) {
                tbl = (*(GetTableFn*)(*(u8**)c + 0xF0))(c);
                busy = *(s32*)(*(u8**)(tbl[idx] + 0x28) + 0x28) != 0;
            }
        }
    }

    u8* active = *(u8**)(c + 0xC50 + idx * 4);
    if (active != NULL && busy == 0) {
        // Copy the node position (3 floats) and orientation (4 floats) onto the active part.
        u8* src = *(u8**)(c + 4);
        u8* dst = *(u8**)(active + 4);
        *(f32*)(dst + 0x0) = *(f32*)(src + 0x0);
        *(f32*)(dst + 0x4) = *(f32*)(src + 0x4);
        *(f32*)(dst + 0x8) = *(f32*)(src + 0x8);
        PartSetFlags(active, 0x8000);
        PartSetFlags(active, 0x10000000);
        PartSetFlags(active, 0x4000);
        PartSetFlags(active, 0x10000000);
        src = *(u8**)(c + 4);
        active = *(u8**)(c + 0xC50 + idx * 4);
        dst = *(u8**)(active + 4);
        *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
        *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
        *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
        *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
        PartSetFlags(active, 0x8000);
        PartSetFlags(active, 0x10000000);
        PartSetFlags(active, 0x4000);
        PartSetFlags(active, 0x10000000);
    }

    // Tick every part whose virtual +0xCC result has a zero field at +8, then sync it.
    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(c + 0xC50 + i * 4);
        if (part == NULL) continue;
        u8* st = (*(GetFn*)(*(u8**)part + 0xCC))(part);
        if (*(s32*)(st + 8) != 0) continue;
        f32 step = dt;
        if (*(u8*)(c + 0xC82) == 0) step = 0.0f;
        part = *(u8**)(c + 0xC50 + i * 4);
        EntityTick(part, step);
        EntitySyncTransform(*(u8**)(c + 0xC50 + i * 4), 0);
    }

    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(c + 0xC50 + i * 4);
        if (part != NULL) PartSetFlags(part, 0x8000);
    }
    if (*(u8**)(c + 0xC50 + idx * 4) != NULL) EntitySyncTransform(*(u8**)(c + 0xC50 + idx * 4), 0);
    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(c + 0xC50 + i * 4);
        if (part != NULL) PartClearFlags(part, 1);
    }

    // Speed target from the pad-driven object at +0xC64 / +0xC68.
    f32 speed = 0.0f;
    u8* pad = *(u8**)(c + 0xC64);
    if (pad != NULL && *(u8*)(c + 0xC81) != 0) {
        speed = *(f32*)(c + 0x9F4);
        s32 phase = *(s32*)(**(u8***)(c + 0xA4) + 0x2C);
        bool done = false;
        if (phase == 0) {
            if (*(u8*)(pad + 0x90) != 0) {
                f32 v = *(f32*)(pad + 0x94);
                if (v > 0.0f) *(f32*)(pad + 0x8) = v;
            }
            if (*(u8*)(pad + 0x90) != 0) {
                *(s32*)(**(u8***)(c + 0xA4) + 0x2C) = 1;
                done = true;
            }
        }
        if (!done && *(s32*)(**(u8***)(c + 0xA4) + 0x2C) == 1) {
            u8* pad2 = *(u8**)(c + 0xC68);
            if (*(u8*)(pad2 + 0x90) != 0) {
                f32 v = *(f32*)(pad2 + 0x94);
                if (v > 0.0f) *(f32*)(pad2 + 0x8) = v;
            }
            if (*(u8*)(pad2 + 0x90) != 0) {
                speed = speed + 4.5f;
                *(s32*)(**(u8***)(c + 0xA4) + 0x2C) = 0;
                *(f32*)(c + 0x9E4) = *(f32*)(c + 0x9E4) + 0.5f;
            }
        }
    }

    if (*(u8*)(c + 0xC81) == 0) return;

    speed = speed - 5.2f * dt;
    if (speed < 0.0f) speed = 0.0f;
    else if (speed > 11.0f) speed = 11.0f;

    f32 oldSpeed = *(f32*)(c + 0x9F4);
    if (oldSpeed > 0.0f && speed == 0.0f) {
        PlayCharacterAnimation((Character*)c, 1, 0xE3712F44u, 1);   // "idlereg"
    } else if (*(f32*)(c + 0x9F4) == 0.0f && speed > 0.0f) {
        PlayCharacterAnimation((Character*)c, 1, 0xF5770040u, 1);   // "explore1"
    }

    if (speed > 0.0f) {
        f32 rate = speed / 6.0f;
        for (s32 i = 0; i < 5; i++) {
            u8* part = *(u8**)(c + 0xC50 + i * 4);
            if (part == NULL) continue;
            u8* anim = (*(GetFn*)(*(u8**)part + 0x10))(part);
            *(f32*)(anim + 0xB0) = rate;
        }
    }
    *(f32*)(c + 0x9F4) = speed;
    PathSetSpeed(*(PathFollower**)(c + 0xA00), speed);
}

// 0x8004C718
// Re-targets slot idx of the character controller table to the object in arg2: tears
// down the old one, rebinds the five linked slots and re-registers the pairs.
void CharacterSetLimb(u8* arg0, s32 arg1, u8* arg2) {
    u8 flags[5];
    flags[0] = 0;
    flags[1] = 0;
    u8* var_r29 = NULL;
    flags[2] = 0;
    flags[3] = 0;
    flags[4] = 0;
    u8* tbl = *(u8**)(arg0 + 0xC4C);
    if (tbl != NULL) var_r29 = *(u8**)(tbl + arg1 * 4);
    s32 var_r28 = -1;
    s32 cf = *(s32*)(*(u8**)(arg0 + 4) + 0x20);
    if ((cf & 1) || (cf & 2)) {
        Character_DetachLimbs(arg0);
        u8* slot = arg0 + arg1 * 4;
        u8* old = *(u8**)(slot + 0xC50);
        if (old != NULL) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VFn_ps*)(*(u8**)old + 0x18))(old, 0);
            ScopedLockDtor(&lock, -1);
            fn_8004EA38(*(u8**)(slot + 0xC50), 1, NULL);  // r5 leftover in asm
        }
    }
    u8* newObj;
    if (arg2 != NULL) {
        newObj = *(u8**)(arg2 + 0x20);
        if (newObj != NULL) newObj -= 0x264;
    } else {
        newObj = NULL;
    }
    s32 off = arg1 * 4;
    u8* slotp = arg0 + off;
    *(u8**)(slotp + 0xC50) = newObj;
    if (var_r29 != NULL) {
        u8* p8 = *(u8**)(var_r29 + 8);
        if (p8 != NULL) {
            var_r28 = *(s32*)(*(u8**)(p8 + 4) + 4);
            FighterDeleteSlotLink(*(u8**)(arg0 + 0xC4C), var_r28, arg1);
        }
        for (s32 i = 0; i < 5; i++) {
            if (*(s32*)(var_r29 + 0xC) != 0) {
                flags[i] = 1;
                FighterDeleteSlotLink(*(u8**)(arg0 + 0xC4C), arg1, i);
            }
            var_r29 += 4;
        }
    } else {
        for (s32 i = 0; i < 5; i++) {
            if (arg1 == Limb_GetParentSlot(i)) flags[i] = 1;
        }
    }
    FighterSetSlot(*(u8**)(arg0 + 0xC4C), arg1, arg2);
    if (var_r28 == -1) var_r28 = Limb_GetParentSlot(arg1);
    if (var_r28 != -1) {
        u8* t = *(u8**)(arg0 + 0xC4C);
        u8* a = *(u8**)(t + var_r28 * 4);
        u8* b = *(u8**)(t + off);
        if (a != NULL && b != NULL) {
            void* m = MemAllocCounted(8);
            void* v27 = m;
            if (m != NULL) v27 = LimbLink_Init((u8*)m, (s32)(intptr_t)a);  // lint:ok 32-bit slot
            void* m2 = MemAllocCounted(8);
            void* v5 = m2;
            if (m2 != NULL) v5 = LimbLink_Init((u8*)m2, (s32)(intptr_t)b);  // lint:ok 32-bit slot
            FighterSlotSetLink(*(u8**)(arg0 + 0xC4C), a, v5, b, v27);
        }
    }
    s32 wi = 0;
    for (s32 i = 0; i < 5; i++) {
        if (flags[i] != 0) {
            u8* t = *(u8**)(arg0 + 0xC4C);
            u8* a = *(u8**)(t + off);
            u8* b = *(u8**)(t + wi);
            if (a != NULL && b != NULL) {
                void* m = MemAllocCounted(8);
                void* v27 = m;
                if (m != NULL) v27 = LimbLink_Init((u8*)m, (s32)(intptr_t)a);  // lint:ok 32-bit slot
                void* m2 = MemAllocCounted(8);
                void* v5 = m2;
                if (m2 != NULL) v5 = LimbLink_Init((u8*)m2, (s32)(intptr_t)b);  // lint:ok 32-bit slot
                FighterSlotSetLink(*(u8**)(arg0 + 0xC4C), a, v5, b, v27);
            }
        }
        wi += 4;
    }
    u8* cur = *(u8**)(slotp + 0xC50);
    if (cur != NULL) {
        s32 cf2 = *(s32*)(*(u8**)(arg0 + 4) + 0x20);
        if ((cf2 & 1) || (cf2 & 2)) {
            if (!(*(s32*)(*(u8**)(cur + 4) + 0x20) & 0x200000) && !(*(s32*)(cur + 0xB8) & 1)) {
                (*(VFn_pss*)(*(u8**)cur + 0x30))(cur, 0, 0);
            }
            u8* o2 = *(u8**)(slotp + 0xC50);
            ScopedLock lock2;
            ScopedLockCtor(&lock2);
            (*(VFn_ps*)(*(u8**)o2 + 0x14))(o2, 1);
            ScopedLockDtor(&lock2, -1);
        }
        u8* st = *(u8**)(*(u8**)(slotp + 0xC50) + 4);
        *(u32*)(st + 0x20) = *(u32*)(st + 0x20) & ~1u;
    }
    s32 cf3 = *(s32*)(*(u8**)(arg0 + 4) + 0x20);
    if ((cf3 & 1) || (cf3 & 2)) Character_AttachLimbs(arg0);
}

// 0x8004D1A0
// Releases the five sub-objects at +0xC50..+0xC60, the one at +0xC4C, clears the flag at +0xC84,
// then calls CharacterBase_Die on the object.
void Character_ReleaseLimbs(u8* p) {
    for (s32 i = 0; i < 5; i++) {
        u8* sub = *(u8**)(p + 0xC50 + i * 4);
        if (sub != NULL) {
            CharacterSetLimb(p, i, NULL);
            LimbRelease(sub);
        }
    }
    u8* obj = *(u8**)(p + 0xC4C);
    if (obj != NULL) {
        Fighter_Delete(obj, 1);
        *(void**)(p + 0xC4C) = NULL;
    }
    *(u8*)(p + 0xC84) = 0;
    CharacterBase_Die(p);
}

// 0x8004D2C8
void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3) {
    u8* tbl = *(u8**)(arg0 + 0xC4C);
    void* r = arg0;
    if (tbl == NULL) {
        return r;
    }
    u8* ent = ((u8**)tbl)[arg2];
    r = ent;
    if (ent == NULL) {
        return r;
    }
    u8* base = *(u8**)(ent + 0x20);
    if (base != NULL) {
        base -= 0x264;
    }
    const char* name = AnimSetName(LimbNameAnimSetIndex(base + 0x108));
    char buf[64];
    SysSprintf(buf, lbl_80358FD8, gReactionSlotNames[arg2], name, arg1);

    u8* slot = arg0;
    s32 k = 0;
    do {
        r = *(void**)(slot + 0xC50);
        if (r != NULL) {
            r = LimbSetPendingAnim((u8*)r, (u8*)buf, arg3);
        }
        k++;
        slot += 4;
    } while (k < 5);
    return r;
}

// 0x8004D520
// Starts an attack: runs LimbPlayActionAnim for each of the 5 slots at +0xC50 (result 0 if any fails),
// then starts the reaction. Returns 1 if all succeeded.
s32 CharacterStartAttack(u8* ch, s32 arg) {
    u8 choice[12];
    FighterStatsGetChoice(choice, *(u8**)(ch + 0xC4C) + 0x20);
    s32 ok = 1;
    for (s32 i = 0; i < 5; i++) {
        void* slot = *(void**)(ch + 0xC50 + i * 4);
        if (slot != NULL && LimbPlayActionAnim(slot, choice, arg) == 0) ok = 0;
    }
    CharacterStartReaction(ch);
    ChoiceDestroy(choice, -1);
    return ok;
}

// 0x8004D604
// Script callback: plays the animation whose name hash is `anim` on the fighter. A hash found in
// the table gAnimNameHashes (0x92 entries) is started on each of the five limb slots at +0xC50 that
// are set (LimbPlayReactionNamed gets the table index) and then the reaction is started; otherwise the
// string table lbl_80359008 is searched by StringHash and the match is played via CharacterPlayLimbAnim.
void PlayCharacterAnimation(Character* c, int a, u32 anim, int loop) {
    u8* ch = (u8*)c;
    for (s32 idx = 0; idx < 0x92; idx++) {
        if (anim == gAnimNameHashes[idx]) {
            for (s32 i = 0; i < 5; i++) {
                void* slot = *(void**)(ch + 0xC50 + i * 4);
                if (slot != NULL) LimbPlayReactionNamed(slot, idx, a, loop);
            }
            CharacterStartReaction(ch);
            return;
        }
    }
    for (s32 i = 0; lbl_80359008[i] != NULL; i++) {
        if (anim == StringHash(lbl_80359008[i])) {
            CharacterPlayLimbAnim(ch, lbl_80359008[i], a, loop);
            return;
        }
    }
}

// 0x8004D7E0
// Spawns a random opponent: sets the speed constant (6.0 or 3.5 depending on spec flag 0x4000),
// generates the monster, then names it from STRING_MONSTER_NAME%03d (random 1..N, N = gMonsterNameCount).
void* CharacterSetRandomMonster(u8* mon, s32 tmplIndex, s32 a2) {
    if (!(*(u32*)(*(u8**)(mon + 4) + 0x1c) & 0x4000)) *(f32*)(mon + 0x9f4) = lbl_805FD25C;
    else *(f32*)(mon + 0x9f4) = lbl_805FD268;
    MonsterGenerateOpponent(mon + 0x898, tmplIndex);
    *(u8*)(mon + 0xc84) = 1;
    char buf[0x100];
    memset(buf, 0, 0x100);
    u32 r = RandomU32();
    SysSprintf(buf, "STRING_MONSTER_NAME%03d", (s32)(r % (u32)gMonsterNameCount) + 1);
    s32 id = TextIdFromHash(StringHash(buf));
    const char* name;
    if (id == -1) {
        name = "Not found";
    } else if ((id & 0x80000000) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** strs = *(const char***)t;
        if (strs != NULL && ((u32)id & 0x7FFFFFFFu) < *(u32*)(t + 0xc)) name = strs[(u32)id & 0x7FFFFFFFu];
        else name = "";
    } else {
        const char** strs = *(const char***)gStringTable;
        if (strs != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xc)) {
            name = strs[(u32)id];
        } else {
            name = "";
            if (id == -1) name = "NOT FOUND";
        }
    }
    if (name != NULL) MonsterSetName(mon + 0x898, name);
    if (*(u32*)(*(u8**)(mon + 4) + 0x20) & 0x200000) return CharacterBuildFighter(mon, 0, a2);
    return NULL;
}

// 0x8004D968
// Sets up a monster from a preset index: attack timer (one of two constants depending on flag
// 0x4000 of the class record), builds the preset into the monster at +0x898, sets the display
// name from the preset's name hash (row +4), and for flag 0x200000 returns CharacterBuildFighter(obj, 0, arg2).
void* CharacterSetPresetMonster(u8* obj, s32 preset, s32 arg2) {
    if (!(*(u32*)(*(u8**)(obj + 0x4) + 0x1C) & 0x4000)) {
        *(f32*)(obj + 0x9F4) = lbl_805FD25C;
    } else {
        *(f32*)(obj + 0x9F4) = lbl_805FD268;
    }
    MonsterBuildPreset(obj + 0x898, preset);
    *(u8*)(obj + 0xC84) = 1;
    u8* spec = *(u8**)(gGameDb->data + 0x9180) + preset * 0x48;
    s32 id = TextIdFromHash(*(u32*)(spec + 0x4));
    const char* name;
    if (id == -1) {
        name = gStrNotFound;
    } else if (((u32)id & 0x80000000u) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)t;
        u32 idx = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && idx < *(u32*)(t + 0xC)) name = arr[idx];
        else name = gEmptyString;
    } else {
        u8* t = (u8*)gStringTable;
        const char** arr = *(const char***)t;
        if (arr != NULL && (u32)id < *(u32*)(t + 0xC)) {
            name = arr[(u32)id];
        } else {
            name = gEmptyString;
            if (id == -1) name = gStrNotFoundUpper;   // unreachable: id == -1 handled above
        }
    }
    if (name != NULL) MonsterSetName(obj + 0x898, name);
    if (*(u32*)(*(u8**)(obj + 0x4) + 0x20) & 0x200000) return CharacterBuildFighter(obj, 0, arg2);
    return NULL;
}

// 0x8004DDEC
// For each of the five part slots at +0xC4C that is set: runs FighterSlotStoreToPart on it and sets the matching
// part at +0x89C + 4*i to the part's current health.
void CharacterStorePartHealth(u8* p) {
    if (*(u8**)(p + 0xC4C) != NULL) {
        s32 i;
        for (i = 0; i < 5; i++) {
            u8* el = *(u8**)(*(u8**)(p + 0xC4C) + i * 4);
            if (el != NULL) {
                FighterSlotStoreToPart(el);
                PartSetHealth((PartInstance*)*(u8**)(p + 0x89C + i * 4),
                              PartGetCurrentHealth((u8*)((const PartInstance*)*(u8**)el)));
            }
        }
    }
}

// 0x8004DE74
// Applies damage to the five limb parts of a monster: clamps health at 0 (calling slot 0x18 of
// the limb's effect object under a lock when a limb other than 1 or 4 dies), then, if it is the
// player's monster, sends the damage event and ends the fight when all limbs are gone.
void CharacterDamageAllParts(void* mon, s32 kind) {
    u8* m = (u8*)mon;
    if (*(s32*)(m + 0xC4C) == 0) return;
    for (s32 i = 0; i < 5; i++) {
        u8* elem = *(u8**)(*(u8**)(m + 0xC4C) + i * 4);
        if (elem == NULL) continue;
        PartInstance* part = *(PartInstance**)(m + 0x89C + i * 4);
        s32 hp = PartGetCurrentHealth((u8*)part) - kind;
        if (hp <= 0) {
            hp = 0;
            if (i != 4 && i != 1) {
                u8* fx = *(u8**)(m + 0xC50 + i * 4);
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(LockedVFn*)(*(u8**)fx + 0x18))(fx, 0);
                ScopedLockDtor(&lock, -1);
            }
        }
        PartSetHealth(*(PartInstance**)(m + 0x89C + i * 4), hp);
        PartInstance* np = *(PartInstance**)(m + 0x89C + i * 4);
        *(PartInstance**)elem = np;
        if (np != NULL) LimbStatusInit((u8**)(elem + 0x28), (PartInstance**)elem);
    }
    if (m == *(u8**)(gGame + 0xD614)) {
        if (kind > 0) WorldSendEvent(gGame + 0xD5F0, 0x520CC75C, 0, 0, 0);
        BOOL allDead = FALSE;
        if (!PartAlive(*(PartInstance**)(m + 0x8AC)) ||
            (!PartAlive(*(PartInstance**)(m + 0x89C)) && !PartAlive(*(PartInstance**)(m + 0x8A4)) &&
             !PartAlive(*(PartInstance**)(m + 0x8A8)) && !PartAlive(*(PartInstance**)(m + 0x8A0)))) {
            allDead = TRUE;
        }
        if (allDead && WorldGetPhase(gGame + 0xD5F0) == 2) {
            GameFlowSignal(0x8A9EB7D1, 0, 0);
            *(s32*)(gSaveSystem + 0x104) = 9;
        }
    }
}
}

// 0x8004E2E4
// True when the word at 0x89C of the entry a4 of the table at a3 is not zero.
extern "C" u32 CharacterHasPart(s32 a3, s32 a4) {
    u32 value = *(u32*)((u8*)(uintptr_t)(u32)a3 + ((u32)a4 << 2) + 0x89C);
    return value != 0;
}

extern "C" {
// 0x8004E3D0
// Scales the reaction animations of a character: finds the longest animation among the five
// slots (or the one the current choice names) and sets the speed ratio of each slot against it.
void CharacterStartReaction(u8* arg0) {
    if ((*(VGetFn*)(*(u8**)arg0 + 0xF0))(arg0) == NULL) return;
    if ((*(VGetFn*)(*(u8**)arg0 + 0xF0))(arg0) + 0x20 == NULL) return;

    u8 choice[12];
    FighterStatsGetChoice(choice, (*(VGetFn*)(*(u8**)arg0 + 0xF0))(arg0) + 0x20);
    s32 limb = *(s32*)(choice + 8);
    ChoiceDestroy(choice, -1);

    f32 longest;
    if (limb == -1) {
        longest = 0.0f;
        for (s32 i = 0; i < 5; i++) {
            u8* slot = *(u8**)(arg0 + 0xC50 + i * 4);
            if (slot == NULL) continue;
            u8* anim = (*(VGetFn*)(*(u8**)slot + 0x10))(slot);
            if (anim != NULL && longest < AnimGetLength(anim)) {
                limb = i;
                longest = AnimGetLength(anim);
            }
        }
    }
    if (limb == -1) return;

    u8* chosen = *(u8**)(arg0 + 0xC50 + limb * 4);
    if (chosen == NULL) return;
    u8* chosenAnim = (*(VGetFn*)(*(u8**)chosen + 0x10))(chosen);
    f32 base = 0.0f;
    if (chosenAnim != NULL) base = AnimGetLength(chosenAnim);

    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(arg0 + 0xC50 + i * 4);
        if (slot == NULL) continue;
        u8* anim = (*(VGetFn*)(*(u8**)slot + 0x10))(slot);
        if (anim == NULL) continue;
        *(f32*)(*(u8**)(arg0 + 0xA0) + 0xB0) = AnimGetLength(anim) / base;
    }
}
}

// 0x800531BC
extern "C" void fn_800531BC(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x838);
    if (a4 != 0) {
        flags |= 0x02000000;
    } else {
        flags &= ~0x02000000u;
    }
    *(u32*)(a3 + 0x838) = flags;
}

// 0x800531E4
extern "C" void QuatCopy(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x80053208
extern "C" void QuatSetIdentity(u8* dst) {
    f32 v = lbl_805FD300;
    f32 w = lbl_805FD304;
    *(f32*)(dst + 0x8) = v;
    *(f32*)(dst + 0x4) = v;
    *(f32*)dst = v;
    *(f32*)(dst + 0xC) = w;
}

extern "C" {
// 0x800532A0
// Adds flags to the character; flag 2 is also mirrored into the object returned by vtable slot 0xC.
void CharacterSetFlags(u8* ch, u32 flags) {
    if (flags & 2) {
        if ((*(GetObjFn*)(*(u8**)ch + 0xC))(ch) != NULL) {
            u8* o = (*(GetObjFn*)(*(u8**)ch + 0xC))(ch);
            *(u32*)(o + 0x8) |= 2;
        }
    }
    u8* info = *(u8**)(ch + 0x4);
    *(u32*)(info + 0x20) |= flags;
}
}

// 0x8005334C
extern "C" f32 fn_8005334C(u8* a3) {
    return *(f32*)(a3 + 0x28);
}

// 0x800533A4
extern "C" u32 fn_800533A4(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (u32)sub + 0xC;
}

// 0x80053410
extern "C" u8* fn_80053410(u8* a3) {
    return a3 + 0x8C;
}

extern "C" {
// 0x80053418
// Binds the nearest free slot of the object database to the object (once) and caches its fields.
void CharacterBindNearestNode(u8* arg0) {
    if (gObjDb != NULL && *(s32*)(arg0 + 0xA00) == 0 && *(u8*)(arg0 + 0x6B8) != 0) {
        u8* slot = ObjDbBindNearestNode((u8*)gObjDb, *(f32**)(arg0 + 0x4));
        *(u8**)(arg0 + 0xA00) = slot;
        if (slot != NULL) {
            *(s32*)(arg0 + 0x87C) = fn_800D56C0(slot);
            *(u32*)(arg0 + 0x884) = fn_800D5660(*(u8**)(arg0 + 0xA00));
            *(s32*)(arg0 + 0x890) = fn_800D5680(*(u8**)(arg0 + 0xA00));
            *(s32*)(arg0 + 0x880) = fn_800D56A0(*(u8**)(arg0 + 0xA00));
            *(s32*)(arg0 + 0x88C) = 0;
            *(s32*)(arg0 + 0x888) = 0;
            *(u8*)(arg0 + 0x894) = 1;
            *(u8*)(arg0 + 0x895) = 0;
        }
    }
}
}

// 0x8005353C
extern "C" void CharacterSetMoveInNIS(u8* a3, s32 a4) {
    if (*(s32*)(a3 + 0xA00) != 0) {
        *(u8*)(a3 + 0x895) = (u8)a4;
    }
}

// 0x80053550
extern "C" void fn_80053550(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA00) = a4;
}

extern "C" {
// 0x80053558
void CharacterBase_Release(u8* arg0) {
    u8* list = *(u8**)(arg0 + 0x9C);
    u8* p = arg0;
    s32 i = 0;
    while (i < *(s32*)(list + 0x114)) {
        if (*(s32*)(p + 0x81C) != 0) {
            EffectTable_StopTrail(gEffectTable, *(u8**)(p + 0x81C));
            *(s32*)(p + 0x81C) = 0;
        }
        p += 4;
        i += 1;
    }
    fn_8001AFB4(arg0 + 0x170, 0);
    s32 h = *(s32*)(arg0 + 0x830);
    if (h != -1) {
        SoundVoiceHandle_Release(h);
        *(s32*)(arg0 + 0x830) = -1;
    }
    Entity_Teardown(arg0);
}

// 0x800535F8
// Registers an object in the 32-slot active-character list at gGame+0x140 (once), spawns its
// def effect + sound at its position when arg1 == 0, and fires the def's and the object's
// trigger actions if set.
void CharacterBase_Activate(u8* arg0, s32 arg1) {
    char buf[0x100];
    f32 pos[4];

    GameEntity_Activate(arg0, arg1);

    u8 cnt = gGame[0x13C];
    u8 i;
    bool found = false;
    for (i = 0; i < cnt; i++) {
        if (*(u8**)(gGame + 0x140 + i * 4) == arg0) { found = true; break; }
    }
    if (!found) {
        for (i = 0; i < cnt; i++) {
            if (*(u8**)(gGame + 0x140 + i * 4) == NULL) {
                *(u8**)(gGame + 0x140 + i * 4) = arg0;
                found = true;
                break;
            }
        }
        if (!found) {
            if (cnt < 0x20) {
                u8 n = gGame[0x13C];
                *(u8**)(gGame + 0x140 + n * 4) = arg0;
                gGame[0x13C] = (u8)(n + 1);
            } else {
                // trailing varargs (count, float) are stale registers
                SysSprintf(buf, "Holy toledo, we have more than %d active characters in this buffer.", 0x20);
            }
        }
    }

    if (arg1 == 0) {
        u8* def = *(u8**)(arg0 + 0x9C);
        if (def != NULL) {
            u32 fx = *(u32*)(def + 0x1E0);
            if (fx != 0) {
                u8* p = *(u8**)(arg0 + 0x4);
                pos[0] = *(f32*)(p + 0x0);
                pos[1] = *(f32*)(p + 0x4);
                pos[2] = *(f32*)(p + 0x8);
                pos[3] = 0.0f;
                SpawnEffectAt(gParticleEffectMgr, fx, pos, NULL);
                PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x9C) + 0x1F0)), 0, (u8*)(*(u8**)(arg0 + 0x4)), 0);
            }
        }
    }

    u8* def2 = *(u8**)(arg0 + 0x9C);
    if (def2 != NULL && ((*(u32*)(def2 + 0x80) >> 27) & 0xF) != 0) {
        TriggerDoAction(def2 + 0x80, arg0, NULL);
    }
    if (((*(u32*)(arg0 + 0x50) >> 27) & 0xF) != 0) {
        TriggerDoAction(arg0 + 0x50, arg0, NULL);
    }
}

// 0x8005379C
// Fires the action triggers for slot arg1 (if arg1 != -1): the list at +0x9C and the inline
// list at +0x34, each when its 4-bit field at bits 1..4 is set.
void CharacterFireSlotTriggers(u8* arg0, s32 arg1, void* arg2) {
    if (arg1 != -1) {
        u8* list = *(u8**)(arg0 + 0x9C);
        if (list != NULL) {
            u8* entry = list + (arg1 * 4);
            if (((u32)*(s32*)(entry + 0x64) >> 0x1BU) & 0xF) {
                TriggerDoAction(entry + 0x64, arg0, arg2);
            }
        }
        u8* inl = arg0 + (arg1 * 4);
        if (((u32)*(s32*)(inl + 0x34) >> 0x1BU) & 0xF) {
            TriggerDoAction(inl + 0x34, arg0, arg2);
        }
    }
}
}

// 0x80053ACC
extern "C" u32 Entity_TestFlags(u8* a3, s32 a4) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (*(u32*)(sub + 0x20) & (u32)a4) != 0;
}

// 0x80053AE8
extern "C" void fn_80053AE8(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x0) |= (u32)a4;
}

extern "C" {
// 0x80053AF8
// Applies one script state change: op = bits 20..26 of arg1[0]. Op 0x7C plays clip arg1[1] (or
// the -1 / -2 special entries) on the owner's set at +0x9C; ops 0x75..0x76 copy the vector at
// owner+4 into owner+0x74C. Always finishes with Entity_HandleEvent.
void CharacterBase_ApplyStateChange(u8* arg0, u8* arg1) {
    s32 op = (s32)(((u32)*(s32*)arg1 >> 20) & 0x7F);
    if (op == 0x7C) {
        u8* set = *(u8**)(*(u8**)(arg0 + 0x9C) + 0x48);
        if (set != NULL) {
            s32 idx = *(s32*)(arg1 + 0x4);
            if (idx >= 0) {
                u8* clip = AnimSetGetClip(set, idx);
                UpperBodyAnims_SetClip(clip, *(s32*)(arg1 + 0x8), *(u8**)(arg0 + 0xA0), -1, arg0);
            } else if (idx == -1) {
                UpperBodyAnims_Release(*(u8**)(arg0 + 0xA0), *(s32*)(arg1 + 0x8), arg0);
            } else if (idx == -2) {
                UpperBodyAnims_ClearAll(*(u8**)(arg0 + 0xA0), arg0);
            }
        }
    } else if (op >= 0x75 && op < 0x77) {
        u8* src = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x74C) = *(f32*)(src + 0x0);
        *(f32*)(arg0 + 0x750) = *(f32*)(src + 0x4);
        *(f32*)(arg0 + 0x754) = *(f32*)(src + 0x8);
    }
    Entity_HandleEvent(arg0, arg1);
}

// 0x80053C2C
// Per-frame update of a character body (only while its base flag bit 1 is set): follows the
// ground it stands on (carries position / orientation along with the moving ground), builds the
// movement vector at +0x810 from the animation root motion, runs the move/collision virtuals,
// spawns the dust-trail effects when moving fast, and advances the queued-action counter.
void CharacterBase_Update(u8* c, f32 dt) {
    typedef u8* (*GetFn)(void*);

    if (*(s32*)(c + 0x9FC) != 0) {
        s32 flag = 0;
        if (AttachedEffects_HasEffect(c + 0x94, 0x9AD02496u) != 0) flag = 1;
        if (SaveGetCurrentQuest(gSaveSystem) != -1 && flag != 0) {
            CharacterHideQuestGiverEffect(c, 1);
        } else if (SaveGetCurrentQuest(gSaveSystem) == -1 && flag == 0) {
            CharacterShowQuestGiverEffect(c, 0);
        }
    }

    if (Entity_TestFlags(c, 1) == 0) return;

    if (Entity_TestFlags(c, 0x04000000) == 0) {
        // Smooth the node's velocity (+0x770) from its displacement since the last frame (+0x74C).
        f32 ten[1], tenth[1], one[1], nine[1];
        Vec3 delta, scaled, sum, vel;
        u8* node = *(u8**)(c + 4);
        ScalarSet(ten, 10.0f);
        ScalarSet(tenth, 0.1f);
        Vec3Sub(&delta, (Vec3*)node, (Vec3*)(c + 0x74C));
        ScalarSetOne(one);
        ScalarSub(nine, ten, one);
        Vec3MulScalar(&scaled, (Vec3*)(c + 0x770), nine);
        Vec3Add(&sum, &scaled, &delta);
        Vec3MulScalar(&vel, &sum, tenth);
        Vec3Copy((Vec3*)(c + 0x770), &vel);
        Vec3Copy((Vec3*)(c + 0x74C), (Vec3*)*(u8**)(c + 4));

        u8* ground = CharacterGetGround(c);
        if (ground != NULL && fn_800544D8(ground, 6) != 0) {
            if (!(*(s32*)(ground + 0x15C) & 0x10000)) fn_801B6F34(CharacterGetGround(c));
            u8* anchor = *(u8**)(c + 0x7B4);
            if (anchor != NULL) {
                // Carry the character along with the moving ground.
                Vec3 move;
                f32 invRot[4], rot[4], newRot[4];
                Vec3 newPos;
                Vec3Sub(&move, (Vec3*)(anchor + 0x14), (Vec3*)(c + 0x7B8));
                Vec3Copy((Vec3*)(c + 0x7B8), (Vec3*)(*(u8**)(c + 0x7B4) + 0x14));
                Vec3AddTo(*(Vec3**)(c + 4), &move);
                void* body = PhysicsBodyGet(*(void**)fn_80053410(c));
                if (body != NULL) Vec3AddTo((Vec3*)((u8*)body + 0x14), &move);
                QuatConjugate((u8*)invRot, c + 0x7C4);
                // fn_800533A4(ground) = ground node orientation (node + 0xC), fn_800526DC = node
                QuatMultiply(rot, (f32*)(*(u8**)(ground + 4) + 0xC), invRot);
                Vec3SubFrom(*(Vec3**)(c + 4), (Vec3*)*(u8**)(ground + 4));
                QuatRotateVec3((u8*)&newPos, (u8*)rot, *(u8**)(c + 4));
                Vec3Copy(*(Vec3**)(c + 4), &newPos);
                Vec3AddTo(*(Vec3**)(c + 4), (Vec3*)*(u8**)(ground + 4));
                QuatMultiply(newRot, (f32*)(*(u8**)(c + 4) + 0xC), rot);
                QuatCopy(*(u8**)(c + 4) + 0xC, (u8*)newRot);
                QuatNormalize((f32*)(*(u8**)(c + 4) + 0xC));
                QuatCopy(c + 0x7C4, *(u8**)(ground + 4) + 0xC);
                CharacterSetMoved(c);
                CharacterSetRotated(c);
            }
        }
    }

    // Time step scaled by the animation speed factors.
    f32 step = dt * (*(f32*)(*(u8**)(c + 0x9C) + 0xB8) * CharacterSpeedFactor(c));
    if (fn_80053258(c) == 0) {
        f32 hold = *(f32*)(c + 0x16C);
        if (hold > 0.0f) {
            *(f32*)(c + 0x16C) = hold - step;
            step = 0.0f;
        }
    }
    *(f32*)(c + 0x24) = step;
    u8* def = *(u8**)(c + 0x9C);
    AnimActor_Update(*(u8**)(c + 0xA0), step);

    if (Entity_TestFlags(c, 0x04000000) == 0) {
        // Build the root-motion movement vector at +0x810.
        Vec3 v, zero1, zero2;
        v = *(Vec3*)(*(u8**)(c + 0xA0) + 0xC0);
        if (fn_80054988(c + 0x838, 0x10000) != 0) {
            Vec3SetZero(&zero1);
            Vec3Copy(&v, &zero1);
        } else {
            Vec3SetZ(&v, 0.0f);
        }
        Vec3SetZero(&zero2);
        Vec3Copy((Vec3*)(c + 0x810), &zero2);
        if (fn_80054988(c + 0x838, 4) != 0) {
            Vec3 axisA, axisB, proj, side, sum;
            f32 dot[1], sideScale[1];
            Vec3SetUnitZ(&axisA);
            Vec3Dot(dot, &v, &axisA);
            Vec3SetUnitZ(&axisB);
            Vec3MulScalar(&proj, &axisB, dot);
            Vec3Copy(&v, &proj);
            ScalarSet(sideScale, fn_800549F4(c));
            Vec3MulScalar(&side, (Vec3*)(c + 0x63C), sideScale);
            Vec3Add(&sum, &v, &side);
            Vec3Copy(&v, &sum);
        }
        Vec3Copy((Vec3*)(c + 0x810), &v);
        Vec3 rotated;
        QuatRotateVec3((u8*)&rotated, *(u8**)(c + 4) + 0xC, c + 0x810);
        Vec3Copy((Vec3*)(c + 0x810), &rotated);
        Vec3MulTo((Vec3*)(c + 0x810), (const Vec3*)(c + 8));
        if (fn_80054A30(c) != 0) {
            Vec3 adj = Vec3PerpendicularRescaled((const f32*)(c + 0x7A4), (const f32*)(c + 0x810));
            Vec3Copy((Vec3*)(c + 0x810), &adj);
        }
        f32 scale[1];
        ScalarSet(scale, *(f32*)(c + 0x698));
        Vec3ScaleBy((Vec3*)(c + 0x810), scale);
        (*(ObjVFn0*)(*(u8**)c + 0xC4))(c);
        CharacterUpdateTargetRange(c);
        CharacterPlayListedSounds(c);
        CharacterUpdateEffectTimer(c);
        if (Entity_TestFlags(c, 1) != 0) {
            if (fn_80054A68(c) != 0) {
                CharacterResetGroundState(c, *(s32*)(c + 0x790), 0);
                fn_800531BC(c, 0);
            }
            (*(ObjVFnD*)(*(u8**)c + 0xCC))(c, step);
        }
    }

    if (Hud_HasCurrentConversation(c + 0x170) != 0) {
        Hud_PushConversation(c + 0x170);
    } else if (fn_80054A88(c + 0x170) != 0) {
        Hud_PopConversation(c + 0x170);
    }
    Entity_Dynamic_Update(c, step, 0);

    // Squared speed this frame (per second); fast movement or flag 0x10 spawns the trail effects.
    Vec3 moved;
    Vec3Sub(&moved, (Vec3*)*(u8**)(c + 4), (Vec3*)(c + 0x74C));
    f32 speedSq = 0.0f;
    if (step != 0.0f) speedSq = Vec3LengthSqOf(&moved) / (step * step);

    if (speedSq > 169.0f || Entity_TestFlags(c, 0x10) != 0) {
        u8 mtx[0x30];
        Vec3 p0, p1;
        fn_800526D0(mtx);
        fn_80052638();
        fn_80052638();
        s32 n = *(s32*)(def + 0x114);
        for (s32 i = 0; i < n; i++) {
            u8** slot = (u8**)(c + 0x81C + i * 4);
            if (*slot == NULL) {
                if (Entity_TestFlags(c, 0x10) != 0) {
                    if ((u32)(intptr_t)fn_80053BF0(**(u8***)(c + 0xA4)) == 0xF9032909u ||
                        (u32)(intptr_t)fn_80053BF0(**(u8***)(c + 0xA4)) == 0xF9561854u) {
                        s32 key = *(s32*)(c + 0x82C);
                        if (key != 0) {
                            *slot = EffectTable_SpawnByHash(gEffectTable, key);
                        } else {
                            *slot = EffectTable_SpawnByHash(gEffectTable, *(s32*)(def + i * 0x14 + 0xD4));
                        }
                    }
                } else if (speedSq > 169.0f) {
                    *slot = EffectTable_SpawnByHash(gEffectTable, (s32)0x9AE3C66Cu);
                }
                if (*slot != NULL) EffectTrail_Restart(*slot);
            }
        }
        for (s32 i = 0; i < *(s32*)(def + 0x114); i++) {
            u8* fx = *(u8**)(c + 0x81C + i * 4);
            if (fx != NULL) {
                Entity_GetBoneMatrix(c, mtx, *(s32*)(def + i * 0x14 + 0xC8));
                Vec3Copy(&p0, (Vec3*)Mtx43_GetTranslation(mtx));
                Entity_GetBoneMatrix(c, mtx, *(s32*)(def + i * 0x14 + 0xD0));
                Vec3Copy(&p1, (Vec3*)Mtx43_GetTranslation(mtx));
                fn_80054AB4(fx, (f32*)&p0, (f32*)&p1, 0, 0);
            }
        }
    }

    f32 cool = *(f32*)(c + 0x834) - step;
    *(f32*)(c + 0x834) = cool;
    if (!(cool >= 0.0f)) *(f32*)(c + 0x834) = 0.0f;

    // Queued actions: when the current animation reaches its end, run the next queued one.
    f32 len = AnimGetLength((*(GetFn*)(*(u8**)c + 0x10))(c));
    f32 frac = AnimGetTime((*(GetFn*)(*(u8**)c + 0x10))(c)) / len;
    s32 queued = *(s32*)(c + 0x5E8);
    if (queued > 0 && frac >= 1.0f) {
        s32 qi = *(s32*)(c + 0x5F0);
        *(s32*)(c + 0x5E8) = queued - 1;
        (*(ObjVFn*)(*(u8**)c + 0x80))(c, *(s32*)(c + qi * 4 + 0x5A8));
        s32 next = *(s32*)(c + 0x5F0) + 1;
        *(s32*)(c + 0x5F0) = next;
        if (next >= 0x10) *(s32*)(c + 0x5F0) = 0;
    }

    CharacterBase_StorePosition(c);
    if (*(u8**)(c + 0x15C) != NULL) {
        Vec3 off;
        Vec3Add(&off, (const Vec3*)*(u8**)(c + 4), (const Vec3*)(c + 0x160));
        ParticleEffect_SetPosition(*(u8**)(c + 0x15C), &off);
    }
    fn_80054B38(c + 0x838, 0x10);
}

// 0x800548F4
// Speed factor from the state in bits 12..15 of the flags at +0x748: 0.8 for 1, 0.9 for 3,
// else 1.0 (always 1.0 when the mode at +0x78C is 1).
f32 CharacterSpeedFactor(u8* p) {
    if (*(s32*)(p + 0x78C) == 1) return 1.0f;
    switch ((*(u32*)(p + 0x748) >> 12) & 0xF) {
    case 1: return 0.8f;
    case 3: return 0.9f;
    default: return 1.0f;
    }
}
}

// 0x80054988
extern "C" u32 fn_80054988(u8* a3, s32 a4) {
    return (*(u32*)(a3 + 0x0) & (u32)a4) != 0;
}

extern "C" {
// 0x80055E38
// Collides two bodies ("attack" shape of a against "BAse" shape of b); on a hit, optionally flips
// b's contact normal, marks the hit bit on a's collision record, and otherwise notifies both
// bodies of the contact through their vtable slots 0x64 / 0x68.
void CharacterAttackCollide(u8* a, u8* b, s32 flip) {
    u8 hitA[0x70];
    u8 hitB[0x70];
    HitInit(hitA);
    HitInit(hitB);
    if (PhysicsBodyListsCollide(*(u8**)(a + 0x8C), 0xB738EABDu, *(u8**)(b + 0x8C), 0xF62113D5u, hitA, hitB, 0, 0, 0 /* leftover stack arg */) == 0) return;

    if (flip != 0) {
        u8* obj = *(u8**)(hitB + 0x68);
        if (obj != NULL && *(s32*)(obj + 0xC) == 0) {
            *(f32*)(hitB + 0x0C) = -*(f32*)(hitB + 0x0C);
            *(f32*)(hitB + 0x10) = -*(f32*)(hitB + 0x10);
            *(f32*)(hitB + 0x14) = -*(f32*)(hitB + 0x14);
        }
    }

    if ((*(u32*)(*(u8**)(b + 0x4) + 0x1C) & 0x10) != 0) {
        u8* recB = (*(VFnP*)(*(u8**)b + 0xB8))(b);
        if (recB != NULL) {
            u8 bit = *(u8*)(recB + 0x40);
            if ((*(u32*)(*(u8**)(a + 0x4) + 0x1C) & 2) != 0) {
                u8* recA = (*(VFnP*)(*(u8**)a + 0xB8))(a);
                if (recA != NULL) {
                    MaskSet(recA, bit);
                    if (MaskTest(recA + 0x20, bit)) return;
                }
            }
        }
    }
    (*(VFnPP*)(*(u8**)a + 0x64))(a, hitA);
    (*(VFnPP*)(*(u8**)b + 0x68))(b, hitB);
}
}

// 0x80056208
extern "C" s32 fn_80056208(void) {
    return 0;
}

// 0x800567FC
extern "C" void fn_800567FC(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x3C) = v0;
    *(f32*)(dst + 0x40) = v1;
    *(f32*)(dst + 0x44) = v2;
}

// 0x80056818
extern "C" void fn_80056818(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x48) = v0;
    *(f32*)(dst + 0x4C) = v1;
    *(f32*)(dst + 0x50) = v2;
}

extern "C" {
// 0x80056864
// Character velocity/orientation step. Clamps the velocity (max speed 50, fall speed -20), turns
// the character's rotation towards its ground normal while standing, integrates the velocity
// (plus acceleration), pulls it back towards its anchor point, moves the position and flags the
// collision state as moved when the step is not tiny.
void CharacterBase_Integrate(u8* arg0, f32 farg0) {
    f32* vel = (f32*)(arg0 + 0x844);
    f32 speedSq = vel[2] * vel[2] + (vel[0] * vel[0] + vel[1] * vel[1]);
    if (speedSq > 2500.0f) {
        NormalizeInPlace3(vel);
        vel[0] = vel[0] * 50.0f;
        vel[1] = vel[1] * 50.0f;
        vel[2] = vel[2] * 50.0f;
    }
    if (vel[2] < -20.0f) vel[2] = -20.0f;

    u32 flags = *(u32*)(arg0 + 0x838);
    if (flags & 0x10000000) {
        CharacterTurnToTargetQuat(arg0, *(f32*)(arg0 + 0x9DC) * farg0);
    } else {
        s32 turn = 0;
        if (flags & 0x08000000) {
            if ((*(FnVirtQuery*)(*(u8**)arg0 + 0x4C))(arg0) != 0 ||
                (*(u32*)(*(u8**)(arg0 + 0x4) + 0x1C) & 0x20)) {
                turn = 1;
            }
        }
        if (turn) {
            // Target up direction: the ground normal, pushed towards at least 0.5 (1.5 when the
            // virtual query at +0x4C is zero, 0.5 otherwise) in z.
            f32 up[3];
            up[0] = *(f32*)(arg0 + 0x7A4);
            up[1] = *(f32*)(arg0 + 0x7A8);
            up[2] = *(f32*)(arg0 + 0x7AC);
            if (up[2] < 0.5f) {
                if ((*(FnVirtQuery*)(*(u8**)arg0 + 0x4C))(arg0) == 0) {
                    up[2] = 1.5f;
                } else {
                    up[2] = 0.5f;
                }
                NormalizeInPlace3(up);
            }
            u8* obj = *(u8**)(arg0 + 0x4);
            Vec3 axis = QuatGetAxisY((const Quat*)(obj + 0xC));
            f32 target[4];
            fn_801458B0(target, (f32*)&axis, up);
            f32 qLenSq = target[3] * target[3] + (target[2] * target[2] + (target[0] * target[0] + target[1] * target[1]));
            f32 qInv = 1.0f / sqrtf(qLenSq);
            target[0] = target[0] * qInv;
            target[1] = target[1] * qInv;
            target[2] = target[2] * qInv;
            target[3] = target[3] * qInv;

            f32 d0 = *(f32*)(obj + 0xC) - target[0];
            f32 d1 = *(f32*)(obj + 0x10) - target[1];
            f32 d2 = *(f32*)(obj + 0x14) - target[2];
            f32 d3 = *(f32*)(obj + 0x18) - target[3];
            if (d3 * d3 + (d2 * d2 + (d0 * d0 + d1 * d1)) > 0.001f) {
                *(u32*)(obj + 0x20) |= 0x8000;
                *(u32*)(obj + 0x20) |= 0x10000000;
                *(u32*)(obj + 0x20) |= 0x4000;
                *(u32*)(obj + 0x20) |= 0x10000000;
            }
            f32 out[4];
            fn_80145F9C(out, (f32*)(obj + 0xC), target, 2.0f * farg0);
            *(f32*)(obj + 0xC) = out[0];
            *(f32*)(obj + 0x10) = out[1];
            *(f32*)(obj + 0x14) = out[2];
            *(f32*)(obj + 0x18) = out[3];
        }
    }

    // Step vector: base (+0x810, or the +0x780 direction scaled by the length of +0x810 when
    // bit 0x04000000 is set) plus (velocity + acceleration) * dt plus 0.5 * a * dt^2.
    f32 step[3];
    if (*(u32*)(arg0 + 0x838) & 0x04000000) {
        f32 g0 = *(f32*)(arg0 + 0x810);
        f32 g1 = *(f32*)(arg0 + 0x814);
        f32 g2 = *(f32*)(arg0 + 0x818);
        f32 gl2 = g2 * g2 + (g0 * g0 + g1 * g1);
        f32 len = 0.0f;
        if (gl2 > 0.0f) len = sqrtf(gl2);
        step[0] = *(f32*)(arg0 + 0x780) * len;
        step[1] = *(f32*)(arg0 + 0x784) * len;
        step[2] = *(f32*)(arg0 + 0x788) * len;
        *(u32*)(arg0 + 0x838) &= 0xFBFFFFFF;
    } else {
        step[0] = *(f32*)(arg0 + 0x810);
        step[1] = *(f32*)(arg0 + 0x814);
        step[2] = *(f32*)(arg0 + 0x818);
    }
    f32 vx = *(f32*)(arg0 + 0x850) + *(f32*)(arg0 + 0x844);
    f32 vy = *(f32*)(arg0 + 0x854) + *(f32*)(arg0 + 0x848);
    f32 vz = *(f32*)(arg0 + 0x858) + *(f32*)(arg0 + 0x84C);
    f32 half = 0.5f * (farg0 * farg0);
    f32 ax = *(f32*)(arg0 + 0x758) * half;
    f32 ay = *(f32*)(arg0 + 0x75C) * half;
    f32 az = *(f32*)(arg0 + 0x760) * half;
    step[0] += (vx * farg0) + ax;
    step[1] += (vy * farg0) + ay;
    step[2] += (vz * farg0) + az;

    if (*(u32*)(arg0 + 0x838) & 0x200) {
        // Pull towards the anchor point at +0x6C4: remove the part of the step that moves away
        // from it, then add a spring term (20 * dt * offset).
        u8* obj = *(u8**)(arg0 + 0x4);
        f32 off[3];
        off[0] = *(f32*)(arg0 + 0x6C4) - *(f32*)(obj + 0x0);
        off[1] = *(f32*)(arg0 + 0x6C8) - *(f32*)(obj + 0x4);
        off[2] = *(f32*)(arg0 + 0x6CC) - *(f32*)(obj + 0x8);
        f32 dir[3] = { off[0], off[1], off[2] };
        f32 ol2 = off[2] * off[2] + (off[0] * off[0] + off[1] * off[1]);
        if (ol2 == 0.0f) {
            dir[0] = dir[1] = dir[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(ol2);
            dir[0] = off[0] * inv;
            dir[1] = off[1] * inv;
            dir[2] = off[2] * inv;
        }
        f32 dot = dir[2] * step[2] + (dir[0] * step[0] + dir[1] * step[1]);
        if (dot < 0.0f) {
            step[0] -= dir[0] * dot;
            step[1] -= dir[1] * dot;
            step[2] -= dir[2] * dot;
        }
        f32 spring = 20.0f * farg0;
        step[0] += off[0] * spring;
        step[1] += off[1] * spring;
        step[2] += off[2] * spring;
        *(u32*)(arg0 + 0x838) &= 0xFFFFFDFF;
    }

    u8* pos = *(u8**)(arg0 + 0x4);
    *(f32*)(pos + 0x0) = *(f32*)(pos + 0x0) + step[0];
    *(f32*)(pos + 0x4) = *(f32*)(pos + 0x4) + step[1];
    *(f32*)(pos + 0x8) = *(f32*)(pos + 0x8) + step[2];
    s32 tiny = 0;
    if (step[0] <= 0.0001f && step[0] >= -0.0001f && step[1] <= 0.0001f && step[1] >= -0.0001f &&
        step[2] <= 0.0001f && step[2] >= -0.0001f) {
        tiny = 1;
    }
    if (tiny == 0) {
        u8* obj = *(u8**)(arg0 + 0x4);
        *(u32*)(obj + 0x20) |= 0x8000;
        *(u32*)(obj + 0x20) |= 0x10000000;
        *(u32*)(obj + 0x20) |= 0x4000;
        *(u32*)(obj + 0x20) |= 0x10000000;
    }

    // Integrate the acceleration into the velocity and clear it.
    f32 dvx = *(f32*)(arg0 + 0x758) * farg0;
    f32 dvy = *(f32*)(arg0 + 0x75C) * farg0;
    f32 dvz = *(f32*)(arg0 + 0x760) * farg0;
    *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) + dvx;
    *(f32*)(arg0 + 0x758) = 0.0f;
    *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) + dvy;
    *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) + dvz;
    *(f32*)(arg0 + 0x75C) = 0.0f;
    *(f32*)(arg0 + 0x760) = 0.0f;
}
}

// 0x800570F8
// Returns the sum of the squares of the four floats at +0x0, +0x4, +0x8 and +0xC, added in that order.
extern "C" f32 QuatLengthSq(u8* a3) {
    f32 x = *(f32*)(a3 + 0x0);
    f32 y = *(f32*)(a3 + 0x4);
    f32 z = *(f32*)(a3 + 0x8);
    f32 w = *(f32*)(a3 + 0xC);
    return ((x * x + y * y) + z * z) + w * w;
}

extern "C" {
// 0x800571D4
// Applies the push vector (direction at arg1+0xC.. scaled by arg1+0x18) to the object's position and
// physics body, flags it as moved, removes the velocity component (at +0x844) heading against the
// push, and sends a hit event to the other object (arg1+0x5C) when it has a listener. Returns 1.
s32 CharacterBase_OnPush(u8* arg0, u8* arg1) {
    f32 s = *(f32*)(arg1 + 0x18);
    f32 vx = *(f32*)(arg1 + 0xC) * s;
    f32 vy = *(f32*)(arg1 + 0x10) * s;
    u8* other = *(u8**)(arg1 + 0x5C);
    f32 vz = *(f32*)(arg1 + 0x14) * s;
    u8* pos = *(u8**)(arg0 + 0x4);
    *(f32*)(pos + 0x0) = *(f32*)(pos + 0x0) + vx;
    *(f32*)(pos + 0x4) = *(f32*)(pos + 0x4) + vy;
    *(f32*)(pos + 0x8) = *(f32*)(pos + 0x8) + vz;
    void* handle = *(void**)(arg0 + 0x8C);
    if (handle != NULL && PhysicsBodyGet(handle) != NULL) {
        u8* body = (u8*)PhysicsBodyGet(*(void**)(arg0 + 0x8C));
        *(f32*)(body + 0x14) = *(f32*)(body + 0x14) + vx;
        *(f32*)(body + 0x18) = *(f32*)(body + 0x18) + vy;
        *(f32*)(body + 0x1C) = *(f32*)(body + 0x1C) + vz;
    }
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    f32 len2 = (vz * vz) + ((vx * vx) + (vy * vy));
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        nx = vx * inv;
        ny = vy * inv;
        nz = vz * inv;
    }
    f32 dot = (nz * *(f32*)(arg0 + 0x84C)) + ((nx * *(f32*)(arg0 + 0x844)) + (ny * *(f32*)(arg0 + 0x848)));
    if (dot < 0.0f) {
        *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) - (nx * dot);
        *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) - (ny * dot);
        *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) - (0.0f * dot);
    }
    if (*(u32*)(other + 0x838) & 0x4000) {
        // The planar direction away from `other` and its 16x scaling are computed here in the
        // original but never used.
        s32* listener = *(s32**)(other + 0xA4);
        if (listener == NULL) {
            return 1;
        }
        if (*listener == 0) {
            return 1;
        }
        EventSend(gEventMgr, other, other, 0x666DD44FU, 0, 0, 1, 0);
    }
    return 1;
}

// 0x80057548
s32 fn_80057548(u8* arg0, u8* arg1) {
    u8* obj6;
    u8* r9c;
    u8* r8;
    f32 f2;
    f32 f0;
    f32 fm;

    obj6 = *(u8**)(arg1 + 0x5C);
    if (obj6 != NULL && (*(s32*)(*(u8**)(obj6 + 0x4) + 0x1C) & 0x40)) {
        f2 = lbl_805FD304;
        f0 = lbl_805FD318 + *(f32*)(arg0 + 0x6A0);
        r9c = *(u8**)(obj6 + 0x9C);
        *(s32*)(arg0 + 0x14C) = *(s32*)(r9c + 0x60);
        if (f0 < *(f32*)(arg0 + 0x28)) {
            f2 = lbl_805FD374;
        }
        r8 = *(u8**)(arg0 + 0x88);
        if (r8 != NULL) {
            fm = f2 * *(f32*)(r8 + 0x48);
            (*(FnStep57548*)(*(u8**)obj6 + 0x50))(obj6, arg0, *(s32*)(r8 + 0x4C),
                                                   (s32)*(s16*)(r8 + 0x54), 0, fm);
        }
    }
    return 1;
}
}

// 0x80058228
extern "C" s32 fn_80058228(u8* a3) {
    return *(s32*)(a3 + 0xC);
}

extern "C" {
// 0x800584D0
// Impact response: spawns the hit effect midway between the two contact points (arg1+0x58 and
// +0x68), orients it along the contact direction, rotates the reference vector by the
// contact-normal quaternion (or fn_80121EC0), cancels the component of the velocity at
// arg0+0x844 pointing into the contact, sends event 0xC8B44BEE and calls two virtuals.
// Always returns 1.
s32 CharacterBase_OnImpact(u8* arg0, u8* arg1) {
    typedef void (*Fn54)(u8*, u8*, f32*);
    typedef void (*Fn50)(u8*, u8*, s32, s32, f32*, f32);

    f32 v[3];
    v[0] = lbl_805FD300;
    v[1] = lbl_805FD304;
    v[2] = lbl_805FD300;
    u8* tgt = *(u8**)(arg1 + 0x5C);
    if (tgt == NULL) return 1;
    u8* info = *(u8**)(tgt + 0x88);
    if (info == NULL) return 1;

    u8* ptB = *(u8**)(arg1 + 0x68);
    u8* ptA = *(u8**)(arg1 + 0x58);
    s32 isZero = 0;
    f32 sx = *(f32*)(ptA + 0x14) + *(f32*)(ptB + 0x14);
    f32 sy = *(f32*)(ptA + 0x18) + *(f32*)(ptB + 0x18);
    f32 sz = *(f32*)(ptA + 0x1C) + *(f32*)(ptB + 0x1C);
    u8* fx = NULL;
    f32 mx = sx * lbl_805FD368;
    f32 my = sy * lbl_805FD368;
    f32 mz = sz * lbl_805FD368;
    f32 pos[4];
    pos[0] = mx;
    pos[1] = my;
    pos[2] = mz;
    pos[3] = lbl_805FD300;
    SpawnEffectAt(gParticleEffectMgr, *(u32*)(info + 0x58), pos, &fx);
    if (fx != NULL) {
        u8* c = *(u8**)(arg1 + 0x68);
        f32 d[4];
        d[0] = mx - *(f32*)(c + 0x14);
        d[1] = my - *(f32*)(c + 0x18);
        d[2] = mz - *(f32*)(c + 0x1C);
        d[3] = lbl_805FD300;
        if (d[0] <= lbl_805FD378 && d[0] >= lbl_805FD37C &&
            d[1] <= lbl_805FD378 && d[1] >= lbl_805FD37C &&
            d[2] <= lbl_805FD378 && d[2] >= lbl_805FD37C &&
            d[3] <= lbl_805FD378 && d[3] >= lbl_805FD37C) {
            isZero = 1;
        }
        s32 n = *(s32*)(fx + 0xC);
        if (isZero != 0) {
            // Direction is ~0: orient the effect nodes along +Z.
            for (s32 i = 0; i < n; i++) {
                u8* node = *(u8**)(fx + i * 4 + 0x14);
                if (node != NULL) {
                    *(f32*)(node + 0x30) = lbl_805FD300;
                    *(f32*)(node + 0x34) = lbl_805FD300;
                    *(f32*)(node + 0x38) = lbl_805FD304;
                    *(f32*)(node + 0x3C) = lbl_805FD300;
                }
            }
        } else {
            for (s32 i = 0; i < n; i++) {
                u8* node = *(u8**)(fx + i * 4 + 0x14);
                if (node != NULL) {
                    *(f32*)(node + 0x30) = d[0];
                    *(f32*)(node + 0x34) = d[1];
                    *(f32*)(node + 0x38) = d[2];
                    *(f32*)(node + 0x3C) = d[3];
                }
            }
        }
        u8** owner = *(u8***)fx;
        if (owner != NULL) {
            *owner = NULL;
            *(u8**)fx = NULL;
        }
    }

    s32 slot = *(s32*)(*(u8**)(arg0 + 0x9C) + 0x1EC);
    if (slot != -1) {
        u8* e = info + slot * 0xC;
        v[0] = *(f32*)(info + slot * 0xC);
        v[1] = *(f32*)(e + 0x4);
        v[2] = *(f32*)(e + 0x8);
    }
    if (*(s32*)(*(u8**)(tgt + 0x4) + 0x1C) & 0x40) {
        // Rotate v by the quaternion that takes +Z to the contact direction.
        f32 x = *(f32*)(arg1 + 0xC);
        f32 y = *(f32*)(arg1 + 0x10);
        f32 z = *(f32*)(arg1 + 0x14);
        f32 dir[3];
        f32 len2 = z * z + (x * x + y * y);
        if (lbl_805FD300 == len2) {
            dir[0] = lbl_805FD300;
            dir[1] = lbl_805FD300;
            dir[2] = lbl_805FD300;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            dir[0] = x * inv;
            dir[1] = y * inv;
            dir[2] = z * inv;
        }
        f32 up[3];
        up[0] = lbl_805FD300;
        up[1] = lbl_805FD300;
        up[2] = lbl_805FD304;
        f32 q[4];
        fn_801458B0(q, dir, up);
        f32 qx = q[0];
        f32 qy = q[1];
        f32 qz = q[2];
        f32 qw = q[3];
        f32 nqx = -qx;
        f32 nqz = -qz;
        f32 nqy = -qy;
        f32 vx = v[0];
        f32 vy = v[1];
        f32 vz = v[2];
        f32 zero = lbl_805FD300;
        // P = q * (v, 0)
        f32 p0 = (qy * vz + (qw * vx + qx * zero)) - qz * vy;
        f32 p1 = qz * vx + (qy * zero + (qw * vy - qx * vz));
        f32 p2 = qz * zero + ((qw * vz + qx * vy) - qy * vx);
        f32 p3 = ((qw * zero - qx * vx) - qy * vy) - qz * vz;
        // v = P * conj(q)
        v[0] = (p1 * nqz + (p3 * nqx + p0 * qw)) - p2 * nqy;
        v[1] = p2 * nqx + (p1 * qw + (p3 * nqy - p0 * nqz));
        v[2] = p2 * qw + ((p3 * nqz + p0 * nqy) - p1 * nqx);
    } else {
        fn_80121EC0(tgt, arg0, v);
    }

    // Remove the part of the velocity at arg0+0x844 that points along the contact direction.
    f32 nx = *(f32*)(arg1 + 0xC);
    f32 ny = *(f32*)(arg1 + 0x10);
    f32 nz = *(f32*)(arg1 + 0x14);
    f32 dot = *(f32*)(arg0 + 0x84C) * nz +
              (*(f32*)(arg0 + 0x844) * nx + *(f32*)(arg0 + 0x848) * ny);
    if (dot < lbl_805FD300) {
        f32 ax = nx * dot;
        f32 ay = ny * dot;
        f32 az = nz * dot;
        *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) - ax;
        *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) - ay;
        *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) - az;
    }
    EventSend(gEventMgr, tgt, arg0, 0xC8B44BEEu, 0, 0, 1, 0);
    f32 hitPos[3];
    hitPos[0] = mx;
    hitPos[1] = my;
    hitPos[2] = mz;
    (*(Fn54*)(*(u8**)tgt + 0x54))(tgt, arg0, hitPos);
    (*(Fn50*)(*(u8**)arg0 + 0x50))(arg0, tgt, *(s32*)(info + 0x4C), *(s16*)(info + 0x54), v,
                                   *(f32*)(info + 0x48));
    return 1;
}

// 0x80058C24
// Stores the target's +0x60 into arg0+0x14C, fires the action at arg0+0x88 with arg2 as the
// position, then triggers the actions stored at arg1+0x9C+0x74 and arg1+0x44 when their flags are set.
void CharacterBase_OnTouch(u8* arg0, u8* arg1, u8* arg2) {
    f32 pos[3];
    u8* sub;

    if (arg1 != NULL) {
        *(s32*)(arg0 + 0x14C) = *(s32*)(*(u8**)(arg1 + 0x9C) + 0x60);
    }
    if (*(s32*)(arg0 + 0x88) != 0) {
        pos[0] = *(f32*)(arg2 + 0x0);
        pos[1] = *(f32*)(arg2 + 0x4);
        pos[2] = *(f32*)(arg2 + 0x8);
        Impact_PlaySoundAndEffect(*(s32*)(arg0 + 0x88), arg0, arg1, pos);
    }
    if (arg1 != NULL) {
        sub = *(u8**)(arg1 + 0x9C);
        if (sub != NULL && ((*(u32*)(sub + 0x74) >> 27) & 0xF) != 0) {
            TriggerDoAction(sub + 0x74, arg1, arg0);
        }
        if ((*(u32*)(arg1 + 0x44) >> 27) & 0xF) {
            TriggerDoAction(arg1 + 0x44, arg1, arg0);
        }
    }
}

// 0x80058CEC
// Applies `scale` damage and `arg3` hit-strength of kind `arg2` to a character: fires the
// hit actions, scales the damage, reduces health, applies knockback from the vector `arg4`,
// and on death triggers the death event/effects. Finishes with the base handler Entity_TakeDamage.
void CharacterBase_TakeDamage(u8* arg0, void* arg1, s32 arg2, s32 arg3, f32* arg4, f32 scale) {
    u8* obj = *(u8**)(arg0 + 0x4);
    if (!(*(u32*)(obj + 0x20) & 0x2)) return;
    if (*(u32*)(obj + 0x20) & 0x80000) return;

    s32 ok1 = 1;
    s32 ok2 = 1;
    s32 savedC0 = *(s32*)(arg0 + 0xC0);
    *(s32*)(arg0 + 0xC0) = arg2;
    if ((*(u32*)(arg0 + 0x38) >> 27) & 0xF) ok1 = TriggerDoAction(arg0 + 0x38, arg0, arg1);
    if (ok1 == 1) {
        u8* d = *(u8**)(arg0 + 0x9C);
        if (d != 0 && ((*(u32*)(d + 0x68) >> 27) & 0xF)) ok2 = TriggerDoAction(d + 0x68, arg0, arg1);
    }
    if (!(ok1 == 1 && ok2 == 1)) {
        // an action vetoed the hit
        Entity_TakeDamage(arg0, arg1, arg2, arg3, arg4, scale);
        if (*(u32*)(*(u8**)(arg0 + 0x4) + 0x1C) & 0x20)
            EventSend(gEventMgr, arg0, arg0, 0x66749C25u, arg2, (u32)0.0f, 1, 0);
        *(s32*)(arg0 + 0xC0) = savedC0;
        return;
    }

    f32 mult = 1.0f;
    if (arg2 < 0xE) mult = *(f32*)(*(u8**)(arg0 + 0x9C) + arg2 * 4 + 0x204);
    if (gFlag805FB948 == 0 || gWorldLockFlag == 0) scale *= mult;

    if (arg2 == 0) {
        s32 minStr = *(s32*)(arg0 + 0x634);
        if (minStr >= 0 && arg3 < minStr) arg3 = minStr;
        f32 minDmg = *(f32*)(arg0 + 0x630);
        if (minDmg >= 0.0f && scale < minDmg) scale = minDmg;
    }

    if (!(*(u32*)(arg0 + 0x838) & 0x20000))
        PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x9C) + 0x2C)), 0, (u8*)(*(void**)(arg0 + 0x4)), 0);

    if ((*(u32*)(arg0 + 0x838) & 0x20000) && scale < 1000.0f) {
        EventSend(gEventMgr, arg0, arg0, 0xC9698F8Au, arg2, FloatToU32(scale), 1, 0);
        return;
    }

    if (!(*(u32*)(arg0 + 0x838) & 0x20000) || scale > 1000.0f) {
        obj = *(u8**)(arg0 + 0x4);
        f32 health = *(f32*)(obj + 0x24);
        if (health > 0.0f) {
            *(f32*)(obj + 0x24) = health - scale;
            u32 now = gEngineFrameCounter;
            if (now - *(u32*)(arg0 + 0xC4) > 3u) {
                u8* d = *(u8**)(arg0 + 0x9C);
                if (d != 0 && ((*(u32*)(d + 0x6C) >> 27) & 0xF)) TriggerDoAction(d + 0x6C, arg0, arg1);
                if ((*(u32*)(arg0 + 0x3C) >> 27) & 0xF) TriggerDoAction(arg0 + 0x3C, arg0, arg1);
            }
            u8* d2 = *(u8**)(arg0 + 0x9C);
            *(u32*)(arg0 + 0xC4) = now;
            if (d2 != 0 && ((*(u32*)(d2 + 0x70) >> 27) & 0xF)) TriggerDoAction(d2 + 0x70, arg0, arg1);
            if ((*(u32*)(arg0 + 0x40) >> 27) & 0xF) TriggerDoAction(arg0 + 0x40, arg0, arg1);
        }
        if (scale > 0.0f) *(f32*)(arg0 + 0x5FC) = *(f32*)(arg0 + 0x28);

        if (arg4 != 0) {
            f32 vz = arg4[2];
            if (vz < 0.0f) vz *= -1.0f;
            arg4[2] = vz;
            *(f32*)(arg0 + 0x850) = arg4[0];
            *(f32*)(arg0 + 0x854) = arg4[1];
            *(f32*)(arg0 + 0x858) = arg4[2];
            if (arg2 == 0) {
                f32 maxLen = *(f32*)(arg0 + 0x62C);
                if (maxLen >= 0.0f) {
                    f32 len = 0.0f;
                    f32 x = arg4[0], y = arg4[1], z = arg4[2];
                    f32 sum = z * z + (x * x + y * y);
                    if (!(sum <= 0.0f)) len = sqrtf(sum);
                    if (len < maxLen) {
                        f32 vx = *(f32*)(arg0 + 0x850);
                        f32 vy = *(f32*)(arg0 + 0x854);
                        f32 vzz = *(f32*)(arg0 + 0x858);
                        f32 s2 = vzz * vzz + (vx * vx + vy * vy);
                        f32 nx, ny, nz;
                        if (s2 == 0.0f) {
                            nx = ny = nz = 0.0f;
                        } else {
                            f32 inv = 1.0f / sqrtf(s2);
                            nx = vx * inv;
                            ny = vy * inv;
                            nz = vzz * inv;
                        }
                        *(f32*)(arg0 + 0x850) = nx * maxLen;
                        *(f32*)(arg0 + 0x854) = ny * maxLen;
                        *(f32*)(arg0 + 0x858) = nz * maxLen;
                    }
                }
            }
            f32 upZ = *(f32*)(arg0 + 0x858) + *(f32*)(arg0 + 0x84C);
            if (upZ > 0.0f) {
                CharacterResetGroundState(arg0, 1, 0);
                if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000))
                    *(u32*)(arg0 + 0x838) |= 0x800;
            }
        }

        s32 str = arg3;
        s32 prev = (s8) * (u8*)(arg0 + 0x61C);
        if (prev > arg3) str = prev;
        *(u8*)(arg0 + 0x61C) = (u8)str;
        obj = *(u8**)(arg0 + 0x4);
        *(s32*)(arg0 + 0x840) = (s8)(u8)str;
        f32 maxHealth = *(f32*)(arg0 + 0x5F4);
        if (*(f32*)(obj + 0x24) > maxHealth) *(f32*)(obj + 0x24) = maxHealth;
    }

    obj = *(u8**)(arg0 + 0x4);
    if (*(f32*)(obj + 0x24) <= 0.0f) {
        // health is gone: death handling
        u32 flags = *(u32*)(obj + 0x20);
        if (!(flags & 0x1000)) {
            if (flags & 0x4000) {
                void* p = *(void**)(arg0 + 0x8C);
                if (p != 0) fn_801B1778(p, 0);
            }
            EventSend(gEventMgr, arg0, arg0, 0x233E0AD4u, 0, 0, 1, 0);
            if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x40000)) {
                s32 ev = *(s32*)(arg0 + 0xF8);
                if (ev != 0) EventSendTo(gEventMgr, (u32)ev, arg0, 0x73B5A74Eu, 0, 0);
                *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x40000;
            }
            if (*(u8*)(*(u8**)(arg0 + 0x9C) + 0x244) != 0 &&
                ((arg2 != 0 && scale > 0.66f * *(f32*)(arg0 + 0x5F4)) ||
                 (arg3 == 3 && 2.3283064e-10f * (f32)RandomU32() < 0.1f) ||
                 (arg3 == 4 && 2.3283064e-10f * (f32)RandomU32() < 0.3f))) {
                u8* spawned = 0;
                s32 effect = *(s32*)(*(u8**)(arg0 + 0x9C) + 0x1E8);
                if (effect != 0) {
                    f32 pos[4];
                    pos[0] = *(f32*)(arg0 + 0x18);
                    pos[1] = *(f32*)(arg0 + 0x1C);
                    pos[2] = *(f32*)(arg0 + 0x20);
                    pos[3] = 0.0f;
                    SpawnEffectAt(gParticleEffectMgr, (u32)effect, pos, &spawned);
                }
                if (spawned != 0) {
                    if (arg4 != 0) {
                        f32 x = arg4[0], y = arg4[1], z = arg4[2];
                        if (z * z + (x * x + y * y) > 0.0f) {
                            // near-zero direction -> default (0,0,1); else the hit vector
                            s32 tiny = 0;
                            if (x <= 0.0001f && x >= -0.0001f && y <= 0.0001f && y >= -0.0001f &&
                                z <= 0.0001f && z >= -0.0001f && 0.0f <= 0.0001f && 0.0f >= -0.0001f)
                                tiny = 1;
                            if (tiny != 0) {
                                for (s32 i = 0; i < *(s32*)(spawned + 0xC); i++) {
                                    u8* e = *(u8**)(spawned + i * 4 + 0x14);
                                    if (e != 0) {
                                        *(f32*)(e + 0x30) = 0.0f;
                                        *(f32*)(e + 0x34) = 0.0f;
                                        *(f32*)(e + 0x38) = 1.0f;
                                        *(f32*)(e + 0x3C) = 0.0f;
                                    }
                                }
                            } else {
                                for (s32 i = 0; i < *(s32*)(spawned + 0xC); i++) {
                                    u8* e = *(u8**)(spawned + i * 4 + 0x14);
                                    if (e != 0) {
                                        *(f32*)(e + 0x30) = x;
                                        *(f32*)(e + 0x34) = y;
                                        *(f32*)(e + 0x38) = z;
                                        *(f32*)(e + 0x3C) = 0.0f;
                                    }
                                }
                            }
                        }
                    }
                    s32* owner = *(s32**)spawned;
                    if (owner != 0) {
                        *owner = 0;
                        *(s32*)spawned = 0;
                    }
                }
                void* snd = *(void**)(*(u8**)(arg0 + 0x9C) + 0x1F8);
                if (snd != 0) PlaySoundAt((u8*)snd, 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
                EventSend(gEventMgr, arg0, arg0, 0x233E0AD4u, 0, 0, 1, 0);
                if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
                    ScopedLock lock;
                    ScopedLockCtor(&lock);
                    (*(VCallFn*)(*(u8**)arg0 + 0x18))(arg0, 2);
                    ScopedLockDtor(&lock, -1);
                }
            }
        }
    }

    u8* fx = *(u8**)(arg0 + 0x90);
    if (fx != 0 && scale > 0.0f && arg2 != 4) {
        const f32* col = (arg2 == 9) ? lbl_80359840 : lbl_80359850;
        *(f32*)(fx + 0x1C) = col[0];
        *(f32*)(fx + 0x20) = col[1];
        *(f32*)(fx + 0x24) = col[2];
        *(f32*)(fx + 0x28) = col[3];
    }
    if (*(u8**)(arg0 + 0x9C) != 0 && *(u8**)(arg0 + 0x90) != 0 && *(s32*)*(u8**)(arg0 + 0xA4) != 0)
        EventSend(gEventMgr, arg0, arg0, 0xC9698F8Au, arg2, FloatToU32(scale), 1, 0);
    Entity_TakeDamage(arg0, arg1, arg2, arg3, arg4, scale);
    *(s32*)(arg0 + 0x600) = arg3;
    *(f32*)(arg0 + 0x604) = scale;
    *(s32*)(arg0 + 0x608) = arg2;
}

// 0x80059810
void CharacterAddParticleEffect(u8* arg0, u32 arg1, f32* arg2) {
    *(f32*)(arg0 + 0x160) = arg2[0];
    *(f32*)(arg0 + 0x164) = arg2[1];
    *(f32*)(arg0 + 0x168) = arg2[2];
    u8* item = *(u8**)(arg0 + 0x15C);
    if (item != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        *(u8**)(arg0 + 0x15C) = NULL;
    }
    if (arg1 != 0) {
        u8* base = *(u8**)(arg0 + 0x4);
        f32 pos[4];
        pos[0] = *(f32*)(base + 0x0) + *(f32*)(arg0 + 0x160);
        pos[1] = *(f32*)(base + 0x4) + *(f32*)(arg0 + 0x164);
        pos[2] = *(f32*)(base + 0x8) + *(f32*)(arg0 + 0x168);
        pos[3] = lbl_805FD300;
        SpawnEffectAt(gParticleEffectMgr, arg1, pos, (u8**)(arg0 + 0x15C));
    }
}

// 0x8005A178
// Plays a sound for every entry in the list found under hash 0xB3FD94BD, walking the list
// with AnimSet_FindNextRecordByHash.
void CharacterPlayListedSounds(u8* arg0) {
    u8* node = AnimSet_FindActiveRecordByHash(*(u8**)(arg0 + 0x84), 0xB3FD94BDU, *(s32*)(arg0 + 0xA0));
    while (node != NULL) {
        PlaySoundAt((u8*)(*(u8**)(node + 0x18)), (int)(intptr_t)arg0, (u8*)(*(u8**)(arg0 + 0x4)), 0);
        node = AnimSet_FindNextRecordByHash(*(u8**)(arg0 + 0x84), 0xB3FD94BDU, *(s32*)(arg0 + 0xA0), node);
    }
}

// 0x8005A244
// Normalized cross product out = normalize(a x b); zero vector when a x b has zero length.
void Vec3CrossNormalized(Vec3* out, const Vec3* a, const Vec3* b) {
    f32 cx = (a->y * b->z) - (a->z * b->y);
    f32 cy = (a->z * b->x) - (a->x * b->z);
    f32 cz = (a->x * b->y) - (a->y * b->x);
    f32 len2 = (cz * cz) + ((cx * cx) + (cy * cy));

    if (len2 == 0.0f) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
        return;
    }
    f32 inv = 1.0f / sqrtf(len2);
    out->x = cx * inv;
    out->y = cy * inv;
    out->z = cz * inv;
}

// 0x8005A304
// Sets the ground the character stands on (handle at +0x7B0, object at +0x7B4, position/normal
// copied from the objects) and fires the "step on" triggers of the new ground.
void CharacterSetGround(u8* ch, u8* ground, u8* obj) {
    s32 prevHandle = *(s32*)(ch + 0x7B0);
    u8* prev = (u8*)EntityHandle_Resolve(&prevHandle, 0);
    s32 handle = gInvalidEntityHandle;
    EntityHandle_Pack((u8*)(&handle), (u8*)ground);
    *(s32*)(ch + 0x7B0) = handle;
    *(u8**)(ch + 0x7B4) = obj;
    if (obj != NULL) {
        *(f32*)(ch + 0x7B8) = *(f32*)(obj + 0x14);
        *(f32*)(ch + 0x7BC) = *(f32*)(obj + 0x18);
        *(f32*)(ch + 0x7C0) = *(f32*)(obj + 0x1C);
    }
    if (ground != NULL) {
        u8* info = *(u8**)(ground + 0x4);
        *(f32*)(ch + 0x7C4) = *(f32*)(info + 0xC);
        *(f32*)(ch + 0x7C8) = *(f32*)(info + 0x10);
        *(f32*)(ch + 0x7CC) = *(f32*)(info + 0x14);
        *(f32*)(ch + 0x7D0) = *(f32*)(info + 0x18);
    }
    if (ground != NULL && ground != prev) {
        u8* extra = *(u8**)(ground + 0x9C);
        if (extra != NULL && ((*(u32*)(extra + 0x9C) >> 27) & 0xF)) {
            TriggerDoAction(extra + 0x9C, ch, ground);
        }
        if ((*(u32*)(ground + 0x6C) >> 27) & 0xF) {
            TriggerDoAction(ground + 0x6C, ch, ground);
        }
    }
}

// 0x8005A420
// Takes the character off the ground: triggers the ground object's leave actions (once when its
// +0x8C is clear it also sets the entity's airborne flags), then clears the ground link and the
// velocity block at +0x7B8..0x7CC, with +0x7D0 reset to 1.0.
void CharacterLeaveGround(u8* arg0) {
    s32 handle = *(s32*)(arg0 + 0x7B0);
    u8* g = (u8*)EntityHandle_Resolve(&handle, 0);
    if (g != NULL) {
        if (*(s32*)(g + 0x8C) == 0) {
            *(s32*)(arg0 + 0x790) = 1;
            *(u32*)(arg0 + 0x838) |= 0x02000000;
        }
        u8* sub = *(u8**)(g + 0x9C);
        if (sub != NULL && ((*(u32*)(sub + 0xA4) >> 27) & 0xF)) TriggerDoAction(sub + 0xA4, arg0, g);
        if ((*(u32*)(g + 0x74) >> 27) & 0xF) TriggerDoAction(g + 0x74, arg0, g);
    }
    *(s32*)(arg0 + 0x7B4) = 0;
    *(s32*)(arg0 + 0x7B0) = gInvalidEntityHandle;
    *(f32*)(arg0 + 0x7B8) = 0.0f;
    *(f32*)(arg0 + 0x7BC) = 0.0f;
    *(f32*)(arg0 + 0x7C0) = 0.0f;
    *(f32*)(arg0 + 0x7C4) = 0.0f;
    *(f32*)(arg0 + 0x7C8) = 0.0f;
    *(f32*)(arg0 + 0x7CC) = 0.0f;
    *(f32*)(arg0 + 0x7D0) = 1.0f;
}

// 0x8005A520
// Resolves the ground the character stands on. If the cached ground still has no pending
// flag, it is returned; otherwise the ground triggers its enter actions and the cache
// (+0x7B0 handle, +0x7B4 flag, two float vectors) is reset. Returns NULL after a reset.
u8* CharacterGetGround(u8* arg0) {
    s32 h = *(s32*)(arg0 + 0x7B0);
    u8* g = (u8*)EntityHandle_Resolve(&h, 0);
    if (g != NULL && *(s32*)(arg0 + 0x7B4) != 0 && *(s32*)(g + 0x8C) != 0) {
        return g;
    }

    s32 h2 = *(s32*)(arg0 + 0x7B0);
    u8* g2 = (u8*)EntityHandle_Resolve(&h2, 0);
    if (g2 != NULL) {
        if (*(s32*)(g2 + 0x8C) == 0) {
            *(s32*)(arg0 + 0x790) = 1;
            *(u32*)(arg0 + 0x838) |= 0x02000000u;
        }
        u8* t = *(u8**)(g2 + 0x9C);
        if (t != NULL && ((*(u32*)(t + 0xA4) >> 27) & 0xF) != 0) {
            TriggerDoAction(t + 0xA4, arg0, g2);
        }
        if (((*(u32*)(g2 + 0x74) >> 27) & 0xF) != 0) {
            TriggerDoAction(g2 + 0x74, arg0, g2);
        }
    }
    *(s32*)(arg0 + 0x7B4) = 0;
    *(s32*)(arg0 + 0x7B0) = gInvalidEntityHandle;
    *(f32*)(arg0 + 0x7B8) = 0.0f;
    *(f32*)(arg0 + 0x7BC) = 0.0f;
    *(f32*)(arg0 + 0x7C0) = 0.0f;
    *(f32*)(arg0 + 0x7C4) = 0.0f;
    *(f32*)(arg0 + 0x7C8) = 0.0f;
    *(f32*)(arg0 + 0x7CC) = 0.0f;
    *(f32*)(arg0 + 0x7D0) = 1.0f;
    return NULL;
}

// 0x8005A65C
// Ground tracking: damps the velocity, then (if the character is bound to a platform) casts a
// ray straight down onto it. A miss or a platform move sends the character falling or re-binds
// it; without a platform the fall timer (+0x7D8) decides between airborne and grounded.
void CharacterBase_TrackGround(u8* arg0) {
    f32 damp = *(f32*)(arg0 + 0x860) * *(f32*)(arg0 + 0x24);
    f32 dx = *(f32*)(arg0 + 0x844) * damp;
    f32 dy = *(f32*)(arg0 + 0x848) * damp;
    f32 dz = *(f32*)(arg0 + 0x84C) * damp;
    *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) - dx;
    *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) - dy;
    *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) - dz;

    s32 key = *(s32*)(arg0 + 0x7B0);
    u8* ground = (u8*)EntityHandle_Resolve(&key, 0);
    if (ground != NULL && *(void**)(arg0 + 0x7B4) != NULL && *(void**)(ground + 0x8C) != NULL) {
        // keep the current platform
    } else {
        ReleaseGround(arg0);
        ground = NULL;
    }

    if (ground != NULL) {
        *(s32*)(arg0 + 0x748) = -1;
        u8 q[0x6C], hit[0x6C], hit2[0x6C], hitWorld[0x6C];
        RayQueryInit(q);
        RayHitInit(hit);
        RayHitInit(hit2);
        memset(hitWorld, 0, sizeof(hitWorld));
        *(s32*)(hitWorld + 0x54) = 1;

        // Ray from the character position straight down.
        RayQuerySetStart(q, *(const Vec3**)(arg0 + 0x4));
        Vec3 down = { -0.0f, -0.0f, -1.0f };
        RayQuerySetDir(q, &down);

        void* world = *(void**)(ground + 0x8C);
        if (!(*(u32*)(*(u8**)(ground + 0x4) + 0x20) & 2) || world == NULL ||
            RayQueryCast(q, world, kHashBAse, hit, hit2) == 0) {
            // No hit on the platform: fall, and look for ground in the world instead.
            *(s32*)(arg0 + 0x790) = 1;
            *(u32*)(arg0 + 0x838) |= 0x02000000;
            Vec3 dir = { -0.0f, -0.0f, -1.0f };
            Vec3 from;
            from.x = *(f32*)(arg0 + 0x74C);
            from.y = *(f32*)(arg0 + 0x750);
            from.z = *(f32*)(arg0 + 0x754);
            WorldSweepGroundRay(gWorldState, (f32*)&from, (f32*)&dir, hitWorld, 0, 0);
            *(f32*)(arg0 + 0x7D8) = *(f32*)(hitWorld + 0x18);
        } else {
            u8* col = *(u8**)(arg0 + 0x7B4);
            f32 mz = *(f32*)(col + 0x1C) - *(f32*)(arg0 + 0x7C0);
            f32 mx = *(f32*)(col + 0x14) - *(f32*)(arg0 + 0x7B8);
            f32 my = *(f32*)(col + 0x18) - *(f32*)(arg0 + 0x7BC);
            f32 dist = *(f32*)(hit + 0x18);
            if (mz != 0.0f || mx != 0.0f || my != 0.0f) {
                // The platform moved since the last frame.
                if (dist <= 0.1f) {
                    *(f32*)(arg0 + 0x7D8) = 0.0f;
                    *(f32*)(arg0 + 0x7A4) = 0.0f;
                    *(f32*)(arg0 + 0x7A8) = 0.0f;
                    *(f32*)(arg0 + 0x7AC) = 1.0f;
                    CharacterResetGroundState(arg0, 0, 0);
                } else {
                    ReleaseGround(arg0);
                    CharacterResetGroundState(arg0, 1, 0);
                    *(f32*)(arg0 + 0x7A4) = 0.0f;
                    *(f32*)(arg0 + 0x7A8) = 0.0f;
                    *(f32*)(arg0 + 0x7AC) = 1.0f;
                    *(f32*)(arg0 + 0x7D8) = dist;
                }
            } else if (dist <= 0.1f) {
                *(f32*)(arg0 + 0x7D8) = 0.0f;
                CharacterResetGroundState(arg0, 0, 0);
            } else {
                ReleaseGround(arg0);
                *(s32*)(arg0 + 0x790) = 1;
                *(u32*)(arg0 + 0x838) |= 0x02000000;
                *(f32*)(arg0 + 0x7D8) = -1.0f;
            }
        }
        CollisionPrimitive_Delete(q, 0);
        return;
    }

    if (*(f32*)(arg0 + 0x7D8) < 0.0f) {
        CharacterResetGroundState(arg0, 1, 0);
        *(u32*)(arg0 + 0x838) &= 0xF7FFFFFF;
        return;
    }
    CharacterResetGroundState(arg0, 0, 0);
    *(u32*)(arg0 + 0x838) |= 0x08000000;
}

// 0x8005AD90
// Character physics step: runs the trigger actions of the current ground object (flagging the
// character when the object has no owner), decays the velocity at +0x844 by the drag factor
// (+0x85C * +0x24), resets the ground contact, raycasts down from the position to refresh the
// ground height (+0x7D4), and when airborne-ish (no flag 0x400000, low z, no jump timer) cancels
// the velocity component along the ground normal (+0x7A4) and resets the ground state.
void CharacterBase_PhysicsStep(u8* arg0) {
    s32 groundId = *(s32*)(arg0 + 0x7B0);
    u8* ground = (u8*)EntityHandle_Resolve(&groundId, 0);
    if (ground != NULL) {
        if (*(s32*)(ground + 0x8C) == 0) {
            *(s32*)(arg0 + 0x790) = 1;
            *(u32*)(arg0 + 0x838) |= 0x02000000;
        }
        u8* owner = *(u8**)(ground + 0x9C);
        if (owner != NULL && ((*(u32*)(owner + 0xA4) >> 27) & 0xF)) {
            TriggerDoAction(owner + 0xA4, arg0, ground);
        }
        if ((*(u32*)(ground + 0x74) >> 27) & 0xF) {
            TriggerDoAction(ground + 0x74, arg0, ground);
        }
    }
    f32 drag = *(f32*)(arg0 + 0x85C) * *(f32*)(arg0 + 0x24);
    f32 dx = *(f32*)(arg0 + 0x844) * drag;
    f32 dy = *(f32*)(arg0 + 0x848) * drag;
    f32 dz = *(f32*)(arg0 + 0x84C) * drag;
    *(s32*)(arg0 + 0x7B4) = 0;
    *(s32*)(arg0 + 0x7B0) = gInvalidEntityHandle;
    *(f32*)(arg0 + 0x7B8) = 0.0f;
    *(f32*)(arg0 + 0x7BC) = 0.0f;
    *(f32*)(arg0 + 0x7C0) = 0.0f;
    *(f32*)(arg0 + 0x7C4) = 0.0f;
    *(f32*)(arg0 + 0x7C8) = 0.0f;
    *(f32*)(arg0 + 0x7CC) = 0.0f;
    *(f32*)(arg0 + 0x7D0) = 1.0f;
    *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) - dx;
    *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) - dy;
    *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) - dz;

    // Ray query: start = position, direction (-0, -0, -1), result record cleared.
    f32 dir[3] = {-0.0f, -0.0f, -1.0f};
    f32 from[6];
    s32 hitBuf[0x1E];
    u8* hit = (u8*)hitBuf;
    u8* pos = *(u8**)(arg0 + 0x4);
    from[0] = *(f32*)(pos + 0x0);
    from[1] = *(f32*)(pos + 0x4);
    from[2] = *(f32*)(pos + 0x8);
    from[3] = dx;
    from[4] = dy;
    from[5] = dz;
    for (s32 i = 0; i < 0x1E; i++) {
        hitBuf[i] = 0;
    }
    hitBuf[(0xE8 - 0x94) / 4] = 7;
    WorldSweepGroundRay(gWorldState, from, dir, hit, 0, 0);
    *(f32*)(arg0 + 0x7D4) = *(f32*)(hit + 0x18);
    if (!(*(u32*)(arg0 + 0x838) & 0x400000)) {
        f32 vz = *(f32*)(arg0 + 0x858) + *(f32*)(arg0 + 0x84C);
        f32 timer = (-6.0f * *(f32*)(arg0 + 0x7EC)) + *(f32*)(arg0 + 0x760);
        f32 vx = *(f32*)(arg0 + 0x850) + *(f32*)(arg0 + 0x844);
        *(f32*)(arg0 + 0x760) = timer;
        f32 vy = *(f32*)(arg0 + 0x854) + *(f32*)(arg0 + 0x848);
        if (vz < 0.5f) {
            if (*(f32*)(arg0 + 0x7D8) >= 0.0f) {
                if (timer <= 0.0f) {
                    f32 nx = *(f32*)(arg0 + 0x7A4);
                    f32 ny = *(f32*)(arg0 + 0x7A8);
                    f32 nz = *(f32*)(arg0 + 0x7AC);
                    f32 dot = (nz * vz) + ((nx * vx) + (ny * vy));
                    *(f32*)(arg0 + 0x844) = *(f32*)(arg0 + 0x844) - (nx * dot);
                    *(f32*)(arg0 + 0x848) = *(f32*)(arg0 + 0x848) - (ny * dot);
                    *(f32*)(arg0 + 0x84C) = *(f32*)(arg0 + 0x84C) - (nz * dot);
                    CharacterResetGroundState(arg0, 0, 0);
                }
            }
        }
    }
}

// 0x8005B0B8
// Turns the object's orientation (quat at obj+0x4 -> +0xC) toward the target quat at +0x738.
// Snaps when the angle is tiny or near pi; otherwise slerps by dt (slowed for big up-vector turns).
void CharacterTurnToTargetQuat(u8* arg0, f32 farg0) {
    f32 dt = farg0;
    u8* q = *(u8**)(arg0 + 0x4);
    f32 dot = *(f32*)(q + 0x18) * *(f32*)(arg0 + 0x744) +
              (*(f32*)(q + 0x14) * *(f32*)(arg0 + 0x740) +
               (*(f32*)(q + 0xC) * *(f32*)(arg0 + 0x738) + *(f32*)(q + 0x10) * *(f32*)(arg0 + 0x73C)));
    if (dot > lbl_805FD304) dot = lbl_805FD304;
    f32 ang = (f32)fn_8033F1F4((f64)dot);
    if (ang <= lbl_805FD3C4 || ang >= lbl_805FD3C8) {
        // already aligned (or exactly opposite): copy the target
        q = *(u8**)(arg0 + 0x4);
        *(f32*)(q + 0xC) = *(f32*)(arg0 + 0x738);
        *(f32*)(q + 0x10) = *(f32*)(arg0 + 0x73C);
        *(f32*)(q + 0x14) = *(f32*)(arg0 + 0x740);
        *(f32*)(q + 0x18) = *(f32*)(arg0 + 0x744);
        if (ang > lbl_805FD3CC && ang < lbl_805FD3D0) {
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
        }
        *(u32*)(arg0 + 0x838) &= 0xEFFFFFFFu;
        return;
    }
    q = *(u8**)(arg0 + 0x4);
    f32 dx = *(f32*)(q + 0xC) - *(f32*)(arg0 + 0x738);
    f32 dy = *(f32*)(q + 0x10) - *(f32*)(arg0 + 0x73C);
    f32 dz = *(f32*)(q + 0x14) - *(f32*)(arg0 + 0x740);
    f32 dw = *(f32*)(q + 0x18) - *(f32*)(arg0 + 0x744);
    if (dw * dw + (dz * dz + (dx * dx + dy * dy)) > lbl_805FD370) {
        // orientation still changing: flag the object dirty
        *(u32*)(q + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    }
    if (*(u32*)(arg0 + 0x838) & 0x40000) {
        Vec3 a = QuatGetAxisY((const Quat*)(*(u8**)(arg0 + 0x4) + 0xC));
        Vec3 b = QuatGetAxisY((const Quat*)(arg0 + 0x738));
        f32 d = a.z * b.z + (a.x * b.x + a.y * b.y);
        f32 len1 = SqrtPos(a.z * a.z + (a.x * a.x + a.y * a.y));
        f32 len2 = SqrtPos(b.z * b.z + (b.x * b.x + b.y * b.y));
        f32 den = len1 * len2;
        f32 turn = lbl_805FD300;
        if (!(den <= lbl_805FD300)) {
            f32 c = d / den;
            if (c < lbl_805FD308) c = lbl_805FD308;
            else if (c > lbl_805FD304) c = lbl_805FD304;
            turn = lbl_805FD30C * (f32)fn_8033F1F4((f64)c);
        }
        if (turn > lbl_805FD368) {
            dt = dt / (lbl_805FD3D4 * turn);
        }
    }
    f32 out[4];
    fn_80145F9C(out, (f32*)(*(u8**)(arg0 + 0x4) + 0xC), (f32*)(arg0 + 0x738), dt);
    q = *(u8**)(arg0 + 0x4);
    *(f32*)(q + 0xC) = out[0];
    *(f32*)(q + 0x10) = out[1];
    *(f32*)(q + 0x14) = out[2];
    *(f32*)(q + 0x18) = out[3];
}

// 0x8005B4A4
// Angle between two vectors, scaled to 0..2 (acos(dot / (|a| |b|)) * 2/pi). Returns 0 when a length is 0.
f32 Vec3AngleBetween(const Vec3* a, const Vec3* b) {
    f32 ax = a->x, ay = a->y, az = a->z;
    f32 la2 = az * az + (ax * ax + ay * ay);
    f32 la = 0.0f;
    if (la2 > 0.0f) la = sqrtf(la2);  // original: frsqrte with two Newton steps
    f32 bx = b->x, by = b->y, bz = b->z;
    f32 lb2 = bz * bz + (bx * bx + by * by);
    f32 lb = 0.0f;
    if (lb2 > 0.0f) lb = sqrtf(lb2);
    f32 denom = la * lb;
    if (denom <= 0.0f) return 0.0f;
    f32 c = (az * bz + (ax * bx + ay * by)) / denom;
    f32 v = c;
    if (c < -1.0f) v = -1.0f;
    else if (c > 1.0f) v = 1.0f;
    f32 w = v;
    if (v < -1.0f) w = -1.0f;
    else if (v > 1.0f) w = 1.0f;
    return 0.63661975f * (f32)fn_8033F1F4((f64)w);
}
}

// 0x8005B648
extern "C" void CharacterSetTurningRate(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x9DC) = f1;
}

extern "C" {
// 0x8005B650
// Turns the character to face the (x, y) direction `dir` (z is zeroed and the vector
// normalized in place). A direction shorter than 0.1 resets the facing quaternion at +0x738 to
// identity. Otherwise the quaternion is built with fn_801458B0 from dir and an up/look vector
// (the camera look vector at +0x7A4 when flag bit 0x08000000 and the slot-0x4C virtual or
// def flag 0x20 say so, else +Z) and renormalized. With `now` the quaternion is copied to the
// def object (+4, +0xC..0x18) and its update flags set, else the 0x10000000 flag is raised.
void CharacterFaceDirection(Character* c, const Vec3* dirIn, BOOL now) {
    u8* p = (u8*)c;
    Vec3* dir = (Vec3*)dirIn;
    typedef s32 (*SlotFn)(void*);
    f32 zero = lbl_805FD300;
    f32 one = lbl_805FD304;
    f32 x = dir->x;
    f32 y = dir->y;
    dir->z = zero;
    f32 len2 = zero * zero + (x * x + y * y);
    if (len2 < lbl_805FD3D8) {
        *(f32*)(p + 0x738) = zero;
        *(f32*)(p + 0x73C) = zero;
        *(f32*)(p + 0x740) = zero;
        *(f32*)(p + 0x744) = one;
    } else {
        f32 nx, ny, nz;
        if (zero == len2) {
            nx = zero; ny = zero; nz = zero;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            nx = x * inv; ny = y * inv; nz = zero * inv;
        }
        dir->x = nx;
        dir->y = ny;
        dir->z = nz;
        s32 useLook = 0;
        if (*(u32*)(p + 0x838) & 0x08000000) {
            if ((*(SlotFn*)(*(u8**)p + 0x4C))(p) != 0 || (*(u32*)(*(u8**)(p + 4) + 0x1C) & 0x20)) useLook = 1;
        }
        if (useLook) {
            f32 half = lbl_805FD368;
            f32 vx = *(f32*)(p + 0x7A4);
            f32 vy = *(f32*)(p + 0x7A8);
            f32 vz = *(f32*)(p + 0x7AC);
            if (vz < half) {
                vz = half;
                f32 l2 = half * half + (vx * vx + vy * vy);
                if (lbl_805FD300 == l2) {
                    vx = lbl_805FD300; vy = lbl_805FD300; vz = lbl_805FD300;
                } else {
                    f32 inv = 1.0f / sqrtf(l2);
                    vx = vx * inv; vy = vy * inv; vz = half * inv;
                }
            }
            if ((*(SlotFn*)(*(u8**)p + 0x4C))(p) == 0) {
                f32 a = vx + lbl_805FD300;
                f32 b = vy + lbl_805FD300;
                f32 d = vz + lbl_805FD304;
                vx = a * lbl_805FD368;
                vy = b * lbl_805FD368;
                vz = d * lbl_805FD368;
            }
            f32 dx = dir->x;
            f32 dy = dir->y;
            f32 dz = dir->z;
            f32 t0 = dy * vz - dz * vy;
            f32 t1 = dz * vx - dx * vz;
            f32 t2 = dx * vy - dy * vx;
            dir->x = vy * t2 - vz * t1;
            dir->y = vz * t0 - vx * t2;
            dir->z = vx * t1 - vy * t0;
            f32 v[3] = { vx, vy, vz };
            fn_801458B0((f32*)(p + 0x738), &dir->x, v);
        } else {
            f32 v[3];
            v[0] = lbl_805FD300;
            v[1] = lbl_805FD300;
            v[2] = lbl_805FD304;
            fn_801458B0((f32*)(p + 0x738), &dir->x, v);
        }
        f32 qx = *(f32*)(p + 0x738);
        f32 qy = *(f32*)(p + 0x73C);
        f32 qz = *(f32*)(p + 0x740);
        f32 qw = *(f32*)(p + 0x744);
        f32 q2 = qw * qw + (qz * qz + (qx * qx + qy * qy));
        f32 inv = 1.0f / sqrtf(q2);
        *(f32*)(p + 0x738) = qx * inv;
        *(f32*)(p + 0x73C) = qy * inv;
        *(f32*)(p + 0x740) = qz * inv;
        *(f32*)(p + 0x744) = qw * inv;
    }
    if (now) {
        u8* def = *(u8**)(p + 4);
        *(u32*)(p + 0x838) &= 0xEFFFFFFFu;
        *(u32*)(def + 0x20) |= 0x8000;
        def = *(u8**)(p + 4);
        *(u32*)(def + 0x20) |= 0x10000000;
        def = *(u8**)(p + 4);
        *(u32*)(def + 0x20) |= 0x4000;
        def = *(u8**)(p + 4);
        *(u32*)(def + 0x20) |= 0x10000000;
        def = *(u8**)(p + 4);
        *(f32*)(def + 0xC) = *(f32*)(p + 0x738);
        *(f32*)(def + 0x10) = *(f32*)(p + 0x73C);
        *(f32*)(def + 0x14) = *(f32*)(p + 0x740);
        *(f32*)(def + 0x18) = *(f32*)(p + 0x744);
    } else {
        *(u32*)(p + 0x838) |= 0x10000000u;
    }
}

// 0x8005BAD4
// mode 1: character leaves the ground (clears ground state, fires the "step off" triggers).
// mode 0: character lands (stores landing position, sends the landing event, idles if it fell far).
// Does nothing if the state (+0x78C) already equals the mode, unless `force` is set.
void CharacterResetGroundState(u8* ch, s32 mode, s32 force) {
    if (mode == 1) {
        if (*(s32*)(ch + 0x78C) == 1 && force == 0) return;
        *(u32*)(ch + 0x838) &= 0xF7FFFFFF;
        s32 prevHandle = *(s32*)(ch + 0x7B0);
        u8* prev = (u8*)EntityHandle_Resolve(&prevHandle, 0);
        if (prev != NULL) {
            if (*(s32*)(prev + 0x8C) == 0) {
                *(s32*)(ch + 0x790) = 1;
                *(u32*)(ch + 0x838) |= 0x02000000;
            }
            u8* extra = *(u8**)(prev + 0x9C);
            if (extra != NULL && ((*(u32*)(extra + 0xA4) >> 27) & 0xF)) {
                TriggerDoAction(extra + 0xA4, ch, prev);
            }
            if ((*(u32*)(prev + 0x74) >> 27) & 0xF) {
                TriggerDoAction(prev + 0x74, ch, prev);
            }
        }
        f32 zero = lbl_805FD300;
        f32 one = lbl_805FD304;
        *(s32*)(ch + 0x7B4) = 0;
        u8* info = *(u8**)(ch + 0x4);
        *(s32*)(ch + 0x7B0) = gInvalidEntityHandle;
        *(f32*)(ch + 0x7B8) = zero;
        *(f32*)(ch + 0x7BC) = zero;
        *(f32*)(ch + 0x7C0) = zero;
        *(f32*)(ch + 0x7C4) = zero;
        *(f32*)(ch + 0x7C8) = zero;
        *(f32*)(ch + 0x7CC) = zero;
        *(f32*)(ch + 0x7D0) = one;
        *(f32*)(ch + 0x7A4) = zero;
        *(f32*)(ch + 0x7A8) = zero;
        *(f32*)(ch + 0x7AC) = one;
        *(s32*)(ch + 0x78C) = 1;
        *(u32*)(ch + 0x794) = gEngineFrameCounter;
        *(f32*)(ch + 0x798) = *(f32*)(info + 0x0);
        *(f32*)(ch + 0x79C) = *(f32*)(info + 0x4);
        *(f32*)(ch + 0x7A0) = *(f32*)(info + 0x8);
    } else if (mode == 0) {
        if (*(s32*)(ch + 0x78C) == 0 && force == 0) return;
        f32 x = *(f32*)(ch + 0x850) + *(f32*)(ch + 0x844);
        f32 y = *(f32*)(ch + 0x854) + *(f32*)(ch + 0x848);
        f32 z = *(f32*)(ch + 0x858) + *(f32*)(ch + 0x84C);
        *(f32*)(ch + 0x764) = x;
        *(u32*)(ch + 0x838) |= 0x08000000;
        *(f32*)(ch + 0x768) = y;
        *(f32*)(ch + 0x76C) = z;
        *(s32*)(ch + 0x78C) = 0;
        EventSend(gEventMgr, ch, ch, 0x8EABF5ECu, 0, 0, 1, 0);
        if (*(u32*)(*(u8**)(ch + 0x4) + 0x1C) & 0x20) {
            if ((*(u32*)(ch + 0x838) & 0x800) &&
                (*(f32*)(ch + 0x7A0) - *(f32*)(*(u8**)(ch + 0x4) + 0x8)) > lbl_805FD3DC) {
                // fell far enough: restart the idle action (first word of the object at +0xA4)
                CharacterStartIdleAction(**(ScriptCtx***)(ch + 0xA4));
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(ObjIntFn*)(*(u8**)ch + 0x18))(ch, 2);
                ScopedLockDtor(&lock, -1);
            }
            *(u8*)(ch + 0xBDD) = 0;
        }
        u32 flags = *(u32*)(ch + 0x838);
        if (flags & 0x800) {
            *(u32*)(ch + 0x838) = flags & 0xFFFFF7FF;
            fn_801BBAC0(**(u8***)(ch + 0xA4), 0xB4843570, 0, 0);
        }
    }
}

// 0x8005BD80
// Picks the nearer of the two candidates in the world state (+0x10 and +0x14) to the point at
// p+0x4 (squared distance) and stores it at p+0x6BC. Falls back to whichever one exists.
void CharacterBase_PickNearestTarget(u8* p) {
    u8* ws = *(u8**)gWorldState;
    u8* c = *(u8**)(ws + 0x14);
    u8* b;
    u8* pa;
    u8* pb;
    u8* pc;
    f32 bx, by, bz, cx, cy, cz, db, dc;

    if (c == 0) {
        *(void**)(p + 0x6BC) = *(void**)(ws + 0x10);
        return;
    }
    b = *(u8**)(ws + 0x10);
    if (b == 0) {
        *(u8**)(p + 0x6BC) = c;
        return;
    }
    pa = *(u8**)(p + 0x4);
    pb = *(u8**)(b + 0x4);
    pc = *(u8**)(c + 0x4);
    bx = *(f32*)(pb + 0x0) - *(f32*)(pa + 0x0);
    by = *(f32*)(pb + 0x4) - *(f32*)(pa + 0x4);
    bz = *(f32*)(pb + 0x8) - *(f32*)(pa + 0x8);
    cx = *(f32*)(pc + 0x0) - *(f32*)(pa + 0x0);
    cy = *(f32*)(pc + 0x4) - *(f32*)(pa + 0x4);
    cz = *(f32*)(pc + 0x8) - *(f32*)(pa + 0x8);
    db = (bz * bz) + ((bx * bx) + (by * by));
    dc = (cz * cz) + ((cx * cx) + (cy * cy));
    if (db < dc) {
        *(u8**)(p + 0x6BC) = b;
    } else {
        *(u8**)(p + 0x6BC) = c;
    }
}

// 0x8005BE5C
// Tail call of virtual slot 0x98 with (obj, 0); the return type is not known (vtable entry only).
s32 CharacterBase_PlayAnimDefault(u8* p) {
    return (*(s32 (**)(void*, s32))(*(u8**)p + 0x98))(p, 0);
}

// 0x8005C020
// Builds a 3x4 matrix (rotation from the quaternion at +0xC..+0x18, translation from +0..+8) of
// the idx-th bone record of the skeleton data and writes it to outMtx.
void SkeletonGetBoneMtx(u8* skel, s32 idx, u8* outMtx) {
    u8* data = *(u8**)(skel + 0x14);
    u8* rec = data + *(s32*)(data + 0x8) + idx * *(s32*)(data + 0x18);
    f32 qx = *(f32*)(rec + 0xC);
    f32 qy = *(f32*)(rec + 0x10);
    f32 qz = *(f32*)(rec + 0x14);
    f32 qw = *(f32*)(rec + 0x18);
    f32 x2 = 2.0f * qx;
    f32 z2 = 2.0f * qz;
    f32 y2 = 2.0f * qy;
    f32 xx = x2 * qx;
    f32 zz = z2 * qz;
    f32 yy = y2 * qy;
    f32 xw = x2 * qw;
    f32 zy = z2 * qy;
    *(f32*)(outMtx + 0x14) = zy + xw;
    *(f32*)(outMtx + 0x0)  = 1.0f - (yy + zz);
    *(f32*)(outMtx + 0x10) = 1.0f - (xx + zz);
    *(f32*)(outMtx + 0x1C) = zy - xw;
    f32 yw = y2 * qw;
    f32 zx = z2 * qx;
    *(f32*)(outMtx + 0x20) = 1.0f - (xx + yy);
    f32 zw = z2 * qw;
    *(f32*)(outMtx + 0x8)  = zx - yw;
    *(f32*)(outMtx + 0x18) = zx + yw;
    f32 yx = y2 * qx;
    *(f32*)(outMtx + 0x4)  = yx + zw;
    *(f32*)(outMtx + 0xC)  = yx - zw;
    *(f32*)(outMtx + 0x24) = *(f32*)(rec + 0x0);
    *(f32*)(outMtx + 0x28) = *(f32*)(rec + 0x4);
    *(f32*)(outMtx + 0x2C) = *(f32*)(rec + 0x8);
}
}

// 0x8005C148
// Address of entry a4 in the 0x30-byte table at +0x4.
extern "C" u8* SkeletonGetBone(u8* a3, s32 a4) {
    u8* table = *(u8**)(a3 + 0x4);
    return table + (u32)a4 * 0x30u;
}

extern "C" {
// 0x8005C158
// Normalizes vector v into out.
void Vec3NormalizeInto(Vec3* out, const Vec3* v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 inv = 1.0f / sqrtf((z * z) + ((x * x) + (y * y)));

    out->x = x * inv;
    out->y = y * inv;
    out->z = z * inv;
}

// 0x8005C1CC
// Scales the four floats of q by s into out.
void QuatScale(f32* out, f32* q, f32 s) {
    out[0] = q[0] * s;
    out[1] = q[1] * s;
    out[2] = q[2] * s;
    out[3] = q[3] * s;
}

// 0x8005C204
// Inverts a 3x4 matrix made of a (possibly scaled) rotation: transposes the 3x3 part, divides each
// row by its squared length and rotates the negated translation into the new frame.
void Mtx34Invert(u8* out, u8* in) {
    f32 m0 = *(f32*)(in + 0x0);
    f32 m1 = *(f32*)(in + 0x4);
    f32 m3 = *(f32*)(in + 0xC);
    f32 m4 = *(f32*)(in + 0x10);
    f32 m5 = *(f32*)(in + 0x14);
    f32 m6 = *(f32*)(in + 0x18);
    f32 m7 = *(f32*)(in + 0x1C);
    f32 m2 = *(f32*)(in + 0x8);
    f32 m8 = *(f32*)(in + 0x20);
    f32 n1 = m5 * m5 + (m3 * m3 + m4 * m4);
    f32 inv1 = 1.0f / n1;
    f32 n0 = m2 * m2 + (m0 * m0 + m1 * m1);
    f32 inv0 = 1.0f / n0;
    f32 o3 = m1 * inv1;
    f32 o4 = m4 * inv1;
    f32 o0 = m0 * inv0;
    f32 o1 = m3 * inv0;
    f32 o5 = m7 * inv1;
    f32 o2 = m6 * inv0;
    f32 n2 = m8 * m8 + (m6 * m6 + m7 * m7);
    f32 inv2 = 1.0f / n2;
    f32 o7 = m5 * inv2;
    f32 o6 = m2 * inv2;
    f32 o8 = m8 * inv2;
    *(f32*)(out + 0x00) = o0;
    *(f32*)(out + 0x04) = o1;
    *(f32*)(out + 0x08) = o2;
    *(f32*)(out + 0x0C) = o3;
    *(f32*)(out + 0x10) = o4;
    *(f32*)(out + 0x14) = o5;
    *(f32*)(out + 0x18) = o6;
    *(f32*)(out + 0x1C) = o7;
    *(f32*)(out + 0x20) = o8;
    f32 t0 = -*(f32*)(in + 0x24);
    f32 t1 = -*(f32*)(in + 0x28);
    f32 t2 = -*(f32*)(in + 0x2C);
    *(f32*)(out + 0x24) = o6 * t2 + (o0 * t0 + o3 * t1);
    *(f32*)(out + 0x28) = o7 * t2 + (o1 * t0 + o4 * t1);
    *(f32*)(out + 0x2C) = o8 * t2 + (o2 * t0 + o5 * t1);
}

// 0x8005C480
// Object death/despawn: frees the linked db entry (+0xA00), releases +0x8C, sends the death event,
// notifies the owner (+0xF8) once, spawns the death effect, plays the death sound, clears flag bits,
// and runs the virtual slot 6 (cleanup) under a scoped lock unless flag 0x04000000 is set.
void CharacterBase_Die(u8* arg0) {
    if ((*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 3) == 0) return;
    if (gObjDb != NULL) {
        void* entry = *(void**)(arg0 + 0xA00);
        if (entry != NULL) {
            ObjDbReleasePath(gObjDb, entry, 0.0f, 0.0f);  // f1/f2 are leftovers in the asm: pass 0
            *(void**)(arg0 + 0xA00) = NULL;
        }
    }
    void* rel = *(void**)(arg0 + 0x8C);
    if (rel != NULL) {
        fn_801B1778(rel, 0);
    }
    EventSend(gEventMgr, arg0, arg0, 0x233E0AD4u, 0, 0, 1, 0);
    if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x40000)) {
        u32 owner = *(u32*)(arg0 + 0xF8);
        if (owner != 0) {
            EventSendTo(gEventMgr, owner, arg0, 0x73B5A74Eu, 0, 0);
        }
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x40000;
    }
    u8** handle = NULL;
    u32 effect = *(u32*)(*(u8**)(arg0 + 0x9C) + 0x1E8);
    if (effect != 0) {
        f32 pos[4];
        pos[0] = *(f32*)(arg0 + 0x18);
        pos[1] = *(f32*)(arg0 + 0x1C);
        pos[2] = *(f32*)(arg0 + 0x20);
        pos[3] = lbl_805FD300;
        SpawnEffectAt(gParticleEffectMgr, effect, pos, (u8**)&handle);
    }
    if (handle != NULL) {
        u8* target = *handle;
        if (target != NULL) {
            *(s32*)target = 0;
            *handle = NULL;
        }
    }
    void* snd = *(void**)(*(u8**)(arg0 + 0x9C) + 0x1F8);
    if (snd != NULL) {
        PlaySoundAt((u8*)snd, 0, (u8*)(*(void**)(arg0 + 0x4)), 0);
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= 0xFFDFFFFFu;
    if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        typedef void (*DeathFn)(void*, s32);
        (*(DeathFn*)(*(u8**)arg0 + 0x18))(arg0, 2);
        ScopedLockDtor(&lock, -1);
    }
    *(f32*)(*(u8**)(arg0 + 0x4) + 0x24) = lbl_805FD300;
}

// 0x8005C664
// Scales the 3D vector at +0x850 (x, y, z) to unit length and multiplies it by a1.
// The asm uses frsqrte with two Newton steps; this uses 1/sqrtf, equal to float precision.
void SetKnockbackSpeed(void* a0, f32 a1) {
    u8* p = (u8*)a0;
    f32 x = *(f32*)(p + 0x850);
    f32 y = *(f32*)(p + 0x854);
    f32 z = *(f32*)(p + 0x858);
    f32 lenSq = (z * z) + ((x * x) + (y * y));
    f32 nx = 0.0f;
    f32 ny = 0.0f;
    f32 nz = 0.0f;
    if (lenSq != lbl_805FD300) {
        f32 inv = 1.0f / sqrtf(lenSq);
        nx = x * inv;
        ny = y * inv;
        nz = z * inv;
    }
    *(f32*)(p + 0x850) = nx * a1;
    *(f32*)(p + 0x854) = ny * a1;
    *(f32*)(p + 0x858) = nz * a1;
}

// 0x8005C724
// Adds a knockback push of the given strength along the entity's current velocity direction
// (+0x850..0x858), when the velocity is longer than ~0.7 units.
void AmplifyKnockback(u32 /*0x2E*/ a0, f32 a1) {
    u8* p = (u8*)(uintptr_t)a0;
    f32 vx = *(f32*)(p + 0x850);
    f32 vy = *(f32*)(p + 0x854);
    f32 vz = *(f32*)(p + 0x858);
    f32 len2 = vz * vz + (vx * vx + vy * vy);
    if (len2 > 0.5f) {
        f32 nx = 0.0f, ny = 0.0f, nz = 0.0f;
        if (len2 != 0.0f) {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            nx = vx * inv;
            ny = vy * inv;
            nz = vz * inv;
        }
        f32 px = nx * a1;
        f32 py = ny * a1;
        f32 pz = nz * a1;
        *(f32*)(p + 0x850) = *(f32*)(p + 0x850) + px;
        *(f32*)(p + 0x854) = *(f32*)(p + 0x854) + py;
        *(f32*)(p + 0x858) = *(f32*)(p + 0x858) + pz;
    }
}
}

// 0x8005C814
s32 GetLastHitstunTaken(u32 a3) {
    return *(s32*)(Obj(a3) + 0x600);
}

// 0x8005C81C
f32 GetLastDamageAmountTaken(u32 a3) {
    return *(f32*)(Obj(a3) + 0x604);
}

// 0x8005C824
s32 GetLastDamageTypeTaken(u32 a3) {
    return *(s32*)(Obj(a3) + 0x608);
}

extern "C" {
// 0x8005C82C
// True when one of the two players' entities is playing the given anim def, is closer than 4 units
// and is facing (positive dot with its Y axis) the vector towards this entity.
u32 /*0x06*/ AmIThreatenedByPlayersAnimDef(u32 /*0x2E*/ a0, u32 a1) {
    u8* self = (u8*)(uintptr_t)a0;
    for (s32 i = 0; i < 2; i++) {
        u8* other = *(u8**)(*(u8**)gWorldState + i * 4 + 0x10);
        if (other == NULL || a1 != GetCurAnimDef((u32)(uintptr_t)other)) continue;  // lint:ok header takes u32
        u8* mine = *(u8**)(self + 4);
        u8* theirs = *(u8**)(other + 4);
        f32 dx = *(f32*)(mine + 0) - *(f32*)(theirs + 0);
        f32 dy = *(f32*)(mine + 4) - *(f32*)(theirs + 4);
        f32 dz = *(f32*)(mine + 8) - *(f32*)(theirs + 8);
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = 0.0f;
        if (len2 > 0.0f) len = sqrtf(len2);
        if (len >= 4.0f) continue;
        Vec3 axis = QuatGetAxisY((const Quat*)(theirs + 0xC));
        if (dx * axis.x + dy * axis.y + dz * axis.z > 0.0f) return 1;
    }
    return 0;
}

// 0x8005C9E4
// Deleting destructor: releases the object at +0x898 (OwnedMonster_Delete -1), base cleanup, frees if del > 0.
u8* CharacterBase_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        OwnedMonster_Delete(arg0 + 0x898, -1);
        Entity_Dynamic_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8005CA4C
// Sets three floats in lbl_803C54D4, then tail-calls __construct_array on gCollisionRefPoints with fn_80052638.
void CollisionRefPoints_StaticInit(void) {
    *(f32*)(lbl_803C54D4 + 0x0) = lbl_805FD300;
    *(f32*)(lbl_803C54D4 + 0x4) = lbl_805FD304;
    *(f32*)(lbl_803C54D4 + 0x8) = lbl_805FD300;
    __construct_array(gCollisionRefPoints, (void (*)(void))fn_80052638, (void (*)(void*, s32))0, 0xC, 4);
}

// 0x8005CA88
// Constructor: runs the base constructor, installs the vtable and, if the object has a
// definition at +4, sets flag 8 in its +0x1C and byte 3 at +0x34.
u8* Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset) {
    Entity_Game_Construct(p, type, rec, reset);
    u8* def = *(u8**)(p + 0x4);
    *(void**)p = gEntityDynamicVtable;
    if (def != NULL) {
        *(s32*)(def + 0x1C) = *(s32*)(def + 0x1C) | 8;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 3;
    }
    return p;
}

// 0x8005CAE8
// Destructor wrapper: runs the base destructor (GameEntity_Delete, no delete), then frees p when
// del > 0. Returns p.
u8* Entity_Dynamic_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8005CB40
void Entity_Dynamic_Update(u8* arg0, f32 farg0, s32 arg1) {
    if (*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 1) {
        AttachedEffects_Update(arg0 + 0x94, arg0);
        GameEntity_Update(arg0, farg0);  // fmr f1, f31
    }
}
}

// 0x8005CBA0
extern "C" void Entity_Dynamic_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

extern "C" {
// 0x8005CBA4
// Sets the record {a, b, a} from two constants.
void fn_8005CBA4(void) {
    f32 a = lbl_805FD3E8;
    f32 b = lbl_805FD3EC;
    *(f32*)(lbl_803C54E0 + 0x0) = a;
    *(f32*)(lbl_803C54E0 + 0x4) = b;
    *(f32*)(lbl_803C54E0 + 0x8) = a;
}

// 0x8005CBC4
// Picks a slot in the 16-entry table (0x18-byte records, float at +0x10): the first free one
// (value 0), else the last one whose value is below 100.
u8* AiSteerPoint_Alloc(void) {
    f32 zero = lbl_805FD3F0;
    f32 limit = lbl_805FD3F4;
    u8* p = gAiSteerPoints;
    s32 best = 0;
    for (s32 i = 0; i < 16; i++) {
        f32 v = *(f32*)(p + 0x10);
        if (zero == v) {
            return gAiSteerPoints + i * 0x18;
        }
        if (v < limit) {
            best = i;
        }
        p += 0x18;
    }
    return gAiSteerPoints + best * 0x18;
}

// 0x8005CC30
// Constructor: base ctor, set vtable, reset the slot tables at +0xA04 (8 x 0x20), +0xB04 (4 x 0x20)
// and the colour tables at +0xBA0 (11 x 4), then flag the linked object at +4.
u8* Entity_Enemy_Construct(u8* p, s32 a, u8* b, s32 c) {
    ExperimentMachine_Construct(p, a, b, c);
    *(void**)p = gEntityEnemyVtable;
    for (int i = 0; i < 8; i++) ResetColorSlot(p + 0xa04 + i * 0x20);
    for (int i = 0; i < 4; i++) ResetColorSlot(p + 0xb04 + i * 0x20);
    for (int i = 0; i < 11; i++) ResetColor4(p + 0xba0 + i * 4);
    *(u8*)(p + 0xbd5) = 0;
    *(u16*)(p + 0xbd6) = 0xffff;
    *(u8*)(p + 0xbd4) = 0;
    u8* link = *(u8**)(p + 4);
    if (link) {
        *(u32*)(link + 0x1c) |= 0x20;
        *(u8*)(*(u8**)(p + 4) + 0x34) = 5;
    }
    *(s32*)(p + 0xc28) = 0;
    return p;
}

// 0x8005D3C4
// Resets the effect state (colours, timers, flags), seeds two default priority entries and slot
// keys, activates entries with positive priority, then continues in the base init.
void AiCharacter_Reset(u8* p, s32 a, s32 b) {
    f32 zero = lbl_805FD3F0;
    *(f32*)(p + 0xbd8) = zero;
    *(u8*)(p + 0xc20) = 0;
    *(u8*)(p + 0xba4) = 0xff;
    *(u8*)(p + 0xba0) = 0xff;
    *(u8*)(p + 0xba8) = 0xff;
    *(s32*)(p + 0xc2c) = 0;
    *(s32*)(p + 0xc34) = 0;
    *(s32*)(p + 0xc30) = 0;
    *(s32*)(p + 0xc38) = 0;
    *(u16*)(p + 0xbd6) = 0xffff;
    *(u8*)(p + 0xb84) = 0;
    *(u8*)(p + 0xb85) = 0;
    *(u8*)(p + 0xb86) = 0;
    *(u8*)(p + 0xbdc) = 0;
    *(u8*)(p + 0xbdd) = 0;
    *(u32*)(p + 0xa08) &= 0xffffffc7u;
    *(u8*)(p + 0xbac) = 0xff;
    *(u8*)(p + 0xbbc) = 0xff;
    *(u8*)(p + 0xbb0) = 0xff;
    *(u8*)(p + 0xbc0) = 0xff;
    *(u8*)(p + 0xbb4) = 0xff;
    *(u8*)(p + 0xbc4) = 0xff;
    *(u8*)(p + 0xbb8) = 0xff;
    *(u8*)(p + 0xbc8) = 0xff;
    *(s32*)(p + 0xbcc) = 0;
    *(u16*)(p + 0xbd2) = 0xffff;
    *(u8*)(p + 0xbd0) = 0;
    *(u8*)(p + 0xbd1) = 0;
    CharacterSetTurningRate(p, lbl_805FD3F8);
    zero = lbl_805FD3F0;
    *(f32*)(p + 0xb94) = zero;
    *(f32*)(p + 0xb98) = zero;
    *(f32*)(p + 0xb9c) = zero;
    u8* target = (*(GetFn*)(*(u8**)p + 0xc))(p);
    if (target) {
        target = (*(GetFn*)(*(u8**)p + 0xc))(p);
        *(f32*)(target + 0x30) = lbl_805FD3F0;
    }
    memset(p + 0xbe0, 0, 0x40);
    ClaimSlot(p, 0x43c53070u);
    ClaimSlot(p, 0x8ad3ca22u);
    memset(p + 0xa04, 0, 0x100);
    memset(p + 0xb04, 0, 0x80);
    InsertEntry(p, 0x7c498ed2u, lbl_805FD3FC);
    InsertEntry(p, 0x183384ffu, lbl_805FD400);
    f32 z = lbl_805FD3F0;
    for (int i = 0; i < 4; i++) {
        if (*(f32*)(p + i * 0x20 + 0xb20) > z) AiCharacterInsertGoal(p, p + 0xb04 + i * 0x20);
    }
    if (*(s32*)(p + 0xa04) == 0x14db00b3) *(u8*)(p + 0xbdc) = 1;
    AiCharacterTrackWaypointNode(p);
    CharacterBase_Reset(p, a, b);
}

// 0x8005DB68
// When arg1 is set, clears the two slots at +0xC2C/+0xC34 (releasing the handle at +0xC34
// through EffectTable_FreeBeam) and clears the global current pointer if it is p. Returns the last result.
s32 AiCharacter_Deactivate(u8* p, s32 arg1) {
    CharacterBase_Deactivate(p, arg1);
    s32 r = 0; // CharacterBase_Deactivate returns nothing; leftover r3 is not modelled
    if (arg1 != 0) {
        if (*(u8**)lbl_805FB118 == p) {
            *(u8**)lbl_805FB118 = NULL;
        }
        u8* slot = p;
        for (s32 i = 0; i < 2; i++) {
            *(s32*)(slot + 0xC2C) = 0;
            u8* h = *(u8**)(slot + 0xC34);
            if (h != NULL) {
                // leftover r3 of the free is returned by the original
                r = ((s32 (*)(u8*, void*))EffectTable_FreeBeam)(gEffectTable, h);
                *(u8**)(slot + 0xC34) = NULL;
            }
            slot += 4;
        }
    }
    return r;
}

// 0x8005DC04
// Per-frame update of a character's action state (+0xA04): runs the handler for the current state
// hash until one accepts it (otherwise shifts the queued states at +0xA24.. down and retries),
// then hands over to the base update CharacterBase_Update.
void AiCharacter_Update(u8* p, f32 dt) {
    // r4 (a second argument) is only forwarded unchanged to CharacterBase_Update, which takes just (p, dt).
    if (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x04000000) {
        CharacterBase_Update(p, dt);
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (*(f32*)(p + i * 0x20 + 0xB20) > lbl_805FD3F0) {
            AiCharacterInsertGoal(p, p + 0xB04 + i * 0x20);
        }
    }
    for (;;) {
        s32 ok;
        switch (*(u32*)(p + 0xA04)) {
        case 0x7C498ED2u:
            ok = AiGoal_PickRandomWaypoint(p, p + 0xA04);
            break;
        case 0x84BA5FEEu: {
            u8* t = *(u8**)(p + 0xA18);
            if (t != NULL && (*(IntVFn*)(*(u8**)t + 0x4C))(t) == 0) {
                *(u8**)(p + 0xA14) = *(u8**)(p + 0xA18);
            } else {
                *(void**)(p + 0xA14) = AiCharacterFindNearestTarget(p);
            }
            u8* sel = *(u8**)(p + 0xA14);
            if (sel != NULL) {
                f32* pos = (*(PosVFn*)(*(u8**)sel + 0x44))(sel, p + 0x18, p);
                *(f32*)(p + 0xB88) = pos[0];
                *(f32*)(p + 0xB8C) = pos[1];
                *(f32*)(p + 0xB90) = pos[2];
                *(u32*)(p + 0xA08) = *(u32*)(p + 0xA08) | 8;
            }
            ok = 1;
            break;
        }
        case 0x7A6B66E7u:
            ok = AiGoal_FollowWaypoints(p, p + 0xA04);
            break;
        case 0x183384FFu:
            ok = AiGoal_PickWaypointTarget(p, p + 0xA04);
            break;
        case 0xCF423616u:
            ok = AiGoal_SteerToPoint(p, p + 0xA04);
            break;
        case 0x9A056FFEu: {
            u8* t = *(u8**)(p + 0xA18);
            if (t != NULL && (*(IntVFn*)(*(u8**)t + 0x4C))(t) == 0) {
                *(u8**)(p + 0xA14) = *(u8**)(p + 0xA18);
            } else {
                *(void**)(p + 0xA14) = AiCharacterFindNearestTarget(p);
            }
            u8* sel = *(u8**)(p + 0xA14);
            if (sel == NULL) {
                ok = 0;
            } else {
                f32* pos = (*(PosVFn*)(*(u8**)sel + 0x44))(sel, p + 0x18, p);
                *(f32*)(p + 0xB88) = pos[0];
                *(f32*)(p + 0xB8C) = pos[1];
                *(f32*)(p + 0xB90) = pos[2];
                *(u32*)(p + 0xA08) = *(u32*)(p + 0xA08) | 8;
                AiGoal_PickRandomWaypoint(p, p + 0xA04);
                ok = 1;
            }
            break;
        }
        case 0x14DB00B3u:
            if (*(u8*)(p + 0xBDC) != 0) {
                ok = AiGoal_PickWaypointTarget(p, p + 0xA04);
            } else {
                ok = 0;
            }
            break;
        case 0x4553808Cu: {
            u8* t = *(u8**)(p + 0xA18);
            if (t == NULL || (*(IntVFn*)(*(u8**)t + 0x4C))(t) != 0) {
                ok = 0;
            } else {
                u8* sel = (u8*)AiCharacterFindNearestTarget(p);
                *(u8**)(p + 0xA14) = sel;
                if (sel != NULL) {
                    u8* a = *(u8**)(sel + 0x4);
                    u8* b = *(u8**)(*(u8**)(p + 0xA18) + 0x4);
                    f32 r = *(f32*)(p + 0xA1C);
                    f32 d[3];
                    d[0] = *(f32*)(a + 0x0) - *(f32*)(b + 0x0);
                    d[1] = *(f32*)(a + 0x4) - *(f32*)(b + 0x4);
                    d[2] = *(f32*)(a + 0x8) - *(f32*)(b + 0x8);
                    if (d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]) < r * r && AiGoal_PickWaypointTarget(p, p + 0xA04) != 0) {
                        ok = 1;
                    } else {
                        u8* c = *(u8**)(*(u8**)(p + 0xA18) + 0x4);
                        *(f32*)(p + 0xB88) = *(f32*)(c + 0x0);
                        *(f32*)(p + 0xB8C) = *(f32*)(c + 0x4);
                        *(f32*)(p + 0xB90) = *(f32*)(c + 0x8);
                        *(u32*)(p + 0xA08) = *(u32*)(p + 0xA08) | 8;
                        ok = 1;
                    }
                } else {
                    ok = 1;
                }
            }
            break;
        }
        default:
            ok = 0;
            break;
        }
        if (ok != 0) break;
        // No handler took the state: shift the 7 queued entries (0x20 bytes each) down by one.
        u8* e = p;
        for (s32 n = 7; n != 0; n--) {
            *(u32*)(e + 0xA04) = *(u32*)(e + 0xA24);
            *(u32*)(e + 0xA08) = *(u32*)(e + 0xA28);
            *(u8*)(e + 0xA0C) = *(u8*)(e + 0xA2C);
            *(u8*)(e + 0xA0D) = *(u8*)(e + 0xA2D);
            *(u16*)(e + 0xA0E) = *(u16*)(e + 0xA2E);
            *(u16*)(e + 0xA12) = *(u16*)(e + 0xA32);
            *(u8*)(e + 0xA11) = *(u8*)(e + 0xA31);
            *(u8*)(e + 0xA10) = *(u8*)(e + 0xA30);
            *(u8**)(e + 0xA14) = *(u8**)(e + 0xA34);
            *(u8**)(e + 0xA18) = *(u8**)(e + 0xA38);
            *(u32*)(e + 0xA1C) = *(u32*)(e + 0xA3C);
            *(f32*)(e + 0xA20) = *(f32*)(e + 0xA40);
            e += 0x20;
        }
        *(f32*)(p + 0xB00) = lbl_805FD404;
        if (*(u32*)(p + 0xA04) == 0x14DB00B3u) {
            *(u8*)(p + 0xBDC) = 1;
        }
    }
    u8** link = *(u8***)(p + 0xC24);
    if (link != NULL) {
        u8* o = *link;
        *(u32*)(o + 0x8) = *(u32*)(o + 0x8) & 0xFFFFFFFDu;
    }
    AiCharacterTrackWaypointNode(p);
    CharacterBase_Update(p, dt);
}

// 0x8005E11C
// Forwards to Entity_Character_UpdateGroundContact (tail call).
void Entity_Enemy_UpdateGroundContact(u8* p) {
    Entity_Character_UpdateGroundContact(p);
}
}

// 0x8005E120
extern "C" u8* fn_8005E120(u8* a3) {
    return a3 + 0x18;
}

// 0x8005E128
extern "C" u8* fn_8005E128(u8* a3) {
    return a3 + 0x18;
}

extern "C" {
// 0x8005E130
// Looks up the current key (object at +0x9C of the record at +0x5C) in the 8-entry table at +0xBE0;
// returns 1 when the matching entry's flag is 0, otherwise forwards to CharacterBase_OnImpact.
s32 AiCharacter_OnImpact(u8* arg0, u8* arg1) {
    u8* p = *(u8**)(arg1 + 0x5c);
    if (p != NULL && (*(u32*)(*(u8**)(p + 0x4) + 0x1c) & 0x20)) {
        u8* obj = *(u8**)(p + 0x9c);
        u32 key = (obj != NULL) ? *(u32*)(obj + 0x8) : 0;
        u8 flag = 0;
        for (s32 i = 0; i < 8; i++) {
            if (*(u32*)(arg0 + 0xbe0 + i * 8) == key) {
                flag = *(u8*)(arg0 + 0xbe4 + i * 8);
                break;
            }
        }
        if (flag == 0) {
            return 1;
        }
    }
    return CharacterBase_OnImpact(arg0, arg1);
}

// 0x8005E1B8
// Tracks the waypoint-zone node nearest the object: refreshes the current (+0xBA0) and next
// (+0xBA4) node ids, and when the object reaches the current node fires the zone event and
// advances along the route.
void AiCharacterTrackWaypointNode(u8* p) {
    u32 zone = *(u16*)(*(u8**)(p + 0x4) + 0x30);

    *(u32*)(p + 0xA08) &= ~0x20u;
    if (*(u8*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + *(u16*)(*(u8**)(p + 0x4) + 0x30) * gZoneResourceSize + 0xC0) == 0)
        return;

    if (ZoneRef_IsLoaded(p + 0xBA0) == 0) {
        u8 tmp[4];
        ZoneSpheres_FindNearest(tmp, *(u8**)(p + 0x4), (s32)zone);
        *(u8*)(p + 0xBA0) = tmp[0];
        *(u8*)(p + 0xBA1) = tmp[1];
        *(u16*)(p + 0xBA2) = *(u16*)(tmp + 2);
        if (ZoneRef_IsLoaded(p + 0xBA0) != 0) {
            u8* node = WaypointRef_Resolve(p + 0xBA0);
            if (node != NULL) {
                f32 x = *(f32*)(node + 0x4);
                f32 y = *(f32*)(node + 0x8);
                f32 z = *(f32*)(node + 0xC);
                *(f32*)(p + 0xB94) = x;
                *(f32*)(p + 0xB98) = y;
                *(f32*)(p + 0xB9C) = z;
                *(f32*)(p + 0x9E8) = x;
                *(f32*)(p + 0x9EC) = y;
                *(f32*)(p + 0x9F0) = z;
            }
            *(u32*)(p + 0xA08) |= 0x10;
        } else {
            *(u32*)(p + 0xA08) &= ~0x10u;
        }
    }
    if (ZoneRef_IsLoaded(p + 0xBA4) == 0) {
        u8 tmp[4];
        ZoneSpheres_FindNearest(tmp, *(u8**)(p + 0x4), (s32)zone);
        *(u8*)(p + 0xBA4) = tmp[0];
        *(u8*)(p + 0xBA5) = tmp[1];
        *(u16*)(p + 0xBA6) = *(u16*)(tmp + 2);
    }
    if (ZoneRef_IsLoaded(p + 0xA0C) == 0) {
        *(u32*)(p + 0xA08) &= ~0x2u;
        *(u32*)(p + 0xA08) &= ~0x10u;
        return;
    }

    {
        u8* node = WaypointRef_Resolve(p + 0xBA0);
        if (node == NULL) return;
        {
            u8* tr = *(u8**)(p + 0x4);
            f32 dx = *(f32*)(node + 0x4) - *(f32*)(tr + 0x0);
            f32 dy = *(f32*)(node + 0x8) - *(f32*)(tr + 0x4);
            f32 dz = 0.0f;
            if (dz * dz + (dx * dx + dy * dy) < 0.01f) {
                EventSend(gEventMgr, p, NULL, kHashEventZoneNode, 0, 0, 0, 0);
                if (*(u8*)(p + 0xA0C) == *(u8*)(p + 0xBA0) && *(u8*)(p + 0xA0D) == *(u8*)(p + 0xBA1)) {
                    *(u32*)(p + 0xA08) |= 0x3;
                } else {
                    u8 cur[4];
                    u8 tgt[4];
                    u8 res[4];
                    u8 b1 = *(u8*)(p + 0xBA1);
                    u16 b2 = *(u16*)(p + 0xBA2);
                    *(u8*)(p + 0xBA4) = *(u8*)(p + 0xBA0);
                    *(u8*)(p + 0xBA5) = b1;
                    *(u16*)(p + 0xBA6) = b2;
                    cur[0] = *(u8*)(p + 0xA0C);
                    cur[1] = *(u8*)(p + 0xA0D);
                    *(u16*)(cur + 2) = *(u16*)(p + 0xA0E);
                    tgt[0] = *(u8*)(p + 0xBA0);
                    tgt[1] = *(u8*)(p + 0xBA1);
                    *(u16*)(tgt + 2) = *(u16*)(p + 0xBA2);
                    ZoneSpheres_MapIndexToZone(res, tgt, cur);
                    *(u8*)(p + 0xBA0) = res[0];
                    *(u8*)(p + 0xBA1) = res[1];
                    *(u16*)(p + 0xBA2) = *(u16*)(res + 2);
                    if (*(u8*)(p + 0xB84) == 2) *(u8*)(p + 0xB85) = 0;
                    if (ZoneRef_IsLoaded(p + 0xBA0) != 0) {
                        u8* n2 = WaypointRef_Resolve(p + 0xBA0);
                        if (n2 != NULL) {
                            f32 x = *(f32*)(n2 + 0x4);
                            f32 y = *(f32*)(n2 + 0x8);
                            f32 z = *(f32*)(n2 + 0xC);
                            *(f32*)(p + 0xB94) = x;
                            *(f32*)(p + 0xB98) = y;
                            *(f32*)(p + 0xB9C) = z;
                            *(f32*)(p + 0x9E8) = x;
                            *(f32*)(p + 0x9EC) = y;
                            *(f32*)(p + 0x9F0) = z;
                        }
                        *(u32*)(p + 0xA08) |= 0x10;
                    } else {
                        *(u32*)(p + 0xA08) &= ~0x10u;
                    }
                }
            }
        }
        if (*(u8*)(p + 0xA0C) != *(u8*)(p + 0xBA0) || *(u8*)(p + 0xA0D) != *(u8*)(p + 0xBA1)) {
            *(u32*)(p + 0xA08) &= ~0x2u;
        }
    }
}

// 0x8005E514
// Picks a random entry from the table at +0xBA0 into arg1 while the flags at +0xA08 ask for it.
s32 AiGoal_PickRandomWaypoint(u8* arg0, u8* arg1) {
    u8* ws = *(u8**)gWorldState;
    u8* zone = *(u8**)(ws + 0x1A4) + (s32)(*(u16*)(*(u8**)(arg0 + 0x4) + 0x30)) * gZoneResourceSize;
    if (*(u8*)(zone + 0xC0) != 0 && ZoneRef_IsLoaded(arg0 + 0xBA0)) {
        s32 a08 = *(s32*)(arg0 + 0xA08);
        s32 var29 = 0;
        if (!(a08 & 0x10) || !(a08 & 8) || ZoneRef_IsLoaded(arg1 + 8) == 0 || (*(s32*)(arg0 + 0xA08) & 2)) {
            var29 = 1;
        }
        if (var29 != 0) {
            for (;;) {
                if (!(ZoneRef_IsLoaded(arg1 + 8) == 0 || (*(s32*)(arg0 + 0xA08) & 2))) {
                    break;
                }
                u8* e = WaypointRef_Resolve(arg0 + 0xBA0);
                if (e == NULL || *(u8*)(e + 0x14) == 0) {
                    break;
                }
                u8* ent = e + (rand() % *(u8*)(e + 0x14)) * 4;
                *(u8*)(arg1 + 0x8) = *(u8*)(ent + 0x16);
                *(u8*)(arg1 + 0x9) = *(u8*)(ent + 0x17);
                *(u16*)(arg1 + 0xA) = *(u16*)(ent + 0x18);
                u8* e2 = WaypointRef_Resolve(arg0 + 0xBA0);
                if (e2 != NULL) {
                    *(f32*)(arg0 + 0xB94) = *(f32*)(e2 + 0x4);
                    *(f32*)(arg0 + 0xB98) = *(f32*)(e2 + 0x8);
                    *(f32*)(arg0 + 0xB9C) = *(f32*)(e2 + 0xC);
                    *(f32*)(arg0 + 0x9E8) = *(f32*)(e2 + 0x4);
                    *(f32*)(arg0 + 0x9EC) = *(f32*)(e2 + 0x8);
                    *(f32*)(arg0 + 0x9F0) = *(f32*)(e2 + 0xC);
                }
                *(s32*)(arg0 + 0xA08) = (*(s32*)(arg0 + 0xA08) | 8) & ~2;
            }
        }
    }
    return 1;
}

// 0x8005E694
// Picks the waypoint the walker heads for: takes the object at arg1+0x14 (or looks one up with
// AiCharacterFindNearestTarget), validates it, then chooses the target key into arg1+8 and the aim point into
// arg0+0xB88. Returns 1 when a target was set, 0 otherwise.
s32 AiGoal_PickWaypointTarget(u8* arg0, u8* arg1) {
    u8 tmp[4];

    *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) & ~8;
    u8* o = *(u8**)(arg1 + 0x14);
    if (o != NULL && (*(s32(**)(u8*))(*(u8**)o + 0x4C))(o) == 0 &&
        *(s32*)(arg1 + 0x0) != (s32)0x4553808C) {
        *(void**)(arg1 + 0x10) = *(void**)(arg1 + 0x14);
    } else {
        *(void**)(arg1 + 0x10) = AiCharacterFindNearestTarget(arg0);
    }
    u8* t = *(u8**)(arg1 + 0x10);
    if (t == NULL || (*(s32(**)(u8*))(*(u8**)t + 0x4C))(t) != 0) {
        return 0;
    }

    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + *(u16*)(*(u8**)(arg0 + 0x4) + 0x30) * gZoneResourceSize;
    s32 skip = 0;
    if (*(u8*)(zone + 0xC0) == 0 || (*(s32*)(arg0 + 0xA08) & 1) || (*(s32*)(arg0 + 0xA08) & 0x20)) {
        skip = 1;
    }
    if (skip == 0) {
        u8* r = *(u8**)(arg1 + 0x10);
        if (*(s32*)(*(u8**)(r + 0x4) + 0x1C) & 0x20) {
            bool useA = false;
            if (ZoneRef_IsLoaded(r + 0xBA4)) {
                if (*(s32*)(arg0 + 0xA08) & 2) {
                    useA = true;
                } else if (*(u8*)(r + 0xBA0) == *(u8*)(arg0 + 0xBA4) &&
                           *(u8*)(r + 0xBA1) == *(u8*)(arg0 + 0xBA5)) {
                    useA = true;
                }
            }
            if (useA) {
                *(u8*)(arg1 + 0x8) = *(u8*)(r + 0xBA4);
                *(u8*)(arg1 + 0x9) = *(u8*)(r + 0xBA5);
                *(u16*)(arg1 + 0xA) = *(u16*)(r + 0xBA6);
            } else if (ZoneRef_IsLoaded(r + 0xBA0)) {
                *(u8*)(arg1 + 0x8) = *(u8*)(r + 0xBA0);
                *(u8*)(arg1 + 0x9) = *(u8*)(r + 0xBA1);
                *(u16*)(arg1 + 0xA) = *(u16*)(r + 0xBA2);
            } else {
                return 0;
            }
        } else {
            ZoneSpheres_FindNearest(tmp, r + 0x18, *(u16*)(*(u8**)(r + 0x4) + 0x30));
            *(u8*)(arg1 + 0x8) = tmp[0];
            *(u8*)(arg1 + 0x9) = tmp[1];
            *(u16*)(arg1 + 0xA) = *(u16*)(tmp + 2);
        }
        if (!(*(s32*)(arg0 + 0xA08) & 1)) {
            *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) & ~2;
        }
        if (!KeyReachable(arg0, arg1)) {
            *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) & ~8;
            return 0;
        }
    }

    u8* r = *(u8**)(arg1 + 0x10);
    f32* aim = (*(f32*(**)(u8*, u8*, u8*))(*(u8**)r + 0x44))(r, arg0 + 0x18, arg0);
    *(f32*)(arg0 + 0xB88) = aim[0];
    *(f32*)(arg0 + 0xB8C) = aim[1];
    *(f32*)(arg0 + 0xB90) = aim[2];
    *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) | 8;
    return 1;
}

// 0x8005E96C
// Walker steering towards a fixed point (record of gAiSteerPoints or the object at arg1+0x10):
// counts down the timer at arg1+0x18, then (zone with waypoint data) picks the neighbouring
// waypoint whose direction best matches the heading to the target, or (no data) aims straight
// past the target. Returns 1 when a heading was set, 0 when it gave up.
s32 AiGoal_SteerToPoint(u8* arg0, u8* arg1) {
    f32 tx, ty, tz;
    u8* e = gAiSteerPoints + *(u8*)(arg0 + 0xB86) * 0x18;
    if (*(f32*)(e + 0x10) >= *(f32*)(arg1 + 0x1C)) {
        tx = *(f32*)(e + 0x0);
        ty = *(f32*)(e + 0x4);
        tz = *(f32*)(e + 0x8);
    } else {
        u8* o = *(u8**)(arg1 + 0x10);
        if (o == NULL) return 0;
        tx = *(f32*)(o + 0x18);
        ty = *(f32*)(o + 0x1C);
        tz = *(f32*)(o + 0x20);
    }

    f32 remain = *(f32*)(arg1 + 0x18) - *(f32*)(arg0 + 0x24);
    *(f32*)(arg1 + 0x18) = remain;
    if (remain <= lbl_805FD3F0) {
        EventSend(gEventMgr, arg0, arg0, 0x9C44ADFDu, 0, 0, 1, 0);
        return 0;
    }

    u8* pos = *(u8**)(arg0 + 0x4);
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + *(u16*)(pos + 0x30) * gZoneResourceSize;
    if (*(u8*)(zone + 0xC0) == 0) {
        // No waypoint data: aim at the mirror image of the target about the position.
        f32 px = *(f32*)(pos + 0x0);
        f32 py = *(f32*)(pos + 0x4);
        f32 pz = *(f32*)(pos + 0x8);
        f32 dx = px - tx;
        f32 dy = py - ty;
        f32 dz = pz - tz;
        f32 ax = (px + dx) + lbl_805FD3F0;
        f32 ay = (py + dy) + lbl_805FD3FC;
        f32 az = (pz + dz) + lbl_805FD3F0;
        s32 flags = *(s32*)(arg0 + 0xA08);
        *(f32*)(arg0 + 0xB88) = ax;
        *(f32*)(arg0 + 0xB8C) = ay;
        *(f32*)(arg0 + 0xB90) = az;
        *(s32*)(arg0 + 0xA08) = flags | 8;
        return 1;
    }

    s32 search = 0;
    if (!ZoneRef_IsLoaded(arg1 + 0x8) || (*(s32*)(arg0 + 0xA08) & 2)) {
        search = 1;
    } else {
        s32 f838 = *(s32*)(arg0 + 0x838);
        if ((f838 & 8) || (f838 & 0x10)) search = 1;
    }
    if (search) {
        u8* cur = WaypointRef_Resolve(arg0 + 0xBA0);
        if (cur != NULL && *(u8*)(cur + 0x14) != 0) {
            u8* p0 = *(u8**)(arg0 + 0x4);
            f32 cx = tx - *(f32*)(p0 + 0x0);
            f32 cy = ty - *(f32*)(p0 + 0x4);
            f32 cz = tz - *(f32*)(p0 + 0x8);
            f32 best = lbl_805FD3F0;
            f32 cl2 = (cz * cz) + ((cx * cx) + (cy * cy));
            f32 clen = (cl2 <= lbl_805FD3F0) ? lbl_805FD3F0 : (f32)sqrt((f64)cl2);   // original: frsqrte + 2 Newton steps
            u8* link = cur;
            u8* key = cur + 0x16;
            for (s32 i = 0; i < (s32)*(u8*)(cur + 0x14); i++) {
                u8* n = WaypointRef_Resolve(key);
                u8* p1 = *(u8**)(arg0 + 0x4);
                f32 dx = *(f32*)(n + 0x4) - *(f32*)(p1 + 0x0);
                f32 dy = *(f32*)(n + 0x8) - *(f32*)(p1 + 0x4);
                f32 dz = *(f32*)(n + 0xC) - *(f32*)(p1 + 0x8);
                f32 l2 = (dz * dz) + ((dx * dx) + (dy * dy));
                f32 dot = (dz * cz) + ((dx * cx) + (dy * cy));
                f32 len = (l2 <= lbl_805FD3F0) ? lbl_805FD3F0 : (f32)sqrt((f64)l2);
                f32 prod = len * clen;
                f32 ang;
                if (prod <= lbl_805FD3F0) {
                    ang = lbl_805FD3F0;
                } else {
                    f32 c = dot / prod;
                    if (c < lbl_805FD404) c = lbl_805FD404;
                    else if (c > lbl_805FD3FC) c = lbl_805FD3FC;
                    ang = lbl_805FD420 * (f32)fn_8033F1F4((f64)c);
                }
                if (ang > best) {
                    best = ang;
                    *(u8*)(arg1 + 0x8) = *(u8*)(link + 0x16);
                    *(u8*)(arg1 + 0x9) = *(u8*)(link + 0x17);
                    *(u16*)(arg1 + 0xA) = *(u16*)(link + 0x18);
                    u8* c0 = WaypointRef_Resolve(arg0 + 0xBA0);
                    if (c0 != NULL) {
                        f32 x = *(f32*)(c0 + 0x4);
                        f32 y = *(f32*)(c0 + 0x8);
                        f32 z = *(f32*)(c0 + 0xC);
                        *(f32*)(arg0 + 0xB94) = x;
                        *(f32*)(arg0 + 0xB98) = y;
                        *(f32*)(arg0 + 0xB9C) = z;
                        *(f32*)(arg0 + 0x9E8) = x;
                        *(f32*)(arg0 + 0x9EC) = y;
                        *(f32*)(arg0 + 0x9F0) = z;
                    }
                    *(s32*)(arg0 + 0xA08) = (*(s32*)(arg0 + 0xA08) | 0x10) & ~2;
                }
                key += 4;
                link += 4;
            }
        }
        if (!ZoneRef_IsLoaded(arg1 + 0x8)) return 0;
    }
    return 1;
}

// 0x8005EED4
// Steps the walker along its current waypoint record (key at arg1+0xC): sets the aim point
// (arg0+0xB88) and the flag bits, and when within reach of the record fires its trigger
// (record+0x40), advances to the next key and re-validates the chosen waypoint (arg1+8).
// Returns 1 on success, 0 when the key has no record or the next waypoint is unreachable.
s32 AiGoal_FollowWaypoints(u8* arg0, u8* arg1) {
    u8 key[4];
    u8 out[4];
    u8 col[4];
    u8 tmp[4];

    Key4(key, arg1 + 0xC);
    u8* rec = WaypointRef_GetRecord(key);
    if (rec == NULL) return 0;

    u8* host = *(u8**)(arg0 + 0xA14);
    if (*(u8*)(arg0 + 0xB84) == 1 && host != NULL) {
        f32* aim = (*(f32*(**)(u8*, u8*, u8*))(*(u8**)host + 0x44))(host, arg0 + 0x18, arg0);
        *(f32*)(arg0 + 0xB88) = aim[0];
        *(f32*)(arg0 + 0xB8C) = aim[1];
        *(f32*)(arg0 + 0xB90) = aim[2];
    } else {
        *(f32*)(arg0 + 0xB88) = *(f32*)(rec + 0x18);
        *(f32*)(arg0 + 0xB8C) = *(f32*)(rec + 0x1C);
        *(f32*)(arg0 + 0xB90) = *(f32*)(rec + 0x20);
    }
    s32 flags = *(s32*)(arg0 + 0xA08) | 8;
    *(s32*)(arg0 + 0xA08) = flags;
    if (*(s32*)(rec + 0x14) & 1) {
        *(s32*)(arg0 + 0xA08) = flags | 4;
    } else {
        *(s32*)(arg0 + 0xA08) = flags & ~4;
    }

    u8* pos = *(u8**)(arg0 + 0x4);
    f32 reach = *(f32*)(rec + 0x30) * *(f32*)(rec + 0x30);
    f32 dx = *(f32*)(rec + 0x18) - *(f32*)(pos + 0x0);
    f32 dy = *(f32*)(rec + 0x1C) - *(f32*)(pos + 0x4);
    f32 dz = *(f32*)(rec + 0x20) - *(f32*)(pos + 0x8);
    if (reach < lbl_805FFD28) reach = lbl_805FFD28;
    if (!((dz * dz) + ((dx * dx) + (dy * dy)) >= reach)) {
        // Within reach: pick the next key from arg0's key at +0xBD4 and swap it with arg1's key.
        u16 savedH = *(u16*)(arg1 + 0xE);
        u8  savedB = *(u8*)(arg1 + 0xD);
        u8  savedA = *(u8*)(arg1 + 0xC);
        *(u16*)(col + 2) = *(u16*)(arg0 + 0xBD6);
        col[1] = *(u8*)(arg0 + 0xBD5);
        col[0] = *(u8*)(arg0 + 0xBD4);
        ZoneRefList_PickNext(out, rec, col, arg0);
        *(u16*)(arg1 + 0xE) = *(u16*)(out + 2);
        *(u8*)(arg1 + 0xD) = out[1];
        *(u8*)(arg1 + 0xC) = out[0];
        *(u16*)(arg0 + 0xBD6) = savedH;
        *(u8*)(arg0 + 0xBD5) = savedB;
        *(u8*)(arg0 + 0xBD4) = savedA;
        TriggerDoAction(rec + 0x40, arg0, NULL);
        *(u8*)(arg1 + 0x8) = 0xFF;
        *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) & ~2;
        Key4(key, arg1 + 0xC);
        rec = WaypointRef_GetRecord(key);
        if (rec == NULL) return 0;
    }

    if (!(*(s32*)(arg0 + 0xA08) & 4) && !ZoneRef_IsLoaded(arg1 + 0x8)) {
        *(s32*)(arg0 + 0xA08) = *(s32*)(arg0 + 0xA08) & ~2;
        if (ZoneRef_IsLoaded(rec + 0x3C)) {
            *(u8*)(arg1 + 0x8) = *(u8*)(rec + 0x3C);
            *(u8*)(arg1 + 0x9) = *(u8*)(rec + 0x3D);
            *(u16*)(arg1 + 0xA) = *(u16*)(rec + 0x3E);
        } else {
            ZoneSpheres_FindNearest(tmp, rec + 0x18, *(u16*)(*(u8**)(arg0 + 0x4) + 0x30));
            *(u8*)(arg1 + 0x8) = tmp[0];
            *(u8*)(arg1 + 0x9) = tmp[1];
            *(u16*)(arg1 + 0xA) = *(u16*)(tmp + 2);
        }
        if (!KeyReachable(arg0, arg1)) return 0;
    }
    return 1;
}

// 0x8005F204
// Object with a sub-record at +4: when the sub-record flags 0x3 are clear, runs the
// slot-0x50 update and sets flag 0x80; if sub-record flag 1 is set, locks and calls slot 0x18.
void CharacterExplode(u8* arg0) {
    s32 flags = *(s32*)(*(u8**)(arg0 + 0x4) + 0x20);
    if (((~flags) & 3) == 0) {
        (*(FnVoidObjSlot50*)(*(u8**)arg0 + 0x50))(arg0, arg0, 0xB, 0, 0, lbl_805FD424);
        *(s32*)(arg0 + 0x838) = *(s32*)(arg0 + 0x838) | 0x80;
        if (*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 1) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(FnVoidObjS32*)(*(u8**)arg0 + 0x18))(arg0, 2);
            ScopedLockDtor(&lock, -1);
        }
    }
}

// 0x8005F2AC
// Updates the object's locator effect: picks a locator (by index from +0xC2A, either one of the
// model locators or a record at +0x98 + idx*0xC8), then flags the emitter at *(+0xC24) and
// calls its virtual slot 0x14 with the locator transform.
void AiCharacter_UpdateLocatorEffect(u8* arg0) {
    f32 loc[12];     // locator record copy (sp+0x38 .. 0x68)
    f32 sp18[4];
    f32 sp28[3];
    f32 sp8[3];

    if (*(u8*)(arg0 + 0xBDC) == 0) return;

    u16 flags = *(u16*)(arg0 + 0xC28);
    s32 idx = (flags & 1) ? *(u8*)(arg0 + 0xC2A) : -1;
    s32 have;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(arg0)) {
            Entity_GetBoneMatrix(arg0, (u8*)loc, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 idx2 = (flags & 2) ? *(u8*)(arg0 + 0xC2A) : -1;
        if (idx2 != -1) {
            u8* rec = *(u8**)(arg0 + 0x98) + idx2 * 0xC8;
            have = 1;
            for (s32 k = 0; k < 12; k++) loc[k] = *(f32*)(rec + 0x38 + k * 4);
        } else {
            have = 0;
        }
    }
    if (have == 0) return;

    u8** holder = *(u8***)(arg0 + 0xC24);
    if (holder == NULL) return;
    u8* em = *holder;
    if (em == NULL) return;

    *(u32*)(em + 0x8) |= 2;
    sp8[2] = 1.0f;
    sp8[1] = 1.0f;
    sp8[0] = 1.0f;
    sp28[0] = 1.0f;
    sp28[1] = 1.0f;
    sp28[2] = 1.0f;
    fn_8014474C((u8*)loc, sp18);
    u8* em2 = **(u8***)(arg0 + 0xC24);
    (*(VFn_pfff*)(*(u8**)em2 + 0x14))(em2, &loc[9], sp28, sp18);
}
}

// 0x8005F444
// Returns the byte at +2 when the flag bit at +0 is set, else -1.
extern "C" s32 BoneRefGetIndex(u8* a3) {
    if ((*(u16*)a3 & 1) != 0) {
        return *(u8*)(a3 + 0x2);
    }
    return -1;
}

extern "C" {
// 0x8005F4F8
// Removes the entry with id `id` from the 4-slot list at +0xB04 (shifting later slots down and
// clearing the vacated slot's float at +0xB80), then does the same for the 8-slot list at
// +0xA04 (clearing +0xB00).
void AiCharacterKillPersistentGoal(u8* self, u32 id) {
    for (s32 i = 0; i < 4; i++) {
        if (*(u32*)(self + 0xB04 + i * 0x20) != id) continue;
        for (s32 j = i; j < 3; j++) SlotCopy(self + 0xB04 + j * 0x20, self + 0xB24 + j * 0x20);
        *(f32*)(self + 0xB80) = 0.0f;
        for (s32 k = 0; k < 8; k++) {
            if (*(u32*)(self + 0xA04 + k * 0x20) != id) continue;
            for (s32 j = k; j < 7; j++) SlotCopy(self + 0xA04 + j * 0x20, self + 0xA24 + j * 0x20);
            *(f32*)(self + 0xB00) = 0.0f;
            return;
        }
        return;
    }
}

// 0x8005F81C
// Queues an entry with id `id` and priority `prio` (all other fields zero, byte at +8 = 0xFF).
void AiCharacterSetPersistentGoal(u8* p, u32 id, f32 prio) {
    u8 e[0x20];
    memset(e, 0, 0x20);
    *(u32*)(e + 0x0) = id;
    *(u8*)(e + 0x8) = 0xFF;
    *(f32*)(e + 0x1c) = prio;
    HudListInsert(p, e);
}

// 0x8005FAAC
// Same as AiCharacterSetPersistentGoal but also stores `extra` at entry+0x10.
void AiCharacterSetPersistentGoalWithTarget(u8* p, s32 extra, u32 id, f32 prio) {
    u8 e[0x20];
    memset(e, 0, 0x20);
    *(u32*)(e + 0x0) = id;
    *(u8*)(e + 0x8) = 0xFF;
    *(f32*)(e + 0x1c) = prio;
    *(s32*)(e + 0x10) = extra;
    HudListInsert(p, e);
}

// 0x8005FD4C
// Inserts the 0x20-byte record arg1 into the 8-entry list at arg0+0xA04, kept sorted by the
// float at +0x1C (descending). A record with an existing key (where it would not rank higher)
// is dropped. Inserting a record with key 0x14DB00B3 at the head sets the byte at +0xBDC.
void AiCharacterInsertGoal(u8* arg0, u8* arg1) {
    for (u32 i = 0; i < 8; i++) {
        u8* slot = arg0 + i * 0x20;
        if (*(f32*)(slot + 0xA20) < *(f32*)(arg1 + 0x1C)) {
            for (s32 j = 7; j > (s32)i; j--) {
                u8* d = arg0 + 0xA04 + j * 0x20;
                u8* sr = d - 0x20;
                *(u32*)(d + 0x0) = *(u32*)(sr + 0x0);
                *(u32*)(d + 0x4) = *(u32*)(sr + 0x4);
                *(u8*)(d + 0x8) = *(u8*)(sr + 0x8);
                *(u8*)(d + 0x9) = *(u8*)(sr + 0x9);
                *(u16*)(d + 0xA) = *(u16*)(sr + 0xA);
                *(u8*)(d + 0xC) = *(u8*)(sr + 0xC);
                *(u8*)(d + 0xD) = *(u8*)(sr + 0xD);
                *(u16*)(d + 0xE) = *(u16*)(sr + 0xE);
                *(u32*)(d + 0x10) = *(u32*)(sr + 0x10);
                *(u32*)(d + 0x14) = *(u32*)(sr + 0x14);
                *(u32*)(d + 0x18) = *(u32*)(sr + 0x18);
                *(f32*)(d + 0x1C) = *(f32*)(sr + 0x1C);
            }
            u8* d = arg0 + 0xA04 + i * 0x20;
            *(u32*)(d + 0x0) = *(u32*)(arg1 + 0x0);
            *(u32*)(d + 0x4) = *(u32*)(arg1 + 0x4);
            *(u8*)(d + 0x8) = *(u8*)(arg1 + 0x8);
            *(u8*)(d + 0x9) = *(u8*)(arg1 + 0x9);
            *(u16*)(d + 0xA) = *(u16*)(arg1 + 0xA);
            *(u8*)(d + 0xC) = *(u8*)(arg1 + 0xC);
            *(u8*)(d + 0xD) = *(u8*)(arg1 + 0xD);
            *(u16*)(d + 0xE) = *(u16*)(arg1 + 0xE);
            *(u32*)(d + 0x10) = *(u32*)(arg1 + 0x10);
            *(u32*)(d + 0x14) = *(u32*)(arg1 + 0x14);
            *(u32*)(d + 0x18) = *(u32*)(arg1 + 0x18);
            *(f32*)(d + 0x1C) = *(f32*)(arg1 + 0x1C);
            if (i == 0 && *(s32*)(arg0 + 0xA04) == 0x14DB00B3) *(u8*)(arg0 + 0xBDC) = 1;
            return;
        }
        if (*(u32*)arg1 == *(u32*)(slot + 0xA04)) return;
    }
}

// 0x80060004
// Removes the entry with id `id` from the 8-slot list at p+0xA04 (later entries shift up and
// the last slot's priority is cleared).
void AiCharacterKillGoal(u8* p, u32 id) {
    for (s32 i = 0; i < 8; i++) {
        if (id == *(u32*)(p + 0xA04 + i * 0x20)) {
            for (s32 k = i; k < 7; k++) memcpy(p + 0xA04 + k * 0x20, p + 0xA04 + (k + 1) * 0x20, 0x20);
            *(f32*)(p + 0xB00) = 0.0f;
            return;
        }
    }
}

// 0x80060198
void AiCharacterSetGoal(u8* arg0, s32 arg1, f32 farg0) {
    u8 entry[0x20];
    memset(entry, 0, 0x20);
    *(u8*)(entry + 0x8) = 0xFF;
    *(s32*)(entry + 0x0) = arg1;
    *(s32*)(entry + 0x10) = 0;
    *(f32*)(entry + 0x1C) = farg0;
    AiCharacterInsertGoal(arg0, entry);
}

// 0x8006023C
void AiCharacterSetGoalWithTarget(u8* arg0, s32 arg1, s32 arg2, f32 farg0) {
    u8 entry[0x20];
    memset(entry, 0, 0x20);
    *(u8*)(entry + 0x8) = 0xFF;
    *(s32*)(entry + 0x0) = arg2;
    *(s32*)(entry + 0x10) = arg1;
    *(s32*)(entry + 0x14) = arg1;
    *(f32*)(entry + 0x1C) = farg0;
    AiCharacterInsertGoal(arg0, entry);
}

// 0x800602E8
void AiCharacterSetWaypointGoal(u8* arg0, u8* color, f32 farg0) {
    u8 entry[0x20];
    u8 tmp[4];
    memset(entry, 0, 0x20);
    *(u8*)(entry + 0x8) = 0xFF;
    *(s32*)(entry + 0x0) = 0x7A6B66E7;
    *(f32*)(entry + 0x1C) = farg0;
    fn_801ED554(tmp, color);
    *(u8*)(entry + 0xC) = tmp[0];
    *(u8*)(entry + 0xD) = tmp[1];
    *(u16*)(entry + 0xE) = *(u16*)(tmp + 2);
    AiCharacterInsertGoal(arg0, entry);
}

// 0x800603AC
// Queues the fixed-id (hash 0x7A6B66E7) entry; the 4 bytes at +0xC come from fn_801ED554(arg).
void AiCharacterSetPersistentWaypointGoal(u8* p, u8* arg, f32 prio) {
    u8 e[0x20];
    u8 tmp[4];
    memset(e, 0, 0x20);
    *(u32*)(e + 0x0) = 0x7A6B66E7u;
    *(u8*)(e + 0x8) = 0xFF;
    *(f32*)(e + 0x1c) = prio;
    fn_801ED554(tmp, arg);
    *(u16*)(e + 0xe) = *(u16*)(tmp + 2);
    *(u8*)(e + 0xd) = tmp[1];
    *(u8*)(e + 0xc) = tmp[0];
    HudListInsert(p, e);
}

// 0x8006066C
// Queues the fixed-id (0x4553808C) entry carrying an int at +0x14, a float at +0x18 and priority.
void AiCharacterSetGuardGoal(u8* p, s32 value, f32 extra, f32 prio) {
    u8 e[0x20];
    memset(e, 0, 0x20);
    *(u32*)(e + 0x0) = 0x4553808Cu;
    *(u8*)(e + 0x8) = 0xFF;
    *(f32*)(e + 0x1c) = prio;
    *(f32*)(e + 0x18) = extra;
    *(s32*)(e + 0x14) = value;
    HudListInsert(p, e);
}

// 0x80060920
void AiCharacterSetFleeGoal(u8* arg0, f32 farg0, f32 farg1) {
    u8 entry[0x20];
    memset(entry, 0, 0x20);
    *(u8*)(entry + 0x8) = 0xFF;
    *(s32*)(entry + 0x0) = (s32)0xCF423616u;
    *(f32*)(entry + 0x18) = farg0;
    *(f32*)(entry + 0x1C) = farg1;
    *(void**)(entry + 0x10) = *(void**)(arg0 + 0xA14);
    if (*(void**)(entry + 0x10) == NULL) {
        *(void**)(entry + 0x10) = AiCharacterFindNearestTarget(arg0);
    }
    AiCharacterInsertGoal(arg0, entry);
}

// 0x80060A28
// Finds the entity closest to `p` among the 32 gGame entities and the 2 world slots (+0x10 table)
// that are enabled and flagged in p's table; returns it (or NULL).
void* AiCharacterFindNearestTarget(u8* p) {
    f32 best = 1000000.0f;
    u8* bestObj = NULL;
    for (s32 i = 0; i < 0x20; i++) {
        u8* o = *(u8**)(gGame + 0x140 + i * 4);
        if (o != NULL && EntityVirt4C(o) == 0) {
            u8* e = *(u8**)(gGame + 0x140 + i * 4);
            if (e != p) {
                if (EntityTableFlag(p, e) != 0) {
                    u8* a = *(u8**)(e + 4);
                    u8* b = *(u8**)(p + 4);
                    f32 dx = *(f32*)(a + 0) - *(f32*)(b + 0);
                    f32 dy = *(f32*)(a + 4) - *(f32*)(b + 4);
                    f32 dz = *(f32*)(a + 8) - *(f32*)(b + 8);
                    f32 d = dz * dz + (dx * dx + dy * dy);
                    if (d < best) {
                        bestObj = e;
                        best = d;
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < 2; i++) {
        u8* e = *(u8**)(*(u8**)gWorldState + i * 4 + 0x10);
        if (e != NULL && (*(u32*)(*(u8**)(e + 4) + 0x20) & 1) && EntityVirt4C(e) == 0) {
            if (EntityTableFlag(p, e) != 0) {
                u8* a = *(u8**)(e + 4);
                u8* b = *(u8**)(p + 4);
                f32 dx = *(f32*)(a + 0) - *(f32*)(b + 0);
                f32 dy = *(f32*)(a + 4) - *(f32*)(b + 4);
                f32 dz = *(f32*)(a + 8) - *(f32*)(b + 8);
                f32 d = dz * dz + (dx * dx + dy * dy);
                if (d < best) {
                    bestObj = e;
                    best = d;
                }
            }
        }
    }
    return bestObj;
}

// 0x80060C90
// True when the target is within r, roughly in front (within ~10 degrees in the ground plane) and flag 1 is set.
s32 AiCharacterClearLineToTarget(u8* arg0, f32 r) {
    u8* tgt = *(u8**)(arg0 + 0xA14);
    s32 near;
    if (tgt == NULL) {
        near = 0;
    } else {
        u8* tp = *(u8**)(tgt + 0x4);
        u8* sp = *(u8**)(arg0 + 0x4);
        f32 dx = *(f32*)(tp + 0x0) - *(f32*)(sp + 0x0);
        f32 dy = *(f32*)(tp + 0x4) - *(f32*)(sp + 0x4);
        f32 dz = *(f32*)(tp + 0x8) - *(f32*)(sp + 0x8);
        near = ((dz * dz) + ((dx * dx) + (dy * dy))) < (r * r);
    }
    if (near == 0) return 0;

    f32 vx, vy;
    if (*(s32*)(arg0 + 0xA08) & 8) {
        u8* sp = *(u8**)(arg0 + 0x4);
        vx = *(f32*)(arg0 + 0xB88) - *(f32*)(sp + 0x0);
        vy = *(f32*)(arg0 + 0xB8C) - *(f32*)(sp + 0x4);
    } else if (tgt != NULL) {
        u8* tp = *(u8**)(tgt + 0x4);
        u8* sp = *(u8**)(arg0 + 0x4);
        vx = *(f32*)(tp + 0x0) - *(f32*)(sp + 0x0);
        vy = *(f32*)(tp + 0x4) - *(f32*)(sp + 0x4);
    } else {
        return 0;
    }
    f32 vz = 0.0f;
    u8* m = (u8*)fn_801B50FC(arg0);
    f32 wx = *(f32*)(m + 0xC);
    f32 wy = *(f32*)(m + 0x10);
    f32 wz = 0.0f;
    f32 dot = (vz * wz) + ((vx * wx) + (vy * wy));
    f32 lenV = SqrtPos((vz * vz) + ((vx * vx) + (vy * vy)));
    f32 lenW = SqrtPos((wz * wz) + ((wx * wx) + (wy * wy)));
    f32 den = lenV * lenW;
    f32 angle = 0.0f;
    if (!(den <= 0.0f)) {
        f32 c = dot / den;
        if (c < -1.0f) c = -1.0f;
        else if (c > 1.0f) c = 1.0f;
        angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
    }
    if (angle < 0.17453292f && (*(s32*)(arg0 + 0xA08) & 1)) return 1;
    return 0;
}

// 0x80061024
// True when the angle between the vector to the target (the vec at +0xB88 if flag 8 at +0xA08 is
// set, else the object at +0xA14; flattened to XY) and the facing vector (fn_801B50FC) is below
// `deg` (the original compares acos(cos) * 2/pi against deg in radians).
s32 AiCharacterWithinAngleOfTarget(u8* p, f32 deg) {
    f32 vx, vy, vz;
    if (*(u32*)(p + 0xa08) & 8) {
        u8* pos = *(u8**)(p + 4);
        vx = *(f32*)(p + 0xb88) - *(f32*)(pos + 0);
        vy = *(f32*)(p + 0xb8c) - *(f32*)(pos + 4);
        vz = *(f32*)(p + 0xb90) - *(f32*)(pos + 8);
    } else {
        u8* t = *(u8**)(p + 0xa14);
        if (t == NULL) return 0;
        u8* tp = *(u8**)(t + 4);
        u8* pos = *(u8**)(p + 4);
        vx = *(f32*)(tp + 0) - *(f32*)(pos + 0);
        vy = *(f32*)(tp + 4) - *(f32*)(pos + 4);
        vz = *(f32*)(tp + 8) - *(f32*)(pos + 8);
    }
    vz = 0.0f;
    u8* f = (u8*)fn_801B50FC(p);
    f32 fx = *(f32*)(f + 0xc);
    f32 fy = *(f32*)(f + 0x10);
    f32 fz = 0.0f;
    f32 l1sq = (vz * vz) + ((vx * vx) + (vy * vy));
    f32 l1 = 0.0f;
    if (!(l1sq <= 0.0f)) l1 = sqrtf(l1sq);  // original: frsqrte with two Newton steps
    f32 l2sq = (fz * fz) + ((fx * fx) + (fy * fy));
    f32 l2 = 0.0f;
    if (!(l2sq <= 0.0f)) l2 = sqrtf(l2sq);
    f32 prod = l1 * l2;
    f32 ang = 0.0f;
    if (!(prod <= 0.0f)) {
        f32 c = ((vz * 0.0f) + ((vx * fx) + (vy * fy))) / prod;
        f32 cl = c;
        if (!(c < -1.0f)) cl = (c > 1.0f) ? 1.0f : c; else cl = -1.0f;
        f32 c2 = cl;
        f32 cl2;
        if (!(c2 < -1.0f)) cl2 = (c2 > 1.0f) ? 1.0f : c2; else cl2 = -1.0f;
        ang = 0.63661975f * (f32)fn_8033F1F4((f64)cl2);
    }
    if (ang < 0.017453292f * deg) return 1;
    return 0;
}

// 0x80061770
s32 AiCharacterWithinJumpRange(u8* arg0) {
    s32 handle = NodeRef_GetHandle(arg0 + 0xBD0);
    u8* anim = (u8*)EntityHandle_Resolve(&handle, 0);
    u8* pt = WaypointRef_Resolve(arg0 + (*(s32*)(arg0 + 0xBCC)) * 4 + 0xBBC);
    if (anim != NULL && pt != NULL) {
        f32 dx = *(f32*)(anim + 0x18) - *(f32*)(pt + 0x4);
        f32 dy = *(f32*)(anim + 0x1C) - *(f32*)(pt + 0x8);
        f32 dz = *(f32*)(anim + 0x20) - *(f32*)(pt + 0xC);
        f32 distSq = (dx * dx + dy * dy) + dz * dz;
        if (distSq > 9.0f) {
            return 0;
        }
    }
    return 1;
}

// 0x80061844
// Fires a spawn at the object's target (+0xA14): direction = facing, but with Z replaced by the
// normalised Z of the vector to the target; then calls Prop_OnHit on the spawned object.
void AiCharacterFireSimpleProjectile(u8* p, u8* owner) {
    u8* f = (u8*)fn_801B50FC(p);
    f32 dir[3];
    dir[0] = *(f32*)(f + 0xc);
    dir[1] = *(f32*)(f + 0x10);
    dir[2] = *(f32*)(f + 0x14);
    u8* t = *(u8**)(p + 0xa14);
    if (t != NULL) {
        u8* tp = *(u8**)(t + 4);
        u8* pos = *(u8**)(p + 4);
        f32 dx = *(f32*)(tp + 0) - *(f32*)(pos + 0);
        f32 dy = *(f32*)(tp + 4) - *(f32*)(pos + 4);
        f32 dz = *(f32*)(tp + 8) - *(f32*)(pos + 8);
        f32 l2 = (dz * dz) + ((dx * dx) + (dy * dy));
        f32 nx, ny, nz;
        if (l2 == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(l2);  // original: frsqrte with two Newton steps
            nx = dx * inv;
            ny = dy * inv;
            nz = dz * inv;
        }
        (void)nx;
        (void)ny;
        dir[2] = nz;
    }
    u8* s = (u8*)SpawnHelper(owner, *(void**)(p + 0xa14));
    if (s != NULL) Prop_OnHit(s, p + 0x18, dir, p, 0, 0, 0);
}

// 0x800619A4
void AiCharacterSetVelocity(u8* arg0, f32 farg0, f32 farg1) {
    f32 oldScale = *(f32*)(arg0 + 0x84C);
    u8* src = (u8*)fn_801B50FC(arg0);
    *(f32*)(arg0 + 0x844) = *(f32*)(src + 0xC) * farg0;
    *(f32*)(arg0 + 0x848) = *(f32*)(src + 0x10) * farg0;
    *(f32*)(arg0 + 0x84C) = *(f32*)(src + 0x14) * farg0;
    if (farg1 > 0.0f) {
        *(f32*)(arg0 + 0x84C) = farg1;
        CharacterResetGroundState(arg0, 1, 0);
    } else {
        *(f32*)(arg0 + 0x84C) = oldScale;
    }
}

// 0x80061A98
// Records the colour tag (4 bytes: fn_801ED624 of the target, or of the found object at +0x200)
// in a 4-entry ring at +0xBBC and, with it, the colour of whichever of the two registered
// objects (+0xBA0 / +0xBA4) is nearer, in the ring at +0xBAC. Ring index at +0xBCC.
void AiCharacterJumpTo(u8* p, u8* target, s32 unused) {
    u8 col[4];
    col[0] = 0xFF;
    col[1] = 0;
    *(u16*)(col + 2) = 0;
    u32 key = NodeRef_GetHandle(target);
    u8* obj = (u8*)EntityHandle_Resolve(&key, 0);
    if (obj != NULL && (*(u32*)(*(u8**)(obj + 4) + 0x1c) & 0x100)) {
        u8 t[4];
        fn_801ED624(t, obj + 0x200);
        col[0] = t[0];
        col[1] = t[1];
        *(u16*)(col + 2) = *(u16*)(t + 2);
    } else if (NodeRef_GetKind(target) == 3) {
        u8 t[4];
        fn_801ED624(t, target);
        col[0] = t[0];
        col[1] = t[1];
        *(u16*)(col + 2) = *(u16*)(t + 2);
    }
    if (ZoneRef_IsLoaded(col) != 0) {
        u8* a = (u8*)WaypointRef_Resolve(p + 0xba0);
        u8* b = (u8*)WaypointRef_Resolve(p + 0xba4);
        if (a != NULL && b != NULL) {
            u8* pos = *(u8**)(p + 4);
            f32 ax = *(f32*)(a + 4) - *(f32*)(pos + 0);
            f32 ay = *(f32*)(a + 8) - *(f32*)(pos + 4);
            f32 az = *(f32*)(a + 0xc) - *(f32*)(pos + 8);
            f32 bx = *(f32*)(b + 4) - *(f32*)(pos + 0);
            f32 by = *(f32*)(b + 8) - *(f32*)(pos + 4);
            f32 bz = *(f32*)(b + 0xc) - *(f32*)(pos + 8);
            f32 da = az * az + (ax * ax + ay * ay);
            f32 db = bz * bz + (bx * bx + by * by);
            u8* slot = p + *(s32*)(p + 0xbcc) * 4;
            if (da < db) {
                *(u8*)(slot + 0xbac) = *(u8*)(p + 0xba0);
                *(u8*)(slot + 0xbad) = *(u8*)(p + 0xba1);
                *(u16*)(slot + 0xbae) = *(u16*)(p + 0xba2);
            } else {
                *(u8*)(slot + 0xbac) = *(u8*)(p + 0xba4);
                *(u8*)(slot + 0xbad) = *(u8*)(p + 0xba5);
                *(u16*)(slot + 0xbae) = *(u16*)(p + 0xba6);
            }
            slot = p + *(s32*)(p + 0xbcc) * 4;
            *(u8*)(slot + 0xbbc) = col[0];
            *(u8*)(slot + 0xbbd) = col[1];
            *(u16*)(slot + 0xbbe) = *(u16*)(col + 2);
            s32 n = *(s32*)(p + 0xbcc) + 1;
            *(s32*)(p + 0xbcc) = n;
            if (n == 4) *(s32*)(p + 0xbcc) = 0;
        }
    }
}

// 0x80061CC0
// Lobs a shot at the looked-up target point (+0.5 up): picks a launch direction (at least 45 degrees up),
// computes the speed with ComputeLobSpeed and, if reachable, sets the velocity and resets ground state.
void AiCharacterJumpToTarget(u8* arg0) {
    u8* t = WaypointRef_Resolve(arg0 + 0xBA8);
    if (t == NULL) return;

    Vec3 to;
    to.x = *(f32*)(t + 0x4);
    to.y = *(f32*)(t + 0x8);
    to.z = *(f32*)(t + 0xC) + 0.5f;
    u8* sp = *(u8**)(arg0 + 0x4);
    Vec3 d;
    d.x = to.x - *(f32*)(sp + 0x0);
    d.y = to.y - *(f32*)(sp + 0x4);
    d.z = (to.z - *(f32*)(sp + 0x8)) * 2.0f;
    Vec3 dir = Vec3Normalized(d);
    f32 z = dir.z;
    if (z < -1.0f) z = -1.0f;
    else if (z > 1.0f) z = 1.0f;
    f32 elev = 0.63661975f * (f32)fn_8033F1F8((f64)z);
    if (elev < 0.7853982f) {
        dir.z = 0.0f;
        dir = Vec3Normalized(dir);
        dir.z = 1.0f;
        dir = Vec3Normalized(dir);
        elev = 0.7853982f;
    }
    f32 speed = ComputeLobSpeed((const Vec3*)sp, &to, elev, 6.0f);
    if (speed > 0.0f) {
        *(f32*)(arg0 + 0x844) = dir.x * speed;
        *(f32*)(arg0 + 0x848) = dir.y * speed;
        *(f32*)(arg0 + 0x84C) = dir.z * speed;
        CharacterResetGroundState(arg0, 1, 0);
        *(u8*)(arg0 + 0xBDD) = 1;
        *(u8*)(arg0 + 0xB85) = 0;
    }
}

// 0x80061FDC
// Sets the object's behaviour mode (+0xB84) from an event hash; the target-pick event also picks
// a target (AiCharacterFindNearestTarget) and caches its position at +0xB88. `flag` goes to +0xB85.
void AiCharacterMultiCountAction(u8* p, s32 hash, s32 flag) {
    EventSend(gEventMgr, p, p, 0x9C44ADFDu, 0, 0, 1, 0);
    *(u8*)(p + 0xb85) = (u8)flag;
    switch ((u32)hash) {
    case 0x05147C24u: {
        u8* t = (u8*)AiCharacterFindNearestTarget(p);
        *(u8**)(p + 0xa14) = t;
        if (t != NULL && EntityVirt4C(t) == 0) {
            u8* t2 = *(u8**)(p + 0xa14);
            f32* v = (*(f32*(**)(u8*, u8*, u8*))(*(u8**)t2 + 0x44))(t2, p + 0x18, p);
            *(f32*)(p + 0xb88) = v[0];
            *(f32*)(p + 0xb8c) = v[1];
            *(f32*)(p + 0xb90) = v[2];
            *(u8*)(p + 0xb84) = 1;
        }
        break;
    }
    case 0x9D9000F4u: *(u8*)(p + 0xb84) = 2; break;
    case 0xE43F4A14u: *(u8*)(p + 0xb84) = 3; break;
    case 0xE607B3F7u: *(u8*)(p + 0xb84) = 4; break;
    case 0x7EAAAE26u: *(u8*)(p + 0xb84) = 5; break;
    case 0xDE451C89u: *(u8*)(p + 0xb84) = 6; break;
    default:
        *(u8*)(p + 0xb84) = 0;
        *(u8*)(p + 0xb85) = 0;
        break;
    }
}

// 0x80062174
// Line-of-sight test from the object to its target (+0xA14): fails if the target is disabled,
// the world ray cast hits something, or any enabled blocker entity (flag 0x20) intersects the ray.
s32 AiCharacterRequestRangedAttack(u8* p) {
    u8* target = *(u8**)(p + 0xa14);
    if (target != NULL) {
        if (EntityVirt4C(target) != 0) return 0;
    } else {
        return 0;
    }
    u8 hit[0x6c];
    memset(hit, 0, 0x6c);
    *(s32*)(hit + 0x54) = 7;
    u8* t1 = *(u8**)(p + 0xa14);
    f32* v = (*(f32*(**)(u8*, u8*, u8*))(*(u8**)t1 + 0x44))(t1, p + 0x18, p);
    if (World_SegmentQuery((u8*)gWorldState, (f32*)(p + 0x18), v, hit, p, 0, 0) != 0) return 0;
    u8* t2 = *(u8**)(p + 0xa14);
    f32* w = (*(f32*(**)(u8*, u8*, u8*))(*(u8**)t2 + 0x44))(t2, p + 0x18, p);
    f32 d[3];
    d[0] = w[0] - *(f32*)(p + 0x18);
    d[1] = w[1] - *(f32*)(p + 0x1c);
    d[2] = w[2] - *(f32*)(p + 0x20);
    for (s32 i = 0; i < 0x20; i++) {
        u8* o = *(u8**)(gGame + 0x140 + i * 4);
        if (o == NULL || EntityVirt4C(o) != 0) continue;
        u8* e = *(u8**)(gGame + 0x140 + i * 4);
        if (!(*(u32*)(*(u8**)(e + 4) + 0x1c) & 0x20)) continue;
        if (e == *(u8**)(p + 0xa14) || e == p) continue;
        if (PointNearSegment(e + 0x18, p + 0x18, d, *(f32*)(e + 0x14)) != 0) return 0;
    }
    return 1;
}

// 0x800623D4
s32 AiCharacterTargetIsFarBelow(u8* arg0) {
    u32 flags = *(u32*)(arg0 + 0xA08);
    if (flags & 8) {
        u8* ent = *(u8**)(arg0 + 0x4);
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4)
                   + (u32)(*(u16*)(ent + 0x30)) * gZoneResourceSize;
        if (zone[0xC0] == 0 || (flags & 4) || (flags & 1)) {
            return (3.0f + *(f32*)(arg0 + 0xB90)) < *(f32*)(ent + 0x8) ? 1 : 0;
        }
    }
    if (flags & 0x10) {
        return (3.0f + *(f32*)(arg0 + 0xB9C)) < *(f32*)(*(u8**)(arg0 + 0x4) + 0x8) ? 1 : 0;
    }
    return 0;
}

// 0x80062470
// True when the second target (+0xA18) is in range of the first (+0xA14): inside radius
// (+0xA1C) of target 1, or farther than max(0.5*radius, 0.5 + both body radii) from the owner.
s32 AiCharacterChooseGuard(u8* p) {
    u8* t = *(u8**)(p + 0xa18);
    if (t == NULL) return 0;
    u8* a = *(u8**)(p + 0xa14);
    if (a != NULL) {
        u8* ap = *(u8**)(a + 4);
        u8* tp = *(u8**)(t + 4);
        f32 dx = *(f32*)(ap + 0) - *(f32*)(tp + 0);
        f32 dy = *(f32*)(ap + 4) - *(f32*)(tp + 4);
        f32 dz = *(f32*)(ap + 8) - *(f32*)(tp + 8);
        f32 r = *(f32*)(p + 0xa1c);
        if (dz * dz + (dx * dx + dy * dy) < r * r) return 1;
    }
    u8* tp = *(u8**)(t + 4);
    u8* pp = *(u8**)(p + 4);
    f32 dx = *(f32*)(tp + 0) - *(f32*)(pp + 0);
    f32 dy = *(f32*)(tp + 4) - *(f32*)(pp + 4);
    f32 dz = *(f32*)(tp + 8) - *(f32*)(pp + 8);
    f32 sum = 0.5f + (*(f32*)(p + 0x14) + *(f32*)(t + 0x14));
    f32 r = *(f32*)(p + 0xa1c);
    f32 m1 = 0.5f * r;
    if (m1 <= sum) m1 = sum;
    f32 m2 = 0.5f * r;
    if (m2 <= sum) m2 = sum;
    if (dz * dz + (dx * dx + dy * dy) > m2 * m1) return 1;
    return 0;
}

// 0x800625A4
// Steers one skeleton bone toward the tracked target: builds the aim rotation from the bone to the
// target (dir at +0xA14), slerps the stored quat gAiIdentityQuat toward it by dt * fn_800549F4 and writes
// the resulting bone matrix back with Skeleton_BuildBoneMatricesFrom.
void AiCharacterOrientBoneToTarget(u8* arg0, u8* arg1, f32 dt) {
    s32 idx = BoneRefGetIndex(arg1);
    if (idx == -1) return;
    if (*(void**)(arg0 + 0xA14) == NULL) return;
    if ((s8)lbl_805FB11C == 0) {
        QuatSetIdentity((u8*)gAiIdentityQuat);
        lbl_805FB11C = 1;
    }
    u8* skel = **(u8***)(arg0 + 0xA0);
    u8 mRest[0x30];
    u8 mBone[0x30];
    u8 mWorld[0x30];
    u8 mAim[0x30];
    u8 mTmp1[0x30];
    u8 mTmp2[0x30];
    u8 mInv1[0x30];
    u8 mInv2[0x30];
    u8 mNew[0x30];
    u8 mRot[0x30];
    fn_800526D0(mRest);
    SkeletonGetBoneMtx(skel, idx, mRest);
    u8* bone = SkeletonGetBone(skel, idx);
    fn_800554DC(mBone, bone, (u8*)fn_801DA798(*(void**)(arg0 + 0x90)));
    u8* bpos = Mtx43_GetTranslation(mBone);
    Vec3 dir;
    Vec3 tmp;
    Vec3 a;
    Vec3 b;
    Vec3Sub(&dir, (const Vec3*)fn_8005E128(*(u8**)(arg0 + 0xA14)), (const Vec3*)bpos);
    Vec3NormalizeTo(&tmp, &dir);
    Vec3Copy(&dir, &tmp);
    Vec3Assign(&a, (const Vec3*)fn_800554D4(mBone));
    Vec3Assign(&b, (const Vec3*)fn_800554D4((u8*)fn_801DA798(*(void**)(arg0 + 0x90))));
    Vec3NormalizeInto(&tmp, &a);
    Vec3Copy(&a, &tmp);
    Vec3NormalizeInto(&tmp, &b);
    Vec3Copy(&b, &tmp);
    f32 dot = Vec3AngleBetween(&a, &b);
    Mtx43SetIdentity(mAim);
    if (dot > 0.001f) {
        Vec3 axis;
        Vec3CrossNormalized(&axis, &b, &a);
        Mtx3FromAxisAngle(mAim, &axis, dot);
    }
    f32 q1[4];
    f32 q2[4];
    f32 q3[4];
    f32 q4[4];
    f32 q5[4];
    Vec3 up;
    Mtx34TransformPoint(q1, mAim, &dir);
    fn_8005263C(q2);
    Vec3SetUnitZ(&up);
    fn_801458B0(q2, q1, &up.x);
    fn_800526D0(mWorld);
    f32 len2 = QuatLengthSq((u8*)q2);
    fn_8005263C(q3);
    if (fn_80058C00(len2) != 0) {
        QuatSetIdentity((u8*)q4);
        QuatCopy((u8*)q3, (u8*)q4);
    } else {
        QuatScale(q4, q2, 1.0f / len2);
        QuatCopy((u8*)q3, (u8*)q4);
    }
    QuatToMtx34(q3, mWorld);
    Mtx34SetTranslation(mWorld, (const Vec3*)Mtx43_GetTranslation(mBone));
    Mtx34Invert(mInv1, mRest);
    fn_800554DC(mTmp1, mInv1, bone);
    fn_800554DC(mTmp2, mTmp1, (u8*)fn_801DA798(*(void**)(arg0 + 0x90)));
    fn_800526D0(mNew);
    Mtx34Invert(mInv2, mTmp2);
    fn_800554DC(mRot, mWorld, mInv2);
    Mtx34Copy(mNew, mRot);
    f32 q6[4];
    fn_8005263C(q6);
    fn_8014474C(mNew, q6);
    f32 step = dt * fn_800549F4(arg0);
    fn_80145F9C(q5, gAiIdentityQuat, q6, step);
    QuatCopy((u8*)gAiIdentityQuat, (u8*)q5);
    Vec3 npos;
    Vec3Assign(&npos, (const Vec3*)Mtx43_GetTranslation(mNew));
    f32 len2b = QuatLengthSq((u8*)gAiIdentityQuat);
    if (fn_80058C00(len2b) != 0) {
        QuatSetIdentity((u8*)q4);
        QuatCopy((u8*)q3, (u8*)q4);
    } else {
        QuatScale(q4, gAiIdentityQuat, 1.0f / len2b);
        QuatCopy((u8*)q3, (u8*)q4);
    }
    QuatToMtx34(q3, mNew);
    Mtx34SetTranslation(mNew, &npos);
    Skeleton_BuildBoneMatricesFrom(skel, idx, mNew);
}

// 0x80062944
// Lazily creates the target at +0xA14. If the target's vtable slot 0x4C returns 0, fires a projectile
// at it, with the value read from *arg1 as the payload.
void AiCharacter_FireAtTarget(u8* p, s32* arg1, u32 arg2, f32 farg0) {
    if (*(void**)(p + 0xA14) == NULL) {
        *(void**)(p + 0xA14) = AiCharacterFindNearestTarget(p);
    }
    u8* obj = *(u8**)(p + 0xA14);
    if (obj != NULL) {
        s32 (*vf)(void*) = *(s32 (**)(void*))(*(u8**)obj + 0x4C);
        if (vf(obj) == 0) {
            s32 sp8 = *arg1;
            FireProjectileAtEntity(p, arg2, *(void**)(p + 0xA14), (u32)(uintptr_t)&sp8, farg0);  // header prototype takes u32 for the pointer; truncates on x64
        }
    }
}

// 0x800629E8
s32 AiCharacterTargetIsLeft(u8* arg0) {
    if (!(*(u32*)(arg0 + 0xA08) & 8)) {
        return 0;
    }
    u8* ent = *(u8**)(arg0 + 0x4);
    f32 dx = *(f32*)(arg0 + 0xB88) - *(f32*)(ent + 0x0);
    f32 dz = *(f32*)(arg0 + 0xB8C) - *(f32*)(ent + 0x4);
    f32 dy = 0.0f;
    u8* n = (u8*)fn_801B50FC(arg0);
    f32 dot = ((*(f32*)(n + 0x0) * dx) + (*(f32*)(n + 0x4) * dz)) + (*(f32*)(n + 0x8) * dy);
    return !(dot > 0.0f) ? 1 : 0;
}

// 0x80062A98
// True when the facing vector (fn_801B50FC) does not point towards the aim point (dot <= 0).
// The aim point is the vec at +0xB88, or +0xB94 when only flag 0x10 is set; flag 8 selects the
// +0xB88 point unless the owner's zone has +0xC0 set and flag 4 set without flag 1.
s32 AiCharacterNavTargetIsLeft(u8* p) {
    u32 flags = *(u32*)(p + 0xa08);
    s32 mode = 0;
    u8* pos = *(u8**)(p + 4);
    if (flags & 8) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1a4) + *(u16*)(pos + 0x30) * gZoneResourceSize;
        if (*(u8*)(zone + 0xc0) == 0 || !(flags & 4) || (flags & 1)) mode = 1;
    }
    if (mode == 0) {
        if (flags & 0x10) mode = 2;
        else if (flags & 8) mode = 1;
        else return 0;
    }
    s32 off = (mode == 1) ? 0xb88 : 0xb94;
    f32 vx = *(f32*)(p + off + 0) - *(f32*)(pos + 0);
    f32 vy = *(f32*)(p + off + 4) - *(f32*)(pos + 4);
    f32 vz = 0.0f;
    u8* f = (u8*)fn_801B50FC(p);
    f32 fx = *(f32*)(f + 0);
    f32 fy = *(f32*)(f + 4);
    f32 fz = *(f32*)(f + 8);
    f32 dot = (fz * vz) + ((fx * vx) + (fy * vy));
    return !(dot > 0.0f);
}

// 0x800E876C
// Looks up a character by handle in the loaded zones (the two zone slots, each with two entry
// lists at +0x120 / +0x12C). Logs when it is not found.
u8* CharacterFind(u32 id) {
    s32 slot = 0;
    u8* found = NULL;
    u8* world = *(u8**)gWorldState;
    while (slot < 2 && found == NULL) {
        u8* zone = *(u8**)(world + 0x1A4) + slot * gZoneResourceSize;
        s32 i = 0;
        while (i < *(s32*)(zone + 0x94)) {
            found = *(u8**)(*(u8**)(zone + 0x120) + i * 4);
            if (found != NULL && *(u32*)(found + 0x2C) == id) break;
            found = NULL;
            i++;
        }
        if (found == NULL) {
            i = 0;
            while (i < *(s32*)(zone + 0x98)) {
                found = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                if (found != NULL && *(u32*)(found + 0x2C) == id) break;
                found = NULL;
                i++;
            }
        }
        slot++;
    }
    if (found == NULL) GameLog(3, 0, "Could not find character %s\n", FormatHashString(id));
    return found;
}

// 0x800EF8B8
// Returns the hash of the ground material below the entity, from the 4-bit index at
// +0x748 (bits 12..15): goo, grass, water, wood, 0xB5CE36F5, metal, tile, dirt, 0x1A811CBE;
// anything else is "default".
u32 CharacterGetGroundMatBelow(u32 /*0x2E*/ a0) {
    u8* p = (u8*)(uintptr_t)a0;
    switch ((*(u32*)(p + 0x748) >> 12) & 0xF) {
    case 1:  return 0x1B164D9Cu;  // "goo"
    case 2:  return 0x5F595D43u;  // "grass"
    case 3:  return 0x0C67D66Au;  // "water"
    case 4:  return 0x0A08F4B9u;  // "wood"
    case 5:  return 0xB5CE36F5u;
    case 6:  return 0x37363679u;  // "metal"
    case 7:  return 0x401A44B0u;  // "tile"
    case 8:  return 0xAEF20C02u;  // "dirt"
    case 9:  return 0x1A811CBEu;
    default: return 0xDC1BFEC5u;  // "default"
    }
}
}

void UpdateAllZoneEntities(void);

extern "C" {
void*   LimbCreateSlot(u8* id, u8* part);                       // 0x8004FFB4

s32   LimbPlayNamedAnim(void* slot, const char* name, s32 loop);        // 0x8004F0DC
}

extern "C" void CharacterBase_Activate(u8*, s32);                // 0x800535F8

// 0x8004C710
extern "C" void fn_8004C710(u8* a3, s32 a4, s32 a5) { FighterDeleteSlotLink(*(u8**)(a3 + 0xC4C), a4, a5); }  // lint:ok FighterDeleteSlotLink is FighterDeleteSlotLink in the asm

extern "C" {
// 0x8004D3F8
// Starts a reaction animation named <slot>_<animset>_<name> on a character. Returns 0 when there
// is no reaction table, 1 when the slot is empty, else 1 unless some attached slot (+0xC50) does not
// know the name.
BOOL CharacterPlayLimbAnim(void* ch, const char* name, s32 slot, s32 loop) {
    u8* c = (u8*)ch;
    u8* table = *(u8**)(c + 0xC4C);
    if (table == NULL) return 0;
    u8* entry = ((u8**)table)[slot];
    if (entry == NULL || *(u8**)entry == NULL) return 1;

    u8* sub = *(u8**)(entry + 0x20);
    if (sub != NULL) sub -= 0x264;
    s32 defIndex = **(s32**)entry;
    s32 animSet;
    PartDef def;
    if (defIndex != -1) {
        PartDbGetDef(&def, gGameDb, defIndex);
        animSet = def.unk34;
    } else {
        animSet = LimbNameAnimSetIndex(sub + 0x108);
    }
    char buf[0x98];
    SysSprintf(buf, "%s_%s_%s", gReactionSlotNames[slot], AnimSetName(animSet), name);
    BOOL result = 1;
    for (s32 i = 0; i < 5; i++) {
        void* s = *(void**)(c + 0xC50 + i * 4);
        if (s != NULL && LimbPlayNamedAnim(s, buf, loop) == 0) result = 0;
    }
    CharacterStartReaction((u8*)ch);
    return result;
}

// 0x8004DD30
void CharacterAttachSpawnedLimbs(u8* arg0) {
    for (s32 i = 0; i < 5; i++) {
        u8* slot = arg0 + i * 4;
        u32 zone = *(u32*)(slot + 0xC6C);
        if (zone != 0) {
            if (zone < 0x3E8) {
                u8* world = *(u8**)gWorldState;
                u8* table = *(u8**)(world + 0x1A4);
                *(u32*)(slot + 0xC6C) = *(u32*)(table + (zone - 1) * gZoneResourceSize + 0x10C);
            }
            void* elem = LimbCreateSlot((u8*)(*(u32*)(slot + 0xC6C)), *(u8**)(slot + 0x89C));
            if (elem != NULL) {
                CharacterSetLimb(arg0, i, (u8*)elem);
            }
        }
    }
    UpdateAllZoneEntities();
}
}

// 0x8005DB64
extern "C" void Entity_Enemy_Activate(u8* a3, s32 a4) { CharacterBase_Activate(a3, a4); }  // lint:ok CharacterBase_Activate is CharacterBase_Activate in the asm

extern u8 gCollisionPrimitiveLineSegVtable[];

// 0x8004E2A4
extern "C" s32 CharacterGetPartHealth(u8* a3, s32 a4) {
    u8* part = *(u8**)(a3 + a4 * 4 + 0x89C);
    if (part == 0) return 0;
    return PartGetCurrentHealth((u8*)part);
}

// 0x800533C8
extern "C" void CharacterSetMoved(u8* a3) {
    u8* o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x8000;
    o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x10000000;
}

// 0x800533EC
extern "C" void CharacterSetRotated(u8* a3) {
    u8* o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x4000;
    o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x10000000;
}

// 0x8005678C
extern "C" void CollisionPrimitive_LineSeg_ConstructEmpty(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = gCollisionPrimitiveLineSegVtable;
}

// 0x800584C8
extern "C" void CharacterSetFallTimer(u8* a3, f32 f1) { *(f32*)(a3 + 0x7D8) = f1; }

extern "C" {
void    Character_DetachLimbs(u8* chr);                                   // 0x8004BA50

s32     AiCharacter_Deactivate(u8* a, s32 b);                              // 0x8005DB68 (signature guessed)

u8*     MotionRecognizers_GetList(void);                                      // 0x801B3308

void    PtrArray_Remove(u8* p, u8* key);                            // 0x801B3378

void Character_AttachLimbs(u8* chr);

void Entity_Enemy_Activate(u8* a0, s32 a1);  // 0x8005DB64, tail-calls CharacterBase_Activate (not decompiled)
}

extern "C" {
// 0x8004B58C
// Clamps v to the limit stored at +0x5F4 of p (the asm keeps the limit when v >= limit,
// and also when v is NaN) and stores it at +0x24 of the sub-record at +4.
void CharacterBase_SetHealth(u8* p, f32 v) {
    f32 cap = *(f32*)(p + 0x5f4);
    if (!(v < cap)) v = cap;
    *(f32*)(*(u8**)(p + 0x4) + 0x24) = v;
}

// 0x8004CB1C
// Updates the five attached child objects (slots at +0xC50): each one that is not flagged
// gets its 0x30 hook run, then the arg1 callback under a scoped lock. Afterwards, if the
// owner flag at +0xC87 is set, the two dirty bits are cleared, then the owner is refreshed.
void Character_Activate(u8* arg0, s32 arg1) {
    Entity_Enemy_Activate(arg0, arg1);
    for (s32 i = 0; i < 5; i++) {
        u8* obj = *(u8**)(arg0 + 0xC50 + i * 4);
        if (obj != NULL) {
            u8* hdr = *(u8**)(obj + 0x4);
            if (!(*(s32*)(hdr + 0x20) & 0x200000) && !(*(s32*)(obj + 0xB8) & 1)) {
                (*(void (**)(void*, s32, s32))(*(u8**)obj + 0x30))(obj, 0, 0);
            }
            u8* cur = *(u8**)(arg0 + 0xC50 + i * 4);
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(void (**)(void*, s32))(*(u8**)cur + 0x14))(cur, arg1);
            ScopedLockDtor(&lock, -1);
        }
    }
    if (*(u8*)(arg0 + 0xC87) != 0) {
        if ((*(u8* (**)(void*))(*(u8**)arg0 + 0xC))(arg0) != NULL) {
            u8* p = (*(u8* (**)(void*))(*(u8**)arg0 + 0xC))(arg0);
            *(s32*)(p + 0x8) &= ~2;
        }
        u8* hdr = *(u8**)(arg0 + 0x4);
        *(s32*)(hdr + 0x20) &= ~2;
    }
    Character_AttachLimbs(arg0);
}

// 0x8004CC3C
// Per-frame update: Character_DetachLimbs(arg0); vfunc 0x18(arg1) on each of the 5 objects at +0xC50 under a
// scoped lock; for the 2 objects at +0xC64 detach, vfunc 0x8(1) and clear the slot; then AiCharacter_Deactivate.
void Character_Deactivate(u8* arg0, s32 arg1) {
    ScopedLock lock;
    Character_DetachLimbs(arg0);
    for (s32 i = 0; i < 5; i++) {
        u8* obj = *(u8**)(arg0 + 0xC50 + i * 4);
        if (obj != NULL) {
            ScopedLockCtor(&lock);
            ((void (*)(u8*, s32))(*(void**)(*(u8**)obj + 0x18)))(obj, arg1);
            ScopedLockDtor(&lock, -1);
        }
    }
    for (s32 i = 0; i < 2; i++) {
        u8* obj = *(u8**)(arg0 + 0xC64 + i * 4);
        if (obj != NULL) {
            PtrArray_Remove(MotionRecognizers_GetList(), obj);
            u8* obj2 = *(u8**)(arg0 + 0xC64 + i * 4);
            if (obj2 != NULL) {
                ((void (*)(u8*, s32))(*(void**)(*(u8**)obj2 + 0x8)))(obj2, 1);
            }
            *(void**)(arg0 + 0xC64 + i * 4) = NULL;
        }
    }
    AiCharacter_Deactivate(arg0, arg1);
}
}

// 0x800EF958
u32 CharacterIsAirborne(u32 a3) {
    return *(s32*)((u8*)(uintptr_t)a3 + 0x78C) == 1;
}

extern "C" void CharacterBase_Update(u8*, f32);                  // 0x80053C2C

// 0x8004CB10
extern "C" s32 fn_8004CB10(u8* a3) {
    return *(s32*)(a3 + 0xC4C);
}

// 0x8004CB18
extern "C" void Thunk_CharacterBase_Update(u8* a3, f32 f1) { CharacterBase_Update(a3, f1); }  // lint:ok CharacterBase_Update is CharacterBase_Update in the asm

// 0x8005C64C
void SetMinimumKnockbackVel(u32 a3, f32 f1) { *(f32*)(a3 + 0x62C) = f1; }

// 0x8005C654
void SetMinimumDamage(u32 a3, f32 f1) { *(f32*)(a3 + 0x630) = f1; }

// 0x8005C65C
void SetMinimumHitstun(u32 a3, s32 a4) { *(s32*)(a3 + 0x634) = a4; }

extern "C" {
extern f32 lbl_805FD3B0, lbl_805FD3B4, lbl_805FD3B8, lbl_805FD3BC;
}

extern "C" {
// 0x80059EB0
// Per-frame tick of an effect timer: counts the countdown at +0x6D0 down by the step at +0x24, and
// when the value at +0x7D8 is inside the open range (lbl_805FD37C, lbl_805FD378) and the countdown
// has run out, re-arms it and picks a rate from the mode nibble at +0x748 (some modes scale it
// from the sub-mode, mode 7 from +0x5F4). A second nibble scales the vector at +0x810. If the
// resulting duration, relative to the world's +0x5F4, falls outside the range, virtual slot 0x50
// (restart) is called.
void CharacterUpdateEffectTimer(u8* p) {
    f32 cd = *(f32*)(p + 0x6D0);
    if (cd > lbl_805FD300) *(f32*)(p + 0x6D0) = cd - *(f32*)(p + 0x24);
    f32 v = *(f32*)(p + 0x7D8);
    if (!(v > lbl_805FD37C && v < lbl_805FD378)) return;
    f32 cd2 = *(f32*)(p + 0x6D0);
    if (!(cd2 <= lbl_805FD300)) return;
    u32 flags = *(u32*)(p + 0x748);
    *(f32*)(p + 0x6D0) = cd2 + lbl_805FD3B0;
    u32 mode = (flags >> 4) & 0xF;
    u32 sub = (flags >> 2) & 3;
    f32 rate = lbl_805FD300;
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        rate = lbl_805FD318 + lbl_805FD3B4 * (f32)(sub / 3);
        break;
    case 7:
        rate = lbl_805FD3B8 * *(f32*)(p + 0x5F4);
        break;
    default:
        break;
    }
    u32 scaleMode = (*(u32*)(p + 0x748) >> 12) & 0xF;
    if (scaleMode == 1) {
        *(f32*)(p + 0x810) = *(f32*)(p + 0x810) * lbl_805FD368;
        *(f32*)(p + 0x814) = *(f32*)(p + 0x814) * lbl_805FD368;
        *(f32*)(p + 0x818) = *(f32*)(p + 0x818) * lbl_805FD368;
    } else if (scaleMode == 3) {
        *(f32*)(p + 0x810) = *(f32*)(p + 0x810) * lbl_805FD3B0;
        *(f32*)(p + 0x814) = *(f32*)(p + 0x814) * lbl_805FD3B0;
        *(f32*)(p + 0x818) = *(f32*)(p + 0x818) * lbl_805FD3B0;
    }
    u8* world = *(u8**)(*(u8**)gWorldState + 0x8);
    f32 dur = rate * lbl_805FD3BC * (*(f32*)(p + 0x5F4) / *(f32*)(world + 0x5F4));
    if (!(dur > lbl_805FD37C && dur < lbl_805FD378)) {
        typedef void (*RestartFn)(u8*, s32, s32, s32, s32);
        // r5 is a leftover register in the original; passed as 0 here
        (*(RestartFn*)(*(u8**)p + 0x50))(p, 0, 0, 0, 0);
    }
}
}

extern "C" {
void* LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);  // 0x8003DDE8 (returns the part's entity id)

u8*   Fighter_Init(u8* p, s32 a);                                 // 0x8020E530 (a is really an owner pointer)

u32    fn_8021D310(u8* p);                                        // 0x8021D310

u32    fn_8021D318(u8* p);                                        // 0x8021D318

extern s32 gCombatPartZonesExpected;                // 0x805FB038 (number of combat part zones)

void EulerToQuat(Quat* out, const Vec3* euler);                                             // 0x80145B00

void GameEntity_Reset(u8* p, s32 a, s32 b);                                                       // 0x80062DC4

void Quat_GetMatrixAxis(f32* out, u8* quat);                                                        // 0x801455E0

s32  Skeleton_FindBoneByHash(u8* p, s32 key);                                                            // 0x8018BDE0

s32  fn_801AC6B4(u8* a, u8* b, u8* obj);                                                     // 0x801AC6B4

void fn_801B4EA4(u8* obj, u8* flag);                                                         // 0x801B4EA4

void fn_801BB478(u8* p, s32 a1);                                                             // 0x801BB478

s32  AttachedEffects_FindRecord(u8* p, u32 hash);                                                           // 0x801EC880

void AttachedEffects_ReleaseRecord(u8* p, s32 idx);                                                            // 0x801ECFA0

}

static const u32 kHashCC70BCDE = 0xCC70BCDEu;

static const u32 kHash9E216B17 = 0x9E216B17u;

static const u32 kHash206114EF = 0x206114EFu;

extern "C" {
void  GameFlowSignal(s32 id, s32 arg1, s32 arg2);                       // src/game/game_ui.cpp

void   Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58

void   SpawnTableStartRespawnTimer(u8* arg);   // 0x800D7394

void   TaskList_RunAndFree(u8* p);   // 0x801E839C
}

static const u32 kHash5F9EE3AD = 0x5F9EE3ADu;   // no name known

extern "C" {
BOOL ZoneIsLoaded(void* world, s32 zone);                                                    // 0x8012F408

extern f32 lbl_805FD348;  // 0.8f

static const u32 kHashTableA = 0xFC17C3F3u;

static const u32 kHashTableB = 0x5AE1E03Eu;
}

typedef void (*ObjFn)(u8*, u8*);           // object virtual taking one pointer

extern "C" {
u8*   fn_800526DC(u8* c);                                     // 0x800526DC

f32   fn_8005334C(u8* a3);                                    // 0x8005334C

u8*   fn_80053410(u8* c);                                     // 0x80053410

void  CharacterFireSlotTriggers(u8* obj, s32 slot, void* other);              // 0x8005379C

u32   Entity_TestFlags(u8* c, s32 mask);                           // 0x80053ACC

void  fn_80053AE8(u8* a3, s32 a4);                            // 0x80053AE8

void  CollisionPrimitive_LineSeg_ConstructEmpty(u8* a3);                                    // 0x8005678C

u8*   CollisionPrimitive_LineSeg_Delete(u8* p, s32 del);                            // 0x800567A4

void   fn_800567FC(u8* a3, u8* a4);                            // 0x800567FC

void   fn_80056818(u8* a3, u8* a4);                            // 0x80056818

BOOL  fn_80056834(u8* obj);                                   // 0x80056834

s32   PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit);   // 0x801B1DD4

s32   fn_801B52AC(u8* p);                                     // 0x801B52AC

s32   EntityFilter_Passes(u8* p, u8* obj);                            // 0x801B7A4C

extern f32  lbl_805FD358;           // 0x805FD358
}

// Uniform random float in [0, 1): u32 * 2^-32.
static inline f32 Rand01_313() {
    return 2.3283064e-10f * (f32)RandomU32();
}

// a + (b - a) * rand01
static inline f32 RandLerp_313(f32 a, f32 b) {
    return a + (b - a) * Rand01_313();
}

extern "C" {
// 0x8004DAF8
// Builds the part-record for a combat creature c (stored at c+0xC4C) and creates the entity for
// each of its five part slots (c+0x89C); slots without a living part decrement the part zone count.
// In phase 2/4 with a == 0 the entities are then resolved through the world resource table.
// Returns the new record.
void* CharacterBuildFighter(void* c, s32 a, s32 b) {
    u8* chr = (u8*)c;
    u8* rec = (u8*)MemAllocCounted(0x68);
    if (rec != NULL) {
        u8* owner = chr;
        if (chr != NULL) owner = chr + 0xC48;
        rec = Fighter_Init(rec, (s32)(intptr_t)owner);  // lint:ok owner pointer passed through an s32 parameter
    }
    *(s32*)(rec + 0x14) = *(s32*)(chr + 0x8DC);
    *(u8*)(rec + 0x18) = fn_8021D318(chr + 0x898);
    *(u8*)(rec + 0x19) = fn_8021D310(chr + 0x898);
    *(u8**)(chr + 0xC4C) = rec;

    s32 resolve = 0;
    if ((WorldGetPhase(gGame + 0xD5F0) == 2 || WorldGetPhase(gGame + 0xD5F0) == 4) && a == 0) resolve = 1;

    for (s32 k = 0; k < 5; k++) {
        PartInstance* p = *(PartInstance**)(chr + 0x89C + k * 4);
        if (p != NULL) {
            s32 def = p->defIndex;
            if (def != -1 && (PartGetCurrentHealth((u8*)p) > 0 || k == 1 || k == 4)) {
                *(s32*)(chr + 0xC6C + k * 4) = (s32)(intptr_t)LimbSpawnForPart(p, k, def, resolve, b);
            } else {
                *(s32*)(chr + 0xC6C + k * 4) = 0;
                gCombatPartZonesExpected -= 1;
            }
        } else {
            gCombatPartZonesExpected -= 1;
        }
    }
    PartInstance* extra = *(PartInstance**)(chr + 0x8AC);
    if (extra != NULL) PartGetCurrentHealth((u8*)extra);

    if (resolve != 0) {
        for (s32 k = 0; k < 5; k++) {
            s32 id = *(s32*)(chr + 0xC6C + k * 4);
            if (id != 0) {
                if ((u32)id < 0x3E8u) {
                    u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + (id - 1) * gZoneResourceSize;
                    *(s32*)(chr + 0xC6C + k * 4) = *(s32*)(res + 0x10C);
                }
                void* e = LimbCreateSlot((u8*)(*(void**)(chr + 0xC6C + k * 4)), (u8*)(*(void**)(chr + 0x89C + k * 4)));
                if (e != NULL) CharacterSetLimb(chr, k, (u8*)e);
            }
        }
        UpdateAllZoneEntities();
    }
    return rec;
}

// 0x8004E060
// Applies `delta` damage (negative = heal) to fighter `slot`'s part, creating its part instance
// first if needed (phase 2 + heal), then signals when every limb part is dead.
void CharacterRepairPart(u8* p, s32 slot, s32 delta) {
    u8* tbl = *(u8**)(p + 0xc4c);
    if (tbl == NULL) return;
    s32 off = slot * 4;
    u8** cur = *(u8***)(tbl + off);
    if (WorldGetPhase(gGame + 0xD5F0) == 2 && delta < 0 && cur == NULL) {
        u8* pa = p + off;
        s32* part = *(s32**)(pa + 0x89c);
        s32 kind = *part;
        if (kind != -1) {
            u8* r = (u8*)LimbSpawnForPart(part, slot, kind, 1, 0);
            *(u8**)(pa + 0xc6c) = r;
            if (r != NULL) {
                if ((uintptr_t)r < 0x3e8) {   // cmplwi: a pointer is not a zone number (signed, every PC pointer was)
                    *(u8**)(pa + 0xc6c) =
                        *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1a4) + ((s32)(intptr_t)r - 1) * gZoneResourceSize + 0x10c);
                }
                u8* q = (u8*)LimbCreateSlot((u8*)(*(u8**)(pa + 0xc6c)), (u8*)(*(u8**)(pa + 0x89c)));
                if (q != NULL) {
                    CharacterSetLimb(p, slot, (u8*)q);
                    UpdateAllZoneEntities();
                }
            }
        }
        cur = *(u8***)(*(u8**)(p + 0xc4c) + off);
    }
    if (cur != NULL) {
        s32 hp = PartGetCurrentHealth((u8*)(*(PartInstance**)(p + off + 0x89c))) - delta;
        if (hp < 0) hp = 0;
        u8* pa = p + off;
        PartSetHealth(*(PartInstance**)(pa + 0x89c), hp);
        PartInstance* part = *(PartInstance**)(pa + 0x89c);
        *(PartInstance**)cur = part;
        if (part != NULL) LimbStatusInit((u8**)((u8*)cur + 0x28), (PartInstance**)cur);
    }
    if (p == *(u8**)(gGame + 0xD614)) {
        if (delta > 0) WorldSendEvent(gGame + 0xD5F0, 0x520CC75C, 0, 0, 0);
        PartInstance* t = *(PartInstance**)(p + 0x8ac);
        s32 allDead = 0;
        if (t == NULL || PartGetCurrentHealth((u8*)t) <= 0) {
            allDead = 1;
        } else {
            PartInstance* a = *(PartInstance**)(p + 0x89c);
            PartInstance* b = *(PartInstance**)(p + 0x8a4);
            PartInstance* c = *(PartInstance**)(p + 0x8a8);
            PartInstance* d = *(PartInstance**)(p + 0x8a0);
            if ((a == NULL || PartGetCurrentHealth((u8*)a) <= 0) && (b == NULL || PartGetCurrentHealth((u8*)b) <= 0) &&
                (c == NULL || PartGetCurrentHealth((u8*)c) <= 0) && (d == NULL || PartGetCurrentHealth((u8*)d) <= 0))
                allDead = 1;
        }
        if (allDead != 0 && WorldGetPhase(gGame + 0xD5F0) == 2) GameFlowSignal(0x06B0A31C, 0, 0);
    }
}

// 0x800526E4
// Object (re)initialisation: clears the motion/aim fields, picks the random tint range,
// resolves the model node ids, snaps the object to the floor below it and runs the common reset.
void CharacterBase_Reset(u8* p, s32 arg1, s32 arg2) {
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 neg1 = -1.0f;

    if (arg2 == 0) {
        *(f32*)(*(u8**)(p + 0x4) + 0x24) = *(f32*)(p + 0x5F4);
    }
    *(f32*)(p + 0x758) = zero;
    *(f32*)(p + 0x75C) = zero;
    *(f32*)(p + 0x760) = zero;
    *(f32*)(p + 0x844) = zero;
    *(f32*)(p + 0x848) = zero;
    *(f32*)(p + 0x84C) = zero;
    *(f32*)(p + 0x770) = zero;
    *(f32*)(p + 0x774) = zero;
    *(f32*)(p + 0x778) = zero;
    *(f32*)(p + 0x764) = zero;
    *(f32*)(p + 0x768) = zero;
    *(f32*)(p + 0x76C) = zero;
    *(u32*)(p + 0x838) &= 0x30000;
    *(s32*)(p + 0x7B0) = gInvalidEntityHandle;
    *(s32*)(p + 0x7B4) = 0;
    *(f32*)(p + 0x7B8) = zero;
    *(f32*)(p + 0x7BC) = zero;
    *(f32*)(p + 0x7C0) = zero;
    *(f32*)(p + 0x7C4) = zero;
    *(f32*)(p + 0x7C8) = zero;
    *(f32*)(p + 0x7CC) = zero;
    *(f32*)(p + 0x7D0) = one;
    *(f32*)(p + 0x7D8) = neg1;
    *(f32*)(p + 0x7EC) = one;
    *(s32*)(p + 0x78C) = 0;
    *(u32*)(p + 0x794) = gEngineFrameCounter;
    *(f32*)(p + 0x868) = zero;
    *(f32*)(p + 0x86C) = zero;
    *(f32*)(p + 0x870) = zero;
    *(f32*)(p + 0x874) = zero;
    *(f32*)(p + 0x878) = zero;

    if (arg2 == 0) {
        u8* tr = *(u8**)(p + 0x4);
        f32 euler[3];
        *(f32*)(tr + 0x0) = *(f32*)(p + 0xC8);
        *(f32*)(tr + 0x4) = *(f32*)(p + 0xCC);
        *(f32*)(tr + 0x8) = *(f32*)(p + 0xD0);
        euler[0] = *(f32*)(p + 0xD4) * 0.63661975f;
        euler[1] = *(f32*)(p + 0xD8) * 0.63661975f;
        euler[2] = *(f32*)(p + 0xDC) * 0.63661975f;
        EulerToQuat((Quat*)(*(u8**)(p + 0x4) + 0xC), (const Vec3*)euler);
    }

    // Remember the spawn position.
    {
        u8* tr = *(u8**)(p + 0x4);
        *(f32*)(p + 0x74C) = *(f32*)(tr + 0x0);
        *(f32*)(p + 0x750) = *(f32*)(tr + 0x4);
        *(f32*)(p + 0x754) = *(f32*)(tr + 0x8);
        *(f32*)(p + 0x798) = *(f32*)(tr + 0x0);
        *(f32*)(p + 0x79C) = *(f32*)(tr + 0x4);
        *(f32*)(p + 0x7A0) = *(f32*)(tr + 0x8);
    }
    *(s32*)(p + 0x748) = 0;

    // Objects whose def id is one of three known ids get the +0x80000 transform flag.
    {
        u32 id = *(u32*)(*(u8**)(p + 0x9C) + 0x8);
        s32 a = 1;
        s32 b = 1;
        if (id != 0x148685B7u && id != 0x06332A59u) a = 0;
        if (a == 0 && id != 0x84EA3654u) b = 0;
        if (b != 0) {
            u8* tr = *(u8**)(p + 0x4);
            *(u32*)(tr + 0x20) |= 0x80000;
        }
    }

    {
        u8* fx = *(u8**)(p + 0x15C);
        *(f32*)(p + 0x5F8) = zero;
        *(u8*)(p + 0x61C) = 0;
        *(f32*)(p + 0x614) = zero;
        *(f32*)(p + 0x618) = zero;
        *(f32*)(p + 0x610) = zero;
        *(f32*)(p + 0x16C) = zero;
        *(s32*)(p + 0x600) = 0;
        *(f32*)(p + 0x604) = zero;
        *(s32*)(p + 0x608) = 0xF;
        *(s32*)(p + 0x60C) = -1;
        *(f32*)(p + 0x6D0) = zero;
        if (fx != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, fx);
            *(u8**)(p + 0x15C) = NULL;
        }
    }

    {
        s32 idx = AttachedEffects_FindRecord(p + 0x94, kHashCC70BCDE);
        if (idx >= 0) AttachedEffects_ReleaseRecord(p + 0x94, idx);
    }
    *(f32*)(p + 0x638) = one;
    *(u32*)(p + 0x838) &= 0xEFFFFFFF;
    *(f32*)(p + 0x7FC) = Rand01_313();

    // Random per-channel tint: either bright (1 + [-v,0]*0.2) on the object colour at +0x800,
    // or a small random offset (0..v)*0.2 into the render object at +0x90.
    if (rand() % 2 == 0) {
        f32 v = *(f32*)(p + 0x7FC);
        f32 lo = -v;
        f32 hi = 0.0f;
        f32 c0, c1, c2, c3;
        *(f32*)(p + 0x800) = RandLerp_313(lo, hi);
        *(f32*)(p + 0x804) = RandLerp_313(lo, hi);
        *(f32*)(p + 0x808) = RandLerp_313(lo, hi);
        c3 = RandLerp_313(0.0f, 0.0f);
        c0 = *(f32*)(p + 0x800) * 0.2f;
        c1 = *(f32*)(p + 0x804) * 0.2f;
        c2 = *(f32*)(p + 0x808) * 0.2f;
        c3 = c3 * 0.2f;
        *(f32*)(p + 0x800) = c0 + 1.0f;
        *(f32*)(p + 0x804) = c1 + 1.0f;
        *(f32*)(p + 0x808) = c2 + 1.0f;
        *(f32*)(p + 0x80C) = c3 + 1.0f;
    } else {
        f32 v = *(f32*)(p + 0x7FC);
        f32 c0, c1, c2, c3;
        u8* rd;
        *(f32*)(p + 0x800) = one;
        *(f32*)(p + 0x804) = one;
        *(f32*)(p + 0x808) = one;
        *(f32*)(p + 0x80C) = one;
        c0 = RandLerp_313(0.0f, v);
        c1 = RandLerp_313(0.0f, v);
        c2 = RandLerp_313(0.0f, v);
        c3 = RandLerp_313(0.0f, 0.0f);
        rd = *(u8**)(p + 0x90);
        *(f32*)(rd + 0xC) = c0 * 0.2f;
        *(f32*)(rd + 0x10) = c1 * 0.2f;
        *(f32*)(rd + 0x14) = c2 * 0.2f;
        *(f32*)(rd + 0x18) = c3 * 0.2f;
    }

    {
        u8* rd = *(u8**)(p + 0x90);
        *(f32*)(rd + 0x38) = *(f32*)(p + 0x800);
        *(f32*)(rd + 0x3C) = *(f32*)(p + 0x804);
        *(f32*)(rd + 0x40) = *(f32*)(p + 0x808);
        *(f32*)(rd + 0x44) = *(f32*)(p + 0x80C);
    }

    *(s32*)(p + 0x674) = -1;
    *(s32*)(p + 0x678) = -1;
    *(f32*)(p + 0x670) = zero;
    *(f32*)(p + 0x694) = neg1;
    *(f32*)(p + 0x69C) = *(f32*)(p + 0x28);
    *(f32*)(p + 0x6A0) = zero;
    *(f32*)(p + 0x6A4) = zero;
    *(f32*)(p + 0x6A8) = zero;
    *(f32*)(p + 0x6AC) = zero;
    *(f32*)(p + 0x6B0) = zero;
    *(s32*)(p + 0x6BC) = 0;
    *(s32*)(p + 0x6C0) = -1;
    *(f32*)(p + 0x83C) = zero;
    *(u32*)(p + 0x838) &= 0xDFFFFFFF;
    *(u32*)(p + 0x838) &= 0xFBFFFFFF;
    *(f32*)(p + 0x850) = zero;
    *(f32*)(p + 0x854) = zero;
    *(f32*)(p + 0x858) = zero;
    *(f32*)(p + 0x844) = zero;
    *(f32*)(p + 0x848) = zero;
    *(f32*)(p + 0x84C) = zero;
    *(f32*)(p + 0x63C) = zero;
    *(f32*)(p + 0x640) = zero;
    *(f32*)(p + 0x644) = zero;
    *(f32*)(p + 0x620) = zero;
    *(f32*)(p + 0x624) = zero;
    *(f32*)(p + 0x628) = zero;
    *(f32*)(p + 0x62C) = neg1;
    *(f32*)(p + 0x630) = neg1;
    *(s32*)(p + 0x634) = -1;
    *(f32*)(p + 0x654) = zero;
    *(f32*)(p + 0x658) = zero;
    *(f32*)(p + 0x65C) = zero;
    *(s32*)(p + 0x660) = 0;
    *(f32*)(p + 0x648) = zero;
    *(f32*)(p + 0x64C) = zero;
    *(f32*)(p + 0x650) = zero;
    *(f32*)(p + 0x810) = zero;
    *(f32*)(p + 0x814) = zero;
    *(f32*)(p + 0x818) = zero;
    *(s32*)(p + 0x830) = -1;
    *(f32*)(p + 0x834) = zero;

    {
        u8** slot = *(u8***)(p + 0xA4);
        if (slot != NULL && *slot != NULL) fn_801BB478(*slot, 0);
    }

    if (*(u8**)(p + 0xA0) != NULL) {
        s32 node = Skeleton_FindBoneByHash(*(u8**)(p + 0xA0), (s32)kHash9E216B17);
        *(s32*)(p + 0x678) = node;
        if (node < 0) {
            *(s32*)(p + 0x678) = Skeleton_FindBoneByHash(*(u8**)(p + 0xA0), (s32)kHash9E216B17);
        }
        fn_801AC6B4(*(u8**)(*(u8**)(p + 0x9C) + 0x48), *(u8**)(p + 0xA0), p);
    }

    // If the def asks for it, drop the object onto the ground by tracing 5 units backwards
    // along its facing from its position.
    {
        u8* def = *(u8**)(p + 0x9C);
        if (*(s32*)(def + 0x240) != 0) {
            f32 hit[27];
            f32 pos[3];
            f32 dir[3];
            f32 end[3];
            f32 off[3];
            u8* tr;
            memset(hit, 0, sizeof(hit));
            *(s32*)((u8*)hit + 0x54) = 1;
            tr = *(u8**)(p + 0x4);
            pos[0] = *(f32*)(tr + 0x0);
            pos[1] = *(f32*)(tr + 0x4);
            pos[2] = *(f32*)(tr + 0x8);
            Quat_GetMatrixAxis(dir, *(u8**)(p + 0x4) + 0xC);
            off[0] = dir[0] * 5.0f;
            off[1] = dir[1] * 5.0f;
            off[2] = dir[2] * 5.0f;
            end[0] = pos[0] - off[0];
            end[1] = pos[1] - off[1];
            end[2] = pos[2] - off[2];
            if (World_SegmentQuery((u8*)gWorldState, pos, end, (u8*)hit, NULL, 0, 0) != 0) {
                u8* t = *(u8**)(p + 0x4);
                f32 dz = *(f32*)(t + 0x8) - hit[2];
                if (dz < 1.0f) {
                    pos[0] = hit[0];
                    pos[1] = hit[1];
                    pos[2] = hit[2];
                    t = *(u8**)(p + 0x4);
                    *(f32*)(t + 0x0) = hit[0];
                    *(f32*)(t + 0x4) = pos[1];
                    *(f32*)(t + 0x8) = pos[2];
                    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x8000;
                    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x10000000;
                    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x4000;
                    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x10000000;
                }
            }
        }
    }

    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x4000;
    fn_801B4EA4(p, NULL);
    if (*(u8**)(p + 0x8C) != NULL) fn_801B1778(*(u8**)(p + 0x8C), 1);

    // Virtual call: slot +0x10 returns the model handle whose node 0x206114EF is the aim point.
    {
        typedef u8* (*GetModelFn)(u8*);
        u8* model = (*(GetModelFn*)(*(u8**)p + 0x10))(p);
        s32 node = Skeleton_FindBoneByHash(model, (s32)kHash206114EF);
        *(s32*)(p + 0x7E8) = node;
        if (node != -1) {
            f32 xf[12];
            Entity_GetBoneMatrix(p, (u8*)xf, node);
            *(f32*)(p + 0x7DC) = xf[9];
            *(f32*)(p + 0x7E0) = xf[10];
            *(f32*)(p + 0x7E4) = xf[11];
        } else {
            u8* tr = *(u8**)(p + 0x4);
            *(f32*)(p + 0x7DC) = *(f32*)(tr + 0x0);
            *(f32*)(p + 0x7E0) = *(f32*)(tr + 0x4);
            *(f32*)(p + 0x7E4) = *(f32*)(tr + 0x8);
        }
    }

    // Resolve the def's per-entry node ids (0x14-byte entries at def+0xC4).
    {
        u8* def = *(u8**)(p + 0x9C);
        u8* ent = def;
        u8* slot = p;
        s32 i;
        *(s32*)(p + 0x82C) = 0;
        for (i = 0; i < *(s32*)(def + 0x114); i++) {
            *(s32*)(ent + 0xC8) = Skeleton_FindBoneByHash(*(u8**)(p + 0xA0), *(s32*)(ent + 0xC4));
            *(s32*)(ent + 0xD0) = Skeleton_FindBoneByHash(*(u8**)(p + 0xA0), *(s32*)(ent + 0xCC));
            ent += 0x14;
            *(s32*)(slot + 0x81C) = 0;
            slot += 4;
        }
    }

    memset(p + 0x5A8, 0, 0x40);
    *(s32*)(p + 0x5E8) = 0;
    *(s32*)(p + 0x5EC) = 0;
    *(s32*)(p + 0x5F0) = 0;
    GameEntity_Reset(p, 0, arg2);
}

// 0x8005382C
// Character teardown: removes `p` from the character table (gGame + 0x140), releases its effect,
// runs the exit actions, and for mode != 0 clears its slots and handle; mode 2 also fires the
// death-style actions, the 0x5F9EE3AD event (when the object has no pending state) and sets the
// finished flag.
void CharacterBase_Deactivate(u8* p, s32 mode) {
    u8** slots = (u8**)(gGame + 0x140);
    for (;;) {
        u8 cnt = *(u8*)(gGame + 0x13C);
        s32 i = 0;
        s32 idx = -1;
        for (; (u8)i < cnt; i++) {
            if (slots[(u8)i] == p) {
                idx = (u8)i;
                break;
            }
        }
        if (idx == -1) break;
        slots[idx] = NULL;
        if (idx == *(u8*)(gGame + 0x13C)) *(u8*)(gGame + 0x13C) = (u8)(idx - 1);
    }
    u8* inner = *(u8**)(p + 0x4);
    if (inner == NULL) return;
    if (*(u32*)(inner + 0x20) & 0x20000) return;
    u8* item = *(u8**)(p + 0x15C);
    if (item != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        *(u8**)(p + 0x15C) = NULL;
    }
    s32 hi = (s32)(u32)AttachedEffects_FindRecord(p + 0x94, kHashCC70BCDE);
    if (hi >= 0) AttachedEffects_ReleaseRecord(p + 0x94, hi);
    u8* owner = *(u8**)(p + 0x9C);
    if (owner != NULL && ((*(u32*)(owner + 0x84) >> 27) & 0xF)) TriggerDoAction(owner + 0x84, p, NULL);
    if ((*(u32*)(p + 0x54) >> 27) & 0xF) TriggerDoAction(p + 0x54, p, NULL);
    Entity_UnregisterOnDespawn(p, mode);
    if (mode == 0) return;
    u8* owner2 = *(u8**)(p + 0x9C);
    for (s32 i = 0; i < *(s32*)(owner2 + 0x114); i++) {
        u8* slot = *(u8**)(p + 0x81C + i * 4);
        if (slot != NULL) {
            EffectTable_StopTrail(gEffectTable, slot);
            *(u8**)(p + 0x81C + i * 4) = NULL;
        }
    }
    s32 handle = *(s32*)(p + 0x830);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(p + 0x830) = -1;
    }
    *(f32*)(p + 0x834) = lbl_805FD300;
    if (mode != 2) return;
    inner = *(u8**)(p + 0x4);
    if (!(*(u32*)(inner + 0x20) & 0x08000000)) {
        u8* o = *(u8**)(p + 0x9C);
        if (o != NULL && ((*(u32*)(o + 0x78) >> 27) & 0xF)) TriggerDoAction(o + 0x78, p, NULL);
        if ((*(u32*)(p + 0x48) >> 27) & 0xF) TriggerDoAction(p + 0x48, p, NULL);
        *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x08000000;
    }
    TaskList_RunAndFree(p + 0xFC);
    SpawnTableStartRespawnTimer(*(u8**)(p + 0x2C));
    inner = *(u8**)(p + 0x4);
    s32 st = *(s32*)(inner + 0x28);
    if (st == 0) {
        s32 ev = *(s32*)(p + 0xF8);
        if (ev != 0) EventSendTo(gEventMgr, (u32)ev, p, kHash5F9EE3AD, 0, 0);
        *(u32*)(p + 0x838) |= 0x80;
        return;
    }
    if (st != -1) {
        *(u32*)(p + 0x838) |= 0x80;
        *(u32*)(inner + 0x20) |= 0x20000;
    }
}

// 0x8005628C
// Collision response between two characters, dispatched on the type of the second (fn_801B52AC):
// type 4 (solid), 6 (swept) and 8 (trigger). Types 4 / 6 run the part-vs-part hit test
// (PhysicsBodyListsCollide) and notify both objects (virtual 0x5C / 0x60), then call virtual 0xBC (arg0, arg1).
void CharacterBase_Collide(u8* arg0, u8* arg1) {
    u8 hitA[0x6C], hitB[0x6C];
    RayHitInit(hitA);
    RayHitInit(hitB);
    s32 type = fn_801B52AC(arg1);

    if (type == 4) {
        if (Entity_TestFlags(arg0, 0x40000000) != 0) return;
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u8* extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
        s32 airborne = 0;
        if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0x7F20C9C6u, h0, h1, airborne, (s32)extra, 0) != 0) {
            (*(ObjFn*)(*(u8**)arg0 + 0x5C))(arg0, h0);
            (*(ObjFn*)(*(u8**)arg1 + 0x5C))(arg1, h1);
        } else {
            extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
            airborne = 0;
            if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
            if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, (s32)extra, 0) != 0) {
                CharacterFireSlotTriggers(arg0, 6, arg1);
                CharacterFireSlotTriggers(arg1, 6, arg0);
            }
        }
        (*(ObjFn*)(*(u8**)arg0 + 0xBC))(arg0, arg1);
        return;
    }

    if (type == 6) {
        if (Entity_TestFlags(arg0, 0x02000000) != 0) return;
        s32 blocked = 0;
        if (arg0 == *(u8**)(*(u8**)gWorldState + 8)) {
            // Player character: sweep from the previous to the current position first.
            u8 query[0x6C], sweepA[0x6C], sweepB[0x6C];
            CollisionPrimitive_LineSeg_ConstructEmpty(query);
            *(s32*)(query + 0xC) = 5;
            RayHitInit(sweepA);
            RayHitInit(sweepB);
            u8* body = (u8*)PhysicsBodyGet(*(void**)(arg0 + 0x8C));
            fn_800567FC(query, body + 0x20);
            Vec3 delta;
            Vec3Sub(&delta, (const Vec3*)(body + 0x14), (const Vec3*)(body + 0x20));
            fn_80056818(query, (u8*)&delta);
            if (RayQueryCast(query, *(void**)(arg1 + 0x8C), 0xF62113D5u, sweepA, sweepB) != 0) {
                if (Entity_TestFlags(arg1, 0x02000000) == 0) {
                    f32 scale;
                    ScalarSet(&scale, lbl_805FD358);
                    Vec3 d, push;
                    Vec3Sub(&d, (const Vec3*)sweepA, (const Vec3*)(body + 0x14));
                    Vec3MulScalar(&push, &d, &scale);
                    Vec3AddTo((Vec3*)fn_800526DC(arg0), &push);
                    Vec3AddTo((Vec3*)(body + 0x14), &push);
                    CharacterSetMoved(arg0);
                    CharacterSetRotated(arg0);
                } else {
                    blocked = 1;
                    CharacterFireSlotTriggers(arg0, 6, arg1);
                    CharacterFireSlotTriggers(arg1, 6, arg0);
                }
            }
            CollisionPrimitive_LineSeg_Delete(query, -1);
        }
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u8* extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
        s32 airborne = 0;
        if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, (s32)extra, 0) != 0) {
            (*(ObjFn*)(*(u8**)arg0 + 0x60))(arg0, h0);
            fn_80053AE8(arg0 + 0x838, 0x10);
            if (blocked == 0) {
                CharacterFireSlotTriggers(arg0, 6, arg1);
                CharacterFireSlotTriggers(arg1, 6, arg0);
            }
        }
        (*(ObjFn*)(*(u8**)arg0 + 0xBC))(arg0, arg1);
        return;
    }

    if (type == 8) {
        if (Entity_TestFlags(arg1, 0x04000000) != 0) return;
        if (fn_80056834(arg1) == 0) return;
        u8* link = *(u8**)(arg1 + 0x204);
        if (link != NULL && EntityFilter_Passes(link, arg0) == 0) return;
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u32 filter = 0x7F20C9C6u;
        if (PhysicsBodyGet(*(void**)fn_80053410(arg0)) == NULL) filter = 0xF62113D5u;
        // f1 (limit) is the f32 return value of fn_8005334C, passed straight through
        f32 limit = fn_8005334C(arg0);
        if (PhysicsBodiesCollide(*(u8**)(arg0 + 0x8C), filter, *(u8**)(arg1 + 0x8C), 0x4C7ED036u, h0, h1, limit) != 0) {
            (*(ObjFn*)(*(u8**)arg1 + 0xBC))(arg1, h1);
        }
    }
}

// 0x80059950
// Sets the scale at +0xB0 of the object at +0xA0: from the value at +0x638 when flag
// bit 2 of +0x838 is set, otherwise from the keyed entries of the table at +0x84.
void CharacterBase_UpdateAnimSpeed(u8* arg0) {
    if (*(s32*)(arg0 + 0x838) & 2) {
        *(f32*)(*(u8**)(arg0 + 0xA0) + 0xB0) = *(f32*)(arg0 + 0x638);
        return;
    }
    u8* x = *(u8**)(arg0 + 0xA4);
    if (x == NULL) {
        return;
    }
    u8* ent = *(u8**)x;
    if (ent == NULL) {
        return;
    }
    s32 idx = *(s32*)(ent + 0x4);
    u8* elem = NULL;
    if (idx > -1) {
        u8* q = *(u8**)ent;
        u8* base = *(u8**)q;
        elem = base + idx * 0x30;
    }
    s32 var_r0 = 0;
    if (elem != NULL) {
        var_r0 = *(s32*)(elem + 0x4);
    }
    if (var_r0 != 0) {
        u8* r30 = *(u8**)(arg0 + 0x84);
        if (r30 != NULL) {
            f32 f31 = *(f32*)r30;
            u8* key = *(u8**)(arg0 + 0xA0);
            u8* r6 = AnimSet_FindActiveRecordByHash(r30, 0xAF1BBABDu, (s32)key);
            while (r6 != NULL) {
                f31 = f31 * *(f32*)(r6 + 0x10);
                r6 = AnimSet_FindNextRecordByHash(r30, 0xAF1BBABDu, (s32)key, r6);
            }
            u8* r3 = AnimSet_FindActiveRecordByHash(r30, 0xB26372C0u, (s32)key);
            if (r3 != NULL) {
                f31 = *(f32*)(r3 + 0x10);
            }
            *(f32*)(*(u8**)(arg0 + 0xA0) + 0xB0) = f31;
        }
    }
}

// 0x80059A88
// Decides whether the target at +0x6BC is out of range of this object (distance versus the two
// radii plus 0.8). Out of range sets flag 4 and a velocity along the +0xB0 scale; otherwise it
// clears the flag, zeroes the velocity and stores the product of the table-B multipliers at +0xE8.
void CharacterUpdateTargetRange(u8* p) {
    if (*(u32*)(p + 0x838) & 0x8000) return;
    u8** ref = *(u8***)(p + 0xA4);
    if (ref == NULL) return;
    u8* obj = *ref;
    if (obj == NULL) return;

    s32 idx = *(s32*)(obj + 0x4);
    u8* entry = NULL;
    if (idx > -1) entry = **(u8***)obj + idx * 0x30;
    s32 v = 0;
    if (entry != NULL) v = *(s32*)(entry + 0x4);
    if (v == 0) return;

    u8* table = *(u8**)(p + 0x84);
    u8* hit = NULL;
    f32 scale = lbl_805FD304;
    if (table != NULL) scale = *(f32*)(table + 0x8);
    if (table != NULL) hit = AnimSet_FindActiveRecordByHash(table, kHashTableA, (s32)(*(u8**)(p + 0xA0)));

    bool far = false;
    if (hit != NULL) {
        u8* target = *(u8**)(p + 0x6BC);
        if (target == NULL) {
            far = true;
        } else if (!ZoneIsLoaded(gWorldState, *(s32*)(p + 0x6C0))) {
            far = true;
        } else {
            f32 tp[3];
            f32 tr;
            if (*(u32*)(*(u8**)(target + 0x4) + 0x1C) & 0x10) {
                u8* body = *(u8**)(target + 0x8C);
                if (body != NULL && PhysicsBodyGet(body) != NULL) {
                    u8* b = (u8*)PhysicsBodyGet(*(u8**)(target + 0x8C));
                    tp[0] = *(f32*)(b + 0x14);
                    tp[1] = *(f32*)(b + 0x18);
                    tp[2] = *(f32*)(b + 0x1C);
                } else {
                    tp[0] = *(f32*)(target + 0x18);
                    tp[1] = *(f32*)(target + 0x1C);
                    tp[2] = *(f32*)(target + 0x20);
                }
                target = *(u8**)(p + 0x6BC);
                body = *(u8**)(target + 0x8C);
                if (body != NULL && PhysicsBodyGet(body) != NULL) {
                    tr = *(f32*)((u8*)PhysicsBodyGet(*(u8**)(target + 0x8C)) + 0x3C);
                } else {
                    tr = *(f32*)(target + 0x14);
                }
            } else {
                tp[0] = *(f32*)(target + 0x18);
                tr = *(f32*)(target + 0x14);
                tp[1] = *(f32*)(target + 0x1C);
                tp[2] = *(f32*)(target + 0x20);
            }

            f32 sp[3];
            u8* body = *(u8**)(p + 0x8C);
            if (body != NULL && PhysicsBodyGet(body) != NULL) {
                u8* b = (u8*)PhysicsBodyGet(*(u8**)(p + 0x8C));
                sp[0] = *(f32*)(b + 0x14);
                sp[1] = *(f32*)(b + 0x18);
                sp[2] = *(f32*)(b + 0x1C);
            } else {
                sp[0] = *(f32*)(p + 0x18);
                sp[1] = *(f32*)(p + 0x1C);
                sp[2] = *(f32*)(p + 0x20);
            }

            f32 dx = tp[0] - sp[0];
            f32 dy = tp[1] - sp[1];
            f32 dz = tp[2] - sp[2];
            f32 dist = lbl_805FD300;
            f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
            if (!(d2 <= 0.0f)) dist = sqrtf(d2);

            f32 sr;
            body = *(u8**)(p + 0x8C);
            if (body != NULL && PhysicsBodyGet(body) != NULL) {
                sr = *(f32*)((u8*)PhysicsBodyGet(*(u8**)(p + 0x8C)) + 0x3C);
            } else {
                sr = *(f32*)(p + 0x14);
            }
            far = dist > lbl_805FD348 + (tr + sr);
        }
    }

    if (far) {
        f32 zero = lbl_805FD300;
        f32 one = lbl_805FD304;
        *(u32*)(p + 0x838) |= 4;
        f32 k = *(f32*)(hit + 0x10) * *(f32*)(*(u8**)(p + 0xA0) + 0xB0);
        *(f32*)(p + 0x63C) = zero * k;
        *(f32*)(p + 0x640) = one * k;
        *(f32*)(p + 0x644) = zero * k;
        return;
    }

    f32 zero = lbl_805FD300;
    *(u32*)(p + 0x838) &= 0xFFFFFFFBu;
    *(f32*)(p + 0x63C) = zero;
    *(f32*)(p + 0x640) = zero;
    *(f32*)(p + 0x644) = zero;
    if (table != NULL) {
        u8* e = AnimSet_FindActiveRecordByHash(table, kHashTableB, (s32)(*(u8**)(p + 0xA0)));
        while (e != NULL) {
            scale *= *(f32*)(e + 0x10);
            e = AnimSet_FindNextRecordByHash(table, kHashTableB, (s32)(*(u8**)(p + 0xA0)), e);
        }
    }
    *(f32*)(*(u8**)(p + 0xA0) + 0xE8) = scale;
}
}

#include "game/clip_ring.h"
#include "system/sys.h"

extern "C" {
void SgAnimPlayer_Destroy(void* p);

void* EventPost(s32 id, void* sender);

u8*   Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                           // 0x8005CA88

extern u8   gEntityProjectileVtable[];                // 0x80359ED8 (vtable)

extern const char lbl_80359ECC[];          // 0x80359ECC ("projectile")

s32   WaypointRef_IsValid(u8* key);

extern u8     gDefaultNodeRef[];

void  AnimActor_PlayClip(u8* obj, u8* entry, s32 a, s32 b, f32 c, f32 d);  // 0x8018B2CC

extern f32 lbl_805FFAA8;  // 0x805FFAA8

u8*     AnimActor_FindSlotByKey(u8* base, u32 key);                         // 0x8018C48C

extern u8 lbl_803C53A8[];  // 0x803C53A8 (3-float record)

extern u8 lbl_803C53B8[];  // 0x803C53B8 (3-float record)

extern f32 lbl_805FD238;  // 0x805FD238

extern f32 lbl_805FD23C;  // 0x805FD23C

void QuatGetAxisXY(Quat* q, Vec3* out);                       // 0x801453BC

void*  AnimActor_PlaySlotClip(u8* b, u8* entry, s32 a, f32 x, f32 y, s32 c, s32 d);  // 0x8018B78C
}

extern "C" s32 fn_8004CB10(u8*);

extern "C" u8* Entity_CompositeCharacterEnemy_Delete(u8*, s32);

extern "C" void CharacterSetLimbPart(u8*, s32, void*);           // 0x8004CAB4

extern "C" u8*  Character_Delete(u8*, s32);                      // 0x8004B754

extern "C" void AiCharacter_Update(u8*, f32);                    // 0x8005DC04

// out = L * P for 4x3 row-vector matrices (3 rotation rows then translation). Operands are
// loaded first, so out may alias L or P.
static void Mat43Mul(f32* out, const f32* L, const f32* P) {
    f32 l[12], p[12];
    for (int i = 0; i < 12; i++) { l[i] = L[i]; p[i] = P[i]; }
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            out[r * 3 + c] = p[6 + c] * l[r * 3 + 2] + (p[c] * l[r * 3] + p[3 + c] * l[r * 3 + 1]);
        }
    }
    for (int c = 0; c < 3; c++) {
        out[9 + c] = p[9 + c] + (p[6 + c] * l[11] + (p[c] * l[9] + p[3 + c] * l[10]));
    }
}

// Local matrix of a bone: rotation from the quaternion at n+0xC, translation from n+0x0.
static void BoneLocalMatrix(f32* L, const f32* n) {
    f32 q0 = n[3], q1 = n[4], q2 = n[5], q3 = n[6];
    f32 a = 2.0f * q0, b = 2.0f * q1, c = 2.0f * q2;
    f32 b11 = b * q1, c22 = c * q2, c3 = c * q3, b0 = b * q0, b3 = b * q3;
    f32 c0 = c * q0, a00 = a * q0, a3 = a * q3, c1 = c * q1;
    L[0] = 1.0f - (b11 + c22);
    L[1] = b0 + c3;
    L[2] = c0 - b3;
    L[3] = b0 - c3;
    L[4] = 1.0f - (a00 + c22);
    L[5] = c1 + a3;
    L[6] = c0 + b3;
    L[7] = c1 - a3;
    L[8] = 1.0f - (a00 + b11);
    L[9] = n[0];
    L[10] = n[1];
    L[11] = n[2];
}

static inline f32 Rsqrt(f32 v) { return 1.0f / sqrtf(v); }

// 0x8001AFB4
extern "C" void fn_8001AFB4(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x24) = a4;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x42C) = 0;
    *(u8*)(a3 + 0x430) = 0;
}

// 0x8004B56C
extern "C" void Thunk_AiCharacter_Update(u8* a3, f32 f1) { AiCharacter_Update(a3, f1); }  // lint:ok AiCharacter_Update is AiCharacter_Update in the asm

// 0x8004B570
extern "C" void fn_8004B570(void) {}

// 0x8004B574
extern "C" s32 fn_8004B574(void) {
    return 0;
}

// 0x8004B57C
extern "C" s32 fn_8004B57C(void) {
    return 0;
}

// 0x8004B584
extern "C" u8* fn_8004B584(u8* a3) {
    return a3 + 0x6D8;
}

extern "C" {
// 0x8004B5AC
// Returns 1 when the float at +0x24 of the sub-record at +4 is <= lbl_805FD238, else 0.
s32 fn_8004B5AC(u8* p) {
    f32 v = *(f32*)(*(u8**)(p + 0x4) + 0x24);
    return v <= lbl_805FD238 ? 1 : 0;
}

// 0x8004B5CC
// Sets the record {a, b, a} from two constants.
void fn_8004B5CC(void) {
    f32 a = lbl_805FD238;
    f32 b = lbl_805FD23C;
    *(f32*)(lbl_803C53A8 + 0x0) = a;
    *(f32*)(lbl_803C53A8 + 0x4) = b;
    *(f32*)(lbl_803C53A8 + 0x8) = a;
}
}

// 0x8004B5EC
extern "C" void Thunk_CharacterSetLimbPart(u8* a3, s32 a4, u8* a5) { CharacterSetLimbPart(a3 - 0xC48, a4, a5); }  // lint:ok CharacterSetLimbPart is CharacterSetLimbPart in the asm

// 0x8004B5F4
extern "C" s32 fn_8004B5F4(u8* a3) {
    u8* t0 = a3 + -3144;
    return (s32)(fn_8004CB10(t0));
}

// 0x8004B5FC
extern "C" u8* Thunk_Entity_CompositeCharacterEnemy_Delete(u8* a3, s32 a4) {
    u8* t0 = a3 + -3144;
    return Entity_CompositeCharacterEnemy_Delete(t0, a4);
}

extern "C" {
// 0x8004E56C
// Sets the record {a, b, a} from two constants.
void fn_8004E56C(void) {
    f32 a = lbl_805FD240;
    f32 b = lbl_805FD244;
    *(f32*)(lbl_803C53B8 + 0x0) = a;
    *(f32*)(lbl_803C53B8 + 0x4) = b;
    *(f32*)(lbl_803C53B8 + 0x8) = a;
}
}

// 0x8004E58C
extern "C" u8* Thunk_Character_Delete(u8* a3, s32 a4) { return Character_Delete(a3 - 0xC48, a4); }  // lint:ok Character_Delete is Character_Delete in the asm

// 0x800549F4
extern "C" f32 fn_800549F4(u8* a3) {
    return *(f32*)(a3 + 0x24);
}

// 0x80054A30
extern "C" u32 fn_80054A30(u8* a3) {
    return *(u32*)(a3 + 0x838) & 0x08000000u;
}

// 0x80054A68
extern "C" u32 fn_80054A68(u8* a3) {
    return *(u32*)(a3 + 0x838) & 0x02000000u;
}

// 0x80054A74
extern "C" u32 Hud_HasCurrentConversation(u8* a3) {
    return *(u32*)(a3 + 0x42C) != 0;
}

// 0x80054A88
extern "C" u32 fn_80054A88(u8* a3) {
    return *(u8*)(a3 + 0x430);
}

extern "C" {
// 0x80054B38
// Clears the bits in arg1 from the word at arg0.
void fn_80054B38(u8* arg0, s32 arg1) {
    *(s32*)arg0 &= ~arg1;
}
}

// Character physics tuning.
// 0x8005C3F0
void SetGroundFriction(u32 a3, f32 f1) { *(f32*)(a3 + 0x860) = f1; }

// 0x8005C3F8
void SetGroundFrictionToDefault(u32 a3) { *(f32*)(a3 + 0x860) = lbl_805FD318; }

// 0x8005C404
void SetAirFriction(u32 a3, f32 f1) { *(f32*)(a3 + 0x85C) = f1; }

// 0x8005C40C
void SetAirFrictionToDefault(u32 a3) { *(f32*)(a3 + 0x85C) = lbl_805FD300; }

// Collision and prop flags.
// 0x8005C418
void SetPropCollision(u32 a3, s32 a4) {
    u8* o = *(u8**)(a3 + 4);
    if (a4 == 0) {
        *(u32*)(o + 0x20) |= 0x2000000u;
        return;
    }
    *(u32*)(o + 0x20) &= 0xFDFFFFFFu;
}

// 0x8005C448
void SetCharCollision(u32 a3, s32 a4) {
    u8* o = *(u8**)(a3 + 4);
    if (a4 == 0) {
        *(u32*)(o + 0x20) |= 0x40000000u;
        return;
    }
    *(u32*)(o + 0x20) &= 0xBFFFFFFFu;
}

// 0x8005C478
s32 ChooseFlailingLand(u32 a3, s32 a4) { return 0; }

extern "C" {
// 0x80068EE8
// Script callback (type 0x7): constructs a projectile entity (base ctor, vtable gEntityProjectileVtable, child
// flags |= 0x80 and state 7), sets bits 3 of +0xB8 and names it "projectile". Always returns true.
u32 /*0x06*/ CreateProjectileEntityCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (obj != NULL) {
        Entity_Dynamic_Construct(obj, 7, NULL, 0);
        u8* child = *(u8**)(obj + 0x4);
        *(void**)obj = gEntityProjectileVtable;
        if (child != NULL) {
            *(u32*)(child + 0x1C) |= 0x80;
            *(u8*)(*(u8**)(obj + 0x4) + 0x34) = 7;
        }
    }
    *(u32*)(obj + 0xB8) |= 3;
    strcpy((char*)(obj + 0x108), lbl_80359ECC);
    return 1;
}

// 0x800D8114
void fn_800D8114(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x44);
    if (temp != NULL) {
        fn_8001AFB4(temp, 0);
        temp = *(u8**)(arg0 + 0x44);
        if (*(s32*)(temp + 0x434) != 0) {
            *(s32*)(temp + 0x434) = 0;
        }
    }
}

// 0x80121EC0
// Rotates the vector arg2 by the orientation that maps the camera's forward direction
// (horizontal component of the direction from arg0's position to arg1's) onto +Z (q * v * conj(q)).
void fn_80121EC0(u8* arg0, u8* arg1, f32* arg2) {
    Vec3 dir;       // sp98
    f32 q[4];       // sp88
    f32 n[3];       // sp6C
    f32 up[3];      // sp60

    QuatGetAxisXY((Quat*)(*(u8**)(arg0 + 0x4) + 0xC), &dir);
    u8* pb = *(u8**)(arg1 + 0x4);
    u8* pa = *(u8**)(arg0 + 0x4);
    f32 d0 = *(f32*)(pb + 0x0) - *(f32*)(pa + 0x0);
    f32 d1 = *(f32*)(pb + 0x4) - *(f32*)(pa + 0x4);
    f32 d2 = *(f32*)(pb + 0x8) - *(f32*)(pa + 0x8);
    if (((dir.z * d2) + ((dir.x * d0) + (dir.y * d1))) < 0.0f) {
        dir.x = d0;
        dir.y = d1;
        dir.z = d2;
    }
    f32 dx = dir.x;
    dir.z = 0.0f;
    f32 len2 = (0.0f * 0.0f) + ((dx * dx) + (dir.y * dir.y));
    if (len2 == 0.0f) {
        n[2] = 0.0f;
        n[1] = 0.0f;
        n[0] = 0.0f;
    } else {
        f32 r = Rsqrt(len2);
        n[0] = dx * r;
        n[1] = dir.y * r;
        n[2] = 0.0f * r;
    }
    dir.x = n[0];
    dir.y = n[1];
    dir.z = n[2];
    up[1] = 0.0f;
    up[0] = 0.0f;
    up[2] = 1.0f;
    fn_801458B0(q, &dir.x, up);

    f32 x = q[0], y = q[1], z = q[2], w = q[3];
    f32 vx = arg2[0], vz = arg2[2], vy = arg2[1];
    f32 cx = -x, cz = -z, cy = -y;
    // t = q * v (v as a pure quaternion)
    f32 X1 = ((y * vz) + ((w * vx) + (x * 0.0f))) - (z * vy);
    f32 W1 = (((w * 0.0f) - (x * vx)) - (y * vy)) - (z * vz);
    f32 Y1 = (z * vx) + ((y * 0.0f) + ((w * vy) - (x * vz)));
    f32 Z1 = (z * 0.0f) + (((w * vz) + (x * vy)) - (y * vx));
    // result = t * conj(q)
    f32 Rx = ((Y1 * cz) + ((W1 * cx) + (X1 * w))) - (Z1 * cy);
    f32 Ry = (Z1 * cx) + ((Y1 * w) + ((W1 * cy) - (X1 * cz)));
    f32 Rz = (Z1 * w) + (((W1 * cz) + (X1 * cy)) - (Y1 * cx));
    arg2[0] = Rx;
    arg2[1] = Ry;
    arg2[2] = Rz;
}

// 0x80173EB0
// Same bone walk as Skeleton_BuildBoneMatrices, but bone arg1 uses the supplied matrix arg2 as its local
// matrix, and only bones from arg1 on are written. Stops early after bone arg1 unless its op
// has bit 0 set, or when a pop would go below the mark set at bone arg1.
void Skeleton_BuildBoneMatricesFrom(u8* arg0, s32 arg1, u8* arg2) {
    f32 root[12];
    f32* stack[65];
    f32** stk;
    f32** mark = NULL;
    f32* parent;
    s32 n;
    if (*(u8**)(arg0 + 0x1C) != NULL) {
        const f32* s = *(f32**)(arg0 + 0x1C);
        for (int i = 0; i < 12; i++) root[i] = s[i];
    } else {
        for (int i = 0; i < 12; i++) root[i] = 0.0f;
        root[0] = root[4] = root[8] = 1.0f;
    }
    parent = root;
    stack[0] = parent;
    stk = stack + 1;
    n = *(s32*)(arg0 + 0x8);
    for (s32 i = 0; i < n; i++) {
        f32 L[12];
        f32* out = (f32*)(*(u8**)(arg0 + 0x4) + i * 0x30);
        s32 op = *(s32*)(*(u8**)(arg0 + 0xC) + i * 8 + 4);
        if (i == arg1) {
            for (int k = 0; k < 12; k++) L[k] = ((const f32*)arg2)[k];
        } else {
            u8* anim = *(u8**)(arg0 + 0x14);
            u8* node = anim + *(s32*)(anim + 0x8) + i * *(s32*)(anim + 0x18);
            BoneLocalMatrix(L, (const f32*)node);
        }
        if (i >= arg1) {
            Mat43Mul(out, L, parent);
            if (i == arg1) {
                if (!(op & 1)) return;
                mark = stk;
            }
        }
        switch (op) {
        case 1:
            *stk++ = parent;
            parent = out;
            break;
        case 2:
            if (stk == mark) return;
            parent = *--stk;
            break;
        case 3:
            parent = out;
            break;
        default:
            break;
        }
    }
}

// 0x8018C4D8
void UpperBodyAnims_ClearSlot(u8* obj) {
    u8* p = *(u8**)(obj + 0x4);
    if (p != NULL) {
        u8* q = *(u8**)(p + 0x14);
        *(s32*)(q + 0x1C) = 0;
    }
    *(s32*)(obj + 0x20) = -1;
    *(s32*)(obj + 0x14) = *(s32*)(obj + 0x14) | 0x20000;
}

// 0x801AC6B4
// Looks up an entry through the two-slot id table at +0x34 of the attached def and applies it
// to the object; returns 1 on success and links the def into the state at +0x84.
s32 fn_801AC6B4(u8* arg0, u8* arg1, u8* arg2) {
    u8* def = *(u8**)(arg0 + 0xC);
    u8* tbl = *(u8**)(def + 0x34);
    u16 id = *(u16*)(*(u8**)(arg2 + 0x4) + 0x32);

    s32 first = 0;
    for (s32 i = 0; i < 2; i++) {
        if ((s32)id == (s32)*(u16*)(tbl + 0x18 + i * 2)) {
            first = *(s32*)(tbl + 0x10 + i * 4);
            break;
        }
    }
    if (first == 0) id = 0;

    s32 idx = *(s32*)(def + 0x38);
    u8** list = NULL;
    for (s32 i = 0; i < 2; i++) {
        if ((s32)id == (s32)*(u16*)(tbl + 0x18 + i * 2)) {
            list = *(u8***)(tbl + 0x10 + i * 4);
            break;
        }
    }
    u8* entry = NULL;
    if (list != NULL && idx < *(s32*)(tbl + 0x1C) && idx >= 0) entry = list[idx];

    if (entry != NULL) {
        AnimActor_PlayClip(arg1, entry, 0x10000, *(s32*)(def + 0x2C), lbl_805FFAA8, lbl_805FFAA8);
        *(f32*)(arg1 + 0xB0) = lbl_805FFAA8;
        *(f32*)(arg1 + 0xE8) = lbl_805FFAA8;
        *(u8**)(arg2 + 0x84) = def;
        return 1;
    }
    return 0;
}

// 0x801AC7F0
// Clears up to three 0x24-byte slots at arg0+4 (freeing their payload) and posts event 0x7C to arg1 unless its flag 0x04000000 is set.
void UpperBodyAnims_ClearAll(u8* arg0, u8* arg1) {
    s32 n = 0;
    u8* slot = arg0 + 0x4;
    while (n < 3 && ((u32)*(s32*)slot + 0x10000u) != 0xFFFFu) {
        u8* payload = *(u8**)(slot + 0x4);
        if (payload != NULL) {
            SgAnimPlayer_Destroy(payload);
        }
        *(void**)(slot + 0x4) = NULL;
        *(s32*)(slot + 0x0) = -1;
        UpperBodyAnims_ClearSlot(slot);
        slot += 0x24;
        n++;
    }
    if (!(*(s32*)(*(u8**)(arg1 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x7C, arg1);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = -2;
        }
    }
}

// 0x801AC8A0
// Releases the entry for key arg1 in the table at arg0 (frees its +0x4 object, marks the slot -1),
// then posts event 0x7C to arg2 unless the flag 0x04000000 is set in arg2's +0x4 object.
void UpperBodyAnims_Release(u8* arg0, s32 arg1, u8* arg2) {
    u8* slot = AnimActor_FindSlotByKey(arg0, (u32)arg1);
    if (slot != NULL) {
        u8* sub = *(u8**)(slot + 0x4);
        if (sub != NULL) {
            SgAnimPlayer_Destroy(sub);
        }
        *(void**)(slot + 0x4) = NULL;
        *(s32*)(slot + 0x0) = -1;
        UpperBodyAnims_ClearSlot(slot);
    }
    if (!(*(s32*)(*(u8**)(arg2 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x7C, arg2);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = -1;
            *(s32*)(ev + 0x8) = arg1;
        }
    }
}

// 0x801AC944
// Starts (clip != NULL) or clears an anim clip slot: looks up the clip's track table entry for the
// obj's key (u16 at obj->+4->+0x32) and index clip+0x38, starts it with AnimActor_PlaySlotClip on b and stores
// the clip's +0 as the started object's +0x1C; or (clip == NULL) frees b's entry via AnimActor_FindSlotByKey.
// Posts event 0x7C (unless obj->+4->+0x20 bit 0x04000000 is set) carrying the clip id (+0x3C, or -1) and a.
// Returns 1 if a clip was started.
s32 UpperBodyAnims_SetClip(u8* clip, s32 a, u8* b, s32 c, u8* obj) {
    s32 started = 0;
    if (clip != NULL) {
        u16 key = *(u16*)(*(u8**)(obj + 4) + 0x32);
        u8* tbl = *(u8**)(clip + 0x34);
        u8* ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent == NULL) key = 0;
        s32 idx = *(s32*)(clip + 0x38);
        ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent != NULL && idx < *(s32*)(tbl + 0x1c) && idx >= 0) ent = *(u8**)(ent + idx * 4);
        else ent = NULL;
        if (ent != NULL) {
            u8* r = (u8*)AnimActor_PlaySlotClip(b, ent, *(s32*)(clip + 0xc), *(f32*)(clip + 0x1c), *(f32*)(clip + 0x20), a, c);
            if (r != NULL) {
                started = 1;
                *(f32*)(r + 0x1c) = *(f32*)clip;
            }
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = *(s32*)(clip + 0x3c);
                *(s32*)(ev + 8) = a;
            }
        }
    } else {
        u8* e = AnimActor_FindSlotByKey(b, (u32)a);  // r4 is still this function's own a
        if (e != NULL) {
            void* payload = *(void**)(e + 4);
            if (payload != NULL) SgAnimPlayer_Destroy(payload);
            *(void**)(e + 4) = NULL;
            *(s32*)(e + 0) = -1;
            UpperBodyAnims_ClearSlot(e);
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = -1;
                *(s32*)(ev + 8) = a;
            }
        }
    }
    return started;
}

// 0x801ED554
// Builds a 4-byte key from the default record (gDefaultNodeRef) or from arg1 (mode 2), looks it up,
// and copies the found or default record into arg0.
void fn_801ED554(u8* arg0, u8* arg1) {
    u8 key[4];
    u32 mode;
    u32 w;

    key[0] = gDefaultNodeRef[0];
    key[1] = gDefaultNodeRef[1];
    *(u16*)(key + 0x2) = *(u16*)(gDefaultNodeRef + 0x2);

    // The reference word is read as a whole so the code does not depend on byte order.
    w = NodeRefWord(arg1);
    mode = NodeRefKind(w);
    if (mode == 2) {
        key[1] = NodeRefByte1(w);
        key[0] = (u8)NodeRefNibble(w);
        *(u16*)(key + 0x2) = NodeRefHalf2(w);
    }
    if (WaypointRef_IsValid(key) != 0) {
        *(u16*)(arg0 + 0x2) = *(u16*)(key + 0x2);
        arg0[1] = key[1];
        arg0[0] = key[0];
        return;
    }
    *(u16*)(arg0 + 0x2) = *(u16*)(gDefaultNodeRef + 0x2);
    arg0[1] = gDefaultNodeRef[1];
    arg0[0] = gDefaultNodeRef[0];
}

// 0x801ED624
// Decodes a packed 4-byte record at q into the 4-byte record at p (type 3 only).
void fn_801ED624(u8* p, u8* q) {
    *(u8*)(p + 0x0) = 0xFF;
    *(u8*)(p + 0x1) = 0;
    *(u16*)(p + 0x2) = 0;
    // The reference word is read as a whole so the code does not depend on byte order.
    u32 w = NodeRefWord(q);
    if (NodeRefKind(w) != 3) {
        return;
    }
    *(u8*)(p + 0x0) = (u8)NodeRefHalf2(w);
    *(u8*)(p + 0x1) = NodeRefByte1(w);
    *(u16*)(p + 0x2) = (u16)NodeRefNibble(w);
}
}

// 0x8021D310
extern "C" u32 fn_8021D310(u8* a3) {
    return *(u8*)(a3 + 0x49);
}

// 0x8021D318
extern "C" u32 fn_8021D318(u8* a3) {
    return *(u8*)(a3 + 0x48);
}
