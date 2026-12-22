// Functions of src/game/draft_miss23.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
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
f64    Thunk___ieee754_acos_8033F1F4(f64 x);                                  // 0x8033F1F4 (arc-cosine-like, f64 in/out)
u32    RandomU32(void);                                     // 0x80143460
s32    Experiment_GetGrade(void* ray);                             // 0x80070458 (ignores its argument)
void*  ScreenSetFindWidget(void* set, u32 hash);            // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                       // 0x8018D1E4
void*  UIWidgetFindChild(void* widget, u32 hash);
void   UIWidgetPlayAnim(void* w, u32 anim);                 // 0x80199B38
void   GrowJuice_SendEventOnce(void* obj, u32 hash);                    // 0x800A7D88 (send event hash to obj)
void   GrowJuiceTentacle_Sprout(void* obj, u32 hash);                    // 0x800AEE74
BOOL   fn_80142358(void);                                   // 0x80142358
u32    Crc32CaseFolded(const char* s);                          // 0x80143A5C (name hash)
void   Entity_8014474C(u8* src, f32* out);                      // 0x8014474C (writes 4 floats to out)
u8*    fn_8015EC9C(u8* tbl, f32 a, f32 b);                  // 0x8015EC9C
f32    Battle_8018BE30(void* obj, f32 a);                       // 0x8018BE30
BOOL   ScreenSet_HasScreen(void* set, void* w);
s32    UIElement_SetHitTestFlag(void* el, u32 flag);
BOOL   Entity_Detach(void* unused, u8* obj);                  // 0x801B50B0
void   AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                  // 0x801E4918
u32 SirLoader_BeginLoad(u8* obj, const char* name, s32 user, s32 unused, s32 key, s32 val);  // 0x801E65B8
s32    SirLoader_PumpRead(u8* ent, s32 flag, f32 t);               // 0x801E6FAC
u32 SirLoader_AllocRequest(u8* loader, void* a, void* dst, u32 b, u32 c, s32 d, s32 e, s32 f, s32 flags);  // 0x801E6934
void   AttachedEffects_Start(u8* p, u32 a, u32 b);                    // 0x801EC8C4
BOOL   StatusFlags_Test(s32 flags);                              // 0x801F56FC
void   SirFinishLoad(void* loader, void** handle);          // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138

extern u8  gSirLoader[];                  // 0x8048A8F0
extern u8  gScriptCtx[];             // 0x803C4298
extern u8  gLightFogSettings[];             // 0x8040D500
extern u8  gAsyncFileQueue[];             // 0x8048A8B4
extern u8  gWorldState[];              // 0x803E6D00
extern u32 lbl_80346C80[];             // 0x80346C80 (weights indexed by Experiment_GetGrade result)
extern u32 lbl_80346C90[];             // 0x80346C90
extern u32 lbl_80346CA0[];             // 0x80346CA0
extern s32 gQuitToMainMenuRequested;               // 0x805FAE8C
extern s32 gConnectionFlags;               // 0x805FB418 (connection state flags)
extern s32 gPendingResponseId;               // 0x805FB438 (pending response id)
extern void* gNetDriver;             // 0x805FB964 (object with a virtual ready check at vtable +0x34)
extern s32 gNetActive;               // 0x805FB970
extern s32 gNetEnabled;               // 0x805FB974
extern s32 lbl_805FB978;               // 0x805FB978
extern u8* gSaveSystem;               // 0x805FBBE0 (options record)
}
extern "C++" void* gScreenSets;        // 0x805FB654
extern "C++" s32   gZoneResourceSize;  // 0x805FB94C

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








}  // extern "C"

// Angle measure between the tentacle's (negated) position vector and the (negated) vector at
// gScriptCtx->+4->+4, scaled so 90 degrees = 1 (0 when either vector is degenerate).
static f32 TentacleAimAngle(u8* a0) {
    u8* p = *(u8**)(a0 + 0x4);
    u8* q = *(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4);
    f32 ax = -*(f32*)(p + 0x0);
    f32 ay = -*(f32*)(p + 0x4);
    f32 az = -*(f32*)(p + 0x8);
    f32 bx = -*(f32*)(q + 0x0);
    f32 by = -*(f32*)(q + 0x4);
    f32 bz = -*(f32*)(q + 0x8);
    f32 lenA2 = az * az + (ax * ax + ay * ay);
    f32 dot = az * bz + (ax * bx + ay * by);
    f32 lenA = 0.0f;
    if (!(lenA2 <= 0.0f)) lenA = sqrtf(lenA2);  // original: frsqrte with two Newton steps
    f32 lenB2 = bz * bz + (bx * bx + by * by);
    f32 lenB = 0.0f;
    if (!(lenB2 <= 0.0f)) lenB = sqrtf(lenB2);
    f32 ang = 0.0f;
    f32 prod = lenA * lenB;
    if (!(prod <= 0.0f)) {
        f32 c = dot / prod;
        f32 r = -1.0f;
        if (!(c < -1.0f)) {
            r = 1.0f;
            if (!(c > 1.0f)) r = c;
        }
        f32 c2 = r;
        f32 r2 = -1.0f;
        if (!(c2 < -1.0f)) {
            r2 = 1.0f;
            if (!(c2 > 1.0f)) r2 = c2;
        }
        ang = 0.63661975f * (f32)Thunk___ieee754_acos_8033F1F4(r2);
    }
    return ang;
}

extern "C" {


// 0x800AE3B8
// Like CheckHitPlayer, but when aimed it additionally rolls a weighted random choice
// (tables indexed by Experiment_GetGrade) to decide whether the tentacle reacts.
s32 GrowJuiceTentacle_ShouldReactToPlayer(void* a0) {
    if (a0 == NULL) return 0;
    if (TentacleAimAngle((u8*)a0) < 0.011111111f * 22.5f) {
        u32 w1 = lbl_80346C90[Experiment_GetGrade(NULL)];
        u32 w2 = lbl_80346CA0[Experiment_GetGrade(NULL)];
        u32 sum = w1 + w2;
        u32 total = lbl_80346C80[Experiment_GetGrade(NULL)] + sum;
        if (total != 0 && (RandomU32() % total) < sum) return 1;
    }
    return 0;
}


}  // extern "C"

// True when the session is ready: movie player flags set and its virtual ready check (+0x34) passes.
static inline bool Net_IsDriverReady() {
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
        (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0)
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




}  // extern "C"
