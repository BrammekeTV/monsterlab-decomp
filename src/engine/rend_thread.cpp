// Render thread: consumes a 64-entry command ring filled by the game thread, kicks display
// lists to the GPU, flips frame buffers and paces frames on vertical retrace.
// Original: 0x8015E1E0 - 0x8015EB28 (auto_03_80156AAC_text.s)
#include "engine/rend.h"

extern "C" f32 __cvt_ull_flt(u64 v);   // 0x8032FA98 (compiler runtime: u64 -> float)

struct RendThreadCmd {
    s32   type;   // RendCmdType
    void* ptr;    // 0x04
    u32   arg;    // 0x08
};

// Render thread state block (0x8040AEA8).
struct RendThreadState {
    OSThread      thread;                              // 0x0000
    u8            stack[0x2000];                       // 0x0318
    RendThreadCmd queue[REND_CMD_QUEUE_LEN];           // 0x2318
    OSSemaphore   freeSlots;                           // 0x2618: free queue entries
    OSSemaphore   pending;                             // 0x2624: queued commands
    OSSemaphore   slotFreed;                           // 0x2630: pulsed whenever a command finishes
    OSSemaphore   vsync;                               // 0x263C: pulsed on every retrace
    OSSemaphore   freeDLs;                             // 0x2648: display-list buffers available
};
extern "C" { extern RendThreadState sRendThread; }
RendThreadState sRendThread;                          ORIG(0x8040AEA8)

extern "C" { extern s32    sRendQueueWrite; }
s32    sRendQueueWrite;                             ORIG(0x805FB560)
static s32    sRendQueueRead;                              ORIG(0x805FB564)
static s32    sRetracesSinceFlip;                      ORIG(0x805FB568)
static s32    sRetracesPerFrame;                       ORIG(0x805FB56C)
extern "C" { extern u32    sRendFrameTag; }
u32    sRendFrameTag;                               ORIG(0x805FB570) // last finished frame
extern "C" { extern u32    sRendShownFrameTag; }
u32    sRendShownFrameTag;                          ORIG(0x805FB574)
static OSTime sRendLastFrameTime;                          ORIG(0x805FB578)
extern "C" { extern f32    sDisplayFps; }
f32    sDisplayFps;                             ORIG(0x805FB580) // measured on retrace
static OSTime sGpuBusyTime;                            ORIG(0x805FB588)
extern "C" { extern f32    sGpuFps; }
f32    sGpuFps;                                 ORIG(0x805FB590) // 1 / GPU time per frame

static inline f32 TicksToHz(OSTime ticks) {
    return (f32)OS_TIMER_CLOCK / __cvt_ull_flt((u64)ticks);
}

static inline void QueuePush(s32 type, void* ptr, u32 arg) {
    RendThreadCmd* cmd = &sRendThread.queue[sRendQueueWrite];
    if (++sRendQueueWrite >= REND_CMD_QUEUE_LEN) sRendQueueWrite = 0;
    cmd->type = type;
    cmd->ptr  = ptr;
    cmd->arg  = arg;
}

// 0x8015E1E0
static void RendThreadMain(RendVideo* video) {
    BOOL quit = FALSE;
    while (!quit) {
        OSWaitSemaphore(&sRendThread.pending);
        RendThreadCmd* cmd = &sRendThread.queue[sRendQueueRead];
        if (++sRendQueueRead >= REND_CMD_QUEUE_LEN) sRendQueueRead = 0;

        switch (cmd->type) {
        case REND_CMD_RUN_DL:
            VideoRunDL(&gVideo, (RendDLRecord*)cmd->ptr);
            if (cmd->arg) OSSignalSemaphore(&sRendThread.freeDLs);
            break;
        case REND_CMD_WAIT_VSYNC:
            if (sRetracesSinceFlip < sRetracesPerFrame) {
                // Time spent waiting for retrace doesn't count as GPU time.
                sGpuBusyTime += OSGetTime();
                while (sRetracesSinceFlip < sRetracesPerFrame) OSWaitSemaphore(&sRendThread.vsync);
                sGpuBusyTime -= OSGetTime();
            }
            break;
        case REND_CMD_FLIP:
            VISetNextFrameBuffer(VideoGetFrameBuffer(&gVideo, cmd->arg));
            VIFlush();
            sRetracesSinceFlip = 0;
            break;
        case REND_CMD_FRAME_DONE:
            sRendFrameTag = cmd->arg;
            sGpuBusyTime += OSGetTime();
            sGpuFps = TicksToHz(sGpuBusyTime);
            break;
        case REND_CMD_TIMER_START:
            sGpuBusyTime = -OSGetTime();
            break;
        case REND_CMD_SET_INTERVAL:
            sRetracesPerFrame = cmd->arg;
            break;
        case REND_CMD_SET_BLACK:
            VISetBlack(cmd->arg == 0);
            VIFlush();
            break;
        case REND_CMD_QUIT:
            quit = TRUE;
            break;
        default:
            break;
        }

        OSSignalSemaphore(&sRendThread.freeSlots);
        if (OSGetSemaphoreCount(&sRendThread.slotFreed) <= 0) OSSignalSemaphore(&sRendThread.slotFreed);
    }
    (void)video;
}

// 0x8015E9D8
// Waits until the render thread is at most maxAhead frames behind `frame`. The first argument
// (the render-thread object in r3) is not used.
extern "C" void RendThread_WaitForFrame(void* unused, s32 frame, s32 maxAhead) {
    (void)unused;
    while (frame - (s32)sRendFrameTag > maxAhead) OSWaitSemaphore(&sRendThread.slotFreed);
}

// 0x8015E3E8
static void* RendThreadEntry(void* param) {
    RendThreadMain((RendVideo*)param);
    return NULL;
}

// 0x8015E40C
static void RendRetraceCallback(u32 retraceCount) {
    (void)retraceCount;
    if (sRendShownFrameTag != sRendFrameTag) {
        OSTime now = OSGetTime();
        sDisplayFps = TicksToHz(now - sRendLastFrameTime);
        sRendLastFrameTime = now;
        sRendShownFrameTag = sRendFrameTag;
    }
    sRetracesSinceFlip++;
    if (OSGetSemaphoreCount(&sRendThread.vsync) <= 0) OSSignalSemaphore(&sRendThread.vsync);
}

// 0x8015E4CC
extern "C" void RendThreadInit(RendVideo* video, s32 freeDLs) {
    sRendFrameTag = 0;
    sRetracesSinceFlip = 1;
    sRendQueueWrite = 0;
    sRendQueueRead = 0;
    sRetracesPerFrame = 1;
    sRendShownFrameTag = 0;
    sRendLastFrameTime = OSGetTime();
    sDisplayFps = 0.0f;
    sGpuBusyTime = 0;
    sGpuFps = 0.0f;

    OSInitSemaphore(&sRendThread.freeSlots, REND_CMD_QUEUE_LEN);
    OSInitSemaphore(&sRendThread.pending, 0);
    OSInitSemaphore(&sRendThread.slotFreed, 1);
    OSInitSemaphore(&sRendThread.vsync, 0);
    OSInitSemaphore(&sRendThread.freeDLs, freeDLs);

    VISetPostRetraceCallback(RendRetraceCallback);
    OSCreateThread(&sRendThread.thread, RendThreadEntry, video, sRendThread.stack + sizeof(sRendThread.stack),
                   sizeof(sRendThread.stack), 14, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&sRendThread.thread);
}

// 0x8015E5D0
extern "C" void RendThreadSubmitDL(RendDLRecord* rec, BOOL signalFree) {
    OSWaitSemaphore(&sRendThread.freeSlots);
    QueuePush(REND_CMD_RUN_DL, rec, signalFree);
    OSSignalSemaphore(&sRendThread.pending);
}

// 0x8015E838
// Queues "show a new picture every `retraces` retraces" (1 = full rate, 2 = half). The video
// pointer is not used. The original also stores whatever r7 holds in the command's pointer
// field (RendSetFlagA, the only caller, does not set it); the render thread ignores it.
extern "C" void RendQueue_SetRetraceRate(u8* video, s32 retraces) {
    (void)video;
    OSWaitSemaphore(&sRendThread.freeSlots);
    QueuePush(REND_CMD_SET_INTERVAL, NULL, (u32)retraces);
    OSSignalSemaphore(&sRendThread.pending);
}

// 0x8015E8B4
// Queues "screen on / off" (SetRenderEnabled is the only caller): 0 blanks the picture. As in
// RendQueue_SetRetraceRate the command's pointer field gets a leftover register in the original.
extern "C" void RendQueue_SetScreenOn(u8* video, s32 on) {
    (void)video;
    OSWaitSemaphore(&sRendThread.freeSlots);
    QueuePush(REND_CMD_SET_BLACK, NULL, (u32)on);
    OSSignalSemaphore(&sRendThread.pending);
}

// 0x8015E930
// Wait until the render thread has drained every queued command.
extern "C" void RendThreadSync(void) {
    while (OSGetSemaphoreCount(&sRendThread.freeSlots) < REND_CMD_QUEUE_LEN) OSWaitSemaphore(&sRendThread.slotFreed);

    OSWaitSemaphore(&sRendThread.freeSlots);
    QueuePush(REND_CMD_SYNC, &sRendThread, 0);   // original also stores &sRendThread as arg (unused)
    OSSignalSemaphore(&sRendThread.pending);

    while (OSGetSemaphoreCount(&sRendThread.freeSlots) < REND_CMD_QUEUE_LEN) OSWaitSemaphore(&sRendThread.slotFreed);
}

// 0x8015EA34
extern "C" void RendWaitFreeDL(void) {
    OSWaitSemaphore(&sRendThread.freeDLs);
}

// 0x8015EAF4
extern "C" BOOL RendHasFreeDL(void) {
    return OSGetSemaphoreCount(&sRendThread.freeDLs) > 0;
}
