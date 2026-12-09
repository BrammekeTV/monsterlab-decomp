// Small functions batch (miss692): stick/timer update, ring-list lookups, event helpers,
// AI-state reset helpers and the 0x800B59E8 / 0x800B5B54 list builders.
#include "types.h"

extern "C" {

s32   fn_800C2628(s32 a, s32 b);                               // 0x800C2628

}

extern "C" {

// Looks up the entry for the index at +0x6C in the table at +0x78 (count +0x74, span +0x70).
// Stores the entry pointer at +0x7C and returns the entry value, or 0 when out of range.
static s32 RingLookupEntry(u8* p) {
    s32 idx = *(s32*)(p + 0x6C);
    s32 val = 0;

    if (idx >= 0 && *(s32*)(p + 0x70) >= 0) {
        s32 len = *(s32*)(p + 0x74);
        s32 hi = *(s32*)(p + 0x70);
        s32 pos = idx;
        s32 inRange = 0;

        if (idx < len) {
            if (hi < idx) {
                if (idx <= hi) {
                    pos = idx + len;
                }
                hi += len;
            }
            inRange = (idx <= pos && pos <= hi);
        }
        if (inRange) {
            u8* entry = *(u8**)(p + 0x78) + idx * 4;
            *(u8**)(p + 0x7C) = entry;
            if (entry != NULL) {
                val = *(s32*)entry;
            }
        } else {
            *(u8**)(p + 0x7C) = NULL;
        }
    }
    return val;
}

// Returns 1 when the span length from +0x6C fits the limit at +0xD0, else 0.
// 0x8009BFE4
s32 fn_8009BFE4(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 count = 0;

    if (fn_800C2628(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        count = (last - *(s32*)(p + 0x6C)) + 1;
    }
    return (count <= *(s32*)(p + 0xD0));
}

}  // extern "C"
