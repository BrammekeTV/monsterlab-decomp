// Drafts miss348: audio voice slots, DSP stream refill and the movie subtitle/overlay draw
// (0x801FC70C..0x80204838).
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"

extern "C" {

void  OSCreateAlarm(u8* alarm);                                   // 0x802340C4

s32   FileStream_GetSize(u8* file);                                       // 0x80146A58

void  Audio_SetMasterVolume(f32 v);                                          // 0x801FF910
void  Audio_SetVoiceVolumeScale(f32 v);                                          // 0x801FFC58

void  Audio_AlarmCallback(void);                                           // 0x80202CAC (alarm callback)
void  fn_80202EFC(s32 chan, s32 result);                           // 0x80202EFC (pad connect result callback)
void  MusicStream_StartVoices(u8* audio, u8* state);                           // 0x80203ABC

void  OSSetPeriodicAlarm(u8* alarm, u32 a, OSTime start, OSTime period, void* handler, u32 extra); // 0x80234394

s32   WPADProbe(s32 chan, u32* out);                             // 0x802728A4
s32   WPADControlSpeaker(s32 chan, s32 a, void* cb);                      // 0x802737A8

extern u8  gMusicStreamBlocks[];          // 0x8051DAD0 (audio stream state)
extern u8  gAudioAlarm[];          // 0x8051E600 (alarm)
extern u8  lbl_8051E680[];          // 0x8051E680
extern u8  gVoiceSlots[];          // 0x8051E6A8 (voice slot table, 0x114 bytes each)

extern u8  lbl_805F98C0;            // 0x805F98C0
extern u8  lbl_805F98C1;            // 0x805F98C1
extern f32 gMasterVolume;            // 0x805F98C4
extern f32 lbl_805F98C8;            // 0x805F98C8

extern f32 lbl_805F98D4;            // 0x805F98D4
extern f32 lbl_805F996C;            // 0x805F996C

extern u8  lbl_805FBAA4;            // 0x805FBAA4
extern s32 lbl_805FBAA8;            // 0x805FBAA8
extern s32 lbl_805FBAAC;            // 0x805FBAAC
extern u8  lbl_805FBAB8;            // 0x805FBAB8

extern s8 lbl_805FBAC4;            // 0x805FBAC4
extern u8  lbl_805FBAD5;            // 0x805FBAD5
extern s32 gAudioBusy;            // 0x805FBAE0 (critical-section flag)
extern f32 lbl_805FBAE8;            // 0x805FBAE8
extern f32 lbl_805FBAEC;            // 0x805FBAEC
extern f32 lbl_805FBAF0;            // 0x805FBAF0
extern f32 lbl_805FBAF4;            // 0x805FBAF4
extern s32 lbl_805FBAF8;            // 0x805FBAF8
extern s32 lbl_805FBAFC;            // 0x805FBAFC
extern u8  lbl_805FBB78;            // 0x805FBB78

}

// Voice slot i of the table (stride 0x114): the voice object pointer at +0xC.
static inline u8* SlotVoice(s32 i) {
    return *(u8**)(gVoiceSlots + i * 0x114 + 0xC);
}

// Moves from `from` toward `to` by u (0..1 over the fade) and clamps to the range between them.
static f32 FadeLerp(f32 from, f32 to, f32 u) {
    f32 v = from + u * (to - from);
    if (from < to) {
        if (v < from) return from;
        if (v > to) return to;
        return v;
    }
    if (v < to) return to;
    if (v > from) return from;
    return v;
}

// Clamps to [0, 1].
static f32 Clamp01(f32 v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// Publishes the fade volume and rescales the volume (+0x28) of every type 6/7 voice from its
// base volume (+0x24).
static void ApplyFadeVolume(f32 vol) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    lbl_805F98D4 = vol;
    for (s32 i = 2; i < 96; i++) {
        u8* v = SlotVoice(i);
        if (v != NULL && (u32)(*(s32*)(v + 0x14) - 6) <= 1u) {
            *(s32*)(v + 0x28) = (s32)((f32)*(s32*)(v + 0x24) * vol);
        }
    }
    gAudioBusy = saved;
}

extern "C" {

// 0x801FD95C
// Per-frame audio update: runs the 4-state music duck fade (0 idle, 1 fading down, 2 held,
// 3 fading back), kicks the stream refill for the two DSP streams and recounts the active voices.
void Audio_UpdateMusicDuck(u8* arg0, f32 farg0, f32 farg1) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;

    // Any voice of type 2 active?
    s32 active = 0;
    for (s32 i = 2; i < 96; i++) {
        u8* v = SlotVoice(i);
        if (v != NULL && *(s32*)(v + 0x14) == 2) active = 1;
    }

    switch (lbl_805FBAF8) {
    case 0:
        if (active != 0) {
            lbl_805FBAEC = lbl_805F98C8;
            lbl_805FBAF0 = gMasterVolume;
            lbl_805FBAF4 = lbl_805F98D4;
            lbl_805FBAE8 = 0.5f;
            lbl_805FBAF8 = 1;
        }
        break;
    case 1: {
        f32 a = lbl_805FBAEC;
        f32 k = lbl_805F996C;
        f32 t = lbl_805FBAE8 - farg1;
        lbl_805FBAE8 = t;
        f32 u = (t - 0.5f) / -0.5f;
        f32 f1 = FadeLerp(a, a * k, u);
        f32 b = lbl_805FBAF0;
        f32 f30 = FadeLerp(b, b * lbl_805F996C, u);
        f32 c = lbl_805FBAF4;
        f32 f31 = FadeLerp(c, c * lbl_805F996C, u);
        Audio_SetVoiceVolumeScale(f1);
        Audio_SetMasterVolume(f30);
        ApplyFadeVolume(Clamp01(f31));
        if (lbl_805FBAE8 <= 0.0f) lbl_805FBAF8 = 2;
        if (active == 0) {
            f32 v = 1.5f * ((lbl_805FBAE8 - 0.5f) / -0.5f);
            if (v < 0.0f) v = 0.0f;
            else if (v > 1.5f) v = 1.5f;
            lbl_805FBAE8 = v;
            lbl_805FBAF8 = 3;
        }
        break;
    }
    case 2:
        if (active == 0) {
            lbl_805FBAF8 = 3;
            lbl_805FBAE8 = 1.5f;
        }
        break;
    case 3: {
        f32 a = lbl_805FBAEC;
        f32 t = lbl_805FBAE8 - farg1;
        lbl_805FBAE8 = t;
        f32 u = (t - 1.5f) / -1.5f;
        f32 f1 = FadeLerp(a * lbl_805F996C, a, u);
        f32 b = lbl_805FBAF0;
        f32 f30 = FadeLerp(b * lbl_805F996C, b, u);
        f32 c = lbl_805FBAF4;
        f32 f31 = FadeLerp(c * lbl_805F996C, c, u);
        Audio_SetVoiceVolumeScale(f1);
        Audio_SetMasterVolume(f30);
        ApplyFadeVolume(Clamp01(f31));
        if (lbl_805FBAE8 <= 0.0f) lbl_805FBAF8 = 0;
        if (active != 0) {
            f32 v = 0.5f * ((lbl_805FBAE8 - 1.5f) / -1.5f);
            if (v < 0.0f) v = 0.0f;
            else if (v > 0.5f) v = 0.5f;
            lbl_805FBAE8 = v;
            lbl_805FBAF8 = 1;
        }
        break;
    }
    default:
        break;
    }

    if ((s8)*(u8*)(arg0 + 0x29) == 0 && (s8)*(u8*)(arg0 + 0x28) != 0) {
        s32 ready;
        if (lbl_805F98C0 != 0) {
            if (lbl_805F98C1 != 0) {
                if (*(s32*)(gMusicStreamBlocks + 0xBC) != 0) {
                    ready = 0;
                    if (*(s32*)(gMusicStreamBlocks + 0x34) != 0 && *(s32*)(gMusicStreamBlocks + 0x70) != 0) ready = 1;
                } else {
                    ready = 0;
                }
            } else {
                ready = 0;
                if (FileStream_GetSize(arg0 + 0x3C) != 0 && FileStream_GetSize(arg0 + 0x1E4) != 0) ready = 1;
            }
        } else {
            ready = 0;
        }
        if (ready != 0) MusicStream_StartVoices(arg0, gMusicStreamBlocks);
    }
    if (lbl_805FBAA8 == 0 && lbl_805FBAAC != 0) {
        s32 ready;
        if (lbl_805FBAA4 != 0 && *(s32*)(gMusicStreamBlocks + 0x17C) != 0) {
            ready = *(s32*)(gMusicStreamBlocks + 0xF4) != 0;
        } else {
            ready = 0;
        }
        if (ready != 0) MusicStream_StartVoices(arg0, gMusicStreamBlocks + 0xC0);
    }

    *(s32*)(arg0 + 0x2C0) = 0;
    *(s32*)(arg0 + 0x2BC) = 0;
    if (lbl_805FBB78 != 0 || lbl_805FBAD5 != 0) {
        u32 n = (u32)lbl_805FBAFC + 1u;
        lbl_805FBAFC = (s32)n;
        if (n % 40u == 0) lbl_805FBAFC = 0;
    }
    // Count the live voices and track the highest value of field +0x30.
    for (s32 i = 2; i < 96; i++) {
        u8* v = SlotVoice(i);
        if (v != NULL) {
            *(s32*)(arg0 + 0x2C0) = *(s32*)(arg0 + 0x2C0) + 1;
            s32 w = *(s32*)(v + 0x30);
            if (*(s32*)(arg0 + 0x2BC) < w) *(s32*)(arg0 + 0x2BC) = w;
        }
    }
    gAudioBusy = saved;
}

// 0x80203220
// Polls the pad connection: on a fresh connect starts the callback, and (once) creates the
// periodic audio-tick alarm; otherwise flags a pad error.
void Audio_PollPadConnection(void) {
    s32 err = 0;
    s32 r = WPADProbe(0, NULL);
    if (r == 0) {
        if (*(s32*)(lbl_8051E680 + 0x24) == 6) {
            *(s32*)(lbl_8051E680 + 0x24) = 0;
            *(s32*)(lbl_8051E680 + 0x24) = 1;
            WPADControlSpeaker(0, 1, (void*)fn_80202EFC);
        }
    } else if (r != -1) {
        err = 1;
    }
    if (err == 0) {
        if (lbl_805FBAB8 == 0) {
            OSCreateAlarm(gAudioAlarm);
            OSTime now = OSGetTime();
            u32 timer = OSGetBusClock() >> 2;
            u32 ms = (u32)(((u64)0x431BDE83u * timer) >> 32) >> 15;
            u32 period = (u32)(((u64)0x10624DD3u * (u32)(ms * 0x65B9ABu)) >> 32) >> 9;
            OSSetPeriodicAlarm(gAudioAlarm, ms, now, (OSTime)period, (void*)Audio_AlarmCallback, 0x10624DD3u);
            lbl_805FBAB8 = 1;
        }
    } else {
        (*(u8*)&lbl_805FBAC4) = 1;
    }
}

}  // extern "C"
