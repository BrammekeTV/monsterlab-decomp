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

void  fn_8018DEF4(void* sets);                                   // 0x8018DEF4

void  UIScreen_StopLoopingSfx(void* obj);                                    // 0x80199C30
void  UIWidgetWalkTree(void* obj, void* cb, void* arg);               // 0x8019BFF8
s32   fn_80199094(void* obj);                                    // 0x80199094
s32   UIParticleEffect_ReleaseIfDone(void* obj);                                    // 0x80199100

s32   MemOwnsPointer(void* p);                                      // 0x801D4790
void  fn_801D65C0(void);                                         // 0x801D65C0

void  fn_801EF070(u8* heap, void* p);                            // 0x801EF070

void* UIWidgetFindChild(void* widget, u32 hash);                 // 0x80199AEC

extern u8 gMainHeap[];               // 0x8047CAC0 (engine heaps, second one at +0x394)

extern u8 sMemPoolObj[];               // 0x805FB7A8 (+4: second heap enabled)

extern u32 gFreeCallsHi;                // 0x805FB7D8 (free call counter, high word)
extern u32 gFreeCallsLo;                // 0x805FB7DC (free call counter, low word)

}

extern "C++" void* gScreenSets;         // 0x805FB654

extern "C" {

// 0x80198A8C
// Removes widget arg1 from screen set arg0: clears its callbacks, drops it from the set's widget
// list (list at +0x40, count at +0x60) and, if no remaining widget is a blocking type, calls
// fn_801D65C0. Returns 0, or -1 if the widget was not in the set.
s32 UIScreenSet_RemoveWidget(u8* arg0, u8* arg1) {
    fn_8018DEF4(gScreenSets);
    *(s32*)((u8*)gScreenSets + 0x74) = 0;
    UIWidgetWalkTree(arg1, (void*)fn_80199094, NULL);
    UIWidgetWalkTree(arg1, (void*)UIParticleEffect_ReleaseIfDone, NULL);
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
