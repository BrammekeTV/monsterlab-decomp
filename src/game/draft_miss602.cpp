// Small functions in 0x8008xxxx-0x800Bxxxx (ray-scene checks, UI setup, event broadcast, vector helpers).
#include "types.h"
#include <math.h>

// Script/event slot helper type: a 16-byte scoped lock used around virtual calls.
struct ScopedLock { u8 pad[4]; };

// Helper types for the vtable and dispatch calls in this file.
typedef void (*ObjMethod14Fn)(void* obj, s32 arg);

extern "C++" u8 gWorldState[];
extern "C++" s32 gZoneResourceSize;
extern "C++" void* gEventMgr;
extern "C++" void* gVoiceSfxHandle;

extern "C" {
void    ScopedLockCtor(ScopedLock* l);                                                   // 0x801F5384
void    ScopedLockDtor(ScopedLock* l, s32 flags);                                        // 0x801F53B0
void    EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32     PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                          // 0x80209E70

void*   MemAllocCounted(s32 n);                                                              // 0x801D40E0
void*   AudioListeners_Reset(void* v);                                                            // 0x80209814

extern f32 lbl_805FDB28;     // 0x805FDB28

// Returns the zone record: *(gWorldState)->0x1A4 plus gZoneResourceSize bytes.
static u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

// True for the three message hashes that trigger the EventSend in RobotEvolution_OnIntroExit.
static s32 IsEventKey(s32 v) {
    if (v == 0x0C898A89) return 1;
    if (v < 0x0C898A89) return v == (s32)0xB4CA5278U;
    return v == 0x5DB90DD2;
}

// Sends an event to the 0x90 object, every entry in the 0x9C array (count at 0x1B4), and the 0x94 object.
// Each object gets a method-0x14 call with arg 1 under a scoped lock first.
static void BroadcastSlotEvents(u8* self, u32 event) {
    u8* a = *(u8**)(self + 0x90);
    if (a != NULL) {
        ScopedLock lk;
        ScopedLockCtor(&lk);
        (*(ObjMethod14Fn*)(*(u8**)a + 0x14))(a, 1);
        ScopedLockDtor(&lk, -1);
        EventSend(gEventMgr, a, NULL, event, 0, 0, 1, 0);
    }
    for (s32 i = 0; i < *(s32*)(self + 0x1B4); i++) {
        u8* o = *(u8**)(self + 0x9C + i * 4);
        if (o != NULL) {
            ScopedLock lk2;
            ScopedLockCtor(&lk2);
            (*(ObjMethod14Fn*)(*(u8**)o + 0x14))(o, 1);
            ScopedLockDtor(&lk2, -1);
            EventSend(gEventMgr, o, NULL, event, 0, 0, 1, 0);
        }
    }
    u8* b = *(u8**)(self + 0x94);
    if (b != NULL) {
        ScopedLock lk3;
        ScopedLockCtor(&lk3);
        (*(ObjMethod14Fn*)(*(u8**)b + 0x14))(b, 1);
        ScopedLockDtor(&lk3, -1);
        EventSend(gEventMgr, b, NULL, event, 0, 0, 1, 0);
    }
}

// 0x8008FEAC
// Walks the zone's entity list and sends the 0xF15918A6 event to entities whose message key matches,
// then creates the voice SFX handle once and plays the cue.
void RobotEvolution_OnIntroExit(void) {
    u8* z0 = ZoneRecord();
    s32 total = *(s32*)(z0 + 0x94) + *(s32*)(z0 + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* z = ZoneRecord();
        u8* ent;
        u8* rec;
        if (i < *(s32*)(z + 0x94)) {
            u8** arr = *(u8***)(z + 0x120);
            ent = arr[i];
            rec = *(u8**)(z + 0x8C) + i * 0x40;
        } else {
            s32 k = i - *(s32*)(z + 0x94);
            ent = *(u8**)(*(u8**)(z + 0x12C) + k * 4);
            rec = *(u8**)(z + 0x90) + k * 0x40;
        }
        if ((*(s32*)(rec + 0x1C) & 0x40) && ent != NULL) {
            u8* p9c = *(u8**)(ent + 0x9C);
            s32 key = (p9c != NULL) ? *(s32*)(p9c + 0x8) : 0;
            if (IsEventKey(key)) {
                EventSend(gEventMgr, ent, NULL, 0xF15918A6U, 0, 0, 1, 0);
            }
        }
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0x58D10FEFU, 0, 0, 0, 0, 0);
}

// 0x8009588C
// Broadcasts event 0xC608C842 to the slot objects and clears the float at +0x8C.
void ReactorLeak_BeginSuccess(u8* arg0) {
    BroadcastSlotEvents(arg0, 0xC608C842U);
    *(f32*)(arg0 + 0x8C) = lbl_805FDB28;
}

// 0x80095A3C
// Broadcasts event 0x117741C3 to the slot objects and clears the float at +0x8C.
void ReactorLeak_BeginFailure(u8* arg0) {
    BroadcastSlotEvents(arg0, 0x117741C3U);
    *(f32*)(arg0 + 0x8C) = lbl_805FDB28;
}

}  // extern "C"
