// Small functions: fix-up callbacks after load, frame effects, camera freeze, friend code entry,
// friends list (0x8004FE40 - 0x801DB7E0).
#include <string.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70

void* MemAllocCounted(s32 n);                                            // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                          // 0x80209814

extern u8   gAlertPlayer;           ORIG(0x805F902C)

extern u32  gFriendDisplayOrder[];         // 0x803F0E30 (slot table)

extern s32  gFriendListIndex;           // 0x805FB35C (list index)
extern s32  gFriendListScrollOffset;           // 0x805FB360 (list scroll offset)

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

}

extern "C" {

// 0x8013B4A8
// Selects list row a0 on the current page: hides the floaty, plays a click and records the
// friend slot's player index for alerts.
void FriendListSetSelectedSlot(BOOL a0) {
    FriendListHideFloaty(TRUE);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xFBD5E144u, 0, 0, 0, 0, 0);
    s32 base = gFriendListIndex;
    gFriendListScrollOffset = a0;
    gAlertPlayer = (u8)gFriendDisplayOrder[base + a0];
}

}  // extern "C"
