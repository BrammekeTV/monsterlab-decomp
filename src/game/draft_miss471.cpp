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
void* fn_8010B184(void* p, s32 del);                                          // 0x8010B184

void  ExperimentBase_Delete(u8* p, s32 a);
u8*   SpiritDrumsMidi_Delete(s32 a, s32 b);
void  fn_800C6EFC(u8* p);
void  Stitching_Objects_UpdateBugs(u8* p, f32 v);
void  fn_800C831C(u8* p);
void  Stitching_Aim_Update(u8* p, f32 v);
void  Stitching_Aim_SetAngle(u8* p, f32 v);
void  fn_800CDCC4(u8* p, u8* a, u8* b);

void  CollisionShape_BuildWorldTransform(u8* a, u8* b, u8* out, f32 x, f32 y);
u8*   fn_801B3308(void);
void  fn_801B3378(u8* p, u8* key);

void* fn_801EF6E8(u8* obj, s32 a, s32 v);
u8*   fn_801FAB3C(u8* p, s32 del);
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
void fn_8002A814(u8* p) {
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
        __destroy_arr(p + 0x20C, (void (*)(void*, s32))fn_8010B184, 0xC, 4);
        fn_801FAB3C(p + 0x14C, -1);
        fn_801FAB3C(p + 0x8C, -1);
        ExperimentBase_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800C7620
// Runs fn_800C6EFC over each of the three entry arrays (0x14-byte entries at +0x14, +0x7E4, +0xFB4,
// counts at +0x1784, +0x1788, +0x178C), zeroing each count, then resets +0x2F04 and calls fn_800C831C.
void Stitching_Objects_Clear(u8* p) {
    s32 i;
    for (i = 0; i < *(s32*)(p + 0x1784); i++) {
        fn_800C6EFC(p + 0x14 + i * 0x14);
    }
    *(s32*)(p + 0x1784) = 0;
    for (i = 0; i < *(s32*)(p + 0x1788); i++) {
        fn_800C6EFC(p + 0x7E4 + i * 0x14);
    }
    *(s32*)(p + 0x1788) = 0;
    for (i = 0; i < *(s32*)(p + 0x178C); i++) {
        fn_800C6EFC(p + 0xFB4 + i * 0x14);
    }
    *(s32*)(p + 0x178C) = 0;
    *(s32*)(p + 0x2F04) = 0;
    fn_800C831C(p);
}

// 0x800C8EB4
// Clears the 50 words from +0x39C to +0x460.
void Stitching_Tile_Reset(u8* p) {
    for (s32 off = 0x39C; off <= 0x460; off += 4) {
        *(s32*)(p + off) = 0;
    }
}

// 0x800CFCFC
// Updates the sub-objects at +0xA4, +0xF4 and +0xA8 from the float arguments; reads two
// result words through the function table at +0x30F4 for the +0x3020 object.
void Stitching_UpdateObjects(u8* p, f32 a, f32 b) {
    s32 sp14;
    s32 sp8;

    Stitching_Aim_SetAngle(*(u8**)(p + 0xA4), b);
    (*(void (**)(u8*, f32))(*(u8**)(p + 0x30F4) + 0x14))(p + 0x3020, a);
    (*(void (**)(u8*))(*(u8**)(p + 0x30F4) + 0x20))(p + 0x3020);
    (*(void (**)(u8*, u8*))(*(u8**)(p + 0x30F4) + 0x24))((u8*)&sp14, p + 0x3020);
    (*(void (**)(u8*, u8*))(*(u8**)(p + 0x30F4) + 0x28))((u8*)&sp8, p + 0x3020);
    fn_800CDCC4(p + 0xA8, (u8*)&sp14, (u8*)&sp8);
    Stitching_Objects_UpdateBugs(p + 0xF4, a);
    Stitching_Aim_Update(*(u8**)(p + 0xA4), a);
}

// 0x801AFA0C
// Saves the current point at +0x14/+0x18/+0x1C into +0x20..+0x28, computes a new point from
// the record at +8 through CollisionShape_BuildWorldTransform, and updates +0x3C..+0x48. When del != 0 the new point is
// also written back to +0x20..+0x28.
void fn_801AFA0C(u8* p, s32 del) {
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
// Runs fn_801EF6E8 on lbl_80556AE0 under the lock at lbl_80556A98 and reports a debug message on
// failure. Returns the result of fn_801EF6E8.
void* fn_80207734(s32 /*user*/, s32 arg1, s32 arg2) {
    OSLockMutex(lbl_80556A98);
    void* r = fn_801EF6E8(lbl_80556AE0, arg2, arg1);
    OSUnlockMutex(lbl_80556A98);
    if (r == NULL) {
        OSReport(lbl_80387380);
    }
    return r;
}

}  // extern "C"
