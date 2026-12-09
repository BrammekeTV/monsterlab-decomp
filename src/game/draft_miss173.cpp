// Mixed batch: Brain head movement callbacks, catch mini-game lane spawner, FireShot / FireWarningShot /
// FrameFxRippleAtChild script callbacks, UI anim player helpers, archive stream pump and a GX state setup.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {

}

extern "C" {

s32   AsyncFile_QueueRead(u8* obj, s32 a, u8* buf, u32 size, s32 b);          // 0x801E4FE0
BOOL  AsyncFile_IsRequestDone(u8* obj, u32* handle);                              // 0x801E51AC
s32   Zlib_InflateOnce(u8* p);                                             // 0x801E6EB8
s32   Zlib_InflateStep(u8* p);                                             // 0x801E6F08
s32   fn_801E6F78(u8* p);                                             // 0x801E6F78

s32   OSIsThreadTerminated(OSThread* t);                                       // 0x8023C168
void  OSSleepTicks(s32 hi, u32 lo);                                    // 0x8023D3C8

extern u8  gAsyncFileQueue[];          // 0x8048A8B4 (archive handle table)
extern u8  gSirLoaderThreadBlock[];          // 0x8048A8E0 (thread block: thread at +0x4A0, stack at +0x7C8, buffer at +0x27E0)

extern u8  gZlibStreamActive[];          // 0x805FB8C8 (zlib stream-active flag byte)

}

extern "C" {

// 0x801E6FAC
// Pumps one streamed archive read. Types 1 and 2 run a worker thread (copy / inflate); otherwise
// the request is fed through the handle table: when the handle (+0x50) is ready for the first time
// the buffer is set up and a streamed-inflate thread started, when the thread finishes the next chunk
// is queued. With `wait` set the call blocks (sleeping 100 ms steps) until the worker is done.
// Returns 1 when the request is complete, 0 while it is still running.
s32 SirLoader_PumpRead(u8* p, s32 wait, f32 t) {
    (void)t;
    u8* blk = gSirLoaderThreadBlock;
    if (*(s32*)(p + 4) == 0) return 1;
    s32 mode = *(s32*)p;
    if (mode == 2 || mode == 1) {
        if (*(s32*)p == 1 && *(void**)(p + 0x84) == NULL) {
            OSThread* th = (OSThread*)(blk + 0x10 + 0x490);
            *(OSThread**)(p + 0x84) = th;
            OSCreateThread(th, (OSThreadFunc)fn_801E6F78, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(th);
        }
        if (*(s32*)p == 2 && *(void**)(p + 0x84) == NULL) {
            OSThread* th = (OSThread*)(blk + 0x10 + 0x490);
            *(OSThread**)(p + 0x84) = th;
            OSCreateThread(th, (OSThreadFunc)Zlib_InflateOnce, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(th);
        }
        OSThread* th = *(OSThread**)(p + 0x84);
        if (th != NULL) {
            if (wait != 0) {
                while (OSIsThreadTerminated(th) == 0) {
                    u64 ticks = (u64)(OSGetBusClock() / 4 / 1000) * 100;
                    OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
                }
            }
            if (OSIsThreadTerminated(*(OSThread**)(p + 0x84)) != 0) {
                *(void**)(p + 0x84) = NULL;
                return 1;
            }
            return 0;
        }
    }
    if (*(s32*)(p + 0x44) == 0) {
        u32 h = *(u32*)(p + 0x50);
        if (AsyncFile_IsRequestDone(gAsyncFileQueue, &h) != 0 && *(s32*)p == 0) return 1;
        return 0;
    }
    OSThread* th = *(OSThread**)(p + 0x84);
    if (th == NULL) {
        if (*(void**)(p + 0x78) == NULL && *(s32*)(p + 0x14) == 0) {
            u32 limit = *(u32*)(p + 0x60);
            u32 off = *(u32*)(p + 0x7C);
            u32 len = off < limit ? off : limit;
            u8* buf = blk + 0x27E0;
            buf[off] = 0xA5;
            buf[off + 1] = 0xA6;
            buf[off + 2] = 0xA7;
            buf[off + 3] = 0xA8;
            gZlibStreamActive[0] = 1;
            buf[off + 4] = 0xA9;
            *(u8**)(p + 0x78) = buf;
            *(s32*)(p + 0x50) = AsyncFile_QueueRead(gAsyncFileQueue, *(s32*)(p + 0x54), buf, (len + 0x1F) & 0xFFFFFFE0u,
                                             *(s32*)(p + 0x68));
        }
        u32 h = *(u32*)(p + 0x50);
        if (AsyncFile_IsRequestDone(gAsyncFileQueue, &h) != 0) {
            u32 n = *(u32*)(p + 0x7C);
            u32 rem = *(u32*)(p + 0x60) - *(u32*)(p + 0x14);
            *(u8**)(p + 0xC) = *(u8**)(p + 0x78);
            if (!(n < rem)) n = rem;
            OSThread* nt = (OSThread*)(blk + 0x10 + 0x490);
            *(u32*)(p + 0x10) = n;
            *(s32*)(p + 0x1C) = *(s32*)(p + 0x64) - *(s32*)(p + 0x20);
            *(OSThread**)(p + 0x84) = nt;
            OSCreateThread(nt, (OSThreadFunc)Zlib_InflateStep, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(nt);
        }
        return 0;
    }
    if (wait != 0) {
        while (OSIsThreadTerminated(th) == 0) {
            u64 ticks = (u64)(OSGetBusClock() / 4 / 1000) * 100;
            OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
        }
    }
    if (OSIsThreadTerminated(*(OSThread**)(p + 0x84)) != 0) {
        *(void**)(p + 0x84) = NULL;
        if (*(void**)(p + 0x78) == NULL) return 1;
        u32 n = *(u32*)(p + 0x7C);
        u32 rem = *(u32*)(p + 0x60) - *(u32*)(p + 0x14);
        if (!(n < rem)) n = rem;
        *(s32*)(p + 0x50) = AsyncFile_QueueRead(gAsyncFileQueue, *(s32*)(p + 0x54), *(u8**)(p + 0x78), (n + 0x1F) & 0xFFFFFFE0u,
                                         *(s32*)(p + 0x68) + (s32)(*(u32*)(p + 0x14) >> 11));
    }
    return 0;
}

}  // extern "C"

extern "C" {

}  // extern "C"
