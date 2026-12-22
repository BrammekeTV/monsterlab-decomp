// Renderer bring-up: display-list pool, render thread and the first (state-reset) display list.
// Original: 0x8014DD84 - 0x8014EACC (auto_03_801467F8_text.s), default allocators 0x80148530
#include <stdlib.h>

#include "engine/rend.h"
#include "system/sys.h"

extern "C" {
void* MemAllocSmall(u32 size);          // 0x801D41CC: small-block pool allocator (provisional)
void  VideoInit(RendVideo* video);      // 0x8015BF40: VI/GX init, frame buffers, TV mode tables
void  RendSetDefaultState(void);        // 0x8014855C: resets all GX state to engine defaults
void  RendInitTargets(void);            // 0x80157668: render targets ("hdrRed"/"hdrGreen" etc.)
}

// ---- data ----
EngineMemCallbacks* gRendMem;                           ORIG(0x805FB4A8)
extern "C" { extern RendDL       sRendDLs[REND_DL_COUNT]; }
RendDL       sRendDLs[REND_DL_COUNT];                ORIG(0x80401108)
extern "C" { extern RendDLRecord sRendDLRecords[REND_DL_COUNT]; }
RendDLRecord sRendDLRecords[REND_DL_COUNT];          ORIG(0x80401ADC)
static void**       lbl_805FB4F8;                          ORIG(0x805FB4F8) // 255 blocks of 0x3FC bytes
static void**       lbl_805FB4FC;                          ORIG(0x805FB4FC)

extern "C" { extern s32  sRendCurDL; }
s32  sRendCurDL;            ORIG(0x805FB4BC) // DL currently being recorded
extern "C" { extern s32  sRendRecording; }
s32  sRendRecording;        ORIG(0x805FB4C0)
extern "C" { extern u32  sRendDLCapacity; }
u32  sRendDLCapacity;       ORIG(0x805FB4C4)
extern "C" { extern u32  sRendDLFlushedEnd; }
u32  sRendDLFlushedEnd;     ORIG(0x805FB4C8) // bytes [x, capacity) still need a cache flush
extern "C" { extern u32  sRendDLBytesLeft; }
u32  sRendDLBytesLeft;          ORIG(0x805FB4CC)
extern "C" { extern u8*  sRendDLCursor; }
u8*  sRendDLCursor;         ORIG(0x805FB4D0)
extern "C" { extern s32  sRendDeferSubmit; }
s32  sRendDeferSubmit;      ORIG(0x805FB4D4) // when set, finished DLs queue up instead of running
extern "C" { extern s32  sRendDeferHead; }
s32  sRendDeferHead;        ORIG(0x805FB4D8)
extern "C" { extern s32  sRendDeferCount; }
s32  sRendDeferCount;       ORIG(0x805FB4DC)
extern "C" { extern s32  sRendKeepDLs; }
s32  sRendKeepDLs;          ORIG(0x805FB4E0) // when set, finished DLs are not returned to the pool
extern "C" { extern s32  sRendKeptDLStart; }
s32  sRendKeptDLStart;           ORIG(0x805FB4E4)
extern "C" { extern s32  sRendKeptDLCount; }
s32  sRendKeptDLCount;      ORIG(0x805FB4E8)
extern "C" { extern s32  sRendDLBalance; }
s32  sRendDLBalance;        ORIG(0x805FB4EC)
extern "C" { extern s32  gRendFrameCount; }
s32  gRendFrameCount;           ORIG(0x805FB518)
extern "C" { extern s32  gRendFrameOpen; }
s32  gRendFrameOpen;           ORIG(0x805FB51C)

// 0x80148530

// - 0x80148558: fallbacks when the engine passes no callbacks.
static void* DefaultAlloc(u32 size, u32, int, const char*, u32) {
    return MEMAllocFromAllocator(&gSysMEM2Allocator, size);
}
static void  DefaultFree(void* ptr)                 { MEMFreeToAllocator(&gSysMEM2Allocator, ptr); }
static void* DefaultAllocTemp(u32 size)             { return malloc(size); }         // 0x80330D80
static void* DefaultRealloc(void* ptr, u32 size)    { return realloc(ptr, size); }   // 0x80330F50
static void  DefaultFreeAny(void* ptr)              { free(ptr); }                   // 0x80330E20

static EngineMemCallbacks sDefaultRendMem = {       ORIG(0x80376188)
    DefaultAlloc, DefaultFree, DefaultAllocTemp, DefaultRealloc, DefaultFreeAny,
};

static inline void NextDL(s32& index) {
    if (++index >= REND_DL_COUNT) index = 0;
}

// Submit every display list that was held back while sRendDeferSubmit was set.
static inline void RendFlushDeferred(void) {
    if (sRendDeferSubmit && !RendHasFreeDL() && sRendDeferSubmit) {
        RendThreadSync();
        while (sRendDeferCount > 0) {
            RendThreadSubmitDL(&sRendDLRecords[sRendDeferHead], sRendKeepDLs == 0);
            NextDL(sRendDeferHead);
            sRendDeferCount--;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
}

static inline void RendBeginDL(void) {
    RendWaitFreeDL();
    RendDLBegin(&sRendDLs[sRendCurDL], &sRendDLRecords[sRendCurDL]);
    sRendRecording = 1;
    sRendDLCapacity = sRendDLFlushedEnd = REND_DL_SIZE;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase(&sRendDLs[sRendCurDL]);
    sRendDLBalance--;
}

static inline void RendEndDL(void) {
    RendDLEnd(&sRendDLs[sRendCurDL]);
    u32 unflushed = REND_DL_SIZE - sRendDLFlushedEnd;
    if (unflushed != 0) DCFlushRange(RendDLGetBase(&sRendDLs[sRendCurDL]) + sRendDLFlushedEnd, unflushed);

    if (sRendDeferSubmit) sRendDeferCount++;
    else              RendThreadSubmitDL(&sRendDLRecords[sRendCurDL], sRendKeepDLs == 0);

    sRendRecording = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = sRendDLFlushedEnd = sRendDLBytesLeft = 0;
    if (sRendKeepDLs) sRendKeptDLCount++;
    NextDL(sRendCurDL);
}

// 0x8014DD84
static void RendDLPoolInit(void) {
    lbl_805FB4F8 = (void**)MemAllocSmall(0xFF * sizeof(void*));
    lbl_805FB4FC = (void**)MemAllocSmall(0xFF * sizeof(void*));
    for (int i = 0; i < 0xFF; i++) {
        lbl_805FB4F8[i] = MemAllocSmall(0x3FC);
        lbl_805FB4FC[i] = MemAllocSmall(0x3FC);
    }
    for (int i = 0; i < REND_DL_COUNT; i++) RendDLCreate(&sRendDLs[i], REND_DL_SIZE);

    sRendCurDL = sRendRecording = 0;
    sRendDLCapacity = sRendDLFlushedEnd = sRendDLBytesLeft = 0;
    sRendDeferSubmit = sRendDeferHead = sRendDeferCount = 0;
    sRendKeepDLs = sRendKeptDLStart = sRendKeptDLCount = sRendDLBalance = 0;
}

// 0x8014E664
extern "C" void RendInit(EngineMemCallbacks* mem) {
    gRendMem = mem ? mem : &sDefaultRendMem;
    VideoInit(&gVideo);
    RendThreadInit(&gVideo, 16);
    RendDLPoolInit();
    gRendFrameCount = 0;
    gRendFrameOpen = 0;

    // First display list: reset GX to known defaults and clear the 8 post-transform
    // texture matrices to identity.
    RendFlushDeferred();
    RendBeginDL();
    RendSetDefaultState();
    static const Mtx kIdentity = { {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0} };
    for (int i = 0; i < 8; i++) GXLoadTexMtxImm(kIdentity, GX_PTTEXMTX0 + i * 3, GX_MTX3x4);
    RendEndDL();

    RendInitTargets();
}
