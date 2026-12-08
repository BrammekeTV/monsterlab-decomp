// Missing functions batch 11: junction/score-trigger/move-task script callbacks, zone slot
// acquisition, alert popup, UI child lookup, render-queue wait, small helpers.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern u8           gWorldState[];               // 0x803E6D00 (first word: pointer to the world block)
extern u8           gSirLoader[];                   // 0x8048A8F0

extern void*        gEventMgr;                   // 0x805FB6C8
extern void*        gScreenSets;                 // 0x805FB654

extern void*        gVoiceSfxHandle;                // 0x805FBBAC (voice SFX handle)
extern u8*          gEventTargetList;                // 0x805FB2E8 (list of 0x40 event targets, count at +0x104)
extern "C" u8           sCombatHudActionReady[];              // 0x805FB09C (per-action "selectable" flags)
extern u8           gScoreTriggers[];              // 0x803C5DB0 (score trigger table, 0x8C bytes each, count at +0xAF0)
extern u8           lbl_8040D4C0[];              // 0x8040D4C0 (OSSemaphore)
extern u8           lbl_8040D4D8[];              // 0x8040D4D8 (OSSemaphore)
extern u8           gAsyncFileQueue[];              // 0x8048A8B4 (object checked by fn_801E5E24)
extern s32          gCurrentScreenHash;                // 0x805F90D8

extern const u32    gAlertWidgetHashes[];              // 0x80375D80 (6 widget hashes)

extern "C" {
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
u8*    GetGlobalSettings(void);                                  // 0x801D2BF8

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70
void*  ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
void   UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8
void*  UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC
void   UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38
void   ZoneLog(void* loader, const char* fmt, ...);              // 0x801D7340
void   World_InitZoneSlot(u8* world, s32 slot, s32 a);                  // 0x801384B0
s32    ZoneSlot_Acquire(u8* world, s32 slot);                         // 0x80138250
void   AlertScreen_UpdateButtons(void* widget, s32 a);                         // 0x8013F45C
BOOL   ScreenSet_HasScreen(void* set, void* w);                          // 0x80198C34
u8*    fn_8019BF64(u8* widget, u32 hash);                        // 0x8019BF64

void*  MemAllocCounted(s32 n);                                       // 0x801D40E0
void   AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                       // 0x801E4918
void   fn_801E5C3C(u8* obj, s32 a, f32 t);                       // 0x801E5C3C
BOOL   fn_801E5E24(u8* p);                                       // 0x801E5E24

s32    fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)

void*  AudioListeners_Reset(void* v);                                     // 0x80209814

}

typedef void (*UiVFn)(u8*, s32);

// Sum of the 13 consecutive global-settings counters starting at byte offset `first`
// (the original reads them one by one through GetGlobalSettings()).
static s32 SettingsSum13(u32 first) {
    s32 sum = 0;
    for (u32 i = 0; i < 13; i++) sum += *(s32*)(GetGlobalSettings() + first + i * 4);
    return sum;
}

extern "C" {

// 0x800477D0
// Script callback ActionSelectable: per-action flag byte table lookup.
u32 /*0x06*/ ActionSelectable(s32 a0) {
    return sCombatHudActionReady[a0];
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

// 0x80126808
// Fires event 0x7E57AD29 at the next pending target of the list at gEventTargetList (index at
// +0x104, 0x40 = done) and marks the list as finished.
void EventTargetList_FireNext(void) {
    u8* list = gEventTargetList;
    if (list != NULL) {
        s32 idx = *(s32*)(list + 0x104);
        if (idx < 0x40) {
            EventSend(gEventMgr, *(void**)(list + idx * 4), NULL, 0x7E57AD29u, 0, 0, 1, 1);
            *(s32*)(list + 0x104) = 0x40;
        }
    }
}

// 0x80131A20
// Picks a zone slot to load into: waits on the id pool lock, then scans the world slot table
// (0x30 bytes each, state at +4) preferring state 0, then 2, then 3, and starts it. Returns the
// slot index, or -1. `world` is gWorldState (callers leave it in r3).
s32 AcquireZoneSlot(u8* world) {
    s32 free0 = -1;
    s32 free2 = -1;
    s32 free3 = -1;
    BOOL first = TRUE;
    while (fn_801E5E24(gSirLoader)) {
        if (first) {
            ZoneLog(gSirLoader, "lock_available_zone_slot waiting...");
            first = FALSE;
        }
        fn_801E5C3C(gSirLoader, 1, 0.01f);
        AsyncFile_PumpQueue(gAsyncFileQueue, 1, 0.01f);
    }
    if (!first) ZoneLog(gSirLoader, "lock_available_zone_slot wait finished");

    for (s32 i = 0; i < SettingsSum13(0x34); i++) {
        switch (*(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 4)) {
        case 0:
            free0 = i;
            // fallthrough
        case 2:
            free2 = i;
            // fallthrough
        case 3:
            free3 = i;
            break;
        default:
            break;
        }
    }
    s32 slot = -1;
    if (free0 != -1) slot = free0;
    else if (free2 != -1) slot = free2;
    else if (free3 != -1) slot = free3;
    if (slot != -1) {
        World_InitZoneSlot(world, slot, 0);
        ZoneSlot_Acquire(world, slot);
    }
    return slot;
}

// 0x80141CA4
// Shows the alert popup: pops three overlay screens, pushes screen 0x28DCC9E9, sets its title and
// message texts, plays the alert sound, then shows or hides the "backing" child (depending on
// whether one of six watched screens is open) and animates the popup in.
void AlertShowScreen(const char* title, const char* text, s32 a2) {
    UIScreen_PopScreen(0x42AFE7BCu);   // "connecting"
    UIScreen_PopScreen(0x21D18DCBu);
    UIScreen_PopScreen(0x4E1A118Du);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* screen = (u8*)ScreenSetFindWidget(set, 0x28DCC9E9u);
    if (screen == NULL) return;
    UIScreen_Push(0x28DCC9E9u);
    void* titleEl = UIWidgetFindChild(screen, 0x4CE15F62u);   // "attention"
    void* textEl = UIWidgetFindChild(screen, 0x7E654778u);
    if (titleEl == NULL || textEl == NULL) return;
    UISetText(titleEl, title, 1);
    UISetText(textEl, text, 1);
    AlertScreen_UpdateButtons(screen, a2);
    SetHitBoxes(0);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xB74304F3u, 0, 0, 0, 0, 0);   // "ui_general_action_alert"
    u8* group = (u8*)UIWidgetFindChild(screen, 0x38569AA8u);
    if (group == NULL) return;
    u8* backing = fn_8019BF64(group, 0x20B39FB5u);   // "backing"
    if (backing != NULL) {
        BOOL watched = FALSE;
        void* cur = ScreenSetsCurrent(gScreenSets);
        if (cur != NULL) {
            for (u32 i = 0; i < 6; i++) {
                void* w = ScreenSetFindWidget(cur, gAlertWidgetHashes[i]);
                if (w != NULL && ScreenSet_HasScreen(cur, w)) {
                    watched = TRUE;
                    break;
                }
            }
        }
        if (watched || (u32)gCurrentScreenHash == 0xE38B521Fu) {
            (*(UiVFn*)(*(u8**)(backing + 0x138) + 0x2C))(backing, 2);   // show
        } else {
            (*(UiVFn*)(*(u8**)(backing + 0x138) + 0x30))(backing, 2);   // hide
        }
    }
    (*(UiVFn*)(*(u8**)(group + 0x138) + 0x2C))(group, 0x1A);
    UIWidgetPlayAnim(screen, 0x197F3A14u);
}

// 0x8015EA40
// Blocks until the render command queue semaphore is full again (0x40 free slots).
void fn_8015EA40(void* unused) {
    (void)unused;
    while (OSGetSemaphoreCount((OSSemaphore*)lbl_8040D4C0) < 0x40) OSWaitSemaphore((OSSemaphore*)lbl_8040D4D8);
}

// 0x8019BF64
// Search of the widget tree (first child +0x120, next sibling +0x124) for the widget whose id
// (+0) equals hash: checks the direct children first, then recurses into each child.
u8* fn_8019BF64(u8* widget, u32 hash) {
    u8* first = *(u8**)(widget + 0x120);
    if (first == NULL) return NULL;
    for (u8* c = first; c != NULL; c = *(u8**)(c + 0x124)) {
        if (hash == *(u32*)c) return c;
    }
    for (u8* c = first; c != NULL; c = *(u8**)(c + 0x124)) {
        u8* r = fn_8019BF64(c, hash);
        if (r != NULL) return r;
    }
    return NULL;
}

// 0x80221288
// Tail call to the MSL strncmp (fn_80338A2C).
s32 fn_80221288(const char* a, const char* b, u32 n) {
    return fn_80338A2C(a, b, n);
}

}  // extern "C"
