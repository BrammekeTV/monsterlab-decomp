// Small functions in 0x802200EC-0x8022E3E0 (battle object records, notice queue, debug hooks).
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"

extern "C" {

void  NoticePosted(u8* p, s32 idx);          // 0x8022DF3C

// 0x8022DE8C
// Appends a 0x1C-byte record to the queue at +0x744 (max 15 entries) and posts it.
// Record: a, b, three zeros, -1, then the running sequence number (+0x910) at +0x75C.
void SaveQueueNotice(u8* p, s32 a, s32 b) {
    s32 count = *(s32*)(p + 0x8E8);
    if (count >= 0xF) {
        return;
    }
    u8* rec = p + count * 0x1C;
    *(s32*)(rec + 0x744) = a;
    *(s32*)(rec + 0x748) = b;
    *(s32*)(rec + 0x74C) = 0;
    *(s32*)(rec + 0x750) = 0;
    *(s32*)(rec + 0x754) = 0;
    *(s32*)(rec + 0x758) = -1;
    s32 seq = *(s32*)(p + 0x910) + 1;
    *(s32*)(p + 0x910) = seq;
    *(s32*)(rec + 0x75C) = seq;
    *(s32*)(p + 0x8E8) = count + 1;
    return NoticePosted(p, count);
}

// 0x8022E2A4
// Sets (or, when accumulate is nonzero, adds to) the value at +0x5C4 of entry `idx` (stride 0x3C,
// 4 entries) and marks the record dirty at +0xA20. Out-of-range indices are ignored.
void SaveUpdateJournalEntryCount(u8* p, s32 idx, s32 value, s32 accumulate) {
    if (idx < 0 || idx >= 4) {
        return;
    }
    u8* entry = p + idx * 0x3C;
    if (accumulate != 0) {
        *(s32*)(entry + 0x5C4) = *(s32*)(entry + 0x5C4) + value;
    } else {
        *(s32*)(entry + 0x5C4) = value;
    }
    *(s32*)(p + 0xA20) = 1;
}

// 0x8022E3E0
// Stores the level index at +0x128 and the rank limit (f32 at +8 of 0x10-byte entry `index` of the
// game-DB table at +0x63C8) truncated to u32 plus one at +0x12C.
void SaveDebugSetRank(u8* p, s32 index) {
    *(s32*)(p + 0x128) = index;
    u8* table = *(u8**)(gGameDb->data + 0x63C8);
    f32 limit = *(f32*)(table + index * 0x10 + 8);
    *(s32*)(p + 0x12C) = (s32)(FloatToU32(limit) + 1);
}

}  // extern "C"
