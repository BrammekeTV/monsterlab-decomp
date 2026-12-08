#include <stdint.h>
#include "types.h"
#include "revolution.h"
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "engine/math.h"
#include "game/part.h"
#include "engine/view.h"
#include "game/character.h"
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" u8* gGlobalSettings;     // 0x805FB7A4 (pointer to the settings block)

extern "C" {
s32   HeapInit(u8* arg0, u8* arg1, u32 arg2);                // 0x801EF8DC

extern u8  gMainHeap[];     // 0x8047CAC0 (main heap; second heap at +0x394)

extern s32* gPoolAllocBytes;      // 0x805FB798 (per-pool requested byte counters)

extern s32* lbl_805FB79C;      // 0x805FB79C (per-pool allocation counters)

extern s32* lbl_805FB7A0;      // 0x805FB7A0

extern u8  sMemPoolObj[];     // 0x805FB7A8 (+0 MEM2 heap base, +4 second heap enabled)

void   SysInit(void);

void*  SysAllocMEM2Block(u32 size);                              // 0x801FAEB0

void*  fn_801EEB20(u8* heap, u32 size);                          // 0x801EEB20 (heap alloc)

void*  fn_80330D80(s32 size);                                    // 0x80330D80 (malloc)

extern u32  gAllocCountHi;            // 0x805FB7B0 (alloc count, high word)

extern u32  gAllocCountLo;            // 0x805FB7B4 (alloc count, low word)

extern u32  gAllocBytesHi;            // 0x805FB7C0 (alloc bytes, high word)

extern u32  gAllocBytesLo;            // 0x805FB7C4 (alloc bytes, low word)

s32    ZoneMemory_ContainsAddress(u8* p, s32 a, s32* out);                           // 0x801088F0

void   fn_801EF070(u8* heap, void* p);                                // 0x801EF070

void*  Heap_Realloc(u8* heap, u8* p, u32 size);                        // 0x801EF484

extern u8* gMemPools;                 // 0x803C7404 (allocation pool table, 0x20 bytes each)

extern "C" s32 gCurrentMemPool;                 // 0x805F95F8 (current allocation pool index, -1 = main heap)

extern u8  gGameRunning;                 // 0x805FB211

extern u32 gAllocCallsHi;                 // 0x805FB7D0 (alloc call counter, high word)

extern u32 gAllocCallsLo;                 // 0x805FB7D4 (alloc call counter, low word)

extern u8  lbl_805FB7E1[];               // 0x805FB7E1 (nonzero: allocation disabled)

extern s32  gFreeCountHi;              // 0x805FB7B8 (free count, high word)

extern s32  gFreeCountLo;              // 0x805FB7BC (free count, low word)

void BufferFree(void* p);                   // 0x801D4980

void* MemAllocDefault(u32 size);  // 0x801D4650
}

// 64-bit counter kept as two big-endian words (hi, lo): *hi:*lo += v.
static inline void Add64(u32* hi, u32* lo, u32 v) {
    u32 old = *lo;
    u32 nw = old + v;
    *lo = nw;
    *hi += (nw < old);
}

// Bump-allocates size bytes (16-byte aligned) from an allocation pool; falls back to a fresh
// block from the default allocator when the pool is full. Pool: +0xC cursor, +0x10 end,
// +0x14 bytes used, +0x18 allocation count, +0x1C overflow bytes.
static inline void* PoolAlloc(u8* pool, u32 size) {
    u32 end = *(u32*)(pool + 0x10);
    u32 cur = *(u32*)(pool + 0xC);
    u32 aligned = (cur + 0xF) & ~0xFu;
    u32 newCur = aligned + size;
    uintptr_t result;
    if (cur < end - 1 && newCur < end) {
        result = aligned;
    } else {
        s32 n = (s32)(size + (aligned - cur));
        s32 m = (s32)((size + 0x10) & ~0xFu);
        *(s32*)(pool + 0x1C) += n;
        if (m > n) n = m;
        result = ((uintptr_t)MemAllocDefault((u32)n) + 0xF) & ~(uintptr_t)0xF;
    }
    *(s32*)(pool + 0x14) += (s32)(aligned - cur);
    *(u32*)(pool + 0xC) = newCur;
    *(s32*)(pool + 0x18) += 1;
    return (void*)result;
}

// The heap record (main or second heap) whose block range contains p, or NULL.
static u8* HeapOf(u8* p) {
    if ((uintptr_t)p >= (uintptr_t)*(u8**)(gMainHeap + 0x37C) - 0x10 &&
        (uintptr_t)p < (uintptr_t)*(u8**)(gMainHeap + 0x384)) {
        return gMainHeap;
    }
    if (*(s32*)(sMemPoolObj + 4) != 0) {
        if ((uintptr_t)p >= (uintptr_t)*(u8**)(gMainHeap + 0x710) - 0x10 &&
            (uintptr_t)p < (uintptr_t)*(u8**)(gMainHeap + 0x718)) {
            return gMainHeap + 0x394;
        }
    }
    return NULL;
}

extern "C" {
// 0x801D2C00
// Stores the settings block, allocates the three per-pool counter tables (sum of the pool counts
// + 1 entries each) and sets up the second heap from the end of MEM2 up to the settings-derived
// start address.
void MemPools_Init(u8* arg0) {
    gGlobalSettings = arg0;
    u8* s = arg0;
    s32 pools = *(s32*)(s + 0x74) + *(s32*)(s + 0x70) + *(s32*)(s + 0x98) + *(s32*)(s + 0x8C) +
                *(s32*)(s + 0x7C) + *(s32*)(s + 0x94) + *(s32*)(s + 0x90) + *(s32*)(s + 0x88) +
                *(s32*)(s + 0x84) + *(s32*)(s + 0x68) + *(s32*)(s + 0x80) + *(s32*)(s + 0x78) +
                *(s32*)(s + 0x6C);
    lbl_805FB79C = (s32*)MemAllocDefault((u32)((pools + 1) * 4));
    s = gGlobalSettings;
    pools = *(s32*)(s + 0x74) + *(s32*)(s + 0x70) + *(s32*)(s + 0x98) + *(s32*)(s + 0x8C) +
            *(s32*)(s + 0x7C) + *(s32*)(s + 0x94) + *(s32*)(s + 0x90) + *(s32*)(s + 0x88) +
            *(s32*)(s + 0x84) + *(s32*)(s + 0x68) + *(s32*)(s + 0x80) + *(s32*)(s + 0x78) +
            *(s32*)(s + 0x6C);
    gPoolAllocBytes = (s32*)MemAllocDefault((u32)((pools + 1) * 4));
    s = gGlobalSettings;
    pools = *(s32*)(s + 0x74) + *(s32*)(s + 0x70) + *(s32*)(s + 0x98) + *(s32*)(s + 0x8C) +
            *(s32*)(s + 0x7C) + *(s32*)(s + 0x94) + *(s32*)(s + 0x90) + *(s32*)(s + 0x88) +
            *(s32*)(s + 0x84) + *(s32*)(s + 0x68) + *(s32*)(s + 0x80) + *(s32*)(s + 0x78) +
            *(s32*)(s + 0x6C);
    lbl_805FB7A0 = (s32*)MemAllocDefault((u32)((pools + 1) * 4));

    s = gGlobalSettings;
    u8* end = *(u8**)sMemPoolObj + 0x3380000;
    u32 total = (u32)(*(s32*)(s + 0x0) + *(s32*)(s + 0x4) + *(s32*)(s + 0x34) * *(s32*)(s + 0x8) +
                      (*(s32*)(s + 0x38) - 1) * *(s32*)(s + 0xC) +
                      (*(s32*)(s + 0x3C) - 1) * *(s32*)(s + 0x10) +
                      (*(s32*)(s + 0x40) - 1) * *(s32*)(s + 0x14) +
                      (*(s32*)(s + 0x44) - 1) * *(s32*)(s + 0x18) +
                      (*(s32*)(s + 0x48) - 1) * *(s32*)(s + 0x1C) +
                      *(s32*)(s + 0x4C) * *(s32*)(s + 0x20) + *(s32*)(s + 0x50) * *(s32*)(s + 0x24) +
                      *(s32*)(s + 0x58) * *(s32*)(s + 0x28) + *(s32*)(s + 0x64) * *(s32*)(s + 0x2C));
    u8* start = (u8*)0x90400000 + total;
    if (end >= start) {
        if (end == start) {
            *(s32*)(sMemPoolObj + 4) = 0;
            return;
        }
        // The original stores the start address; readers only test the slot for non-zero.
        *(s32*)(sMemPoolObj + 4) = 1;
        HeapInit(gMainHeap + 0x394, start, (u32)(end - start));
    }
}

// 0x801D2E9C
// Frees the three per-pool counter arrays and the global settings block (each through the counted
// heap free), then clears all four pointers.
void MemPools_Shutdown(void) {
    if (lbl_805FB79C != NULL) BufferFree(lbl_805FB79C);
    if (gPoolAllocBytes != NULL) BufferFree(gPoolAllocBytes);
    if (lbl_805FB7A0 != NULL) BufferFree(lbl_805FB7A0);
    u8* settings = gGlobalSettings;
    lbl_805FB7A0 = NULL;
    gPoolAllocBytes = NULL;
    lbl_805FB79C = NULL;
    if (settings != NULL) BufferFree(settings);
    gGlobalSettings = NULL;
}

// 0x801D40E0
// Allocates size bytes: before the heaps exist it sets up the MEM2 heap and falls back to malloc;
// otherwise counts the allocation and allocates from the main heap, then the second heap.
void* MemAllocCounted(s32 size) {
    if (*(void**)sMemPoolObj == NULL) {
        SysInit();
        if (*(void**)sMemPoolObj == NULL) {
            void* base = SysAllocMEM2Block(0x03380000);
            *(void**)sMemPoolObj = base;
            HeapInit((u8*)gMainHeap, (u8*)base, (u32)((u8*)0x90400000 - (u8*)base));
        }
        return fn_80330D80(size);
    }
    Add64(&gAllocCountHi, &gAllocCountLo, 1);
    Add64(&gAllocBytesHi, &gAllocBytesLo, (u32)size);
    void* r = fn_801EEB20(gMainHeap, (u32)size);
    if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = fn_801EEB20(gMainHeap + 0x394, (u32)size);
    return r;
}

// 0x801D4340
// Small-block free: bumps the 64-bit free count, ignores NULL, and releases p to whichever pool
// (primary, or spare at +0x394 when enabled) owns the address range.
void MemFreeSmall(void* p) {
    u32 cntLo = (u32)gFreeCountLo;
    u32 cntHi = (u32)gFreeCountHi;
    u32 newLo = cntLo + 1;
    gFreeCountLo = (s32)newLo;
    gFreeCountHi = (s32)(cntHi + (newLo < cntLo ? 1u : 0u));
    if (p == NULL) return;
    u8* a = (u8*)p;
    if (a >= *(u8**)(gMainHeap + 0x37C) - 0x10 && a < *(u8**)(gMainHeap + 0x384)) {
        fn_801EF070(gMainHeap, p);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) == 0) return;
    if (a >= *(u8**)(gMainHeap + 0x710) - 0x10 && a < *(u8**)(gMainHeap + 0x718)) {
        fn_801EF070(gMainHeap + 0x394, p);
    }
}

// 0x801D4650
// Allocates size bytes from the main heap (then the second heap), counts the allocation, and
// fills the block with the 0x7F800001 debug pattern.
void* MemAllocDefault(u32 size) {
    void* r = fn_801EEB20(gMainHeap, size);
    if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = fn_801EEB20(gMainHeap + 0x394, size);
    Add64(&gAllocCountHi, &gAllocCountLo, 1);
    Add64(&gAllocBytesHi, &gAllocBytesLo, size);
    if (r != NULL && size >= 4) {
        u32 n = size >> 2;
        for (u32 i = 0; i < n; i++) ((u32*)r)[i] = 0x7F800001;
    }
    return r;
}

// 0x801D4790
// Heap-ownership check for pointer p: 1 when the block lies in the tracked heap (and bumps the
// per-pool counter when pool tracking is on), 0 when it lies in one of the small-block pools.
s32 MemOwnsPointer(u8* p) {
    s32 slot = 0;
    s32 inRange = 0;
    s32 other = 0;

    if (gGlobalSettings == NULL) {
        if (p != NULL && p >= *(u8**)(gMainHeap + 0x37C) - 0x10 && p < *(u8**)(gMainHeap + 0x384)) {
            inRange = 1;
        }
        if (inRange != 0) {
            return 0;
        }
        if (*(s32*)(sMemPoolObj + 4) != 0) {
            if (p != NULL) {
                other = 0;
                if (p >= *(u8**)(gMainHeap + 0x710) - 0x10 && p < *(u8**)(gMainHeap + 0x718)) {
                    other = 1;
                }
            } else {
                other = 0;
            }
            if (other != 0) {
                return 0;
            }
        }
        return 1;
    }
    if ((u32)(ScriptValue)p >= 0x90400000u &&
        (u32)(ScriptValue)p <= (u32)(*(s32*)gGlobalSettings + 0x90400000)) {
        inRange = 1;
    }
    if (inRange != 0) {
        return 1;
    }
    if ((u32)(ScriptValue)p >= 0x90400000u &&
        (u32)(ScriptValue)p <= (u32)(*(s32*)(gGlobalSettings + 0x30) + 0x90400000)) {
        other = 1;
    }
    if (other != 0 && gGameRunning == 0) {
        return 1;
    }
    if (ZoneMemory_ContainsAddress(p, -1, &slot) != 0) {
        if (gGameRunning != 0) {
            if (gCurrentMemPool >= 0 && ZoneMemory_ContainsAddress(p, gCurrentMemPool, NULL) != 0) {
                lbl_805FB7A0[slot] = lbl_805FB7A0[slot] + 1;
                return 1;
            }
            ZoneMemory_ContainsAddress(p, 0, NULL);
            lbl_805FB7A0[slot] = lbl_805FB7A0[slot] + 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

// 0x801D4D30
// Reallocates: always a new block of `size` bytes with the old contents copied over (the old block is
// not freed here). Blocks inside the two fixed memory windows (starting at 0x90400000) and blocks of
// the active pool are bump-allocated from their pool; everything else comes from the main heap
// (fn_801EEB20) with a fallback to the second heap, whose old block is released again.
void* MemRealloc(void* ptr, u32 size, u32 flags) {
    u8* p = (u8*)ptr;
    (void)flags;
    void* res = NULL;
    BOOL inWindow = 0;
    if ((uintptr_t)p >= 0x90400000u &&
        (uintptr_t)p <= (uintptr_t)(u32)(*(s32*)gGlobalSettings + 0x90400000)) {
        inWindow = 1;
    }
    if (inWindow != 0 && gGameRunning == 0) {
        u8* pool = gMemPools;
        if (lbl_805FB7E1[0] != 0) res = (void*)1;
        else res = PoolAlloc(pool, size);
        if (res != NULL && p != NULL) memcpy(res, p, size);
        return res;
    }
    inWindow = 0;
    if ((uintptr_t)p >= 0x90400000u &&
        (uintptr_t)p <= (uintptr_t)(u32)(*(s32*)(gGlobalSettings + 0x30) + 0x90400000)) {
        inWindow = 1;
    }
    if (inWindow != 0 && gGameRunning == 0) {
        u8* pool = gMemPools;
        if (lbl_805FB7E1[0] != 0) res = (void*)1;
        else res = PoolAlloc(pool + 0x20, size);
        if (res != NULL && p != NULL) memcpy(res, p, size);
        return res;
    }
    s32 slot = 0;
    if (ZoneMemory_ContainsAddress(p, gCurrentMemPool, &slot) != 0) {
        if (gGameRunning != 0) {
            lbl_805FB7A0[slot] = lbl_805FB7A0[slot] + 1;
            u8* pool = gMemPools + (gCurrentMemPool << 5);
            if (lbl_805FB7E1[0] != 0) res = (void*)1;
            else res = PoolAlloc(pool, size);
            if (res != NULL && p != NULL) memcpy(res, p, size);
        }
        return res;
    }
    ZoneMemory_ContainsAddress(p, -1, &slot);
    void* out;
    if (p != NULL) {
        gAllocCallsLo += 1;
        if (gAllocCallsLo == 0) gAllocCallsHi += 1;
        out = Heap_Realloc(HeapOf(p), p, size);
    } else {
        gAllocCallsLo += 1;
        if (gAllocCallsLo == 0) gAllocCallsHi += 1;
        out = fn_801EEB20(gMainHeap, size);
    }
    if (out == NULL && *(s32*)(sMemPoolObj + 4) != 0) {
        out = fn_801EEB20(gMainHeap + 0x394, size);
        if (p != NULL) {
            memcpy(out, p, *(u32*)(p - 4) & ~3u);
            fn_801EF070(HeapOf(p), p);
        }
    }
    return out;
}
}
