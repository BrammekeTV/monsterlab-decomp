// Render/DVD helpers: texture header setup, dispatch table add, render request ring, async read wait.
#include "types.h"
#include "revolution.h"

extern "C" {

s32   DVDReadAsync(u8* fileInfo, void* addr, s32 len, s32 offset, void* cb, s32 prio);  // SDK
s32   DVDGetDriveStatus(void);                                                       // 0x8025394C
u32   OSGetBusClock(void);
s32   OSSignalSemaphore(OSSemaphore* sem);
s32   OSWaitSemaphore(OSSemaphore* sem);
void  DvdStream_ReadCallback(s32 result);                                                       // 0x80146B18 (read-done callback)
void  fn_8015A5A4(u8* p, const char* name);                                          // 0x8015A5A4
void  OSSleepTicks(s32 hi, u32 lo);                                                   // 0x8023D3C8 (sleep ticks)

extern u8  gDiscAttentionCallback[];     // 0x805FB470 (function-pointer slot, called with 0 when the disc needs attention)
extern u8  gDvdReadPending[];     // 0x805FB47C (s32: async read pending)
extern u8  gDvdReadResult[];     // 0x805FB480 (s32: async read result)
extern s32 gDrawSyncCount;       // 0x805FB544 (dispatch table count)
extern u8  gDrawSyncKeys[];     // 0x805FB548 (dispatch table keys)
extern u8  gDrawSyncHandlers[];     // 0x8040AE88 (dispatch table handlers)
extern s32 sRendQueueWrite;       // 0x805FB560 (render request ring write index)
extern u8  sRendThread[];      // 0x8040AEA8

// 0x80146B28
// Starts an asynchronous DVD read (fileInfo, buf, size, offset) and blocks until DvdStream_ReadCallback reports
// completion, polling the drive status: a fatal error stops the wait, "no disc"/"wrong disc"/"retry"
// call the user callback in gDiscAttentionCallback, other states sleep 5 ms. Returns the read result, or 0 if
// the read could not be queued.
u32 DvdStream_ReadBlocking(u8* fileInfo, u8* buf, u32 size, u32 offset) {
    s32 waiting;
    *(s32*)gDvdReadPending = 1;
    *(s32*)gDvdReadResult = 0;
    if (DVDReadAsync(fileInfo, buf, (s32)size, (s32)offset, (void*)DvdStream_ReadCallback, 2) == 0) {
        return 0;
    }
    waiting = 1;
    while (*(s32*)gDvdReadPending == 1 && waiting != 0) {
        u32 idx = (u32)(DVDGetDriveStatus() + 1);
        if (idx <= 12) {
            switch (idx) {
            case 0:                       // fatal error: give up waiting
                waiting = 0;
                continue;
            case 1: case 2: case 3:       // ready / busy / waiting: just poll again
                continue;
            case 5: case 7: case 12: {    // no disc / wrong disc / retry: ask the user callback
                void* cb = *(void**)gDiscAttentionCallback;
                if (cb != NULL) {
                    ((void (*)(s32))cb)(0);
                }
                continue;
            }
            default:                      // 4, 6, 8..11: fall through to the delay
                break;
            }
        }
        {
            // OSMicrosecondsToTicks(5000)
            u64 ticks = (u64)(OSGetBusClock() / 4 / 125000) * 5000 / 8;
            OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
        }
    }
    return *(u32*)gDvdReadResult;
}
}  // extern "C"
