// Misc engine/audio/render helpers (batch miss82): tree free, audio shutdown, texture slot lookup,
// register-table updates and GX state/colour writers.
#include <stdint.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "system/sys.h"

extern "C" {
void   NodePool_FreeItem(void* list, void* item);                           // 0x801EBA20
void   fn_80203DE8(u8* audio, u8* state);                             // 0x80203DE8
void   AXFreeVoice(u8* voice);                                   // 0x80257FA8
void   AXARTRemoveSound(u8* p);                                            // 0x80264420

void   operator_delete(void* p);                                      // 0x801D426C

s32    DisplayList_BytesWritten(void* p);                                          // 0x8015BA30

void   fn_80142ED0(u8* base, s32 size);                               // 0x80142ED0

extern u8      gAudio[];

extern "C" u8      sRendDLs[];                 // 0x80401108 (display-list buffers, 0x94 bytes each)
extern u8      sRendDLRecords[];           // 0x80401ADC (display-list records, 0x14 bytes each)
extern u8      gMusicStreamBlocks[];             // 0x8051DAD0 (audio state block)
extern u8      gVoiceSlots[];             // 0x8051E6A8 (audio stream block)

extern u8      lbl_805F98C0;               // 0x805F98C0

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

extern s32     gAudioBusy;               // 0x805FBAE0
extern s32     gDspDataAligned[2];            // 0x805FBB80
extern u8*     gDspDataRaw[2];            // 0x805FBB88
extern s32     lbl_805FBB90;               // 0x805FBB90

}

extern "C" {

// 0x801BF398
// Frees a 6-ary tree four levels deep: each node's slots (+4, 6 pointers) are walked recursively,
// and every node is then released through NodePool_FreeItem on the list at (*node + 0x68).
void LightningTree_Free(u8* arg0, u8* arg1) {
    if (arg1 != NULL) {
        u8* p1 = arg1;
        for (s32 i1 = 0; i1 < 6; i1++, p1 += 4) {
            u8* n1 = *(u8**)(p1 + 4);
            if (n1 != NULL) {
                u8* p2 = n1;
                for (s32 i2 = 0; i2 < 6; i2++, p2 += 4) {
                    u8* n2 = *(u8**)(p2 + 4);
                    if (n2 != NULL) {
                        u8* p3 = n2;
                        for (s32 i3 = 0; i3 < 6; i3++, p3 += 4) {
                            u8* n3 = *(u8**)(p3 + 4);
                            if (n3 != NULL) {
                                u8* p4 = n3;
                                for (s32 i4 = 0; i4 < 6; i4++, p4 += 4) {
                                    u8* leaf = *(u8**)(p4 + 4);
                                    if (leaf != NULL) {
                                        LightningTree_Free(arg0, leaf);
                                    }
                                }
                                NodePool_FreeItem(*(void**)(*(u8**)n3 + 0x68), n3);
                            }
                        }
                        NodePool_FreeItem(*(void**)(*(u8**)n2 + 0x68), n2);
                    }
                }
                NodePool_FreeItem(*(void**)(*(u8**)n1 + 0x68), n1);
            }
        }
        NodePool_FreeItem(*(void**)(*(u8**)arg1 + 0x68), arg1);
    }
}

// 0x801FD730
// Audio shutdown: clears two flag bytes on arg0, waits for pending audio work, then stops and frees
// both streams (channels 0 and 1) with the busy flag gAudioBusy raised.
void AudioStreams_Shutdown(u8* arg0) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0x28) = 0;
    gAudioBusy = saved;
    if (lbl_805F98C0 != 0 && *(s32*)(gMusicStreamBlocks + 0xB4) != 0) {
        fn_80203DE8(gAudio, gMusicStreamBlocks);
        while (*(volatile s32*)(gMusicStreamBlocks + 0xB4) != 0) {
            WAIT_FOR_INTERRUPT();
        }
    }
    s32 saved2 = gAudioBusy;
    gAudioBusy = 1;
    if (gDspDataAligned[0] != 0) {
        if (*(s32*)(gVoiceSlots + 0x0) != 0) {
            if (*(u8*)(gVoiceSlots + 0xFE) != 0) {
                AXARTRemoveSound(gVoiceSlots + 0x10);
            }
            *(s32*)(gMusicStreamBlocks + 0x8C) = 0;
            AXFreeVoice(*(u8**)(gVoiceSlots + 0x0));
            *(s32*)(gVoiceSlots + 0x0) = 0;
            *(s32*)(gVoiceSlots + 0x4) = 0;
        }
        if (gDspDataRaw[0] != NULL) {
            MEMFreeToAllocator(&gSysAllocator, gDspDataRaw[0]);
        }
        gDspDataAligned[0] = 0;
        gDspDataRaw[0] = NULL;
        *(s32*)(gMusicStreamBlocks + 0x94) = 0;
    }
    if (gDspDataAligned[1] != 0) {
        if (*(s32*)(gVoiceSlots + 0x114) != 0) {
            if (*(u8*)(gVoiceSlots + 0x212) != 0) {
                AXARTRemoveSound(gVoiceSlots + 0x124);
            }
            *(s32*)(gMusicStreamBlocks + 0x90) = 0;
            AXFreeVoice(*(u8**)(gVoiceSlots + 0x114));
            *(s32*)(gVoiceSlots + 0x114) = 0;
            *(s32*)(gVoiceSlots + 0x118) = 0;
        }
        if (gDspDataRaw[1] != NULL) {
            MEMFreeToAllocator(&gSysAllocator, gDspDataRaw[1]);
        }
        gDspDataAligned[1] = 0;
        gDspDataRaw[1] = NULL;
        *(s32*)(gMusicStreamBlocks + 0x98) = 0;
    }
    gAudioBusy = saved2;
    lbl_805FBB90 = 0;
}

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
