// Small engine functions in 0x801Fxxxx / 0x8020xxxx (string replace, fade task, audio callbacks).
#include "types.h"

extern "C" {
char* fn_80338BC0(char* s, const char* sub);                    // 0x80338BC0 (strstr)
u32   strlen(const char* s);
s32   WPADControlSpeaker(s32 chan, s32 a, void* cb);                   // 0x802737A8

extern u8   lbl_8051E680[];     // 0x8051E680 (0x28-byte records)

extern s32  gUnpausedLoopVoices;       // 0x805FBABC
extern s32  gUnpausedLoopVoicesSaved;       // 0x805FBAC0
extern s32  lbl_805FBAC8;       // 0x805FBAC8
extern void* lbl_805FBACC;      // 0x805FBACC
extern s32  lbl_805FBAD0;       // 0x805FBAD0
extern s32  gAudioBusy;       // 0x805FBAE0 (audio busy flag)

// 0x801F0448
// Replaces the first occurrence of `pattern` in `text` with `repl` (in place). Returns 1 if replaced.
s32 String_ReplaceFirst(char* text, const char* pattern, const char* repl) {
    s32 ok;
    char* dst;
    char* tail;
    char* end;
    if (text == NULL || *text == 0 || pattern == NULL || *pattern == 0) {
        return 0;
    }
    ok = 0;
    dst = fn_80338BC0(text, pattern);
    if (dst != NULL) {
        tail = dst + strlen(pattern);
        end = text + strlen(text);
        while (*repl != 0) {
            *dst++ = *repl++;
        }
        while (tail < end && *tail != 0) {
            *dst++ = *tail++;
        }
        ok = 1;
        *dst = 0;
    }
    return ok;
}

// 0x80202E24
// Audio channel callback: result 0 = finished (restore voice count), otherwise re-arm self.
void fn_80202E24(s32 chan, s32 result) {
    if (result == 0) {
        u8* rec = lbl_8051E680 + chan * 0x28;
        s32 saved;
        if (*(s32*)(rec + 0x24) == 2) {
            *(s32*)(rec + 0x24) = 3;
        }
        if ((&gUnpausedLoopVoices)[chan] == 0) {
            saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(chan, 2, 0) == 0) {
                (&gUnpausedLoopVoicesSaved)[chan] = (&gUnpausedLoopVoices)[chan];
            }
            gAudioBusy = saved;
        }
    } else if (result != -1) {
        lbl_805FBAC8 = 5;
        lbl_805FBACC = (void*)fn_80202E24;
        lbl_805FBAD0 = 4;
    }
}

}  // extern "C"
