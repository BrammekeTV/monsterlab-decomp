// Misc functions: sound slot allocation, save banner, rumble pause, part slot checks, vector helpers.
#include "types.h"
#include "game/part.h"
#include "system/sys.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   AnimRecord_IsInFrameWindow(u8* rec, s32 key);                              // 0x801ABD84

}

extern "C" {

// 0x801ABF0C
// Finds, in a table of 0x1C-byte records (array at +0x10, count at +0x14), the first record with key
// `hash` for which AnimRecord_IsInFrameWindow(rec, key) is nonzero; returns it or NULL.
u8* AnimSet_FindActiveRecordByHash(u8* table, u32 hash, s32 key) {
    s32 count = *(s32*)(table + 0x14);
    u8* rec = NULL;
    for (s32 i = 0; i < count; i++) {
        u8* base = *(u8**)(table + 0x10);
        if (hash == *(u32*)(base + i * 0x1C)) {
            rec = base + i * 0x1C;
            break;
        }
    }
    while (rec != NULL) {
        if (AnimRecord_IsInFrameWindow(rec, key) != 0) return rec;
        u8* base = *(u8**)(table + 0x10);
        s32 n = *(s32*)(table + 0x14);
        s32 j = (s32)((rec - base) / 0x1C) + 1;
        rec = NULL;
        for (; j < n; j++) {
            if (hash == *(u32*)(base + j * 0x1C)) {
                rec = base + j * 0x1C;
                break;
            }
        }
    }
    return NULL;
}

}  // extern "C"
