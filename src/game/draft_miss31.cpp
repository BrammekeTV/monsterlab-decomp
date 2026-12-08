// Missing functions batch 31: lightning-manager part selection (LT_SelectPartIndex), combat part set-up
// (CharacterBuildFighter), string table lookup (PartTextGetString), screen widget removal (UIScreenSet_RemoveWidget), the engine
// memory allocator (MemAlloc / MemFree), effect slot removal (AttachedEffects_RemoveById), the matchup screen
// callbacks (LoadLevel, LoginPoller, LostOpponent, MPNameEntryUpdateCursor, MatchupPreInit,
// MonsterSelectInit / Update) and the overlay-mesh alpha callbacks.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

void* LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);  // 0x8003DDE8 (returns the part's entity id)
void  CharacterSetLimb(u8* p, s32 idx, void* elem);                   // 0x8004C718
void* LimbCreateSlot(u8* id, u8* part);                           // 0x8004FFB4

void  fn_8018DEF4(void* sets);                                   // 0x8018DEF4

void  UIScreen_StopLoopingSfx(void* obj);                                    // 0x80199C30
void  UIWidgetWalkTree(void* obj, void* cb, void* arg);               // 0x8019BFF8
s32   fn_80199094(void* obj);                                    // 0x80199094
s32   fn_80199100(void* obj);                                    // 0x80199100

void* MemAllocCounted(s32 n);                                        // 0x801D40E0
s32   MemOwnsPointer(void* p);                                      // 0x801D4790
void  fn_801D65C0(void);                                         // 0x801D65C0

void  fn_801EF070(u8* heap, void* p);                            // 0x801EF070
void* Heap_AllocAligned(u8* obj, s32 a, s32 v);                   // 0x801EF6E8

u8*   Fighter_Init(u8* p, s32 a);                                 // 0x8020E530 (a is really an owner pointer)
u32    fn_8021D310(u8* p);                                        // 0x8021D310
u32    fn_8021D318(u8* p);                                        // 0x8021D318

void* MemAllocDefault(u32 size);                                 // 0x801D4F18 (default allocator)
s32   PartGetCurrentHealth(const PartInstance* p);               // 0x8021EF68

void* UIWidgetFindChild(void* widget, u32 hash);                 // 0x80199AEC

extern "C++" void UpdateAllZoneEntities(void);                   // 0x80010228
s32   WorldGetPhase(void* world);                                // 0x800D83A8

extern u8 gGame[];                      // 0x803B53A0

extern u8 gWorldState[];                // 0x803E6D00 (first word: world pointer)

extern u8* gMemPools;                // 0x803C7404 (memory pool records, 0x20 bytes each)

extern u8 gMainHeap[];               // 0x8047CAC0 (engine heaps, second one at +0x394)

extern "C" s32 gCurrentMemPool;                // 0x805F95F8 (current memory pool index, -1 = none)

extern s32 lbl_805FB038;                // 0x805FB038 (number of combat part zones)

extern s32* gPoolAllocBytes;               // 0x805FB798 (per-pool allocated byte counters)
extern s32* lbl_805FB79C;               // 0x805FB79C (per-pool allocation counters)
extern u8 sMemPoolObj[];               // 0x805FB7A8 (+4: second heap enabled)
extern u32 gAllocCallsHi;                // 0x805FB7D0 (alloc call counter, high word)
extern u32 gAllocCallsLo;                // 0x805FB7D4 (alloc call counter, low word)
extern u32 gFreeCallsHi;                // 0x805FB7D8 (free call counter, high word)
extern u32 gFreeCallsLo;                // 0x805FB7DC (free call counter, low word)
extern u8 lbl_805FB7E1;                 // 0x805FB7E1 (pool allocation disabled flag)

}

extern "C++" void* gScreenSets;         // 0x805FB654

extern "C++" s32 gZoneResourceSize;     // 0x805FB94C

extern "C" {

// 0x8004DAF8
// Builds the part-record for a combat creature c (stored at c+0xC4C) and creates the entity for
// each of its five part slots (c+0x89C); slots without a living part decrement the part zone count.
// In phase 2/4 with a == 0 the entities are then resolved through the world resource table.
// Returns the new record.
void* CharacterBuildFighter(void* c, s32 a, s32 b) {
    u8* chr = (u8*)c;
    u8* rec = (u8*)MemAllocCounted(0x68);
    if (rec != NULL) {
        u8* owner = chr;
        if (chr != NULL) owner = chr + 0xC48;
        rec = Fighter_Init(rec, (s32)(intptr_t)owner);  // lint:ok owner pointer passed through an s32 parameter
    }
    *(s32*)(rec + 0x14) = *(s32*)(chr + 0x8DC);
    *(u8*)(rec + 0x18) = fn_8021D318(chr + 0x898);
    *(u8*)(rec + 0x19) = fn_8021D310(chr + 0x898);
    *(u8**)(chr + 0xC4C) = rec;

    s32 resolve = 0;
    if ((WorldGetPhase(gGame + 0xD5F0) == 2 || WorldGetPhase(gGame + 0xD5F0) == 4) && a == 0) resolve = 1;

    for (s32 k = 0; k < 5; k++) {
        PartInstance* p = *(PartInstance**)(chr + 0x89C + k * 4);
        if (p != NULL) {
            s32 def = p->defIndex;
            if (def != -1 && (PartGetCurrentHealth(p) > 0 || k == 1 || k == 4)) {
                *(s32*)(chr + 0xC6C + k * 4) = (s32)(intptr_t)LimbSpawnForPart(p, k, def, resolve, b);
            } else {
                *(s32*)(chr + 0xC6C + k * 4) = 0;
                lbl_805FB038 -= 1;
            }
        } else {
            lbl_805FB038 -= 1;
        }
    }
    PartInstance* extra = *(PartInstance**)(chr + 0x8AC);
    if (extra != NULL) PartGetCurrentHealth(extra);

    if (resolve != 0) {
        for (s32 k = 0; k < 5; k++) {
            s32 id = *(s32*)(chr + 0xC6C + k * 4);
            if (id != 0) {
                if ((u32)id < 0x3E8u) {
                    u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + (id - 1) * gZoneResourceSize;
                    *(s32*)(chr + 0xC6C + k * 4) = *(s32*)(res + 0x10C);
                }
                void* e = LimbCreateSlot((u8*)(*(void**)(chr + 0xC6C + k * 4)), (u8*)(*(void**)(chr + 0x89C + k * 4)));
                if (e != NULL) CharacterSetLimb(chr, k, e);
            }
        }
        UpdateAllZoneEntities();
    }
    return rec;
}

// 0x80198A8C
// Removes widget arg1 from screen set arg0: clears its callbacks, drops it from the set's widget
// list (list at +0x40, count at +0x60) and, if no remaining widget is a blocking type, calls
// fn_801D65C0. Returns 0, or -1 if the widget was not in the set.
s32 UIScreenSet_RemoveWidget(u8* arg0, u8* arg1) {
    fn_8018DEF4(gScreenSets);
    *(s32*)((u8*)gScreenSets + 0x74) = 0;
    UIWidgetWalkTree(arg1, (void*)fn_80199094, NULL);
    UIWidgetWalkTree(arg1, (void*)fn_80199100, NULL);
    UIScreen_StopLoopingSfx(arg1);

    s32 count = *(s32*)(arg0 + 0x60);
    s32 i = 0;
    for (s32 n = count; n > 0; n--) {
        if (*(u8**)(arg0 + 0x40 + i * 4) == arg1) break;
        i++;
    }
    if (i >= count) return -1;

    while (i < *(s32*)(arg0 + 0x60) - 1) {
        *(u8**)(arg0 + 0x40 + i * 4) = *(u8**)(arg0 + 0x44 + i * 4);
        i++;
    }
    *(u8**)(arg0 + 0x40 + i * 4) = NULL;
    *(s32*)(arg0 + 0x60) = *(s32*)(arg0 + 0x60) - 1;

    s32 found = 0;
    for (s32 j = 0; j < *(s32*)(arg0 + 0x60); j++) {
        u8* w = *(u8**)(arg0 + 0x40 + j * 4);
        if (w == NULL) continue;
        u32 type = *(u32*)w;
        if (type == 0x6825C6AEu) {  // "loading"
            found = 1;
        } else if (type == 0x1B6732BBu) {
            u8* child = (u8*)UIWidgetFindChild(w, 0x8DC6BEC1u);
            if (*(u32*)(child + 0x64) & 2) found = 1;
        }
        if (found) break;
    }
    if (found == 0) fn_801D65C0();
    return 0;
}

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
        if (lbl_805FB7E1 != 0) return (void*)1;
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

// Returns the engine heap (gMainHeap or the second heap at +0x394) whose address range
// (+0x37C - 0x10 .. +0x384, resp. +0x710 - 0x10 .. +0x718) contains p, or NULL.
static u8* HeapFor(void* p) {
    if (p == NULL) return NULL;
    u8* b = (u8*)p;
    if (b >= *(u8**)(gMainHeap + 0x37C) - 0x10 && b < *(u8**)(gMainHeap + 0x384)) return gMainHeap;
    if (*(s32*)(sMemPoolObj + 4) != 0 && b >= *(u8**)(gMainHeap + 0x710) - 0x10 &&
        b < *(u8**)(gMainHeap + 0x718))
        return gMainHeap + 0x394;
    return NULL;
}

// 0x801D52D0
// Engine free: pool memory (MemOwnsPointer) is ignored; otherwise counts the call and releases p
// into whichever heap owns it.
void MemFree(void* arg0) {
    if (MemOwnsPointer(arg0) != 0) return;
    gFreeCallsLo += 1;
    if (gFreeCallsLo == 0) gFreeCallsHi += 1;
    u8* heap = HeapFor(arg0);
    if (heap != NULL) fn_801EF070(heap, arg0);
}

}  // extern "C"
