// Queries and small helpers from the miss25 batch (0x8000CDF4-0x801B2DFC): game flow flags,
// inventory and monster checks, opponent inspect setup, UI animation state, rumble channels.
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern u8*   gSaveSystem;     // 0x805FBBE0 (save/inventory block pointer)
extern u8*   lbl_805FAF78;     // 0x805FAF78 (monster block pointer)
extern s32   lbl_805FAE8C;     // 0x805FAE8C (global word, game flow flag)

extern u8    gRumbleChannels[];   // 0x804133D8 (rumble channel slots, 4 entries)
}

extern "C" {

// 0x8000CDF4
s32 IsGameFlowQuiting(void) {
    if (lbl_805FAE8C != 0) {
        return 1;
    }
    return 0;
}

// 0x8001DF90
s32 IsInventoryMonster(void) {
    s32 idx;

    if (lbl_805FAF78 != NULL) {
        idx = *(s32*)(lbl_805FAF78 + 0xAD8);
        if (idx >= 0 && idx < *(s32*)((u8*)gSaveSystem + 0x10E8)) {
            return 1;
        }
    }
    return 0;
}

// 0x8001DDA0
// Checks the five monster slots at lbl_805FAF78+8 (stride 0x1A4): each slot must reference a
// valid entry in the save block list (+0xA58) or the check fails.
s32 IsValidMonster(void) {
    u8* m = lbl_805FAF78;
    u8* p;
    s32 n;
    s32 var;
    s32 t0;
    s32 t2;

    if (m == NULL || *(s32*)m == 0) {
        return 0;
    }
    p = m + 8;
    for (n = 5; n > 0; n--) {
        var = -1;
        if (*(s32*)(p + 0x198) > 0 && (t0 = *(s32*)(p + 0x190)) >= 0 && (t2 = *(s32*)(p + t0 * 4)) >= 0) {
            var = *(s32*)*(u8**)((u8*)gSaveSystem + t2 * 4 + 0xA58);
        }
        if (var == -1) {
            return 0;
        }
        p += 0x1A4;
    }
    return 1;
}

// 0x8001E740
// Trims trailing spaces (0x20) from the name at lbl_805FAF78+0xAE8, shrinking the length at +0xBF8.
s32 IsValidName(void) {
    u8* m = lbl_805FAF78;
    s32 n;

    if (m == NULL || *(s32*)(m + 0xBF8) <= 0) {
        return 0;
    }
    for (;;) {
        n = *(s32*)(m + 0xBF8);
        if (n <= 1 || m[n + 0xAE7] != 0x20) {
            return 1;
        }
        *(s32*)(m + 0xBF8) = n - 1;
        m[n - 1 + 0xAE8] = 0;
    }
}

// 0x801B2DDC
// Rumble channel a0: the byte at +0x10 of its slot, 0 when the slot is empty.
u32 IsRumbling(s32 a0) {
    u8* p = *(u8**)(gRumbleChannels + a0 * 4);

    if (p != NULL) {
        return *(u8*)(p + 0x10);
    }
    return 0U;
}

}  // extern "C"
