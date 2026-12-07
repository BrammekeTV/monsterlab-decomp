// Small functions: render/HUD/audio/pad-connect helpers (pz4a batch).
#include "types.h"

extern "C" {
void AudioSetPaused(void* audio, int paused);                   // 0x801FF708
void HudUpdateScreens(void* screens, f32 dt);                   // 0x801BB5BC
void OSReport(const char* fmt, ...);

u64  fn_801425DC(u8* timer);                                    // 0x801425DC (64-bit timer read)
void Rend_ResetFrameState(s32 a);                                        // 0x8015BBC0
void fn_8015E7C8(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value);                                    // 0x8015E7C8
void InputBlockUpdate(u8* p, f32 dt);                                      // 0x801B9278 (arg = *(hud + 4))
void WPADSetDataFormat(s32 chan, s32 a);                              // 0x80272AB0
s32  WPADControlSpeaker(s32 chan, s32 a, void* cb);                    // 0x802737A8
void fn_80202EFC(s32 chan, s32 result);                         // 0x80202EFC (pad connect result callback)

extern u8 gAudio[];

extern u8 gMusicStreamBlocks[];
extern u8 lbl_8051E680[];                                       // 0x28-byte records
extern u8 lbl_805F98C1;
extern u8 gRendThreadState[];                                       // render thread state
extern u8 gPlayTimeTimer[];                                       // timer object
extern u32 gPlayTimeHi;                                        // accumulated time, high word
extern u32 gPlayTimeLo;                                        // accumulated time, low word
extern u8 gPlayTimeRunning;                                         // timer running flag
extern u32 gPlayTimeStartHi;                                        // start stamp, high word
extern u32 gPlayTimeStartLo;                                        // start stamp, low word
extern s8 lbl_805FBA34;
extern s8 lbl_805FBAC4;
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

// 0x8018C48C
// Finds the first of up to 3 0x24-byte entries whose +4 word equals key (stops at an
// entry whose +4 is -1); returns a pointer to that +4 word or NULL.
u8* AnimActor_FindSlotByKey(u8* base, u32 key) {
    u8* e = base;
    for (s32 i = 0; i < 3; i++, e += 0x24) {
        u32 id = *(u32*)(e + 0x4);
        if (id == 0xFFFFFFFFu) break;
        if (id == key) return base + i * 0x24 + 4;
    }
    return NULL;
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
            u64 t = fn_801425DC(gPlayTimeTimer);
            gPlayTimeStartLo = (u32)t;
            gPlayTimeStartHi = (u32)(t >> 32);
            gPlayTimeRunning = (u8)enable;
        }
    } else if (gPlayTimeRunning != 0) {
        u64 t = fn_801425DC(gPlayTimeTimer);
        u64 start = ((u64)gPlayTimeStartHi << 32) | (u64)gPlayTimeStartLo;
        u64 total = ((u64)gPlayTimeHi << 32) | (u64)gPlayTimeLo;
        total += t - start;
        gPlayTimeRunning = (u8)enable;
        gPlayTimeLo = (u32)total;
        gPlayTimeHi = (u32)(total >> 32);
    }
}

// 0x80203184
// Unpauses the audio; counts down gAudio+0x2B4; at 0 sets the flag byte gAudio+0x29 (when
// lbl_805F98C1 is set only if gMusicStreamBlocks+0xB4 == 2). Then sets lbl_805FBAC4.
void Audio_ResumeFromHomeMenu(void) {
    AudioSetPaused(gAudio, 0);
    if (*(s32*)(gAudio + 0x2B4) > 0) *(s32*)(gAudio + 0x2B4) = *(s32*)(gAudio + 0x2B4) - 1;
    if (*(s32*)(gAudio + 0x2B4) == 0) {
        if (lbl_805F98C1 != 0) {
            if (*(u32*)(gMusicStreamBlocks + 0xB4) == 2u) gAudio[0x29] = 1;
        } else {
            gAudio[0x29] = 1;
        }
    }
    lbl_805FBAC4 = 1;
}

// 0x80202FFC
// Pad connect callback (chan, status): logs, and on connect (status >= 0) with lbl_805FBA34 clear
// resets the channel and requests the connect result via fn_80202EFC.
void fn_80202FFC(s32 chan, s32 status) {
    const char* what = "connect";
    if (status < 0) what = "disconnect";
    OSReport("ConnectCallback(%d) : %s\n", chan, what);
    if (status >= 0 && lbl_805FBA34 == 0) {
        WPADSetDataFormat(chan, 0);
        u8* rec = lbl_8051E680 + chan * 0x28;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x24) = 1;
        WPADControlSpeaker(chan, 1, (void*)fn_80202EFC);
    }
}

}  // extern "C"
