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

u8*    StridedArray_GetAt(u8* list, s32 index);                               // 0x8019552C
s32   fn_8019555C(u8* list);                                          // 0x8019555C
s32   UIAnimTrack_SetValue(u8* dst, u8* src);                                  // 0x801AA730
void  UIAnimTrack_GetValue(u8* dst, u8* src);                                  // 0x801AA760
void  fn_801AA7D8(void* track, s32 loop, s32 rev, f32 pos);           // 0x801AA7D8
s32 fn_801AAF14(u8* self, f32 oldPos, f32 newPos, s32 loop, s32 rev);   // 0x801AAF14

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

// 0x801AB56C
// Advances a UI animation player by dt: moves the playhead (+0x24) by speed (+0x28), wraps it when the
// loop flag (+0x1C bit 0) is set or clamps it at the ends and reports the end. Pushes the new time to
// each of the five track slots (+0x4..+0x14); on a loop wrap restarts the tracks, and notifies the
// listener (+0x18) when the time changed. Returns 1 when a non-looping animation reached its end.
s32 fn_801AB56C(void* h, f32 dt) {
    u8* obj = (u8*)h;
    s32 wrapped = 0;
    s32 ended = 0;
    u32 flags = *(u32*)(obj + 0x1C);
    if (flags & 2) return 0;
    f32 speed = *(f32*)(obj + 0x28);
    s32 rev = speed < 0.0f;
    f32 oldPos = *(f32*)(obj + 0x24);
    s32 loop = flags & 1;
    f32 pos = oldPos + dt * speed;
    *(f32*)(obj + 0x24) = pos;
    if (pos < 0.0f || pos > *(f32*)(obj + 0x20)) {
        if (loop == 0) {
            ended = 1;
            if (rev == 0) {
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x20);
            } else {
                *(f32*)(obj + 0x24) = 0.0f;
            }
        } else {
            if (rev == 0) {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) - *(f32*)(obj + 0x20);
            } else {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) + *(f32*)(obj + 0x20);
            }
            if (*(u32*)(obj + 0x1C) & 4) {
                for (s32 i = 0; i < 5; i++) {
                    u8* slot = *(u8**)(obj + 4 + i * 4);
                    if (slot != NULL) {
                        u8* list = *(u8**)(slot + 4);
                        u8* last = StridedArray_GetAt(list, fn_8019555C(list) - 1);
                        u8* first = StridedArray_GetAt(*(u8**)(slot + 4), 0);
                        f32 v[4];
                        UIAnimTrack_GetValue((u8*)v, last);
                        UIAnimTrack_SetValue(first, (u8*)v);
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(obj + 4 + i * 4);
        if (slot != NULL) {
            if (wrapped != 0) {
                *(s32*)(slot + 0xC) = 0;
                *(s32*)(slot + 0x10) = 0;
            }
            fn_801AA7D8(slot, loop, rev, *(f32*)(obj + 0x24));
        }
    }
    if (oldPos != *(f32*)(obj + 0x24) && *(s32*)(obj + 0x18) != 0) {
        fn_801AAF14(*(u8**)(obj + 0x18), oldPos, *(f32*)(obj + 0x24), loop, rev);
    }
    return ended;
}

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
