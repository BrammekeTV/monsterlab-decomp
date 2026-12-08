// Misc functions: pad/unit vector setup, video frame present, GX BP setup, audio alarm callback, text wrap.
#include <math.h>
#include <string.h>
#include "types.h"
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer

extern OSSemaphore gVideoDrawDone;  // 0x8040AE30

extern "C" {
s32   OSDisableInterrupts(void);                                    // 0x802393C4
s32   OSRestoreInterrupts(s32 level);                               // 0x802393EC
s32   OSWaitSemaphore(OSSemaphore* sem);

void  RendQueue_PushType3(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value);   // 0x8015E74C

s32   AnimRecord_IsInFrameWindow(u8* rec, s32 key);                                // 0x801ABD84

s32   fn_80244950(void);                                            // 0x80244950

s32   fn_8024B358(void);                                            // 0x8024B358

void  GXCopyDisp(void* fb, s32 clear);                             // 0x8024BFCC

void  GXSetColorUpdate(s32 a);                                           // 0x8024DF28
void  GXSetZMode(s32 a, s32 b, s32 c);                             // 0x8024DF80

s32   AXRmtGetSamples(s32 a, u8* buf, s32 len);                         // 0x80259B70
s32   AXRmtAdvancePtr(s32 a);                                           // 0x80259C34

void  WENCGetEncodeData(u8* dst, s32 a, u8* src, s32 len, u8* out);       // 0x8026B174

s32   WPADControlSpeaker(s32 a, s32 b, void* c);                             // 0x802737A8
s32   WPADCanSendStreamData(s32 a);                                           // 0x80274F80
s32   WPADSendStreamData(s32 a, u8* buf, s32 len);                         // 0x80275004

extern u8   lbl_8051E630[];       // 0x8051E630 (0x28-byte buffer)
extern u8   lbl_8051E680[];       // 0x8051E680 (0x28-byte records)
extern s32  lbl_805FB518;         // 0x805FB518 (frame counter)
extern void* gFrameBuffers[];      // 0x805FB538 (frame buffer pointers)
extern u8   gRendThreadState[];       // 0x805FB594 (render thread state)
extern u8*  gSgMem;         // 0x805FB608 (heap object, slot +0 = alloc)

extern s32  gUnpausedLoopVoices;         // 0x805FBABC (count of unpaused looping voices)
extern s32  gUnpausedLoopVoicesSaved;         // 0x805FBAC0 (saved copy of gUnpausedLoopVoices)
extern s32  gAudioBusy;         // 0x805FBAE0 (audio busy flag)
}

typedef u8* (*HeapAllocFn)(s32 size, s32 a, s32 b, s32 c, s32 d);

extern "C" {

// 0x8015D5A4
// Presents the next frame: runs the queued render command, waits for the GPU to go idle and
// flips the frame buffer.
void VideoGX_PresentFrame(void) {
    void* fb = gFrameBuffers[lbl_805FB518 & 1];
    RendQueue_PushType3(gRendThreadState, lbl_805FB518, 0, 0, 0);  // r5 = &gFrameBuffers (unused); r6/r7 stale
    lbl_805FB518 += 1;
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXCopyDisp(fb, 1);
    fn_8024B358();
    OSWaitSemaphore(&gVideoDrawDone);
    u8 overhi, underlow, readIdle, cmdIdle, brkpt;
    do {
        GXGetGPStatus(&overhi, &underlow, &readIdle, &cmdIdle, &brkpt);
    } while (!readIdle || !cmdIdle);
    VISetNextFrameBuffer(fb);
    VIFlush();
    fn_80244950();
}

// 0x801AC024
// Finds the next 0x1C-byte record after `prev` in the table (base +0x10, count +0x14) whose first
// word equals `hash`, until AnimRecord_IsInFrameWindow(record, key) accepts one; NULL if none.
u8* AnimSet_FindNextRecordByHash(u8* table, u32 hash, s32 key, u8* prev) {
    u8* e;
    {
        u8* base = *(u8**)(table + 0x10);
        s32 count = *(s32*)(table + 0x14);
        s32 i = (s32)((prev - base) / 0x1C) + 1;
        e = NULL;
        for (; i < count; i++) {
            if (hash == *(u32*)(base + i * 0x1C)) {
                e = base + i * 0x1C;
                break;
            }
        }
    }
    while (e != NULL) {
        if (AnimRecord_IsInFrameWindow(e, key) != 0) return e;
        u8* base = *(u8**)(table + 0x10);
        s32 count = *(s32*)(table + 0x14);
        s32 i = (s32)((e - base) / 0x1C) + 1;
        e = NULL;
        for (; i < count; i++) {
            if (hash == *(u32*)(base + i * 0x1C)) {
                e = base + i * 0x1C;
                break;
            }
        }
    }
    return NULL;
}

// 0x801736EC
// Allocates a 0x64-byte block holding six unit vectors (1,0,0,0 rows on the diagonal of a 6x4
// float table) and the word 0x56 at +0x60. Returns it.
u8* SgModel_AllocAxisTable(void) {
    u8* p = (*(HeapAllocFn*)gSgMem)(0x64, 0x10, 0xF, 0, 0);
    for (s32 i = 0; i < 6; i++) {
        *(f32*)(p + i * 0x10 + 0x0) = 1.0f;
        *(f32*)(p + i * 0x10 + 0x4) = 0.0f;
        *(f32*)(p + i * 0x10 + 0x8) = 0.0f;
        *(f32*)(p + i * 0x10 + 0xC) = 0.0f;
    }
    *(s32*)(p + 0x60) = 0x56;
    return p;
}

// 0x80202CAC
// Audio alarm callback: re-syncs the saved voice count (pause/resume) under the busy flag,
// reads a 0x28-byte block and, when record 0 is active, advances its state machine.
void Audio_AlarmCallback(void) {
    s32 did = 0;
    if (gUnpausedLoopVoices != gUnpausedLoopVoicesSaved) {
        if (gUnpausedLoopVoices == 0) {
            s32 saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(0, 2, 0) == 0) gUnpausedLoopVoicesSaved = gUnpausedLoopVoices;
            gAudioBusy = saved;
        } else if (gUnpausedLoopVoices >= 1 && gUnpausedLoopVoicesSaved == 0) {
            s32 saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(0, 3, 0) == 0) gUnpausedLoopVoicesSaved = gUnpausedLoopVoices;
            gAudioBusy = saved;
        }
    }
    if (AXRmtGetSamples(0, lbl_8051E630, 0x28) == 0x28) {
        did = 1;
        if (*(u8*)lbl_8051E680 != 0) {
            u8 sp8[0x14];
            s32 level = OSDisableInterrupts();
            if (WPADCanSendStreamData(0) != 0) {
                s32 st = *(s32*)(lbl_8051E680 + 0x24);
                if (st == 3 || st == 4) {
                    s32 flag = 1;
                    if (st == 3) {
                        *(s32*)(lbl_8051E680 + 0x24) = 4;
                        flag = 0;
                    }
                    WENCGetEncodeData(lbl_8051E680 + 1, flag, lbl_8051E630, 0x28, sp8);
                    WPADSendStreamData(0, sp8, 0x14);
                }
            }
            OSRestoreInterrupts(level);
        }
    }
    if (did != 0) AXRmtAdvancePtr(0x28);
}

// 0x801CA7B0
// Writes the GX BP register (mask 0xFE000FE0, then 0x41000000 | value) selected by mode 0..7;
// other modes write nothing.
void fn_801CA7B0(u32 mode) {
    static const u16 kVal[8] = {0x100, 0x4A0, 0x420, 0x920, 0x360, 0x2A0, 0x420, 0x920};
    if (mode > 7) return;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x41000000u + kVal[mode];
}

}  // extern "C"
