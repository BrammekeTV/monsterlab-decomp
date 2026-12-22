#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "game/part.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/view.h"
#include "game/character.h"
#include "engine/rend.h"
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {
extern void* gCurrentCamera;  // 0x805FB5F8 (current camera)
}

extern "C" {
extern u8   gEntityPropVtable[];          // 0x8035A0B4 (vtable)

void*       EventPost(s32 id, void* sender);                                    // 0x801F3918

void        AttachLink_UpdateChild(void* p);                                               // 0x801B75AC

u32         fn_801F38F8(u8* a3);                                                // 0x801F38F8

void        SoundVoiceHandle_Release(s32 handle);                                            // 0x8020A398
}

extern u8           gWorldState[];               // 0x803E6D00 (first word: pointer to the world block)

extern s32          gZoneResourceSize;           // 0x805FB94C

extern "C" {
u8*    GetGlobalSettings(void);                                  // 0x801D2BF8
}

extern u8 gEntitySensorVtable[];

extern u8 gEntityTriggerScriptVtable[];

extern "C" {
void   fn_801B1988(u8* p);                                            // 0x801B1988

u8*    HandleList_Reset(u8* p);                                            // 0x801E763C

void   TaskList_Release(void* p);                                          // 0x801E7E28

extern u8  gEntityVtable[];               // 0x80383D68 (vtable)

extern "C" s32 gCurrentMemPool;                 // 0x805F95F8 (current allocation pool index, -1 = main heap)
}

typedef void (*VFn)(void*);

extern "C" {
// script_callbacks.h is not included: its SetPropState / PlayCharacterAnimation take u32 for pointers.
void  BufferFree(void* p);                                       // 0x801D4980

void  fn_8012F33C(u8* p);                                        // 0x8012F33C

void  AnimActor_Destroy(void* p);                                      // 0x8018A78C

void  fn_801ACB98(void* p);                                      // 0x801ACB98

void  EntityGroups_Free(void* p);                                      // 0x801B1668

void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                            // 0x801C83AC

void  TaskList_RunAndFree(u8* p);                                        // 0x801E839C

extern u8   gParticleEffectMgr[];            // 0x8047C760 (effect manager)

void   CameraSetMatrix(void* camera, const f32 mtx[3][4]);          // 0x801D6814

void   UIView_BeginFrame(u8* p);                                          // 0x80009840

void   fn_8003EA7C(u8* p);                                          // 0x8003EA7C

void   Rend_NextDisplayList(void);                                           // 0x8014DE68

s32    DisplayList_BytesWritten(void* p);                                        // 0x8015BA30

void   fn_801719DC(void* p);                                        // 0x801719DC

s32    fn_801DA780(u8* a3);                                         // 0x801DA780

u8*    fn_801DA788(u8* a3, s32 i);                                  // 0x801DA788

extern u8   gSgPassTypeFuncs[];        // 0x80348F38 (per-type dispatch table)

extern s32  gSavedAttachedValues[];        // 0x803C4E60 (saved per-object values, float bits)

extern u8   gScriptCtx[];        // 0x803C4298 (level info block)

extern u8   gCamera[];        // 0x8047C640 (camera)

extern s32  gSavedAttachedIndex;          // 0x805FB054 (index into gSavedAttachedValues)

extern s32  sRendCurDL;          // 0x805FB4BC (current viewport index)

extern s32  sRendRecording;          // 0x805FB4C0 (display-list recording flag)

extern s32  sRendDLFlushedEnd;          // 0x805FB4C8 (render budget)
}

extern "C" u8  sRendDLs[];          // 0x80401108 (display-list records, 0x94 bytes each)

// Per-type dispatch slots (table + type*4 + off): 0x30 reads a value, 0x24 writes one.
typedef s32  (*SlotGetFn)(u8* obj, s32 id);

typedef void (*SlotSetFn)(u8* obj, s32 id, s32 val);

typedef u8*  (*GetObjFn)(u8* self);

typedef void (*GetMtxFn)(u8* cam, f32* out);

#define SLOT_GET(type) (*(SlotGetFn*)(gSgPassTypeFuncs + (u32)(type) * 4 + 0x30))

#define SLOT_SET(type) (*(SlotSetFn*)(gSgPassTypeFuncs + (u32)(type) * 4 + 0x24))

static const s32 kOneBits = 0x3F800000;   // 1.0f

extern "C" {
s32    PlaySoundAt(u8* sound, s32 owner, u8* pos, s32 b); // 0x80209ABC

void*  MemAllocCounted(s32 n);                                            // 0x801D40E0

u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)
}

extern u8* gNearestOverlapObject;     // 0x805FB318 (nearest overlapping object found by WorldPostUpdate)

extern s32 gInvalidEntityHandle;     // 0x805FB6B8

extern "C++" void fn_801B503C(u8* p);  // 0x801B503C (C++ linkage, defined in small_801Bb.cpp)

extern "C" {
void  CollisionShape_PlaceRefPoints(void* pos, s32 b, f32 strength, f32 blend);                // 0x80054B48

BOOL  RayQueryCast(u8* q, void* world, u32 filter, u8* hit, u8* hit2);       // 0x801B203C

void  RayQueryInit(u8* q);                                                   // 0x801B11DC

s32   TriggerDoAction(void* action, void* a1, void* a2);                     // 0x801E0054

void* CollisionPrimitive_Delete(u8* arg0, s32 arg1);                                       // 0x801ACCA0

void* EntityHandle_Resolve(void* anim, s32 a);                                        // 0x801B7198
}

static const u32 kHashBAse = 0xF62113D5u;  // "BAse"

extern "C" {
void  Prop_Update(u8* p, f32 delta);

void  fn_801B7020(u8* p);

void  RendClear(int flags, int a, int b, f32 depth);                    // 0x801534F0

extern f32  lbl_805FFB2C;               // 0x805FFB2C

u8*   GameEntity_Delete(u8* p, s32 del);                              // 0x80062CE0

void  operator_delete(void* p);                                 // 0x801D426C
}

extern f32 lbl_805FD240;          // float constant

extern u8 gCompositeCharacterVtable[];         // vtable / data block

extern "C" {
u8*   Entity_Enemy_Construct(u8* p, s32 a, void* b, s32 c);                           // 0x8005CC30

void  XIBaseEntity_Construct(u8* a3);                          // 0x8020EA34

s32 GameEntity_Activate(u8* obj, s32 a);                                             // 0x80062EA8

void GameEntity_Update(u8* obj, f32 dt);                                             // 0x80062D38

Vec3  QuatGetAxisY(const Quat* q);                                  // 0x801452A8

void  QuatGetForward(Vec3* out, const Quat* q);                     // 0x801454CC

void  Quat_GetMatrixAxis(f32* out, u8* quat);                     // 0x801455E0
}

typedef u8* (*VGetFn)(u8* self);                      // virtual getter at vtable+0xC

extern "C" {
void Entity_CompositeCharacterPart_PlayAbilityEffects(u8* p);                              // 0x8004E8E8

void AttachedEffects_ReleaseAll(u8* p, s32 flag);                    // 0x801ED050

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x80209E70

void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);   // 0x80145EE8

s32   Experiment_GetGrade(void* ray);                                     // 0x80070458

u8*   fn_8006FBDC(void);                                           // 0x8006FBDC

void  fn_800C5F5C(void);                                           // 0x800C5F5C

const char* FormatHashString(u32 hash);                                 // 0x801EB708 (hash -> name for logs)

extern s32 lbl_803463B8[];   // 0x803463B8

extern f32 lbl_803463F8[];   // 0x803463F8

extern f32 lbl_80346408[];   // 0x80346408

extern u32 lbl_80347DB8[];   // 0x80347DB8 (5 pairs: name hash, record id)

extern f32 lbl_805FDD78;     // 0.0

extern f32 lbl_805FDD80;     // -1.0

extern f32 lbl_805FDD90;     // 2/pi
}

typedef u8* (*GetFn)(u8*);

extern "C++" u8 gFlag805FB948;      // game_state.cpp (two-player mode flag)

extern "C" {
void  EntityHandle_Pack(u8* out, u8* a1);

extern f32 lbl_805FFB28;
}

struct PathFollower;

extern "C++" void* gEventMgr;

extern void* gObjDb;

extern u8 gGame[];

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);

u8* ObjDbLookup(void* db, s32 id);

BOOL PathIsAtJunction(PathFollower* p);

extern f32 lbl_805FD570;

extern f32 lbl_805FD588;

u8*    Entity_Game_Construct(u8* p, s32 type, u8* rec, s32 reset);                                                // 0x80062C80

extern u8 gEntityStaticVtable[];                    // 0x8035A4C8 (vtable)

u8*   AnimSet_FindActiveRecordByHash(u8* table, u32 hash, s32 key);              // 0x801ABF0C
}

typedef void (*VFnII)(void*, s32);

extern "C" {
void   EulerToQuat(Quat* out, const Vec3* euler);                   // 0x80145B00

void   WaypointParamsInit(void* params, int a);                     // 0x801ED314

void   fn_8012CDF8(u8* p);                                          // 0x8012CDF8

void   QueuePopNext(u8* a, u8* b);                                   // 0x801BB57C

void   ZoneEffectsUpdate(void* effects, f32 dt);                 // 0x801E97FC

u8*    AnimSet_FindNextRecordByHash(u8* table, u32 hash, s32 key, u8* prev);      // 0x801AC024

void   fn_801ACBEC(void* p, f32 dt);                             // 0x801ACBEC

void   fn_801D949C(u8* p);                             // 0x801D949C

BOOL   ZoneIsLoaded(void* world, s32 zone);                     // 0x8012F408

void   RenderObjectWorld_AddObjectModels(u8* slot, u8* obj);                          // 0x801DA91C

void   AttachedEffects_Update(u8* a, u8* b);                               // 0x801EC080
}

extern "C" void TrackPiece_Reset(u8*);

extern "C" void TrackPiece_Activate(u8*);

extern "C" void TrackPiece_Deactivate(u8*);

extern "C" void LineTrackPiece_Init(u8*);

extern "C" void Character_Reset(u8*, s32, s32);

extern "C" {
void Entity_Prop_Activate(u8* arg0, s32 arg1);  // 0x80069638

void Entity_Teardown(u8* arg0);  // 0x801B4520

u8* Entity_Static_Construct(u8* arg0, s32 type, u8* rec, s32 reset);  // 0x8006F61C
}

// Sum of the 13 consecutive global-settings counters starting at byte offset `first`
// (the original reads them one by one through GetGlobalSettings()).
static s32 SettingsSum13(u32 first) {
    s32 sum = 0;
    for (u32 i = 0; i < 13; i++) sum += *(s32*)(GetGlobalSettings() + first + i * 4);
    return sum;
}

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

// Lazily creates the voice SFX handle (inlined in the original).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

extern "C" {
// Voice-handle slot helper: lazily creates the shared object in gVoiceSfxHandle.
static void EnsureVoiceSlot(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

// 0x800084A0
extern "C" u32 Entity_IsDead(u8* a3) {
    u8* sub = *(u8**)(a3 + 4);
    u32 low = *(u32*)(sub + 0x20) & 3u;
    return low == 0;
}

extern "C" {
// 0x8003ED08
// Re-renders every entry of self's model object collapsed to self's position (for the shadow /
// reflection capture); skipped when the object's W component is ~0.
void Entity_DrawCollapsedModel(u8* self) {
    u8* obj = (*(GetObjFn*)(*(u8**)self + 0xC))(self);
    f32 w = *(f32*)(obj + 0x44);
    if (w <= 0.0001f && w >= -0.0001f) return;
    if (sRendRecording != 0 && (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0) > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
    }
    for (s32 i = 0; i < fn_801DA780(obj); i++) {
        RenderEntry(obj, i, *(f32*)(*(u8**)(self + 0x4) + 0x8));
    }
}
}

// Sets bit 30 of the flag word of the inner object at +4, then goes on.
// 0x8004B558
extern "C" void Entity_CompositeCharacterEnemy_Reset(u8* a3, s32 a4, s32 a5) {
    u8* inner = *(u8**)(a3 + 4);
    *(u32*)(inner + 0x20) = *(u32*)(inner + 0x20) | 0x40000000u;
    Character_Reset(a3, a4, a5);
}

extern "C" {
// 0x8004B604
// Initialises the entity block: vtable, sub-object at +0xC48, zeroed fields and, for a valid +0x4 link, flags it.
void Entity_CompositeCharacter_Construct(u8* arg0, s32 type, u8* rec, s32 reset) {
    Entity_Enemy_Construct(arg0, type, rec, reset);
    XIBaseEntity_Construct(arg0 + 0xC48);
    u8* temp6 = *(u8**)(arg0 + 0x4);
    *(u8**)(arg0 + 0x0) = (u8*)gCompositeCharacterVtable;
    *(u8**)(arg0 + 0xC48) = (u8*)gCompositeCharacterVtable + 0xDC;
    *(s32*)(arg0 + 0xC4C) = 0;
    *(u8*)(arg0 + 0xC82) = 1;
    *(u8*)(arg0 + 0xC83) = 1;
    *(u8*)(arg0 + 0xC85) = 0;
    *(u8*)(arg0 + 0xC86) = 0;
    if (temp6 != NULL) {
        *(s32*)(temp6 + 0x1C) = *(s32*)(temp6 + 0x1C) | 0x2000;
        *(u8*)(temp6 + 0x34) = 0xD;
    }
    if (gCurrentMemPool != -1) {
        *(s32*)(arg0 + 0xC50) = 0;
        *(s32*)(arg0 + 0xC6C) = 0;
        *(s32*)(arg0 + 0xC54) = 0;
        *(s32*)(arg0 + 0xC70) = 0;
        *(s32*)(arg0 + 0xC58) = 0;
        *(s32*)(arg0 + 0xC74) = 0;
        *(s32*)(arg0 + 0xC5C) = 0;
        *(s32*)(arg0 + 0xC78) = 0;
        *(s32*)(arg0 + 0xC60) = 0;
        *(s32*)(arg0 + 0xC7C) = 0;
        *(s32*)(arg0 + 0xC64) = 0;
        *(s32*)(arg0 + 0xC68) = 0;
        *(u8*)(arg0 + 0xC84) = 0;
        *(u8*)(arg0 + 0xC80) = 0;
        *(u8*)(arg0 + 0xC81) = 0;
        *(f32*)(arg0 + 0xC88) = lbl_805FD240;
        *(u8*)(arg0 + 0xC87) = 0;
    }
}

// 0x8004EC00
// Sets (state byte at +0x38F != 0) or clears the 0x2 flag on the child objects of p, applies
// the 0x8000 flag on p's sub-record, and clears the sub-state when the flag is off.
void Entity_CompositeCharacterPart_Activate(u8* p, s32 arg1) {
    Entity_Prop_Activate(p, arg1);
    if (*(u8*)(p + 0x38f) != 0) {
        if ((*(VGetFn*)(*(u8**)p + 0xc))(p) != NULL) {
            u8* q = (*(VGetFn*)(*(u8**)p + 0xc))(p);
            *(s32*)(q + 0x8) |= 2;
        }
        u8* sub = *(u8**)(p + 0x4);
        *(s32*)(sub + 0x20) |= 2;
        Entity_CompositeCharacterPart_PlayAbilityEffects(p);
    } else {
        if ((*(VGetFn*)(*(u8**)p + 0xc))(p) != NULL) {
            u8* q = (*(VGetFn*)(*(u8**)p + 0xc))(p);
            *(s32*)(q + 0x8) &= ~2;
        }
        u8* sub = *(u8**)(p + 0x4);
        *(s32*)(sub + 0x20) &= ~2;
        AttachedEffects_ReleaseAll(p + 0x94, 0);
        *(u8*)(p + 0x38e) = 0;
    }
    u8* s = *(u8**)(p + 0x4);
    *(s32*)(s + 0x20) |= 0x8000;
}

// 0x800558BC
// Per-frame ground contact for the world's player object (gWorldState block +8) when it is not
// hidden (+0x838 bit 0x80000) and an overlap object exists. The object it stands on is the handle
// at +0x7B0; it is kept when +0x7B4 and its +0x8C are set, otherwise the handle is released (the
// old object's triggers fire, +0x790 is set when it had no +0x8C) and reset. With a valid object
// calls CollisionShape_PlaceRefPoints at the position (+4) at full blend; without one, casts a ray straight down
// from the position and, when it hits within 5 units, calls CollisionShape_PlaceRefPoints with the hit and a blend
// of (5 - distance) / 5. The asm also fills several dead stack vectors, not reproduced here.
void Entity_Character_UpdateGroundContact(u8* arg0) {
    f32 strength;
    void* obj;
    s32 handle;

    fn_801B503C(arg0);
    if (!((*(u32*)(arg0 + 0x838) >> 0x13) & 1) && arg0 == *(u8**)(*(u8**)gWorldState + 0x8) && gNearestOverlapObject != NULL) {
        strength = *(f32*)(arg0 + 0x14);
        if (*(s32*)(arg0 + 0x8C) != 0) {
            strength *= 0.6f;
        }
        handle = *(s32*)(arg0 + 0x7B0);
        obj = EntityHandle_Resolve(&handle, 0);
        if (obj != NULL && *(s32*)(arg0 + 0x7B4) != 0 && *(s32*)((u8*)obj + 0x8C) != 0) {
            // keep the current standing object
        } else {
            u8* old;
            handle = *(s32*)(arg0 + 0x7B0);
            old = (u8*)EntityHandle_Resolve(&handle, 0);
            if (old != NULL) {
                u8* sub;
                if (*(s32*)(old + 0x8C) == 0) {
                    *(s32*)(arg0 + 0x790) = 1;
                    *(u32*)(arg0 + 0x838) |= 0x02000000;
                }
                sub = *(u8**)(old + 0x9C);
                if (sub != NULL) {
                    if ((*(u32*)(sub + 0xA4) >> 0x1B) & 0xF) {
                        TriggerDoAction(sub + 0xA4, arg0, old);
                    }
                }
                if ((*(u32*)(old + 0x74) >> 0x1B) & 0xF) {
                    TriggerDoAction(old + 0x74, arg0, old);
                }
            }
            obj = NULL;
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
        if (obj != NULL) {
            CollisionShape_PlaceRefPoints(*(void**)(arg0 + 0x4), *(s32*)(arg0 + 0x7B4), strength, 1.0f);
            return;
        }
        if (gNearestOverlapObject != NULL) {
            u8 query[0x6C];    // asm: sp 0x14C
            u8 hit[0x6C];      // asm: sp 0xE0
            u8 hit2[0x6C];     // asm: sp 0x74
            f32* start;
            s32 i;

            RayQueryInit(query);
            *(s32*)(query + 0xC) = 6;
            for (i = 0; i < 0x6C; i++) {
                hit[i] = 0;
                hit2[i] = 0;
            }
            *(s32*)(hit + 0x54) = 7;
            *(s32*)(hit2 + 0x54) = 7;
            start = *(f32**)(arg0 + 0x4);
            *(f32*)(query + 0x3C) = start[0];
            *(f32*)(query + 0x40) = start[1];
            *(f32*)(query + 0x44) = start[2];
            *(f32*)(query + 0x48) = -0.0f;     // ray direction: straight down
            *(f32*)(query + 0x4C) = -0.0f;
            *(f32*)(query + 0x50) = -1.0f;
            if (RayQueryCast(query, *(void**)(gNearestOverlapObject + 0x8C), kHashBAse, hit, hit2) != 0 && *(f32*)(hit + 0x18) < 5.0f) {
                CollisionShape_PlaceRefPoints(hit, *(s32*)(hit + 0x68), strength, (5.0f - *(f32*)(hit + 0x18)) / 5.0f);
            }
            CollisionPrimitive_Delete(query, 0);
        }
    }
}
}

// 0x80063058
extern "C" void Entity_Game_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

extern "C" {
// 0x800690D4
// Constructor (returns p in r3, not used by callers): runs the base constructor, installs the vtable, flags the child at +4 (bit 0x40,
// state 6), and resets the child's fields from this object when both extra arguments are set.
void Entity_Prop_Construct(u8* p, s32 type, u8* a2, s32 a3) {
    Entity_Static_Construct(p, type, a2, a3);
    u8* child = *(u8**)(p + 0x4);
    *(void**)(p + 0x0) = gEntityPropVtable;
    if (child != NULL) {
        *(u32*)(child + 0x1C) |= 0x40;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 6;
    }
    if (a2 != NULL && a3 != 0) {
        *(f32*)(*(u8**)(p + 0x4) + 0x24) = *(f32*)(p + 0x158);
        *(u8*)(*(u8**)(p + 0x4) + 0x35) = 0;
        *(u8*)(*(u8**)(p + 0x4) + 0x36) = 0;
        *(s32*)(p + 0x1A8) = 0;
    }
}

// 0x80069638
void Entity_Prop_Activate(u8* arg0, s32 arg1) {
    // arg1 (r4) is not read here; it is forwarded to GameEntity_Activate unchanged.
    GameEntity_Activate(arg0, arg1);
    u8* p = *(u8**)(arg0 + 0x4);
    *(u32*)(p + 0x20) |= 0x8000;
    p = *(u8**)(arg0 + 0x4);
    *(u32*)(p + 0x20) |= 0x4000;
    u8* a = *(u8**)(arg0 + 0x9C);
    if (a != NULL && ((*(u32*)(a + 0x80) >> 27) & 0xF) != 0) {
        TriggerDoAction(a + 0x80, arg0, NULL);
    }
    if (((*(u32*)(arg0 + 0x50) >> 27) & 0xF) != 0) {
        TriggerDoAction(arg0 + 0x50, arg0, NULL);
    }
}

// 0x8006D044
// Follower update: compares the object's position with the target at gGame+0xD614 and,
// when close enough and on a junction, posts an event (the flag at +0x264 selects which).
void Entity_Challenge_Projector_Update(u8* arg0, f32 dt) {
    Prop_Update(arg0, dt);
    s32 id = *(s32*)(arg0 + 0x268);
    if (id == 0) return;

    f32* pos = *(f32**)(arg0 + 4);
    f32* tgt = *(f32**)(*(u8**)(gGame + 0xD614) + 4);
    f32 dx = pos[0] - tgt[0];
    f32 dy = pos[1] - tgt[1];
    f32 dz = pos[2] - tgt[2];
    f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    // Length: sqrt of d2 when d2 exceeds the constant, otherwise the constant itself.
    f32 len = lbl_805FD570;
    if (d2 > lbl_805FD570) len = sqrtf(d2);

    if (*(u8*)(arg0 + 0x264) == 0) {
        if (len < lbl_805FD588 && PathIsAtJunction((PathFollower*)ObjDbLookup(gObjDb, id))) {
            *(u8*)(arg0 + 0x264) = 1;
            EventSend(gEventMgr, arg0, NULL, 0x59CFBC0Fu, 0, 0, 0, 0);
        }
        return;
    }

    if (!(len >= lbl_805FD588) &&
        PathIsAtJunction((PathFollower*)ObjDbLookup(gObjDb, id))) {
        return;
    }
    *(u8*)(arg0 + 0x264) = 0;
    EventSend(gEventMgr, arg0, NULL, 0x0957DD45u, 0, 0, 0, 0);
}

// 0x8006D250
// Deleting destructor: base dtor (GameEntity_Delete) on the object if non-null, then frees it when del > 0. Returns the object.
u8* Entity_Challenge_Projector_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8006D2D0
// Init: runs the base init Entity_Static_Construct, sets the vtable, clears the state bytes and,
// if the child at +4 exists, sets bit 0x100 on it and its state byte to 8.
u8* Entity_Sensor_Construct(u8* p, s32 type, u8* rec, s32 reset) {
    Entity_Static_Construct(p, type, rec, 0);
    *(void**)(p + 0x0) = gEntitySensorVtable;
    *(u16*)(p + 0x1FE) = 0xFFFF;
    *(u8*)(p + 0x1FD) = 0;
    *(u8*)(p + 0x1FC) = 0;
    if (*(u8**)(p + 0x4) != NULL) {
        *(s32*)(*(u8**)(p + 0x4) + 0x1C) |= 0x100;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 8;
    }
    return p;
}

// 0x8006D34C
// Deleting destructor: sets vtable, calls the virtual slot at +0x40 of the vtable (this = arg0),
// then base-dtor GameEntity_Delete on arg0, then frees if del > 0.
u8* Entity_Sensor_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = gEntitySensorVtable;
        ((void (*)(u8*))(*(void**)(gEntitySensorVtable + 0x40)))(arg0);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8006F61C
// Constructor: base constructor, sets the vtable and, if the child at +4 exists, flags it (|4) and
// sets its state byte to 2. Returns the object.
u8* Entity_Static_Construct(u8* arg0, s32 type, u8* rec, s32 reset) {
    Entity_Game_Construct(arg0, type, rec, reset);
    u8* child = *(u8**)(arg0 + 0x4);
    *(void**)arg0 = gEntityStaticVtable;
    if (child != NULL) {
        *(u32*)(child + 0x1C) = *(u32*)(child + 0x1C) | 4;
        *(u8*)(*(u8**)(arg0 + 0x4) + 0x34) = 2;
    }
    return arg0;
}

// 0x8006F67C
// Entity update (vtable slot 0x20): runs GameEntity_Update while bit 0 of the node's flags is set.
void Entity_Static_Update(u8* p, f32 dt) {
    if (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 1) {
        GameEntity_Update(p, dt);  // tail call, f1 untouched
    }
}
}

// 0x8006F698
extern "C" void Entity_Static_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

extern "C" {
// 0x8006F6BC
// Init: runs Entity_Sensor_Construct, sets the vtable, and if the child at +4 exists, sets bit 0x200 on it
// and its state byte to 9.
u8* Entity_Trigger_Script_Construct(u8* p, s32 type, u8* rec, s32 reset) {
    Entity_Sensor_Construct(p, type, rec, reset);
    *(void**)(p + 0x0) = gEntityTriggerScriptVtable;
    if (*(u8**)(p + 0x4) != NULL) {
        *(s32*)(*(u8**)(p + 0x4) + 0x1C) |= 0x200;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 9;
    }
    return p;
}

// 0x8006F71C
// Deleting destructor: Entity_Sensor_Delete on arg0, frees arg0 when arg1 > 0.
u8* Entity_Trigger_Script_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        Entity_Sensor_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x8009B230
extern "C" void Entity_AstralTile_Init(u8* a3) {
    LineTrackPiece_Init(a3);
}

// 0x8009B234
extern "C" void Entity_AstralTile_Reset(u8* a3) {
    TrackPiece_Reset(a3);
}

// 0x8009B23C
extern "C" void Entity_AstralTile_Activate(u8* a3) {
    TrackPiece_Activate(a3);
}

// 0x8009B240
extern "C" void Entity_AstralTile_Deactivate(u8* a3) {
    TrackPiece_Deactivate(a3);
}

extern "C" {
// 0x8009DA98
// Turns the aim quat by the difficulty-scaled spin rate (+0x274) and, while the aim is active,
// refreshes the length stored in each matching record of the owner's table.
void Entity_AstralPortal_UpdateMotion(u8* arg0, f32 dt) {
    fn_800C5F5C();
    u8* sceneObj = *(u8**)(fn_8006FBDC() + 0x198);
    if (!(*(f32*)(sceneObj + 0x3EC) >= lbl_805FDD78)) {
        f32 rate = *(f32*)(arg0 + 0x274);
        *(u32*)(arg0 + 0x15C) &= ~1u;
        // Experiment_GetGrade argument is a leftover register; the function ignores it.
        f32 lo = lbl_803463F8[Experiment_GetGrade(NULL)];
        f32 span = lbl_80346408[Experiment_GetGrade(NULL)] - lo;
        if (rate < lbl_805FDD78) span *= lbl_805FDD80;
        s32 cur = *(s32*)(*(u8**)(arg0 + 0x26C) + 0xE0);
        f32 den = (f32)lbl_803463B8[Experiment_GetGrade(NULL)];
        u8* xf = *(u8**)(arg0 + 0x4);
        Quat p;
        p.x = *(f32*)(xf + 0xC);
        p.y = *(f32*)(xf + 0x10);
        p.z = *(f32*)(xf + 0x14);
        p.w = *(f32*)(xf + 0x18);
        rate += span * ((f32)cur / den);
        f32 angle = lbl_805FDD90 * (rate * dt);
        Vec3 axis = QuatGetAxisY(&p);
        Quat q;
        QuatFromAxisAngle(&q, &axis, angle);
        // r = q * p
        f32 w = ((q.w * p.w - q.x * p.x) - q.y * p.y) - q.z * p.z;
        f32 x = (q.y * p.z + (q.w * p.x + q.x * p.w)) - q.z * p.y;
        f32 y = q.z * p.x + (q.y * p.w + (q.w * p.y - q.x * p.z));
        f32 z = q.z * p.w + ((q.w * p.z + q.x * p.y) - q.y * p.x);
        xf = *(u8**)(arg0 + 0x4);
        *(f32*)(xf + 0xC)  = x;
        *(f32*)(xf + 0x10) = y;
        *(f32*)(xf + 0x14) = z;
        *(f32*)(xf + 0x18) = w;
        MarkXformDirty(*(u8**)(arg0 + 0x4));
    } else {
        *(u32*)(arg0 + 0x15C) |= 1;
    }

    if (*(u8*)(arg0 + 0x278) != 0) {
        u8* ret = (*(GetFn*)(*(u8**)arg0 + 0x10))(arg0);
        u8* tbl = *(u8**)ret;            // record table: +4 records (0x30 each), +8 count, +0xC key pairs
        u8* groups = *(u8**)(arg0 + 0x8C);
        for (u32 i = 0; i < *(u32*)(groups + 0x10); i++) {
            u8* group = *(u8**)(*(u8**)(groups + 0xC) + i * 4);
            for (u32 j = 0; j < *(u32*)(group + 0x28); j++) {
                u8* ent = *(u8**)(*(u8**)(group + 0x24) + j * 4);
                if (*(s32*)(ent + 0xC) != 0) continue;
                s32 hash = *(s32*)(*(u8**)(ent + 0x8) + 0x8);
                if (hash == 0) continue;
                FormatHashString((u32)hash);
                for (s32 k = 0; k < 5; k++) {
                    u32* row = lbl_80347DB8 + k * 2;
                    u8* info = *(u8**)(ent + 0x8);
                    if (*(u32*)(info + 0x8) != row[0]) continue;
                    s32 n = *(s32*)(tbl + 0x8);
                    s32 idx = -1;
                    for (s32 m = 0; m < n; m++) {
                        if ((s32)row[1] == *(s32*)(*(u8**)(tbl + 0xC) + m * 8)) { idx = m; break; }
                    }
                    if (idx < 0) continue;
                    u8* recs = *(u8**)(tbl + 0x4);
                    u8* a = recs + idx * 0x30;
                    u8* b = recs + *(s32*)(ent + 0x34) * 0x30;
                    f32 dx = *(f32*)(b + 0x24) - *(f32*)(a + 0x24);
                    f32 dy = *(f32*)(b + 0x28) - *(f32*)(a + 0x28);
                    f32 dz = *(f32*)(b + 0x2C) - *(f32*)(a + 0x2C);
                    f32 len2 = dz * dz + (dx * dx + dy * dy);
                    f32 len = (len2 <= lbl_805FDD78) ? lbl_805FDD78 : sqrtf(len2);   // original: frsqrte, two Newton steps
                    *(f32*)(info + 0x24) = len;
                }
            }
        }
    }
}

// 0x800B1F94
// Sets flag bit 0 on every entry of the list at +0xB0 (entry+4 -> +0x20), runs Prop_Update and
// the virtual update at vtable +0x74, clears the bit again and then calls fn_801B7020.
void Entity_GrowJuiceHeartVine_Update(u8* arg0, f32 farg0) {
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* sub = *(u8**)(node + 0x4);
        if (sub != NULL) {
            u8* inner = *(u8**)(sub + 0x4);
            *(s32*)(inner + 0x20) = *(s32*)(inner + 0x20) | 1;
        }
        node = *(u8**)(node + 0x8);
    }
    Prop_Update(arg0, farg0);
    ((void (*)(u8*, f32))(*(void**)(*(u8**)arg0 + 0x74)))(arg0, farg0);
    node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* sub = *(u8**)(node + 0x4);
        if (sub != NULL) {
            u8* inner = *(u8**)(sub + 0x4);
            *(s32*)(inner + 0x20) = *(s32*)(inner + 0x20) & ~1;
        }
        node = *(u8**)(node + 0x8);
    }
    fn_801B7020(arg0);
}

// 0x800BF69C
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* Entity_MysticBrewVortex_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800DB370
// Outputs the camera-style basis of the object's orientation (quat at +4 -> +0xC): arg2 = axis Y,
// arg3 = forward, arg1 = Quat_GetMatrixAxis vector; identity-like defaults when there is no orientation.
void Entity_GetOrientationAxes(u8* arg0, f32* arg1, f32* arg2, f32* arg3) {
    if (*(u8**)(arg0 + 4) == NULL) {
        arg3[1] = 0.0f;
        arg3[0] = 1.0f;
        arg3[2] = 0.0f;
        arg1[0] = 0.0f;
        arg1[1] = 1.0f;
        arg1[2] = 0.0f;
        arg2[0] = 0.0f;
        arg2[1] = 0.0f;
        arg2[2] = 1.0f;
        return;
    }
    Vec3 axis = QuatGetAxisY((const Quat*)(*(u8**)(arg0 + 4) + 0xc));
    arg2[0] = axis.x;
    arg2[1] = axis.y;
    arg2[2] = axis.z;
    Vec3 fwd;
    QuatGetForward(&fwd, (const Quat*)(*(u8**)(arg0 + 4) + 0xc));
    arg3[0] = fwd.x;
    arg3[1] = fwd.y;
    arg3[2] = fwd.z;
    f32 v[3];
    Quat_GetMatrixAxis(v, *(u8**)(arg0 + 4) + 0xc);
    arg1[0] = v[0];
    arg1[1] = v[1];
    arg1[2] = v[2];
}

// 0x801B4334
// Constructor: sets the vtable, clears the +0x94/+0x98 words when a pool is selected, then attaches the
// entity record `ent` at +0x4 (optionally resetting it to a unit transform in layer `layer`).
u8* Entity_Construct(u8* arg0, s32 layer, u8* ent, s32 reset) {
    *(u8**)arg0 = gEntityVtable;
    if (gCurrentMemPool != -1) {
        *(s32*)(arg0 + 0x94) = 0;
        *(s32*)(arg0 + 0x98) = 0;
    }
    HandleList_Reset(arg0 + 0xFC);
    if (ent != NULL) {
        *(u8**)(arg0 + 0x4) = ent;
        if (reset != 0) {
            *(u8*)(ent + 0x34) = (u8)layer;
            *(s32*)(*(u8**)(arg0 + 0x4) + 0x1C) = (s32)PpcSlw(1u, layer);
            *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) = 0;
            u8* d = *(u8**)(arg0 + 0x4);
            *(f32*)(d + 0x0) = 0.0f;
            *(f32*)(d + 0x4) = 0.0f;
            *(f32*)(d + 0x8) = 0.0f;
            d = *(u8**)(arg0 + 0x4);
            *(f32*)(d + 0xC) = 0.0f;
            *(f32*)(d + 0x10) = 0.0f;
            *(f32*)(d + 0x14) = 0.0f;
            *(f32*)(d + 0x18) = 1.0f;
            *(s16*)(*(u8**)(arg0 + 0x4) + 0x30) = 0;
            *(s32*)(*(u8**)(arg0 + 0x4) + 0x2C) = 0;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x3C) = 0;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x39) = 0;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x38) = 0;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x3A) = 0xFF;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x3B) = 0;
            *(u8*)(*(u8**)(arg0 + 0x4) + 0x3D) = 0;
        }
    } else if (gCurrentMemPool != -1) {
        *(u8**)(arg0 + 0x4) = NULL;
    }
    if (gCurrentMemPool == -1 && *(s32*)(arg0 + 0x8C) != 0) {
        fn_801B1988(*(u8**)(arg0 + 0x8C));
    }
    TaskList_Release(arg0 + 0xFC);
    return arg0;
}

// 0x801B4520
// Tears down an object's owned resources: base cleanup of the sub-record at +0xFC, then free the
// buffers at +0x8C, +0x90 (virtual slot 0x10 first), +0xA4, release the item at +0xA8 and the
// handle at +0xAC (-1 when none), destroy and free every node of the list at +0xB0 (node +4 is
// the object, virtual slot 0x40, node +8 the next), run fn_8012F33C, free +0xA0 and clear +4.
void Entity_Teardown(u8* arg0) {
    TaskList_RunAndFree(arg0 + 0xFC);
    if (*(void**)(arg0 + 0x8C) != NULL) {
        EntityGroups_Free(*(void**)(arg0 + 0x8C));
        BufferFree(*(void**)(arg0 + 0x8C));
        *(void**)(arg0 + 0x8C) = NULL;
    }
    void* obj = *(void**)(arg0 + 0x90);
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x10))(obj);
        BufferFree(*(void**)(arg0 + 0x90));
        *(void**)(arg0 + 0x90) = NULL;
    }
    if (*(void**)(arg0 + 0xA4) != NULL) {
        fn_801ACB98(*(void**)(arg0 + 0xA4));
        BufferFree(*(void**)(arg0 + 0xA4));
        *(void**)(arg0 + 0xA4) = NULL;
    }
    u8* item = *(u8**)(arg0 + 0xA8);
    if (item != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        *(void**)(arg0 + 0xA8) = NULL;
    }
    s32 handle = *(s32*)(arg0 + 0xAC);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(arg0 + 0xAC) = -1;
    }
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* cur = node;
        node = *(u8**)(cur + 0x8);
        void* o = *(void**)(cur + 0x4);
        (*(VFn*)(*(u8**)o + 0x40))(o);
        BufferFree(o);
        BufferFree(cur);
    }
    *(void**)(arg0 + 0xB0) = NULL;
    fn_8012F33C(arg0);
    if (*(void**)(arg0 + 0xA0) != NULL) {
        AnimActor_Destroy(*(void**)(arg0 + 0xA0));
        BufferFree(*(void**)(arg0 + 0xA0));
        *(void**)(arg0 + 0xA0) = NULL;
    }
    if (*(s32*)(arg0 + 0x4) != 0) *(s32*)(arg0 + 0x4) = 0;
}

// 0x801B468C
// Activates a UI object: when the zone data of its entity (+4) is loaded it queues the zone slot
// (RenderObjectWorld_AddObjectModels), then clears/sets the entity state flags (+0x20), runs AttachedEffects_Update and fires the
// two trigger actions (+0x34, and the one inside the object at +0x9C) when arg1 is 0.
void Entity_Activate(u8* self, s32 arg1) {
    u8* t = (*(u8* (**)(u8*))(*(u8**)self + 0xC))(self);
    u8* ent = *(u8**)(self + 4);
    if (t != NULL && !(*(u32*)(ent + 0x20) & 0x40)) {
        s32 z = *(u16*)(*(u8**)(self + 4) + 0x30);
        if (z <= *(s32*)(*(u8**)gWorldState + 4) && ZoneIsLoaded(gWorldState, z) &&
            ZoneIsLoaded(gWorldState, *(u16*)(*(u8**)(self + 4) + 0x32))) {
            u8* slot = *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1B0) + *(u16*)(*(u8**)(self + 4) + 0x30) * 4);
            if (slot == NULL) return;
            RenderObjectWorld_AddObjectModels(slot, t);
        } else {
            s32 lo = *(s32*)(GetGlobalSettings() + 0x68) + 1;
            s32 z2 = *(u16*)(*(u8**)(self + 4) + 0x30);
            bool zoned = false;
            if (lo <= z2) {
                s32 sum = *(s32*)(GetGlobalSettings() + 0x68);
                sum += *(s32*)(GetGlobalSettings() + 0x7C);
                sum += *(s32*)(GetGlobalSettings() + 0x6C);
                sum += *(s32*)(GetGlobalSettings() + 0x70);
                sum += *(s32*)(GetGlobalSettings() + 0x74);
                sum += *(s32*)(GetGlobalSettings() + 0x78);
                z2 = *(u16*)(*(u8**)(self + 4) + 0x30);
                if (z2 <= sum && ZoneIsLoaded(gWorldState, z2) &&
                    ZoneIsLoaded(gWorldState, *(u16*)(*(u8**)(self + 4) + 0x32))) {
                    zoned = true;
                }
            }
            if (zoned) {
                u8* slot = *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1B0) + 4);
                if (slot == NULL) return;
                RenderObjectWorld_AddObjectModels(slot, t);
            } else if (!(*(u32*)(*(u8**)(self + 4) + 0x20) & 0x04000000)) {
                u8* slot = **(u8***)(*(u8**)gWorldState + 0x1B0);
                if (slot == NULL) return;
                RenderObjectWorld_AddObjectModels(slot, t);
            }
        }
    }

    u8* e = *(u8**)(self + 4);
    *(u32*)(e + 0x20) &= 0xF7F9F8FFu;
    if ((*(u8* (**)(u8*))(*(u8**)self + 0xC))(self) != NULL) {
        u8* o = (*(u8* (**)(u8*))(*(u8**)self + 0xC))(self);
        *(u32*)(o + 8) |= 2;
    }
    *(u32*)(*(u8**)(self + 4) + 0x20) |= 3;
    *(u32*)(*(u8**)(self + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(self + 4) + 0x20) |= 0x4000;
    AttachedEffects_Update(self + 0x94, self);
    if (arg1 == 0) {
        u8* other = *(u8**)(self + 0x9C);
        if (other != NULL && ((*(u32*)(other + 0x64) >> 27) & 0xF) != 0) {
            TriggerDoAction(other + 0x64, self, NULL);
        }
        if (((*(u32*)(self + 0x34) >> 27) & 0xF) != 0) {
            TriggerDoAction(self + 0x34, self, NULL);
        }
    }
}

// 0x801B4C6C
// Per-frame update of an effect object: pushes the position (+ w = 0) from the info block into
// the child records, then runs either the "killed" path (flag 0x04000000) or the normal update.
void Entity_Update(u8* obj, f32 dt) {
    typedef void (*VFn)(u8*);
    typedef s32 (*VFnR)(u8*);
    u8* info = *(u8**)(obj + 0x4);
    if (*(u32*)(info + 0x20) & 1) {
        u8* list = *(u8**)(obj + 0xA8);
        if (list != NULL) {
            f32 x = *(f32*)(info + 0x0);
            f32 y = *(f32*)(info + 0x4);
            f32 z = *(f32*)(info + 0x8);
            f32 w = 0.0f;
            u8* slot = list;
            for (s32 i = 0; i < *(s32*)(list + 0xC); i++, slot += 4) {
                u8* rec = *(u8**)(slot + 0x14);
                if (rec != NULL) {
                    *(f32*)(rec + 0x10) = x;
                    *(f32*)(rec + 0x14) = y;
                    *(f32*)(rec + 0x18) = z;
                    *(f32*)(rec + 0x1C) = w;
                }
            }
        }
        if (*(u32*)(*(u8**)(obj + 0x4) + 0x20) & 0x04000000) {
            (*(VFn*)(*(u8**)obj + 0x7C))(obj);
            if (*(u8**)(obj + 0x90) != NULL) fn_801D949C(*(u8**)(obj + 0x90));
            return;
        }
        if (*(u8**)(obj + 0xA4) != NULL) fn_801ACBEC(*(u8**)(obj + 0xA4), dt);
        if (*(u16*)(obj + 0x100) != 0) ZoneEffectsUpdate(obj + 0xFC, dt);
        if (*(u8**)(obj + 0x90) != NULL) fn_801D949C(*(u8**)(obj + 0x90));
        (*(VFn*)(*(u8**)obj + 0x7C))(obj);
        if (*(s32*)(*(u8**)(obj + 0x9C) + 0x48) != 0) {
            u8* table = *(u8**)(obj + 0x84);
            if (table != NULL) {
                u8* e = AnimSet_FindActiveRecordByHash(table, 0xA83AFCFDu, (*(VFnR*)(*(u8**)obj + 0x10))(obj));
                while (e != NULL) {
                    if ((*(u32*)(e + 0x18) >> 27) & 0xF) TriggerDoAction(e + 0x18, obj, NULL);
                    e = AnimSet_FindNextRecordByHash(table, 0xA83AFCFDu, (*(VFnR*)(*(u8**)obj + 0x10))(obj), e);
                }
            }
        }
        u8* inf2 = *(u8**)(obj + 0x4);
        if (*(u32*)(inf2 + 0x20) & 0x10) {
            *(u32*)(inf2 + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
        }
    }
}

// 0x801B5A60
// Index of the zone resource of the object (pointer at +4) inside its zone resource block:
// (ptr - block) >> 6 with the +0x8C block if flag 8 is set, else the +0x90 block if flag 4.
// 0 if there is no object or the zone is out of range, -1 if neither flag is set.
s32 Entity_GetZoneResourceIndex(u8* arg0) {
    u8* obj = *(u8**)(arg0 + 0x4);
    if (obj == NULL) return 0;
    s32 zone = *(u16*)(obj + 0x32);
    if (zone >= SettingsSum13(0x68) + 1) return 0;
    u32 flags = *(u32*)(*(u8**)(arg0 + 0x4) + 0x1C);
    u32 blockOff;
    if (flags & 8) blockOff = 0x8C;
    else if (flags & 4) blockOff = 0x90;
    else return -1;
    u8* zones = *(u8**)(*(u8**)gWorldState + 0x1A4);
    u8* block = *(u8**)(zones + zone * gZoneResourceSize + blockOff);
    return (s32)(((uintptr_t)(*(u8**)(arg0 + 0x4)) - (uintptr_t)block) >> 6);
}

// 0x801B5BD8
// Resets an object after an animation step: resyncs the node at +4 from the object's position and
// euler angles (+0xC8..0xDC) when arg2 is 0, clears flag 0x10 on the node's +0x20, clears
// +0x88/+0xC0/+0xC4, and restarts the waypoint path when the node's +0x3A is not 0xFF. Returns 1.
s32 Entity_Reset(u8* arg0, s32 arg1, s32 arg2, u8* arg3) {
    (void)arg1;
    (void)arg3;
    u8** parentSlot = *(u8***)(arg0 + 0xA4);
    if (parentSlot != NULL) {
        u8* parent = *parentSlot;
        if (parent != NULL) {
            *(u8**)(parent + 0x10) = arg0;
        }
    }
    u8* node = *(u8**)(arg0 + 0x4);
    if (node != NULL && arg2 == 0) {
        *(f32*)(node + 0x0) = *(f32*)(arg0 + 0xC8);
        *(f32*)(node + 0x4) = *(f32*)(arg0 + 0xCC);
        *(f32*)(node + 0x8) = *(f32*)(arg0 + 0xD0);
        Vec3 euler;
        euler.x = *(f32*)(arg0 + 0xD4) * 0.63661975f;
        euler.y = *(f32*)(arg0 + 0xD8) * 0.63661975f;
        euler.z = *(f32*)(arg0 + 0xDC) * 0.63661975f;
        EulerToQuat((Quat*)(*(u8**)(arg0 + 0x4) + 0xC), &euler);
    }
    node = *(u8**)(arg0 + 0x4);
    *(u32*)(node + 0x20) = *(u32*)(node + 0x20) & 0xFFFFFFEFu;
    *(s32*)(arg0 + 0x88) = 0;
    *(s32*)(arg0 + 0xC4) = 0;
    *(s32*)(arg0 + 0xC0) = 0;
    fn_8012CDF8(arg0);
    parentSlot = *(u8***)(arg0 + 0xA4);
    if (parentSlot != NULL && *parentSlot != NULL) {
        QueuePopNext(*parentSlot, *(u8**)(arg0 + 0x4) + 0x37);
    }
    node = *(u8**)(arg0 + 0x4);
    if (*(u8*)(node + 0x3A) != 0xFF) {
        u8 params[4];
        params[0] = 0;
        *(u16*)(params + 2) = 0xFFFF;
        params[1] = 0;
        params[1] = (u8)*(u16*)(*(u8**)(arg0 + 0x4) + 0x32);
        f32 speed = (f32)*(u8*)(node + 0x3B) * 0.125f;
        *(u16*)(params + 2) = *(u8*)(*(u8**)(arg0 + 0x4) + 0x3A);
        WaypointParamsInit(params, 2);
        s32 copy = *(s32*)params;
        FollowWaypointPath(arg0, (u32)(uintptr_t)&copy, speed);  // lint:ok header takes u32 for the params pointer
    }
    node = *(u8**)(arg0 + 0x4);
    s32 timer = *(s32*)(node + 0x28);
    if (timer != 0 && arg2 == 0) {
        *(s32*)(node + 0x28) = timer - 1;
    }
    return 1;
}

// 0x801B62D8
// Posts event 0x77 (sender arg0) and fills its payload: position (arg4 or zero), ints, the
// float at farg0, and the target from arg1 (flag 0x80000 cleared unless a handle is resolved).
void Entity_TakeDamage(u8* arg0, u8* arg1, s32 arg2, s32 arg3, u8* arg4, f32 farg0) {
    u8* ev;
    s32 tmp;

    ev = (u8*)EventPost(0x77, arg0);
    if (ev == NULL) {
        return;
    }
    if (arg4 != NULL) {
        *(f32*)(ev + 0x4) = *(f32*)(arg4 + 0x0);
        *(f32*)(ev + 0x8) = *(f32*)(arg4 + 0x4);
        *(f32*)(ev + 0xC) = *(f32*)(arg4 + 0x8);
    } else {
        *(f32*)(ev + 0x4) = lbl_805FFB28;
        *(f32*)(ev + 0x8) = lbl_805FFB28;
        *(f32*)(ev + 0xC) = lbl_805FFB28;
    }
    *(s32*)(ev + 0x14) = arg3;
    *(f32*)(ev + 0x18) = farg0;
    *(s32*)(ev + 0x10) = arg2;
    *(f32*)(ev + 0x1C) = *(f32*)(*(u8**)(arg0 + 0x4) + 0x24);
    if (arg1 != NULL && fn_801F38F8(arg1) != 0) {
        tmp = gInvalidEntityHandle;
        EntityHandle_Pack((u8*)(&tmp), arg1);
        *(s32*)(ev + 0x20) = tmp;
        *(s32*)(ev + 0x24) = -1;
        return;
    }
    if (arg1 != NULL && *(s32*)(arg1 + 0x30) != -1) {
        *(s32*)(ev + 0x20) &= ~0x80000;
        *(s32*)(ev + 0x24) = *(s32*)(arg1 + 0x30);
        return;
    }
    *(s32*)(ev + 0x20) &= ~0x80000;
    *(s32*)(ev + 0x24) = -1;
}

// 0x801B6444
// Plays the sound arg1 from the emitter arg0 (only when arg1 is not marked by bit 0 of +0x5).
// When the two-player flag is set, it also posts a sound event for the emitter's id.
void Entity_PlaySoundFromEmitter(u8* arg0, u8* arg1, s32 arg2) {
    if (arg1 != NULL && !(*(u8*)(arg1 + 0x5) & 1)) {
        if (gFlag805FB948 != 0 && !(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000u)) {
            if (fn_801F38F8(arg0) != 0) {
                u8* ev = (u8*)EventPost(0x73, arg0);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = -1;
                    *(u8**)(ev + 0x8) = arg1;
                    *(s32*)(ev + 0xC) = arg2;
                }
            } else if ((u32)(*(u32*)(arg0 + 0x30) + 0x10000u) != 0x0000FFFFu) {
                u8* ev = (u8*)EventPost(0x73, NULL);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = *(s32*)(arg0 + 0x30);
                    *(u8**)(ev + 0x8) = arg1;
                    *(s32*)(ev + 0xC) = arg2;
                }
            }
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) {
                v = (void*)AudioListeners_Reset((u8*)v);
            }
            gVoiceSfxHandle = v;
        }
        PlaySoundAt((u8*)arg1, (s32)arg0, (u8*)(*(const void**)(arg0 + 0x4)), arg2);
    }
}

// 0x801B6554
// Plays sound arg1 for the object arg0. When arg2 is set the previous sound handle at +0xAC
// is stopped first and the new handle is stored there (arg3 selects the 0 position variant).
void Entity_PlaySound(u8* arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == 0) {
        return;
    }
    if (arg2 != 0) {
        s32 h = *(s32*)(arg0 + 0xAC);
        if (h != -1) {
            SoundVoiceHandle_Release(h);
            *(s32*)(arg0 + 0xAC) = -1;
        }
        EnsureVoiceSlot();
        if (arg3 != 0) {
            *(s32*)(arg0 + 0xAC) = PlaySound((u32)arg1, 0, 0, 0, arg2, 0);
        } else {
            *(s32*)(arg0 + 0xAC) = PlaySound((u32)arg1, (s32)(u64)arg0, *(s32*)(arg0 + 0x4), 0, arg2, 0);
        }
    } else {
        EnsureVoiceSlot();
        if (arg3 != 0) {
            PlaySound((u32)arg1, 0, 0, 0, arg2, 0);
        } else {
            PlaySound((u32)arg1, (s32)(u64)arg0, *(s32*)(arg0 + 0x4), 0, arg2, 0);
        }
    }
}

// 0x801B66EC
// Same as Entity_PlaySound with an extra sound parameter (arg4) passed as the last PlaySound argument.
void Entity_PlaySoundEx(u8* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 == 0) {
        return;
    }
    if (arg2 != 0) {
        s32 h = *(s32*)(arg0 + 0xAC);
        if (h != -1) {
            SoundVoiceHandle_Release(h);
            *(s32*)(arg0 + 0xAC) = -1;
        }
        EnsureVoiceSlot();
        if (arg3 != 0) {
            *(s32*)(arg0 + 0xAC) = PlaySound((u32)arg1, 0, 0, 0, arg2, arg4);
        } else {
            *(s32*)(arg0 + 0xAC) = PlaySound((u32)arg1, (s32)(u64)arg0, *(s32*)(arg0 + 0x4), 0, arg2, arg4);
        }
    } else {
        EnsureVoiceSlot();
        if (arg3 != 0) {
            PlaySound((u32)arg1, 0, 0, 0, arg2, arg4);
        } else {
            PlaySound((u32)arg1, (s32)(u64)arg0, *(s32*)(arg0 + 0x4), 0, arg2, arg4);
        }
    }
}

// 0x801B6878
// Stops the sound handle at +0xAC of obj, then (if the sound has its flag set) posts the 0x72
// event and plays the sound, either unattached (a2 != 0) or at the object. Stores the new handle.
void Entity_PlayLoopingSound(u8* obj, u8* sound, s32 a2, s32 a3) {
    s32 handle = *(s32*)(obj + 0xAC);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(obj + 0xAC) = -1;
    }
    if (sound == NULL) {
        *(s32*)(obj + 0xAC) = -1;
        return;
    }
    if (!(*(u8*)(sound + 0x5) & 1)) {
        *(s32*)(obj + 0xAC) = -1;
        return;
    }
    if (!(*(u32*)(*(u8**)(obj + 0x4) + 0x20) & 0x04000000)) {
        if (fn_801F38F8(obj) != 0) {
            u8* ev = (u8*)EventPost(0x72, obj);
            if (ev != NULL) {
                *(s32*)(ev + 0x4) = -1;
                *(u8**)(ev + 0x8) = sound;
            }
        } else if (*(s32*)(obj + 0x30) != -1) {
            u8* ev = (u8*)EventPost(0x72, NULL);
            if (ev != NULL) {
                *(s32*)(ev + 0x4) = *(s32*)(obj + 0x30);
                *(u8**)(ev + 0x8) = sound;
            }
        }
    }
    EnsureVoiceSfx();
    if (a2 != 0) {
        *(s32*)(obj + 0xAC) = PlaySoundAt((u8*)sound, (s32)NULL, NULL, 0);
    } else {
        *(s32*)(obj + 0xAC) = PlaySoundAt((u8*)sound, (s32)obj, (u8*)(*(u8**)(obj + 0x4)), 0);
    }
}

// 0x801B69F8
// Releases the object's sound handle (+0xAC); posts event 0x71 first unless the type flag 0x04000000 is set.
void Entity_StopLoopingSound(u8* p) {
    if (*(s32*)(p + 0xac) != -1) {
        if (!(*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x04000000)) {
            if (fn_801F38F8(p) != 0) {
                u8* ev = (u8*)EventPost(0x71, p);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = -1;
                }
            } else if ((u32)(*(s32*)(p + 0x30) + 0x10000) != 0xffffu) {
                u8* ev = (u8*)EventPost(0x71, NULL);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = *(s32*)(p + 0x30);
                }
            }
        }
        SoundVoiceHandle_Release(*(s32*)(p + 0xac));
        *(s32*)(p + 0xac) = -1;
    }
}

// 0x801B6AD4
// Looks up a record in the table at +0x84 by hash 0xDC2E57C9 and the object's virtual slot 0x10,
// updates the 0x10 flag in the state at +4 (+0x20) from record+0x18, then calls virtual slot 0x78
// with record+0x14 (or 0 if there is no record / the flag is clear).
void Entity_RefreshAction(u8* arg0) {
    if (*(u8**)(arg0 + 0x84) == NULL) return;
    s32 key = (*(s32 (**)(u8*))(*(u8**)arg0 + 0x10))(arg0);
    u8* rec = AnimSet_FindActiveRecordByHash(*(u8**)(arg0 + 0x84), 0xDC2E57C9, key);
    if (rec != NULL) {
        u8* st = *(u8**)(arg0 + 4);
        if (*(s32*)(rec + 0x18) != 0) {
            *(u32*)(st + 0x20) |= 0x10;
        } else {
            *(u32*)(st + 0x20) &= ~0x10u;
        }
        s32 v = *(s32*)(rec + 0x14);
        if (v != 0) {
            (*(VFnII*)(*(u8**)arg0 + 0x78))(arg0, v);
            return;
        }
    }
    u8* st = *(u8**)(arg0 + 4);
    *(u32*)(st + 0x20) &= ~0x10u;
    (*(VFnII*)(*(u8**)arg0 + 0x78))(arg0, 0);
}

// 0x801B704C
// Clears the render target, then calls fn_801719DC on each entry of the list returned by virtual slot 0xC
// (fn_801DA780 gives the entry count, fn_801DA788 gives entry i).
void Entity_DrawToTarget(u8* arg0) {
    s32 count;
    s32 i;

    RendClear(4, 0, 0, lbl_805FFB2C);
    count = fn_801DA780((*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0));
    for (i = 0; i < count; i++) {
        fn_801719DC(fn_801DA788((*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0), i));
    }
}

// 0x801B737C
// Links a child node into its parent's child list (+0xB0/+0x8 chain), zeroes its vector, optionally initializes it.
void Entity_LinkChild(u8* node, u8* parent, u8* obj, s32 init) {
    *(s32*)(node + 0xc) = -1;
    *(u8*)(node + 0x1d) = 0;
    *(u8**)(node + 0x0) = parent;
    *(u8**)(node + 0x4) = obj;
    *(u8**)(obj + 0xb4) = node;
    u8* last = *(u8**)(parent + 0xb0);
    if (last == NULL) {
        *(u8**)(parent + 0xb0) = node;
    } else {
        while (*(u8**)(last + 0x8) != NULL) {
            last = *(u8**)(last + 0x8);
        }
        *(u8**)(last + 0x8) = node;
    }
    *(s32*)(node + 0x8) = 0;
    *(f32*)(node + 0x10) = 0.0f;
    *(f32*)(node + 0x14) = 0.0f;
    *(f32*)(node + 0x18) = 0.0f;
    if (init != 0) {
        AttachLink_UpdateChild(node);
    }
}

// 0x801CB988
// Tests the entity's sphere (pos at +0x10, radius at +0x1C) against two sets of three camera
// planes; sets/clears the 0x20 flag in the entity's flags word.
void Entity_TestCameraPlanes(u8* arg0) {
    u8* cam = (u8*)gCurrentCamera;
    s32 cnt = 0;
    s32 res;
    f32 x = *(f32*)(arg0 + 0x10);
    f32 y = *(f32*)(arg0 + 0x14);
    f32 z = *(f32*)(arg0 + 0x18);
    f32 r = *(f32*)(arg0 + 0x1C);

    f32 a = (z * *(f32*)(cam + 0xE8) + (x * *(f32*)(cam + 0xE0) + y * *(f32*)(cam + 0xE4))) - *(f32*)(cam + 0xEC);
    f32 b = (z * *(f32*)(cam + 0xF8) + (x * *(f32*)(cam + 0xF0) + y * *(f32*)(cam + 0xF4))) - *(f32*)(cam + 0xFC);
    f32 c = (z * *(f32*)(cam + 0x108) + (x * *(f32*)(cam + 0x100) + y * *(f32*)(cam + 0x104))) - *(f32*)(cam + 0x10C);
    f32 m = (a > b) ? a : b;
    m = (m > c) ? m : c;
    if (m > r) {
        res = 0;
    } else {
        if (m > -r) cnt = 1;
        a = (z * *(f32*)(cam + 0xC8) + (x * *(f32*)(cam + 0xC0) + y * *(f32*)(cam + 0xC4))) - *(f32*)(cam + 0xCC);
        b = (z * *(f32*)(cam + 0xD8) + (x * *(f32*)(cam + 0xD0) + y * *(f32*)(cam + 0xD4))) - *(f32*)(cam + 0xDC);
        c = (z * *(f32*)(cam + 0x118) + (x * *(f32*)(cam + 0x110) + y * *(f32*)(cam + 0x114))) - *(f32*)(cam + 0x11C);
        m = (a > b) ? a : b;
        m = (m > c) ? m : c;
        if (m > r) {
            res = 0;
        } else {
            if (m > -r) cnt++;
            res = cnt + 1;
        }
    }
    if (res != 0) {
        *(u32*)arg0 &= ~0x20u;
    } else {
        *(u32*)arg0 |= 0x20u;
    }
}
}

#include "engine/engine.h"
#include <stddef.h>

extern "C" {
void  fn_801458B0(f32* quat, f32* a, f32* b);                     // 0x801458B0

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);       // 0x80146180

s32   PointInBox(u8* zone, u8* box, u8* pos);                    // 0x801C0830

BOOL  NetDriver_IsServerOrOffline(void);                                          // 0x801F5220
}

extern u32 gWorldLockFlag;       // 0x805FB9A4 (lock flag)

typedef u8*  (*FnP1)(void* self);

typedef s32  (*FnI3)(void* self, s32 a, s32 b);

typedef void (*OverlayFn)(void* h, s32 mode, u32 bits);

typedef void* (*VFnThisPtr)(void*);

typedef void (*VFnTransform)(void* self, void* entity, void* xform, void* pos);

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// Number of entity slots: the sum of the 13 counters at +0x34..+0x64 of the global settings.
static s32 SlotCountAll(void) {
    s32 n = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) n += GS(off);
    return n;
}

static inline u32 F2U(f32 f) {
    union { f32 f; u32 u; } c;
    c.f = f;
    return c.u;
}

// Looks up the zone record for zone number z in the zone table `zones` (the world's data block).
// Zones inside the table's own range are found directly; otherwise the global settings'
// region sizes decide whether z is a valid zone number (NULL if not).
static u8* ZoneLookup(u8* zones, s32 z) {
    if (z > 0 && z <= *(s32*)(zones + 4)) {
        return *(u8**)(zones + 0x1A4) + z * gZoneResourceSize;
    }
    s32 c68 = GS(0x68), c6c = GS(0x6C), c70 = GS(0x70), c74 = GS(0x74);
    s32 c78 = GS(0x78), c7c = GS(0x7C), c80 = GS(0x80), c84 = GS(0x84), c88 = GS(0x88);
    s32 base6 = c68 + c6c + c70 + c74 + c78 + c7c;   // 68..7C
    s32 base7 = base6 + c80;                          // 68..80
    s32 base8 = base7 + c84;                          // 68..84
    bool hit = (c68 + 1 <= z && z <= base6)
            || (base7 + 1 <= z && z <= base7 + c84)
            || (base8 + 1 <= z && z <= base8 + c88)
            || (base6 + 1 <= z && z <= base6 + c80);
    if (!hit) return NULL;
    return *(u8**)(zones + 0x1A4) + z * gZoneResourceSize;
}

// Calls overlay dispatch entry for `item`'s type with parameter id and a float value.
static inline void OverlaySetFloat(u8* item, s32 id, f32 v) {
    OverlayFn fn = (OverlayFn) * (void**)(gSgPassTypeFuncs + *(u8*)(item + 0xC) * 4 + 0x24);
    fn(*(void**)(item + 8), id, F2U(v));
}

// Pushes the record's two angle-derived axes and colours to every object of the entity's model.
static void EntityApplyRecord(u8* arg0, u8* rec) {
    u8* model = (*(FnP1*)(*(u8**)arg0 + 0xC))(arg0);
    Quat q;
    Vec3 fwd = { 0.0f, 0.0f, 1.0f };
    Vec3 up = { 0.0f, 1.0f, 0.0f };
    fn_801458B0((f32*)&q, (f32*)&fwd, (f32*)&up);
    Vec3 axisX = { 1.0f, 0.0f, 0.0f };
    fn_80146180(&q, &axisX, 0.63661975f * *(f32*)(rec + 0x18));
    Vec3 axisY = { 0.0f, 1.0f, 0.0f };
    fn_80146180(&q, &axisY, 0.63661975f * *(f32*)(rec + 0x1C));
    for (s32 i = 0; i < fn_801DA780(model); i++) {
        Vec3 v = QuatGetAxisY(&q);
        u8* part = fn_801DA788(model, i);
        *(f32*)(part + 0xA4) = v.x;
        *(f32*)(part + 0xA8) = v.y;
        *(f32*)(part + 0xAC) = v.z;
        if ((*(u32*)(rec + 0x828) & 3) != 3) continue;
        s32 off = 0;
        for (s32 j = 0; j < *(s32*)(*(u8**)(fn_801DA788(model, i) + 0x10) + 0x6C); j++, off += 8) {
            u8* item = *(u8**)(*(u8**)(fn_801DA788(model, i) + 0x10) + off + 0x70);
            if (item == NULL) continue;
            OverlaySetFloat(item, 0x135, *(f32*)(rec + 0x0));
            OverlaySetFloat(item, 0x136, *(f32*)(rec + 0x4));
            OverlaySetFloat(item, 0x137, *(f32*)(rec + 0x8));
            OverlaySetFloat(item, 0x138, 1.0f);
            if ((*(u32*)(rec + 0x828) & 2) == 2) {
                OverlaySetFloat(item, 0x13A, *(f32*)(rec + 0xC));
                OverlaySetFloat(item, 0x13B, *(f32*)(rec + 0x10));
                OverlaySetFloat(item, 0x13C, *(f32*)(rec + 0x14));
                OverlaySetFloat(item, 0x13D, 1.0f);
            }
        }
    }
}

extern "C" {
// 0x80010298
// Applies the world's light/colour records (0x82C bytes each, from world+0x1F8) to an entity's
// model: the first record flagged 0x10, else the record whose id list contains the entity's id.
void EntityUpdate(u8* arg0) {
    u8* world = *(u8**)gWorldState;
    s32 count = *(s32*)(world + 0x1A7C);
    u8* rec = world + 0x1F8;
    for (s32 i = 0; i < count; i++, rec += 0x82C) {
        if (*(u32*)(rec + 0x828) & 0x10) {
            EntityApplyRecord(arg0, rec);
            return;
        }
        s32 n = *(s32*)(rec + 0x824);
        for (s32 k = 0; k < n; k++) {
            if (*(u32*)(*(u8**)(arg0 + 0x9C) + 8) == *(u32*)(rec + 0x24 + k * 4)) {
                EntityApplyRecord(arg0, rec);
                return;
            }
        }
    }
}

// 0x8012CDFC
// Re-evaluates whether an entity is still linked into its zone: if its position is no longer
// inside any slot's zone box it is released (virtual 0x30 decides keep/drop) and the entity's
// state flags are cleared. Returns 1 when the entity was dropped via the virtual 0x30 path.
BOOL EntityRefreshLinks(void* entity) {
    u8* e = (u8*)entity;
    if (e == NULL) return 0;
    u8* d = *(u8**)(e + 4);
    if ((*(u32*)(d + 0x20) >> 10) & 1) return 0;
    if (*(s32*)(d + 0x28) <= 0) return 0;

    if (*(s32*)(gWorldState + 0x1A8) != -1 && !((*(u32*)(*(u8**)(e + 4) + 0x1C) >> 10) & 1)) {
        s32 i = 0;
        for (;; i++) {
            if (i >= SlotCountAll()) { i = -1; break; }
            u8* slot = *(u8**)(gWorldState + 0xB0) + i * 0x30;
            if (*(s32*)(slot + 4) != 6) continue;
            u8* zp = ZoneLookup(*(u8**)gWorldState, *(s32*)(slot + 8));
            if (zp != NULL && PointInBox(zp, zp + 0xC, e + 0xC8) != 0) break;
        }
        if (i == -1) return 0;
    }

    if (*(u32*)(e + 0xEC) != 0x6C938971u && NetDriver_IsServerOrOffline()) {
        u32 saved = gWorldLockFlag;
        gWorldLockFlag = 0;
        void* p = EventPost(0x79, e);
        if (p != NULL) *(s32*)((u8*)p + 4) = 0;
        gWorldLockFlag = saved;
    }

    if ((*(FnI3*)(*(u8**)e + 0x30))(e, 0, 0) != 0) {
        if ((*(FnP1*)(*(u8**)e + 0xC))(e) != NULL) {
            u8* p = (*(FnP1*)(*(u8**)e + 0xC))(e);
            *(u32*)(p + 8) &= 0xFFFFFFFDu;
        }
        d = *(u8**)(e + 4);
        *(u32*)(d + 0x20) &= 0xFFFDFCFCu;
        d = *(u8**)(e + 4);
        *(u32*)(d + 0x20) |= 0x400u;
        return 1;
    }
    if ((*(FnP1*)(*(u8**)e + 0xC))(e) != NULL) {
        u8* p = (*(FnP1*)(*(u8**)e + 0xC))(e);
        *(u32*)(p + 8) &= 0xFFFFFFFDu;
    }
    d = *(u8**)(e + 4);
    *(u32*)(d + 0x20) &= 0xFFFDF8FCu;
    return 0;
}

// 0x801B4F4C
// If the entity's flag 0x8000 is set: clears it and pushes the transform (xform, or the entity's own
// at +8 when NULL) to the object returned by the vtable, then refreshes all children (+0xB0 list)
// whose entity has flag 1 or 2.
void EntitySyncTransform(void* entity, void* xform) {
    u8* e = (u8*)entity;
    if (*(u32*)(*(u8**)(e + 0x4) + 0x20) & 0x8000) {
        void* obj = (*(VFnThisPtr*)(*(u8**)e + 0xC))(e);
        u8* c = *(u8**)(e + 0x4);
        *(u32*)(c + 0x20) &= 0xFFFF7FFFu;
        if (xform == NULL) {
            if (obj != NULL) {
                u8* c2 = *(u8**)(e + 0x4);
                (*(VFnTransform*)(*(u8**)obj + 0x14))(obj, c2, e + 0x8, c2 + 0xC);
            }
        } else if (obj != NULL) {
            u8* c2 = *(u8**)(e + 0x4);
            (*(VFnTransform*)(*(u8**)obj + 0x14))(obj, c2, xform, c2 + 0xC);
        }
    }
    for (u8* n = *(u8**)(e + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* child = *(u8**)(n + 0x4);
        if (child != NULL && (*(u32*)(*(u8**)(child + 0x4) + 0x20) & 3)) AttachLink_UpdateChild(n);
    }
}
}

// 0x801B70E8
extern "C" u32 EntityIsFrozen(u8* a3) { return (*(u32*)(*(u8**)(a3 + 4) + 0x2C) >> 7) & 1; }

extern "C" {
// 0x801B7198
// Resolves a packed 20-bit handle (word at arg0) to a pointer in the world's zone resources:
// bit 19 = valid, bit 18 selects the table (+0x94 count / +0x120 array, or +0x98 / +0x12C),
// the zone index is bits 16-17 (or bits 7-15 when those are 3) and the entry index bits 2-15
// (or bits 2-6). Returns NULL when invalid, the zone is not loaded or the index is out of range.
void* EntityHandle_Resolve(void* arg0, s32 arg1) {
    u32 w = *(u32*)arg0;
    if (!((w >> 19) & 1)) return NULL;
    u32 mode = (w >> 16) & 3;
    u32 zone = mode;
    if (mode == 3) zone = (w >> 7) & 0x1FF;
    s32 index = (w >> 2) & 0x3FFF;
    if (mode == 3) index = (w >> 2) & 0x1F;
    if (*(u8*)(gWorldState + 4) != 0 && ZoneIsLoaded(gWorldState, (s32)zone) != 0) {
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;   // the world block's zone resources
        if ((w >> 18) & 1) {
            if (index < *(s32*)(z + 0x94)) return *(void**)(*(u8**)(z + 0x120) + index * 4);
        } else {
            if (index < *(s32*)(z + 0x98)) return *(void**)(*(u8**)(z + 0x12C) + index * 4);
        }
    }
    return NULL;
}

// 0x801B7A4C
// Filter test: is the object allowed by the id lists in p? Returns 1 when it passes.
s32 EntityFilter_Passes(u8* p, u8* obj) {
    if (obj == 0) return 0;
    u32 flags = *(u32*)(p + 0xC);
    if (flags != 0 && (flags & 1) != 0) {
        if (obj != *(u8**)(*(u8**)gWorldState + 0x8)) return 0;
    }
    if (*(u32*)(p + 0x4) != 0) {
        u32 key = *(u32*)(obj + 0x2C);
        s32 found = 0;
        u32 i = 0;
        while (i < *(u32*)(p + 0x4)) {
            if (key == (*(u32**)p)[i]) { found = 1; break; }
            i++;
        }
        if (found == 0) return 0;
    } else if (*(u32*)(p + 0x8) != 0) {
        u8* sub = *(u8**)(obj + 0x9C);
        if (sub == 0) return 0;
        u32 key = *(u32*)(sub + 0x8);
        s32 found = 0;
        u32 i = 0;
        while (i < *(u32*)(p + 0x8)) {
            if (key == (*(u32**)p)[i]) { found = 1; break; }
            i++;
        }
        if (found == 0) return 0;
    }
    return 1;
}
}

// 0x801B8700
void EntityReachedWaypointCallback(u32 a3, u32 a4, u32 a5) {
    if (a3 == 0) return;
    if (((*(u32*)((u8*)(uintptr_t)a3 + 0x40) >> 27) & 0xF) == 0) return;
    TriggerDoAction((u8*)(uintptr_t)a3 + 0x40, (void*)(uintptr_t)a4, 0);
}

// 0x801B8724
void EntityWaypointTaskCompleteCallback(u32 a3, u32 a4) {
    *(u8*)(*(u8**)((u8*)(uintptr_t)a3 + 4) + 0x3A) = 0xFF;
}

extern "C" {
// 0x801EC03C
// Clears the object's first word and frees its buffer at +4.
void EntityPart_FreeBuffer(u8* arg0) {
    *(s32*)(arg0 + 0x0) = 0;
    BufferFree(*(void**)(arg0 + 0x4));
    *(void**)(arg0 + 0x4) = NULL;
}
}

extern "C" {
s32         Entity_GetZoneResourceIndex(u8* p);                                                 // 0x801B5A60
}

extern "C" {
// 0x801B72A0
// Packs the target's anim info into the flag word at *p: bit 19 set, bit 18 from type flag, type key, anim index.
void EntityHandle_Pack(u8* p, u8* target) {
    u32* w = (u32*)p;
    if (target != NULL) {
        *w = (*w & 0xfff7ffffu) | 0x80000u;
        u32 key = *(u16*)(*(u8**)(target + 0x4) + 0x32);
        u32 bit = (*(u32*)(*(u8**)(target + 0x4) + 0x1c) >> 3) & 1;
        s32 idx = Entity_GetZoneResourceIndex(target);
        u32 v = (*w & 0xfffbffffu) | (bit << 18);
        *w = v;
        if (key >= 3u) {
            *w = ((((((v & 0xfffcffffu) | 0x30000u) & 0xffff007fu) | (key << 7)) & 0xffffff83u) | ((u32)idx << 2));
            return;
        }
        *w = ((((v & 0xfffcffffu) | (key << 16)) & 0xffff0003u) | ((u32)idx << 2));
        return;
    }
    *w = *w & 0xfff7ffffu;
}
}

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;  // "FollowWaypointPath"

extern "C" {
u32   StringHash(const char* s);                                  // 0x801EB704

s32   ZoneEffectsTask_Callback(u8* p, f32 dt);                                 // 0x800E2F10

s32   Task_IsValidId(u8* table, u16* handle);                        // 0x801E7460 (is the handle live?)

void  TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74

s32 TaskList_RemoveHandle(void* list, void* handle);                           // 0x801E9678

void* TaskList_FindByKey(void* p, u32 hash, s32 size);                   // 0x801E9D18

void  WaypointFollowTask_Init(u8* anim);                                      // 0x801EAA5C

void  WaypointPathTask_Init(u8* anim, u8* rec, u8* obj, u8* col, s32 a5, s32 a6, s32 a7, s32 a8,
                  f32 f1, f32 f2, s32 s0, s32 s1, u8* s2, s32 s3, s32 s4, s32 s5);   // 0x801EAAEC

void  fn_801ED554(u8* out, u8* color);                            // 0x801ED554
}

extern u8   lbl_80413400[];                // 0x80413400 (pointer-sized results)

extern u8   gHashCompoundTaskCached;                  // 0x805FB1B8 (CompoundTask hash cached)

extern u8   gDefaultNodeRef[];                // 0x805FB710 (color)

extern u8*  gTaskTable;                  // 0x805FB8D8 (animation slot table, 0x80 bytes per entry)

extern u32  gHashCompoundTask;                  // 0x806010F0 (hash of "CompoundTask")

extern "C" {

}

extern "C" {

void  RenderObjectWorld_AddModel(u8* a3, u8* a4);                               // 0x8018430C
}

extern u8 gXIBaseEntityVtable[];

extern "C" void Entity_StopLoopingSound(u8*);

extern "C" {

}

extern "C" {

}

// 0x800C5F5C
extern "C" void fn_800C5F5C(void) {}

extern "C" {
// 0x801B8734
// Script callback FollowWaypointPath: starts the owner following its waypoint path with a
// tinted animation. Does nothing but a virtual refresh (slot 0xB0) when the owner is flagged
// (+0x4 -> +0x20 bit 0x04000000). a1 is a pointer to a color (a pointer in the original
// 32-bit build, the header types it u32), a2 the speed factor.
void FollowWaypointPath(void* a0, u32 /*0x17*/ a1, f32 a2) {
    u8* obj = (u8*)a0;
    u8* col = (u8*)(uintptr_t)a1;

    u8 tmpl[0x80];                                 // animation template (cleared, then filled)
    memset(tmpl, 0, 0x64);
    *(u32*)(tmpl + 0x64) = 0;
    *(s32*)(tmpl + 0x68) = 0;
    *(f32*)(tmpl + 0x70) = 0.0f;
    *(u16*)(tmpl + 0x78) = 0xFFFF;
    *(u16*)(tmpl + 0x7A) = 0xFFFF;
    *(u16*)(tmpl + 0x7C) = 0xFFFF;
    *(s32*)(tmpl + 0x74) = 0;
    *(u8*)(tmpl + 0x7E) = 0;
    *(u8*)(tmpl + 0x7F) = 0;
    *(void**)(tmpl + 0x6C) = (void*)ZoneEffectsTask_Callback;
    if ((s8)gHashCompoundTaskCached == 0) {
        gHashCompoundTask = StringHash("CompoundTask");
        gHashCompoundTaskCached = 1;
    }
    *(u32*)(tmpl + 0x64) = gHashCompoundTask;

    u8 tint[4];
    fn_801ED554(tint, col);
    u8 anim[0x80];
    WaypointFollowTask_Init(anim);

    s32 r0 = *(s32*)(lbl_80413400 + 0x0);
    s32 r1 = *(s32*)(lbl_80413400 + 0x4);
    s32 r2 = *(s32*)(lbl_80413400 + 0x8);

    if (*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000u) {
        (*(VFn*)(*(u8**)obj + 0xB0))(obj);
        return;
    }

    u8* entry = (u8*)TaskList_FindByKey(obj + 0xFC, kHashFollowWaypointPath, 0xF8);
    if (entry != NULL) {
        u16 v = *(u16*)(entry + 0x7C);
        TaskList_RemoveHandle(obj + 0xFC, &v);
    }
    *(u32*)(tmpl + 0x64) = kHashFollowWaypointPath;
    u8 handleBuf[4];
    TaskList_AddTail(handleBuf, obj + 0xFC, obj, tmpl);
    u16 handle = *(u16*)handleBuf;
    u8* table = gTaskTable;
    u16 handleCopy = handle;
    u8* rec = Task_IsValidId(table, &handleCopy) ? table + ((u32)(handle & 0xFF) << 7) : NULL;
    if (rec == NULL) return;

    u8* sub = *(u8**)(obj + 4);
    if (col[1] == *(u16*)(sub + 0x32)) {
        f32 t = 8.0f * a2;
        sub[0x3A] = (u8) * (u16*)(tint + 2);
        f32 v = 0.0f;
        if (!(t < 0.0f)) {
            v = 255.0f;
            if (!(t > 255.0f)) v = t;
        }
        *(u8*)(*(u8**)(obj + 4) + 0x3B) = (u8)(s32)v;
    }

    u8 tail[4];
    tail[0] = gDefaultNodeRef[0];
    tail[1] = gDefaultNodeRef[1];
    *(u16*)(tail + 2) = *(u16*)(gDefaultNodeRef + 2);
    u8 head[4];
    head[0] = tint[0];
    head[1] = tint[1];
    *(u16*)(head + 2) = *(u16*)(tint + 2);

    WaypointPathTask_Init(anim, rec, obj, head, 1, r0, -1, 2, a2, 0.0f,
                r1, -1, tail, 1, r2, *(s32*)(lbl_80413400 + 0xC));
    *(u32*)(anim + 0x64) = 0x9028DA4Eu;
    u8 handleBuf2[4];
    TaskList_AddTail(handleBuf2, rec, obj, anim);
    (*(VFn*)(*(u8**)obj + 0xB0))(obj);
}
}

// 0x801D949C
// Updates the flags at +0x8: bit 0x10 moves to bit 0x20 (set when 0x10 was set, cleared otherwise), then
// bit 0x10 is cleared.
extern "C" void fn_801D949C(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x8);
    if ((flags & 0x10u) != 0) {
        flags |= 0x20u;
    } else {
        flags &= ~0x20u;
    }
    flags &= ~0x10u;
    *(u32*)(a3 + 0x8) = flags;
}

extern "C" {
// 0x801DA91C
// For a model-like obj (type at +4 == 3) with slot+0x4C set, calls RenderObjectWorld_AddModel(slot+0x4C, item)
// for every item 0..fn_801DA780(obj)-1.
void RenderObjectWorld_AddObjectModels(u8* slot, u8* obj) {
    if (*(s32*)(obj + 0x4) == 3 && *(s32*)(slot + 0x4C) != 0 && obj != NULL && fn_801DA780(obj) > 0) {
        for (s32 i = 0; i < fn_801DA780(obj); i++) {
            u8* item = fn_801DA788(obj, i);
            u8* h = *(u8**)(slot + 0x4C);
            if (h != NULL) {
                RenderObjectWorld_AddModel(h, item);
            }
        }
    }
}
}

// 0x801DDF38
void StopLoopingSoundFX(void* a3) {
    if (a3 == 0) return;
    Entity_StopLoopingSound((u8*)a3);
}

// 0x801DDF48
void StopLoopingSoundGroupFX(void* a3) {
    if (a3 == 0) return;
    Entity_StopLoopingSound((u8*)a3);
}

extern "C" {
// 0x801E763C
// Resets a pool-handle list header: first/last handles (+0/+2) = 0xFFFF (none), count (+4), flags (+6)
// and +8 = 0; returns the list. The original also inlined walks over the effect pool (gTaskTable) that
// start from the just-cleared 0xFFFF handle (always invalid) and only read memory, so they have no effect
// and are omitted.
u8* HandleList_Reset(u8* arg0) {
    *(u16*)(arg0 + 0x0) = 0xFFFF;
    *(u16*)(arg0 + 0x2) = 0xFFFF;
    *(u16*)(arg0 + 0x6) = 0;
    *(u16*)(arg0 + 0x4) = 0;
    *(u16*)(arg0 + 0x0) = 0xFFFF;
    *(u16*)(arg0 + 0x2) = 0xFFFF;
    *(s32*)(arg0 + 0x8) = 0;
    return arg0;
}

// 0x801EE078
// Applies the mode nibble of the byte at arg0: modes 6 and 7 reload the word from gInvalidEntityHandle
// through EntityHandle_Pack (child = arg1 for mode 6, arg2 for mode 7) and mark bit 0x80 of the byte.
void fn_801EE078(u8* arg0, void* arg1, void* arg2) {
    s32 mode;
    s32 tmp;
    u8 b;

    // The reference word is read and written as a whole so the code does not depend on byte order.
    mode = (s32)NodeRefKind(NodeRefWord(arg0));
    if (mode == 6) {
        tmp = gInvalidEntityHandle;
        EntityHandle_Pack((u8*)(&tmp), (u8*)arg1);
        *(s32*)arg0 = tmp;
    } else if (mode == 7) {
        tmp = gInvalidEntityHandle;
        EntityHandle_Pack((u8*)(&tmp), (u8*)arg2);
        *(s32*)arg0 = tmp;
    } else {
        return;
    }
    b = NodeRefByte0(NodeRefWord(arg0));
    if (((b >> 4) & 8) == 0) {
        NodeRefSetByte0(arg0, (u8)(b | 0x80));
    }
}
}

// 0x8020EA34
extern "C" void XIBaseEntity_Construct(u8* a3) { *(void**)a3 = gXIBaseEntityVtable; }

#include "game/fp_convert.h"
#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash

extern "C" {
extern f32 lbl_805FD58C;

extern f32 lbl_803C56E0[];  // 0x803C56E0

void   fn_801B1778(void* p, s32 a);  // 0x801B1778
}

typedef u8* (*VGetObjFn)(u8* self);

typedef void (*VSetupFn)(u8* self, u8* a, u8* b, u8* c);

extern "C" {
// 0x8006D2B0
void fn_8006D2B0(void) {
    lbl_803C56E0[0] = lbl_805FD570;
    lbl_803C56E0[1] = lbl_805FD58C;
    lbl_803C56E0[2] = lbl_805FD570;
}

// 0x801B4EA4
void fn_801B4EA4(u8* arg0, u8* arg1) {
    u8* obj = (*(VGetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
    u8* sub = *(u8**)(arg0 + 0x4);
    *(u32*)(sub + 0x20) &= 0xFFFF7FFFu;
    if (arg1 == NULL) {
        if (obj != NULL) {
            u8* pa = *(u8**)(arg0 + 0x4);
            (*(VSetupFn*)(*(u8**)obj + 0x14))(obj, pa, arg0 + 0x8, pa + 0xC);
        }
    } else if (obj != NULL) {
        u8* pa = *(u8**)(arg0 + 0x4);
        (*(VSetupFn*)(*(u8**)obj + 0x14))(obj, pa, arg1, pa + 0xC);
    }
}

// 0x801B6F34
void fn_801B6F34(u8* p) {
    if (p == NULL) {
        return;
    }
    if (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x8000u) {
        u8* t = (*(u8* (**)(void*))(*(u8**)p + 0xC))(p);
        u8* n = *(u8**)(p + 0x4);
        *(u32*)(n + 0x20) &= 0xFFFF7FFFu;
        if (t != NULL) {
            (*(void (**)(void*, void*, void*, void*))(*(u8**)t + 0x14))(t, n, p + 0x8, n + 0xC);
        }
    }
    u8* w = *(u8**)(p + 0x8C);
    if (w != NULL && (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x4000u)) {
        fn_801B1778(w, 0);
    }
    for (u8* e = *(u8**)(p + 0xB0); e != NULL; e = *(u8**)(e + 0x8)) {
        u8* c = *(u8**)(e + 0x4);
        if (c != NULL) {
            u8* w2 = *(u8**)(c + 0x8C);
            if (w2 != NULL && (*(u32*)(*(u8**)(c + 0x4) + 0x20) & 0x4000u)) {
                fn_801B1778(w2, 0);
            }
        }
    }
}
}
