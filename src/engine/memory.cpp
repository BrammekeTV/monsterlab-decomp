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

extern s32* gPoolAllocCounts;      // 0x805FB7A0

extern u8  sMemPoolObj[];     // 0x805FB7A8 (+0 MEM2 heap base, +4 second heap enabled)

void   SysInit(void);

void*  SysAllocMEM2Block(u32 size);                              // 0x801FAEB0

void*  Heap_Alloc(u8* heap, u32 size);                          // 0x801EEB20 (heap alloc)

void*  fn_80330D80(s32 size);                                    // 0x80330D80 (malloc)

extern u32  gAllocCountHi;            // 0x805FB7B0 (alloc count, high word)

extern u32  gAllocCountLo;            // 0x805FB7B4 (alloc count, low word)

extern u32  gAllocBytesHi;            // 0x805FB7C0 (alloc bytes, high word)

extern u32  gAllocBytesLo;            // 0x805FB7C4 (alloc bytes, low word)

s32    ZoneMemory_ContainsAddress(u8* p, s32 a, s32* out);                           // 0x801088F0

void   Heap_Free(u8* heap, void* p);                                // 0x801EF070

void*  Heap_Realloc(u8* heap, u8* p, u32 size);                        // 0x801EF484

extern u8* gMemPools;                 // 0x803C7404 (allocation pool table, 0x20 bytes each)

extern "C" s32 gCurrentMemPool;                 // 0x805F95F8 (current allocation pool index, -1 = main heap)

extern u8  gGameRunning;                 // 0x805FB211

extern u32 gAllocCallsHi;                 // 0x805FB7D0 (alloc call counter, high word)

extern u32 gAllocCallsLo;                 // 0x805FB7D4 (alloc call counter, low word)

extern u8 gMemAllocDisabled;               // 0x805FB7E1 (nonzero: allocation disabled)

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
    gPoolAllocCounts = (s32*)MemAllocDefault((u32)((pools + 1) * 4));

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
    if (gPoolAllocCounts != NULL) BufferFree(gPoolAllocCounts);
    u8* settings = gGlobalSettings;
    gPoolAllocCounts = NULL;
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
    void* r = Heap_Alloc(gMainHeap, (u32)size);
    if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = Heap_Alloc(gMainHeap + 0x394, (u32)size);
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
        Heap_Free(gMainHeap, p);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) == 0) return;
    if (a >= *(u8**)(gMainHeap + 0x710) - 0x10 && a < *(u8**)(gMainHeap + 0x718)) {
        Heap_Free(gMainHeap + 0x394, p);
    }
}

// 0x801D4650
// Allocates size bytes from the main heap (then the second heap), counts the allocation, and
// fills the block with the 0x7F800001 debug pattern.
void* MemAllocDefault(u32 size) {
    void* r = Heap_Alloc(gMainHeap, size);
    if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = Heap_Alloc(gMainHeap + 0x394, size);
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
                gPoolAllocCounts[slot] = gPoolAllocCounts[slot] + 1;
                return 1;
            }
            ZoneMemory_ContainsAddress(p, 0, NULL);
            gPoolAllocCounts[slot] = gPoolAllocCounts[slot] + 1;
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
// (Heap_Alloc) with a fallback to the second heap, whose old block is released again.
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
        if (((u8*)&gMemAllocDisabled)[0] != 0) res = (void*)1;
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
        if (((u8*)&gMemAllocDisabled)[0] != 0) res = (void*)1;
        else res = PoolAlloc(pool + 0x20, size);
        if (res != NULL && p != NULL) memcpy(res, p, size);
        return res;
    }
    s32 slot = 0;
    if (ZoneMemory_ContainsAddress(p, gCurrentMemPool, &slot) != 0) {
        if (gGameRunning != 0) {
            gPoolAllocCounts[slot] = gPoolAllocCounts[slot] + 1;
            u8* pool = gMemPools + (gCurrentMemPool << 5);
            if (((u8*)&gMemAllocDisabled)[0] != 0) res = (void*)1;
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
        out = Heap_Alloc(gMainHeap, size);
    }
    if (out == NULL && *(s32*)(sMemPoolObj + 4) != 0) {
        out = Heap_Alloc(gMainHeap + 0x394, size);
        if (p != NULL) {
            memcpy(out, p, *(u32*)(p - 4) & ~3u);
            Heap_Free(HeapOf(p), p);
        }
    }
    return out;
}
}

#include "game/node_ref.h"
#include "engine/rend.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo

extern "C" {
void* ObjAlloc(u32 size);                                     // 0x801D4414

void*  memcpy(void* d, const void* s, size_t n);

void NodePool_Grow(u8* arg0);  // 0x801EBAB8
}

extern "C" {
// 0x801EB7A4
// Pool constructor: clamps the parameters, derives the block size from the item size/alignment and
// builds the free list. Returns the pool.
u8* NodePool_Construct(u8* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *(u8*)(arg0 + 0x20) = (u8)arg4;
    *(s32*)(arg0 + 0x24) = 0;
    if (arg2 < 0x10) {
        arg2 = 0x10;
    }
    if (arg1 < 1) {
        arg1 = 1;
    }
    if (arg1 < arg2) {
        arg1 = arg2;
    }
    if (arg3 < 4) {
        arg3 = 4;
    }
    s32 mask = ~(arg2 - 1);
    s32 total = mask & (arg2 + arg1 + 7);
    *(s32*)(arg0 + 0x8) = arg2;
    *(s32*)(arg0 + 0x4) = total - 8;
    *(s32*)(arg0 + 0x0) = arg3;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x28) = -1;
    NodePool_Grow(arg0);
    return arg0;
}

// 0x801EB858
// Sets up a fixed-block pool at pool: block size is at least 16 and rounded to 8-byte steps,
// buf is the backing store, and the block count is (size - 4 - blockSize) / stride.
// Then the free list is initialised by NodePool_Grow.
void* FixedPool_Init(u8* pool, s32 elemSize, s32 align, u8* buf, u32 size) {
    s32 b = align;
    s32 a = elemSize;
    if (b < 0x10) b = 0x10;
    if (a < 1) a = 1;
    if (a < b) a = b;

    *(u8*)(pool + 0x20) = 0;
    *(void**)(pool + 0x24) = buf;
    *(s32*)(pool + 0x8) = b;
    u32 stride = ((u32)(a + b + 7)) & ~((u32)(b - 1));
    *(s32*)(pool + 0x4) = (s32)(stride - 8);
    *(s32*)(pool + 0x1C) = 0;
    *(s32*)(pool + 0x18) = 0;
    *(s32*)(pool + 0x10) = 0;
    *(s32*)(pool + 0x14) = 0;
    *(s32*)(pool + 0xC) = 0;
    *(s32*)(pool + 0x0) = (s32)((size - 4 - (u32)b) / stride);
    NodePool_Grow(pool);
    return pool;
}

// 0x801EB94C
// Pool allocate: takes the head of the free list (of the parent pool at +0x18 when set), links it at
// the tail of the used list and returns its payload (node + 8), or NULL when exhausted.
void* NodePool_AllocItem(void* p) {
    u8* arg0 = (u8*)p;
    u8* src = *(u8**)(arg0 + 0x18);
    if (src == NULL) {
        src = arg0;
    }
    if (*(u8**)(src + 0x10) == NULL) {
        if (*(u8*)(arg0 + 0x20) != 0) {
            NodePool_Grow(src);
        } else {
            return NULL;
        }
    }
    u8* tail = *(u8**)(arg0 + 0x14);
    if (tail != NULL) {
        *(u8**)tail = *(u8**)(src + 0x10);
    }
    u8* node = *(u8**)(src + 0x10);
    u8* next = *(u8**)(node + 0x4);
    *(u8**)(node + 0x4) = *(u8**)(arg0 + 0x14);
    *(u8**)(arg0 + 0x14) = *(u8**)(src + 0x10);
    *(u8**)(src + 0x10) = next;
    if (next != NULL) {
        *(u8**)next = NULL;
    }
    *(s32*)(arg0 + 0xC) = *(s32*)(arg0 + 0xC) + 1;
    u8* used = *(u8**)(arg0 + 0x14);
    if (used != NULL) {
        return used + 8;
    }
    return NULL;
}

// 0x801EBA20
// Removes an item from the list (item - 8 is its link node: +0 prev, +4 next; list +0x14 head,
// +0x18 free-list owner or NULL for the list itself) and pushes the node onto the free list at
// +0x10; decrements the list's count (+0xC).
void NodePool_FreeItem(void* list, void* item) {
    u8* l = (u8*)list;
    u8* node = (u8*)item - 8;
    u8* owner = *(u8**)(l + 0x18);
    if (owner == NULL) owner = l;

    u8* prev = *(u8**)(node + 0x0);
    if (prev != NULL) *(u8**)(prev + 0x4) = *(u8**)(node + 0x4);
    u8* next = *(u8**)(node + 0x4);
    if (next != NULL) *(u8**)next = *(u8**)(node + 0x0);

    u8* head = *(u8**)(l + 0x14);
    if (node == head) {
        u8* nh = *(u8**)(head + 0x4);
        *(u8**)(l + 0x14) = nh;
        if (nh != NULL) *(u8**)nh = NULL;
    }
    *(u8**)(node + 0x4) = *(u8**)(owner + 0x10);
    *(u8**)(node + 0x0) = NULL;
    u8* freeHead = *(u8**)(owner + 0x10);
    if (freeHead != NULL) *(u8**)freeHead = node;
    *(u8**)(owner + 0x10) = node;
    *(s32*)(l + 0xC) = *(s32*)(l + 0xC) - 1;
}

// 0x801EBAB8
// Builds the free list of a fixed-size object pool. If +0x18 is set the pool is in error state
// (+0x10 = 0x69696969). Otherwise allocates a block (ObjAlloc if +0x28 == -2, else MemAllocDefault,
// unless +0x24 already holds one), chains it at +0x1C, aligns the first slot to the element
// alignment (+8), and links `count` (+0) slots of size +4 (+8 header) into a doubly linked list.
void NodePool_Grow(u8* arg0) {
    if (*(s32*)(arg0 + 0x18) != 0) {
        *(u32*)(arg0 + 0x10) = 0x69696969;
        return;
    }
    u8* block = *(u8**)(arg0 + 0x24);
    if (block == NULL) {
        s32 cnt = *(s32*)(arg0 + 0x0);
        u32 size = cnt * 8 + *(s32*)(arg0 + 0x8) + *(s32*)(arg0 + 0x4) * cnt + 4;
        if (*(s32*)(arg0 + 0x28) == -2) {
            block = (u8*)ObjAlloc(size);
        } else {
            block = (u8*)MemAllocDefault(size);
        }
    }
    *(u8**)block = *(u8**)(arg0 + 0x1C);
    *(u8**)(arg0 + 0x1C) = block;
    s32 align = *(s32*)(arg0 + 0x8);
    u8* first = (u8*)((((uintptr_t)block + 4 + align + 7) & ~(uintptr_t)(align - 1)) - 8);
    *(u8**)(arg0 + 0x10) = first;
    *(u8**)first = NULL;
    u8* cur = *(u8**)(arg0 + 0x10);
    for (s32 i = 0; i < *(s32*)arg0 - 1; i++) {
        u8* next = cur + *(s32*)(arg0 + 0x4) + 8;
        *(u8**)(cur + 4) = next;
        *(u8**)next = cur;
        cur = *(u8**)(cur + 4);
    }
    *(u8**)(cur + 4) = NULL;
}

// 0x801EBBE0
// Walks a linked list of nodes (head at obj+0x14; each node's next-node pointer is at node+4 and
// the node payload starts at node+8). Calls fn(node, arg) on each node in turn; the walk stops
// as soon as fn returns 0. Always returns 0.
s32 NodePool_ForEachUsed(u8* obj, void* fn, s32 arg) {
    u8* head = *(u8**)(obj + 0x14);
    u8* cur = (head != NULL) ? head + 8 : NULL;
    while (cur != NULL) {
        u8* nextBase = *(u8**)(cur - 4);
        u8* next = (nextBase != NULL) ? nextBase + 8 : NULL;
        s32 r = ((s32(*)(u8*, s32))fn)(cur, arg);
        if (r == 0) return 0;
        cur = next;
    }
    return 0;
}

// 0x801EF484
// Heap realloc (dlmalloc-style chunks: size|flags word at -4 of the payload): returns p when
// it already fits, grows in place into the top chunk or a free neighbour, otherwise allocates a
// new block, copies and frees the old one. NULL p allocates; NULL when the size is too large
// or the chunk is flagged 2.
void* Heap_Realloc(u8* heap, u8* p, u32 size) {
    if (p == NULL) return Heap_Alloc(heap, size);
    if (size >= 0xFFFFFFDFu) return NULL;
    u32 need = size + 0x13;
    u32 nsz = 0x10;
    if (need >= 0x10) nsz = need & ~0xFu;
    u32 hdr = *(u32*)(p - 4);
    u8* c = p - 8;
    u32 cur = hdr & ~3u;
    if (hdr & 2) return NULL;
    u32 total;
    if (cur >= nsz) {
        total = cur;
    } else {
        u8* top = *(u8**)(heap + 0x30);
        u8* next = c + cur;
        if (next == top) {
            u32 sum = cur + (*(u32*)(next + 4) & ~3u);
            if (sum >= nsz + 0x10) {
                *(u32*)(c + 4) = (hdr & 1) | nsz;
                u8* nt = c + nsz;
                *(u8**)(heap + 0x30) = nt;
                *(u32*)(nt + 4) = (sum - nsz) | 1;
                return c + 8;
            }
        }
        bool merged = false;
        if (next != top) {
            u32 nh = *(u32*)(next + 4);
            u8* nn = next + (nh & ~1u);
            if (!(*(u32*)(nn + 4) & 1)) {
                total = cur + (nh & ~3u);
                if (total >= nsz) {
                    u8* fd = *(u8**)(next + 8);
                    u8* bk = *(u8**)(next + 0xC);
                    *(u8**)(fd + 0xC) = bk;
                    *(u8**)(bk + 0x8) = fd;
                    merged = true;
                }
            }
        }
        if (!merged) {
            u8* np = (u8*)Heap_Alloc(heap, nsz - 0xF);
            if (np == NULL) return NULL;
            u8* nc = np - 8;
            u32 nsize = *(u32*)(np - 4) & ~3u;
            if (nc == next) {
                total = nsize + cur;
            } else {
                u32 bytes = cur - 4;
                u32 words = bytes >> 2;
                if (words > 9) {
                    memcpy(np, p, bytes);
                } else {
                    *(s32*)(np + 0x0) = *(s32*)(p + 0x0);
                    *(s32*)(np + 0x4) = *(s32*)(p + 0x4);
                    *(s32*)(np + 0x8) = *(s32*)(p + 0x8);
                    if (words > 4) {
                        *(s32*)(np + 0xC)  = *(s32*)(p + 0xC);
                        *(s32*)(np + 0x10) = *(s32*)(p + 0x10);
                        if (words > 6) {
                            *(s32*)(np + 0x14) = *(s32*)(p + 0x14);
                            *(s32*)(np + 0x18) = *(s32*)(p + 0x18);
                            if (words > 8) {
                                *(s32*)(np + 0x1C) = *(s32*)(p + 0x1C);
                                *(s32*)(np + 0x20) = *(s32*)(p + 0x20);
                            }
                        }
                    }
                }
                Heap_Free(heap, p);
                return nc + 8;
            }
        }
    }
    // Trim: split off the tail when at least 0x10 bytes remain.
    u32 rem = total - nsz;
    if (rem < 0x10) {
        u8* nx = c + total;
        *(u32*)(c + 4) = (*(u32*)(c + 4) & 1) | total;
        *(u32*)(nx + 4) |= 1;
    } else {
        u8* mid = c + nsz;
        u8* after = mid + rem;
        *(u32*)(c + 4) = (*(u32*)(c + 4) & 1) | nsz;
        *(u32*)(mid + 4) = rem | 1;
        *(u32*)(after + 4) |= 1;
        Heap_Free(heap, mid + 8);
    }
    return c + 8;
}

// 0x801EF6E8
// Aligned allocation from a heap: alignment up to 16 uses the plain allocator; otherwise the
// alignment is rounded up to a power of two, an over-sized block is allocated, and the front
// (and tail) padding is split off and freed.
void* Heap_AllocAligned(u8* heap, u32 align, u32 size) {
    u32 need;
    u8* mem;
    u8* blk;
    u8* aligned;
    u8* tail;
    u32 w;
    u32 gap;
    u32 rest;
    u32 sz;
    u32 pow;

    if (align <= 0x10) {
        return Heap_Alloc(heap, size);
    }
    if (align & (align - 1)) {
        pow = 0x20;
        while (pow < align) {
            pow *= 2;
        }
        align = pow;
    }
    if (size >= (u32)-0x21) {
        return NULL;
    }
    need = 0x10;
    if (size + 0x13 >= 0x10) {
        need = (size + 0x13) & ~0xFu;
    }
    mem = (u8*)Heap_Alloc(heap, need + align + 0x10);
    if (mem == NULL) {
        return NULL;
    }
    blk = mem - 8;
    if ((uintptr_t)mem % align != 0) {
        aligned = (u8*)(((uintptr_t)mem + align - 1) & -(intptr_t)align) - 8;
        if ((uintptr_t)(aligned - blk) < 0x10) {
            aligned += align;
        }
        w = *(u32*)(blk + 4);
        gap = (u32)(aligned - blk);
        rest = (w & ~3u) - gap;
        if (w & 2) {
            *(u32*)aligned = *(u32*)blk + gap;
            *(u32*)(aligned + 4) = rest | 2;
            return aligned + 8;
        }
        tail = aligned + rest;
        *(u32*)(aligned + 4) = rest | 1;
        *(u32*)(tail + 4) = *(u32*)(tail + 4) | 1;
        *(u32*)(blk + 4) = (*(u32*)(blk + 4) & 1) | gap;
        Heap_Free(heap, blk + 8);
        blk = aligned;
    }
    w = *(u32*)(blk + 4);
    if (!(w & 2)) {
        sz = w & ~3u;
        if (sz > need + 0x10) {
            tail = blk + need;
            *(u32*)(tail + 4) = (sz - need) | 1;
            *(u32*)(blk + 4) = (*(u32*)(blk + 4) & 1) | need;
            Heap_Free(heap, tail + 8);
        }
    }
    return blk + 8;
}

// 0x801EF8DC
// Initializes a heap record (size 0x394) over the block at base+0x10, once: sets the
// block bounds and the "init" tag, then frees the whole block into the free list.
// Returns 1 when it initialized, 0 when the heap was already set up.
s32 HeapInit(u8* arg0, u8* arg1, u32 arg2) {
    u8* start = arg1 + 0x10;
    if (*(u32*)(arg0 + 0x390) == 0x696E6974u) return 0;

    memset(arg0, 0, 0x394);
    s32 size = (s32)arg2 - 0x10;
    u8* end = start + size;
    *(s32*)(arg0 + 0x380) = size;
    *(u8**)(arg0 + 0x37C) = start;
    *(u8**)(arg0 + 0x384) = end;
    *(u8**)(arg0 + 0x388) = end;
    *(u32*)(arg0 + 0x390) = 0x696E6974u;  // "init"
    Heap_Free(arg0, Heap_Alloc(arg0, 1));
    return 1;
}
}

extern "C" {
// 0x801D41CC
// Small-block allocator: bumps the 64-bit allocation count and byte total, then allocates from
// the primary pool, falling back to the spare pool (pool + 0x394) when enabled.
void* MemAllocSmall(u32 size) {
    u32 cntLo = (u32)(*(s32*)&gAllocCountLo);
    u32 cntHi = (u32)(*(s32*)&gAllocCountHi);
    u32 newCntLo = cntLo + 1;
    u32 newCntHi = cntHi + (newCntLo < cntLo ? 1u : 0u);
    u32 byteLo = (u32)(*(s32*)&gAllocBytesLo);
    u32 byteHi = (u32)(*(s32*)&gAllocBytesHi);
    u32 newByteLo = byteLo + size;
    u32 newByteHi = byteHi + (newByteLo < byteLo ? 1u : 0u);
    (*(s32*)&gAllocCountLo) = (s32)newCntLo;
    (*(s32*)&gAllocCountHi) = (s32)newCntHi;
    (*(s32*)&gAllocBytesLo) = (s32)newByteLo;
    (*(s32*)&gAllocBytesHi) = (s32)newByteHi;
    void* p = Heap_Alloc(gMainHeap, size);
    if (p == NULL && *(s32*)(sMemPoolObj + 4) != 0) {
        p = Heap_Alloc(gMainHeap + 0x394, size);
    }
    return p;
}
}

#include <stddef.h>

extern "C" {
void* Heap_AllocAligned(u8* obj, u32 a, u32 v);                   // 0x801EF6E8
}

extern "C" {
// 0x801D4A90
// Engine allocator. In pool mode (pool index gCurrentMemPool >= 0 and flag 0x80 / 0x100 set) bumps
// the pool record's cursor (record: cursor +0xC, end +0x10, stats +0x14/+0x18/+0x1C), falling back
// to the default allocator when the pool is exhausted. Otherwise allocates from the main heap,
// then from the second heap if it is enabled.
void* MemAlloc(u32 size, u32 align, u32 flags, const char* tag, u32 extra) {
    s32 pool = gCurrentMemPool;
    u32 f = 0;
    if (pool >= 0) f = flags;
    s32 idx = (pool == 0x1FF) ? 0 : pool;

    if (pool >= 0 && (f & 0x180) != 0) {
        gPoolAllocBytes[idx] += size;
        u8* rec = gMemPools + idx * 0x20;
        if (gMemAllocDisabled != 0) return (void*)1;
        u8* end = *(u8**)(rec + 0x10);
        uintptr_t mask = align - 1;
        u8* cur = *(u8**)(rec + 0xC);
        uintptr_t start = ((uintptr_t)cur + mask) & ~mask;
        uintptr_t next = start + size;
        uintptr_t result;
        if (cur < end - 1 && next < (uintptr_t)end) {
            result = start;
        } else {
            s32 need = (s32)(size + (s32)(start - (uintptr_t)cur));
            s32 want = (s32)((size + align) & ~mask);
            *(s32*)(rec + 0x1C) = *(s32*)(rec + 0x1C) + need;
            if (want > need) need = want;
            result = ((uintptr_t)MemAllocDefault((u32)need) + mask) & ~mask;
        }
        *(s32*)(rec + 0x14) = *(s32*)(rec + 0x14) + (s32)(start - (uintptr_t)*(u8**)(rec + 0xC));
        *(u8**)(rec + 0xC) = (u8*)next;
        *(s32*)(rec + 0x18) = *(s32*)(rec + 0x18) + 1;
        return (void*)result;
    }

    if (pool >= 0 && pool != 0x1FF) lbl_805FB79C[pool] += size;
    gAllocCallsLo += 1;
    if (gAllocCallsLo == 0) gAllocCallsHi += 1;
    void* r = Heap_AllocAligned(gMainHeap, align, size);
    if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = Heap_AllocAligned(gMainHeap + 0x394, align, size);
    return r;
}
}

#include <stdlib.h>
#include "system/sys.h"

extern "C" {
void  NodePool_FreeBlocks(void* p);                                            // 0x801EB748


void  NodePool_FreeItem(void* list, void* item);                             // 0x801EBA20


void  Lightning_DisplaceBolt(u8* node, s32 a, s32 b, f32 scale);               // 0x801BCD88

u8* LightningBolt_Construct(u8* obj, u8* proto, f32* from, f32* to, u32 depth, u8* parent);     // 0x801BEDBC

void* NodePool_AllocItem(void* p);                                         // 0x801EB94C

u32   RandomU32(void);                                              // 0x80143460

void  TextureRelease(void* tex);                                            // 0x80184028

void  fn_801E40DC(void);                                                    // 0x801E40DC

extern s32* lbl_805FB8A0;           // 0x805FB8A0 (pointer to an s32 passed as the 4th arg of NodePool_Construct)

extern u8* gQueuedQuadRecords;                                        // 0x805FB818 (list of queued quad records)

void  MemFreeSmall(void* p);                                            // 0x801D4340

void  operator_delete(void* p);                                         // 0x801D426C

extern u8   gRingBufferVector3Vtable[];             // 0x8035CF68 (vtable)
}

// Data labels (global scope, same linkage as the other files that name them).
extern u8* gEventTargetList;      // list of event targets, written by fn_80126878

extern u8 lbl_803E6CE0[];     // 12-byte float block written by fn_80126878

extern f32 lbl_805FEE98;      // float constant (fn_80126878)

extern f32 lbl_805FEEA0;      // float constant (fn_80126878)

extern "C" {
void EventTargetList_Reset(u8* arg0);

void* MemAllocCounted(s32 n);

}

extern u8 lbl_805F9548;   // 0x805F9548 (byte default for the record's short field)

extern "C" {
void LightningTree_Free(u8* arg0, u8* arg1);  // 0x801BF398
}

// Finds the 0x70-byte record with the given key in the table at tbl (+0xC count, +0x10 array,
// +0x14 sorted flag): binary search when sorted, linear otherwise. NULL if absent.
static u8* FindRecord(u8* tbl, u32 key) {
    s32 count = *(s32*)(tbl + 0xC);
    if (*(u8*)(tbl + 0x14) != 0) {
        s32 lo = -1;
        s32 hi = count;
        while (hi - lo > 1) {
            s32 mid = (hi + lo) / 2;
            if (key <= *(u32*)(*(u8**)(tbl + 0x10) + mid * 0x70)) hi = mid;
            if (key > *(u32*)(*(u8**)(tbl + 0x10) + mid * 0x70)) lo = mid;
        }
        u8* e = *(u8**)(tbl + 0x10) + hi * 0x70;
        if (key == *(u32*)e) return e;
        return NULL;
    }
    for (s32 i = 0; i < count; i++) {
        u8* base = *(u8**)(tbl + 0x10);
        if (key == *(u32*)(base + i * 0x70)) return base + i * 0x70;
    }
    return NULL;
}

// Random displacement in [-amp, amp).
static f32 RandSpread(f32 amp) {
    return amp * (2.0f * (2.3283064e-10f * (f32)RandomU32())) - amp;
}

// Sets dst (point +0x4C) to the midpoint of a and b plus a random offset of amplitude amp.
static void MidDisplace(u8* a, u8* b, u8* dst, f32 amp) {
    f32 mx = (*(f32*)(a + 0x4C) + *(f32*)(b + 0x4C)) * 0.5f;
    f32 my = (*(f32*)(a + 0x50) + *(f32*)(b + 0x50)) * 0.5f;
    f32 mz = (*(f32*)(a + 0x54) + *(f32*)(b + 0x54)) * 0.5f;
    f32 dx = RandSpread(amp);
    f32 dy = RandSpread(amp);
    f32 dz = RandSpread(amp);
    *(f32*)(dst + 0x4C) = mx + dx;
    *(f32*)(dst + 0x50) = my + dy;
    *(f32*)(dst + 0x54) = mz + dz;
}

extern "C" {
// 0x8009F5B0
// Deleting destructor: resets the vtable at +0 to gRingBufferVector3Vtable, frees the buffers at +0x4 and +0x8,
// clears +0xC, and frees the object when del > 0. Returns the object.
void* RingBuffer_Vector3_Delete(u8* arg0, s32 del) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x0) = gRingBufferVector3Vtable;
        u8* buf = *(u8**)(arg0 + 0x4);
        if (buf != NULL) {
            MemFreeSmall(buf - 0x10);
            *(void**)(arg0 + 0x4) = NULL;
        }
        u8* extra = *(u8**)(arg0 + 0x8);
        if (extra != NULL) {
            MemFreeSmall(extra);
            *(void**)(arg0 + 0x8) = NULL;
        }
        *(s32*)(arg0 + 0xC) = 0;
        if (del > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80126878
void fn_80126878(void) {
    u8* var;

    *(f32*)(lbl_803E6CE0 + 0x0) = lbl_805FEE98;
    *(f32*)(lbl_803E6CE0 + 0x4) = lbl_805FEEA0;
    *(f32*)(lbl_803E6CE0 + 0x8) = lbl_805FEE98;
    var = (u8*)MemAllocCounted(0x150);
    if (var != NULL) {
        EventTargetList_Reset(var);
    }
    gEventTargetList = var;
}

// 0x801B373C
// Constructor for the 0x60-byte record: allocates a 0x2C-byte sub-object at +0x60 (set up
// by NodePool_Construct), clears the record and sets the 16-bit fields at +0x68/+0x6A/+0x6C.
u8* DebugMenu_Construct(u8* obj) {
    u8* mem = (u8*)MemAllocDefault(0x2C);
    *(u8**)(obj + 0x60) = mem;
    if (mem != NULL) {
        NodePool_Construct(mem, 0xD8, 1, 0x10, 1);
    }
    *(s32*)(obj + 0x64) = 0;
    memset(obj, 0, 0x60);
    *(s16*)(obj + 0x68) = (s16)lbl_805F9548;
    *(s16*)(obj + 0x6A) = 0;
    *(s16*)(obj + 0x6C) = 0;
    return obj;
}

// 0x801B381C
// Adds a named entry: allocates a node from the sub-object at +0x60, makes it the head
// at +0x64 if none is set, copies the name twice (at node and node+0x60) and stores six
// pointers at node+0xC0..0xD4.
void DebugMenu_AddEntry(u8* obj, const char* name, u8* a2, u8* a3, u8* a4, u8* a5, u8* a6, u8* a7) {
    u8* node = (u8*)NodePool_AllocItem(*(void**)(obj + 0x60));
    if (node != NULL) {
        if (*(void**)(obj + 0x64) == NULL) {
            *(void**)(obj + 0x64) = node;
        }
        strcpy((char*)node, (char*)name);
        strcpy((char*)(node + 0x60), (char*)name);
        *(void**)(node + 0xC0) = a2;
        *(void**)(node + 0xC4) = a3;
        *(void**)(node + 0xC8) = a4;
        *(void**)(node + 0xCC) = a5;
        *(void**)(node + 0xD0) = a6;
        *(void**)(node + 0xD4) = a7;
    }
}

// Walks the list at +0 (flag byte) / +4 (head) and frees each node through NodePool_FreeItem.
// 0x801B4160
void FreeNodeList(u8* arg0) {
    while (*(u8*)arg0 != 0) {
        u8* node = *(u8**)(arg0 + 0x4);
        if (node != NULL) {
            u8* next = *(u8**)(node - 0x4);
            u8* newHead = NULL;
            if (next != NULL) {
                newHead = next + 0x8;
            }
            NodePool_FreeItem(*(void**)(arg0 + 0x8), node);
            *(u8**)(arg0 + 0x4) = newHead;
            if (newHead == NULL) {
                *(u8*)arg0 = 0;
            }
        } else {
            *(u8*)arg0 = 0;
        }
    }
}

// 0x801BD97C
void fn_801BD97C(u8* arg0) {
    memset(arg0 + 0xC, 0, 0xC);
    if (*(u8**)(arg0 + 0x4) != NULL) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0x4));
        BufferFree(*(u8**)(arg0 + 0x4));
        *(u8**)(arg0 + 0x4) = NULL;
    }
    if (*(u8**)(arg0 + 0x4) == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        *(u8**)(arg0 + 0x4) = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x200, 1, 0x80, 0);
        }
    }
}

// 0x801BDA0C
// Walks a four-level tree of 6-slot node tables hanging off the world's list (arg0+4 -> +0x14),
// handing each leaf item to LightningTree_Free and freeing each table node through its owner's list.
void fn_801BDA0C(u8* arg0) {
    u8* root = *(u8**)(*(u8**)(arg0 + 0x4) + 0x14);
    u8* n = root ? root + 8 : NULL;
    while (n != NULL) {
        u8* next = *(u8**)(n - 4);
        u8* nextN = next ? next + 8 : NULL;
        u8* p24 = n;
        for (s32 i = 0; i < 6; i++) {
            u8* a = *(u8**)(p24 + 0x4);
            if (a != NULL) {
                u8* p23 = a;
                for (s32 j = 0; j < 6; j++) {
                    u8* b = *(u8**)(p23 + 0x4);
                    if (b != NULL) {
                        u8* p22 = b;
                        for (s32 k = 0; k < 6; k++) {
                            u8* c = *(u8**)(p22 + 0x4);
                            if (c != NULL) {
                                u8* p21 = c;
                                for (s32 l = 0; l < 6; l++) {
                                    u8* item = *(u8**)(p21 + 0x4);
                                    if (item != NULL) LightningTree_Free(arg0, item);
                                    p21 += 4;
                                }
                                NodePool_FreeItem(*(void**)(*(u8**)c + 0x68), c);
                            }
                            p22 += 4;
                        }
                        NodePool_FreeItem(*(void**)(*(u8**)b + 0x68), b);
                    }
                    p23 += 4;
                }
                NodePool_FreeItem(*(void**)(*(u8**)a + 0x68), a);
            }
            p24 += 4;
        }
        NodePool_FreeItem(*(void**)(*(u8**)n + 0x68), n);
        n = nextN;
    }
}

// 0x801BE620
// Creates a lightning/rope strand between two points from the record keyed by arg1: allocates
// the node, fills its end points and length, then midpoint-displaces the interior points.
u8* Lightning_CreateStrand(u8* arg0, u32 arg1, f32* arg2, f32* arg3, u32 arg4, s32 arg5) {
    u8* e1 = FindRecord(arg0, arg1);
    u8* e2 = NULL;
    if (arg4 != 0) e2 = FindRecord(arg0, arg4);

    u8* node = NULL;
    if (e1 == NULL) return node;
    if (arg5 == 0 && *(s32*)(e1 + 0x60) != 0) return NULL;

    node = (u8*)NodePool_AllocItem(*(void**)(e1 + 0x68));
    if (node == NULL) return node;

    LightningBolt_Construct(node, e1, arg2, arg3, 1, e2);
    *(f32*)(node + 0x4C) = arg2[0];
    *(f32*)(node + 0x50) = arg2[1];
    *(f32*)(node + 0x54) = arg2[2];
    s32 n1 = *(s32*)(node + 0x38) - 1;
    u8* last = node + n1 * 0xC;
    *(f32*)(last + 0x4C) = arg3[0];
    *(f32*)(last + 0x50) = arg3[1];
    *(f32*)(last + 0x54) = arg3[2];

    f32 dx = arg3[0] - arg2[0];
    f32 dy = arg3[1] - arg2[1];
    f32 dz = arg3[2] - arg2[2];
    f32 l2 = dz * dz + (dx * dx + dy * dy);
    f32 len = 0.0f;
    if (l2 > 0.0f) len = sqrtf(l2);  // original: frsqrte with two Newton steps
    *(f32*)(node + 0x34) = len;

    u8* cfg = *(u8**)node;
    s32 n = *(s32*)(node + 0x38) - 1;
    f32 f30 = *(f32*)(cfg + 0x48);
    s32 half = n / 2;
    if (n > 1) {
        u8* endp = node + n * 0xC;
        u8* mid = node + half * 0xC;
        f32 amp = f30 * *(f32*)(node + 0x34) * *(f32*)(cfg + 0x4C);
        MidDisplace(node, endp, mid, amp);
        if (n > 2) {
            s32 q = half / 2;
            if (half > 1) {
                f32 amp2 = 0.5f * f30 * *(f32*)(node + 0x34) * *(f32*)(*(u8**)node + 0x4C);
                MidDisplace(node, mid, node + q * 0xC, amp2);
                if (half > 2) {
                    Lightning_DisplaceBolt(node, 0, q, 0.5f * (0.5f * f30));
                    Lightning_DisplaceBolt(node, q, half, 0.5f * (0.5f * f30));
                }
            }
            s32 rest = n - half;
            s32 q2 = half + rest / 2;
            if (rest > 1) {
                f32 amp3 = 0.5f * f30 * *(f32*)(node + 0x34) * *(f32*)(*(u8**)node + 0x4C);
                MidDisplace(mid, endp, node + q2 * 0xC, amp3);
                if (rest > 2) {
                    Lightning_DisplaceBolt(node, half, q2, 0.5f * (0.5f * f30));
                    Lightning_DisplaceBolt(node, q2, n, 0.5f * (0.5f * f30));
                }
            }
        }
    }
    return node;
}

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

// Clears the 12 bytes at +0x18, frees the two list buffers at +0x10 / +0x14 and allocates
// fresh ones (0x2C bytes each, initialised with sizes 0x3A0 and 0x68).
// 0x801C383C
void ResetListBuffers(u8* arg0) {
    memset(arg0 + 0x18, 0, 0xC);
    if (*(u8**)(arg0 + 0x10)) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0x10));
        BufferFree(*(u8**)(arg0 + 0x10));
        *(u8**)(arg0 + 0x10) = 0;
    }
    if (*(u8**)(arg0 + 0x14)) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0x14));
        BufferFree(*(u8**)(arg0 + 0x14));
        *(u8**)(arg0 + 0x14) = 0;
    }
    if (*(u8**)(arg0 + 0x10) == 0) {
        u8* buf = (u8*)MemAllocDefault(0x2C);
        *(u8**)(arg0 + 0x10) = buf;
        if (buf) NodePool_Construct(buf, 0x3A0, 1, 0x20, 0);
    }
    if (*(u8**)(arg0 + 0x14) == 0) {
        u8* buf = (u8*)MemAllocDefault(0x2C);
        *(u8**)(arg0 + 0x14) = buf;
        if (buf) NodePool_Construct(buf, 0x68, 1, 0x20, 0);
    }
}

// For each of the arg0[0x18] entries (0x80 bytes each, array at +0x1C): drains the node list of
// the object at +0x7C (if entry flag +0x4C is set) or +0x78, calling NodePool_FreeItem per node.
// Nodes link through the pointer at node-4; a node pointer is that link + 8.
// 0x801C3924
void DrainNodeLists(u8* arg0) {
    s32 i = 0;
    u8* e = *(u8**)(arg0 + 0x1C);
    while (i < *(s32*)(arg0 + 0x18)) {
        u8* list = (*(s32*)(e + 0x4C) != 0) ? *(u8**)(e + 0x7C) : *(u8**)(e + 0x78);
        u8* head = *(u8**)(list + 0x14);
        u8* cur = head ? head + 8 : 0;
        while (cur) {
            u8* nl = *(u8**)(cur - 4);
            u8* next = nl ? nl + 8 : 0;
            NodePool_FreeItem(list, cur);
            if (!next) break;
            u8* nl2 = *(u8**)(next - 4);
            cur = nl2 ? nl2 + 8 : 0;
        }
        i++;
        e += 0x80;
    }
}

// 0x801D7270
// Lazily creates the quad record pool at gQueuedQuadRecords, then copies the three vertex positions
// (arg1, arg2, arg3 as f32 triples) and the 32-bit flags word (arg4) into a new record.
void DebugQuad_Queue(u8* arg0, f32* arg1, f32* arg2, f32* arg3, u32 arg4) {
    if (gQueuedQuadRecords == NULL) {
        u8* pool = (u8*)MemAllocDefault(0x2C);
        gQueuedQuadRecords = pool;
        if (pool != NULL) {
            NodePool_Construct(pool, 0x28, 4, 8, 1);
        }
    }
    u8* rec = (u8*)NodePool_AllocItem(gQueuedQuadRecords);
    if (rec != NULL) {
        *(f32*)(rec + 0x0)  = *(f32*)((u8*)arg1 + 0x0);
        *(f32*)(rec + 0x4)  = *(f32*)((u8*)arg1 + 0x4);
        *(f32*)(rec + 0x8)  = *(f32*)((u8*)arg1 + 0x8);
        *(f32*)(rec + 0xC)  = *(f32*)((u8*)arg2 + 0x0);
        *(f32*)(rec + 0x10) = *(f32*)((u8*)arg2 + 0x4);
        *(f32*)(rec + 0x14) = *(f32*)((u8*)arg2 + 0x8);
        *(f32*)(rec + 0x18) = *(f32*)((u8*)arg3 + 0x0);
        *(f32*)(rec + 0x1C) = *(f32*)((u8*)arg3 + 0x4);
        *(f32*)(rec + 0x20) = *(f32*)((u8*)arg3 + 0x8);
        *(u32*)(rec + 0x24) = arg4;
    }
}

// 0x801E27D0
// Rebuilds the list object at arg0+4: releases every node's texture reference (freeing at zero),
// removes the nodes, frees the list, then allocates and initialises a fresh one.
void LineStrips_Reset(u8* arg0) {
    u8* list = *(u8**)(arg0 + 0x4);
    if (list != NULL) {
        u8* head = *(u8**)(list + 0x14);
        u8* node = head != NULL ? head + 8 : NULL;
        while (node != NULL) {
            u8* link = *(u8**)(node - 4);
            u8* next = link != NULL ? link + 8 : NULL;
            u8* tex = *(u8**)(node + 0x34);
            if (tex != NULL) {
                s32 n = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = n;
                if (n <= 0 && n == 0) TextureRelease(tex);
            }
            NodePool_FreeItem(*(void**)(arg0 + 0x4), node);
            node = next;
        }
        NodePool_FreeBlocks(*(void**)(arg0 + 0x4));
        BufferFree(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
    if (*(void**)(arg0 + 0x4) == NULL) {
        u8* n = (u8*)MemAllocDefault(0x2C);
        *(u8**)(arg0 + 0x4) = n;
        if (n != NULL) {
            NodePool_Construct(n, 0x20C, 0x10, *lbl_805FB8A0, 0);
        }
        fn_801E40DC();
    }
}

// 0x801E47D8
// Allocates the two pool buffers (0x1400 and 0xB200 bytes) and clears the first byte of every
// 0x164-byte slot in the 8 records (0xB20 bytes each) of the second buffer.
void AsyncFile_InitPools(void* pool) {
    u8* arg0 = (u8*)pool;
    *(void**)(arg0 + 0x4) = MemAllocDefault(0x1400);
    *(void**)(arg0 + 0x0) = MemAllocDefault(0xB200);
    *(void**)(arg0 + 0x1C) = *(void**)(arg0 + 0x4);
    *(s32*)(arg0 + 0x18) = 0x80;
    *(s32*)(arg0 + 0x14) = -1;
    *(s32*)(arg0 + 0x10) = -1;
    *(s32*)(arg0 + 0xC) = 0;
    s32 off = 0;
    for (s32 i = 0; i < 8; i++) {
        u8* rec = *(u8**)(arg0 + 0x0) + off;
        rec[0x0] = 0;
        rec[0x164] = 0;
        rec[0x2C8] = 0;
        rec[0x42C] = 0;
        rec[0x590] = 0;
        rec[0x6F4] = 0;
        rec[0x858] = 0;
        rec[0x9BC] = 0;
        off += 0xB20;
    }
    *(s32*)(arg0 + 0x20) = 0;
}
}

// 0x801EE134
extern "C" void* fn_801EE134(s32 a3) {
    return MemAllocDefault((u32)a3);
}

// 0x801EE13C
extern "C" void* fn_801EE13C(s32 a3) {
    return MemAllocDefault((u32)a3);
}

extern "C" {
// 0x801EE1F8
// Resets the buffer record at `a` (flags at +0 and +0x14, buffer at +0x4, cursor at +0x8,
// used count at +0xC, capacity at +0x10). Frees any owned buffer, then allocates `n` bytes.
// Returns 1 on success (or when n is 0), 0 when the allocation failed.
s32 BumpPool_Init(u8* a, s32 n) {
    if (*(u8*)(a + 0x0) != 0) {
        u8* buf = *(u8**)(a + 0x4);
        if (buf != NULL && *(u8*)(a + 0x14) != 0) {
            BufferFree(buf);
        }
    }
    *(u8**)(a + 0x4) = NULL;
    *(u8*)(a + 0x14) = 0;
    *(s32*)(a + 0x10) = 0;
    *(u8*)(a + 0x0) = 0;
    *(u8**)(a + 0x8) = NULL;
    *(s32*)(a + 0xC) = 0;
    if (n == 0) return 1;
    u8* p = (u8*)MemAllocDefault((u32)n);
    *(u8**)(a + 0x4) = p;
    *(u8*)(a + 0x14) = 1;
    if (p == NULL) return 0;
    *(u8**)(a + 0x8) = p;
    *(s32*)(a + 0x10) = n;
    *(u8*)(a + 0x0) = 1;
    *(s32*)(a + 0xC) = 0;
    return 1;
}
}

// 0x80204470
extern "C" void* fn_80204470(s32 a3) {
    return MemAllocDefault((u32)a3);
}

extern "C" {
extern u32  gFreedBytesHi;          // 0x805FB7C8 (freed bytes, high word)

extern u32  gFreedBytesLo;          // 0x805FB7CC (freed bytes, low word)

void Heap_Consolidate(u8* heap, u8* arg);  // 0x801EF1A8
}

extern "C" {
// 0x801D4414
// Allocates size bytes from the current allocation pool (index gCurrentMemPool, 0x1FF means pool 0);
// a negative index uses the main heap, then the second heap. Counts the allocation. With
// gMemAllocDisabled set it just returns 1 (allocation disabled).
void* ObjAlloc(u32 size) {
    s32 idx = gCurrentMemPool;
    if (idx == 0x1FF) idx = 0;
    void* r;
    if (idx >= 0) {
        if (((u8*)&gMemAllocDisabled)[0] != 0) return (void*)1;
        gPoolAllocBytes[idx] += (s32)size;
        r = PoolAlloc(gMemPools + (idx << 5), size);
    } else {
        r = Heap_Alloc(gMainHeap, size);
        if (r == NULL && *(s32*)(sMemPoolObj + 4) != 0) r = Heap_Alloc(gMainHeap + 0x394, size);
    }
    Add64(&gAllocCountHi, &gAllocCountLo, 1);
    Add64(&gAllocBytesHi, &gAllocBytesLo, size);
    return r;
}

// 0x801EF070
// Heap free (dlmalloc style, chunk header 8 bytes before p): counts the freed bytes, puts small
// chunks on their fast bin, otherwise coalesces with the previous and next free chunks (or the top
// chunk at +0x30), links the result into the unsorted list at +0x38 and trims the heap when the
// merged chunk is >= 0x20000 bytes.
void Heap_Free(u8* heap, void* p) {
    if (p == NULL) return;
    u8* chunk = (u8*)p - 8;
    u32 size = *(u32*)(chunk + 4) & ~3u;
    Add64(&gFreedBytesHi, &gFreedBytesLo, size);

    u32 maxFast = *(u32*)heap;
    if (size <= maxFast) {
        *(u32*)heap = maxFast | 3;
        u8* bin = heap + (((size >> 3) - 2) << 2);
        *(u8**)(chunk + 8) = *(u8**)(bin + 4);
        *(u8**)(bin + 4) = chunk;
        return;
    }
    if (*(u32*)(chunk + 4) & 2) return;
    *(u32*)heap = maxFast | 1;

    u8* next = chunk + size;
    u32 nextSize = *(u32*)(next + 4) & ~3u;
    if ((*(u32*)(chunk + 4) & 1) == 0) {
        u32 prevSize = *(u32*)chunk;
        chunk -= prevSize;
        size += prevSize;
        u8* fd = *(u8**)(chunk + 8);
        u8* bk = *(u8**)(chunk + 0xC);
        *(u8**)(fd + 0xC) = bk;
        *(u8**)(bk + 8) = fd;
    }
    if (next == *(u8**)(heap + 0x30)) {
        size += nextSize;
        *(u32*)(chunk + 4) = size | 1;
        *(u8**)(heap + 0x30) = chunk;
    } else {
        u32 nextInUse = *(u32*)(next + nextSize + 4) & 1;
        *(u32*)(next + 4) = nextSize;
        if (!nextInUse) {
            u8* fd = *(u8**)(next + 8);
            size += nextSize;
            u8* bk = *(u8**)(next + 0xC);
            *(u8**)(fd + 0xC) = bk;
            *(u8**)(bk + 8) = fd;
        }
        u8* first = *(u8**)(heap + 0x40);
        *(u8**)(chunk + 0xC) = heap + 0x38;
        *(u8**)(chunk + 8) = first;
        *(u8**)(heap + 0x40) = chunk;
        *(u8**)(first + 0xC) = chunk;
        *(u32*)(chunk + 4) = size | 1;
        *(u32*)(chunk + size) = size;
    }
    if (size < 0x20000) return;
    if ((*(u32*)heap & 2) == 0) return;
    Heap_Consolidate(heap, heap);
}

// 0x801EF1A8
// Heap consolidation (dlmalloc malloc_consolidate): if the fastbin flag is set, merges every chunk in the
// fast bins with its free neighbours and files it in the unsorted bin (or makes it the top chunk);
// otherwise initialises the 95 bin heads and the heap tuning fields.
void Heap_Consolidate(u8* heap, u8* arg) {
    s32 flags = *(s32*)(arg + 0x0);
    if (flags != 0) {
        *(s32*)(arg + 0x0) = flags & ~2;
        u8* unsorted = arg + 0x38;
        u8** bin = (u8**)(arg + 0x4);
        u8** binEnd = (u8**)(arg + 4 + (((u32)flags >> 3) - 2) * 4);
        for (;;) {
            u8* p = *bin;
            if (p != NULL) {
                *bin = NULL;
                do {
                    u32 psize = *(u32*)(p + 0x4);
                    u8* next = *(u8**)(p + 0x8);
                    u32 size = psize & ~1u;
                    u8* nchunk = p + size;
                    u32 nsize = *(u32*)(nchunk + 0x4) & ~3u;
                    if (!(psize & 1)) {
                        u32 prev = *(u32*)(p + 0x0);
                        p -= prev;
                        size += prev;
                        u8* fd = *(u8**)(p + 0x8);
                        u8* bk = *(u8**)(p + 0xC);
                        *(u8**)(fd + 0xC) = bk;
                        *(u8**)(bk + 0x8) = fd;
                    }
                    if (nchunk != *(u8**)(arg + 0x30)) {
                        u32 nnext = *(u32*)(nchunk + nsize + 0x4);
                        *(u32*)(nchunk + 0x4) = nsize;
                        if (!(nnext & 1)) {
                            u8* fd = *(u8**)(nchunk + 0x8);
                            u8* bk = *(u8**)(nchunk + 0xC);
                            size += nsize;
                            *(u8**)(fd + 0xC) = bk;
                            *(u8**)(bk + 0x8) = fd;
                        }
                        u8* first = *(u8**)(unsorted + 0x8);
                        *(u8**)(unsorted + 0x8) = p;
                        *(u8**)(first + 0xC) = p;
                        *(u32*)(p + 0x4) = size | 1;
                        *(u8**)(p + 0xC) = unsorted;
                        *(u8**)(p + 0x8) = first;
                        *(u32*)(p + size) = size;
                    } else {
                        // next chunk is the top chunk: merge into it
                        *(u32*)(p + 0x4) = (size + nsize) | 1;
                        *(u8**)(arg + 0x30) = p;
                    }
                    p = next;
                } while (p != NULL);
            }
            u8** cur = bin;
            bin++;
            if (cur == binEnd) break;
        }
        return;
    }
    // first use: every bin head points at itself (bins 1..95, 8 bytes apart)
    for (s32 i = 1; i <= 95; i++) {
        u8* b = arg + 0x30 + i * 8;
        *(u8**)(b + 0xC) = b;
        *(u8**)(b + 0x8) = b;
    }
    *(s32*)(arg + 0x34C) = 0;
    *(s32*)(arg + 0x358) = 0;
    *(s32*)(arg + 0x350) = 0x40000;
    *(s32*)(arg + 0x348) = 0x40000;
    *(u32*)(arg + 0x364) = *(u32*)(arg + 0x364) & ~1u;
    *(u32*)(arg + 0x0) = (*(u32*)(arg + 0x0) & 3) | 0x50;
    *(u8**)(arg + 0x30) = arg + 0x38;
    *(s32*)(arg + 0x360) = 0x1000;
}
}
