// Functions of src/game/draft_miss9.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Miscellaneous functions from the ninth "missing" draft batch: UI element animation player
// attach/reset/update, UI state-machine stepper (HudUpdateScreens), render display-list flush,
// prop animation start, input-button masks, small light/anim helpers and the UI debug log/alloc.
#include <stdarg.h>
#include <stdio.h>

#include "types.h"
#include "engine/rend.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

typedef u8* (*GetFn)(void*);                                // vtable +0x10 / +0xCC: returns a sub-object
typedef void (*UIVisFn)(void*);                             // UI element (+0x138) vtable +0x10
typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30
typedef void (*UIColorFn)(void*, s32, f32, f32, f32, f32);  // UI element (+0x138) vtable +0x2C with colour
typedef void (*StateFn)(void*, void*);                      // UI state vtable +0x10 / +0x14: (state, machine)
typedef u8* (*StateSubFn)(void*);                           // UI state machine sub-object vtable +0x18

extern "C" {
s32    AnimSetFindClip(void* set, s32 anim);                              // 0x801AC2FC
void   ExplorationPromptClear(BOOL animate);                              // 0x80016EA0
void   GameLog(int level, int category, const char* fmt, ...);            // 0x8000B2F0
void   PropPlayAnim(void* prop, int a, int b, BOOL once);                 // 0x80069350
void*  ScreenSetFindWidget(void* set, u32 hash);                          // 0x80198E34
int    SysSprintf(char* buf, const char* fmt, ...);                       // 0x80142EFC
s32 TriggerDoAction(void* action, void* a1, void* a2);                 // 0x801E0054
s32    WorldGetPhase(void* world);                                        // 0x800D83A8
u8*    GameEntity_Delete(u8* p, s32 del);                                       // 0x80062CE0
void   EventTargetList_FireNext(void);                                                 // 0x80126808
void   FlushDataCache(u8* base, s32 size);                                   // 0x80142ED0 (DCFlushRange)
void   RendThread_WaitQueueEmpty(void* p);                                              // 0x8015EA40
void   AnimTrack_ResolveKeyPointers(u8* p);                                                // 0x8016A3F8
void   AnimTrack_SeekKeys(u8* p);                                                // 0x8016A43C
void   AnimTrack_Sample(u8* p);                                                // 0x8016A788
u8*    RenderObjectWorld_FromLightList(u8* a);                                                // 0x801842C8
void   RenderObjectWorld_RemoveLight(u8* a, u8* b);                                         // 0x80184590
void   AnimPlayer_SetTimeFraction(u8* p, f32 t);                                         // 0x8018BEA4
void   UIDebugLog(const char* fmt, ...);                                 // 0x8018D370 (debug log)
u8*    UIHashTree_FindNode(u8* table, u32 hash);                                  // 0x8018E808
s32    UIElement_PlayUIAnimByHash(u8* arg0, u32* arg1);                                  // 0x8019BD18
u8*    Session_8019BF64(u8* container, u32 hash);                              // 0x8019BF64
void   UIElement_UpdateTransform(void* obj);                                            // 0x8019C348
s32 Session_801AB748(u8* p, f32 v);                                       // 0x801AB748
s32    UIAnimPlayer_Advance(void* h, f32 t);                                       // 0x801AB56C
s32    fn_801AB7D4(void* h);                                              // 0x801AB7D4
f32    Session_801AB7F0(void* h);                                              // 0x801AB7F0
f32    Session_801AB818(void* h);                                              // 0x801AB818
void*  UIAnimPlayer_Alloc(void* anim);                                           // 0x801ABAF4
void   UIAnimPlayer_Free(void* h);                                              // 0x801ABC50
void   UIAnimPlayer_Start(void* h, void* owner);                                 // 0x801ABCEC
void   EventMgrDispatchTo(void* mgr, void* obj, void* cb, void* ctx);            // 0x801B9FA4
s32 fn_801BB3D4(u8* arg0, s32 arg1, s32 arg2, s32 arg3, u8* arg4);                                                 // 0x801BB3D4 (event callback)
s32 fn_801BB434(void* mgr, s32 id, s32 a, s32 b);                                                 // 0x801BB434 (event callback)
void   HudCheckEventTriggers(u8* hud);                                              // 0x801BB8A0
void   HudFollowTransition(u8* hud, u8* sub, u8* state);                          // 0x801BBC9C
void   FSMState_Update(u8* state, u8* hud);                                   // 0x801BC098
void*  UIEngine_ObjAllocNamed(u32 size, const char* file, s32 line, void* tag, const char* zone, const char* name);   // 0x801D5584
void*  Heap_Alloc(u8* heap, u32 size);                                   // 0x801EEB20
const char* LimbEnumName(s32 idx);                                         // 0x8020E3D8
s32    fn_80336BF8(u8* file, const char* fmt, ...);                       // 0x80336BF8
void   operator_delete(void* p);                                          // 0x801D426C

extern u8   __files[];               // 0x803B4978
extern u8   gGame[];                 // 0x803B53A0
extern u8   lbl_80412BF8[];          // 0x80412BF8 (heap)
extern u8   gLogTextBuffer[];          // 0x80412F90 (log text buffer)
extern u8*  gSgMem;            // 0x805FB608 (global object pointer)
extern "C" u8   sRendDLs[];              // 0x80401108 (display-list records, 0x94 bytes each)
extern u8   sRendDLRecords[];        // 0x80401ADC (submit records, 0x14 bytes each)
extern s32  gViewportIndex;          // 0x805FB4BC (display list being recorded)
extern s32  gViewportCount;          // 0x805FB4C0 (1 while recording)
extern s32  sRendDLCapacity;            // 0x805FB4C4 (display-list capacity)
extern s32  gFrameBudget;            // 0x805FB4C8 (bytes still needing a cache flush start here)
extern s32  sRendDLBytesLeft;            // 0x805FB4CC
extern u8*  sRendDLCursor;            // 0x805FB4D0 (display-list write cursor)
extern s32  sRendDeferSubmit;            // 0x805FB4D4 (defer-submit flag)
extern s32  sRendDeferHead;            // 0x805FB4D8 (defer queue head)
extern s32  sRendDeferCount;            // 0x805FB4DC (defer queue count)
extern s32  sRendKeepDLs;            // 0x805FB4E0 (keep-display-lists flag)
extern s32  sRendKeptDLCount;            // 0x805FB4E8 (kept display-list count)
extern s32  sRendDLBalance;            // 0x805FB4EC (display-list balance)
extern s32  gRendThreadState;            // 0x805FB594 (render-thread object)
extern "C++" s32  gRendTexelsInMEM2;       // 0x805F95F8
extern f32  lbl_80376BD8[];          // 0x80376BD8 (vec3)
}
extern "C++" void* gEventMgr;        // 0x805FB6C8
extern "C++" void* gScreenSets;      // 0x805FB654

static const u32 kHashUpdate = 0x68DDF2FEu;   // "update"

extern "C" {





// 0x8004EED0
// Starts animation (hash) on a prop through its animation set (+0x9C -> +0x48) with the given
// play flag. Returns 1 when the animation started, 0 otherwise (log "Animation for %s not
// present" and a fallback pose when the clip is missing); returns 1 right away when the object
// returned by vtable +0xCC has a non-null pointer at +0x28 whose +0x28 field is set (busy).
s32 LimbPlayAnimHash(u8* arg0, u32 arg1, s32 arg2) {
    s32 result;
    u8* sub = (*(GetFn*)(*(u8**)arg0 + 0xCC))(arg0);
    if (sub != NULL) {
        sub = (*(GetFn*)(*(u8**)arg0 + 0xCC))(arg0);
        if ((sub + 0x28) != NULL) {
            sub = (*(GetFn*)(*(u8**)arg0 + 0xCC))(arg0);
            u8* p = *(u8**)(sub + 0x28);
            if (*(s32*)(p + 0x28) != 0) {
                return 1;
            }
        }
    }
    result = 0;
    u8* anim = *(u8**)(arg0 + 0x9C);
    if (anim != NULL) {
        u8* set = *(u8**)(anim + 0x48);
        if (set != NULL) {
            s32 clip = AnimSetFindClip(set, (s32)arg1);
            PropPlayAnim(arg0, clip, arg2, 0);
            if (clip >= 0) {
                result = 1;
            } else {
                AnimPlayer_SetTimeFraction((*(GetFn*)(*(u8**)arg0 + 0x10))(arg0), 1.0f);
                u8* info = (*(GetFn*)(*(u8**)arg0 + 0xCC))(arg0);
                fn_80336BF8(__files + 0xA0, "WARNING - Animation for %s not present\n",
                            LimbEnumName(*(s32*)(info + 0x4)));
            }
        }
    }
    return result;
}
















}  // extern "C"
