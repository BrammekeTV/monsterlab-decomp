// Mixed batch: heap bin consolidation, menu debug list, emitter init, movie event queue,
// zone-object activation, sound master volume, camera matrices, proximity fades.
#include "types.h"
#include "revolution.h"
#include <math.h>
#include <string.h>

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)
struct ScopedLock { u8 pad[4]; };                       // as in props.cpp

extern "C++" void* gEventMgr;               // 0x805FB6C8

extern "C" {

void*  EventPost(s32 id, void* sender);                                  // 0x801F3918
u8*    GetGlobalSettings(void);                                          // 0x801D2BF8

void   ScopedLockCtor(ScopedLock* l);                                    // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                         // 0x801F53B0
BOOL   ZoneIsLoaded(void* world, s32 zone);                              // 0x8012F408
s32    fn_8012F59C(void* world, s32 zone);                               // 0x8012F59C

u8*    RenderObjectWorld_FromModelList(u8* p);                                               // 0x801842B0

void   fn_801B9EAC(void* mgr, u8* obj);                                  // 0x801B9EAC
void   fn_801BB530(u8* a, u8* b);                                        // 0x801BB530
void   ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                                   // 0x801C83AC
void*  fn_801DA758(void* v);                                             // 0x801DA758
void   RenderObjectWorld_RemoveObjectModel(u8* a, u8* owner);                                    // 0x801DA9C8
void   Script_Dispatch(s32 func, u32 sig, u32* args, u32* result);           // 0x801E0330
void   TaskList_RunAndFree(u8* p);                                               // 0x801E839C
void   EffectRows_FreeAllItems(void* p);                                             // 0x801ED130

BOOL   NetDriver_IsServerOrOffline(void);                                                // 0x801F5220

void   SoundVoiceHandle_Release(s32 handle);                                          // 0x8020A398
f64    fn_8033F204(f64 x);                                               // 0x8033F204 (natural log)

extern u8  gWorldState[];           // 0x803E6D00
extern ScriptFunc gScriptFuncs[];   // 0x80484230

extern u8  gParticleEffectMgr[];          // 0x8047C760

extern u8  gVoiceSlots[];          // 0x8051E6A8 (sound voices, 0x114 each)

extern s32 gNetScriptCallMode;            // 0x805F9688
extern f32 gMasterVolume;            // 0x805F98C4 (master volume)

extern void* gNetDriver;          // 0x805FB964 (network driver)
extern s32 gNetActive;            // 0x805FB970
extern s32 gNetEnabled;            // 0x805FB974

extern s32 gAudioBusy;            // 0x805FBAE0 (audio busy flag)
extern s32 gDspDataAligned[2];         // 0x805FBB80

typedef u8*  (*GetObjFn)(void*);
typedef void (*VoidSelfFn)(void*, s32);

// Movie player "ready" test: both movie flags set, a player exists and its virtual slot 0x34 says yes.
static BOOL Net_IsDriverReady() {
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL) {
        return (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0;
    }
    return 0;
}

// Signed 0.1-unit level used by the sound mixer for a gain: 10 * (30 * log10(v)), clamped to s16 range
// and shifted into the high half-word; gains within +-0.0001 of 0 map to the floor level -1000.
static s32 GainToLevel(f32 v) {
    f32 r;
    if (v > -0.0001f && v < 0.0001f) {
        r = -1000.0f;
    } else {
        f32 ln2 = (f32)fn_8033F204(2.0);
        f32 ln10 = (f32)fn_8033F204(10.0);
        f32 k = ln10 / ln2;
        f32 ln2b = (f32)fn_8033F204(2.0);
        f32 lnv = (f32)fn_8033F204((f64)v);
        r = (30.0f * (lnv / ln2b)) / k;
    }
    s32 t = (s32)(10.0f * r);
    s32 c;
    if (t < -0x8000) c = -0x8000;
    else if (t > 0x7FFF) c = 0x7FFF;
    else c = t;
    return c << 16;
}

// 0x801FF910
// Sets the master volume (clamped to 0..1): stores it, rescales the two reserved voices' levels
// (+0x70 / +0x184 when their enable flags are set) and every voice of type 3..5's +0x28 from its
// +0x24 base value. Restores the audio busy flag afterwards.
void Audio_SetMasterVolume(f32 v) {
    f32 vol = 0.0f;
    if (v < 0.0f) {
        vol = 0.0f;
    } else {
        vol = 1.0f;
        if (!(v > 1.0f)) vol = v;
    }
    s32 busy = gAudioBusy;
    gMasterVolume = vol;
    gAudioBusy = 1;
    if (gDspDataAligned[0] != 0) *(s32*)(gVoiceSlots + 0x70) = GainToLevel(vol);
    if (gDspDataAligned[1] != 0) *(s32*)(gVoiceSlots + 0x184) = GainToLevel(vol);

    u8* e = gVoiceSlots + 0x228;
    for (s32 i = 0; i < 0x2F; i++) {
        u8* a = *(u8**)(e + 0xC);
        if (a != NULL && (u32)(*(s32*)(a + 0x14) - 3) <= 2u) {
            *(s32*)(a + 0x28) = (s32)((f32)*(s32*)(a + 0x24) * vol);
        }
        u8* b = *(u8**)(e + 0x120);
        if (b != NULL && (u32)(*(s32*)(b + 0x14) - 3) <= 2u) {
            *(s32*)(b + 0x28) = (s32)((f32)*(s32*)(b + 0x24) * vol);
        }
        e += 0x228;
    }
    gAudioBusy = busy;
}

// 0x801B4944
// Deactivates a zone object (obj+4 = its record): clears its state bits (record +0x20), with mode 2 sets
// bit 0x100; mode 1 notifies (+0xA4) through fn_801BB530; any mode != 0 also releases the event
// registration, the held item (+0xA8), the handle (+0xAC) and the +0x94 sub-object. If an owner object
// exists and is not flagged, hands it to RenderObjectWorld_RemoveObjectModel for its zone (or the zone-1 entry); finally calls
// virtual slot 0x18 on every listener in the list at +0xB0 and, for mode != 0, finishes with TaskList_RunAndFree.
void fn_801B4944(u8* obj, s32 mode) {
    if (*(s32*)(obj + 0x4) == 0) return;

    u8* owner = (*(GetObjFn*)(*(u8**)obj + 0xC))(obj);
    if ((*(GetObjFn*)(*(u8**)obj + 0xC))(obj) != NULL) {
        u8* o = (*(GetObjFn*)(*(u8**)obj + 0xC))(obj);
        *(u32*)(o + 0x8) &= ~2u;
    }
    u8* rec = *(u8**)(obj + 0x4);
    *(u32*)(rec + 0x20) &= 0xFFF9F8FCu;
    if (mode == 2) *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x100;
    if (mode == 1) {
        u8** n = *(u8***)(obj + 0xA4);
        if (n != NULL && *n != NULL) fn_801BB530(*n, *(u8**)(obj + 0x4) + 0x37);
    }
    if (mode != 0) {
        if (*(s32*)(obj + 0xA4) != 0) fn_801B9EAC(gEventMgr, obj);
        u8* item = *(u8**)(obj + 0xA8);
        if (item != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
            *(s32*)(obj + 0xA8) = 0;
        }
        s32 handle = *(s32*)(obj + 0xAC);
        if (handle != -1) {
            SoundVoiceHandle_Release(handle);
            *(s32*)(obj + 0xAC) = -1;
        }
        EffectRows_FreeAllItems(obj + 0x94);
    }

    if (owner != NULL && !(*(u32*)(*(u8**)(obj + 0x4) + 0x20) & 0x40) &&
        fn_801DA758(owner) != NULL &&
        RenderObjectWorld_FromModelList(*(u8**)((u8*)fn_801DA758(owner) + 0xC0)) != NULL) {
        s32 zone16 = *(u16*)(*(u8**)(obj + 0x4) + 0x30);
        if (ZoneIsLoaded(gWorldState, zone16) || fn_8012F59C(gWorldState, zone16)) {
            s32 zone = *(u16*)(*(u8**)(obj + 0x4) + 0x30);
            u8* entry = (*(u8***)(*(u8**)gWorldState + 0x1B0))[zone];
            if (entry != NULL) {
                RenderObjectWorld_RemoveObjectModel(entry, owner);
            } else if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= zone) {
                s32 lo = *(s32*)(GetGlobalSettings() + 0x68);
                s32 a7c = *(s32*)(GetGlobalSettings() + 0x7C);
                s32 a6c = *(s32*)(GetGlobalSettings() + 0x6C);
                s32 sum = a7c + lo;
                s32 a70 = *(s32*)(GetGlobalSettings() + 0x70);
                sum = a6c + sum;
                s32 a74 = *(s32*)(GetGlobalSettings() + 0x74);
                sum = a70 + sum;
                s32 a78 = *(s32*)(GetGlobalSettings() + 0x78);
                s32 limit = a78 + (a74 + sum);
                if (!(zone > limit) &&
                    ZoneIsLoaded(gWorldState, zone) &&
                    ZoneIsLoaded(gWorldState, *(u16*)(*(u8**)(obj + 0x4) + 0x32))) {
                    u8* first = (*(u8***)(*(u8**)gWorldState + 0x1B0))[1];
                    if (first == NULL) return;   // no zone-1 entry: skips the listener pass too
                    RenderObjectWorld_RemoveObjectModel(first, owner);
                }
            }
        }
    }

    for (u8* n = *(u8**)(obj + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* l = *(u8**)(n + 0x4);
        if (l != NULL) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VoidSelfFn*)(*(u8**)l + 0x18))(l, 0);
            ScopedLockDtor(&lock, -1);
        }
    }
    if (mode != 0) TaskList_RunAndFree(obj + 0xFC);
}

// 0x801DFB58
// Movie-synchronised script command (cmd+0 = script function index, +4 = 16 bytes of arguments, +0x14 =
// result). Modes: 0 = run it now through Script_Dispatch (gNetScriptCallMode = 0 meanwhile), 1 = when the movie
// player is ready and the queue is busy, queue an 0x66 event carrying it then run it now, 2 = queue the
// event only when the queue is idle, 4 = run now under the lock when idle, else mark gNetScriptCallMode = 3
// and run immediately. gNetScriptCallMode is restored on exit.
void NetScriptCall_Execute(u8* cmd, s32 mode) {
    s32 saved = 0;
    if (Net_IsDriverReady()) saved = gNetScriptCallMode;

    switch (mode) {
    case 0: {
        gNetScriptCallMode = 0;
        *(s32*)(cmd + 0x14) = 0;
        u32 buf[5];
        memset(buf, 0, 0x14);
        memcpy(buf + 1, cmd + 4, 0x10);
        s32 idx = *(s32*)cmd;
        u32 sig = (idx == -1) ? 0 : *(u32*)((u8*)gScriptFuncs + idx * 0xC);
        Script_Dispatch(idx, sig, buf, (u32*)(cmd + 0x14));
        break;
    }
    case 1:
        if (Net_IsDriverReady() && NetDriver_IsServerOrOffline() != 0) {
            u8* ev = (u8*)EventPost(0x66, NULL);
            if (ev != NULL) {
                *(s32*)(ev + 0x4) = *(s32*)cmd;
                memcpy(ev + 8, cmd + 4, 0x10);
            }
            NetScriptCall_Execute(cmd, 0);
        }
        break;
    case 2:
        if (Net_IsDriverReady() && NetDriver_IsServerOrOffline() == 0) {
            u8* ev = (u8*)EventPost(0x66, NULL);
            if (ev != NULL) {
                *(s32*)(ev + 0x4) = *(s32*)cmd;
                memcpy(ev + 8, cmd + 4, 0x10);
            }
        }
        break;
    case 4:
        if (Net_IsDriverReady()) {
            if (NetDriver_IsServerOrOffline() == 0) {
                ScopedLock lock;
                ScopedLockCtor(&lock);
                NetScriptCall_Execute(cmd, 0);
                ScopedLockDtor(&lock, -1);
            } else {
                gNetScriptCallMode = 3;
                *(s32*)(cmd + 0x14) = 0;
                u32 buf[5];
                memset(buf, 0, 0x14);
                memcpy(buf + 1, cmd + 4, 0x10);
                s32 idx = *(s32*)cmd;
                u32 sig = (idx == -1) ? 0 : *(u32*)((u8*)gScriptFuncs + idx * 0xC);
                Script_Dispatch(idx, sig, buf, (u32*)(cmd + 0x14));
            }
        }
        break;
    }
    gNetScriptCallMode = saved;
}

}  // extern "C"
