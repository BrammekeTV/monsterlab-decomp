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
extern void* gActiveConversation;                 // 0x805FB0DC (active conversation object)
}

extern f32 lbl_805F8738;

extern f32 lbl_805FD2B8;

typedef void (*VFnI)(void*, s32);

extern "C" {
void* ScreenSetFindWidget(void* set, u32 hash);                   // 0x80198E34

s32   WorldGetPhase(void* world);                                 // 0x800D83A8

void  fn_80016FD0(Character* c, int animate);                     // 0x80016FD0
}

extern u8   gGame[];                       // 0x803B53A0

extern "C++" void* gScreenSets;            // 0x805FB654

typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30

extern "C" {
void   ExplorationPromptClear(BOOL animate);                              // 0x80016EA0

void   EventTargetList_FireNext(void);                                                 // 0x80126808
}

extern s32 gConversationNameId;

extern u8  gConversationStarted;

extern u8  lbl_805FB0E1;

extern u8  lbl_805FB0E3[];

// 0x800508D0
extern "C" s32 fn_800508D0(void) {
    return gConversationNameId;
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
        EventTargetList_FireNext();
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
    void* obj = gActiveConversation;
    if (obj == NULL) return;
    (*(void (**)(void*, u32))(*(u8**)obj + 0xA0))(obj, a0);
}
}

// 0x800517C0
extern "C" s32 fn_800517C0(void) {
    if (gConversationStarted != 0) return 1;
    if (lbl_805FB0E1 != 0) return 1;
    if (lbl_805FB0E3[0] == 0) return 0;
    return 1;
}

extern "C" {
// 0x80051924
BOOL IsEventPopupVisible(void) {
    return lbl_805F8738 >= lbl_805FD2B8;
}
}

extern "C" void UIText_SetString_TextID(u32, u32);

extern u8 lbl_805FB0D4[];

// Conversation.
// 0x800508D8
extern "C" void SetPlayerLineID(s32 a3) {
    *(s32*)lbl_805FB0D4 = a3;
    UIText_SetString_TextID(0xF8F01FECu, a3);
}

// 0x80050F08
extern "C" void ConversationSetEntity(void* a3) {
    if (gActiveConversation == a3) return;
    gActiveConversation = a3;
}
