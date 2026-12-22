#include <string.h>
#include "game/character.h"
#include "game/game.h"
#include "types.h"
#include <math.h>
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/part.h"
#include "game/node_ref.h"
#include "game/clip_ring.h"
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "engine/engine.h"
#include <stdlib.h>
#include "system/sys.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
// script_callbacks.h is not included: its PlayCharacterAnimation takes u32 for the Character*.
void  PlayCharacterAnimation(Character* c, int a, u32 anim, int loop);

u8*   ObjDbLookup(void* db, s32 id);

u8*   ObjRefDtor(u8* ref, s32 flags);

s32   WorldGetPhase(void* world);                                        // 0x800D83A8

void CharacterBindNearestNode(u8* arg0);                                              // 0x80053418

void  fn_80053550(u8* ent, s32 a);                                       // 0x80053550

s32   ObjDbReleasePath(void* db, void* path, f32 a, f32 b);                  // 0x800D3C60

extern u8    gGame[];       // 0x803B53A0

extern void* gObjDb;        // 0x805FB180
}

#define PLAYER_ENT() (*(u8**)(gGame + 0xD614))

extern "C" {
u32   RandomU32(void);

void  TaskList_UnlinkEntry(u8* list, u8* entry);                        // 0x801E93EC

extern u8* gTaskTable;            // 0x805FB8D8 (effect pool)

typedef s32 (*ZonePoolCb)(u8* self, void* arg, f32 dt);
}

extern "C++" u8 gFlag805FB948;                // 0x805FB948 (two-player mode?)

extern "C" {
u8* Entity_CompositeCharacterEnemy_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8004B498

void Entity_CompositeCharacter_Construct(u8* p, s32 type, u8* rec, s32 reset);                                              // 0x8004B604

u8* Entity_CompositeCharacterPart_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x8004E684

u8* ExperimentMachine_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x80052530

u8* Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8005CA88

u8* Entity_Enemy_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x8005CC30

u8* Entity_Light_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8006307C

u8* Entity_Projectile_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x800636BC

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                  // 0x800690D4

u8* Entity_Hazard_Prop_Construct(u8* obj, s32 a1, void* a2, s32 a3);                   // 0x8006CCC4

u8* Entity_Challenge_Projector_Construct(u8* obj, s32 a, void* params, s32 b);                 // 0x8006CFA4

u8* Entity_Sensor_Construct(u8* p, s32 type, u8* rec, s32 reset);                        // 0x8006D2D0

u8* Entity_Static_Construct(u8* p, s32 type, u8* rec, s32 reset);                                            // 0x8006F61C

u8* Entity_Trigger_Script_Construct(u8* p, s32 type, u8* rec, s32 reset);                        // 0x8006F6BC

void* fn_801088C0(void* a0, u32 a1, void* a2);                        // 0x801088C0

void* FSM_Fixup(void* p);                                           // 0x801BC574

u8* Entity_Construct(u8*, s32, void*, s32);  // 0x801B4334

void RenderObjectDebug_Construct(u8* p);                                              // 0x801D94CC

void RenderObjectLight_Construct(u8* p);                                              // 0x801D9A24

void RenderObjectModel_Construct(u8* p);                                              // 0x801DA1CC

void RenderObjectModel_BindKeyTracks(u8* p);                                              // 0x801DA7C8

void RenderObjectWorld_Construct(u8* p);                                              // 0x801DA81C

void fn_801DB160(u8* p);                                              // 0x801DB160

extern u8 gScriptCtx[];                    // 0x803C4298
}

extern "C++" s32 gZoneResourceSize;

extern u8 gWorldState[];

extern "C" {
s32     RegisterScriptFunc(const char* name, s32 type, void* fn);      // 0x801DC91C

s32     InterpolateVector3Task_Update_SLERP(u8* a, void* b);

void    InterpolateVector3Task_DefaultSetVector3Callback(void);

s32     InterpolateQuaternionTask_Update_LERP(u8* a, void* b);

void    InterpolateQuaternionTask_DefaultSetQuaternionCallback(void);

extern u8  lbl_80385CE8[];      // 0x80385CE8 (script callback name table)

extern u8  gInterpVec3ScriptIds[];      // 0x804DD0C8 (vector3 interpolate ids)

extern u8  gInterpQuatScriptIds[];      // 0x804DD0D4 (quaternion interpolate ids)

extern s32 lbl_805FB8E0;        // 0x805FB8E0

extern s32 lbl_805FB8E4;        // 0x805FB8E4

extern f32 lbl_80600028;        // 0x80600028

u8* GetGlobalSettings(void);

s32 PointInBox(u8* zone, u8* box, u8* pos);

void RayQueryInit(u8* q);  // 0x801B11DC

extern u8 gCollisionPrimitiveSphereVtable[];  // vtable

extern u8 gCollisionPrimitiveHemisphereVtable[];  // vtable

extern u8 gCollisionPrimitiveAABBoxVtable[];  // vtable

extern u8 gCollisionPrimitiveLineSegVtable[];  // vtable

extern u8 gCollisionPrimitiveOBBoxVtable[];  // vtable

u8* GetWorldParams(void);  // 0x801F06FC

int    SysSprintf(char* buf, const char* fmt, ...);

void   PathBindNode(u8* holder, u8* obj, u8* data);                // 0x800D5110

void   fn_800D8100(u8* world);                                    // 0x800D8100

const char* FormatHashString(u32 hash);                                // 0x801EB708 (hash -> name for logs)

extern "C++" void HudReload(u8* obj);                              // 0x80006B60

extern "C++" u8  gParticleLibrary[];                                  // 0x8047C730 (combat results state)

void* MemAllocDefault(u32 size);                            // 0x801D4650

void BufferFree(void* p);                                   // 0x801D4980

BOOL     NetDriver_IsServerOrOffline(void);
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*UpdateFn)(void* self, s32 a);       // vtable + 0x18 on zone objects

extern "C" {
void* IdPoolNext(void* pool);                                              // 0x801E6EB0

void ScopedLockCtor(void*);  // 0x801F5384

void ScopedLockDtor(void*, s32);  // 0x801F53B0

void  ZoneLog(void* loader, const char* fmt, ...);                         // 0x8000CC30

void  fn_8004CEE8(void*);

void  fn_80131A18(u8* world, s32 slot, s32 flag);                          // 0x80131A18

void  fn_80131A1C(u8* world, s32 slot);                                    // 0x80131A1C

void  WorldResetLateSlots(u8* world);                                              // 0x80131C2C

void  fn_80132094(void);                                                   // 0x80132094

s32   fn_801333B0(void* world, s32 zone);                                  // 0x801333B0

void  ZoneSlot_Step(u8* world, s32 slot);                                    // 0x801353C0

u8*   fn_80138864(u8* p, s32 idx);                                         // 0x80138864

f32   BoxSignedDistance(const void* a, const void* b, const void* c);           // 0x801C065C

s32   Zone_IndexFromId(s32 zone);                                               // 0x801D3A60

void  AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);

void  SirLoader_Update(u8* obj, s32 a, f32 t);

BOOL  SirLoader_IsBusy(u8* p);

void  BoundsOfFourPoints(u8* p, Vec3* a, Vec3* b);                                // 0x801F1A48

extern s32 sZoneBudget;             // 0x805FB30C (world object count)

extern u8  gAsyncFileQueue[];           // 0x8048A8B4
}

extern u8  gSirLoader[];                // 0x8048A8F0

extern u32 sLoadFrames;              // 0x805FB2F8

extern u8  sWorldReady;              // 0x805FB2F0

extern u8  sReadyPending;            // 0x805FB2F1

extern u8  sReadyRequested;          // 0x805FB2F2

extern u8  sWorldSuspended;          // 0x805FB2F4

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

// Callback stored in gScriptFuncs[i].fn used by the interpolation tasks: (value, user data, task).
typedef void (*TaskValueFn)(void* value, void* arg, void* task);

// Easing callback: called with its own table entry and an f32, returns the eased factor.
typedef f32 (*EaseFn)(void* self, f32 x);

extern "C" {
void   fn_80145F9C(f32* out, f32* a, f32* b, f32 t);                     // 0x80145F9C (quaternion slerp)

extern ScriptFunc gScriptFuncs[];          // 0x80484230

extern f32  lbl_80600034;                  // 0x80600034 (1.0)

extern u8 gCIFixedEyeLookVtable[];                   // 0x8035FE60 (vtable)

extern u8 gCIPlayerOffsetVtable[];                   // 0x8035FF30 (vtable)

extern u8 gCIDirectionGuideVtable[];                   // 0x80360060 (vtable)

extern u8 gCIDistVtable[];                   // 0x803600B0 (vtable)

extern u8 gCIPitchVtable[];                   // 0x803600E8 (vtable)

extern u8 gCITrackTargetVtable[];                   // 0x80360120 (vtable)

extern u8 gCITrackTargetDanVtable[];                   // 0x80360168 (vtable)

void  CIDynamic_Construct(u8* p, void* arg);                                  // 0x800DEC28

u8*   CIFixedTrackPlayer_Construct(u8* p, void* a);                                     // 0x800E2FE8

void  NISCamera_Construct(u8* p);                                             // 0x800E42E8

void  CIPanner_Construct(u8* p);                                             // 0x800E5550

void  AstralFollowCamera_Construct(u8* p);                                             // 0x8009E818

u8*   Stitching_Camera_Construct(u8* p);                                             // 0x800D00B4

void  TemplateTable_Teardown(u8* p);                                             // 0x801DB1AC

s32   fn_80133134(void* world, s32 zone);                         // 0x80133134


}

extern f32         lbl_803C6F80[];            // 0x803C6F80 (default direction, 3 floats)

extern "C" {
s32      __cvt_fp2signed(s32 v);                                 // 0x80332ED0 (integer abs)

void     fn_801B1778(void* p, s32 a);                            // 0x801B1778

void     fn_801B4EA4(u8* obj, s32 flag);                         // 0x801B4EA4

void     DrawList_Sort(u8** list, s32 count);                      // 0x8012D468 (sorts the object list)

extern u8* gNearestOverlapObject;          // 0x805FB318 (nearest overlapping object found by WorldPostUpdate)

extern f32 gNearestOverlapDistSq;          // 0x805F8FF8 (its squared distance, -1 if none)

extern f32 lbl_805FEEE4;          // 0x805FEEE4 (-1.0f)

extern f32 lbl_805FEEE8;          // 0x805FEEE8 (2.0f)

extern f32 lbl_805FEEF8;          // 0x805FEEF8 (30.0f)

extern f32 lbl_805FEF00;          // 0x805FEF00 (0.5f)
}

extern "C++" void fn_801B51E0(u8* obj);                 // 0x801B51E0

extern "C++" void fn_801B5248(u8* obj, u8* other);      // 0x801B5248

extern "C" {
f32    cosf(f32 x);                                                 // 0x8033EC98 (MSL)

extern u8   gZoneLightTable[];        // 0x803E9FC8 (light table: array pointers)

extern f32  gZoneLightWeightTotal;          // 0x805FB320

extern u32  gZoneLightCount;          // 0x805FB324

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

void   HudSendEvent(void* mgr, s32 id, int a, int b);             // 0x801BBB68
}

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern "C" {
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)

extern f32 lbl_805FEB0C;                   // 0.0f

void  NodeRef_GetPosition(f32* out, u8* a1);                        // 0x801ED788

void  GameLog(int level, int category, const char* fmt, ...);

void  HudShowConversation(void* hud, s32 conversation); // 0x8001B0B8

void  HudUpdateScreens(void* screens, f32 dt);          // 0x801BB5BC

void  Hud_PopConversation(u8* hud);                             // 0x8001B164

void  Hud_PushConversation(void* hud);                           // 0x8001B128

u8*   Hud_FindConversation(u8* hud, u32 key);                    // 0x8001B044

void ConversationUpdate(f32 dt);                              // 0x80051940

void  SessionUpdateDisabled(u8* p, f32 dt);             // 0x80012B5C

void  GameUpdateCountdownTimer(u8* p, f32 dt);                       // 0x80012CB0

extern const char gStrZoneLoadQueueFull[];   // 0x80375BDC (ZoneLoadAsync: queue full message)

extern u8* gSaveSystem;            // 0x805FBBE0 (save block pointer)

extern f32 gFrameTime;            // 0x805FB918

void operator_delete(void* p);                                    // 0x801D426C

void __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0

u8*  fn_800D4B74(u8* p, s32 del);                                 // 0x800D4B74

u8*  fn_800D4BE8(u8* p, s32 del);                                 // 0x800D4BE8

void     __register_global_object(void* obj, void (*dtor)(void*), void* handle);

void     World_ClearZoneSlots(u8* world, u8* data, f32 v);       // 0x801268C8

u8*      World_Delete(u8* p, s32 del);                   // 0x801292D4 (deleting dtor)

extern f32 lbl_805FEEC8;   // 0x805FEEC8 (float constant)

extern f32 lbl_805FEEE0;   // 0x805FEEE0 (float constant)

extern u8  lbl_803E9F98[]; // 0x803E9F98 (three-float block)

extern u8  lbl_803E6CF0[]; // 0x803E6CF0 (global object handle)

extern f32 lbl_805FE608;  // 0x805FE608 (float constant)

extern f32 lbl_805FE60C;  // 0x805FE60C (float constant)

extern f32 lbl_805FE610;  // 0x805FE610 (float constant)

extern f32 lbl_805FE614;  // 0x805FE614 (float constant)

extern f32 lbl_803C6F60[];  // 0x803C6F60 (3-float vector)

extern f32 lbl_803C6F70[];  // 0x803C6F70 (3-float vector)

extern u8 lbl_803E9FA8[];  // 0x803E9FA8 (vec3 global)
}

typedef s32 (*VFnGet)(u8*);

extern "C" {
void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                           // 0x801C83AC

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0; 4th arg is a pointer in the asm

extern u8  gParticleEffectMgr[];          // effect manager

extern f32 lbl_805FE618;

u8*   WaypointRef_GetRecord(u8* key);                                   // 0x801C6BCC
}

typedef void (*ScriptCbA)(u8*, s32, u8*);

typedef void (*ScriptCbB)(u8*, u8*);

extern "C" {
BOOL  Task_IsValidId(u8* base, u16* id);                         // 0x801E7460

extern f32 lbl_8060002C;                                      // 0x8060002C

extern f32 lbl_80600030;                                      // 0x80600030
}

extern s32 lbl_805FB8E8;                // 0x805FB8E8 (script func id)

extern "C" {
void   ZoneRefList_PickNext(u8* out, u8* rec, u8* color, s32 a);          // 0x801C6C80
}

// 4-byte key used by the effect / color tables: two bytes then a halfword.
struct Key4 { u8 a; u8 b; u16 c; };

extern "C" {
extern u8  gSgPassTypeFuncs[];          // 0x80348F38 (dispatch table, handlers at +0x24 + idx*4)

typedef void (*HandlerFn)(void*, s32, u32);
}

static const f32 kTwoOverPi = 0.63661975f;  // 0x80600048

extern "C" {
void  EulerToQuat(Quat* out, const Vec3* euler);                                  // 0x80145B00

void  TaskList_AddHead(u8* out, u8* slot, u8* obj, u8* anim);                          // 0x801E86FC

extern s32  lbl_805FB8EC;              // 0x805FB8EC
}

extern "C" void Entity_Teardown(u8*);

extern "C" {
void ObjDbAddNodeToGroup(u8* db, u32 hash, u32 id);  // 0x800D42F4

void NodeRecordCopy(u8* dst, u8* src);  // 0x800D4DE8

void PathAdvanceWaypoint(u8** arg0);  // 0x800D6A24

BOOL ZoneIsLoaded(void* world, s32 zone);  // 0x8012F408

void World_UpdateProximityFades(u8* arg0, s32 arg1);  // 0x801C7570

void ZoneSlotInit(void* arg0);  // 0x801F2B40

s32 WorldGetEntityZone(void* world, void* entity);  // 0x80132458

s32 InterpolateVector3Task_Update_LERP(u8* task, void* arg);  // 0x801EA134

void InterpVec3Task_ComputeRate(u8* p, f32 scale);  // 0x801EA3C8

s32 InterpolateQuaternionTask_Update_SLERP(u8* task, void* arg);  // 0x801EA7F8

s32 WaypointFollowTask_Callback(u8* arg0, u8* arg1, f32 t);  // 0x801EACF4

s32 PathFollower_SetupInterpTasks(u8* obj, f32 t);  // 0x801EAFA4

extern "C" {
void InterpQuatTask_Setup(u8* task, u8** pts, s32 mode, s32 idA, s32 idB, f32 t, f32 t1);  // 0x801EA62C
}

// Copies the 0x404-byte object reference record for a junction into a stack buffer.
static inline void CopyObjRef(u8* dst, const u8* src) {
    *(s32*)dst = *(const s32*)src;
    memcpy(dst + 4, src + 4, 0x3F8);
    *(s32*)(dst + 0x3FC) = *(const s32*)(src + 0x3FC);
    *(s32*)(dst + 0x400) = *(const s32*)(src + 0x400);
}

// Sets the player's entity flags for a teleport (0x8000|0x10000000|0x4000|0x10000000).
static inline void MarkTeleported(u8* player) {
    *(u32*)(*(u8**)(player + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(player + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(player + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(player + 0x4) + 0x20) |= 0x10000000;
}

// Resolves a pool handle (low byte = slot, high byte = generation) to its entry, or NULL.
static u8* ZonePoolEntry(u16 h) {
    u8* pool = gTaskTable;
    u32 idx = h & 0xFF;
    if (idx < 0xFF && (h & 0xFF00) != 0) return pool + (idx << 7);
    return NULL;
}

// Calls the entry's callback with dt (adds dt to its timer first, stores the result byte at
// +0x7E). Returns 3 (finished) when the entry has no callback.
static s32 ZonePoolCall(u8* e, f32 dt) {
    s32 r = 3;
    if (*(ZonePoolCb*)(e + 0x6C) != NULL) {
        *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + dt;
        r = (*(ZonePoolCb*)(e + 0x6C))(e, *(void**)(e + 0x68), dt);
        e[0x7E] = (u8)r;
    }
    return r;
}

// Runs an entry's callback once with dt = 0 (state 0x40 while running, 0x80 when done).
static void ZonePoolRun(u8* e) {
    e[0x7F] = 0x40;
    ZonePoolCall(e, 0.0f);
    e[0x7F] = 0x80;
}

// Walks the entry chain starting at the list head: entries in state 0x40 are run, entries that
// were already finished (0x80) are handed to TaskList_UnlinkEntry. Clears the dirty flag (bit 1).
static void ZoneFlush(u8* z) {
    u8* e = ZonePoolEntry(*(u16*)(z + 0));
    while (e != NULL) {
        u8* next = ZonePoolEntry(*(u16*)(e + 0x78));
        u8 st = e[0x7F];
        if (st == 0x40 && st != 0x80) ZonePoolRun(e);
        if (st == 0x80) TaskList_UnlinkEntry(z, e);
        e = next;
    }
    *(u16*)(z + 6) = *(u16*)(z + 6) & 0xFFFD;
}

// Bounds-checked access to the entry table at db+0x2DCDC (0x88 bytes each, count at +0x36454);
// an out-of-range index yields entry 0.
static u8* DbGroup(u8* db, s32 i) {
    s32 c = *(s32*)(db + 0x36454);
    s32 r = i < 0 ? 0 : (i > c ? c : i);
    return (i == r) ? db + 0x2DCDC + i * 0x88 : db + 0x2DCDC;
}

// Same for the table at db+0x13284 (0x1AC bytes each, count at +0x2DCD8).
static u8* DbNode(u8* db, s32 i) {
    s32 c = *(s32*)(db + 0x2DCD8);
    s32 r = i < 0 ? 0 : (i > c ? c : i);
    return (i == r) ? db + 0x13284 + i * 0x1AC : db + 0x13284;
}

// Finds the last node whose id equals `id`; the result may be -1 (then DbNode yields node 0).
static s32 DbFindNode(u8* db, u32 id) {
    s32 j = *(s32*)(db + 0x2DCD8) - 1;
    for (s32 n = j + 1; j > -1 && n != 0; n--) {
        if (id == *(u32*)DbNode(db, j)) break;
        j--;
    }
    return j;
}
}

// Pointer to the target point of a path follower state (idx -4/-3 pick the end/start node).
static inline u8* PathTarget(u8* s) {
    s32 idx = *(s32*)(s + 0xC);
    if (idx == -4) return *(u8**)(*(u8**)(s + 0x10) + 8) + 0x34;
    if (idx == -3) return *(u8**)(*(u8**)(s + 0x10) + 4) + 0x34;
    u8* base = *(u8**)(s + 0x10);
    u8* tgt = base + 0x18;
    s32 n = *(s32*)(base + 0xD8);
    s32 c = (idx < 0) ? 0 : ((idx > n) ? n : idx);
    if (idx == c) tgt += idx * 0x10;
    return tgt;
}

extern "C" {
// Number of world slots: the sum of the 13 counters in the global settings block (0x34..0x64).
static s32 SlotCount213(void) {
    u8* gs = GetGlobalSettings();
    return *(s32*)(gs + 0x4C) + *(s32*)(gs + 0x34) + *(s32*)(gs + 0x50) + *(s32*)(gs + 0x54) +
           *(s32*)(gs + 0x58) + *(s32*)(gs + 0x5C) + *(s32*)(gs + 0x60) + *(s32*)(gs + 0x64) +
           *(s32*)(gs + 0x38) + *(s32*)(gs + 0x3C) + *(s32*)(gs + 0x40) + *(s32*)(gs + 0x44) +
           *(s32*)(gs + 0x48);
}

// Zone record for zone id z, or NULL: ids 1..count come from the world's zone table; ids above
// the first counter (+0x68) up to the last category range map into the same table
// (the original tests four consecutive id ranges, which together form one range).
static u8* ZoneRecord213(s32 z) {
    u8* world = *(u8**)gWorldState;
    if (z > 0 && z <= *(s32*)(world + 4)) return *(u8**)(world + 0x1A4) + z * gZoneResourceSize;
    u8* gs = GetGlobalSettings();
    s32 s68 = *(s32*)(gs + 0x68);
    s32 s6c = *(s32*)(gs + 0x6C);
    s32 s70 = *(s32*)(gs + 0x70);
    s32 s74 = *(s32*)(gs + 0x74);
    s32 s78 = *(s32*)(gs + 0x78);
    s32 s7c = *(s32*)(gs + 0x7C);
    s32 s80 = *(s32*)(gs + 0x80);
    s32 s84 = *(s32*)(gs + 0x84);
    s32 s88 = *(s32*)(gs + 0x88);
    s32 s1 = s68 + s6c + s70 + s74 + s78 + s7c;
    // [s68+1, s1], [s1+1, s1+s80], [s1+s80+1, +s84], [.., +s88]
    if (s68 + 1 <= z && z <= s1 + s80 + s84 + s88) {
        return *(u8**)(world + 0x1A4) + z * gZoneResourceSize;
    }
    return NULL;
}
}

static inline s32 GS(u32 off) {
    return *(s32*)(GetGlobalSettings() + off);
}

// Number of zones: 13 per-category counters plus zone 0.
static inline s32 ZoneCountAll(void) {
    return GS(0x80) + GS(0x68) + GS(0x84) + GS(0x88) + GS(0x8C) + GS(0x90) + GS(0x94) + GS(0x98) +
           GS(0x6C) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C) + 1;
}

// Bounds-checked array element: an index outside [0, count] falls back to the first element.
static inline u8* ClampedAt(u8* base, s32 count, s32 i, s32 stride) {
    s32 c = i < 0 ? 0 : (i > count ? count : i);
    return i == c ? base + i * stride : base;
}

// Path database entry accessor (0x88-byte entries at +0x2DCDC, count at +0x36454); an index outside
// [0, count] falls back to entry 0.
static u8* DbEntry(u8* db, s32 i) {
    s32 n = *(s32*)(db + 0x36454);
    s32 c;
    if (i < 0) {
        c = 0;
    } else {
        c = i;
        if (i > n) c = n;
    }
    if (i != c) return db + 0x2DCDC;
    return db + 0x2DCDC + i * 0x88;
}

extern "C" {
// Sum of the s32 settings at offsets first..last (step 4) of the global settings block.
static s32 SettingsSum(s32 first, s32 last) {
    s32 sum = 0;
    s32 off;
    for (off = first; off <= last; off += 4) sum += *(s32*)(GetGlobalSettings() + off);
    return sum;
}
}

// Total number of world slots: the sum of the 13 per-type counts in the global settings.
static s32 WorldSlotCount(void) {
    u8* s = GetGlobalSettings();
    return *(s32*)(s + 0x48) + *(s32*)(s + 0x44) + *(s32*)(s + 0x40) + *(s32*)(s + 0x3c) +
           *(s32*)(s + 0x38) + *(s32*)(s + 0x64) + *(s32*)(s + 0x60) + *(s32*)(s + 0x5c) +
           *(s32*)(s + 0x58) + *(s32*)(s + 0x54) + *(s32*)(s + 0x50) + *(s32*)(s + 0x34) +
           *(s32*)(s + 0x4c);
}

// Pointer to the zone record with the given index; stride is gZoneResourceSize.
static inline u8* ZoneRecord(u8* world, s32 idx) {
    return *(u8**)(*(u8**)world + 0x1A4) + idx * gZoneResourceSize;
}

// Distance slot of a zone record: +0x24 for mode 1, +0x20 for every other mode.
static inline f32* ZoneDistSlot(u8* world, s32 idx, s32 mode) {
    return (f32*)(ZoneRecord(world, idx) + (mode == 1 ? 0x24 : 0x20));
}

// Releases the pending object slots queued at +0x294 (12 bytes each: flag, slot index, kind byte)
// and clears the queue count at +0x3294.
static void ReleasePendingSlots(u8* w) {
    if (*(s32*)(w + 0x3294) != 0) {
        u8* e = w;
        u32 i;
        for (i = 0; i < *(u32*)(w + 0x3294); i++) {
            if (*(s32*)(e + 0x294) != 0) {
                u8* z = *(u8**)(*(u8**)w + 0x1A4);
                if (*(u8*)(e + 0x29C) == 0) {
                    s32 last = *(s32*)(z + 0x94) - 1;
                    if (*(s32*)(e + 0x298) == last) *(s32*)(z + 0x94) = last;
                    *(void**)(*(u8**)(z + 0x120) + *(s32*)(e + 0x298) * 4) = NULL;
                } else {
                    s32 last = *(s32*)(z + 0x98) - 1;
                    if (*(s32*)(e + 0x298) == last) *(s32*)(z + 0x98) = last;
                    *(void**)(*(u8**)(z + 0x12C) + *(s32*)(e + 0x298) * 4) = NULL;
                }
            }
            e += 0xC;
        }
        *(s32*)(w + 0x3294) = 0;
    }
}

extern "C" {
// Sum of the thirteen consecutive counters at +0x34..+0x64 of the global settings, plus one
// (size of the per-zone / per-object lists WorldPostUpdate builds).
static s32 SettingsCountPlusOne() {
    s32 sum = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) {
        sum += *(s32*)(GetGlobalSettings() + off);
    }
    return sum + 1;
}

// Unloads/unlinks an object that is being replaced by an overlapping one: clears its pending flag
// (flag 0x8000), drops its sub-object (flag 0x4000) and then its children.
static void ReleaseObject(u8* obj) {
    u8* info = *(u8**)(obj + 0x4);
    if (*(u32*)(info + 0x20) & 0x8000) {
        fn_801B4EA4(obj, 0);
    }
    u8* sub = *(u8**)(obj + 0x8c);
    if (sub && (*(u32*)(*(u8**)(obj + 0x4) + 0x20) & 0x4000)) {
        fn_801B1778(sub, 0);
    }
    fn_801B51E0(obj);
}

// Squared centre distance between two objects when they overlap (squared distance <= squared sum of
// the two radii * 2), else -1.0.
static f32 OverlapDistSq(u8* a, u8* b) {
    u8* pb = *(u8**)(b + 0x4);
    u8* pa = *(u8**)(a + 0x4);
    f32 dx = *(f32*)(pa + 0x0) - *(f32*)(pb + 0x0);
    f32 dy = *(f32*)(pa + 0x4) - *(f32*)(pb + 0x4);
    f32 dz = *(f32*)(pa + 0x8) - *(f32*)(pb + 0x8);
    f32 r = lbl_805FEEE8 * *(f32*)(a + 0x14) + lbl_805FEEE8 * *(f32*)(b + 0x14);
    f32 d = dz * dz + (dx * dx + dy * dy);
    if (d <= r * r) return d;
    return lbl_805FEEE4;
}

// Sum of the 13 capacity counters in the global settings (+0x34..+0x64): total zone slots.
static s32 ZoneSlotCapacity(void) {
    s32 n = 0;
    n += *(s32*)(GetGlobalSettings() + 0x4c);
    n += *(s32*)(GetGlobalSettings() + 0x34);
    n += *(s32*)(GetGlobalSettings() + 0x50);
    n += *(s32*)(GetGlobalSettings() + 0x54);
    n += *(s32*)(GetGlobalSettings() + 0x58);
    n += *(s32*)(GetGlobalSettings() + 0x5c);
    n += *(s32*)(GetGlobalSettings() + 0x60);
    n += *(s32*)(GetGlobalSettings() + 0x64);
    n += *(s32*)(GetGlobalSettings() + 0x38);
    n += *(s32*)(GetGlobalSettings() + 0x3c);
    n += *(s32*)(GetGlobalSettings() + 0x40);
    n += *(s32*)(GetGlobalSettings() + 0x44);
    n += *(s32*)(GetGlobalSettings() + 0x48);
    return n;
}

// Entity of a zone resource by flat index: first the static list (stride-0x40 records at +0x8C,
// pointers at +0x120, count at +0x94), then the dynamic list (+0x90 / +0x12C).
static void ZoneEntity(u8* zr, s32 i, u8** rec, u8** item) {
    s32 n = *(s32*)(zr + 0x94);
    if (i < n) {
        *item = *(u8**)(*(u8**)(zr + 0x120) + i * 4);
        *rec = *(u8**)(zr + 0x8c) + i * 0x40;
    } else {
        *item = *(u8**)(*(u8**)(zr + 0x12c) + (i - n) * 4);
        *rec = *(u8**)(zr + 0x90) + (i - n) * 0x40;
    }
}
}

// Sum of the thirteen per-category counts in the global settings block.
static s32 SettingsSlotSum(void) {
    static const u8 offs[13] = {0x4C, 0x34, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x38, 0x3C, 0x40, 0x44, 0x48};
    s32 t = 0;
    for (int k = 0; k < 13; k++) t += *(s32*)(GetGlobalSettings() + offs[k]);
    return t;
}

// Animation slots are addressed by a 16-bit handle: low byte = table index (0xFF = invalid),
// high byte = generation (0 = invalid). Returns the 0x80-byte entry or NULL.
static inline u8* SlotFromHandle(u16 h) {
    u32 idx = h & 0xFF;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return gTaskTable + (idx << 7);
    return NULL;
}

extern "C" {
// Looks up the keyframe/waypoint record for the 4-byte key at p (two bytes + a halfword).
static u8* LookupKey(const u8* p) {
    u8 key[4];
    key[0] = p[0];
    key[1] = p[1];
    *(u16*)(key + 2) = *(const u16*)(p + 2);
    return WaypointRef_GetRecord(key);
}
}

// 0x80063620
extern "C" void Entity_Light_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

extern "C" {
// 0x800D3D6C
// Links the path records (0x1AC bytes each at +0x13284, four slots per record) to the nodes
// (0xDC bytes each at +0x575C) whose hash matches, then warns about nodes left without both links.
void PathCheckFullyConnected(u8* db) {
    char buf[0x100];
    u8* aBase = db + 0x13284;
    u8* bBase = db + 0x575C;

    for (s32 a = *(s32*)(db + 0x2DCD8) - 1; a > -1; a--) {
        for (s32 k = 0, off = 0; k < 4; k++, off += 4) {
            s32 nA = *(s32*)(db + 0x2DCD8);
            u8* rec = ClampedAt(aBase, nA, a, 0x1AC);
            if (*(u32*)(rec + off + 0x14) == 0) {
                *(u32*)(ClampedAt(aBase, nA, a, 0x1AC) + off + 0x4) = 0;
                continue;
            }
            for (s32 b = *(s32*)(db + 0x13280) - 1; b > -1; b--) {
                s32 nB = *(s32*)(db + 0x13280);
                if (*(u32*)(ClampedAt(aBase, nA, a, 0x1AC) + off + 0x14) !=
                    *(u32*)ClampedAt(bBase, nB, b, 0xDC)) {
                    continue;
                }
                *(u8**)(ClampedAt(aBase, nA, a, 0x1AC) + off + 0x4) = ClampedAt(bBase, nB, b, 0xDC);
                u8* node = bBase + b * 0xDC;
                for (s32 j = 0, joff = 0; j < 2; j++, joff += 4) {
                    nB = *(s32*)(db + 0x13280);
                    u8* sel = ClampedAt(bBase, nB, b, 0xDC);
                    if (*(u32*)(sel + joff + 0xC) == *(u32*)ClampedAt(aBase, nA, a, 0x1AC)) {
                        if (b != (b < 0 ? 0 : (b > nB ? nB : b))) node = bBase;
                        *(u8**)(node + j * 4 + 0x4) = ClampedAt(aBase, nA, a, 0x1AC);
                        break;
                    }
                }
                break;
            }
        }
    }
    for (s32 b = *(s32*)(db + 0x13280) - 1; b > -1; b--) {
        s32 nB = *(s32*)(db + 0x13280);
        if (*(s32*)(ClampedAt(bBase, nB, b, 0xDC) + 0x4) == 0 ||
            *(s32*)(ClampedAt(bBase, nB, b, 0xDC) + 0x8) == 0) {
            SysSprintf(buf, "Path %s not fully connected\n",
                       FormatHashString(*(u32*)ClampedAt(bBase, nB, b, 0xDC)));
        }
    }
    PathBindNode(db, db + 0x404, db + 0x13284);
}

// 0x800D424C
// Appends a fresh path record (up to 0xFF) and then registers each hash in arg1's list (+0x68, count
// at +0x90) against the id at arg1+0.
void ObjDbAddNode(u8* db, u8* arg1) {
    s32 n = *(s32*)(db + 0x2DCD8);
    if (n < 0xFF) {
        NodeRecordCopy(db + 0x13284 + n * 0x1AC, arg1);
        *(s32*)(db + 0x2DCD8) = *(s32*)(db + 0x2DCD8) + 1;
    }
    u8* p = arg1;
    for (s32 i = 0; i < *(s32*)(arg1 + 0x90); i++) {
        ObjDbAddNodeToGroup(db, *(u32*)(p + 0x68), *(u32*)(arg1 + 0x0));
        p += 4;
    }
}

// 0x800D42F4
// Registers id under hash in the path database: appends id to the entry with that key (count at +0x84),
// or creates a new entry (up to 0xFF) holding it.
void ObjDbAddNodeToGroup(u8* db, u32 hash, u32 id) {
    s32 found = -1;
    s32 n = *(s32*)(db + 0x36454);
    for (s32 i = n - 1; i > -1; i--) {
        if ((s32)hash == *(s32*)DbEntry(db, i)) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        u8* base = DbEntry(db, found);
        u8* ent = DbEntry(db, found);
        *(u32*)(base + *(u32*)(ent + 0x84) * 4 + 0x4) = id;
        u8* cnt = DbEntry(db, found);
        *(s32*)(cnt + 0x84) = *(s32*)(cnt + 0x84) + 1;
        return;
    }
    s32 tmp[0x22];
    for (s32 k = 0; k < 0x22; k++) tmp[k] = 0;
    tmp[0] = (s32)hash;
    tmp[1] = (s32)id;
    tmp[0x21] = 1;
    s32 cur = *(s32*)(db + 0x36454);
    if (cur < 0xFF) {
        u8* e = db + 0x2DCDC + cur * 0x88;
        *(s32*)(e + 0x0) = (s32)hash;
        for (s32 k = 1; k < 0x21; k++) *(s32*)(e + k * 4) = tmp[k];
        *(s32*)(e + 0x84) = tmp[0x21];
        *(s32*)(db + 0x36454) = *(s32*)(db + 0x36454) + 1;
    }
}

// 0x800D44F4
// Deleting destructor: destroys the two embedded arrays, base dtor ObjRefDtor(-1), frees if del > 0.
u8* ObjDb_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* p = arg0 + 0x575C;
        if (p != NULL) {
            __destroy_arr(p, (void (*)(void*, s32))fn_800D4B74, 0xDC, 0xFF);
        }
        p = arg0 + 0x428;
        if (p != NULL) {
            __destroy_arr(p, (void (*)(void*, s32))fn_800D4BE8, 0x428, 0x14);
        }
        ObjRefDtor(arg0, -1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800D4588
// Finds the entry (0x1AC bytes each, from arg0+0x13284, count at arg0+0x2DCD8) whose position
// (+0x34) is nearest to the point arg1 (initial limit 100000 squared-distance) and returns its
// first word, or NULL if none is closer.
u8* ObjDbFindNearestNode(u8* arg0, u8* arg1) {
    f32 best = 100000.0f;
    u8* sel = NULL;
    s32 n = *(s32*)(arg0 + 0x2DCD8);
    for (s32 i = n - 1; i > -1; i--) {
        u8* e = arg0 + 0x13284 + i * 0x1AC;   // i is always inside 0..n-1 here
        f32 dx = *(f32*)(e + 0x34) - *(f32*)(arg1 + 0);
        f32 dy = *(f32*)(e + 0x38) - *(f32*)(arg1 + 4);
        f32 dz = *(f32*)(e + 0x3C) - *(f32*)(arg1 + 8);
        f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
        if (d2 < best) {
            sel = e;
            best = d2;
        }
    }
    return sel != NULL ? *(u8**)sel : NULL;
}

// 0x800D4730
// Picks a random node id from group `id` (group entry: id +0, count +0x84, node ids from +4)
// whose node is free (node word +0x54 == 0). Tries the random pick first, then up to `count`
// further picks stepping by 1 % count. Returns the node id, or 0 when none is free / the group
// does not exist.
s32 ObjDbPickFreeNodeInGroup(void* dbp, s32 id) {
    u8* db = (u8*)dbp;
    u32 val = 0;
    s32 gi = *(s32*)(db + 0x36454) - 1;
    for (s32 n = gi + 1; gi > -1 && n != 0; n--, gi--) {
        if (id != *(s32*)DbGroup(db, gi)) continue;
        u8* grp = DbGroup(db, gi);
        s32 k = (s32)((f32)RandomU32() * 2.3283064e-10f) % *(s32*)(grp + 0x84);
        val = *(u32*)(DbGroup(db, gi) + 4 + k * 4);
        s32 j = DbFindNode(db, val);
        if (*(s32*)(DbNode(db, j) + 0x54) != 0) {
            val = 0;
            for (s32 tries = 0; tries < *(s32*)(DbGroup(db, gi) + 0x84); tries++) {
                s32 m = *(s32*)(DbGroup(db, gi) + 0x84);
                k += 1 - ((1 / m) * m);
                val = *(u32*)(DbGroup(db, gi) + 4 + k * 4);
                j = DbFindNode(db, val);
                if (*(s32*)(DbNode(db, j) + 0x54) == 0) return (s32)val;
                val = 0;
            }
        }
        return (s32)val;
    }
    return (s32)val;
}
}

// 0x800D4B68
// Clears the word at 0xD8; the original leaves its argument in r3, so the object comes back.
extern "C" u8* fn_800D4B68(u8* a3) {
    *(u32*)(a3 + 0xD8) = 0;
    return a3;
}

extern "C" {
// 0x800D4C44
// Resets the default vector lbl_803C6F60.
void fn_800D4C44(void) {
    lbl_803C6F60[0] = lbl_805FE608;
    lbl_803C6F60[1] = lbl_805FE60C;
    lbl_803C6F60[2] = lbl_805FE608;
}

// 0x800D4C64
// Clears a 0x1AC-byte record: zero words at +0..+0x30 and +0x50..+0x5C, floats +0x34..+0x3C = 0,
// flag words +0x40 and +0x60 = 1, bytes +0x64 = 0 and +0x9C = 1, and memsets at +0x44 (12 bytes)
// and +0x68 (0x28 bytes); +0x90..+0xA0 and +0xA4..+0x1A8 are zeroed. Returns p.
u8* NodeRecord_Init(u8* arg0) {
    for (s32 off = 0; off <= 0x30; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    *(f32*)(arg0 + 0x34) = 0.0f;
    *(f32*)(arg0 + 0x38) = 0.0f;
    *(f32*)(arg0 + 0x3C) = 0.0f;
    *(s32*)(arg0 + 0x40) = 1;
    memset(arg0 + 0x44, 0, 0xC);
    *(s32*)(arg0 + 0x50) = 0;
    *(s32*)(arg0 + 0x54) = 0;
    *(s32*)(arg0 + 0x58) = 0;
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 1;
    *(u8*)(arg0 + 0x64) = 0;
    memset(arg0 + 0x68, 0, 0x28);
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0x94) = 0;
    *(s32*)(arg0 + 0x98) = 0;
    *(u8*)(arg0 + 0x9C) = 1;
    *(s32*)(arg0 + 0xA0) = 0;
    for (s32 off = 0xA4; off <= 0x1A0; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    *(s32*)(arg0 + 0x1A4) = 0;
    *(s32*)(arg0 + 0x1A8) = 0;
    return arg0;
}

// 0x800D4DE8
// Copies a 0x1AC-byte path record from src to dst (field by field; the bytes at +0x65..0x67 and
// +0x9D..0x9F are not copied).
void NodeRecordCopy(u8* dst, u8* src) {
    *(s32*)(dst + 0x0) = *(s32*)(src + 0x0);
    *(s32*)(dst + 0x4) = *(s32*)(src + 0x4);
    *(s32*)(dst + 0x14) = *(s32*)(src + 0x14);
    *(s32*)(dst + 0x24) = *(s32*)(src + 0x24);
    *(s32*)(dst + 0x8) = *(s32*)(src + 0x8);
    *(s32*)(dst + 0x18) = *(s32*)(src + 0x18);
    *(s32*)(dst + 0x28) = *(s32*)(src + 0x28);
    *(s32*)(dst + 0xC) = *(s32*)(src + 0xC);
    *(s32*)(dst + 0x1C) = *(s32*)(src + 0x1C);
    *(s32*)(dst + 0x2C) = *(s32*)(src + 0x2C);
    *(s32*)(dst + 0x10) = *(s32*)(src + 0x10);
    *(s32*)(dst + 0x20) = *(s32*)(src + 0x20);
    *(s32*)(dst + 0x30) = *(s32*)(src + 0x30);
    *(f32*)(dst + 0x34) = *(f32*)(src + 0x34);
    *(f32*)(dst + 0x38) = *(f32*)(src + 0x38);
    *(f32*)(dst + 0x3C) = *(f32*)(src + 0x3C);
    for (s32 o = 0x40; o <= 0x60; o += 4) *(s32*)(dst + o) = *(s32*)(src + o);
    *(u8*)(dst + 0x64) = *(u8*)(src + 0x64);
    for (s32 o = 0x68; o <= 0x98; o += 4) *(s32*)(dst + o) = *(s32*)(src + o);
    *(u8*)(dst + 0x9C) = *(u8*)(src + 0x9C);
    *(s32*)(dst + 0xA0) = *(s32*)(src + 0xA0);
    for (s32 o = 0xA4; o <= 0x1A4 - 4; o += 4) *(s32*)(dst + o) = *(s32*)(src + o);
    *(s32*)(dst + 0x1A4) = *(s32*)(src + 0x1A4);
    *(s32*)(dst + 0x1A8) = *(s32*)(src + 0x1A8);
}

// 0x800D5008
void PathRecordCopy(u8* arg0, u8* arg1) {
    u8* src = arg1;
    s32 i;

    *(s32*)(arg0 + 0xD8) = 0;
    for (i = 0; i < *(s32*)(arg1 + 0xD8); i++) {
        s32 n = *(s32*)(arg0 + 0xD8);
        if (n < 0xC) {
            u8* dst = arg0 + n * 0x10;
            *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
            *(f32*)(dst + 0x1C) = *(f32*)(src + 0x1C);
            *(f32*)(dst + 0x20) = *(f32*)(src + 0x20);
            *(u8*)(dst + 0x24) = *(u8*)(src + 0x24);
            *(s32*)(arg0 + 0xD8) = n + 1;
        }
        src += 0x10;
    }
    *(s32*)(arg0 + 0x0) = *(s32*)(arg1 + 0x0);
    *(s32*)(arg0 + 0x4) = *(s32*)(arg1 + 0x4);
    *(s32*)(arg0 + 0x8) = *(s32*)(arg1 + 0x8);
    *(s32*)(arg0 + 0xC) = *(s32*)(arg1 + 0xC);
    *(s32*)(arg0 + 0x10) = *(s32*)(arg1 + 0x10);
    *(s32*)(arg0 + 0x14) = *(s32*)(arg1 + 0x14);
}

// 0x800D50A4
// Resets the default vector lbl_803C6F70.
void fn_800D50A4(void) {
    lbl_803C6F70[0] = lbl_805FE610;
    lbl_803C6F70[1] = lbl_805FE614;
    lbl_803C6F70[2] = lbl_805FE610;
}
}

// 0x800D50C4
extern "C" void fn_800D50C4(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
}

extern "C" {
// 0x800D5174
// Path follower step: moves the point at s+0x18 toward the current waypoint by speed*dt. When the
// step overshoots the waypoint it snaps to it, advances to the next waypoint (PathAdvanceWaypoint) and
// continues with the remaining distance; if the path ends (+0x14 set) it snaps to that end point.
void PathFollowStep(u8** self, f32 dt) {
    u8* s = *self;
    if (*(u8**)(s + 0x14) != NULL) return;
    if (*(s32*)(s + 0x8) != 0) return;
    f32 dist = *(f32*)(s + 0x0) * dt;
    f32 dist2 = dist * dist;
    u8* tgt = PathTarget(s);
    Vec3 d = { ((f32*)tgt)[0] - *(f32*)(s + 0x18), ((f32*)tgt)[1] - *(f32*)(s + 0x1C),
               ((f32*)tgt)[2] - *(f32*)(s + 0x20) };
    f32 len2 = d.z * d.z + (d.x * d.x + d.y * d.y);
    Vec3 dir = Vec3Normalized(d);
    *(f32*)(s + 0x18) = *(f32*)(s + 0x18) + dir.x * dist;
    *(f32*)(s + 0x1C) = *(f32*)(s + 0x1C) + dir.y * dist;
    *(f32*)(s + 0x20) = *(f32*)(s + 0x20) + dir.z * dist;
    if (dist2 <= len2) return;
    while (dist2 > len2) {
        s = *self;
        tgt = PathTarget(s);
        *(f32*)(s + 0x18) = ((f32*)tgt)[0];
        *(f32*)(s + 0x1C) = ((f32*)tgt)[1];
        *(f32*)(s + 0x20) = ((f32*)tgt)[2];
        f32 len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
        dist -= len;
        dist2 = dist * dist;
        PathAdvanceWaypoint(self);
        s = *self;
        u8* end = *(u8**)(s + 0x14);
        if (end != NULL) {
            *(f32*)(s + 0x18) = *(f32*)(end + 0x34);
            *(f32*)(s + 0x1C) = *(f32*)(end + 0x38);
            *(f32*)(s + 0x20) = *(f32*)(end + 0x3C);
            return;
        }
        tgt = PathTarget(s);
        d.x = ((f32*)tgt)[0] - *(f32*)(s + 0x18);
        d.y = ((f32*)tgt)[1] - *(f32*)(s + 0x1C);
        d.z = ((f32*)tgt)[2] - *(f32*)(s + 0x20);
        len2 = d.z * d.z + (d.x * d.x + d.y * d.y);
    }
    dir = Vec3Normalized(d);
    s = *self;
    *(f32*)(s + 0x18) = *(f32*)(s + 0x18) + dir.x * dist;
    *(f32*)(s + 0x1C) = *(f32*)(s + 0x1C) + dir.y * dist;
    *(f32*)(s + 0x20) = *(f32*)(s + 0x20) + dir.z * dist;
}
}

// 0x800D5660
// Address of the block at +0xA4 of the object held at +0x14 of the first word of a3; 0 when none.
extern "C" u32 fn_800D5660(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return (u32)(sub + 0xA4);
}

// 0x800D5680
extern "C" s32 fn_800D5680(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x1A8);
}

// 0x800D56A0
extern "C" s32 fn_800D56A0(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x1A4);
}

// 0x800D56C0
extern "C" s32 fn_800D56C0(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 1;
    }
    return *(s32*)(sub + 0x58);
}

extern "C" {
// 0x800D5724
// Direction from the path's current position to its target point. Uses the default vector
// lbl_803C6F80 when the state flag at +0x14 is set; otherwise the point is picked by the
// index at +0xC (-4 and -3 select the special points, others index the point list).
Vec3 PathGetDirection(PathFollower* p) {
    u8* st = *(u8**)p;
    Vec3 out;
    if (*(s32*)(st + 0x14) != 0) {
        out.x = lbl_803C6F80[0];
        out.y = lbl_803C6F80[1];
        out.z = lbl_803C6F80[2];
        return out;
    }
    s32 kind = *(s32*)(st + 0xC);
    u8* pt;
    if (kind == -4) {
        pt = *(u8**)(*(u8**)(st + 0x10) + 0x8) + 0x34;
    } else if (kind == -3) {
        pt = *(u8**)(*(u8**)(st + 0x10) + 0x4) + 0x34;
    } else {
        u8* g = *(u8**)(st + 0x10);
        pt = g + 0x18;
        s32 count = *(s32*)(g + 0xD8);
        s32 idx;
        if (kind < 0) {
            idx = 0;
        } else {
            idx = kind;
            if (kind > count) idx = count;
        }
        if (kind == idx) pt += kind * 0x10;
    }
    out.x = *(f32*)(pt + 0x0) - *(f32*)(st + 0x18);
    out.y = *(f32*)(pt + 0x4) - *(f32*)(st + 0x1C);
    out.z = *(f32*)(pt + 0x8) - *(f32*)(st + 0x20);
    return out;
}
}

// 0x800D5800
extern "C" s32 fn_800D5800(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x10);
    if (sub == 0) {
        return -1;
    }
    return *(s32*)(sub + 0x14);
}

// 0x800D5838
// Stores a4 at +0xA0 of the object held at +0x14 of the first word of a3; returns that object (0 if none).
extern "C" u8* PathSetNodeText(u8* a3, s32 a4) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    *(s32*)(sub + 0xA0) = a4;
    return sub;
}

extern "C" {
// 0x800D5850
// Bitmask of the exits (0..3) of the current path node that exist and are not blocked
// (blocked exits count when a != 0).
u32 PathGetExits(PathFollower* arg0, int arg1) {
    u8* node = *(u8**)(*(u8**)arg0 + 0x14);
    if (node == NULL) return 0;
    u32 mask = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(node + 0x4 + i * 4) != 0 && (*(s32*)(node + 0x24 + i * 4) == 0 || arg1 != 0)) {
            mask |= 1u << i;
        }
    }
    return mask;
}

// 0x800D5B1C
// Clears the effect slot at sub+0x50 (releasing it through ParticleEffectMgr_ReleaseGroup) and spawns an effect at the given position.
void PathSpawnNodeEffect(u8* arg0, s32 arg1, f32* arg2) {
    u8* sub = *(u8**)(*(u8**)arg0 + 0x14);
    if (sub != NULL) {
        if (*(u8**)(sub + 0x50) != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(sub + 0x50));
            *(s32*)(*(u8**)(*(u8**)arg0 + 0x14) + 0x50) = 0;
        }
        f32 vec[4];
        vec[0] = arg2[0];
        vec[1] = arg2[1];
        vec[2] = arg2[2];
        vec[3] = lbl_805FE618;
        SpawnEffectAt(gParticleEffectMgr, (u32)arg1, vec, (u8**)(*(u8**)(*(u8**)arg0 + 0x14) + 0x50));
    }
}

// 0x800D5C48
// Starts (arg1 != 0) or stops (arg1 == 0) the looping effect of the object's record at +0x14:
// type 4 and type 16 spawn their effect at the record's position and keep a handle at +0x50.
void PathSetNodeLoopEffect(u8* arg0, s32 arg1) {
    u8* rec = *(u8**)(*(u8**)arg0 + 0x14);
    if (rec != NULL) {
        if (arg1 != 0 && *(u8**)(rec + 0x50) == NULL) {
            switch (*(s32*)(rec + 0x40)) {
            case 4: {
                f32 pos[4];
                pos[0] = *(f32*)(rec + 0x34);
                pos[1] = *(f32*)(rec + 0x38);
                pos[2] = *(f32*)(rec + 0x3C);
                pos[3] = 0.0f;
                SpawnEffectAt(gParticleEffectMgr, 0x8BEBBC3Du, pos, (u8**)(rec + 0x50));
                break;
            }
            case 16: {
                f32 pos[4];
                pos[0] = *(f32*)(rec + 0x34);
                pos[1] = *(f32*)(rec + 0x38);
                pos[2] = *(f32*)(rec + 0x3C);
                pos[3] = 0.0f;
                SpawnEffectAt(gParticleEffectMgr, 0xE8774AA7u, pos, (u8**)(rec + 0x50));
                break;
            }
            }
        } else if (arg1 == 0) {
            u8* handle = *(u8**)(rec + 0x50);
            if (handle != NULL) {
                ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, handle);
                *(u8**)(*(u8**)(*(u8**)arg0 + 0x14) + 0x50) = NULL;
            }
        }
    }
}

// 0x800D5DE4
// Depth-first search through a node graph: each node has up to 4 edges (+0x4..+0x10, with
// edge-blocked flags at +0x24..+0x30). `arg0` is the visited list (count at +0x400, nodes from
// +0x4). Returns the first reachable node id (+0x0) whose flag byte +0x64 is set or whose
// type (+0x40) is 0x10, or 0.
s32 NodeGraphFindStop(u8* arg0, u8* arg1, s32 arg2) {
    if (arg1 == NULL) return 0;
    if (*(u8*)(arg1 + 0x64) != 0) return 0;

    s32 result = 0;
    u32 mask = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(arg1 + 0x4 + i * 4) != 0 &&
            (*(s32*)(arg1 + 0x24 + i * 4) == 0 || arg2 != 0)) {
            mask |= 1u << i;
        }
    }

    u8* edge = arg1;
    for (s32 i = 0; i < 4; i++, edge += 4) {
        if (!(mask & (1u << i))) continue;
        u8* next = NULL;
        u8* e = *(u8**)(edge + 0x4);
        if (e != NULL) {
            next = *(u8**)(e + 0x4);
            if (arg1 == next) next = *(u8**)(e + 0x8);
        }
        if (next == NULL) continue;
        if (*(u8*)(next + 0x64) != 0 || *(s32*)(next + 0x40) == 0x10) {
            return *(s32*)(next + 0x0);
        }
        s32 count = *(s32*)(arg0 + 0x400);
        BOOL seen = FALSE;
        for (s32 k = 0; k < count; k++) {
            if (*(u8**)(arg0 + 0x4 + k * 4) == next) {
                seen = TRUE;
                break;
            }
        }
        if (seen) continue;
        *(u8**)(arg0 + 0x4 + count * 4) = next;
        *(s32*)(arg0 + 0x400) = *(s32*)(arg0 + 0x400) + 1;
        result = NodeGraphFindStop(arg0, next, arg2);
        if (result != 0) return result;
    }
    return result;
}

// 0x800D5FDC
// Depth-first search through a node graph (nodes have 4 edge slots at +4, edge flags at +0x24).
// Returns the slot index of the first edge on a path to a node whose id (+0) equals target, else -1.
// ctx holds a visited list: count at +0x400, entries from +4.
s32 NodeGraphFindExitToNode(u8* ctx, u8* node, u32 target, s32 flag) {
    if (node == NULL) return -1;
    if (*(u32*)node == target) return -1;
    s32 result = -1;
    u32 mask = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(node + 4 + i * 4) != 0 && (*(s32*)(node + 0x24 + i * 4) == 0 || flag != 0))
            mask |= 1u << i;
    }
    u8* slot = node;
    for (s32 i = 0; i < 4; i++, slot += 4) {
        if (!(mask & (1u << i))) continue;
        u8* other = NULL;
        u8* edge = *(u8**)(slot + 4);
        if (edge != NULL) {
            other = *(u8**)(edge + 4);
            if (node == other) other = *(u8**)(edge + 8);
        }
        if (other == NULL) continue;
        if (*(u32*)other == target) return i;
        s32 count = *(s32*)(ctx + 0x400);
        s32 seen = 0;
        for (s32 k = 0; k < count; k++) {
            if (*(u8**)(ctx + 4 + k * 4) == other) { seen = 1; break; }
        }
        if (seen) continue;
        *(u8**)(ctx + 4 + count * 4) = other;
        *(s32*)(ctx + 0x400) = *(s32*)(ctx + 0x400) + 1;
        result = NodeGraphFindExitToNode(ctx, other, target, flag);
        if (result != -1) return i;
    }
    return result;
}

// 0x800D61D8
// Depth-first search through a node graph (nodes have 4 edge slots at +4, edge flags at +0x24).
// Returns the slot index of the first edge on a path to an edge whose id (+0) equals target, else -1.
// arg0 holds a visited list: count at +0x400, entries from +4.
s32 NodeGraphFindExitToward(u8* arg0, u8* arg1, u32 arg2, s32 arg3) {
    if (arg1 == NULL || arg2 == 0) return -1;
    u32 mask = 0;
    if (*(s32*)(arg1 + 0x4) != 0 && (*(s32*)(arg1 + 0x24) == 0 || arg3 != 0)) mask = 1u << 0;
    if (*(s32*)(arg1 + 0x8) != 0 && (*(s32*)(arg1 + 0x28) == 0 || arg3 != 0)) mask |= 1u << 1;
    if (*(s32*)(arg1 + 0xc) != 0 && (*(s32*)(arg1 + 0x2c) == 0 || arg3 != 0)) mask |= 1u << 2;
    if (*(s32*)(arg1 + 0x10) != 0 && (*(s32*)(arg1 + 0x30) == 0 || arg3 != 0)) mask |= 1u << 3;
    u8* slot = arg1;
    for (s32 i = 0; i < 4; i++, slot += 4) {
        if (!(mask & (1u << i))) continue;
        u8* other = NULL;
        u8* edge = *(u8**)(slot + 4);
        if (edge != NULL) {
            other = *(u8**)(edge + 4);
            if (arg1 == other) other = *(u8**)(edge + 8);
        }
        if (other == NULL) continue;
        if (arg2 == *(u32*)(*(u8**)(slot + 4))) return i;
        s32 count = *(s32*)(arg0 + 0x400);
        s32 seen = 0;
        for (s32 k = 0; k < count; k++) {
            if (*(u8**)(arg0 + 4 + k * 4) == other) { seen = 1; break; }
        }
        if (seen) continue;
        *(u8**)(arg0 + 4 + count * 4) = other;
        *(s32*)(arg0 + 0x400) = *(s32*)(arg0 + 0x400) + 1;
        if (NodeGraphFindExitToward(arg0, other, arg2, arg3) != -1) return i;
    }
    return -1;
}

// 0x800D63CC
// Picks a target record from the owner at *arg0 (+0x14, else +0x10's +4/+8 chosen by flag +4),
// clears the 0x3FC-byte work area, installs it and runs NodeGraphFindStop; 0 if none or flagged (+0x64).
s32 PathFindNextStop(u8* arg0, s32 arg1) {
    u8* owner = *(u8**)arg0;
    u8* t = *(u8**)(owner + 0x14);
    u8* alt;
    if (t == NULL) {
        alt = *(u8**)(owner + 0x10);
        if (alt != NULL) {
            if (*(u8*)(owner + 0x4) != 0) t = *(u8**)(alt + 4);
            else                           t = *(u8**)(alt + 8);
        }
    }
    if (t == NULL) return 0;
    if (*(u8*)(t + 0x64) != 0) return 0;
    memset(arg0 + 4, 0, 0x3FC);
    *(u8**)(arg0 + 4) = t;
    *(s32*)(arg0 + 0x400) = 1;
    return NodeGraphFindStop(arg0, t, arg1);
}

// 0x800D68CC
// Sets slot `arg1` (clamped to 0..3) of the record at +0x14 to `arg2` if that slot is in use
// (word at +4+4*slot nonzero). Returns 1 when written.
s32 PathSetExitBlocked(u8* arg0, s32 arg1, s32 arg2) {
    s32 slot;
    s32 mask;
    u8* rec;

    if (arg1 < 0) {
        slot = 0;
    } else {
        slot = 3;
        if (arg1 <= 3) slot = arg1;
    }
    rec = *(u8**)(*(u8**)arg0 + 0x14);
    if (rec == NULL) {
        mask = 0;
    } else {
        mask = 0;
        if (*(s32*)(rec + 0x4) != 0) mask = 1 << 0;
        if (*(s32*)(rec + 0x8) != 0) mask |= 1 << 1;
        if (*(s32*)(rec + 0xC) != 0) mask |= 1 << 2;
        if (*(s32*)(rec + 0x10) != 0) mask |= 1 << 3;
    }
    if ((1 << slot) & mask) {
        *(s32*)(rec + slot * 4 + 0x24) = arg2;
        return 1;
    }
    return 0;
}

// 0x800D6A24
void PathAdvanceWaypoint(u8** arg0) {
    u8* s = *arg0;
    s32 st = *(s32*)(s + 0xC);
    u8 flag = *(u8*)(s + 0x4);

    if (st == *(s32*)(*(u8**)(s + 0x10) + 0xD8) - 1 && flag == 1) {
        *(s32*)(s + 0xC) = -4;
        return;
    }
    if (st == 0 && flag == 0) {
        *(s32*)(s + 0xC) = -3;
        return;
    }
    if (st == -4) {
        *(s32*)(s + 0xC) = -2;
        *(s32*)(s + 0x14) = *(s32*)(*(u8**)(s + 0x10) + 0x8);
        return;
    }
    if (st == -3) {
        *(s32*)(s + 0xC) = -1;
        *(s32*)(s + 0x14) = *(s32*)(*(u8**)(s + 0x10) + 0x4);
        return;
    }
    if (flag != 0) {
        *(s32*)(s + 0xC) = st + 1;
    } else {
        *(s32*)(s + 0xC) = st - 1;
    }
}
}

// 0x800D83B0
extern "C" s32 fn_800D83B0(u8* a3) {
    return *(s32*)(a3 + 0x2C);
}

extern "C" {
// 0x800D83C8
// Per-frame world/HUD update (only in state 5 of gScriptCtx, and only when the object at
// gGame+0xD614, if used, allows it): shows queued conversations, updates the HUD screens, runs
// the session updates and counts down the timer at gGame+0x7CC.
void WorldUpdate(u8* world, int unused, f32 dt) {
    u8* obj = NULL;
    if (*(s32*)(world + 0x28) == 2) obj = *(u8**)(gGame + 0xD614);
    if (*(s32*)(gScriptCtx + 0x18) != 5) return;
    if (!(obj == NULL || *(s32*)(obj + 0xa00) != 0)) return;

    u8* hud = *(u8**)(world + 0x44);
    if (*(u8*)(hud + 0x430) != 0) {
        Hud_PopConversation(hud);
        EventSend(gEventMgr, *(void**)(*(u8**)(world + 0x44) + 0x434), NULL, 0x307B3C9Fu, 0, 0, 0, 0);
        s32 conv = *(s32*)(world + 0x0);
        if (conv != 0 && *(s32*)*(u8**)(world + 0x44) == 0) {
            HudShowConversation(*(u8**)(world + 0x44), conv);
            *(s32*)(world + 0x30) = *(s32*)(world + 0x0);
            *(s32*)(world + 0x0) = 0;
        }
    }
    if (*(s32*)(*(u8**)(world + 0x44) + 0x42c) != 0) Hud_PushConversation(*(u8**)(world + 0x44));
    s32 pending = *(s32*)(world + 0x38);
    if (pending != 0 && *(s32*)(world + 0x28) != 4 && *(s32*)(gSaveSystem + 0xa1c) == 0) {
        HudShowConversation(*(u8**)(world + 0x44), pending);
        *(s32*)(world + 0x38) = 0;
    }
    void* screens = *(void**)(*(u8**)(world + 0x44) + 0x434);
    if (screens != NULL) {
        HudUpdateScreens(screens, dt);
        if (*(s32*)(world + 0x34) != 0) {
            u8* h = *(u8**)(world + 0x44);
            u8* cur = Hud_FindConversation(h, *(u32*)(world + 0x30));
            if (**(u8***)(h + 0x24) == cur) {
                HudSendEvent(*(void**)(h + 0x434), *(s32*)(world + 0x34), 0, 0);
                *(s32*)(world + 0x34) = 0;
            }
        }
    }
    ConversationUpdate(dt);
    SessionUpdateDisabled(gGame + 0x5c8, dt);
    GameUpdateCountdownTimer(gGame + 0x5c8, dt);
    f32 t = *(f32*)(gGame + 0x7cc);
    if (t > 0.0f) {
        t = t - gFrameTime;
        *(f32*)(gGame + 0x7cc) = t;
        if (t <= 0.0f) *(f32*)(gGame + 0x7cc) = 0.0f;
    }
}

// 0x800D87EC
// Sends an event to the world's event target: through HudSendEvent when flag is set, else through
// EventSend.
void WorldSendEvent(void* world, s32 id, int a, int b, int flag) {
    s32 active = *(s32*)((u8*)world + 0x30);
    if (active == 0) {
        active = *(s32*)world;
    }
    if (active == 0) {
        return;
    }
    u8* mgr = *(u8**)(*(u8**)((u8*)world + 0x44) + 0x434);
    if (mgr == NULL) {
        return;
    }
    if (flag != 0) {
        HudSendEvent(mgr, id, a, b);
    } else {
        EventSend(gEventMgr, mgr, NULL, (u32)id, a, b, 0, 0);
    }
}

// 0x800EC89C
// Teleports entity a0 to node a1 (event 0xF with the node and the delay a2 posted first). When
// a2 >= 0 the entity is moved immediately: state position set, update flags raised, child object
// notified, and for flagged (0x10) entities the saved position / velocity fields are reset.
void TeleportTo(void* a0, u32 a1, f32 a2) {
    u8* e = (u8*)a0;
    u8* node = (u8*)(uintptr_t)a1;
    u8* ev = (u8*)EventPost(0xF, e);
    if (ev != NULL) {
        *(s32*)(ev + 0x4) = *(s32*)node;
        *(f32*)(ev + 0x8) = a2;
    }
    if (a2 >= lbl_805FEB0C) {
        f32 pos[3];
        NodeRef_GetPosition(pos, node);
        u8* st = *(u8**)(e + 0x4);
        *(f32*)(st + 0x0) = pos[0];
        *(f32*)(st + 0x4) = pos[1];
        *(f32*)(st + 0x8) = pos[2];
        // The original ORs these flag bits in repeatedly (0x8000, 0x10000000, 0x4000, 0x10000000, ...).
        for (s32 i = 0; i < 2; i++) {
            *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x8000;
            *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x10000000;
            *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x4000;
            *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 0x10000000;
        }
        u8* child = *(u8**)(e + 0x8C);
        if (child != NULL) fn_801B1778(child, 1);
        if (*(s32*)(*(u8**)(e + 0x4) + 0x1C) & 0x10) {
            *(f32*)(e + 0x74C) = pos[0];
            *(f32*)(e + 0x750) = pos[1];
            *(f32*)(e + 0x754) = pos[2];
            *(f32*)(e + 0x16C) = a2;
            *(f32*)(e + 0x844) = lbl_805FEB0C;
            *(f32*)(e + 0x848) = lbl_805FEB0C;
            *(f32*)(e + 0x84C) = lbl_805FEB0C;
            *(f32*)(e + 0x850) = lbl_805FEB0C;
            *(f32*)(e + 0x854) = lbl_805FEB0C;
            *(f32*)(e + 0x858) = lbl_805FEB0C;
        }
    }
}

// 0x800F1504
// Teleports the player to (x, y, z) while exploring and flags it as teleported.
void TeleportPlayerTo(f32 a0, f32 a1, f32 a2) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* player = PLAYER_ENT();
        f32* pp = *(f32**)(player + 0x4);
        pp[0] = a0;
        pp[1] = a1;
        pp[2] = a2;
        MarkTeleported(player);
        ObjDbReleasePath(gObjDb, *(void**)(player + 0xA00), a1, a0);
        fn_80053550(player, 0);
        CharacterBindNearestNode(player);
    }
}

// 0x800F1610
// Teleports the player to a junction's position and plays the idle animation.
void TeleportPlayerToJunction(u32 a0) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* player = PLAYER_ENT();
        if (player != NULL && WorldGetPhase(gGame + 0xD5F0) == 2) {
            u8 ref[0x404];
            u8* src = ObjDbLookup(gObjDb, (s32)a0);
            CopyObjRef(ref, src);
            Vec3* pos = PathGetPosition((PathFollower*)ref);
            f32 x = pos->x, y = pos->y, z = pos->z;
            f32* pp = *(f32**)(player + 0x4);
            pp[0] = x;
            pp[1] = y;
            pp[2] = z;
            MarkTeleported(player);
            ObjDbReleasePath(gObjDb, *(void**)(player + 0xA00), y, x);
            fn_80053550(player, 0);
            CharacterBindNearestNode(player);
            PlayCharacterAnimation((Character*)player, 1u, 0xE3712F44u, 0u);   // "idlereg"
            ObjRefDtor(ref, -1);
        }
    }
}

// 0x80128500
// World reset: waits (pumping the id pool and loader) until every type-1 object has been
// re-registered, releases the queued slots, runs the type-6 slot reset and the zone-object
// update hooks, then re-resolves the type-3 and type-6 slots and clears the ready/suspended state.
void WorldReset(u8* self, s32 flag) {
    s32 first = 1;
    s32 busy = 1;
    s32 i;

    while (busy != 0) {
        busy = 0;
        for (i = 0; i < WorldSlotCount(); i++) {
            u8* e = fn_80138864(self, i);
            if (e != NULL) {
                s32 pending = 0;
                if (*(s32*)(e + 0x4) == 1 && *(void**)(e + 0x20) != IdPoolNext(gSirLoader)) pending = 1;
                if (pending != 0) busy = 1;
            }
        }
        if (SirLoader_IsBusy(gSirLoader) == 0) busy = 0;
        if (busy != 0) {
            if (first != 0) {
                ZoneLog(gSirLoader, "World::Reset waiting...");
                first = 0;
            }
            AsyncFile_PumpQueue(gAsyncFileQueue, 1, 0.01f);
            SirLoader_Update(gSirLoader, 1, 0.01f);
        }
    }
    if (first == 0) ZoneLog(gSirLoader, "World::Reset wait finished");
    fn_8004CEE8(NULL);
    ReleasePendingSlots(self);
    for (i = 0; i < WorldSlotCount(); i++) {
        if (*(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 0x4) == 6) fn_80131A1C(gWorldState, i);
    }
    {
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4);
        s32 total = *(s32*)(z + 0x94) + *(s32*)(z + 0x98);
        s32 off4 = 0;
        s32 off40 = 0;
        for (i = 0; i < total; i++) {
            u8* obj;
            u8* hdr;
            z = *(u8**)(*(u8**)gWorldState + 0x1A4);
            if (i < *(s32*)(z + 0x94)) {
                obj = *(u8**)(*(u8**)(z + 0x120) + off4);
                hdr = *(u8**)(z + 0x8C) + off40;
            } else {
                s32 k = i - *(s32*)(z + 0x94);
                obj = *(u8**)(*(u8**)(z + 0x12C) + k * 4);
                hdr = *(u8**)(z + 0x90) + (k << 6);
            }
            if ((*(u32*)(hdr + 0x1C) & 0x80) && obj != NULL && *(s32*)(obj + 0x4) != 0) {
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(UpdateFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
            }
            off40 += 0x40;
            off4 += 4;
        }
    }
    for (i = 0; i < WorldSlotCount(); i++) {
        u8* e = *(u8**)(gWorldState + 0xB0) + i * 0x30;
        if (*(s32*)(e + 0x4) == 3) {
            if (fn_801333B0(gWorldState, *(s32*)(*(u8**)(e + 0x28) + 0x18)) == 0) {
                fn_80131A18(gWorldState, i, flag != 0);
            }
        }
    }
    for (i = 0; i < WorldSlotCount(); i++) {
        u8* e = *(u8**)(gWorldState + 0xB0) + i * 0x30;
        if (*(s32*)(e + 0x4) == 6) {
            if (fn_801333B0(gWorldState, *(s32*)(*(u8**)(e + 0x28) + 0x18)) == 0) {
                fn_80131A18(gWorldState, i, flag != 0);
            }
        }
    }
    ReleasePendingSlots(self);
    WorldResetLateSlots(self);
    fn_80132094();
    sWorldReady = 0;
    sReadyPending = 0;
    sReadyRequested = 0;
    sWorldSuspended = 0;
    sLoadFrames = 0;
}

// 0x80129928
// Total bytes of the world block: per-zone records and four per-zone tables (see WorldDataCreate),
// plus the shared entity slots (original also caches their size in sEntitySlotBytes).
u32 World_CalcDataSize(void) {
    s32 recSize = GS(0x34) * 0x54;
    u32 size = (u32)((recSize + 0x148) * ZoneCountAll()) + 0x29E0;
    size += (u32)(ZoneCountAll() * 4);
    size += (u32)(ZoneCountAll() * 4);
    size += (u32)(ZoneCountAll() * 0xC);
    size += (u32)(ZoneCountAll() * 0x18);
    u8* params = (u8*)GetWorldParams();
    s32 slots = (*(s32*)params + *(s32*)(params + 4)) * 4;
    u32 bytes = (u32)((GS(0x68) + 1) * slots);
    // Original also stores bytes to sEntitySlotBytes (0x805FB940, static in world_alloc.cpp; same
    // value WorldDataCreate computes right after).
    return size + bytes;
}

// 0x80129CC8
// Lays out the world's zone-slot tables inside the world state's shared pool (+0x21E0): the zone
// slot array (+0x1A4, count+1 entries of gZoneResourceSize bytes), each slot's two entity tables
// (+0x120 / +0x12C) and the per-slot arrays at +0x1B0, +0x1BC, +0x1C8 and +0x1D4.
void World_LayoutZoneTables(u8* arg0) {
    u8* cursorB = arg0 + 0x21E0;     // shared pool cursor
    u8* cursorA;                     // cursor inside the current slot

    s32 n = GS(0x80) + GS(0x68) + GS(0x84) + GS(0x88) + GS(0x8C) + GS(0x90) + GS(0x94) + GS(0x98) +
            GS(0x6C) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C) + 1;
    *(u8**)(arg0 + 0x1A4) = cursorB;
    *(s32*)(arg0 + 0x1A8) = n;
    *(s32*)(arg0 + 0x1AC) = 0;

    s32 perSlot = GS(0x34) * 0x54;
    s32 slots = GS(0x80) + GS(0x68) + GS(0x84) + GS(0x88) + GS(0x8C) + GS(0x90) + GS(0x94) +
                GS(0x98) + GS(0x6C) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C) + 1;
    cursorB += (perSlot + 0x148) * slots;

    for (s32 i = 0;; i++) {
        s32 count = GS(0x80) + GS(0x68) + GS(0x84) + GS(0x88) + GS(0x8C) + GS(0x90) + GS(0x94) +
                    GS(0x98) + GS(0x6C) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C) + 1;
        if (!(i < count)) break;

        u8* slot = *(u8**)(arg0 + 0x1A4) + i * gZoneResourceSize;
        cursorA = slot + 0x140;
        *(u8**)(slot + 0x114) = slot + 0x140;
        *(s32*)(slot + 0x118) = GS(0x34);
        *(s32*)(slot + 0x11C) = 0;
        cursorA += GS(0x34) * 0x54;

        s32 nFirst = *(s32*)(GetWorldParams() + 0x4);
        s32 nSecond = *(s32*)(GetWorldParams() + 0x0);
        u8** cursor = &cursorA;

        // Slots in these index ranges keep one entry per table (bounds are cumulative counters).
        s32 c1 = GS(0x6C) + GS(0x68) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C);
        s32 c2 = c1 + GS(0x80);
        s32 c3 = c2 + GS(0x84);
        s32 c4 = c3 + GS(0x88);
        BOOL single = (i > c1 && i <= c2) || (i > c2 && i <= c3) || (i > c3 && i <= c4) ||
                      (i > GS(0x68) && i <= c1);
        if (single) {
            nFirst = 1;
            nSecond = 1;
        } else {
            cursorA += 8;
            cursor = &cursorB;
        }

        *(u8**)(slot + 0x120) = *cursor;
        *(s32*)(slot + 0x124) = nFirst;
        *(s32*)(slot + 0x128) = 0;
        *cursor += nFirst * 4;
        *(u8**)(slot + 0x12C) = *cursor;
        *(s32*)(slot + 0x130) = nSecond;
        *(s32*)(slot + 0x134) = 0;
        *cursor += nSecond * 4;
    }

    // Per-slot arrays that follow the slot tables in the pool (4, 4, 4 and 12 bytes per entry).
    s32 total = GS(0x80) + GS(0x68) + GS(0x84) + GS(0x88) + GS(0x8C) + GS(0x90) + GS(0x94) +
                GS(0x98) + GS(0x6C) + GS(0x70) + GS(0x74) + GS(0x78) + GS(0x7C) + 1;
    *(u8**)(arg0 + 0x1B0) = cursorB;
    *(s32*)(arg0 + 0x1B4) = total;
    *(s32*)(arg0 + 0x1B8) = 0;

    cursorB += total * 4;
    *(u8**)(arg0 + 0x1BC) = cursorB;
    *(s32*)(arg0 + 0x1C0) = total;
    *(s32*)(arg0 + 0x1C4) = 0;

    cursorB += total * 4;
    *(u8**)(arg0 + 0x1C8) = cursorB;
    *(s32*)(arg0 + 0x1CC) = total;
    *(s32*)(arg0 + 0x1D0) = 0;

    cursorB += total * 0xC;
    *(u8**)(arg0 + 0x1D4) = cursorB;
    *(s32*)(arg0 + 0x1D8) = total;
    *(s32*)(arg0 + 0x1DC) = 0;
}
}

// 0x8012A754
extern "C" u8* fn_8012A754(u8* a3) {
    return *(u8**)(a3 + 0x24);
}

extern "C" {
// 0x8012A75C
// Clears the bits in arg1 from the flag word at +0x3C.
void fn_8012A75C(u8* arg0, u32 arg1) {
    *(u32*)(arg0 + 0x3C) &= ~arg1;
}
}

// 0x8012A76C
// Sets the bits of a4 in the flags word at +0x3C.
extern "C" void fn_8012A76C(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x3C) = *(u32*)(a3 + 0x3C) | (u32)a4;
}

extern "C" {
// 0x8012A780
// Returns the sub-object at +0x1E0 of the world (arg0 is not read).
u8* fn_8012A780(u8* arg0) {
    (void)arg0;
    return *(u8**)gWorldState + 0x1E0;
}
}

// 0x8012A790
extern "C" void fn_8012A790(u8* a3, u8* a4) {
    *(u32*)(a3 + 0x0) = *(u32*)(a4 + 0x0);
}

extern "C" {
// 0x8012A79C
// Copies a 0xA0-byte record: two flag bytes, then floats at +4..+0x78 and +0x7C..+0x9C.
void fn_8012A79C(u8* dst, u8* src) {
    s32 off;
    for (off = 0x7C; off <= 0x98; off += 4) {
        *(f32*)(dst + off) = *(f32*)(src + off);
    }
    f32 last = *(f32*)(src + 0x9C);
    *(u8*)(dst + 0x0) = *(u8*)(src + 0x0);
    *(u8*)(dst + 0x1) = *(u8*)(src + 0x1);
    for (off = 4; off <= 0x78; off += 4) {
        *(f32*)(dst + off) = *(f32*)(src + off);
    }
    *(f32*)(dst + 0x9C) = last;
}

// 0x8012AA50
// Finds the locator with the given hash in the world's locator table (0x20-byte entries; count at
// +0x24, table at +0x28 of the block pointed to by world[0]).
void* WorldFindLocator(u8* world, u32 hash) {
    u8* found = NULL;
    if (hash != 0) {
        u32 i = 0;
        s32 off = 0;
        while (i < *(u32*)(*(u8**)world + 0x24)) {
            u8* table = *(u8**)(*(u8**)world + 0x28);
            if (hash == *(u32*)(table + off)) {
                found = table + off;
                break;
            }
            i++;
            off += 0x20;
        }
    }
    return found;
}

// 0x8012DA58
// Post-update collision pass over the objects of the loaded zones. Gathers the live collidable objects
// (up to 0x28, sorted by DrawList_Sort) and tests every pair, and then each against the dynamic objects
// of the zones; overlapping pairs on the same layer (+0x30 within 1) get the loser released and are
// notified through the vtable (+0x28) and fn_801B5248. Also remembers the nearest overlapping object
// the player (gWorldState +8) touches in gNearestOverlapObject / gNearestOverlapDistSq.
void WorldPostUpdate(u8* arg0) {
    u8* root0 = *(u8**)gWorldState;
    if (*(u8*)(root0 + 0x1ec) == 0) return;

    gNearestOverlapObject = NULL;
    gNearestOverlapDistSq = lbl_805FEEE4;
    s32 count = 0;       // number of gathered objects (r22)
    u8* list[0x28];      // gathered objects (sp80)

    s32 cap = SettingsCountPlusOne();
    s32* zoneIds = (s32*)MemAllocDefault(cap * 4);   // zone index of each visited zone
    cap = SettingsCountPlusOne();
    s32* zoneEnd = (s32*)MemAllocDefault(cap * 4);   // running total of dynamic objects per visited zone

    s32 total = 0;       // running total of dynamic objects (r21)
    s32 visited = 0;     // zones visited (r25)
    for (s32 i = 0; i < sZoneBudget + 1; i++) {
        s32 zone = -1;
        if (sZoneBudget == i) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xb0) + i * 0x30;
            if (*(s32*)(e + 0x4) == 6) zone = *(s32*)(e + 0x8);
        }
        if (zone < 0) continue;
        if (visited >= SettingsCountPlusOne()) break;

        zoneIds[visited] = zone;
        u8* blk;
        for (s32 j = 0;
             blk = *(u8**)(*(u8**)arg0 + 0x1a4) + zone * gZoneResourceSize,
             j < *(s32*)(blk + 0x94) + *(s32*)(blk + 0x98);
             j++) {
            u8* obj;
            if (j < *(s32*)(blk + 0x94)) {
                obj = (*(u8***)(blk + 0x120))[j];
            } else {
                obj = (*(u8***)(blk + 0x12c))[j - *(s32*)(blk + 0x94)];
            }
            if (obj == NULL) continue;
            u8* info = *(u8**)(obj + 0x4);
            if (info == NULL) continue;
            if (*(u8**)(obj + 0x8c) == NULL) continue;
            if (!((*(u32*)(info + 0x20) >> 28) & 1)) {
                if (!((*(u32*)(*(u8**)(obj + 0x4) + 0x1c) >> 3) & 1)) continue;
            }
            u32 f20 = *(u32*)(*(u8**)(obj + 0x4) + 0x20);
            if (!((f20 >> 1) & 1) && !(f20 & 1)) continue;
            if ((*(u32*)(*(u8**)(obj + 0x4) + 0x1c) >> 7) & 1) continue;

            ReleaseObject(obj);
            if (count < 0x28) {
                list[count] = obj;
                count++;
            }
        }
        total += *(s32*)(blk + 0x98);
        visited++;
        zoneEnd[visited - 1] = total;
    }

    if (count != 0) DrawList_Sort(list, count);

    for (s32 a = 0; a < count; a++) {
        u8* o = list[a];
        if (o == NULL) continue;

        // Pairs among the gathered objects.
        for (s32 b = a + 1; b < count; b++) {
            u8* p = list[b];
            if (*(u8**)(o + 0x8c) == NULL || *(u8**)(p + 0x8c) == NULL) continue;
            u16 layerP = *(u16*)(*(u8**)(p + 0x4) + 0x30);
            u16 layerO = *(u16*)(*(u8**)(o + 0x4) + 0x30);
            if (__cvt_fp2signed((s32)layerO - (s32)layerP) > 1) continue;
            f32 d = OverlapDistSq(o, p);
            if (d == lbl_805FEEE4) continue;
            if (p != NULL) ReleaseObject(p);
            (*(void (**)(u8*, u8*))(*(u8**)o + 0x28))(o, p);
            fn_801B5248(o, p);
            fn_801B5248(p, o);
        }

        // Against the dynamic objects of every visited zone.
        s32 z = 0;
        for (s32 k = 0; k < total; k++) {
            s32 idx = k;
            if (k >= zoneEnd[z]) {
                while (k >= zoneEnd[z]) {
                    idx = k - zoneEnd[z];
                    z++;
                }
            } else if (z != 0) {
                idx = k - zoneEnd[z - 1];
            }
            u8* zblk = *(u8**)(*(u8**)arg0 + 0x1a4) + zoneIds[z] * gZoneResourceSize;
            u8* p = (*(u8***)(zblk + 0x12c))[idx];
            if (p == NULL) continue;
            u8* pinfo = *(u8**)(p + 0x4);
            if (pinfo != NULL && !((*(u32*)(pinfo + 0x20) >> 1) & 1)) continue;
            if (o == p) continue;
            if (*(u8**)(o + 0x8c) == NULL) continue;
            if (*(u8**)(p + 0x8c) == NULL) continue;
            u16 layerP = *(u16*)(*(u8**)(p + 0x4) + 0x30);
            u16 layerO = *(u16*)(*(u8**)(o + 0x4) + 0x30);
            if (__cvt_fp2signed((s32)layerO - (s32)layerP) > 1) continue;

            f32 d = OverlapDistSq(o, p);
            u8* player = *(u8**)gWorldState;
            player = *(u8**)(player + 0x8);
            if (o == player && d != lbl_805FEEE4
                && ((*(u32*)(*(u8**)(p + 0x4) + 0x1c) >> 6) & 1)
                && (*(u32*)(p + 0x15c) & 0x80000)
                && *(f32*)(*(u8**)(p + 0x4) + 0x8) < *(f32*)(*(u8**)(player + 0x4) + 0x8)
                && (gNearestOverlapDistSq == lbl_805FEEE4 || d < gNearestOverlapDistSq)) {
                gNearestOverlapDistSq = d;
                gNearestOverlapObject = p;
            }
            if (d == lbl_805FEEE4) continue;

            u8* first = NULL;    // the object with flag +0x1c bit 8 set (r5)
            u8* other = NULL;    // its partner (r4)
            if ((*(u32*)(*(u8**)(o + 0x4) + 0x1c) >> 8) & 1) {
                first = o;
                other = p;
            } else if ((*(u32*)(*(u8**)(p + 0x4) + 0x1c) >> 8) & 1) {
                first = p;
                other = o;
            }
            if (first != NULL && ((*(u32*)(first + 0x1b0) >> 2) & 1)) {
                if (!((*(u32*)(*(u8**)(other + 0x4) + 0x1c) >> 4) & 1)) continue;
                if (*(u16*)(*(u8**)(other + 0x4) + 0x30) != *(u16*)(*(u8**)(first + 0x4) + 0x30)) continue;
            }
            if (p != NULL) ReleaseObject(p);
            (*(void (**)(u8*, u8*))(*(u8**)o + 0x28))(o, p);
            fn_801B5248(o, p);
            fn_801B5248(p, o);
        }
    }

    if (zoneIds) BufferFree(zoneIds);
    if (zoneEnd) BufferFree(zoneEnd);
}

// 0x8012E420
// Registers a zone object in the zone's slot table for its type (types 2/6/8/10/12 use the table
// at +0x12c/+0x98, others +0x120/+0x94), points obj+4 at its 0x40-byte record, runs the per-type
// constructor and flags the object (+0xb8 |= 4). Returns 1, or 0 when no slot is free.
s32 Zone_RegisterObject(u8* ctx, u8* obj, s32 type, s32 zone) {
    if (zone < 0) return 0;
    u8* z = *(u8**)(*(u8**)ctx + 0x1a4) + zone * gZoneResourceSize;

    s32 countOff, slotsOff, capOff, recOff;
    switch (type) {
    case 2: case 6: case 8: case 10: case 12:
        countOff = 0x98; slotsOff = 0x12c; capOff = 0x130; recOff = 0x90;
        break;
    default:
        countOff = 0x94; slotsOff = 0x120; capOff = 0x124; recOff = 0x8c;
        break;
    }

    s32 n = *(s32*)(z + countOff);
    s32 slot = -1;
    u8** slots = *(u8***)(z + slotsOff);
    for (s32 i = 0; i < n; i++) {
        if (slots[i] == NULL) {
            slot = i;
            break;
        }
    }
    if (slot == -1 && n < *(s32*)(z + capOff) - 1) {
        slot = n;
        *(s32*)(z + countOff) = *(s32*)(z + countOff) + 1;
    }
    if (slot == -1) return 0;
    (*(u8***)(z + slotsOff))[slot] = obj;
    *(u8**)(obj + 4) = *(u8**)(z + recOff) + slot * 0x40;

    if (obj != NULL) {
        void* rec = *(void**)(obj + 4);
        switch (type) {
        case 2:  Entity_Static_Construct(obj, type, (u8*)rec, 1); break;
        case 3:  Entity_Dynamic_Construct(obj, type, (u8*)rec, 1); break;
        case 4:  ExperimentMachine_Construct(obj, type, rec, 1); break;
        case 13: Entity_CompositeCharacter_Construct(obj, type, (u8*)rec, 1); break;
        case 14: Entity_CompositeCharacterEnemy_Construct(obj, type, (u8*)rec, 1); break;
        case 12: Entity_CompositeCharacterPart_Construct(obj, type, rec, 1); break;
        case 15: Entity_Hazard_Prop_Construct(obj, type, rec, 1); break;
        case 16: Entity_Challenge_Projector_Construct(obj, type, rec, 1); break;
        case 5:  Entity_Enemy_Construct(obj, type, rec, 1); break;
        case 6:  Entity_Prop_Construct(obj, type, rec, 1); break;
        case 7:  Entity_Projectile_Construct(obj, type, (u8*)rec, 1); break;
        case 8:  Entity_Sensor_Construct(obj, type, (u8*)rec, 1); break;
        case 10: Entity_Light_Construct(obj, type, (u8*)rec, 1); break;
        default: Entity_Construct(obj, type, rec, 1); break;
        }
    }
    *(u32*)(obj + 0xb8) |= 4;
    return 1;
}

// 0x8012E7B0
// Records resource obj of zone idx in the context's 12-byte entry list (+0x294: obj, index inside
// the zone table, kind 0/1). Returns 1 when found and recorded.
s32 World_RecordZoneResource(u8* ctx, u8* obj, s32 idx) {
    if (idx < 0) return 0;
    u8* zone = *(u8**)(*(u8**)ctx + 0x1A4) + idx * gZoneResourceSize;
    if (obj == NULL) return 0;
    u8* sub = *(u8**)(obj + 4);
    if (sub == NULL) return 0;
    s32 kind = ((*(u32*)(*(u8**)(obj + 4) + 0x1C) & 8) != 0) ? 0 : 1;
    s32 n = kind == 0 ? *(s32*)(zone + 0x94) : *(s32*)(zone + 0x98);
    u32 listOff = kind == 0 ? 0x120 : 0x12C;
    u32 baseOff = kind == 0 ? 0x8C : 0x90;
    for (s32 i = 0; i < n; i++) {
        if (obj == *(u8**)(*(u8**)(zone + listOff) + i * 4) && sub == *(u8**)(zone + baseOff) + i * 0x40) {
            s32 cnt = *(s32*)(ctx + 0x3294);
            *(u8**)(ctx + cnt * 0xC + 0x294) = obj;
            *(s32*)(ctx + *(s32*)(ctx + 0x3294) * 0xC + 0x298) = i;
            *(u8*)(ctx + *(s32*)(ctx + 0x3294) * 0xC + 0x29C) = (u8)kind;
            *(s32*)(ctx + 0x3294) = *(s32*)(ctx + 0x3294) + 1;
            return 1;
        }
    }
    return 0;
}

// 0x8012E93C
// Sends event to every entity of zone 0's resource whose record passes the filters (bit idx of
// +0x1C if idx != 0, mask against +0x20 if mask != 0) and whose owner at +4 has the u16 at +0x30
// equal to zone; then the same for the resource of zone itself when it is loaded (no owner check).
void WorldBroadcastToZone(void* unused, u32 event, s32 a, s32 b, s32 idx, s32 zone, s32 mask) {
    s32 bit = 1 << idx;
    u8* zr0 = *(u8**)(*(u8**)gWorldState + 0x1a4);
    s32 total = *(s32*)(zr0 + 0x94) + *(s32*)(zr0 + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* rec;
        u8* item;
        ZoneEntity(*(u8**)(*(u8**)gWorldState + 0x1a4), i, &rec, &item);
        if ((idx == 0 || (*(s32*)(rec + 0x1c) & bit)) && (mask == 0 || (*(s32*)(rec + 0x20) & mask)) &&
            item != NULL) {
            u8* owner = *(u8**)(item + 0x4);
            if (owner != NULL && (s32)*(u16*)(owner + 0x30) == zone) {
                EventSend(gEventMgr, item, item, event, a, b, 1, 0);
            }
        }
    }
    if (ZoneIsLoaded(gWorldState, zone) && zone >= 0) {
        u8* zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize;
        s32 total2 = *(s32*)(zr + 0x94) + *(s32*)(zr + 0x98);
        for (s32 i = 0; i < total2; i++) {
            u8* rec;
            u8* item;
            ZoneEntity(*(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize, i, &rec, &item);
            if ((idx == 0 || (*(s32*)(rec + 0x1c) & bit)) && (mask == 0 || (*(s32*)(rec + 0x20) & mask)) &&
                item != NULL) {
                EventSend(gEventMgr, item, item, event, a, b, 1, 0);
            }
        }
    }
}

// 0x8012EB74
// Sends an event to every object of every zone slot whose type is 6 (or the current slot); the
// objects are filtered by bit arg4 of their +0x1C mask and by arg5 against their +0x20 mask.
s32 Zones_SendEventFiltered(u8* arg0, u32 ev, s32 a, s32 b, s32 arg4, s32 arg5) {
    s32 i = 0;
    s32 off = 0;
    s32 total;
    while (total = SettingsSlotSum(), i < total + 1) {
        s32 slot = -1;
        if (i == SettingsSlotSum()) {
            slot = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xB0) + off;
            if (*(s32*)(e + 4) == 6) slot = *(s32*)(e + 8);
        }
        if (slot >= 0) {
            s32 j = 0, o64 = 0, o4 = 0;
            u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + slot * gZoneResourceSize;
            s32 n = *(s32*)(z + 0x94) + *(s32*)(z + 0x98);
            for (; j < n; j++, o64 += 0x40, o4 += 4) {
                z = *(u8**)(*(u8**)gWorldState + 0x1A4) + slot * gZoneResourceSize;
                s32 cnt = *(s32*)(z + 0x94);
                u8* target;
                u8* rec;
                if (j < cnt) {
                    target = *(u8**)(*(u8**)(z + 0x120) + o4);
                    rec = *(u8**)(z + 0x8C) + o64;
                } else {
                    s32 k = j - cnt;
                    target = *(u8**)(*(u8**)(z + 0x12C) + k * 4);
                    rec = *(u8**)(z + 0x90) + (k << 6);
                }
                if ((arg4 == 0 || (*(s32*)(rec + 0x1C) & (1 << arg4))) &&
                    (arg5 == 0 || (*(s32*)(rec + 0x20) & arg5)) && target != NULL) {
                    EventSend(gEventMgr, target, target, ev, a, b, 1, 0);
                }
            }
        }
        off += 0x30;
        i++;
    }
    return total;
}

// 0x8012EE30
// Finds the zone slot (type 6 entries of the world slot table, 0x30 bytes each) whose zone
// record contains the point pos (PointInBox box test at record+0xC). Returns that slot's zone id
// (+8 of the slot) or -1.
s32 World_FindZoneSlotAtPoint(u8* world, f32* pos) {
    s32 i = 0;
    for (;;) {
        if (i >= SlotCount213()) {
            i = -1;
            break;
        }
        u8* slot = *(u8**)(gWorldState + 0xB0) + i * 0x30;
        if (*(s32*)(slot + 4) == 6) {
            s32 z = *(s32*)(slot + 8);
            u8* rec = ZoneRecord213(z);
            if (rec != NULL && PointInBox(rec, rec + 0xC, (u8*)pos) != 0) break;
        }
        i++;
    }
    if (i == -1) return -1;
    return *(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 8);
}

// 0x8012F340
// Collects the position of each flagged object in the gGame+0x140 table (32 slots) into a list of
// 0x10-byte records {x, y, z, 8} and passes the list to World_UpdateProximityFades.
void World_CollectProximityFadeSources(void) {
    u8 buf[0x200];
    u8* out = buf;
    s32 count = 0;
    for (s32 i = 0; i < 0x20; i++) {
        u8* obj = (u8*)(uintptr_t)*(u32*)(gGame + 0x140 + i * 4);
        if (obj == NULL) continue;
        if ((*(VFnGet*)(*(u8**)obj + 0x4C))(obj) != 0) continue;
        u8* sub = (u8*)(uintptr_t)*(u32*)(obj + 4);
        if ((*(u32*)(sub + 0x1C) & 0x20u) == 0) continue;
        *(f32*)(out + 0x0) = *(f32*)(sub + 0x0);
        *(f32*)(out + 0x4) = *(f32*)(sub + 0x4);
        *(f32*)(out + 0x8) = *(f32*)(sub + 0x8);
        *(u32*)(out + 0xC) = 8;
        out += 0x10;
        count++;
    }
    if (count > 0) World_UpdateProximityFades(buf, count);
}

// 0x8012F408
// TRUE when the zone's resources are loaded. Zone 0 needs the flag at +0x121; zones outside
// 1..0x1FE count as loaded; special zone ranges come from the global settings.
BOOL ZoneIsLoaded(void* world, s32 zone) {
    u8* w = (u8*)world;
    if (zone == 0 && *(u8*)(w + 0x121) == 0) return 0;
    if (zone < 1 || zone >= 0x1FF) return 1;
    if (fn_80133134(w, zone) != 0) return fn_801333B0(w, zone);

    if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= zone) {
        s32 a = *(s32*)(GetGlobalSettings() + 0x68);
        s32 b = *(s32*)(GetGlobalSettings() + 0x7C);
        s32 c = *(s32*)(GetGlobalSettings() + 0x6C);
        s32 d = *(s32*)(GetGlobalSettings() + 0x70);
        s32 e = *(s32*)(GetGlobalSettings() + 0x74);
        s32 f = *(s32*)(GetGlobalSettings() + 0x78);
        if (zone <= f + (e + (d + (c + (b + a))))) {
            u8* rec = *(u8**)(w + 0xB0) + Zone_IndexFromId(zone) * 0x30;
            if (*(s32*)(rec + 0x4) == 6 && zone == *(s32*)(rec + 0x8)) return 1;
            return 0;
        }
    }
    if (gGameMode == 0 || gGameMode == 3) {
        if (zone <= *(s32*)(*(u8**)w + 0x4)) {
            u8* rec = *(u8**)(w + 0xB0) + Zone_IndexFromId(zone) * 0x30;
            if (*(s32*)(rec + 0x4) == 6 && zone == *(s32*)(rec + 0x8)) return 1;
        }
        return 0;
    }
    if (gGameMode == 2 && zone == 1) return 1;
    return 0;
}

// 0x8012F59C
// Whether id is 0, 0x63 (always true), or an entry of the world table (gWorldState+0xB0, stride 0x30)
// with type 3 and matching id, within the count stored at the table header.
s32 fn_8012F59C(u8* p, s32 id) {
    if (id == 0 || id == 0x63) return 1;
    u8* tbl = (u8*)(uintptr_t)*(u32*)p;
    if (id > *(s32*)(tbl + 4)) return 0;
    s32 idx = Zone_IndexFromId(id);
    u8* base = (u8*)(uintptr_t)*(u32*)(gWorldState + 0xB0);
    u8* e = base + idx * 0x30;
    if (*(s32*)(e + 4) == 3 && *(s32*)(e + 8) == id) return 1;
    return 0;
}
}

// 0x8012F62C
// Address of entry a4 of the table that the first word of a3 points at (four bytes per entry).
extern "C" u8* fn_8012F62C(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return table + ((u32)a4 << 2);
}

// 0x8012F63C
extern "C" u8* fn_8012F63C(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return table + ((u32)a4 << 2);
}

extern "C" {
// 0x8012F64C
// Sets up the world's three-float block (0, 1, 0 style defaults from the constant pool), then
// registers the world with the global-object list.
void World_StaticInit(void) {
    u8* st = lbl_803E9F98;
    *(f32*)(st + 0x0) = lbl_805FEEC8;
    *(f32*)(st + 0x4) = lbl_805FEEE0;
    *(f32*)(st + 0x8) = lbl_805FEEC8;
    World_ClearZoneSlots(gWorldState, st, lbl_805FEEC8);
    __register_global_object(gWorldState, (void (*)(void*))World_Delete, lbl_803E6CF0);
}

// 0x8012F6B0
// Walks a container of entities (vector at +0xC, count at +0x10), and each entity's child vector
// (+0x24, count +0x28), and resets every child by its kind (+0xC): kinds 0, 3, 4, 5 and 7 clear the
// word at +4 and install their vtable; kind 6 runs RayQueryInit; kinds 1 and 2 are untouched.
void fn_8012F6B0(u8* c) {
    if (c == NULL) return;
    u32 n = *(u32*)(c + 0x10);
    for (u32 i = 0; i < n; i++) {
        u8* e = (i < *(u32*)(c + 0x10)) ? *(u8**)(*(u8**)(c + 0xC) + i * 4) : NULL;
        if (e == NULL) continue;
        u32 m = *(u32*)(e + 0x28);
        for (u32 j = 0; j < m; j++) {
            u8* o = (j < *(u32*)(e + 0x28)) ? *(u8**)(*(u8**)(e + 0x24) + j * 4) : NULL;
            if (o == NULL) continue;
            switch (*(u32*)(o + 0xC)) {
            case 0:
                *(s32*)(o + 4) = 0;
                *(void**)o = gCollisionPrimitiveSphereVtable;
                break;
            case 3:
                *(s32*)(o + 4) = 0;
                *(void**)o = gCollisionPrimitiveHemisphereVtable;
                break;
            case 4:
                *(s32*)(o + 4) = 0;
                *(void**)o = gCollisionPrimitiveAABBoxVtable;
                break;
            case 5:
                *(s32*)(o + 4) = 0;
                *(void**)o = gCollisionPrimitiveLineSegVtable;
                break;
            case 6:
                RayQueryInit(o);
                break;
            case 7:
                *(s32*)(o + 4) = 0;
                *(void**)o = gCollisionPrimitiveOBBoxVtable;
                break;
            default:
                break;
            }
        }
    }
}

// 0x8012F818
// Dispatches a teardown by the type at +4 (1, 2, 3 or 4); does nothing for a null pointer.
void RenderObject_TeardownByType(u8* p) {
    if (p == NULL) return;
    switch (*(s32*)(p + 4)) {
    case 1:
        RenderObjectDebug_Construct(p);
        break;
    case 2:
        RenderObjectWorld_Construct(p);
        fn_801DB160(p);
        break;
    case 3:
        RenderObjectModel_Construct(p);
        RenderObjectModel_BindKeyTracks(p);
        break;
    case 4:
        RenderObjectLight_Construct(p);
        break;
    default:
        break;
    }
}

// 0x8012F8B8
// Initialises an entity's type-specific parts: runs the constructor of the entity type (arg2,
// or the type byte of its child when arg1 is set), re-runs the attached helper objects (+0x90,
// +0xA4), propagates to the sub-objects, marks the child, and recurses over the child list
// at +0xB0.
void Entity_ConstructByType(u8* obj, s32 arg1, s32 arg2) {
    if (obj == NULL) return;
    if (arg1 != 0 && *(void**)(obj + 0x4) == NULL) return;
    u32 type;
    if (arg1 != 0) {
        type = *(u8*)(*(u8**)(obj + 0x4) + 0x34);
    } else {
        type = (u32)arg2;
    }
    switch (type) {
    case 2:
        Entity_Static_Construct(obj, (s32)type, NULL, 0);
        break;
    case 3:
        Entity_Dynamic_Construct(obj, (s32)type, NULL, 0);
        break;
    case 4:
        ExperimentMachine_Construct(obj, (s32)type, NULL, 0);
        break;
    case 5:
        Entity_Enemy_Construct(obj, (s32)type, NULL, 0);
        break;
    case 15:
        Entity_Hazard_Prop_Construct(obj, (s32)type, NULL, 0);
        break;
    case 16:
        Entity_Challenge_Projector_Construct(obj, (s32)type, NULL, 0);
        break;
    case 6: {
        u8* sub = *(u8**)(obj + 0x9C);
        u32 id = sub != NULL ? *(u32*)(sub + 0x8) : 0;
        if (fn_801088C0(obj, id, NULL) == NULL) {
            Entity_Prop_Construct(obj, (s32)type, NULL, 0);
        }
        break;
    }
    case 13:
        Entity_CompositeCharacter_Construct(obj, (s32)type, NULL, 0);
        break;
    case 14:
        Entity_CompositeCharacterEnemy_Construct(obj, (s32)type, NULL, 0);
        break;
    case 12:
        Entity_CompositeCharacterPart_Construct(obj, (s32)type, NULL, 0);
        break;
    case 7:
        Entity_Projectile_Construct(obj, (s32)type, NULL, 0);
        break;
    case 8:
        Entity_Sensor_Construct(obj, (s32)type, NULL, 0);
        break;
    case 9:
        Entity_Trigger_Script_Construct(obj, (s32)type, NULL, 0);
        break;
    case 10:
        Entity_Light_Construct(obj, (s32)type, NULL, 0);
        break;
    default:
        Entity_Construct(obj, (s32)type, NULL, 0);
        break;
    }

    if (arg1 != 0) {
        u8* sub = *(u8**)(obj + 0x90);
        if (sub != NULL) {
            switch (*(s32*)(sub + 0x4)) {
            case 1:
                RenderObjectDebug_Construct(sub);
                break;
            case 2:
                RenderObjectWorld_Construct(sub);
                fn_801DB160(sub);
                break;
            case 3:
                RenderObjectModel_Construct(sub);
                RenderObjectModel_BindKeyTracks(sub);
                break;
            case 4:
                RenderObjectLight_Construct(sub);
                break;
            default:
                break;
            }
        }
    }

    u8* helper = *(u8**)(obj + 0xA4);
    if (helper != NULL) {
        u8* hc = *(u8**)(helper + 0x4);
        if (hc != NULL) *(u32*)(hc + 0x18) = *(u32*)(gScriptCtx + 0x38);
        u8** h0 = *(u8***)helper;
        if (h0 != NULL && *h0 != NULL) FSM_Fixup(*h0);
    }
    fn_8012F6B0(*(u8**)(obj + 0x8C));
    if (arg1 != 0) {
        u8* child = *(u8**)(obj + 0x4);
        if ((*(u32*)(child + 0x1C) & 0x40) && *(void**)(obj + 0x194) != NULL) {
            for (s32 i = 0; i < *(s32*)(obj + 0x1A4); i++) {
                fn_8012F6B0(*(u8**)(*(u8**)(obj + 0x194) + i * 4));
            }
        }
        child = *(u8**)(obj + 0x4);
        if (*(u32*)(child + 0x1C) & 0x100) {
            if (gFlag805FB948 != 0) {
                if (!(*(u32*)(obj + 0x1B0) & 0x80)) {
                    u8* c = *(u8**)(obj + 0x4);
                    *(u32*)(c + 0x20) |= 0x80;
                }
            } else {
                if (!(*(u32*)(obj + 0x1B0) & 0x40)) {
                    u8* c = *(u8**)(obj + 0x4);
                    *(u32*)(c + 0x20) |= 0x80;
                }
            }
        }
    }
    for (u8* n = *(u8**)(obj + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        if (*(u8**)(n + 0x4) != NULL) Entity_ConstructByType(*(u8**)(n + 0x4), 1, 0);
    }
}

// 0x8012FD0C
// Tears down a zone's objects: runs Entity_ConstructByType on both slot tables and the +0x50 object, then
// resets each registered object by type (reinstalling its base vtable or running its cleanup).
void Zone_TeardownObjects(u8* unused, u8* z) {
    for (s32 i = 0; i < *(s32*)(z + 0x94); i++)
        Entity_ConstructByType(*(u8**)(*(u8**)(z + 0x120) + i * 4), 1, 0);
    for (s32 i = 0; i < *(s32*)(z + 0x98); i++)
        Entity_ConstructByType(*(u8**)(*(u8**)(z + 0x12c) + i * 4), 1, 0);
    Entity_ConstructByType(*(u8**)(z + 0x50), 1, 0);
    TemplateTable_Teardown(z + 0xe4);

    u32 count = *(u8*)(z + 0xac);
    for (u32 i = 0; i < count; i++) {
        u8* obj = *(u8**)(*(u8**)(z + 0xa8) + i * 4);
        if (obj == NULL) continue;
        switch (*(u32*)(obj + 8)) {
        case 0:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCIFixedEyeLookVtable; *(s32*)(obj + 8) = 0; break;
        case 1:  CIFixedTrackPlayer_Construct(obj, (void*)1); break;
        case 2:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCIPlayerOffsetVtable; *(s32*)(obj + 8) = 2; break;
        case 3:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCIDirectionGuideVtable; *(s32*)(obj + 8) = 3; break;
        case 8:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCITrackTargetVtable; *(s32*)(obj + 8) = 8; break;
        case 9:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCITrackTargetDanVtable; *(s32*)(obj + 8) = 9; break;
        case 4:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCIPitchVtable; *(s32*)(obj + 8) = 4; break;
        case 5:  CIDynamic_Construct(obj, NULL); *(u8**)obj = gCIDistVtable; *(s32*)(obj + 8) = 5; break;
        case 15: NISCamera_Construct(obj); break;
        case 16: CIPanner_Construct(obj); break;
        case 17: AstralFollowCamera_Construct(obj); break;
        case 18: Stitching_Camera_Construct(obj); break;
        default: break;
        }
    }
}

// 0x8012FF5C
// Releases the object in r4 through both helpers when it is non-null.
void fn_8012FF5C(u8* self, void* obj) {
    (void)self;
    if (obj != NULL) {
        RenderObjectWorld_Construct((u8*)obj);   // asm also passes r4 = 0; the 1-arg callee ignores it
        fn_801DB160((u8*)obj);
    }
}

// 0x8012FFA4
// Reloads the HUD and the world, then copies the combat-results setup fields out of the world state
// into gParticleLibrary and points each result entry (0x1F4 bytes) back at it.
void fn_8012FFA4(void) {
    u8* ws = *(u8**)gWorldState;
    HudReload(ws + 0x1E0);
    fn_800D8100(gGame + 0xD5F0);
    ws = *(u8**)gWorldState;
    *(s32*)(gParticleLibrary + 0x10) = *(s32*)(ws + 0x80);
    *(s32*)(gParticleLibrary + 0xC) = *(s32*)(ws + 0x7C);
    *(u8*)(gParticleLibrary + 0x14) = *(u8*)(ws + 0x84);
    u8* entries = *(u8**)(ws + 0x8C);
    *(u8**)(gParticleLibrary + 0x4) = entries;
    *(s32*)(gParticleLibrary + 0x0) = *(s32*)(ws + 0x88);
    *(u8*)(gParticleLibrary + 0x8) = *(u8*)(ws + 0x90);
    if (*(s32*)(ws + 0x80) != 0 && entries != NULL) {
        s32 i = 0;
        s32 off = 0;
        while (i < *(s32*)(gParticleLibrary + 0x0)) {
            u8* e = *(u8**)(gParticleLibrary + 0x4) + off;
            if (e != NULL) *(u8**)(e + 0x1DC) = gParticleLibrary;
            i++;
            off += 0x1F4;
        }
    }
}

// 0x8013020C
// Resets the global vec3 to (0, 1, 0).
void fn_8013020C(void) {
    *(f32*)(lbl_803E9FA8 + 0x0) = 0.0f;
    *(f32*)(lbl_803E9FA8 + 0x4) = 1.0f;
    *(f32*)(lbl_803E9FA8 + 0x8) = 0.0f;
}

// 0x8013022C
// Re-initialises the world's zone slots (0x30 bytes each, count = sum of the settings capacities)
// and resets the zone queue state.
void WorldResetQueues(u8* world) {
    s32 i = 0;
    s32 off = 0;
    while (i < ZoneSlotCapacity()) {
        ZoneSlotInit(*(u8**)(world + 0xb0) + off);
        i++;
        off += 0x30;
    }
    i = 0;
    while (i < ZoneSlotCapacity()) i++;  // original loops here with an empty body
    *(s32*)(world + 0x1a8) = -1;
    *(s32*)(world + 0xc0) = -1;
    *(s32*)(world + 0xe0) = 0;
    *(s32*)(*(u8**)world + 0xc) = 0;
    *(s32*)(world + 0xbc) = 0;
    *(u16*)(world + 0xc4) = 0;
    *(u8*)(world + 0xf4) = 0;
    *(u8*)(world + 0x110) = 1;
    *(u8**)(world + 0x1c0) = world + 0x1c4;
    *(s32*)(world + 0x1bc) = 0x10;
    *(s32*)(world + 0x1b8) = -1;
    *(s32*)(world + 0x1b4) = -1;
    *(s32*)(world + 0x1b0) = 0;
    *(s32*)(world + 0x290) = 0;
}

// 0x80130A38
// Picks the current target at +0xC of the object at +0x0: the one at +0x8 in a flag mode, else the first of
// the two candidates (+0x10/+0x14) in the zone at +0x1A8, falling back to +0x8.
void WorldPickFocusEntity(u8* arg0) {
    if (NetDriver_IsServerOrOffline() == 0) {
        u8* o = *(u8**)arg0;
        *(u8**)(o + 0xC) = NULL;
        if (*(u8*)(arg0 + 0xF4) != 0) {
            o = *(u8**)arg0;
            *(u8**)(o + 0xC) = *(u8**)(o + 0x8);
            return;
        }
        s32 zone = *(s32*)(arg0 + 0x1A8);
        if (zone > 0) {
            u8* o2 = *(u8**)arg0;
            u8* cur = *(u8**)(o2 + 0x8);
            u8* inner;
            if (cur != NULL && (inner = *(u8**)(cur + 0x4)) != NULL && *(u16*)(inner + 0x30) == zone) {
                *(u8**)(o2 + 0xC) = cur;
            } else {
                s32 i = 0;
                s32 off = 0;
                do {
                    u8* c = *(u8**)(*(u8**)arg0 + off + 0x10);
                    if (c != NULL && WorldGetEntityZone(arg0, c) == *(s32*)(arg0 + 0x1A8)) {
                        u8* oo = *(u8**)arg0;
                        *(u8**)(oo + 0xC) = *(u8**)(oo + i * 4 + 0x10);
                        break;
                    }
                    i++;
                    off += 4;
                } while (i < 2);
            }
            u8* o3 = *(u8**)arg0;
            if (*(u8**)(o3 + 0xC) == NULL) {
                *(u8**)(o3 + 0xC) = *(u8**)(o3 + 0x8);
            }
        }
    }
}

// 0x80130B50
// Resolves the world-slot values (+0x10 of each 0x30-byte entry at +0xB0): clears the ones flagged
// for reset, then fills type-6 and type-0 entries from the zone's neighbour table (+0x114 of
// the zone at +0xE0) or from the queued list at +0x284.
void WorldResolveSlotZones(u8* self) {
    s32 i;
    s32 j;
    if (*(s32*)(self + 0x1A8) <= 0) return;
    if (*(void**)(self + 0xE0) == NULL) return;
    for (i = 0; i < WorldSlotCount(); i++) {
        u8* e = *(u8**)(self + 0xB0) + i * 0x30;
        if (*(u32*)(e + 0xC) & 0x10) *(s32*)(e + 0x10) = -1;
    }
    for (i = 0; i < WorldSlotCount(); i++) {
        u8* e = *(u8**)(self + 0xB0) + i * 0x30;
        if (*(s32*)(e + 0x4) == 6 && *(s32*)(e + 0x10) < 0) {
            u8* o = *(u8**)e;
            s32 kind = (o != NULL) ? *(s32*)o : 0;
            if (kind == 0) {
                s32 id = *(s32*)(e + 0x8);
                if (*(s32*)(self + 0x1A8) == id) {
                    *(s32*)(e + 0x10) = id;
                } else {
                    for (j = 0; j < *(s32*)(GetGlobalSettings() + 0x34); j++) {
                        s32 z = *(s32*)(*(u8**)(*(u8**)(self + 0xE0) + 0x114) + j * 0x54);
                        if (z > 0 && i == Zone_IndexFromId(z)) {
                            u8* e2 = *(u8**)(self + 0xB0) + i * 0x30;
                            *(s32*)(e2 + 0x10) = *(s32*)(e2 + 0x8);
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < *(s32*)(self + 0x290); i++) {
        s32 slot = Zone_IndexFromId(*(s32*)(*(u8**)(self + 0x284) + i * 0x10));
        u8* q = *(u8**)(self + 0x284) + i * 0x10;
        if (*(s32*)(q + 0xC) != 0 || *(s32*)(*(u8**)(self + 0xB0) + slot * 0x30 + 0x10) < 0) {
            u8* e = *(u8**)(self + 0xB0) + slot * 0x30;
            *(s32*)(e + 0x10) = *(s32*)q;
            e = *(u8**)(self + 0xB0) + slot * 0x30;
            *(u32*)(e + 0xC) &= 0xFFFFFFEFu;
        }
    }
    for (i = 0; i < WorldSlotCount(); i++) {
        u8* e = *(u8**)(self + 0xB0) + i * 0x30;
        if (*(s32*)(e + 0x10) < 0) {
            u8* o = *(u8**)e;
            s32 kind = (o != NULL) ? *(s32*)o : 0;
            if (kind == 0) {
                if (i == Zone_IndexFromId(*(s32*)(self + 0x1A8))) {
                    *(s32*)(*(u8**)(self + 0xB0) + i * 0x30 + 0x10) = *(s32*)(self + 0x1A8);
                } else {
                    for (j = 0; j < *(s32*)(GetGlobalSettings() + 0x34); j++) {
                        s32 z = *(s32*)(*(u8**)(*(u8**)(self + 0xE0) + 0x114) + j * 0x54);
                        if (z > 0 && i == Zone_IndexFromId(z)) {
                            *(s32*)(*(u8**)(self + 0xB0) + i * 0x30 + 0x10) =
                                *(s32*)(*(u8**)(*(u8**)(self + 0xE0) + 0x114) + j * 0x54);
                        }
                    }
                }
            }
        }
    }
}

// 0x80130FC8
// Computes, for every zone, its distance (field +0x20, or +0x24 when mode is 1) to the entity's
// position: the entity's own zone first, then its neighbour zones, then any zone still at the
// 1e8 "unset" value.
void WorldComputeZoneDistances(u8* world, u8* ent, s32 mode) {
    s32 i;
    s32 zone;
    s32 k;
    f32 d;
    if (ent == NULL) return;
    for (i = 1; i <= *(s32*)(*(u8**)world + 0x4); i++) {
        *ZoneDistSlot(world, i, mode) = 1e8f;
    }
    zone = *(u16*)(*(u8**)(ent + 0x4) + 0x30);
    {
        u8* zr = ZoneRecord(world, zone);
        d = BoxSignedDistance(zr, zr + 0xC, *(u8**)(ent + 0x4));
    }
    *ZoneDistSlot(world, zone, mode) = d;
    for (k = 0; k < *(s32*)(GetGlobalSettings() + 0x34); k++) {
        u8* nb = *(u8**)(ZoneRecord(world, zone) + 0x114) + k * 0x54;
        s32 n = *(s32*)nb;
        if (n > 0) {
            if (*(u32*)(nb + 0x4) & 2) {
                Vec3 lo;
                Vec3 hi;
                BoundsOfFourPoints(nb + 0x8, &hi, &lo);
                d = BoxSignedDistance(&hi, &lo, *(u8**)(ent + 0x4));
            } else {
                u8* zr = ZoneRecord(world, n);
                d = BoxSignedDistance(zr, zr + 0xC, *(u8**)(ent + 0x4));
            }
            *ZoneDistSlot(world, n, mode) = d;
        }
    }
    for (i = 1; i <= *(s32*)(*(u8**)world + 0x4); i++) {
        if (*ZoneDistSlot(world, i, mode) == 1e8f) {
            u8* zr = ZoneRecord(world, i);
            d = BoxSignedDistance(zr, zr + 0xC, *(u8**)(ent + 0x4));
            *ZoneDistSlot(world, i, mode) = d;
        }
    }
}

// 0x80131370
// Distance budget for zone `zone` (mode 0 reads +0x20 of the zone records, mode 1 reads +0x24):
// starts at 30.0, then lowers it to (value of zone) - min(30, half the value of zone+2), then to
// (value of zone) - half the smallest of the zone+1 record's +0xC/+0x10/+0x14 floats.
f32 WorldZoneDistanceBudget(u8* world, s32 mode, s32 zone) {
    f32 res = lbl_805FEEF8;
    if (zone < 0) return res;
    u8* root = *(u8**)world;
    s32 z2 = zone + 2;
    if (z2 > *(s32*)(root + 0x4)) return res;

    s32 off = (mode == 1) ? 0x24 : 0x20;
    f32 cur = *(f32*)(*(u8**)(root + 0x1a4) + zone * gZoneResourceSize + off);
    f32 next2 = *(f32*)(*(u8**)(*(u8**)world + 0x1a4) + z2 * gZoneResourceSize + off);

    f32 cap = lbl_805FEEF8;
    f32 half = lbl_805FEF00 * next2;
    if (cap >= half) cap = half;
    f32 lim = cur - cap;
    if (res >= lim) res = lim;

    root = *(u8**)world;
    s32 z1 = zone + 1;
    if (z1 > *(s32*)(root + 0x4)) return res;
    u8* blk = *(u8**)(root + 0x1a4) + z1 * gZoneResourceSize;
    f32 m = *(f32*)(blk + 0xc);
    f32 m2 = *(f32*)(blk + 0x10);
    if (m >= m2) m = m2;
    f32 m3 = *(f32*)(*(u8**)(*(u8**)world + 0x1a4) + z1 * gZoneResourceSize + 0x14);
    if (m >= m3) m = m3;
    lim = cur - m * lbl_805FEF00;
    if (res >= lim) res = lim;
    return res;
}

// 0x80131500
// Zone-streaming check on the current zone object: it only walks the neighbouring zone
// distances (calling Zone_IndexFromId / WorldZoneDistanceBudget); every comparison result is unused in this build.
void WorldCheckZoneStreaming(u8* self) {
    u8* w;
    u8* x;
    u8* y;
    s32 cur;
    s32 zone;
    f32 best;

    if (*(u8*)(self + 0x110) == 0) return;
    if (gFlag805FB948 == 0) return;
    cur = *(s32*)(self + 0x1A8);
    if (cur <= 0) return;
    w = *(u8**)self;
    x = *(u8**)(w + 0x8);
    if (x == NULL) return;
    y = *(u8**)(x + 0x4);
    if (y == NULL) return;
    zone = *(u16*)(y + 0x30);
    best = 30.0f;
    if (zone > 0 && x != *(u8**)(w + 0xC) && cur != zone) {
        s32 slot = Zone_IndexFromId(zone);
        s32 id;
        s32 prev;
        if (slot >= 0 && slot < sZoneBudget) {
            u8* e = *(u8**)(gWorldState + 0xB0) + slot * 0x30;
            id = (*(s32*)(e + 0x28) != 0) ? *(s32*)(e + 0x8) : -1;
        } else {
            id = -1;
        }
        if (id <= 0) return;
        if (id != *(s32*)(*(u8**)(self + 0xB0) + slot * 0x30 + 0x10) || id != zone) best = -1.0f;
        prev = *(s32*)(self + 0x1A8) - 2;
        if (prev > 0 && prev == zone - 1) {
            f32 d = WorldZoneDistanceBudget(self, 0, prev);
            if (best >= d) best = d;
        }
        // The following next-zone distance comparison has no effect in the original.
        return;
    }
    if (zone > 0 && *(s32*)(self + 0x1A8) == zone) {
        s32 prev = *(s32*)(self + 0x1A8) - 1;
        f32 dist = 30.0f;
        if (prev > 0) {
            f32 d = WorldZoneDistanceBudget(self, 0, prev);
            if (dist >= d) dist = d;
        }
        // The following next-zone distance comparison has no effect in the original.
    }
}

// 0x80131728
// Refreshes every world slot: slots whose entry value (+0x10) is positive are processed first
// (and marked in a temporary byte table), then all remaining slots are processed.
void WorldRefreshSlots(u8* self) {
    s32 n = WorldSlotCount();
    u8* seen = (u8*)MemAllocDefault((u32)n);
    s32 i;
    memset(seen, 0, (size_t)n);
    for (i = 0; i < WorldSlotCount(); i++) {
        if (*(s32*)(*(u8**)(self + 0xB0) + i * 0x30 + 0x10) > 0) {
            ZoneSlot_Step(self, i);
            seen[i] = 1;
        }
    }
    for (i = 0; i < WorldSlotCount(); i++) {
        if (seen[i] == 0) ZoneSlot_Step(self, i);
    }
    if (seen != NULL) BufferFree(seen);
}

// 0x80132098
// Queues zone for loading: rejects invalid zone ids and a full queue; returns 1 if already
// queued; if the zone is already loaded clears bit 0x10 of its slot flags and runs cb(zoneRes,
// arg) right away; otherwise appends {zone, cb, arg, flags} to the 16-byte queue at +0x284.
s32 ZoneLoadAsync(u8* world, s32 zone, s32 flags, void (*cb)(u8*, s32), s32 arg) {
    if (zone < 1) return 0;
    s32 maxZone = *(s32*)(GetGlobalSettings() + 0x80);
    maxZone += *(s32*)(GetGlobalSettings() + 0x68);
    maxZone += *(s32*)(GetGlobalSettings() + 0x84);
    maxZone += *(s32*)(GetGlobalSettings() + 0x88);
    maxZone += *(s32*)(GetGlobalSettings() + 0x8c);
    maxZone += *(s32*)(GetGlobalSettings() + 0x90);
    maxZone += *(s32*)(GetGlobalSettings() + 0x94);
    maxZone += *(s32*)(GetGlobalSettings() + 0x98);
    maxZone += *(s32*)(GetGlobalSettings() + 0x6c);
    maxZone += *(s32*)(GetGlobalSettings() + 0x70);
    maxZone += *(s32*)(GetGlobalSettings() + 0x74);
    maxZone += *(s32*)(GetGlobalSettings() + 0x78);
    maxZone += *(s32*)(GetGlobalSettings() + 0x7c);
    if (zone >= maxZone + 1) return 0;
    s32 n = *(s32*)(world + 0x290);
    if (n == ZoneSlotCapacity()) {
        GameLog(3, 0, gStrZoneLoadQueueFull);
        return 0;
    }
    for (s32 i = 0; i < n; i++) {
        if (zone == *(s32*)(*(u8**)(world + 0x284) + i * 0x10)) return 1;
    }
    if (ZoneIsLoaded(world, zone)) {
        u8* slot = *(u8**)(world + 0xb0) + Zone_IndexFromId(zone) * 0x30;
        *(u32*)(slot + 0xc) &= ~0x10u;
        if (cb != NULL) cb(*(u8**)(*(u8**)world + 0x1a4) + zone * gZoneResourceSize, arg);
        return 1;
    }
    u8* rec = *(u8**)(world + 0x284) + *(s32*)(world + 0x290) * 0x10;
    *(s32*)rec = zone;
    rec = *(u8**)(world + 0x284) + *(s32*)(world + 0x290) * 0x10;
    *(void**)(rec + 0x4) = (void*)cb;
    rec = *(u8**)(world + 0x284) + *(s32*)(world + 0x290) * 0x10;
    *(s32*)(rec + 0x8) = arg;
    rec = *(u8**)(world + 0x284) + *(s32*)(world + 0x290) * 0x10;
    *(s32*)(rec + 0xc) = flags;
    *(s32*)(world + 0x290) = *(s32*)(world + 0x290) + 1;
    return 1;
}

// 0x80132344
// Removes the zone entry (16-byte records at world+0x284, count at +0x290) matching zone:
// calls its callback (+4) with the zone resource and the record's arg (+8), then shifts the
// following records down.
void WorldSetZoneActive(u8* world, s32 zone) {
    s32 n = *(s32*)(world + 0x290);
    s32 i = 0;
    while (i < n && zone != *(s32*)(*(u8**)(world + 0x284) + i * 0x10)) i++;
    if (i < n) {
        u8* rec = *(u8**)(world + 0x284) + i * 0x10;
        typedef void (*Cb)(u8*, s32);
        Cb cb = *(Cb*)(rec + 0x4);
        if (cb != NULL) {
            cb(*(u8**)(*(u8**)world + 0x1A4) + zone * gZoneResourceSize, *(s32*)(rec + 0x8));
        }
        while (i < *(s32*)(world + 0x290) - 1) {
            u8* t = *(u8**)(world + 0x284) + i * 0x10;
            i++;
            *(s32*)(t + 0x0) = *(s32*)(t + 0x10);
            *(s32*)(t + 0x4) = *(s32*)(t + 0x14);
            *(s32*)(t + 0x8) = *(s32*)(t + 0x18);
            *(s32*)(t + 0xC) = *(s32*)(t + 0x1C);
        }
        *(s32*)(world + 0x290) = *(s32*)(world + 0x290) - 1;
    }
}

// 0x80132458
// Returns the zone id of the zone that contains the entity's position (entity->+4 holds the
// position and, at +0x30, a preferred zone id). Tries the preferred zone first (when it is a
// valid world zone or lies in one of the settings-defined id ranges), then falls back to testing
// every zone and picking the one with the smallest squared distance to its origin. -1 if none.
s32 WorldGetEntityZone(void* world, void* entity) {
    u8* ent = (u8*)entity;
    s32 result = -1;

    if (ent == NULL || *(u8**)(ent + 4) == NULL) return -1;
    if (*(u16*)(*(u8**)(ent + 4) + 0x30) == 0) *(u16*)(*(u8**)(ent + 4) + 0x30) = 1;
    {
        u32 id = *(u16*)(*(u8**)(ent + 4) + 0x30);
        if (id == 0xFF) result = (s32)id;
    }
    if (result == -1) {
        s32 z = *(u16*)(*(u8**)(ent + 4) + 0x30);
        u8* zone;
        if (z > 0 && z <= *(s32*)(*(u8**)world + 4)) {
            zone = *(u8**)(*(u8**)world + 0x1A4) + z * gZoneResourceSize;
        } else if ((SettingsSum(0x68, 0x68) + 1 <= z && z <= SettingsSum(0x68, 0x7C)) ||
                   (SettingsSum(0x68, 0x80) + 1 <= z && z <= SettingsSum(0x68, 0x84)) ||
                   (SettingsSum(0x68, 0x84) + 1 <= z && z <= SettingsSum(0x68, 0x88)) ||
                   (SettingsSum(0x68, 0x7C) + 1 <= z && z <= SettingsSum(0x68, 0x80))) {
            zone = *(u8**)(*(u8**)world + 0x1A4) + z * gZoneResourceSize;
        } else {
            zone = NULL;
        }
        if (zone != NULL && PointInBox(zone, zone + 0xC, *(u8**)(ent + 4)) != 0) {
            result = *(s32*)(zone + 0x18);
        }
    }

    if (result == -1) {
        s32 capacity = SettingsSum(0x34, 0x64);
        u8** hits = (u8**)MemAllocDefault((u32)capacity * 4);   // fixed list of candidate zones
        s32 count = 0;
        u8 any = 0;
        s32 i;
        for (i = 0; i < SettingsSum(0x34, 0x64); i++) hits[i] = NULL;
        i = 0;
        while (i <= *(s32*)(*(u8**)gWorldState + 4)) {
            u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + i * gZoneResourceSize;
            s32 more = 1;
            if (PointInBox(zone, zone + 0xC, *(u8**)(ent + 4)) != 0) {
                u8* pos = *(u8**)(ent + 4);
                f32 dx = *(f32*)(pos + 0) - *(f32*)(zone + 0);
                f32 dy = *(f32*)(pos + 4) - *(f32*)(zone + 4);
                f32 dz = *(f32*)(pos + 8) - *(f32*)(zone + 8);
                hits[count] = zone;
                count = count + 1;
                any = 1;
                *(f32*)(zone + 0x1C) = dz * dz + (dx * dx + dy * dy);
                if (!(count < SettingsSum(0x34, 0x64))) more = 0;
            }
            if (!more) break;
            i++;
        }
        if (any != 0) {
            f32 best = -1.0f;
            s32 bestIdx = -1;
            for (i = 0; i < count; i++) {
                if (best == -1.0f || *(f32*)(hits[i] + 0x1C) < best) {
                    bestIdx = i;
                    best = *(f32*)(hits[i] + 0x1C);
                }
            }
            if (bestIdx != -1) result = *(s32*)(hits[bestIdx] + 0x18);
        }
        if (hits != NULL) BufferFree(hits);
    }
    return result;
}
}

// 0x80132BC4
extern "C" void fn_80132BC4(u8* a3) {
    *(u32*)(a3 + 0x14) = 0;
    *(u32*)(a3 + 0x18) = 0;
    *(u32*)(a3 + 0x1C) = 0;
}

extern "C" {
// 0x80133A84
// Appends one light record for the zone object to the gZoneLightTable tables at index
// gZoneLightCount (colours, directions, weights from the object) and computes a blend weight from
// the distance to the player: 0 beyond 1.05 * the object's own extent, cosine falloff inside.
// The weight is stored and added to the running total gZoneLightWeightTotal. Returns 1.
s32 ZoneLightAppend(u8* o, s32 arg1) {
    if (*(s32*)(o + 0x18) != 0) {
        f32 x = *(f32*)(o + 0xC);
        f32 y = *(f32*)(o + 0x10);
        f32 z = *(f32*)(o + 0x14);
        f32 len2 = z * z + (x * x + y * y);
        f32 radius = 0.0f;
        if (!(len2 <= 0.0f)) radius = sqrtf(len2);   // original: frsqrte with two Newton steps
        u8* t;
        t = *(u8**)(gZoneLightTable + 0xC) + gZoneLightCount * 0x10;
        *(f32*)(t + 0x0) = *(f32*)(o + 0x54);
        *(f32*)(t + 0x4) = *(f32*)(o + 0x58);
        *(f32*)(t + 0x8) = *(f32*)(o + 0x5C);
        *(f32*)(t + 0xC) = *(f32*)(o + 0x60);
        t = *(u8**)(gZoneLightTable + 0x3C) + gZoneLightCount * 0x10;
        *(f32*)(t + 0x0) = *(f32*)(o + 0x64);
        *(f32*)(t + 0x4) = *(f32*)(o + 0x68);
        *(f32*)(t + 0x8) = *(f32*)(o + 0x6C);
        *(f32*)(t + 0xC) = *(f32*)(o + 0x70);
        t = *(u8**)(gZoneLightTable + 0x54) + gZoneLightCount * 0xC;
        *(f32*)(t + 0x0) = *(f32*)(o + 0x74);
        *(f32*)(t + 0x4) = *(f32*)(o + 0x78);
        *(f32*)(t + 0x8) = *(f32*)(o + 0x7C);
        t = *(u8**)(gZoneLightTable + 0x24) + gZoneLightCount * 0x10;
        *(f32*)(t + 0x0) = *(f32*)(o + 0x30);
        *(f32*)(t + 0x4) = *(f32*)(o + 0x34);
        *(f32*)(t + 0x8) = *(f32*)(o + 0x38);
        *(f32*)(t + 0xC) = *(f32*)(o + 0x3C);
        ((f32*)*(u8**)(gZoneLightTable + 0x6C))[gZoneLightCount] = *(f32*)(o + 0x40);
        ((f32*)*(u8**)(gZoneLightTable + 0x84))[gZoneLightCount] = *(f32*)(o + 0x44);
        ((f32*)*(u8**)(gZoneLightTable + 0x9C))[gZoneLightCount] = *(f32*)(o + 0x48);
        u8* pl = *(u8**)(*(u8**)(*(u8**)(gScriptCtx + 0x8) + 0x2C0) + 0x4);
        f32 dx = *(f32*)(o + 0x0) - *(f32*)(pl + 0x0);
        f32 dy = *(f32*)(o + 0x4) - *(f32*)(pl + 0x4);
        f32 dz = *(f32*)(o + 0x8) - *(f32*)(pl + 0x8);
        f32 d2 = dz * dz + (dx * dx + dy * dy);
        f32 dist = 0.0f;
        if (!(d2 <= 0.0f)) dist = sqrtf(d2);   // original: frsqrte with two Newton steps
        f32 lim = 1.05f * radius;
        if (dist > lim) {
            ((f32*)*(u8**)(gZoneLightTable + 0xB4))[gZoneLightCount] = 0.0f;
        } else {
            f32 t2 = 0.5f * (1.0f + cosf(1.5707964f * (2.0f * (dist / lim))));
            ((f32*)*(u8**)(gZoneLightTable + 0xB4))[gZoneLightCount] = 0.0f * (1.0f - t2) + 1.0f * t2;
        }
        u32 k = gZoneLightCount;
        f32 sum = gZoneLightWeightTotal + ((f32*)*(u8**)(gZoneLightTable + 0xB4))[k];
        gZoneLightCount = k + 1;
        gZoneLightWeightTotal = sum;
    }
    return 1;
}

// 0x801C71EC
// 1 when the record's zone (u8 at +1) is loaded and its id (u16 at +2) is not 0xFFFF.
s32 WaypointRef_IsValid(u8* arg0) {
    s32 r = 0;
    if (*(u16*)(arg0 + 2) != 0xFFFF && ZoneIsLoaded(gWorldState, *(u8*)(arg0 + 1)) != 0) {
        r = 1;
    }
    return r;
}

// 0x801C7264
// Proximity fade for a set of 0x24-byte records (count at set+0, array at set+4): for each record finds
// the smallest squared distance to the given points (16 bytes each, +0xC = layer mask) that share a layer
// bit with the record's flags (+0x14). Inside the radius (+0xC) the record's target (+0x20; kind +0x1C:
// 1 = object with handler call via the dispatch table, 2 = float at +0x9C) gets fade = (radius - dist)
// / (+0x10) clamped to 0..1 and the record's bit 0 is set; leaving the radius while bit 0 was set resets the
// fade to 0 and clears the bit.
void ProximityFade_Update(u8* set, u8* pts, s32 count) {
    if (count == 0) return;
    if (*(s32*)(set + 0x0) == 0) return;
    if (pts == NULL) return;
    for (u32 n = 0; n < *(u32*)(set + 0x0); n++) {
        u8* e = *(u8**)(set + 0x4) + n * 0x24;
        s32 inside = 0;
        f32 radius = *(f32*)(e + 0xC);
        u32 eflags = *(u32*)(e + 0x14);
        u32 wasOn = eflags & 1;
        f32 r2 = radius * radius;
        f32 best = r2 * 2.0f;
        const u8* q = pts;
        for (u32 i = 0; i < (u32)count; i++, q += 0x10) {
            if (eflags & *(u32*)(q + 0xC)) {
                f32 dx = *(f32*)(e + 0x0) - *(f32*)(q + 0x0);
                f32 dy = *(f32*)(e + 0x4) - *(f32*)(q + 0x4);
                f32 dz = *(f32*)(e + 0x8) - *(f32*)(q + 0x8);
                f32 d2 = dz * dz + (dx * dx + dy * dy);
                if (!(best < d2)) best = d2;
            }
        }
        f32 fade = 0.0f;
        BOOL fadeIn = 0;
        if (best < r2) {
            f32 dist = (best <= 0.0f) ? 0.0f : sqrtf(best);
            fade = (*(f32*)(e + 0xC) - dist) / *(f32*)(e + 0x10);
            if (fade < 0.0f) fade = 0.0f;
            else if (fade > 1.0f) fade = 1.0f;
            fadeIn = 1;
            inside = 1;
        } else if (wasOn != 0) {
            fade = 0.0f;
            fadeIn = 1;
        }
        if (fadeIn) {
            s32 kind = *(s32*)(e + 0x1C);
            u8* tgt = *(u8**)(e + 0x20);
            if (kind == 1) {
                if (tgt != NULL) {
                    u32 bits;
                    memcpy(&bits, &fade, sizeof(bits));
                    HandlerFn fn = *(HandlerFn*)(gSgPassTypeFuncs + *(u8*)(tgt + 0xC) * 4 + 0x24);
                    fn(*(void**)(tgt + 0x8), 0x10, bits);
                }
            } else if (kind == 2) {
                if (tgt != NULL) *(f32*)(tgt + 0x9C) = fade;
            }
        }
        if (inside != 0) *(u32*)(e + 0x14) |= 1;
        else             *(u32*)(e + 0x14) &= ~1u;
    }
}

// 0x801C7570
// For each loaded zone up to the zone count, calls ProximityFade_Update on that zone's record.
void World_UpdateProximityFades(u8* arg0, s32 arg1) {
    s32 zone;
    if (arg1 != 0) {
        for (zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
            if (ZoneIsLoaded(gWorldState, zone) != 0) {
                ProximityFade_Update(*(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize + 0xDC, arg0, arg1);
            }
        }
    }
}

// 0x801DFF00
// Tests bit n (< 0x3FF) of the bitset starting at +4.
s32 LevelVars_GetBit(u8* p, u32 n) {
    if (n < 0x3ffu) {
        u32 w = *(u32*)(p + ((n >> 3) & 0x1ffffffcu) + 4);
        return ((1u << (n & 0x1f)) & w) != 0;
    }
    return 0;
}

// 0x801DFF74
// Stores float farg0 into slot arg1 (of 0x20 floats at +4) when arg1 < 0x20.
void fn_801DFF74(u8* arg0, u32 arg1, f32 farg0) {
    if (arg1 < 0x20U) {
        *(f32*)(arg0 + arg1 * 4 + 0x4) = farg0;
    }
}

// 0x801DFF9C
// Returns float slot n (< 0x20) of the array at +4, else 0.
f32 LevelVars_GetFloat(u8* p, u32 n) {
    if (n < 0x20u) {
        return *(f32*)(p + n * 4 + 4);
    }
    return 0.0f;
}

// 0x801DFFCC
// Adds arg2 to slot arg1 (of 0x20 ints at +4) when arg1 < 0x20.
void LevelVars_AddToInt(u8* arg0, s32 arg1, s32 arg2) {
    if ((u32)arg1 < 0x20U) {
        *(s32*)(arg0 + arg1 * 4 + 0x4) = arg2 + *(s32*)(arg0 + arg1 * 4 + 0x4);
    }
}

// 0x801E97FC
// Per-frame update of a zone effect list (head handle +0, tail handle +2, flags +6: bit0 =
// updating, bit1 = needs flush). Steps every entry in state 0x10 (start) / 0x20 (running) with dt;
// a callback returning 3 finishes the entry (state 0x80) and flags a flush, other results stop
// the walk. A pending flush runs ZoneFlush before and after.
void ZoneEffectsUpdate(void* effects, f32 dt) {
    u8* z = (u8*)effects;
    if (*(u16*)(z + 6) & 2) ZoneFlush(z);
    if (*(u16*)(z + 6) & 1) return;
    u16 head = *(u16*)(z + 0);
    if (!((head & 0xFF) < 0xFF && (head & 0xFF00) != 0)) return;
    u8* e = ZonePoolEntry(head);
    u8* tail = ZonePoolEntry(*(u16*)(z + 2));
    *(u16*)(z + 6) = *(u16*)(z + 6) | 1;
    while (e != NULL) {
        s32 r;
        if (e[0x7F] == 0x10) {
            if (*(u16*)(z + 6) & 1) {
                r = ZonePoolCall(e, 0.0f);
                if (r == 3) {
                    if (e[0x7F] != 0x80) ZonePoolRun(e);
                    *(u16*)(z + 6) = *(u16*)(z + 6) | 2;
                } else {
                    e[0x7F] = 0x20;
                }
            }
            if (!(*(u16*)(z + 6) & 1)) return;
        }
        if (e[0x7F] == 0x20) {
            r = ZonePoolCall(e, dt);
            if (!(*(u16*)(z + 6) & 1)) return;
            if (r != 2) {
                if (r < 2 || r >= 4) break;
                if (e[0x7F] != 0x80) ZonePoolRun(e);
                if (!(*(u16*)(z + 6) & 1)) return;
                *(u16*)(z + 6) = *(u16*)(z + 6) | 2;
            }
        }
        if (e == tail) break;
        e = ZonePoolEntry(*(u16*)(e + 0x78));
    }
    u16 fl = *(u16*)(z + 6);
    *(u16*)(z + 6) = fl & 0xFFFE;
    if (fl & 2) ZoneFlush(z);
}

// 0x801E9D18
// Walks the slot chain starting at the handle in *p (next handle at +0x78) and returns the first
// entry whose flag byte (+0x7F) has a bit of mask and whose key (+0x64) equals key, else NULL.
void* TaskList_FindByKey(void* p, u32 key, s32 mask) {
    u8* e = SlotFromHandle(*(u16*)p);
    while (e != NULL) {
        if ((mask & *(u8*)(e + 0x7F)) != 0 && key == *(u32*)(e + 0x64)) return e;
        e = SlotFromHandle(*(u16*)(e + 0x78));
    }
    return NULL;
}

// Registers the vector3 interpolate script callbacks and stores their ids.
// 0x801E9DB8
void RegisterInterpolateVector3TaskScripts(void) {
    *(s32*)(gInterpVec3ScriptIds + 4) = RegisterScriptFunc((const char*)lbl_80385CE8, 0xB,
                                                   (void*)InterpolateVector3Task_Update_LERP);
    *(s32*)(gInterpVec3ScriptIds + 8) = RegisterScriptFunc((const char*)(lbl_80385CE8 + 0x24), 0xB,
                                                   (void*)InterpolateVector3Task_Update_SLERP);
    *(s32*)(gInterpVec3ScriptIds + 0) = *(s32*)(gInterpVec3ScriptIds + 4);
    lbl_805FB8E0 = RegisterScriptFunc((const char*)(lbl_80385CE8 + 0x4C), 0x90,
                                      (void*)InterpolateVector3Task_DefaultSetVector3Callback);
}

// 0x801E9E50
// Initialises an interpolate task for vector3 (LERP update callback at +0x6C), clears +0x3C.
u8* InterpVec3Task_Init(u8* task) {
    *(u16*)(task + 0x78) = 0xFFFF;
    *(u16*)(task + 0x7A) = 0xFFFF;
    *(u16*)(task + 0x7C) = 0xFFFF;
    memset(task, 0, 0x64);
    *(s32*)(task + 0x64) = 0;
    *(s32*)(task + 0x68) = 0;
    *(f32*)(task + 0x70) = 0.0f;
    *(u16*)(task + 0x78) = 0xFFFF;
    *(u16*)(task + 0x7A) = 0xFFFF;
    *(u16*)(task + 0x7C) = 0xFFFF;
    *(s32*)(task + 0x74) = 0;
    *(u8*)(task + 0x7E) = 0;
    *(u8*)(task + 0x7F) = 0;
    *(void**)(task + 0x6C) = (void*)InterpolateVector3Task_Update_LERP;
    *(s32*)(task + 0x3C) = 0;
    return task;
}

// 0x801E9EE4
// Sets up an interpolation task: copies up to four vec3 control points (null = zero) into
// +4..+0x30, picks the mode (a, 1 if not 1..2), the script function indices at +0x38/+0x40, the
// rate at +0 (1/t0, or whatever InterpVec3Task_ComputeRate computes when c is set) and the end rate at +0x70.
void InterpVec3Task_Setup(u8* task, u8** pts, s32 a, s32 b, s32 c, s32 d, s32 e, f32 t0, f32 t1) {
    *(s32*)(task + 0x3c) = 5;
    for (s32 i = 0; i < 4; i++) {
        f32* dst = (f32*)(task + (i < 2 ? 0x4 + i * 0xc : 0x1c + (i - 2) * 0xc));
        f32* src = (f32*)pts[i];
        if (src != NULL) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
        } else {
            dst[0] = 0.0f;
            dst[1] = 0.0f;
            dst[2] = 0.0f;
        }
    }
    if (a <= 0 || a >= 3) a = 1;
    u32 type = (b == -1) ? 0 : gScriptFuncs[b].type;
    if (type != 0x90) b = lbl_805FB8E0;
    *(s32*)(task + 0x38) = b;
    *(s32*)(task + 0x34) = a;
    if (c != 0) {
        InterpVec3Task_ComputeRate(task, t0);
    } else {
        if (t0 > -0.0001f && t0 < 0.0001f) t0 = 0.0001f;
        *(f32*)(task + 0x0) = 1.0f / t0;
    }
    s32 idx = *(s32*)(gInterpVec3ScriptIds + a * 4);
    *(void**)(task + 0x6c) = gScriptFuncs[idx].fn;
    if (e != -1) {
        if (gScriptFuncs[e].type != 0xF) e = -1;
    }
    *(s32*)(task + 0x40) = e;
    *(f32*)(task + 0x70) = t1 / *(f32*)(task + 0x0);
    if (d != 0) *(u32*)(task + 0x3c) |= 2;
}

// 0x801EA134
// Vector3 interpolation task update: linear blend between the start (+4) and end (+0x10) vectors
// by the (optionally eased) progress; returns 3 when finished, 1 or 2 otherwise (flag +0x3C bit 1).
s32 InterpolateVector3Task_Update_LERP(u8* task, void* arg) {
    u8 mode = task[0x7F];
    f32 t = *(f32*)task * *(f32*)(task + 0x70);
    if (mode != 0x20) return 2;
    f32 end[3];
    end[0] = *(f32*)(task + 0x10);
    end[1] = *(f32*)(task + 0x14);
    end[2] = *(f32*)(task + 0x18);
    if (t >= lbl_80600034 || mode == 0x40) {
        f32 out[3];
        out[0] = end[0];
        out[1] = end[1];
        out[2] = end[2];
        ((TaskValueFn)gScriptFuncs[*(s32*)(task + 0x38)].fn)(out, arg, task);
        return 3;
    }
    s32 ease = *(s32*)(task + 0x40);
    if (ease != -1) {
        t = ((EaseFn)gScriptFuncs[ease].fn)(&gScriptFuncs[ease], lbl_80600028);
    }
    f32 s = t;
    f32 sx = *(f32*)(task + 0x4);
    f32 sy = *(f32*)(task + 0x8);
    f32 sz = *(f32*)(task + 0xC);
    f32 dx = end[0] - sx;
    f32 dy = end[1] - sy;
    f32 dz = end[2] - sz;
    f32 out[3];
    out[0] = sx + dx * s;
    out[1] = sy + dy * s;
    out[2] = sz + dz * s;
    ((TaskValueFn)gScriptFuncs[*(s32*)(task + 0x38)].fn)(out, arg, task);
    if (*(u32*)(task + 0x3C) & 2) return 1;
    return 2;
}

// 0x801EA3C8
// Sets p[0] = scale / |p[4..6] - p[1..3]|; a length or result within (-0.0001, 0.0001) becomes 0.0001.
void InterpVec3Task_ComputeRate(u8* p, f32 scale) {
    f32 dy = *(f32*)(p + 0x10) - *(f32*)(p + 0x4);
    f32 dx = *(f32*)(p + 0x14) - *(f32*)(p + 0x8);
    f32 dz = *(f32*)(p + 0x18) - *(f32*)(p + 0xC);
    f32 sq = (dz * dz) + ((dy * dy) + (dx * dx));
    f32 len = 0.0f;
    if (sq > 0.0f) len = sqrtf(sq);
    if (len > -0.0001f && len < 0.0001f) len = 0.0001f;
    f32 r = scale / len;
    *(f32*)p = r;
    if (r > -0.0001f && r < 0.0001f) *(f32*)p = 0.0001f;
}

// Registers the quaternion interpolate script callbacks and stores their ids.
// 0x801EA508
void RegisterInterpolateQuaternionTaskScripts(void) {
    s32 slerp;

    *(s32*)(gInterpQuatScriptIds + 4) = RegisterScriptFunc((const char*)(lbl_80385CE8 + 0x80), 0xB,
                                                   (void*)InterpolateQuaternionTask_Update_LERP);
    slerp = RegisterScriptFunc((const char*)(lbl_80385CE8 + 0xA8), 0xB,
                               (void*)InterpolateQuaternionTask_Update_SLERP);
    *(s32*)(gInterpQuatScriptIds + 8) = slerp;
    *(s32*)(gInterpQuatScriptIds + 0) = slerp;
    lbl_805FB8E4 = RegisterScriptFunc((const char*)(lbl_80385CE8 + 0xD0), 0x8A,
                                      (void*)InterpolateQuaternionTask_DefaultSetQuaternionCallback);
}

// 0x801EA59C
// Initialises an interpolate task for quaternions (SLERP update callback at +0x6C).
u8* InterpQuatTask_Init(u8* task) {
    *(u16*)(task + 0x78) = 0xFFFF;
    *(u16*)(task + 0x7A) = 0xFFFF;
    *(u16*)(task + 0x7C) = 0xFFFF;
    memset(task, 0, 0x64);
    *(s32*)(task + 0x64) = 0;
    *(s32*)(task + 0x68) = 0;
    *(f32*)(task + 0x70) = 0.0f;
    *(u16*)(task + 0x78) = 0xFFFF;
    *(u16*)(task + 0x7A) = 0xFFFF;
    *(u16*)(task + 0x7C) = 0xFFFF;
    *(s32*)(task + 0x74) = 0;
    *(u8*)(task + 0x7E) = 0;
    *(u8*)(task + 0x7F) = 0;
    *(void**)(task + 0x6C) = (void*)InterpolateQuaternionTask_Update_SLERP;
    return task;
}


// 0x801EA7F8
// Quaternion interpolation task update: slerps from the start (+0) to the end (+0x10) quaternion
// by the (optionally eased) progress; returns 3 when finished, 1 or 2 otherwise (flag +0x4C bit 1).
s32 InterpolateQuaternionTask_Update_SLERP(u8* task, void* arg) {
    u8 mode = task[0x7F];
    f32 t = *(f32*)(task + 0x70) * *(f32*)(task + 0x40);
    if (mode != 0x20 && mode != 8) return 2;
    f32 end[4];
    end[0] = *(f32*)(task + 0x10);
    end[1] = *(f32*)(task + 0x14);
    end[2] = *(f32*)(task + 0x18);
    end[3] = *(f32*)(task + 0x1C);
    if (t >= lbl_80600034 || task[0x7F] == 0x40) {
        f32 out[4];
        out[0] = end[0];
        out[1] = end[1];
        out[2] = end[2];
        out[3] = end[3];
        ((TaskValueFn)gScriptFuncs[*(s32*)(task + 0x48)].fn)(out, arg, task);
        return 3;
    }
    s32 ease = *(s32*)(task + 0x50);
    if (ease != -1) {
        t = ((EaseFn)gScriptFuncs[ease].fn)(&gScriptFuncs[ease], lbl_80600028);
    }
    f32 start[4];
    start[0] = *(f32*)(task + 0x0);
    start[1] = *(f32*)(task + 0x4);
    start[2] = *(f32*)(task + 0x8);
    start[3] = *(f32*)(task + 0xC);
    f32 res[4];
    fn_80145F9C(res, start, end, t);
    f32 out[4];
    out[0] = res[0];
    out[1] = res[1];
    out[2] = res[2];
    out[3] = res[3];
    ((TaskValueFn)gScriptFuncs[*(s32*)(task + 0x48)].fn)(out, arg, task);
    if (*(u32*)(task + 0x4C) & 2) return 1;
    return 2;
}

// Clears the object to defaults and installs its update callback.
// 0x801EAA5C
void WaypointFollowTask_Init(u8* arg0) {
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    memset(arg0, 0, 0x64);
    *(s32*)(arg0 + 0x64) = 0;
    *(s32*)(arg0 + 0x68) = 0;
    *(f32*)(arg0 + 0x70) = lbl_80600028;
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    *(s32*)(arg0 + 0x74) = 0;
    *(u8*)(arg0 + 0x7E) = 0;
    *(u8*)(arg0 + 0x7F) = 0;
    *(void**)(arg0 + 0x6C) = (void*)WaypointFollowTask_Callback;
}

// 0x801EAAEC
// Builds an effect record: chains four 4-byte color keys through WaypointRef_GetRecord / ZoneRefList_PickNext
// (each key's successor comes from the table record of the previous), then fills the scalar
// fields. Script function id `id` is kept only when its type is 0x66, else the default id.
void WaypointPathTask_Init(u8* e, s32 a1, s32 a2, u8* col, s32 a4, s32 a5, s32 a6, s32 a7, f32 f1, f32 f2,
                 s32 s8, s32 sC, u8* s10, s32 s14, s32 id, s32 s1C) {
    *(s32*)(e + 0x38) = 0;
    Key4 prev = { 0, 0, 0xFFFF };
    Key4 cur  = { col[0], col[1], *(u16*)(col + 2) };
    Key4 nxt  = { 0, 0, 0xFFFF };
    u8* rec = WaypointRef_GetRecord((u8*)&cur);
    if (rec == NULL) { cur.c = 0xFFFF; cur.a = 0; }
    for (u32 i = 0; i < 4; i++) {
        if (rec != NULL) {
            Key4 out;
            ZoneRefList_PickNext((u8*)&out, rec, (u8*)&prev, 0);
            nxt = out;
        }
        u8* e4 = e + i * 4;
        *(u16*)(e4 + 6) = cur.c;
        prev.c = cur.c;
        prev.b = cur.b;
        prev.a = cur.a;
        *(u8*)(e4 + 5) = cur.b;
        cur.b = nxt.b;
        cur.c = nxt.c;
        *(u8*)(e4 + 4) = cur.a;
        cur.a = nxt.a;
        Key4 look = { nxt.a, nxt.b, nxt.c };
        rec = WaypointRef_GetRecord((u8*)&look);
        if (rec == NULL) { cur.c = 0xFFFF; cur.a = 0; }
    }
    *(s32*)(e + 0x18) = a4;
    *(s32*)(e + 0x1C) = a5;
    *(f32*)(e + 0x14) = f1;
    *(s32*)(e + 0x20) = a6;
    *(f32*)(e + 0x0)  = f2;
    *(s32*)(e + 0x28) = a7;
    *(s32*)(e + 0x2C) = s8;
    *(s32*)(e + 0x30) = sC;
    *(u16*)(e + 0x46) = *(u16*)(s10 + 2);
    *(u8*)(e + 0x45) = *(u8*)(s10 + 1);
    *(u8*)(e + 0x44) = *(u8*)(s10 + 0);
    *(u16*)(e + 0x24) = 0xFFFF;
    *(s32*)(e + 0x4C) = s1C;
    *(u16*)(e + 0x34) = 0xFFFF;
    u32 type = (id == -1) ? 0 : gScriptFuncs[id].type;
    if (type != 0x66) id = lbl_805FB8E8;
    *(s32*)(e + 0x48) = id;
    *(s32*)(e + 0x3C) = a1;
    *(s32*)(e + 0x40) = a2;
    if (s14 != 0) *(u32*)(e + 0x38) |= 2;
}

// 0x801EACF4
// Anim/task callback by event type at +0x7F. Type 8: looks up a record by the 4-byte key at +4,
// runs PathFollower_SetupInterpTasks (sets flag 4 at +0x38 when it returns 0) and calls the script function of
// +0x48 with (record, +0x40, self); returns 2. Type 32: if flag 4 is set and the script function
// index at +0x4C is not -1, calls it with (arg1, self); returns 3. Otherwise returns 2.
s32 WaypointFollowTask_Callback(u8* arg0, u8* arg1, f32 t) {
    switch (*(u8*)(arg0 + 0x7F)) {
    case 8: {
        u16 key[2];
        key[0] = *(u16*)(arg0 + 4);
        key[1] = *(u16*)(arg0 + 6);
        u8* rec = WaypointRef_GetRecord((u8*)key);
        if (PathFollower_SetupInterpTasks(arg0, t) == 0) {
            *(u32*)(arg0 + 0x38) |= 4;
        }
        if (rec != NULL) {
            ScriptFunc* f = &gScriptFuncs[*(s32*)(arg0 + 0x48)];
            ((ScriptCbA)f->fn)(rec, *(s32*)(arg0 + 0x40), arg0);
        }
        return 2;
    }
    case 32: {
        if (*(u32*)(arg0 + 0x38) & 4) {
            s32 idx = *(s32*)(arg0 + 0x4C);
            if (idx != -1) {
                ScriptFunc* f = &gScriptFuncs[idx];
                ((ScriptCbB)f->fn)(arg1, arg0);
            }
            return 3;
        }
        return 2;
    }
    default:
        return 2;
    }
}

// 0x801EAE20
// Effect pool update: runs InterpVec3Task_ComputeRate on the entry of id (+0x24); the entry of id2 (+0x34) gets
// +0x40 = 1 / max(1/x, eps) where x is the first float of the first entry (0 when ~0). Stores dt at
// +0x14 and sets bit 2 of +0x38.
void WaypointPathTask_SetSpeed(u8* p, f32 dt) {
    u16 id = *(u16*)(p + 0x24);
    u8* pool = gTaskTable;
    u16 idTmp = id;
    u8* e1 = Task_IsValidId(pool, &idTmp) ? pool + ((id & 0xFF) << 7) : NULL;
    if (e1 != NULL) {
        InterpVec3Task_ComputeRate(e1, dt);
        u16 id2 = *(u16*)(p + 0x34);
        pool = gTaskTable;
        u16 id2Tmp = id2;
        u8* e2 = Task_IsValidId(pool, &id2Tmp) ? pool + ((id2 & 0xFF) << 7) : NULL;
        if (e2 != NULL) {
            f32 v = *(f32*)(e1 + 0x0);
            f32 r;
            if (v > lbl_80600030 && v < lbl_8060002C) {
                r = lbl_80600028;
            } else {
                r = lbl_80600034 / v;
            }
            if (r > lbl_80600030 && r < lbl_8060002C) r = lbl_8060002C;
            *(f32*)(e2 + 0x40) = lbl_80600034 / r;
        }
    }
    *(f32*)(p + 0x14) = dt;
    *(u32*)(p + 0x38) |= 2;
}

// Sets up the vector (and, if +0x2C is not -1, rotation) interpolation tasks of a waypoint-path
// follower: looks up the 4 spline points (keys at +4, +8, +0xC, ... of obj, the first/last point
// repeated at the ends), starts a position task with InterpVec3Task_Setup and a quaternion task with
// InterpQuatTask_Setup, giving both the elapsed time t, and stores the task handles at +0x24 and +0x34.
// Returns 0 if either start point is missing or both keys are equal, else 1.
// 0x801EAFA4
s32 PathFollower_SetupInterpTasks(u8* obj, f32 t) {
    u8 A[0x80];
    u8 B[0x80];
    u8* pts[4];
    u8* qpts[4];
    Quat q[4];
    u8 res[4];

    memset(A, 0, 0x64);
    *(s32*)(A + 0x64) = 0;
    *(s32*)(A + 0x68) = 0;
    *(void**)(A + 0x6C) = (void*)InterpolateVector3Task_Update_LERP;
    *(f32*)(A + 0x70) = 0.0f;
    *(u16*)(A + 0x78) = 0xFFFF;
    *(u16*)(A + 0x7A) = 0xFFFF;
    *(u16*)(A + 0x7C) = 0xFFFF;
    *(s32*)(A + 0x74) = 0;
    A[0x7E] = 0;
    A[0x7F] = 0;
    *(s32*)(A + 0x3C) = 0;

    u32 flag = (*(u32*)(obj + 0x38) >> 1) & 1;
    u8* cur = LookupKey(obj + 4);
    u8* next = LookupKey(obj + 8);
    if (cur == NULL || next == NULL) {
        return 0;
    }
    if (*(u16*)(obj + 0x46) == *(u16*)(obj + 6) && obj[0x45] == obj[5]) {
        return 0;
    }

    u8* keyp = obj + 4;
    for (u32 i = 0; i < 4; i++) {
        pts[i] = cur + 0x18;
        if (*(s32*)(obj + 0x2C) != -1) {
            Vec3 e;
            e.x = *(f32*)(cur + 0x24) * kTwoOverPi;
            e.y = *(f32*)(cur + 0x28) * kTwoOverPi;
            e.z = *(f32*)(cur + 0x2C) * kTwoOverPi;
            EulerToQuat(&q[i], &e);
            qpts[i] = (u8*)&q[i];
        }
        if (next != NULL) {
            cur = next;
            next = LookupKey(keyp + 4);
            keyp += 4;
        }
    }
    InterpVec3Task_Setup(A, pts, *(s32*)(obj + 0x18), lbl_805FB8EC, (s32)flag, 1, *(s32*)(obj + 0x20),
                *(f32*)(obj + 0x14), 0.0f);
    *(f32*)(A + 0x70) = t;
    TaskList_AddHead(res, *(u8**)(obj + 0x3C), obj, A);
    *(u16*)(obj + 0x24) = *(u16*)res;
    if (*(s32*)(obj + 0x2C) != -1) {
        memset(B, 0, 0x64);
        *(s32*)(B + 0x64) = 0;
        *(s32*)(B + 0x68) = 0;
        *(void**)(B + 0x6C) = (void*)InterpolateQuaternionTask_Update_SLERP;
        *(f32*)(B + 0x70) = 0.0f;
        *(u16*)(B + 0x78) = 0xFFFF;
        *(u16*)(B + 0x7A) = 0xFFFF;
        *(u16*)(B + 0x7C) = 0xFFFF;
        *(s32*)(B + 0x74) = 0;
        B[0x7E] = 0;
        B[0x7F] = 0;
        // First float of the position task (duration set by InterpVec3Task_Setup) decides the speed scale.
        f32 dur = *(f32*)A;
        f32 scale;
        if (dur > -0.0001f && dur < 0.0001f) {
            scale = 0.0f;
        } else {
            scale = 1.0f / dur;
        }
        InterpQuatTask_Setup(B, qpts, *(s32*)(obj + 0x28), *(s32*)(obj + 0x2C), *(s32*)(obj + 0x30), scale, 0.0f);
        *(f32*)(B + 0x70) = t;
        TaskList_AddHead(res, *(u8**)(obj + 0x3C), *(u8**)(obj + 0x40), B);
        *(u16*)(obj + 0x34) = *(u16*)res;
    }
    return 1;
}

// 0x801ED314
// Sets the flag bits of a waypoint-params byte: bit 7 (0x80) means "already set", otherwise
// mode 1 sets bit 7 and any other mode ORs in its low 4 bits.
// The reference word is read and written as a whole so the code does not depend on byte order.
void WaypointParamsInit(void* params, int a) {
    u8* p = (u8*)params;
    u8 v = NodeRefByte0(NodeRefWord(p));
    if (v & 0x80) return;
    if (a == 1) {
        NodeRefSetByte0(p, (u8)(v | 0x80));
    } else {
        NodeRefSetByte0(p, (u8)(v | (a & 0xF)));
    }
}

// 0x801F2B40
void ZoneSlotInit(void* arg0) {
    u8* p = (u8*)arg0;
    u8* owner = *(u8**)p;

    if (owner == NULL || !(*(u32*)(owner + 0x4) & 1)) {
        *(s32*)(p + 0x4) = 0;
        *(s32*)(p + 0x8) = -2;
        *(s32*)(p + 0x10) = -2;
        *(s32*)(p + 0x28) = 0;
        *(s32*)(p + 0x2C) = 0;
        *(f32*)(p + 0x14) = 0.0f;
        *(u16*)(p + 0x18) = 0;
        *(s32*)(p + 0x1C) = 0;
        *(void**)(p + 0x20) = IdPoolNext(gSirLoader);
        *(s32*)(p + 0x24) = -1;
    }
    *(s32*)(p + 0xC) = 0x10;
}
}

extern "C" {
extern f32 lbl_805FCB80;                                          // 0.0f

extern f32 lbl_805FCBA0;                         // 0x805FCBA0 (float constant, 1.0)

extern f32 lbl_805FCBA4;                         // 0x805FCBA4 (float constant, 2.0)

extern f32 lbl_805FCB98;            // 0.5f

extern f32 lbl_805FCB9C;            // 0.01f
}

extern u8  gDefaultNodeRef[];

extern "C" void SgLight_Destroy(void*);

extern "C" {
// 0x8002BFDC
// Zeroes the fields at +4..+0x30 (two Vec3 and five more floats); returns the object.
u8* PathSegment_Init(u8* p) {
    f32 z = lbl_805FCB80;
    *(f32*)(p + 0x4)  = z;
    *(f32*)(p + 0x8)  = z;
    *(f32*)(p + 0xC)  = z;
    *(f32*)(p + 0x10) = z;
    *(f32*)(p + 0x14) = z;
    *(f32*)(p + 0x18) = z;
    *(f32*)(p + 0x1C) = z;
    *(f32*)(p + 0x20) = z;
    *(f32*)(p + 0x24) = z;
    *(f32*)(p + 0x28) = z;
    *(f32*)(p + 0x2C) = z;
    *(f32*)(p + 0x30) = z;
    return p;
}

// 0x8002C040
// Deleting destructor: frees the object when del > 0.
u8* PathSegment_Delete(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}

// 0x8002C080
// Builds a segment record: copies the start point (arg1) and end point (arg2) into arg0, then the
// direction vector between them, its length (0 when the squared length is not above the
// constant) and the start point again as a copy at +0x1C..+0x24.
void PathSegment_SetLine(u8* arg0, u8* arg1, u8* arg2) {
    f32 k = lbl_805FCB80;
    *(f32*)(arg0 + 0x4) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0xC) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0x10) = *(f32*)(arg2 + 0x0);
    f32 dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x14) = *(f32*)(arg2 + 0x4);
    f32 dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x18) = *(f32*)(arg2 + 0x8);
    f32 dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 len = k;
    if (len2 > k) len = sqrtf(len2);  // asm: frsqrte + two Newton steps, i.e. sqrt
    *(f32*)(arg0 + 0x28) = len;
    *(f32*)(arg0 + 0x2C) = k;
    *(f32*)(arg0 + 0x1C) = *(f32*)(arg0 + 0x4);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x8);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0xC);
}

// 0x8002C15C
// Builds a quadratic Bezier path through the midpoints of a, b and c (control point b) into the
// record at arg0: stores the segment midpoints (+0x4, +0x10), the control point (+0x34), the
// start (+0x1C) and then sums the polyline length in 0.01 steps into +0x28; +0x0 is the
// running parameter (reset to 0 at the end).
void PathSegment_SetBezier(u8* arg0, u8* arg1, u8* arg2, u8* arg3) {
    f32 half = lbl_805FCB98;
    f32 sx = *(f32*)(arg1 + 0x0) + *(f32*)(arg2 + 0x0);
    f32 sy = *(f32*)(arg1 + 0x4) + *(f32*)(arg2 + 0x4);
    f32 sz = *(f32*)(arg1 + 0x8) + *(f32*)(arg2 + 0x8);
    f32 m1x = sx * half;
    f32 m1y = sy * half;
    f32 m1z = sz * half;
    *(f32*)(arg0 + 0x4) = m1x;
    *(f32*)(arg0 + 0x8) = m1y;
    *(f32*)(arg0 + 0xC) = m1z;
    f32 tx = *(f32*)(arg2 + 0x0) + *(f32*)(arg3 + 0x0);
    f32 ty = *(f32*)(arg2 + 0x4) + *(f32*)(arg3 + 0x4);
    f32 tz = *(f32*)(arg2 + 0x8) + *(f32*)(arg3 + 0x8);
    *(f32*)(arg0 + 0x10) = tx * half;
    *(f32*)(arg0 + 0x14) = ty * half;
    *(f32*)(arg0 + 0x18) = tz * half;
    *(f32*)(arg0 + 0x34) = *(f32*)(arg2 + 0x0);
    *(f32*)(arg0 + 0x38) = *(f32*)(arg2 + 0x4);
    *(f32*)(arg0 + 0x0) = lbl_805FCB80;
    *(f32*)(arg0 + 0x3C) = *(f32*)(arg2 + 0x8);
    *(f32*)(arg0 + 0x2C) = lbl_805FCB80;
    *(f32*)(arg0 + 0x1C) = m1x;
    *(f32*)(arg0 + 0x20) = m1y;
    *(f32*)(arg0 + 0x24) = m1z;
    f32 px = m1x;
    f32 py = m1y;
    f32 pz = m1z;
    *(f32*)(arg0 + 0x28) = lbl_805FCB80;
    *(f32*)(arg0 + 0x0) = lbl_805FCB9C;
    while (*(f32*)(arg0 + 0x0) <= lbl_805FCBA0) {
        f32 t = *(f32*)(arg0 + 0x0);
        f32 z = *(f32*)(arg0 + 0x24);
        f32 u = lbl_805FCBA0 - t;
        f32 tt = t * t;
        f32 uu = u * u;
        f32 tu2 = (lbl_805FCBA4 * t) * u;
        f32 dz = z - pz;
        f32 x = tt * *(f32*)(arg0 + 0x10) + (uu * *(f32*)(arg0 + 0x4) + tu2 * *(f32*)(arg0 + 0x34));
        f32 y = tt * *(f32*)(arg0 + 0x14) + (uu * *(f32*)(arg0 + 0x8) + tu2 * *(f32*)(arg0 + 0x38));
        f32 dx = x - px;
        f32 dy = y - py;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = (len2 <= lbl_805FCB80) ? lbl_805FCB80 : sqrtf(len2);
        px = x;
        py = y;
        pz = z;
        *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x28) + len;
        *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) + lbl_805FCB9C;
    }
    *(f32*)(arg0 + 0x0) = lbl_805FCB80;
}
}

// 0x8002C428
extern "C" void fn_8002C428(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x4);
    f32 v1 = *(f32*)(src + 0x8);
    f32 v2 = *(f32*)(src + 0xC);
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

extern "C" {
// 0x8002C444
// Advances the timed value at rec: elapsed (+0x2C) += dt. While elapsed <= duration (+0x28, and
// duration > 0) the current vector (+0x1C..+0x24) lerps from +0x4..+0xC to +0x10..+0x18; otherwise
// it snaps to the target. The result is copied to out.
void PathSegment_StepLine(u8* out, u8* rec, f32 dt) {
    f32 elapsed = *(f32*)(rec + 0x2C) + dt;
    *(f32*)(rec + 0x2C) = elapsed;
    f32 duration = *(f32*)(rec + 0x28);
    if (duration > lbl_805FCB80 && elapsed <= duration) {
        f32 t = elapsed / duration;
        f32 w = (f32)(1.0 - (f64)t);
        *(f32*)(rec + 0x1C) = *(f32*)(rec + 0x4) * w + *(f32*)(rec + 0x10) * t;
        *(f32*)(rec + 0x20) = *(f32*)(rec + 0x8) * w + *(f32*)(rec + 0x14) * t;
        *(f32*)(rec + 0x24) = *(f32*)(rec + 0xC) * w + *(f32*)(rec + 0x18) * t;
    } else {
        *(f32*)(rec + 0x1C) = *(f32*)(rec + 0x10);
        *(f32*)(rec + 0x20) = *(f32*)(rec + 0x14);
        *(f32*)(rec + 0x24) = *(f32*)(rec + 0x18);
    }
    *(f32*)(out + 0x0) = *(f32*)(rec + 0x1C);
    *(f32*)(out + 0x4) = *(f32*)(rec + 0x20);
    *(f32*)(out + 0x8) = *(f32*)(rec + 0x24);
}

// 0x8002C540
// Advances the parameter at +0x2C of arg1 by farg0, clamps the ratio t = +0x2C / +0x28 to
// [0, 1] (stored at +0), and evaluates the quadratic Bezier of the control points at +0x4..+0x14
// and +0x34..+0x38 into +0x1C/+0x20 and arg0 (x, y, z).
void PathSegment_StepBezier(u8* arg0, u8* arg1, f32 farg0) {
    f32 acc = *(f32*)(arg1 + 0x2C) + farg0;
    f32 maxT;
    f32 t, t2, u, uu, tu2, x, y;

    *(f32*)(arg1 + 0x2C) = acc;
    maxT = *(f32*)(arg1 + 0x28);
    if (acc > maxT) {
        *(f32*)(arg1 + 0x0) = lbl_805FCBA0;
    } else {
        *(f32*)(arg1 + 0x0) = acc / maxT;
    }
    t = *(f32*)(arg1 + 0x0);
    t2 = t * t;
    u = lbl_805FCBA0 - t;
    uu = u * u;
    tu2 = (lbl_805FCBA4 * t) * u;
    x = (t2 * *(f32*)(arg1 + 0x10)) + ((uu * *(f32*)(arg1 + 0x4)) + (tu2 * *(f32*)(arg1 + 0x34)));
    y = (t2 * *(f32*)(arg1 + 0x14)) + ((uu * *(f32*)(arg1 + 0x8)) + (tu2 * *(f32*)(arg1 + 0x38)));
    *(f32*)(arg1 + 0x1C) = x;
    *(f32*)(arg1 + 0x20) = y;
    *(f32*)(arg0 + 0x0) = x;
    *(f32*)(arg0 + 0x4) = *(f32*)(arg1 + 0x20);
    *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x24);
}
}

// 0x8002C614
extern "C" u8* PathSegment_GetPoint(u8* a3) {
    return a3 + 0x1C;
}

// 0x80063520
extern "C" void LightDestroy(u8* a3) {
    if (a3 == 0) return;
    SgLight_Destroy(a3);
}

// 0x801C7244
extern "C" u8* fn_801C7244(void) {
    gDefaultNodeRef[0] = 0;
    gDefaultNodeRef[1] = 0;
    *(u16*)(gDefaultNodeRef + 2) = 0xFFFF;
    return gDefaultNodeRef;
}

// Set and get of word a4 (below 0x20) of a table that starts at +4.
// 0x801DFF3C
extern "C" u8* fn_801DFF3C(u8* a3, u32 a4, s32 a5) {
    if (a4 >= 0x20) return a3;
    u8* p = a3 + a4 * 4;
    *(s32*)(p + 4) = a5;
    return p;
}

// 0x801DFF54
extern "C" s32 LevelVars_GetInt(u8* a3, u32 a4) {
    if (a4 >= 0x20) return 0;
    return *(s32*)(a3 + a4 * 4 + 4);
}

extern "C" {
extern f32 lbl_805FEF68;                // 0x805FEF68 (1.0f)

extern f32 lbl_805FEF6C;                // 0x805FEF6C (0.0f)

extern f32 lbl_805FEF70;                // 0x805FEF70 (+0.0001f)

extern f32 lbl_805FEF74;                // 0x805FEF74 (-0.0001f)

void   fn_80132BC0(u8* self);                                       // 0x80132BC0

extern u8 lbl_803EA0C0[];  // 0x803EA0C0 (vec3 global)

void TriTree_SegmentQuery(u8* shape, f32* a, f32* b, void* cb, u8* q);       // 0x8016BB04

void TriTree_SegmentQueryTwoSided(u8* shape, f32* a, f32* b, void* cb, u8* q);       // 0x8016C2AC

extern f32 lbl_805FEF78;            // 0x805FEF78 (1.1f, initial hit fraction)

extern f32 lbl_805FEF7C;            // 0x805FEF7C (200.0f, ray length)
}

extern "C" void fn_8000C314(u8*);

extern s32 gNetDispatchHeld;

// Is slot a valid zone-slot index (0 .. total of the 13 global-settings counters)?
static BOOL SlotInRange(s32 slot) {
    BOOL ok = FALSE;
    if (slot >= 0) {
        s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
        s32 b = *(s32*)(GetGlobalSettings() + 0x34);
        s32 c = *(s32*)(GetGlobalSettings() + 0x50);
        s32 d = *(s32*)(GetGlobalSettings() + 0x54);
        s32 e = *(s32*)(GetGlobalSettings() + 0x58);
        s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
        s32 g = *(s32*)(GetGlobalSettings() + 0x60);
        s32 h = *(s32*)(GetGlobalSettings() + 0x64);
        s32 i = *(s32*)(GetGlobalSettings() + 0x38);
        s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
        s32 k = *(s32*)(GetGlobalSettings() + 0x40);
        s32 l = *(s32*)(GetGlobalSettings() + 0x44);
        s32 m = *(s32*)(GetGlobalSettings() + 0x48);
        if (slot < m + (l + (k + (j + (i + (h + (g + (f + (e + (d + (c + (b + a))))))))))))
            ok = TRUE;
    }
    return ok;
}

// 0x800D56F8
extern "C" s32 PathGetNodeId(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)n;
}

// 0x800D581C
extern "C" s32 PathGetNodeText(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0xA0);
}

// 0x800D5924
extern "C" s32 PathIsAtJunction(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 1;
    return n[0x9C];
}

// 0x800D5944
extern "C" s32 PathGetNodeType(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 1;
    return *(s32*)(n + 0x40);
}

// 0x800D5964
extern "C" s32 PathIsInConversation(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0x98);
}

// 0x800D5984
extern "C" s32 PathGetChallengeId(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0x94);
}

// 0x800D83B8
extern "C" void fn_800D83B8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x28) = a4;
    fn_8000C314(gScriptCtx);
}

// 0x800D8854
extern "C" void WorldSetFocus(u8* a3, s32 a4) { *(s32*)(a3 + 0x34) = a4; }

extern "C" {
// 0x80138250
// Slot start: if slot is a valid index into the world's 0x30-byte slot table (size is the sum of
// the settings counts) and its state (+4) is 0, sets it to 5 and refreshes. Returns 1 if changed.
s32 ZoneSlot_Acquire(u8* arg0, s32 arg1) {
    s32 valid = 0;
    if (arg1 >= 0) {
        s32 sum = *(s32*)(GetGlobalSettings() + 0x4C);
        sum = *(s32*)(GetGlobalSettings() + 0x34) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x50) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x54) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x58) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x5C) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x60) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x64) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x38) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x3C) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x40) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x44) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x48) + sum;
        if (arg1 < sum) valid = 1;
    }
    u8* slot = valid ? *(u8**)(arg0 + 0xB0) + arg1 * 0x30 : NULL;
    if (slot != NULL && *(s32*)(slot + 0x4) == 0) {
        *(s32*)(slot + 0x4) = 5;
        fn_80132BC0(arg0);
        return 1;
    }
    return 0;
}

// 0x80138380
// Inverse of ZoneSlot_Acquire: if the slot's state (+4) is 5, resets it to 0 and refreshes. Returns 1 if changed.
s32 ZoneSlot_Release(u8* arg0, s32 arg1) {
    s32 valid = 0;
    if (arg1 >= 0) {
        s32 sum = *(s32*)(GetGlobalSettings() + 0x4C);
        sum = *(s32*)(GetGlobalSettings() + 0x34) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x50) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x54) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x58) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x5C) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x60) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x64) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x38) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x3C) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x40) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x44) + sum;
        sum = *(s32*)(GetGlobalSettings() + 0x48) + sum;
        if (arg1 < sum) valid = 1;
    }
    u8* slot = valid ? *(u8**)(arg0 + 0xB0) + arg1 * 0x30 : NULL;
    if (slot != NULL && *(s32*)(slot + 0x4) == 5) {
        *(s32*)(slot + 0x4) = 0;
        fn_80132BC0(arg0);
        return 1;
    }
    return 0;
}

// 0x80138964
// Returns the zone assigned to a slot (word at +8 of the 0x30-byte slot record), or -2 when the
// slot index is out of range.
s32 ZoneSlot_GetZone(u8* world, s32 slot) {
    if (SlotInRange(slot)) {
        return *(s32*)(*(u8**)(world + 0xB0) + slot * 0x30 + 0x8);
    }
    return -2;
}

// 0x80138A68
// Resets the global vec3 to (0, 1, 0).
void fn_80138A68(void) {
    *(f32*)(lbl_803EA0C0 + 0x0) = 0.0f;
    *(f32*)(lbl_803EA0C0 + 0x4) = 1.0f;
    *(f32*)(lbl_803EA0C0 + 0x8) = 0.0f;
}

// 0x80138A88
// Advances a path segment: when the interpolation factor is outside [a+0x18, 1], and the mask check passes,
// normalises the direction vector (falling back to +Z if it is ~zero) and recomputes the position at the
// segment's t. Always returns 1.
s32 PathSegment_Advance(u8* a, u8* b) {
    f32 t = *(f32*)(b + 0x18);
    if (t > lbl_805FEF68 || !(*(f32*)(a + 0x18) >= t)) {
        u32 bits = **(u32**)(a + 0x1C);
        u32 mask = (bits >> 16) & 0xF;
        *(u32*)(b + 0x48) = bits;
        if (!(!(*(u32*)(b + 0x50) & ~mask) && (*(u32*)(b + 0x54) & mask))) {
            return 1;
        }
        f32* v = *(f32**)(a + 0x20);
        f32 dx = v[0] - lbl_805FEF6C;
        f32 dy = v[1] - lbl_805FEF6C;
        f32 dz = v[2] - lbl_805FEF6C;
        if (dx <= lbl_805FEF70 && dx >= lbl_805FEF74 && dy <= lbl_805FEF70 && dy >= lbl_805FEF74 &&
            dz <= lbl_805FEF70 && dz >= lbl_805FEF74) {
            v[0] = lbl_805FEF6C;
            v[1] = lbl_805FEF6C;
            v[2] = lbl_805FEF68;
        }
        f32* v2 = *(f32**)(a + 0x20);
        *(f32*)(b + 0xC) = v2[0];
        *(f32*)(b + 0x10) = v2[1];
        *(f32*)(b + 0x14) = v2[2];
        f32 x0 = *(f32*)(a + 0x0);
        f32 y0 = *(f32*)(a + 0x4);
        f32 z0 = *(f32*)(a + 0x8);
        f32 ex = *(f32*)(a + 0xC) - x0;
        f32 ey = *(f32*)(a + 0x10) - y0;
        f32 ez = *(f32*)(a + 0x14) - z0;
        f32 s = *(f32*)(a + 0x18);
        *(f32*)(b + 0x0) = x0 + ex * s;
        *(f32*)(b + 0x4) = y0 + ey * s;
        *(f32*)(b + 0x8) = z0 + ez * s;
        *(f32*)(b + 0x18) = *(f32*)(a + 0x18);
    }
    return 1;
}

// 0x80138FB8
// Copies the source point at arg0+0x20 into arg1 (nudging a near-zero vector to z = 1), then
// computes arg1 = arg0 + t * (arg0.end - arg0.start) and copies the t value; always returns 1.
s32 PathSegment_PointAt(u8* arg0, u8* arg1) {
    if (*(f32*)(arg0 + 0x18) < *(f32*)(arg1 + 0x18)) {
        u8* v = *(u8**)(arg0 + 0x20);
        f32 dx;
        f32 dy;
        f32 dz;
        f32 t;

        if (*(f32*)(v + 0x0) <= 0.0001f && *(f32*)(v + 0x0) >= -0.0001f &&
            *(f32*)(v + 0x4) <= 0.0001f && *(f32*)(v + 0x4) >= -0.0001f &&
            *(f32*)(v + 0x8) <= 0.0001f && *(f32*)(v + 0x8) >= -0.0001f) {
            *(f32*)(v + 0x8) = 1.0f;
        }
        v = *(u8**)(arg0 + 0x20);
        *(f32*)(arg1 + 0xC) = *(f32*)(v + 0x0);
        *(f32*)(arg1 + 0x10) = *(f32*)(v + 0x4);
        *(f32*)(arg1 + 0x14) = *(f32*)(v + 0x8);

        dx = *(f32*)(arg0 + 0xC) - *(f32*)(arg0 + 0x0);
        dy = *(f32*)(arg0 + 0x10) - *(f32*)(arg0 + 0x4);
        t = *(f32*)(arg0 + 0x18);
        dz = *(f32*)(arg0 + 0x14) - *(f32*)(arg0 + 0x8);
        *(f32*)(arg1 + 0x0) = *(f32*)(arg0 + 0x0) + (dx * t);
        *(f32*)(arg1 + 0x4) = *(f32*)(arg0 + 0x4) + (dy * t);
        *(f32*)(arg1 + 0x8) = *(f32*)(arg0 + 0x8) + (dz * t);
        *(f32*)(arg1 + 0x18) = *(f32*)(arg0 + 0x18);

        if (arg1 != NULL) {
            u8* a = *(u8**)(arg1 + 0x4C);
            if (a != NULL) {
                u8* c = *(u8**)(*(u8**)(a + 0x4C) + 0x1C);
                if (*(s32*)(c + 0xC) > 0) {
                    *(s32*)(arg1 + 0x48) = *(s32*)*(u8**)(arg0 + 0x1C);
                }
            }
        }
    }
    return 1;
}

// 0x80139140
// Sweeps a 200-unit ray (start arg1, direction arg2) against the shape of every live world object
// whose slot is inside the settings object-count range and whose record state is 6. Keeps the
// nearest hit (fraction below 1.1) in arg3 and returns 1 when something was hit. arg0 and arg4
// are not used by the asm; arg5 selects the second shape query.
s32 WorldSweepGroundRay(void* arg0, f32* arg1, f32* arg2, u8* arg3, s32 arg4, s32 arg5) {
    u8 hit[0x50];
    s32 found = 0;
    f32 z = lbl_805FEF6C;
    f32 dx = arg2[0];

    *(f32*)(hit + 0x0) = z;
    *(f32*)(hit + 0x4) = z;
    *(f32*)(hit + 0x8) = z;
    *(f32*)(hit + 0xC) = z;
    *(f32*)(hit + 0x10) = z;
    *(f32*)(hit + 0x14) = z;
    *(f32*)(hit + 0x18) = lbl_805FEF78;

    // Zero-length direction: nothing to sweep.
    s32 zero = 0;
    if (dx <= lbl_805FEF70 && dx >= lbl_805FEF74 &&
        arg2[1] <= lbl_805FEF70 && arg2[1] >= lbl_805FEF74 &&
        arg2[2] <= lbl_805FEF70 && arg2[2] >= lbl_805FEF74) {
        zero = 1;
    }
    if (zero != 0) {
        return 0;
    }

    for (s32 i = 0; i < sZoneBudget; i++) {
        if (*(s32*)(*(u8**)(gWorldState + 0xD4) + i * 4) == 0) continue;
        s32 inRange = 0;
        if (i >= 0) {
            s32 sum = *(s32*)(GetGlobalSettings() + 0x4C);
            sum = *(s32*)(GetGlobalSettings() + 0x34) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x50) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x54) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x58) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x5C) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x60) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x64) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x38) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x3C) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x40) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x44) + sum;
            sum = *(s32*)(GetGlobalSettings() + 0x48) + sum;
            if (i < sum) inRange = 1;
        }
        s32 isSix = 0;
        if (inRange != 0) {
            isSix = *(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 0x4) == 6;
        }
        if (isSix == 0) continue;

        u8* obj = *(u8**)(*(u8**)(gWorldState + 0xD4) + i * 4);
        u8* shape = *(u8**)(*(u8**)(obj + 0x4C) + 0x1C);
        if (shape == NULL) continue;

        f32 ex = arg2[0] * lbl_805FEF7C;
        f32 ey = arg2[1] * lbl_805FEF7C;
        f32 ez = arg2[2] * lbl_805FEF7C;
        f32 end[3];
        end[0] = arg1[0] + ex;
        end[1] = arg1[1] + ey;
        end[2] = arg1[2] + ez;
        if (arg5 != 0) {
            TriTree_SegmentQueryTwoSided(shape, arg1, end, (void*)PathSegment_PointAt, hit);
        } else {
            TriTree_SegmentQuery(shape, arg1, end, (void*)PathSegment_PointAt, hit);
        }
        f32 frac = *(f32*)(hit + 0x18);
        if (frac < lbl_805FEF78) {
            found = 1;
            if (arg3 != NULL) {
                *(f32*)(arg3 + 0x0) = *(f32*)(hit + 0x0);
                *(f32*)(arg3 + 0x4) = *(f32*)(hit + 0x4);
                *(f32*)(arg3 + 0x8) = *(f32*)(hit + 0x8);
                *(f32*)(arg3 + 0xC) = *(f32*)(hit + 0xC);
                *(f32*)(arg3 + 0x10) = *(f32*)(hit + 0x10);
                *(f32*)(arg3 + 0x14) = *(f32*)(hit + 0x14);
                *(f32*)(arg3 + 0x18) = *(f32*)(hit + 0x18);
                *(f32*)(arg3 + 0x18) = lbl_805FEF7C * *(f32*)(hit + 0x18);  // fraction -> distance
                *(s32*)(arg3 + 0x48) = *(s32*)(hit + 0x48);
            }
        }
    }
    return found;
}
}

// 0x801F5534
extern "C" void WorldIdleTick(void) { gNetDispatchHeld = 0; }

#include "game/fp_convert.h"

struct WorldParams {
    s32   dynamicSlots;   // 0x00
    s32   staticSlots;    // 0x04
    void** out;           // 0x08: receives the world data
};

extern "C++" u8* sWorldParams;   // 0x805FB944 (defined in world_alloc.cpp)

extern "C++" u8* gGlobalSettings;     // 0x805FB7A4 (pointer to the settings block)

extern "C++" u8  gLevelSingleBank;    // 0x805FB7E0 (level flag: one bank of zone memory)

extern "C++" f32 lbl_805FE668;    // 0x805FE668 (float constant used as zero)

extern "C++" u8* World_ClearZoneSlot(u8* world, u8* zone);                // 0x801330E4 (defined with C++ linkage)

extern "C" {
void World_FinishZoneLoad(u8* world, s32 slot);                          // 0x8013786C

void fn_801360BC(u8* world, s32 slot, s32 arg);                 // 0x801360BC

s32 fn_801E5E90(u8* pool, void* idp);                           // 0x801E5E90

extern u8 gZoneMemory[];            // 0x803C7390 (+0x74 ranges, +0xA4 loaded flags, +0xBC valid flags)

extern u8 gGameRunning;              // 0x805FB211

extern void* gLab;                // 0x805FBBC8

void  WorldReset(u8* w, s32 arg);                                // 0x80128500

void  fn_80132F04(u8* a);                                          // 0x80132F04

extern u8  gWorldDrawEnabled;     // 0x805FB2F3

extern s8  lbl_805FB210;     // 0x805FB210
}

extern u8  gZoneLists[];       // 0x803E9FD4 (8 lists of { data, count, owned }, 0x18 apart)

typedef void (*FnV1)(void* self);

extern "C" {
s32   WaypointRef_IsValid(u8* key);
}

extern "C++" u32* gZoneBase;          // 0x803C7434 (world_alloc.cpp)

extern "C++" void* UIScreen_FixupAllNodes(void* obj);   // 0x80199024 (small_8019.cpp)

extern "C" {
void* SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);              // 0x801E6138

void  Zone_TeardownObjects(u8* self, u8* zones);                                                     // 0x8012FD0C

void  fn_8012FF5C(u8* self, void* obj);                                                     // 0x8012FF5C

void  TaskList_Release(void* p);                                                                 // 0x801E7E28

extern f32 lbl_805FB924;              // 0x805FB924

extern f32 lbl_805F900C;              // 0x805F900C
}

extern "C++" u8* fn_80135380(u8* p, s32 del);

extern "C++" u8* fn_80135340(u8* p, s32 del);

extern "C++" u8* fn_80135300(u8* p, s32 del);

extern "C" {
extern u8  lbl_803EA0B4[];                       // 0x803EA0B4 (three floats)

extern f32 lbl_805FEF18;                         // 0x805FEF18 (float constant)

extern f32 lbl_805FEF40;                         // 0x805FEF40 (float constant)

extern u8 gPathCameraVtable[];                                  // vtable (address only)
}

extern "C++" f32 lbl_805FEC18;             // float constant (distance threshold)

extern "C" {
extern f32 lbl_805FE66C;

extern f32 lbl_805FE680;

extern f32 lbl_805FE684;

extern f32 lbl_805FE688;
}

extern "C" void fn_801DFEA8(u8*, s32, s32);

extern "C" s32 LevelVars_GetBit(u8*, u32);

extern "C" void fn_801DFF74(u8*, u32, f32);

extern "C" f32 LevelVars_GetFloat(u8*, u32);

extern "C" void LevelVars_AddToInt(u8*, s32, s32);

extern "C" void LevelVars_AddToFloat(u8*, u32, f32);

extern "C" {
u8* WorldFindZoneEntry(u8* arg0, u32 arg1);  // 0x800D8724

u32 Zone_GetMemoryBudget(s32 id);  // 0x801D3A84

// Total number of zone slots: sum of the slot counts in the global settings.
static s32 ZoneSlotTotal(void) {
    s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
    s32 b = *(s32*)(GetGlobalSettings() + 0x34);
    s32 c = *(s32*)(GetGlobalSettings() + 0x50);
    s32 sum = b + a;
    s32 d = *(s32*)(GetGlobalSettings() + 0x54);
    sum = c + sum;
    s32 e = *(s32*)(GetGlobalSettings() + 0x58);
    sum = d + sum;
    s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
    sum = e + sum;
    s32 g = *(s32*)(GetGlobalSettings() + 0x60);
    sum = f + sum;
    s32 h = *(s32*)(GetGlobalSettings() + 0x64);
    sum = g + sum;
    s32 i = *(s32*)(GetGlobalSettings() + 0x38);
    sum = h + sum;
    s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
    sum = i + sum;
    s32 k = *(s32*)(GetGlobalSettings() + 0x40);
    sum = j + sum;
    s32 l = *(s32*)(GetGlobalSettings() + 0x44);
    sum = k + sum;
    s32 m = *(s32*)(GetGlobalSettings() + 0x48);
    return m + (l + sum);
}

// Total number of zone resources (settings counts + 1).
static s32 ZoneResourceTotal(void) {
    s32 sum = *(s32*)(GetGlobalSettings() + 0x80);
    sum = *(s32*)(GetGlobalSettings() + 0x68) + sum;
    sum = sum + *(s32*)(GetGlobalSettings() + 0x84);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x88);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x8C);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x90);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x94);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x98);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x6C);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x70);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x74);
    sum = sum + *(s32*)(GetGlobalSettings() + 0x78);
    return sum + *(s32*)(GetGlobalSettings() + 0x7C) + 1;
}

// Number of slots in the global settings table: the sum of the counts at +0x68..+0x98 and the
// counts at +0x6C..+0x7C (as the original re-reads the settings per term), plus one.
static s32 SlotCountPlusOne(void) {
    s32 n = *(s32*)(GetGlobalSettings() + 0x80);
    n = *(s32*)(GetGlobalSettings() + 0x68) + n;
    n += *(s32*)(GetGlobalSettings() + 0x84);
    n += *(s32*)(GetGlobalSettings() + 0x88);
    n += *(s32*)(GetGlobalSettings() + 0x8C);
    n += *(s32*)(GetGlobalSettings() + 0x90);
    n += *(s32*)(GetGlobalSettings() + 0x94);
    n += *(s32*)(GetGlobalSettings() + 0x98);
    n += *(s32*)(GetGlobalSettings() + 0x6C);
    n += *(s32*)(GetGlobalSettings() + 0x70);
    n += *(s32*)(GetGlobalSettings() + 0x74);
    n += *(s32*)(GetGlobalSettings() + 0x78);
    n += *(s32*)(GetGlobalSettings() + 0x7C);
    return n + 1;
}
}

// Frees a { data, count, owned } block if it owns its memory (owned 1 or 2), then clears it.
static void FreeBlock(u8* b) {
    void* p = *(void**)b;
    if (p != NULL) {
        s32 owned = *(s32*)(b + 8);
        if (owned == 2) BufferFree(p);
        else if (owned == 1) BufferFree(p);
    }
    *(void**)b = NULL;
    *(s32*)(b + 4) = 0;
    *(s32*)(b + 8) = 0;
}

// Sum of the per-category slot counts in the global settings (valid slot index < this).
static s32 SlotLimit() {
    s32 s = *(s32*)(GetGlobalSettings() + 0x4C);
    s += *(s32*)(GetGlobalSettings() + 0x34);
    s += *(s32*)(GetGlobalSettings() + 0x50);
    s += *(s32*)(GetGlobalSettings() + 0x54);
    s += *(s32*)(GetGlobalSettings() + 0x58);
    s += *(s32*)(GetGlobalSettings() + 0x5C);
    s += *(s32*)(GetGlobalSettings() + 0x60);
    s += *(s32*)(GetGlobalSettings() + 0x64);
    s += *(s32*)(GetGlobalSettings() + 0x38);
    s += *(s32*)(GetGlobalSettings() + 0x3C);
    s += *(s32*)(GetGlobalSettings() + 0x40);
    s += *(s32*)(GetGlobalSettings() + 0x44);
    s += *(s32*)(GetGlobalSettings() + 0x48);
    return s;
}

// Sum of the per-category zone counts in the global settings (valid zone id <= this).
static s32 ZoneLimit() {
    s32 s = *(s32*)(GetGlobalSettings() + 0x80);
    s += *(s32*)(GetGlobalSettings() + 0x68);
    s += *(s32*)(GetGlobalSettings() + 0x84);
    s += *(s32*)(GetGlobalSettings() + 0x88);
    s += *(s32*)(GetGlobalSettings() + 0x8C);
    s += *(s32*)(GetGlobalSettings() + 0x90);
    s += *(s32*)(GetGlobalSettings() + 0x94);
    s += *(s32*)(GetGlobalSettings() + 0x98);
    s += *(s32*)(GetGlobalSettings() + 0x6C);
    s += *(s32*)(GetGlobalSettings() + 0x70);
    s += *(s32*)(GetGlobalSettings() + 0x74);
    s += *(s32*)(GetGlobalSettings() + 0x78);
    s += *(s32*)(GetGlobalSettings() + 0x7C);
    return s;
}

// Sum of the "parts" zone category counts (0x68, 0x7C, 0x6C..0x78) used for the shared_parts range.
static s32 PartsZoneEnd() {
    s32 s = *(s32*)(GetGlobalSettings() + 0x68);
    s += *(s32*)(GetGlobalSettings() + 0x7C);
    s += *(s32*)(GetGlobalSettings() + 0x6C);
    s += *(s32*)(GetGlobalSettings() + 0x70);
    s += *(s32*)(GetGlobalSettings() + 0x74);
    s += *(s32*)(GetGlobalSettings() + 0x78);
    return s;
}

// Slot record (0x30 bytes) in the world's slot table, or NULL when the index is out of range.
static u8* ZoneSlot(u8* world, s32 index) {
    if (index >= 0 && index < SlotLimit()) {
        return *(u8**)(world + 0xB0) + index * 0x30;
    }
    return NULL;
}

extern "C" {
// Zone sphere record 0x3C bytes at (zone, idx), or NULL if idx is 0xFF or the zone is not loaded.
static u8* ZoneEntry(u8 idx, u8 zone) {
    if (idx != 0xFF && ZoneIsLoaded(gWorldState, zone)) {
        return *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize + 0xBC) + idx * 0x3C;
    }
    return NULL;
}

// One direction of the zone-link search for ZoneSpheres_MapIndexToZone: if the link pair (tblA[i], tblB[i])
// connects zone a to zone b, writes out and returns 1.
static s32 LinkPair(u8* out, u8* a, u8* b, u8* def, u32 i, s32 offA, s32 offB) {
    u8* tA = *(u8**)(*(u8**)gWorldState + offA) + i * 4;
    u8* tB = *(u8**)(*(u8**)gWorldState + offB) + i * 4;
    if (a[1] != tA[1] || b[1] != tB[1]) return 0;
    u8* def2 = ZoneEntry(tB[0], tB[1]);
    if (def2 == NULL) return 0;
    if (*(u8*)(*(u8**)(def2 + 0x38) + b[0]) == 0xFF) return 0;
    u8* m = *(u8**)(*(u8**)gWorldState + offA) + i * 4;
    if (a[0] == m[0] && a[1] == m[1]) {
        u8* src = *(u8**)(*(u8**)gWorldState + offB) + i * 4;
        out[0] = src[0];
        out[1] = src[1];
        *(u16*)(out + 2) = *(u16*)(src + 2);
    } else {
        out[1] = a[1];
        out[0] = (*(u8**)(def + 0x38))[(*(u8**)(*(u8**)gWorldState + offA))[i * 4]];
    }
    return 1;
}

// Ring-buffer slot check used by Stitching_Objects_FindNearestTile: is `idx` inside the occupied span [S+8, S+0xC]
// (wrapping at the capacity S+0x10)?
static BOOL RingIndexValid(u8* s, s32 idx) {
    s32 cap = *(s32*)(s + 0x10);
    if (idx < 0 || !(idx < cap)) return FALSE;
    s32 lo = *(s32*)(s + 0x8);
    s32 hi = *(s32*)(s + 0xC);
    s32 x = idx;
    if (hi < lo) {
        if (idx <= hi) x = idx + cap;
        hi += cap;
    }
    return lo <= x && x <= hi;
}

// Entry `idx` (0x1C bytes) of the ring buffer at self+0xAF8, or NULL when the index is not in
// the occupied span.
static u8* RingEntry(u8* self, s32 idx) {
    if (!RingIndexValid(self + 0xAF8, idx)) return NULL;
    return *(u8**)(self + 0xB0C) + idx * 0x1C;
}

// Entry following `e` in the ring buffer at self+0xAF8, or NULL after the newest entry.
static u8* RingNext(u8* self, u8* e) {
    u8* data = *(u8**)(self + 0xB0C);
    s32 idx = (s32)((e - data) / 0x1C);
    if (idx == *(s32*)(self + 0xB04)) return NULL;
    s32 next = (idx + 1) % *(s32*)(self + 0xB08);
    return RingIndexValid(self + 0xAF8, next) ? data + next * 0x1C : NULL;
}
}

extern "C" {
// 0x8006FC04
// Clears bit 0 of the flags word (+0x30) on every entry of every zone's entry table.
void World_ClearEntryFlag0(void) {
    s32 zone;
    for (zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
        u8* zoneRes = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        u8 i = 0;
        while (i < *(u8*)(zoneRes + 0xA4)) {
            u8* entry = *(u8**)(zoneRes + 0xA0) + i * 0x4C;
            i++;
            *(s32*)(entry + 0x30) &= ~1;
        }
    }
}

// 0x800D8604
// Updates the zone-transition record: previous/current zone ids at +0x2C/+0x28, resolved entry
// at +0x24 (via WorldFindZoneEntry) and the transition hash at +0x34 for the special 6->1, 6->2 and 3->1
// zone changes.
void WorldUpdateZoneTransition(u8* self) {
    u8* w = *(u8**)gWorldState;
    s32 prev = *(s32*)(self + 0x28);
    s32 zone = *(s32*)(w + 0x1E0);
    *(u8**)(self + 0x24) = *(u8**)(self + zone * 4 + 4);
    *(s32*)(self + 0x2C) = prev;
    *(s32*)(self + 0x28) = zone;
    w = *(u8**)gWorldState;
    u8* entry = WorldFindZoneEntry(self, *(u32*)(w + 0x1E8));
    if (entry != NULL) {
        *(u8**)(self + 0x24) = entry;
        w = *(u8**)gWorldState;
        *(u8**)(self + *(s32*)(w + 0x1E0) * 4 + 4) = entry;
    }
    s32 cur = *(s32*)(self + 0x28);
    if (cur == 1 && *(s32*)(self + 0x2C) == 6) {
        *(u32*)(self + 0x34) = 0xD5030FA4u;
    } else if (cur == 2 && *(s32*)(self + 0x2C) == 6 && *(s32*)(gSaveSystem + 0x138) == 2) {
        *(u32*)(self + 0x34) = 0xF700C412u;
    } else if (cur == 1 && *(s32*)(self + 0x2C) == 3) {
        if (*(u8*)((u8*)gLab + 0x6C) != 0) {
            *(u32*)(self + 0x34) = 0xACA6B62Cu;
        } else {
            *(u32*)(self + 0x34) = 0xADCA036Fu;
        }
    }
}

// 0x800D8724
// Searches the two per-zone tables of the current zone set for an entry whose id (+0x2C)
// equals arg1; returns the first match, or NULL. arg0 is unused (r3 is clobbered by the code).
u8* WorldFindZoneEntry(u8* arg0, u32 arg1) {
    u8* ws = *(u8**)gWorldState;
    u8* base = *(u8**)(ws + 0x1A4);

    s32 n1 = *(s32*)(base + 0x94);
    u8* arr1 = *(u8**)(base + 0x120);
    for (s32 i = 0; i < n1; i++) {
        u8* e = *(u8**)(arr1 + i * 4);
        if (*(u32*)(e + 0x2C) == arg1) {
            return e;
        }
    }

    s32 n2 = *(s32*)(base + 0x98);
    u8* arr2 = *(u8**)(base + 0x12C);
    for (s32 i = 0; i < n2; i++) {
        u8* e = *(u8**)(arr2 + i * 4);
        if (*(u32*)(e + 0x2C) == arg1) {
            return e;
        }
    }
    return 0;
}

// 0x800D8A40
void PathCamera_Delete(u8* arg0, s32 arg1) {
    u8* temp;

    if (arg0 != NULL) {
        temp = *(u8**)(arg0 + 0x8);
        *(void**)(arg0 + 0x0) = (void*)gPathCameraVtable;
        if (temp != NULL) {
            BufferFree(temp);
            *(void**)(arg0 + 0x8) = NULL;
        }
        temp = *(u8**)(arg0 + 0x4);
        if (temp != NULL) {
            BufferFree(temp);
            *(void**)(arg0 + 0x4) = NULL;
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
}

// 0x800D8AD0
void PathCamera_GetMatrix(u8* arg0, u8* arg1) {
    u8* q = *(u8**)(arg0 + 0x4);
    f32 qx = *(f32*)(q + 0xC);
    f32 qy = *(f32*)(q + 0x10);
    f32 qz = *(f32*)(q + 0x14);
    f32 qw = *(f32*)(q + 0x18);
    f32 n2 = (qx * qx) + ((qy * qy) + ((qz * qz) + (qw * qw)));
    f32 X, Y, Z, W;
    f32 t3, t12, t11, t8, t7, t0, t9, t4, t3b, t0b, t5, m0, t3c, m1, t0c, t9b, t4b, m2, t7b, t8b, t4c, t0d, t9c, t7c;

    if (n2 > lbl_805FE680 && n2 < lbl_805FE684) {
        X = lbl_805FE668;
        Y = lbl_805FE668;
        Z = lbl_805FE668;
        W = lbl_805FE66C;
    } else {
        f32 inv = lbl_805FE66C / n2;
        X = qx * inv;
        Y = qy * inv;
        Z = qz * inv;
        W = qw * inv;
    }

    t3 = lbl_805FE688 * X;
    t12 = lbl_805FE688 * Y;
    t11 = lbl_805FE688 * Z;
    t8 = t3 * X;
    t7 = t12 * Y;
    t0 = t11 * Z;
    t9 = t3 * W;
    t4 = t11 * Y;
    t3b = t7 + t0;
    t0b = t8 + t0;
    t5 = t4 + t9;
    m0 = lbl_805FE66C - t3b;
    t3c = t4 - t9;
    m1 = lbl_805FE66C - t0b;
    t0c = t8 + t7;
    t9b = t12 * W;
    t4b = t11 * X;
    m2 = lbl_805FE66C - t0c;
    t7b = t11 * W;
    t8b = t4b - t9b;
    t4c = t4b + t9b;
    t0d = t12 * X;
    t9c = t0d + t7b;
    t7c = t0d - t7b;

    *(f32*)(arg1 + 0x0) = m0;
    *(f32*)(arg1 + 0x4) = t9c;
    *(f32*)(arg1 + 0x8) = t8b;
    *(f32*)(arg1 + 0xC) = t7c;
    *(f32*)(arg1 + 0x10) = m1;
    *(f32*)(arg1 + 0x14) = t5;
    *(f32*)(arg1 + 0x18) = t4c;
    *(f32*)(arg1 + 0x1C) = t3c;
    *(f32*)(arg1 + 0x20) = m2;
    *(f32*)(arg1 + 0x24) = *(f32*)(q + 0x0);
    *(f32*)(arg1 + 0x28) = *(f32*)(q + 0x4);
    *(f32*)(arg1 + 0x2C) = *(f32*)(q + 0x8);
}

// 0x800D8D00
// Builds the segment table (0x1C bytes each) for a set of paths: total segment count (sum of
// point count - 1) at +0xC, table at +8, total length at +0x20. Each segment holds the start
// position (first segment from the point's +0xC, later ones start at previous start + delta),
// the delta vector to the next point (+0xC..+0x14) and its length at +0x18.
void PathCamera_BuildSegments(u8* self, u8** paths, u32 count) {
    *(s32*)(self + 0xC) = 0;
    for (u32 i = 0; i < count; i++) {
        *(s32*)(self + 0xC) = *(s32*)(self + 0xC) + *(s32*)(paths[i] + 0x24) - 1;
    }
    *(void**)(self + 8) = MemAllocDefault(*(s32*)(self + 0xC) * 0x1C);
    s32 seg = 0;
    *(f32*)(self + 0x20) = 0.0f;
    for (u32 i = 0; i < count; i++) {
        s32 npts = *(s32*)(paths[i] + 0x24) - 1;
        for (s32 k = 0; k < npts; k++, seg++) {
            u8* pts = *(u8**)paths[i] + k * 0x28;
            u8* out = *(u8**)(self + 8) + seg * 0x1C;
            if (seg == 0) {
                *(f32*)(out + 0x0) = *(f32*)(pts + 0xC);
                *(f32*)(out + 0x4) = *(f32*)(pts + 0x10);
                *(f32*)(out + 0x8) = *(f32*)(pts + 0x14);
            } else {
                *(f32*)(out + 0x0) = *(f32*)(out - 0x1C) + *(f32*)(out - 0x10);
                *(f32*)(out + 0x4) = *(f32*)(out - 0x18) + *(f32*)(out - 0xC);
                *(f32*)(out + 0x8) = *(f32*)(out - 0x14) + *(f32*)(out - 0x8);
            }
            f32 dx = *(f32*)(pts + 0x34) - *(f32*)(pts + 0xC);
            f32 dy = *(f32*)(pts + 0x38) - *(f32*)(pts + 0x10);
            f32 dz = *(f32*)(pts + 0x3C) - *(f32*)(pts + 0x14);
            *(f32*)(out + 0xC) = dx;
            *(f32*)(out + 0x10) = dy;
            f32 len2 = dz * dz + (dx * dx + dy * dy);
            *(f32*)(out + 0x14) = dz;
            f32 len = 0.0f;
            if (!(len2 <= 0.0f)) len = sqrtf(len2);  // original: frsqrte with two Newton steps
            *(f32*)(out + 0x18) = len;
            *(f32*)(self + 0x20) = *(f32*)(self + 0x20) + *(f32*)(out + 0x18);
        }
    }
}
}

// 0x800D8F70
// Copies the three floats at the start of the block that a3 points at (+0x4) into a4; returns that block.
extern "C" u8* PathCamera_GetPosition(u8* a3, u8* a4) {
    u8* src = *(u8**)(a3 + 0x4);
    *(f32*)(a4 + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(a4 + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(a4 + 0x8) = *(f32*)(src + 0x8);
    return src;
}

extern "C" {
// 0x800D8FA0
// Path camera, slot 0x94: back to the start of the path (segment +0x10, time in the segment +0x14,
// total time +0x1C), then the update in slot 0x98 with a time step of 0, which places the camera on
// the first segment. The 0.0f is still in f1 at the tail call: the update (PathCamera_UpdatePosition, WeldingCamera_UpdatePosition)
// takes it as its time step, so it has to be passed here.
void PathCamera_Restart(u8* p) {
    f32 z = lbl_805FE668;
    *(s32*)(p + 0x10) = 0;
    *(f32*)(p + 0x14) = z;
    *(f32*)(p + 0x1c) = z;
    (*(void (**)(u8*, f32))(*(u8**)p + 0x98))(p, z);
}

// 0x800D9044
// Advances a timed sequence at p by delta. +0x18 is the time scale, +0x1C the running total
// (clamped to +0x20), +0x8 the entry array (0x1C bytes each, duration at +0x18), +0xC the entry
// count, +0x10 the current entry index and +0x14 the time spent in that entry.
void PathCamera_Advance(u8* p, f32 delta) {
    f32 rem = delta * *(f32*)(p + 0x18);
    f32 total = *(f32*)(p + 0x1C) + rem;
    *(f32*)(p + 0x1C) = total;
    if (total > *(f32*)(p + 0x20)) {
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x20);
    }
    while (rem > lbl_805FE668) {
        u32 idx = *(u32*)(p + 0x10);
        f32 elapsed = *(f32*)(p + 0x14) + rem;
        *(f32*)(p + 0x14) = elapsed;
        f32 dur = *(f32*)(*(u8**)(p + 0x8) + idx * 0x1C + 0x18);
        if (elapsed > dur) {
            u32 count = *(u32*)(p + 0xC);
            if (idx == count - 1) {
                *(f32*)(p + 0x14) = dur;
                return;
            }
            rem = elapsed - dur;
            *(u32*)(p + 0x10) = idx + 1;
            *(f32*)(p + 0x14) = lbl_805FE668;
        } else {
            rem = lbl_805FE668;
        }
    }
}

// 0x800D90D4
// Maps the point at +0x4 along the segment record selected by index +0x10 (stride 0x1C) of the table at +0x8,
// scaled by the ratio of the float at +0x14 to the segment's length at +0x18.
void PathCamera_UpdatePosition(u8* arg0, f32 dt) {
    PathCamera_Advance(arg0, dt);  // f1 passes through untouched (vtable slot 0x98 callers load it)

    u8* out = *(u8**)(arg0 + 0x4);
    u8* e = *(u8**)(arg0 + 0x8) + *(s32*)(arg0 + 0x10) * 0x1C;
    f32 scale = *(f32*)(arg0 + 0x14) / *(f32*)(e + 0x18);

    *(f32*)(out + 0x0) = *(f32*)(e + 0x0) + *(f32*)(e + 0xC) * scale;
    *(f32*)(out + 0x4) = *(f32*)(e + 0x4) + *(f32*)(e + 0x10) * scale;
    *(f32*)(out + 0x8) = *(f32*)(e + 0x8) + *(f32*)(e + 0x14) * scale;
}
}

// 0x800D9180
extern "C" void PathCamera_SetTimeScale(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x18) = f1;
}

extern "C" {
// 0x800E4D7C
// Finds the first object of kind 0xF in any loaded zone (zones 0..count); NULL when there is none.
u8* World_FindObjectKind15(u32 a0) {
    (void)a0;
    u8* found = NULL;
    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4) && found == NULL; zone++) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            u8** objs = *(u8***)(z + 0xA8);
            for (s32 i = 0; i < (s32)*(u8*)(z + 0xAC) && found == NULL; i++) {
                if (*(s32*)(objs[i] + 0x8) == 0xF) found = objs[i];
            }
        }
    }
    return found;
}

// 0x800E60BC
// Scans the loaded zones for the first zone entity whose type field is 0x10 and returns it (NULL if none).
void* World_FindEntityType16(void) {
    u8* found = NULL;
    s32 zone = 0;
    while (zone <= *(s32*)(*(u8**)gWorldState + 0x4) && found == NULL) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* world = *(u8**)gWorldState;
            u8* rec = *(u8**)(world + 0x1A4) + zone * gZoneResourceSize;
            s32 i = 0;
            while (i < (s32)*(u8*)(rec + 0xAC) && found == NULL) {
                u8* entry = *(u8**)(*(u8**)(rec + 0xA8) + i * 4);
                if (*(s32*)(entry + 0x8) == 0x10) {
                    found = entry;
                }
                i += 1;
            }
        }
        zone += 1;
    }
    return found;
}
}

// 0x80106C70
void Level_SetBit(u32 a3, s32 a4) {
    fn_801DFEA8(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106C88
s32 Level_GetBit(u32 a3) {
    return LevelVars_GetBit(gGame + 0x6C8, a3);
}

// 0x80106CC8
void Level_SetFloat(u32 a3, f32 f1) {
    fn_801DFF74(gGame + 0x6C8, a3, f1);
}

// 0x80106CDC
f32 Level_GetFloat(u32 a3) {
    return LevelVars_GetFloat(gGame + 0x6C8, a3);
}

// 0x80106CF0
void Level_AddToInt(u32 a3, s32 a4) {
    LevelVars_AddToInt(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106D08
void Level_AddToFloat(u32 a3, f32 f1) {
    LevelVars_AddToFloat(gGame + 0x6C8, a3, f1);
}

extern "C" {
// 0x801088F0
// Address lookup: does 'addr' fall inside the loaded range of slot 'idx' (or any loaded slot if
// idx == -1)? On a hit stores the slot index to *out (if non-NULL) and returns 1. When the flag
// gGameRunning is 0 it instead checks addr against the heap window starting at 0x90400000 whose
// size is derived from the global settings (no slot index is reported).
s32 ZoneMemory_ContainsAddress(u8* addrp, s32 idx, s32* out) {
    uintptr_t addr = (uintptr_t)addrp;
    if (gGameRunning == 0) {
        u32 total;
        if (addr >= 0x90400000u) {
            u32 t = *(u32*)(GetGlobalSettings() + 0x24);
            total = *(u32*)(GetGlobalSettings() + 0x50) * t;
            t = *(u32*)(GetGlobalSettings() + 0x20);
            u32 a = *(u32*)(GetGlobalSettings() + 0x4C) * t;
            t = *(u32*)(GetGlobalSettings() + 0xC);
            u32 b = (*(u32*)(GetGlobalSettings() + 0x38) - 1) * t;
            t = *(u32*)(GetGlobalSettings() + 0x8);
            u32 c = *(u32*)(GetGlobalSettings() + 0x34) * t;
            t = *(u32*)(GetGlobalSettings() + 0x4);
            c = c + t;
            b = b + *(u32*)GetGlobalSettings();
            t = *(u32*)(GetGlobalSettings() + 0x10);
            b = c + b;
            c = (*(u32*)(GetGlobalSettings() + 0x3C) - 1) * t;
            t = *(u32*)(GetGlobalSettings() + 0x14);
            b = c + b;
            c = (*(u32*)(GetGlobalSettings() + 0x40) - 1) * t;
            t = *(u32*)(GetGlobalSettings() + 0x18);
            b = c + b;
            c = (*(u32*)(GetGlobalSettings() + 0x44) - 1) * t;
            t = *(u32*)(GetGlobalSettings() + 0x1C);
            c = c + b;
            u32 d = (*(u32*)(GetGlobalSettings() + 0x48) - 1) * t + c;
            total = a + total;
            total = d + total;
            t = *(u32*)(GetGlobalSettings() + 0x28);
            u32 e = *(u32*)(GetGlobalSettings() + 0x58) * t;
            t = *(u32*)(GetGlobalSettings() + 0x2C);
            u32 f = *(u32*)(GetGlobalSettings() + 0x64) * t;
            total = e + total;
            if (addr <= (uintptr_t)(u32)(f + (total + 0x90400000u))) return 1;
        }
        return 0;
    }
    if (idx == -1) {
        s32 i = 0;
        s32 off = 0;
        for (;;) {
            if (i >= SlotCountPlusOne()) return 0;
            if (*(s32*)(*(u8**)(gZoneMemory + 0xA4) + i * 4) != 0 &&
                *(u8*)(*(u8**)(gZoneMemory + 0xBC) + i) != 0) {
                u8* ent = *(u8**)(gZoneMemory + 0x74) + off;
                if (addr >= *(u32*)ent && addr < *(u32*)(ent + 4)) {
                    if (out != NULL) *out = i;
                    return 1;
                }
            }
            off += 0x20;
            i++;
        }
    }
    if (idx < SlotCountPlusOne() && *(s32*)(*(u8**)(gZoneMemory + 0xA4) + idx * 4) != 0 &&
        *(u8*)(*(u8**)(gZoneMemory + 0xBC) + idx) != 0) {
        u8* ent = *(u8**)(gZoneMemory + 0x74) + (idx << 5);
        if (addr >= *(u32*)ent && addr < *(u32*)(ent + 4)) {
            if (out != NULL) *out = idx;
            return 1;
        }
    }
    return 0;
}

// 0x8010B05C
// Distance between control point arg1 and the next one (or the previous one, for the last
// index) in the list at arg0[0] (stride 0x28, count at +0x24). Returns sqrt of the squared
// distance when it is greater than lbl_805FEC18, else lbl_805FEC18.
f32 PathPoints_GetSegmentLength(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0x24);
    s32 j = (arg1 >= count - 1 || arg1 < 0) ? -1 : arg1 + 1;
    u8* base = *(u8**)arg0;
    u8* a = base + arg1 * 0x28;
    u8* b = base + j * 0x28;

    f32 dx = *(f32*)(b + 0xC) - *(f32*)(a + 0xC);
    f32 dy = *(f32*)(b + 0x10) - *(f32*)(a + 0x10);
    f32 dz = *(f32*)(b + 0x14) - *(f32*)(a + 0x14);
    f32 d2 = dz * dz + (dx * dx + dy * dy);

    if (!(d2 <= lbl_805FEC18)) {
        return sqrtf(d2);
    }
    return lbl_805FEC18;
}

// 0x8010C194
// Elapsed time of the timeline: sums the durations of the ring entries from the oldest up to
// (not including) the cursor entry, plus the time within the current entry at +0.
f32 PathRing_GetElapsed(u8* self) {
    f32 sum = 0.0f;
    u8* e = RingEntry(self, *(s32*)(self + 0xB00));
    s32 cursor = *(s32*)(self + 4);
    while (e != RingEntry(self, cursor)) {
        u8* data = *(u8**)(self + 0xB0C);
        sum += *(f32*)(e + 0x18);
        s32 idx = (s32)((e - data) / 0x1C);
        if (idx == *(s32*)(self + 0xB04)) {
            e = NULL;
        } else {
            s32 next = (idx + 1) % *(s32*)(self + 0xB08);
            e = RingIndexValid(self + 0xAF8, next) ? data + next * 0x1C : NULL;
        }
    }
    return sum + *(f32*)self;
}

// 0x8010C354
// Samples the timeline at time t: skips whole segments (duration at +0x18) from the oldest, then
// writes position + delta * (t / duration) of the segment reached to out (3 floats; segment
// start at +0, delta at +0xC). When t runs exactly past the last segment, the last one is used
// at ratio 1.
void PathRing_SampleAt(f32* out, u8* self, f32 t) {
    u8* e = RingEntry(self, *(s32*)(self + 0xB00));
    while (e != NULL && *(f32*)(e + 0x18) < t) {
        t -= *(f32*)(e + 0x18);
        e = RingNext(self, e);
    }
    if (t > -0.0001f && t < 0.0001f && e == NULL) {
        u8* last = RingEntry(self, *(s32*)(self + 0xB04));
        f32 x = *(f32*)(last + 0);
        f32 y = *(f32*)(last + 4);
        f32 z = *(f32*)(last + 8);
        out[0] = x;
        out[1] = y;
        out[2] = z;
        f32 dur = *(f32*)(last + 0x18);
        f32 r = dur / *(f32*)(last + 0x18);
        out[0] = x + *(f32*)(last + 0xC) * r;
        out[1] = y + *(f32*)(last + 0x10) * r;
        out[2] = z + *(f32*)(last + 0x14) * r;
        return;
    }
    f32 x = *(f32*)(e + 0);
    f32 y = *(f32*)(e + 4);
    f32 z = *(f32*)(e + 8);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    f32 r = t / *(f32*)(e + 0x18);
    out[0] = x + *(f32*)(e + 0xC) * r;
    out[1] = y + *(f32*)(e + 0x10) * r;
    out[2] = z + *(f32*)(e + 0x14) * r;
}

// 0x80128C20
// Tears down a loaded world: clears the ready flags and game tables, releases zone objects
// and the shared zone lists, and frees the slot / zone arrays.
void World_Teardown(u8* arg0) {
    if (*(u8*)(arg0 + 4) == 0) return;

    fn_80132F04(arg0);
    sWorldReady = 0;
    sReadyPending = 0;
    sReadyRequested = 0;
    gWorldDrawEnabled = 0;
    lbl_805FB210 = 0;
    *(u8*)(gGame + 0x1C0) = 0;
    for (u8 i = 0; i != 0xFF; i++) ((s32*)(gGame + 0x1C4))[i] = 0;
    *(u8*)(gGame + 0x13C) = 0;
    for (u8 i = 0; i != 0x20; i++) ((s32*)(gGame + 0x140))[i] = 0;
    WorldReset(arg0, 1);

    if (*(u8*)(arg0 + 0x121) != 0) {
        u8* z0 = *(u8**)(*(u8**)gWorldState + 0x1A4);
        s32 total = *(s32*)(z0 + 0x94) + *(s32*)(z0 + 0x98);
        for (s32 j = 0; j < total; j++) {
            u8* Z = *(u8**)(*(u8**)gWorldState + 0x1A4);
            u8* obj;
            if (j < *(s32*)(Z + 0x94)) obj = ((u8**)*(void**)(Z + 0x120))[j];
            else obj = ((u8**)*(void**)(Z + 0x12C))[j - *(s32*)(Z + 0x94)];
            if (obj == NULL || *(s32*)(obj + 4) == 0) continue;
            (*(FnV1*)(*(u8**)obj + 0x40))(obj);
        }
    }

    *(s32*)(*(u8**)arg0 + 0x8) = 0;
    *(s32*)(*(u8**)arg0 + 0x10) = 0;
    *(s32*)(*(u8**)arg0 + 0x14) = 0;

    if (*(u8*)(arg0 + 0x121) != 0) {
        u8* p = *(u8**)(*(u8**)(*(u8**)arg0 + 0x1B0));
        if (p != NULL) (*(FnV1*)(*(u8**)p + 0x10))(p);

        FreeBlock(arg0 + 0xC8);
        FreeBlock(arg0 + 0xD4);
        for (s32 l = 0; l < 8; l++) FreeBlock(gZoneLists + l * 0x18);
        FreeBlock(arg0 + 0x284);

        if (*(u8*)(arg0 + 5) != 0) {
            for (s32 zi = 0; zi <= *(s32*)(*(u8**)arg0 + 4); zi++) {
                s32 off = zi * gZoneResourceSize;
                if (*(s32*)(*(u8**)(*(u8**)arg0 + 0x1A4) + off + 0x50) == 0) continue;
                bool shared = false;
                for (s32 k = 0; k < *(s32*)(*(u8**)(*(u8**)arg0 + 0x1A4) + 0x98); k++) {
                    u8* Z = *(u8**)(*(u8**)arg0 + 0x1A4);
                    if (*(void**)(Z + off + 0x50) == ((void**)*(void**)(Z + 0x12C))[k]) {
                        shared = true;
                        break;
                    }
                }
                if (shared) continue;
                u8* o = *(u8**)(*(u8**)(*(u8**)arg0 + 0x1A4) + zi * gZoneResourceSize + 0x50);
                (*(FnV1*)(*(u8**)o + 0x40))(o);
                BufferFree(*(void**)(*(u8**)(*(u8**)arg0 + 0x1A4) + zi * gZoneResourceSize + 0x50));
                *(void**)(*(u8**)(*(u8**)arg0 + 0x1A4) + zi * gZoneResourceSize + 0x50) = NULL;
            }
        }
    }

    FreeBlock(arg0 + 0xB0);
    *(void**)(arg0 + 0xE0) = NULL;
    *(u8*)(arg0 + 4) = 0;
}
}

// 0x80131A14
extern "C" void WorldRefreshZones(void*) {}

extern "C" {
// 0x80135224
// Sets the three floats of lbl_803EA0B4 and registers the global destructors of the objects
// in gZoneLightTable (one per 0x18-byte record, eight in all).
void ZoneLightTable_StaticInit(void) {
    u8* base = gZoneLightTable;

    *(f32*)(lbl_803EA0B4 + 0x0) = lbl_805FEF18;
    *(f32*)(lbl_803EA0B4 + 0x4) = lbl_805FEF40;
    *(f32*)(lbl_803EA0B4 + 0x8) = lbl_805FEF18;
    __register_global_object(base + 0xC,  (void (*)(void*))fn_80135380, base);
    __register_global_object(base + 0x24, (void (*)(void*))fn_80135380, base + 0x18);
    __register_global_object(base + 0x3C, (void (*)(void*))fn_80135380, base + 0x30);
    __register_global_object(base + 0x54, (void (*)(void*))fn_80135340, base + 0x48);
    __register_global_object(base + 0x6C, (void (*)(void*))fn_80135300, base + 0x60);
    __register_global_object(base + 0x84, (void (*)(void*))fn_80135300, base + 0x78);
    __register_global_object(base + 0x9C, (void (*)(void*))fn_80135300, base + 0x90);
    __register_global_object(base + 0xB4, (void (*)(void*))fn_80135300, base + 0xA8);
}

// 0x80135854
// Starts loading the zone assigned to slot `index`: marks it pending (state 1, timestamp) and
// queues the SIR load into the zone's memory block, from shared_ui/shared_parts for those ranges.
void World_StartZoneLoad(u8* world, s32 index) {
    u8* slot = ZoneSlot(world, index);
    s32 zone = ZoneSlot(world, index) ? *(s32*)(ZoneSlot(world, index) + 0x8) : -2;
    if (zone >= 0 && zone < ZoneLimit() + 1) {
        *(s32*)(slot + 0x4) = 1;
        *(f32*)(slot + 0x14) = lbl_805FB924 + lbl_805F900C;
        void* dst = (void*)(uintptr_t)gZoneBase[zone];
        u32 size = Zone_GetMemoryBudget(zone);
        const char* path = (const char*)(world + 0x124);
        if (fn_80133134(world, zone) != 0) {
            path = "shared_ui.sir";
        } else if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= zone) {
            if (zone <= PartsZoneEnd()) {
                path = "shared_parts.sir";
            }
        }
        *(void**)(slot + 0x20) = SirLoad(gSirLoader, path, dst, size, zone);
    }
}

// 0x80135BC0
// Activates slot `index` with its zone: copies the zone image into the zone resource block
// (shared zones / non-shared range), sets up the zone objects under a scoped lock and marks the
// slot loaded (state 3).
void ZoneSlot_Activate(u8* world, s32 index) {
    ScopedLock lock;
    u8* slot = ZoneSlot(world, index);
    s32 zone = ZoneSlot(world, index) ? *(s32*)(ZoneSlot(world, index) + 0x8) : -2;
    s32 zone2 = ZoneSlot(world, index) ? *(s32*)(ZoneSlot(world, index) + 0x8) : -2;
    u8* res = NULL;
    if (zone2 >= 0 && zone2 < ZoneLimit() + 1) {
        res = *(u8**)(*(u8**)world + 0x1A4) + zone2 * gZoneResourceSize;
    }
    if ((*(s32*)(GetGlobalSettings() + 0x68) + 1 <= zone && zone <= PartsZoneEnd()) ||
        fn_80133134(world, zone) != 0) {
        memcpy(res, (void*)(uintptr_t)gZoneBase[zone], *(s32*)(GetGlobalSettings() + 0x34) * 0x54 + 0x148);
    }
    if (res != NULL && zone > 0) {
        ScopedLockCtor(&lock);
        Zone_TeardownObjects(world, res);
        TaskList_Release(*(u8**)(*(u8**)world + 0x1C8) + zone * 0xC);
        u8* ws = *(u8**)gWorldState;
        fn_8012FF5C(world, ((void**)*(u8**)(ws + 0x1B0))[zone]);
        fn_8012FF5C(world, ((void**)*(u8**)(ws + 0x1BC))[zone]);
        Zone_GetMemoryBudget(zone);
        u8* wb = *(u8**)world;
        ((void**)*(u8**)(world + 0xC8))[index] = ((void**)*(u8**)(wb + 0x1B0))[zone];
        ((void**)*(u8**)(world + 0xD4))[index] = ((void**)*(u8**)(wb + 0x1BC))[zone];
        *(u32*)(slot + 0xC) &= ~1u;
        *(s32*)(slot + 0x4) = 3;
        *(s32*)(slot + 0x8) = zone;
        *(u8**)(slot + 0x28) = res;
        *(void**)(slot + 0x2C) = ((void**)*(u8**)(world + 0xC8))[index];
        void* extra = *(void**)(*(u8**)(slot + 0x28) + 0x100);
        if (extra != NULL) {
            UIScreen_FixupAllNodes(extra);
        }
        ScopedLockDtor(&lock, -1);
    }
}

// 0x801384B0
// (Re)initialises zone slot arg1 of the world: loads its zone resource if needed, then runs the
// per-kind setup (kind 0/2 reset, 1 allocate a fresh id, 3/4 and 6 run the zone scripts).
void World_InitZoneSlot(u8* arg0, s32 arg1, s32 arg2) {
    s32 ok = 0;
    if (arg1 >= 0 && arg1 < ZoneSlotTotal()) ok = 1;
    u8* slot;
    if (ok != 0) slot = *(u8**)(arg0 + 0xB0) + arg1 * 0x30;
    else slot = NULL;
    if (slot == NULL) return;
    s32 ok2 = 0;
    if (arg1 >= 0 && arg1 < ZoneSlotTotal()) ok2 = 1;
    s32 zoneIdx;
    if (ok2 != 0) zoneIdx = *(s32*)(*(u8**)(arg0 + 0xB0) + arg1 * 0x30 + 8);
    else zoneIdx = -2;
    s32 ok3 = 0;
    if (zoneIdx >= 0 && zoneIdx < ZoneResourceTotal()) ok3 = 1;
    u8* zone;
    if (ok3 != 0) zone = *(u8**)(*(u8**)arg0 + 0x1A4) + zoneIdx * gZoneResourceSize;
    else zone = NULL;
    if (zone == NULL) return;
    if (fn_80133134(arg0, *(s32*)(zone + 0x18)) != 0) World_ClearZoneSlot(arg0, zone);
    *(s32*)(slot + 0xC) = *(s32*)(slot + 0xC) | 8;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    switch (*(s32*)(slot + 4)) {
    case 0:
    case 2:
        ZoneSlotInit(slot);
        break;
    case 1: {
        void* idv = *(void**)(slot + 0x20);
        fn_801E5E90(gSirLoader, &idv);
        *(void**)(slot + 0x20) = IdPoolNext(gSirLoader);
        *(s32*)(slot + 0x24) = -1;
        ZoneSlotInit(slot);
        break;
    }
    case 3:
    case 4:
        fn_801360BC(arg0, arg1, arg2);
        break;
    case 6:
        World_FinishZoneLoad(arg0, arg1);
        fn_801360BC(arg0, arg1, arg2);
        break;
    default:
        break;
    }
    *(s32*)(slot + 0xC) = *(s32*)(slot + 0xC) & ~8;
    ScopedLockDtor(&lock, -1);
}

// 0x801C6634
// Returns 1 when the zone byte at +1 is loaded in gWorldState and the byte at +0
// is not 0xFF, else 0.
s32 ZoneRef_IsLoaded(u8* p) {
    s32 result = 0;
    if (*(u8*)p != 0xFF && ZoneIsLoaded(gWorldState, (s32)*(u8*)(p + 1)) != 0) {
        result = 1;
    }
    return result;
}

// 0x801C6724
// Picks the zone sphere (of zone arg2) nearest to the point arg1 and stores its index in
// out[0]; out[1] = zone, out[2..3] cleared. Stops early once the point is inside a sphere.
void ZoneSpheres_FindNearest(u8* out, f32* pos, s32 zone) {
    *(u8*)(out + 0) = 0xFF;
    *(u8*)(out + 1) = 0;
    *(u16*)(out + 2) = 0;
    if (zone <= 0) return;
    *(u8*)(out + 1) = (u8)zone;

    f32 best = 1000000.0f;
    u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
    s32 count = *(u8*)(res + 0xC0);
    for (s32 i = 0; i < count; i++) {
        res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        u8* e = *(u8**)(res + 0xBC) + i * 0x3C;
        f32 dx = pos[0] - *(f32*)(e + 0x4);
        f32 dy = pos[1] - *(f32*)(e + 0x8);
        f32 dz = pos[2] - *(f32*)(e + 0xC);
        f32 dz2 = dz * dz;
        f32 d2 = dz2 + (dx * dx + dy * dy);
        if (d2 > 1.0f && dz2 > 0.5f * d2) continue;
        f32 r = *(f32*)(e + 0x10);
        f32 v = d2 - r * r;
        if (v < best) {
            best = v;
            *(u8*)out = (u8)i;
            if (v < 0.0f) return;
        }
    }
}

// 0x801C6838
// Maps the zone-local sphere index b (key {index, zone}) to the matching index in zone a's
// sphere set, directly if both are in the same zone, otherwise through the zone link table
// (world +0x1C/+0x20, +0x18 entries). out = {index, zone, u16}; index 0xFF if no mapping.
void ZoneSpheres_MapIndexToZone(u8* out, u8* a, u8* b) {
    out[1] = 0;
    out[0] = 0xFF;
    *(u16*)(out + 2) = 0;

    u8* def = (a[0] != 0xFF && ZoneIsLoaded(gWorldState, a[1])) ? ZoneEntry(a[0], a[1]) : NULL;
    if (def == NULL) return;

    if (b[1] == a[1]) {
        out[1] = b[1];
        out[0] = (*(u8**)(def + 0x38))[b[0]];
        return;
    }
    for (u32 i = 0; i < *(u32*)(*(u8**)gWorldState + 0x18); i++) {
        u8* t1 = *(u8**)(*(u8**)gWorldState + 0x1C) + i * 4;
        if (a[1] == t1[1] && b[1] == (*(u8**)(*(u8**)gWorldState + 0x20))[i * 4 + 1]) {
            if (LinkPair(out, a, b, def, i, 0x1C, 0x20)) return;
        } else {
            if (LinkPair(out, a, b, def, i, 0x20, 0x1C)) return;
        }
    }
}

// 0x801C6BCC
// Returns the record pointer for (zone = byte 1, index = u16 at 2), or NULL if out of range.
u8* WaypointRef_GetRecord(u8* arg0) {
    u8* w = *(u8**)gWorldState;
    u8* zr;
    if ((s32)arg0[1] > *(s32*)(w + 0x4)) {
        return NULL;
    }
    zr = *(u8**)(w + 0x1A4) + arg0[1] * gZoneResourceSize;
    if (*(u16*)(arg0 + 0x2) >= *(u32*)(zr + 0xCC)) {
        return NULL;
    }
    if (WaypointRef_IsValid(arg0) == 0) {
        return NULL;
    }
    zr = *(u8**)(w + 0x1A4) + arg0[1] * gZoneResourceSize;
    return *(u8**)(zr + 0xD0) + (*(u16*)(arg0 + 0x2)) * 0x50;
}

// 0x801D3A84
// Memory budget for an item id: 0 gives the base amount, ids in the first 6 groups give their
// per-group amount (with the level-single-bank adjustments), later groups give derived values.
u32 Zone_GetMemoryBudget(s32 id) {
    s32 result = 0;
    if (id == 0) {
        return *(s32*)(gGlobalSettings + 0x4);
    }
    u8* s = gGlobalSettings;
    s32 size0 = *(s32*)(s + 0x34);
    if (size0 > 0 && id <= *(s32*)(s + 0x68)) {
        result = *(s32*)(s + 0x8);
        if (gLevelSingleBank != 0) {
            result -= *(s32*)(s + 0xC) + *(s32*)(s + 0x10) + *(s32*)(s + 0x14) + *(s32*)(s + 0x18) + *(s32*)(s + 0x1C);
        }
        return result;
    }
    s32 size1 = *(s32*)(s + 0x38);
    s32 size2 = *(s32*)(s + 0x3C);
    s32 size3 = *(s32*)(s + 0x40);
    s32 size4 = *(s32*)(s + 0x44);
    s32 size5 = *(s32*)(s + 0x48);
    // Groups 1..5: one amount each, forced to 1 on odd offsets when the level has two banks.
    s32 idBase = 0;
    for (s32 i = 1; i <= 5; i++) {
        s32 size = *(s32*)(s + 0x34 + i * 4);
        idBase += *(s32*)(s + 0x68 + (i - 1) * 4);
        s32 idEnd = idBase + *(s32*)(s + 0x68 + i * 4);
        if (size > 0 && id <= idEnd) {
            result = *(s32*)(s + 0x8 + i * 4);
            if (gLevelSingleBank == 0 && (id - (idBase + 1)) % 2 == 1) {
                result = 1;
            }
            return result;
        }
    }
    // Groups 6..12: cumulative id ranges.
    s32 idEnd = 0;
    for (s32 i = 0; i < 6; i++) {
        idEnd += *(s32*)(s + 0x68 + i * 4);
    }
    for (s32 i = 6; i < 13; i++) {
        s32 size = *(s32*)(s + 0x34 + i * 4);
        idEnd += *(s32*)(s + 0x68 + i * 4);
        if (size > 0 && id <= idEnd) {
            switch (i) {
            case 6:
                return *(s32*)(s + 0x20);
            case 7:
                return *(s32*)(s + 0x24);
            case 8:
                return (size1 - 1) * *(s32*)(s + 0xC) + (size2 - 1) * *(s32*)(s + 0x10) +
                       (size3 - 1) * *(s32*)(s + 0x14) + (size4 - 1) * *(s32*)(s + 0x18) +
                       (size5 - 1) * *(s32*)(s + 0x1C);
            case 9:
                return *(s32*)(s + 0x28);
            case 10:
                return (*(s32*)(s + 0x58) * *(s32*)(s + 0x28)) / size;
            case 11:
                return *(s32*)(s + 0x28);
            default:
                return *(s32*)(s + 0x2C);
            }
        }
    }
    return result;
}

// 0x801F1920
// Frees the world data: its three tables (when owned), the block itself, then the params struct.
void World_FreeData(void) {
    u8* w = *(u8**)((WorldParams*)sWorldParams)->out;
    u8* b = *(u8**)(w + 0x2C);
    if (b != NULL) {
        s32 t = *(s32*)(w + 0x34);
        if (t == 2) BufferFree(b);
        else if (t == 1) BufferFree(b);
    }
    *(void**)(w + 0x2C) = NULL;
    *(s32*)(w + 0x30) = 0;
    *(s32*)(w + 0x34) = 0;

    w = *(u8**)((WorldParams*)sWorldParams)->out;
    b = *(u8**)(w + 0x38);
    if (b != NULL) {
        s32 t = *(s32*)(w + 0x40);
        if (t == 2) BufferFree(b);
        else if (t == 1) BufferFree(b);
    }
    *(void**)(w + 0x38) = NULL;
    *(s32*)(w + 0x3C) = 0;
    *(s32*)(w + 0x40) = 0;

    w = *(u8**)((WorldParams*)sWorldParams)->out;
    b = *(u8**)(w + 0x44);
    if (b != NULL) {
        s32 t = *(s32*)(w + 0x4C);
        if (t == 2) BufferFree(b);
        else if (t == 1) BufferFree(b);
    }
    *(void**)(w + 0x44) = NULL;
    *(s32*)(w + 0x48) = 0;
    *(s32*)(w + 0x4C) = 0;

    w = *(u8**)((WorldParams*)sWorldParams)->out;
    if (w != NULL) BufferFree(*(void**)(w - 4));
    BufferFree(sWorldParams);
    sWorldParams = NULL;
}
}

// 0x801330D4
// Stores a4 at +0x14 of entry a5 of the table at a3 (four bytes per entry); returns that entry.
extern "C" u32 World_SetZoneSlot(s32 a3, s32 a4, s32 a5) {
    u8* entry = (u8*)(uintptr_t)(u32)a3 + ((u32)a5 << 2);
    *(s32*)(entry + 0x14) = a4;
    return (u32)entry;
}

extern "C" {
s32   Settings_ItemIndexInGroup(s32 arg0);                        // 0x801D329C
}

extern "C" {
// 0x801D3A60
// Returns the count from Settings_ItemIndexInGroup minus one.
s32 Zone_IndexFromId(s32 arg0) {
    return Settings_ItemIndexInGroup(arg0) - 1;
}
}

extern "C" {
s32  rand(void);                                        // 0x80337150

s32  EntityFilter_Passes(u8* p, s32 mode);                      // 0x801B7A4C


extern f32 lbl_805FE658;  // 0x805FE658 (float constant)

extern f32 lbl_805FE65C;  // 0x805FE65C (float constant)

extern f32 lbl_803C6FA0[];  // 0x803C6FA0 (3-float vector)
}

extern "C++" f32 lbl_805FE68C;             // float constant

extern "C++" f32 lbl_805FE690;             // float constant

extern u8 gLevelFlags[];               // 0x80369D60: 0x20 bytes per level, name pointer at +0

extern char lbl_80384390[];            // 0x80384390 (asset path buffer, initially "RW_ASSETS_nolevel")

extern const char lbl_805F8FE8[];      // 0x805F8FE8

extern "C++" void* gTextureCache;       // 0x805FB5A8 (handle passed to TextureDescribe)

extern "C++" void WorldStateInit(u8* w, s32 level);   // 0x80127680 (world_alloc.cpp)

extern "C" {
void TextureDescribe(void* a0, s32 a1);        // 0x80169C6C

void WorldLoadLevelFiles(u8* w, s32 level, const char* dir, const char* name);   // 0x801294CC
}

extern "C" {
// 0x800D885C
// Resets the default vector lbl_803C6FA0.
void fn_800D885C(void) {
    lbl_803C6FA0[0] = lbl_805FE65C;
    lbl_803C6FA0[1] = lbl_805FE658;
    lbl_803C6FA0[2] = lbl_805FE65C;
}

// 0x800D8CB0
// Splits the vector at arg0->[1] into four outputs: x+c1, x-c1 (out 3), z-c2, z+c2.
void fn_800D8CB0(u8* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4) {
    f32* v = *(f32**)(arg0 + 0x4);
    f32 x = v[0];
    f32 z = v[2];
    *arg1 = lbl_805FE68C + x;
    *arg2 = z - lbl_805FE690;
    *arg3 = x - lbl_805FE68C;
    *arg4 = lbl_805FE690 + z;
}
}

// 0x800D8F90
extern "C" f32 fn_800D8F90(u8* a3) {
    f32 numerator = *(f32*)(a3 + 0x1C);
    f32 denominator = *(f32*)(a3 + 0x20);
    return numerator / denominator;
}

extern "C" {
// 0x801292D4
// Teardown: if the flag byte at +0x4 is set, run the cleanup routine, then free if del > 0.
u8* World_Delete(u8* p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x4) != 0) {
            World_Teardown(p);
        }
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80129334
// Loads the level: world reset with a "World::Reset waiting..." scoped lock, builds the asset
// path buffer ("RW_ASSETS_%s") and the "levels\%s\\" name, and hands over to WorldLoadLevelFiles with the
// "Streams\\" directory. Always returns 1.
BOOL World_LoadLevel(void* world, u8 level) {
    u8* w = (u8*)world;
    u8 lock[0x8];   // scoped lock object (0x10-byte window on the stack in the original)
    char path[0x80];
    ScopedLockCtor(lock);
    const char* name = *(const char**)(gLevelFlags + (level & 0xFF) * 0x20);
    SysSprintf(lbl_80384390, "RW_ASSETS_%s", name);
    SysSprintf(path, "%s - %s", name, lbl_805F8FE8);
    if (w[0x120] == 0) WorldStateInit(w, level);
    if (name != NULL) SysSprintf(path, "levels\\%s\\", name);
    if (w[0x120] == 0) TextureDescribe(gTextureCache, 1);
    WorldLoadLevelFiles(w, level, "Streams\\", name);
    ScopedLockDtor(lock, -1);
    return 1;
}
}

// 0x8012A77C
extern "C" void fn_8012A77C(void*, void*) {}

// 0x8012F33C
extern "C" void fn_8012F33C(void*) {}

// 0x80132094
extern "C" void fn_80132094(void) {}

extern "C" {
// 0x801C668C
u8* WaypointRef_Resolve(u8* arg0) {
    s32 loaded = 0;
    if (arg0[0] != 0xFF && ZoneIsLoaded(gWorldState, (s32)arg0[1]) != 0) {
        loaded = 1;
    }
    if (loaded != 0) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (s32)arg0[1] * gZoneResourceSize;
        return *(u8**)(zone + 0xBC) + (s32)arg0[0] * 0x3C;
    }
    return NULL;
}

// Picks the next entry of a list of 4-byte zone references (count at arg1+0x48, array at
// arg1+0x4C) into arg0, honouring the list's selection mode (+0x34: 0/1 sequential, 2 ping-pong,
// 3 random without repeat, 5 fixed, else random). arg2 is the currently used entry (to avoid
// repeating it with two candidates), arg3 a filter passed to EntityFilter_Passes (0 = take all).
// 0x801C6C80
void ZoneRefList_PickNext(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    u8  resA = 0;
    u8  resB = 0;
    u16 resC = 0xFFFF;
    u32 idx[32];  // the original has room for 8 on its stack
    u32 cnt = 0;

    if (*(s32*)(arg1 + 0x48) == 0) {
        *(u16*)(arg0 + 2) = 0xFFFF;
        *(u8*)(arg0 + 1) = 0;
        *(u8*)(arg0 + 0) = 0;
        return;
    }

    if (arg3 == 0) {
        u32 i = 0;
        for (;;) {
            cnt = *(u32*)(arg1 + 0x48);
            if (!(i < cnt)) break;
            idx[i] = i;
            i++;
        }
    } else {
        for (u32 i = 0; i < *(u32*)(arg1 + 0x48); i++) {
            u8* e = *(u8**)(arg1 + 0x4C) + i * 4;
            u8 key[4];
            key[0] = *(u8*)(e + 0);
            key[1] = *(u8*)(e + 1);
            *(u16*)(key + 2) = *(u16*)(e + 2);
            u8* zone = *(u8**)gWorldState;
            u8* p;
            if ((s32)key[1] > *(s32*)(zone + 0x4)) {
                p = NULL;
            } else {
                u8* res = *(u8**)(zone + 0x1A4) + key[1] * gZoneResourceSize;
                if (*(u16*)(key + 2) >= *(u32*)(res + 0xCC)) {
                    p = NULL;
                } else if (WaypointRef_IsValid(key) == 0) {
                    p = NULL;
                } else {
                    u8* res2 = *(u8**)(*(u8**)gWorldState + 0x1A4) + key[1] * gZoneResourceSize;
                    p = *(u8**)(res2 + 0xD0) + *(u16*)(key + 2) * 0x50;
                }
            }
            if (p != NULL && EntityFilter_Passes(p + 4, arg3) != 0) {
                idx[cnt] = i;
                cnt++;
            }
        }
    }

    if (cnt == 0) {
        *(u16*)(arg0 + 2) = resC;
        *(u8*)(arg0 + 1) = resB;
        *(u8*)(arg0 + 0) = resA;
        return;
    }
    if (cnt == 1) {
        u8* e = *(u8**)(arg1 + 0x4C) + idx[0] * 4;
        *(u16*)(arg0 + 2) = *(u16*)(e + 2);
        *(u8*)(arg0 + 1) = *(u8*)(e + 1);
        *(u8*)(arg0 + 0) = *(u8*)(e + 0);
        return;
    }

    // Locate the current entry (arg2) in the list: same zone slot and id, byte 0 ignored.
    u32 total = *(u32*)(arg1 + 0x48);
    u8* arr = *(u8**)(arg1 + 0x4C);
    u8 cur[4];
    cur[0] = *(u8*)(arg2 + 0);
    cur[1] = *(u8*)(arg2 + 1);
    *(u16*)(cur + 2) = *(u16*)(arg2 + 2);
    s32 pos;
    if (WaypointRef_IsValid(cur) == 0) {
        pos = -1;
    } else {
        pos = -1;
        for (u32 i = 0; i < total; i++) {
            u8* e = arr + i * 4;
            if (*(u16*)(cur + 2) == *(u16*)(e + 2) && cur[1] == *(u8*)(e + 1)) {
                pos = (s32)i;
                break;
            }
        }
    }
    if (pos != -1 && *(u32*)(arg1 + 0x48) != cnt) {
        // Translate to the position within the filtered list.
        s32 found = -1;
        for (u32 k = 0; k < cnt; k++) {
            if ((u32)pos == idx[k]) {
                found = (s32)k;
                break;
            }
        }
        pos = found;
    }

    s32 mode = *(s32*)(arg1 + 0x34);
    s32 sel;
    if (cnt == 2 && mode == 0) {
        // Two candidates: take the one that is not current (random when unknown).
        if (pos == -1) {
            sel = (s32)((u32)rand() % cnt);
        } else {
            sel = (s32)(cnt - 1) - pos;
        }
        u8* e = *(u8**)(arg1 + 0x4C) + idx[sel] * 4;
        resC = *(u16*)(e + 2);
        resB = *(u8*)(e + 1);
        resA = *(u8*)(e + 0);
    } else {
        if (mode == 3) {
            // Random without repeat until every entry was used (bit mask at +0x38).
            sel = (s32)((u32)rand() % cnt);
            u32 used = *(u32*)(arg1 + 0x38);
            u32 n = *(u32*)(arg1 + 0x48);
            u32 full = (((n & 0x20) ? 0u : (1u << (n & 31))) - 1u);
            if (used == full) {
                *(u32*)(arg1 + 0x38) = 1u << (idx[sel] & 31);
            } else {
                u32 bit = 1u << (idx[sel] & 31);
                if (!(used & bit)) {
                    *(u32*)(arg1 + 0x38) = used | bit;
                } else {
                    s32 s = sel + 1;
                    if (s >= (s32)cnt) s = 0;
                    while (s != sel && (*(u32*)(arg1 + 0x38) & (1u << (idx[s] & 31)))) {
                        s++;
                        if (s >= (s32)cnt) s = 0;
                    }
                    if (!(*(u32*)(arg1 + 0x38) & (1u << (idx[s] & 31)))) {
                        sel = s;
                    }
                    *(u32*)(arg1 + 0x38) = *(u32*)(arg1 + 0x38) | (1u << (idx[sel] & 31));
                }
            }
        } else if (mode > 3) {
            if (mode == 5) {
                sel = *(s32*)(arg1 + 0x38);
            } else {
                sel = (s32)((u32)rand() % cnt);
            }
        } else if (mode >= 2) {
            // Ping-pong through the list (direction flag at +0x3A, position at +0x38).
            if (*(u16*)(arg1 + 0x3A) == 0) {
                u16 curPos = *(u16*)(arg1 + 0x38);
                sel = curPos + 1;
                if (sel >= (s32)cnt) {
                    sel = curPos - 1;
                    *(u16*)(arg1 + 0x3A) = 1;
                }
            } else {
                sel = *(u16*)(arg1 + 0x38) - 1;
                if (sel < 0) {
                    sel = 1;
                    *(u16*)(arg1 + 0x3A) = 0;
                }
            }
            *(u16*)(arg1 + 0x38) = (u16)sel;
        } else if (mode >= 0) {
            // Sequential, forwards or backwards by the flag at +0x3A.
            if (*(u16*)(arg1 + 0x3A) == 0) {
                sel = *(u16*)(arg1 + 0x38) + 1;
                if (sel >= (s32)cnt) sel = 0;
            } else {
                sel = *(u16*)(arg1 + 0x38) - 1;
                if (sel < 0) sel = (s32)cnt - 1;
            }
            *(u16*)(arg1 + 0x38) = (u16)idx[sel];
        } else {
            sel = (s32)((u32)rand() % cnt);
        }
        u8* e = *(u8**)(arg1 + 0x4C) + idx[sel] * 4;
        resC = *(u16*)(e + 2);
        resB = *(u8*)(e + 1);
        resA = *(u8*)(e + 0);
    }
    *(u16*)(arg0 + 2) = resC;
    *(u8*)(arg0 + 1) = resB;
    *(u8*)(arg0 + 0) = resA;
}
}

extern "C" {
// 0x80133D74
// Returns 1 when arg1's record (+0x18) is the current zone's record or is found in the zone's 0x54-byte list.
s32 Zone_HasRecord(u8* arg0, u8* arg1) {
    s32 found = 0;
    u8* zone = *(u8**)(arg0 + 0xE0);
    u8* t = *(u8**)(*(u8**)(gScriptCtx + 0x8) + 0x2C0);

    if (t != NULL) {
        u8* ent = *(u8**)(t + 0x4);
        u32 zi = *(u16*)(ent + 0x30);
        zone = *(u8**)((*(u8**)gWorldState) + 0x1A4) + zi * gZoneResourceSize;
    }
    if (zone != NULL && *(s32*)(zone + 0x18) == *(s32*)(arg1 + 0x18)) {
        found = 1;
    } else if (zone != NULL) {
        s32 i = 0;
        s32 off = 0;
        while (i < *(s32*)((u8*)GetGlobalSettings() + 0x34)) {
            s32 list = *(s32*)(zone + 0x114);
            if (*(s32*)(arg1 + 0x18) == *(s32*)(list + off) && (*(u32*)(list + off + 0x4) & 1) != 0) {
                found = 1;
                break;
            }
            off += 0x54;
            i += 1;
        }
    }
    return found;
}
}

extern "C" u8* fn_801DFF3C(u8*, u32, s32);

extern "C" s32 LevelVars_GetInt(u8*, u32);

// 0x80106C9C
void Level_SetInt(u32 a3, s32 a4) {  // lint:ok callers ignore the result of fn_801DFF3C
    fn_801DFF3C(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106CB4
s32 Level_GetInt(u32 a3) {
    return LevelVars_GetInt(gGame + 0x6C8, (s32)a3);
}

extern "C" {
void NodePool_ForEachFree(u8* a, void* fn, u8* entry);                           // 0x801EBC74

s32  NodePool_ForEachUsed(u8* a, void* fn, s32 entry);                           // 0x801EBBE0
}

typedef s32 (*VCallS32)(u8*);

typedef u8* (*VCallPtr)(u8*);

extern "C" {
void* memcpy(void* d, const void* s, u32 n);

void     fn_80137684(u8* world, s32 slot);                       // 0x80137684
}

typedef void (*VFn)(void* self, ...);

extern "C" {
void* TaskList_FindByKey(void* p, u32 hash, s32 size);  // 0x801E9D18

s32 TaskList_RemoveHandle(void* list, void* handle);       // 0x801E9678
}

// ---- Ray (segment) vs triangle-tree query shared by TriTree_SegmentQuery / TriTree_SegmentQueryTwoSided ----
//
// shape: +0x08 node count, +0x18 vertex array (12-byte vec3), +0x1C u32 triangle-info table,
// +0x20 node array. A node holds its box (min xyz at +0, max xyz at +0x10), a word at +0xC (top bit
// set: leaf, the low 31 bits are the byte offset of the triangle list in the node array; clear:
// inner, +0xC is the offset of the first child) and a word at +0x1C (leaf: triangle count; inner:
// offset of the second child, pushed on a stack). Triangles are 8 bytes: three u16 vertex indices
// and a u16 index into the info table. The query callback gets the hit record (segment start/end,
// t at +0x18, info pointer at +0x1C, normal pointer at +0x20, vertex pointers at +0x24..+0x2C)
// and the caller's query record; returning 0 stops the search.
typedef s32 (*SegQueryCb)(u8* hit, u8* query);

extern "C" {
extern f32 lbl_805FF5C0;    // 0x805FF5C0 (0.0)

extern f32 lbl_805FF5C4;    // 0x805FF5C4 (1.0)

void      WaypointPathTask_SetSpeed(u8* p, f32 v);

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;   // "FollowWaypointPath"

void   PauseAnim_Init(u8* p, s32 a, const f32* v3, s32 b, const f32* v4, f32 f);   // 0x801EB568

s32 PauseAnim_Callback(u8* arg0, u8* arg1);                                             // 0x801EB5B0 (animation callback)
}

static const u32 kHashPause              = 0x20CE505Du;   // "PAUSe"

static const u32 kHashWaypointAnim       = 0x9028DA4Eu;

extern "C" {
s32 WPADProbe(s32 chan, u32* out);

s32 fn_80272B64(s32 chan, u8* out);

extern u8 lbl_803C7370[];  // 0x803C7370 (3-float record)

extern f32 lbl_805FEBD0;  // 0x805FEBD0 (float constant)

extern f32 lbl_805FEBD4;  // 0x805FEBD4 (float constant)

extern u8 lbl_803E9FB8[];  // 0x803E9FB8 (vec3 global)
}

extern u8 gSpecialCameraSlerping;                // 0x805FB1A1

extern u8* gEventTargetList;               // 0x805FB2E8 (marker state record)

extern "C" {
void* WorldFindLocator(u8* world, u32 hash);   // 0x8012AA50

void* World_FindEntityType16(void);                   // 0x800E60BC

u8* fn_800E5684(u8* p);                     // 0x800E5684

u8* World_FindObjectKind15(u32 a0);                   // 0x800E4D7C

void ExplorationMarkers_Reset(void);  // 0x80125F68

f32 PathRing_GetElapsed(u8* p);   // 0x8010C194
}

extern "C" void World_InitZoneSlot(u8*, s32, s32);

// Slab test of the segment (origin + t*dir, t in 0..1) against a node box; dir components all
// non-zero (inv = 1/dir).
static s32 SegHitsBox(const f32* o, const f32* inv, const u8* node) {
    f32 b0x = (*(f32*)(node + 0x0) - o[0]) * inv[0];
    f32 b1x = (*(f32*)(node + 0x10) - o[0]) * inv[0];
    f32 b0y = (*(f32*)(node + 0x4) - o[1]) * inv[1];
    f32 b1y = (*(f32*)(node + 0x14) - o[1]) * inv[1];
    f32 b0z = (*(f32*)(node + 0x8) - o[2]) * inv[2];
    f32 b1z = (*(f32*)(node + 0x18) - o[2]) * inv[2];
    f32 minx = (b0x >= b1x) ? b1x : b0x;
    f32 miny = (b0y >= b1y) ? b1y : b0y;
    f32 minz = (b0z >= b1z) ? b1z : b0z;
    f32 maxx = (b0x <= b1x) ? b1x : b0x;
    f32 maxy = (b0y <= b1y) ? b1y : b0y;
    f32 maxz = (b0z <= b1z) ? b1z : b0z;
    if (minx <= 1.0f && miny <= 1.0f && minz <= 1.0f) {
        if (maxx >= 0.0f && maxy >= 0.0f && maxz >= 0.0f) return 1;
    }
    return 0;
}

// Normalises (x, y, z) into out; the zero vector stays zero. (The original uses frsqrte plus two
// Newton steps.)
static void NormalizeInto(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 r = (f32)(1.0 / sqrt((f64)len2));
        out[0] = x * r;
        out[1] = y * r;
        out[2] = z * r;
    }
}

// Fills the hit record for triangle tri (t = hit parameter, n = unit normal) and calls the query
// callback. Returns the callback result.
static s32 ReportHit(u8* shape, const u8* tri, f32* seg, f32 t, f32* n, SegQueryCb cb, u8* query) {
    u8 hit[0x40];
    f32* h = (f32*)hit;
    h[0] = seg[0];
    h[1] = seg[1];
    h[2] = seg[2];
    h[3] = seg[3];
    h[4] = seg[4];
    h[5] = seg[5];
    h[6] = t;
    u8* verts = *(u8**)(shape + 0x18);
    u8* info = *(u8**)(shape + 0x1C);
    // The original stores 32-bit pointers at these offsets; they overlap on x64.
    *(u8**)(hit + 0x1C) = info + *(u16*)(tri + 6) * 4;
    *(f32**)(hit + 0x20) = n;
    *(u8**)(hit + 0x24) = verts + *(u16*)(tri + 0) * 0xC;
    *(u8**)(hit + 0x28) = verts + *(u16*)(tri + 2) * 0xC;
    *(u8**)(hit + 0x2C) = verts + *(u16*)(tri + 4) * 0xC;
    return cb(hit, query);
}

extern "C" {
// Table entry for the waypoint record at node+0x7C (NULL when the id is not in the table).
static u8* WaypointTableEntry(u8* node) {
    u16 id = *(u16*)(node + 0x7C);
    u16 key = id;
    u8* table = gTaskTable;
    if (!Task_IsValidId(table, &key)) {
        return NULL;
    }
    return table + (((s32)id << 7) & 0x7F80);
}

// sum of the 13 global-settings counters at +0x34..+0x64 (all s32)
static s32 SettingsFighterTotal(void) {
    s32 a = *(s32*)(GetGlobalSettings() + 0x4c);
    s32 b = *(s32*)(GetGlobalSettings() + 0x34);
    s32 c = *(s32*)(GetGlobalSettings() + 0x50);
    b += a;
    a = *(s32*)(GetGlobalSettings() + 0x54);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x58);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x5c);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x60);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x64);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x38);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x3c);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x40);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x44);
    b = c + b;
    s32 d = *(s32*)(GetGlobalSettings() + 0x48);
    return d + (a + b);
}
}

extern "C" {
// 0x8000C314
void fn_8000C314(u8* arg0) {
    u32 sp8;
    u8 sp10[0x18];   // WPADInfo

    sp8 = 0;
    if (WPADProbe(0, &sp8) == 0 && fn_80272B64(0, sp10) == 0 && *(u32*)(sp10 + 0xC) != 0) {
        *(s32*)(arg0 + 0x154) = 1;
    }
}

// 0x8003DA7C
// Walks the world param list and bumps each entry's value at +8 to (id + 1) when the id at +0xC
// lies within the global settings' summed count ranges.
void fn_8003DA7C(void) {
    s32 i = 0;
    s32 off = 0;
    u8* list = **(u8***)(GetWorldParams() + 0x8);   // the level header: part list at +0x44, count +0x48
    while (i < *(s32*)(list + 0x48) && *(s32*)(*(u8**)(list + 0x44) + off) != 0) {
        u32 id = *(u32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0xC) & 0xFFFF;
        if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= (s32)id) {
            s32 a = *(s32*)(GetGlobalSettings() + 0x68);
            s32 b = *(s32*)(GetGlobalSettings() + 0x7C);
            s32 c = *(s32*)(GetGlobalSettings() + 0x6C);
            s32 d = *(s32*)(GetGlobalSettings() + 0x70);
            s32 e = *(s32*)(GetGlobalSettings() + 0x74);
            s32 f = *(s32*)(GetGlobalSettings() + 0x78);
            if ((s32)id <= f + (e + (d + (c + (b + a))))) {
                *(s32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0x8) = id + 1;
            }
        }
        off += 4;
        i++;
    }
}

// 0x8004CEE8
// For every slot 0..total (total = sum of the settings counters), finds the zone assigned to it
// (slot == total -> zone 0; else the +0xB0 table entry when its kind is 6) and calls virtual
// +0x18 on each of that zone's entities flagged 0x2000 with a non-zero low-2-bit mask.
void fn_8004CEE8(void* arg) {
    for (s32 i = 0; i < SettingsFighterTotal() + 1; i++) {
        s32 zone = -1;
        if (i == SettingsFighterTotal()) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xb0) + i * 0x30;
            if (*(s32*)(e + 4) == 6) zone = *(s32*)(e + 8);
        }
        if (zone < 0) continue;
        u8* zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize;
        s32 n = *(s32*)(zr + 0x94) + *(s32*)(zr + 0x98);
        for (s32 k = 0; k < n; k++) {
            zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize;
            s32 split = *(s32*)(zr + 0x94);
            u8* ent;
            u8* rec;
            if (k < split) {
                ent = *(u8**)(*(u8**)(zr + 0x120) + k * 4);
                rec = *(u8**)(zr + 0x8c) + k * 0x40;
            } else {
                s32 m = k - split;
                ent = *(u8**)(*(u8**)(zr + 0x12c) + m * 4);
                rec = *(u8**)(zr + 0x90) + m * 0x40;
            }
            if ((*(u32*)(rec + 0x1c) & 0x2000) && (*(u32*)(rec + 0x20) & 3) && ent != NULL)
                (*(void (**)(u8*, void*))(*(u8**)ent + 0x18))(ent, arg);
        }
    }
}
}

// 0x800C4488
extern "C" f32 ExWorldWireTrack_GetDistance(u8* a3) {
    return PathRing_GetElapsed(a3 + 0xD8);
}

extern "C" {
// 0x800D8100
// Copies the world's value at +0x1F4 into the record at +0x44.
void fn_800D8100(u8* rec) {
    *(s32*)(rec + 0x44) = *(s32*)(*(u8**)gWorldState + 0x1F4);
}

// 0x801070FC
void fn_801070FC(void) {
    *(f32*)(lbl_803C7370 + 0x0) = lbl_805FEBD0;
    *(f32*)(lbl_803C7370 + 0x4) = lbl_805FEBD4;
    *(f32*)(lbl_803C7370 + 0x8) = lbl_805FEBD0;
}
}

// 0x8010711C
extern "C" void fn_8010711C(void) {}

extern "C" {
// 0x80107120
// Reads the world's +0x24 count; the entity sync loop that follows it is unreachable in the
// original (the branch skips it), so nothing else happens.
void fn_80107120(void) {
    u8* world = *(u8**)gWorldState;
    s32 count = *(s32*)(world + 0x24);

    (void)count;
}

// 0x801260C8
// Rebuilds the marker state on entering exploration: finds the two locators (hashes 0x834C7963,
// 0xAAE1A370), repositions the camera/player objects on the first, and collects the active
// world objects of both zones (flag 0x10, or 0x40 with a nonzero field at +0x80) into the list at +0.
void ExplorationMarkers_Rebuild(void) {
    ExplorationMarkers_Reset();
    if (WorldGetPhase(gGame + 0xD5F0) != 1) return;
    BOOL found = 0;
    u8* st = gEventTargetList;
    *(void**)(st + *(s32*)(st + 0x114) * 8 + 0x118) = WorldFindLocator((u8*)gWorldState, 0x834C7963u);
    st = gEventTargetList;
    *(void**)(st + *(s32*)(st + 0x114) * 8 + 0x11C) = WorldFindLocator((u8*)gWorldState, 0xAAE1A370u);
    s32 n = *(s32*)(gEventTargetList + 0x114);
    u8* rec = gEventTargetList + n * 8;
    if (*(void**)(rec + 0x118) != NULL && *(void**)(rec + 0x11C) != NULL) {
        found = 1;
        *(s32*)(gEventTargetList + 0x114) = n + 1;
    }
    if (found) {
        u8* cam = *(u8**)(gScriptCtx + 0x4);
        (*(void (**)(void*, s32))(*(u8**)cam + 0x50))(cam, 0);
        u8* obj = (u8*)World_FindEntityType16();
        if (obj != NULL) {
            obj[0x54] = 1;
            u8* other = World_FindObjectKind15((u32)(uintptr_t)fn_800E5684(obj))  /* lint:ok r3 passthrough */;
            if (other != NULL) other[0x54] = 0;
            cam = *(u8**)(gScriptCtx + 0x4);
            (*(void (**)(void*))(*(u8**)cam + 0x10))(cam);
        }
        u8* loc = *(u8**)(gEventTargetList + *(s32*)(gEventTargetList + 0x110) * 8 + 0x118);
        cam = *(u8**)(gScriptCtx + 0x4);
        (*(void (**)(void*, void*))(*(u8**)cam + 0x1C))(cam, loc + 0x8);
        u8* o2 = *(u8**)(gScriptCtx + 0x8);
        (*(void (**)(void*, f32))(*(u8**)o2 + 0x98))(o2, 0.0f);
        gSpecialCameraSlerping = 0;
        o2 = *(u8**)(gScriptCtx + 0x8);
        (*(void (**)(void*, f32))(*(u8**)o2 + 0x30))(o2, 0.0f);
    }
    for (s32 z = 0; z < 2; z++) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
        s32 count = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
        for (s32 k = 0; k < count; k++) {
            zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
            s32 first = *(s32*)(zone + 0x94);
            u8* v;
            if (k < first) {
                v = (*(u8***)(zone + 0x120))[k];
            } else {
                v = (*(u8***)(zone + 0x12C))[k - first];
            }
            if (v == NULL) continue;
            u32 fl = *(u32*)(*(u8**)(v + 0x4) + 0x1C);
            if ((fl & 0x10) || ((fl & 0x40) && ((*(u32*)(v + 0x80) >> 27) & 0xF))) {
                s32 c = *(s32*)(gEventTargetList + 0x100);
                ((u8**)gEventTargetList)[c] = v;
                *(s32*)(gEventTargetList + 0x100) = c + 1;
            }
        }
    }
}

// 0x80128318
// Calls the object's vtable slot 0x40 and returns 1.
s32 fn_80128318(void* ent, s32 zone, s32 arg) {
    (*(VFn*)(*(u8**)ent + 0x40))(ent);
    return 1;
}

// 0x8012847C
// Detaches the object from its owner: when bit 2 of arg1 is set and the owner's vtable call
// at +0xC succeeds, clears bit 1 in the returned sub-object's +0x8. Then clears arg1 bits
// in the flags at +0x20 of the object at +0x4.
void fn_8012847C(u8* arg0, u32 arg1) {
    if (arg1 & 2) {
        if ((*(VCallS32*)(*(u8**)arg0 + 0xC))(arg0) != 0) {
            u8* sub = (*(VCallPtr*)(*(u8**)arg0 + 0xC))(arg0);
            *(u32*)(sub + 0x8) &= ~2u;
        }
    }
    {
        u8* obj = *(u8**)(arg0 + 0x4);
        *(u32*)(obj + 0x20) &= ~arg1;
    }
}
}

// 0x80131A18
extern "C" void fn_80131A18(u8* a3, s32 a4, s32 a5) { World_InitZoneSlot(a3, a4, a5); }

extern "C" {
// 0x80131A1C
// Thin wrapper: tail-calls fn_80137684 with the same arguments.
void fn_80131A1C(u8* world, s32 slot) {
    return fn_80137684(world, slot);
}

// 0x80132FE4
// For each of the three slots: when a source entry is present, creates an entry from the
// matching record (fn_80138864), copies its fields, and copies the source data block into the
// buffer the entry points to, sized by the global settings.
void fn_80132FE4(u8* arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        u8* src = *(u8**)(arg0 + i * 4 + 0x14);
        u8* rec = arg0 + i * 0x30;

        if (src != 0) {
            u8* dst = fn_80138864(arg0, Zone_IndexFromId(*(s32*)(src + 0x18)));
            u8* gs;

            *(s32*)(dst + 0x0) = *(s32*)(rec + 0x20);
            *(s32*)(dst + 0x4) = *(s32*)(rec + 0x24);
            *(s32*)(dst + 0x8) = *(s32*)(rec + 0x28);
            *(s32*)(dst + 0xC) = *(s32*)(rec + 0x2C);
            *(s32*)(dst + 0x10) = *(s32*)(rec + 0x30);
            *(f32*)(dst + 0x14) = *(f32*)(rec + 0x34);
            *(u16*)(dst + 0x18) = *(u16*)(rec + 0x38);
            *(s32*)(dst + 0x1C) = *(s32*)(rec + 0x3C);
            *(s32*)(dst + 0x20) = *(s32*)(rec + 0x40);
            *(s32*)(dst + 0x24) = *(s32*)(rec + 0x44);
            *(void**)(dst + 0x28) = *(void**)(rec + 0x48);
            *(s32*)(dst + 0x2C) = *(s32*)(rec + 0x4C);
            gs = GetGlobalSettings();
            memcpy(*(void**)(dst + 0x28), src, *(s32*)(gs + 0x34) * 0x54 + 0x148);
        }
    }
}

// 0x80133A64
// Resets the global vec3 to (0, 1, 0).
void fn_80133A64(void) {
    *(f32*)(lbl_803E9FB8 + 0x0) = 0.0f;
    *(f32*)(lbl_803E9FB8 + 0x4) = 1.0f;
    *(f32*)(lbl_803E9FB8 + 0x8) = 0.0f;
}
}

// 0x80135220
extern "C" void fn_80135220(void) {}

extern "C" {
// 0x8016B898
// Slab test of a ray (origin, direction) against a box (min, max): returns 1 when the ray
// overlaps the box within t in [0, 1].
s32 fn_8016B898(f32* arg0, f32* arg1, f32* arg2, f32* arg3) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 d = arg1[i];
        f32 o = arg0[i];

        if (lbl_805FF5C0 == d) {
            if (o < arg2[i]) {
                return 0;
            }
            if (o > arg3[i]) {
                return 0;
            }
        } else {
            f32 inv = lbl_805FF5C4 / d;
            f32 a = (arg3[i] - o) * inv;
            f32 b = (arg2[i] - o) * inv;
            f32 tmin = (b < a) ? b : a;
            f32 tmax = (b > a) ? b : a;

            if (tmin > lbl_805FF5C4) {
                return 0;
            }
            if (tmax < lbl_805FF5C0) {
                return 0;
            }
        }
    }
    return 1;
}

// 0x8016BB04
// Segment a->b against the triangle tree (back-face culled, barycentric tolerance 0): walks the box
// tree depth first; every triangle the segment crosses (front side only, det > 1e-8) is reported
// to cb(hit, q). Stops when cb returns 0.
void TriTree_SegmentQuery(u8* shape, f32* a, f32* b, void* cbp, u8* q) {
    SegQueryCb cb = (SegQueryCb)cbp;
    if (*(s32*)(shape + 0x8) <= 0) return;

    f32 o[3] = { a[0], a[1], a[2] };
    f32 d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    f32 seg[6] = { a[0], a[1], a[2], b[0], b[1], b[2] };
    f32 inv[3];
    s32 hasDir = 0;
    if (d[0] != 0.0f && d[1] != 0.0f && d[2] != 0.0f) hasDir = 1;
    if (hasDir) {
        inv[0] = 1.0f / d[0];
        inv[1] = 1.0f / d[1];
        inv[2] = 1.0f / d[2];
    } else {
        inv[0] = 0.0f;
        inv[1] = 0.0f;
        inv[2] = 0.0f;
    }

    s32 stack[64];
    s32* top = stack;
    s32 off = 0;
    for (;;) {
        u8* nodes = *(u8**)(shape + 0x20);
        u8* node = nodes + off;
        f32 nmin[3] = { *(f32*)(node + 0x0), *(f32*)(node + 0x4), *(f32*)(node + 0x8) };
        f32 nmax[3] = { *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
        s32 hit;
        if (!hasDir) {
            hit = fn_8016B898(o, d, nmin, nmax);
        } else {
            hit = SegHitsBox(o, inv, node);
        }
        if (hit != 0) {
            u32 w = *(u32*)(node + 0xC);
            if (!(w & 0x80000000u)) {
                *top++ = *(s32*)(node + 0x1C);
                off = (s32)w;
                continue;
            }
            s32 count = *(s32*)(node + 0x1C);
            u8* tri = nodes + (w & 0x7FFFFFFF);
            do {
                u8* verts = *(u8**)(shape + 0x18);
                f32* p0 = (f32*)(verts + *(u16*)(tri + 0) * 0xC);
                f32* p1 = (f32*)(verts + *(u16*)(tri + 4) * 0xC);
                f32* p2 = (f32*)(verts + *(u16*)(tri + 2) * 0xC);
                // e1 = p1 - p0, e2 = p2 - p0, qv = d x e1, det = e2 . qv
                f32 e1x = p1[0] - p0[0], e1y = p1[1] - p0[1], e1z = p1[2] - p0[2];
                f32 e2x = p2[0] - p0[0], e2y = p2[1] - p0[1], e2z = p2[2] - p0[2];
                f32 qx = d[1] * e1z - d[2] * e1y;
                f32 qy = d[2] * e1x - d[0] * e1z;
                f32 qz = d[0] * e1y - d[1] * e1x;
                f32 det = e2z * qz + (e2x * qx + e2y * qy);
                if (det > 1e-8f) {
                    f32 tol = det * 1e-5f;
                    f32 sx = o[0] - p0[0], sy = o[1] - p0[1], sz = o[2] - p0[2];
                    f32 u = sz * qz + (sx * qx + sy * qy);
                    if (u >= -tol && u <= det + tol) {
                        f32 rx = sy * e2z - sz * e2y;
                        f32 ry = sz * e2x - sx * e2z;
                        f32 rz = sx * e2y - sy * e2x;
                        f32 v = d[2] * rz + (d[0] * rx + d[1] * ry);
                        if (v >= -tol && u + v <= det + tol) {
                            f32 t = (e1z * rz + (e1x * rx + e1y * ry)) * (1.0f / det);
                            if (t >= 0.0f && t <= 1.0f) {
                                f32 nx = e2y * e1z - e2z * e1y;
                                f32 ny = e2z * e1x - e2x * e1z;
                                f32 nz = e2x * e1y - e2y * e1x;
                                f32 n[3];
                                NormalizeInto(n, nx, ny, nz);
                                if (ReportHit(shape, tri, seg, t, n, cb, q) == 0) return;
                            }
                        }
                    }
                }
                tri += 8;
            } while (--count > 0);
        }
        if (top <= stack) return;
        off = *--top;
    }
}

// 0x8016C2AC
// Same query as TriTree_SegmentQuery but two-sided: uses 1/det so back faces are reported too (det only has
// to be non-zero) and a barycentric tolerance of 1e-5.
void TriTree_SegmentQueryTwoSided(u8* shape, f32* a, f32* b, void* cbp, u8* q) {
    SegQueryCb cb = (SegQueryCb)cbp;
    if (*(s32*)(shape + 0x8) <= 0) return;

    f32 o[3] = { a[0], a[1], a[2] };
    f32 d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    f32 seg[6] = { a[0], a[1], a[2], b[0], b[1], b[2] };
    f32 inv[3];
    s32 hasDir = 0;
    if (d[0] != 0.0f && d[1] != 0.0f && d[2] != 0.0f) hasDir = 1;
    if (hasDir) {
        inv[0] = 1.0f / d[0];
        inv[1] = 1.0f / d[1];
        inv[2] = 1.0f / d[2];
    } else {
        inv[0] = 0.0f;
        inv[1] = 0.0f;
        inv[2] = 0.0f;
    }

    s32 stack[64];
    s32* top = stack;
    s32 off = 0;
    for (;;) {
        u8* nodes = *(u8**)(shape + 0x20);
        u8* node = nodes + off;
        f32 nmin[3] = { *(f32*)(node + 0x0), *(f32*)(node + 0x4), *(f32*)(node + 0x8) };
        f32 nmax[3] = { *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
        s32 hit;
        if (!hasDir) {
            hit = fn_8016B898(o, d, nmin, nmax);
        } else {
            hit = SegHitsBox(o, inv, node);
        }
        if (hit != 0) {
            u32 w = *(u32*)(node + 0xC);
            if (!(w & 0x80000000u)) {
                *top++ = *(s32*)(node + 0x1C);
                off = (s32)w;
                continue;
            }
            s32 count = *(s32*)(node + 0x1C);
            u8* tri = nodes + (w & 0x7FFFFFFF);
            do {
                u8* verts = *(u8**)(shape + 0x18);
                f32* p0 = (f32*)(verts + *(u16*)(tri + 0) * 0xC);
                f32* p1 = (f32*)(verts + *(u16*)(tri + 4) * 0xC);
                f32* p2 = (f32*)(verts + *(u16*)(tri + 2) * 0xC);
                f32 e1x = p1[0] - p0[0], e1y = p1[1] - p0[1], e1z = p1[2] - p0[2];
                f32 e2x = p2[0] - p0[0], e2y = p2[1] - p0[1], e2z = p2[2] - p0[2];
                f32 qx = d[1] * e1z - d[2] * e1y;
                f32 qy = d[2] * e1x - d[0] * e1z;
                f32 qz = d[0] * e1y - d[1] * e1x;
                f32 det = e2z * qz + (e2x * qx + e2y * qy);
                f32 invDet;
                if (det == 0.0f) {
                    invDet = 0.0f;
                } else {
                    invDet = 1.0f / det;
                }
                if (invDet != 0.0f) {
                    f32 sx = o[0] - p0[0], sy = o[1] - p0[1], sz = o[2] - p0[2];
                    f32 u = (sz * qz + (sx * qx + sy * qy)) * invDet;
                    if (u >= -0.00001f && u <= 1.00001f) {
                        f32 rx = sy * e2z - sz * e2y;
                        f32 ry = sz * e2x - sx * e2z;
                        f32 rz = sx * e2y - sy * e2x;
                        f32 v = (d[2] * rz + (d[0] * rx + d[1] * ry)) * invDet;
                        if (v >= -0.00001f && u + v <= 1.00001f) {
                            f32 t = (e1z * rz + (e1x * rx + e1y * ry)) * invDet;
                            if (t >= 0.0f && t <= 1.0f) {
                                f32 nx = e2y * e1z - e2z * e1y;
                                f32 ny = e2z * e1x - e2x * e1z;
                                f32 nz = e2x * e1y - e2y * e1x;
                                f32 n[3];
                                NormalizeInto(n, nx, ny, nz);
                                if (ReportHit(shape, tri, seg, t, n, cb, q) == 0) return;
                            }
                        }
                    }
                }
                tri += 8;
            } while (--count > 0);
        }
        if (top <= stack) return;
        off = *--top;
    }
}

// 0x801B8A68
// Sets the speed a1 on the waypoint path found under object a0 (two-level lookup).
void SetWaypointPathSpeed(void* a0, f32 a1) {
    u8* node = (u8*)TaskList_FindByKey((u8*)a0 + 0xFC, kHashFollowWaypointPath, 0x70);
    if (node == NULL) {
        return;
    }
    u8* entry = WaypointTableEntry(node);
    node = (u8*)TaskList_FindByKey(entry, 0x9028DA4Eu, 0x78);
    if (node != NULL) {
        u8* entry2 = WaypointTableEntry(node);
        WaypointPathTask_SetSpeed(entry2, a1);
    }
}

// 0x801B8B3C
// Pauses the FollowWaypointPath animation of the object: finds its slot, queues the PAUSe
// handle, then fills a fresh animation record from the object's position and orientation and
// runs TaskList_AddHead on it, then sets bits 0x10000000, 0x8000 and 0x4000 in the flags at def+0x20.
void PauseFollowingWaypointPath(void* a0, f32 a1) {
    u8* obj = (u8*)a0;
    u8* follow = (u8*)TaskList_FindByKey(obj + 0xFC, kHashFollowWaypointPath, 0x70);
    if (follow == NULL) return;
    u16 id = *(u16*)(follow + 0x7C);
    u8* tbl = gTaskTable;
    u16 idCopy = id;
    u8* slot;
    if (Task_IsValidId(tbl, &idCopy) != 0) {
        slot = tbl + ((id & 0xFF) << 7);
    } else {
        slot = NULL;
    }
    u8 anim[0x80];
    memset(anim, 0, 0x64);
    *(s32*)(anim + 0x64) = 0;
    *(s32*)(anim + 0x68) = 0;
    *(void**)(anim + 0x6C) = (void*)&PauseAnim_Callback;   // lint:ok callback slot (32-bit on the GC layout)
    *(f32*)(anim + 0x70) = 0.0f;
    *(s32*)(anim + 0x74) = 0;
    *(u16*)(anim + 0x78) = 0xFFFF;
    *(u16*)(anim + 0x7A) = 0xFFFF;
    *(u16*)(anim + 0x7C) = 0xFFFF;
    *(u8*)(anim + 0x7E) = 0;
    *(u8*)(anim + 0x7F) = 0;
    u8* pause = (u8*)TaskList_FindByKey(slot, kHashPause, 0xF8);
    if (pause != NULL) {
        u16 handle = *(u16*)(pause + 0x7C);
        TaskList_RemoveHandle(slot, &handle);
    }
    u8* wp = (u8*)TaskList_FindByKey(slot, kHashWaypointAnim, 0x78);
    if (wp == NULL) return;
    f32 v4[4];
    f32 v3[3];
    u8* def = *(u8**)(obj + 0x4);
    v4[0] = *(f32*)(def + 0xC);
    v4[1] = *(f32*)(def + 0x10);
    v4[2] = *(f32*)(def + 0x14);
    v4[3] = *(f32*)(def + 0x18);
    def = *(u8**)(obj + 0x4);
    v3[0] = *(f32*)(def + 0x0);
    v3[1] = *(f32*)(def + 0x4);
    v3[2] = *(f32*)(def + 0x8);
    PauseAnim_Init(anim, *(s32*)(wp + 0x1C), v3, *(s32*)(wp + 0x2C), v4, a1);
    u8 result[0x10];
    TaskList_AddHead(result, slot, obj, anim);
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
}

// 0x801B8D34
// Looks up the waypoint-path record at +0xFC, finds the matching entry and resumes it.
void ResumeFollowingWaypointPath(void* a0) {
    u8* rec;
    u8* base;
    u8* node;
    u8* item;
    u16 id;
    u16 key;

    rec = (u8*)TaskList_FindByKey((u8*)a0 + 0xFC, 0x80B4120Fu, 0x70);
    if (rec == NULL) return;
    id = *(u16*)(rec + 0x7C);
    base = gTaskTable;
    key = id;
    if (Task_IsValidId(base, &key) != 0) {
        node = base + (((u32)id << 7) & 0x7F80);
    } else {
        node = NULL;
    }
    item = (u8*)TaskList_FindByKey(node, 0x20CE505Du, 0xF8);
    if (item != NULL) {
        u16 key2 = *(u16*)(item + 0x7C);
        TaskList_RemoveHandle(node, &key2);
    }
}

// 0x801D329C
// Maps a global item id onto its 1-based index inside its group. The settings block holds 13
// group sizes (0x34..0x64) and 13 id-range lengths (0x68..0x98). 0x1FF gives -1, 0 gives 0.
s32 Settings_ItemIndexInGroup(s32 id) {
    if (id == 0x1FF) {
        return -1;
    }
    if (id == 0) {
        return 0;
    }
    u8* s = gGlobalSettings;
    s32 idBase = 0;     // sum of the id-range lengths of the earlier groups
    s32 sizeBase = 0;   // sum of the sizes of the earlier groups
    for (s32 i = 0; i < 13; i++) {
        s32 size = *(s32*)(s + 0x34 + i * 4);
        s32 idEnd = idBase + *(s32*)(s + 0x68 + i * 4);
        if (size > 0 && id <= idEnd) {
            return sizeBase + (id - (idBase + 1)) % size + 1;
        }
        idBase = idEnd;
        sizeBase += size;
    }
    return 0;
}

// 0x801DB1AC
// Walks the table at arg0 (count at +4, base pointer at +0, 0x2C-byte entries) and, for every
// entry whose tag is not -1, calls NodePool_ForEachFree and NodePool_ForEachUsed with the script handler of that tag.
void TemplateTable_Teardown(u8* arg0) {
    u32 count = *(u32*)(arg0 + 0x4);
    u8* base = *(u8**)arg0;
    for (u32 i = 0; i < count; i++) {
        u8* entry = base + i * 0x2C;
        s32 tag = *(s32*)(entry + 0xC);
        if (tag != -1) {
            void* fnp = gScriptFuncs[tag].fn;
            NodePool_ForEachFree(*(u8**)(entry + 0x4), fnp, entry);
            NodePool_ForEachUsed(*(u8**)(entry + 0x4), fnp, (s32)(intptr_t)entry);
        }
    }
}
}

#include "engine/view.h"

extern "C" {
extern u8   lbl_80375E08[];     // 0x80375E08 (stream writer slots: +0 u16, +4 u32, +8 f32)
}

// Stream writer slots in lbl_80375E08 (called with the stream cursor pointer).
typedef void (*WrU16Fn)(u8** s, u32 v);

typedef void (*WrU32Fn)(u8** s, u32 v);

typedef void (*WrF32Fn)(u8** s, f32 v);

#define WR_U16(s, v) (*(WrU16Fn*)(lbl_80375E08 + 0x0))((s), (v))

#define WR_U32(s, v) (*(WrU32Fn*)(lbl_80375E08 + 0x4))((s), (v))

#define WR_F32(s, v) (*(WrF32Fn*)(lbl_80375E08 + 0x8))((s), (v))

extern "C" {
void fn_8018A3E4(void* blk);                               // 0x8018A3E4

void fn_8018C8EC(void* blk);                               // 0x8018C8EC

void fn_801B432C(void* blk);                               // 0x801B432C

void fn_801BB3CC(void* blk);                               // 0x801BB3CC

void fn_801BC868(void* blk);                               // 0x801BC868

void fn_801C37EC(void* blk);                               // 0x801C37EC

void MemPools_Init(void* blk);  // 0x801D2C00

void fn_801D66BC(void* blk);                               // 0x801D66BC

void fn_801E27C8(void* blk);                               // 0x801E27C8

void AsyncFile_InitPools(void* pool);                              // 0x801E47D8

void fn_801E5478(void* pool, void* fn);                    // 0x801E5478

void fn_801E5480(void* pool, void* fn);                    // 0x801E5480

void SirLoader_Startup(void* pool, const char* name, u8* buf, u32 a, u32 size);  // 0x801E54E4

void fn_801EFC74(void* blk);                               // 0x801EFC74

void fn_801ABD50(void* blk);                               // 0x801ABD50

void Bink_UseAxSound(void);                                    // 0x80204478

void fn_80208CF0(void* blk);                               // 0x80208CF0


extern s32 gDefaultSettings[];             // 0x803C44A0 (default settings, 13 words)

extern const char lbl_8035374C[];      // 0x8035374C ("catalog.sir")
}

extern "C++" s32  fn_80014328(void);   // 0x80014328

extern "C++" void AudioUpdateListener(void);    // 0x8001011C

extern "C++" void SysRequestReset(void);        // 0x80010FE8

extern "C++" void DiscErrorHandlerExt(void);    // 0x80010FF0

extern "C++" void WorldDataCreate(WorldParams* params);  // 0x801F0704

extern "C++" LoadedBuffer gBuffer803C73EC, gBuffer803C7404, gBuffer803C741C, gBuffer803C7434,
                          gBuffer803C744C, gBuffer803C7464, gBuffer803C747C;

extern "C" {
extern u8 lbl_803C4D38[];           // 0x803C4D38

extern f32 lbl_805FE638;  // 0x805FE638 (float constant)

extern f32 lbl_803C6FB0[];  // 0x803C6FB0 (3-float vector)

extern Vec3 lbl_803E6A68;                 // 0x803E6A68

extern f32 lbl_805FEC1C;                  // 0x805FEC1C (float constant)

void* fn_80108FB4(void* p, s32 del);                          // 0x80108FB4

void* fn_80108FF4(void* p, s32 del);                          // 0x80108FF4

void* fn_80109034(void* p, s32 del);                          // 0x80109034

void* fn_80109074(void* p, s32 del);                          // 0x80109074

void* fn_801090B4(void* p, s32 del);                          // 0x801090B4

void* fn_801090F4(void* p, s32 del);                          // 0x801090F4

void* fn_80109134(void* p, s32 del);                          // 0x80109134

void* fn_80109174(void* p, s32 del);                          // 0x80109174

extern f32 lbl_803C75A8[];                                    // 0x803C75A8
}

static inline void PutByte(u8** s, u8 v) { *(*s)++ = v; }

static inline u8   GetByte(u8** s) { return *(*s)++; }

static inline u16  GetU16(u8** s) { u16 v = *(u16*)*s; *s += 2; return v; }

static inline u32  GetU32(u8** s) { u32 v = *(u32*)*s; *s += 4; return v; }

static inline f32  GetF32(u8** s) { f32 v = *(f32*)*s; *s += 4; return v; }

extern "C" {
// Sum of the per-category zone counts in the global settings (13 fields), the capacity base
// for every zone table.
static inline s32 ZoneTotal(void) {
    s32 n = *(s32*)(GetGlobalSettings() + 0x80);
    n = *(s32*)(GetGlobalSettings() + 0x68) + n;
    n += *(s32*)(GetGlobalSettings() + 0x84);
    n += *(s32*)(GetGlobalSettings() + 0x88);
    n += *(s32*)(GetGlobalSettings() + 0x8C);
    n += *(s32*)(GetGlobalSettings() + 0x90);
    n += *(s32*)(GetGlobalSettings() + 0x94);
    n += *(s32*)(GetGlobalSettings() + 0x98);
    n += *(s32*)(GetGlobalSettings() + 0x6C);
    n += *(s32*)(GetGlobalSettings() + 0x70);
    n += *(s32*)(GetGlobalSettings() + 0x74);
    n += *(s32*)(GetGlobalSettings() + 0x78);
    n += *(s32*)(GetGlobalSettings() + 0x7C);
    return n;
}
}

extern "C" {
// 0x8000E488
// Boot-time engine setup: builds the global settings block (default record plus fixed values),
// registers a series of small configuration blocks with their setters, initializes the SIR
// loader ("catalog.sir" at MEM2 0x90400000) and allocates the per-zone tables sized from the
// settings (the original also had an ObjAlloc branch for buffer kind 2, never taken here).
void Engine_BootSetup(void) {
    u8* blk = (u8*)MemAllocDefault(0x9C);
    for (u32 i = 0; i < 13; i++) {
        *(s32*)(blk + i * 4) = gDefaultSettings[i];
    }
    *(s32*)(blk + 0x34) = 1;
    *(s32*)(blk + 0x38) = 2;
    *(s32*)(blk + 0x3C) = 2;
    *(s32*)(blk + 0x40) = 2;
    *(s32*)(blk + 0x44) = 2;
    *(s32*)(blk + 0x48) = 2;
    *(s32*)(blk + 0x4C) = 1;
    *(s32*)(blk + 0x50) = 1;
    *(s32*)(blk + 0x54) = 1;
    *(s32*)(blk + 0x58) = 0;
    *(s32*)(blk + 0x5C) = 0;
    *(s32*)(blk + 0x60) = 0;
    *(s32*)(blk + 0x64) = 0;
    *(s32*)(blk + 0x68) = 0x14;
    *(s32*)(blk + 0x6C) = 0x48;
    *(s32*)(blk + 0x70) = 0x3C;
    *(s32*)(blk + 0x74) = 0x78;
    *(s32*)(blk + 0x78) = 0x78;
    *(s32*)(blk + 0x7C) = 0x3C;
    *(s32*)(blk + 0x80) = 0x13;
    *(s32*)(blk + 0x84) = 9;
    *(s32*)(blk + 0x88) = 0xC;
    *(s32*)(blk + 0x8C) = 0;
    *(s32*)(blk + 0x90) = 0;
    *(s32*)(blk + 0x94) = 0;
    *(s32*)(blk + 0x98) = 0;
    MemPools_Init(blk);

    blk = (u8*)MemAllocDefault(0x14);
    *(f32*)(blk + 0x8) = 0.4f;
    *(f32*)(blk + 0xC) = 100.0f;
    *(f32*)(blk + 0x0) = 0.4f;
    *(f32*)(blk + 0x4) = 100.0f;
    *(f32*)(blk + 0x10) = 120000.0f;
    fn_801D66BC(blk);

    blk = (u8*)MemAllocDefault(4);
    *(s32*)blk = 4;
    fn_801E27C8(blk);

    blk = (u8*)MemAllocDefault(2);
    *(u8*)blk = 1;
    fn_8018C8EC(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801EFC74(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801BC868(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801B432C(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801BB3CC(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_8018A3E4(blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x0) = 1;
    *(void**)(blk + 0x8) = (void*)fn_80014328;
    *(u8*)(blk + 0x4) = 0;
    fn_801ABD50(blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x4) = 0xC8;
    *(s32*)(blk + 0x0) = 0x1F4;
    *(void**)(blk + 0x8) = gWorldState;
    WorldDataCreate((WorldParams*)blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x0) = 1;
    *(f32*)(blk + 0x4) = 0.3f;
    *(void**)(blk + 0x8) = (void*)AudioUpdateListener;
    fn_80208CF0(blk);

    blk = (u8*)MemAllocDefault(4);
    *(s32*)blk = 1;
    fn_801C37EC(blk);

    AsyncFile_InitPools(gAsyncFileQueue);
    fn_801E5478(gAsyncFileQueue, (void*)SysRequestReset);
    fn_801E5480(gAsyncFileQueue, (void*)DiscErrorHandlerExt);
    SirLoader_Startup(gSirLoader, lbl_8035374C, (u8*)(uintptr_t)0x90400000u, *(u32*)GetGlobalSettings(), 0x40000);
    Bink_UseAxSound();   // the original also passes gMoviePlayer in r3, which the callee ignores

    // Per-zone tables, each {data, count, kind} with count = zones + 1 and kind 1 (owned).
    s32 n;
    n = ZoneTotal() + 1;
    gBuffer803C73EC.kind = 1;
    gBuffer803C73EC.size = (u32)n;
    gBuffer803C73EC.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C741C.kind = 1;
    gBuffer803C741C.size = (u32)n;
    gBuffer803C741C.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C7434.kind = 1;
    gBuffer803C7434.size = (u32)n;
    gBuffer803C7434.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C744C.kind = 1;
    gBuffer803C744C.size = (u32)n;
    gBuffer803C744C.data = MemAllocDefault((u32)n);

    n = ZoneTotal() + 1;
    gBuffer803C7404.kind = 1;
    gBuffer803C7404.size = (u32)n;
    gBuffer803C7404.data = MemAllocDefault((u32)n << 5);
    memset(gBuffer803C7404.data, 0, gBuffer803C7404.size << 5);

    n = ZoneTotal() + 1;
    gBuffer803C7464.kind = 1;
    gBuffer803C7464.size = (u32)n;
    gBuffer803C7464.data = MemAllocDefault((u32)n * 4);
    memset(gBuffer803C7464.data, 0, gBuffer803C7464.size * 4);

    n = ZoneTotal() + 1;
    gBuffer803C747C.kind = 1;
    gBuffer803C747C.size = (u32)n;
    gBuffer803C747C.data = MemAllocDefault((u32)n * 4);
    memset(gBuffer803C747C.data, 0, gBuffer803C747C.size * 4);
}

// 0x8002C61C
void fn_8002C61C(void) {
    u8* g = lbl_803C4D38;
    *(f32*)(g + 0x0) = lbl_805FCB80;
    *(f32*)(g + 0x4) = lbl_805FCBA0;
    *(f32*)(g + 0x8) = lbl_805FCB80;
}

// 0x800D6AEC
// Resets the default vector lbl_803C6F80.
void fn_800D6AEC(void) {
    lbl_803C6F80[0] = lbl_805FE618;
    lbl_803C6F80[1] = lbl_805FE638;
    lbl_803C6F80[2] = lbl_805FE618;
}

// 0x800D9188
// Resets the default vector lbl_803C6FB0.
void fn_800D9188(void) {
    lbl_803C6FB0[0] = lbl_805FE668;
    lbl_803C6FB0[1] = lbl_805FE66C;
    lbl_803C6FB0[2] = lbl_805FE668;
}

// 0x80108CB4
// Static initializer: sets the global vector (0,1,0), registers the destructors of the static
// objects in gZoneMemory and builds the "PNP0" table at +0xF8 (2 entries of 0x18 bytes, 4 of 0x10).
void fn_80108CB4(void) {
    u8* base = gZoneMemory;
    lbl_803C75A8[0] = 0.0f;
    lbl_803C75A8[1] = 1.0f;
    lbl_803C75A8[2] = 0.0f;
    __register_global_object(base + 0x5C, (void (*)(void*))fn_80108FF4, base + 0x50);
    __register_global_object(base + 0x74, (void (*)(void*))fn_80109134, base + 0x68);
    __register_global_object(base + 0x8C, (void (*)(void*))fn_801090F4, base + 0x80);
    __register_global_object(base + 0xA4, (void (*)(void*))fn_801090B4, base + 0x98);
    __register_global_object(base + 0xBC, (void (*)(void*))fn_80109074, base + 0xB0);
    __register_global_object(base + 0xD4, (void (*)(void*))fn_80109034, base + 0xC8);
    __register_global_object(base + 0xEC, (void (*)(void*))fn_80109174, base + 0xE0);

    u8* t = base + 0xF8;
    *(s32*)(t + 0x40) = 0;
    *(s32*)(t + 0x44) = 0;
    *(s32*)(t + 0x48) = 0;
    *(s32*)(t + 0x4C) = 0;
    // Inlined array-constructor zero fill of t+0x50 .. t+0x80 (unrolled by the compiler).
    for (u8* p = t + 0x50; p < t + 0x80; p += 4) *(s32*)p = 0;

    *(s32*)(t + 0x0) = 0x504E5030;  // "PNP0"
    *(s32*)(t + 0x4) = 2;
    *(s32*)(t + 0x8) = 4;
    *(s32*)(t + 0xC) = 0;
    u8* e = t;
    for (int i = 0; i < 2; i++) {
        *(s32*)(e + 0x10) = 0;
        *(s32*)(e + 0x14) = 0;
        *(s32*)(e + 0x18) = 0;
        *(s32*)(e + 0x1C) = 0;
        *(s32*)(e + 0x20) = 0;
        *(s32*)(e + 0x24) = 0;
        e += 0x18;
    }
    u8* c = t;
    for (u32 i = 0; i < (u32)*(s32*)(t + 0x8); i++) {
        *(s32*)(c + 0x40) = 0;
        *(s32*)(c + 0x44) = 0;
        *(s32*)(c + 0x48) = 0;
        *(s32*)(c + 0x4C) = 0;
        c += 0x10;
    }
    __register_global_object(base + 0x20C, (void (*)(void*))fn_80108FB4, base + 0x200);
}

// 0x8010B14C
void fn_8010B14C(void) {
    lbl_803E6A68.x = lbl_805FEC18;
    lbl_803E6A68.y = lbl_805FEC1C;
    lbl_803E6A68.z = lbl_805FEC18;
}

// 0x8012CD90
// Resets the four flag bytes at +0x120..+0x123 and gives the object two fresh ids from gSirLoader
// (pointer slots at +0x118 and +0x11C).
void fn_8012CD90(u8* arg0) {
    *(u8*)(arg0 + 0x121) = 0;
    *(u8*)(arg0 + 0x120) = 0;
    *(u8*)(arg0 + 0x122) = 0;
    *(u8*)(arg0 + 0x123) = 0;
    *(void**)(arg0 + 0x118) = IdPoolNext(gSirLoader);
    *(void**)(arg0 + 0x11c) = IdPoolNext(gSirLoader);
}

// 0x801787E0
// Reads a record back from the stream cursor *arg1 (the layout PassParams_Write writes): the state
// word, three 3-float groups (the last two get an implicit w = 1.0f), eight 0x18-byte sub-records
// and the trailing parameter block.
void PassParams_Read(u8* arg0, u8** arg1) {
    *(u32*)(arg0 + 0x54) = GetU32(arg1);
    *(f32*)(arg0 + 0x00) = GetF32(arg1);
    *(f32*)(arg0 + 0x04) = GetF32(arg1);
    *(f32*)(arg0 + 0x08) = GetF32(arg1);
    *(f32*)(arg0 + 0x0C) = GetF32(arg1);
    f32 x = GetF32(arg1);
    f32 y = GetF32(arg1);
    f32 z = GetF32(arg1);
    *(f32*)(arg0 + 0x10) = x;
    *(f32*)(arg0 + 0x14) = y;
    *(f32*)(arg0 + 0x18) = z;
    *(f32*)(arg0 + 0x1C) = 1.0f;
    x = GetF32(arg1);
    y = GetF32(arg1);
    z = GetF32(arg1);
    *(f32*)(arg0 + 0x20) = x;
    *(f32*)(arg0 + 0x24) = y;
    *(f32*)(arg0 + 0x28) = z;
    *(f32*)(arg0 + 0x2C) = 1.0f;
    for (s32 off = 0x30; off <= 0x4C; off += 4) *(f32*)(arg0 + off) = GetF32(arg1);
    u8* p = arg0;
    for (s32 i = 0; i < 8; i++) {
        *(u16*)(p + 0x58) = GetU16(arg1);
        *(u16*)(p + 0x5A) = GetU16(arg1);
        *(u32*)(p + 0x5C) = GetU32(arg1);
        *(u16*)(p + 0x60) = GetU16(arg1);
        for (s32 k = 0x62; k <= 0x6D; k++) *(u8*)(p + k) = GetByte(arg1);
        p += 0x18;
        *arg1 += 2;
    }
    *(f32*)(arg0 + 0x118) = GetF32(arg1);
    *(u16*)(arg0 + 0x11C) = GetU16(arg1);
    *(u16*)(arg0 + 0x11E) = GetU16(arg1);
    *(u16*)(arg0 + 0x120) = GetU16(arg1);
    *(u16*)(arg0 + 0x122) = GetU16(arg1);
    *(u16*)(arg0 + 0x124) = GetU16(arg1);
    *(u16*)(arg0 + 0x126) = GetU16(arg1);
    *(u32*)(arg0 + 0x128) = GetU32(arg1);
    *(u32*)(arg0 + 0x12C) = GetU32(arg1);
    *(u16*)(arg0 + 0x130) = GetU16(arg1);
    *(u16*)(arg0 + 0x132) = GetU16(arg1);
    *(u16*)(arg0 + 0x134) = GetU16(arg1);
    *(u8*)(arg0 + 0x136) = GetByte(arg1);
    *(u8*)(arg0 + 0x137) = GetByte(arg1);
    *(u8*)(arg0 + 0x138) = GetByte(arg1);
    *(u8*)(arg0 + 0x139) = GetByte(arg1);
    *arg1 += 2;
}

// 0x8017A0F4
// Writes the record to the stream cursor *arg1 through the stream writer slots: the layout
// PassParams_Read reads back (state word, floats, eight 0x18-byte sub-records, parameter block).
void PassParams_Write(u8* arg0, u8** arg1) {
    WR_U32(arg1, *(u32*)(arg0 + 0x54));
    WR_F32(arg1, *(f32*)(arg0 + 0x00));
    WR_F32(arg1, *(f32*)(arg0 + 0x04));
    WR_F32(arg1, *(f32*)(arg0 + 0x08));
    WR_F32(arg1, *(f32*)(arg0 + 0x0C));
    WR_F32(arg1, *(f32*)(arg0 + 0x10));
    WR_F32(arg1, *(f32*)(arg0 + 0x14));
    WR_F32(arg1, *(f32*)(arg0 + 0x18));
    WR_F32(arg1, *(f32*)(arg0 + 0x20));
    WR_F32(arg1, *(f32*)(arg0 + 0x24));
    WR_F32(arg1, *(f32*)(arg0 + 0x28));
    for (s32 off = 0x30; off <= 0x4C; off += 4) WR_F32(arg1, *(f32*)(arg0 + off));
    u8* p = arg0;
    for (s32 i = 0; i < 8; i++) {
        WR_U16(arg1, *(u16*)(p + 0x58));
        WR_U16(arg1, *(u16*)(p + 0x5A));
        WR_U32(arg1, *(u32*)(p + 0x5C));
        WR_U16(arg1, *(u16*)(p + 0x60));
        for (s32 k = 0x62; k <= 0x6D; k++) PutByte(arg1, *(u8*)(p + k));
        WR_U16(arg1, 0);
        p += 0x18;
    }
    WR_F32(arg1, *(f32*)(arg0 + 0x118));
    WR_U16(arg1, *(u16*)(arg0 + 0x11C));
    WR_U16(arg1, *(u16*)(arg0 + 0x11E));
    WR_U16(arg1, *(u16*)(arg0 + 0x120));
    WR_U16(arg1, *(u16*)(arg0 + 0x122));
    WR_U16(arg1, *(u16*)(arg0 + 0x124));
    WR_U16(arg1, *(u16*)(arg0 + 0x126));
    WR_U32(arg1, *(u32*)(arg0 + 0x128));
    WR_U32(arg1, *(u32*)(arg0 + 0x12C));
    WR_U16(arg1, *(u16*)(arg0 + 0x130));
    WR_U16(arg1, *(u16*)(arg0 + 0x132));
    WR_U16(arg1, *(u16*)(arg0 + 0x134));
    for (s32 k = 0x136; k <= 0x139; k++) PutByte(arg1, *(u8*)(arg0 + k));
    WR_U16(arg1, 0);
}
}
