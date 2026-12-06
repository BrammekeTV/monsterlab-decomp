#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "game/character.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern void* lbl_805FB0DC;                 // 0x805FB0DC (active conversation object)

void UISetText(void* el, const char* text, s32 a);

void UIScreen_Push(u32 hash);

void UIElement_PlayUIAnim(u32 element, u32 anim);

void* ScreenSetsCurrent(void* sets);

void* ScreenSetFindWidget(void* set, u32 hash);

void* UIWidgetFindChild(void* widget, u32 hash);


s32 WorldGetPhase(void* world);

void PauseAllExplorationCharacters(void);

extern u8 lbl_805FB0E3[];

extern u8* lbl_805FB0FC;
}

extern u8 gGame[];

extern void* gScreenSets;

extern f32 lbl_805F8738;

extern f32 lbl_805FD2B8;

typedef void (*VFnI)(void*, s32);

extern "C" {
void  fn_80016FD0(Character* c, int animate);                     // 0x80016FD0
}

typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30

extern "C" {
void   ExplorationPromptClear(BOOL animate);                              // 0x80016EA0

void   fn_80126808(void);                                                 // 0x80126808
}

extern s32 lbl_805FB0D8;

// 0x800508D0
extern "C" s32 fn_800508D0(void) {
    return lbl_805FB0D8;
}

extern "C" {
// 0x8005150C
// Hides the HUD info panel of the current conversation phase: phase 2 clears the exploration
// prompt; phase 1 hides the widget 0xE7667FBE of the HUD screen set.
void ConversationHideHUDInfo(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        ExplorationPromptClear(1);
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        fn_80126808();
        u8* set = *(u8**)((u8*)gScreenSets + 0x88);
        if (set != NULL) {
            u8* w = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
            if (w != NULL) {
                (*(UIFlagFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
            }
        }
    }
}

// 0x800515A8
// Conversation start: in phase 2 refreshes the player prompt, in phase 1 asks the conversation
// HUD widget (hash 0xE7667FBE) to run its slot 0x2C with 2.
void ConversationShowHUDInfo(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        fn_80016FD0(*(Character**)(gGame + 0xD614), 1);
    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        void* sets = *(void**)((u8*)gScreenSets + 0x88);
        if (sets != NULL) {
            u8* w = (u8*)ScreenSetFindWidget(sets, 0xE7667FBEu);
            if (w != NULL) {
                (*(VFnI*)(*(u8**)(w + 0x138) + 0x2C))(w, 2);
            }
        }
    }
}

// 0x80051724
// Script callback: forwards a0 to the active conversation object's virtual slot 0xA0 (tail call).
void EnqueIdleAnim(u32 a0) {
    void* obj = lbl_805FB0DC;
    if (obj == NULL) return;
    (*(void (**)(void*, u32))(*(u8**)obj + 0xA0))(obj, a0);
}

// 0x80051834
void ShowConversationPopup(u32 /*character*/, s32 textId) {   // script signature 0x73; the original reads only r4
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        PauseAllExplorationCharacters();
    }
    lbl_805FB0E3[0] = 1;
    UIScreen_Push(0xBEF77BAEU);
    UIElement_PlayUIAnim(0x3BD6A2A1U, 0xA0DD766CU);
    void* widget = ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEU);
    if (widget != NULL) {
        lbl_805FB0FC = (u8*)UIWidgetFindChild(widget, 0xF8F01FECU);
        void* other = UIWidgetFindChild(widget, 0x9D8A77U);
        UISetText(lbl_805FB0FC, NULL, 1);
        UISetText(other, NULL, 1);
    }
    UIText_SetString_TextID(0xF8F01FECU, textId);
}

// 0x80051924
BOOL IsEventPopupVisible(void) {
    return lbl_805F8738 >= lbl_805FD2B8;
}
}
