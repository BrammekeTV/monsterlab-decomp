// Small functions from draft miss493 (0x8004xxxx-0x8020xxxx). Hand-written from the asm, unverified against a build.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" f32 GetOne(void);  // 0x80014208 (session.cpp defines it with C++ linkage)

extern "C" {

void  MemFreeSmall(void* p);                                            // 0x801D4340
void  OSSetAlarm(void* alarm, u64 tick, void (*handler)(void));         // SDK alarm setter

void  WPADControlMotor(s32 chan, u32 command);                          // 0x80272E3C
void  CharacterBase_TakeDamage(s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);        // 0x80058CEC
void  fn_800C2174(u8* a3, s32 a4, s32 a5);                              // 0x800C2174

void  RumbleAlarmHandler(u8* alarm, void* context);                                                // 0x801B2E10 (alarm handler)

void  fn_8020A958(u8* p);                                               // 0x8020A958

void  fn_80052638(void);                                              // 0x80052638

void  __construct_array(u8* obj, void (*cb)(void), s32 a, s32 b, s32 c);     // 0x8032F1E8
u64   fn_8032FB38(u32 clk, f32 secs);                                   // 0x8032FB38
void  operator_delete(void* p);                                         // 0x801D426C

extern u8   gFlag805FB948;              // 0x805FB948
extern u32  gWorldLockFlag;               // 0x805FB9A4

extern u8   lbl_8035CF68[];             // 0x8035CF68 (vtable)
extern u32  lbl_8035F640[];             // 0x8035F640 (tag table)
extern u8   lbl_803C6ED8[];             // 0x803C6ED8
extern u8   lbl_803C6F00[];             // 0x803C6F00 (three floats)
extern u32  lbl_805F8C70;               // 0x805F8C70 (tag)
extern u32  lbl_805F8C78[];             // 0x805F8C78 (tag table)
extern u32  lbl_805F8C80[];             // 0x805F8C80 (tag table)
extern u8   lbl_805F8C88[];             // 0x805F8C88

extern u8   gMusicNameBuffer[];             // 0x80559CF8 (pool block)

extern f32  lbl_805FFAF4;               // 0x805FFAF4

extern f32  lbl_805FE540;               // 0x805FE540
extern f32  lbl_805FE550;               // 0x805FE550
}

// Virtual slot calls below use the repo form (*(void (**)(u8*))(*(u8**)obj + OFF))(obj).
extern "C" {

// 0x8005F460
// Scales farg0 by GetOne() unless the global flag is set and gWorldLockFlag is nonzero, then calls CharacterBase_TakeDamage.
// The asm passes (arg1, arg0) to GetOne; session.cpp defines GetOne(void), so the args are not passed.
void AiCharacter_TakeDamage(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 scale = farg0;
    if (gFlag805FB948 == 0 || gWorldLockFlag == 0) {
        scale *= GetOne();
    }
    CharacterBase_TakeDamage(arg0, arg1, arg2, arg3, arg4, scale);
}

// 0x8009F5B0
// Deleting destructor: resets the vtable at +0 to lbl_8035CF68, frees the buffers at +0x4 and +0x8,
// clears +0xC, and frees the object when del > 0. Returns the object.
void* RingBuffer_Vector3_Delete(u8* arg0, s32 del) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x0) = lbl_8035CF68;
        u8* buf = *(u8**)(arg0 + 0x4);
        if (buf != NULL) {
            MemFreeSmall(buf - 0x10);
            *(void**)(arg0 + 0x4) = NULL;
        }
        u8* extra = *(u8**)(arg0 + 0x8);
        if (extra != NULL) {
            MemFreeSmall(extra);
            *(void**)(arg0 + 0x8) = NULL;
        }
        *(s32*)(arg0 + 0xC) = 0;
        if (del > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800CE3E4
// Sets the three floats at lbl_803C6F00 and registers five tag tables with fn_800C2174.
// fn_800C2174 takes its pointer arguments as s32 (see its definition in auto_03_800C13D8_text.cpp).
void fn_800CE3E4(void) {
    *(f32*)(lbl_803C6F00 + 0x0) = lbl_805FE540;
    *(f32*)(lbl_803C6F00 + 0x4) = lbl_805FE550;
    *(f32*)(lbl_803C6F00 + 0x8) = lbl_805FE540;
    fn_800C2174(lbl_803C6ED8,        (s32)(uintptr_t)&lbl_805F8C70, 1);
    fn_800C2174(lbl_803C6ED8 + 0x8,  (s32)(uintptr_t)lbl_8035F640, 0xE);
    fn_800C2174(lbl_803C6ED8 + 0x10, (s32)(uintptr_t)lbl_805F8C78, 2);
    fn_800C2174(lbl_803C6ED8 + 0x18, (s32)(uintptr_t)lbl_805F8C80, 2);
    fn_800C2174(lbl_803C6ED8 + 0x20, (s32)(uintptr_t)lbl_805F8C88, 1);
}

// 0x801B2F10
// Rumble: when rumble is enabled, arms an alarm from the time at +0xC (seconds, scaled by the clock at 0x800000F8),
// sets the rumble-active byte at +0x48 and turns the motor on for the channel at +0x4.
void RumbleChannel_Start(u8* arg0) {
    if (GetOptionsRumble() != 0) {
        f32 secs = *(f32*)(arg0 + 0xC);
        if (secs > lbl_805FFAF4) {
            u32 clk = *(u32*)0x800000F8;
            u64 tick = fn_8032FB38(clk, secs * (f32)(clk >> 2));
            OSSetAlarm(arg0 + 0x18, tick, (void (*)(void))RumbleAlarmHandler);
        }
        *(u8*)(arg0 + 0x48) = 1;
        WPADControlMotor(*(s32*)(arg0 + 0x4), 1);
    }
}

// 0x8020BC50
// Sets up the four object pools inside gMusicNameBuffer (element size and count per pool).
void AudioPools_StaticInit(void) {
    __construct_array(gMusicNameBuffer + 0x80, (void (*)(void))fn_8020A958, 0, 0x28, 0x100);
    __construct_array(gMusicNameBuffer + 0x2C80, (void (*)(void))fn_80052638, 0, 0xC, 4);
    __construct_array(gMusicNameBuffer + 0x2CB0, (void (*)(void))fn_80052638, 0, 0xC, 4);
    __construct_array(gMusicNameBuffer + 0x2CE0, (void (*)(void))fn_80052638, 0, 0xC, 4);
}

}  // extern "C"
