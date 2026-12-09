// Misc engine/audio/render helpers (batch miss82): tree free, audio shutdown, texture slot lookup,
// register-table updates and GX state/colour writers.
#include <stdint.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "system/sys.h"

extern "C" {

void   operator_delete(void* p);                                      // 0x801D426C

s32    DisplayList_BytesWritten(void* p);                                          // 0x8015BA30

void   fn_80142ED0(u8* base, s32 size);                               // 0x80142ED0

extern "C" u8      sRendDLs[];                 // 0x80401108 (display-list buffers, 0x94 bytes each)
extern u8      sRendDLRecords[];           // 0x80401ADC (display-list records, 0x14 bytes each)

extern void*   lbl_805FB488;               // 0x805FB488

extern s32     sRendCurDL;               // 0x805FB4BC (current display list)
extern s32     sRendRecording;               // 0x805FB4C0
extern s32     sRendDLCapacity;               // 0x805FB4C4
extern s32     sRendDLFlushedEnd;               // 0x805FB4C8
extern s32     sRendDLBytesLeft;               // 0x805FB4CC
extern u8*     sRendDLCursor;               // 0x805FB4D0
extern s32     sRendDeferSubmit;               // 0x805FB4D4
extern s32     sRendDeferHead;               // 0x805FB4D8
extern s32     sRendDeferCount;               // 0x805FB4DC
extern s32     sRendKeepDLs;               // 0x805FB4E0
extern s32     sRendKeptDLCount;               // 0x805FB4E8
extern s32     sRendDLBalance;               // 0x805FB4EC

}

extern "C" {

// 0x80147150
// Base destructor: when the object (arg0) is live (+4 set), clears +4, sets +8, and if its u16 at +0
// is nonzero removes it from the pointer list of lbl_805FB488 (entries at +0x20, count at +0xA0).
// Frees arg0 when arg1 > 0. Returns arg0.
u8* fn_80147150(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (*(s32*)(arg0 + 0x4) != 0) {
            u16 flag = *(u16*)(arg0 + 0x0);
            *(s32*)(arg0 + 0x4) = 0;
            *(s32*)(arg0 + 0x8) = 1;
            u32 present = (flag != 0);
            if (present) {
                u8* list = (u8*)lbl_805FB488;
                s32 found = 0;
                if (list != NULL) {
                    u32 n = *(u32*)(list + 0xA0);
                    u8* e = list;
                    for (u32 k = 0; k < n; k++, e += 4) {
                        if (*(u8**)(e + 0x20) == arg0) {
                            found = 1;
                            break;
                        }
                    }
                }
                present = (found != 0);
            }
            if (present) {
                u8* list = (u8*)lbl_805FB488;
                if (list != NULL) {
                    u32 n = *(u32*)(list + 0xA0);
                    u8* e = list;
                    u32 i = 0;
                    for (u32 k = 0; k < n; k++, e += 4, i++) {
                        if (*(u8**)(e + 0x20) == arg0) {
                            u8* slot = list + i * 4;
                            *(u8**)(slot + 0x20) = NULL;
                            *(u32*)(list + 0xA0) = *(u32*)(list + 0xA0) - 1;
                            u32 cnt;
                            while (cnt = *(u32*)(list + 0xA0), i < cnt) {
                                i++;
                                *(u8**)(slot + 0x20) = *(u8**)(slot + 0x24);
                                slot += 4;
                            }
                            *(u8**)(list + cnt * 4 + 0x20) = NULL;
                            break;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8014E3EC
// Reserves arg0 bytes (rounded up to 0x4000) in the current display list. If it does not fit, ends the
// list, flushes its unflushed tail, submits it (or queues it when deferring), advances to the next list
// slot and starts it; then records the new capacity/remaining counters.
void fn_8014E3EC(s32 arg0) {
    s32 size = (arg0 + 0x3FFF) & 0xFFFFC000;
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + size + 0x10C0 > sRendDLFlushedEnd) {
        RendDLEnd((RendDL*)(sRendDLs + sRendCurDL * 0x94));
        s32 rem = 0x24000 - sRendDLFlushedEnd;
        if (rem != 0) {
            fn_80142ED0(RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94)) + sRendDLFlushedEnd, rem);
        }
        if (sRendDeferSubmit != 0) {
            sRendDeferCount = sRendDeferCount + 1;
        } else {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14), sRendKeepDLs == 0);
        }
        sRendRecording = 0;
        sRendDLCursor = NULL;
        sRendDLCapacity = 0;
        sRendDLFlushedEnd = 0;
        sRendDLBytesLeft = 0;
        if (sRendKeepDLs != 0) {
            sRendKeptDLCount = sRendKeptDLCount + 1;
        }
        sRendCurDL = sRendCurDL + 1;
        if (sRendCurDL >= 0x11) {
            sRendCurDL = 0;
        }
        if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
            RendThreadSync();
            s32 head = sRendDeferHead;
            s32 count = sRendDeferCount;
            while (count > 0) {
                RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + head * 0x14), sRendKeepDLs == 0);
                head = sRendDeferHead + 1;
                sRendDeferHead = head;
                if (head >= 0x11) {
                    sRendDeferHead = 0;
                    head = 0;
                }
                count = sRendDeferCount - 1;
                sRendDeferCount = count;
            }
            sRendDeferSubmit = 0;
            sRendDeferHead = 0;
            sRendDeferCount = 0;
        }
        RendWaitFreeDL();
        RendDLBegin((RendDL*)(sRendDLs + sRendCurDL * 0x94), (RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14));
        sRendRecording = 1;
        sRendDLCapacity = 0x24000;
        sRendDLFlushedEnd = 0x24000;
        sRendDLBytesLeft = 0;
        sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94));
        s32 balance = sRendDLBalance;
        s32 left = 0x24000 - size;
        sRendDLBalance = balance - 1;
        sRendDLFlushedEnd = left;
        sRendDLCapacity = left;
        sRendDLBytesLeft = size;
    } else {
        s32 left = sRendDLFlushedEnd - size;
        sRendDLBytesLeft = size;
        sRendDLFlushedEnd = left;
        sRendDLCapacity = left;
    }
}

}  // extern "C"
