#include "types.h"
#include "revolution.h"
#include <stdint.h>
#include "engine/math.h"
#include "engine/rend.h"
#include "system/sys.h"

extern "C" {
s32   DVDReadAsync(u8* fileInfo, void* addr, s32 len, s32 offset, void* cb, s32 prio);  // SDK

s32   DVDGetDriveStatus(void);                                                       // 0x8025394C

u32   OSGetBusClock(void);

void  OSSleepTicks(s32 hi, u32 lo);                                                   // 0x8023D3C8 (sleep ticks)

extern u8  gDiscAttentionCallback[];     // 0x805FB470 (function-pointer slot, called with 0 when the disc needs attention)

extern u8  gDvdReadPending[];     // 0x805FB47C (s32: async read pending)

extern u8  gDvdReadResult[];     // 0x805FB480 (s32: async read result)

extern u8      gDvdStreamReadBuffer[];             // 0x803F8240 (read buffer)

extern void*   gDvdStreamWindowOwner;               // 0x805FB478
}

// 0x80146800
extern "C" void DvdStream_SetErrorCallback(s32 a3) {
    *(s32*)gDiscAttentionCallback = a3;
}

// 0x80146B18
extern "C" void DvdStream_ReadCallback(s32 a3) {
    *(s32*)gDvdReadResult = a3;
    *(s32*)gDvdReadPending = 0;
}

extern "C" {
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

// 0x80146C44
// Cached file read window: returns a pointer into the buffer gDvdStreamReadBuffer for file offset arg1 (clamping
// *arg2 to what is cached), refilling a window of up to 0x8000 bytes via DvdStream_ReadBlocking when the offset is
// outside the cached range. Returns NULL (and sets *arg2 = 0) at/after the end or on a short read.
u8* DvdStream_GetWindow(u8* arg0, u32 arg1, s32* arg2) {
    if (*arg2 == 0) {
        return NULL;
    }
    if (gDvdStreamWindowOwner != (void*)arg0) {
        gDvdStreamWindowOwner = arg0;
        *(u32*)(arg0 + 0x48) = 0;
        *(u32*)(arg0 + 0x44) = 0;
    }
    u32 start = *(u32*)(arg0 + 0x48);
    u32 end = start + *(u32*)(arg0 + 0x44);
    if (arg1 >= start && arg1 < end) {
        s32 n = *arg2;
        u32 e = arg1 + n;
        if (e > end) {
            *arg2 = n - (e - end);
        }
        return gDvdStreamReadBuffer + (arg1 - start);
    }
    u32 limit = *(u32*)(arg0 + 0x3C);
    if (arg1 >= limit) {
        *(s32*)(arg0 + 0x50) = -1;
        *arg2 = 0;
        return NULL;
    }
    u32 len = ((limit - arg1) + 0x1F) & 0xFFFFFFE0u;
    *(u32*)(arg0 + 0x44) = len;
    if (len > 0x8000) {
        *(u32*)(arg0 + 0x44) = 0x8000;
    }
    u32 aligned = arg1 & 0xFFFFFFFCu;
    *(u32*)(arg0 + 0x48) = aligned;
    u32 got = DvdStream_ReadBlocking(arg0, gDvdStreamReadBuffer, *(u32*)(arg0 + 0x44), aligned);
    u32 want = *(u32*)(arg0 + 0x44);
    if (got != want) {
        *arg2 = 0;
        *(u32*)(arg0 + 0x44) = 0;
        *(s32*)(arg0 + 0x4C) = -1;
        return NULL;
    }
    if ((u32)*arg2 > want) {
        *arg2 = (s32)want;
    }
    return gDvdStreamReadBuffer;
}
}
