#include "types.h"
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
struct Locator;

void*    WorldFindLocator(u8* world, u32 hash);                 // 0x8012AA50

extern u8 gWorldState[];

extern u8 gScriptCtx[];     // 0x803C4298 (+4 and +8: objects with vtables)

extern f32 lbl_805FD5D8;      // 0x805FD5D8

typedef void (*Fn)(void* self, ...);
}

typedef void (*VFn_ps)(void*, s32);

extern "C" {
void* MemAllocCounted(s32 n);                                       // 0x801D40E0

void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void* ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34

void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

void* UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C

s32 UIElement_AttachAnimPlayer(void* el, void* aux, s32 n);                    // 0x8019BBA4

u8*   AudioListeners_Reset(u8* v);                                     // 0x80209814

void UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);     // 0x80209E70

void GameFlowSignal(s32 id, s32 a, s32 b);                      // 0x8000C7F4
}

struct StringTable;

extern "C++" StringTable* gStringTable;                         // 0x805FB910

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern void* gVoiceSfxHandle;                                      // 0x805FBBAC (voice SFX handle)

extern const char gEmptyString[];                               // 0x805F8200 (empty string)

extern "C++" u8 gExperimentVtable[];

extern u8 gCamera[];

extern f32 lbl_805FD5DC;

extern "C" {
u8* Instructions_Construct(u8* p, void* a);

f32 Camera_GetFov(u8* p);
}

extern "C++" u8* gTrackedActor;          // 0x805FB120

extern "C" {
void operator_delete(void* p);

void CameraSetFov(void* camera, f32 fov);                                    // 0x801D8ACC
}

extern u8 lbl_805FB128[];

extern "C" {
// Shows string table entry strIdx on the hint element, speaks the voice line and plays sfx.
static void HintShowText(u8* el, void* aux, u32 strIdx, u32 sndHash) {
    u8* strs = *(u8**)gStringTable;
    const char* text = gEmptyString;
    if (strs != NULL && *(u32*)((u8*)gStringTable + 0xC) > strIdx) text = *(const char**)(strs + strIdx * 4);
    UISetText(el, text, 0);
    UIElement_AttachAnimPlayer(el, aux, 0xA);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(sndHash, 0, 0, 0, 0, 0);
}
}

extern "C" {
// 0x8006FA74
// Base init for a world-object block: runs the base ctor, sets the type from arg1 and float defaults.
u8* ExperimentBase_Construct(u8* arg0, s32 arg1) {
    Instructions_Construct(arg0, (void*)1);
    *(void**)(arg0 + 0x4) = gExperimentVtable;
    *(s32*)(arg0 + 0x68) = arg1;
    *(f32*)(arg0 + 0x6C) = lbl_805FD5D8;
    *(f32*)(arg0 + 0x70) = Camera_GetFov(gCamera);
    *(f32*)(arg0 + 0x7C) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x80) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x84) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x88) = lbl_805FD5D8;
    return arg0;
}

// 0x8006FAF4
void ExperimentBase_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gExperimentVtable;
        CameraSetFov(gCamera, *(f32*)(arg0 + 0x70));
        (*(s32*)&gTrackedActor) = 0;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
}
}

// 0x80070448
extern "C" s32 ExperimentMgr_GetDifficulty(void) {
    return *(s32*)lbl_805FB128;
}

// 0x80070450
extern "C" void ExperimentMgr_SetNextDifficulty(s32 a3) {
    *(s32*)lbl_805FB128 = a3;
}

extern "C" {
// 0x800704AC
// Hint-text sequencer: advances the timer at +0x6C by dt and, as it crosses 0/1/2/3/4,
// shows the matching hint line (strings 0x583/0x582/0x581/0x584), then signals game flow.
void ExperimentBase_UpdateHints(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x6C);
    f32 tn = t + dt;
    void* set = ScreenSetsCurrent(gScreenSets);
    u8* el = NULL;
    void* aux = NULL;
    if (set != NULL) {
        void* w = ScreenSetFindWidget(set, 0xC62FBC4Eu);
        if (w != NULL) {
            el = (u8*)UIWidgetFindChild(w, 0xD07D25AEu);
            aux = UIAnim_FindByName(set, 0x89F1B913u);
        }
    }
    f32 cur = *(f32*)(arg0 + 0x6C);
    if (0.0f == cur) {
        if (el != NULL) {
            (*(VFn_ps*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            HintShowText(el, aux, 0x583, 0xB3BFC7C1u);
        }
    } else if (cur <= 1.0f && tn >= 1.0f) {
        if (el != NULL) HintShowText(el, aux, 0x582, 0xB3BFC7C1u);
    } else if (*(f32*)(arg0 + 0x6C) <= 2.0f && tn >= 2.0f) {
        if (el != NULL) HintShowText(el, aux, 0x581, 0xB3BFC7C1u);
    } else if (*(f32*)(arg0 + 0x6C) <= 3.0f && tn >= 3.0f) {
        if (el != NULL) HintShowText(el, aux, 0x584, 0x8EF2260Cu);
    } else if (*(f32*)(arg0 + 0x6C) <= 4.0f && tn >= 4.0f) {
        if (el != NULL) (*(VFn_ps*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        GameFlowSignal(0xF15918A6u, 0, 0);
    }
    *(f32*)(arg0 + 0x6C) = tn;
}

// 0x80070884
// Camera setup between two locators (hashes 0x834C7963 / 0xAAE1A370) via the camera object's vtable.
void ExperimentBase_SetupCamera(void) {
    u8* a = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0x834C7963);
    u8* b = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0xAAE1A370);
    if (a != NULL && b != NULL) {
        u8* cam = *(u8**)(gScriptCtx + 4);
        (*(Fn*)(*(u8**)cam + 0x50))(cam, 0);
        cam = *(u8**)(gScriptCtx + 4);
        (*(Fn*)(*(u8**)cam + 0xC))(cam, 6);
        cam = *(u8**)(gScriptCtx + 4);
        (*(Fn*)(*(u8**)cam + 0x2C))(cam, a + 8, b + 8);
        cam = *(u8**)(gScriptCtx + 4);
        (*(Fn*)(*(u8**)cam + 0x1C))(cam, a + 8);
        u8* o = *(u8**)(gScriptCtx + 8);
        typedef void (*FnF)(void* self, f32 v);
        (*(FnF*)(*(u8**)o + 0x98))(o, lbl_805FD5D8);
    }
}
}

#include <math.h>

// 0x80071BA0
extern "C" f32 ExperimentBase_GetScore(void) {
    return lbl_805FD5D8;
}

#include <string.h>
#include "game/node_ref.h"
#include <stddef.h>
#include "port/port.h"
#include "engine/engine.h"
#include "engine/rend.h"
#include <stdlib.h>
#include "game/character.h"
#include "revolution.h"

extern "C" {
s32     PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

void    SoundVoiceHandle_Release(s32 handle);                                  // 0x8020A398

u32     SoundVoice_IsActive(s32 handle);                                  // 0x8020A9A8 (signature guessed)

void SoundSetVolume(s32 id, f32 v);                                       // 0x8020B0AC (signature guessed)

extern u8 gExperimentSounds[];     // 0x803C5740 (experiment sound table, 0x10 bytes per entry)

extern s32 gExperimentSoundCount;      // 0x805FB12C (entry count)

void  LabShowBattleResult(void* lab, const void* result);           // 0x802186D8

void  SaveRewardExperiment(u8* s, u32 experiment, BOOL a);

extern void* gLab;                // 0x805FBBC8

extern u8* gCurrentExperiment;          // 0x805FB134 (object, tag at +0 == 1)

extern u8* gSaveSystem;          // 0x805FBBE0 (save block pointer)

typedef f32 (*WFnF)(void* self);
}

extern u8           gScoreTriggers[];              // 0x803C5DB0 (score trigger table, 0x8C bytes each, count at +0xAF0)

extern "C" {
extern s32       gExperimentGrade;

s32 fn_8006FA5C(void* obj, s32 flags);      // 0x8006FA5C

void* Lab_GetHudConfig(void);                     // 0x800701A4
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)

void  LabSetExperimentIngredient(u8* lab, u8* entry);                      // 0x802188A8 (stores r4 at lab+0x48)

void  ScopedLockCtor(ScopedLock* l);

void  ScopedLockDtor(ScopedLock* l, s32 flags);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0

extern u8 gParticleEffectMgr[];

extern f32 lbl_805FD598;                   // 0.0f

extern f32 lbl_805FD5A0;                   // 0.0001f

extern f32 lbl_805FD5A4;                   // -0.0001f

extern f32 lbl_805FD5A8;                   // 1.0f

s32 RegisterChallengeScriptFuncs(void);                                                       // 0x80021770

u32   RandomU32(void);                                                  // 0x80143460

void  GameLog(int level, int category, const char* fmt, ...);           // 0x8000B2F0

u8*   Entity_GetName(u8* a3);                                              // 0x801B6E74

s32 RegisterWeldingScriptFuncs(void);

s32 RobotEvolutionExperiment_RegisterScripts(void);
}

extern "C++" void* gEventMgr;           // 0x805FB6C8

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void SegmentPath_GetPointAt(f32* out, void* a, f32 t);   // 0x8010B200

void   EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801B9F98

s32 TriggerDoAction(void* action, void* a1, void* a2);        // 0x801E0054

s32    Zones_SendEventFiltered(u8* world, u32 arg, s32 a, s32 b, s32 c, s32 d);   // 0x8012EB74

void   LightningTree_Free(u8* list, u8* item);                          // 0x801BF398

void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C
}

extern u8   gEffectEntryList[];              // 0x8047C790

static const u32 kHashZone = 0x967E2DB3u;   // "zONE"

extern u8 lbl_805FB130;

extern "C" void Prop_Update(u8*, f32);

extern "C" void WeldLightingSetBrokenGunPreset(u8*);

extern f32 lbl_805FD5F0;

extern "C" s32 ExperimentMgr_GetDifficulty(void);

extern "C" void ExperimentMgr_SetNextDifficulty(s32);

extern "C" void SpiritDrumsMidi_RegisterLoop(u8*, s32, s32);

extern u8* gDanceObject;

extern "C" s32 RegisterScriptFunc(const char*, s32, void*);

extern u8 lbl_8035A4B8[];

extern "C" {
void TreeNodeFreeSubtree(u8* self, u8* node);  // 0x8006F794

s32 CountDeaths(u8* arg0);  // 0x8006F5B8

void Token_UpdateMove(u8* arg0, f32 dt);  // 0x80076BA4

// Creates the voice SFX handle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Helper (inlined in the original): frees the subtree levels below `n`; nodes `depth` levels down
// are released by recursing into TreeNodeFreeSubtree. Each node is two child pointers at +0 and +4.
static void FreeTree(u8* self, u8* n, int depth) {
    for (int k = 0; k < 8; k += 4) {
        u8* c = *(u8**)(n + k);
        if (c == NULL) continue;
        if (depth == 0) {
            TreeNodeFreeSubtree(self, c);
        } else {
            FreeTree(self, c, depth - 1);
            operator_delete(c);
        }
    }
}
}

// 0x8006CC7C
void PropSetAnimUpdate(u32 a3, u32 a4) {
    if (a4 == 0) {
        *(u32*)(a3 + 0x15C) |= 1u;
        return;
    }
    *(u32*)(a3 + 0x15C) &= 0xFFFFFFFEu;
}

// 0x8006CD6C
extern "C" void Hazard_Update(u8* a3, f32 f1) {
    Prop_Update(a3, f1);
}

extern "C" {
// 0x8006D3C8
// Camera trigger end. With immediate set it only marks the trigger ended (flags 0x600) and clears the
// camera's active bit. Otherwise it sets the bit and, if an end was pending (flag 0x200), runs the end
// actions for every recorded entity, posts the exit event and releases the effect and handles.
void TriggerEndCamera(u8* trigger, s32 immediate) {
    u8* t = trigger;
    if (immediate != 0) {
        u8* data = *(u8**)(t + 4);
        *(u32*)(t + 0x1B0) |= 0x600;
        *(u32*)(data + 0x2C) &= ~1u;
        return;
    }
    u8* data = *(u8**)(t + 4);
    *(u32*)(data + 0x2C) |= 1;
    u32 flags = *(u32*)(t + 0x1B0);
    if (!(flags & 0x200)) return;

    u32 cleared = flags & ~0x200u;
    *(u32*)(t + 0x1B0) = cleared;
    if (!(flags & 8)) *(u32*)(t + 0x1B0) = cleared & ~0x400u;

    for (s32 i = 0; i < 5; i++) {
        u8* entity = *(u8**)(t + 0x1D4 + i * 8);
        if (entity != NULL) {
            *(u8**)(t + 0x1D4 + i * 8) = NULL;
            u8* d = *(u8**)(t + 0x9C);
            if (d != NULL && ((*(u32*)(d + 0xA4) >> 27) & 0xF)) TriggerDoAction(d + 0xA4, entity, t);
            if ((*(u32*)(t + 0x74) >> 27) & 0xF) TriggerDoAction(t + 0x74, entity, t);
            EventSend(gEventMgr, t, t, 0xA29C69BA /* "Exit" */, 0, 0, 1, 0);
        }
    }
    if (!(*(u32*)(*(u8**)(t + 4) + 0x20) & 0x04000000)) EventPost(0xC, t);
    if (*(u8**)(t + 0x178) != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        fn_801C849C(gParticleEffectMgr, *(u8**)(t + 0x178));
        *(u8**)(t + 0x178) = NULL;
        ScopedLockDtor(&lock, -1);
    }
    for (s32 i = 0; i < 2; i++) {
        u8* item = *(u8**)(t + 0x17C + i * 4);
        if (item != NULL) {
            LightningTree_Free(gEffectEntryList, item);
            *(u8**)(t + 0x17C + i * 4) = NULL;
        }
    }
}

// 0x8006E9D8
// SetTimeoutFromProperty: picks a timeout for the FSM at +0xA4's state (+0x4C/+0x50) from a
// property hash: fixed (+0x160) or random within value +/- spread (+0x158/+0x170 or +0x15C/+0x174).
void SetTimeoutFromPropertyImpl(u8* p, s32 hash) {
    f32 t = -1.0f;
    switch ((u32)hash) {
    case 0xEF6D2B59u: {
        f32 base = *(f32*)(p + 0x15c);
        f32 spread = fabsf(*(f32*)(p + 0x174));
        f32 lo = base - spread;
        if (!(lo > 0.0f)) lo = 0.0f;
        f32 hi = base + spread;
        if (!(hi > lo)) hi = lo;
        t = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
        break;
    }
    case 0x973C055Bu: {
        f32 base = *(f32*)(p + 0x158);
        f32 spread = fabsf(*(f32*)(p + 0x170));
        f32 lo = base - spread;
        if (!(lo > 0.0f)) lo = 0.0f;
        f32 hi = base + spread;
        if (!(hi > lo)) hi = lo;
        t = lo + ((hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
        break;
    }
    case 0xDC4DDAD6u:
        t = *(f32*)(p + 0x160);
        break;
    default:
        GameLog(4, 6, "%s.SetTimeoutFromProperty(): property not found\n", Entity_GetName(p));
        break;
    }
    if (t >= 0.0f) {
        u8** fsm = *(u8***)(p + 0xa4);
        if (fsm != NULL) {
            u8* st = *fsm;
            if (st != NULL) {
                *(f32*)(st + 0x4c) = t;
                *(f32*)(st + 0x50) = t;
                return;
            }
        }
        GameLog(4, 6, "%s.SetTimeoutFromProperty(): not FSM\n", Entity_GetName(p));
    }
}

// 0x8006EBC4
// Sends an event to the four zone targets of a trigger (slots at +0x184). The zone hash goes to the
// world state, everything else through the event manager.
void TriggerSendToZone(void* trigger, u32 event) {
    u8* t = (u8*)trigger;
    if (event == 0) return;
    for (s32 i = 0; i < 4; i++) {
        u32 target = *(u32*)(t + 0x184 + i * 4);
        if (target != 0) {
            if (target == kHashZone) {
                Zones_SendEventFiltered(gWorldState, event, 0, 0, 0, 0);
            } else {
                EventSendTo(gEventMgr, target, t, event, 0, 0);
            }
        }
    }
}

// 0x8006ED68
// Shows a proximity text effect (hash a1) on entity a0: posts event 0xB (unless the entity is
// flagged 0x4000000), spawns the effect at the entity's anchor (+0x194) once, and copies the
// entity's tint vector (+0x1A0) onto the effect's children (a unit vector (0,0,1,0) when the
// tint is within 0.0001 of zero).
void TriggerShowProximityText(u8* arg0, s32 arg1) {
    if (arg1 == 0) return;
    if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0xB, arg0);
        if (ev != NULL) *(s32*)(ev + 0x4) = arg1;
    }
    if (*(s32*)(arg0 + 0x178) != 0) return;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    f32 pos[4];
    pos[0] = *(f32*)(arg0 + 0x194);
    pos[1] = *(f32*)(arg0 + 0x198);
    pos[2] = *(f32*)(arg0 + 0x19C);
    pos[3] = lbl_805FD598;
    SpawnEffectAt(gParticleEffectMgr, (u32)arg1, pos, (u8**)(arg0 + 0x178));
    u8* fx = *(u8**)(arg0 + 0x178);
    if (fx != NULL) {
        f32 c0 = *(f32*)(arg0 + 0x1A0);
        f32 c1 = *(f32*)(arg0 + 0x1A4);
        f32 c2 = *(f32*)(arg0 + 0x1A8);
        f32 c3 = lbl_805FD598;
        f32 hi = lbl_805FD5A0;   // +0.0001
        f32 lo = lbl_805FD5A4;   // -0.0001
        BOOL nearZero = (c0 <= hi && c0 >= lo && c1 <= hi && c1 >= lo && c2 <= hi && c2 >= lo &&
                         c3 <= hi && c3 >= lo);
        if (nearZero) {
            for (s32 i = 0; i < *(s32*)(fx + 0xC); i++) {
                u8* ch = *(u8**)(fx + 0x14 + i * 4);
                if (ch != NULL) {
                    *(f32*)(ch + 0x30) = lbl_805FD598;
                    *(f32*)(ch + 0x34) = lbl_805FD598;
                    *(f32*)(ch + 0x38) = lbl_805FD5A8;
                    *(f32*)(ch + 0x3C) = lbl_805FD598;
                }
            }
        } else {
            for (s32 i = 0; i < *(s32*)(fx + 0xC); i++) {
                u8* ch = *(u8**)(fx + 0x14 + i * 4);
                if (ch != NULL) {
                    *(f32*)(ch + 0x30) = c0;
                    *(f32*)(ch + 0x34) = c1;
                    *(f32*)(ch + 0x38) = c2;
                    *(f32*)(ch + 0x3C) = c3;
                }
            }
        }
    }
    ScopedLockDtor(&lock, -1);
}

// 0x8006F514
// Number of the five intersector slots (+0x1D4 .. +0x1F4, step 8) that are set; 0 for a null object.
s32 GetIntersectorCount(void* a0) {
    u8* p = (u8*)a0;
    s32 n = 0;
    if (p == NULL) {
        return 0;
    }
    if (*(s32*)(p + 0x1D4) != 0) n = 1;
    if (*(s32*)(p + 0x1DC) != 0) n += 1;
    if (*(s32*)(p + 0x1E4) != 0) n += 1;
    if (*(s32*)(p + 0x1EC) != 0) n += 1;
    if (*(s32*)(p + 0x1F4) != 0) n += 1;
    return n;
}
}

// 0x8006F5A0
extern "C" void RegisterCountDeathsScriptFunc(void) {  // lint:ok callers ignore the result of RegisterScriptFunc
    RegisterScriptFunc((const char*)((char*)lbl_8035A4B8), 0x16, (void*)&CountDeaths);
}

extern "C" {
// 0x8006F5B8
s32 CountDeaths(u8* arg0) {
    if (arg0 == NULL || !(*(u32*)(*(u8**)(arg0 + 0x4) + 0x1C) & 0x100)) {
        return 0;
    }
    return *(f32*)(arg0 + 0x164) >= *(f32*)(arg0 + 0x158);
}
}

// 0x8006F5F4
void DisableTrigger(u32 a3) {
    TriggerEndCamera((u8*)(uintptr_t)a3, 0);
}

extern "C" {
// 0x8006F794
// Frees the tree node `node` together with its subtree (three levels freed inline, the fourth
// level through recursion).
void TreeNodeFreeSubtree(u8* self, u8* node) {
    FreeTree(self, node, 3);
    operator_delete(node);
}

// 0x8006FBB8
s32 RegisterExperimentScriptFuncs(void) {
    RegisterWeldingScriptFuncs();
    return RobotEvolutionExperiment_RegisterScripts();
}
}

// The asm stores through r3 = 0 unless the object's tag is 1, i.e. to address 0x88 (a quirk of the original).
// 0x80070134
void ResetCommentTimer(void) {
    u8* t = gCurrentExperiment;
    u8* p = t;
    if (t != 0 && *(s32*)t != 1) p = 0;
    *(f32*)(p + 0x88) = lbl_805FD5D8;
}

extern "C" {
// 0x80070270
// Maps a single-bit mask (0x1..0x8000) to a name hash; 0 for anything else.
u32 ExperimentUIScreenHash(s32 mask) {
    switch (mask) {
    case 0x1:    return 0x634B9C91;
    case 0x2:    return 0x4A0420DE;
    case 0x4:    return 0xEB9E9819;
    case 0x8:    return 0xC4DF2204;
    case 0x10:   return 0xAF5709C6;
    case 0x20:   return 0x8016B3DB;
    case 0x40:   return 0xEB80FD6F;
    case 0x80:   return 0xFA1F900C;
    case 0x100:  return 0xD55E2A11;
    case 0x200:  return 0x2066CC8C;
    case 0x400:  return 0x0F277691;
    case 0x800:  return 0xB7CAF015;
    case 0x1000: return 0x39FFF8CF;
    case 0x2000: return 0x16BE42D2;
    case 0x4000: return 0x4AD84AA2;
    case 0x8000: return 0xF89709F6;
    default:     return 0;
    }
}

// 0x80070458
s32 Experiment_GetGrade(void* ray) {
    return gExperimentGrade;
}

// 0x80070978
// Adds (owner, sound, id) to the experiment sound table if not present yet (max 99 entries).
void RegisterExperimentSound(void* owner, u32 sound, u32 id) {
    s32 n = gExperimentSoundCount;
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < n; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id && *(u32*)(e + 0) == sound) return;
    }
    if (n + 1 >= 0x64) return;
    e = gExperimentSounds + n * 0x10;
    gExperimentSoundCount = gExperimentSoundCount + 1;
    *(void**)(e + 4) = owner;
    *(u32*)(e + 8) = id;
    *(u32*)(e + 0) = sound;
    *(s32*)(e + 0xC) = -1;
}

// 0x800709FC
// For each matching entry: stop its handle, set the sound's byte at +0x2E, restart it. With an
// owner the position is read from owner+4.
void PlayExperimentSoundAttached(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        if (owner != NULL) {
            *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0)), 0, (u8*)(*(void**)(*(u8**)(e + 4) + 4)), 0);
        } else {
            *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0)), 0, NULL, 0);
        }
    }
}

// 0x80070B18
// Like PlayExperimentSoundAttached, but a non-null owner value is passed as the second argument
// of PlaySoundAt (prop location) with no position.
void PlayExperimentSoundAtPropLocation(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        if (owner != NULL) {
            *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0)), (int)(intptr_t)owner, NULL, 0);
        } else {
            *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0)), 0, NULL, 0);
        }
    }
}

// 0x80070C30
// Restarts every matching entry's sound at volume byte vol, no position.
void PlayExperimentSound(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0)), 0, NULL, 0);
    }
}

// 0x80070D00
// Stops and clears the handle of every matching entry.
void StopExperimentSound(void* owner, u32 id) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id) {
            s32 h = *(s32*)(e + 0xC);
            if (h != -1) {
                SoundVoiceHandle_Release(h);
                *(s32*)(e + 0xC) = -1;
            }
        }
    }
}

// 0x80070D88
// First matching entry: if it has a live handle, query it via SoundVoice_IsActive; otherwise 0.
u32 ExperimentSound_IsPlaying(void* owner, u32 id) {
    u8* e = gExperimentSounds;
    for (s32 n = gExperimentSoundCount; n > 0; n--, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id) {
            if (*(s32*)(e + 0xC) == -1) return 0;
            EnsureVoiceHandle();
            return SoundVoice_IsActive(*(s32*)(e + 0xC));
        }
    }
    return 0;
}

// 0x80070E30
// Calls SoundSetVolume(v) once per matching entry that has a live handle.
void SetExperimentSoundVolume(void* owner, u32 id, f32 v) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id && *(s32*)(e + 0xC) != -1) {
            SoundSetVolume(*(s32*)(e + 0xC), v);
        }
    }
}
}

// 0x80070F40
void ClearExperimentSounds(void) { gExperimentSoundCount = 0; }

// Clamps a float into a range and stores it.
// 0x80070FAC
extern "C" void FloatStoreClamped(u8* a3, f32 f1) {
    f32 lo = lbl_805FD5D8;
    if (!(f1 < lo)) {
        f32 hi = lbl_805FD5F0;
        if (!(f1 > hi)) {
            *(f32*)(a3 + 0x84) = f1;
            return;
        }
        *(f32*)(a3 + 0x84) = hi;
        return;
    }
    *(f32*)(a3 + 0x84) = lo;
}

extern "C" {
// 0x800719A0
// Builds the battle result record (flag, score, ratio of the +0x74/+0x78 floats) from the
// tag-1 object in gCurrentExperiment and shows it; on success saves the reward experiment.
void SetFinalExperimentScore(s32 a0) {
    struct { u8 ok; s32 score; s32 ratio; s32 pad; s32 zero; } r;
    u8* o = gCurrentExperiment;
    if (o != NULL && *(s32*)o != 1) o = NULL;
    f32 score = (*(WFnF*)(*(u8**)(o + 0x4) + 0x64))(o);
    o = gCurrentExperiment;
    if (o != NULL && *(s32*)o != 1) o = NULL;
    f32 ratio = *(f32*)(o + 0x74) / *(f32*)(o + 0x78);
    if (a0 != 0) {
        r.ok = 1;
        r.score = (s32)score;
        r.ratio = (s32)ratio;
    } else {
        r.ok = 0;
        r.score = 0;
        r.ratio = 0;
    }
    r.zero = 0;
    LabShowBattleResult(gLab, &r);
    if (r.ok != 0) {
        SaveRewardExperiment(gSaveSystem, *(u32*)((u8*)gLab + 0x48), r.score);
    }
}
}

// 0x80071A9C
void SetDefaultExperimentScore(void) {}

// 0x80071BA8
s32 TestRestartInput(void) { return 0; }

extern "C" {
// 0x800743A8
// Calls the virtual slot 0x60 of the object in gCurrentExperiment (its secondary vtable at +4). The
// object is only used when its first word is 1; otherwise it is passed as NULL.
void OnExperimentFadeIn(void) {
    u8* obj = gCurrentExperiment;
    if (obj != NULL && *(s32*)obj != 1) obj = NULL;
    (*(void (**)(u8*))(*(u8**)(obj + 4) + 0x60))(obj);
}
}

// 0x800743D8
s32 ShouldShowExperimentFailureMovie(void) { return 1; }

extern "C" {
// 0x800743E0
// Script callback GetExperimentTypeFromStation: maps the station's model hash (object +0x9C ->
// +8) to the experiment type 0..11, or -1 when unknown.
u32 /*0x4D*/ GetExperimentTypeFromStation(u32 /*0x32*/ a0) {
    struct StationType { u32 hash; s32 type; };
    static const StationType kTypes[] = {
        {0x92871260u, 0}, {0x0B8E43DAu, 0}, {0x7C89734Cu, 0},            // 0x92871260 "brain_machineA"
        {0xDB05B1CCu, 1}, {0x350BD0E0u, 1}, {0x420CE076u, 1},            // 0xDB05B1CC "saw_machine_01A", 0x420CE076 "saw_machine_01B"
        {0xA3600262u, 2}, {0xD46732F4u, 2}, {0x4D6E634Eu, 2},            // 0x4D6E634E "reactor_machineA"
        {0x9B6A2315u, 3}, {0x026372AFu, 3}, {0x75644239u, 3},            // 0x9B6A2315 "robotic_evolutionA", 0x026372AF "robotic_evolutionB"
        {0xBD1461D1u, 4}, {0xCA135147u, 4}, {0x531A00FDu, 4},            // 0x531A00FD "fusion_weldingA"
        {0x9413299Eu, 5}, {0x0D1A7824u, 5}, {0x7A1D48B2u, 5},            // 0x9413299E "spirit_machineA", 0x0D1A7824 "spirit_machineB"
        {0x9709A54Au, 6}, {0xE00E95DCu, 6}, {0x7907C466u, 6},            // 0x7907C466 "astral_machineA"
        {0xBE109380u, 7}, {0xC917A316u, 7}, {0x2719C23Au, 7},            // 0x2719C23A "castle_brazier_machineA"
        {0x82BCADE3u, 8}, {0x1BB5FC59u, 8}, {0x6CB2CCCFu, 8},            // 0x82BCADE3 "staple_machineA", 0x1BB5FC59 "staple_machineB"
        {0xABDD70FCu, 9}, {0xDCDA406Au, 9}, {0x45D311D0u, 9},            // 0x45D311D0 "arm_wrestle_machineA"
        {0x011B533Au, 10}, {0xEF153216u, 10}, {0x761C63ACu, 10},         // 0xEF153216 "mystic_brew_machineA", 0x761C63AC "mystic_brew_machineB"
        {0xB0ED5F96u, 11}, {0xC7EA6F00u, 11}, {0x29E40E2Cu, 11},         // 0xB0ED5F96 "grow_juice_machineB", 0x29E40E2C "grow_juice_machineA"
    };
    u8* station = (u8*)(uintptr_t)a0;
    u32 hash = 0;
    u8* info = *(u8**)(station + 0x9C);
    if (info != NULL) hash = *(u32*)(info + 8);
    for (u32 i = 0; i < sizeof(kTypes) / sizeof(kTypes[0]); i++) {
        if (kTypes[i].hash == hash) return (u32)kTypes[i].type;
    }
    return (u32)-1;
}

// 0x8007472C
// Maps an experiment type (0..11) to its castle access id; -1 when out of range.
u32 /*0x4F*/ CastleAccessFromExperimentType(u32 /*0x4D*/ a0) {
    switch (a0) {
    case 0:  return 0xB;
    case 1:  return 0x9;
    case 2:  return 0x7;
    case 3:  return 0x6;
    case 4:  return 0x8;
    case 5:  return 0xF;
    case 6:  return 0x11;
    case 7:  return 0x10;
    case 8:  return 0xC;
    case 9:  return 0xD;
    case 10: return 0xE;
    case 11: return 0xA;
    default: return (u32)-1;
    }
}
}

// 0x800747DC
s32 RunIngredientsSelection(void) { return 1; }

// 0x800747E4
s32 StringHashValid(u32 a3) {
    // 1 when a3 is non-zero, 0 when it is zero: the top bit of (-a3 | a3) is set exactly then
    u32 x = (0u - a3) | a3;
    return (s32)(x >> 31);
}

extern "C" {
// 0x800747F4
// Maps a castle experiment name hash to its experiment index (-1 if unknown) and stores it in the
// lab (tail call LabSetExperimentIngredient).
void SetNextExperiment(u32 a0) {
    s32 idx = -1;
    switch (a0) {
        case 0x011581D3u: idx = 6; break;   // "castle_astral_reach"
        case 0xB4F82008u: idx = 8; break;   // (hash not resolved)
        case 0x9A1B7746u: idx = -1; break;  // "castle_empty"
        case 0x8BD3CCCEu: idx = 10; break;  // "castle_mystic_brew"
        case 0xA3D4805Au: idx = 0; break;   // "castle_brain_toss"
        case 0xC9ABAC90u: idx = 6; break;   // (hash not resolved)
        case 0xB7AEEBD1u: idx = 7; break;   // "castle_brazier"
        case 0x00F7B53Fu: idx = 5; break;   // "castle_spirit_drums"
        case 0x5AE4B3A6u: idx = 4; break;   // "castle_welding"
        case 0x0DA38580u: idx = 2; break;   // "castle_reactor"
        case 0x053BCBA4u: idx = 11; break;  // "castle_grow_juice"
        case 0x5AADD230u: idx = 1; break;   // "castle_saw"
        case 0x7A150909u: idx = 3; break;   // "castle_robot_evolution"
        case 0x5B291F8Cu: idx = 9; break;   // "castle_arm_wrestle"
        default: break;
    }
    LabSetExperimentIngredient((u8*)gLab, (u8*)(intptr_t)idx);  // r4 is an int index here
}
}

// 0x80074984
void LoadExperimentUI(s32 a3) {
    UIEngine_LoadUIScreenSet(a3, 0xF611F736u);
}

extern "C" {
// 0x80074990
// Pushes the experiment result UI screens for each flag that is set, then the final screen.
void PushExperimentUI(void) {
    static const s32 kFlags[] = { 1, 2, 0x4000, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200,
                                  0x400, 0x800, 0x1000, 0x2000, 0x8000 };
    s32 first = *(s32*)Lab_GetHudConfig();
    if (first != 0) UIScreen_Push((u32)first);
    for (u32 i = 0; i < sizeof(kFlags) / sizeof(kFlags[0]); i++) {
        if (fn_8006FA5C((s32*)Lab_GetHudConfig(), kFlags[i]) != 0) UIScreen_Push(ExperimentUIScreenHash(kFlags[i]));
    }
    UIScreen_Push(0xC62FBC4Eu);
}
}

// 0x80074CA0
s32 GetExperimentDifficulty(void) {  // lint:ok ExperimentMgr_GetDifficulty is ExperimentMgr_GetDifficulty in the asm
    return ExperimentMgr_GetDifficulty();
}

// 0x80074CA4
void SetNextExperimentDifficulty(s32 a3) {  // lint:ok ExperimentMgr_SetNextDifficulty is ExperimentMgr_SetNextDifficulty in the asm
    ExperimentMgr_SetNextDifficulty(a3);
}

// 0x80074D58
extern "C" u32 ControlFlow_IsActive(void) { return lbl_805FB130; }

// 0x80074D60
extern "C" void ControlFlow_SetActive(s32 a3) {
    lbl_805FB130 = (u8)a3;
}

extern "C" {
// 0x80074D80
void RegisterMinigameScriptFuncs(void) {
    RegisterChallengeScriptFuncs();
    RegisterExperimentScriptFuncs();
}

// 0x800754D0
// Script callback AddTrackableScoreTrigger: appends a (threshold, comparison, id) entry to the
// score trigger entry whose key (+4) matches a0. a2 is the comparison text ("<", "<=", ">", ">=", "=").
void AddTrackableScoreTrigger(u32 a0, f32 a1, u32 /*0x0A*/ a2, u32 a3) {
    const u8* op = (const u8*)a2;
    u32 cmp = 0;
    if ((s8)op[0] == '<') {
        cmp = (op[1] == '=') ? 2 : 3;
    } else if ((s8)op[0] == '>') {
        cmp = ((s8)op[1] != '=') ? 1 : 0;
    }
    u8* entry = NULL;
    u32 count = *(u32*)(gScoreTriggers + 0xAF0);
    for (u32 i = 0; i < count; i++) {
        if (a0 == *(u32*)(gScoreTriggers + i * 0x8C + 4)) {
            entry = gScoreTriggers + i * 0x8C;
            break;
        }
    }
    // No match leaves entry NULL and the original writes through it (crash); kept as is.
    s32 n = *(s32*)(entry + 0x88);
    *(s32*)(entry + 0x88) = n + 1;
    u8* slot = entry + n * 0xC;
    *(f32*)(slot + 0x10) = a1;
    *(u32*)(slot + 0x14) = cmp;
    *(u32*)(slot + 0x18) = a3;
}

// 0x80075590
// Adds a delta to a score entry (found by id in the trigger table), clamps it to [min, max]
// and stores it. The sub-entry loop in the asm has empty bodies, so it has no effect.
// Note: a missing id returns early here; the asm would dereference NULL.
void ModifyScore(u32 a0, f32 a1) {
    u8* entry = NULL;
    u32 count = *(u32*)(gScoreTriggers + 0xAF0);
    for (u32 i = 0; i < count; i++) {
        u8* e = gScoreTriggers + i * 0x8C;
        if (a0 == *(u32*)(e + 0x4)) {
            entry = e;
            break;
        }
    }
    if (entry == NULL) return;
    f32 v = *(f32*)(entry + 0x0) + a1;
    f32 lo = *(f32*)(entry + 0xC);
    if (v < lo) v = lo;
    f32 hi = *(f32*)(entry + 0x8);
    if (v > hi) v = hi;
    *(f32*)(entry + 0x0) = v;
}
}

// Minigame objects.
// 0x80075F8C
void TokenUpdate(ScriptCtx* a3) {  // lint:ok the callee is Token_UpdateMove in the asm
    u8* t = *(u8**)((u8*)a3 + 0x10);
    Token_UpdateMove(t, *(f32*)(t + 0x24));
}

// 0x80075F98
void RegisterMidiLoop(u32 a3, u32 a4) {  // lint:ok the callee is SpiritDrumsMidi_RegisterLoop in the asm
    SpiritDrumsMidi_RegisterLoop(*(u8**)(gDanceObject + 0x6CC), (s32)a3, (s32)a4);
}

// 0x80076B9C
extern "C" u32 Token_IsMoving(u8* a3) {
    return *(u8*)(a3 + 0x26C);
}

extern "C" {
// 0x80076BA4
// Advances a timed position blend (+0x268 elapsed / +0x264 duration, curve at +0x270) and writes
// the result into the position of the linked object (+0x4). At the end of the blend it clears
// the active byte, sends event 0x3B46FE41 and snaps the object to the start of the curve.
void Token_UpdateMove(u8* arg0, f32 dt) {
    f32 pos[3];
    f32 t = *(f32*)(arg0 + 0x268) + dt;
    f32 frac = t / *(f32*)(arg0 + 0x264);
    *(f32*)(arg0 + 0x268) = t;
    if (frac > 1.0f) frac = 1.0f;
    SegmentPath_GetPointAt(pos, *(void**)(arg0 + 0x270), frac);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = pos[0];
    *(f32*)(o + 0x4) = pos[1];
    *(f32*)(o + 0x8) = pos[2];
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    if (frac >= 1.0f) {
        *(u8*)(arg0 + 0x26C) = 0;
        EventSend(gEventMgr, arg0, NULL, 0x3B46FE41u, 0, 0, 1, 0);
        SegmentPath_GetPointAt(pos, *(void**)(arg0 + 0x270), 0.0f);
        o = *(u8**)(arg0 + 0x4);
        *(f32*)(o + 0x0) = pos[0];
        *(f32*)(o + 0x4) = pos[1];
        *(f32*)(o + 0x8) = pos[2];
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    }
}
}

// 0x80077CEC
extern "C" void StartBrokenGunLightingEffect(u8* a3) { WeldLightingSetBrokenGunPreset(*(u8**)(a3 + 0x10)); }

extern "C" {
void Experiment_UpdateMeterBars(u8* obj);                                            // 0x80070FD8

s32  LabExperimentGrade(u8* lab);

u8* Welding_Construct(u8* p);   // 0x80077D1C

u8* SpiritDrums_Construct(u8* p);   // 0x800756E0

u8* CastleSaw_Construct(u8* p);   // 0x8009F8E8

u8* BrainToss_Construct(u8* p);   // 0x8007D4DC

u8* RobotEvolution_Construct(u8* p);   // 0x8008ED38

u8* ReactorLeak_Construct(u8* p);   // 0x800940BC

u8* AstralRift_Construct(u8* p);   // 0x80099AF4

u8* GrowJuice_Construct(u8* p);   // 0x800A79A0

u8* Brazier_Construct(u8* p);   // 0x80086BE8

u8* ArmWrestle_Construct(u8* p);   // 0x800B2384

u8* MysticBrew_Construct(u8* p);   // 0x800B9AA0

u8* Stitching_Construct(u8* p);   // 0x800CE480

u8* GestureTest_Construct(u8* p);   // 0x800D02C0
}

typedef void (*VFn)(u8*, s32);

typedef void (*VFn0)(u8*);

static const u32 kHashTestObj = 0x7330664Au;   // "test_object_01A"

// Type-1 check on the experiment object: returns NULL when the tag at +0 is not 1.
static inline u8* AsExperiment(u8* p) {
    if (p != NULL && *(s32*)p != 1) return NULL;
    return p;
}

extern "C" {
// 0x8006FD18
// Experiment setup: caches the lab grade, creates the experiment object for the current experiment type
// (gScriptCtx + 0x1C) into gCurrentExperiment, remembers and notifies the "test_object_01A" actor, then
// resets the experiment object's fields.
void Experiment_Setup(void) {
    gExperimentGrade = LabExperimentGrade((u8*)gLab);
    u8* obj;
    switch (gScriptCtx[0x1C]) {
    case 8:  obj = (u8*)MemAllocCounted(0xA48);  if (obj != NULL) obj = ArmWrestle_Construct(obj); gCurrentExperiment = obj; break;
    case 9:  obj = (u8*)MemAllocCounted(0x1C4);  if (obj != NULL) obj = AstralRift_Construct(obj); gCurrentExperiment = obj; break;
    case 12: obj = (u8*)MemAllocCounted(0x3B0);  if (obj != NULL) obj = BrainToss_Construct(obj); gCurrentExperiment = obj; break;
    case 13: obj = (u8*)MemAllocCounted(0x83C);  if (obj != NULL) obj = Brazier_Construct(obj); gCurrentExperiment = obj; break;
    case 15: obj = (u8*)MemAllocCounted(0x3D14); if (obj != NULL) obj = GestureTest_Construct(obj); gCurrentExperiment = obj; break;
    case 16: obj = (u8*)MemAllocCounted(0x738);  if (obj != NULL) obj = GrowJuice_Construct(obj); gCurrentExperiment = obj; break;
    case 19: obj = (u8*)MemAllocCounted(0x48C);  if (obj != NULL) obj = MysticBrew_Construct(obj); gCurrentExperiment = obj; break;
    case 21: obj = (u8*)MemAllocCounted(0x6E4);  if (obj != NULL) obj = ReactorLeak_Construct(obj); gCurrentExperiment = obj; break;
    case 22: obj = (u8*)MemAllocCounted(0x828);  if (obj != NULL) obj = RobotEvolution_Construct(obj); gCurrentExperiment = obj; break;
    case 23: obj = (u8*)MemAllocCounted(0xD04);  if (obj != NULL) obj = CastleSaw_Construct(obj); gCurrentExperiment = obj; break;
    case 25: obj = (u8*)MemAllocCounted(0x6E0);  if (obj != NULL) obj = SpiritDrums_Construct(obj); gCurrentExperiment = obj; break;
    case 26: obj = (u8*)MemAllocCounted(0x3C10); if (obj != NULL) obj = Stitching_Construct(obj); gCurrentExperiment = obj; break;
    case 27: obj = (u8*)MemAllocCounted(0x111C); if (obj != NULL) obj = Welding_Construct(obj); gCurrentExperiment = obj; break;
    default: break;
    }

    u8* list = *(u8**)(*(u8**)gWorldState + 0x1A4);
    s32 total = *(s32*)(list + 0x94) + *(s32*)(list + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* l = *(u8**)(*(u8**)gWorldState + 0x1A4);
        s32 cnt = *(s32*)(l + 0x94);
        u8* actor;
        u8* rec;
        if (i < cnt) {
            actor = *(u8**)(*(u8**)(l + 0x120) + i * 4);
            rec = *(u8**)(l + 0x8C) + i * 0x40;
        } else {
            s32 j = i - cnt;
            actor = *(u8**)(*(u8**)(l + 0x12C) + j * 4);
            rec = *(u8**)(l + 0x90) + j * 0x40;
        }
        if ((*(s32*)(rec + 0x1C) & 0x40) && (*(s32*)(rec + 0x20) & 1) && actor != NULL) {
            u8* sub = *(u8**)(actor + 0x9C);
            u32 hash = sub != NULL ? *(u32*)(sub + 0x8) : 0;
            if (hash == kHashTestObj) {
                gTrackedActor = actor;
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFn*)(*(u8**)actor + 0x18))(actor, 0);
                ScopedLockDtor(&lock, -1);
            }
        }
    }

    if (gCurrentExperiment != NULL) {
        u8* p = AsExperiment(gCurrentExperiment);
        (*(VFn0*)(*(u8**)(p + 0x4) + 0x54))(p);
    }
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x74) = 0.0f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x78) = 0.0f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x7C) = 0.5f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x80) = 0.5f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x84) = 0.5f;
    Experiment_UpdateMeterBars(AsExperiment(gCurrentExperiment));
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x88) = 0.0f;
}
}

extern "C" {
u32   StringHash(const char* s);                                    // 0x801EB704

void  UIPlayAnim(void* el, u32 anim);                               // 0x8019BE40

void  UISetNumber(void* el, s32 n);                                 // 0x8019F2A8

extern s32 gExperimentHudLastSeconds;          // 0x805F88C8 (last shown timer seconds)

extern const char lbl_805F88CC[]; // 0x805F88CC (":")

typedef void (*WFn)(void* self, s32 a);

// Looks up the HUD screen widget with the given name hash if the current lab state's HUD
// config has `flag` set; NULL otherwise.
static u8* HudScreen(u32 flag, u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return NULL;
    u8* cfg = (u8*)Lab_GetHudConfig();
    if (cfg == NULL) return NULL;
    if (*(u32*)(cfg + 0x10) & flag) return (u8*)ScreenSetFindWidget(set, hash);
    return NULL;
}

// Widget vtable (pointer at +0x138): slot +0x2C show, +0x30 hide, both (widget, mode).
static inline void WidgetShow(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x2C))(w, a); }

static inline void WidgetHide(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x30))(w, a); }
}

extern "C" {
// 0x800712BC
// Countdown timer HUD: shows |arg1| as M:SS (digit widgets) when it changed; with arg2 != 0
// starts the countdown anim and sound, otherwise hides the timer widget.
void ExperimentHudSetCountdown(u8* arg0, s32 arg1, s32 arg2) {
    u8* screen = HudScreen(0x2, 0x4A0420DE);
    if (screen == NULL) return;

    s32 secs = arg1 < 0 ? -arg1 : arg1;
    u8* d[4];
    d[0] = (u8*)UIWidgetFindChild(screen, 0xE3D91B28);
    d[1] = (u8*)UIWidgetFindChild(screen, 0x7AD04A92);
    d[2] = (u8*)UIWidgetFindChild(screen, 0x0DD77A04);
    d[3] = (u8*)UIWidgetFindChild(screen, 0x93B3EFA7);
    if (gExperimentHudLastSeconds != secs) {
        s32 s = secs % 60;
        UISetNumber(d[0], s % 10);
        UISetNumber(d[1], s / 10);
        UISetText(d[2], lbl_805F88CC, 1);
        UISetNumber(d[3], secs / 60);
        gExperimentHudLastSeconds = secs;
    }
    if (arg2 != 0) {
        u8* w = (u8*)UIWidgetFindChild(screen, 0x88847792);
        if (w != NULL && *(s32*)(w + 0x10) == 0) {
            UIPlayAnim(w, 0xCB4C4D10);
            WidgetShow(w, 2);
            u32 hash = StringHash("Generic_Timer_Countdown_Mo_01");
            u8* e = gExperimentSounds;
            for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
                if (*(s32*)(e + 0x4) == 0 && *(u32*)(e + 0x8) == hash) {
                    s32 h = *(s32*)(e + 0xC);
                    if (h != -1) SoundVoiceHandle_Release(h);
                    u8* snd = *(u8**)(e + 0x0);
                    if (snd != NULL) *(u8*)(snd + 0x2E) = 0;
                    if (gVoiceSfxHandle == NULL) {
                        void* v = MemAllocCounted(1);
                        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                        gVoiceSfxHandle = v;
                    }
                    *(s32*)(e + 0xC) = PlaySoundAt((u8*)(*(void**)(e + 0x0)), 0, NULL, 0);
                }
            }
        }
        for (s32 i = 0; i < 4; i++) {
            if (*(s32*)(d[i] + 0x10) == 0) UIPlayAnim(d[i], 0xDB3BF285);
        }
    } else {
        u8* w = (u8*)UIWidgetFindChild(screen, 0x88847792);
        if (w != NULL) WidgetHide(w, 2);
    }
}

// 0x800715B8
// Two-digit counter HUD: sets the ones and tens digit widgets from |arg1|.
void ExperimentHudSetTwoDigitCounter(u8* arg0, s32 arg1) {
    u8* screen = HudScreen(0x4000, 0x4AD84AA2);
    if (screen == NULL) return;
    s32 n = arg1 < 0 ? -arg1 : arg1;
    void* ones = UIWidgetFindChild(screen, 0x4DD2D818);
    void* tens = UIWidgetFindChild(screen, 0xD4DB89A2);
    UISetNumber(ones, n % 10);
    UISetNumber(tens, n / 10);
}

// 0x80074C10
void LoadExperiment(void) {
    LoadLevel(*(u32*)((u8*)Lab_GetHudConfig() + 0x4));
}
}

#include "game/clip_ring.h"

extern "C" {
extern u8 lbl_80345FCC[];         // 0x80345FCC (3 floats: bar colour)

extern u8 lbl_80345FD8[];         // 0x80345FD8

extern u8 lbl_80345FE4[];         // 0x80345FE4

extern u8 lbl_80345FF0[];         // 0x80345FF0

extern f32 lbl_805FD5FC;          // 0x805FD5FC

extern f32 lbl_805FD600;          // 0x805FD600 (bar width scale)

extern f32 lbl_805FD604;          // 0x805FD604

extern f32 lbl_805FD608;          // 0x805FD608

extern f32 lbl_805FD60C;          // 0x805FD60C

extern f32 lbl_805FD610;          // 0x805FD610

extern f32 lbl_805FD614;          // 0x805FD614

s32 WeldingOverPlate(u8* arg0);

void  WeldingGunOffUpdate(ScriptCtx* a0);

void  WeldingGunOnUpdate(ScriptCtx* a0);

s32   WeldingOverTrench(ScriptCtx* a0);

s32   WeldingOverDangerZone(void);

void  WeldingResetShakeCount(u8* a3);

void  WeldingUpdateShake(u8* a3);

void  WeldingResetOverheatCounter(u8* a3);

void  StartWeldLightingEffect(u8* a3);

void  StartBrokenGunLightingEffect(u8* a3);

void  StopWeldLightingEffect(u8* a3);

void  WeldingGunHeatDecrease(u8* a3);

s32   Experiment_GetGrade(void* ray);                                  // 0x80070458

s32   TrackPieceGroups_ContainsPiece(s32 a, s32 b);                               // 0x800C2628

extern s32 kBuzzsawTrackPieces[];

// Looks up the entry for the index at +0x6C in the table at +0x78 (count +0x74, span +0x70).
// Stores the entry pointer at +0x7C and returns the entry value, or 0 when out of range.
static s32 RingLookupEntry(u8* p) {
    s32 idx = *(s32*)(p + 0x6C);
    s32 val = 0;

    if (idx >= 0 && *(s32*)(p + 0x70) >= 0) {
        s32 len = *(s32*)(p + 0x74);
        s32 hi = *(s32*)(p + 0x70);
        s32 pos = idx;
        s32 inRange = 0;

        if (idx < len) {
            if (hi < idx) {
                if (idx <= hi) {
                    pos = idx + len;
                }
                hi += len;
            }
            inRange = (idx <= pos && pos <= hi);
        }
        if (inRange) {
            u8* entry = *(u8**)(p + 0x78) + idx * 4;
            *(u8**)(p + 0x7C) = entry;
            if (entry != NULL) {
                val = *(s32*)entry;
            }
        } else {
            *(u8**)(p + 0x7C) = NULL;
        }
    }
    return val;
}
}

extern "C" {
// 0x80070FD8
// Updates the three bar widgets from the value at +0x84: the first is placed directly, the
// other two ease toward it (rise / fall per frame delta); the second is recoloured in four steps.
void Experiment_UpdateMeterBars(u8* arg0) {
    u8* screen = HudScreen(0x1, 0x634B9C91);
    if (screen == NULL) return;

    u8* w = (u8*)UIWidgetFindChild(screen, 0x1183227A);
    if (w != NULL) {
        *(f32*)(w + 0x68) = lbl_805FD5FC + lbl_805FD600 * *(f32*)(arg0 + 0x84);
        WidgetShow(w, 0x18);
    }

    w = (u8*)UIWidgetFindChild(screen, 0xE8903BD7);
    if (w != NULL) {
        f32 target = *(f32*)(arg0 + 0x84);
        f32 cur = *(f32*)(arg0 + 0x7C);
        if (target > cur) {
            *(f32*)(arg0 + 0x7C) = cur + lbl_805FD604 * *(f32*)(gWorldState + 0xC);
        } else {
            *(f32*)(arg0 + 0x7C) = target;
        }
        *(f32*)(w + 0x74) = lbl_805FD600 * *(f32*)(arg0 + 0x7C);
        f32 v = *(f32*)(arg0 + 0x84);
        const f32* col;
        if (v < lbl_805FD608) {
            col = (const f32*)lbl_80345FCC;
        } else if (v < lbl_805FD5DC) {
            col = (const f32*)lbl_80345FD8;
        } else if (v < lbl_805FD610) {
            col = (const f32*)lbl_80345FE4;
        } else {
            col = (const f32*)lbl_80345FF0;
        }
        *(f32*)(w + 0x80) = col[0];
        *(f32*)(w + 0x84) = col[1];
        *(f32*)(w + 0x88) = col[2];
        *(f32*)(w + 0x8C) = lbl_805FD60C;
        WidgetShow(w, 0x38);
    }

    w = (u8*)UIWidgetFindChild(screen, 0xCB5F5088);
    if (w != NULL) {
        f32 target = *(f32*)(arg0 + 0x84);
        f32 cur = *(f32*)(arg0 + 0x80);
        if (target < cur) {
            f32 n = cur + lbl_805FD614 * *(f32*)(gWorldState + 0xC);
            *(f32*)(arg0 + 0x80) = n;
            if (n < target) *(f32*)(arg0 + 0x80) = target;
        } else {
            *(f32*)(arg0 + 0x80) = target;
        }
        *(f32*)(w + 0x74) = lbl_805FD600 * *(f32*)(arg0 + 0x80);
        WidgetShow(w, 0x38);
    }
}

// 0x8007919C
// Registers the script callbacks of this minigame (type 0x1D = query, 0x4E = action).
s32 RegisterWeldingScriptFuncs(void) {
    RegisterScriptFunc("WeldingGunOffUpdate", 0x4e, (void*)WeldingGunOffUpdate);
    RegisterScriptFunc("WeldingGunOnUpdate", 0x4e, (void*)WeldingGunOnUpdate);
    RegisterScriptFunc("WeldingOverPlate", 0x1d, (void*)WeldingOverPlate);
    RegisterScriptFunc("WeldingOverTrench", 0x1d, (void*)WeldingOverTrench);
    RegisterScriptFunc("WeldingOverDangerZone", 0x1d, (void*)WeldingOverDangerZone);
    RegisterScriptFunc("WeldingResetShakeCount", 0x4e, (void*)WeldingResetShakeCount);
    RegisterScriptFunc("WeldingUpdateShake", 0x4e, (void*)WeldingUpdateShake);
    RegisterScriptFunc("WeldingResetOverheatCounter", 0x4e, (void*)WeldingResetOverheatCounter);
    RegisterScriptFunc("StartWeldLightingEffect", 0x4e, (void*)StartWeldLightingEffect);
    RegisterScriptFunc("StartBrokenGunLightingEffect", 0x4e, (void*)StartBrokenGunLightingEffect);
    RegisterScriptFunc("StopWeldLightingEffect", 0x4e, (void*)StopWeldLightingEffect);
    return RegisterScriptFunc("WeldingGunHeatDecrease", 0x4e, (void*)WeldingGunHeatDecrease);
}

// 0x8009F730
s32 BuzzsawTrack_NeedsPiece(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 arg = 1;
    s32 cnt = 0;

    if (TrackPieceGroups_ContainsPiece(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        arg = last - *(s32*)(p + 0x6C);
        cnt = arg + 1;
    }
    if (cnt > kBuzzsawTrackPieces[Experiment_GetGrade((void*)(intptr_t)arg)]) {
        return 0;
    }
    return 1;
}
}

// 0x8007043C
extern "C" void fn_8007043C(void) { gExperimentGrade = *(s32*)lbl_805FB128; }

extern "C" {
// Returns 1 when the span length from +0x6C fits the limit at +0xD0, else 0.
// 0x8009BFE4
s32 AstralTrack_NeedsPiece(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 count = 0;

    if (TrackPieceGroups_ContainsPiece(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        count = (last - *(s32*)(p + 0x6C)) + 1;
    }
    return (count <= *(s32*)(p + 0xD0));
}
}
