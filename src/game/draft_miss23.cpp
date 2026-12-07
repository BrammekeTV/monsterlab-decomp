// Misc functions: Sir loader (SirLoad / SirFinishLoad), GrowJuice (seed / launcher / tentacle /
// heart), HeadToFriendslist, HideAlertBox, IncOptionsBrightness, small field initialisers.
#include <stdio.h>
#include <math.h>
#include <string.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void*  ScreenSetFindWidget(void* set, u32 hash);            // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                       // 0x8018D1E4
void*  UIWidgetFindChild(void* widget, u32 hash);
void   UIWidgetPlayAnim(void* w, u32 anim);                 // 0x80199B38

BOOL   fn_80142358(void);                                   // 0x80142358

BOOL   ScreenSet_HasScreen(void* set, void* w);
s32    UIElement_SetHitTestFlag(void* el, u32 flag);

void   AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                  // 0x801E4918

s32    SirLoader_PumpRead(u8* ent, s32 flag, f32 t);               // 0x801E6FAC

BOOL   StatusFlags_Test(s32 flags);                              // 0x801F56FC
void   SirFinishLoad(void* loader, void** handle);          // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138

extern u8  gSirLoader[];                  // 0x8048A8F0

extern u8  gAsyncFileQueue[];             // 0x8048A8B4

extern s32 lbl_805FAE8C;               // 0x805FAE8C
extern s32 gConnectionFlags;               // 0x805FB418 (connection state flags)
extern s32 gPendingResponseId;               // 0x805FB438 (pending response id)
extern void* lbl_805FB964;             // 0x805FB964 (object with a virtual ready check at vtable +0x34)
extern s32 lbl_805FB970;               // 0x805FB970
extern s32 lbl_805FB974;               // 0x805FB974
extern s32 lbl_805FB978;               // 0x805FB978

}
extern "C++" void* gScreenSets;        // 0x805FB654

// Ring buffer over capacity cap (head = first index, i = candidate index): true when i is a valid
// slot of the ring.
static inline bool RingIdxValid(s32 head, s32 i, s32 cap) {
    if (i < 0 || i >= cap) return false;
    s32 lo = i, hi = i;
    if (i < head) {
        lo = i + cap;
        hi = i + cap;
    }
    return head <= lo && lo <= hi;
}

// Entry of a 0x88-byte slot array at +0x1C of the loader for ring index i, or NULL.
static inline u8* RingEntry(u8* loader, s32 i) {
    if (RingIdxValid(*(s32*)(loader + 0x10), i, *(s32*)(loader + 0x18)))
        return *(u8**)(loader + 0x1C) + i * 0x88;
    return NULL;
}

// Drops the newest ring index (tail at +0x14, head at +0x10, capacity at +0x18).
static inline void RingPopBack(u8* r) {
    s32 tail = *(s32*)(r + 0x14);
    if (tail == *(s32*)(r + 0x10)) {
        *(s32*)(r + 0x14) = -1;
        *(s32*)(r + 0x10) = -1;
    } else {
        s32 v = tail - 1;
        if (v < 0) v = *(s32*)(r + 0x18) - 1;
        *(s32*)(r + 0x14) = v;
    }
}

extern "C" {

// 0x801E6C44
// Finishes the loads queued for the handle: pops entries off the loader's request ring and runs
// them (SirLoader_PumpRead) until the handle's slot reports done.
void SirFinishLoad(void* loader_, void** handle) {
    u8* loader = (u8*)loader_;
    u32 h = *(u32*)handle;
    u8* slot;
    if (h == 0xFFFFFFFFu) {
        slot = NULL;
    } else {
        slot = *(u8**)(loader + 0x4) + (h & 0x7F) * 0x88;
        if ((h >> 7) != *(u32*)(slot + 0x74)) slot = NULL;
    }
    while (slot != NULL && *(s32*)(slot + 0x4) != 0) {
        AsyncFile_PumpQueue(gAsyncFileQueue, 1, 0.0f);
        if (*(s32*)(loader + 0x10) >= 0 && *(s32*)(loader + 0x14) >= 0) {
            u8* ent = RingEntry(loader, *(s32*)(loader + 0x14));
            while (ent != NULL && *(s32*)(ent + 0x70) != 0) {
                RingPopBack(loader);
                ent = RingEntry(loader, *(s32*)(loader + 0x14));
            }
            if (ent != NULL && SirLoader_PumpRead(ent, 1, 0.01f) == 1) {
                *(s32*)(ent + 0x4) = 0;
                RingPopBack(gSirLoader);
            }
        }
    }
}

// 0x8018A5F4
// Initialises the record: three 0x24-byte sub-records at +4/+0x28/+0x4C (ids -1, scales 0.075,
// 1.0, flag 0x20000) followed by the remaining state fields.
void AnimActor_InitSlots(void* arg) {
    u8* p = (u8*)arg;
    *(s32*)(p + 0x4) = -1;
    *(s32*)(p + 0x8) = 0;
    *(f32*)(p + 0xC) = 0.0f;
    *(f32*)(p + 0x10) = 0.075f;
    *(f32*)(p + 0x14) = 0.075f;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1C) = 0;
    *(f32*)(p + 0x20) = 1.0f;
    *(s32*)(p + 0x24) = -1;
    *(s32*)(p + 0x24) = -1;
    *(u32*)(p + 0x18) |= 0x20000;
    *(s32*)(p + 0x28) = -1;
    *(s32*)(p + 0x2C) = 0;
    *(f32*)(p + 0x30) = 0.0f;
    *(f32*)(p + 0x34) = 0.075f;
    *(f32*)(p + 0x38) = 0.075f;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x40) = 0;
    *(f32*)(p + 0x44) = 1.0f;
    *(s32*)(p + 0x48) = -1;
    *(s32*)(p + 0x48) = -1;
    *(u32*)(p + 0x3C) |= 0x20000;
    *(s32*)(p + 0x4C) = -1;
    *(s32*)(p + 0x50) = 0;
    *(f32*)(p + 0x54) = 0.0f;
    *(f32*)(p + 0x58) = 0.075f;
    *(f32*)(p + 0x5C) = 0.075f;
    *(s32*)(p + 0x60) = 0;
    *(s32*)(p + 0x64) = 0;
    *(f32*)(p + 0x68) = 1.0f;
    *(s32*)(p + 0x6C) = -1;
    *(s32*)(p + 0x6C) = -1;
    *(u32*)(p + 0x60) |= 0x20000;
    *(s32*)(p + 0xEC) = 0;
    *(s32*)(p + 0x70) = 0;
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x74) = 0;
    *(s32*)(p + 0x78) = 0;
    *(s32*)(p + 0x7C) = 0;
    *(f32*)(p + 0x9C) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0x98) = 0.0f;
    *(s32*)(p + 0xF0) = 0;
    *(s32*)(p + 0xA0) = 0;
    *(s32*)(p + 0xA4) = 0;
    *(f32*)(p + 0xB0) = 1.0f;
    *(f32*)(p + 0xB4) = 1.0f;
    *(f32*)(p + 0xB8) = 0.0f;
    *(f32*)(p + 0xC0) = 0.0f;
    *(f32*)(p + 0xC4) = 0.0f;
    *(f32*)(p + 0xC8) = 0.0f;
    *(f32*)(p + 0xCC) = 0.0f;
    *(f32*)(p + 0xD0) = 0.0f;
    *(f32*)(p + 0xD4) = 0.0f;
    *(s32*)(p + 0xD8) = 0;
    *(f32*)(p + 0xDC) = 0.0f;
    *(f32*)(p + 0xE0) = 0.0f;
    *(f32*)(p + 0xE4) = 0.0f;
    *(f32*)(p + 0xE8) = 1.0f;
    *(f32*)(p + 0xA8) = 0.075f;
    *(f32*)(p + 0xAC) = 0.075f;
    *(u8*)(p + 0x8C) = 0;
    *(s32*)(p + 0xBC) = 0;
}

}  // extern "C"

extern "C" {

}  // extern "C"

// True when the session is ready: movie player flags set and its virtual ready check (+0x34) passes.
static inline bool MoviePlayerReady() {
    if (lbl_805FB970 != 0 && lbl_805FB974 != 0 && lbl_805FB964 != NULL &&
        (*(s32 (**)(void*))(*(u8**)lbl_805FB964 + 0x34))(lbl_805FB964) != 0)
        return true;
    return false;
}

// Connection-state check: (flag 0x10 and fn_80142358) or ((flag 4 or flag 8) and fn_80142358).
static bool FriendsOnlineCheck() {
    bool a = StatusFlags_Test(0x10) != 0 && fn_80142358() != 0;
    if (a) return true;
    bool b = (StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0;
    return b;
}

// Hides one child widget of w if it exists.
static inline void HideChildWidget(void* w, u32 hash) {
    void* c = UIWidgetFindChild(w, hash);
    if (c != NULL) UIElement_SetHitTestFlag(c, 0);
}

extern "C" {

// 0x801404F4
// Script check: returns 0 (do not head to the friends list) while the movie player is running,
// while online play is active, or while a connection state forbids it; otherwise 1.
ScriptValue HeadToFriendslist(void) {
    if (StatusFlags_Test(0x80) == 0 && lbl_805FAE8C == 0) {
        bool ready = MoviePlayerReady();
        if (ready && lbl_805FB978 != 0) return 0;
    }
    if (FriendsOnlineCheck()) return 0;
    if (StatusFlags_Test(0x100) != 0 && !FriendsOnlineCheck()) return 0;
    if ((gConnectionFlags & 2) != 0 && fn_80142358() != 0) return 0;
    return 1;
}

// 0x80141EEC
// Hides the alert box widget's buttons and plays its close animation; if the box is not shown,
// signals the pending response (or the default one) to the game flow.
void HideAlertBox(void) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* box = ScreenSetFindWidget(set, 0x28DCC9E9u);
    if (box == NULL) return;
    if (ScreenSet_HasScreen(set, box) != 0) {
        if (UIWidgetFindChild(box, 0x38569AA8u) == NULL) return;
        HideChildWidget(box, 0x123437AAu);
        HideChildWidget(box, 0x2C9F854Eu);
        HideChildWidget(box, 0xA992CF63u);
        HideChildWidget(box, 0x0980A68Du);
        UIWidgetPlayAnim(box, 0x7C61C5F9u);
    } else {
        if (gPendingResponseId != 0) {
            GameFlowSignal(gPendingResponseId, 0, 0);
            gPendingResponseId = 0;
        } else {
            GameFlowSignal(0x0CAA6159, 0, 0);
        }
    }
}

}  // extern "C"
