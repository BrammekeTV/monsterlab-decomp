// Miscellaneous functions: event queues, heap wrappers, script table, audio voices.
#include "types.h"
#include <stdarg.h>
#include <stdio.h>

extern "C" {
#include "game/script_callbacks.h"
}

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern "C++" s32   gZoneResourceSize;  // 0x805FB94C

extern "C" {

u8*    GetGlobalSettings(void);                                  // 0x801D2BF8
s32 HeapInit(u8* arg0, u8* arg1, u32 arg2);              // 0x801EF8DC

void   SysInit(void);
void*  SysAllocMEM2Block(u32 size);                              // 0x801FAEB0
BOOL   ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

s32    Entity_GetZoneResourceIndex(u8* p);                                       // 0x801B5A60
s32    EventTargetAccepts(u8* sender, u32 id);                          // 0x801B9F14
ScriptValue ScriptHook_Run(u8* a, u8* b, u32* code);               // 0x801E1BD4

void*  fn_801EEB20(u8* heap, u32 size);                          // 0x801EEB20 (heap alloc)
void   fn_801EF070(u8* heap, void* p);                           // 0x801EF070 (heap free)
u32 EventQueue_InsertSorted(u32 key);                                    // 0x801F2C10
void   Movie_PumpPackets(void);                                        // 0x801F357C
void   fn_801F3BB8(void);                                        // 0x801F3BB8
void   Movie_FlushPackets(void);                                        // 0x801F401C
s32    fn_801F5B44(u8* p, s32 id);                               // 0x801F5B44
void*  MoviePacketBuf_Append(u8* p, s32 id, s32 a, s32 b, s32 c, s32 d);   // 0x801F5BB8
BOOL   NetDriver_IsServerOrOffline(void);                                        // 0x801F5220

s32    MemOwnsPointer(void* p);                                     // 0x801D4790
void*  fn_80330D80(s32 size);                                    // 0x80330D80 (malloc)

u32    Crc32CaseFolded(const char* s);                               // 0x80143A5C

u32    StringHash(const char* s);                                // 0x801EB704
void   operator_delete(void* p);                                 // 0x801D426C
void*  MemAllocCounted(s32 size);                                    // 0x801D40E0

extern const char lbl_80360278[];    // 0x80360278 (character-not-found log format)

extern u8   gWorldState[];           // 0x803E6D00 (first word: pointer to the world block)
extern ScriptFunc gScriptFuncs[];    // 0x80484230

extern u8   gMainHeap[];          // 0x8047CAC0 (main heap; second heap at +0x394)

extern s32  lbl_80386064[];          // 0x80386064 table (read at idx - 0x5F)
extern s32  gEventFallbackScriptIndex;            // script function index for the fallback call
extern s32  gScriptFuncCapacity;            // 0x805F9650 (script table capacity)
extern s32  gScriptFuncCount;            // 0x805FB880 (script table entry count)

extern u8   sMemPoolObj[];          // 0x805FB7A8 (+0 MEM2 heap base, +4 second heap enabled)
extern u32  gAllocCountHi;            // 0x805FB7B0 (alloc count, high word)
extern u32  gAllocCountLo;            // 0x805FB7B4 (alloc count, low word)
extern u32  gFreeCountHi;            // 0x805FB7B8 (free count, high word)
extern u32  gFreeCountLo;            // 0x805FB7BC (free count, low word)
extern u32  gAllocBytesHi;            // 0x805FB7C0 (alloc bytes, high word)
extern u32  gAllocBytesLo;            // 0x805FB7C4 (alloc bytes, low word)
extern u8*  gGlobalBinaryField844;            // 0x805FB888 (table for zone id 0x1FF)
extern u8*  lbl_805FB95C;            // 0x805FB95C (event pool)
extern void* lbl_805FB964;           // 0x805FB964 (object with a virtual ready check at vtable +0x34)
extern s32  lbl_805FB970;            // 0x805FB970
extern s32  lbl_805FB974;            // 0x805FB974
extern s32  lbl_805FB994;            // 0x805FB994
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

// Sum of the global settings counters used to bound the zone id.
static inline s32 GlobalSetting(u32 off) { return *(s32*)(GetGlobalSettings() + off); }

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

// 0x801BA2FC
// Pushes an event on the third queue in q when the session is active (or the id is 0x6C938971)
// and a sender is given.
void EventSendTo(u8* q, u8* sender, void* unused, u32 id, s32 a4, s32 a5) {
    (void)unused;
    if ((NetDriver_IsServerOrOffline() != 0 || id == 0x6C938971u) && sender != NULL) {
        u8* e = RingPush(q, 0x414, 0x410, 0x41C);
        if (e != NULL) {
            *(u8**)(e + 0x0) = sender;
            *(u32*)(e + 0x4) = id;
            *(s32*)(e + 0x8) = a4;
            *(s32*)(e + 0xC) = a5;
        }
    }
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

// 0x801D4980
// Frees a heap block: counts the free, then releases it to whichever heap contains it.
void BufferFree(void* p) {
    u8* b = (u8*)p;
    if (b == NULL || MemOwnsPointer(b) != 0) return;
    Add64(&gFreeCountHi, &gFreeCountLo, 1);
    if (InHeap(gMainHeap, 0x37C, 0x384, b)) {
        fn_801EF070(gMainHeap, b);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) != 0 && InHeap(gMainHeap, 0x710, 0x718, b)) {
        fn_801EF070(gMainHeap + 0x394, b);
    }
}

// 0x801DC91C
// Adds a script function to the table (hash of its name, signature type, code pointer).
// Returns its index, or -1 when the table is full; 0 when no name is given.
s32 RegisterScriptFunc(const char* name, s32 type, void* fn) {
    if (name == NULL) return 0;
    u32 hash = StringHash(name);
    s32 idx = -1;
    if ((u32)gScriptFuncCount < (u32)gScriptFuncCapacity) {
        idx = gScriptFuncCount;
        gScriptFuncCount++;
    }
    if (idx != -1) {
        ScriptFunc* f = &gScriptFuncs[idx];
        f->hash = hash;
        f->type = (u32)type;
        f->fn = fn;
    }
    return idx;
}

// 0x801F3918
// Posts event id for the sender (target) to the event pool. Does nothing unless the session is
// ready; updates the posted-size counters from the script function size callback and returns the
// pool's new event.
void* EventPost(s32 id, void* sender) {
    u8* target = (u8*)sender;
    s32 ready;
    if (lbl_805FB970 == 0 || lbl_805FB974 == 0) return NULL;
    ready = 0;
    if (lbl_805FB964 != NULL &&
        (*(s32 (**)(void*))(*(u8**)lbl_805FB964 + 0x34))(lbl_805FB964) != 0) {
        ready = 1;
    }
    if (ready == 0) return NULL;
    if (lbl_805FB95C == NULL) return NULL;
    if (gWorldLockFlag != 0) return NULL;
    if (lbl_805FB994 != 0) {
        ready = 0;
        if (lbl_805FB970 != 0 && lbl_805FB974 != 0 && lbl_805FB964 != NULL &&
            (*(s32 (**)(void*))(*(u8**)lbl_805FB964 + 0x34))(lbl_805FB964) != 0) {
            ready = 1;
        }
        if (ready == 0) lbl_805FB994 = 0;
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
            if (lbl_805FB970 != 0 && lbl_805FB974 != 0) {
                var_r28 = Entity_GetZoneResourceIndex(target);
            } else {
                var_r28 = 0;
            }
        }
    }
    if (fn_801F5B44(lbl_805FB95C, id) == 0) {
        fn_801F3BB8();
        Movie_FlushPackets();
        Movie_PumpPackets();
        if (lbl_805FB95C == NULL) {
            EventQueue_InsertSorted(0xFFFA0400);
            return NULL;
        }
    }
    if (lbl_805FB95C == NULL) return NULL;
    s32 size;
    if ((u32)id >= 0x5F && (u32)id <= 0x7F) {
        size = lbl_80386064[id - 0x5F];
    } else {
        ScriptFunc* f = &gScriptFuncs[gEventFallbackScriptIndex];
        size = ((s32 (*)(s32, ScriptFunc*))f->fn)(id, f);
    }
    u32 cur = gEventPostCurrentSize + (u32)size;
    gEventPostCurrentSize = cur;
    gEventPostTotalSize += size;
    if (cur > gEventPostPeakSize) gEventPostPeakSize = cur;
    if (cur > lbl_805FB9C8) lbl_805FB9C8 = cur;
    return MoviePacketBuf_Append(lbl_805FB95C, id, var_r31, var_r30, var_r29, var_r28);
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

// 0x80142EF8
// sprintf (formats into buf, returns the length).
int SysSprintf(char* buf, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsprintf(buf, fmt, ap);
    va_end(ap);
    return r;
}

// 0x801E0054
// Runs a trigger action word: bits 1-4 give the kind, the low 18 bits the index. Kind 2 runs the
// action from a zone's action table (zone id in bits 5-13); kind 4 calls a registered script
// function (types 0x16 / 0x1D return a value, 0x2F / 0x4E do not). The result (r3) is not used by callers.
s32 TriggerDoAction(void* action, void* a1, void* a2) {
    u8* obj = (u8*)a1;
    ScriptValue result = 0;
    u32 w = *(u32*)action;
    u32 kind = (w >> 27) & 0xF;
    u32 idx = w & 0x3FFFF;
    if (kind == 2) {
        s32 zone = (s32)((w >> 18) & 0x1FF);
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* tbl = NULL;
            if (zone == 0x1FF) {
                tbl = gGlobalBinaryField844;
            } else if (zone >= 0) {
                s32 sum = GlobalSetting(0x80);
                sum += GlobalSetting(0x68);
                sum += GlobalSetting(0x84);
                sum += GlobalSetting(0x88);
                sum += GlobalSetting(0x8C);
                sum += GlobalSetting(0x90);
                sum += GlobalSetting(0x94);
                sum += GlobalSetting(0x98);
                sum += GlobalSetting(0x6C);
                sum += GlobalSetting(0x70);
                sum += GlobalSetting(0x74);
                sum += GlobalSetting(0x78);
                sum += GlobalSetting(0x7C);
                if (zone < sum + 1) {
                    tbl = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
                    tbl = *(u8**)(tbl + 0xD4);
                }
            }
            if (tbl != NULL && idx < *(u32*)tbl) {
                result = ScriptHook_Run(obj, (u8*)a2, *(u32**)(*(u8**)(tbl + 0x4) + idx * 4));
            }
        }
    } else if (kind == 4) {
        // The index can only be -1 here if the mask were wider; kept as in the original.
        u32 type = (idx == 0xFFFFFFFFu) ? 0 : gScriptFuncs[idx].type;
        ScriptFunc* f = &gScriptFuncs[idx];
        typedef ScriptValue (*ScriptCb)(void*, ScriptFunc*);
        switch (type) {
        case 0x2F:
            if (obj != NULL) ((ScriptCb)f->fn)(obj, f);
            break;
        case 0x16:
            if (obj != NULL) result = ((ScriptCb)f->fn)(obj, f);
            break;
        case 0x4E:
            if (obj != NULL) {
                u8** slot = *(u8***)(obj + 0xA4);
                if (slot != NULL && *slot != NULL) ((ScriptCb)f->fn)(*slot, f);
            }
            break;
        case 0x1D:
            if (obj != NULL) {
                u8** slot = *(u8***)(obj + 0xA4);
                if (slot != NULL && *slot != NULL) result = ((ScriptCb)f->fn)(*slot, f);
            }
            break;
        }
    }
    return (s32)result;
}

// 0x801EC880
// Finds the index of the 0xC8-byte entry (array at +4, count at +0) whose first word equals key.
// Returns -1 when none matches.
s32 AttachedEffects_FindRecord(u8* tbl, u32 key) {
    s32 n = *(s32*)tbl;
    u32 off = 0;
    s32 idx = 0;
    for (; n > 0; n--) {
        if (key == *(u32*)(*(u8**)(tbl + 0x4) + off)) return idx;
        off += 0xC8;
        idx++;
    }
    return -1;
}

// 0x801D426C
// operator delete: counts the free and releases the block to whichever heap contains it.
void operator_delete(void* p) {
    u8* b = (u8*)p;
    Add64(&gFreeCountHi, &gFreeCountLo, 1);
    if (b == NULL) return;
    if (InHeap(gMainHeap, 0x37C, 0x384, b)) {
        fn_801EF070(gMainHeap, b);
        return;
    }
    if (*(s32*)(sMemPoolObj + 4) == 0) return;
    if (InHeap(gMainHeap, 0x710, 0x718, b)) fn_801EF070(gMainHeap + 0x394, b);
}

// 0x801EB704
// Tail call to the string hash function.
u32 StringHash(const char* s) {
    return Crc32CaseFolded(s);
}

}  // extern "C"
