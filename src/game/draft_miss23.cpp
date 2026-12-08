// Misc functions: Sir loader (SirLoad / SirFinishLoad), GrowJuice (seed / launcher / tentacle /
// heart), HeadToFriendslist, HideAlertBox, IncOptionsBrightness, small field initialisers.
#include <stdio.h>
#include <math.h>
#include <string.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void   AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                  // 0x801E4918

s32    SirLoader_PumpRead(u8* ent, s32 flag, f32 t);               // 0x801E6FAC

void   SirFinishLoad(void* loader, void** handle);          // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138

extern u8  gSirLoader[];                  // 0x8048A8F0

extern u8  gAsyncFileQueue[];             // 0x8048A8B4

}

// Ring buffer over capacity cap (head = first index, i = candidate index): true when i is a valid
// slot of the ring.
static inline bool RingIdxValid(s32 head, s32 i, s32 cap) {
    if (i < 0 || i >= cap) return false;
    s32 lo = i, hi = i;
    if (i < head) {
        lo = i + cap;
        hi = i + cap;
    }
    return head <= lo && lo <= hi;
}

// Entry of a 0x88-byte slot array at +0x1C of the loader for ring index i, or NULL.
static inline u8* RingEntry(u8* loader, s32 i) {
    if (RingIdxValid(*(s32*)(loader + 0x10), i, *(s32*)(loader + 0x18)))
        return *(u8**)(loader + 0x1C) + i * 0x88;
    return NULL;
}

// Drops the newest ring index (tail at +0x14, head at +0x10, capacity at +0x18).
static inline void RingPopBack(u8* r) {
    s32 tail = *(s32*)(r + 0x14);
    if (tail == *(s32*)(r + 0x10)) {
        *(s32*)(r + 0x14) = -1;
        *(s32*)(r + 0x10) = -1;
    } else {
        s32 v = tail - 1;
        if (v < 0) v = *(s32*)(r + 0x18) - 1;
        *(s32*)(r + 0x14) = v;
    }
}

extern "C" {

// 0x801E6C44
// Finishes the loads queued for the handle: pops entries off the loader's request ring and runs
// them (SirLoader_PumpRead) until the handle's slot reports done.
void SirFinishLoad(void* loader_, void** handle) {
    u8* loader = (u8*)loader_;
    u32 h = *(u32*)handle;
    u8* slot;
    if (h == 0xFFFFFFFFu) {
        slot = NULL;
    } else {
        slot = *(u8**)(loader + 0x4) + (h & 0x7F) * 0x88;
        if ((h >> 7) != *(u32*)(slot + 0x74)) slot = NULL;
    }
    while (slot != NULL && *(s32*)(slot + 0x4) != 0) {
        AsyncFile_PumpQueue(gAsyncFileQueue, 1, 0.0f);
        if (*(s32*)(loader + 0x10) >= 0 && *(s32*)(loader + 0x14) >= 0) {
            u8* ent = RingEntry(loader, *(s32*)(loader + 0x14));
            while (ent != NULL && *(s32*)(ent + 0x70) != 0) {
                RingPopBack(loader);
                ent = RingEntry(loader, *(s32*)(loader + 0x14));
            }
            if (ent != NULL && SirLoader_PumpRead(ent, 1, 0.01f) == 1) {
                *(s32*)(ent + 0x4) = 0;
                RingPopBack(gSirLoader);
            }
        }
    }
}

}  // extern "C"

extern "C" {

}  // extern "C"

extern "C" {

}  // extern "C"
