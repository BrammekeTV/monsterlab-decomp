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

Locator* WorldFindLocator(void* world, u32 hash);                 // 0x8012AA50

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

void* AudioListeners_Reset(void* v);                                     // 0x80209814

void UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);     // 0x80209E70

void GameFlowSignal(s32 id, s32 a, s32 b);                      // 0x8000C7F4
}

struct StringTable;

extern "C++" StringTable* gStringTable;                         // 0x805FB910

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern void* gVoiceSfxHandle;                                      // 0x805FBBAC (voice SFX handle)

extern const char gEmptyString[];                               // 0x805F8200 (empty string)

extern "C++" u8 lbl_8035A760[];

extern u8 gCamera[];

extern f32 lbl_805FD5DC;

extern "C" {
u8* Instructions_Construct(u8* p, void* a);

f32 fn_801D8AD4(u8* p);
}

extern "C++" s32 gTrackedActor;          // 0x805FB120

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
        if (v != NULL) v = AudioListeners_Reset(v);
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
    *(void**)(arg0 + 0x4) = lbl_8035A760;
    *(s32*)(arg0 + 0x68) = arg1;
    *(f32*)(arg0 + 0x6C) = lbl_805FD5D8;
    *(f32*)(arg0 + 0x70) = fn_801D8AD4(gCamera);
    *(f32*)(arg0 + 0x7C) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x80) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x84) = lbl_805FD5DC;
    *(f32*)(arg0 + 0x88) = lbl_805FD5D8;
    return arg0;
}

// 0x8006FAF4
void ExperimentBase_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = lbl_8035A760;
        CameraSetFov(gCamera, *(f32*)(arg0 + 0x70));
        gTrackedActor = 0;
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
    u8* a = (u8*)WorldFindLocator(gWorldState, 0x834C7963);
    u8* b = (u8*)WorldFindLocator(gWorldState, 0xAAE1A370);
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
