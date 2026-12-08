// Misc functions: renderer display-list ring helpers, GX BP/viewport setup, shader overlay
// resource teardown, and the overlay object factory.
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"

extern "C" {
void   fn_80142ED0(u8* base, s32 size);          // 0x80142ED0 (DCFlushRange)

void   fn_801697E0(u8* a, u8* b);                // 0x801697E0
void   fn_801698C0(u8* a, u8* b);                // 0x801698C0
void   fn_8016A2B8(u8* p);                       // 0x8016A2B8

s32    fn_80174C2C(u8* p);                       // 0x80174C2C
void   SgMem_Free4(void* p);                     // 0x80184268
void   fn_80185C94(void* p);                     // 0x80185C94
void   TextureRelease(void* tex);                // 0x80184028

extern "C" RendDL       sRendDLs[];          // 0x80401108 (display-list buffers)
extern RendDLRecord sRendDLRecords[];    // 0x80401ADC (submit records)
extern s32  gViewportIndex;              // 0x805FB4BC (display list being recorded)
extern s32  gViewportCount;              // 0x805FB4C0 (1 while recording)
extern s32  gFrameBudget;                // 0x805FB4C8 (bytes still needing a cache flush start here)
extern s32  sRendDLCapacity;                // 0x805FB4C4 (display-list capacity)
extern s32  sRendDLBytesLeft;                // 0x805FB4CC
extern u8*  sRendDLCursor;                // 0x805FB4D0 (display-list write cursor)
extern s32  sRendDeferSubmit;                // 0x805FB4D4 (defer-submit flag)
extern s32  sRendDeferHead;                // 0x805FB4D8 (defer queue head)
extern s32  sRendDeferCount;                // 0x805FB4DC (defer queue count)
extern s32  sRendKeepDLs;                // 0x805FB4E0 (keep-display-lists flag)
extern s32  lbl_805FB4E4;                // 0x805FB4E4 (kept display-list ring start)
extern s32  sRendKeptDLCount;                // 0x805FB4E8 (kept display-list count)
extern s32  sRendDLBalance;                // 0x805FB4EC (display-list balance)

extern u8   lbl_80348F38[];              // 0x80348F38 (shader overlay dispatch table)

extern u8*  gSgMem;                // 0x805FB608 (heap object: alloc fn at +0, free fn at +4)
}

typedef void  (*HeapFreeFn)(void* p, void* heap);
typedef void  (*OverlayFn)(void* p);

extern "C" {

// 0x8014E090
// Finishes the display list being recorded: flushes the unflushed tail, submits it (or queues
// it when submits are deferred), resets the recording state and advances to the next list.
void DisplayList_End(void) {
    RendDLEnd(&sRendDLs[gViewportIndex]);
    s32 unflushed = 0x24000 - gFrameBudget;
    if (unflushed != 0) {
        fn_80142ED0(RendDLGetBase(&sRendDLs[gViewportIndex]) + gFrameBudget, unflushed);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount = sRendDeferCount + 1;
    } else {
        RendThreadSubmitDL(&sRendDLRecords[gViewportIndex], sRendKeepDLs == 0);
    }
    gViewportCount = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    gFrameBudget = 0;
    sRendDLBytesLeft = 0;
    if (sRendKeepDLs != 0) {
        sRendKeptDLCount = sRendKeptDLCount + 1;
    }
    gViewportIndex = gViewportIndex + 1;
    if (gViewportIndex >= 0x11) {
        gViewportIndex = 0;
    }
}

// 0x8014E198
// Flushes any deferred display lists (when the free pool is empty), then starts recording the
// next display list.
void DisplayList_Begin(void) {
    if (sRendDeferSubmit != 0 && RendHasFreeDL() == 0 && sRendDeferSubmit != 0) {
        RendThreadSync();
        s32 head = sRendDeferHead;
        s32 count = sRendDeferCount;
        while (count > 0) {
            RendThreadSubmitDL(&sRendDLRecords[head], sRendKeepDLs == 0);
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
    RendDLBegin(&sRendDLs[gViewportIndex], &sRendDLRecords[gViewportIndex]);
    gViewportCount = 1;
    sRendDLCapacity = 0x24000;
    gFrameBudget = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase(&sRendDLs[gViewportIndex]);
    sRendDLBalance = sRendDLBalance - 1;
}

// 0x8014E2E4
// Drains the deferred display lists, then (when the balance is non-negative) resubmits the
// kept display lists in ring order.
void DisplayList_DrainDeferred(void) {
    if (sRendDeferSubmit != 0) {
        RendThreadSync();
        s32 head = sRendDeferHead;
        s32 count = sRendDeferCount;
        while (count > 0) {
            RendThreadSubmitDL(&sRendDLRecords[head], sRendKeepDLs == 0);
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
    if (sRendDLBalance >= 0) {
        for (s32 i = 0; i < sRendKeptDLCount; i++) {
            s32 idx = lbl_805FB4E4 + i;
            if (idx >= 0x11) idx -= 0x11;
            RendThreadSubmitDL(&sRendDLRecords[idx], 1);
        }
    }
}

// 0x801608C8
// Initialises 4 x 8 sixteen-byte-ish entries (stride 0x1C) with an index/link pattern, then
// resets the trailing fields at +0x36A / +0x380..+0x388.
void fn_801608C8(u8* arg0) {
    u8* p = arg0;
    s32 n = 0;
    for (s32 blk = 0; blk < 4; blk++) {
        for (s32 k = 0; k < 8; k++) {
            *(s32*)(p + k * 0x1C + 0x0) = (n + k) | 0x20;
            *(s16*)(p + k * 0x1C + 0x4) = 0;
            *(s16*)(p + k * 0x1C + 0x6) = (s16)(n + k + 1);
        }
        n += 8;
        p += 0xE0;
    }
    *(s16*)(arg0 + 0x36A) = -1;
    *(s32*)(arg0 + 0x380) = 0;
    *(s32*)(arg0 + 0x384) = 0;
    *(s32*)(arg0 + 0x388) = 0;
}

// 0x801732B0
// Destroys the object: detaches from its parent (+0xC), releases the per-slot resources
// (+0x64/+0x68/+0x74 pairs, +0x70 entries via fn_80174C2C), drops the +0x14 reference and
// frees the object through the heap.
void fn_801732B0(u8* arg0) {
    u8* p = *(u8**)(arg0 + 0xC);
    u8* parent = p != NULL ? p - 0x28 : NULL;
    if (parent != NULL) {
        fn_801698C0(parent, arg0);
    }
    if (*(u8**)(arg0 + 0x14) == NULL) {
        u8* q = arg0;
        for (s32 i = 0; i < *(s32*)(arg0 + 0x6C); i++) {
            fn_80185C94(*(void**)(q + 0x74));
            q += 8;
        }
        if (*(void**)(arg0 + 0x68) != NULL) {
            SgMem_Free4(*(void**)(arg0 + 0x68));
        }
        if (*(void**)(arg0 + 0x64) != NULL) {
            fn_80185C94(*(void**)(arg0 + 0x64));
        }
    }
    u8* q = arg0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x6C); i++) {
        fn_80174C2C(*(u8**)(q + 0x70));
        *(void**)(q + 0x70) = NULL;
        (*(HeapFreeFn*)(gSgMem + 4))(*(void**)(q + 0x74), gSgMem);
        *(void**)(q + 0x74) = NULL;
        q += 8;
    }
    u8* ref = *(u8**)(arg0 + 0x14);
    if (ref != NULL) {
        s32 cnt = *(s32*)(ref + 0x10) - 1;
        *(s32*)(ref + 0x10) = cnt;
        if (cnt <= 0 && cnt == 0) fn_801732B0(ref);
    }
    *(s32*)(arg0 + 0x64) = 0;
    *(s32*)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    (*(HeapFreeFn*)(gSgMem + 4))(arg0, gSgMem);
}

// 0x80174C2C
// Drops one reference; at zero tears the object down (textures, buffers, sub-objects, the
// type dispatch entry's release hook) and frees it. Returns 0 while references remain, 1 once
// the count reached zero or below.
s32 fn_80174C2C(u8* arg0) {
    s32 refs = *(s32*)(arg0 + 0x4) - 1;
    *(s32*)(arg0 + 0x4) = refs;
    if (refs > 0) {
        return 0;
    }
    if (refs == 0) {
        u8* link = *(u8**)(arg0 + 0x18);
        u8* owner = link != NULL ? link - 0x10 : NULL;
        if (owner != NULL) {
            fn_801697E0(owner, arg0);
        }
        u8* slot = arg0;
        for (s32 i = 0; i < 8; i++) {
            u8* tex = *(u8**)(slot + 0x1C);
            if (tex != NULL) {
                s32 cnt = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = cnt;
                if (cnt <= 0 && cnt == 0) TextureRelease(tex);
                *(void**)(slot + 0x1C) = NULL;
            }
            void* buf = *(void**)(slot + 0x3C);
            if (buf != NULL) {
                (*(HeapFreeFn*)(gSgMem + 4))(buf, gSgMem);
                *(void**)(slot + 0x3C) = NULL;
            }
            u8* sub = *(u8**)(slot + 0x5C);
            if (sub != NULL) {
                u8* res = *(u8**)(sub + 0x14);
                if (res != NULL) {
                    s32 cnt = *(s32*)(res + 0x10) - 1;
                    *(s32*)(res + 0x10) = cnt;
                    if (cnt <= 0 && cnt == 0) fn_8016A2B8(res);
                    *(void**)(sub + 0x14) = NULL;
                }
                *(s32*)(sub + 0x0) = 0;
                (*(HeapFreeFn*)(gSgMem + 4))(sub, gSgMem);
                *(void**)(slot + 0x5C) = NULL;
            }
            slot += 4;
        }
        u8* sub = *(u8**)(arg0 + 0x7C);
        if (sub != NULL) {
            u8* res = *(u8**)(sub + 0x14);
            if (res != NULL) {
                s32 cnt = *(s32*)(res + 0x10) - 1;
                *(s32*)(res + 0x10) = cnt;
                if (cnt <= 0 && cnt == 0) fn_8016A2B8(res);
                *(void**)(sub + 0x14) = NULL;
            }
            *(s32*)(sub + 0x0) = 0;
            (*(HeapFreeFn*)(gSgMem + 4))(sub, gSgMem);
            *(void**)(arg0 + 0x7C) = NULL;
        }
        (*(OverlayFn*)(lbl_80348F38 + *(u8*)(arg0 + 0xC) * 4 + 0x18))(*(void**)(arg0 + 0x8));
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0x0) = 0;
        (*(HeapFreeFn*)(gSgMem + 4))(arg0, gSgMem);
    }
    return 1;
}

}  // extern "C"
