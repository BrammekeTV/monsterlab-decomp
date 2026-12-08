// Decompiled from drafts: WorldPostUpdate, WorldZoneDistanceBudget, fn_80131A1C, PadButtonReleasedEdge, EventTargetList_Add, fn_8012CD90.
// EventTargetList_Add / fn_8012CD90 access 4-byte pointer slots in game data: written with `*(u8**)` at the
// original offsets (the PC build is Win32 for now, so the slots keep their 4-byte size).
#include "types.h"

struct Locator;

extern "C" {

void*    IdPoolNext(void* pool);                                 // 0x801E6EB0

void*    WorldFindLocator(u8* world, u32 hash);                // 0x8012AA50

void     fn_80137684(u8* world, s32 slot);                       // 0x80137684

extern u8  gSirLoader[];             // 0x8048A8F0
extern u8  gWorldState[];         // 0x803E6D00
extern u8* gEventTargetList;          // 0x805FB2E8 (list of event targets, count at +0x114)

}

extern "C" {

// 0x80131A1C
// Thin wrapper: tail-calls fn_80137684 with the same arguments.
void fn_80131A1C(u8* world, s32 slot) {
    return fn_80137684(world, slot);
}

// 0x8012636C
// Appends an entry to the event-target list (gEventTargetList, count at +0x114, 8 bytes per entry at
// +0x118): looks up the two locators by hash; the entry is kept (count++) only if both exist.
s32 EventTargetList_Add(u32 hashA, u32 hashB) {
    s32 ok = 0;
    u8* t = gEventTargetList;
    void* a = (Locator*)WorldFindLocator((u8*)gWorldState, hashA);
    *(void**)(t + *(s32*)(t + 0x114) * 8 + 0x118) = a;
    t = gEventTargetList;
    void* b = (Locator*)WorldFindLocator((u8*)gWorldState, hashB);
    *(void**)(t + *(s32*)(t + 0x114) * 8 + 0x11c) = b;
    u8* list = gEventTargetList;
    s32 n = *(s32*)(list + 0x114);
    u8* entry = list + n * 8;
    if (*(u8**)(entry + 0x118) != NULL && *(u8**)(entry + 0x11c) != NULL) {
        ok = 1;
        *(s32*)(list + 0x114) = n + 1;
    }
    return ok;
}

// 0x8012CD90
// Resets the four flag bytes at +0x120..+0x123 and gives the object two fresh ids from gSirLoader
// (pointer slots at +0x118 and +0x11C).
void fn_8012CD90(u8* arg0) {
    *(u8*)(arg0 + 0x121) = 0;
    *(u8*)(arg0 + 0x120) = 0;
    *(u8*)(arg0 + 0x122) = 0;
    *(u8*)(arg0 + 0x123) = 0;
    *(void**)(arg0 + 0x118) = IdPoolNext(gSirLoader);
    *(void**)(arg0 + 0x11c) = IdPoolNext(gSirLoader);
}

}  // extern "C"
