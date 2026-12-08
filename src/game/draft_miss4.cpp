// Miscellaneous functions from the fourth "missing" draft batch: conversation start, UI screen
// events, prop update, locator lookup, small pool allocator, audio voice release, fade timer.
#include <stdio.h>
#include <string.h>

#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"

typedef void (*VFnI)(void*, s32);

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void   ExplorationPromptClear(BOOL animate);                     // 0x80016EA0
void   HudShowConversation(void* hud, s32 conversation);         // 0x8001B0B8

void   ScreenSetsActivate(void* sets, u32 hash);                 // 0x8018D70C
void*  ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
void   UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8
void*  UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

s32    WorldGetPhase(void* world);                               // 0x800D83A8

void PathSetNodeLoopEffect(u8* arg0, s32 arg1);                              // 0x800D5C48
void   EventTargetList_FireNext(void);                                        // 0x80126808

void   fn_8018DEF4(void* sets);                                  // 0x8018DEF4

}

extern u8   gGame[];                     // 0x803B53A0
extern "C++" void* gScreenSets;          // 0x805FB654

extern const char gDebugMenuLabelFormat[];        // 0x805F9558 ("%s: %s")
extern u8 gConversationStarted;              // 0x805FB0E0 (byte flag: set when a conversation starts)
extern u8   lbl_805FB0E4;                // 0x805FB0E4
extern u32  gPendingConversationId;                // 0x805FB0EC (pending conversation id)
extern u8* gConversationTextWidget;              // 0x805FB0F8 (pointer slot: conversation text widget)

extern u32  lbl_805FB9DC;                // 0x805FB9DC (flag word)

extern u8*  gSaveSystem;                // 0x805FBBE0 (save block pointer)

extern "C" {

// 0x8005100C
// Starts a conversation: shows it on the HUD when the conversation widget exists and nothing
// blocks it, otherwise remembers the id for later; then resets the exploration prompt / HUD state.
void StartConversationID(u32 a0) {
    fn_8018DEF4(gScreenSets);
    ((u8*)&gConversationStarted)[0] = 1;
    u8* w = (u8*)ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu);
    s32 show = 0;
    if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL
        && *(s32*)(gSaveSystem + 0xA1C) == 0
        && lbl_805FB0E4 != 0
        && WorldGetPhase(gGame + 0xD5F0) != 4) {
        show = 1;
    }
    if (show != 0) {
        *(void**)((u8*)&gConversationTextWidget) = UIWidgetFindChild(w, 0xF8F01FECu);
        void* second = UIWidgetFindChild(w, 0x9D8A77u);
        UISetText(*(void**)((u8*)&gConversationTextWidget), NULL, 1);
        UISetText(second, NULL, 1);
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ScreenSetsActivate(gScreenSets, 0x7A1060A7u);
        }
        HudShowConversation(*(void**)(gGame + 0xD634), (s32)a0);
    } else {
        gPendingConversationId = a0;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        PathSetNodeLoopEffect(*(u8**)(*(u8**)(gGame + 0xD614) + 0xA00), 0);
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ExplorationPromptClear(1);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            EventTargetList_FireNext();
            u8* set = *(u8**)((u8*)gScreenSets + 0x88);
            if (set != NULL) {
                u8* el = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
                if (el != NULL) {
                    (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
                }
            }
        }
    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ExplorationPromptClear(1);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            EventTargetList_FireNext();
            u8* set = *(u8**)((u8*)gScreenSets + 0x88);
            if (set != NULL) {
                u8* el = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
                if (el != NULL) {
                    (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
                }
            }
        }
    }
    WasButtonPressed(1);
}

// 0x801DA758
// Entry pointer at index [+0x50] of the table pointer at +0x58, or NULL.
void* fn_801DA758(void* v) {
    u8* arg0 = (u8*)v;
    u8* table = *(u8**)(arg0 + 0x58);
    if (table == NULL) {
        return NULL;
    }
    void* e = *(void**)(table + *(s32*)(arg0 + 0x50) * 4);
    if (e == NULL) {
        return NULL;
    }
    return e;
}

// 0x801F5714
// Clears bits in the flag word.
void StatusFlags_Clear(u32 mask) {
    lbl_805FB9DC &= ~mask;
}

// 0x801B4308
// Formats "%s: %s" (buffer, text) into the buffer's tail at +0x60 (0x5F bytes) and terminates it.
void DebugMenu_FormatLabel(u8* arg0, const char* arg1) {
    *(u8*)(arg0 + 0xBF) = 0;
    snprintf((char*)(arg0 + 0x60), 0x5F, gDebugMenuLabelFormat, (char*)arg0, arg1);
}

}  // extern "C"
