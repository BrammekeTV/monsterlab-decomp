// Play session block (gGame + 0x5C8): saved zone object states, value slots, timers.
// Original object: .text 0x80012534 - 0x80014230 (auto_03_80012534_text.s)
#include <string.h>

#include "game/game.h"

extern "C" {
void* ScreenSetsCurrent(void* sets);                    // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);         // 0x80198E34
BOOL  ScreenSetWidgetVisible(void* set, void* widget);  // 0x80198C34
void  UiHideByHash(u32 hash, int a);                    // 0x8018F618
BOOL  NetDriver_IsServerOrOffline(void);
s32   Net_FinishOutgoingStream(void);
void* EventPost(s32 id, void* flags);                     // 0x801F3918: returns the payload to fill
void  SessionBegin(void* session);                      // 0x80013690
}

extern "C++" void* gScreenSets;                // 0x805FB654
extern u8    gWorldState[];              // 0x803E6D00
extern "C++" s32   gZoneResourceSize;          // 0x805FB94C
extern u8    gFlag805FB948;              // 0x805FB948

// Per-object saved state copied back into a zone (0x40 bytes).
struct ZoneObjState {
    u8  pad00[0x20];
    u32 flags;        // 0x20
    u8  pad24[0x1C];
};

struct ValueSlot { s32 id; f32 value; };   // 256 slots at +0x20C


static inline u8* ZoneInfoAt(s32 zone) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
}

// 0x80012534
// Restore zone 1's object states from the session, then flag persistent objects as changed.
void SessionRestoreZoneObjects(u8* s) {
    if (*(s32*)(s + 0x8) == 0) return;

    s32 first = *(s32*)(s + 0x250);
    s32 count = *(s32*)(s + 0x254) - first;
    s32 statics = *(s32*)(s + 0x2A4);
    ZoneObjState* saved = (ZoneObjState*)(s + 0x2F0);
    u8* zone1 = ZoneInfoAt(1);
    memcpy(*(void**)(zone1 + 0x90), &saved[first], statics * sizeof(ZoneObjState));
    memcpy(*(void**)(zone1 + 0x8C), &saved[first + statics], (count - statics) * sizeof(ZoneObjState));

    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 4); zone++) {
        u8* z = ZoneInfoAt(zone);
        for (s32 i = 0; i < *(s32*)(z + 0x94) + *(s32*)(z + 0x98); i++) {
            s32 n = *(s32*)(z + 0x94);
            ZoneObjState* o = (i < n) ? (ZoneObjState*)(*(u8**)(z + 0x8C)) + i
                                      : (ZoneObjState*)(*(u8**)(z + 0x90)) + (i - n);
            u32 f = o->flags;
            if ((f & 0x403) && !(f & 0x80)) o->flags = (f & ~0x20703u) | 0x800;
        }
    }
}

// 0x8001292C
extern "C" void SessionResetSlots(u8* s) {
    ValueSlot* slots = (ValueSlot*)(s + 0x20C);
    for (int i = 0; i < 0x100; i++) {
        slots[i].id = 0;
        slots[i].value = 0.0f;
    }
    *(s32*)(s + 0xA0C) = 0;
}

// 0x80012C2C
void SessionSetTimer(u8* s, f32 time, u8 flag) {
    *(f32*)(s + 0x200) = time;
    s[0x208] = flag;
}

extern "C" void SessionStopTimer(u8* s);
// 0x80012C38
void SessionStopTimer(u8* s) {
    s[0x208] = 0;
    *(f32*)(s + 0x200) = -1.0f;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL && ScreenSetWidgetVisible(set, ScreenSetFindWidget(set, 0xDB1E4D0C))) {
        UiHideByHash(0x9ACB282D, 0);
    }
}

// 0x80012F50
extern "C" void SessionAddTime(u8* s, f32 dt) {
    f32 t = *(f32*)(s + 0x200) + dt;
    *(f32*)(s + 0x200) = t;
    if (t < 0.0f) *(f32*)(s + 0x200) = 0.0f;
}

// 0x80012F70
extern "C" f32 SessionGetTimer(u8* s) {
    return *(f32*)(s + 0x200);
}

// 0x8001360C
void SessionStart(u8* s) {
    if (NetDriver_IsServerOrOffline()) {
        if (gFlag805FB948) {
            Net_FinishOutgoingStream();
            EventPost(0x11, 0);
        }
        gWorldState[0xF4] = 1;
        SessionBegin(s);
    } else {
        EventPost(0x20, 0);
    }
}

// 0x80013684
extern "C" void SessionResetUnk204(u8* s) {
    *(f32*)(s + 0x204) = 0.5f;
}

// 0x80013F54
f32 GetSignFlip11(u8* p) {
    return p[0x11] ? -1.0f : 1.0f;
}

// 0x80013F70
f32 GetSign10(u8* p) {
    return p[0x10] ? 1.0f : -1.0f;
}

// 0x80014188
// Set the 0..3 option stored at gGame + 0xBE94 and broadcast it in two-player mode.
void GameSetOption3(u8* game, s32 value) {
    if (value < 0 || value > 3) return;
    if (value == *(s32*)(game + 0xBE94)) return;
    *(s32*)(game + 0xBE94) = value;
    if (NetDriver_IsServerOrOffline() && gFlag805FB948) {
        u8* e = (u8*)EventPost(0x2A, 0);
        if (e != NULL) e[4] = (u8)value;
    }
}

// 0x80014208
f32 GetOne(void) {
    return 1.0f;
}

// ---------------------------------------------------------------- timed object disables

extern "C" {
struct ObjRef { u8 data[0x404]; };                      // opaque object handle (copied by value)
ObjRef* ObjDbLookup(void* db, s32 id);                  // 0x800D39BC
u32   PathGetNodeType(ObjRef* ref);                      // 0x800D5944
void  ObjRefSetState(ObjRef* ref, u32 state);           // 0x800D59F4
u32   PathGetNodeId(void* ref);                           // 0x800D56F8
u8*  ObjRefDtor(ObjRef* ref, s32 flags);               // 0x800D50D0
void  ObjSetEnabled(s32 id, BOOL on);                   // 0x800F058C
void  CharacterSetTarget(void* chr, void* target);      // 0x80016FD0
BOOL  Conversation_IsActiveOrPending(void);
}
extern void* gObjDb;                     ORIG(0x805FB180)
extern u8    gGame[];                    // 0x803B53A0
extern u8    gScriptCtx[];               // 0x803C4298

#define SLOT_COUNT(s) (*(u32*)((s) + 0xA0C))
#define SLOTS(s)      ((ValueSlot*)((s) + 0x20C))

// 0x80012820
// Disable object `id` (if it is in state 2) and schedule it to come back after `time`.
extern "C" void SessionDisableFor(u8* s, s32 id, f32 time) {
    if (id == 0) return;
    BOOL disabled = FALSE;
    if (gObjDb != NULL) {
        ObjRef ref = *ObjDbLookup(gObjDb, id);
        if (PathGetNodeType(&ref) == 2) {
            disabled = TRUE;
            ObjRefSetState(&ref, 0);
            ObjSetEnabled(id, FALSE);
        }
        ObjRefDtor(&ref, -1);
    }
    if (disabled) {
        SLOTS(s)[SLOT_COUNT(s)].id = id;
        SLOTS(s)[SLOT_COUNT(s)].value = time;
        SLOT_COUNT(s)++;
    }
}

// 0x800129D4
// Re-enable object `id` and drop its slot (swap with the last one).
extern "C" void SessionReenable(u8* s, s32 id) {
    u32 count = SLOT_COUNT(s);
    for (u32 i = 0; i < count; i++) {
        if (SLOTS(s)[i].id != id) continue;

        SLOTS(s)[i].id = SLOTS(s)[count - 1].id;
        SLOTS(s)[i].value = SLOTS(s)[SLOT_COUNT(s) - 1].value;
        SLOTS(s)[SLOT_COUNT(s) - 1].id = 0;
        SLOT_COUNT(s)--;

        if (gObjDb != NULL) {
            ObjRef ref = *ObjDbLookup(gObjDb, id);
            ObjRefSetState(&ref, 1);
            ObjSetEnabled(id, TRUE);

            // If the player was targeting this object, clear the target.
            u8* player = *(u8**)(gGame + 0xD614);
            if ((*(u32*)(*(u8**)(player + 4) + 0x1C) & 0x10) && player != NULL) {
                void* target = *(void**)(player + 0xA00);
                if (target != NULL && PathGetNodeId(&ref) == PathGetNodeId(target)) CharacterSetTarget(player, NULL);
            }
            ObjRefDtor(&ref, -1);
        }
        return;
    }
}

// 0x80012B5C
extern "C" void SessionUpdateDisabled(u8* s, f32 dt) {
    if (Conversation_IsActiveOrPending() || *(s32*)(gScriptCtx + 0x18) != 5) return;
    for (u32 i = 0; i < SLOT_COUNT(s); i++) {
        if (SLOTS(s)[i].id == 0) continue;
        SLOTS(s)[i].value -= dt;
        if (SLOTS(s)[i].value <= 0.0f) SessionReenable(s, SLOTS(s)[i].id);
    }
}

// ---------------------------------------------------------------- moving characters

extern "C" void fn_8020EBB8(void* dst, void* src);
extern "C" void ZoneLog(void* loader, const char* fmt, ...);   // 0x8000CC30
extern u8  gSirLoader[];                 // 0x8048A8F0
extern u8* gSaveSystem;                  // 0x805FBBE0

#define MAX_MOVING_CHARACTERS 20

// 0x80012F78
// Register a moving character in gGame's tables (max 20 per level).
extern "C" BOOL RegisterMovingCharacter(u8* chr) {
    u32 n = *(u32*)(gGame + 0xFDC);
    if (n >= MAX_MOVING_CHARACTERS) {
        ZoneLog(gSirLoader, "Too Many Moving Characters in the level\n");
        return FALSE;
    }

    u32 defFlags = *(u32*)(*(u8**)(chr + 4) + 0x1C);
    if (!(defFlags & 0x10) || *(void**)(chr + 0xA00) == NULL) return TRUE;

    ((s32*)(gGame + 0xA8C8))[n] = *(s32*)(chr + 0x2C);
    ((void**)(gGame + 0xAB48))[n] = *(void**)(chr + 0xA00);
    memcpy(gGame + 0xA918 + n * 0x1C, chr + 0x87C, 0x1C);

    if (*(u32*)(*(u8**)(chr + 4) + 0x1C) & 0x2000) {
        fn_8020EBB8(gGame + 0xAB98 + n * 0x13C, chr + 0x898);
        if (chr == *(u8**)(gGame + 0xD614)) {
            *(u32*)(gGame + 0xD62C) = *(u32*)(gGame + 0xFDC);
            ZoneLog(gSirLoader, "Player Index %d\n", *(u32*)(gGame + 0xFDC));
        } else if (*(s32*)(chr + 0x2C) == *(s32*)(gSaveSystem + 0x130)) {
            *(u32*)(gGame + 0xD630) = *(u32*)(gGame + 0xFDC);
            ZoneLog(gSirLoader, "Enemy Index %d\n", *(u32*)(gGame + 0xFDC));
        }
    }
    (*(u32*)(gGame + 0xFDC))++;
    return TRUE;
}

#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };

extern "C" {
u8*   GetGlobalSettings(void);                                    // 0x801D2BF8

void  ScopedLockCtor(ScopedLock* l);                              // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                   // 0x801F53B0

s32   fn_800130E8(u8* obj, s32 zone, s32 flag);                   // 0x800130E8
}

extern "C++" void SessionRestoreZoneObjects(u8* s);   // 0x80012534

typedef void (*FnV1)(void* self);

typedef void (*FnV2)(void* self, s32 a);

extern u8* gCombatContext;

extern u8* gSavedAspectPtr;

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// Number of entity slots: the sum of the 13 counters at +0x34..+0x64 of the global settings.
static s32 SlotCountAll(void) {
    s32 n = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) n += GS(off);
    return n;
}

// Zone record for zone index z (zone table pointer at world+0x1A4, gZoneResourceSize each).
static inline u8* ZoneInfo(s32 z) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
}

// Zone j-th object: the first *(Z+0x94) come from the static list, the rest from the dynamic list.
static inline u8* ZoneObj(u8* Z, s32 j, u8** rec) {
    s32 n = *(s32*)(Z + 0x94);
    if (j < n) {
        *rec = *(u8**)(Z + 0x8C) + j * 0x40;
        return ((u8**)*(void**)(Z + 0x120))[j];
    }
    *rec = *(u8**)(Z + 0x90) + (j - n) * 0x40;
    return ((u8**)*(void**)(Z + 0x12C))[j - n];
}

// Zone number of slot i for SessionBegin: slot count means zone 0; a type-6 slot gives its zone;
// anything else gives -1.
static s32 SessionSlotZone(s32 i) {
    if (i == SlotCountAll()) return 0;
    u8* slot = *(u8**)(gWorldState + 0xB0) + i * 0x30;
    if (*(s32*)(slot + 4) == 6) return *(s32*)(slot + 8);
    return -1;
}

// Pauses/updates a zone object once for the session start (under a lock), then clears its
// "session-pending" flag.
static void SessionReleaseObject(u8* obj) {
    if (!(*(u32*)(obj + 0xB8) & 1)) {
        u32 f = *(u32*)(*(u8**)(obj + 4) + 0x1C);
        if (((f & 0x40) && (*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x80)) || (f & 0x1000)) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(FnV2*)(*(u8**)obj + 0x18))(obj, 0);
            ScopedLockDtor(&lock, -1);
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x80;
        }
    }
    *(u32*)(*(u8**)(obj + 4) + 0x20) &= ~0x00200000u;
}

extern "C" {
// 0x80013690
// Begins a play session: if a saved zone state exists, restores it, copies the saved value
// blocks back, releases the objects of every zone, and resets the camera blend.
void SessionBegin(void* session) {
    u8* s = (u8*)session;
    if (*(s32*)(s + 0xA18) != 0) {
        SessionRestoreZoneObjects(s + 0xA10);
        memcpy(s, s + 0xA1C, 0x100);
        memcpy(s + 0x100, s + 0xB1C, 0x100);
        *(s32*)(s + 0xA14) = 0;

        for (s32 i = 0; i < SlotCountAll() + 1; i++) {
            s32 z = SessionSlotZone(i);
            if (z < 0) continue;
            u8* Z0 = ZoneInfo(z);
            s32 total = *(s32*)(Z0 + 0x94) + *(s32*)(Z0 + 0x98);
            for (s32 j = 0; j < total; j++) {
                u8* rec;
                u8* obj = ZoneObj(ZoneInfo(z), j, &rec);
                if (!(*(u32*)(rec + 0x1C) & 0x40) || obj == NULL) continue;
                SessionReleaseObject(obj);
            }
        }

        s32 i = 0;
        for (; i < SlotCountAll() + 1; i++) {
            s32 z = SessionSlotZone(i);
            if (z < 0) continue;
            u8* Z0 = ZoneInfo(z);
            s32 total = *(s32*)(Z0 + 0x94) + *(s32*)(Z0 + 0x98);
            bool found = false;
            for (s32 j = 0; j < total; j++) {
                u8* Z = ZoneInfo(z);
                u8* obj;
                if (j < *(s32*)(Z + 0x94)) obj = ((u8**)*(void**)(Z + 0x120))[j];
                else obj = ((u8**)*(void**)(Z + 0x12C))[j - *(s32*)(Z + 0x94)];
                if (obj != NULL && fn_800130E8(obj, z, 0) == 0) {
                    found = true;
                    break;
                }
            }
            if (found) break;
        }

        for (s32 zi = 0; zi < 2; zi++) {
            u8* Z0 = ZoneInfo(zi);
            s32 total = *(s32*)(Z0 + 0x94) + *(s32*)(Z0 + 0x98);
            for (s32 j = 0; j < total; j++) {
                u8* Z = ZoneInfo(zi);
                u8* obj;
                if (j < *(s32*)(Z + 0x94)) obj = ((u8**)*(void**)(Z + 0x120))[j];
                else obj = ((u8**)*(void**)(Z + 0x12C))[j - *(s32*)(Z + 0x94)];
                if (obj == NULL) continue;
                SessionReleaseObject(obj);
            }
        }

        *(f32*)(s + 0x204) = 0.5f;
        u8* p = *(u8**)(gScriptCtx + 4);
        (*(FnV1*)(*(u8**)p + 0x94))(p);
    }

    u8* g = *(u8**)(gGame + 0xD614);
    if (*(s32*)(g + 0xA00) != 0 && !Conversation_IsActiveOrPending()) *(u8*)(g + 0x9F8) = 1;
}
}

// 0x8003E39C
extern "C" u8* CombatContext_Get(void) {
    return *(u8**)&gCombatContext;
}

// 0x801CCFC4
extern "C" void Session_801CCFC4(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0xC) = v0;
    *(f32*)(dst + 0x10) = v1;
    *(f32*)(dst + 0x14) = v2;
}

// 0x801CD680
extern "C" void Session_801CD680(u8* dst, u8* a) {
    *(f32*)dst = *(f32*)dst + *(f32*)a;
}

// 0x801CD694
extern "C" void Session_801CD694(u8* dst, u8* a) {
    *(f32*)dst = *(f32*)dst * *(f32*)a;
}

// 0x801D66B4
extern "C" u8* Session_801D66B4(void) {
    return *(u8**)&gSavedAspectPtr;
}

#include <math.h>
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include "revolution.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/view.h"
#include "game/character.h"
#include "engine/engine.h"
#include <stddef.h>
#include "engine/rend.h"
#include "../engine/rend_dl_inline.h"
#include <stdlib.h>
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void Rend_ReserveDLBytes(s32 n);                  // 0x8014E3EC

extern s32 sRendDLCapacity;                  // 0x805FB4C4 (temp buffer offset of the free area)

extern s32 sRendDLBytesLeft;                  // 0x805FB4CC (temp buffer bytes left)

extern u8* sRendDLCursor;                  // 0x805FB4D0 (temp buffer base)

extern u8* gVertexBatchStart;                  // 0x805FB728 (vertex batch start)

extern u8* gVertexBatchCursor;                  // 0x805FB72C (vertex batch write cursor)

extern f32 lbl_805FFDB8;                  // 0x805FFDB8 (lower bound of the float compare)

extern f32 lbl_805FFDBC;                  // 0x805FFDBC (upper bound of the float compare)
}

extern "C" u8 sRendDLs[];               // 0x80401108 (display-list records, 0x94 bytes each)

extern "C" {
s32  DisplayList_BytesWritten(void* p);                                              // 0x8015BA30

void Rend_NextDisplayList(void);                                                 // 0x8014DE68

extern s32  sRendCurDL;                 // 0x805FB4BC (current viewport index)

extern s32  sRendRecording;                 // 0x805FB4C0 (display-list recording flag)

extern s32  sRendDLFlushedEnd;                 // 0x805FB4C8 (render budget)

void  Mtx43RotateX(u8* m, f32 angle);                              // 0x80144F8C (rotate matrix about X)

void  Mtx43RotateY(u8* m, f32 angle);                              // 0x80145094 (rotate matrix about Y)

void  Mtx43RotateZ(u8* m, f32 angle);                              // 0x801451A0 (rotate matrix about Z)

void  Sg_DrawDebugRecords(u8* batch, s32 count, u8* p);                   // 0x801CAA10 (submit particle batch)

extern u8   gParticleCamera[];         // 0x80478570 (camera data: axes at +0xC/+0x18/+0x30, pos +0x3C, particle batch +0x48)

extern void* gCurrentCamera;          // 0x805FB5F8 (current camera)

void TaskList_UnlinkEntry(u8* list, u8* entry);                          // 0x801E93EC

}

extern u8* gTaskTable;                                        // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C)

extern "C" {
typedef u8 (*PoolCb)(u8* self, void* arg, f32 dt);

void  AudioSetPaused(void* audio, int paused);                  // 0x801FF708

f32   Game_GetTimeScale(void);                                        // 0x801F0650

void  Game_SetTimeScale(f32 t);                                       // 0x801F0658

extern u8   gAudio[];                                           // 0x8048A8F0 region (audio state)

extern u8   gEffectEntryList[];                                     // 0x8047C790

extern f32  gCameraShakeAmount;                                       // 0x805FB80C

extern void* gNetDriver;             // 0x805FB964 (network driver)

extern s32  gNetActive;              // 0x805FB970 (network driver active flag)

u8*      fn_80138864(u8* p, s32 idx);

s32      Zone_IndexFromId(s32 zone);

u8*    StridedArray_GetAt(u8* list, s32 index);                                   // 0x8019552C

s32   fn_8019555C(u8* list);                                              // 0x8019555C

f32   UIAnimKey_GetTime(u8* entry);                                             // 0x801AA728 (leaf)

u8*  fn_801D6D78(void);                                  // 0x801D6D78 (camera record: axes at +0/+0xC)

void Lightning_DisplacePath(u8* obj, s32 a, s32 b, f32 f);  // 0x801BC970

void Trail_SmoothPoints(u8* obj, f32 t);                               // 0x801BD828

void  NetScriptCall_Execute(u8* cmd, s32 mode);                              // 0x801DFB58

void  fn_8012AAD8(void* world);                                    // 0x8012AAD8

extern u8  lbl_805FAE80;      // 0x805FAE80 (movie hand-off flag)

void CameraSetMatrix(void* camera, const f32 mtx[3][4]);   // 0x801D6814

void RendClear(int flags, int a, int b, f32 depth);        // 0x801534F0

s32  ScreenSetsDraw(void* sets, int pass);                 // 0x8018CD70

f32  TimerReset(u8* timer);                                // 0x80142744

void fn_80133E60(u8* world);                               // 0x80133E60

void Rend_ApplyPendingRenderMode(void);                                    // 0x80150148

void Fog_EnableOnce(void);                              // 0x801514D4

void Fog_Disable(void);                                    // 0x801514F0

void ShadowDepthTest_Enable(void);                                    // 0x80154294

void ShadowDepthTest_Disable(void);                                    // 0x801542DC

void ShadowDepthWrite_Enable(void);                                    // 0x80154318

u8*  TimeStamp_SetNow(void* p);                                 // 0x80142500

void EffectManager_Update(u8* arg0, f32 dt);                                // 0x80161A28

void fn_801620BC(void* fx);                                // 0x801620BC

void fn_8016E304(void* cam);                               // 0x8016E304

void View_PushCamera(void* view);                              // 0x8016FB20

void CameraStack_Pop(void* view);                              // 0x80170044

void MemStats_Reset(void* p);                                 // 0x801B42B4

void EffectTable_Draw(u8* p);                                   // 0x801C3A64

void VertexBatchReset(void);                   // 0x801CAD70

u8*  fn_801D66B4(void);                                    // 0x801D66B4

void Camera_SetAspect(f32 a, f32 b);                            // 0x801D66C4

void Camera_RestoreSavedAspect(void);                                    // 0x801D6780

void DebugLine_FlushQueued(void);                               // 0x801D6FD0

void DebugQuad_FlushQueued(void);                               // 0x801D7350

void fn_801D7728(void* cam);                               // 0x801D7728

void DebugArrow_DrawQueued(void* cam);                               // 0x801D7924

void fn_801D81FC(void* cam);                               // 0x801D81FC

void Beam_DrawQueued(void* cam);                               // 0x801D88B0

void LineStrips_Draw(void* p);                                 // 0x801E28E0

extern u8  gGameSession[];             // 0x803C2A00 (+0x20: screen-set owner)

extern u8  gFrameFx[];             // 0x8040E5F0 (frame effects object)

extern u8  gCamera[];             // 0x8047C640 (camera)

extern u8  gParticleEffectMgr[];             // 0x8047C760 (effect manager)

extern u8  gEffectTable[];             // 0x8047C7AC

extern u8  gInputLock[];             // 0x8047C7D8

extern u8  lbl_805F81A4;               // 0x805F81A4

extern u8  gAlphaTestFunc;               // 0x805F9211

extern u8  gGXCopyFilter;               // 0x805F9212 (copy filter value)

extern u32 gViewMatrixMode;               // 0x805F9614 (frame-setup done flag)

extern f32 lbl_805FAE6C;               // 0x805FAE6C

extern u8  lbl_805FAE70;               // 0x805FAE70

extern u8  lbl_805FAE71;               // 0x805FAE71

extern u8  lbl_805FAE78[];             // 0x805FAE78 (timer)

extern u8  gWorldDrawEnabled;               // 0x805FB2F3

extern u8  gGXShadowFlags;               // 0x805FB50C (GX shadow flags byte)

extern u8  gAlphaTestRef;               // 0x805FB50E

extern s32 gGXShadowWord;               // 0x805FB514 (GX shadow word)

extern s32 sPendingWorldReset;               // 0x805FB790

extern u8  gLineStrips[];             // 0x805FB8A8
}

extern "C++" u8   sWorldReady;         // 0x805FB2F0

extern "C" View* gMainView;          // 0x805FB75C

extern "C++" void* gUIActiveCamera;       // 0x805FB680 (active camera)

extern "C++" void ShadowDepthWrite_Disable(void);            // 0x80154358

typedef void (*CamMatrixFn)(void*, f32*);

extern "C" {
void   ScreenText_Flush(void);                                      // 0x8012189C

void  fn_8014B428(u8* dst, u8* src, s32 n);                                                 // 0x8014B428

void  fn_8014C8F0(u8* dst, u8* src);                                                        // 0x8014C8F0

void  fn_8014D190(u8* dst, u8* src);                                                        // 0x8014D190

void  fn_8014D834(u8* dst, u8* src);                                                        // 0x8014D834

void   Rend_DrawVertexArray(s32 a, s32 b, u8* quad);                                                  // 0x80151644

void  ScalarSet(f32* out, f32 v);                              // 0x80053250

void  Vec3Copy(Vec3* out, const Vec3* v);                      // 0x80052640

f32   Vec3GetX(const Vec3* v);

f32   Vec3GetY(const Vec3* v);

f32   Vec3GetZ(const Vec3* v);

void  Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);   // 0x80053224

void  Vec3SetZero(Vec3* out);                                  // 0x800531A8

void  fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);             // 0x800359F4

void  fn_800526D0(u8* out);                                    // 0x800526D0 (matrix identity)

void  Mtx34Copy(u8* dst, const u8* src);                     // 0x8005535C

void  fn_800554DC(u8* out, const u8* a, const u8* b);          // 0x800554DC (matrix multiply)

void  Vec3NormalizeInto(Vec3* out, const Vec3* v);                   // 0x8005C158

extern f32 lbl_805F9208;     // 0x805F9208

void fn_80185C98(f32* out, u8* src, s32 n, s32 idx);               // 0x80185C98

extern u8  gRendMatrices[];      // 0x80400FF0 (the renderer's matrix block)

extern f32 gViewMatrix[12];    // 0x804010D8 (3x4 matrix)

extern u8  gSgDrawStats[];      // 0x804129E8 (draw statistics, +0x30 = vertex count)

extern s32 gMatrixBuildFlags;        // 0x805F920C (matrix build flags)

extern f32 lbl_805FF6F0;     // 0x805FF6F0 (float constant, colour scale)

void LaggedFibonacciRng_Seed(u32* state, u32 seed);                                       // 0x80146328: seeds the 32-word random generator state

void Image_Init4bppSwapped(void* a, void* b, void* c, s32 w, s32 h, const char* name);  // 0x80149B4C

s32  Image_InitHeader(u8* target, s32 w, s32 h, s32 fmt, s32 a, s32 b, const char* name);   // 0x801499F8

u32  RandomU32(void);                                                         // 0x80143460

s32  Viewport_GetWidth(void);                                                       // 0x80156A80

s32  Viewport_GetHeight(void);                                                       // 0x80156A88

extern u8         gTexAddressTable[];   // 0x80348950 (0x20-byte records, u32 at +0)

extern u8         lbl_80348A10[];   // 0x80348A10 (0x20-byte records, s32 at +0)

extern u32 gTexFormatTable[];     // 0x80348AD0

extern u8         lbl_80348AF0[];   // 0x80348AF0 (hex text of the 32x32 film dust texture)

extern u8         lbl_80348EF8[];   // 0x80348EF8

extern s32        gLaggedFibonacciNextIndex[];   // 0x80376008 (random generator index table)

extern s32        lbl_80376084[];   // 0x80376084 (random generator index table)

extern const char gStrFilmDust[];   // 0x80376810 ("FilmDust")

extern s32        gCachedTexImageAddr[8];  // 0x8040ADF0

extern s32        gCachedTlutIndex[8];  // 0x8040AE10

extern u8         gFilmDustTexture[];   // 0x804126B8 (film dust texture object)

extern s32        gTextureLoadCounter;     // 0x805FB4B0

extern const char gStrFilmGrain0[];   // 0x80376820 ("FilmGrain0")

extern const char gStrFilmGrain1[];   // 0x8037682C ("FilmGrain1")

extern s32        gFilmDustTextureBuilt;     // 0x805FB5A0 (film dust texture built)
}

extern "C++" f32 lbl_805FF390;      // 0x805FF390 (float constant)

extern "C++" f32 lbl_805FF394;      // 0x805FF394 (float constant)

extern "C" {
void ScreenGrid_GetBuffers(s32 idx, s32 flag, void* c, u32** out);        // 0x80156CDC

void fn_80156F3C(s32 idx);                                      // 0x80156F3C (empty)

void Texture_FreeBlocks(void* p);                                      // 0x8015AAE8

u8* LightFog_GetCurrentParams(u8* a3);                                        // 0x8015ECA0

extern u8 gLightFogSettings[];                                       // 0x8040D500
}

void Image_RowsToTilesAndFlush(u8* p, u32 unused4, u32 flush);             // 0x8015A2E8

extern "C" {
u8*  Image_GetLinearLevel(u8* p, s32 a, s32* out, s32 b);             // 0x8015A210

void   Ribbon_Render(u8* res);                                     // 0x8010AA0C

void   Rend_SetModelMatrix(u8* m);                                       // 0x80155724

void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C

u8*    Camera_GetViewMatrix(void);                                        // 0x801D5850

void   UIRender_SetMatrix(void* unused, f32* src);                      // 0x801D679C

BOOL   ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

s32    fn_80187704(u8* table, s32 idx);                                            // 0x80187704

u8*   fn_8015EC9C(u8* tbl, f32 a, f32 b);               // 0x8015EC9C

void  SetMusicLevelClamped(f32 v);                               // 0x8020B024

void  SetMasterVolumeFractionClamped(f32 v);                               // 0x8020B078

void  SetVoiceLevelClamped(f32 v);                               // 0x8020B160

void* memcpy(void* d, const void* s, size_t n);

extern s32 gNetEnabled;            // 0x805FB974

int   SysSprintf(char* buf, const char* fmt, ...);                      // 0x80142EFC

s32   WorldGetPhase(void* world);                                       // 0x800D83A8

void* ScreenSetFindElement(void* set, u32 hash);                        // 0x80198F18

BOOL  ScreenSet_HasScreen(void* set, void* w);                                  // 0x80198C34

void  UISetText(void* el, const char* text, s32 a);                     // 0x8019EFC8
}

static const u32 kHashExplorationScreen = 0xDB1E4D0Cu;  // "exploration_screen"

static const u32 kHashTimerGroup = 0x9ACB282Du;         // "timer_group"

extern "C" {
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0 (4th arg is really the owner slot pointer)

void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                               // 0x801C83AC

extern Vec3 lbl_803E6A58;                 // 0x803E6A58

extern f32 lbl_805FEC10;                  // 0x805FEC10 (float constant)

extern f32 lbl_805FEC14;                  // 0x805FEC14 (float constant)

extern u8 lbl_803E6BF0[];  // 0x803E6BF0 (vec3 global)

s32    VerletSystem_Step(u8* obj, f64 dt);                                   // 0x801D0C04

void  TrailEffectUpdate(u8* node, f32 dt);                          // 0x801C5444

void  NodePool_FreeItem(void* list, void* item);                    // 0x801EBA20

void   LightningTree_Free(u8* list, u8* item);                             // 0x801BF398
}

typedef void (*CallbackFn)(u8* node);

extern "C" {
u32    PadGetButtons(s32 chan);                                    // 0x801B9B40

u32    PadGetHeld(s32 chan);                                       // 0x801B9B98

void   Trail_BuildRibbon(u8* node);                                      // 0x801BF4B8

void   fn_801CA7B0(u32 mode);                                      // 0x801CA7B0

void*  NodePool_AllocItem(void* p);                                       // 0x801EB94C

extern u32  lbl_805FAEB8;           // 0x805FAEB8 (pad channel)

extern u32  gAllocCallsHi;           // 0x805FB7D0

extern u32  gAllocCallsLo;           // 0x805FB7D4

extern u32  gFreeCallsHi;           // 0x805FB7D8

extern u32  gFreeCallsLo;           // 0x805FB7DC
}

extern "C++" u8 gParticleLibrary[];  // 0x8047C730 (combat results state)

extern "C" {
void BufferFree(void* p);                   // 0x801D4980

void* MemAllocDefault(u32 size);            // 0x801D4650

BOOL ScalarLess(const f32* a, const f32* b);               // 0x800533B0

void ScalarMul(f32* out, const f32* a, const f32* b);      // 0x80058214

void Vec3Dot(f32* out, const Vec3* a, const Vec3* b);      // 0x800549C0

void Vec3Length(f32* out, const Vec3* v);   // 0x80057128

void Vec3NormalizeTo(Vec3* out, const Vec3* v);            // 0x80055D9C

void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);     // 0x80053370

void  ScalarSub(u8* out, u8* a, u8* b);    // 0x800544B8 (leaf: out = a - b)

f32  ScalarGet(u8* p);                    // 0x800548EC (leaf)

BOOL fn_80058BE8(const f32* a, const f32* b);              // 0x80058BE8 (a < b)

u8*  fn_80067844(u8* p);                    // 0x80067844 (leaf: pointer at +0x5C)

void  fn_80082F20(u8* a3, u8* a4);           // 0x80082F20 (copies a Vec3)

void GX_DisableCopyFilter(void);                     // 0x8010AB3C

void GX_EnableCopyFilter(void);                     // 0x8010AB70

void fn_8016F6F0(u8* out, u8* p);           // 0x8016F6F0 (leaf)

s32  Camera_GetCurrent(void);                     // 0x801CB938 (leaf)

void Entity_TestCameraPlanes(u8* e);                    // 0x801CB988

u32  NodeList_GetNext(s32 list, u8* e);          // 0x801CBCDC (leaf)

s32  ParticleEmitter_DrawQuads(u8* e);                    // 0x801CC928

s32  fn_801CD044(u8* e, u8* ref, f32 v);    // 0x801CD044

void Rend_LoadIdentityMatrix(void);                     // 0x80155D70

extern s32 lbl_805F95D4;    // 0x805F95D4

extern s32 lbl_805F95D8;    // 0x805F95D8

extern s32 lbl_805F98A0;    // 0x805F98A0

extern s32 lbl_805FB720;    // 0x805FB720

extern s32 lbl_805FB724;    // 0x805FB724

extern s8  lbl_805FB738;    // 0x805FB738

extern f32 lbl_805FB73C;    // 0x805FB73C

extern s8  lbl_805FB740;    // 0x805FB740

extern f32 lbl_805FB744;    // 0x805FB744

extern s8  lbl_805FB748;    // 0x805FB748

extern f32 lbl_805FB74C;    // 0x805FB74C

extern f32 lbl_805FFD98;    // 0x805FFD98 (float constant)

extern f32 lbl_805FFD9C;    // 0x805FFD9C (float constant)

extern f32 lbl_805FFDA0;    // 0x805FFDA0 (float constant)

extern f32 lbl_805FFDA4;    // 0x805FFDA4 (float constant)
}

extern u8 lbl_805F91E0[];

extern u8* gNetCurrentPacket;

extern f32 lbl_805FD378;

extern f32 lbl_805FD37C;

extern "C" void fn_801219F0(u8*, f32, f32);

extern "C" void __construct_array(u8*, void (*)(void), void (*)(void*, s32), s32, s32);

extern u8 lbl_803F7250[];

extern "C" void fn_801214DC(void*);  // 0x801214DC

extern "C" {
void fn_801214E0(void);  // 0x801214E0

void TrailSystem_DrawAll(u8* arg0);  // 0x801BE3A4

void ParticleEffects_DrawSorted(u8* arg0, s32 arg1);  // 0x801CB414

void GameLog(int level, int category, const char* fmt, ...);  // 0x8000B2F0

void Trail_Draw(u8* node);  // 0x801BF714
}

extern "C" u32 fn_801CB95C(s32 a3, s32 a4);  // 0x801CB95C

extern "C" u32 NodeList_GetFirst(u8* a3);  // 0x801CB96C

extern "C" {
s32 fn_801CBCF8(u8* p, s32 bit);  // 0x801CBCF8
}

extern "C" u32 fn_801CBD10(u8* a3, u8* a4);  // 0x801CBD10

extern "C" u8* fn_801CBD28(u8* a3);  // 0x801CBD28

extern "C" f32 fn_801CBD30(u8* a3);  // 0x801CBD30

extern "C" s32 fn_801CBD38(u8* a3);  // 0x801CBD38

extern "C" {
void ParticleEffect_DrawParticleMeshes(u8* arg0);  // 0x801CBD40
}

// Sprite records are 16 bytes: key (s32) at +0xC, depth (f32) at +4. Order: larger key first,
// then larger depth first, then lower address (keeps the sort stable).
static inline BOOL RecBefore(const u8* a, const u8* b) {
    s32 ka = *(const s32*)(a + 0xC);
    s32 kb = *(const s32*)(b + 0xC);
    if (ka != kb) return ka > kb;
    f32 fa = *(const f32*)(a + 4);
    f32 fb = *(const f32*)(b + 4);
    if (fa == fb) return a < b;
    return fa > fb;
}

static inline void RecSwap(u8* a, u8* b) {
    u8 t[16];
    memcpy(t, a, 16);
    memcpy(a, b, 16);
    memcpy(b, t, 16);
}

extern "C" {
// Checks the render budget for the current display-list record; flushes if it is over.
static void CheckRendBudget(void) {
    if (sRendRecording != 0 && (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0) > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
    }
}

// Clamps a float channel value (already scaled to 0..255) to a byte.
static s32 ClampByte(s32 v) {
    if (v < 0) {
        return 0;
    }
    if (v > 0xFF) {
        return 0xFF;
    }
    return v;
}

// Resolves a pool handle (low byte = slot, high byte = generation) to its entry, or NULL.
static u8* PoolEntry(u16 h) {
    u8* pool = gTaskTable;
    u32 idx = h & 0xFF;
    if (idx < 0xFF && (h & 0xFF00) != 0) return pool + (idx << 7);
    return NULL;
}

// Runs a pool entry's callback once (state 0x40 while running, 0x80 when done).
static void PoolRun(u8* e) {
    e[0x7F] = 0x40;
    if (*(PoolCb*)(e + 0x6C) != NULL) {
        *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + 0.0f;
        e[0x7E] = (*(PoolCb*)(e + 0x6C))(e, *(void**)(e + 0x68), 0.0f);
    }
    e[0x7F] = 0x80;
}

// Normalises (x,y,z); a zero vector stays zero.
static void NormalizeOrZero(f32 x, f32 y, f32 z, f32* out) {
    f32 lenSq = z * z + (x * x + y * y);
    if (lenSq == 0.0f) {
        out[0] = out[1] = out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(lenSq);
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

// Pops one 0x18-byte command from the ring buffer at s+0x5c (head), +0x60 (tail), +0x64 (capacity),
// +0x68 (entries); returns FALSE when empty.
static BOOL HandoffQueuePop(u8* s, u8* out) {
    s32 head = *(s32*)(s + 0x5c);
    s32 tail = *(s32*)(s + 0x60);
    if (head < 0 || tail < 0) return FALSE;
    s32 cap = *(s32*)(s + 0x64);
    if (head >= 0 && head < cap) memcpy(out, *(u8**)(s + 0x68) + head * 0x18, 0x18);
    if (tail == head) {
        *(s32*)(s + 0x60) = -1;
        *(s32*)(s + 0x5c) = -1;
    } else {
        *(s32*)(s + 0x5c) = (head + 1) % cap;
    }
    return TRUE;
}

static inline BOOL HandoffQueueEmpty(u8* s) {
    return *(s32*)(s + 0x5c) < 0 || *(s32*)(s + 0x60) < 0;
}
}

// Display-list overflow check used between draw stages: flushes when the current list is over budget.
static inline void RendBudgetCheck(void) {
    if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
    }
}

// Writes the quad index list: per quad four indices, each sent three times (n, n+1, n+3, n+2), the
// base advancing by 4. Indices are bytes or halfwords depending on the vertex count.
static void WriteQuadIndices(s32 n, bool wide) {
    u32 idx = 0;
    for (s32 i = 0; i < n; i++) {
        u32 order[4] = {idx, idx + 1, idx + 3, idx + 2};
        for (s32 k = 0; k < 4; k++) {
            for (s32 t = 0; t < 3; t++) {
                if (wide) GXWGFifo._u16 = (u16)order[k];
                else GXWGFifo._u8 = (u8)order[k];
            }
        }
        idx = wide ? (u16)(idx + 4) : (u8)(idx + 4);
    }
}

// Normalizes (x, y, z) into out[0..2]; a zero-length vector gives zeros (original: frsqrte plus
// two Newton steps).
static void Norm3(f32 x, f32 y, f32 z, f32* out) {
    f32 len2 = (z * z) + ((x * x) + (y * y));
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

// Clamps a colour channel to 0..255.
static s32 ClampColorByte(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

static inline u8 HexNibble(u8 c) {
    if (c >= '0' && c <= '9') return (u8)(c - '0');
    if (c >= 'a' && c <= 'f') return (u8)(c - 'a' + 10);
    return 0;
}

static inline void StateOneChannelOneTex(void) {
    Bp(0xFE00000F); Bp(1);
    XfHead(0, 0x103F); GXWGFifo._u32 = 1;
    Bp(0xFE003C00); Bp(0);
    XfHead(0, 0x100E); GXWGFifo._u32 = 0x442;
    XfHead(0, 0x1010); GXWGFifo._u32 = 0x442;
    Bp(0x28380040);
    Bp(0xC008F8AF);
    Bp(0xC108F2F0);
}

static inline void StateOneChannelNoTex(void) {
    Bp(0xFE00000F); Bp(0);
    XfHead(0, 0x103F); GXWGFifo._u32 = 0;
    Bp(0xFE003C00); Bp(0);
    XfHead(0, 0x100E); GXWGFifo._u32 = 0x442;
    XfHead(0, 0x1010); GXWGFifo._u32 = 0x442;
    Bp(0x28380000);
    Bp(0xC008FFFA);
    Bp(0xC108FFD0);
}

static inline void StateTwoStages(void) {
    Bp(0xFE00000F); Bp(1);
    XfHead(0, 0x103F); GXWGFifo._u32 = 1;
    Bp(0xFE003C00); Bp(0x400);
    XfHead(0, 0x1010); GXWGFifo._u32 = 0x441;
    Bp(0x283C0000);
    Bp(0xC008F2A4);
    Bp(0xC108E6F0);
    Bp(0xC208F80F);
    Bp(0xC308F070);
}

// Binds a film texture object (u16 size at +4/+6, bytes at +0xD..+0x13, image pointers at
// +0x18/+0x1C) to texture unit 0: only re-sends the image setup when the image changed.
static inline void LoadFilmTexture(u8* t) {
    Bp(0xFE000060);
    Bp(((u32)t[0x12] << 5) | 0x80000000u);
    u32 imgAddr = *(u32*)(t + 0x18);
    if ((u32)gCachedTexImageAddr[0] != imgAddr || gCachedTlutIndex[0] != 0) {
        gTextureLoadCounter++;
        gCachedTexImageAddr[0] = (s32)imgAddr;
        gCachedTlutIndex[0] = 0;
        u32 cfg = (*(u32*)gTexFormatTable);
        u8 idx = t[0x13];
        s32 second = *(s32*)(lbl_80348A10 + idx * 0x20);
        Bp(((u32)(t[0xF] - 1) & 0xF) << 12 | 0x84000000u);
        Bp(((u32)*(u16*)(t + 4) - 1) | (((u32)*(u16*)(t + 6) - 1) << 10) |
           ((u32)t[0x10] << 20) | 0x88000000u);
        Bp((*(u32*)(gTexAddressTable + idx * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
        if (second >= 0) {
            Bp(((u32)second >> 5) | 0x900D0000u | 0x8000u);
        } else {
            Bp(0x90000000u);
        }
        Bp(((*(u32*)(t + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
        if (t[0xD] != 0) {
            u32 g = (cfg >> 9) & 0x3FF;
            Bp(((g | 0x98000000u) & ~0x3FC00u) | (((u32)t[0x11] << 10) & 0x3FC00u));
            Bp(0xFEFFFF00u);
            Bp(0x0F000000u);
            Bp(((*(u32*)(t + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
            Bp(((g | 0x65000000u) & ~0x1FC00u) | ((((s32)t[0xD] >> 1) << 10) & 0x1FC00u));
            Bp(0xFEFFFF00u);
            Bp(0x0F000000u);
        }
    }
    Bp(((u32)*(u16*)(t + 4) - 1) | 0x30000000u);
    Bp(((u32)*(u16*)(t + 6) - 1) | 0x31000000u);
}

// Two-stage state with everything switched off (the teardown of StateTwoStages).
static inline void StateTwoStagesOff(void) {
    Bp(0xFE00000F); Bp(0);
    XfHead(0, 0x103F); GXWGFifo._u32 = 0;
    Bp(0xFE003C00); Bp(0);
    XfHead(0, 0x1010); GXWGFifo._u32 = 0x441;
    Bp(0x28380000);
    Bp(0xC008F2A4);
    Bp(0xC108E6F0);
}

extern "C" {
// Looks up the glyph record for character ch in the font table's hash chain (0x10-byte records,
// first u16 = character code, chains stay within the same ch & 0x3F bucket). NULL when absent.
static u8* FontFindGlyph(u8* table, u8 ch) {
    u8* blk = *(u8**)(table + 0x10);
    u8* p = blk + 0x8C + blk[3] * 4 + *(u16*)(blk + (ch & 0x3F) * 2 + 0xC) * 0x10;
    for (;;) {
        u32 v = *(u16*)p;
        if (v == 0) return NULL;
        if (v == ch) return p;
        if ((v & 0x3F) != (u32)(ch & 0x3F)) return NULL;
        p += 0x10;
    }
}

// Queues one glyph quad: takes a node from the table's free list (+0xC), appends it to the list of
// the glyph's texture page (0xC-byte heads at +4, page chosen through the two-entry cache at +0x14)
// and fills in its position, size, tag and page offset.
static void FontQueueGlyph(u8* table, u8* g, s32 x, s32 y, s32 tag) {
    if ((s8)g[0xC] == 0) return;
    s32 page = g[0xE];
    s32 idx;
    s16 c0 = *(s16*)(table + 0x14);
    if (c0 == page) {
        idx = *(s16*)(table + 0x18);
    } else {
        s16 c1 = *(s16*)(table + 0x16);
        if (c1 == page) {
            idx = *(s16*)(table + 0x1A);
            s16 i0 = *(s16*)(table + 0x18);
            *(s16*)(table + 0x16) = c0;
            *(s16*)(table + 0x14) = c1;
            *(s16*)(table + 0x1A) = i0;
            *(s16*)(table + 0x18) = (s16)idx;
        } else {
            idx = fn_80187704(table, page);
        }
    }
    u8* node = *(u8**)(table + 0xC);
    if (node == NULL) return;
    *(u8**)(table + 0xC) = *(u8**)(node + 0x0);
    *(u8**)(node + 0x0) = NULL;
    u8* head = *(u8**)(table + 0x4) + idx * 0xC;
    u8** tail = *(u8***)(head + 0x8);
    if (tail != NULL) *tail = node;
    else *(u8**)(head + 0x4) = node;
    *(u8**)(*(u8**)(table + 0x4) + idx * 0xC + 0x8) = node;
    *(s32*)(node + 0x4) = tag;
    *(s16*)(node + 0xC) = (s16)(x + (s8)g[0xA]);
    *(s16*)(node + 0xE) = (s16)(y + (s8)g[0xB]);
    *(u16*)(node + 0x10) = *(u16*)(g + 0x2);
    *(u16*)(node + 0x12) = *(u16*)(g + 0x4);
    *(s16*)(node + 0x8) = (s8)g[0xC];
    *(s16*)(node + 0xA) = (s8)g[0xD];
}

// True when the network driver exists, is active (gNetActive and gNetEnabled) and its virtual
// slot 0x34 reports ready.
static BOOL Net_IsDriverReady(void) {
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL) {
        typedef BOOL (*Fn)(void*);
        return (*(Fn*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0;
    }
    return FALSE;
}

// Recursively releases the 6-way child tree below node: leaves (4th level) are handed to
// LightningTree_Free, every visited child is freed through its owner's list (+0x68 of its object).
static void SweepTree(u8* list, u8* node, s32 depth) {
    for (s32 i = 0; i < 6; i++) {
        u8* c = *(u8**)(node + 4 + i * 4);
        if (c == NULL) {
            continue;
        }
        if (depth < 2) {
            SweepTree(list, c, depth + 1);
        } else {
            for (s32 k = 0; k < 6; k++) {
                u8* leaf = *(u8**)(c + 4 + k * 4);
                if (leaf != NULL) {
                    LightningTree_Free(list, leaf);
                }
            }
        }
        NodePool_FreeItem(*(void**)(*(u8**)c + 0x68), c);
    }
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBp(u32 v) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = v;
}

// Menu list helpers. Items are intrusive: the link at (item - 4) points at the previous item's
// link, the link at (item - 8) at the next item's link; item = link + 8. The list owner at +0x60
// of the menu has the tail link at +0x14.
static u8* MenuPrev(u8* item) {
    u8* l = *(u8**)(item - 4);
    return l != NULL ? l + 8 : NULL;
}

static u8* MenuNext(u8* item) {
    u8* l = *(u8**)(item - 8);
    return l != NULL ? l + 8 : NULL;
}

static u8* MenuTail(u8* menu) {
    u8* l = *(u8**)(*(u8**)(menu + 0x60) + 0x14);
    return l != NULL ? l + 8 : NULL;
}

// Repeat count for held modifier buttons (D-pad style accelerators).
static s16 MenuStepCount(u32 held) {
    s16 n = 1;
    if (held & 0x1000) n = 3;
    if (held & 0x2000) n = (s16)(n + 4);
    if (held & 0x10) n = (s16)(n + 8);
    if (held & 0x20) n = (s16)(n + 0x10);
    return n;
}
}

// 0x80009BDC
extern "C" void fn_80009BDC(void) {}

extern "C" {
// 0x80009BE0
// Per-frame refresh: resets the camera matrix, queues the GX line/fog state when the shadow flag
// asks for it, preloads every loaded zone's resources, then releases the held effect.
// The original is an inlined helper called with idx = -1, so its other branches (effect
// spawn/update, plus a GX block that the entry jump skips) are statically dead and omitted.
void fn_80009BE0(void) {
    f32 mtx[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    UIRender_SetMatrix(gCamera, mtx);
    Vec3 axis = QuatGetAxisY((const Quat*)(*(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4) + 0xC));
    (void)axis;
    Rend_SetModelMatrix(Camera_GetViewMatrix());

    u8 flags = gGXShadowFlags;
    if (flags & 2) {
        gGXShadowFlags = flags & ~2;
        if (flags & 1) {
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x441;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC008F2A4u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC108E6F0u;
        } else {
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC008FFFAu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC108FFD0u;
        }
    }

    // Preload resources of every loaded zone.
    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
        if (ZoneIsLoaded(gWorldState, zone)) {
            u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 off = 0;
            for (s32 i = 0; i < (s32)*(u8*)(res + 0xA4); i++) {
                Ribbon_Render(*(u8**)(res + 0xA0) + off);
                off += 0x4C;
            }
        }
    }

    u8* held = *(u8**)(gGame + 0x138);
    if (held != NULL) fn_801C849C(gParticleEffectMgr, held);
}

// 0x8000A6AC
// World draw pass. With the world ready: sets up the main view and camera, runs the effect and
// screen-set passes, then renders the mirrored (negated first row) view into the camera copy at
// gGameSession+0x1680 and makes it the active camera. Without a world: draws an empty frame
// with an identity camera.
void GameSession_DrawWorld(void) {
    u8* sets = gGameSession + 0x20;
    u8* view;
    if (sWorldReady != 0 && gWorldDrawEnabled != 0) {
        if (gViewMatrixMode != 1) {
            f32 m[3][4];
            gViewMatrixMode = 1;
            Camera_RestoreSavedAspect();
            view = (u8*)gMainView;
            *(s32*)(view + 0x188) = 1;
            Fog_EnableOnce();
            u8* cam = *(u8**)(gScriptCtx + 4);
            (*(CamMatrixFn*)(*(u8**)cam + 0x38))(cam, &m[0][0]);
            CameraSetMatrix(gCamera, m);
            ShadowDepthTest_Enable();
            ShadowDepthWrite_Enable();
            gGXShadowFlags |= 8;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE00C000u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
        }
        fn_80133E60(gWorldState);
        RendBudgetCheck();
        fn_80009BE0();
        fn_801214DC(sets + 0x10);
        u8* v = fn_801D66B4();
        Camera_SetAspect(*(f32*)(v + 0x8) + lbl_805FAE6C, *(f32*)(v + 0xC) - 2.0f * lbl_805FAE6C);
        ShadowDepthWrite_Disable();
        LineStrips_Draw(gLineStrips);
        Camera_RestoreSavedAspect();
        ShadowDepthWrite_Enable();
        ParticleEffects_DrawSorted(gParticleEffectMgr, 0);
        TrailSystem_DrawAll(gEffectEntryList);   // asm also leaves the frame delta (gWorldState+0xC) in f1; the callee ignores it
        EffectTable_Draw(gEffectTable);
        sPendingWorldReset = 0;
        CameraStack_Pop((void*)gMainView);
        RendBudgetCheck();
        ScreenSetsDraw(*(void**)(sets + 0xDB0), 0);
        if ((s8)lbl_805FAE71 == 0) {
            TimeStamp_SetNow(lbl_805FAE78);
            lbl_805FAE71 = 1;
        }
        f32 frameDt = TimerReset(lbl_805FAE78);
        EffectManager_Update(gFrameFx, frameDt);  // dt is TimerReset's return value, still in f1 in the asm
        fn_801620BC(gFrameFx);
        if (lbl_805FAE70 == 0) {
            RendClear(4, 0, 0, 1.0f);
        }
        if (lbl_805F81A4 != 0 && !(gGXShadowFlags & 4)) {
            u8 flags = gGXShadowFlags;
            s32 w = gGXShadowWord;
            gGXShadowFlags = flags | 4;
            w &= ~0x40;
            gGXShadowWord = w;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = (u32)w | 0x43000000u;
            u32 b = gAlphaTestRef;
            b = (b & ~0x00FF0000u) | ((u32)gAlphaTestFunc << 16);
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = b | 0xF3380000u;
        }
        ScreenSetsDraw(*(void**)(sets + 0xDB0), 1);
        RendBudgetCheck();
        View_PushCamera((void*)gMainView);
        ShadowDepthTest_Enable();
        fn_801D7728(gCamera);
        DebugArrow_DrawQueued(gCamera);
        fn_801D81FC(gCamera);
        Beam_DrawQueued(gCamera);
        DebugLine_FlushQueued();
        DebugQuad_FlushQueued();
        ShadowDepthTest_Disable();
        fn_801214E0();
        MemStats_Reset(gInputLock);
        CameraStack_Pop((void*)gMainView);
        RendBudgetCheck();

        // Second view setup, then render again from the mirrored camera.
        f32 m2[3][4];
        gViewMatrixMode = 1;
        Camera_RestoreSavedAspect();
        view = (u8*)gMainView;
        *(s32*)(view + 0x188) = 1;
        u8* cam = *(u8**)(gScriptCtx + 4);
        (*(CamMatrixFn*)(*(u8**)cam + 0x38))(cam, &m2[0][0]);
        CameraSetMatrix(gCamera, m2);
        ShadowDepthTest_Enable();
        ShadowDepthWrite_Enable();
        gGXShadowFlags |= 8;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0xFE00C000u;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
        View_PushCamera((void*)gMainView);

        // Mirrored view record (0x1A4 bytes) copied from the main view, first three floats negated.
        u8* mir = gGameSession + 0x1680;
        view = (u8*)gMainView;
        for (u32 off = 0; off < 0x1A4; off += 4) {
            *(u32*)(mir + off) = *(u32*)(view + off);
        }
        view = (u8*)gMainView;
        u8* mir2 = gGameSession + 0x1828;
        for (u32 off = 0; off < 0x30; off += 4) {
            *(u32*)(mir2 + off) = *(u32*)(view + off);
        }
        f32 nx = -*(f32*)(view + 0x0);
        f32 ny = -*(f32*)(view + 0x4);
        f32 nz = -*(f32*)(view + 0x8);
        *(f32*)(mir2 + 0x0) = nx;
        *(f32*)(mir2 + 0x4) = ny;
        *(f32*)(mir2 + 0x8) = nz;
        *(f32*)(mir + 0x0) = nx;
        *(f32*)(mir + 0x4) = ny;
        *(f32*)(mir + 0x8) = nz;
        fn_8016E304(mir);
        gUIActiveCamera = mir;
        ParticleEffects_DrawSorted(gParticleEffectMgr, 1);
        ScreenSetsDraw(*(void**)(sets + 0xDB0), 2);
        *(s32*)((u8*)gMainView + 0x188) = 1;
        VertexBatchReset();
        CameraStack_Pop((void*)gMainView);
        RendBudgetCheck();
    } else {
        Rend_ApplyPendingRenderMode();
        View_PushCamera((void*)gMainView);
        Camera_SetAspect(0.5f, 1000.0f);
        *(s32*)((u8*)gMainView + 0x188) = 0;
        f32 id[3][4];
        id[0][0] = 1.0f; id[0][1] = 0.0f; id[0][2] = 0.0f; id[0][3] = 0.0f;
        id[1][0] = 0.0f; id[1][1] = 1.0f; id[1][2] = 0.0f; id[1][3] = 0.0f;
        id[2][0] = 0.0f; id[2][1] = 0.0f; id[2][2] = 1.0f; id[2][3] = 0.0f;
        CameraSetMatrix(gCamera, id);
        Fog_Disable();
        gGXShadowFlags &= ~8;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0xFE00C000u;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0;
        ShadowDepthTest_Disable();
        ShadowDepthWrite_Enable();
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0xFE000FE0u;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0x410004A0u;
        MemStats_Reset(gInputLock);
        CameraStack_Pop((void*)gMainView);
    }
}

// 0x8000AF80
// Adjusts one of the two pause counters (+0x13C when `which`, else +0x138) up or down, updates
// the paused flag (bit 1 of +0x3C), pauses/resumes audio and the screen sets, and saves/restores
// the time scale. Returns the previous paused flag.
s32 Game_AdjustPauseCounter(u8* p, s32 up, s32 unused, s32 which) {
    s32 was = (*(u32*)(p + 0x3C) >> 1) & 1;
    if (which != 0) {
        if (up != 0) {
            *(s32*)(p + 0x13C) = *(s32*)(p + 0x13C) + 1;
        } else {
            s32 c = *(s32*)(p + 0x13C);
            if (c > 0) *(s32*)(p + 0x13C) = c - 1;
        }
    } else if (up != 0) {
        *(s32*)(p + 0x138) = *(s32*)(p + 0x138) + 1;
    } else {
        s32 c = *(s32*)(p + 0x138);
        if (c != 0) *(s32*)(p + 0x138) = c - 1;
    }
    if ((*(s32*)(p + 0x138) + *(s32*)(p + 0x13C)) != 0) {
        *(u32*)(p + 0x3C) |= 2;
    } else {
        *(u32*)(p + 0x3C) &= ~2u;
    }
    if (*(u32*)(p + 0x3C) & 2) {
        AudioSetPaused(gAudio, 1);
        *(u8*)((u8*)gScreenSets + 0x94) = 1;
        gEffectEntryList[2] = 1;
        gCameraShakeAmount = 0.0f;
    } else {
        AudioSetPaused(gAudio, 0);
        *(u8*)((u8*)gScreenSets + 0x94) = 0;
        gEffectEntryList[2] = 0;
    }
    if (up != 0) {
        *(f32*)(p + 0x144) = Game_GetTimeScale();
        Game_SetTimeScale(1.0f);
    } else {
        Game_SetTimeScale(*(f32*)(p + 0x144));
    }
    return was;
}

// 0x8000B0E4
// Pushes a 0x18-byte command record onto the ring buffer (head +0x5C, tail +0x60, capacity +0x64,
// records at +0x68) when the movie player is ready; otherwise hands it to NetScriptCall_Execute(cmd, 2).
// On success switches the state at +0x18 to 8 (flag +0x50). Returns 1 when queued.
s32 NetScriptCall_Queue(u8* q, u8* cmd) {
    s32 queued = 0;
    if (cmd == NULL) return 0;
    if (Net_IsDriverReady()) {
        if (NetDriver_IsServerOrOffline()) {
            s32 pushed = 0;
            if (cmd != NULL) {
                u8* rec;
                s32 head = *(s32*)(q + 0x5C);
                s32 next = (*(s32*)(q + 0x60) + 1) % *(s32*)(q + 0x64);
                if (head == next) {
                    rec = NULL;  // full
                } else {
                    *(s32*)(q + 0x60) = next;
                    if (head < 0) {
                        *(s32*)(q + 0x5C) = next;
                        *(s32*)(q + 0x54) = 1;
                    }
                    s32 idx = *(s32*)(q + 0x60);
                    s32 ok;
                    if (idx < 0 || idx >= *(s32*)(q + 0x64)) {
                        ok = 0;
                    } else {
                        s32 cap = *(s32*)(q + 0x64);
                        s32 h = *(s32*)(q + 0x5C);
                        s32 lo = idx;
                        s32 hi = idx;
                        if (idx < h) {
                            lo = idx + cap;
                            hi = idx + cap;
                        }
                        ok = (h <= lo && lo <= hi);
                    }
                    rec = ok ? *(u8**)(q + 0x68) + idx * 0x18 : NULL;
                }
                if (rec != NULL) {
                    pushed = 1;
                    memcpy(rec, cmd, 0x18);
                } else {
                    GameLog(4, 0, "QueueCommand failed.\n");
                }
            }
            if (pushed != 0) {
                if (*(s32*)(q + 0x18) != 8) {
                    *(s32*)(q + 0x18) = 8;
                    *(s32*)(q + 0x50) = 1;
                }
                queued = 1;
            }
        } else {
            NetScriptCall_Execute(cmd, 2);
        }
    }
    return queued;
}

// 0x8000B2F0
// Debug log stub: the original only spills its argument registers to the stack and returns.
void GameLog(int level, int category, const char* fmt, ...) {
    (void)level;
    (void)category;
    (void)fmt;
}

// 0x8000B340
// Movie hand-off state machine (state at +0x50): drains the queued commands, waits for them to
// be consumed, and finally resets the session.
void MovieHandOff_Update(u8* s) {
    if (!NetDriver_IsServerOrOffline()) return;
    switch (*(s32*)(s + 0x50)) {
    case 1:
        lbl_805FAE80 = 0;
        *(s32*)(s + 0x12c) = 0;
        *(s32*)(s + 0x130) = 0;
        *(s32*)(s + 0x134) = 0;
        if (!HandoffQueueEmpty(s)) {
            Game_AdjustPauseCounter(s, 1, 1, 0);
            *(s32*)(s + 0x50) = 2;
        } else {
            *(s32*)(s + 0x50) = 0;
        }
        break;
    case 2: {
        u32 v = *(u32*)(s + 0x12c);
        if (v & 1) {
            *(u32*)(s + 0x12c) = v & ~1u;
            *(s32*)(s + 0x50) = 3;
        }
        break;
    }
    case 3: {
        u8 cmd[0x18];
        while (!HandoffQueueEmpty(s)) {
            if (HandoffQueuePop(s, cmd)) {
                NetScriptCall_Execute(cmd, 1);
                *(s32*)(s + 0x130) += 1;
                *(s32*)(s + 0x134) += 1;
            } else {
                *(s32*)(s + 0x50) = 6;
            }
        }
        *(s32*)(s + 0x50) = 4;
        break;
    }
    case 4:
        if (*(s32*)(s + 0x130) <= 0) {
            *(s32*)(s + 0x130) = 0;
            *(s32*)(s + 0x50) = 5;
        }
        break;
    case 5:
        if (*(s32*)(s + 0x134) <= 0) {
            *(s32*)(s + 0x134) = 0;
            if (!HandoffQueueEmpty(s)) *(s32*)(s + 0x50) = 3;
            else                       *(s32*)(s + 0x50) = 6;
            u8 flag = lbl_805FAE80;
            *(s32*)(s + 0x12c) = 0;
            if (flag) lbl_805FAE80 = 0;
        } else if (lbl_805FAE80 == 0) {
            lbl_805FAE80 = 1;
        }
        break;
    case 6:
        Game_AdjustPauseCounter(s, 0, 0, 0);
        *(s32*)(s + 0x50) = 0;
        *(s32*)(s + 0x12c) = 0;
        *(s32*)(s + 0x130) = 0;
        *(s32*)(s + 0x134) = 0;
        *(s32*)(s + 0x18) = 5;
        fn_8012AAD8(gWorldState);
        break;
    }
}

// 0x80012CB0
// Per-frame countdown timer shown in the "timer_group" UI group (time left at +0x200, shown
// flag at +0x208). Counts down in game state 5 / world phase 2; phase 1 resets and hides it.
void GameUpdateCountdownTimer(u8* p, f32 dt) {
    if (!(*(f32*)(p + 0x200) > 0.0f)) return;
    s32 v = *(s32*)(gGame + 0xD620);
    if (v == 0) v = *(s32*)(gGame + 0xD5F0);
    if (v == 0) return;
    s32 phase = WorldGetPhase(gGame + 0xD5F0);
    void* set = ScreenSetsCurrent(gScreenSets);
    u8* el = NULL;
    s32 show = 0;
    if (set != NULL && ScreenSet_HasScreen(set, ScreenSetFindWidget(set, kHashExplorationScreen)) &&
        *(u8*)(p + 0x208) != 0) {
        UIElement_SetVisibleFlag(kHashTimerGroup, 1);
        el = (u8*)ScreenSetFindElement(set, 0x52B01273u);
    }
    if (Conversation_IsActiveOrPending() == 0 && *(s32*)(gScriptCtx + 0x18) == 5 && phase == 2) {
        f32 t = *(f32*)(p + 0x200) - dt;
        *(f32*)(p + 0x200) = t;
        if (t < 0.0f) *(f32*)(p + 0x200) = 0.0f;
        if (*(f32*)(p + 0x200) > 0.0f && *(u8*)(p + 0x208) != 0) show = 1;
    } else if (phase == 1) {
        *(u8*)(p + 0x208) = 0;
        *(f32*)(p + 0x200) = -1.0f;
        void* set2 = ScreenSetsCurrent(gScreenSets);
        if (set2 != NULL && ScreenSet_HasScreen(set2, ScreenSetFindWidget(set2, kHashExplorationScreen)))
            UIElement_SetVisibleFlag(kHashTimerGroup, 0);
        return;
    }
    if (show != 0 && el != NULL) {
        if (!(*(u32*)(el + 0x64) & 2))
            (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x2c))(el, 2);
        f32 t = *(f32*)(p + 0x200);
        s32 mins = (s32)(t / 60.0f);
        char buf[32];
        SysSprintf(buf, "%d:%02d", mins, (s32)(t - (f32)(mins * 60)));
        UISetText(el, buf, 1);
        return;
    }
    if (el != NULL && (*(u32*)(el + 0x64) & 2)) {
        (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 2);
        UIElement_SetVisibleFlag(kHashTimerGroup, 0);
    }
}

// 0x80013D54
// Resets the 4-field setting record and feeds the three tuning values (0.4, 0.5, 0.7) to the
// audio-ish setters, then blends the world values at +0x1A84/+0x1A88 (clamped to 1.0..1.4 and
// -0.15..0.15) with 1.4/-0.15 or 1.0/0.15 into the two floats at +4/+8 of two fn_8015EC9C slots.
void GameSettings_SetDefaults(u8* r) {
    *(u8*)(r + 0x10) = 0;
    *(u8*)(r + 0x11) = 0;
    *(s32*)(r + 0x0) = 4;
    SetMusicLevelClamped((f32)4 / 10.0f);
    *(s32*)(r + 0x8) = 5;
    SetMasterVolumeFractionClamped((f32)5 / 10.0f);
    *(s32*)(r + 0x4) = 7;
    SetVoiceLevelClamped((f32)7 / 10.0f);
    *(s32*)(r + 0xC) = 5;
    f32 t = (f32)5 / 10.0f;
    u8* w = *(u8**)gWorldState;
    f32 x = *(f32*)(w + 0x1A84);
    f32 hi;
    if (x < 1.0f) hi = 1.0f;
    else if (x > 1.4f) hi = 1.4f;
    else hi = x;
    f32 y = *(f32*)(w + 0x1A88);
    f32 lo;
    if (y < -0.15f) lo = -0.15f;
    else if (y > 0.15f) lo = 0.15f;
    else lo = y;
    if (t < 0.5f) {
        f32 u = t / 0.5f;
        f32 v = 1.4f + u * (hi - 1.4f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, 1.4f, u) + 0x4) = v;
        u = t / 0.5f;
        v = -0.15f + u * (lo - -0.15f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, -0.15f, u) + 0x8) = v;
    } else {
        f32 u = (t - 0.5f) / 0.5f;
        f32 v = hi + u * (1.0f - hi);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 0x4) = v;
        u = (t - 0.5f) / 0.5f;
        v = lo + u * (0.15f - lo);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 0x8) = v;
    }
}

// 0x80013F8C
// Maps three 0..10 settings from the record onto the audio/shadow tuning: the first two go to
// SetMusicLevelClamped / SetMasterVolumeFractionClamped (as 0..1), the third (+0xC) drives a two-segment curve through the
// world tuning values (+0x1A84 clamped to 1..1.4, +0x1A88 clamped to -0.15..0.15) into table gLightFogSettings.
void GameSettings_Apply(u8* arg0) {
    u32 s2 = *(u32*)(arg0 + 0xC);
    u32 c2 = 10;
    if (s2 < 10) c2 = s2;
    f32 t = (f32)c2 / 10.0f;
    u32 s0 = *(u32*)(arg0 + 0x0);
    u32 c0 = 10;
    if (s0 < 10) c0 = s0;
    SetMusicLevelClamped((f32)c0 / 10.0f);
    u32 s1 = *(u32*)(arg0 + 0x8);
    u32 c1 = 10;
    if (s1 < 10) c1 = s1;
    SetMasterVolumeFractionClamped((f32)c1 / 10.0f);

    u8* w = *(u8**)gWorldState;
    f32 a = *(f32*)(w + 0x1A84);
    f32 hi;
    if (a < 1.0f) {
        hi = 1.0f;
    } else if (a > 1.4f) {
        hi = 1.4f;
    } else {
        hi = a;
    }
    f32 b = *(f32*)(w + 0x1A88);
    f32 lo;
    if (b < -0.15f) {
        lo = -0.15f;
    } else if (b > 0.15f) {
        lo = 0.15f;
    } else {
        lo = b;
    }
    if (t < 0.5f) {
        f32 k = t / 0.5f;
        f32 v = 1.4f + k * (hi - 1.4f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, 1.4f, k) + 4) = v;
        k = t / 0.5f;
        v = -0.15f + k * (lo - -0.15f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, -0.15f, k) + 8) = v;
        return;
    }
    f32 k = (t - 0.5f) / 0.5f;
    f32 v = hi + k * (1.0f - hi);
    *(f32*)(fn_8015EC9C(gLightFogSettings, k, 0.5f) + 4) = v;
    k = (t - 0.5f) / 0.5f;
    v = lo + k * (0.15f - lo);
    *(f32*)(fn_8015EC9C(gLightFogSettings, k, 0.5f) + 8) = v;
}
}

// 0x80058C00
extern "C" s32 fn_80058C00(f32 f1) {
    if (!(f1 > lbl_805FD37C)) return 0;
    if (!(f1 < lbl_805FD378)) return 0;
    return 1;
}

// 0x800D59D4
extern "C" s32 fn_800D59D4(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x60);
}

extern "C" {
// 0x800D59F4
// Sets the byte flag at +0x9C of the attached object; turning it on spawns the effect for its
// kind (4 or 0x10) at its position with the object as owner, turning it off releases the effect.
void fn_800D59F4(u8* arg0, s32 arg1) {
    u8* obj = *(u8**)(*(u8**)arg0 + 0x14);
    if (obj == NULL) return;
    *(u8*)(obj + 0x9c) = (u8)arg1;
    obj = *(u8**)(*(u8**)arg0 + 0x14);
    if (obj == NULL) return;
    if (arg1 != 0 && *(s32*)(obj + 0x50) == 0) {
        s32 kind = *(s32*)(obj + 0x40);
        f32 pos[4];
        if (kind == 0x10) {
            pos[0] = *(f32*)(obj + 0x34);
            pos[1] = *(f32*)(obj + 0x38);
            pos[2] = *(f32*)(obj + 0x3c);
            pos[3] = 0.0f;
            SpawnEffectAt(gParticleEffectMgr, 0xE8774AA7u, pos, (u8**)(obj + 0x50));
        } else if (kind == 4) {
            pos[0] = *(f32*)(obj + 0x34);
            pos[1] = *(f32*)(obj + 0x38);
            pos[2] = *(f32*)(obj + 0x3c);
            pos[3] = 0.0f;
            SpawnEffectAt(gParticleEffectMgr, 0x8BEBBC3Du, pos, (u8**)(obj + 0x50));
        }
    } else if (arg1 == 0) {
        u8* fx = *(u8**)(obj + 0x50);
        if (fx != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, fx);
            *(u8**)(*(u8**)(*(u8**)arg0 + 0x14) + 0x50) = NULL;
        }
    }
}

// 0x8010A74C
void fn_8010A74C(void) {
    lbl_803E6A58.x = lbl_805FEC10;
    lbl_803E6A58.y = lbl_805FEC14;
    lbl_803E6A58.z = lbl_805FEC10;
}

// 0x8010A76C
// Random jitter of the entries (0x28 bytes each, count at +0x24) while flag 2 of +0x30 is set:
// counts down the timer at +0x44 (dt clamped to 0..1/30 s); when it expires picks a random
// entry with a zero state byte (+0x24, up to 5 tries) and a new timer of 3..10 s. The picked
// entry's vector at +0x18 is offset by random amounts in [20, 100] * scale (+0x3C) for the
// duration of VerletSystem_Step and then restored. Sets +0x48 to 1.
void fn_8010A76C(u8* self, f32 dt) {
    if ((*(s32*)(self + 0x30) & 2) == 0) return;
    f32 d = 0.0f;
    if (!(dt < 0.0f)) {
        d = 0.0333333f;
        if (dt <= d) d = dt;
    }
    s32 pick = -1;
    f32 saved[3];
    saved[0] = 0.0f;
    saved[1] = 0.0f;
    saved[2] = 0.0f;
    f32 timer = *(f32*)(self + 0x44) - d;
    *(f32*)(self + 0x44) = timer;
    if (timer <= 0.0f) {
        s32 tries = 5;
        s32 i;
        do {
            tries--;
            i = rand() % *(s32*)(self + 0x24);
        } while (*(u8*)(*(u8**)self + i * 0x28 + 0x24) != 0 && tries > 0);
        if (tries > 0) pick = i;
        *(f32*)(self + 0x44) = 3.0f + 7.0f * (2.3283064e-10f * (f32)RandomU32());
    }
    if (pick >= 0) {
        f32 scale = *(f32*)(self + 0x3C);
        f32 hi = 100.0f * scale;
        f32 lo = 20.0f * scale;
        u8* e = *(u8**)self + pick * 0x28;
        saved[0] = *(f32*)(e + 0x18);
        saved[1] = *(f32*)(e + 0x1C);
        saved[2] = *(f32*)(e + 0x20);
        f32 ox = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        f32 oy = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        e = *(u8**)self + pick * 0x28;
        f32 r3 = (f32)RandomU32();
        *(f32*)(e + 0x18) = *(f32*)(e + 0x18) + ox;
        *(f32*)(e + 0x1C) = *(f32*)(e + 0x1C) + oy;
        f32 oz = lo + (hi - lo) * (2.3283064e-10f * r3);
        *(f32*)(e + 0x20) = *(f32*)(e + 0x20) + oz;
    }
    VerletSystem_Step(self, d);
    if (pick >= 0) {
        u8* e = *(u8**)self + pick * 0x28;
        *(f32*)(e + 0x18) = saved[0];
        *(f32*)(e + 0x1C) = saved[1];
        *(f32*)(e + 0x20) = saved[2];
    }
    *(u8*)(self + 0x48) = 1;
}
}

// 0x8010A9F4
// True when the bits of a4 overlap the word at +0x0 of a3.
extern "C" u32 fn_8010A9F4(u8* a3, s32 a4) {
    u32 both = *(u32*)(a3 + 0x0) & (u32)a4;
    return both != 0;
}

// 0x80121434
extern "C" void fn_80121434(u8* a3, f32 f1, f32 f2) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
}

extern "C" {
// 0x80121440
// Packs four byte channels into the word at +8: a in the top byte, then b, c, d.
void fn_80121440(u8* obj, s32 a, s32 b, s32 c, s32 d) {
    *(u32*)(obj + 0x8) = ((u32)(u8)a << 24) | ((u32)(u8)b << 16) | ((u32)(u8)c << 8) | (u32)(u8)d;
}
}

// 0x8012145C
extern "C" void fn_8012145C(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0xC) = f1;
    *(f32*)(a3 + 0x10) = f2;
    *(f32*)(a3 + 0x14) = f3;
}

extern "C" {
// 0x8012146C
// Resets the global vec3 to (0, 1, 0).
void fn_8012146C(void) {
    *(f32*)(lbl_803E6BF0 + 0x0) = 0.0f;
    *(f32*)(lbl_803E6BF0 + 0x4) = 1.0f;
    *(f32*)(lbl_803E6BF0 + 0x8) = 0.0f;
}
}

// 0x8012148C
extern "C" void fn_8012148C(void) {}

// 0x80121490
extern "C" void fn_80121490(void*, f32, f32, f32) {}

// 0x80121494
extern "C" void fn_80121494(void*, void*, f32) {}

// 0x801214D8
extern "C" void fn_801214D8(u8* a3, f32 f1, f32 f2) { fn_801219F0(a3, f1, f2); }

// 0x801214DC
extern "C" void fn_801214DC(void*) {}

extern "C" {
// 0x801214E0
// Tail-calls ScreenText_Flush.
void fn_801214E0(void) {
    ScreenText_Flush();
}

// 0x80132F04
// Copies three 0x30-byte records (looked up per zone) into the slots at +0x20.
void fn_80132F04(u8* arg0) {
    s32 i;
    u8* pp = arg0;
    u8* dst = arg0;
    for (i = 0; i < 3; i++) {
        u8* z = *(u8**)(pp + 0x14);
        if (z != NULL) {
            u8* s = fn_80138864(arg0, Zone_IndexFromId(*(s32*)(z + 0x18)));
            *(s32*)(dst + 0x20) = *(s32*)(s + 0x0);
            *(s32*)(dst + 0x24) = *(s32*)(s + 0x4);
            *(s32*)(dst + 0x28) = *(s32*)(s + 0x8);
            *(s32*)(dst + 0x2C) = *(s32*)(s + 0xC);
            *(s32*)(dst + 0x30) = *(s32*)(s + 0x10);
            *(f32*)(dst + 0x34) = *(f32*)(s + 0x14);
            *(u16*)(dst + 0x38) = *(u16*)(s + 0x18);
            *(s32*)(dst + 0x3C) = *(s32*)(s + 0x1C);
            *(s32*)(dst + 0x40) = *(s32*)(s + 0x20);
            *(s32*)(dst + 0x44) = *(s32*)(s + 0x24);
            *(s32*)(dst + 0x48) = *(s32*)(s + 0x28);
            *(s32*)(dst + 0x4C) = *(s32*)(s + 0x2C);
        }
        dst += 0x30;
        pp += 4;
    }
}
}

// 0x801467D4
extern "C" void fn_801467D4(void) {}

// 0x801467D8
extern "C" void fn_801467D8(void) {
    __construct_array(lbl_803F7250, (void (*)(void))((void*)&fn_801467D4), (void (*)(void*, s32))0, 0x10, 0xFF);
}

// 0x801467F8
extern "C" void fn_801467F8(s32 a3) {
    *(s32*)lbl_805F91E0 = a3;
}

extern "C" {
// 0x8014DB90
// Builds a strip of `count` (>= 2) points into the temp buffer and submits it (prim 0x98).
// Counts 2/3/4 use dedicated builders; larger counts (capped at 32) use the generic one.
// Each builder runs twice: once on the base data, once on the data at +0x18.
void Rend_DrawPointStrip(u8* verts, s32 count) {
    s32 pairs;
    u8* dst;
    if (count < 2) return;
    if (count == 2) {
        pairs = 2;
        if (sRendDLBytesLeft < 0x60) Rend_ReserveDLBytes(0x60);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x60;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x60;
        fn_8014D834(dst, verts);
        fn_8014D834(dst + 0x18, verts + 0x18);
    } else if (count == 3) {
        pairs = 0x11;
        if (sRendDLBytesLeft < 0x340) Rend_ReserveDLBytes(0x340);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x340;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x340;
        fn_8014D190(dst, verts);
        fn_8014D190(dst + 0x18, verts + 0x18);
    } else if (count == 4) {
        pairs = 0x19;
        if (sRendDLBytesLeft < 0x4C0) Rend_ReserveDLBytes(0x4C0);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x4C0;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x4C0;
        fn_8014C8F0(dst, verts);
        fn_8014C8F0(dst + 0x18, verts + 0x18);
    } else {
        if (count > 0x20) count = 0x20;
        s32 k = count - 5;
        pairs = k * 8 + 0x21;
        s32 size = (pairs * 2 * 0x18 + 0x1F) & ~0x1F;
        if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + size;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= size;
        fn_8014B428(dst, verts, k);
        fn_8014B428(dst + 0x18, verts + 0x18, k);
    }
    Rend_DrawVertexArray(0x98, pairs * 2, dst);
}

// 0x80151E38
// Draws `quads` quads from the vertex array (0x18 bytes per vertex, 4 vertices per quad) as an
// indexed GX draw: points the CP array registers at the (flushed) vertex data, makes room in the
// display list, then writes the 0x80 draw command with the index list. Fewer than 0x40 quads use
// byte indices, otherwise halfword indices.
void Rend_DrawIndexedQuads(s32 quads, void* verts) {
    u8* v = (u8*)verts;
    s32 vcount = quads << 2;
    FlushDataCache(v, vcount * 0x18);
    XfHead(0, 0x1008);
    GXWGFifo._u32 = 0x11;
    Cp(0xA0, (u32)((uintptr_t)(v + 0xC) & 0x3FFFFFFF));
    Cp(0xA2, (u32)((uintptr_t)(v + 8) & 0x3FFFFFFF));
    Cp(0xA4, (u32)((uintptr_t)v & 0x3FFFFFFF));
    Cp(0xB0, 0x18);
    Cp(0xB2, 0x18);
    Cp(0xB4, 0x18);
    if (quads < 0x40) {
        Cp(0x50, 0x4400);
        Cp(0x60, 2);
        GXWGFifo._u8 = 0x48;
        EnsureDLRoom(quads * 0xC + 0x10C0);
    } else {
        Cp(0x50, 0x6600);
        Cp(0x60, 3);
        GXWGFifo._u8 = 0x48;
        EnsureDLRoom(quads * 0x18 + 0x10C0);
    }
    GXWGFifo._u8 = 0x80;
    GXWGFifo._u16 = (u16)vcount;
    WriteQuadIndices(quads, quads >= 0x40);
}

// 0x80163010
// Slot step handler on slot[+0x18] (mirrored to slot[+0x1C]): same state machine as 0x80162D70.
void fn_80163010(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + *dt;
        *dt = lbl_805FF390;
        if (*(f32*)(slot + 0x18) >= lbl_805FF394) {
            *(f32*)(slot + 0x18) = lbl_805FF394;
            *state = 2;
        }
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x18);
        return;
    case 2:
        if (flag != 0) {
            *(f32*)(slot + 0x18) = lbl_805FF394;
            *(f32*)(slot + 0x1C) = lbl_805FF394;
            *state = 3;
        }
        *dt = lbl_805FF390;
        return;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - *dt;
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x18);
        *dt = lbl_805FF390;
        if (*(f32*)(slot + 0x18) <= lbl_805FF390) {
            *state = 4;
        }
        return;
    }
}

// 0x801630F0
// Scales three 4-float vectors (+0x60, +0x70, +0x80) of the global record by a blend toward the
// slot's factors, and fills a 576-word buffer with white whose alpha follows the slot fade.
void fn_801630F0(u8* arg0, u8* arg1) {
    if (*(f32*)(arg1 + 0x18) > 0.0f) {
        f32 t = *(f32*)(arg1 + 0x10) * *(f32*)(arg1 + 0x1C);
        f32 k;
        f32 v[4];
        u8* r;
        f32* pf;
        u32* buf;
        u32 color;
        s32 i;

        k = (1.0f - t) + (*(f32*)(arg1 + 0x0) * t);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        v[0] = *(f32*)(r + 0x60) * k;
        v[1] = *(f32*)(r + 0x64) * k;
        v[2] = *(f32*)(r + 0x68) * k;
        v[3] = *(f32*)(r + 0x6C) * k;
        r = LightFog_GetCurrentParams(gLightFogSettings);
        *(f32*)(r + 0x60) = v[0];
        *(f32*)(r + 0x64) = v[1];
        *(f32*)(r + 0x68) = v[2];
        *(f32*)(r + 0x6C) = v[3];

        k = (1.0f - t) + (*(f32*)(arg1 + 0x4) * t);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        v[0] = *(f32*)(r + 0x70) * k;
        v[1] = *(f32*)(r + 0x74) * k;
        v[2] = *(f32*)(r + 0x78) * k;
        v[3] = *(f32*)(r + 0x7C) * k;
        r = LightFog_GetCurrentParams(gLightFogSettings);
        *(f32*)(r + 0x70) = v[0];
        *(f32*)(r + 0x74) = v[1];
        *(f32*)(r + 0x78) = v[2];
        *(f32*)(r + 0x7C) = v[3];

        k = (1.0f - t) + (*(f32*)(arg1 + 0x8) * t);
        r = LightFog_GetCurrentParams(gLightFogSettings);
        v[0] = *(f32*)(r + 0x80) * k;
        v[1] = *(f32*)(r + 0x84) * k;
        v[2] = *(f32*)(r + 0x88) * k;
        v[3] = *(f32*)(r + 0x8C) * k;
        r = LightFog_GetCurrentParams(gLightFogSettings);
        *(f32*)(r + 0x80) = v[0];
        *(f32*)(r + 0x84) = v[1];
        *(f32*)(r + 0x88) = v[2];
        *(f32*)(r + 0x8C) = v[3];

        pf = *(f32**)(arg1 + 0x14);
        k = (pf != NULL) ? *pf : 0.5f;
        buf = NULL;
        color = 0xFFFFFFu | ((u32)(s32)(255.0f * (*(f32*)(arg1 + 0x18) * (1.0f - k))) << 24);
        ScreenGrid_GetBuffers(1, *(s32*)(arg0 + 0x360C) == 0, NULL, &buf);
        for (i = 0; i < 0x24 * 16; i++) {
            buf[i] = color;
        }
        fn_80156F3C(1);
        *(s32*)(arg0 + 0x360C) = 1;
    }
}

// 0x80163A4C
// Timed state machine: 1 ramps +0x10 up to +0x0, 2 holds, 3 ramps down to 0 (then 4); the
// +0x14 timer wraps at +0xC and rerolls the random seed at +0x18 each wrap.
void FrameFx_FilmDust_Step(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) + *dt;
        if (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
            *(u32*)(slot + 0x18) = RandomU32();
            while (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
                *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) - *(f32*)(slot + 0xC);
            }
        }
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0x10) + *dt * 1.0f;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x10) >= *(f32*)(slot + 0x0)) {
            *(f32*)(slot + 0x10) = *(f32*)(slot + 0x0);
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) + *dt;
        if (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
            *(u32*)(slot + 0x18) = RandomU32();
            while (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
                *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) - *(f32*)(slot + 0xC);
            }
        }
        *dt = 0.0f;
        break;
    case 3:
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0x10) - *dt * 1.0f;
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) + *dt;
        if (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
            *(u32*)(slot + 0x18) = RandomU32();
            while (*(f32*)(slot + 0x14) >= *(f32*)(slot + 0xC)) {
                *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) - *(f32*)(slot + 0xC);
            }
        }
        *dt = 0.0f;
        if (*(f32*)(slot + 0x10) <= 0.0f) {
            *state = 4;
        }
        break;
    default:
        break;
    }
}

// 0x80163C60
// Film dust overlay: builds the 32x32 dust texture on first use, then draws arg1[4] randomly
// placed, randomly tinted textured quads (alpha scaled by arg1[8]) when arg1[0x10] > 0.
void FilmDustEffect(u8* arg0, u8* arg1) {
    u32 st[32];
    u8  tex[0x200];

    if (!(*(f32*)(arg1 + 0x10) > 0.0f)) return;

    if (gFilmDustTextureBuilt == 0) {
        gFilmDustTextureBuilt = 1;
        const u8* src = lbl_80348AF0;
        for (s32 i = 0; i < 0x200; i++) {
            u8 lo = HexNibble(src[0]);
            u8 hi = HexNibble(src[1]);
            src += 2;
            tex[i] = (u8)(lo | ((hi << 4) & 0xFF0));
        }
        Image_Init4bppSwapped(gFilmDustTexture, tex, lbl_80348EF8, 0x20, 0x20, gStrFilmDust);
    }

    Bp(0xFE000FE0);
    Bp(0x41000420);
    if (!(gGXShadowFlags & 2)) {
        gGXShadowFlags |= 2;
        if (gGXShadowFlags & 1) {
            StateTwoStages();
        } else {
            StateOneChannelOneTex();
        }
    }

    LoadFilmTexture(gFilmDustTexture);

    s32 left = *(s32*)(arg1 + 0x4);
    s32 size = (left * 4 * 0x18 + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
    s32 pos = sRendDLCapacity;
    sRendDLCapacity = pos + size;
    u8* base = sRendDLCursor + pos;
    sRendDLBytesLeft -= size;
    u8* v = base;
    LaggedFibonacciRng_Seed(st, *(u32*)(arg1 + 0x18));
    f32 invW = 16.0f / (f32)Viewport_GetWidth();
    f32 invH = 16.0f / (f32)Viewport_GetHeight();

    while (left > 0) {
        s32 chunk = 0x20;
        if (left <= 0x20) chunk = left;
        for (s32 n = chunk; n > 0; n--) {
            u32 r[5];
            for (s32 k = 0; k < 5; k++) {
                u32 i = st[31];
                st[31] = (u32)gLaggedFibonacciNextIndex[i];
                st[gLaggedFibonacciNextIndex[i]] += st[lbl_80376084[i]];
                r[k] = st[st[31]];
            }
            u32 a = r[0], b = r[1], c = r[2], d = r[3], e = r[4];

            f32 x0 = -1.0f + 0.000015259022f * (2.0f * (f32)((a >> 16) ^ (a & 0xFFFF)));
            f32 y0 = -1.0f + 0.000015259022f * (2.0f * (f32)((b >> 16) ^ (b & 0xFFFF)));
            f32 sz = 1.0f + 0.000015259022f * (1.0f * (f32)((c >> 16) ^ (c & 0xFFFF)));
            f32 y1 = y0 - invH * sz;
            f32 x1 = x0 + invW * sz;
            f32 al = 0.5f + 0.000015259022f * (0.5f * (f32)((d >> 16) ^ (d & 0xFFFF)));
            u32 ev = (e >> 16) ^ (e & 0xFFFF);
            u32 sel = (ev >> 8) ^ (ev & 0xFF);
            f32 tv = (f32)((sel >> 2) & 3) * 0.25f;
            f32 tu = (f32)(sel & 3) * 0.25f;
            u32 col = 0xFFFFFF00u | ((u32)(s32)(255.0f * *(f32*)(arg1 + 0x8) * al) & 0xFF);

            *(f32*)(v + 0xC) = x0;
            *(f32*)(v + 0x10) = y1;
            *(f32*)(v + 0x14) = -1.0f;
            *(u32*)(v + 0x8) = col;
            *(f32*)(v + 0x0) = tu;
            *(f32*)(v + 0x4) = tv + 0.25f;
            *(f32*)(v + 0x24) = x1;
            *(f32*)(v + 0x28) = y1;
            *(f32*)(v + 0x2C) = -1.0f;
            *(u32*)(v + 0x20) = col;
            *(f32*)(v + 0x18) = tu + 0.25f;
            *(f32*)(v + 0x1C) = tv + 0.25f;
            *(f32*)(v + 0x3C) = x0;
            *(f32*)(v + 0x40) = y0;
            *(f32*)(v + 0x44) = -1.0f;
            *(u32*)(v + 0x38) = col;
            *(f32*)(v + 0x30) = tu;
            *(f32*)(v + 0x34) = tv;
            *(f32*)(v + 0x54) = x1;
            *(f32*)(v + 0x58) = y0;
            *(f32*)(v + 0x5C) = -1.0f;
            *(u32*)(v + 0x50) = col;
            *(f32*)(v + 0x48) = tu + 0.25f;
            *(f32*)(v + 0x4C) = tv;
            v += 0x60;
        }
        Rend_DrawIndexedQuads(chunk, base);
        left -= chunk;
    }

    Bp(0xFE000FE0);
    Bp(0x410004A0);
    if (gGXShadowFlags & 2) {
        u8 f = gGXShadowFlags;
        gGXShadowFlags = f & ~2;
        if (f & 1) {
            StateTwoStagesOff();
        } else {
            StateOneChannelNoTex();
        }
    }
}

// 0x801646E8
// Fills a 32-row texture with random black/white bytes (0x00 or 0xFF, one per random bit).
void FilmGrain_FillNoise(u8* arg0, u8* arg1) {
    s32 stride = 0;
    u8* tex = arg1 + (*(u32*)(arg1 + 0x24) << 5) + 0x28;
    u8* row = Image_GetLinearLevel(tex, 0, &stride, 6);
    s32 i;
    s32 k;

    for (i = 0; i < 0x20; i++) {
        u32 r = RandomU32();
        for (k = 0; k < 0x20; k++) {
            row[k] = (u8)-(s32)(r & 1);
            r >>= 1;
        }
        row += stride;
    }
    Image_RowsToTilesAndFlush(tex, 0, 1);
}

// 0x80164864
// Fade state machine on +0x18 (target +0x0) with a running time at +0x1C; on finish frees the
// two sub-objects at +0x28/+0x48 when the flag byte at +0x20 is set.
void fn_80164864(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + *dt * 1.0f;
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x18) >= *(f32*)(slot + 0x0)) {
            *(f32*)(slot + 0x18) = *(f32*)(slot + 0x0);
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt;
        *dt = 0.0f;
        break;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - *dt * 1.0f;
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x1C) + *dt;
        *dt = 0.0f;
        if (*(f32*)(slot + 0x18) <= 0.0f) {
            *state = 4;
            if (*(u8*)(slot + 0x20) != 0) {
                Texture_FreeBlocks(slot + 0x28);
                Texture_FreeBlocks(slot + 0x48);
                *(u8*)(slot + 0x20) = 0;
            }
        }
        break;
    default:
        break;
    }
}

// 0x801649B4
// Film grain overlay: builds two 32x32 grain textures on first use, flips between them (and
// regenerates the other through FilmGrain_FillNoise) every arg1[4] seconds, then tiles the screen with
// 32x32-pixel quads of random texture offset tinted by arg1[8..0x14] and alpha arg1[0x18]/arg1[0].
void FilmGrain_Draw(u8* arg0, u8* arg1) {
    if (!(*(f32*)(arg1 + 0x18) > 0.0f)) return;

    if (arg1[0x20] == 0) {
        arg1[0x20] = 1;
        *(s32*)(arg1 + 0x24) = 0;
        Image_InitHeader(arg1 + 0x28, 0x20, 0x20, 0x11, 0, 1, gStrFilmGrain0);
        Image_InitHeader(arg1 + 0x48, 0x20, 0x20, 0x11, 0, 1, gStrFilmGrain1);
    }

    if (*(f32*)(arg1 + 0x1C) >= *(f32*)(arg1 + 0x4)) {
        *(s32*)(arg1 + 0x24) ^= 1;
        FilmGrain_FillNoise(arg0, arg1);
        while (*(f32*)(arg1 + 0x1C) >= *(f32*)(arg1 + 0x4)) {
            *(f32*)(arg1 + 0x1C) -= *(f32*)(arg1 + 0x4);
        }
    }

    Bp(0xFE000FE0);
    Bp(0x41000420);
    if (!(gGXShadowFlags & 2)) {
        gGXShadowFlags |= 2;
        if (gGXShadowFlags & 1) {
            StateTwoStages();
        } else {
            StateOneChannelOneTex();
        }
    }

    LoadFilmTexture(arg1 + 0x28 + (*(s32*)(arg1 + 0x24) << 5));

    s32 r = (s32)(255.0f * *(f32*)(arg1 + 0x8));
    s32 g = (s32)(255.0f * *(f32*)(arg1 + 0xC));
    s32 b = (s32)(255.0f * *(f32*)(arg1 + 0x10));
    s32 a = (s32)(*(f32*)(arg1 + 0x18) * (255.0f * *(f32*)(arg1 + 0x14)) / *(f32*)(arg1 + 0x0));
    s32 cols = (Viewport_GetWidth() + 0x1F) / 32;
    s32 rows = (Viewport_GetHeight() + 0x1F) / 32;
    u32 col = ((u32)(a & 0xFF)) | (((u32)b & 0xFF) << 8) | (((u32)g & 0xFF) << 16) | ((u32)r << 24);
    s32 size = (cols * 4 * 0x18 + 0x1F) & ~0x1F;

    for (s32 row = 0; row < rows; row++) {
        if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
        s32 pos = sRendDLCapacity;
        sRendDLCapacity = pos + size;
        u8* base = sRendDLCursor + pos;
        sRendDLBytesLeft -= size;
        u8* v = base;
        f32 yTop = 1.0f - 2.0f * ((32.0f * (f32)row) / (f32)Viewport_GetHeight());
        f32 yBot = 1.0f - 2.0f * ((32.0f * (f32)(row + 1)) / (f32)Viewport_GetHeight());
        for (s32 i = 0; i < cols; i++) {
            f32 xl = 2.0f * ((32.0f * (f32)i) / (f32)Viewport_GetWidth()) - 1.0f;
            f32 xr = 2.0f * ((32.0f * (f32)(i + 1)) / (f32)Viewport_GetWidth()) - 1.0f;
            f32 u = 2.3283064e-10f * (f32)RandomU32();
            f32 w = 2.3283064e-10f * (f32)RandomU32();
            *(f32*)(v + 0xC) = xl;
            *(f32*)(v + 0x10) = yBot;
            *(f32*)(v + 0x14) = -1.0f;
            *(u32*)(v + 0x8) = col;
            *(f32*)(v + 0x0) = u;
            *(f32*)(v + 0x4) = 1.0f + w;
            *(f32*)(v + 0x24) = xr;
            *(f32*)(v + 0x28) = yBot;
            *(f32*)(v + 0x2C) = -1.0f;
            *(u32*)(v + 0x20) = col;
            *(f32*)(v + 0x18) = 1.0f + u;
            *(f32*)(v + 0x1C) = 1.0f + w;
            *(f32*)(v + 0x3C) = xl;
            *(f32*)(v + 0x40) = yTop;
            *(f32*)(v + 0x44) = -1.0f;
            *(u32*)(v + 0x38) = col;
            *(f32*)(v + 0x30) = u;
            *(f32*)(v + 0x34) = w;
            *(f32*)(v + 0x54) = xr;
            *(f32*)(v + 0x58) = yTop;
            *(f32*)(v + 0x5C) = -1.0f;
            *(u32*)(v + 0x50) = col;
            *(f32*)(v + 0x48) = 1.0f + u;
            *(f32*)(v + 0x4C) = w;
            v += 0x60;
        }
        Rend_DrawIndexedQuads(cols, base);
    }

    Bp(0xFE000FE0);
    Bp(0x410004A0);
    if (gGXShadowFlags & 2) {
        u8 f = gGXShadowFlags;
        gGXShadowFlags = f & ~2;
        if (f & 1) {
            StateTwoStagesOff();
        } else {
            StateOneChannelNoTex();
        }
    }
}
}

// 0x80174A60
// Address of entry a4 (12 bytes each) of the table at a3, starting at +0x120.
extern "C" u32 fn_80174A60(s32 a3, s32 a4) {
    u8* base = (u8*)(uintptr_t)(u32)a3;
    return (u32)(base + (u32)a4 * 0xC + 0x120);
}

// 0x80174A70
extern "C" void fn_80174A70(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0x4) = f1;
    *(f32*)(a3 + 0x8) = f2;
    *(f32*)(a3 + 0xC) = f3;
}

extern "C" {
// 0x801758B0
// Packs a float colour (r, g, b, a in 0..1 at arg0[0..3]) into 0xRRGGBBAA, each channel scaled
// by lbl_805FF6F0 (255), truncated and clamped to a byte.
s32 Color_PackFloatsRGBA(f32* arg0) {
    f32 scale = lbl_805FF6F0;
    u32 r = (u32)ClampColorByte((s32)(scale * arg0[0]));
    u32 g = (u32)ClampColorByte((s32)(scale * arg0[1]));
    u32 b = (u32)ClampColorByte((s32)(scale * arg0[2]));
    u32 a = (u32)ClampColorByte((s32)(scale * arg0[3]));
    return (s32)((r << 24) | (g << 16) | (b << 8) | a);
}

// 0x80185F1C
// Builds a 3x4 transform from the flags in gMatrixBuildFlags (bit 0: camera-facing basis from the
// renderer matrix, bit 1: +1 in z, bit 2: scale (3,3,4) and offset -3.14 in z), then writes it,
// concatenated with each of `n` source 3x3 bases (rows normalised), to `out` (stride `stride`
// floats).
void Sg_BuildFlaggedTransforms(f32* out, u8* src, s32 n, s32 stride) {
    f32 m[12];   // m[0..8]: basis (row-major), m[9..11]: translation
    s32 flags = gMatrixBuildFlags;
    if (flags & 1) {
        const f32* c = (const f32*)gRendMatrices;
        const f32* u = gViewMatrix;
        f32 px = u[9] + ((u[6] * c[2]) + ((u[0] * c[0]) + (u[3] * c[1])));
        f32 py = u[10] + ((u[7] * c[2]) + ((u[1] * c[0]) + (u[4] * c[1])));
        f32 pz = (f32)-(u[11] + ((u[8] * c[2]) + ((u[2] * c[0]) + (u[5] * c[1]))));
        f32 a[3];   // forward axis
        f32 b[3];   // side axis
        f32 d[3];   // up axis
        Norm3(px, py, pz, a);
        m[6] = a[0];
        m[7] = a[1];
        m[8] = a[2];
        Norm3((1.0f * a[2]) - (0.0f * a[1]), (0.0f * a[0]) - (0.0f * a[2]),
              (0.0f * a[1]) - (1.0f * a[0]), b);
        Norm3((a[1] * b[2]) - (a[2] * b[1]), (a[2] * b[0]) - (a[0] * b[2]),
              (a[0] * b[1]) - (a[1] * b[0]), d);
        m[3] = d[0];
        m[4] = d[1];
        m[5] = d[2];
        m[0] = (d[1] * a[2]) - (d[2] * a[1]);
        m[1] = (d[2] * a[0]) - (d[0] * a[2]);
        m[2] = (d[0] * a[1]) - (d[1] * a[0]);
        m[9] = 0.0f;
        m[10] = 0.0f;
        m[11] = 0.0f;
    } else {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
        m[9] = 0.0f;
        m[10] = 0.0f;
        m[11] = 0.0f;
    }
    if (flags & 2) {
        m[9] += 0.0f;
        m[10] += 0.0f;
        m[11] += 1.0f;
    }
    if (flags & 4) {
        m[0] *= 3.0f; m[1] *= 3.0f; m[2] *= 4.0f;
        m[3] *= 3.0f; m[4] *= 3.0f; m[5] *= 4.0f;
        m[6] *= 3.0f; m[7] *= 3.0f; m[8] *= 4.0f;
        m[9] = (m[9] * 3.0f) + 0.0f;
        m[10] = (m[10] * 3.0f) + 0.0f;
        m[11] = (m[11] * 4.0f) + -3.14f;
    }
    f32 tx = m[9] + ((m[6] * 0.0f) + ((m[0] * 0.0f) + (m[3] * 0.0f)));
    f32 ty = m[10] + ((m[7] * 0.0f) + ((m[1] * 0.0f) + (m[4] * 0.0f)));
    f32 tz = m[11] + ((m[8] * 0.0f) + ((m[2] * 0.0f) + (m[5] * 0.0f)));
    for (s32 i = 0; i < n; i++) {
        const f32* s = (const f32*)src;
        // Columns of the source basis, normalised.
        f32 inv0 = 1.0f / sqrtf((s[8] * s[8]) + ((s[0] * s[0]) + (s[4] * s[4])));
        f32 inv1 = 1.0f / sqrtf((s[9] * s[9]) + ((s[1] * s[1]) + (s[5] * s[5])));
        f32 inv2 = 1.0f / sqrtf((s[10] * s[10]) + ((s[2] * s[2]) + (s[6] * s[6])));
        f32 n0x = s[0] * inv0, n0y = s[4] * inv0, n0z = s[8] * inv0;
        f32 n1x = s[1] * inv1, n1y = s[5] * inv1, n1z = s[9] * inv1;
        f32 n2x = s[2] * inv2, n2y = s[6] * inv2, n2z = s[10] * inv2;
        out[0] = (m[6] * n0z) + ((m[0] * n0x) + (m[3] * n0y));
        out[1] = (m[6] * n1z) + ((m[0] * n1x) + (m[3] * n1y));
        out[2] = (m[6] * n2z) + ((m[0] * n2x) + (m[3] * n2y));
        out[3] = tx;
        out[4] = (m[7] * n0z) + ((m[1] * n0x) + (m[4] * n0y));
        out[5] = (m[7] * n1z) + ((m[1] * n1x) + (m[4] * n1y));
        out[6] = (m[7] * n2z) + ((m[1] * n2x) + (m[4] * n2y));
        out[7] = ty;
        out[8] = (m[8] * n0z) + ((m[2] * n0x) + (m[5] * n0y));
        out[9] = (m[8] * n1z) + ((m[2] * n1x) + (m[5] * n1y));
        out[10] = (m[8] * n2z) + ((m[2] * n2x) + (m[5] * n2y));
        out[11] = tz;
        src += stride * 4;
        out += stride;
    }
}

// 0x801868D4
// Builds a 3x4 basis into arg0 from gMatrixBuildFlags: bit 0 = camera-facing basis from the 3x4
// matrix and the camera vector (else identity), bit 1 = +1 in z, bit 2 = scale (3,3,4) with a
// -3.14 z offset.
void Sg_BuildFlaggedBasis(u8* arg0) {
    f32* m = gViewMatrix;
    f32* o = (f32*)arg0;
    if (gMatrixBuildFlags & 1) {
        f32 c0 = *(f32*)(gRendMatrices + 0x0);
        f32 c1 = *(f32*)(gRendMatrices + 0x4);
        f32 c2 = *(f32*)(gRendMatrices + 0x8);
        f32 x = m[9] + (m[6] * c2 + (m[0] * c0 + m[3] * c1));
        f32 y = m[10] + (m[7] * c2 + (m[1] * c0 + m[4] * c1));
        f32 z = -(m[11] + (m[8] * c2 + (m[2] * c0 + m[5] * c1)));
        f32 nx, ny, nz;
        f32 len2 = z * z + (x * x + y * y);
        if (len2 == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));   // original: frsqrte with two Newton steps
            nx = x * r;
            ny = y * r;
            nz = z * r;
        }
        o[6] = nx;
        o[7] = ny;
        o[8] = nz;
        // w = n x up (up = +Z), normalised
        f32 ax = 0.0f * nx - 0.0f * nz;
        f32 ay = 1.0f * nz - 0.0f * ny;
        f32 az = 0.0f * ny - 1.0f * nx;
        f32 wx, wy, wz;
        len2 = az * az + (ay * ay + ax * ax);
        if (len2 == 0.0f) {
            wx = 0.0f;
            wy = 0.0f;
            wz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));
            wx = ay * r;
            wy = ax * r;
            wz = az * r;
        }
        o[0] = wx;
        o[1] = wy;
        o[2] = wz;
        // u = n x w, normalised
        f32 bx = ny * wz - nz * wy;
        f32 by = nz * wx - nx * wz;
        f32 bz = nx * wy - ny * wx;
        f32 ux, uy, uz;
        len2 = bz * bz + (bx * bx + by * by);
        if (len2 == 0.0f) {
            ux = 0.0f;
            uy = 0.0f;
            uz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));
            ux = bx * r;
            uy = by * r;
            uz = bz * r;
        }
        o[3] = ux;
        o[4] = uy;
        o[5] = uz;
        // first row = u x n
        o[0] = uy * nz - uz * ny;
        o[1] = uz * nx - ux * nz;
        o[2] = ux * ny - uy * nx;
        o[9] = 0.0f;
        o[10] = 0.0f;
        o[11] = 0.0f;
    } else {
        o[0] = 1.0f;
        o[1] = 0.0f;
        o[2] = 0.0f;
        o[3] = 0.0f;
        o[4] = 1.0f;
        o[5] = 0.0f;
        o[6] = 0.0f;
        o[7] = 0.0f;
        o[8] = 1.0f;
        o[9] = 0.0f;
        o[10] = 0.0f;
        o[11] = 0.0f;
    }
    if (gMatrixBuildFlags & 2) {
        o[9] = o[9] + 0.0f;
        o[10] = o[10] + 0.0f;
        o[11] = o[11] + 1.0f;
    }
    if (gMatrixBuildFlags & 4) {
        f32 tx = o[9] * 3.0f;
        f32 ty = o[10] * 3.0f;
        f32 tz = o[11] * 4.0f;
        o[9] = tx;
        o[10] = ty;
        o[11] = tz;
        o[0] = o[0] * 3.0f;
        o[1] = o[1] * 3.0f;
        o[2] = o[2] * 4.0f;
        o[3] = o[3] * 3.0f;
        o[4] = o[4] * 3.0f;
        o[5] = o[5] * 4.0f;
        o[6] = o[6] * 3.0f;
        o[7] = o[7] * 3.0f;
        o[8] = o[8] * 4.0f;
        o[9] = tx + 0.0f;
        o[10] = ty + 0.0f;
        o[11] = tz + -3.14f;
    }
}

// 0x80186E1C
// Builds `count` 3x4 transforms into out (first 9 floats: scaled axes, then 12 floats of the
// product with a fixed matrix) from 3x3 float inputs, stepping both arrays by stride floats.
void Sg_BuildScaledTransforms(f32* arg0, u8* arg1, s32 arg2, s32 arg3) {
    u8 fixedM[0x30];   // spE8
    u8 m[0x30];        // spB8 (+0xC / +0x18 / +0x24 hold the other columns)
    u8 prod[0x30];     // sp88
    Vec3 scaled0, scaled1, scaled2;  // sp78 / sp6C / sp60
    Vec3 t0, t1, t2;   // sp54 / sp48 / sp3C
    Vec3 n0, n1, n2;   // sp30 / sp24 / sp18
    Vec3 zero;         // spC
    f32 scale;         // sp8
    Vec3* c0 = (Vec3*)(m + 0x0);
    Vec3* c1 = (Vec3*)(m + 0xC);
    Vec3* c2 = (Vec3*)(m + 0x18);
    Vec3* c3 = (Vec3*)(m + 0x24);
    u8* in = arg1;
    f32* out = arg0;
    s32 n = arg2;

    fn_800526D0(fixedM);
    Sg_BuildFlaggedBasis(fixedM);
    ScalarSet(&scale, lbl_805F9208);
    fn_800526D0(m);
    s32 stride = arg3 * 4;
    while (n-- > 0) {
        fn_800359F4((u8*)&t0, *(f32*)(in + 0x0), *(f32*)(in + 0x10), *(f32*)(in + 0x20));
        Vec3Copy(c0, &t0);
        fn_800359F4((u8*)&t1, *(f32*)(in + 0x4), *(f32*)(in + 0x14), *(f32*)(in + 0x24));
        Vec3Copy(c1, &t1);
        fn_800359F4((u8*)&t2, *(f32*)(in + 0x8), *(f32*)(in + 0x18), *(f32*)(in + 0x28));
        Vec3Copy(c2, &t2);
        Vec3NormalizeInto(&n0, c0);
        Vec3Copy(c0, &n0);
        Vec3NormalizeInto(&n1, c1);
        Vec3Copy(c1, &n1);
        Vec3NormalizeInto(&n2, c2);
        Vec3Copy(c2, &n2);
        Vec3MulScalar(&scaled0, c0, &scale);
        Vec3MulScalar(&scaled1, c1, &scale);
        Vec3MulScalar(&scaled2, c2, &scale);
        out[0x30 / 4] = Vec3GetX(&scaled0);
        out[0x34 / 4] = Vec3GetX(&scaled1);
        out[0x38 / 4] = Vec3GetX(&scaled2);
        out[0x3C / 4] = Vec3GetY(&scaled0);
        out[0x40 / 4] = Vec3GetY(&scaled1);
        out[0x44 / 4] = Vec3GetY(&scaled2);
        out[0x48 / 4] = Vec3GetZ(&scaled0);
        out[0x4C / 4] = Vec3GetZ(&scaled1);
        out[0x50 / 4] = Vec3GetZ(&scaled2);
        Vec3SetZero(&zero);
        Vec3Copy(c3, &zero);
        fn_800554DC(prod, m, fixedM);
        Mtx34Copy(m, prod);
        out[0x00 / 4] = Vec3GetX(c0);
        out[0x04 / 4] = Vec3GetX(c1);
        out[0x08 / 4] = Vec3GetX(c2);
        out[0x0C / 4] = Vec3GetX(c3);
        out[0x10 / 4] = Vec3GetY(c0);
        out[0x14 / 4] = Vec3GetY(c1);
        out[0x18 / 4] = Vec3GetY(c2);
        out[0x1C / 4] = Vec3GetY(c3);
        out[0x20 / 4] = Vec3GetZ(c0);
        out[0x24 / 4] = Vec3GetZ(c1);
        out[0x28 / 4] = Vec3GetZ(c2);
        out[0x2C / 4] = Vec3GetZ(c3);
        in += stride;
        out += arg3;
    }
}

// 0x801870AC
// Skins `n` vertices into the open display list: each vertex is a weighted sum of 12-float
// matrices from `mats` (table: s32 count, then {s32 byteOffset, f32 weight} pairs), then the
// matrix-specific post-pass chosen by `flags` (0x20, 0x40, 0x60) and the "load matrix memory"
// command are issued.
void Sg_SkinVertices(s32 n, u8* table, u8* mats, s32 flags) {
    s32 stride = 0xC;
    if (flags & 0x20) {
        stride = 0x15;
    }
    if (flags & 0x40) {
        stride += 0xC;
    }
    s32 size = ((n * (stride * 4)) + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) {
        Rend_ReserveDLBytes(size);
    }
    s32 off = sRendDLCapacity;
    sRendDLCapacity = off + size;
    u8* buf = sRendDLCursor + off;
    sRendDLBytesLeft -= size;
    f32* dst = (f32*)buf;
    for (s32 i = 0; i < n; i++) {
        f32 w = *(f32*)(table + 0x8);
        const f32* m = (const f32*)(mats + *(s32*)(table + 0x4));
        for (s32 k = 0; k < 12; k++) {
            dst[k] = w * m[k];
        }
        s32 count = *(s32*)table;
        table += 0xC;
        for (s32 j = 1; j < count; j++) {
            f32 w2 = *(f32*)(table + 0x4);
            const f32* m2 = (const f32*)(mats + *(s32*)table);
            table += 8;
            for (s32 k = 0; k < 12; k++) {
                dst[k] = dst[k] + (w2 * m2[k]);
            }
        }
        dst += stride;
    }
    if (flags == 0x20) {
        fn_80185C98((f32*)(buf + 0x30), buf, n, stride);
    } else if (flags == 0x40) {
        Sg_BuildFlaggedTransforms((f32*)(buf + 0x30), buf, n, stride);
    } else if (flags == 0x60) {
        Sg_BuildScaledTransforms((f32*)(buf + 0x30), buf, n, stride);
    }
    GXWGFifo._u8 = 8;
    GXWGFifo._u8 = 0xAC;
    GXWGFifo._u32 = (u32)(uintptr_t)buf & 0x3FFFFFFF;   // lint:ok
    GXWGFifo._u8 = 8;
    GXWGFifo._u8 = 0xBC;
    GXWGFifo._u32 = 4;
    *(s32*)(gSgDrawStats + 0x30) += n;
}

// 0x80187798
// Lays out len characters of text at (x, y) with the font table: queues a quad per glyph and
// advances by the glyph advance plus the pair kerning (looked up in the table at +8 of the block).
void Font_QueueTextQuads(u8* table, const char* text, s32 len, s32 x, s32 y, s32 tag) {
    const u8* s = (const u8*)text;
    for (;;) {
        // Find the first glyph.
        u8* g;
        do {
            if (--len < 0) return;
            g = FontFindGlyph(table, *s++);
        } while (g == NULL);
        FontQueueGlyph(table, g, x, y, tag);
        x += (s8)g[0x8];
        // Following glyphs: apply kerning against the previous glyph.
        for (;;) {
            if (--len < 0) return;
            u8 ch = *s++;
            u8* g2 = FontFindGlyph(table, ch);
            if (g2 == NULL) continue;
            s32 kern = 0;
            if ((g[0xF] & 2) != 0 && (g2[0xF] & 1) != 0) {
                u8* blk = *(u8**)(table + 0x10);
                u16 prev = *(u16*)(g + 0x0);
                u16 cur = *(u16*)(g2 + 0x0);
                u8* k = blk + 0x8C + blk[3] * 4 + *(u16*)(blk + 0x8) * 0x10 + *(u16*)(g + 0x6) * 6;
                for (;;) {
                    if (*(u16*)k != prev) break;
                    u16 v = *(u16*)(k + 0x2);
                    if (v > cur) break;
                    if (v == cur) {
                        kern = *(s16*)(k + 0x4);
                        break;
                    }
                    k += 6;
                }
            }
            g = g2;
            x += kern;
            FontQueueGlyph(table, g, x, y, tag);
            x += (s8)g[0x8];
        }
    }
}
}

// 0x801AB3CC
// Stores a5 at +0xC and a4 at +0x10; returns 0.
extern "C" s32 fn_801AB3CC(u8* a3, u8* a4, s32 a5) {
    *(s32*)(a3 + 0xC) = a5;
    *(u8**)(a3 + 0x10) = a4;
    return 0;
}

extern "C" {
// 0x801AB3DC
// Finds the track entry whose time reaches pos (forward from the start, or backward from the
// end when rev != 0) and stores its index at +0x8 (-2 if none).
void fn_801AB3DC(u8* obj, f32 pos, s32 loop, s32 rev) {
    (void)loop;
    s32 count = fn_8019555C(*(u8**)(obj + 0x4));
    *(s32*)(obj + 0x8) = -2;
    if (rev == 0) {
        for (s32 i = 0; i < fn_8019555C(*(u8**)(obj + 0x4)); i++) {
            u8* entry = StridedArray_GetAt(*(u8**)(obj + 0x4), i);
            if (entry != NULL && UIAnimKey_GetTime(entry) >= pos) {
                *(s32*)(obj + 0x8) = i;
                break;
            }
        }
    } else {
        for (s32 i = count - 1; i >= 0; i--) {
            u8* entry = StridedArray_GetAt(*(u8**)(obj + 0x4), i);
            if (entry != NULL && UIAnimKey_GetTime(entry) <= pos) {
                *(s32*)(obj + 0x8) = i;
                break;
            }
        }
    }
}

// 0x801AB748
// Stores a float at +0x24, clears two counters on each of five child records, and sets +8 of the one at +0x18 to -1.
s32 fn_801AB748(u8* p, f32 v) {
    *(f32*)(p + 0x24) = v;
    u8* c = *(u8**)(p + 0x4);
    if (c != NULL) {
        *(s32*)(c + 0xc) = 0;
        *(s32*)(c + 0x10) = 0;
    }
    c = *(u8**)(p + 0x8);
    if (c != NULL) {
        *(s32*)(c + 0xc) = 0;
        *(s32*)(c + 0x10) = 0;
    }
    c = *(u8**)(p + 0xc);
    u8* q = p + 8;
    if (c != NULL) {
        *(s32*)(c + 0xc) = 0;
        *(s32*)(c + 0x10) = 0;
    }
    c = *(u8**)(q + 0x8);
    if (c != NULL) {
        *(s32*)(c + 0xc) = 0;
        *(s32*)(c + 0x10) = 0;
    }
    c = *(u8**)(q + 0xc);
    if (c != NULL) {
        *(s32*)(c + 0xc) = 0;
        *(s32*)(c + 0x10) = 0;
    }
    c = *(u8**)(p + 0x18);
    if (c != NULL) {
        *(s32*)(c + 0x8) = -1;
    }
    return 0;
}
}

// 0x801AB7D4
// Clears bit 0x2 of the flags at +0x1C; returns 0.
extern "C" s32 fn_801AB7D4(u8* a3) {
    *(u32*)(a3 + 0x1C) &= ~0x2u;
    return 0;
}

// 0x801AB7E8
extern "C" s32 fn_801AB7E8(u8* a3) {
    return *(s32*)(a3 + 0x1C);
}

// 0x801AB7F0
// Returns the float at +0x20.
extern "C" f32 fn_801AB7F0(u8* a3) {
    return *(f32*)(a3 + 0x20);
}

extern "C" {
// 0x801B3C20
// Menu input: arg0 = menu (+0x60 list owner, +0x64 selected item, +0x68 s16 visible rows,
// +0x6A s16 scroll top, +0x6C s16 selected index), arg1 = result slot (+0 u8 set, +4 value ptr,
// +8 list). Buttons: 1 = up, 2 = down (repeated by modifiers), 8/4 = item vfuncs at +0xC8/+0xC4,
// 0x40 = select (item +0xCC callback, +0xD0 value). Item callbacks take the item. Finally every
// item's +0xC0 callback is run (first to last) and the four alloc/free counters are cleared.
void ListMenu_HandleInput(u8* arg0, u8* arg1) {
    typedef void (*ItemFn)(u8*);
    u32 pressed = PadGetButtons(lbl_805FAEB8);
    u32 held = PadGetHeld(lbl_805FAEB8);

    if ((pressed & 1) || ((held & 1) && (held & 0x100))) {
        s16 n = MenuStepCount(held);
        for (s16 i = 0; i < n; i++) {
            u8* prev = MenuPrev(*(u8**)(arg0 + 0x64));
            *(s16*)(arg0 + 0x6C) = (s16)(*(s16*)(arg0 + 0x6C) - 1);
            if (prev == NULL) {
                // wrap to the last item and recount the index
                prev = MenuTail(arg0);
                *(s16*)(arg0 + 0x6C) = -1;
                u8* t = prev;
                while (t != NULL) {
                    t = MenuPrev(t);
                    *(s16*)(arg0 + 0x6C) = (s16)(*(s16*)(arg0 + 0x6C) + 1);
                }
                s16 top = (s16)((*(s16*)(arg0 + 0x6C) - *(s16*)(arg0 + 0x68)) + 2);
                *(s16*)(arg0 + 0x6A) = top;
                if (top < 0) {
                    *(s16*)(arg0 + 0x6A) = 0;
                }
            }
            if (prev != NULL) {
                s16 lim = (s16)(*(s16*)(arg0 + 0x6A) - 1);
                *(u8**)(arg0 + 0x64) = prev;
                if (*(s16*)(arg0 + 0x6C) < lim) {
                    *(s16*)(arg0 + 0x6A) = lim;
                }
            }
        }
    }
    if ((pressed & 2) || ((held & 2) && (held & 0x100))) {
        s16 n = MenuStepCount(held);
        for (s16 i = 0; i < n; i++) {
            u8* next = MenuNext(*(u8**)(arg0 + 0x64));
            s16 idx = (s16)(*(s16*)(arg0 + 0x6C) + 1);
            *(s16*)(arg0 + 0x6C) = idx;
            if (next == NULL) {
                // wrap to the first item
                *(s16*)(arg0 + 0x6C) = 0;
                *(s16*)(arg0 + 0x6A) = 0;
                u8* last = MenuTail(arg0);
                u8* t = last;
                while (t != NULL) {
                    t = MenuPrev(t);
                    if (t != NULL) last = t;
                }
                *(u8**)(arg0 + 0x64) = last;
            } else {
                s16 top = *(s16*)(arg0 + 0x6A);
                s32 lim = top + *(s16*)(arg0 + 0x68) - 1;
                *(u8**)(arg0 + 0x64) = next;
                if (idx >= lim) {
                    *(s16*)(arg0 + 0x6A) = (s16)(top + 1);
                }
            }
        }
    }
    if ((pressed & 8) || ((held & 8) && (held & 0x100))) {
        u8* item = *(u8**)(arg0 + 0x64);
        ItemFn fn = *(ItemFn*)(item + 0xC8);
        if (fn != NULL) fn(item);
    }
    if ((pressed & 4) || ((held & 4) && (held & 0x100))) {
        u8* item = *(u8**)(arg0 + 0x64);
        ItemFn fn = *(ItemFn*)(item + 0xC4);
        if (fn != NULL) fn(item);
    }
    if (pressed & 0x40) {
        u8* item = *(u8**)(arg0 + 0x64);
        ItemFn fn = *(ItemFn*)(item + 0xCC);
        if (fn != NULL) fn(item);
        u32 value = *(u32*)(*(u8**)(arg0 + 0x64) + 0xD0);
        if (value != 0) {
            u32* slot = (u32*)NodePool_AllocItem(*(void**)(arg1 + 8));
            if (slot != NULL) {
                *slot = value;
                *(u8**)(arg1 + 4) = (u8*)slot;
                *(u8*)(arg1 + 0) = 1;
            }
        }
    }
    u8* it = MenuTail(arg0);
    u8* first = it;
    while (it != NULL) {
        first = it;
        it = MenuPrev(it);
    }
    while (first != NULL) {
        ItemFn upd = *(ItemFn*)(first + 0xC0);
        if (upd != NULL) upd(first);
        first = MenuNext(first);
    }
    gAllocCallsLo = 0;
    gAllocCallsHi = 0;
    gFreeCallsLo = 0;
    gFreeCallsHi = 0;
}

// 0x801BDB6C
// Per-frame update of a trail/ribbon object. obj+0x0 = definition, obj+0x34 = length of the
// polyline, obj+0x38 = point count, obj+0x48 = vertex array (0x30 per point), obj+0x4C = points
// (Vec3, 0xC apart), obj+0x4 + 4*i = attached child trails (copied from point obj+0x1C+4*i).
// Skipped entirely when the definition's flag byte (+0x64 -> +2) is set.
void Trail_Update(u8* obj, f32 dt) {
    u8* def = *(u8**)obj;
    if (*(u8*)(*(u8**)(def + 0x64) + 2) != 0) return;

    // Length of the polyline = distance between first and last point.
    s32 n = *(s32*)(obj + 0x38);
    u8* lastPt = obj + (n - 1) * 0xC;
    f32 dx = *(f32*)(obj + 0x4C) - *(f32*)(lastPt + 0x4C);
    f32 dy = *(f32*)(obj + 0x50) - *(f32*)(lastPt + 0x50);
    f32 dz = *(f32*)(obj + 0x54) - *(f32*)(lastPt + 0x54);
    f32 lenSq = dz * dz + (dx * dx + dy * dy);
    f32 len = 0.0f;
    if (!(lenSq <= 0.0f)) len = sqrtf(lenSq);
    *(f32*)(obj + 0x34) = len;

    Lightning_DisplacePath(obj, 0, n - 1, *(f32*)(def + 0x48));
    if (fabsf(*(f32*)(*(u8**)obj + 0x5C)) > 0.01f) Trail_SmoothPoints(obj, *(f32*)(*(u8**)obj + 0x5C));   // f1 is the signed value; only the test uses fabs

    // Camera right/up axes, normalised.
    u8* cam = fn_801D6D78();
    NormalizeOrZero(*(f32*)(cam + 0x0), *(f32*)(cam + 0x4), *(f32*)(cam + 0x8), (f32*)(obj + 0x1D8));
    NormalizeOrZero(*(f32*)(cam + 0xC), *(f32*)(cam + 0x10), *(f32*)(cam + 0x14), (f32*)(obj + 0x1E4));

    const u32 kColorA = 0xFFFFFF00u;   // bytes FF FF FF 00 (lbl_805FFC0C)
    const u32 kColorB = 0xFFFFFFFFu;   // bytes FF FF FF FF (lbl_805FFC10)

    def = *(u8**)obj;
    f32 fade = *(f32*)(obj + 0x1F8);
    u32 sh = (u32)*(s32*)(def + 0x30) & 0x3F;   // slw: shift count is 6 bits
    s32 total = (sh < 32) ? (s32)(1u << sh) : 0;           // number of vertex slots
    s32 period = *(s32*)(def + 0x3C) + *(s32*)(def + 0x40);
    if (fade != -1.0f) {
        f32 v = fade + dt * *(f32*)(def + 0x44);
        *(f32*)(obj + 0x1F8) = v;
        if (v > (f32)total) *(f32*)(obj + 0x1F8) = -1.0f;
    }

    if (period > 4) {
        f32 pos = *(f32*)(obj + 0x1F4) + dt * *(f32*)(*(u8**)obj + 0x44);
        *(f32*)(obj + 0x1F4) = pos;
        if (pos >= (f32)period) *(f32*)(obj + 0x1F4) = 0.0f;

        def = *(u8**)obj;
        typedef void (*TrailCb)(u8*);
        TrailCb cb = *(TrailCb*)(def + 0x6C);
        s32 i = (s32)*(f32*)(obj + 0x1F4) - period;
        s32 segEnd = i + *(s32*)(def + 0x40);
        if (cb != NULL && *(u8*)(obj + 0x45) == 0 && segEnd >= total) {
            cb(obj);
            *(u8*)(obj + 0x45) = 1;
        }
        if (i <= 0 && (segEnd + i) >= total && *(void**)(*(u8**)obj + 0x6C) != NULL) {
            *(u8*)(obj + 0x44) = 1;
        }

        s32 flag = 0;
        s32 off = i * 0x30;
        if (i < total) {
            do {
                if (i == segEnd) {
                    flag = (flag == 0);
                    s32 step = (flag != 0) ? *(s32*)(*(u8**)obj + 0x3C) : *(s32*)(*(u8**)obj + 0x40);
                    segEnd += step;
                }
                if (i >= 0) {
                    f32 f = *(f32*)(obj + 0x1F8);
                    s32 sel = flag;
                    if (f != -1.0f && f < (f32)i) sel = 0;
                    u8* node = *(u8**)(obj + 0x48) + off;
                    f32 tpos = (f32)((f64)i / (f64)(u32)(*(s32*)(obj + 0x38) - 1));
                    u32 color = (sel != 0) ? kColorB : kColorA;
                    *(u32*)(node + 0x8) = color;
                    *(u32*)(node + 0x20) = color;
                    *(f32*)(node + 0x0) = tpos;
                    *(f32*)(node + 0x4) = 0.0f;
                    *(f32*)(node + 0x18) = tpos;
                    *(f32*)(node + 0x1C) = 1.0f;
                }
                off += 0x30;
                i++;
            } while (i < total);
        }
    }

    // Attached child trails: pin each child's first point to our point, and blend the last
    // point of the child toward (our point + quarter of the last segment).
    def = *(u8**)obj;
    f32 blend = *(f32*)(def + 0x50);
    u8* slot = obj;
    for (u32 k = 0; k < *(u32*)(*(u8**)obj + 0x34); k++, slot += 4) {
        u8* child = *(u8**)(slot + 0x4);
        if (child == NULL) continue;

        s32 idx = *(s32*)(slot + 0x1C);
        u8* pt = obj + idx * 0xC;
        *(f32*)(child + 0x4C) = *(f32*)(pt + 0x4C);
        *(f32*)(child + 0x50) = *(f32*)(pt + 0x50);
        *(f32*)(child + 0x54) = *(f32*)(pt + 0x54);

        idx = *(s32*)(slot + 0x1C);
        u8* prev = obj + (idx - 1) * 0xC;
        u8* cur = obj + idx * 0xC;
        f32 ex = *(f32*)(cur + 0x4C) - *(f32*)(prev + 0x4C);
        f32 ey = *(f32*)(cur + 0x50) - *(f32*)(prev + 0x50);
        f32 ez = *(f32*)(cur + 0x54) - *(f32*)(prev + 0x54);
        f32 dir[3];
        NormalizeOrZero(ex, ey, ez, dir);

        f32 inv = 1.0f - blend;
        u8* c2 = *(u8**)(slot + 0x4);
        f32 q = 0.25f * *(f32*)(obj + 0x34);
        f32 ox = dir[0] * q;
        f32 oy = dir[1] * q;
        f32 oz = dir[2] * q;
        f32 tx = ox + *(f32*)(cur + 0x4C);
        u8* tail = c2 + (*(s32*)(c2 + 0x38) - 1) * 0xC;
        f32 ty = oy + *(f32*)(cur + 0x50);
        f32 tz = oz + *(f32*)(cur + 0x54);
        f32 ax = *(f32*)(tail + 0x4C) * blend;
        f32 ay = *(f32*)(tail + 0x50) * blend;
        f32 az = *(f32*)(tail + 0x54) * blend;
        *(f32*)(tail + 0x4C) = tx * inv + ax;
        *(f32*)(tail + 0x50) = ty * inv + ay;
        *(f32*)(tail + 0x54) = tz * inv + az;
    }
}

// 0x801BE3A4
// For each of the object's entries (0x70 bytes, count at +0xC, array at +0x10), walks the
// intrusive list at entry+0x68 -> +0x14 (nodes are stored 8 bytes past their link word)
// and calls Trail_Draw on every node.
void TrailSystem_DrawAll(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0xC);
    u8* ent = *(u8**)(arg0 + 0x10);
    for (s32 i = 0; i < count; i++, ent += 0x70) {
        u8* head = *(u8**)(*(u8**)(ent + 0x68) + 0x14);
        u8* node = head != NULL ? head + 0x8 : NULL;
        while (node != NULL) {
            u8* raw = *(u8**)(node - 0x4);
            u8* next = raw != NULL ? raw + 0x8 : NULL;
            Trail_Draw(node);
            node = next;
        }
    }
}

// 0x801BE44C
// Per-frame update of the node lists (entries of 0x70 bytes at +0x10, count +0xC) unless +0x18 is
// set: calls Trail_Update on every node, and for finished nodes (+0x44) runs the entry's callback
// (+0x6C, skipped when +0x45 is set) then releases the node's child tree and the node.
void TrailSystem_Update(u8* arg0, f32 dt) {
    if (*(u8*)(arg0 + 0x18) != 0) {
        return;
    }
    u8* ent = *(u8**)(arg0 + 0x10);
    for (s32 i = 0; i < *(s32*)(arg0 + 0xC); i++) {
        u8* head = *(u8**)(*(u8**)(ent + 0x68) + 0x14);
        u8* node = head != NULL ? head + 8 : NULL;
        while (node != NULL) {
            u8* nextRaw = *(u8**)(node - 4);
            u8* next = nextRaw != NULL ? nextRaw + 8 : NULL;
            Trail_Update(node, dt);
            if (*(u8*)(node + 0x44) != 0) {
                CallbackFn cb = *(CallbackFn*)(ent + 0x6C);
                if (cb != NULL && *(u8*)(node + 0x45) == 0) {
                    cb(node);
                }
                SweepTree(arg0, node, 0);
                NodePool_FreeItem(*(void**)(*(u8**)node + 0x68), node);
            }
            node = next;
        }
        ent += 0x70;
    }
}

// 0x801BF714
// Draws a screen-space UI node through GX: ensures display-list space, resets the copy/scissor
// state, picks the node's texture record (+0x1FC, else *(*(node)+0x28), only used when
// *(*(*node + 0x64) + 3) is set), programs the TEV/texture/BP registers on a change, then submits
// a quad via Rend_DrawVertexArray (0xB0 when *(*(*node + 0x64) + 1) is set, else 0x98). Fields: +0 owner
// (+0x28 default texture record, +0x2C mode, +0x64 settings), +0x38 u32 vertex count (must be >= 3),
// +0x48 quad data. Texture record: +8/+A u16 width/height, +0x11 u8 lod, +0x13 u8 format,
// +0x14 u8 wrap, +0x15 u8, +0x16 u8, +0x17 u8 index into the 0x20-byte tables at gTexAddressTable/A10,
// +0x1C/+0x20 data addresses.
void Trail_Draw(u8* node) {
    if (*(u32*)(node + 0x38) < 3) {
        return;
    }
    u8* dl = sRendDLs + sRendCurDL * 0x94;
    if (DisplayList_BytesWritten(dl) + 0x1176 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    Trail_BuildRibbon(node);
    fn_801CA7B0(*(u32*)(*(u8**)node + 0x2C));
    gGXShadowFlags &= 0xF7;
    GxBp(0xFE00C000);
    GxBp(0);
    GxBp(0xFE00000F);
    GxBp(0x80000001);

    u8* tex = *(u8**)(node + 0x1FC);
    if (tex == NULL) {
        tex = *(u8**)(*(u8**)node + 0x28);
    }
    if (*(u8*)(*(u8**)(*(u8**)node + 0x64) + 3) == 0) {
        tex = NULL;
    }
    if (tex != NULL) {
        if (sRendRecording != 0) {
            if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
                Rend_NextDisplayList();
            }
        }
        if (!(gGXShadowFlags & 2)) {
            gGXShadowFlags |= 2;
            if (gGXShadowFlags & 1) {
                GxBp(0xFE00000F);
                GxBp(1);
                GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 1;
                GxBp(0xFE003C00);
                GxBp(0x400);
                GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x441;
                GxBp(0x283C0000);
                GxBp(0xC008F2A4);
                GxBp(0xC108E6F0);
                GxBp(0xC208F80F);
                GxBp(0xC308F070);
            } else {
                GxBp(0xFE00000F);
                GxBp(1);
                GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 1;
                GxBp(0xFE003C00);
                GxBp(0);
                GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
                GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
                GxBp(0x28380040);
                GxBp(0xC008F8AF);
                GxBp(0xC108F2F0);
            }
        }
        GxBp(0xFE000060);
        GxBp(((u32)*(u8*)(tex + 0x16) << 5) | 0x80000000u);
        if ((u32)gCachedTexImageAddr[0] != *(u32*)(tex + 0x1C) || gCachedTlutIndex[0] != 0) {
            gTextureLoadCounter = gTextureLoadCounter + 1;
            gCachedTexImageAddr[0] = *(s32*)(tex + 0x1C);
            gCachedTlutIndex[0] = 0;
            u32 cfg = (*(u32*)gTexFormatTable);
            GxBp(((((u32)*(u8*)(tex + 0x13) - 1) << 12) & 0xF000u) | 0x84000000u);
            u32 idx = *(u8*)(tex + 0x17);
            u32 w0 = *(u32*)(gTexAddressTable + idx * 0x20);
            s32 w1 = *(s32*)(lbl_80348A10 + idx * 0x20);
            GxBp((u32)(*(u16*)(tex + 8) - 1) | ((u32)(*(u16*)(tex + 0xA) - 1) << 10) |
                 ((u32)*(u8*)(tex + 0x14) << 20) | 0x88000000u);
            GxBp((w0 >> 5) | 0x8C0D0000u | 0x8000u);
            if (w1 >= 0) {
                GxBp(((u32)w1 >> 5) | 0x900D0000u | 0x8000u);
            } else {
                GxBp(0x90000000u);
            }
            GxBp(((*(u32*)(tex + 0x1C) >> 5) & 0xFFFFFFu) | 0x94000000u);
            if (*(u8*)(tex + 0x11) != 0) {
                u32 m = (cfg >> 9) & 0x3FF;
                u32 r98 = ((m | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(tex + 0x15) << 10) & 0x3FC00u);
                GxBp(r98);
                GxBp(0xFEFFFF00u);
                GxBp(0x0F000000u);
                GxBp(((*(u32*)(tex + 0x20) >> 5) & 0xFFFFFFu) | 0x64000000u);
                u32 r65 = ((m | 0x65000000u) & ~0x1FC00u) |
                          ((((u32)*(u8*)(tex + 0x11) >> 1) << 10) & 0x1FC00u);
                GxBp(r65);
                GxBp(0xFEFFFF00u);
                GxBp(0x0F000000u);
            }
        }
        GxBp((u32)(*(u16*)(tex + 8) - 1) | 0x30000000u);
        GxBp((u32)(*(u16*)(tex + 0xA) - 1) | 0x31000000u);
    } else if (gGXShadowFlags & 2) {
        u8 fl = gGXShadowFlags;
        gGXShadowFlags = fl & 0xFD;
        if (fl & 1) {
            GxBp(0xFE00000F);
            GxBp(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            GxBp(0xFE003C00);
            GxBp(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x441;
            GxBp(0x28380000);
            GxBp(0xC008F2A4);
            GxBp(0xC108E6F0);
        } else {
            GxBp(0xFE00000F);
            GxBp(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            GxBp(0xFE003C00);
            GxBp(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
            GxBp(0x28380000);
            GxBp(0xC008FFFA);
            GxBp(0xC108FFD0);
        }
    }
    ShadowDepthWrite_Disable();
    if (*(u8*)(*(u8**)(*(u8**)node + 0x64) + 1) != 0) {
        Rend_DrawVertexArray(0xB0, *(s32*)(node + 0x38) * 2, *(u8**)(node + 0x48));
    } else {
        Rend_DrawVertexArray(0x98, *(s32*)(node + 0x38) * 2, *(u8**)(node + 0x48));
    }
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10E8 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    ShadowDepthWrite_Enable();
    GxBp(0xFE000FE0);
    GxBp(0x410004A0);
    gGXShadowFlags |= 8;
    GxBp(0xFE00C000);
    GxBp((u32)gGXCopyFilter << 14);
    GxBp(0xFE00000F);
    GxBp(0x80000005);
}

// 0x801C3C2C
// Per-frame update of all groups (count +0x18, 0x80-byte records at +0x1C): resets the counter at +0x24,
// then for each group either counts its entries (when +0x4C != 0) or updates every node of the list at
// +0x78 with TrailEffectUpdate, retiring flagged nodes (clears bits 0/1/6/7 and removes via NodePool_FreeItem).
void EffectTable_Update(u8* p, f32 dt) {
    *(s32*)(p + 0x24) = 0;
    u8* grp = *(u8**)(p + 0x1c);
    for (s32 i = 0; i < *(s32*)(p + 0x18); i++, grp += 0x80) {
        if (*(s32*)(grp + 0x4c) != 0) {
            u8* link = *(u8**)(*(u8**)(grp + 0x7c) + 0x14);
            u8* node = link ? link + 8 : NULL;
            while (node != NULL) {
                u8* l = *(u8**)(node - 4);
                node = l ? l + 8 : NULL;
                *(s32*)(p + 0x24) = *(s32*)(p + 0x24) + 1;
            }
        } else {
            u8* link = *(u8**)(*(u8**)(grp + 0x78) + 0x14);
            u8* node = link ? link + 8 : NULL;
            while (node != NULL) {
                u8* l = *(u8**)(node - 4);
                u8* next = l ? l + 8 : NULL;
                TrailEffectUpdate(node, dt);
                if (*(u32*)(node + 0x8) < 2) {
                    s32 flags = *(s32*)(node + 0x4);
                    if (flags & 2) {
                        *(s32*)(node + 0x4) = flags & ~1 & 0xFFFFFF3F & ~2;
                        if (flags & 8) NodePool_FreeItem(*(u8**)(grp + 0x78), node);
                    }
                }
                s32 f2 = *(s32*)(node + 0x4);
                if ((f2 & 8) && !(f2 & 2)) {
                    node = next;
                    if (node == NULL) break;
                }
                l = *(u8**)(node - 4);
                node = l ? l + 8 : NULL;
                *(s32*)(p + 0x24) = *(s32*)(p + 0x24) + 1;
            }
        }
    }
}

// 0x801CA940
// Renders a range of 24-byte records (96 bytes = 4 records per call) between arg0 and arg1,
// with the render budget checked before and after.
void ParticleQuads_DrawRange(u8* arg0, u8* arg1) {
    s32 diff = (s32)(arg1 - arg0);
    if (diff / 24 > 0) {
        CheckRendBudget();
        Rend_DrawIndexedQuads(diff / 96, arg0);
        CheckRendBudget();
    }
}

// 0x801CAD80
// Sorts `count` 16-byte sprite records (quicksort with median-of-three while intervals are
// larger than 4 records, then a final insertion sort pass).
void ParticleEffects_SortRecords(void* recs, s32 count) {
    u8* base = (u8*)recs;
    u8* last = base + (s32)count * 16 - 16;

    if ((u32)count > 4) {
        u8* stackLo[32];
        u8* stackHi[32];
        s32 sp = 0;
        u8* lo = base;
        u8* hi = last;
        for (;;) {
            s32 n = (s32)(hi - lo) / 16;
            u8* piv = lo + ((n * 8) & ~0xF);  // middle record
            if (RecBefore(piv, lo)) RecSwap(piv, lo);
            if (RecBefore(hi, piv)) {
                RecSwap(piv, hi);
                if (RecBefore(piv, lo)) RecSwap(piv, lo);
            }
            u8* i = lo + 0x10;
            u8* j = hi - 0x10;
            for (;;) {
                while (RecBefore(i, piv)) i += 0x10;
                while (RecBefore(piv, j)) j -= 0x10;
                if (i < j) {
                    RecSwap(i, j);
                    if (piv == i) piv = j;
                    else if (piv == j) piv = i;
                    i += 0x10;
                    j -= 0x10;
                    if (i <= j) continue;
                    break;
                }
                if (i == j) {
                    i += 0x10;
                    j -= 0x10;
                }
                break;
            }
            s32 nLeft = (s32)(j - lo) / 16;
            s32 nRight = (s32)(hi - i) / 16;
            if (nLeft <= 4) {
                if (nRight <= 4) {
                    if (sp == 0) break;
                    sp--;
                    lo = stackLo[sp];
                    hi = stackHi[sp];
                } else {
                    lo = i;
                }
            } else if (nRight <= 4) {
                hi = j;
            } else if (nLeft > nRight) {
                stackLo[sp] = lo;
                stackHi[sp] = j;
                sp++;
                lo = i;
            } else {
                stackLo[sp] = i;
                stackHi[sp] = hi;
                sp++;
                hi = j;
            }
        }
    }

    // Move the smallest of the first five records to the front (acts as a sentinel).
    u8* lim = base + 0x40;
    if (lim > last) lim = last;
    u8* minp = base;
    for (u8* p = base + 0x10; p <= lim; p += 0x10) {
        if (RecBefore(p, minp)) minp = p;
    }
    if (minp != base) RecSwap(minp, base);

    // Insertion sort of the rest.
    for (u8* p = base + 0x20; p <= last; p += 0x10) {
        u8* q = p - 0x10;
        while (RecBefore(p, q)) q -= 0x10;
        q += 0x10;
        if (q != p) {
            u8 tmp[16];
            memcpy(tmp, p, 16);
            memmove(q + 0x10, q, (size_t)(p - q));
            memcpy(q, tmp, 16);
        }
    }
}

// 0x801CB414
// Walks the entities of the list at +0x18 (up to +4 of them), collects those that pass the filters
// into 16-byte records (entity, distance along the camera direction plus its radius, flag, id word),
// sorts them and then handles each one by mode (arg1: 0 = only entities with +0x74 == 0,
// 1 = only those with +0x74 != 0): flagged ones are released with ParticleEffect_DrawParticleMeshes, the first remaining
// one is processed with ParticleEmitter_DrawQuads or fn_801CD044 depending on the flags word at +0x20 (bit 1/2,
// otherwise by distance thresholds). Finally adds the counters at +0/+4/+8 to the running totals.
void ParticleEffects_DrawSorted(u8* arg0, s32 arg1) {
    u8* cache = gParticleCamera;
    if (Camera_GetCurrent() == 0) return;
    if (*(s32*)(arg0 + 0x18) == 0) return;
    if (lbl_805F98A0 != lbl_805F95D8 || lbl_805F95D4 != 0) lbl_805F95D8 = lbl_805F98A0;

    // Cache the camera's (normalised) axes and position.
    u8* cam = fn_801D6D78();
    Vec3 tmp;
    Vec3Copy((Vec3*)(cache + 0xC), (Vec3*)(cam + 0x0));
    Vec3NormalizeTo(&tmp, (Vec3*)(cache + 0xC));
    Vec3Copy((Vec3*)(cache + 0xC), &tmp);
    Vec3Copy((Vec3*)(cache + 0x18), (Vec3*)(cam + 0xC));
    Vec3NormalizeTo(&tmp, (Vec3*)(cache + 0x18));
    Vec3Copy((Vec3*)(cache + 0x18), &tmp);
    Vec3Copy((Vec3*)(cache + 0x30), (Vec3*)(cam + 0x18));
    Vec3NormalizeTo(&tmp, (Vec3*)(cache + 0x30));
    Vec3Copy((Vec3*)(cache + 0x30), &tmp);
    Vec3Copy((Vec3*)(cache + 0x3C), (Vec3*)(cam + 0x24));

    u8* recs = (u8*)MemAllocDefault((u32)(*(s32*)(arg0 + 0x4) << 4));
    s32 count = 0;
    s32 base = Camera_GetCurrent();
    u8* ref = (u8*)(uintptr_t)fn_801CB95C(base, 1);
    u8* rec = recs;
    u8* ent = (u8*)(uintptr_t)NodeList_GetFirst(*(u8**)(arg0 + 0x18));
    while (ent != NULL) {
        Entity_TestCameraPlanes(ent);
        u8* next = (u8*)(uintptr_t)NodeList_GetNext(*(s32*)(arg0 + 0x18), ent);
        if (fn_801CBCF8(ent, 5) == 0 && fn_801CBD10(arg0, ent) != 0) {
            Vec3 entPos, refPos;
            f32 dot, refW, diff;
            *(u8**)(rec + 0x0) = ent;
            fn_80082F20((u8*)&entPos, fn_801CBD28(ent));
            fn_80082F20((u8*)&refPos, ref);
            Vec3Dot(&dot, &entPos, &refPos);
            fn_8016F6F0((u8*)&refW, ref);
            ScalarSub((u8*)&diff, (u8*)&refW, (u8*)&dot);
            f32 radius = fn_801CBD30(fn_80067844(ent));
            *(f32*)(rec + 0x4) = ScalarGet((u8*)&diff) + radius;
            count++;
            *(s32*)(rec + 0x8) = fn_801CBD38(*(u8**)(ent + 0x5C)) == 0;
            *(s32*)(rec + 0xC) = **(s32**)(ent + 0x5C);
            rec += 0x10;
            if (count >= *(s32*)(arg0 + 0x4)) break;
        }
        ent = next;
    }
    ParticleEffects_SortRecords(recs, count);

    f32 spread = lbl_805FFD98;
    s32 first = 1;     // nothing processed yet in this pass
    s32 result = 0;
    if (fn_8010A9F4(arg0 + 0x20, 4) != 0) {
        Vec3* p0 = (Vec3*)(uintptr_t)fn_80174A60(base, 0);
        Vec3* p1 = (Vec3*)(uintptr_t)fn_80174A60(base, 1);
        Vec3* p3 = (Vec3*)(uintptr_t)fn_80174A60(base, 3);
        Vec3 d3, d1;
        f32 len3, len1, prod;
        Vec3Sub(&d3, p3, p0);
        Vec3Length(&len3, &d3);
        Vec3Sub(&d1, p1, p0);
        Vec3Length(&len1, &d1);
        ScalarMul(&prod, &len3, &len1);
        spread = ScalarGet((u8*)&prod);
    }
    rec = recs;
    for (s32 i = 0; i < count; i++, rec += 0x10) {
        u8* e = *(u8**)(rec + 0x0);
        if (e == NULL) continue;
        s32 flag74 = *(s32*)(e + 0x74);
        if (flag74 != 0 && arg1 == 0) continue;
        if (flag74 == 0 && arg1 == 1) continue;
        if (*(s32*)(rec + 0x8) != 0) {
            first = 1;
            ParticleEffect_DrawParticleMeshes(e);
        } else if (result == 0) {
            if (first != 0) {
                first = 0;
                lbl_805FB720 = 0;
                lbl_805FB724 = 0;
                ShadowDepthWrite_Disable();
                GX_DisableCopyFilter();
                Rend_LoadIdentityMatrix();
            }
            if (fn_8010A9F4(arg0 + 0x20, 1) != 0) {
                result = ParticleEmitter_DrawQuads(e);
            } else if (fn_8010A9F4(arg0 + 0x20, 2) != 0) {
                result = fn_801CD044(e, ref, spread);
            } else {
                if (lbl_805FB738 == 0) { ScalarSet(&lbl_805FB73C, lbl_805FFD9C); lbl_805FB738 = 1; }
                if (lbl_805FB740 == 0) { ScalarSet(&lbl_805FB744, lbl_805FFDA0); lbl_805FB740 = 1; }
                if (lbl_805FB748 == 0) { ScalarSet(&lbl_805FB74C, lbl_805FFDA4); lbl_805FB748 = 1; }
                f32 dist, h, limit;
                ScalarSet(&dist, *(f32*)(rec + 0x4));
                fn_8016F6F0((u8*)&h, fn_801CBD28(e));
                if (ScalarLess(&dist, &lbl_805FB73C) && fn_80058BE8(&h, &lbl_805FB744)) {
                    ScalarMul(&limit, &h, &lbl_805FB74C);
                    if (ScalarLess(&dist, &limit)) {
                        result = fn_801CD044(e, ref, spread);
                        continue;
                    }
                }
                result = ParticleEmitter_DrawQuads(e);
            }
        }
    }
    BufferFree(recs);
    ShadowDepthWrite_Enable();
    GX_EnableCopyFilter();
    if (first != 0) {
        lbl_805FB720 = 0;
        lbl_805FB724 = 0;
        Rend_LoadIdentityMatrix();
    }
    *(s32*)(gParticleLibrary + 0x2C) += *(s32*)(arg0 + 0x8);
    *(s32*)(gParticleLibrary + 0x28) += *(s32*)(arg0 + 0x4);
    *(s32*)(gParticleLibrary + 0x24) += *(s32*)(arg0 + 0x0);
}
}

// 0x801CB94C
extern "C" u8* fn_801CB94C(u8* a3) {
    return a3 + 0x18;
}

// 0x801CB954
extern "C" u8* fn_801CB954(u8* a3) {
    return a3 + 0x24;
}

// 0x801CB95C
// Returns the address of entry [a4] of the 0x10-byte records that start at a3 + 0xC0.
extern "C" u32 fn_801CB95C(s32 a3, s32 a4) {
    return (u32)(a3 + a4 * 0x10 + 0xC0);
}

// 0x801CB96C
// Returns the address 8 bytes past the pointer at +0x14, or 0 when that pointer is NULL.
extern "C" u32 NodeList_GetFirst(u8* a3) {
    u8* block = *(u8**)(a3 + 0x14);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
    return 0;
}

extern "C" {
// 0x801CBCF8
// Returns bit `bit` of the flags word at p.
s32 fn_801CBCF8(u8* p, s32 bit) {
    return (s32)PpcSrw(*(u32*)p & PpcSlw(1u, bit), bit);
}
}

// 0x801CBD10
// Returns 1 when the word at +0x7C of a4 equals the word at +0x24 of a3, else 0.
extern "C" u32 fn_801CBD10(u8* a3, u8* a4) {
    return *(s32*)(a4 + 0x7C) == *(s32*)(a3 + 0x24) ? 1u : 0u;
}

// 0x801CBD28
extern "C" u8* fn_801CBD28(u8* a3) {
    return a3 + 0x10;
}

// 0x801CBD30
extern "C" f32 fn_801CBD30(u8* a3) {
    return *(f32*)(a3 + 0x1B0);
}

// 0x801CBD38
extern "C" s32 fn_801CBD38(u8* a3) {
    return *(s32*)(a3 + 0x1D4);
}

extern "C" {
// 0x801CBD40
// Builds one 3x4 matrix + one color/uv vec4 per live particle of the effect and submits them in
// batches of 0x100 (Sg_DrawDebugRecords). Particle orientation: camera aligned (flag bit 2), velocity
// aligned (bit 5) or rotated by the particle's own angles.
void ParticleEffect_DrawParticleMeshes(u8* arg0) {
    u8* cam = gParticleCamera;
    u8* proto = *(u8**)(arg0 + 0x5C);
    u8* link = *(u8**)(proto + 0x1D8);
    if (link == NULL || gCurrentCamera == NULL) return;
    u8* batch = *(u8**)(link + 0x10);
    if (batch == NULL || *(s32*)(batch + 0x60) != 3) return;
    f32 scale = *(f32*)(batch + 0x54);
    if (scale <= 0.0001f && scale >= -0.0001f) return;
    u8* listHdr = *(u8**)(arg0 + 0x60);
    if (*(u8**)listHdr == NULL) return;

    // Direction from the camera to the effect, used to push particles along the view ray.
    f32 viewDir[3];
    f32 bias = *(f32*)(proto + 0x1B0);
    if (!(bias > -0.0001f && bias < 0.0001f)) {
        f32 dx = *(f32*)(arg0 + 0x10) - *(f32*)(cam + 0x3C);
        f32 dy = *(f32*)(arg0 + 0x14) - *(f32*)(cam + 0x40);
        f32 dz = *(f32*)(arg0 + 0x18) - *(f32*)(cam + 0x44);
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 inv = 1.0f / sqrtf(len2);   // original: frsqrte with two Newton steps
        viewDir[0] = dx * inv;
        viewDir[1] = dy * inv;
        viewDir[2] = dz * inv;
    } else {
        viewDir[0] = 0.0f;
        viewDir[1] = 0.0f;
        viewDir[2] = 0.0f;
    }

    u8* mtx = cam + 0x48;      // matrix batch (0x30 bytes each)
    u8* col = cam + 0x3048;    // vec4 batch (0x10 bytes each)
    s32 count = 0;
    const f32 minScale = 0.0001f;

    if (*(s32*)(arg0 + 0x74) != 0) {
        // Plane normal = axisA x axisB (the normalized copy of it is never used).
        f32 a0 = *(f32*)(cam + 0x18), a1 = *(f32*)(cam + 0x1C), a2 = *(f32*)(cam + 0x20);
        f32 b0 = *(f32*)(cam + 0x0C), b1 = *(f32*)(cam + 0x10), b2 = *(f32*)(cam + 0x14);
        *(f32*)(cam + 0x24) = a1 * b2 - a2 * b1;
        *(f32*)(cam + 0x28) = a2 * b0 - a0 * b2;
        *(f32*)(cam + 0x2C) = a0 * b1 - a1 * b0;
    }

    u8* node = *(u8**)listHdr + 8;
    while (node != NULL) {
        if (((*(u32*)(node + 0x98) >> 3) & 1) == 0) {
            u32 flags = *(u32*)(*(u8**)(arg0 + 0x5C) + 0x1A8);
            f32 px = *(f32*)(node + 0x0);
            f32 py = *(f32*)(node + 0x4);
            f32 pz = *(f32*)(node + 0x8);
            if (flags & 1) {
                // Particle positions are relative to the effect.
                px = px + *(f32*)(arg0 + 0x10);
                py = py + *(f32*)(arg0 + 0x14);
                pz = pz + *(f32*)(arg0 + 0x18);
            }
            if (*(s32*)(arg0 + 0x74) != 0) {
                // Flatten the particle onto the plane through the effect position.
                f32 dx = px - *(f32*)(arg0 + 0x10);
                f32 dy = py - *(f32*)(arg0 + 0x14);
                f32 dz = pz - *(f32*)(arg0 + 0x18);
                f32 n0 = *(f32*)(cam + 0x24), n1 = *(f32*)(cam + 0x28), n2 = *(f32*)(cam + 0x2C);
                f32 t = n2 * dz + (n0 * dx + n1 * dy);
                px = px - n0 * t;
                py = py - n1 * t;
                pz = pz - n2 * t;
            }
            if ((flags >> 2) & 1) {
                // Camera aligned: the camera axes scaled by the effect scale, then the position.
                *(f32*)(mtx + 0x00) = *(f32*)(cam + 0x0C) * scale;
                *(f32*)(mtx + 0x04) = *(f32*)(cam + 0x10) * scale;
                *(f32*)(mtx + 0x08) = *(f32*)(cam + 0x14) * scale;
                *(f32*)(mtx + 0x0C) = *(f32*)(cam + 0x30) * scale;
                *(f32*)(mtx + 0x10) = *(f32*)(cam + 0x34) * scale;
                *(f32*)(mtx + 0x14) = *(f32*)(cam + 0x38) * scale;
                *(f32*)(mtx + 0x18) = *(f32*)(cam + 0x18) * scale;
                *(f32*)(mtx + 0x1C) = *(f32*)(cam + 0x1C) * scale;
                *(f32*)(mtx + 0x20) = *(f32*)(cam + 0x20) * scale;
                *(f32*)(mtx + 0x24) = px;
                *(f32*)(mtx + 0x28) = py;
                *(f32*)(mtx + 0x2C) = pz;
            } else {
                // Diagonal scale matrix from the particle size (clamped to a minimum).
                f32 sx = *(f32*)(node + 0x20) * scale;
                f32 sy = *(f32*)(node + 0x24) * scale;
                f32 sz = *(f32*)(node + 0x28) * scale;
                if (!(sx > minScale)) sx = minScale;
                if (!(sy > minScale)) sy = minScale;
                if (!(sz > minScale)) sz = minScale;
                *(f32*)(mtx + 0x00) = sx;
                *(f32*)(mtx + 0x04) = 0.0f;
                *(f32*)(mtx + 0x08) = 0.0f;
                *(f32*)(mtx + 0x0C) = 0.0f;
                *(f32*)(mtx + 0x10) = sy;
                *(f32*)(mtx + 0x14) = 0.0f;
                *(f32*)(mtx + 0x18) = 0.0f;
                *(f32*)(mtx + 0x1C) = 0.0f;
                *(f32*)(mtx + 0x20) = sz;
                *(f32*)(mtx + 0x24) = 0.0f;
                *(f32*)(mtx + 0x28) = 0.0f;
                *(f32*)(mtx + 0x2C) = 0.0f;
                if ((*(u32*)(*(u8**)(arg0 + 0x5C) + 0x1A8) >> 5) & 1) {
                    // Velocity aligned: basis (a, v, c) built around the velocity direction v,
                    // multiplied into the scale matrix (the translation row is rewritten below).
                    f32 vx = *(f32*)(node + 0x30), vy = *(f32*)(node + 0x34), vz = *(f32*)(node + 0x38);
                    f32 vlen2 = vz * vz + (vx * vx + vy * vy);
                    f32 v0, v1, v2;
                    if (vlen2 == 0.0f) {
                        v0 = 0.0f;
                        v1 = 0.0f;
                        v2 = 0.0f;
                    } else {
                        f32 vinv = 1.0f / sqrtf(vlen2);   // original: frsqrte with two Newton steps
                        v0 = vx * vinv;
                        v1 = vy * vinv;
                        v2 = vz * vinv;
                    }
                    // a = v x (0,0,1), c = a x v
                    f32 a0 = v1 * 1.0f - v2 * 0.0f;
                    f32 a1 = v2 * 0.0f - v0 * 1.0f;
                    f32 a2 = v0 * 0.0f - v1 * 0.0f;
                    f32 c0 = a1 * v2 - a2 * v1;
                    f32 c1 = a2 * v0 - a0 * v2;
                    f32 c2 = a0 * v1 - a1 * v0;
                    f32 s0 = *(f32*)(mtx + 0x00), s1 = *(f32*)(mtx + 0x04), s2 = *(f32*)(mtx + 0x08);
                    f32 s3 = *(f32*)(mtx + 0x0C), s4 = *(f32*)(mtx + 0x10), s5 = *(f32*)(mtx + 0x14);
                    f32 s6 = *(f32*)(mtx + 0x18), s7 = *(f32*)(mtx + 0x1C), s8 = *(f32*)(mtx + 0x20);
                    *(f32*)(mtx + 0x00) = c0 * s2 + (a0 * s0 + v0 * s1);
                    *(f32*)(mtx + 0x04) = c1 * s2 + (a1 * s0 + v1 * s1);
                    *(f32*)(mtx + 0x08) = c2 * s2 + (a2 * s0 + v2 * s1);
                    *(f32*)(mtx + 0x0C) = c0 * s5 + (a0 * s3 + v0 * s4);
                    *(f32*)(mtx + 0x10) = c1 * s5 + (a1 * s3 + v1 * s4);
                    *(f32*)(mtx + 0x14) = c2 * s5 + (a2 * s3 + v2 * s4);
                    *(f32*)(mtx + 0x18) = c0 * s8 + (a0 * s6 + v0 * s7);
                    *(f32*)(mtx + 0x1C) = c1 * s8 + (a1 * s6 + v1 * s7);
                    *(f32*)(mtx + 0x20) = c2 * s8 + (a2 * s6 + v2 * s7);
                } else {
                    // Rotate by the particle's own angles (scaled by 2/pi).
                    Mtx43RotateX(mtx, 0.63661975f * *(f32*)(node + 0x60));
                    Mtx43RotateY(mtx, 0.63661975f * *(f32*)(node + 0x64));
                    Mtx43RotateZ(mtx, 0.63661975f * *(f32*)(node + 0x68));
                }
                f32 bias2 = *(f32*)(*(u8**)(arg0 + 0x5C) + 0x1B0);
                if (!(bias2 > -0.0001f && bias2 < 0.0001f)) {
                    px = px + viewDir[0] * bias2;
                    py = py + viewDir[1] * bias2;
                    pz = pz + viewDir[2] * bias2;
                }
                *(f32*)(mtx + 0x24) = px;
                *(f32*)(mtx + 0x28) = py;
                *(f32*)(mtx + 0x2C) = pz;
            }
            count++;
            mtx += 0x30;
            *(f32*)(col + 0x0) = *(f32*)(node + 0x10);
            *(f32*)(col + 0x4) = *(f32*)(node + 0x14);
            *(f32*)(col + 0x8) = *(f32*)(node + 0x18);
            *(f32*)(col + 0xC) = *(f32*)(node + 0x1C);
            col += 0x10;
            if (count >= 0x100) {
                Sg_DrawDebugRecords(batch, count, link + 0x3C);
                mtx = cam + 0x48;
                col = cam + 0x3048;
                count = 0;
            }
        }
        u8* next = *(u8**)(node - 4);
        node = next != NULL ? next + 8 : NULL;
    }
    if (count > 0) {
        Sg_DrawDebugRecords(batch, count, link + 0x3C);
    }
}
}

// 0x801CC8A4
extern "C" u8* ParticleEmitter_GetParticleList(u8* a3) {
    return *(u8**)(a3 + 0x60);
}

// 0x801CC8AC
// Returns the address 8 bytes past the pointer at +0x0, or 0 when that pointer is NULL.
extern "C" u8* ParticleList_GetFirst(u8* a3) {
    u8* block = *(u8**)(a3 + 0x0);
    if (block != 0) {
        return (block + 0x8);
    }
    return 0;
}

extern "C" {
// Bit test on the flags word at +0x98 of a node: returns the bit as 0 or 1.
// 0x801CC8C8
s32 GetNodeFlagBit(u8* node, s32 bit) {
    u32 flags = *(u32*)(node + 0x98);
    return (s32)PpcSrw(flags & PpcSlw(1u, bit), bit);
}
}

// 0x801CC8E0
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_801CC8E0(u8* a3) {
    return a3;
}

// 0x801CC8E4
extern "C" u8* fn_801CC8E4(u8* a3) {
    return a3 + 0x10;
}

// 0x801CC8EC
extern "C" u8* fn_801CC8EC(u8* a3) {
    return a3 + 0x20;
}

extern "C" {
// Bit test on the flags word at +0x1A8 of an object: returns the bit as 0 or 1.
// 0x801CC8F4
s32 GetObjFlagBit(u8* obj, s32 bit) {
    u32 flags = *(u32*)(obj + 0x1A8);
    return (s32)PpcSrw(flags & PpcSlw(1u, bit), bit);
}
}

// 0x801CC90C
// Like NodeList_GetNext: returns the address 8 bytes past the pointer stored 4 bytes before a4, or 0 when NULL.
extern "C" u8* fn_801CC90C(u8* a3, u8* a4) {
    (void)a3;
    u8* block = *(u8**)(a4 - 0x4);
    if (block != 0) {
        return (block + 0x8);
    }
    return 0;
}

// 0x801CCDBC
extern "C" s32 fn_801CCDBC(u8* a3) {
    return *(s32*)(a3 + 0x1A0);
}

extern "C" {
// Starts a new vertex batch at the current end of the temp buffer.
// 0x801CCDC4
void VertexBatchBegin(void) {
    u8* start;

    if (sRendDLBytesLeft < 0x400) {
        Rend_ReserveDLBytes(0x400);
    }
    start = sRendDLCursor + sRendDLCapacity;
    gVertexBatchStart = start;
    gVertexBatchCursor = start;
}

// 0x801CCE08
// Packs four float channels (0..1, arg0[0..3]) into one 32-bit colour, each clamped to a byte.
u32 ParticleColor_PackFloats(f32* arg0) {
    s32 c0 = ClampByte((s32)(255.0f * arg0[0]));
    s32 c1 = ClampByte((s32)(255.0f * arg0[1]));
    s32 c2 = ClampByte((s32)(255.0f * arg0[2]));
    s32 c3 = ClampByte((s32)(255.0f * arg0[3]));
    return (u32)c0 | ((u32)c1 << 8) | ((u32)c2 << 16) | ((u32)c3 << 24);
}

// 0x801CCF00
// Phase to wave: arg0 is scaled by 0.25 and folded around its nearest integer, then two
// parabolic-sine samples are written: arg2 for the folded value, arg1 for the same value
// shifted by a quarter cycle and wrapped back into range.
// Constants (0.25, 4, 2, -1, 1) are taken from the m2c draft; not checked against the data.
void PhaseToSinCosApprox(f32* arg0, f32* arg1, f32* arg2) {
    f32 t = *arg0 * 0.25f;
    s32 n = (s32)(t < 0.0f ? t - 0.5f : t + 0.5f);   // round to nearest, as fctiw does
    f32 u = (t - (f32)n) * 4.0f;
    f32 w = u + 1.0f;
    if (w > 2.0f) {
        w -= 4.0f;
    }
    *arg1 = (2.0f * w) + (-1.0f * w * (f32)fabs(w));
    *arg2 = (2.0f * u) + (-1.0f * u * (f32)fabs(u));
}
}

// 0x801CCFAC
// Stores the float at +0x4 of a4 at +0x0 of a3.
extern "C" void fn_801CCFAC(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x4);
}

// 0x801CCFB8
// Stores the float at +0x0 of a4 at +0x0 of a3.
extern "C" void fn_801CCFB8(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

extern "C" {
// Commits the vertices written since the batch started (the batch size rounded to 32 bytes).
// 0x801CCFE0
void VertexBatchEnd(void) {
    s32 n = (s32)(gVertexBatchCursor - gVertexBatchStart);
    n = (n + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < n) {
        Rend_ReserveDLBytes(n);
    }
    sRendDLBytesLeft -= n;
    sRendDLCapacity += n;
}

// Returns 1 when a - b lies strictly between the two float bounds, 0 otherwise.
// 0x801CD648
s32 FloatDiffInBounds(f32* a, f32* b) {
    f32 d = *a - *b;

    // 1 when the difference is in [lbl_805FFDBC, lbl_805FFDB8]: "<= lbl_805FFDB8", then ">= lbl_805FFDBC".
    if (!(d <= lbl_805FFDB8)) {
        return 0;
    }
    if (!(d >= lbl_805FFDBC)) {
        return 0;
    }
    return 1;
}

// 0x801E839C
// Updates the effect list owned by arg0: runs every pending entry of its chain, hands finished
// ones to TaskList_UnlinkEntry, then frees all pool entries owned by arg0 back to the free list.
void TaskList_RunAndFree(u8* arg0) {
    *(u16*)(arg0 + 6) = *(u16*)(arg0 + 6) & 0xFFFE;
    if (*(u16*)(arg0 + 4) != 0) {
        u8* e = PoolEntry(*(u16*)(arg0 + 0));
        while (e != NULL) {
            if (e[0x7F] != 0x80) PoolRun(e);
            e = PoolEntry(*(u16*)(e + 0x78));
        }
        u16 fl = *(u16*)(arg0 + 6) | 2;
        *(u16*)(arg0 + 6) = fl;
        if (!(fl & 1) && (fl & 2)) {
            e = PoolEntry(*(u16*)(arg0 + 0));
            while (e != NULL) {
                u8* next = PoolEntry(*(u16*)(e + 0x78));
                u8 st = e[0x7F];
                if (st == 0x40 && st != 0x80) PoolRun(e);
                if (st == 0x80) TaskList_UnlinkEntry(arg0, e);
                e = next;
            }
            *(u16*)(arg0 + 6) = *(u16*)(arg0 + 6) & 0xFFFD;
        }
    }
    u8* pool = gTaskTable;
    if (pool != NULL) {
        u8* it = pool;
        for (s32 i = 0; i < 0xFF; i++) {
            if (it[0x7F] != 0 && *(u8**)(it + 0x74) == arg0) {
                it[0x7F] = 0x80;
                u16 h = *(u16*)(it + 0x7C);
                s32 valid = 0;
                s32 ok = 0;
                u32 idx = h & 0xFF;
                if (idx < 0xFF && (h & 0xFF00) != 0) ok = 1;
                if (ok != 0 && *(u16*)(pool + (idx << 7) + 0x7C) == h) valid = 1;
                if (valid != 0) {
                    u8* t = pool + ((u32)(h & 0xFF) << 7);
                    memset(t, 0, 0x64);
                    *(s32*)(t + 0x64) = 0;
                    *(s32*)(t + 0x68) = 0;
                    *(s32*)(t + 0x6C) = 0;
                    *(f32*)(t + 0x70) = 0.0f;
                    *(u16*)(t + 0x78) = 0xFFFF;
                    *(u16*)(t + 0x7A) = 0xFFFF;
                    *(u16*)(t + 0x7C) = 0xFFFF;
                    *(u8**)(t + 0x74) = NULL;
                    t[0x7E] = 0;
                    t[0x7F] = 0;
                    if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
                        s32 n = *(s32*)(pool + 0x837C) + 1;
                        *(s32*)(pool + 0x837C) = n;
                        *(s32*)(pool + n * 4 + 0x7F80) = (s32)(u8)h;
                    }
                }
            }
            it += 0x80;
        }
    }
}
}

// 0x801F521C
extern "C" void fn_801F521C(void) {}

extern "C" {
// 0x801F5220
// While networking is on, returns the network driver virtual slot 0x38 (server or offline);
// otherwise 1.
BOOL NetDriver_IsServerOrOffline(void) {
    if (gNetActive != 0) {
        return (*(BOOL (**)(void*))(*(u8**)gNetDriver + 0x38))(gNetDriver);
    }
    return 1;
}
}

// 0x801F5248
// Returns 1 when the word at +0x4 is 6, else 0.
extern "C" u32 NetworkDriver_IsServer(u8* a3) {
    return *(s32*)(a3 + 0x4) == 6 ? 1u : 0u;
}

// 0x801F525C
extern "C" u32 Net_HasCurrentPacket(void) { return *(s32*)&gNetCurrentPacket != 0; }

#include "game/node_ref.h"
#include "system/sys.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer

extern "C" {
extern f32 lbl_805F95A4;                                // 0x805F95A4 (float, 1.01)

extern u8  lbl_805FB6F9;                                // 0x805FB6F9 (byte flag)

f32  cosf(f32 x);                         // 0x8033EC98 (MSL)

f32  sinf(f32 x);                         // 0x8033F0A4 (MSL)

extern f32 lbl_805FFDE8;                  // 0x805FFDE8 (angle scale constant)

extern f32 lbl_805FFBD0;                                 // 0x805FFBD0

extern f32 lbl_805FFC08;                                 // 0x805FFC08

void   Rend_DrawColoredVertices(s32 a, s32 b, u8* quad);                   // 0x80152620

extern u8* gQueuedLineRecords;       // 0x805FB814 (list of queued line records)

extern u8* gQueuedQuadRecords;       // 0x805FB818 (list of queued quad records)

void Rend_DrawPointStrip(u8* verts, s32 count);                         // 0x8014DB90 (submits the vertex strip)

void        fn_801F5E48(void* a, s32 b);                                        // 0x801F5E48

void        fn_801F5E4C(void* a, s32 b);                                        // 0x801F5E4C

extern u32 gEventQueueCodes[];          // 0x804DD140 (sorted queue, 10 entries)

extern u8  gEventQueueLock[];          // 0x804DD168 (queue lock object)

extern s32 gEventQueueCount;            // 0x805FB950 (queue count)

extern s32 gEventQueueFrontChanged;            // 0x805FB954

extern s32 gEventQueueSerial;            // 0x805FB958 (queue serial)

extern s32 gNetShutdownRequested;            // 0x805FB9A8

extern u32 gEventQueueInvalidCode;            // 0x805FB9F0


extern f32  lbl_80600020;          // 0x80600020 (0.0f)
}

typedef s32  (*CheckFn)(void* self);               // vtable + 0xF0 on characters

extern "C" {
void  CharacterFaceDirection(Character* c, const Vec3* dir, BOOL now);     // 0x8005B650

Vec3  PathGetDirection(PathFollower* p);                                   // 0x800D5724

void  CharacterSetMonster(u8* c, u8* monster);

void  fn_80053550(u8* ent, s32 a);                                         // 0x80053550

u32   PathFindNextStop(void* path, s32 a);                                      // 0x800D63CC

s32  CameraObject_GetPosition(f32* out, u8* obj);                           // 0x800DB944

s32   World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);  // 0x80138C40

void  fn_801E361C(u8* p);                                                   // 0x801E361C

void  fn_801E3CFC(u8* p);                                                   // 0x801E3CFC

extern u8  lbl_8048A870[];      // 0x8048A870 (54 corner indices, built by fn_801E40DC)

void QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);   // 0x80145EE8

void fn_801458B0(f32* quat, f32* a, f32* b);                       // 0x801458B0

extern s32 lbl_80404040[];   // 0x80404040 (per-index flag words)

extern f32 lbl_805FF47C;     // 0x805FF47C (float constant)

extern f32 lbl_805FF488;     // 0x805FF488 (float constant)

extern f32 lbl_805FF458;     // 0x805FF458 (float constant)

extern f32 lbl_805FF48C;     // 0x805FF48C (float constant)

u8*  Rend_BuildScreenGrid(s32 a);                                       // 0x80156AC0

void fn_80156CD8(void);                                        // 0x80156CD8 (empty)

extern f32 lbl_805FF2C4;    // 0x805FF2C4 (1.0)

extern f32 lbl_805FF328;    // 0x805FF328 (-1.0)

extern f32 lbl_805FF360;    // 0x805FF360 (0.015)

extern f32 lbl_805FF5C0;    // 0x805FF5C0 (0.0)

u32* ColorTable_FillRamp(s32 table, s32 enable);                                      // 0x80156F70 (returns the colour table)

void fn_80157320(void);                                                       // 0x80157320 (empty; the original calls pass 0..2 in r3, ignored)

void __register_global_object(void* obj, void (*dtor)(void*), void* handle);


extern u8 lbl_803C4258[];

extern f32 lbl_805FC630;

extern f32 lbl_805FC660;
}

extern "C++" void* fn_8000C41C(void* self, s32 flags);  // 0x8000C41C (C++ linkage in game_spawn.cpp)

typedef u8   (*SlotFn)(void*, s32, f32);                          // animation slot callback (entry +0x6C)

extern "C" {
u8*    Rend_AllocDLBytes(s32 n);                                        // 0x80044634

void   fn_800446BC(void* cam, s32 v);                             // 0x800446BC

void   fn_80121434(u8* v, f32 a, f32 b);                          // 0x80121434

void   fn_8012145C(u8* v, f32 x, f32 y, f32 z);                   // 0x8012145C

void   fn_80174A24(u8* p, u32 color);                             // 0x80174A24

void   fn_80174A70(u8* p, f32 x, f32 y, f32 z);                   // 0x80174A70

void   operator_delete(void* p);                                 // 0x801D426C
}

extern f32 lbl_805FFFD0;

extern f32 gGameTimeScale;

extern "C" void fn_8000B6A0(u8*, s32);

extern "C" {
void TrailEffect_Draw(u8* arg0);  // 0x801C4338

void EffectBeam_Draw(u8* node);  // 0x801C5B0C

u8* VerletSystem_Relax(u8* arg0, f64 dt);  // 0x801D0DDC

void fn_801E3FA8(u8* obj);  // 0x801E3FA8
}

// Clamp v into the interval given by (lo, hi); a reversed interval snaps to the nearer end.
static f32 ClampPair(f32 v, f32 lo, f32 hi) {
    if (lo < hi) {
        if (v < lo) return lo;
        if (v > hi) v = hi;
        return v;
    }
    if (v < hi) return hi;
    if (v > lo) return lo;
    return v;
}

// Writes one 0x61 BP register word to the GX FIFO.
static void BP(u32 v) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = v;
}

// Re-issues the cached BP state when GX flag bit 1 is set: bit 1 is cleared and one of two
// register sequences is written depending on flag bit 0.
static void GxRestoreDrawState(void) {
    u8 flags = gGXShadowFlags;
    if (flags & 2) {
        gGXShadowFlags = (u8)(flags & ~2);
        if (flags & 1) {
            BP(0xFE00000Fu);
            BP(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            BP(0xFE003C00u);
            BP(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x441;
            BP(0x28380000u);
            BP(0xC008F2A4u);
            BP(0xC108E6F0u);
        } else {
            BP(0xFE00000Fu);
            BP(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            BP(0xFE003C00u);
            BP(0);
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
            BP(0x28380000u);
            BP(0xC008FFFAu);
            BP(0xC108FFD0u);
        }
    }
}

// Copies the 4 bytes at src to dst in reverse byte order (color word swap).
static void CopyColorSwapped(u8* dst, const u8* src) {
    u8 b0 = src[0], b1 = src[1], b2 = src[2], b3 = src[3];
    dst[0] = b3;
    dst[1] = b2;
    dst[2] = b1;
    dst[3] = b0;
}

// Reserves `size` bytes in the vertex buffer (making room first if needed) and returns the slot.
static u8* ReserveVertexBytes(s32 size) {
    if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
    s32 off = sRendDLCapacity;
    u8* base = sRendDLCursor;
    sRendDLCapacity = off + size;
    sRendDLBytesLeft -= size;
    return base + off;
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// One XF-style write: opcode byte, two halfwords, one word.
static void GxXfWrite(u8 op, u16 a, u16 b, u32 value) {
    GXWGFifo._u8  = op;
    GXWGFifo._u16 = a;
    GXWGFifo._u16 = b;
    GXWGFifo._u32 = value;
}

// Switches the line-strip draw state on (flag bit 0 selects one of two register sets).
static void GxLineStateOn(bool alt) {
    if (alt) {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000001);
        GxXfWrite(0x10, 0, 0x103F, 1);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000400);
        GxXfWrite(0x10, 0, 0x1010, 0x441);
        GxBpWrite(0x283C0000);
        GxBpWrite(0xC008F2A4);
        GxBpWrite(0xC108E6F0);
        GxBpWrite(0xC208F80F);
        GxBpWrite(0xC308F070);
    } else {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000001);
        GxXfWrite(0x10, 0, 0x103F, 1);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x100E, 0x442);
        GxXfWrite(0x10, 0, 0x1010, 0x442);
        GxBpWrite(0x28380040);
        GxBpWrite(0xC008F8AF);
        GxBpWrite(0xC108F2F0);
    }
}

// Switches the line-strip draw state back off.
static void GxLineStateOff(bool alt) {
    if (alt) {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x103F, 0);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x1010, 0x441);
        GxBpWrite(0x28380000);
        GxBpWrite(0xC008F2A4);
        GxBpWrite(0xC108E6F0);
    } else {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x103F, 0);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x100E, 0x442);
        GxXfWrite(0x10, 0, 0x1010, 0x442);
        GxBpWrite(0x28380000);
        GxBpWrite(0xC008FFFA);
        GxBpWrite(0xC108FFD0);
    }
}

// Reverses the byte order of a 32-bit word with byte accesses (the original swaps through a stack slot).
static u32 SwapBytes4(u32 v) {
    u8 b[4];
    *(u32*)b = v;
    u8 t0 = b[0];
    u8 t3 = b[3];
    u8 t1 = b[1];
    u8 t2 = b[2];
    b[0] = t3;
    b[3] = t0;
    b[1] = t2;
    b[2] = t1;
    return *(u32*)b;
}

// Appends a 16-byte slot to a 0x40-entry ring buffer in q (head index at headOff, tail index at
// tailOff, slots at dataOff). Advances the tail when the head catches up. Returns the new slot.
static inline u8* RingPush(u8* q, u32 headOff, u32 tailOff, u32 dataOff) {
    u32 h = *(u32*)(q + headOff);
    u32 nh = h + 1;
    *(u32*)(q + headOff) = nh;
    u8* e = q + h * 0x10 + dataOff;
    if (nh == 0x40) *(u32*)(q + headOff) = 0;
    u32 t = *(u32*)(q + tailOff);
    if (*(u32*)(q + headOff) == t) {
        u32 nt = t + 1;
        *(u32*)(q + tailOff) = nt;
        if (nt == 0x40) *(u32*)(q + tailOff) = 0;
    }
    return e;
}

// Returns the effect-pool record for a handle (low byte = index, high byte = generation), or NULL.
static u8* PoolRecord(u16 h) {
    u8 idx = (u8)h;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return gTaskTable + ((u32)idx << 7);
    return NULL;
}

// Runs the per-record callback (slot +0x6C) once with a zero time step, as the effect pool does when it
// finishes a chain: marks the record running (0x40), calls it, then marks it done (0x80).
static void RunPoolRecord(u8* cur, f32 z) {
    typedef s32 (*StepFn)(u8*, s32, f32);
    cur[0x7F] = 0x40;
    if (*(void**)(cur + 0x6C) != NULL) {
        *(f32*)(cur + 0x70) = *(f32*)(cur + 0x70) + z;
        cur[0x7E] = (u8)(*(StepFn*)(cur + 0x6C))(cur, *(s32*)(cur + 0x68), z);
    }
    cur[0x7F] = 0x80;
}

extern "C" {
// Writes one 0x20-byte pair of vertices: color word (0xFF000000 as stored, then the byte-reversed
// 0x000000FF) at +0 and +0x10.
static inline void WaveColors(u8* v) {
    *(u32*)(v + 0x0) = 0xFF000000u;
    *(u32*)(v + 0x0) = 0x000000FFu;
    *(u32*)(v + 0x10) = 0xFF000000u;
    *(u32*)(v + 0x10) = 0x000000FFu;
}
}

static inline s32 ClampByteS(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

// Colour table ramp: out[i] = tbl[i] * wOrig + tbl[idx] * wShift, per byte channel, where
// idx = clamp(round(offset + i * scale), 0, 255). The result is packed back to bytes (truncated).
static inline void RampColourTable(const u32* tbl, u32* out, f32 offset, f32 scale, f32 wShift,
                                   f32 wOrig) {
    for (s32 i = 0; i < 0x100; i++) {
        s32 idx = ClampByteS((s32)lrintf(offset + (f32)i * scale));
        u32 a = tbl[i];
        u32 b = tbl[idx];
        u32 packed = 0;
        for (s32 j = 0; j < 4; j++) {
            f32 ca = 0.003921569f * (f32)((a >> (8 * j)) & 0xFF);
            f32 cb = 0.003921569f * (f32)((b >> (8 * j)) & 0xFF);
            f32 m = ca * wOrig + cb * wShift;
            packed |= (u32)ClampByteS((s32)(255.0f * m)) << (8 * j);
        }
        out[i] = packed;
    }
}

// Triangle edge test for fn_8016CD60: p, q, other are sphere-relative vertices. Takes the
// foot of the perpendicular from the sphere centre onto line p-q (as the offset perp from p);
// true when that point is outside the sphere and the third vertex lies beyond it.
static bool EdgeRejects(const f32* p, const f32* q, const f32* other, f32 r2) {
    f32 ex = q[0] - p[0];
    f32 ey = q[1] - p[1];
    f32 ez = q[2] - p[2];
    f32 len2 = ez * ez + (ex * ex + ey * ey);
    f32 t = (ez * p[2] + (ex * p[0] + ey * p[1])) / len2;
    f32 px = p[0] - ex * t;
    f32 py = p[1] - ey * t;
    f32 pz = p[2] - ez * t;
    f32 d = pz * pz + (px * px + py * py);
    if (d > r2) {
        f32 o = pz * other[2] + (px * other[0] + py * other[1]);
        if (d < o) return true;
    }
    return false;
}

// Animation slots are addressed by a 16-bit handle: low byte = table index (0xFF = invalid),
// high byte = generation (0 = invalid). Returns the 0x80-byte entry or NULL.
static inline u8* SlotFromHandle(u16 h) {
    u32 idx = h & 0xFF;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return gTaskTable + (idx << 7);
    return NULL;
}

// Node of the 0x80-byte table at gTaskTable named by a packed id (low byte index, byte 1 != 0
// and low byte < 0xFF means valid).
static inline u8* NodeFromId(u16 h) {
    u32 lo = h & 0xFF;
    if (lo < 0xFF && ((h >> 8) & 0xFF) != 0) return gTaskTable + lo * 0x80;
    return NULL;
}

// Runs a node's update callback once (state 0x40 -> 0x80).
static inline void NodeRun(u8* n) {
    typedef s32 (*NodeFn)(u8*, s32, f32);
    *(u8*)(n + 0x7F) = 0x40;
    if (*(void**)(n + 0x6C) != NULL) {
        *(f32*)(n + 0x70) = *(f32*)(n + 0x70) + 0.0f;
        *(u8*)(n + 0x7E) = (u8)(*(NodeFn*)(n + 0x6C))(n, *(s32*)(n + 0x68), 0.0f);
    }
    *(u8*)(n + 0x7F) = 0x80;
}

extern "C" {
// 0x8000C380
void fn_8000C380(void) {
    u8* obj;
    u8* p;
    u8* v5;
    u8* v4;

    obj = gGameSession + 0x20;
    *(f32*)(lbl_803C4258 + 0x0) = lbl_805FC630;
    *(f32*)(lbl_803C4258 + 0x4) = lbl_805FC660;
    *(f32*)(lbl_803C4258 + 0x8) = lbl_805FC630;
    fn_80121494(obj + 0x10, lbl_803C4258, lbl_805FC630);
    __register_global_object(obj, (void (*)(void*))fn_8000C41C, gGameSession);
    p = gGameSession + 0x1680;
    v5 = p + 0xC0;
    v4 = p + 0x120;
    do {
        v5 += 0x10;
    } while (v5 < v4);
    do {
        v4 += 0xC;
    } while (v4 < gGameSession + 0x1680 + 0x180);
}

// 0x800130E8
// Per-frame update of a scripted character while its record in the game table is active: copies
// the saved state, snaps to the path waypoint, advances the path counter, and fires the combat /
// junction teleport hooks. Always returns 1.
s32 fn_800130E8(u8* self, s32 a, s32 b) {
    s32 idx = *(s32*)(gGame + 0xFDC);
    if (*(u32*)(*(u8**)(self + 0x4) + 0x1C) & 0x10) {
        if (*(void**)(self + 0x2C) == *(void**)(gGame + 0x10000 + idx * 4 - 0x5738)) {
            void* path;
            fn_80053550(self, *(s32*)(gGame + 0x10000 + idx * 4 - 0x54B8));
            memcpy(self + 0x87C, gGame + 0x10000 + idx * 0x1C - 0x56E8, 0x1C);
            path = *(void**)(self + 0xA00);
            if (path != NULL) {
                Vec3* p;
                u8* pos;
                Vec3 dir;
                if (PathAtWaypoint((PathFollower*)path)) PathSetMoving((PathFollower*)*(void**)(self + 0xA00), 0);
                p = PathGetPosition((PathFollower*)*(void**)(self + 0xA00));
                pos = *(u8**)(self + 0x4);
                *(f32*)(pos + 0x0) = p->x;
                *(f32*)(pos + 0x4) = p->y;
                *(f32*)(pos + 0x8) = p->z;
                dir = PathGetDirection((PathFollower*)*(void**)(self + 0xA00));
                CharacterFaceDirection((Character*)self, &dir, 1);
            }
            path = *(void**)(self + 0xA00);
            if (path != NULL && !PathAtWaypoint((PathFollower*)path)) {
                if (*(u8*)(self + 0x894) == 0) {
                    *(s32*)(self + 0x88C) = *(s32*)(self + 0x88C) + 1;
                } else {
                    s32 v = *(s32*)(self + 0x88C) - 1;
                    *(s32*)(self + 0x88C) = v;
                    if (v < 0) {
                        s32 k = *(s32*)(self + 0x880);
                        if (k == 0) {
                            *(s32*)(self + 0x88C) = *(s32*)(self + 0x890) - 1;
                        } else if ((u32)(k - 1) <= 1u) {
                            *(s32*)(self + 0x88C) = 0;
                        }
                    }
                }
            }
            if (*(u32*)(*(u8**)(self + 0x4) + 0x1C) & 0x2000) {
                u32 fl = *(u32*)(*(u8**)(self + 0x4) + 0x20);
                if (!(fl & 0x80) &&
                    (*(void**)(self + 0x2C) != *(void**)(gSaveSystem + 0x130) || *(s32*)(gSaveSystem + 0x138) == 2) &&
                    (fl & 0x800) && (*(CheckFn*)(*(u8**)self + 0xF0))(self) == 0) {
                    CharacterSetMonster(self, gGame + 0x10000 + idx * 0x13C - 0x5468);
                }
                if ((void*)self == *(void**)(gGame + 0x10000 - 0x29EC) && *(s32*)(gSaveSystem + 0x138) == 2) {
                    u32 j = PathFindNextStop(*(void**)(self + 0xA00), 0);
                    if (j != 0) TeleportPlayerToJunction(j);
                }
            }
            *(s32*)(gGame + 0xFDC) = *(s32*)(gGame + 0xFDC) + 1;
            *(u32*)(*(u8**)(self + 0x4) + 0x20) &= 0xFFDFFFFFu;
        }
    }
    return 1;
}
}

// 0x8010F784
extern "C" void fn_8010F784(s32 a3) { fn_8000B6A0(gScriptCtx, a3); }

// 0x8010FA48
extern "C" void fn_8010FA48(void) {}

// 0x8012AAD8
extern "C" void fn_8012AAD8(void*) {
    if (gWorldDrawEnabled != 0) return;
    gWorldDrawEnabled = 1;
    fn_8010FA48();
}

extern "C" {
// 0x80156F40
// Sets the flag word lbl_80404040[index] to 1.
void fn_80156F40(s32 index) {
    lbl_80404040[index] = 1;
}

// 0x80156F58
// Clears the flag word lbl_80404040[index].
void fn_80156F58(s32 index) {
    lbl_80404040[index] = 0;
}

// 0x8015ECA8
// Copies the fade object's saved settings block (0x00..0x78, with its two flag bytes) into the
// working copy at +0xA0.., and 9 floats from +0x7C into +0x11C; +0x9C also goes to +0x13C.
void fn_8015ECA8(u8* p) {
    for (s32 i = 0; i < 8; i++) {
        *(f32*)(p + 0x11C + i * 4) = *(f32*)(p + 0x7C + i * 4);
    }
    f32 last = *(f32*)(p + 0x9C);
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 30; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x13C) = last;
}
}

// 0x8015EF5C
// Returns the float at +0x14C.
extern "C" f32 fn_8015EF5C(u8* a3) {
    return *(f32*)(a3 + 0x14C);
}

extern "C" {
// 0x80161810
// Raises the wave mesh vertices (0x12 rows of 0x20 points, xyz+scale from the temp buffer
// returned by Rend_BuildScreenGrid) by sqrt(height * 0.015) for every cell with positive height.
void WaterFx_RaiseMesh(u8* arg0) {
    f32* v;
    s32 i, j;

    v = (f32*)Rend_BuildScreenGrid(*(s32*)(arg0 + 0x3604) == 0);
    *(s32*)(arg0 + 0x3604) = 1;
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 0x20; j++) {
            s16 h = *(s16*)(arg0 + i * 0x44 + j * 2 + *(s32*)(arg0 + 0x40B8) * 0x550 + 0x365E);
            if (h > 0) {
                f32 w = v[2];
                f32 x = v[0] / w;
                f32 y = v[1] / w;
                f32 add = (f32)h * lbl_805FF360;
                f32 s;

                if (add <= 0.0f) {
                    add = 0.0f;
                } else {
                    add = sqrtf(add);
                }
                s = w + add;
                v[0] = x * s;
                v[1] = y * s;
                v[2] = s;
            }
            v += 3;
        }
    }
    fn_80156CD8();
}

// 0x80161BAC
// Draws the four edge strips of the wave mesh border into the temp buffer (each a list of 0x20
// or 0x12 vertex pairs from the xyz+w points of Rend_BuildScreenGrid), submitting each with
// Rend_DrawColoredVertices(0x98, n, buf), then closes the GX state bracket (0x61 register writes).
void WaterFx_DrawBorder(u8* arg0) {
    u8* pts;
    u8* out;
    u8* src;
    s32 i;

    (void)arg0;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000001;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x41000000;

    pts = Rend_BuildScreenGrid(0);

    // Strip 1: 0x20 points from the start.
    if (sRendDLBytesLeft < 0x400) {
        Rend_ReserveDLBytes(0x400);
    }
    out = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += 0x400;
    sRendDLBytesLeft -= 0x400;
    src = pts;
    for (i = 0; i < 0x20; i++) {
        f32 x = *(f32*)(src + 0) / *(f32*)(src + 8);
        f32 y = *(f32*)(src + 4) / *(f32*)(src + 8);
        f32 e = (i == 0) ? lbl_805FF328 : (i == 0x1F) ? lbl_805FF2C4 : x;
        u8* v = out + i * 0x20;

        src += 0xC;
        *(f32*)(v + 0x4) = e;
        *(f32*)(v + 0x8) = lbl_805FF2C4;
        *(f32*)(v + 0xC) = lbl_805FF328;
        *(f32*)(v + 0x14) = x;
        *(f32*)(v + 0x18) = y;
        *(f32*)(v + 0x1C) = lbl_805FF328;
        WaveColors(v);
    }
    Rend_DrawColoredVertices(0x98, 0x40, out);

    // Strip 2: 0x12 points, stride 0x180, from the start.
    if (sRendDLBytesLeft < 0x240) {
        Rend_ReserveDLBytes(0x240);
    }
    out = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += 0x240;
    sRendDLBytesLeft -= 0x240;
    src = pts;
    for (i = 0; i < 0x12; i++) {
        f32 x = *(f32*)(src + 0) / *(f32*)(src + 8);
        f32 y = *(f32*)(src + 4) / *(f32*)(src + 8);
        f32 e = (i == 0) ? lbl_805FF2C4 : (i == 0x11) ? lbl_805FF328 : y;
        u8* v = out + i * 0x20;

        src += 0x180;
        *(f32*)(v + 0x14) = lbl_805FF328;
        *(f32*)(v + 0x18) = e;
        *(f32*)(v + 0x1C) = lbl_805FF328;
        *(f32*)(v + 0x4) = x;
        *(f32*)(v + 0x8) = y;
        *(f32*)(v + 0xC) = lbl_805FF328;
        WaveColors(v);
    }
    Rend_DrawColoredVertices(0x98, 0x24, out);

    // Strip 3: 0x12 points, stride 0x180, starting at +0x174.
    if (sRendDLBytesLeft < 0x240) {
        Rend_ReserveDLBytes(0x240);
    }
    out = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += 0x240;
    sRendDLBytesLeft -= 0x240;
    src = pts + 0x174;
    for (i = 0; i < 0x12; i++) {
        f32 x = *(f32*)(src + 0) / *(f32*)(src + 8);
        f32 y = *(f32*)(src + 4) / *(f32*)(src + 8);
        f32 e = (i == 0) ? lbl_805FF2C4 : (i == 0x11) ? lbl_805FF328 : y;
        u8* v = out + i * 0x20;

        src += 0x180;
        *(f32*)(v + 0x4) = lbl_805FF2C4;
        *(f32*)(v + 0x8) = e;
        *(f32*)(v + 0xC) = lbl_805FF328;
        *(f32*)(v + 0x14) = x;
        *(f32*)(v + 0x18) = y;
        *(f32*)(v + 0x1C) = lbl_805FF328;
        WaveColors(v);
    }
    Rend_DrawColoredVertices(0x98, 0x24, out);

    // Strip 4: 0x20 points starting at +0x1980.
    if (sRendDLBytesLeft < 0x400) {
        Rend_ReserveDLBytes(0x400);
    }
    out = sRendDLCursor + sRendDLCapacity;
    sRendDLCapacity += 0x400;
    sRendDLBytesLeft -= 0x400;
    src = pts + 0x1980;
    for (i = 0; i < 0x20; i++) {
        f32 x = *(f32*)(src + 0) / *(f32*)(src + 8);
        f32 y = *(f32*)(src + 4) / *(f32*)(src + 8);
        f32 e = (i == 0) ? lbl_805FF328 : (i == 0x1F) ? lbl_805FF2C4 : x;
        u8* v = out + i * 0x20;

        src += 0xC;
        *(f32*)(v + 0x14) = e;
        *(f32*)(v + 0x18) = lbl_805FF328;
        *(f32*)(v + 0x1C) = lbl_805FF328;
        *(f32*)(v + 0x4) = x;
        *(f32*)(v + 0x8) = y;
        *(f32*)(v + 0xC) = lbl_805FF328;
        WaveColors(v);
    }
    Rend_DrawColoredVertices(0x98, 0x40, out);

    fn_80156CD8();
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000001;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x41000001;
}

// 0x80165EF0
// Emits a GX command pair and, when the record at arg1 is visible and its +0x20 value lies in
// (-1, 1), appends one 0xA8-vertex primitive to the open display list.
void fn_80165EF0(u8* arg0, u8* arg1) {
    if (*(f32*)(arg1 + 0x10) > lbl_805FF47C) {
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xFE000FE0;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0x41000420;

        f32 a = *(f32*)(arg1 + 0x20);
        if (a > lbl_805FF488 && a < lbl_805FF458) {
            s32 alpha = (s32)(lbl_805FF48C * *(f32*)(arg1 + 0x4) * *(f32*)(arg1 + 0x24));
            if (sRendDLBytesLeft < 0x20) {
                Rend_ReserveDLBytes(0x20);
            }
            s32 base = sRendDLCapacity;
            s32 color = (s32)(0xFFFFFF00u | ((u32)alpha & 0xFFu));
            sRendDLCapacity = base + 0x20;
            u8* v = sRendDLCursor + base;
            sRendDLBytesLeft -= 0x20;
            *(f32*)(v + 0x4) = a;
            *(f32*)(v + 0x8) = lbl_805FF458;
            *(f32*)(v + 0xC) = lbl_805FF488;
            *(s32*)(v + 0x0) = color;
            *(f32*)(v + 0x14) = *(f32*)(arg1 + 0x20);
            *(f32*)(v + 0x18) = lbl_805FF488;
            *(f32*)(v + 0x1C) = lbl_805FF488;
            *(s32*)(v + 0x10) = color;
            Rend_DrawColoredVertices(0xA8, 2, v);
        }

        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xFE000FE0;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0x410004A0;
    }
}

// 0x80166FC4
// Colour grading: blends each of the three 256-entry colour tables (ColorTable_FillRamp 0..2) towards a
// shifted copy of itself (index shifted by offset + i * arg1[8/0xC/0x10]) by arg1[0x18] / arg1[0],
// writes the result back into the tables and re-applies them via fn_80157320.
void ColorGrade_Apply(u8* arg0, u8* arg1) {
    u32 out0[0x100];
    u32 out1[0x100];
    u32 out2[0x100];

    if (!(*(f32*)(arg1 + 0x18) > 0.0f)) return;

    u32* t0 = ColorTable_FillRamp(0, 0);
    u32* t1 = ColorTable_FillRamp(1, 0);
    u32* t2 = ColorTable_FillRamp(2, 0);
    f32 wShift = *(f32*)(arg1 + 0x18) / *(f32*)(arg1 + 0x0);
    f32 wOrig = 1.0f - wShift;
    f32 offset = *(f32*)(arg1 + 0x4) * (255.0f * fn_8015EF5C(gLightFogSettings));

    RampColourTable(t0, out0, offset, *(f32*)(arg1 + 0x8), wShift, wOrig);
    RampColourTable(t1, out1, offset, *(f32*)(arg1 + 0xC), wShift, wOrig);
    RampColourTable(t2, out2, offset, *(f32*)(arg1 + 0x10), wShift, wOrig);

    for (s32 i = 0; i < 0x100; i++) {
        t0[i] = out0[i];
        t1[i] = out1[i];
        t2[i] = out2[i];
    }
    fn_80157320();
    fn_80157320();
    fn_80157320();
}
}

// 0x8016C28C
extern "C" void fn_8016C28C(void*, void*) {}

extern "C" {
// 0x8016CBC4
// Sphere (centre at +0, radius at +0xC) vs box (arg1 = min corner side, arg2 = max corner side):
// 1 when the squared distance from the centre to the box does not exceed radius squared.
s32 fn_8016CBC4(u8* arg0, u8* arg1, u8* arg2) {
    f32 zero = lbl_805FF5C0;
    f32 cx = *(f32*)(arg0 + 0x0);
    f32 cy = *(f32*)(arg0 + 0x4);
    f32 cz = *(f32*)(arg0 + 0x8);
    f32 ax = *(f32*)(arg1 + 0x0) - cx;
    f32 ay = *(f32*)(arg1 + 0x4) - cy;
    f32 az = *(f32*)(arg1 + 0x8) - cz;
    f32 bx = cx - *(f32*)(arg2 + 0x0);
    f32 by = cy - *(f32*)(arg2 + 0x4);
    f32 bz = cz - *(f32*)(arg2 + 0x8);
    f32 r;
    f32 d1;
    f32 d2;

    if (!(ax > zero)) ax = zero;
    if (!(ay > zero)) ay = zero;
    if (!(az > zero)) az = zero;
    if (!(bx > zero)) bx = zero;
    if (!(by > zero)) by = zero;
    if (!(bz > zero)) bz = zero;

    r = *(f32*)(arg0 + 0xC);
    d1 = (az * az) + ((ax * ax) + (ay * ay));
    d2 = (bz * bz) + ((bx * bx) + (by * by));
    return (r * r) >= (d1 + d2);
}

// 0x8016CD60
// Sphere (centre arg0[0..2], radius arg0[3]) against triangle arg1/arg2/arg3. On a hit stores the
// travel fraction (-dist / radius) in *t, the triangle normal in normal, and returns 1.
s32 fn_8016CD60(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32* t, u8* normal) {
    f32 cx = *(f32*)(arg0 + 0x0);
    f32 cy = *(f32*)(arg0 + 0x4);
    f32 cz = *(f32*)(arg0 + 0x8);
    f32 r = *(f32*)(arg0 + 0xC);
    f32 v1x = *(f32*)(arg1 + 0x0), v1y = *(f32*)(arg1 + 0x4), v1z = *(f32*)(arg1 + 0x8);
    f32 v2x = *(f32*)(arg2 + 0x0), v2y = *(f32*)(arg2 + 0x4), v2z = *(f32*)(arg2 + 0x8);
    f32 v3x = *(f32*)(arg3 + 0x0), v3y = *(f32*)(arg3 + 0x4), v3z = *(f32*)(arg3 + 0x8);

    // Vertices relative to the sphere centre.
    f32 A[3] = {v1x - cx, v1y - cy, v1z - cz};
    f32 B[3] = {v2x - cx, v2y - cy, v2z - cz};
    f32 C[3] = {v3x - cx, v3y - cy, v3z - cz};
    // Triangle edges v2-v1 and v3-v1.
    f32 ux = v2x - v1x, uy = v2y - v1y, uz = v2z - v1z;
    f32 wx = v3x - v1x, wy = v3y - v1y, wz = v3z - v1z;

    // Bounding box of the triangle against the sphere's cube.
    f32 minx = (A[0] < B[0]) ? A[0] : B[0];
    f32 miny = (A[1] < B[1]) ? A[1] : B[1];
    f32 minz = (A[2] < B[2]) ? A[2] : B[2];
    f32 maxx = (A[0] > B[0]) ? A[0] : B[0];
    f32 maxy = (A[1] > B[1]) ? A[1] : B[1];
    f32 maxz = (A[2] > B[2]) ? A[2] : B[2];
    minx = (minx < C[0]) ? minx : C[0];
    miny = (miny < C[1]) ? miny : C[1];
    minz = (minz < C[2]) ? minz : C[2];
    maxx = (maxx > C[0]) ? maxx : C[0];
    maxy = (maxy > C[1]) ? maxy : C[1];
    maxz = (maxz > C[2]) ? maxz : C[2];
    f32 negr = -r;
    if (!(minx < r && miny < r && minz < r)) return 0;
    if (!(maxx >= negr && maxy >= negr && maxz >= negr)) return 0;

    // Triangle normal = u x w, normalised (zero if degenerate).
    f32 nx0 = uy * wz - uz * wy;
    f32 ny0 = uz * wx - ux * wz;
    f32 nz0 = ux * wy - uy * wx;
    f32 nlen2 = nz0 * nz0 + (nx0 * nx0 + ny0 * ny0);
    f32 nx, ny, nz;
    if (nlen2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 inv = (f32)(1.0 / sqrt((f64)nlen2));  // original: frsqrte with two Newton steps
        nx = nx0 * inv;
        ny = ny0 * inv;
        nz = nz0 * inv;
    }
    *(f32*)(normal + 0x0) = nx;
    *(f32*)(normal + 0x4) = ny;
    *(f32*)(normal + 0x8) = nz;
    if (nx == 0.0f && ny == 0.0f && nz == 0.0f) return 0;

    // Signed distance of the centre from the triangle plane.
    f32 dist = A[2] * nz + (A[0] * nx + A[1] * ny);
    if (!(dist <= r && dist >= negr)) return 0;

    f32 r2 = r * r;
    f32 dA = A[2] * A[2] + (A[0] * A[0] + A[1] * A[1]);
    f32 dB = B[2] * B[2] + (B[0] * B[0] + B[1] * B[1]);
    f32 dC = C[2] * C[2] + (C[0] * C[0] + C[1] * C[1]);
    if (dA > r2 && dB > r2 && dC > r2) {
        // All three vertices are outside the sphere: check the nearest vertex region, then edges.
        if (dA < dB) {
            if (dC < dA) {
                f32 ca = C[2] * A[2] + (C[0] * A[0] + C[1] * A[1]);
                if (ca > dC) {
                    f32 cb = C[2] * B[2] + (C[0] * B[0] + C[1] * B[1]);
                    if (cb > dC) return 0;
                }
            } else {
                f32 ab = A[2] * B[2] + (A[0] * B[0] + A[1] * B[1]);
                if (ab > dA) {
                    f32 ac = A[2] * C[2] + (A[0] * C[0] + A[1] * C[1]);
                    if (ac > dA) return 0;
                }
            }
        } else {
            if (dC < dB) {
                f32 ca = C[2] * A[2] + (C[0] * A[0] + C[1] * A[1]);
                if (ca > dC) {
                    f32 cb = C[2] * B[2] + (C[0] * B[0] + C[1] * B[1]);
                    if (cb > dC) return 0;
                }
            } else {
                f32 ba = B[2] * A[2] + (B[0] * A[0] + B[1] * A[1]);
                if (ba > dB) {
                    f32 bc = B[2] * C[2] + (B[0] * C[0] + B[1] * C[1]);
                    if (bc > dB) return 0;
                }
            }
        }
        if (EdgeRejects(A, B, C, r2)) return 0;
        if (EdgeRejects(B, C, A, r2)) return 0;
        if (EdgeRejects(C, A, B, r2)) return 0;
    }
    *t = (-dist) / r;
    return 1;
}
}

// 0x8016D814
extern "C" void fn_8016D814(void*) {}

extern "C" {
// 0x801BA2FC
// Pushes an event on the third queue in q when the session is active (or the id is 0x6C938971)
// and a sender is given.
void EventSendTo(u8* q, u8* sender, void* unused, u32 id, s32 a4, s32 a5) {
    (void)unused;
    if ((NetDriver_IsServerOrOffline() != 0 || id == 0x6C938971u) && sender != NULL) {
        u8* e = RingPush(q, 0x414, 0x410, 0x41C);
        if (e != NULL) {
            *(u8**)(e + 0x0) = sender;
            *(u32*)(e + 0x4) = id;
            *(s32*)(e + 0x8) = a4;
            *(s32*)(e + 0xC) = a5;
        }
    }
}

// 0x801BB338
// Same as fn_80174A24 but at offset +8.
void fn_801BB338(u8* p, u32 v) {
    u32 s = (v << 24) | ((v & 0xFF00u) << 8) | ((v >> 8) & 0xFF00u) | (v >> 24);
    *(u32*)(p + 0x8) = v;
    *(u32*)(p + 0x8) = s;
}

// 0x801BC970
// Recursive midpoint displacement of the lightning path (points stride 0xC from +0x4C): the middle
// point between a1 and a2 is offset randomly (amplitude shrinks by half per level), clamped to the
// bolt radius, then recursed on both halves. farg0 is the current amplitude scale.
void Lightning_DisplacePath(u8* arg0, s32 arg1, s32 arg2, f32 farg0) {
    s32 n = arg2 - arg1;
    s32 mid = arg1 + ((s32)((u32)n >> 31) + n >> 1);
    if (n > 1) {
        f32 scale = farg0 * *(f32*)(arg0 + 0x34);
        u8* p1 = arg0 + arg1 * 0xC;
        u8* p2 = arg0 + arg2 * 0xC;
        f32 amp = scale * *(f32*)(*(u8**)arg0 + 0x4C);
        f32 hx = (*(f32*)(p1 + 0x4C) + *(f32*)(p2 + 0x4C)) * 0.5f;
        f32 hy = (*(f32*)(p1 + 0x50) + *(f32*)(p2 + 0x50)) * 0.5f;
        f32 hz = (*(f32*)(p1 + 0x54) + *(f32*)(p2 + 0x54)) * 0.5f;
        f32 rx = amp * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - amp;
        f32 ry = amp * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - amp;
        f32 rz = amp * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - amp;
        u8* pm = arg0 + mid * 0xC;
        f32 x = *(f32*)(pm + 0x4C) + rx;
        f32 y = *(f32*)(pm + 0x50) + ry;
        f32 z = *(f32*)(pm + 0x54) + rz;
        x -= hx;
        y -= hy;
        z -= hz;
        f32 lo = -scale;
        x = ClampPair(x, lo, scale);
        y = ClampPair(y, lo, scale);
        z = ClampPair(z, lo, scale);
        *(f32*)(pm + 0x4C) = x + hx;
        *(f32*)(pm + 0x50) = y + hy;
        *(f32*)(pm + 0x54) = z + hz;
        if (*(s32*)(*(u8**)arg0 + 0x58) != 0) {
            u32 cnt = *(u32*)(arg0 + 0x38);
            u8* last = arg0 + (cnt - 1) * 0xC;
            f32 z0 = *(f32*)(arg0 + 0x54);
            f32 dz = *(f32*)(last + 0x54) - z0;
            f32 target = z0 + ((f32)mid / (f32)cnt) * dz;
            if (*(f32*)(pm + 0x54) < target) {
                *(f32*)(pm + 0x54) = target;
            }
        }
        if (n > 2) {
            Lightning_DisplacePath(arg0, arg1, mid, 0.5f * farg0);
            Lightning_DisplacePath(arg0, mid, arg2, 0.5f * farg0);
        }
    }
}

// 0x801BD828
// Smooths a point chain (stride 0xC from +0x4C, count at +0x38): each inner point is blended by t
// with the average of two neighbouring control values (+0x40 and +0x58 sets).
void Trail_SmoothPoints(u8* obj, f32 t) {
    f32 tmp[0x190 / 4];
    f32 inv = lbl_805FFC08 - t;
    f32 half = lbl_805FFBD0;
    u8* src = obj + 0xC;
    f32* out = tmp;
    for (s32 i = 1; i < *(s32*)(obj + 0x38) - 1; i++) {
        f32 mx = (*(f32*)(src + 0x40) + *(f32*)(src + 0x58)) * half;
        f32 my = (*(f32*)(src + 0x44) + *(f32*)(src + 0x5C)) * half;
        f32 mz = (*(f32*)(src + 0x48) + *(f32*)(src + 0x60)) * half;
        out[0] = *(f32*)(src + 0x4C) * inv + mx * t;
        out[1] = *(f32*)(src + 0x50) * inv + my * t;
        out[2] = *(f32*)(src + 0x54) * inv + mz * t;
        src += 0xC;
        out += 3;
    }
    f32* in = tmp;
    u8* dst = obj + 0xC;
    for (s32 i = 1; i < *(s32*)(obj + 0x38) - 1; i++) {
        f32 a = in[0];
        f32 b = in[1];
        f32 c = in[2];
        in += 3;
        *(f32*)(dst + 0x4C) = a;
        *(f32*)(dst + 0x50) = b;
        *(f32*)(dst + 0x54) = c;
        dst += 0xC;
    }
}

// 0x801BF4B8
// Builds a two-sided ribbon along a polyline. For each of the *(u32*)(arg0+0x38) points (stored
// from +0x4C, stride 0xC) computes the normal as cross(point - origin, segment direction),
// normalises it and writes point +/- normal * halfWidth (halfWidth = *(f32*)(owner+0x54)) into the
// vertex array at *(arg0+0x48), stride 0x30: +0xC..+0x14 and +0x24..+0x2C.
void Trail_BuildRibbon(u8* arg0) {
    u8* owner = *(u8**)arg0;
    f32 half = *(f32*)(owner + 0x54);
    f32 origin[3];   // sp68
    CameraObject_GetPosition(origin, owner);

    u8* p = arg0;
    s32 off = 0;
    for (u32 i = 0; i < *(u32*)(arg0 + 0x38); i++) {
        f32 d0, d1, d2;
        if (i != 0) {
            d0 = *(f32*)(p + 0x4C) - *(f32*)(p + 0x40);
            d1 = *(f32*)(p + 0x50) - *(f32*)(p + 0x44);
            d2 = *(f32*)(p + 0x54) - *(f32*)(p + 0x48);
        } else {
            d0 = *(f32*)(p + 0x58) - *(f32*)(p + 0x4C);
            d1 = *(f32*)(p + 0x5C) - *(f32*)(p + 0x50);
            d2 = *(f32*)(p + 0x60) - *(f32*)(p + 0x54);
        }
        f32 e0 = *(f32*)(p + 0x4C) - origin[0];
        f32 e1 = *(f32*)(p + 0x50) - origin[1];
        f32 e2 = *(f32*)(p + 0x54) - origin[2];
        f32 c2 = e0 * d1 - e1 * d0;
        f32 c1 = e2 * d0 - e0 * d2;
        f32 c0 = e1 * d2 - e2 * d1;
        f32 len2 = c2 * c2 + (c0 * c0 + c1 * c1);
        f32 n0, n1, n2;
        if (len2 == 0.0f) {
            n0 = 0.0f;
            n1 = 0.0f;
            n2 = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n0 = c0 * inv;
            n1 = c1 * inv;
            n2 = c2 * inv;
        }
        f32 t0 = n0 * half;
        f32 t1 = n1 * half;
        f32 t2 = n2 * half;
        f32 px = *(f32*)(p + 0x4C);
        f32 py = *(f32*)(p + 0x50);
        f32 pz = *(f32*)(p + 0x54);
        u8* v = *(u8**)(arg0 + 0x48) + off;
        *(f32*)(v + 0xC) = px + t0;
        *(f32*)(v + 0x10) = py + t1;
        *(f32*)(v + 0x14) = pz + t2;
        p += 0xC;
        v = *(u8**)(arg0 + 0x48) + off;
        off += 0x30;
        *(f32*)(v + 0x24) = px - t0;
        *(f32*)(v + 0x28) = py - t1;
        *(f32*)(v + 0x2C) = pz - t2;
    }
}

// 0x801C3A64
// Draws the scene's two display-list groups (entries of 0x80 bytes at +0x1C, count +0x18) with
// GX BP register writes around them: entries with +0x4C == 0 walk their +0x78 list through
// TrailEffect_Draw, the others their +0x7C list through EffectBeam_Draw.
void EffectTable_Draw(u8* arg0) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x80000001u;
    ShadowDepthWrite_Disable();
    u8* ent = *(u8**)(arg0 + 0x1C);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x18); i++) {
        if (*(s32*)(ent + 0x4C) == 0) {
            u8* head = *(u8**)(*(u8**)(ent + 0x78) + 0x14);
            u8* node = head != NULL ? head + 8 : NULL;
            while (node != NULL) {
                TrailEffect_Draw(node);
                u8* next = *(u8**)(node - 4);
                node = next != NULL ? next + 8 : NULL;
            }
        }
        ent += 0x80;
    }
    ent = *(u8**)(arg0 + 0x1C);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x18); i++) {
        if (*(s32*)(ent + 0x4C) != 0) {
            u8* head = *(u8**)(*(u8**)(ent + 0x7C) + 0x14);
            u8* node = head != NULL ? head + 8 : NULL;
            while (node != NULL) {
                EffectBeam_Draw(node);
                u8* next = *(u8**)(node - 4);
                node = next != NULL ? next + 8 : NULL;
            }
        }
        ent += 0x80;
    }
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x410004A0u;
    gGXShadowFlags |= 8;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x80000005u;
    ShadowDepthWrite_Enable();
}

// 0x801C4338
// Draws a trail/ribbon node as a vertex strip. For flag 0x4 first spreads the u coordinates
// along the strip; sets up the textured line state from the node def (texture record at
// def+0x6C, image at def+0x70) or switches it off when there is none, then copies pairs of
// 0x18-byte point records (position, optional sine wobble on z) into the vertex buffer and
// submits them.
void TrailEffect_Draw(u8* arg0) {
    u32 flags = *(u32*)(arg0 + 0x4);
    if (!(flags & 1)) return;
    u32 count = *(u32*)(arg0 + 0x8);
    if (count < 4) return;

    if (flags & 4) {
        f32 step = *(f32*)(*(u8**)arg0 + 0x38) / (f32)count;
        u32 i = 0;
        u32 off = 0;
        while (i < *(u32*)(arg0 + 0x8)) {
            u8* e = arg0 + off;
            off += 0x30;
            *(f32*)(e + 0xC) = (f32)i * step;
            *(f32*)(e + 0x24) = (f32)i * step;
            i += 2;
        }
    }
    fn_801CA7B0(*(u32*)(*(u8**)arg0 + 0x74));
    GxBpWrite(0xFE00000F);
    GxBpWrite(0x80000001);

    u8* def = *(u8**)arg0;
    u8* tex = *(u8**)(def + 0x6C);
    u8* f = *(u8**)(def + 0x70);
    u8 hasTex = *(u8*)(tex + 0x6);
    if (hasTex != 0 && f != NULL) {
        if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
            Rend_NextDisplayList();
        }
        if (!(gGXShadowFlags & 2)) {
            gGXShadowFlags = gGXShadowFlags | 2;
            GxLineStateOn((gGXShadowFlags & 1) != 0);
        }
        GxBpWrite(0xFE000060);
        GxBpWrite(((u32)*(u8*)(f + 0x16) << 5) | 0x80000000u);
        if ((u32)gCachedTexImageAddr[0] != *(u32*)(f + 0x1C) || gCachedTlutIndex[0] != 0) {
            gTextureLoadCounter = gTextureLoadCounter + 1;
            gCachedTexImageAddr[0] = *(s32*)(f + 0x1C);
            gCachedTlutIndex[0] = 0;
            u32 cfg = (*(u32*)gTexFormatTable);
            u8 texIdx = *(u8*)(f + 0x17);
            s32 second = *(s32*)(lbl_80348A10 + texIdx * 0x20);
            GxBpWrite((((u32)*(u8*)(f + 0x13) - 1) & 0xF) << 12 | 0x84000000u);
            GxBpWrite(((u32)*(u16*)(f + 0x8) - 1) | (((u32)*(u16*)(f + 0xA) - 1) << 10) |
                      ((u32)*(u8*)(f + 0x14) << 20) | 0x88000000u);
            GxBpWrite((*(u32*)(gTexAddressTable + texIdx * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
            if (second >= 0) {
                GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
            } else {
                GxBpWrite(0x90000000u);
            }
            GxBpWrite(((*(u32*)(f + 0x1C) >> 5) & 0xFFFFFF) | 0x94000000u);
            if (*(u8*)(f + 0x11) != 0) {
                u32 g = (cfg >> 9) & 0x3FF;
                GxBpWrite(((g | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(f + 0x15) << 10) & 0x3FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
                GxBpWrite(((*(u32*)(f + 0x20) >> 5) & 0xFFFFFF) | 0x64000000u);
                GxBpWrite(((g | 0x65000000u) & ~0x1FC00u) |
                          ((((s32)*(u8*)(f + 0x11) >> 1) << 10) & 0x1FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
            }
        }
        GxBpWrite(((u32)*(u16*)(f + 0x8) - 1) | 0x30000000u);
        GxBpWrite(((u32)*(u16*)(f + 0xA) - 1) | 0x31000000u);
    } else if (gGXShadowFlags & 2) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & ~2;
        GxLineStateOff((old & 1) != 0);
    }

    ShadowDepthWrite_Disable();
    Rend_LoadIdentityMatrix();
    gGXShadowFlags = gGXShadowFlags & ~8;
    GxBpWrite(0xFE00C000);
    GxBpWrite(0);

    count = *(u32*)(arg0 + 0x8);
    s32 pairs = (s32)(count >> 1);
    s32 size = (s32)((((count & ~1u) * 0x18) + 0x1F) & ~0x1Fu);
    if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
    s32 pos = sRendDLCapacity;
    u8* dst = sRendDLCursor + pos;
    sRendDLCapacity = pos + size;
    sRendDLBytesLeft = sRendDLBytesLeft - size;

    u8* src = arg0 + 0xC;
    u8* d = dst;
    for (s32 k = 0; k < pairs; k++) {
        u8* p = src;
        for (u32 j = 0; j < 2; j++) {
            *(u32*)(d + 0xC) = *(u32*)(p + 0x8);
            *(f32*)(d + 0x10) = *(f32*)(p + 0x0);
            *(f32*)(d + 0x14) = *(f32*)(p + 0x4);
            u8* cdef = *(u8**)arg0;
            f32 z;
            if (*(s32*)(cdef + 0x54) != 0 && k < pairs - 1) {
                f32 phase = 0.011111111f * (360.0f * *(f32*)(arg0 + 0x394)) + (f32)k * *(f32*)(cdef + 0x60);
                f32 s = sinf(1.5707964f * phase);
                z = *(f32*)(p + 0x14) + *(f32*)(*(u8**)arg0 + 0x58) * s;
            } else {
                z = *(f32*)(p + 0x14);
            }
            *(f32*)(d + 0x0) = *(f32*)(p + 0xC);
            *(f32*)(d + 0x4) = *(f32*)(p + 0x10);
            *(f32*)(d + 0x8) = z;
            p += 0x18;
            d += 0x18;
        }
        src += 0x30;
    }
    Rend_DrawPointStrip(dst, pairs);
    gGXShadowFlags = gGXShadowFlags | 8;
    GxBpWrite(0xFE00C000);
    GxBpWrite((u32)gGXCopyFilter << 14);
    ShadowDepthWrite_Disable();
    GxBpWrite(0xFE00000F);
    GxBpWrite(0x80000005);
}

// Per-frame update of a trail/ribbon effect (arg0) by dt (farg0): ages the 32 per-segment
// timers, fades the vertex alpha bytes, scrolls the texture coordinates and applies drift.
// 0x801C5444
void TrailEffectUpdate(u8* arg0, f32 farg0) {
    u8* def = *(u8**)arg0;
    if (*(s32*)(def + 0x54) != 0) {
        f32 v = *(f32*)(arg0 + 0x394) - farg0 * *(f32*)(def + 0x5C);
        *(f32*)(arg0 + 0x394) = v;
        if (v <= 0.0f) {
            *(f32*)(arg0 + 0x394) = v + 1.0f;
        }
    }
    def = *(u8**)arg0;
    if (*(u8*)(*(u8**)(def + 0x6C) + 0x5) != 0) return;

    f32 age = *(f32*)(arg0 + 0x390) - farg0;
    *(f32*)(arg0 + 0x390) = age;
    f32 lim = -*(f32*)(def + 0x50);
    if (age <= lim) {
        *(f32*)(arg0 + 0x390) = lim;
    }

    def = *(u8**)arg0;
    f32 decay;
    if (*(u8*)(*(u8**)(def + 0x6C) + 0x1) != 0) {
        decay = 0.0625f * (farg0 * (f32) * (u32*)(def + 0x2C));
    } else {
        decay = farg0 * (f32) * (u32*)(def + 0x2C);
    }

    // Count the live segments (timers at +0x30C, up to 32) while draining them.
    u32 n = 0;
    u8* t = arg0;
    while (n < 0x20 && *(f32*)(t + 0x30C) > 0.0f) {
        f32 w = *(f32*)(t + 0x30C) - decay;
        *(f32*)(t + 0x30C) = w;
        if (!(w >= 0.0f)) {
            *(f32*)(t + 0x30C) = 0.0f;
        }
        t += 4;
        n++;
    }
    *(u32*)(arg0 + 0x8) = n;

    if (n > 2) {
        if (lbl_805FB6F9 == 0) {
            // Alpha byte of each of the 32 vertices (stride 0x18, word at +0x14) from the timers.
            for (s32 i = 0; i < 32; i++) {
                u32* w = (u32*)(arg0 + 0x14 + i * 0x18);
                s32 a = (s32) * (f32*)(arg0 + 0x30C + i * 4);
                *w = ((u32)a << 24) | (*w & 0xFFFFFFu);
            }
        } else {
            for (s32 i = 0; i < 2; i++) {
                u32* w = (u32*)(arg0 + 0x14 + i * 0x18);
                *w = (RandomU32() << 24) | (*w & 0xFFFFFFu);
            }
            f32 keep = 1.0f - lbl_805F95A4;
            u8* seg = arg0;
            u32 k = 0;
            for (s32 iter = 0; iter < 16; iter++) {
                f32 fade = (1.0f - ((f32)k / (f32)(*(u32*)(arg0 + 0x8) - 4))) * 255.0f;
                if (fade < 0.0f) fade = 0.0f;
                s32 a = (s32)fade;
                u32* w0 = (u32*)(arg0 + iter * 0x30 + 0x14);
                *w0 = (*w0 & 0xFFFFFFu) | ((u32)a << 24);
                u32* w1 = (u32*)(arg0 + (k + 1) * 0x18 + 0x14);
                *w1 = ((u32)a << 24) | (*w1 & 0xFFFFFFu);
                k += 2;

                // Blend the two positions at +0x18 and +0x30 of this segment pair.
                f32 p0x = *(f32*)(seg + 0x18), p0y = *(f32*)(seg + 0x1C), p0z = *(f32*)(seg + 0x20);
                f32 p1x = *(f32*)(seg + 0x30), p1y = *(f32*)(seg + 0x34), p1z = *(f32*)(seg + 0x38);
                *(f32*)(seg + 0x18) = p0x * lbl_805F95A4 + p1x * keep;
                *(f32*)(seg + 0x1C) = p0y * lbl_805F95A4 + p1y * keep;
                *(f32*)(seg + 0x20) = p0z * lbl_805F95A4 + p1z * keep;
                *(f32*)(seg + 0x30) = p0x * keep + p1x * lbl_805F95A4;
                *(f32*)(seg + 0x34) = p0y * keep + p1y * lbl_805F95A4;
                *(f32*)(seg + 0x38) = p0z * keep + p1z * lbl_805F95A4;
                seg += 0x30;
            }
        }
    }

    // Scroll the texture coordinates of every segment pair after the first.
    def = *(u8**)arg0;
    f32 sv = *(f32*)(def + 0x34) * farg0;
    f32 su = *(f32*)(def + 0x30) * farg0;
    u32 j = 2;
    s32 off = 0x30;
    while (j < *(u32*)(arg0 + 0x8)) {
        u8* q = arg0 + off;
        j += 2;
        off += 0x30;
        *(f32*)(q + 0xC) = su + *(f32*)(q + 0xC);
        *(f32*)(q + 0x10) = sv + *(f32*)(q + 0x10);
        *(f32*)(q + 0x24) = su + *(f32*)(q + 0x24);
        *(f32*)(q + 0x28) = sv + *(f32*)(q + 0x28);
    }

    // Optional drift velocity (flag 0x10).
    if (*(u32*)(arg0 + 0x4) & 0x10) {
        def = *(u8**)arg0;
        f32 vx = *(f32*)(def + 0x40) * farg0;
        f32 vy = *(f32*)(def + 0x44) * farg0;
        f32 vz = *(f32*)(def + 0x48) * farg0;
        u8* q = arg0 + 0x30;
        u32 m = 2;
        while (m < *(u32*)(arg0 + 0x8)) {
            m += 2;
            *(f32*)(q + 0x18) = *(f32*)(q + 0x18) + vx;
            *(f32*)(q + 0x1C) = *(f32*)(q + 0x1C) + vy;
            *(f32*)(q + 0x20) = *(f32*)(q + 0x20) + vz;
            *(f32*)(q + 0x30) = *(f32*)(q + 0x30) + vx;
            *(f32*)(q + 0x34) = *(f32*)(q + 0x34) + vy;
            *(f32*)(q + 0x38) = *(f32*)(q + 0x38) + vz;
            q += 0x30;
        }
    }
}

// 0x801C5B0C
// Draws the 4-vertex quad of a node (stride 0x18 per vertex at +8: u, v, color, x, y, z). The flag at
// +4 bit 0 enables it; the textured path (byte at +6 of node->+0x6C) builds 0x18-byte vertices, the
// plain path 0x10-byte ones.
void EffectBeam_Draw(u8* node) {
    if ((*(u32*)(node + 4) & 1) == 0) return;
    u8* def = *(u8**)node;
    fn_801CA7B0(*(u32*)(def + 0x74));
    GX_DisableCopyFilter();
    def = *(u8**)node;
    u8* tex = *(u8**)(def + 0x6c);
    s32 camArg = *(s32*)(def + 0x70);
    if (*(u8*)(tex + 6) != 0) {
        fn_800446BC(gCamera, camArg);
        u8* quad = Rend_AllocDLBytes(0x60);
        u8* v = quad;
        for (u32 i = 0; i < 4; i++) {
            fn_80121434(v, *(f32*)(node + 0x8), *(f32*)(node + 0xc));
            fn_801BB338(v, *(u32*)(node + 0x10));
            fn_8012145C(v, *(f32*)(node + 0x14), *(f32*)(node + 0x18), *(f32*)(node + 0x1c));
            node += 0x18;
            v += 0x18;
        }
        Rend_DrawVertexArray(0x98, 4, quad);
    } else {
        fn_800446BC(gCamera, 0);
        u8* quad = Rend_AllocDLBytes(0x40);
        u8* v = quad;
        for (u32 i = 0; i < 4; i++) {
            fn_80174A24(v, *(u32*)(node + 0x10));
            fn_80174A70(v, *(f32*)(node + 0x14), *(f32*)(node + 0x18), *(f32*)(node + 0x1c));
            node += 0x18;
            v += 0x10;
        }
        Rend_DrawColoredVertices(0x98, 4, quad);
    }
}

// 0x801CA7B0
// Writes the GX BP register (mask 0xFE000FE0, then 0x41000000 | value) selected by mode 0..7;
// other modes write nothing.
void fn_801CA7B0(u32 mode) {
    static const u16 kVal[8] = {0x100, 0x4A0, 0x420, 0x920, 0x360, 0x2A0, 0x420, 0x920};
    if (mode > 7) return;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x41000000u + kVal[mode];
}
}

// 0x801CAD70
extern "C" void VertexBatchReset(void) {
    *(s32*)&gVertexBatchStart = 0;
    *(s32*)&gVertexBatchCursor = 0;
}

// 0x801CBCDC
// Returns the address 8 bytes past the pointer stored 4 bytes before a4, or 0 when that pointer is NULL.
extern "C" u32 NodeList_GetNext(s32 a3, u8* a4) {
    (void)a3;
    u8* block = *(u8**)(a4 - 0x4);
    if (block != 0) {
        return (u32)(block + 0x8);
    }
    return 0;
}

extern "C" {
// Cosine and sine of angle * scale (scale constant at lbl_805FFDE8).
// 0x801CD6A8
void AngleSinCos(f32* angle, f32* cosOut, f32* sinOut) {
    f32 a = lbl_805FFDE8 * *angle;

    *cosOut = cosf(a);
    *sinOut = sinf(a);
}

// 0x801D0C04
// Verlet step for every particle (0x28 bytes, count at +4, array at +0): with acceleration
// (particle +0x18..0x20 plus global +0x14..0x1C), pos += (pos - prev) + accel * dt^2, then the
// accumulated accel is cleared. Ends with VerletSystem_Relax.
s32 VerletSystem_Step(u8* arg0, f64 dt64) {
    for (s32 i = 0, off = 0; i < *(s32*)(arg0 + 0x4); i++, off += 0x28) {
        u8* p = *(u8**)arg0 + off;
        if (*(u8*)(p + 0x24) != 0) {
            continue;
        }
        f32 dt = (f32)dt64;
        f32 cx = *(f32*)(p + 0xC);
        f32 cy = *(f32*)(p + 0x10);
        f32 cz = *(f32*)(p + 0x14);
        f32 ax = *(f32*)(p + 0x18) + *(f32*)(arg0 + 0x14);
        f32 dx = cx - *(f32*)(p + 0x0);
        f32 dy = cy - *(f32*)(p + 0x4);
        f32 ay = *(f32*)(p + 0x1C) + *(f32*)(arg0 + 0x18);
        f32 dz = cz - *(f32*)(p + 0x8);
        f32 az = *(f32*)(p + 0x20) + *(f32*)(arg0 + 0x1C);
        f32 vx = ax * dt;
        f32 sx = vx * dt;
        f32 vy = ay * dt;
        f32 sy = vy * dt;
        f32 vz = az * dt;
        f32 sz = vz * dt;
        *(f32*)(p + 0xC) = *(f32*)(p + 0xC) + (dx + sx);
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + (dy + sy);
        *(f32*)(p + 0x14) = *(f32*)(p + 0x14) + (dz + sz);
        p = *(u8**)arg0 + off;
        *(f32*)(p + 0x0) = cx;
        *(f32*)(p + 0x4) = cy;
        *(f32*)(p + 0x8) = cz;
        p = *(u8**)arg0 + off;
        *(f32*)(p + 0x18) = 0.0f;
        *(f32*)(p + 0x1C) = 0.0f;
        *(f32*)(p + 0x20) = 0.0f;
    }
    return (s32)(size_t)VerletSystem_Relax(arg0, dt64);
}

// 0x801D0DDC
// Constraint relaxation for the particle system stepped by VerletSystem_Step. Particles are 0x28 bytes
// (pos +0xC, previous pos +0x0, accel +0x18, pinned flag +0x24); constraints are 0x24 bytes
// (type +8: 1 = distance spring, 2 = point anchor, 4 = accel spring, 5 = sphere collider,
// anything else is skipped). Runs [+0x10] passes over [+0xC] constraints. dt is the caller's
// leftover f1 (VerletSystem_Step passes its own f64 dt through). Returns arg0.
u8* VerletSystem_Relax(u8* arg0, f64 dt) {
    if (*(s32*)(arg0 + 0x4) > 0) {
        for (s32 pass = 0; pass < *(s32*)(arg0 + 0x10); pass++) {
            s32 off = 0;
            for (s32 i = 0; i < *(s32*)(arg0 + 0xC); i++, off += 0x24) {
                u8* c = *(u8**)(arg0 + 0x8) + off;
                switch (*(s32*)(c + 0x8)) {
                case 1: {
                    f32 k = *(f32*)(c + 0x10);
                    u8* a = *(u8**)arg0 + *(s32*)(c + 0x0) * 0x28;
                    u8* b = *(u8**)arg0 + *(s32*)(c + 0x4) * 0x28;
                    f32 dx = *(f32*)(b + 0xC) - *(f32*)(a + 0xC);
                    f32 dy = *(f32*)(b + 0x10) - *(f32*)(a + 0x10);
                    f32 dz = *(f32*)(b + 0x14) - *(f32*)(a + 0x14);
                    f32 s = (k / (dz * dz + (dx * dx + dy * dy) + k)) - 0.5f;
                    f32 cx = dx * s;
                    f32 cy = dy * s;
                    f32 cz = dz * s;
                    if (*(u8*)(a + 0x24) != 0) {
                        // a is pinned: b takes the whole correction
                        *(f32*)(b + 0xC) = *(f32*)(b + 0xC) + cx * 2.0f;
                        *(f32*)(b + 0x10) = *(f32*)(b + 0x10) + cy * 2.0f;
                        *(f32*)(b + 0x14) = *(f32*)(b + 0x14) + cz * 2.0f;
                    } else if (*(u8*)(b + 0x24) != 0) {
                        *(f32*)(a + 0xC) = *(f32*)(a + 0xC) - cx * 2.0f;
                        *(f32*)(a + 0x10) = *(f32*)(a + 0x10) - cy * 2.0f;
                        *(f32*)(a + 0x14) = *(f32*)(a + 0x14) - cz * 2.0f;
                    } else {
                        *(f32*)(a + 0xC) = *(f32*)(a + 0xC) - cx;
                        *(f32*)(a + 0x10) = *(f32*)(a + 0x10) - cy;
                        *(f32*)(a + 0x14) = *(f32*)(a + 0x14) - cz;
                        *(f32*)(b + 0xC) = *(f32*)(b + 0xC) + cx;
                        *(f32*)(b + 0x10) = *(f32*)(b + 0x10) + cy;
                        *(f32*)(b + 0x14) = *(f32*)(b + 0x14) + cz;
                    }
                    break;
                }
                case 2: {
                    // pull one particle toward the fixed point at c+0x14
                    f32 tx = *(f32*)(c + 0x14);
                    f32 ty = *(f32*)(c + 0x18);
                    f32 tz = *(f32*)(c + 0x1C);
                    u8* p = *(u8**)arg0 + *(s32*)(c + 0x0) * 0x28;
                    f32 dx = tx - *(f32*)(p + 0xC);
                    f32 dy = ty - *(f32*)(p + 0x10);
                    f32 k = *(f32*)(c + 0x10);
                    f32 dz = tz - *(f32*)(p + 0x14);
                    f32 s = (k / (dz * dz + (dx * dx + dy * dy) + k)) - 0.5f;
                    f32 cx = dx * s;
                    f32 cy = dy * s;
                    f32 cz = dz * s;
                    *(f32*)(p + 0xC) = *(f32*)(p + 0xC) - cx * 2.0f;
                    *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - cy * 2.0f;
                    *(f32*)(p + 0x14) = *(f32*)(p + 0x14) - cz * 2.0f;
                    break;
                }
                case 4: {
                    // spring on the accumulated accel (+0x18) instead of the position
                    u8* a = *(u8**)arg0 + *(s32*)(c + 0x0) * 0x28;
                    u8* b = *(u8**)arg0 + *(s32*)(c + 0x4) * 0x28;
                    f32 dx = *(f32*)(b + 0xC) - *(f32*)(a + 0xC);
                    f32 dy = *(f32*)(b + 0x10) - *(f32*)(a + 0x10);
                    f32 dz = *(f32*)(b + 0x14) - *(f32*)(a + 0x14);
                    if (*(u8*)(a + 0x24) != 0) {
                        *(f32*)(b + 0x18) = *(f32*)(b + 0x18) + dx * 2.0f;
                        *(f32*)(b + 0x1C) = *(f32*)(b + 0x1C) + dy * 2.0f;
                        *(f32*)(b + 0x20) = *(f32*)(b + 0x20) + dz * 2.0f;
                    } else if (*(u8*)(b + 0x24) != 0) {
                        *(f32*)(a + 0x18) = *(f32*)(a + 0x18) - dx * 2.0f;
                        *(f32*)(a + 0x1C) = *(f32*)(a + 0x1C) - dy * 2.0f;
                        *(f32*)(a + 0x20) = *(f32*)(a + 0x20) - dz * 2.0f;
                    } else {
                        *(f32*)(a + 0x18) = *(f32*)(a + 0x18) - dx;
                        *(f32*)(a + 0x1C) = *(f32*)(a + 0x1C) - dy;
                        *(f32*)(a + 0x20) = *(f32*)(a + 0x20) - dz;
                        *(f32*)(b + 0x18) = *(f32*)(b + 0x18) + dx;
                        *(f32*)(b + 0x1C) = *(f32*)(b + 0x1C) + dy;
                        *(f32*)(b + 0x20) = *(f32*)(b + 0x20) + dz;
                    }
                    break;
                }
                case 5: {
                    // sphere collider (center c+0x18, radius c+0xC, strength c+0x10, friction
                    // c+0x14): add an accel pushing the particle out, damped against its velocity
                    u8* p = *(u8**)arg0 + *(s32*)(c + 0x0) * 0x28;
                    f32 dx = *(f32*)(c + 0x18) - *(f32*)(p + 0xC);
                    f32 dy = *(f32*)(c + 0x1C) - *(f32*)(p + 0x10);
                    f32 dz = *(f32*)(c + 0x20) - *(f32*)(p + 0x14);
                    f32 l2 = dz * dz + (dx * dx + dy * dy);
                    f32 len = 0.0f;
                    if (l2 > 0.0f) {
                        len = (f32)sqrt((f64)l2);  // original: frsqrte with two Newton steps
                    }
                    f32 pen = len - *(f32*)(c + 0xC);
                    if (len > 0.01f) {
                        f32 strength = *(f32*)(c + 0x10);
                        f32 qx = (dx / len) * strength;
                        f32 qy = (dy / len) * strength;
                        f32 qz = (dz / len) * strength;
                        f32 mx = qx * pen;
                        f32 my = qy * pen;
                        f32 mz = qz * pen;
                        f32 vx = *(f32*)(p + 0xC) - *(f32*)(p + 0x0);
                        f32 vy = *(f32*)(p + 0x10) - *(f32*)(p + 0x4);
                        f32 vz = *(f32*)(p + 0x14) - *(f32*)(p + 0x8);
                        if (dt > 0.0001f) {
                            f32 inv = 1.0f / (f32)dt;
                            vx = vx * inv;
                            vy = vy * inv;
                            vz = vz * inv;
                            if (vz * vz + (vx * vx + vy * vy) > 0.01f) {
                                f32 fr = *(f32*)(c + 0x14);
                                f32 ax = mx - vx * fr;
                                f32 ay = my - vy * fr;
                                f32 az = mz - vz * fr;
                                f32 dot = az * mz + (ax * mx + ay * my);
                                if (dot > 0.0f) {
                                    f32 mm = mz * mz + (mx * mx + my * my);
                                    f32 aa = az * az + (ax * ax + ay * ay);
                                    if (aa < mm) {
                                        mx = ax;
                                        my = ay;
                                        mz = az;
                                    }
                                } else if (dot < 0.0f) {
                                    mx = 0.0f;
                                    my = 0.0f;
                                    mz = 0.0f;
                                }
                            }
                        }
                        *(f32*)(p + 0x18) = *(f32*)(p + 0x18) + mx;
                        *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + my;
                        *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + mz;
                    }
                    break;
                }
                default:
                    break;
                }
            }
        }
    }
    return arg0;
}
}

// 0x801D66BC
extern "C" void fn_801D66BC(s32 a3) {
    *(s32*)&gSavedAspectPtr = a3;
}

extern "C" {
// 0x801D6FD0
// Flushes the queued line records: for each record in the list at gQueuedLineRecords (when a camera
// exists) packs a 0x20-byte vertex (swapped color + two 3-float endpoints) into the vertex buffer,
// restores the draw state, submits it and releases the record.
void DebugLine_FlushQueued(void) {
    if (gQueuedLineRecords != NULL) {
        Rend_SetModelMatrix(Camera_GetViewMatrix());
        u8* link = *(u8**)(gQueuedLineRecords + 0x14);
        u8* node = link != NULL ? link + 8 : NULL;
        while (node != NULL) {
            u8* nextLink = *(u8**)(node - 4);
            u8* next = nextLink != NULL ? nextLink + 8 : NULL;
            if (gCurrentCamera != NULL) {
                u8* dst = ReserveVertexBytes(0x20);
                CopyColorSwapped(dst + 0x0, node + 0x18);
                *(f32*)(dst + 0x4)  = *(f32*)(node + 0x0);
                *(f32*)(dst + 0x8)  = *(f32*)(node + 0x4);
                *(f32*)(dst + 0xC)  = *(f32*)(node + 0x8);
                CopyColorSwapped(dst + 0x10, node + 0x18);
                *(f32*)(dst + 0x14) = *(f32*)(node + 0xC);
                *(f32*)(dst + 0x18) = *(f32*)(node + 0x10);
                *(f32*)(dst + 0x1C) = *(f32*)(node + 0x14);
                GxRestoreDrawState();
                Rend_DrawColoredVertices(0xA8, 2, dst);
            }
            NodePool_FreeItem(gQueuedLineRecords, node);
            node = next;
        }
    }
}

// 0x801D7350
// Flushes the queued quad records at gQueuedQuadRecords (needs a camera): clears GX flag bit 3, sets an
// identity 3x4 matrix, packs each record into a 0x40-byte vertex (three positions with swapped
// colors) and submits it, then sets flag bit 3 again and restores the BP copy-filter register.
void DebugQuad_FlushQueued(void) {
    if (gCurrentCamera == NULL || gQueuedQuadRecords == NULL) return;

    gGXShadowFlags = (u8)(gGXShadowFlags & ~8);
    BP(0xFE00C000u);
    BP(0);
    GxRestoreDrawState();

    f32 m[12] = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
    Rend_SetModelMatrix((u8*)m);

    u8* link = *(u8**)(gQueuedQuadRecords + 0x14);
    u8* node = link != NULL ? link + 8 : NULL;
    while (node != NULL) {
        u8* nextLink = *(u8**)(node - 4);
        u8* next = nextLink != NULL ? nextLink + 8 : NULL;
        u8* dst = ReserveVertexBytes(0x40);
        *(f32*)(dst + 0x4)  = *(f32*)(node + 0x0);
        *(f32*)(dst + 0x8)  = *(f32*)(node + 0x4);
        *(f32*)(dst + 0xC)  = *(f32*)(node + 0x8);
        CopyColorSwapped(dst + 0x0, node + 0x24);
        *(f32*)(dst + 0x14) = *(f32*)(node + 0xC);
        *(f32*)(dst + 0x18) = *(f32*)(node + 0x10);
        *(f32*)(dst + 0x1C) = *(f32*)(node + 0x14);
        CopyColorSwapped(dst + 0x10, node + 0x24);
        *(f32*)(dst + 0x24) = *(f32*)(node + 0x18);
        *(f32*)(dst + 0x28) = *(f32*)(node + 0x1C);
        *(f32*)(dst + 0x2C) = *(f32*)(node + 0x20);
        CopyColorSwapped(dst + 0x20, node + 0x24);
        Rend_DrawColoredVertices(0x90, 3, dst);
        NodePool_FreeItem(gQueuedQuadRecords, node);
        node = next;
    }

    gGXShadowFlags |= 8;
    BP(0xFE00C000u);
    BP((u32)gGXCopyFilter << 14);
}
}

// 0x801DBED0
u32 IsHost(void) {
    return NetDriver_IsServerOrOffline();
}

// 0x801E29C8
// Returns bit 0x2 of the word at +0x0.
extern "C" u32 fn_801E29C8(u8* a3) {
    return *(u32*)(a3 + 0x0) & 0x2u;
}

extern "C" {
// 0x801E29D4
// Pending-move resolve for a body: with flag 0x40000 set, either copies the position to +0xC
// (when any of 0x700000 is set) or sweeps from the position along the +0x18 direction (scaled by 8)
// through the world; on a hit it backs off by +0x30 and stores the result at +0xC. Then refreshes
// the body (fn_801E361C/3CFC/3FA8) and clears the flag; on a miss clears the low 18 flag bits.
void fn_801E29D4(u8* arg0) {
    u8 sp[0xC0];
    s32 flags = *(s32*)(arg0 + 0x4C);
    if (!(flags & 0x40000)) return;
    if (flags & 0x700000) {
        f32 x = *(f32*)(arg0 + 0x0);
        f32 y = *(f32*)(arg0 + 0x4);
        f32 z = *(f32*)(arg0 + 0x8);
        *(f32*)(arg0 + 0xC) = x;
        *(f32*)(arg0 + 0x10) = y;
        *(f32*)(arg0 + 0x14) = z;
    } else {
        f32 eight = 8.0f;
        f32 zero = 0.0f;
        f32 dx = *(f32*)(arg0 + 0x18) * eight;
        f32 dy = *(f32*)(arg0 + 0x1C) * eight;
        f32 dz = *(f32*)(arg0 + 0x20) * eight;
        *(f32*)(sp + 0x38) = dx;
        *(f32*)(sp + 0x10) = zero;
        *(f32*)(sp + 0x44) = *(f32*)(arg0 + 0x0) + dx;
        *(f32*)(sp + 0x3C) = dy;
        *(f32*)(sp + 0x40) = dz;
        *(f32*)(sp + 0x48) = *(f32*)(arg0 + 0x4) + dy;
        *(f32*)(sp + 0xC) = zero;
        *(f32*)(sp + 0x8) = zero;
        *(f32*)(sp + 0x4C) = *(f32*)(arg0 + 0x8) + dz;
        *(f32*)(sp + 0x5C) = zero;
        *(f32*)(sp + 0x60) = zero;
        *(f32*)(sp + 0x64) = zero;
        *(f32*)(sp + 0x50) = zero;
        *(f32*)(sp + 0x54) = zero;
        *(f32*)(sp + 0x58) = zero;
        *(f32*)(sp + 0x68) = zero;
        *(s32*)(sp + 0xA8) = 0;
        *(s32*)(sp + 0xAC) = 0;
        *(s32*)(sp + 0xB0) = 0;
        *(s32*)(sp + 0xB4) = 0;
        *(s32*)(sp + 0xB8) = 0;
        *(s32*)(sp + 0xA0) = 0;
        *(s32*)(sp + 0xA4) = 4;
        *(f32*)(sp + 0x1C) = zero;
        *(f32*)(sp + 0x18) = zero;
        *(f32*)(sp + 0x14) = zero;
        *(f32*)(sp + 0x84) = zero;
        *(f32*)(sp + 0x88) = zero;
        *(f32*)(sp + 0x8C) = zero;
        *(f32*)(sp + 0x78) = zero;
        *(f32*)(sp + 0x7C) = zero;
        *(f32*)(sp + 0x80) = zero;
        *(f32*)(sp + 0x6C) = zero;
        *(f32*)(sp + 0x70) = zero;
        *(f32*)(sp + 0x74) = zero;
        if (World_SegmentQuery((u8*)gWorldState, (f32*)arg0, (f32*)(sp + 0x44), (u8*)((f32*)(sp + 0x50)), NULL, 0, 0) == 0) {
            *(s32*)(arg0 + 0x4C) = *(s32*)(arg0 + 0x4C) & 0xFFFC0000;
            return;
        }
        f32 back = *(f32*)(arg0 + 0x30);
        f32 bx = *(f32*)(arg0 + 0x18) * back;
        f32 by = *(f32*)(arg0 + 0x1C) * back;
        f32 bz = *(f32*)(arg0 + 0x20) * back;
        f32 hx = *(f32*)(sp + 0x50) - bx;
        f32 hy = *(f32*)(sp + 0x54) - by;
        f32 hz = *(f32*)(sp + 0x58) - bz;
        *(f32*)(sp + 0x20) = bx;
        *(f32*)(sp + 0x24) = by;
        *(f32*)(sp + 0x28) = bz;
        *(f32*)(sp + 0x2C) = hx;
        *(f32*)(sp + 0x30) = hy;
        *(f32*)(sp + 0x34) = hz;
        *(f32*)(arg0 + 0xC) = hx;
        *(f32*)(arg0 + 0x10) = hy;
        *(f32*)(arg0 + 0x14) = hz;
    }
    fn_801E361C(arg0);
    fn_801E3CFC(arg0);
    fn_801E3FA8(arg0);
    *(s32*)(arg0 + 0x4C) = *(s32*)(arg0 + 0x4C) & 0xFFFBFFFF;
}

// 0x801E2BB4
// Uploads the line-strip vertices of the draw object (3 vertices of 0x18 bytes per source triple) into
// the vertex buffer, switches the GX line state on (texture setup from the strip's texture record, or
// off when there is none) and submits the strip.
void LineStrip_DrawTextured(u8* arg0) {
    if (!(*(s32*)(arg0 + 0x4C) & 0x80000)) return;
    fn_801E29D4(arg0);
    if (!(*(s32*)(arg0 + 0x4C) & 0x3FFFF)) return;

    s32 count3 = (s32)(*(u32*)(arg0 + 0x208) * 3);
    s32 size = (count3 * 0x18 + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
    s32 pos = sRendDLCapacity;
    u8* base = sRendDLCursor;
    sRendDLCapacity = pos + size;
    sRendDLBytesLeft = sRendDLBytesLeft - size;
    u8* dst = base + pos;
    if (dst == NULL) return;

    u8* idx = arg0 + 0x1D0;
    u8* d = dst;
    for (u32 i = 0; i < *(u32*)(arg0 + 0x208); i++) {
        for (s32 k = 0; k < 3; k++) {
            u8* e = arg0 + idx[k] * 0x18;
            *(f32*)(d + 0x0) = *(f32*)(e + 0x60);
            *(f32*)(d + 0x4) = *(f32*)(e + 0x64);
            *(u32*)(d + 0x8) = SwapBytes4(*(u32*)(e + 0x5C));
            *(f32*)(d + 0xC) = *(f32*)(e + 0x50);
            *(f32*)(d + 0x10) = *(f32*)(e + 0x54);
            *(f32*)(d + 0x14) = *(f32*)(e + 0x58);
            d += 0x18;
        }
        idx += 3;
    }

    u8* f = *(u8**)(arg0 + 0x34);
    if (f != NULL) {
        if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
            Rend_NextDisplayList();
        }
        if (!(gGXShadowFlags & 2)) {
            gGXShadowFlags = gGXShadowFlags | 2;
            GxLineStateOn((gGXShadowFlags & 1) != 0);
        }
        GxBpWrite(0xFE000060);
        GxBpWrite(((u32)*(u8*)(f + 0x16) << 5) | 0x80000000u);
        if ((u32)gCachedTexImageAddr[0] != *(u32*)(f + 0x1C) || gCachedTlutIndex[0] != 0) {
            gTextureLoadCounter = gTextureLoadCounter + 1;
            gCachedTexImageAddr[0] = *(s32*)(f + 0x1C);
            gCachedTlutIndex[0] = 0;
            u32 cfg = (*(u32*)gTexFormatTable);
            u8 tex = *(u8*)(f + 0x17);
            s32 second = *(s32*)(lbl_80348A10 + tex * 0x20);
            GxBpWrite((((u32)*(u8*)(f + 0x13) - 1) & 0xF) << 12 | 0x84000000u);
            GxBpWrite(((u32)*(u16*)(f + 0x8) - 1) | (((u32)*(u16*)(f + 0xA) - 1) << 10) |
                      ((u32)*(u8*)(f + 0x14) << 20) | 0x88000000u);
            GxBpWrite((*(u32*)(gTexAddressTable + tex * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
            if (second >= 0) {
                GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
            } else {
                GxBpWrite(0x90000000u);
            }
            GxBpWrite(((*(u32*)(f + 0x1C) >> 5) & 0xFFFFFF) | 0x94000000u);
            if (*(u8*)(f + 0x11) != 0) {
                u32 g = (cfg >> 9) & 0x3FF;
                GxBpWrite(((g | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(f + 0x15) << 10) & 0x3FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
                GxBpWrite(((*(u32*)(f + 0x20) >> 5) & 0xFFFFFF) | 0x64000000u);
                GxBpWrite(((g | 0x65000000u) & ~0x1FC00u) |
                          ((((s32)*(u8*)(f + 0x11) >> 1) << 10) & 0x1FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
            }
        }
        GxBpWrite(((u32)*(u16*)(f + 0x8) - 1) | 0x30000000u);
        GxBpWrite(((u32)*(u16*)(f + 0xA) - 1) | 0x31000000u);
    } else if (gGXShadowFlags & 2) {
        u8 flags = gGXShadowFlags;
        gGXShadowFlags = flags & ~2;
        GxLineStateOff((flags & 1) != 0);
    }
    Rend_DrawVertexArray(0x90, count3, dst);
}

// 0x801E32E4
// Variant of LineStrip_DrawTextured for untextured strips: 3 vertices of 0x10 bytes per source triple, the line
// state is only switched off when it was on, and the strip goes out through Rend_DrawColoredVertices.
void LineStrip_DrawPlain(u8* arg0) {
    if (!(*(s32*)(arg0 + 0x4C) & 0x80000)) return;
    fn_801E29D4(arg0);
    if (!(*(s32*)(arg0 + 0x4C) & 0x3FFFF)) return;

    s32 count3 = (s32)(*(u32*)(arg0 + 0x208) * 3);
    s32 size = (count3 * 0x10 + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
    u8 flags = gGXShadowFlags;
    s32 left = sRendDLBytesLeft - size;
    s32 pos = sRendDLCapacity;
    u8* base = sRendDLCursor;
    sRendDLBytesLeft = left;
    sRendDLCapacity = pos + size;
    u8* dst = base + pos;
    if (flags & 2) {
        gGXShadowFlags = flags & ~2;
        GxLineStateOff((flags & 1) != 0);
    }
    if (dst == NULL) return;

    u8* idx = arg0 + 0x1D0;
    u8* d = dst;
    for (u32 i = 0; i < *(u32*)(arg0 + 0x208); i++) {
        for (s32 k = 0; k < 3; k++) {
            u8* e = arg0 + idx[k] * 0x18;
            *(u32*)(d + 0x0) = SwapBytes4(*(u32*)(e + 0x5C));
            *(f32*)(d + 0x4) = *(f32*)(e + 0x50);
            *(f32*)(d + 0x8) = *(f32*)(e + 0x54);
            *(f32*)(d + 0xC) = *(f32*)(e + 0x58);
            d += 0x10;
        }
        idx += 3;
    }
    Rend_DrawColoredVertices(0x90, count3, dst);
}

// 0x801E3A30
// Builds a quaternion from the axis/angle in arg0 (axis = -dir x side, angle at +0x44) into arg1, then
// conjugates the cross vector by it and re-derives the final rotation with fn_801458B0.
void fn_801E3A30(u8* arg0, f32* arg1) {
    f32 ax[3];
    f32 v[3];
    ax[0] = -*(f32*)(arg0 + 0x18);
    ax[1] = -*(f32*)(arg0 + 0x1C);
    ax[2] = -*(f32*)(arg0 + 0x20);
    v[0] = ax[1] * *(f32*)(arg0 + 0x2C) - ax[2] * *(f32*)(arg0 + 0x28);
    v[1] = ax[2] * *(f32*)(arg0 + 0x24) - ax[0] * *(f32*)(arg0 + 0x2C);
    v[2] = ax[0] * *(f32*)(arg0 + 0x28) - ax[1] * *(f32*)(arg0 + 0x24);
    QuatFromAxisAngle((Quat*)arg1, (Vec3*)ax, *(f32*)(arg0 + 0x44));

    f32 qx = arg1[0];
    f32 qw = arg1[3];
    f32 qy = arg1[1];
    f32 qz = arg1[2];
    f32 nx = -qx;
    f32 nz = -qz;
    f32 ny = -qy;
    f32 a = ((qy * v[2]) + ((qw * v[0]) + (qx * 0.0f))) - (qz * v[1]);
    f32 b = (((qw * 0.0f) - (qx * v[0])) - (qy * v[1])) - (qz * v[2]);
    f32 c = (qz * v[0]) + ((qy * 0.0f) + ((qw * v[1]) - (qx * v[2])));
    f32 d = (qz * 0.0f) + (((qw * v[2]) + (qx * v[1])) - (qy * v[0]));
    f32 e = ((c * nz) + ((b * nx) + (a * qw))) - (d * ny);
    f32 f = (d * qw) + (((b * nz) + (a * ny)) - (c * nx));
    f32 g = (d * nx) + ((c * qw) + ((b * ny) - (a * nz)));
    v[0] = e;
    v[1] = g;
    v[2] = f;
    fn_801458B0(arg1, v, ax);
}
}

// 0x801E3CCC
extern "C" void fn_801E3CCC(u8* a3, f32 f1) {
    f32 t0 = lbl_805FFFD0;
    *(f32*)(a3 + 0x4) = f1;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x8) = t0;
}

extern "C" {
// 0x801E3CE0
// Scales the alpha byte of color by (a + 1) / 256; the RGB bytes are kept.
u32 Color_ScaleAlpha(u32 color, s32 a) {
    u32 alpha = (color >> 24) * (u32)(a + 1);

    return ((alpha << 16) & 0xFF000000u) | (color & 0xFFFFFFu);
}

// 0x801E3FA8
// Packs the corner indices (3 bytes per set bit of obj[0x4C]) into obj+0x1D0 and stores the
// count at +0x208. All 18 bits set copies the whole 54-byte table (count 0x12); none leaves it empty.
void fn_801E3FA8(u8* obj) {
    u32 bits = *(u32*)(obj + 0x4C) & 0x3FFFF;
    if (bits == 0x3FFFF) {
        *(s32*)(obj + 0x208) = 0x12;
        memcpy(obj + 0x1D0, lbl_8048A870, 0x36);
        return;
    }
    *(s32*)(obj + 0x208) = 0;
    if (bits == 0) return;

    u8* src = lbl_8048A870;
    s32 bit = 0;
    for (s32 i = 0; i < 9; i++) {
        if ((*(u32*)(obj + 0x4C) & (1u << bit)) != 0) {
            s32 n = *(s32*)(obj + 0x208);
            *(u8*)(obj + 0x1D0 + n * 3) = src[0];
            *(u8*)(obj + 0x1D1 + n * 3) = src[1];
            *(u8*)(obj + 0x1D2 + n * 3) = src[2];
            *(s32*)(obj + 0x208) = n + 1;
        }
        bit++;
        if ((*(u32*)(obj + 0x4C) & (1u << bit)) != 0) {
            s32 n = *(s32*)(obj + 0x208);
            *(u8*)(obj + 0x1D0 + n * 3) = src[3];
            *(u8*)(obj + 0x1D1 + n * 3) = src[4];
            *(u8*)(obj + 0x1D2 + n * 3) = src[5];
            *(s32*)(obj + 0x208) = n + 1;
        }
        src += 6;
        bit++;
    }
}

// 0x801E7BC4
// Deleting destructor of a node-list owner: when it has nodes, runs every pending node's update
// callback (state 0x40 -> 0x80) along the chain, sets flag 2 at +6 and, if flag 1 is clear,
// releases nodes that finished (state 0x80) through TaskList_UnlinkEntry; then frees p if del > 0.
u8* TaskList_Delete(u8* p, s32 del) {
    if (p != NULL) {
        if (*(u16*)(p + 0x4) != 0) {
            u8* n = NodeFromId(*(u16*)(p + 0x0));
            while (n != NULL) {
                if (*(u8*)(n + 0x7F) != 0x80) NodeRun(n);
                n = NodeFromId(*(u16*)(n + 0x78));
            }
            u16 fl = *(u16*)(p + 0x6) | 2;
            *(u16*)(p + 0x6) = fl;
            if (!(fl & 1) && (fl & 2)) {
                n = NodeFromId(*(u16*)(p + 0x0));
                while (n != NULL) {
                    u8* next = NodeFromId(*(u16*)(n + 0x78));
                    u8 st = *(u8*)(n + 0x7F);
                    if (st == 0x40) NodeRun(n);
                    if (st == 0x80) TaskList_UnlinkEntry(p, n);
                    n = next;
                }
                *(u16*)(p + 0x6) &= ~2;
            }
        }
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x801E7E28
// Releases an effect-pool list (head handle +0, tail +2, count +4, flags +6, owner word +8): when its
// first record belongs to it, runs the pending records to completion and unlinks the finished ones,
// then clears the list fields.
void TaskList_Release(void* p) {
    u8* obj = (u8*)p;
    if (gTaskTable != NULL) {
        u8* head = PoolRecord(*(u16*)obj);
        if (head != NULL && *(u8**)(head + 0x74) == obj && *(u16*)(obj + 4) != 0) {
            f32 z = lbl_80600020;
            for (u8* cur = PoolRecord(*(u16*)obj); cur != NULL; cur = PoolRecord(*(u16*)(cur + 0x78))) {
                if (cur[0x7F] != 0x80) RunPoolRecord(cur, z);
            }
            u16 fl = *(u16*)(obj + 6) | 2;
            *(u16*)(obj + 6) = fl;
            if (!(fl & 1) && (fl & 2)) {
                z = lbl_80600020;
                u8* cur = PoolRecord(*(u16*)obj);
                while (cur != NULL) {
                    u8* next = PoolRecord(*(u16*)(cur + 0x78));
                    u8 st = cur[0x7F];
                    if (st == 0x40 && st != 0x80) RunPoolRecord(cur, z);
                    if (st == 0x80) TaskList_UnlinkEntry(obj, cur);
                    cur = next;
                }
                *(u16*)(obj + 6) = (u16)(*(u16*)(obj + 6) & 0xFFFD);
            }
        }
        // Look up this list's own handle among the 0xFF pool records.
        u8* pool = gTaskTable;
        u16 mine = 0xFFFF;
        for (s32 i = 0; i < 0xFF; i++) {
            u8* r = pool + i * 0x80;
            if (r[0x7F] != 0 && (u8)*(u16*)(r + 0x7C) == i && *(u8**)(r + 0x74) == obj) {
                mine = *(u16*)(pool + (i << 7) + 0x7C);
                break;
            }
        }
        // Walks the chain from the owner's head toward its own record (the walk has no side effects).
        u8* rec = PoolRecord(mine);
        if (rec != NULL && rec[0x7F] != 0) {
            u16* owner = *(u16**)(rec + 0x74);
            if (owner != NULL) {
                u8* self = PoolRecord(*(u16*)(rec + 0x7C));
                u8* cur = NULL;
                if (self != NULL) cur = PoolRecord(*owner);
                if (self != NULL) {
                    while (cur != NULL && cur != self) {
                        u16 hh = *(u16*)(cur + 0x78);
                        u8 ii = (u8)hh;
                        s32 ok = 0;
                        if (ii < 0xFF && ((hh >> 8) & 0xFF) != 0 && *(u16*)(pool + ((u32)ii << 7) + 0x7C) == hh) ok = 1;
                        cur = ok ? pool + ((hh << 7) & 0x7F80) : NULL;
                    }
                }
            }
        }
    }
    *(u16*)(obj + 6) = 0;
    *(u16*)(obj + 4) = 0;
    *(u16*)(obj + 0) = 0xFFFF;
    *(u16*)(obj + 2) = 0xFFFF;
    *(s32*)(obj + 8) = 0;
}

// 0x801E93EC
// Unlinks an effect-pool entry from the doubly linked list (head at +0, tail at +2, count at +4;
// entry links at +0x78/+0x7A, own handle at +0x7C), clears the pool record and returns its index
// to the free list.
void TaskList_UnlinkEntry(u8* list, u8* entry) {
    if (*(u16*)(list + 6) & 1) return;
    u16 h = *(u16*)(entry + 0x7C);
    u16 head = *(u16*)(list + 0);
    if (h == head) {
        if (head == *(u16*)(list + 2)) {
            *(u16*)(list + 2) = 0xFFFF;
            *(u16*)(list + 0) = 0xFFFF;
        } else {
            u8* next = PoolRecord(*(u16*)(entry + 0x78));
            *(u16*)(next + 0x7A) = 0xFFFF;
            *(u16*)(list + 0) = *(u16*)(next + 0x7C);
        }
    } else if (h == *(u16*)(list + 2)) {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        *(u16*)(prev + 0x78) = 0xFFFF;
        *(u16*)(list + 2) = *(u16*)(prev + 0x7C);
    } else {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        u8* next = PoolRecord(*(u16*)(entry + 0x78));
        *(u16*)(prev + 0x78) = *(u16*)(next + 0x7C);
        *(u16*)(next + 0x7A) = *(u16*)(prev + 0x7C);
    }
    u8* pool = gTaskTable;
    s32 valid = 0;
    if ((u8)h < 0xFF && ((h >> 8) & 0xFF) != 0 && *(u16*)(pool + ((u32)(u8)h << 7) + 0x7C) == h) valid = 1;
    if (valid) {
        u32 off = ((u32)h << 7) & 0x7F80;
        memset(pool + off, 0, 0x64);
        u8* rec = pool + off;
        *(s32*)(rec + 0x64) = 0;
        *(s32*)(rec + 0x68) = 0;
        *(s32*)(rec + 0x6C) = 0;
        *(f32*)(rec + 0x70) = lbl_80600020;
        *(u16*)(rec + 0x78) = 0xFFFF;
        *(u16*)(rec + 0x7A) = 0xFFFF;
        *(u16*)(rec + 0x7C) = 0xFFFF;
        *(s32*)(rec + 0x74) = 0;
        *(u8*)(rec + 0x7E) = 0;
        *(u8*)(rec + 0x7F) = 0;
        if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
            s32 n = *(s32*)(pool + 0x837C) + 1;
            *(s32*)(pool + 0x837C) = n;
            *(s32*)(pool + 0x7F80 + n * 4) = (u8)h;
        }
    }
    *(u16*)(list + 4) = (u16)(*(u16*)(list + 4) - 1);
}

// 0x801E9678
// Looks up the animation slot named by the handle *arg1, runs its pending callback once (marking it
// busy 0x40 then done 0x80) and either flags the list (+6 bit 1) or calls TaskList_UnlinkEntry for it.
// Returns 1 if the handle was valid, else 0. The list's use count at +8 is held across the call.
s32 TaskList_RemoveHandle(void* list, void* handle) {
    u8* l = (u8*)list;
    u16 h = *(u16*)handle;
    *(s32*)(l + 0x8) = *(s32*)(l + 0x8) + 1;
    BOOL valid = FALSE;
    u8* e = SlotFromHandle(h);
    if (e != NULL && *(u16*)(e + 0x7C) == h) valid = TRUE;
    if (!valid) {
        *(s32*)(l + 0x8) = *(s32*)(l + 0x8) - 1;
        return 0;
    }
    e = SlotFromHandle(h);
    if (e == NULL) {
        *(s32*)(l + 0x8) = *(s32*)(l + 0x8) - 1;
        return 0;
    }
    if (*(u8*)(e + 0x7F) != 0x80) {
        *(u8*)(e + 0x7F) = 0x40;
        if (*(void**)(e + 0x6C) != NULL) {
            *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + 0.0f;
            *(u8*)(e + 0x7E) = (*(SlotFn*)(e + 0x6C))(e, *(s32*)(e + 0x68), 0.0f);
        }
        *(u8*)(e + 0x7F) = 0x80;
    }
    if (*(u16*)(l + 0x6) & 1) {
        *(u16*)(l + 0x6) = *(u16*)(l + 0x6) | 2;
    } else {
        TaskList_UnlinkEntry(l, e);
    }
    *(s32*)(l + 0x8) = *(s32*)(l + 0x8) - 1;
    return 1;
}
}

// 0x801F0650
extern "C" f32 Game_GetTimeScale(void) {
    return gGameTimeScale;
}

extern "C" {
// 0x801F2C10
// Inserts a key into the sorted queue (max 10 entries, ordered by byte 2 of the key, then tagged with a serial in
// the low byte). Returns the stored entry, or gEventQueueInvalidCode if the queue is full.
u32 EventQueue_InsertSorted(u32 key) {
    fn_801F5E4C(gEventQueueLock, 0);
    s32 n = gEventQueueCount;
    if ((u32)n == 0xa) {
        fn_801F5E48(gEventQueueLock, 0);
        return gEventQueueInvalidCode;
    }
    s32 idx = n;
    u32 prio = (key >> 16) & 0xff;
    if (n > 0) {
        for (s32 i = 0; i < n; i++) {
            u32 e = gEventQueueCodes[i];
            u32 k = 0xffffffffu;
            if ((u32)(e + 0x10000) != 0xffffu) {
                k = (e >> 16) & 0xff;
            }
            if (k < prio) {
                idx = i;
                break;
            }
        }
    }
    for (s32 i = n; i > idx; i--) {
        gEventQueueCodes[i] = gEventQueueCodes[i - 1];
    }
    u32 serial = (u32)(gEventQueueSerial + 1) & 0xff;
    gEventQueueSerial = (s32)serial;
    gEventQueueCodes[idx] = key | serial;
    if (idx == 0) {
        gEventQueueFrontChanged = 1;
    }
    u32 e = gEventQueueCodes[idx];
    u32 k = 0xffffffffu;
    gEventQueueCount = gEventQueueCount + 1;
    if ((u32)(e + 0x10000) != 0xffffu) {
        k = (e >> 8) & 0xff;
    }
    if (k & 4) {
        gNetShutdownRequested = 1;
    }
    fn_801F5E48(gEventQueueLock, 0);
    return gEventQueueCodes[idx];
}
}

extern "C" {
void   Fog_ApplyRecord(u8* cam);                            // 0x801D7F18

void   SgLights_Accumulate(s32 h);                              // 0x80184604

void   Sg_DrawWorldList(s32 h, s32 b);                       // 0x80185A64

extern s32 lbl_8048A830[];      // 0x8048A830 (16 corner masks, built by fn_801E40DC)

u8* fn_80146EEC(u8* p);                                                     // 0x80146EEC

void fn_80146FB8(u8* p);                                                    // 0x80146FB8

void fn_80147130(u8* p);                                                    // 0x80147130

u8* fn_801F5D34(u8* p, s32 del);                                            // 0x801F5D34

u8* fn_801F5D8C(u8* p, s32 del);                                            // 0x801F5D8C

u8* fn_801F5DE4(u8* p, s32 del);                                            // 0x801F5DE4

extern u8 lbl_804FB718[];                                                   // 0x804FB718 (global object)
}

extern "C++" f32 lbl_803E6A48[];           // float table (4 entries)

extern "C++" u8* lbl_805FB240;             // pointer to a table with count at +0xC

extern "C" {
// 0x8010A678
// Adds the offset table lbl_803E6A48 to the vector at (gScriptCtx[1]+4) and writes the
// result (4 floats, last one plus lbl_805FEC10) into +0x10..+0x1C of each non-null entry
// of the list at lbl_805FB240 (count at +0xC, pointers from +0x14).
void fn_8010A678(void) {
    u8* list = lbl_805FB240;
    if (list == 0) {
        return;
    }
    u8* a = *(u8**)(gScriptCtx + 4);
    if (a == 0) {
        return;
    }
    f32* v = *(f32**)(a + 4);
    f32 x = lbl_803E6A48[0] + v[0];
    f32 y = lbl_803E6A48[1] + v[1];
    f32 z = lbl_803E6A48[2] + v[2];
    f32 w = lbl_803E6A48[3] + lbl_805FEC10;

    s32 count = *(s32*)(list + 0xC);
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(list + 0x14 + i * 4);
        if (e != 0) {
            *(f32*)(e + 0x10) = x;
            *(f32*)(e + 0x14) = y;
            *(f32*)(e + 0x18) = z;
            *(f32*)(e + 0x1C) = w;
        }
    }
}

// 0x801DB0A0
void RenderObjectWorld_Draw(u8* arg0, s32 arg1, s32 arg2) {
    if (*(s32*)(arg0 + 0x4C) != 0 && gCurrentCamera != NULL) {
        if (arg2 != 0) {
            Fog_ApplyRecord(gCamera);
        }
        gGXShadowFlags |= 8;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xFE00C000u;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
        if (arg1 != 0) {
            SgLights_Accumulate(*(s32*)(arg0 + 0x4C));
        }
        Sg_DrawWorldList(*(s32*)(arg0 + 0x4C), *LightFog_GetCurrentParams(gLightFogSettings));
    }
}

// 0x801E40DC
// Builds the corner tables: for 3 groups of 3 steps it writes 6 corner indices per step into
// lbl_8048A870 (54 bytes) and ORs the step's two mask bits into the 16 corner masks lbl_8048A830.
void fn_801E40DC(void) {
    u8* out = lbl_8048A870;
    s32 bitBase = 0;
    s8 v0 = 0;
    for (s32 g = 0; g < 3; g++) {
        s8 v = v0;
        for (s32 k = 0; k < 3; k++) {
            u32 b0 = 1u << bitBase;
            u32 b1 = 1u << (bitBase + 1);
            u32 i0 = (u8)v;
            u32 i1 = (u8)(v + 1);
            u32 i4 = (u8)(v + 4);
            u32 i5 = (u8)(v + 5);
            out[0] = (u8)v;
            lbl_8048A830[i0] |= b0;
            out[1] = (u8)(v + 1);
            lbl_8048A830[i1] |= b0;
            out[2] = (u8)(v + 4);
            lbl_8048A830[i4] |= b0;
            lbl_8048A830[i4] |= b1;
            out[3] = (u8)(v + 4);
            lbl_8048A830[i1] |= b1;
            out[4] = (u8)(v + 1);
            out[5] = (u8)(v + 5);
            out += 6;
            lbl_8048A830[i5] |= b1;
            bitBase += 2;
            v++;
        }
        v0 += 4;
    }
}
}

// 0x801E47BC
extern "C" u8* fn_801E47BC(void) {
    *(s32*)gLineStrips = 0;
    *(s32*)(gLineStrips + 4) = 0;
    *(s32*)gLineStrips = 1;
    return gLineStrips;
}

extern "C" {
// 0x801F5CAC
// Sets the shared handle to -1, initializes the three global objects inside lbl_804FB718 and registers
// their destructors.
void fn_801F5CAC(void) {
    gEventQueueInvalidCode = (u32)-1;
    fn_80146EEC(lbl_804FB718 + 0x10);
    __register_global_object(lbl_804FB718 + 0x10, (void (*)(void*))fn_801F5D34, lbl_804FB718);
    fn_80146FB8(lbl_804FB718 + 0xD4);
    __register_global_object(lbl_804FB718 + 0xD4, (void (*)(void*))fn_801F5D8C, lbl_804FB718 + 0xC8);
    fn_80147130(lbl_804FB718 + 0x110);
    __register_global_object(lbl_804FB718 + 0x110, (void (*)(void*))fn_801F5DE4, lbl_804FB718 + 0x100);
}
}
