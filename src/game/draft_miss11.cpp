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

extern void*        gEventMgr;                   // 0x805FB6C8

extern u8*          gEventTargetList;                // 0x805FB2E8 (list of 0x40 event targets, count at +0x104)
extern "C" u8           sCombatHudActionReady[];              // 0x805FB09C (per-action "selectable" flags)

extern u8           lbl_8040D4C0[];              // 0x8040D4C0 (OSSemaphore)
extern u8           lbl_8040D4D8[];              // 0x8040D4D8 (OSSemaphore)

extern "C" {
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

s32    fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)

}

extern "C" {

// 0x800477D0
// Script callback ActionSelectable: per-action flag byte table lookup.
u32 /*0x06*/ ActionSelectable(s32 a0) {
    return sCombatHudActionReady[a0];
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
