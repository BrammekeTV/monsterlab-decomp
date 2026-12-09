#include "types.h"
#include <math.h>
#include <stdint.h>
#include "engine/math.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

// Scoped lock record, as in props.cpp.
struct ScopedLock { u8 pad[4]; };

extern "C" {
void    BufferFree(void* p);                                    // 0x801D4980

void*   EventPost(s32 id, void* sender);                       // 0x801F3918

void    ScopedLockCtor(ScopedLock* l);                          // 0x801F5384

void    ScopedLockDtor(ScopedLock* l, s32 flags);               // 0x801F53B0

void    Entity_Teardown(u8* p);                                     // 0x801B4520

void    TriggerZone_FreeBuffer(void* p);                                   // 0x801B7A00

void    LightningTree_Free(u8* list, u8* item);                        // 0x801BF398

void    fn_801C849C(u8* mgr, u8* item);                         // 0x801C849C

extern u8  gParticleEffectMgr[];          // 0x8047C760 (effect manager)

extern u8  gEffectEntryList[];          // 0x8047C790 (effect entry list)
}

extern "C++" void* gEventMgr;  // 0x805FB6C8

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32 TriggerDoAction(void* action, void* a1, void* a2);                                       // 0x801E0054

void ZoneEffectsUpdate(void* effects, f32 dt);                                               // 0x801E97FC

void fn_801ACBEC(void* p, f32 dt);                                                           // 0x801ACBEC

extern f32 lbl_805FD598;  // 0.0f

static const u32 kHashExit = 0xA29C69BAu;      // "Exit"

static const u32 kHashActivate = 0x705598E1u;  // "Activate"
}

typedef s32 (*IntVFn)(u8*);

extern "C" {
u32  RandomU32(void);                                                                         // 0x80143460

void AiCharacterSetWaypointGoal(u8* arg0, u8* color, f32 farg0);                                             // 0x800602E8

u8*  WaypointRef_GetRecord(u8* key);                                                                    // 0x801C6BCC

void ZoneRefList_PickNext(u8* out, u8* rec, u8* color, u8* obj);                                       // 0x801C6C80 (4th arg: object pointer in these callers)

s32  WaypointRef_IsValid(u8* key);                                                                    // 0x801C71EC

void fn_801ED34C(u8* arg0, s32 arg1);                                                         // 0x801ED34C

s32  rand(void);                                                                              // 0x80337150

extern f32 lbl_805FD59C;        // 0x805FD59C (80.0f)

extern f32 lbl_805FD5A0;        // 0x805FD5A0 (0.0001f)

extern f32 lbl_805FD5A4;        // 0x805FD5A4 (-0.0001f)

extern f32 lbl_805FD5A8;        // 0x805FD5A8 (1.0f)

extern f32 lbl_805FD5B0;        // 0x805FD5B0 (2^-32)
}

static const u32 kHashEnter = 0x4E2402DEu;  // "Enter"

extern "C" {
s32    SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);               // 0x801C80E0

void   Entity_HandleEvent(u8* obj, u8* event);                                                    // 0x801B5D94

u8*    Lightning_CreateStrand(u8* arg0, u32 arg1, f32* arg2, f32* arg3, u32 arg4, s32 arg5);          // 0x801BE620
}

struct Character;

extern "C" {
void TriggerEndCamera(Character* trigger, int a);

void GameEntity_Reset(u8* p, s32 a, s32 b);

void  Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58
}

static const u32 kEvtA29C69BA = 0xA29C69BAu;

extern "C" {
void TriggerZone_BuildJitteredBeam(u8* arg0, u8* arg1);  // 0x8006EF78

// Fires the "release" actions for one pending contact slot: the contact's action word at +0xA4,
// this object's own action word at +0x74, then the Exit event.
static void ReleaseContact(u8* p, u8* target) {
    u8* contact = *(u8**)(p + 0x9C);
    if (contact != NULL && ((*(u32*)(contact + 0xA4) >> 27) & 0xF)) {
        TriggerDoAction(contact + 0xA4, target, p);
    }
    if ((*(u32*)(p + 0x74) >> 27) & 0xF) {
        TriggerDoAction(p + 0x74, target, p);
    }
    EventSend(gEventMgr, p, p, kHashExit, 0, 0, 1, 0);
}
}

// A 4-byte waypoint key: u8, u8, u16 (copied as a unit).
static void Key4(u8* dst, const u8* src) {
    memcpy(dst, src, 4);
}

extern "C" {
// One random sample in [lo, hi): lo + (hi - lo) * (RandomU32() / 2^32).
static f32 RandRange(f32 lo, f32 hi) {
    f32 r = lbl_805FD5B0 * (f32)RandomU32();
    return lo + (hi - lo) * r;
}

// Moves the point pt by a random vector in the unit cube, made perpendicular to the direction
// stored at obj+0x1A0 (the random vector minus its projection onto that direction), scaled by t.
static void RandomPerpOffset(u8* obj, f32* pt, f32 t) {
    f32 one = lbl_805FD5A8;
    f32 lo = -one;
    f32 v0 = RandRange(lo, one);
    f32 v1 = RandRange(lo, one);
    f32 v2 = RandRange(lo, one);
    f32 dx = *(f32*)(obj + 0x1A0);
    f32 dy = *(f32*)(obj + 0x1A4);
    f32 dz = *(f32*)(obj + 0x1A8);
    f32 l2 = (dz * dz) + ((dx * dx) + (dy * dy));
    f32 p0, p1, p2;
    if (l2 <= lbl_805FD5A0 && l2 >= lbl_805FD5A4) {
        p0 = lbl_805FD598;
        p1 = lbl_805FD598;
        p2 = lbl_805FD598;
    } else {
        f32 dot = (dz * v2) + ((dx * v0) + (dy * v1));
        p0 = (dx * dot) / l2;
        p1 = (dy * dot) / l2;
        p2 = (dz * dot) / l2;
    }
    f32 w0 = v0 - p0;
    f32 w1 = v1 - p1;
    f32 w2 = v2 - p2;
    pt[0] = pt[0] + w0 * t;
    pt[1] = pt[1] + w1 * t;
    pt[2] = pt[2] + w2 * t;
}
}

extern "C" {
// 0x8006D574
// Sets up the camera trigger state of the object at arg0 for the given stage: the timer
// reset, a per-kind start value, the end-camera trigger and the final update call.
void TriggerZone_Reset(u8* arg0, s32 arg1, s32 arg2) {
    *(s32*)(arg0 + 0x1AC) = 0;
    *(s32*)(arg0 + 0x20C) = 2;
    s32 kind = *(s32*)(*(u8**)(arg0 + 0x9C) + 0x8);
    if (kind == (s32)0xBF9D7EB0 || kind == (s32)0xBC2C83D0) {
        *(f32*)(arg0 + 0x15C) = (f32)*(u8*)(*(u8**)(arg0 + 0x4) + 0x3C);
    } else if (kind == 0x6DB80004) {
        *(s32*)(arg0 + 0x158) = 0;
    }
    if (arg2 != 0) {
        if (*(s32*)(*(u8**)(arg0 + 0x4) + 0x2C) & 1) {
            TriggerEndCamera((Character*)arg0, 0);
        } else {
            TriggerEndCamera((Character*)arg0, 1);
        }
    } else {
        TriggerEndCamera((Character*)arg0, *(s32*)(arg0 + 0x1B0) & 1);
    }
    GameEntity_Reset(arg0, arg1, arg2);
}

// 0x8006D68C
// Teardown: removes the two entries at +0x17C from gEffectEntryList, posts event 0xC unless the flag
// 0x04000000 is set on the object at +0x4, releases the entry at +0x178 under a lock, frees the
// buffer at +0x204, then calls Entity_Teardown.
void TriggerZone_Teardown(u8* arg0) {
    ScopedLock lock;
    for (s32 i = 0; i < 2; i++) {
        u8* item = *(u8**)(arg0 + 0x17C + i * 4);
        if (item != NULL) {
            LightningTree_Free(gEffectEntryList, item);
            *(void**)(arg0 + 0x17C + i * 4) = NULL;
        }
    }
    if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        EventPost(0xC, arg0);
    }
    if (*(void**)(arg0 + 0x178) != NULL) {
        ScopedLockCtor(&lock);
        fn_801C849C(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
        *(void**)(arg0 + 0x178) = NULL;
        ScopedLockDtor(&lock, -1);
    }
    *(s32*)(arg0 + 0x1AC) = 0;
    if (*(void**)(arg0 + 0x204) != NULL) {
        TriggerZone_FreeBuffer(*(void**)(arg0 + 0x204));
        BufferFree(*(void**)(arg0 + 0x204));
        *(void**)(arg0 + 0x204) = NULL;
    }
    Entity_Teardown(arg0);
}

// 0x8006D83C
// Teardown: fires the trigger actions and an event for each of the 5 pending entries (slots 8 bytes apart
// from +0x1D4), releases the two list entries at +0x17C, posts event 0xC unless flag 0x04000000 is set on the
// child at +4, releases the effect at +0x178 under a scoped lock, then calls Entity_UnregisterOnDespawn.
void TriggerZone_Despawn(u8* arg0, s32 arg1) {
    u8* slot = arg0;
    s32 i;
    for (i = 0; i < 5; i++) {
        u8* entry = *(u8**)(slot + 0x1D4);
        if (entry != NULL) {
            *(u8**)(slot + 0x1D4) = NULL;
            u8* sub = *(u8**)(arg0 + 0x9C);
            if (sub != NULL) {
                if (((*(u32*)(sub + 0xA4) >> 27) & 0xF) != 0) {
                    TriggerDoAction(sub + 0xA4, entry, arg0);
                }
            }
            if (((*(u32*)(arg0 + 0x74) >> 27) & 0xF) != 0) {
                TriggerDoAction(arg0 + 0x74, entry, arg0);
            }
            EventSend(gEventMgr, arg0, arg0, kEvtA29C69BA, 0, 0, 1, 0);
        }
        slot += 8;
    }
    slot = arg0;
    for (i = 0; i < 2; i++) {
        u8* item = *(u8**)(slot + 0x17C);
        if (item != NULL) {
            LightningTree_Free(gEffectEntryList, item);
            *(u8**)(slot + 0x17C) = NULL;
        }
        slot += 4;
    }
    if ((*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000) == 0) {
        EventPost(0xC, arg0);
    }
    if (*(u8**)(arg0 + 0x178) != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        fn_801C849C(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
        *(u8**)(arg0 + 0x178) = NULL;
        ScopedLockDtor(&lock, -1);
    }
    Entity_UnregisterOnDespawn(arg0, arg1);
}

// 0x8006D9A0
// Counts active sub-entries: five 8-byte slots when the tag at +0x9C -> +8 is 0x6DB80004 (the
// virtual at 0x4C reports 0), otherwise five fixed pointer/flag fields.
s32 TriggerZone_CountContacts(u8* arg0) {
    s32 count = 0;
    u32 tag = *(u32*)(*(u8**)(arg0 + 0x9C) + 0x8);
    if (tag - 0x6DB80000u == 4u) {
        typedef s32 (*FnS)(void*);
        u8* cur = arg0;
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)(cur + 0x1D4);
            if (obj != 0 && (*(FnS*)(*(u8**)obj + 0x4C))(obj) == 0) {
                count += 1;
            }
            cur += 8;
        }
    } else {
        if (*(s32*)(arg0 + 0x1D4) != 0) count = 1;
        if (*(s32*)(arg0 + 0x1DC) != 0) count += 1;
        if (*(s32*)(arg0 + 0x1E4) != 0) count += 1;
        if (*(s32*)(arg0 + 0x1EC) != 0) count += 1;
        if (*(s32*)(arg0 + 0x1F4) != 0) count += 1;
    }
    return count;
}

// 0x8006DA84
// Enter handler of a trigger zone: fires the "enter" action slots (on the object's +0x9C
// definition and on itself) with arg1 as the activator, posts the "Enter" event, and, if the
// object has pending sub-entries (+0x1D4, 5 slots of 8 bytes) and no disable counter (+0x208),
// fires the "exit" actions for each of them. Finally, for flagged objects with a valid record
// key (+0x1FC), picks a follow-up key and hands the colour to AiCharacterSetWaypointGoal on arg1.
void TriggerZone_OnEnter(u8* arg0, u8* arg1) {
    u8* def = *(u8**)(arg0 + 0x9C);
    if (def != NULL && ((*(u32*)(def + 0x9C) >> 27) & 0xF)) {
        TriggerDoAction(def + 0x9C, arg1, arg0);
    }
    if ((*(u32*)(arg0 + 0x6C) >> 27) & 0xF) {
        TriggerDoAction(arg0 + 0x6C, arg1, arg0);
    }
    EventSend(gEventMgr, arg0, arg0, kHashEnter, 0, 0, 1, 0);

    if (*(s32*)(arg0 + 0x208) == 0) {
        f32 t = *(f32*)(arg0 + 0x1BC);
        if (t > lbl_805FD598) {
            *(f32*)(arg0 + 0x1C0) = t;
            u8* slot = arg0;
            for (u32 i = 0; i < 5; i++) {
                u8* who = *(u8**)(slot + 0x1D4);
                if (who != NULL) {
                    *(void**)(slot + 0x1D4) = NULL;
                    u8* d = *(u8**)(arg0 + 0x9C);
                    if (d != NULL && ((*(u32*)(d + 0xA4) >> 27) & 0xF)) {
                        TriggerDoAction(d + 0xA4, who, arg0);
                    }
                    if ((*(u32*)(arg0 + 0x74) >> 27) & 0xF) {
                        TriggerDoAction(arg0 + 0x74, who, arg0);
                    }
                    EventSend(gEventMgr, arg0, arg0, kHashExit, 0, 0, 1, 0);
                }
                slot += 8;
            }
        }
    }

    if ((*(s32*)(arg0 + 0x1B0) & 0x10) && (*(s32*)(*(u8**)(arg1 + 0x4) + 0x1C) & 0x20) &&
        WaypointRef_IsValid(arg0 + 0x1FC) != 0) {
        u8 key[4];
        Key4(key, arg0 + 0x1FC);
        u8* rec = WaypointRef_GetRecord(key);
        if (rec != NULL) {
            u8 pick[4];
            u8 out[4];
            u8 sel[4];
            u8 color[4];
            sel[0] = 0;
            sel[1] = 0;
            *(u16*)(sel + 2) = 0xFFFF;
            ZoneRefList_PickNext(out, rec, sel, arg1);
            if (WaypointRef_IsValid(out) != 0) {
                pick[0] = 0;
                pick[1] = 0;
                *(u16*)(pick + 2) = 0xFFFF;
                fn_801ED34C(pick, out[0]);
                pick[1] = out[1];
                *(u16*)(pick + 2) = *(u16*)(out + 2);
                Key4(color, pick);
                AiCharacterSetWaypointGoal(arg1, color, lbl_805FD59C);
            }
        }
    }
}

// 0x8006DCAC
// Handles a touch/hit of object q (target at +0x5C) on p: fires the trigger actions, keeps the
// five (target, time) slots at +0x1D4 and, once enough distinct targets have been collected,
// runs the "all hit" actions and notifies each target through TriggerZone_OnEnter.
void TriggerZone_OnTouch(u8* p, u8* q) {
    u8* t = *(u8**)(q + 0x5C);
    s32 i;

    if (t != NULL && *(s32*)(*(u8**)(p + 0x9C) + 0x8) == (s32)0x6DB80004 &&
        (*(IntVFn*)(*(u8**)t + 0x4C))(t) != 0) {
        return;
    }
    if (t != NULL && *(s32*)(*(u8**)(p + 0x9C) + 0x8) == (s32)0x6DB80004) {
        u8** a = *(u8***)(p + 0xA4);
        if (a != NULL) {
            u8* b = *a;
            if (b != NULL) {
                s32 idx = *(s32*)(b + 0x4);
                u8* ent = NULL;
                if (idx > -1) {
                    ent = **(u8***)b + idx * 0x30;
                }
                s32 key = 0;
                if (ent != NULL) key = *(s32*)(ent + 0x4);
                if ((u32)key != 0xA75C2DA2u) return;
            }
        }
    }
    if ((*(u32*)(p + 0x1D0) >> 27) & 0xF) {
        u8* tt = *(u8**)(q + 0x5C);
        if (tt != NULL) {
            *(u8**)(p + 0x1AC) = tt;
            TriggerDoAction(p + 0x1D0, p, tt);
            f32 f = *(f32*)(p + 0x1BC);
            *(u32*)(p + 0x1AC) = 0;
            if (f > lbl_805FD598) {
                *(f32*)(p + 0x1C0) = f;
                for (i = 0; i < 5; i++) {
                    u8* e = *(u8**)(p + i * 8 + 0x1D4);
                    if (e != NULL) {
                        *(u32*)(p + i * 8 + 0x1D4) = 0;
                        u8* sub = *(u8**)(p + 0x9C);
                        if (sub != NULL && ((*(u32*)(sub + 0xA4) >> 27) & 0xF)) {
                            TriggerDoAction(sub + 0xA4, e, p);
                        }
                        if ((*(u32*)(p + 0x74) >> 27) & 0xF) {
                            TriggerDoAction(p + 0x74, e, p);
                        }
                        EventSend(gEventMgr, p, p, kHashExit, 0, 0, 1, 0);
                    }
                }
            }
        }
    }
    if (t == NULL) return;

    if (*(s32*)(p + 0x208) != 0) {
        if (*(u32*)(p + 0x1B0) & 0x800) {
            for (i = 0; i < 5; i++) {
                if (*(u8**)(p + i * 8 + 0x1D4) == t) {
                    u8* sub = *(u8**)(p + 0x9C);
                    if (sub != NULL && ((*(u32*)(sub + 0xA0) >> 27) & 0xF)) {
                        TriggerDoAction(sub + 0xA0, t, p);
                    }
                    if ((*(u32*)(p + 0x70) >> 27) & 0xF) {
                        TriggerDoAction(p + 0x70, t, p);
                    }
                    *(u32*)(p + i * 8 + 0x1D8) = *(u32*)(p + 0x20C);
                    return;
                }
            }
        }
        // Find the target's slot (and remember the last empty one).
        s32 emptySlot = -1;
        s32 found = 0;
        for (i = 0; i < 5; i++) {
            u8* e = *(u8**)(p + i * 8 + 0x1D4);
            if (e == NULL) {
                emptySlot = i;
            } else if (e == t) {
                *(u32*)(p + i * 8 + 0x1D8) = *(u32*)(p + 0x20C);
                found = 1;
                break;
            }
        }
        if (found == 0) {
            if (emptySlot == -1) emptySlot = 0;
            *(u8**)(p + emptySlot * 8 + 0x1D4) = t;
            *(u32*)(p + emptySlot * 8 + 0x1D8) = *(u32*)(p + 0x20C);
        }
        if (*(u32*)(p + 0x1B0) & 0x800) return;
        if ((u32)TriggerZone_CountContacts(p) < *(u32*)(p + 0x208)) return;
        f32 f = *(f32*)(p + 0x1BC);
        *(u32*)(p + 0x1B0) = *(u32*)(p + 0x1B0) | 0x800;
        if (f > lbl_805FD598) {
            *(f32*)(p + 0x1C0) = f;
            for (i = 0; i < 5; i++) {
                u8* e = *(u8**)(p + i * 8 + 0x1D4);
                if (e != NULL) {
                    *(u32*)(p + i * 8 + 0x1D4) = 0;
                    u8* sub = *(u8**)(p + 0x9C);
                    if (sub != NULL && ((*(u32*)(sub + 0xA4) >> 27) & 0xF)) {
                        TriggerDoAction(sub + 0xA4, e, p);
                    }
                    if ((*(u32*)(p + 0x74) >> 27) & 0xF) {
                        TriggerDoAction(p + 0x74, e, p);
                    }
                    EventSend(gEventMgr, p, p, kHashExit, 0, 0, 1, 0);
                }
            }
        }
        TriggerDoAction(p + 0x1C4, p, p);
        for (i = 0; i < 5; i++) {
            u8* e = *(u8**)(p + i * 8 + 0x1D4);
            if (e != NULL) {
                TriggerZone_OnEnter(p, e);
            }
        }
    } else {
        s32 used = 0;
        for (i = 0; i < 5; i++) {
            u8* e = *(u8**)(p + i * 8 + 0x1D4);
            if (e == t) {
                u8* sub = *(u8**)(p + 0x9C);
                if (sub != NULL && ((*(u32*)(sub + 0xA0) >> 27) & 0xF)) {
                    TriggerDoAction(sub + 0xA0, t, p);
                }
                if ((*(u32*)(p + 0x70) >> 27) & 0xF) {
                    TriggerDoAction(p + 0x70, t, p);
                }
                *(u32*)(p + i * 8 + 0x1D8) = *(u32*)(p + 0x20C);
                return;
            }
            if (e != NULL) used++;
        }
        if ((*(u32*)(p + 0x1B0) & 0x20) && used > 0) return;
        for (i = 0; i < 5; i++) {
            if (*(u8**)(p + i * 8 + 0x1D4) == NULL &&
                (u32)(*(s32*)(p + 0x20C) - *(s32*)(p + i * 8 + 0x1D8)) > 2u) {
                *(u8**)(p + i * 8 + 0x1D4) = t;
                *(u32*)(p + i * 8 + 0x1D8) = *(u32*)(p + 0x20C);
                TriggerZone_OnEnter(p, t);
                return;
            }
        }
    }
}

// 0x8006E1A0
// Per-frame update of a trigger zone: ticks the cooldown timers, expires stale contact slots
// (5 slots of {object, frame stamp} from +0x1D4), fires release actions and the activation
// actions, then updates the zone effects.
void TriggerZone_Update(u8* p, f32 dt) {
    if (!(*(u32*)(*(u8**)(p + 0x4) + 0x20) & 1)) return;

    *(u32*)(p + 0x20C) += 1;
    for (s32 i = 0; i < 2; i++) {
        if (*(s32*)(p + 0x17C + i * 4) != 0) TriggerZone_BuildJitteredBeam(p, *(u8**)(p + 0x17C + i * 4));  // r4 = the slot just tested
    }
    if (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x04000000) return;

    f32 t = *(f32*)(p + 0x1B8);
    if (t > lbl_805FD598) *(f32*)(p + 0x1B8) = t - dt;
    t = *(f32*)(p + 0x1C0);
    if (t > lbl_805FD598) {
        *(f32*)(p + 0x1C0) = t - dt;
        return;
    }

    if (*(s32*)(p + 0x208) != 0 && (*(u32*)(p + 0x1B0) & 0x800)) {
        s32 live = 0;
        for (s32 i = 0; i < 5; i++) {
            if (*(u8**)(p + 0x1D4 + i * 8) != NULL) {
                if ((u32)(*(u32*)(p + 0x20C) - *(u32*)(p + 0x1D8 + i * 8)) > 1u) {
                    *(u8**)(p + 0x1D4 + i * 8) = NULL;
                } else {
                    live++;
                }
            }
        }
        if (live == 0) {
            *(u32*)(p + 0x1B0) &= ~0x800u;
            TriggerDoAction(p + 0x1C8, p, p);
            return;
        }
    } else {
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)(p + 0x1D4 + i * 8);
            if (obj != NULL && (u32)(*(u32*)(p + 0x20C) - *(u32*)(p + 0x1D8 + i * 8)) > 1u) {
                ReleaseContact(p, obj);
                *(u8**)(p + 0x1D4 + i * 8) = NULL;
                return;
            }
        }
    }

    u32 flags = *(u32*)(p + 0x1B0);
    bool ready = false;
    if (flags & 0x200) {
        if (*(f32*)(p + 0x1C0) <= lbl_805FD598) ready = true;
    }
    if (!ready) {
        if (flags & 0x400) {
            void* fx = *(void**)(p + 0xA4);
            if (fx != NULL) fn_801ACBEC(fx, dt);
        }
        return;
    }

    if (flags & 0x2) {
        s32* fx = *(s32**)(p + 0xA4);
        if (fx != NULL && *fx != 0) {
            EventSend(gEventMgr, p, p, kHashActivate, 0, 0, 1, 0);
            *(u32*)(p + 0x1B0) &= ~2u;
        }
    }
    if (*(u32*)(p + 0x1B0) & 0x400) {
        void* fx = *(void**)(p + 0xA4);
        if (fx != NULL) fn_801ACBEC(fx, dt);
    }
    if (TriggerDoAction(p + 0x1CC, p, NULL) != 0) {
        TriggerDoAction(p + 0x1D0, p, NULL);
        f32 cooldown = *(f32*)(p + 0x1BC);
        if (cooldown > lbl_805FD598) {
            *(f32*)(p + 0x1C0) = cooldown;
            for (u32 i = 0; i < 5u; i++) {
                u8* obj = *(u8**)(p + 0x1D4 + i * 8);
                if (obj != NULL) {
                    *(u8**)(p + 0x1D4 + i * 8) = NULL;
                    ReleaseContact(p, obj);
                }
            }
        }
    }
    if (*(u16*)(p + 0x100) != 0) ZoneEffectsUpdate(p + 0xFC, dt);
}

// 0x8006E600
// Script event handler for the effect events 11..14 (field 0 bits 20..26 select the event):
// 11 spawns effect arg1+4 at +0x194 and orients its nodes along +0x1A0, 12 removes it, 13 / 14
// create / remove the two list entries at +0x17C. Always ends with Entity_HandleEvent.
void TriggerZone_HandleEvent(u8* arg0, u8* arg1) {
    u32 kind = (*(u32*)arg1 >> 20) & 0x7F;
    switch (kind) {
    case 11: {
        s32 effect = *(s32*)(arg1 + 0x4);
        if (effect != 0) {
            if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
                u8* ev = (u8*)EventPost(0xB, arg0);
                if (ev != NULL) *(s32*)(ev + 0x4) = effect;
            }
            if (*(u8**)(arg0 + 0x178) == NULL) {
                ScopedLock lock;
                ScopedLockCtor(&lock);
                f32 pos[4];
                pos[0] = *(f32*)(arg0 + 0x194);
                pos[1] = *(f32*)(arg0 + 0x198);
                pos[2] = *(f32*)(arg0 + 0x19C);
                pos[3] = lbl_805FD598;
                SpawnEffectAt(gParticleEffectMgr, (u32)effect, pos, (u8**)(arg0 + 0x178));
                u8* fx = *(u8**)(arg0 + 0x178);
                if (fx != NULL) {
                    f32 d[4];
                    d[0] = *(f32*)(arg0 + 0x1A0);
                    d[1] = *(f32*)(arg0 + 0x1A4);
                    d[2] = *(f32*)(arg0 + 0x1A8);
                    d[3] = lbl_805FD598;
                    s32 isZero = 0;
                    if (d[0] <= lbl_805FD5A0 && d[0] >= lbl_805FD5A4 &&
                        d[1] <= lbl_805FD5A0 && d[1] >= lbl_805FD5A4 &&
                        d[2] <= lbl_805FD5A0 && d[2] >= lbl_805FD5A4 &&
                        d[3] <= lbl_805FD5A0 && d[3] >= lbl_805FD5A4) {
                        isZero = 1;
                    }
                    s32 n = *(s32*)(fx + 0xC);
                    if (isZero != 0) {
                        // Direction is ~0: orient the effect nodes along +Z.
                        for (s32 i = 0; i < n; i++) {
                            u8* node = *(u8**)(fx + i * 4 + 0x14);
                            if (node != NULL) {
                                *(f32*)(node + 0x30) = lbl_805FD598;
                                *(f32*)(node + 0x34) = lbl_805FD598;
                                *(f32*)(node + 0x38) = lbl_805FD5A8;
                                *(f32*)(node + 0x3C) = lbl_805FD598;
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
                }
                ScopedLockDtor(&lock, -1);
            }
        }
        break;
    }
    case 12: {
        if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
            EventPost(0xC, arg0);
        }
        if (*(u8**)(arg0 + 0x178) != NULL) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            fn_801C849C(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
            *(u8**)(arg0 + 0x178) = NULL;
            ScopedLockDtor(&lock, -1);
        }
        break;
    }
    case 13: {
        if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
            EventPost(0xD, arg0);
        }
        u8* p = arg0;
        for (s32 i = 0; i < 2; i++, p += 4) {
            f32 pos[3];
            pos[0] = *(f32*)(arg0 + 0x194);
            pos[1] = *(f32*)(arg0 + 0x198);
            pos[2] = *(f32*)(arg0 + 0x19C);
            if (*(u8**)(p + 0x17C) == NULL) {
                u8* e = Lightning_CreateStrand(gEffectEntryList, *(u32*)(arg0 + 0x16C), pos, pos, 0, 0);
                *(u8**)(p + 0x17C) = e;
                if (e != NULL) TriggerZone_BuildJitteredBeam(arg0, e);
            }
        }
        break;
    }
    case 14: {
        if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
            EventPost(0xE, arg0);
        }
        u8* p = arg0;
        for (s32 i = 0; i < 2; i++, p += 4) {
            u8* e = *(u8**)(p + 0x17C);
            if (e != NULL) {
                LightningTree_Free(gEffectEntryList, e);
                *(u8**)(p + 0x17C) = NULL;
            }
        }
        *(s32*)(arg0 + 0x168) = 0;
        break;
    }
    default:
        break;
    }
    Entity_HandleEvent(arg0, arg1);
}

// 0x8006EF78
// Builds a jittered line segment: start = arg0+0x194, end = start + dir(+0x1A0) * length(+0x160);
// each endpoint is nudged by a random perpendicular offset (scale +0x164), then the two points
// are written to the first and last 3-float slot of the point array at arg1+0x4C (count at
// arg1+0x38), in random order.
void TriggerZone_BuildJitteredBeam(u8* arg0, u8* arg1) {
    f32 len = *(f32*)(arg0 + 0x160);
    f32 t = *(f32*)(arg0 + 0x164);
    f32 a[3];
    f32 b[3];
    a[0] = *(f32*)(arg0 + 0x194);
    a[1] = *(f32*)(arg0 + 0x198);
    a[2] = *(f32*)(arg0 + 0x19C);
    b[0] = a[0] + *(f32*)(arg0 + 0x1A0) * len;
    b[1] = a[1] + *(f32*)(arg0 + 0x1A4) * len;
    b[2] = a[2] + *(f32*)(arg0 + 0x1A8) * len;

    RandomPerpOffset(arg0, a, t);
    RandomPerpOffset(arg0, b, t);

    u8* last = arg1 + (*(s32*)(arg1 + 0x38) - 1) * 0xC;
    const f32* first = (rand() % 2 != 0) ? a : b;
    const f32* second = (first == a) ? b : a;
    *(f32*)(arg1 + 0x4C) = first[0];
    *(f32*)(arg1 + 0x50) = first[1];
    *(f32*)(arg1 + 0x54) = first[2];
    *(f32*)(last + 0x4C) = second[0];
    *(f32*)(last + 0x50) = second[1];
    *(f32*)(last + 0x54) = second[2];
}
}

#include "game/node_ref.h"

extern "C" {
// 0x801ED34C
// Writes the 4-bit value arg1 into the high nibble of the byte at arg0, unless bit 0x80 of that byte is set.
void fn_801ED34C(u8* arg0, s32 arg1) {
    // The reference word is read and written as a whole so the code does not depend on byte order.
    u8 temp_r5 = NodeRefByte0(NodeRefWord(arg0));
    if (!((temp_r5 >> 4U) & 8)) {
        NodeRefSetByte0(arg0, temp_r5 | ((arg1 * 0x10) & 0xF0));
    }
}
}

extern "C" {
extern f32 lbl_803C56F0[];  // 0x803C56F0
}

extern "C" {
// 0x8006F580
void fn_8006F580(void) {
    lbl_803C56F0[0] = lbl_805FD598;
    lbl_803C56F0[1] = lbl_805FD5A8;
    lbl_803C56F0[2] = lbl_805FD598;
}
}
