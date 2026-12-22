#include <math.h>
#include <stdint.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/math.h"
#include <string.h>
#include "revolution.h"
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8*   fn_8006FBDC(void);                                               // 0x8006FBDC

void  ReactorLeak_SetCurrentLeak(u8* obj, s32 a);                                     // 0x800974AC

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);            // 0x80146180 (rotate quat about axis)

void  AnimActor_Update(u8* obj, f32 t);                                     // 0x8018A948

extern f32  lbl_805FDC48;          // 0x805FDC48 (0.16f)

s32  Experiment_GetGrade(void* ray);                                         // 0x80070458 (really returns gExperimentGrade)

void PlayExperimentSound(void* owner, u32 id, s32 vol);

void StopExperimentSound(void* owner, u32 id);

void ReactorFastener_SetLeakLevel(u8* p, s32 b);                                       // 0x800980F8

void fn_800712B4(void);                                               // 0x800712B4

void fn_800712B8(void);                                               // 0x800712B8

extern f32 lbl_80346FA0[];          // 0x80346FA0

extern f32 lbl_80347040[];          // 0x80347040

extern f32 lbl_80347050[];          // 0x80347050

extern f32 lbl_80347060[];          // 0x80347060
}

static const u32 kHashRattle = 0x1228CC56u;    // "reactor_leak_plate_rattle_01"

extern "C" {
void   ReactorLeak_SortRingSlots(u8* p);                                            // 0x80096F6C

void   ReactorLeak_SetLeakEffect(u8* obj, s32 mode);                                // 0x800980C8

void   ReactorLightSetLevelColour(u8* p, s32 b);                                     // 0x800988F0

u8*    MotionRecognizers_GetList(void);                                             // 0x801B3308

void   PtrListAddUnique(u8* p, u8* q);                                     // 0x801B3310

void*  MemAllocCounted(s32 n);                                            // 0x801D40E0

void   PlanarTiltDetector_SetBasis(u8* p, const f32* fwd, const f32* up);             // 0x801F6CC4

u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814

void   AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                    // 0x8020B1C8

extern f32 lbl_80347010[];               // table indexed by Experiment_GetGrade

extern void* gVoiceSfxHandle;               // voice SFX handle
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VCallFn)(void* obj, s32 arg);  // vtable +0x18: per-object init call

typedef s32 (*VQueryFn)(void* obj);           // vtable +0xBC

extern "C" {
u32 RandomU32(void);

void ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

void ReactorShell_Init(u8* dst, u8* nameBytes, u8* owner, s32 index);         // 0x800975D0

void ReactorFastener_Init(u8* obj, u8* owner, s32 a, s32 b);                     // 0x80097A18

f32 fn_80098700(u8* p);                                                 // 0x80098700

void ReactorHeart_Init(u8* p);                                                // 0x80098E74

extern u8 gWorldState[];                // 0x803E6D00

extern u8 lbl_8035C1D0[];               // 0x8035C1D0 (27 byte pairs)
}

extern "C++" s32 gZoneResourceSize;     // 0x805FB94C

static const u32 kHashReactorHeart     = 0xC0DE24D7u;  // "reactor_heartA"

static const u32 kHashReactorHammer    = 0xE1BE67D3u;  // "reactor_hammerA"

static const u32 kHashReactorScrewdrv  = 0x95E820FDu;  // "reactor_screwdriverA"

static const u32 kHashReactorBolts     = 0x92532DB8u;  // "reactor_boltsA"

static const u32 kHashReactorScrews    = 0xE812600Fu;  // "reactor_screwsA"

static const u32 kHashReactorLightning = 0x6BE98B20u;  // "reactor_lightningA"

static const u32 kHashReactorLights    = 0x8033D138u;  // "reactor_lightsA"

static const u32 kHashReactorLightsAlt = 0x193A8082u;  // unresolved; handled like the lights hash

extern "C" {
void __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void ExperimentBase_Delete(u8* p, s32 a);                           // 0x8006FAF4

u8* PlanarTiltDetector_Delete(u8* p, s32 del);                          // 0x801F69B8

u8* SpikeRecognizer_Delete(u8* p, s32 del);                          // 0x801F9598

u8* fn_80097590(u8* p, s32 del);                          // 0x80097590

void operator_delete(void* p);

extern u8 gReactorLeakExperimentVtable[];
}

// Helper types for the vtable and dispatch calls in this file.
typedef void (*ObjMethod14Fn)(void* obj, s32 arg);

extern "C++" void* gEventMgr;

extern "C" {
void    EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void    ExperimentBase_Reset(u8* p);                                                              // 0x80070460

void    ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                                                // 0x800712BC

extern f32 lbl_805FDB68;     // 0x805FDB68
}

extern f32 lbl_805FDB28;

extern u32 gReactorLeakMeterSounds[];

typedef void (*VFnVoid)(u8*);

// ReactorShell_Clear is defined with C++ linkage in small_8009c.cpp, so it is declared outside extern "C".
void ReactorShell_Clear(u8* p);  // 0x80097750

extern "C" {
void  ReactorFastener_Reset(u8* p);                                                     // 0x80097B78

void  ReactorHeart_Reset(u8* p);                                                     // 0x80099078

void  PtrArray_Remove(u8* p, u8* key);                                            // 0x801B3378

void  Sound_ClearReverb(void* h, s32 on);                                           // 0x8020B1D4

s32 ReactorLeakDirectionOctant(f32* dir);                                                                   // 0x80097064

void ReactorFastener_GetLocatorPos(u8* out, u8* obj);                                                          // 0x80097BCC

s32 ReactorLeak_PickLeakLevel(u8* p);                                                                      // 0x800972CC

void ReactorLeak_SetRingLightColor(u8* obj, f32* color);                                                       // 0x8009875C

f64 floor(f64 x);                                                                      // 0x8033ED6C (floor)

f64 fn_8033F1F4(f64 x);                                                                      // 0x8033F1F4 (acos)

extern f32 lbl_805FDB2C;  // 2.3283064e-10f (1 / 2^32)

extern f32 lbl_805FDB38;  // -1.0f

extern f32 lbl_805FDB3C;  // 50.0f

extern f32 lbl_805FDB64;  // 1.0f

extern f32 lbl_805FDB74;  // 0.125f

extern f32 lbl_805FDB84;  // 2 / pi

extern f32 lbl_805FDB88;  // 4.0f

extern f32 lbl_805FDB8C;  // 11.0f

extern s32 lbl_80347090[];  // per-difficulty mode table

extern f32 lbl_803470B0[];

extern f32 lbl_803470C0[];

extern f32 lbl_803470D0[];

extern f32 lbl_803470E0[];

extern s32 lbl_80347150[];

extern s32 lbl_80347160[];

extern s32 lbl_80347170[];

extern s32 lbl_80347180[];

static const u32 kSndLeak1 = 0x10461444u;      // "reactor_leak_level_1_leak_01"

static const u32 kSndLeak2 = 0x29CB2881u;      // "reactor_leak_level_2_leak_01"

static const u32 kSndLeak3 = 0x3EB03CC2u;      // "reactor_leak_level_3_leak_01"

static const u32 kSndRattle = 0x1228CC56u;     // "reactor_leak_plate_rattle_01"
}

typedef void (*VirtVoidFn)(u8*, s32);

static const u32 kEvt6CCBDF09 = 0x6CCBDF09u;

extern f32 lbl_805FDB60;

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void app_PlayMusic(u32, f32);

extern "C" {
void ReactorLeak_Clear(u8* arg0);  // 0x80094C0C

void ReactorLeak_SetupShells(u8* p);  // 0x800946E0

void ReactorLeak_FindZoneObjects(u8* p);  // 0x8009487C
}

static inline f32 Clamp01(f32 v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// Number of occupied slots (slot + 0x26C > 0) among the *(p + 0x1B4) pointers at p + 0x9C.
static s32 CountActiveSlots(u8* p) {
    s32 n = 0;
    s32 cnt = *(s32*)(p + 0x1B4);
    for (s32 i = 0; i < cnt; i++) {
        u8* slot = *(u8**)(p + 0x9C + i * 4);
        if (slot != NULL && *(u8*)(slot + 0x26C) > 0) n++;
    }
    return n;
}

// Lazily creates the shared voice SFX handle.
static inline void EnsureVoiceHandle() {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

extern "C" {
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

// Number of slots (pointer array at +0x9C, count at +0x1B4) whose object has a leak level > 0.
static s32 CountLeaking(u8* p) {
    s32 n = *(s32*)(p + 0x1B4);
    s32 cnt = 0;
    for (s32 i = 0; i < n; i++) {
        u8* slot = *(u8**)(p + 0x9C + i * 4);
        if (slot != NULL && *(u8*)(slot + 0x26C) > 0) cnt++;
    }
    return cnt;
}
}

extern "C" {
// 0x80094330
u8* ReactorLeak_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u8**)(arg0 + 0x4) = gReactorLeakExperimentVtable;
        ReactorLeak_Clear(arg0);
        __destroy_arr(arg0 + 0x384, (void (*)(void*, s32))fn_80097590, 0x20, 0x1B);
        PlanarTiltDetector_Delete(arg0 + 0x294, -1);
        SpikeRecognizer_Delete(arg0 + 0x1E0, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800943CC
// Init: releases the object at +0x1D8, sets the difficulty value at +0x35C, clears the eight
// slots at +0x194, sets defaults and the two fixed orientation vectors for PlanarTiltDetector_SetBasis.
void ReactorLeak_Init(u8* self) {
    u8* old = *(u8**)(self + 0x1D8);
    if (old != NULL) {
        ReactorLeak_SetLeakEffect(old, 0);
        *(u8**)(self + 0x1DC) = *(u8**)(self + 0x1D8);
    }
    *(s32*)(self + 0x1D8) = 0;
    *(s32*)(self + 0x1DC) = 0;
    f32 diff = lbl_80347010[Experiment_GetGrade(NULL)];
    *(f32*)(self + 0x360) = -1.0f;
    *(f32*)(self + 0x35C) = diff;
    ReactorLeak_FindZoneObjects(self);
    ReactorLeak_SetupShells(self);
    ReactorLeak_SortRingSlots(self);
    for (s32 i = 0; i < 8; i++) ReactorLightSetLevelColour(((u8**)(self + 0x194))[i], 0);
    *(f32*)(self + 0x358) = 50.0f;
    *(f32*)(self + 0x36C) = 0.0f;
    *(u8*)(self + 0x370) = 0;
    *(f32*)(self + 0x378) = 0.0f;
    *(s32*)(self + 0x37C) = 0;
    *(f32*)(self + 0x374) = -1.0f;
    *(s32*)(self + 0x278) = 1;
    *(f32*)(self + 0x274) = 0.25f;
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0x1E0);
    Vec3 fwd = Vec3Normalized(Vec3{ 0.0f, 0.0f, -1.0f });
    Vec3 up = Vec3Normalized(Vec3{ 0.0f, -1.0f, 0.0f });
    PlanarTiltDetector_SetBasis(self + 0x294, &fwd.x, &up.x);
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0x294);
    EnsureVoiceHandle();
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
    *(s32*)(self + 0x380) = -1;
}

// 0x800946E0
// For each of the 27 slots: builds a record from the two name bytes, then picks (by random roll) which of
// the matching reactor objects (per team, 0x38D/0x38C counts) become the flagged one and links them up.
void ReactorLeak_SetupShells(u8* p) {
    u8* slot = p;
    u8* rec = p + 0x384;
    const u8* names = lbl_8035C1D0;
    for (s32 s = 0; s < 0x1B; s++) {
        u8 pair[2];
        pair[0] = names[0];
        pair[1] = names[1];
        ReactorShell_Init(rec, pair, *(u8**)(p + 0x90), s);
        u32 total = (u32)*(u8*)(slot + 0x38C) + (u32)*(u8*)(slot + 0x38D);
        s32 roll = (s32)(RandomU32() % total);
        for (s32 team = 0; team < 2; team++) {
            u8* dst = slot;
            for (s32 n = 0;; n++) {
                s32 limit;
                if (team == 1)      limit = *(u8*)(slot + 0x38C);
                else if (team == 0) limit = *(u8*)(slot + 0x38D);
                else                limit = -1;
                if (n >= limit) break;
                u8* found = 0;
                s32 cnt = *(s32*)(p + 0x1B4);
                for (s32 k = 0; k < cnt; k++) {
                    u8* cand = *(u8**)(p + 0x9C + k * 4);
                    if (team == (*(VQueryFn*)(*(u8**)cand + 0xBC))(cand) &&
                        *(s32*)(*(u8**)(p + 0x9C + k * 4) + 0x268) < 0) {
                        found = *(u8**)(p + 0x9C + k * 4);
                        break;
                    }
                }
                if (team == 1)      *(u8**)(dst + 0x398) = found;
                else if (team == 0) *(u8**)(dst + 0x390) = found;
                ReactorFastener_Init(found, *(u8**)(p + 0x90), s, n);
                *(u8*)(found + 0x26E) = (u8)(roll == 0);
                roll--;
                dst += 4;
            }
        }
        rec += 0x20;
        slot += 0x20;
        names += 2;
    }
}

// 0x8009487C
// Scans the zone's flagged objects and registers the reactor parts: heart, hammer, screwdriver, bolts
// (<= 0x22), screws (<= 0x1C), lightning, and the light objects; then initialises the collected objects.
void ReactorLeak_FindZoneObjects(u8* p) {
    u8* lightning = 0;
    *(s32*)(p + 0x1B4) = 0;
    u8* lightSlot = p;
    s32 nBolts = 0;
    s32 nScrews = 0;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(zone + 0x94) + *(s32*)(zone + 0x98);
    s32 recOff = 0;
    s32 ptrOff = 0;
    for (s32 i = 0; i < total; i++) {
        zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        s32 nFirst = *(s32*)(zone + 0x94);
        u8* obj;
        u8* rec;
        if (i < nFirst) {
            obj = *(u8**)(*(u8**)(zone + 0x120) + ptrOff);
            rec = *(u8**)(zone + 0x8C) + recOff;
        } else {
            s32 j = i - nFirst;
            obj = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            rec = *(u8**)(zone + 0x90) + (j << 6);
        }
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != 0) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 hash = info ? *(u32*)(info + 0x8) : 0;
            if (hash == kHashReactorHeart) {
                *(u8**)(p + 0x90) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                ReactorHeart_Init(*(u8**)(p + 0x90));
            } else if (hash == kHashReactorHammer) {
                *(u8**)(p + 0x94) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u32*)(*(u8**)(p + 0x94) + 0x15C) |= 0x200000;
                u8* h = *(u8**)(p + 0x94);
                (*(VQueryFn*)(*(u8**)h + 0xBC))(h);
            } else if (hash == kHashReactorScrewdrv) {
                *(u8**)(p + 0x98) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                u8* sd = *(u8**)(p + 0x98);
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VCallFn*)(*(u8**)sd + 0x18))(sd, 1);
                ScopedLockDtor(&lock, -1);
            } else if (hash == kHashReactorBolts) {
                ScopedLock lock;
                *(u32*)(obj + 0x15C) |= 0x400000;
                ScopedLockCtor(&lock);
                (*(VCallFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
                if (nBolts < 0x22) {
                    nBolts++;
                    *(u8**)(p + 0x9C + *(s32*)(p + 0x1B4) * 4) = obj;
                    *(s32*)(p + 0x1B4) = *(s32*)(p + 0x1B4) + 1;
                }
            } else if (hash == kHashReactorScrews) {
                ScopedLock lock;
                *(u32*)(obj + 0x15C) |= 0x400000;
                ScopedLockCtor(&lock);
                (*(VCallFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
                if (nScrews < 0x1C) {
                    nScrews++;
                    *(u8**)(p + 0x9C + *(s32*)(p + 0x1B4) * 4) = obj;
                    *(s32*)(p + 0x1B4) = *(s32*)(p + 0x1B4) + 1;
                }
            } else if (hash == kHashReactorLights || hash == kHashReactorLightsAlt) {
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u8**)(lightSlot + 0x194) = obj;
                fn_80098700(obj);
                lightSlot += 4;
            } else if (hash == kHashReactorLightning) {
                ScopedLock lock;
                lightning = obj;
                ScopedLockCtor(&lock);
                (*(VCallFn*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
            }
        }
        recOff += 0x40;
        ptrOff += 4;
    }
    *(u8**)(*(u8**)(p + 0x90) + 0x264) = lightning;
    for (s32 k = 0; k < *(s32*)(p + 0x1B4); k++) {
        ReactorFastener_SetLeakLevel(*(u8**)(p + 0x9C + k * 4), 0);
        ReactorLeak_SetLeakEffect(*(u8**)(p + 0x9C + k * 4), 0);
    }
}

// 0x80094C0C
// Resets the playing-state record: clears the 27 entries at +0x384, releases the +0x9C slots,
// resets the sound and random-timer fields, stops the related sounds and gets the voice handle.
void ReactorLeak_Clear(u8* arg0) {
    for (s32 k = 0; k < 27; k++) ReactorShell_Clear(arg0 + 0x384 + k * 0x20);
    for (s32 k = 0; k < *(s32*)(arg0 + 0x1B4); k++) {
        ReactorFastener_Reset((u8*)*(void**)(arg0 + 0x9C + k * 4));
        *(void**)(arg0 + 0x9C + k * 4) = NULL;
    }
    *(s32*)(arg0 + 0x1B4) = 0;
    ReactorHeart_Reset((u8*)*(void**)(arg0 + 0x90));
    *(void**)(arg0 + 0x90) = NULL;
    u8* o = *(u8**)(arg0 + 0x94);
    *(s32*)(arg0 + 0x98) = 0;
    (*(VFnVoid*)(*(u8**)o + 0xC0))(o);
    *(void**)(arg0 + 0x94) = NULL;
    *(f32*)(arg0 + 0x35C) = lbl_805FDB28;
    *(f32*)(arg0 + 0x360) = lbl_805FDB28;
    *(f32*)(arg0 + 0x364) = lbl_805FDB28;
    f32 rnd = 2.3283064e-10f * (f32)RandomU32();
    *(f32*)(arg0 + 0x8C) = lbl_805FDB28;
    u8* q = *(u8**)(arg0 + 0x1D8);
    *(f32*)(arg0 + 0x368) = rnd;
    if (q != NULL) {
        ReactorLeak_SetLeakEffect(q, 0);
        *(void**)(arg0 + 0x1DC) = *(void**)(arg0 + 0x1D8);
    }
    *(void**)(arg0 + 0x1D8) = NULL;
    *(void**)(arg0 + 0x1DC) = NULL;
    *(f32*)(arg0 + 0x36C) = lbl_805FDB28;
    *(u8*)(arg0 + 0x370) = 0;
    u8* a = MotionRecognizers_GetList();
    PtrArray_Remove(a, arg0 + 0x294);
    u8* b = MotionRecognizers_GetList();
    PtrArray_Remove(b, arg0 + 0x1E0);
    StopExperimentSound(NULL, 0x10461444U);
    StopExperimentSound(NULL, 0x29CB2881U);
    StopExperimentSound(NULL, 0x3EB03CC2U);
    for (s32 k = 0; k < 3; k++) StopExperimentSound(NULL, gReactorLeakMeterSounds[k]);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    Sound_ClearReverb(gVoiceSfxHandle, 0);
}

// 0x80094E08
// Teardown: for the objects at +0x90, +0x9C.. (count at +0x1B4) and +0x94, calls virtual slot 0x14 (arg 1) under
// a scoped lock and then sends event 0x6CCBDF09 to each; finally calls ReactorLeak_Clear and ReactorLeak_Init.
void ReactorLeak_ResetGame(u8* arg0) {
    ScopedLock lock;
    u8* obj = *(u8**)(arg0 + 0x90);
    if (obj != NULL) {
        ScopedLockCtor(&lock);
        (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x90), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
    }
    u8* slot = arg0;
    s32 i;
    for (i = 0; i < *(s32*)(arg0 + 0x1B4); i++) {
        obj = *(u8**)(slot + 0x9C);
        if (obj != NULL) {
            ScopedLockCtor(&lock);
            (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
            ScopedLockDtor(&lock, -1);
            EventSend(gEventMgr, *(u8**)(slot + 0x9C), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
        }
        slot += 4;
    }
    obj = *(u8**)(arg0 + 0x94);
    if (obj != NULL) {
        ScopedLockCtor(&lock);
        (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
    }
    ReactorLeak_Clear(arg0);
    ReactorLeak_Init(arg0);
}
}

// 0x80094F88
extern "C" f32 ReactorLeak_GetMeter(u8* a3) {
    return lbl_805FDB60 * *(f32*)(a3 + 0x35C);
}

// 0x80094FA8
extern "C" void ReactorLeak_StartMusic(void) {
    app_PlayMusic(0xEC22BE9E, lbl_805FDB64);
}

extern "C" {
// 0x80094FB8
// Broadcasts event 0xCA90298E to the slot objects, then sets the value at +0x358 as the state word.
void ReactorLeak_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    BroadcastSlotEvents(arg0, 0xCA90298EU);
    f32 f2 = *(f32*)(arg0 + 0x358);
    ExperimentHudSetCountdown(arg0, (s32)f2, (s32)(f2 <= lbl_805FDB68));
}
}

// 0x80095158
extern "C" void ReactorLeak_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

extern "C" {
// 0x80095BEC
// Leak-plate controller: when enough time has passed (interpolated from the difficulty tables) a
// random eligible slot (can leak, not leaking yet) starts leaking with a level-dependent sound;
// starts/stops the rattle loop when the first slot starts/the last slot stops leaking.
void ReactorLeak_UpdateLeakSpawner(u8* p, f32 dt) {
    s32 before = CountLeaking(p);
    *(f32*)(p + 0x364) = *(f32*)(p + 0x364) + dt;
    s32 now = CountLeaking(p);

    bool fire;
    if (now >= lbl_80347180[Experiment_GetGrade(NULL)]) {  // r3 leftover: Experiment_GetGrade takes no argument
        fire = false;
    } else {
        f32 k = lbl_805FDB64 - (*(f32*)(p + 0x358) / lbl_805FDB3C);
        if (lbl_80347090[Experiment_GetGrade(NULL)] == 2) k = k * k;
        f32 lo = lbl_803470B0[Experiment_GetGrade(NULL)];
        f32 lo2 = k * (lbl_803470D0[Experiment_GetGrade(NULL)] - lo);
        f32 minT = lbl_803470B0[Experiment_GetGrade(NULL)] + lo2;
        f32 hi = lbl_803470C0[Experiment_GetGrade(NULL)];
        f32 hi2 = k * (lbl_803470E0[Experiment_GetGrade(NULL)] - hi);
        fire = *(f32*)(p + 0x364) >= minT + *(f32*)(p + 0x368) * ((lbl_803470C0[Experiment_GetGrade(NULL)] + hi2) - minT);
    }

    if (fire) {
        RandomU32();
        s32 n = *(s32*)(p + 0x1B4);
        u32 eligible = 0;
        for (s32 i = 0; i < n; i++) {
            u8* slot = *(u8**)(p + 0x9C + i * 4);
            if (*(u8*)(slot + 0x26E) != 0 && *(u8*)(slot + 0x26C) == 0) eligible++;
        }
        u32 pick = RandomU32();
        // the original divides unchecked (divwu); with no eligible slot the pick is never used
        pick = (eligible != 0) ? (pick % eligible) : 0;
        n = *(s32*)(p + 0x1B4);
        for (s32 i = 0; i < n; i++) {
            u8* slot = *(u8**)(p + 0x9C + i * 4);
            if (*(u8*)(slot + 0x26E) != 0 && *(u8*)(slot + 0x26C) == 0) {
                if (pick == 0) {
                    s32 level = 0;
                    switch (ReactorLeak_PickLeakLevel(p)) {
                        case 0:
                            level = lbl_80347150[Experiment_GetGrade(NULL)];
                            PlayExperimentSound(NULL, kSndLeak1, 1);
                            break;
                        case 1:
                            level = lbl_80347160[Experiment_GetGrade(NULL)];
                            PlayExperimentSound(NULL, kSndLeak2, 1);
                            break;
                        case 2:
                            level = lbl_80347170[Experiment_GetGrade(NULL)];
                            PlayExperimentSound(NULL, kSndLeak3, 1);
                            break;
                        default:
                            break;
                    }
                    ReactorFastener_SetLeakLevel(*(u8**)(p + i * 4 + 0x9C), level);
                    break;
                }
                pick--;
            }
        }
        *(f32*)(p + 0x364) = lbl_805FDB28;
        *(f32*)(p + 0x368) = lbl_805FDB2C * (f32)RandomU32();
    }

    if (before == 0) {
        if (CountLeaking(p) > 0) PlayExperimentSound(NULL, kSndRattle, 1);
    } else if (before > 0) {
        if (CountLeaking(p) == 0) StopExperimentSound(NULL, kSndRattle);
    }
}

// 0x80096038
// Picks, for each of 8 direction buckets (ReactorLeakDirectionOctant on the slot's direction), the slot object
// whose direction is closest in angle to the reference axis (0, 1, 0) and records the highest
// level per bucket; then advances a timer and lights up 8 ring entries with a ramped colour.
void ReactorLeak_UpdateRingLights(u8* p, f32 dt) {
    f32 zero = lbl_805FDB28;
    f32 one = lbl_805FDB64;
    s32 best[8];
    f32 ang[8];
    f32 refx = zero;
    f32 refy = one;
    f32 refz = zero;

    for (s32 i = 0; i < 8; i++) {
        ang[i] = lbl_805FDB3C;
        *(s32*)(p + 0x1B8 + i * 4) = 0;
        best[i] = 0;
    }

    s32 count = *(s32*)(p + 0x1B4);
    for (s32 i = 0; i < count; i++) {
        u8* slot = *(u8**)(p + 0x9C + i * 4);
        if (*(u8*)(slot + 0x26E) != 0 && slot != *(u8**)(p + 0x1D8)) {
            f32 v[3];
            f32 lenV;
            ReactorFastener_GetLocatorPos((u8*)v, slot);
            f32 l2 = (v[2] * v[2]) + ((v[0] * v[0]) + (v[1] * v[1]));
            if (l2 <= 0.0f) lenV = 0.0f;
            else lenV = sqrtf(l2);

            f32 lenR;
            f32 r2 = (refz * refz) + ((refx * refx) + (refy * refy));
            if (r2 <= 0.0f) lenR = 0.0f;
            else lenR = sqrtf(r2);

            f32 dot = (v[2] * refz) + ((v[0] * refx) + (v[1] * refy));
            f32 denom = lenV * lenR;
            f32 a;
            if (denom <= lbl_805FDB28) {
                a = lbl_805FDB28;
            } else {
                f32 c = dot / denom;
                if (c < lbl_805FDB38) c = lbl_805FDB38;
                else if (c > lbl_805FDB64) c = lbl_805FDB64;
                f32 c2 = c;
                if (c2 < lbl_805FDB38) c2 = lbl_805FDB38;
                else if (c2 > lbl_805FDB64) c2 = lbl_805FDB64;
                a = lbl_805FDB84 * (f32)fn_8033F1F4((f64)c2);
            }

            f32 dir[3];
            dir[0] = v[0];
            dir[1] = v[1];
            dir[2] = v[2];
            s32 b = ReactorLeakDirectionOctant(dir);
            s32 level = *(u8*)(slot + 0x26C);
            if (level > best[b]) best[b] = level;
            if (a < ang[b]) {
                ang[b] = a;
                *(u8**)(p + 0x1B8 + b * 4) = slot;
            }
        }
    }

    f32 tm = *(f32*)(p + 0x378) + dt;
    *(f32*)(p + 0x378) = tm;
    f32 step = (one / (one + (lbl_805FDB88 * (one - (*(f32*)(p + 0x358) / lbl_805FDB3C))))) * lbl_805FDB74;
    s32 n = (s32)(f32)floor((f64)(tm / step));
    if (n > 0) {
        s32 head = (*(s32*)(p + 0x37C) + n) % 8;
        *(f32*)(p + 0x378) = lbl_805FDB28;
        *(s32*)(p + 0x37C) = head;
        for (s32 i = 0; i < 8; i++) {
            f32 s = (f32)i / lbl_805FDB8C;
            f32 col[4];
            col[0] = one * s;
            col[1] = col[0];
            col[2] = zero * s;
            col[3] = one;
            s32 ring = (i + *(s32*)(p + 0x37C) + 1) % 8;
            ReactorLeak_SetRingLightColor(*(u8**)(p + ring * 4 + 0x194), col);
        }
    }
}

// 0x800968C4
// Experiment slot meter update: counts occupied slots, then drives the meter at +0x35C from the table
// entry for the current grade (rising/falling plays the matching tick), advances the selected slot
// (+0x1D8) and starts/stops the plate rattle sound when the occupied count changes between zero/non-zero.
void ReactorLeak_ManipulateFastener(u8* arg0) {
    s32 before = CountActiveSlots(arg0);
    if (*(u8**)(arg0 + 0x1D8) == NULL) return;

    *(f32*)(arg0 + 0x374) = -1.0f;
    *(f32*)(*(u8**)(arg0 + 0x90) + 0x274) = 0.08f;
    Experiment_GetGrade(*(void**)(arg0 + 0x90));
    f32 f30 = lbl_80346FA0[Experiment_GetGrade(NULL)];
    u8* sel = *(u8**)(arg0 + 0x1D8);
    if (*(u8*)(sel + 0x26C) > 0) {
        f32 d = lbl_80347040[Experiment_GetGrade(NULL)];
        if (d > 0.0f) {
            fn_800712B8();
        } else if (d < 0.0f) {
            fn_800712B4();
        }
        *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d);
        sel = *(u8**)(arg0 + 0x1D8);
        ReactorFastener_SetLeakLevel(sel, *(u8*)(sel + 0x26C) - 1);
        sel = *(u8**)(arg0 + 0x1D8);
        if (*(u8*)(sel + 0x26C) == 0) {
            f32 d2 = lbl_80347060[Experiment_GetGrade(NULL)];
            if (d2 > 0.0f) {
                fn_800712B8();
            } else if (d2 < 0.0f) {
                fn_800712B4();
            }
            *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d2);
            if (f30 >= 0.0f && *(u8*)(arg0 + 0x370) == 0) {
                *(f32*)(arg0 + 0x36C) = f30;
                *(u8*)(arg0 + 0x370) = 1;
            }
        }
    } else {
        f32 d = lbl_80347050[Experiment_GetGrade(NULL)];
        if (d > 0.0f) {
            fn_800712B8();
        } else if (d < 0.0f) {
            fn_800712B4();
        }
        *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d);
        sel = *(u8**)(arg0 + 0x1D8);
        if (*(u8*)(sel + 0x26C) == 0) ReactorFastener_SetLeakLevel(sel, 1);
    }

    if (before == 0) {
        if (CountActiveSlots(arg0) > 0) {
            PlayExperimentSound(NULL, kHashRattle, 1);
            return;
        }
    }
    if (before > 0) {
        if (CountActiveSlots(arg0) == 0) StopExperimentSound(NULL, kHashRattle);
    }
}
}

// 0x80098BD0
s32 ReactorLeakIdleNearHeart(void) { return 1; }

extern "C" {
// 0x80099274
// Script callback ReactorHeartUpdateRotation: advances the heart's rotation about its axis
// (+0x288) by t = elapsed/duration, clamped to 0..1; at t == 1 the pending effect is finished and
// the particle emitter at +0x26C is removed. Then writes the quaternion to the object and flags it dirty.
void ReactorHeartUpdateRotation(void* a0) {
    u8* p = (u8*)a0;
    typedef u8* (*VFn)(u8*);
    if (*(s32*)(p + 0x268) == 0) return;
    f32 t = 0.0f;
    f32 ratio = *(f32*)(p + 0x270) / *(f32*)(p + 0x274);
    if (ratio < 0.0f) {
    } else {
        t = 1.0f;
        if (ratio > 1.0f) {
        } else {
            t = ratio;
        }
    }
    f32 q[4];
    q[0] = *(f32*)(p + 0x278);
    q[1] = *(f32*)(p + 0x27C);
    q[2] = *(f32*)(p + 0x280);
    q[3] = *(f32*)(p + 0x284);
    f32 neg = -*(f32*)(p + 0x294);
    fn_80146180(q, (const Vec3*)(p + 0x288), neg * t);
    if (t >= 1.0f) {
        ReactorLeak_SetCurrentLeak(fn_8006FBDC(), *(s32*)(p + 0x268));
        *(s32*)(p + 0x268) = 0;
        u8* emitter = *(u8**)(p + 0x26C);
        *(f32*)(p + 0x270) = 0.0f;
        if (emitter != NULL) {
            RemoveAttachedParticleEffectAtEmitterImmediate(emitter, 0x60D49509u);
            *(u8**)(p + 0x26C) = NULL;
        }
        *(f32*)(p + 0x274) = lbl_805FDC48;
    }
    u8* o = *(u8**)(p + 4);
    *(f32*)(o + 0xC) = q[0];
    *(f32*)(o + 0x10) = q[1];
    *(f32*)(o + 0x14) = q[2];
    *(f32*)(o + 0x18) = q[3];
    o = *(u8**)(p + 4);
    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x8000u;
    o = *(u8**)(p + 4);
    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x10000000u;
    o = *(u8**)(p + 4);
    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x4000u;
    o = *(u8**)(p + 4);
    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x10000000u;
    AnimActor_Update((*(VFn*)(*(u8**)p + 0x10))(p), 0.0f);
}
}

// 0x800999A4
void* ReactorHeartGetTargetLeak(void* a3) { return *(void**)((u8*)a3 + 0x268); }

// 0x800999AC
void* ReactorHeartGetMagnetLight(void* a3) { return *(void**)((u8*)a3 + 0x26C); }

// 0x80099A9C
void ReactorHeartUpdateTimer(void* a3) { *(f32*)((u8*)a3 + 0x270) = *(f32*)((u8*)a3 + 0x270) + *(f32*)(gWorldState + 12); }

extern "C" {
u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  ReactorLeak_Init(u8* self);                                          // 0x800943CC

void  fn_80097574(u8* p);                                             // 0x80097574

u8* PlanarTiltDetector_Construct(u8* arg0, s32 arg1);                                      // 0x801F6848

u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                     // 0x801F9544

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8

extern u8  gScriptCtx[];        // 0x803C4298 (+0x38 = controller)

void  StickRead(s32 channel, f32* x, f32* y);                  // 0x80147704

extern f32 lbl_805FDB90;
}

typedef void (*VoidSelfIntFn)(u8* self, s32 a);

extern "C" {
// 0x800940BC
// Constructor for an experiment object (vtable gReactorLeakExperimentVtable): base setup, two controller-bound
// sub-objects (+0x1E0, +0x294), a random float at +0x368 in [0,1), an array of 27 at +0x384 and a
// zeroed block (+0x9C..+0x1D7).
u8* ReactorLeak_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 5);
    *(void**)(arg0 + 0x4) = (void*)gReactorLeakExperimentVtable;
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0x94) = 0;
    *(s32*)(arg0 + 0x98) = 0;
    *(s32*)(arg0 + 0x1B4) = 0;
    *(s32*)(arg0 + 0x1D8) = 0;
    *(s32*)(arg0 + 0x1DC) = 0;
    SpikeRecognizer_Construct(arg0 + 0x1E0, *(s32*)(gScriptCtx + 0x38));
    PlanarTiltDetector_Construct(arg0 + 0x294, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(arg0 + 0x358) = 0.0f;
    *(f32*)(arg0 + 0x35C) = 0.0f;
    *(f32*)(arg0 + 0x360) = 0.0f;
    *(f32*)(arg0 + 0x364) = 0.0f;
    u32 rnd = RandomU32();
    *(f32*)(arg0 + 0x36C) = 0.0f;
    *(u8*)(arg0 + 0x370) = 0;
    *(f32*)(arg0 + 0x374) = 0.0f;
    *(f32*)(arg0 + 0x378) = 0.0f;
    *(f32*)(arg0 + 0x368) = 2.3283064e-10f * (f32)rnd;
    *(s32*)(arg0 + 0x37C) = 0;
    __construct_array((u8*)(arg0 + 0x384), (void (*)(void))fn_80097574, (void (*)(void*, s32))((void (*)(void))fn_80097590), 0x20, 0x1B);
    for (s32 o = 0x9C; o < 0x1D8; o += 4) *(s32*)(arg0 + o) = 0;
    ReactorLeak_Init(arg0);
    fn_80075264(arg0, 0x3A3);
    *(s32*)(arg0 + 0x8) = 0xFB9;
    *(s32*)(arg0 + 0xC) = 0xFBA;
    *(u32*)(arg0 + 0x30) = 0xBA036DE3u;
    *(u32*)(arg0 + 0x34) = 0x230A3C59u;
    return arg0;
}
}

// 0x80094F98
extern "C" f32 ReactorLeak_GetScore(u8* a3) {
    return *(f32*)(a3 + 0x35C);
}

extern "C" {
// 0x80095160
// Sends the "done" event to the object at +0x90, then to every object in the list at +0x9C
// (count at +0x1B4) and to the one at +0x94. Each target is updated under a scoped lock.
void ReactorLeak_OnGameplayEnter(u8* arg0) {
    u8* a = *(u8**)(arg0 + 0x90);
    if (a != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VoidSelfIntFn*)(*(u8**)a + 0x14))(a, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x90), NULL, 0x437B3D65u, 0, 0, 1, 0);
    }

    s32 count = *(s32*)(arg0 + 0x1B4);
    for (s32 i = 0; i < count; i++) {
        u8* o = *(u8**)(arg0 + 4 * i + 0x9C);
        if (o != NULL) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VoidSelfIntFn*)(*(u8**)o + 0x14))(o, 1);
            ScopedLockDtor(&lock, -1);
            EventSend(gEventMgr, o, NULL, 0x437B3D65u, 0, 0, 1, 0);
        }
    }

    u8* b = *(u8**)(arg0 + 0x94);
    if (b != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VoidSelfIntFn*)(*(u8**)b + 0x14))(b, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, 0x437B3D65u, 0, 0, 1, 0);
    }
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

// Shared stick/timer step: runs when the lock-flag at +0x270 is set (stick held),
// re-arms the timers and clears the active state when no target is set.
// 0x8009677C
void ReactorLeak_UpdateStickTimers(u8* p, f32 dt) {
    u8* sub = *(u8**)(p + 0x90);
    s32 ch;
    f32 stickX;
    f32 stickY;
    u8* o;
    ScopedLock lk;

    (void)dt;
    if (*(s32*)(sub + 0x268) != 0) {
        *(u8*)(p + 0x354) = 0;
        *(f32*)(p + 0x8C) = lbl_805FDB28;
        o = *(u8**)(p + 0x98);
        ScopedLockCtor(&lk);
        (*(void (**)(void*, s32))(*(u8**)o + 0x18))(o, 1);
        ScopedLockDtor(&lk, -1);
        return;
    }
    // Stick values are read but not used by this step.
    stickX = lbl_805FDB28;
    stickY = lbl_805FDB28;
    ch = *(s32*)(gScriptCtx + 0x38);
    StickRead(ch * 16 + 0xE, &stickX, &stickY);
    if (*(u8*)(p + 0x270) != 0) {
        f32 v = *(f32*)(p + 0x274);
        if (v > lbl_805FDB28) {
            *(f32*)(p + 0x1E8) = v;
        }
    }
    if (*(u8*)(p + 0x270) != 0 && *(u8**)(p + 0x1D8) != NULL) {
        *(f32*)(p + 0x374) = lbl_805FDB38;
        *(f32*)(*(u8**)(p + 0x90) + 0x274) = lbl_805FDB90;
    }
    if (*(u8**)(p + 0x1D8) == NULL) {
        o = *(u8**)(p + 0x98);
        ScopedLockCtor(&lk);
        (*(void (**)(void*, s32))(*(u8**)o + 0x18))(o, 1);
        ScopedLockDtor(&lk, -1);
        *(u8*)(p + 0x354) = 0;
        *(f32*)(p + 0x8C) = lbl_805FDB28;
    }
}
}

#include <stddef.h>

extern "C" {
extern f32 lbl_805FDB78;   // 0x805FDB78
}

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

extern "C" {
// 0x800964AC
// Returns the live candidate (slot list at +0x9C, count at +0x1B4) whose direction from ReactorFastener_GetLocatorPos is
// closest to straight up (smallest angle); skips +0x1D8 and, when mode != 0, +0x1DC.
u8* ReactorLeak_FindTopFastener(u8* p, s32 mode) {
    f32 zero = lbl_805FDB28;
    f32 one = lbl_805FDB64;
    f32 upX = zero;
    f32 upY = one;
    f32 best = lbl_805FDB78;
    u8* found = NULL;
    for (s32 i = 0; i < *(s32*)(p + 0x1B4); i++) {
        u8* cand = *(u8**)(p + i * 4 + 0x9C);
        s32 ok = 0;
        if (*(u8*)(cand + 0x26E) != 0 && *(u8*)(cand + 0x26C) > 0 && cand != *(u8**)(p + 0x1D8)) {
            ok = 1;
        }
        if (mode != 0 && cand == *(u8**)(p + 0x1DC)) ok = 0;
        if (ok != 0) {
            f32 v[3];
            ReactorFastener_GetLocatorPos((u8*)v, cand);
            f32 dot = v[2] * upX + (v[0] * upX + v[1] * upY);
            f32 lenA = SqrtGuard(v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]));
            f32 sq = upX * upX;
            f32 lenB = SqrtGuard(sq + (sq + upY * upY));
            f32 prod = lenA * lenB;
            f32 ang;
            if (prod <= zero) {
                ang = zero;
            } else {
                f32 c = dot / prod;
                if (c < lbl_805FDB38) c = lbl_805FDB38;
                else if (c > one) c = one;
                ang = lbl_805FDB84 * (f32)fn_8033F1F4((f64)c);
            }
            if (ang < best) {
                found = cand;
                best = ang;
            }
        }
    }
    return found;
}

// 0x800995AC
// Sets the target object (+0x268) and, if non-null, caches its rotation (+0x278..+0x284), the
// angle between its up vector and the world Y axis (+0x294, scaled by 2/pi) and the rotation
// axis (+0x288..+0x290, the normalized cross product). Clears the timer +0x270.
void ReactorHeart_SetTargetLeak(u8* arg0, u8* arg1) {
    *(u8**)(arg0 + 0x268) = arg1;
    if (arg1 != NULL) {
        u8* o = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x278) = *(f32*)(o + 0xC);
        *(f32*)(arg0 + 0x27C) = *(f32*)(o + 0x10);
        *(f32*)(arg0 + 0x280) = *(f32*)(o + 0x14);
        *(f32*)(arg0 + 0x284) = *(f32*)(o + 0x18);
        f32 v[3];
        ReactorFastener_GetLocatorPos((u8*)v, arg1);
        const f32 up[3] = {0.0f, 1.0f, 0.0f};
        f32 refLen2 = 0.0f * 0.0f + (0.0f * 0.0f + (1.0f * 1.0f));
        f32 dot = (0.0f * v[2]) + ((0.0f * v[0]) + (1.0f * v[1]));
        f32 refLen = 0.0f;
        if (!(refLen2 <= 0.0f)) refLen = (f32)sqrt((f64)refLen2);   // original: frsqrte, 2 Newton steps
        f32 vLen2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 vLen = 0.0f;
        if (!(vLen2 <= 0.0f)) vLen = (f32)sqrt((f64)vLen2);
        f32 denom = refLen * vLen;
        f32 angle = 0.0f;
        if (!(denom <= 0.0f)) {
            f32 c = dot / denom;
            if (!(c < -1.0f)) c = c > 1.0f ? 1.0f : c; else c = -1.0f;
            angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0x294) = angle;
        f32 cx = up[1] * v[2] - up[2] * v[1];
        f32 cy = up[2] * v[0] - up[0] * v[2];
        f32 cz = up[0] * v[1] - up[1] * v[0];
        f32 n2 = cz * cz + (cx * cx + cy * cy);
        f32 n[3] = {0.0f, 0.0f, 0.0f};
        if (n2 != 0.0f) {
            f32 inv = (f32)(1.0 / sqrt((f64)n2));   // original: frsqrte, 2 Newton steps
            n[0] = cx * inv;
            n[1] = cy * inv;
            n[2] = cz * inv;
        }
        *(f32*)(arg0 + 0x288) = n[0];
        *(f32*)(arg0 + 0x28C) = n[1];
        *(f32*)(arg0 + 0x290) = n[2];
    }
    *(f32*)(arg0 + 0x270) = 0.0f;
}
}

extern "C" {
void  ReactorHeart_SetTargetLeak(u8* p, u8* b);                               // 0x800995AC (asm passes a pointer)

void  ReactorHeart_SetMagnetLight(u8* p, u8* effect);                          // 0x80099874 (asm passes a pointer)

void  ReactorHeart_SetRollAngle(u8* obj, f32 angle);                         // 0x800998E4

extern f32 lbl_805FDB6C;

extern f32 lbl_805FDB70;
}

extern "C" {
// 0x80096BDC
void ReactorLeak_TargetRandomLeak(u8* p) {
    f32 pos[3];
    u32 n;
    u32 idx;
    u8* e;
    u8* src;
    u8* cur;
    s32 slot;
    u32 t;
    u32 sgn;
    u32 r0;
    u32 bucket;

    n = *(u32*)(p + 0x1B4);
    do {
        idx = RandomU32() % n;
        e = *(u8**)(p + 0x9C + idx * 4);
    } while (e == NULL || e == *(u8**)(p + 0x1D8) || *(u8*)(e + 0x26E) == 0);

    src = *(u8**)(e + 0x4);
    pos[0] = *(f32*)(src + 0x0);
    pos[1] = *(f32*)(src + 0x4);
    pos[2] = *(f32*)(src + 0x8);
    slot = ReactorLeakDirectionOctant(pos);
    ReactorHeart_SetRollAngle(*(u8**)(p + 0x90), lbl_805FDB6C + (lbl_805FDB70 * (f32)slot) * lbl_805FDB74);

    // Table index (slot + 4) mod 8, computed with the sign fixup the compiler emitted.
    t = (u32)(slot + 4);
    sgn = t >> 31;
    r0 = (t << 29) - sgn;
    bucket = ((r0 << 3) | (r0 >> 29)) + sgn;
    ReactorHeart_SetMagnetLight(*(u8**)(p + 0x90), *(u8**)(p + 0x194 + bucket * 4));

    ReactorHeart_SetTargetLeak(*(u8**)(p + 0x90), e);
    cur = *(u8**)(p + 0x1D8);
    if (cur != NULL) {
        ReactorLeak_SetLeakEffect(cur, 0);
        *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
    }
    *(u8**)(p + 0x1D8) = NULL;
    *(u8*)(p + 0x370) = 0;
}
}
