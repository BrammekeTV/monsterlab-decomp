#include <stdio.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*  ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34

void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void   UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38

void   UILogDebugf(const char* fmt, ...);                        // 0x8018D2B8 (debug log)

void   UIDebugLog(const char* fmt, ...);                        // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                               // 0x801EB708 (hash -> name for logs)
}

extern "C++" void* gScreenSets;          // 0x805FB654

extern const char gUIStrNoActiveScreenSet[];        // 0x803818A8 (UI script: no active screen set)

extern const char gUIStrWidgetNotFound[];        // 0x803818D0 (UI script: widget not found)

extern const char gUIStrNullScreenEntry[];        // 0x80381FC8 (UI script: null screen entry)

extern "C" {
void*   ScreenSetFindElement(void* set, u32 hash);              // 0x80198F18

void    UIPlayAnim(void* el, u32 anim);                         // 0x8019BE40
}

extern const char lbl_80381AA0[];                               // 0x80381AA0 (string)

extern "C" {
// 0x80195104
// Plays the animation on every screen of the current screen set (count at +0x60, screens from +0x40).
void UIEvent_SendToAllScreens(u32 a0) {
    if (gScreenSets == NULL) {
        return;
    }
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrNoActiveScreenSet);
        return;
    }
    s32 count = *(s32*)(set + 0x60);
    u8* p = set;
    for (s32 i = 0; i < count; i++) {
        void* w = *(void**)(p + 0x40);
        if (w == NULL) {
            UIDebugLog(gUIStrNullScreenEntry);
        } else {
            UIWidgetPlayAnim(w, a0);
        }
        p += 4;
    }
}

// 0x80195224
// Sends an event to the top screen of the current screen set and its children (the widget at count*4+0x3C).
void UIEvent_SendToTopScreenAndChildren(u32 a0) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return;
    }
    s32 count = *(s32*)(set + 0x60);
    if (count > 0) {
        void* top = *(void**)(set + 0x3C + count * 4);
        if (top == NULL) {
            UIDebugLog(gUIStrNullScreenEntry);
        } else {
            UIWidgetPlayAnim(top, a0);
        }
    }
}

// 0x801952AC
// Plays the animation on the named widget of the current screen set (logs when missing).
void UIEvent_SendToScreen(u32 a0, u32 a1) {
    void* w;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStrNoActiveScreenSet);
        w = NULL;
    } else {
        w = ScreenSetFindWidget(set, a1);
        if (w == NULL) {
            UIDebugLog(gUIStrWidgetNotFound, FormatHashString(a1));
            w = NULL;
        }
    }
    if (w != NULL) {
        UIWidgetPlayAnim(w, a0);
    }
}

// 0x80195348
// Plays the animation a0 on the element with hash a1 in the current screen set.
void UIEvent_SendToElement(u32 a0, u32 a1) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return;
    }
    u8* el = (u8*)ScreenSetFindElement(set, a1);
    if (el == NULL) {
        UILogDebugf(lbl_80381AA0, FormatHashString(a1));
        return;
    }
    UIPlayAnim(el, a0);
}
}
