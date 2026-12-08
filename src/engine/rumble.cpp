#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  OSCreateAlarm(u8* alarm);                       // 0x802340C4

void  fn_80234840(u8* alarm, u8* obj);                // 0x80234840

void  FrameCallbacks_Add(u8* cb);                            // 0x80142878 (register per-frame callback)

void  FrameCallbacks_Remove(u8* cb);                            // 0x80142898 (unregister per-frame callback)

void* MemAllocCounted(s32 n);                             // 0x801D40E0

extern u8 gWorldState[];       // 0x803E6D00

extern u8 lbl_80383B98[];      // 0x80383B98 (rumble table base)

extern u8 gRumbleChannelVtable[];      // 0x80383BAC (rumble channel vtable)

extern u8 gRumbleChannels[];      // 0x804133D8 (rumble channel slots, 4 entries)
}

typedef void (*VFn0)(u8*);

typedef void (*VFn1F)(u8*, f32);

typedef void (*VFn1I)(u8*, s32);

extern "C" {
u32   OSGetBusClock(void);                                                     // reads 0x800000F8

void  OSSetAlarm(void* alarm, s64 tick, void (*handler)(void));

void  RumbleAlarmHandler(u8* alarm, void* context);                                                       // alarm handler (0x801B2E10)

u64   fn_8032FB38(u32 clk, f32 secs);                                          // 0x8032FB38

void  WPADControlMotor(s32 chan, u32 command);                                 // 0x80272E3C

void  fn_80234418(void* p);

extern f32 lbl_805FFAF4;    // float constant compared against the alarm period

void RumbleUpdate(void);  // 0x801B29B0
}

extern "C" {
// 0x801B25C4
// Sets the rumble duration (+0xC) of a channel request; if it was idle (+0x10 set, +0xC == 0) the
// running rumble is stopped first, then restarted with the saved time (or 10.0 when it was negative).
void RumbleChannel_SetDuration(u8* req, f32 duration) {
    s32 idle = 0;
    if (*(u8*)(req + 0x10) != 0 && *(f32*)(req + 0xC) == 0.0f) {
        idle = 1;
    }
    f32 saved = *(f32*)(req + 0x8);
    if (idle != 0) {
        s32 off = *(s32*)(req + 0x4) * 4;
        u8* ch = *(u8**)(gRumbleChannels + off);
        if (ch != NULL) {
            (*(VFn0*)(*(u8**)ch + 0x14))(ch);
            *(u8*)(*(u8**)(gRumbleChannels + off) + 0x10) = 0;
            *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = -1.0f;
            *(u8*)(*(u8**)(gRumbleChannels + off) + 0x11) = 0;
        }
    }
    *(f32*)(req + 0xC) = duration;
    if (idle != 0) {
        f32 t = (saved >= 0.0f) ? saved : 10.0f;
        s32 off = *(s32*)(req + 0x4) * 4;
        u8* ch = *(u8**)(gRumbleChannels + off);
        if (ch != NULL) {
            if (*(f32*)(ch + 0x8) < 0.0f) {
                (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + 0x10));
                *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = t;
                *(u8*)(*(u8**)(gRumbleChannels + off) + 0x10) = 1;
                u8* c2 = *(u8**)(gRumbleChannels + off);
                (*(VFn0*)(*(u8**)c2 + 0x10))(c2);
            } else {
                (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + 0x10));
                *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = t;
            }
        }
    }
}

// 0x801B27F4
// Creates the four rumble channel objects (0x50 bytes each, with an alarm at +0x18) and registers
// RumbleUpdate as per-frame callback.
void RumbleInit(void) {
    for (s32 i = 0; i < 4; i++) {
        u8* p = (u8*)MemAllocCounted(0x50);
        if (p != NULL) {
            *(s32*)(p + 0x4) = i;
            *(f32*)(p + 0x8) = -1.0f;
            *(f32*)(p + 0xC) = 0.0f;
            *(u8*)(p + 0x10) = 0;
            *(u8*)(p + 0x11) = 0;
            *(u8**)(p + 0x0) = gRumbleChannelVtable;
            *(u8*)(p + 0x48) = 0;
            OSCreateAlarm(p + 0x18);
            fn_80234840(p + 0x18, p);
        }
        *(u8**)(gRumbleChannels + i * 4) = p;
    }
    FrameCallbacks_Add((u8*)(uintptr_t)&RumbleUpdate);
}

// 0x801B28C4
// Unregisters the per-frame callback and stops/deletes the four rumble channel objects.
void RumbleShutdown(void) {
    FrameCallbacks_Remove((u8*)(uintptr_t)&RumbleUpdate);
    for (s32 i = 0; i < 4; i++) {
        u8* ch = *(u8**)(gRumbleChannels + i * 4);
        if (ch == NULL) continue;
        if (*(u8*)(ch + 0x10) != 0) {
            (*(VFn0*)(*(u8**)ch + 0x14))(ch);
            *(u8*)(*(u8**)(gRumbleChannels + i * 4) + 0x10) = 0;
            *(f32*)(*(u8**)(gRumbleChannels + i * 4) + 0x8) = -1.0f;
            *(u8*)(*(u8**)(gRumbleChannels + i * 4) + 0x11) = 0;
        }
        ch = *(u8**)(gRumbleChannels + i * 4);
        if (ch != NULL) {
            (*(VFn1I*)(*(u8**)ch + 0x8))(ch, 1);   // deleting destructor
        }
        *(u8**)(gRumbleChannels + i * 4) = NULL;
    }
}

// 0x801B29B0
// Per-frame rumble update: ticks the remaining time down by the frame delta (gWorldState+0xC)
// and stops the channel when it runs out.
void RumbleUpdate(void) {
    for (s32 i = 0; i < 4; i++) {
        u8* ch = *(u8**)(gRumbleChannels + i * 4);
        if (ch == NULL || *(u8*)(ch + 0x11) != 0) continue;
        (*(VFn0*)(*(u8**)ch + 0x18))(ch);
        ch = *(u8**)(gRumbleChannels + i * 4);
        f32 t = *(f32*)(ch + 0x8);
        if (t >= 0.0f) {
            *(f32*)(ch + 0x8) = t - *(f32*)(gWorldState + 0xC);
            ch = *(u8**)(gRumbleChannels + i * 4);
            if (*(f32*)(ch + 0x8) < 0.0f && ch != NULL) {
                (*(VFn0*)(*(u8**)ch + 0x14))(ch);
                *(u8*)(*(u8**)(gRumbleChannels + i * 4) + 0x10) = 0;
                *(f32*)(*(u8**)(gRumbleChannels + i * 4) + 0x8) = -1.0f;
                *(u8*)(*(u8**)(gRumbleChannels + i * 4) + 0x11) = 0;
            }
        }
    }
}

// 0x801B2AC4
// Starts rumble pattern a1 on channel a0 for the default 10 seconds.
void StartRumble(s32 a0, u32 /*0x2A*/ a1) {
    s32 off = a0 * 4;
    u8* ch = *(u8**)(gRumbleChannels + off);
    if (ch == NULL) return;
    if (*(f32*)(ch + 0x8) < 0.0f) {
        (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + a1 * 4));
        *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = 10.0f;
        *(u8*)(*(u8**)(gRumbleChannels + off) + 0x10) = 1;
        u8* c2 = *(u8**)(gRumbleChannels + off);
        (*(VFn0*)(*(u8**)c2 + 0x10))(c2);
    } else {
        (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + a1 * 4));
        *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = 10.0f;
    }
}

// 0x801B2C08
// Starts rumble pattern a2 on channel a0 for a1 seconds.
void TimedRumble(s32 a0, f32 a1, u32 /*0x2A*/ a2) {
    s32 off = a0 * 4;
    u8* ch = *(u8**)(gRumbleChannels + off);
    if (ch == NULL) return;
    if (*(f32*)(ch + 0x8) < 0.0f) {
        (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + a2 * 4));
        *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = a1;
        *(u8*)(*(u8**)(gRumbleChannels + off) + 0x10) = 1;
        u8* c2 = *(u8**)(gRumbleChannels + off);
        (*(VFn0*)(*(u8**)c2 + 0x10))(c2);
    } else {
        (*(VFn1F*)(*(u8**)ch + 0xC))(ch, *(f32*)(lbl_80383B98 + a2 * 4));
        *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = a1;
    }
}

// 0x801B2CE4
// Pauses an active rumble on channel a0 (timed ones keep running state, untimed ones are cleared).
void PauseRumble(s32 a0) {
    s32 off = a0 * 4;
    u8* ch = *(u8**)(gRumbleChannels + off);
    if (ch == NULL || *(u8*)(ch + 0x10) == 0) return;
    if (*(f32*)(ch + 0x8) < 0.0f) {
        (*(VFn0*)(*(u8**)ch + 0x14))(ch);
        *(u8*)(*(u8**)(gRumbleChannels + off) + 0x11) = 1;
    } else {
        (*(VFn0*)(*(u8**)ch + 0x14))(ch);
        *(u8*)(*(u8**)(gRumbleChannels + off) + 0x10) = 0;
        *(f32*)(*(u8**)(gRumbleChannels + off) + 0x8) = -1.0f;
        *(u8*)(*(u8**)(gRumbleChannels + off) + 0x11) = 0;
    }
}

// 0x801B2DDC
// Rumble channel a0: the byte at +0x10 of its slot, 0 when the slot is empty.
u32 IsRumbling(s32 a0) {
    u8* p = *(u8**)(gRumbleChannels + a0 * 4);

    if (p != NULL) {
        return *(u8*)(p + 0x10);
    }
    return 0U;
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
}

#include <stdint.h>
#include "engine/math.h"

extern "C" {
u8*   fn_80234848(u8* alarm);                     // 0x80234848 OSGetAlarmUserData

extern f32 lbl_805FFAFC;
}

extern "C" {
// 0x801B2E10
// Controller rumble alarm: toggles the motor state byte at +0x48, drives WPADControlMotor and
// re-arms its alarm (at +0x18) with a period from the bus clock.
void RumbleAlarmHandler(u8* alarm, void* context) {   // r3 = the alarm (OSAlarmHandler)
    u8* p = fn_80234848(alarm);
    f32 scale;
    if (*(u8*)(p + 0x48) != 0) {
        WPADControlMotor(*(s32*)(p + 0x4), 0);
        *(u8*)(p + 0x48) = 0;
        scale = lbl_805FFAFC * *(f32*)(p + 0xC);
    } else {
        *(u8*)(p + 0x48) = 1;
        WPADControlMotor(*(s32*)(p + 0x4), 1);
        scale = lbl_805FFAFC * *(f32*)(p + 0xC);
    }
    u32 clock = *(u32*)0x800000F8;
    u64 tick = fn_8032FB38(clock, scale * (f32)(clock >> 2));
    OSSetAlarm(p + 0x18, tick, (void (*)(void))RumbleAlarmHandler);   // r4 is only EABI padding for the 64-bit tick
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
}
