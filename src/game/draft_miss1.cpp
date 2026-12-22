// Miscellaneous functions: event queues, heap wrappers, script table, audio voices.
#include "types.h"
#include <stdarg.h>
#include <stdio.h>

extern "C" {
#include "game/script_callbacks.h"
}

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern "C" {

s32    Entity_GetZoneResourceIndex(u8* p);                                       // 0x801B5A60
s32    EventTargetAccepts(u8* sender, u32 id);                          // 0x801B9F14

void   Heap_Free(u8* heap, void* p);                           // 0x801EF070 (heap free)
u32 EventQueue_InsertSorted(u32 key);                                    // 0x801F2C10
void   Net_PumpPackets(void);                                        // 0x801F357C
void   Net_SubmitCurrentPacket(void);                                        // 0x801F3BB8
void   Net_FlushPackets(void);                                        // 0x801F401C
s32    NetPacketBuf_HasRoom(u8* p, s32 id);                               // 0x801F5B44
void*  NetPacketBuf_Append(u8* p, s32 id, s32 a, s32 b, s32 c, s32 d);   // 0x801F5BB8

s32    MemOwnsPointer(void* p);                                     // 0x801D4790

void   operator_delete(void* p);                                 // 0x801D426C
void*  MemAllocCounted(s32 size);                                    // 0x801D40E0

extern const char lbl_80360278[];    // 0x80360278 (character-not-found log format)

extern ScriptFunc gScriptFuncs[];    // 0x80484230

extern u8   gMainHeap[];          // 0x8047CAC0 (main heap; second heap at +0x394)

extern s32  gEventPacketSizes[];          // 0x80386064 table (read at idx - 0x5F)
extern s32  gEventFallbackScriptIndex;            // script function index for the fallback call

extern u8   sMemPoolObj[];          // 0x805FB7A8 (+0 MEM2 heap base, +4 second heap enabled)

extern u32  gFreeCountHi;            // 0x805FB7B8 (free count, high word)
extern u32  gFreeCountLo;            // 0x805FB7BC (free count, low word)

extern u8*  gNetCurrentPacket;            // 0x805FB95C (event pool)
extern void* gNetDriver;           // 0x805FB964 (object with a virtual ready check at vtable +0x34)
extern s32  gNetActive;            // 0x805FB970
extern s32  gNetEnabled;            // 0x805FB974
extern s32  gNetThrottled;            // 0x805FB994
extern u32  gWorldLockFlag;            // 0x805FB9A4 (lock flag)
extern u32  gEventPostCurrentSize;            // 0x805FB9B0 (current posted size)
extern s32  gEventPostTotalSize;            // 0x805FB9B8 (total posted size)
extern u32  gEventPostPeakSize;            // 0x805FB9C0 (peak posted size)
extern u32  lbl_805FB9C8;            // 0x805FB9C8 (peak posted size, second counter)

}

// 64-bit counter kept as two big-endian words (hi, lo): *hi:*lo += v.
static inline void Add64(u32* hi, u32* lo, u32 v) {
    u32 old = *lo;
    u32 nw = old + v;
    *lo = nw;
    *hi += (nw < old);
}

// Appends a 16-byte slot to a 0x40-entry ring buffer in q (head index at headOff, tail index at
// tailOff, slots at dataOff). Advances the tail when the head catches up. Returns the new slot.
static inline u8* RingPush(u8* q, u32 headOff, u32 tailOff, u32 dataOff) {
    u32 h = *(u32*)(q + headOff);
    u32 nh = h + 1;
    *(u32*)(q + headOff) = nh;
    u8* e = q + h * 0x10 + dataOff;
    if (nh == 0x40) *(u32*)(q + headOff) = 0;
    u32 t = *(u32*)(q + tailOff);
    if (*(u32*)(q + headOff) == t) {
        u32 nt = t + 1;
        *(u32*)(q + tailOff) = nt;
        if (nt == 0x40) *(u32*)(q + tailOff) = 0;
    }
    return e;
}

// True when p lies inside the heap block described at heap+base (start-0x10 <= p < end).
static inline BOOL InHeap(u8* heap, u32 startOff, u32 endOff, u8* p) {
    return p >= *(u8**)(heap + startOff) - 0x10 && p < *(u8**)(heap + endOff);
}

extern "C" {

void PortEventLog(const void* sender, u32 id, s32 a, s32 b);   // port_runtime.cpp: PORT_EVENT_LOG

// 0x801BA190
// Pushes an event (sender, id, two args) on the queue in q, unless dedupe is set and the
// duplicate check finds it. Then offers it to the filter callback at +0xC28 and, when accepted,
// pushes it on the second queue as well.
void EventSend(u8* q, u8* sender, void* unused, u32 id, s32 a4, s32 a5, s32 dedupe, s32 unused2) {
    (void)unused;
    (void)unused2;
    s32 dup = 0;
    if (dedupe != 0) dup = EventTargetAccepts(sender, id);
    if (dup != 0) return;
    PortEventLog(sender, id, a4, a5);       // PORT_EVENT_LOG (port_runtime.cpp)
    u8* e = RingPush(q, 0x8, 0x4, 0x10);
    if (e != NULL) {
        *(u8**)(e + 0x0) = sender;
        *(u32*)(e + 0x4) = id;
        *(s32*)(e + 0x8) = a4;
        *(s32*)(e + 0xC) = a5;
    }
    if (*(void**)(q + 0xC28) != NULL) {
        struct { u8* sender; u32 id; s32 a4; s32 a5; } ev;
        ev.sender = sender;
        ev.id = id;
        ev.a4 = a4;
        ev.a5 = a5;
        if ((*(s32 (**)(void*))(q + 0xC28))(&ev) != 0) {
            u8* e2 = RingPush(q, 0x820, 0x81C, 0x828);
            if (e2 != NULL) {
                *(u8**)(e2 + 0x0) = sender;
                *(u32*)(e2 + 0x4) = id;
                *(s32*)(e2 + 0x8) = a4;
                *(s32*)(e2 + 0xC) = a5;
            }
            *(u32*)(q + 0x824) = *(u32*)(q + 0x820);
        }
    }
}

// 0x801D4980
// Frees a heap block: counts the free, then releases it to whichever heap contains it.
void BufferFree(void* p) {
    u8* b = (u8*)p;
    if (b == NULL || MemOwnsPointer(b) != 0) return;
    Add64(&gFreeCountHi, &gFreeCountLo, 1);
    if (InHeap(gMainHeap, 0x37C, 0x384, b)) {
        Heap_Free(gMainHeap, b);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) != 0 && InHeap(gMainHeap, 0x710, 0x718, b)) {
        Heap_Free(gMainHeap + 0x394, b);
    }
}

// 0x801F3918
// Posts event id for the sender (target) to the event pool. Does nothing unless the session is
// ready; updates the posted-size counters from the script function size callback and returns the
// pool's new event.
void* EventPost(s32 id, void* sender) {
    u8* target = (u8*)sender;
    s32 ready;
    if (gNetActive == 0 || gNetEnabled == 0) return NULL;
    ready = 0;
    if (gNetDriver != NULL &&
        (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) {
        ready = 1;
    }
    if (ready == 0) return NULL;
    if (gNetCurrentPacket == NULL) return NULL;
    if (gWorldLockFlag != 0) return NULL;
    if (gNetThrottled != 0) {
        ready = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) {
            ready = 1;
        }
        if (ready == 0) gNetThrottled = 0;
    }
    s32 var_r28 = 0;
    u16 var_r29 = 0;
    s32 var_r30 = 0;
    s32 var_r31 = 0;
    if (target != NULL) {
        u8* child = *(u8**)(target + 0x4);
        if (child != NULL && ((((*(u32*)(target + 0xB8)) >> 2) & 1) ^ 1) != 0) {
            var_r31 = 1;
            var_r29 = *(u16*)(child + 0x32);
            var_r30 = (*(u32*)(*(u8**)(target + 0x4) + 0x1C) >> 3) & 1;
            if (gNetActive != 0 && gNetEnabled != 0) {
                var_r28 = Entity_GetZoneResourceIndex(target);
            } else {
                var_r28 = 0;
            }
        }
    }
    if (NetPacketBuf_HasRoom(gNetCurrentPacket, id) == 0) {
        Net_SubmitCurrentPacket();
        Net_FlushPackets();
        Net_PumpPackets();
        if (gNetCurrentPacket == NULL) {
            EventQueue_InsertSorted(0xFFFA0400);
            return NULL;
        }
    }
    if (gNetCurrentPacket == NULL) return NULL;
    s32 size;
    if ((u32)id >= 0x5F && (u32)id <= 0x7F) {
        size = gEventPacketSizes[id - 0x5F];
    } else {
        ScriptFunc* f = &gScriptFuncs[gEventFallbackScriptIndex];
        size = ((s32 (*)(s32, ScriptFunc*))f->fn)(id, f);
    }
    u32 cur = gEventPostCurrentSize + (u32)size;
    gEventPostCurrentSize = cur;
    gEventPostTotalSize += size;
    if (cur > gEventPostPeakSize) gEventPostPeakSize = cur;
    if (cur > lbl_805FB9C8) lbl_805FB9C8 = cur;
    return NetPacketBuf_Append(gNetCurrentPacket, id, var_r31, var_r30, var_r29, var_r28);
}

// 0x801D426C
// operator delete: counts the free and releases the block to whichever heap contains it.
void operator_delete(void* p) {
    u8* b = (u8*)p;
    Add64(&gFreeCountHi, &gFreeCountLo, 1);
    if (b == NULL) return;
    if (InHeap(gMainHeap, 0x37C, 0x384, b)) {
        Heap_Free(gMainHeap, b);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) == 0) return;
    if (InHeap(gMainHeap, 0x710, 0x718, b)) Heap_Free(gMainHeap + 0x394, b);
}

}  // extern "C"
