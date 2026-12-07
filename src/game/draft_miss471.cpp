// Small functions from the miss471 draft batch (0x8002xxxx to 0x80207xxx).
#include "types.h"

extern "C" {

void  OSReport(const char* fmt, ...);
u32   OSGetBusClock(void);                                                     // reads 0x800000F8
void  OSSetAlarm(void* alarm, s64 tick, void (*handler)(void));
void  RumbleAlarmHandler(u8* alarm, void* context);                                                       // alarm handler (0x801B2E10)
u64   fn_8032FB38(u32 clk, f32 secs);                                          // 0x8032FB38

void  WPADControlMotor(s32 chan, u32 command);                                 // 0x80272E3C
void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count); // 0x8032F2E0
void  operator_delete(void* p);                                                // 0x801D426C
void* SegmentPath_Delete(void* p, s32 del);                                          // 0x8010B184

void  ExperimentBase_Delete(u8* p, s32 a);
u8*   SpiritDrumsMidi_Delete(s32 a, s32 b);

void  CollisionShape_BuildWorldTransform(u8* a, u8* b, u8* out, f32 x, f32 y);
u8*   fn_801B3308(void);
void  fn_801B3378(u8* p, u8* key);

void* Heap_AllocAligned(u8* obj, s32 a, s32 v);
u8*   DrumMotionRecognizer_Delete(u8* p, s32 del);
void  fn_80234418(void* p);
void  OSLockMutex(u8* p);
void  OSUnlockMutex(u8* p);

extern u8 lbl_8035A950[];
extern const char lbl_80387380[];

extern u8 lbl_80556A98[];
extern u8 lbl_80556AE0[];
extern u8 lbl_805FAFC8[];   // s32 word

extern u8 lbl_805FB138[];   // pointer slot

extern f32 lbl_805FFAC0;    // float constant, the 1/3 factor of the average at +0x3C
extern f32 lbl_805FFAF4;    // float constant compared against the alarm period
}

extern "C" {

// 0x8002A814
// Advances the cycle counter at +0x10C and wraps it, then refreshes the current slot at +0x110.
void BugCatchCurvedTarget_AdvanceCycle(u8* p) {
    u8* t = *(u8**)(p + *(s32*)(p + 0x110) * 4 + 0x104);
    (*(void (**)(u8*, s32))(*(u8**)(t + 0x138) + 0x30))(t, 2);

    s32 cnt = *(s32*)(p + 0x10C);
    *(s32*)(p + 0x10C) = cnt + 1;
    s32 n = (*(s32 (**)(u8*, s32))(*(u8**)p + 0x14))(p, cnt);
    if (*(s32*)(p + 0x10C) >= *(s32*)lbl_805FAFC8 * n) {
        *(s32*)(p + 0x10C) = 0;
    }

    s32 idx = *(s32*)(p + 0x10C) / *(s32*)lbl_805FAFC8;
    *(s32*)(p + 0x110) = idx;
    u8* u = *(u8**)(p + idx * 4 + 0x104);
    (*(void (**)(u8*, s32))(*(u8**)(u + 0x138) + 0x2C))(u, 2);
}

// 0x80075894
// Deleting destructor: releases the handle at +0x6CC, tears down the lists and the array at
// +0x20C, and frees the object when del > 0. Returns p.
u8* SpiritDrums_Delete(u8* p, s32 del) {
    if (p != NULL) {
        s32 h = *(s32*)(p + 0x6CC);
        *(u8**)(p + 0x4) = lbl_8035A950;
        if (h != 0) {
            SpiritDrumsMidi_Delete(h, 1);
        }
        fn_801B3378(fn_801B3308(), p + 0x8C);
        fn_801B3378(fn_801B3308(), p + 0x14C);
        *(u8**)lbl_805FB138 = NULL;
        __destroy_arr(p + 0x20C, (void (*)(void*, s32))SegmentPath_Delete, 0xC, 4);
        DrumMotionRecognizer_Delete(p + 0x14C, -1);
        DrumMotionRecognizer_Delete(p + 0x8C, -1);
        ExperimentBase_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801AFA0C
// Saves the current point at +0x14/+0x18/+0x1C into +0x20..+0x28, computes a new point from
// the record at +8 through CollisionShape_BuildWorldTransform, and updates +0x3C..+0x48. When del != 0 the new point is
// also written back to +0x20..+0x28.
void CollisionPrimitive_Hemisphere_UpdateTransform(u8* p, s32 del) {
    u8 out[0x30];  // CollisionShape_BuildWorldTransform writes its point at out+0x24..+0x2C

    *(f32*)(p + 0x20) = *(f32*)(p + 0x14);
    *(f32*)(p + 0x24) = *(f32*)(p + 0x18);
    *(f32*)(p + 0x28) = *(f32*)(p + 0x1C);
    CollisionShape_BuildWorldTransform(p, *(u8**)(p + 0x8) + 0xC, out, *(f32*)(p + 0x18), *(f32*)(p + 0x14));

    u8* q = *(u8**)(p + 0x8);
    u8* t = *(u8**)(p + 0x10);
    *(f32*)(p + 0x14) = *(f32*)(out + 0x24);
    *(f32*)(p + 0x18) = *(f32*)(out + 0x28);
    *(f32*)(p + 0x1C) = *(f32*)(out + 0x2C);
    *(f32*)(p + 0x40) = *(f32*)(q + 0x40);
    *(f32*)(p + 0x44) = *(f32*)(q + 0x44);
    *(f32*)(p + 0x48) = *(f32*)(q + 0x48);
    *(f32*)(p + 0x3C) = *(f32*)(q + 0x24) * (lbl_805FFAC0 * (*(f32*)(t + 0x10) + (*(f32*)(t + 0x8) + *(f32*)(t + 0xC))));
    if (del != 0) {
        *(f32*)(p + 0x20) = *(f32*)(out + 0x24);
        *(f32*)(p + 0x24) = *(f32*)(out + 0x28);
        *(f32*)(p + 0x28) = *(f32*)(out + 0x2C);
    }
}

// 0x801B2FF0
// Sets the rumble/motor level at +0xC to a. When it changes on an active device (+0x10), starts
// the motor with a timed alarm at +0x18 (level 0) or stops it (level 1).
void RumbleChannel_SetLevel(u8* p, f32 a) {
    f32 cur = *(f32*)(p + 0xC);
    if (cur != a) {
        if (*(u8*)(p + 0x10) != 0) {
            if (cur == lbl_805FFAF4) {
                WPADControlMotor(*(s32*)(p + 0x4), 0);
                u32 clk = OSGetBusClock();
                u64 tick = fn_8032FB38(clk, a * (f32)(clk >> 2));
                OSSetAlarm(p + 0x18, tick, (void (*)(void))RumbleAlarmHandler);
            } else if (a == lbl_805FFAF4) {
                fn_80234418(p + 0x18);
                WPADControlMotor(*(s32*)(p + 0x4), 1);
            }
        }
        *(f32*)(p + 0xC) = a;
    }
}

// 0x80207734
// Runs Heap_AllocAligned on lbl_80556AE0 under the lock at lbl_80556A98 and reports a debug message on
// failure. Returns the result of Heap_AllocAligned.
void* WiiDriverHeap_Alloc(s32 /*user*/, s32 arg1, s32 arg2) {
    OSLockMutex(lbl_80556A98);
    void* r = Heap_AllocAligned(lbl_80556AE0, arg2, arg1);
    OSUnlockMutex(lbl_80556A98);
    if (r == NULL) {
        OSReport(lbl_80387380);
    }
    return r;
}

}  // extern "C"
