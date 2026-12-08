// Small functions: render/HUD/audio/pad-connect helpers (pz4a batch).
#include "types.h"

extern "C" {

void HudUpdateScreens(void* screens, f32 dt);                   // 0x801BB5BC

u64  TimeStamp_ElapsedMicros(u8* timer);                                    // 0x801425DC (64-bit timer read)
void Rend_ResetFrameState(s32 a);                                        // 0x8015BBC0
void fn_8015E7C8(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value);                                    // 0x8015E7C8
void InputBlockUpdate(u8* p, f32 dt);                                      // 0x801B9278 (arg = *(hud + 4))

extern u8 gRendThreadState[];                                       // render thread state
extern u8 gPlayTimeTimer[];                                       // timer object
extern u32 gPlayTimeHi;                                        // accumulated time, high word
extern u32 gPlayTimeLo;                                        // accumulated time, low word
extern u8 gPlayTimeRunning;                                         // timer running flag
extern u32 gPlayTimeStartHi;                                        // start stamp, high word
extern u32 gPlayTimeStartLo;                                        // start stamp, low word

}

extern "C" {

// 0x8015D578
// Runs fn_8015E7C8 on the render thread state, then Rend_ResetFrameState(0).
void fn_8015D578(void) {
    fn_8015E7C8(gRendThreadState, 0, 0, 0, 0 /* stale regs */);
    Rend_ResetFrameState(0);
}

// 0x80174A24
// Writes v to *p, then writes the byte-swapped v (asm stores both, in that order).
void fn_80174A24(u8* p, u32 v) {
    u32 s = (v << 24) | ((v & 0xFF00u) << 8) | ((v >> 8) & 0xFF00u) | (v >> 24);
    *(u32*)(p + 0x0) = v;
    *(u32*)(p + 0x0) = s;
}

// 0x801BB338
// Same as fn_80174A24 but at offset +8.
void fn_801BB338(u8* p, u32 v) {
    u32 s = (v << 24) | ((v & 0xFF00u) << 8) | ((v >> 8) & 0xFF00u) | (v >> 24);
    *(u32*)(p + 0x8) = v;
    *(u32*)(p + 0x8) = s;
}

// 0x801ACBEC
// If the HUD has a screens object (+0): run InputBlockUpdate on +4 when set, then update the screens.
void fn_801ACBEC(u8* hud, f32 dt) {
    if (*(void**)(hud + 0x0) != NULL) {
        void* p = *(void**)(hud + 0x4);
        if (p != NULL) InputBlockUpdate((u8*)p, dt);
        HudUpdateScreens(*(void**)(hud + 0x0), dt);
    }
}

// 0x801F0668
// Starts/stops the play-time stopwatch: on start remember the 64-bit timer stamp, on stop add
// the elapsed ticks to the 64-bit total.
void PlayTimeStopwatch_Toggle(s32 enable) {
    if (enable != 0) {
        if (gPlayTimeRunning == 0) {
            u64 t = TimeStamp_ElapsedMicros(gPlayTimeTimer);
            gPlayTimeStartLo = (u32)t;
            gPlayTimeStartHi = (u32)(t >> 32);
            gPlayTimeRunning = (u8)enable;
        }
    } else if (gPlayTimeRunning != 0) {
        u64 t = TimeStamp_ElapsedMicros(gPlayTimeTimer);
        u64 start = ((u64)gPlayTimeStartHi << 32) | (u64)gPlayTimeStartLo;
        u64 total = ((u64)gPlayTimeHi << 32) | (u64)gPlayTimeLo;
        total += t - start;
        gPlayTimeRunning = (u8)enable;
        gPlayTimeLo = (u32)total;
        gPlayTimeHi = (u32)(total >> 32);
    }
}

}  // extern "C"
