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

void   fn_800AEE74(void* obj, u32 hash);                    // 0x800AEE74
BOOL   fn_80142358(void);                                   // 0x80142358

u8*    fn_8015EC9C(u8* tbl, f32 a, f32 b);                  // 0x8015EC9C

BOOL   ScreenSet_HasScreen(void* set, void* w);
s32    UIElement_SetHitTestFlag(void* el, u32 flag);

void   fn_801E4918(u8* obj, s32 a, f32 t);                  // 0x801E4918

s32    fn_801E6FAC(u8* ent, s32 flag, f32 t);               // 0x801E6FAC

BOOL   fn_801F56FC(s32 flags);                              // 0x801F56FC
void   SirFinishLoad(void* loader, void** handle);          // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138

extern u8  gIdPool[];                  // 0x8048A8F0

extern u8  lbl_8040D500[];             // 0x8040D500
extern u8  lbl_8048A8B4[];             // 0x8048A8B4
extern u8  gWorldState[];              // 0x803E6D00

extern s32 lbl_805FAE8C;               // 0x805FAE8C
extern s32 lbl_805FB418;               // 0x805FB418 (connection state flags)
extern s32 lbl_805FB438;               // 0x805FB438 (pending response id)
extern void* lbl_805FB964;             // 0x805FB964 (object with a virtual ready check at vtable +0x34)
extern s32 lbl_805FB970;               // 0x805FB970
extern s32 lbl_805FB974;               // 0x805FB974
extern s32 lbl_805FB978;               // 0x805FB978
extern u8* lbl_805FBBE0;               // 0x805FBBE0 (options record)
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
// them (fn_801E6FAC) until the handle's slot reports done.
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
        fn_801E4918(lbl_8048A8B4, 1, 0.0f);
        if (*(s32*)(loader + 0x10) >= 0 && *(s32*)(loader + 0x14) >= 0) {
            u8* ent = RingEntry(loader, *(s32*)(loader + 0x14));
            while (ent != NULL && *(s32*)(ent + 0x70) != 0) {
                RingPopBack(loader);
                ent = RingEntry(loader, *(s32*)(loader + 0x14));
            }
            if (ent != NULL && fn_801E6FAC(ent, 1, 0.01f) == 1) {
                *(s32*)(ent + 0x4) = 0;
                RingPopBack(gIdPool);
            }
        }
    }
}

// 0x8018A5F4
// Initialises the record: three 0x24-byte sub-records at +4/+0x28/+0x4C (ids -1, scales 0.075,
// 1.0, flag 0x20000) followed by the remaining state fields.
void fn_8018A5F4(void* arg) {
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

// 0x800AC5F8
// Turns the seed into a tentacle: sends the matching event for its state, resets the state fields,
// places it at (-0, -0, -1) and sets the object's flag bits and the +0x38..0x44 scale to 1.0.
void GrowJuiceSeed_ConvertToTentacle(void* a0_) {
    u8* a0 = (u8*)a0_;
    if (a0 == NULL) return;
    s32 state = *(s32*)(a0 + 0x268);
    if (state == 0) {
        fn_800AEE74(*(void**)(a0 + 0x2A0), 0x8EAA2203u);
    } else if (state == 1) {
        fn_800AEE74(*(void**)(a0 + 0x2A0), 0x77F143B4u);
    }
    *(s32*)(a0 + 0x264) = 0;
    u8* pos = *(u8**)(a0 + 0x4);
    *(s32*)(a0 + 0x268) = -1;
    *(f32*)(pos + 0x0) = -0.0f;
    *(f32*)(pos + 0x4) = -0.0f;
    *(f32*)(pos + 0x8) = -1.0f;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a0 + 0x4) + 0x20) |= 0x10000000;
    u8* scale = *(u8**)(a0 + 0x90);
    *(f32*)(scale + 0x38) = 1.0f;
    *(f32*)(scale + 0x3C) = 1.0f;
    *(f32*)(scale + 0x40) = 1.0f;
    *(f32*)(scale + 0x44) = 1.0f;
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
    bool a = fn_801F56FC(0x10) != 0 && fn_80142358() != 0;
    if (a) return true;
    bool b = (fn_801F56FC(4) != 0 || fn_801F56FC(8) != 0) && fn_80142358() != 0;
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
    if (fn_801F56FC(0x80) == 0 && lbl_805FAE8C == 0) {
        bool ready = MoviePlayerReady();
        if (ready && lbl_805FB978 != 0) return 0;
    }
    if (FriendsOnlineCheck()) return 0;
    if (fn_801F56FC(0x100) != 0 && !FriendsOnlineCheck()) return 0;
    if ((lbl_805FB418 & 2) != 0 && fn_80142358() != 0) return 0;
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
        if (lbl_805FB438 != 0) {
            GameFlowSignal(lbl_805FB438, 0, 0);
            lbl_805FB438 = 0;
        } else {
            GameFlowSignal(0x0CAA6159, 0, 0);
        }
    }
}

// 0x800FB258
// Changes the brightness option by a0 steps (0..10) and rewrites the two brightness curve
// points (+4, +8) of the table at lbl_8040D500 from the world-state limits.
void IncOptionsBrightness(s32 a0) {
    s32 v = (s32)*(u16*)(lbl_805FBBE0 + 0x91A) + a0;
    if (v < 0) {
        v = 0;
    } else if (v > 10) {
        v = 10;
    }
    s32 step = 10;
    if ((u32)v < 10u) step = v;
    u8* ws = *(u8**)gWorldState;
    f32 t = (f32)(u32)step / 10.0f;
    f32 g = *(f32*)(ws + 0x1A84);
    f32 hi = 1.0f;
    if (!(g < 1.0f)) {
        hi = 1.4f;
        if (!(g > 1.4f)) hi = g;
    }
    f32 o = *(f32*)(ws + 0x1A88);
    f32 oHi = -0.15f;
    if (!(o < -0.15f)) {
        oHi = 0.15f;
        if (!(o > 0.15f)) oHi = o;
    }
    if (t < 0.5f) {
        f32 k = t / 0.5f;
        f32 val = 1.4f + k * (hi - 1.4f);
        *(f32*)(fn_8015EC9C(lbl_8040D500, 1.4f, k) + 0x4) = val;
        f32 k2 = t / 0.5f;
        f32 val2 = -0.15f + k2 * (oHi - -0.15f);
        *(f32*)(fn_8015EC9C(lbl_8040D500, -0.15f, k2) + 0x8) = val2;
    } else {
        f32 k = (t - 0.5f) / 0.5f;
        f32 val = hi + k * (1.0f - hi);
        *(f32*)(fn_8015EC9C(lbl_8040D500, k, 0.5f) + 0x4) = val;
        f32 k2 = (t - 0.5f) / 0.5f;
        oHi = oHi + k2 * (0.15f - oHi);
        *(f32*)(fn_8015EC9C(lbl_8040D500, k2, 0.5f) + 0x8) = oHi;
    }
    *(u16*)(lbl_805FBBE0 + 0x91A) = (u16)v;
}

}  // extern "C"
