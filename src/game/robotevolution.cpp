#include "types.h"
#include <math.h>
#include "engine/math.h"
#include "game/clip_ring.h"
#include "game/part.h"
#include <stddef.h>
#include <stdint.h>
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef f32 (*VGetScoreFn)(void* obj);                      // vtable +0x64: current score (<= 0 means lost)

typedef void (*VSetHiddenFn)(void* obj, s32 hidden);        // vtable +0x14 / +0x18

typedef u8* (*VFindFn)(void* obj, f32 a, f32 b);            // vtable +0x10

typedef void (*VWidgetFn)(void* widget, s32 what);          // widget helper table +0x2C

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                    // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                                    // 0x80070458

void  ScopedLockCtor(ScopedLock* l);                                              // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                                   // 0x801F53B0

void  StickRead(s32 channel, f32* x, f32* y);                                     // 0x80147704

void  TextureRelease(void* tex);                                                  // 0x80184028

void  UISetNumber(void* el, s32 n);                                               // 0x8019F2A8

void  UISetProgress(void* widget, f32 t);

void* UIWidgetFindChild(void* widget, u32 hash);                                  // 0x80199AEC

void* ExperimentHud_FindWidget(void);                                                          // 0x80070F4C

void  FloatStoreClamped(u8* p, f32 v);                                                  // 0x80070FAC

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                                          // 0x800712BC

void  RobotEvolutionDoor_Update(u8* p, f32 dt);                                                 // 0x80091E88

void  RobotEvolutionRobot_Update(u8* p, f32 dt);                                                 // 0x8009253C

void  RobotEvolutionRobot_Finish(u8* p);                                                         // 0x80092678

void  RobotEvolutionRobot_HideCountdown(u8* p);                                                         // 0x800928F4

void  RobotEvolutionRobot_ReleaseTexture(u8* p);                                                         // 0x800929D8

void  RobotEvolutionSmasher_Update(u8* p, s32 a, f32 dt);                                          // 0x80093B3C

void  RobotEvolutionSmasher_Start(u8* p);                                                         // 0x80093BF0

void  RobotEvolutionSmasher_SetHighlight(u8* p, s32 on);                                                 // 0x80093C20

void* MemAllocCounted(s32 n);                                                         // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                                       // 0x80209814

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern u8    gWorldState[];        // 0x803E6D00

extern "C++" s32   gZoneResourceSize;    // 0x805FB94C

extern s32   lbl_803471B0[];       // 0x803471B0 (tables indexed by the Experiment_GetGrade result)

extern s32   lbl_803471D0[];       // 0x803471D0

extern s32   lbl_803471E0[];       // 0x803471E0

extern s32   lbl_803471F0[];       // 0x803471F0

extern s32   lbl_80347220[];       // 0x80347220

extern u8    gScriptCtx[];       // 0x803C4298 (+0x38 = controller)

extern s32   gExperimentGrade;         // 0x805FB124 (returned by Experiment_GetGrade)

extern void* gVoiceSfxHandle;         // 0x805FBBAC (voice SFX handle)
}

static const u32 kHashRobotKid     = 0x0C898A89u;  // "robotkidA"

static const u32 kHashEvolutionDoor = 0xB4CA5278u; // "robot_evolution_door1A"

static const u32 kHashSmasher      = 0x5DB90DD2u;  // "robot_evolution_smasherA"

static const u32 kEventStart       = 0xC608C842u;

static const u32 kEventLose        = 0x117741C3u;

typedef u8*  (*VGetPtrFn)(void* obj);                 // vtable +0x10

typedef void (*VCallIntFn)(void* obj, s32 a);         // vtable +0x14 / +0x18

extern "C" {
u32   RandomU32(void);                                                          // 0x80143460

void  fn_800712B4(void);                                                        // 0x800712B4

void  fn_800712B8(void);                                                        // 0x800712B8

void  RobotEvolution_StartRound(u8* p);                                                       // 0x80091950

void  RobotEvolutionDoor_Register(u8* slot, s32 lane, u8* obj);                                 // 0x80091E28

void  fn_80091EE8(u8* p);                                                       // 0x80091EE8

void  RobotEvolutionDoor_StartTimer(u8* p, f32 v);                                                // 0x80091F18

void  RobotEvolutionRobot_Register(u8* slot, s32 lane, u8* obj, u32 hash, s32 a, s32 b, s32 c);  // 0x8009231C

void  fn_800925A4(u8* p);                                                       // 0x800925A4

void  RobotEvolutionRobot_StartTimer(u8* p, f32 v);                                                // 0x800925B0

void  RobotEvolutionRobot_ShowAnswer(u8* obj, s32 playEffects);                                    // 0x80092A30

void  RobotEvolutionRobotsAssignScores(void);                                                        // 0x80092D10

void  RobotEvolutionSmasher_Register(u8* slot, s32 lane, u8* obj, s32 a, s32 b);                   // 0x800939EC

BOOL  RobotEvolutionRound_IsTuningEnabled(u8* lab, s32 level);                                          // 0x80217094

BOOL  RobotEvolutionRound_GetItemRowFloats(void* unused, s32 id, f32* a, f32* b, f32* c, f32* d);        // 0x80217134

extern f32 lbl_80347200[4];        // 0x80347200

extern f32 lbl_80347210[4];        // 0x80347210

extern s32 lbl_803471C0[];         // 0x803471C0 (score table indexed by Experiment_GetGrade)
}

static const u32 kHashLightBeam     = 0x041ED221u;  // "light_beamA"

static const u32 kHashRobotCurtains = 0xEFA3FBB0u;  // "robot_evolution_curtinsA"

static const u32 kHashRobotGears    = 0xCFFA4661u;  // "robot_evolution_gearsA"

extern "C" {
u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                                              // 0x801F94EC

u8*   RobotEvolutionRound_Delete(u8* p, s32 del);                                              // 0x80216B94

u8* RobotEvolutionDoor_Delete(void*, s32);  // 0x80091D28

u8*   RobotEvolutionSmasher_Delete(u8* p, s32 del);                                              // 0x800938E0

u8*   RobotEvolutionRobot_Delete(u8* p, s32 del);                                              // 0x8009215C

void  ExperimentBase_Delete(u8* p, s32 a);                                                // 0x8006FAF4

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0

void  operator_delete(void* p);                                                 // 0x801D426C

extern u8 gRobotEvolutionExperimentVtable[];                    // 0x8035BC90 (vtable)

struct Locator;

void*    WorldFindLocator(u8* world, u32 hash);   // 0x8012AA50

BOOL RobotEvolutionRound_InitMaxLevel(u8* p);               // 0x80216BF0

void RobotEvolutionRound_Clear(u8* p);          // 0x80216C60

void fn_801F8F34(u8* p, f32 v);          // 0x801F8F34

void fn_801F8FA0(u8* p, f32 v);          // 0x801F8FA0

void MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n);   // 0x801F8628

u8* MotionRecognizers_GetList(void);                  // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);         // 0x801B3310

void PtrArray_Remove(u8* p, u8* key);       // 0x801B3378

void RobotEvolutionDoor_Reset(u8* p);                 // 0x80091E44

void RobotEvolutionSmasher_Reset(u8* p);                // 0x80093A88

void RobotEvolutionRobot_Reset(u8* p);                // 0x800923DC

void    UISetText(void* el, const char* text, s32 a);                                    // 0x8019EFC8

void    UIElement_PlayUIAnim(u32 element, u32 anim);                                     // 0x801903CC

s32     UISlider_SetMinValueImpl(u8* a3, f32 f1);                                                     // 0x801A403C

s32     UISlider_SetMaxValueImpl(u8* a3, f32 f1);                                                     // 0x801A4050

extern const char lbl_805F8A28[];  // 0x805F8A28 (text)

extern f32 lbl_805FDA90;     // 0x805FDA90

extern f32 lbl_805FDAA8;     // 0x805FDAA8

void ExperimentBase_UpdateHints(u8* p, f32 dt);                                        // 0x800704AC

void AnimPlayer_WrapTime(u8** arg0, f32 farg0);                                 // 0x8018BF60

s32 AttachedEffects_FindRecord(u8* p, u32 hash);                                       // 0x801EC880

void fn_801ECD1C(u8* p, s32 idx, s32 immediate);                        // 0x801ECD1C
}

typedef u8** (*FnPtrObj)(u8**);

extern "C" void app_PlayMusic(u32, f32);

extern f32 lbl_805FDAA0;

extern "C" {
void RobotEvolution_Clear(u8* arg0);  // 0x8008F7D4

void RobotEvolution_FindZoneObjects(u8* arg0);  // 0x8008F1F8

void RobotEvolution_UpdateHud(u8* p);  // 0x800906EC

void RobotEvolution_UpdateSelection(u8* p, f32 );  // 0x80090900

void RobotEvolution_UpdateSlots(u8* p, f32 dt);  // 0x80090B00

void RobotEvolution_UpdateRound(u8* arg0, f32 farg0);  // 0x80090D24

void RobotEvolution_EndGame(u8* p, s32 unused);  // 0x800917FC

void RobotEvolution_SetRoundState(u8* p, s32 state);  // 0x8009133C
}

static inline u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

static inline s32 ZoneEntryCount(void) {
    u8* res = ZoneRecord();
    return *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
}

// Object and flag record of zone entry i (first the static list, then the dynamic one).
static inline void ZoneEntry(s32 i, u8** obj, u8** rec) {
    u8* res = ZoneRecord();
    s32 first = *(s32*)(res + 0x94);
    if (i < first) {
        *obj = ((u8**)*(u8**)(res + 0x120))[i];
        *rec = *(u8**)(res + 0x8C) + i * 0x40;
    } else {
        s32 j = i - first;
        *obj = ((u8**)*(u8**)(res + 0x12C))[j];
        *rec = *(u8**)(res + 0x90) + j * 0x40;
    }
}

// Script object type hash (info at +0x9C, hash at +8), 0 if there is no info block.
static inline u32 ObjTypeHash(u8* obj) {
    u8* info = *(u8**)(obj + 0x9C);
    return info != NULL ? *(u32*)(info + 0x8) : 0;
}

extern "C" {
// Returns 1 when each of the three slot states (+0xB0/+0xF8/+0x140, stride 0x48) is "2" exactly
// when it is not the selected index (+0x324 is the selected slot).
static s32 SlotStatesMatchSelection(u8* p) {
    static const s32 kOff[3] = {0xB0, 0xF8, 0x140};
    for (s32 i = 0; i < 3; i++) {
        s32 st = *(s32*)(p + kOff[i]);
        if (st != 2 && *(s32*)(p + 0x324) != i) return 0;
        if (st == 2 && *(s32*)(p + 0x324) == i) return 0;
    }
    return 1;
}
}

// Drops one reference of a texture-like object; releases it when the count (+0x24) hits zero.
static void ReleaseRef(u8* tex) {
    s32 n = *(s32*)(tex + 0x24) - 1;
    *(s32*)(tex + 0x24) = n;
    if (n == 0) TextureRelease(tex);
}

extern "C" {
// 0x8008EF14
// Destructor for the big object: releases sub-objects and arrays, then frees if del > 0.
u8* RobotEvolution_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = (void*)gRobotEvolutionExperimentVtable;
        RobotEvolution_Clear(arg0);
        DirectionalSpikeRecognizer_Delete(arg0 + 0x35C, -1);
        RobotEvolutionRound_Delete(arg0 + 0x2A8, -1);
        __destroy_arr(arg0 + 0x1F8, (void (*)(void*, s32))RobotEvolutionDoor_Delete, 0x14, 3);
        __destroy_arr(arg0 + 0x180, (void (*)(void*, s32))RobotEvolutionSmasher_Delete, 0x28, 3);
        __destroy_arr(arg0 + 0xA8, (void (*)(void*, s32))RobotEvolutionRobot_Delete, 0x48, 3);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x8008F068
// Setup: calls the owner slot +0x54, looks up nine locators (+0x284..+0x2A4), sets the ray
// test height (+0x7E8 = 70) and the matching +0x7EC value from lbl_80347200, then configures
// the +0x35C sub-object and registers it.
void RobotEvolution_Init(u8* arg0) {
    (*(void (**)(u8*))(*(u8**)(arg0 + 0x4) + 0x54))(arg0);
    *(Locator**)(arg0 + 0x284) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xB0D82495u);
    *(Locator**)(arg0 + 0x288) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x29D1752Fu);
    *(Locator**)(arg0 + 0x28C) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x5ED645B9u);
    *(Locator**)(arg0 + 0x290) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x2663C0F0u);
    *(Locator**)(arg0 + 0x294) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xBF6A914Au);
    *(Locator**)(arg0 + 0x298) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xC86DA1DCu);
    *(Locator**)(arg0 + 0x29C) = (Locator*)WorldFindLocator((u8*)gWorldState, 0xCF0BE857u);
    *(Locator**)(arg0 + 0x2A0) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x5602B9EDu);
    *(Locator**)(arg0 + 0x2A4) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x2105897Bu);
    RobotEvolution_FindZoneObjects(arg0);
    RobotEvolutionRound_InitMaxLevel(arg0 + 0x2A8);
    *(f32*)(arg0 + 0x7E8) = 70.0f;
    s32 r = Experiment_GetGrade(NULL);   // the argument is ignored (returns a global)
    *(f32*)(arg0 + 0x7EC) = (r <= 3 && r >= 0) ? lbl_80347200[r] : lbl_80347200[0];
    fn_801F8F34(arg0 + 0x35C, 0.1f);
    fn_801F8FA0(arg0 + 0x35C, 0.3f);
    s8 flags[3] = {0, -1, 0};
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x35C, flags, 1);
    *(s32*)(arg0 + 0x3F4) = 0;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x35C);
}

// 0x8008F1F8
// Registers the robot-evolution lab objects of the zone: every flagged object is classified by
// its type hash and bound to the matching lane slot (left / middle / right by its x sign).
void RobotEvolution_FindZoneObjects(u8* arg0) {
    s32 total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if (!(*(u32*)(rec + 0x1C) & 0x40) || obj == NULL) continue;
        u32 type = ObjTypeHash(obj);
        if (type == kHashLightBeam) {
            *(u32*)(obj + 0x15C) |= 0x400000;
            ScopedLock sl;
            ScopedLockCtor(&sl);
            (*(VCallIntFn*)(*(u8**)obj + 0x18))(obj, 1);
            ScopedLockDtor(&sl, -1);
            f32 s = **(f32**)(obj + 4);
            if (s >= 1.0f)       *(u8**)(arg0 + 0x98) = obj;
            else if (s <= -1.0f) *(u8**)(arg0 + 0xA0) = obj;
            else                 *(u8**)(arg0 + 0x9C) = obj;
        } else if (type == kHashRobotCurtains) {
            *(u8**)(arg0 + 0xA4) = obj;
            *(u32*)(obj + 0x15C) |= 0x400000;
        } else if (type == kHashRobotGears) {
            *(u8**)(arg0 + 0x90) = obj;
            *(u32*)(obj + 0x15C) |= 0x400000;
            u8* g = *(u8**)(arg0 + 0x90);
            u8* r = (*(VGetPtrFn*)(*(u8**)g + 0x10))(g);
            if (r != NULL) *(f32*)(arg0 + 0x94) = *(f32*)(r + 0xB0);
        } else if (type == kHashRobotKid) {
            *(u32*)(obj + 0x15C) |= 0x600000;
            f32 s = **(f32**)(obj + 4);
            if (s >= 1.0f) {
                RobotEvolutionRobot_Register(arg0 + 0xA8, 0, obj, 0x90252014u, *(s32*)(arg0 + 0x290), *(s32*)(arg0 + 0x29C), *(s32*)(arg0 + 0x284));
            } else if (s <= -1.0f) {
                RobotEvolutionRobot_Register(arg0 + 0x138, 2, obj, 0x07BA313Du, *(s32*)(arg0 + 0x298), *(s32*)(arg0 + 0x2A4), *(s32*)(arg0 + 0x28C));
            } else {
                RobotEvolutionRobot_Register(arg0 + 0xF0, 1, obj, 0xA1CD3A89u, *(s32*)(arg0 + 0x294), *(s32*)(arg0 + 0x2A0), *(s32*)(arg0 + 0x288));
            }
        } else if (type == kHashEvolutionDoor) {
            *(u32*)(obj + 0x15C) |= 0x400000;
            f32 s = **(f32**)(obj + 4);
            if (s >= 1.0f)       RobotEvolutionDoor_Register(arg0 + 0x1F8, 0, obj);
            else if (s <= -1.0f) RobotEvolutionDoor_Register(arg0 + 0x220, 2, obj);
            else                 RobotEvolutionDoor_Register(arg0 + 0x20C, 1, obj);
        } else if (type == kHashSmasher) {
            *(u32*)(obj + 0x15C) |= 0x400000;
            f32 s = **(f32**)(obj + 4);
            if (s >= 1.0f) {
                RobotEvolutionSmasher_Register(arg0 + 0x180, 0, obj, *(s32*)(arg0 + 0x290), *(s32*)(arg0 + 0x284));
            } else if (s <= -1.0f) {
                RobotEvolutionSmasher_Register(arg0 + 0x1D0, 2, obj, *(s32*)(arg0 + 0x298), *(s32*)(arg0 + 0x28C));
            } else {
                RobotEvolutionSmasher_Register(arg0 + 0x1A8, 1, obj, *(s32*)(arg0 + 0x294), *(s32*)(arg0 + 0x288));
            }
        } else {
            *(u32*)(obj + 0x15C) |= 0x400000;
            ScopedLock sl;
            ScopedLockCtor(&sl);
            (*(VCallIntFn*)(*(u8**)obj + 0x18))(obj, 1);
            ScopedLockDtor(&sl, -1);
        }
    }
    for (s32 i = 0; i < 5; i++) {
        f32 a, b, c, d;
        RobotEvolutionRound_GetItemRowFloats(arg0 + 0x2A8, i, &a, &b, &c, &d);
        *(f32*)(arg0 + i * 0x10 + 0x234) = 0.1f;
        *(f32*)(arg0 + i * 0x10 + 0x238) = 0.1f;
        *(f32*)(arg0 + i * 0x10 + 0x23C) = 0.1f;
        *(f32*)(arg0 + i * 0x10 + 0x240) = 0.0f;
    }
}

// 0x8008F660
// Resets the HUD widgets and plays the four UI animations; the bar progress comes from two ray lookups.
void RobotEvolution_ResetHud(u8* arg0) {
    ExperimentHudSetCountdown(arg0, (s32)*(f32*)(arg0 + 0x7E8), 0);
    FloatStoreClamped(arg0, lbl_805FDAA8);
    u8* w = (u8*)ExperimentHud_FindWidget();
    if (w != NULL) {
        UISetNumber(UIWidgetFindChild(w, 0x57EFBC28U), 0);
        UISetText(UIWidgetFindChild(w, 0xCEE6ED92U), lbl_805F8A28, 1);
        UISetNumber(UIWidgetFindChild(w, 0xB9E1DD04U), 0);
        u8* bar = (u8*)UIWidgetFindChild(w, 0x5A8F51E9U);
        s32 r1 = Experiment_GetGrade((void*)(uintptr_t)UISlider_SetMinValueImpl(bar, lbl_805FDA90));
        f32 f1v = (r1 <= 3 && r1 >= 0) ? lbl_80347200[r1] : lbl_80347200[0];
        s32 r2 = Experiment_GetGrade((void*)(uintptr_t)UISlider_SetMaxValueImpl(bar, f1v));
        f32 f2v = (r2 <= 3 && r2 >= 0) ? lbl_80347200[r2] : lbl_80347200[0];
        UISetProgress(bar, f2v);
    }
    UIElement_PlayUIAnim(0x7DBA57FFU, 0x3D242667U);
    UIElement_PlayUIAnim(0x90252014U, 0x3D242667U);
    UIElement_PlayUIAnim(0xA1CD3A89U, 0x3D242667U);
    UIElement_PlayUIAnim(0x07BA313DU, 0x3D242667U);
}

// 0x8008F7D4
// Teardown counterpart of RobotEvolution_Init: unregisters +0x35C, resets the three sub-records
// (+0x1F8, +0xA8, +0x180 arrays), restores the owner +0xB0 float, drops the texture at
// +0x358 and clears the state fields.
void RobotEvolution_Clear(u8* arg0) {
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x35C);
    for (s32 i = 0; i < 3; i++) {
        *(s32*)(arg0 + 0x98 + i * 4) = 0;
        RobotEvolutionDoor_Reset(arg0 + 0x1F8 + i * 0x14);
        RobotEvolutionRobot_Reset(arg0 + 0xA8 + i * 0x48);
        RobotEvolutionSmasher_Reset(arg0 + 0x180 + i * 0x28);
    }
    u8* owner = *(u8**)(arg0 + 0x90);
    u8* r = (*(u8* (**)(u8*))(*(u8**)owner + 0x10))(owner);
    if (r != NULL) *(f32*)(r + 0xB0) = *(f32*)(arg0 + 0x94);
    *(void**)(arg0 + 0x90) = NULL;
    *(s32*)(arg0 + 0xA4) = 0;
    *(s32*)(arg0 + 0x7E0) = -1;
    *(u8*)(arg0 + 0x7E4) = 0;
    if (*(u8**)(arg0 + 0x358) != NULL) {
        UIElement_PlayUIAnim(0x7DBA57FFu, 0x3D242667u);
        ReleaseRef(*(u8**)(arg0 + 0x358));
        *(void**)(arg0 + 0x358) = NULL;
    }
    *(s32*)(arg0 + 0x7F4) = 0;
    *(s32*)(arg0 + 0x7F8) = 0;
    *(s32*)(arg0 + 0x354) = 1;
    *(f32*)(arg0 + 0x800) = 0.0f;
    *(f32*)(arg0 + 0x804) = 0.0f;
    RobotEvolutionRound_Clear(arg0 + 0x2A8);
}
}

// 0x8008F908
extern "C" void RobotEvolution_StartMusic(void) {
    app_PlayMusic(0x74B93DC2, lbl_805FDAA0);
}

extern "C" {
// 0x8008FB64
// Timer-driven cue: when the timer passes 0 restarts the three emitters with shuffled values,
// and at the 0/1/2 thresholds fires the next queued event at an emitter slot.
void RobotEvolution_UpdateHints(u8* arg0, f32 farg0) {
    f32 sp[3];
    f32 f31 = *(f32*)(arg0 + 0x6C);
    f32 f2 = *(f32*)(arg0 + 0x8C) + farg0;
    f32 f30 = f31 + farg0;
    *(f32*)(arg0 + 0x8C) = f2;
    if (f2 <= 1.0f) return;
    ExperimentBase_UpdateHints(arg0, farg0);
    if (f31 == 0.0f) {
        sp[0] = 0.5f + (0.0f + (0.25f * (2.3283064e-10f * (f32)RandomU32())));
        sp[1] = 0.5f + (0.375f + (0.25f * (2.3283064e-10f * (f32)RandomU32())));
        sp[2] = 0.5f + (0.75f + (0.25f * (2.3283064e-10f * (f32)RandomU32())));
        for (s32 n = 0; n < 5; n++) {
            u32 a = RandomU32() % 3;
            u32 b = RandomU32() % 3;
            if ((s32)a != (s32)b) {
                f32 t = sp[a];
                sp[a] = sp[b];
                sp[b] = t;
            }
        }
        u8* slot = arg0;
        for (s32 i = 0; i < 3; i++) {
            u8* obj = *(u8**)(slot + 0xAC);
            u8** r = (*(FnPtrObj*)(*(u8**)obj + 0x10))((u8**)obj);
            if (r != NULL) AnimPlayer_WrapTime(r, sp[i]);
            slot += 0x48;
        }
    }
    if (f31 <= 0.0f && f30 >= 0.0f) {
        s32 idx = *(s32*)(arg0 + 0x814);
        if (idx < 3) {
            EventSend(gEventMgr, *(void**)(arg0 + idx * 0x28 + 0x184), NULL, 0xD7A63AA2u, 0, 0, 1, 0);
            *(s32*)(arg0 + 0x814) = *(s32*)(arg0 + 0x814) + 1;
        }
    }
    if (f31 <= 1.0f && f30 >= 1.0f) {
        s32 idx = *(s32*)(arg0 + 0x814);
        if (idx < 3) {
            EventSend(gEventMgr, *(void**)(arg0 + idx * 0x28 + 0x184), NULL, 0xD7A63AA2u, 0, 0, 1, 0);
            *(s32*)(arg0 + 0x814) = *(s32*)(arg0 + 0x814) + 1;
        }
    }
    if (f31 <= 2.0f && f30 >= 2.0f) {
        s32 idx = *(s32*)(arg0 + 0x814);
        if (idx < 3) {
            EventSend(gEventMgr, *(void**)(arg0 + idx * 0x28 + 0x184), NULL, 0xD7A63AA2u, 0, 0, 1, 0);
            *(s32*)(arg0 + 0x814) = *(s32*)(arg0 + 0x814) + 1;
        }
    }
    u8* r4 = *(u8**)(arg0 + 0xA4);
    if (*(u32*)(*(u8**)(r4 + 0xA0) + 0xF0) & 0x10) {
        u8* tbl = r4 + 0x94;
        fn_801ECD1C(tbl, AttachedEffects_FindRecord(tbl, 0xF3C07FC1u), 0);
    }
}

// 0x80090040
// Per-frame update: counts the round timer down, ends the round on timeout (or when both timers
// are out in the alternate mode), then updates the slots and the score handling.
void RobotEvolution_UpdateGame(u8* p, f32 dt) {
    *(f32*)(p + 0x7E8) = *(f32*)(p + 0x7E8) - dt;
    RobotEvolution_UpdateHud(p);
    if (lbl_803471F0[Experiment_GetGrade(p)] == 0) {
        if (*(f32*)(p + 0x7E8) <= 0.0f) RobotEvolution_EndGame(p, 1);
    } else {
        if (*(f32*)(p + 0x7E8) <= 0.0f && *(f32*)(p + 0x7EC) <= 0.0f) RobotEvolution_EndGame(p, 1);
    }
    if ((*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) <= 0.0f) RobotEvolution_EndGame(p, 0);
    RobotEvolution_UpdateSelection(p, dt);
    RobotEvolution_UpdateSlots(p, dt);
    RobotEvolution_UpdateRound(p, dt);
}

// 0x8009033C
// Teardown: sends the start event to every flagged robot/door/smasher object in the zone, resets
// the three slots, releases the texture at +0x358 and restores the base state.
void RobotEvolution_ResetGame(u8* p) {
    s32 n1 = *(s32*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize + 0x94);
    s32 n2 = *(s32*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize + 0x98);
    s32 total = n1 + n2;
    for (s32 i = 0; i < total; i++) {
        u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        s32 first = *(s32*)(res + 0x94);
        u8* obj;
        u8* rec;
        if (i < first) {
            obj = ((u8**)*(u8**)(res + 0x120))[i];
            rec = *(u8**)(res + 0x8C) + i * 0x40;
        } else {
            s32 j = i - first;
            obj = ((u8**)*(u8**)(res + 0x12C))[j];
            rec = *(u8**)(res + 0x90) + j * 0x40;
        }
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            s32 type = (info != NULL) ? *(s32*)(info + 0x8) : 0;
            if (type == (s32)kHashRobotKid || type == (s32)kHashEvolutionDoor || type == (s32)kHashSmasher) {
                EventSend(gEventMgr, obj, NULL, kEventStart, 0, 0, 1, 0);
            }
        }
    }
    u8* slot = p + 0xA8;
    for (s32 i = 0; i < 3; i++) {
        RobotEvolutionRobot_ReleaseTexture(slot);
        slot += 0x48;
    }
    u8* tex = *(u8**)(p + 0x358);
    if (tex != NULL) {
        s32 rc = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = rc;
        if (rc == 0) TextureRelease(tex);
        *(u8**)(p + 0x358) = NULL;
    }
    RobotEvolution_Clear(p);
    *(s32*)(p + 0x2AC) = gExperimentGrade;
    RobotEvolution_Init(p);
}

// 0x800904EC
// Score as a percentage (clamped to 0..100) of the points the current difficulty allows.
f32 RobotEvolution_GetMeter(u8* p) {
    s32 a = lbl_803471B0[Experiment_GetGrade(p)] * 2;
    s32 lim = *(s32*)(p + 0x2A8);
    s32 cap;
    if (lim < lbl_80347220[Experiment_GetGrade(p)]) {
        cap = *(s32*)(p + 0x2A8);
    } else {
        cap = lbl_80347220[Experiment_GetGrade(p)];
    }
    s32 total = a * cap;
    s32 sub = a * (*(s32*)(p + 0x354) - 1);
    s32 num = total / 2 + (*(s32*)(p + 0x7F4) - sub / 2);
    f32 pct = 100.0f * ((f32)num / (f32)total);
    if (pct < 0.0f) return 0.0f;
    if (pct > 100.0f) return 100.0f;
    return pct;
}

// 0x800906EC
// Updates the HUD widgets (score counters, progress bar, four gauges) and then the timer display.
void RobotEvolution_UpdateHud(u8* p) {
    u8* hud = (u8*)ExperimentHud_FindWidget();
    if (hud != NULL) {
        s32 n = *(s32*)(p + 0x7F8) + 1;
        UISetNumber(UIWidgetFindChild(hud, 0x57EFBC28u), n / 2);
        s32 m = *(s32*)(p + 0x7F8) + 1;
        UISetNumber(UIWidgetFindChild(hud, 0xB9E1DD04u), (m % 2) * 5);
        UISetProgress(UIWidgetFindChild(hud, 0x5A8F51E9u), *(f32*)(p + 0x7EC));
        static const u32 kGauges[4] = { 0x90252014u, 0xA1CD3A89u, 0x07BA313Du, 0x7DBA57FFu };
        for (s32 i = 0; i < 4; i++) {
            u8* w = (u8*)UIWidgetFindChild(hud, kGauges[i]);
            f32 v = *(f32*)(p + 0x804);
            *(f32*)(w + 0x90) = 0.0f;
            *(f32*)(w + 0x94) = 0.0f;
            *(f32*)(w + 0x98) = v;
            (*(VWidgetFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x18);
        }
    }
    f32 t = *(f32*)(p + 0x7E8);
    f32 clamped;
    if (t < 0.0f) clamped = 0.0f;
    else if (t > 600.0f) clamped = 600.0f;
    else clamped = t;
    f32 t2 = *(f32*)(p + 0x7E8);
    ExperimentHudSetCountdown(p, (s32)clamped, t2 <= 10.0f);
}

// 0x80090900
// Reads the stick: picks slot 0/1/2 from the horizontal axis, moves the highlight (animating the
// old and new slot objects, playing a sound), and starts the selected slot when the button is held.
// The second argument is unused.
void RobotEvolution_UpdateSelection(u8* p, f32 /*unused dt*/) {
    f32 y = 0.0f;
    f32 x = 0.0f;
    StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &x, &y);
    s32 dir;
    if (x < -0.7f) dir = 0;
    else if (x > 0.7f) dir = 2;
    else dir = 1;
    if (*(u8*)(p + 0x7E4) == 0) return;
    s32 cur = *(s32*)(p + 0x7E0);
    if (cur != dir) {
        if (cur != -1) {
            RobotEvolutionSmasher_SetHighlight(p + cur * 0x28 + 0x180, 0);
            u8* obj = *(u8**)(p + *(s32*)(p + 0x7E0) * 4 + 0x98);
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VSetHiddenFn*)(*(u8**)obj + 0x18))(obj, 1);
            ScopedLockDtor(&lock, -1);
        }
        *(s32*)(p + 0x7E0) = dir;
        RobotEvolutionSmasher_SetHighlight(p + dir * 0x28 + 0x180, 1);
        u8* obj = *(u8**)(p + *(s32*)(p + 0x7E0) * 4 + 0x98);
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VSetHiddenFn*)(*(u8**)obj + 0x14))(obj, 1);
        ScopedLockDtor(&lock, -1);
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x01C16BFEu, 0, 0, 0, 0, 0);
    }
    if (*(u8*)(p + 0x3EC) != 0) {
        f32 t = *(f32*)(p + 0x3F0);
        if (t > 0.0f) *(f32*)(p + 0x364) = t;
    }
    if (*(u8*)(p + 0x3EC) != 0) {
        u8* rec = p + dir * 0x28;
        s32 st = *(s32*)(rec + 0x188);
        bool active = (st == 1 || st == 2);
        if (!active) RobotEvolutionSmasher_Start(rec + 0x180);
    }
}

// 0x80090B00
// Per-frame slot update: scales the prop's speed with the remaining time, ticks the three slots,
// and awards the difficulty-table points for slots that finished.
void RobotEvolution_UpdateSlots(u8* p, f32 dt) {
    f32 ratio = 1.0f - (*(f32*)(p + 0x7E8) / 70.0f);
    f32 scale = 1.0f + 4.0f * ratio;
    u8* obj = *(u8**)(p + 0x90);
    u8* r = (*(VFindFn*)(*(u8**)obj + 0x10))(obj, 1.0f, ratio);
    if (r != NULL) *(f32*)(r + 0xB0) = *(f32*)(p + 0x94) * scale;
    for (s32 i = 0; i < 3; i++) {
        RobotEvolutionRobot_Update(p + 0xA8 + i * 0x48, dt);
        RobotEvolutionSmasher_Update(p + 0x180 + i * 0x28, *(s32*)(p + i * 0x48 + 0xB0) == 2, dt);
        RobotEvolutionDoor_Update(p + 0x1F8 + i * 0x14, dt);
        s32 st = *(s32*)(p + i * 0x28 + 0x188);
        u32 active = (st == 1 || st == 2) ? 1u : 0u;
        if (active == 1u && *(u8*)(p + i * 0x28 + 0x19C) == 1) {
            if (*(s32*)(p + i * 0x48 + 0xB0) == 1) {
                s32 pts;
                if (*(s32*)(p + 0x324) != i) pts = lbl_803471B0[Experiment_GetGrade(p)];
                else                         pts = lbl_803471E0[Experiment_GetGrade(p)];
                *(s32*)(p + 0x7F4) = *(s32*)(p + 0x7F4) + pts;
                FloatStoreClamped(p, (*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) / 100.0f);
                RobotEvolutionRobot_Finish(p + 0xA8 + i * 0x48);
            } else {
                s32 pts = lbl_803471D0[Experiment_GetGrade(p)];
                *(s32*)(p + 0x7F4) = *(s32*)(p + 0x7F4) + pts;
                FloatStoreClamped(p, (*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) / 100.0f);
            }
        }
    }
}

// 0x80090D24
// Per-frame state machine (state at +0x7FC) for the three-slot pick sequence: 0 waits for all
// slots idle, 1 waits for all ready, 2 counts down the timers and detects the chosen slot,
// 3 waits for the pick animation to finish, 4 counts rounds. Transitions via RobotEvolution_SetRoundState.
void RobotEvolution_UpdateRound(u8* arg0, f32 farg0) {
    switch (*(s32*)(arg0 + 0x7FC)) {
    case 0: {
        s32 ok = 1;
        if (*(s32*)(arg0 + 0xB0) != 0) ok = 0;
        if (*(s32*)(arg0 + 0x1FC) != 1) ok = 0;
        if (*(s32*)(arg0 + 0xF8) != 0) ok = 0;
        if (*(s32*)(arg0 + 0x210) != 1) ok = 0;
        if (*(s32*)(arg0 + 0x140) != 0) ok = 0;
        if (*(s32*)(arg0 + 0x224) != 1) ok = 0;
        if (ok != 0) RobotEvolution_SetRoundState(arg0, 1);
        break;
    }
    case 1: {
        s32 ok = 1;
        if (*(s32*)(arg0 + 0xB0) != 1) ok = 0;
        if (*(s32*)(arg0 + 0xF8) != 1) ok = 0;
        if (*(s32*)(arg0 + 0x140) != 1) ok = 0;
        if (ok != 0) RobotEvolution_SetRoundState(arg0, 2);
        break;
    }
    case 2: {
        *(f32*)(arg0 + 0x7EC) = *(f32*)(arg0 + 0x7EC) - farg0;
        *(f32*)(arg0 + 0x7F0) = *(f32*)(arg0 + 0x7F0) - farg0;
        s32 expired;
        if (lbl_803471F0[Experiment_GetGrade(arg0)] == 0) {
            expired = (*(f32*)(arg0 + 0x7EC) <= 0.0f) || (*(f32*)(arg0 + 0x7E8) <= 0.0f);
        } else {
            expired = *(f32*)(arg0 + 0x7EC) <= 0.0f;
        }
        if (expired != 0) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0xF48CB226u, 0, 0, 0, 0, 0);
            *(u8*)(arg0 + 0x7E4) = 0;
            s32 none;
            if (*(s32*)(arg0 + 0x188) == 1) none = 0;
            else if (*(s32*)(arg0 + 0x1B0) == 1) none = 0;
            else if (*(s32*)(arg0 + 0x1D8) == 1) none = 0;
            else none = 1;
            if ((u32)none == 1u) {
                *(u8*)(arg0 + 0x808) = 0;
                RobotEvolution_SetRoundState(arg0, 4);
            } else {
                RobotEvolution_SetRoundState(arg0, 3);
            }
            break;
        }
        if (*(f32*)(arg0 + 0x7F0) <= 0.0f) {
            u8* slot = arg0 + 0xA8;
            for (s32 i = 0; i < 3; i++, slot += 0x48) {
                RobotEvolutionRobot_HideCountdown(slot);
            }
        }
        *(f32*)(arg0 + 0x804) = *(f32*)(arg0 + 0x804) + *(f32*)(arg0 + 0x800) * farg0;
        s32 found = 1;
        u8* a = arg0;
        u8* b = arg0;
        for (s32 i = 0; i < 3; i++, a += 0x48, b += 0x28) {
            s32 st = *(s32*)(a + 0xB0);
            s32 cur = *(s32*)(b + 0x188);
            s32 pending = (cur == 1 || cur == 2);
            if (st != 2 && pending == 0 && *(s32*)(arg0 + 0x324) != i) {
                found = 0;
                continue;
            }
            if (st == 2 || pending == 1) {
                if (*(s32*)(arg0 + 0x324) == i) {
                    found = 1;
                    break;
                }
            }
        }
        if (found != 0) {
            *(u8*)(arg0 + 0x7E4) = 0;
            *(u8*)(arg0 + 0x808) = (u8)SlotStatesMatchSelection(arg0);
            RobotEvolution_SetRoundState(arg0, 3);
        }
        break;
    }
    case 3: {
        s32 none;
        if (*(s32*)(arg0 + 0x188) == 1) none = 0;
        else if (*(s32*)(arg0 + 0x1B0) == 1) none = 0;
        else if (*(s32*)(arg0 + 0x1D8) == 1) none = 0;
        else none = 1;
        if ((u32)none == 1u) {
            *(u8*)(arg0 + 0x808) = (u8)SlotStatesMatchSelection(arg0);
            RobotEvolution_SetRoundState(arg0, 4);
        }
        break;
    }
    case 4: {
        s32 ok = 1;
        if (*(s32*)(arg0 + 0xB0) == 3) ok = 0;
        if (*(s32*)(arg0 + 0xF8) == 3) ok = 0;
        if (*(s32*)(arg0 + 0x140) == 3) ok = 0;
        if (ok != 0) {
            s32 rounds = *(s32*)(arg0 + 0x354) + 1;
            *(s32*)(arg0 + 0x354) = rounds;
            if (rounds > *(s32*)(arg0 + 0x2A8) || *(f32*)(arg0 + 0x7E8) <= 0.0f) {
                RobotEvolution_EndGame(arg0, *(f32*)(arg0 + 0x7E8) <= 0.0f);
            } else {
                RobotEvolution_SetRoundState(arg0, 0);
            }
        }
        break;
    }
    }
}

// 0x8009133C
// Lab state change (state 0 reset, 1 start round with shuffled slot scores, 2 win, 3 plain,
// 4 end: hide the selected slot, release the texture, score and refresh the slots).
void RobotEvolution_SetRoundState(u8* p, s32 state) {
    if (state == 0) {
        *(s32*)(p + 0x7FC) = state;
        for (s32 i = 0; i < 3; i++) {
            fn_800925A4(p + 0xA8 + i * 0x48);
            fn_80091EE8(p + 0x1F8 + i * 0x14);
        }
    } else if (state == 1) {
        s32 r = Experiment_GetGrade(NULL);
        *(f32*)(p + 0x7EC) = lbl_80347200[(r >= 0 && r <= 3) ? r : 0];
        if (RobotEvolutionRound_IsTuningEnabled(p + 0x2A8, *(s32*)(p + 0x354))) {
            r = Experiment_GetGrade(NULL);
            *(f32*)(p + 0x7F0) = lbl_80347210[(r >= 0 && r <= 3) ? r : 0];
        } else {
            *(f32*)(p + 0x7F0) = 1.0f + *(f32*)(p + 0x7EC);
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0xD05A9099u, 0, 0, 0, 0, 0);
        RobotEvolution_StartRound(p);
        *(s32*)(p + 0x7FC) = state;
        f32 v[3];
        v[0] = 0.5f + (0.0f + (0.0625f * (2.3283064e-10f * (f32)RandomU32())));
        v[1] = 0.5f + (0.09375f + (0.0625f * (2.3283064e-10f * (f32)RandomU32())));
        v[2] = 0.5f + (0.1875f + (0.0625f * (2.3283064e-10f * (f32)RandomU32())));
        for (s32 k = 0; k < 5; k++) {
            u32 a = RandomU32() % 3;
            u32 b = RandomU32() % 3;
            if (a != b) {
                f32 t = v[a];
                v[a] = v[b];
                v[b] = t;
            }
        }
        for (s32 i = 0; i < 3; i++) {
            RobotEvolutionRobot_StartTimer(p + 0xA8 + i * 0x48, v[i]);
            RobotEvolutionDoor_StartTimer(p + 0x1F8 + i * 0x14, v[i]);
        }
    } else if (state == 2) {
        *(s32*)(p + 0x7FC) = state;
        *(u8*)(p + 0x7E4) = 1;
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x876455A2u, 0, 0, 0, 0, 0);
        if (*(u8**)(p + 0x358) != NULL) UIElement_PlayUIAnim(0x7DBA57FFu, 0x15726E29u);
    } else if (state == 3) {
        *(s32*)(p + 0x7FC) = state;
    } else if (state == 4) {
        s32 sel = *(s32*)(p + 0x7E0);
        if (sel != -1) {
            RobotEvolutionSmasher_SetHighlight(p + sel * 0x28 + 0x180, 0);
            u8* obj = *(u8**)(p + *(s32*)(p + 0x7E0) * 4 + 0x98);
            ScopedLock sl;
            ScopedLockCtor(&sl);
            (*(VCallIntFn*)(*(u8**)obj + 0x18))(obj, 1);
            ScopedLockDtor(&sl, -1);
        }
        u8* tex = *(u8**)(p + 0x358);
        *(s32*)(p + 0x7E0) = -1;
        if (tex != NULL) {
            UIElement_PlayUIAnim(0x7DBA57FFu, 0xB729E3E6u);
            tex = *(u8**)(p + 0x358);
            s32 rc = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = rc;
            if (rc == 0) TextureRelease(tex);
            *(u8**)(p + 0x358) = NULL;
        }
        u8 won = *(u8*)(p + 0x808);
        *(s32*)(p + 0x7FC) = state;
        if (won == 0) {
            fn_800712B4();
            for (s32 i = 0; i < 3; i++) {
                if (*(s32*)(p + i * 0x48 + 0xB0) != 2) {
                    s32 pts = lbl_803471C0[Experiment_GetGrade(NULL)];
                    *(s32*)(p + 0x7F4) = *(s32*)(p + 0x7F4) + pts;
                    FloatStoreClamped(p, (*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) / 100.0f);
                }
            }
        } else {
            fn_800712B8();
            *(s32*)(p + 0x7F8) = *(s32*)(p + 0x7F8) + 1;
        }
        RobotEvolutionRobotsAssignScores();
        RobotEvolutionRobot_ShowAnswer(p + 0xA8, *(u8*)(p + 0x808));
        RobotEvolutionRobot_ShowAnswer(p + 0xF0, *(u8*)(p + 0x808));
        RobotEvolutionRobot_ShowAnswer(p + 0x138, *(u8*)(p + 0x808));
    }
}

// 0x800917FC
// Ends the round: hides the gauge, releases the texture, stops the slots, deactivates the
// selected slot object and signals win (score > 0) or lose. The second argument is unused.
void RobotEvolution_EndGame(u8* p, s32 unused) {
    u8* tex = *(u8**)(p + 0x358);
    if (tex != NULL) {
        UIElement_PlayUIAnim(0x7DBA57FFu, 0x3D242667u);
        tex = *(u8**)(p + 0x358);
        s32 rc = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = rc;
        if (rc == 0) TextureRelease(tex);
        *(u8**)(p + 0x358) = NULL;
    }
    u8* slot = p + 0xA8;
    for (s32 i = 0; i < 3; i++) {
        RobotEvolutionRobot_HideCountdown(slot);
        slot += 0x48;
    }
    s32 cur = *(s32*)(p + 0x7E0);
    *(u8*)(p + 0x7E4) = 0;
    if (cur != -1) {
        RobotEvolutionSmasher_SetHighlight(p + cur * 0x28 + 0x180, 0);
        u8* obj = *(u8**)(p + *(s32*)(p + 0x7E0) * 4 + 0x98);
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VSetHiddenFn*)(*(u8**)obj + 0x18))(obj, 1);
        ScopedLockDtor(&lock, -1);
        *(s32*)(p + 0x7E0) = -1;
    }
    if ((*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) > 0.0f) {
        GameFlowSignal((s32)kEventStart, 0, 0);
    } else {
        GameFlowSignal((s32)kEventLose, 0, 0);
    }
}
}

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                                       // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);

void  RobotEvolutionDoor_SendClose(u8* p, s32 a);                                                  // 0x80091F28

void  RobotEvolution_SetResult(u8* p, s32 a);                                                  // 0x80092C40

u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  RobotEvolution_Init(u8* p);                                             // 0x8008F068

void  RobotEvolutionRobot_Construct(u8* p);                                             // 0x8009210C

void  RobotEvolutionSmasher_Construct(u8* p);                                             // 0x800938A4

void  fn_80091D04(u8* p);                                             // 0x80091D04

void  DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                                      // 0x801F94B0

u8*   ExperimentResult_Init(u8* p);                                             // 0x802168DC

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8
}

extern "C" {
// 0x8008ED38
// Constructor for an experiment object (vtable gRobotEvolutionExperimentVtable): base setup, three arrays of three
// sub-objects (+0xA8, +0x180, +0x1F8), a controller-bound sub-object at +0x35C, zeroed state.
u8* RobotEvolution_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 4);
    *(void**)(arg0 + 0x4) = (void*)gRobotEvolutionExperimentVtable;
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0xA4) = 0;
    __construct_array((u8*)(arg0 + 0xA8), (void (*)(void))RobotEvolutionRobot_Construct, (void (*)(void*, s32))((void (*)(void))RobotEvolutionRobot_Delete), 0x48, 3);
    __construct_array((u8*)(arg0 + 0x180), (void (*)(void))RobotEvolutionSmasher_Construct, (void (*)(void*, s32))((void (*)(void))RobotEvolutionSmasher_Delete), 0x28, 3);
    __construct_array((u8*)(arg0 + 0x1F8), (void (*)(void))fn_80091D04, (void (*)(void*, s32))((void (*)(void))RobotEvolutionDoor_Delete), 0x14, 3);
    ExperimentResult_Init(arg0 + 0x2A8);
    *(s32*)(arg0 + 0x354) = 1;
    *(s32*)(arg0 + 0x358) = 0;
    DirectionalSpikeRecognizer_Construct(arg0 + 0x35C, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x7E0) = -1;
    *(u8*)(arg0 + 0x7E4) = 0;
    *(f32*)(arg0 + 0x7E8) = 0.0f;
    *(f32*)(arg0 + 0x7EC) = 0.0f;
    *(f32*)(arg0 + 0x7F0) = 0.0f;
    *(s32*)(arg0 + 0x7F4) = 0;
    *(s32*)(arg0 + 0x7F8) = 0;
    *(s32*)(arg0 + 0x7FC) = 0;
    *(f32*)(arg0 + 0x800) = 0.0f;
    *(f32*)(arg0 + 0x804) = 0.0f;
    *(s32*)(arg0 + 0x818) = 0;
    *(s32*)(arg0 + 0x81C) = 0;
    *(s32*)(arg0 + 0x820) = 0;
    *(s32*)(arg0 + 0x824) = 0;
    for (s32 i = 0; i < 3; i++) {
        *(s32*)(arg0 + i * 4 + 0x98) = 0;
        RobotEvolutionRobot_Reset(arg0 + i * 0x48 + 0xA8);
        RobotEvolutionSmasher_Reset(arg0 + i * 0x28 + 0x180);
        RobotEvolutionDoor_Reset(arg0 + i * 0x14 + 0x1F8);
    }
    for (s32 o = 0x284; o <= 0x2A4; o += 4) *(s32*)(arg0 + o) = 0;
    RobotEvolution_Init(arg0);
    fn_80075264(arg0, 0x3A1);
    *(s32*)(arg0 + 0x8) = 0xFCC;
    *(s32*)(arg0 + 0xC) = 0xFCD;
    *(u32*)(arg0 + 0x30) = 0x4436EAC4u;
    *(u32*)(arg0 + 0x34) = 0xDD3FBB7Eu;
    return arg0;
}
}

// 0x80090038
extern "C" void RobotEvolution_OnGameplayEnter(u8* a3) { RobotEvolution_SetRoundState(a3, 0); }

extern "C" {
// 0x80090154
// Resets the three slots and event targets (mode 1), then plays the intro clip on the prop.
void RobotEvolution_BeginSuccess(u8* p) {
    u8* a = p + 0xA8;
    u8* b = p + 0x1F8;
    *(f32*)(p + 0x8C) = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        RobotEvolution_SetResult(a, 1);
        RobotEvolutionDoor_SendClose(b, 1);
        a += 0x48;
        b += 0x14;
    }
    u8* prop = *(u8**)(p + 0xA4);
    u8* x = *(u8**)(prop + 0x9C);
    if (x != NULL) {
        u8* set = *(u8**)(x + 0x48);
        if (set != NULL) PropPlayAnim(prop, AnimSetFindClip(set, (s32)0xCD668510u), 0, TRUE);
    }
}

// 0x80090248
// Same as RobotEvolution_BeginSuccess but with mode 0.
void RobotEvolution_BeginFailure(u8* p) {
    u8* a = p + 0xA8;
    u8* b = p + 0x1F8;
    *(f32*)(p + 0x8C) = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        RobotEvolution_SetResult(a, 0);
        RobotEvolutionDoor_SendClose(b, 0);
        a += 0x48;
        b += 0x14;
    }
    u8* prop = *(u8**)(p + 0xA4);
    u8* x = *(u8**)(prop + 0x9C);
    if (x != NULL) {
        u8* set = *(u8**)(x + 0x48);
        if (set != NULL) PropPlayAnim(prop, AnimSetFindClip(set, (s32)0xCD668510u), 0, TRUE);
    }
}

// 0x80090648
// Returns the signed word at +0x7F4 converted to float.
f32 RobotEvolution_GetScore(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0x7F4);
}
}

// 0x80216C60
// Sets the words at +0x0 and +0xA8 to -1 and clears the bytes at +0x8, +0x9 and +0xA.
extern "C" void RobotEvolutionRound_Clear(u8* a3) {
    *(s32*)(a3 + 0x0) = -1;
    *(s32*)(a3 + 0xA8) = -1;
    *(u8*)(a3 + 0x8) = 0;
    *(u8*)(a3 + 0x9) = 0;
    *(u8*)(a3 + 0xA) = 0;
}
