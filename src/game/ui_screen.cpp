#include "types.h"
#include "revolution.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "engine/math.h"
#include "engine/view.h"
#include "game/character.h"
#include "game/node_ref.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern void* gVoiceSfxHandle;               // 0x805FBBAC (voice SFX handle)

// Log strings (0x803829F8 base + offset, see UIElement_CreateBaseRefused).
extern const char lbl_803826A8[];        // 0x803826A8 (log string)

extern const char lbl_803826E8[];        // 0x803826E8 (log string)

extern "C" {
s32 PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

void UIDebugLog(const char* fmt, ...);                       // 0x8018D370 (debug log)

void* MemAllocCounted(s32 n);                                     // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                   // 0x80209814

void SoundVoiceHandle_Release(s32 handle);                                 // 0x8020A398
}

// fn_80198DE4 is defined in src/engine/small_8019.cpp with C++ linkage.
extern "C++" BOOL fn_80198DE4(void* p);

extern "C" {
void    UIWidgetWalkTree(void* obj, void* cb, void* arg);            // 0x8019BFF8
}

typedef void (*VFnObjList)(void* self, void* list);

extern "C" {
extern f32   lbl_805FF930;                                         // 0x805FF930

extern u8    gUIStrDeferredRenderOverflow[];                                       // 0x80382748 (overflow log string)

void* ScreenSetFindWidget(void* set, u32 hash);                  // 0x80198E34

void* ScreenSetsCurrent(void* sets);                             // 0x8018D1E4

void  GameLogDebug(const char* fmt, ...);                         // 0x8018D1FC (debug log)

void  UILogDebugf(const char* fmt, ...);                         // 0x8018D2B8 (debug log)

s32 UIScreenSet_PushScreen(u8* arg0, u8* arg1);                      // 0x801987BC

s32   UIScreenSet_RemoveWidget(void* set, void* widget);                      // 0x80198A8C

const char* FormatHashString(u32 hash);                               // 0x801EB708

extern "C++" void* gScreenSets;        // 0x805FB654

extern const char gUIStringBlock[];      // 0x80381868 (UI script message strings)

extern const char gUIStrPopNoActiveScreenSet[];      // 0x8038191C (UIScreen_Pop: no active screen set)

extern const char gUIStrScreenPopTrace[];      // 0x80381974 (UIScreen_Pop trace)

BOOL   ScreenSet_HasScreen(void* set, void* w);                          // 0x80198C34

s32 ScreenSet_PopScreen(u8* set);                                      // 0x8019892C

s32 UIScreenSet_CloseAllWidgets(u8* set);                                      // 0x80198C78
}

extern "C" void PortModIgorPressed(u8* el);   // port_modigor.cpp

extern "C++" const char gUIStrNoActiveScreenSet[];

extern "C++" const char gUIStrWidgetNotFound[];

extern "C++" const char lbl_80381994[];

extern "C++" const char lbl_8038195C[];

extern void* gUiRenderModule;          // 0x805FB658 (UI root object)

extern "C" {
s32   UIRenderModule_ResetMatrixStack(u8* p);                                              // 0x80196668

u8*   fn_80198E20(u8* set);                                         // 0x80198E20 (returns a pointer; declared s32 in its leaf file)

void  UIElement_WalkChildren(u8* obj, s32 (*cbA)(void*, f32*), s32 (*cbB)(void), f32* t); // 0x8019C174

s32   UIElement_UpdateCallback(void* obj, f32* t);                                  // 0x80199C74

s32   UIElement_UpdatePostCallback(void);                                               // 0x80199DA4

void  UIFree(void* p);                                             // 0x8018D4CC
}

extern void* gUIPadState;          // 0x805FB670

// C++ linkage, as in src/engine/small_8019.cpp where it is defined.
BOOL UIInput_Pressed(void* obj, u32 mask);  // 0x801982A8

extern "C" {
s32 UIElement_PickCallback(u8* self, u8** best);                                      // 0x80199828 (callback; signature unknown)

s32 UIElement_IsPickable(u8* self);                                      // 0x8019CCAC

void    UIPlayAnim(void* el, u32 anim);                         // 0x8019BE40

int    SysSprintf(char* buf, const char* fmt, ...);             // 0x8033..

u8*     StridedArray_GetAt(u8* list, s32 index);                        // 0x8019552C (returns slot address)

s32    fn_8019555C(u8* list);                                   // 0x8019555C (element count)

void   UISlideshow_FixupVtables(u8* node);                                   // 0x801A1B2C

extern u8   gUIElementGroupVtable[];        // 0x80382C78

extern u8   gUITextVtable[];        // 0x80382DA4

extern u8   gUIImageVtable[];        // 0x80382E2C

extern u8   gUIModelVtable[];        // 0x80382F1C

extern u8   gUIEntityVtable[];        // 0x803830B4

extern u8   gUISliderPalleteMapTypeVtable[];        // 0x80383278

extern u8   gUISliderIndicatorTypeVtable[];        // 0x803832F4

extern u8   gUISliderScaledTypeVtable[];        // 0x8038336C

extern u8   gUISliderVtable[];        // 0x803833E0

extern u8   gUIGridVtable[];        // 0x803835E8

extern u8   gUIGridHighlightVtable[];        // 0x80383638

extern u8   gUIParticleEffectVtable[];        // 0x803836EC

extern u8   gUIGridItemVtable[];        // 0x80383790

s32 UIScreen_AddDeferredRender(u8* obj, u8* list);  // 0x80199CE8
}

extern "C" {
// 0x8018EE3C
// Whether the named screen is pushed in the current screen set.
u32 /*0x06*/ UIScreen_Is_Pushed(u32 a0) {
    void* w = NULL;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        w = ScreenSetFindWidget(set, a0);
    }
    if (w == NULL) {
        return 0;
    }
    return (u32)ScreenSet_HasScreen(set, w);
}

// 0x8018EEB4
// Script callback: pushes the UI screen with hash a0 onto the current screen set. Logs when there
// is no active screen set, or the widget does not exist (with its name).
void UIScreen_Push(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStringBlock);
        return;
    }
    void* w;
    void* set2 = ScreenSetsCurrent(gScreenSets);
    if (set2 == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        w = NULL;
    } else {
        w = ScreenSetFindWidget(set2, a0);
        if (w == NULL) {
            UIDebugLog(gUIStringBlock + 0x68, FormatHashString(a0));
            w = NULL;
        }
    }
    if (w != NULL) {
        GameLogDebug(gUIStringBlock + 0x94, a0);
        UIScreenSet_PushScreen((u8*)set, (u8*)w);
    }
}

// 0x8018EF9C
void UIScreen_Pop(void) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrPopNoActiveScreenSet);
        return;
    }
    GameLogDebug(lbl_8038195C);
    ScreenSet_PopScreen((u8*)set);
}

// 0x8018F000
// Script callback: pops the UI screen with hash a0 off the current screen set (logs when there is
// no active screen set; does nothing when the widget is not found).
void UIScreen_PopScreen(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrPopNoActiveScreenSet);
        return;
    }
    GameLogDebug(gUIStrScreenPopTrace);
    void* w = ScreenSetFindWidget(set, a0);
    if (w != NULL) UIScreenSet_RemoveWidget(set, w);
}

// 0x8018F088
void UIScreen_ClearStack(void) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return;
    }
    GameLogDebug(lbl_80381994);
    UIScreenSet_CloseAllWidgets((u8*)set);
}

// 0x8018F0EC
// Looks up widget a0 in the current screen set and calls its vtable command 2 (slot +0x2C when a1
// is set, +0x30 when clear). Logs and does nothing when the set or the widget is missing.
void UIScreen_SetVisibleFlag(u32 a0, u32 a1) {
    void* w = NULL;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrNoActiveScreenSet);
    } else {
        w = ScreenSetFindWidget(set, a0);
        if (w == NULL) {
            UIDebugLog(gUIStrWidgetNotFound, FormatHashString(a0));  // logged twice, as in the original
        }
    }
    if (w == NULL) {
        UIDebugLog(gUIStrWidgetNotFound, FormatHashString(a0));
        return;
    }
    u8* vt = *(u8**)((u8*)w + 0x138);
    if (a1 != 0) {
        void (*fn)(void*, s32) = (void (*)(void*, s32))(*(void**)(vt + 0x2C));
        fn(w, 2);
    } else {
        void (*fn)(void*, s32) = (void (*)(void*, s32))(*(void**)(vt + 0x30));
        fn(w, 2);
    }
}

// 0x8018F1D4
// Same as UIScreen_SetVisibleFlag, with command 1 instead of 2.
void UIScreen_SetEnableFlag(u32 a0, u32 a1) {
    void* w = NULL;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrNoActiveScreenSet);
    } else {
        w = ScreenSetFindWidget(set, a0);
        if (w == NULL) {
            UIDebugLog(gUIStrWidgetNotFound, FormatHashString(a0));  // logged twice, as in the original
        }
    }
    if (w == NULL) {
        UIDebugLog(gUIStrWidgetNotFound, FormatHashString(a0));
        return;
    }
    u8* vt = *(u8**)((u8*)w + 0x138);
    if (a1 != 0) {
        void (*fn)(void*, s32) = (void (*)(void*, s32))(*(void**)(vt + 0x2C));
        fn(w, 1);
    } else {
        void (*fn)(void*, s32) = (void (*)(void*, s32))(*(void**)(vt + 0x30));
        fn(w, 1);
    }
}

// 0x8019914C
// UI screen fixup walker: points node's +0x138 at the static table for its kind (+0x60, 0..6;
// kinds 2 and 3 also use the sub-kind at +0x13C), and recurses into child nodes. arg0 is unused.
// Returns -2 for a null node, else 0.
s32 UIScreen_FixupNode(s32 unused, u8* node) {
    (void)unused;
    if (node == NULL) return -2;
    switch (*(u32*)(node + 0x60)) {
    case 0:
        *(u8**)(node + 0x138) = gUIElementGroupVtable;
        break;
    case 1:
        *(u8**)(node + 0x138) = gUITextVtable;
        break;
    case 2:
        switch (*(s32*)(node + 0x13C)) {
        case 0: *(u8**)(node + 0x138) = gUIImageVtable; break;
        case 1: *(u8**)(node + 0x138) = gUIEntityVtable; break;
        case 2: *(u8**)(node + 0x138) = gUIModelVtable; break;
        case 3: *(u8**)(node + 0x138) = gUIParticleEffectVtable; break;
        case 4: UISlideshow_FixupVtables(node); break;
        default: UIDebugLog("UIScreenSet - Fixup unknown UIGraphic type ...\n"); break;
        }
        break;
    case 3: {
        switch (*(s32*)(node + 0x13C)) {
        case 0: *(u8**)(node + 0x138) = gUISliderScaledTypeVtable; break;
        case 1: *(u8**)(node + 0x138) = gUISliderIndicatorTypeVtable; break;
        case 2: *(u8**)(node + 0x138) = gUISliderPalleteMapTypeVtable; break;
        default:
            UILogDebugf("UIScreenSet - Fixup unknown UISlider type ...\n");
            *(u8**)(node + 0x138) = gUISliderVtable;
            break;
        }
        u8* list = *(u8**)(node + 0x15C);
        for (s32 i = 0; i < fn_8019555C(list); i++) {
            u8* child = *(u8**)StridedArray_GetAt(list, i);
            if (child != NULL) *(u8**)(child + 0x138) = gUIImageVtable;
        }
        break;
    }
    case 4: {
        *(u8**)(node + 0x138) = gUIGridVtable;
        UIScreen_FixupNode(0, *(u8**)(node + 0x1B4));
        u8* list = *(u8**)(node + 0x1BC);
        for (s32 i = 0; i < fn_8019555C(list); i++) {
            u8* child = *(u8**)StridedArray_GetAt(list, i);
            if (child != NULL) UIScreen_FixupNode(0, child);
        }
        break;
    }
    case 5:
        *(u8**)(node + 0x138) = gUIGridHighlightVtable;
        UIScreen_FixupNode(0, *(u8**)(node + 0x190));
        break;
    case 6: {
        *(u8**)(node + 0x138) = gUIGridItemVtable;
        for (u8* c = *(u8**)(node + 0x120); c != NULL; c = *(u8**)(c + 0x124)) UIScreen_FixupNode(0, c);
        break;
    }
    default: {
        char buf[0x100];
        SysSprintf(buf, "Need a fixup for UIElement type %d.", *(u32*)(node + 0x60));
        break;
    }
    }
    return 0;
}

// 0x8019957C
// Shuts the object down: calls virtual slot 0x14 (through the sub-object at +0x138) on each child in the
// list at +0x140 (count at +0x13C), releases the handle at +0x14C, then calls UIFree on the object.
s32 UIScreen_Shutdown(u8* arg0) {
    s32 i;

    for (i = 0; i < *(s32*)(arg0 + 0x13C); i++) {
        u8* child = *(u8**)(*(u8**)(arg0 + 0x140) + i * 4);
        if (child != NULL) {
            (*(void (**)(u8*))(*(u8**)(child + 0x138) + 0x14))(child);
        }
    }
    if (*(s32*)(arg0 + 0x14C) != -1) {
        SoundVoiceHandle_Release(*(s32*)(arg0 + 0x14C));
        *(s32*)(arg0 + 0x14C) = -1;
    }
    UIFree(arg0);
    return 0;
}

// 0x80199684
// Calls UIElement_WalkChildren with the object and the time callbacks; the time value is farg0 when the
// screen set is inactive or the object is the current one, otherwise lbl_805FF930.
s32 UIScreen_Update(u8* arg0, f32 farg0) {
    f32 sp8;
    f32 spC;

    sp8 = farg0;
    UIRenderModule_ResetMatrixStack((u8*)gUiRenderModule);
    if ((*(u32*)(arg0 + 0x64) & 1) != 0) {
        if (*(u8*)((u8*)gScreenSets + 0x94) == 0 ||
            arg0 == (u8*)(uintptr_t)fn_80198E20((u8*)ScreenSetsCurrent(gScreenSets)) ||
            *(u8*)(arg0 + 0x150) != 0) {
            UIElement_WalkChildren(arg0, UIElement_UpdateCallback, UIElement_UpdatePostCallback, &sp8);
        } else {
            spC = lbl_805FF930;
            UIElement_WalkChildren(arg0, UIElement_UpdateCallback, UIElement_UpdatePostCallback, &spC);
        }
    }
    return 0;
}

// 0x80199738
// Starts the screen-set transition animation on arg0 when both screen sets are ready and
// the current screen differs from the pending one.
void UIScreen_StartTransition(u8* arg0) {
    if (*(s32*)((u8*)gScreenSets + 0x70) != 0) return;
    if (!(*(s32*)(arg0 + 0x64) & 2)) return;
    u8* other = *(u8**)((u8*)gScreenSets + 0x7C);
    if (other == NULL) return;
    if (!(*(s32*)(other + 0x64) & 2)) return;
    UIWidgetWalkTree(arg0, (void*)UIElement_PickCallback, (u8*)gScreenSets + 0x70);
    if (*(s32*)((u8*)gScreenSets + 0x70) == 0) return;

    if (UIElement_IsPickable(*(u8**)((u8*)gScreenSets + 0x70)) == 0) {
        s32 pending = *(s32*)(*(u8**)((u8*)gScreenSets + 0x70) + 0xBC);
        if (pending == 0) return;
        u8* cur = fn_80198E20((u8*)ScreenSetsCurrent(gScreenSets));
        if (*(s32*)(cur + 0x144) == pending) return;
    }

    if (UIInput_Pressed(gUIPadState, 0x40) == 0) return;
    u8* el = *(u8**)((u8*)gScreenSets + 0x70);
    if (*(s32*)(el + 0x64) & 1) {
        UIPlayAnim(el, 0x43D82AB2U);
    } else {
        UIPlayAnim(el, 0x045B4317U);
    }
    PortModIgorPressed(el);   // PC port: a mod's button or screen in I.G.O.R. (port_modigor.cpp)
}

// 0x801999D4
// Checks the flags at +0x64 against fn_80198DE4 and the event kind arg1. When the event matches
// and flag bit 1 is set with a positive count at +0x13C, queues a callback through UIWidgetWalkTree.
s32 UIScreen_CollectDrawList(u8* arg0, s32 arg1, u8* arg2) {
    BOOL r3;
    s32 flags;
    s32 a;
    s32 b;
    s32 ok;

    r3 = fn_80198DE4(arg0);
    flags = *(s32*)(arg0 + 0x64);
    a = 0;
    if ((flags & 0x10000) && r3 == 0) {
        a = 1;
    }
    b = 0;
    if (a == 0 && r3 == 0) {
        b = 1;
    }
    ok = ((a == 1 && arg1 == 0) || (b == 1 && arg1 == 1) || (r3 == 1 && arg1 == 2));
    if (ok && (flags & 2) && *(s32*)(arg0 + 0x13C) > 0) {
        UIWidgetWalkTree(arg0, (void*)UIScreen_AddDeferredRender, arg2);
    }
    return 0;
}

// 0x80199B68
// Stops the looping SFX in slot 0x14C, then starts arg1 as a looping sound if its loop flag is set.
void UIScreen_PlayLoopingSoundFX(u8* arg0, u8* arg1) {
    s32 handle = *(s32*)(arg0 + 0x14C);
    void* v;

    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(arg0 + 0x14C) = -1;
    }
    if (arg1 == NULL) {
        UIDebugLog(lbl_803826A8);
        return;
    }
    if (*(u8*)(arg1 + 0x5) & 1) {
        if (gVoiceSfxHandle == NULL) {
            v = MemAllocCounted(1);
            if (v != NULL) {
                v = (void*)AudioListeners_Reset((u8*)v);
            }
            gVoiceSfxHandle = v;
        }
        *(s32*)(arg0 + 0x14C) = PlaySoundAt((u8*)arg1, 0, NULL, 0);
        return;
    }
    UIDebugLog(lbl_803826E8);
}

// 0x80199CE8
// Queues an object's render entry into a list if there is room and its state allows it.
// Returns -2 for bad args, -1 when the list is full, -7 when not eligible, 0 otherwise.
s32 UIScreen_AddDeferredRender(u8* obj, u8* list) {
    if (obj == NULL || list == NULL) {
        return -2;
    }
    if (*(s32*)(list + 0x4) + 1 > *(s32*)list) {
        UIDebugLog((const char*)gUIStrDeferredRenderOverflow);
        return -1;
    }
    s32 flags = *(s32*)(obj + 0x64);
    if ((flags & 2) == 0) {
        return -7;
    }
    if (!(*(f32*)(obj + 0x8C) > lbl_805FF930)) {
        return -7;
    }
    u8* sub = *(u8**)(obj + 0x128);
    if (sub != NULL && (*(s32*)(sub + 0x64) & 2) == 0) {
        return -7;
    }
    if ((flags & 0x40) == 0) {
        VFnObjList fn = *(VFnObjList*)(*(u8**)(obj + 0x138) + 0x20);
        fn(obj, list);
    }
    return 0;
}
}

#include <stdint.h>
#include "engine/rend.h"

typedef void (*UIColorFn)(void*, s32, f32, f32, f32, f32);   // element vtable (+0x138) +0x2C

typedef void (*UIVisFn)(void*, s32);                         // element vtable (+0x138) +0x30

extern "C" {
s32   fn_8019BC80(u8* arg0, u32 arg1);                                                // 0x8019BC80

u8*   fn_8019BF64(u8* widget, u32 hash);                                              // 0x8019BF64

u8*   MotionRecognizers_GetList(void);                                                              // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                                                    // 0x801B3378

extern const char gUIStrCursorNotDefined[];   // 0x80381318 ("UIEngine::ShowCursor : cursor not defined ...")
}

// 0x800E75EC
void UIScreen_SetPS2SnapToEnabled(u32 a3) {}

extern "C" {
// 0x8018CF1C
// Removes focus entry arg1 from the focus slots at +0x84/+0x88/+0x8C/+0x90 of arg0; if it was the
// focused one (+0x84) the cursor screen of gScreenSets is reset and hidden first. Returns 0.
s32 UIScreen_RemoveFocusEntry(u8* arg0, u8* arg1) {
    if (*(u8**)(arg0 + 0x84) == arg1) {
        u8* s = (u8*)gScreenSets;
        if (*(u8**)(s + 0x7C) != NULL) {
            u8* w = fn_8019BF64(*(u8**)(s + 0x7C), 0x0517EA02u);
            if (w != NULL) {
                fn_8019BC80(w, 0);
                *(f32*)(w + 0x80) = 0.0f;
                *(f32*)(w + 0x84) = 0.0f;
                *(f32*)(w + 0x88) = 0.0f;
                *(f32*)(w + 0x8C) = 0.0f;
                (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
            }
            w = fn_8019BF64(*(u8**)(s + 0x7C), 0x9C1EBBB8u);
            if (w != NULL) {
                fn_8019BC80(w, 0);
                *(f32*)(w + 0x80) = 0.0f;
                *(f32*)(w + 0x84) = 0.0f;
                *(f32*)(w + 0x88) = 0.0f;
                *(f32*)(w + 0x8C) = 0.0f;
                (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
            }
            w = fn_8019BF64(*(u8**)(s + 0x7C), 0x382C6918u);
            if (w != NULL) (*(UIVisFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
            if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), (u8*)(*(u32*)(s + 0x78)));
            u8* cursor = *(u8**)(s + 0x7C);
            if (cursor != NULL) {
                (*(UIVisFn*)(*(u8**)(cursor + 0x138) + 0x30))(cursor, 2);
                if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), (u8*)(*(u32*)(s + 0x78)));
            } else {
                UILogDebugf(gUIStrCursorNotDefined);
            }
            *(u8**)(s + 0x7C) = NULL;
        }
    }
    u8* f88 = *(u8**)(arg0 + 0x88);
    if (f88 == arg1) {
        u8* f8c = *(u8**)(arg0 + 0x8C);
        *(u8**)(arg0 + 0x88) = NULL;
        *(u8**)(arg0 + 0x84) = f8c;
    } else if (*(u8**)(arg0 + 0x8C) == arg1) {
        *(u8**)(arg0 + 0x84) = f88;
        *(u8**)(arg0 + 0x8C) = NULL;
    } else if (*(u8**)(arg0 + 0x90) == arg1) {
        *(u8**)(arg0 + 0x90) = NULL;
        if (*(u8**)(arg0 + 0x84) == arg1) *(u8**)(arg0 + 0x84) = f88;
    }
    UIScreenSet_CloseAllWidgets(arg1);
    return 0;
}
}

// 0x801999CC
extern "C" s32 UIScreen_Draw(void) {
    return -1;
}

extern "C" s32  UIScreen_FixupNode(s32, u8*);                    // 0x8019914C

// 0x80199534
extern "C" s32 fn_80199534(u8* a3) { return UIScreen_FixupNode(*(s32*)a3, a3); }  // lint:ok UIScreen_FixupNode is UIScreen_FixupNode in the asm
