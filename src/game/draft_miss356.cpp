// Large functions from 0x80205894..0x8022C7F0: textured-quad blit (movie frame), enemy-side
// target choice for the AI, and the story-flag / money milestone check.
#include "types.h"
#include "game/fp_convert.h"
#include "revolution.h"

extern "C" {
void NoticePosted(u8* p, s32 idx);                                           // 0x8022DF3C

extern u8*  gGameDb;                // 0x805FBBC0
extern u8*  gSaveSystem;           // 0x805FBBE0 (the save)

extern s32  lbl_80349D90[];         // 0x80349D90
extern s32  lbl_80349DA0[];         // 0x80349DA0

}

// gGameDb->data: the loaded game database (pointer at +0xC).
static inline u8* GameDbData(void) { return *(u8**)(gGameDb + 0xC); }

// The 256-bit flag set at obj+0x20 is four big-endian 64-bit words, highest bit group first:
// ids 0..63 at +0x38, 64..127 at +0x30, 128..191 at +0x28, 192..255 at +0x20.
extern "C" void BadgeWhy(const char* fmt, ...);   // port: badge award log (progress.cpp)
extern "C" void BadgeLogAward(s32 id);

static inline u32 FlagWordOffset(u32 id) {
    if (id < 0x40) return 0x38;
    if (id < 0x80) return 0x30;
    if (id < 0xC0) return 0x28;
    return 0x20;
}

static inline bool FlagTest(u8* obj, u32 id) {
    u32 off = FlagWordOffset(id);
    u64 v = *(u64*)(obj + off);           // native u64, as SaveHasBadge (progress.cpp)
    return ((v >> (id & 0x3F)) & 1) != 0;
}

static inline void FlagSet(u8* obj, u32 id) {
    u32 off = FlagWordOffset(id);
    *(u64*)(obj + off) |= (u64)1 << (id & 0x3F);   // native u64, as SaveAddBadge (progress.cpp)
}

// Appends a notice record (kind, value) to the queue at +0x744 (0x1C bytes each, count at +0x8E8,
// serial at +0x910) and posts it, if the queue (15 entries) has room.
static inline void PostNotice(u8* obj, s32 kind, s32 value) {
    s32 n = *(s32*)(obj + 0x8E8);
    if (n < 0xF) {
        u8* e = obj + n * 0x1C;
        *(s32*)(e + 0x744) = kind;
        *(s32*)(e + 0x748) = value;
        *(s32*)(e + 0x74C) = 0;
        *(s32*)(e + 0x750) = 0;
        *(s32*)(e + 0x754) = 0;
        *(s32*)(e + 0x758) = -1;
        s32 serial = *(s32*)(obj + 0x910) + 1;
        *(s32*)(obj + 0x910) = serial;
        *(s32*)(e + 0x75C) = serial;
        *(s32*)(obj + 0x8E8) = *(s32*)(obj + 0x8E8) + 1;
        NoticePosted(obj, n);
    }
}

extern "C" {

// 0x8022C7F0
// Adds `delta` to the running total at +0x9FC, then for each of four milestone ids (table at
// lbl_80349DA0, thresholds indexed through lbl_80349D90 into the tuning table at +0x99D0, last
// first) whose bit is not yet set in the 256-bit flag set at +0x20: if the total reached the
// threshold, sets the bit, counts it (+0x120), posts a type-4 notice, pays the reward from the
// record table at +0x10A8 into the save's money (capped at 99999999) and advances the save's
// level (+0x128) through the table at +0x63C8 while the money exceeds each entry's threshold,
// posting a type-1 notice if it rose.
void SaveCountMerchantTrades(u8* obj, s32 delta) {
    s32 idsA[4];
    s32 idsB[4];
    s32 total = *(s32*)(obj + 0x9FC) + delta;
    *(s32*)(obj + 0x9FC) = total;

    for (s32 i = 0; i < 4; i++) {
        idsB[i] = lbl_80349D90[i];
        idsA[i] = lbl_80349DA0[i];
    }

    for (s32 i = 3; i >= 0; i--) {
        s32 id = idsA[i];
        if (FlagTest(obj, id & 0xFF)) continue;

        u8* thrRec = *(u8**)(GameDbData() + 0x99D0) + idsB[i] * 8;
        s32 thr = (s32)*(f32*)(thrRec + 4);
        if (total < thr) continue;
        if (id == -1) continue;
        if (FlagTest(obj, id & 0xFF)) continue;

        *(s32*)(obj + 0x120) = *(s32*)(obj + 0x120) + 1;
        FlagSet(obj, id & 0xFF);
        BadgeWhy("counter +0x9FC = %d (+%d) >= %d", total, delta, thr);
        BadgeLogAward(id);
        PostNotice(obj, 4, id);

        u8* reward = *(u8**)(GameDbData() + 0x10A8) + id * 0x18;
        u8* save = gSaveSystem;
        u32 money = *(u32*)(save + 0x12C) + FloatToU32(*(f32*)(reward + 0x10));
        *(u32*)(save + 0x12C) = money;
        if (money > 0x05F5E0FFu) *(u32*)(save + 0x12C) = 0x05F5E0FFu;

        s32 level = *(s32*)(save + 0x128);
        if (level < 0x31) {
            u32 k = (u32)(level + 1);
            s32 raised = 0;
            u8* ent = *(u8**)(GameDbData() + 0x63C8) + k * 0x10;
            f32 levelThr = *(f32*)(ent + 8);
            while (levelThr < (f32)*(u32*)(save + 0x12C) && k <= 0x31) {
                *(s32*)(save + 0x128) = (s32)k;
                k++;
                raised = 1;
                if (k <= 0x31) {
                    ent = *(u8**)(GameDbData() + 0x63C8) + k * 0x10;
                    levelThr = *(f32*)(ent + 8);
                }
            }
            if (raised != 0) {
                PostNotice(save, 1, *(s32*)(save + 0x128));
            }
        }
    }
}

}  // extern "C"
