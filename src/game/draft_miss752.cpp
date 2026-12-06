// Misc game functions in 0x8006xxxx-0x800Cxxxx (object cleanup, camera setup, rail/ledge helpers).
#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32   RaySceneTest(void* ray);                                                                // 0x80070458 (ignores its argument)
void  ScopedLockCtor(ScopedLock* l);                                                          // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                                               // 0x801F53B0

void  ReactorLeak_Init(u8* self);                                                                  // 0x800943CC
void  ReactorLeak_Clear(u8* p);                                                                     // 0x80094C0C
void  ArmWrestleArm_UpdateTilt(u8* p, f32 dt);                                                             // 0x800B6A88
void  ArmWrestleArm_UpdateLean(u8* p, f32 dt);                                                             // 0x800B6E48
s32   fn_800B964C(u8* obj);                                                                   // 0x800B964C
f32   fn_800B9914(u8* obj);                                                                   // 0x800B9914

extern f32 lbl_80346098[];      // 0x80346098 (f32 table indexed by RaySceneTest)
extern f32 lbl_80346208[];      // 0x80346208 (f32 table indexed by RaySceneTest)

}
extern "C++" void* gEventMgr;   // 0x805FB6C8

typedef void (*VirtVoidFn)(u8*, s32);

typedef s32  (*VirtPtrFn)(u8*, u8*);
typedef s32  (*VirtIntFn)(u8*, s32);

static const u32 kEvt6CCBDF09 = 0x6CCBDF09u;

extern "C" {

// 0x80094E08
// Teardown: for the objects at +0x90, +0x9C.. (count at +0x1B4) and +0x94, calls virtual slot 0x14 (arg 1) under
// a scoped lock and then sends event 0x6CCBDF09 to each; finally calls ReactorLeak_Clear and ReactorLeak_Init.
void ReactorLeak_ResetGame(u8* arg0) {
    ScopedLock lock;
    u8* obj = *(u8**)(arg0 + 0x90);
    if (obj != NULL) {
        ScopedLockCtor(&lock);
        (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x90), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
    }
    u8* slot = arg0;
    s32 i;
    for (i = 0; i < *(s32*)(arg0 + 0x1B4); i++) {
        obj = *(u8**)(slot + 0x9C);
        if (obj != NULL) {
            ScopedLockCtor(&lock);
            (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
            ScopedLockDtor(&lock, -1);
            EventSend(gEventMgr, *(u8**)(slot + 0x9C), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
        }
        slot += 4;
    }
    obj = *(u8**)(arg0 + 0x94);
    if (obj != NULL) {
        ScopedLockCtor(&lock);
        (*(VirtVoidFn*)(*(u8**)obj + 0x14))(obj, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, kEvt6CCBDF09, 0, 0, 1, 0);
    }
    ReactorLeak_Clear(arg0);
    ReactorLeak_Init(arg0);
}

// 0x800A9508
// Tail call: virtual slot 0x30 of the object at +0x138 of the sub-object at +0x6A4, called with (sub, 2).
s32 fn_800A9508(u8* arg0) {
    u8* sub = *(u8**)(arg0 + 0x6A4);
    return (*(VirtIntFn*)(*(u8**)(sub + 0x138) + 0x30))(sub, 2);
}

// 0x800B63F4
// Per-frame update of the two timers at +0x2D4/+0x2D8: when flag +0x2CC or +0x2D0 is set, enters state 3 (timers
// reset), and leaves it (state 0, flags cleared) once a timer exceeds its table limit. Then runs
// ArmWrestleArm_UpdateTilt and advances the clock at +0x304 by dt.
void ArmWrestleArm_UpdateState(u8* arg0, f32 farg0) {
    ArmWrestleArm_UpdateLean(arg0, farg0);
    if (*(f32*)(arg0 + 0x2CC) >= 1.0f || *(f32*)(arg0 + 0x2D0) >= 1.0f) {
        if (*(s32*)(arg0 + 0x2B4) != 3) {
            *(s32*)(arg0 + 0x2B4) = 3;
            *(f32*)(arg0 + 0x2D4) = 0.0f;
            *(f32*)(arg0 + 0x2D8) = 0.0f;
        } else {
            if ((*(f32*)(arg0 + 0x2CC) >= 1.0f && *(f32*)(arg0 + 0x2D4) > lbl_80346098[RaySceneTest(NULL /* stale r3 */)])
                || (*(f32*)(arg0 + 0x2D0) >= 1.0f && *(f32*)(arg0 + 0x2D8) > lbl_80346098[RaySceneTest(NULL /* stale r3 */)])) {
                *(s32*)(arg0 + 0x2B4) = 0;
                *(f32*)(arg0 + 0x2CC) = 0.0f;
                *(f32*)(arg0 + 0x2D0) = 0.0f;
            }
        }
    }
    ArmWrestleArm_UpdateTilt(arg0, farg0);
    *(f32*)(arg0 + 0x304) = *(f32*)(arg0 + 0x304) + farg0;
}

// 0x800B66F0
// Scans the 5 slots at +0x2DC for the entry of kind arg1; returns 0 if it is within tolerance of +0x2C4,
// else 1/2 (above/below) when the slot index equals the selected index (+0x2F8/+0x2FC/+0x300 for kind 0/1/2),
// default 1.
s32 fn_800B66F0(u8* arg0, s32 arg1) {
    s32 sel = -1;
    switch (arg1) {
    case 0: sel = *(s32*)(arg0 + 0x2F8); break;
    case 1: sel = *(s32*)(arg0 + 0x2FC); break;
    case 2: sel = *(s32*)(arg0 + 0x300); break;
    }
    s32 result = 1;
    u8* slot = arg0;
    s32 i;
    for (i = 0; i < 5; i++) {
        u8** ent = *(u8***)(slot + 0x2DC);
        if (ent != NULL && arg1 == fn_800B964C(*ent)) {
            f32 pos = fn_800B9914(**(u8***)(slot + 0x2DC));
            result = 0;
            f32 diff = pos - *(f32*)(arg0 + 0x2C4);
            f32 ad = (f32)fabs(diff);
            if (ad < 0.011111111f * lbl_80346208[RaySceneTest(NULL /* stale r3 */)]) {
                result = 0;
            } else if (sel == i) {
                if (diff > 0.0f) {
                    result = 1;
                } else {
                    result = 2;
                }
            }
        }
        slot += 4;
    }
    return result;
}

// 0x800C2628
// Tail call: virtual slot 0x20 of the vtable at a+0xC, called with (a, b's +0x9C node's +8 value or NULL).
s32 fn_800C2628(u8* a, u8* b) {
    u8* n = *(u8**)(b + 0x9C);
    u8* v;
    if (n != NULL) {
        v = *(u8**)(n + 0x8);
    } else {
        v = NULL;
    }
    return (*(VirtPtrFn*)(*(u8**)(a + 0xC) + 0x20))(a, v);
}

}  // extern "C"
