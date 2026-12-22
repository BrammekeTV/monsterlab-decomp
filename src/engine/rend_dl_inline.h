#pragma once
// Shared by the renderer files that write GX commands into the current display list: the
// display-list ring's globals, the pipe helpers, and the "close this list, open the next" steps
// the original inlines everywhere.
#include "engine/rend.h"

extern "C" {
void RendDLBegin(RendDL* dl, RendDLRecord* rec);          // 0x8015B9F8
void RendDLEnd(RendDL* dl);                               // 0x8015BA4C
u8*  RendDLGetBase(RendDL* dl);                           // 0x8015BBB8
void RendThreadSubmitDL(RendDLRecord* rec, BOOL signalFree);   // 0x8015E5D0
// Original passes gRendThreadState in r3; the callee ignores r3 (uses r4/r5), so it is not declared.
void RendThreadSync(void);                                // 0x8015E930
void RendWaitFreeDL(void);                                // 0x8015EA34
BOOL RendHasFreeDL(void);                                 // 0x8015EAF4
void RendSetDefaultState(void);                           // 0x8014855C
void RendThread_WaitForFrame(void* unused, s32 frame, s32 maxAhead);  // 0x8015E9D8: wait for the render thread
void RendQueue_PushType4(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value);   // 0x8015E7C8: queue "timer start"
void GX_SetupFieldPass(s32 field);                              // 0x8014ED64
void FlushDataCache(u8* base, s32 size);                     // 0x80142ED0
s32  DisplayList_BytesWritten(void* dl);                               // 0x8015BA30: bytes written to a display list
void Rend_ResetTexBindCache(void);                                   // 0x8015B7D4

extern u8   sRendDLs[];                 // 0x80401108 (display-list buffers, 0x94 bytes each)
extern u8   sRendDLRecords[];           // 0x80401ADC (display-list records, 0x14 bytes each)
extern u8   gCopyFilterPattern[];             // 0x803488F0 (24 bytes: copy-filter sample pattern)
extern u8   gRendThreadState[];             // 0x805FB594 (render thread object)
extern s32  sRendCurDL;               // 0x805FB4BC (current display list)
extern s32  sRendRecording;               // 0x805FB4C0 (a display list is open)
extern s32  sRendDLCapacity;               // 0x805FB4C4
extern s32  sRendDLFlushedEnd;               // 0x805FB4C8
extern s32  sRendDLBytesLeft;               // 0x805FB4CC
extern u8*  sRendDLCursor;               // 0x805FB4D0 (base of the open display list)
extern s32  sRendDeferSubmit;               // 0x805FB4D4 (submissions are being held back)
extern s32  sRendDeferHead;               // 0x805FB4D8 (first held-back record)
extern s32  sRendDeferCount;               // 0x805FB4DC (number of held-back records)
extern s32  sRendKeepDLs;               // 0x805FB4E0
extern s32  sRendKeptDLStart;               // 0x805FB4E4
extern s32  sRendKeptDLCount;               // 0x805FB4E8
extern s32  sRendDLBalance;               // 0x805FB4EC (display lists left)
extern s32  (*gFrameStartCallback)(void);      // 0x805FB4F0 (optional callback asked at frame start)
extern s32  gRendPixelFormat;               // 0x805FB500
extern s32  gRendDither;               // 0x805FB504
extern u8   gGXShadowFlags;               // 0x805FB50C (GX shadow flags byte)
extern u8   gGXShadowMask;               // 0x805FB50D (GX shadow mask byte)
extern s32  gGXShadowWord;               // 0x805FB514 (GX shadow word)
extern s32  gRendFrameCount;               // 0x805FB518 (frame counter)
extern s32  gRendFrameOpen;               // 0x805FB51C
extern s32  gPendingRenderMode;               // 0x805FB520
extern s32  gUseAltRenderSetup;               // 0x805F9214
extern s32  gViewportWidth;               // 0x805F9234 (viewport width)
extern s32  gViewportHeight;               // 0x805F9238 (viewport height)
}

static inline void Bp(u32 v)  { GXWGFifo._u8 = 0x61; GXWGFifo._u32 = v; }
static inline void Cp(u8 reg, u32 v) { GXWGFifo._u8 = 8; GXWGFifo._u8 = reg; GXWGFifo._u32 = v; }
static inline void XfHead(u16 countMinus1, u16 reg) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = countMinus1;
    GXWGFifo._u16 = reg;
}

static inline RendDL* CurDL(void) { return (RendDL*)(sRendDLs + sRendCurDL * 0x94); }
static inline RendDLRecord* Record(s32 i) { return (RendDLRecord*)(sRendDLRecords + i * 0x14); }

// Submits the records held back while submissions were deferred, if the render thread has no
// free display list left; then waits for a free one and opens it. (Inlined three times in the
// original.)
static inline void OpenNextDL(void) {
    if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
        RendThreadSync();
        while (sRendDeferCount > 0) {
            RendThreadSubmitDL(Record(sRendDeferHead), sRendKeepDLs == 0);
            if (++sRendDeferHead >= 0x11) {
                sRendDeferHead = 0;
            }
            sRendDeferCount--;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
    RendWaitFreeDL();
    RendDLBegin(CurDL(), Record(sRendCurDL));
    sRendRecording = 1;
    sRendDLCapacity = 0x24000;
    sRendDLFlushedEnd = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase(CurDL());
    sRendDLBalance--;
}

// Ends the open display list and submits it (or counts it as held back).
static inline void CloseDL(void) {
    RendDLEnd(CurDL());
    s32 rem = 0x24000 - sRendDLFlushedEnd;
    if (rem != 0) {
        FlushDataCache(RendDLGetBase(CurDL()) + sRendDLFlushedEnd, rem);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount++;
    } else {
        RendThreadSubmitDL(Record(sRendCurDL), sRendKeepDLs == 0);
    }
    sRendRecording = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    sRendDLFlushedEnd = 0;
    sRendDLBytesLeft = 0;
}

// Makes sure the open display list has `need` more bytes; moves on to the next one if not.
// (Inlined in the original; Rend_NextDisplayList is the out-of-line form of the inner part.)
static inline void EnsureDLRoom(s32 need) {
    if (DisplayList_BytesWritten(CurDL()) + need > sRendDLFlushedEnd) {
        if (sRendRecording != 0) {
            CloseDL();
            if (sRendKeepDLs != 0) {
                sRendKeptDLCount++;
            }
            if (++sRendCurDL >= 0x11) {
                sRendCurDL = 0;
            }
            OpenNextDL();
        }
        DisplayList_BytesWritten(CurDL());
    }
}
