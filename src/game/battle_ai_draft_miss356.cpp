// Functions of src/game/draft_miss356.cpp that cannot share a file with the rest of battle_ai.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Large functions from 0x80205894..0x8022C7F0: textured-quad blit (movie frame), enemy-side
// target choice for the AI, and the story-flag / money milestone check.
#include "types.h"
#include "game/fp_convert.h"
#include "revolution.h"

extern "C" {
void NoticePosted(u8* p, s32 idx);                                           // 0x8022DF3C
s32  RandomRoll(void);                                                       // 0x80220800 (raw 32-bit random, used unsigned)
void TargetListInit(void* t);                                                // 0x802161DC
void TargetListDecode(void* t, const u32* mask, s32 side);                   // 0x80216240
void* TargetListDestroy(void* t, s32 del);                                   // 0x80216200
s32  AiSelection_WeightedPick(u8* obj, s32 a);                                            // 0x8020DD90
s32  AiSelection_FilterActionsForSlot(u8* obj, s32 slot);                                         // 0x8020DEA0
BOOL FighterPartIsBroken(u8** slot);                                                 // 0x80212E28
void fn_8020574C(void);                                                      // 0x8020574C
void GXSetVtxDesc(s32 a, s32 b);                                              // 0x8024A3A4
void GXClearVtxDesc(void);                                                      // 0x8024A7E4
void GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);                         // 0x8024A818
void GXSetTexCoordGen2(s32 coord, s32 func, s32 src, s32 mtx, s32 normalize, s32 postMtx);  // 0x8024AC4C
void GXSetNumTexGens(s32 a);                                                     // 0x8024AE74
void GXSetDrawSync(u32 token);                                                 // 0x8024B298 (GXSetDrawSync)
void GXBegin(s32 a, s32 b, s32 c);                                       // 0x8024B974
void GXSetNumChans(s32 a);                                                     // 0x8024C2F0
void GXLoadTexObj(u8* obj, s32 id);                                           // 0x8024C91C
void GXSetTevIndirect(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);  // 0x8024D0BC (two stack args)
void GXSetIndTexMtx(s32 a, const f32* p, s32 c);                                // 0x8024D124
void GXSetIndTexOrder(s32 a, s32 b, s32 c);                                       // 0x8024D37C
void GXSetNumIndStages(s32 count);                                                 // 0x8024D448
void GXSetTevColorIn(s32 a, s32 b, s32 c, s32 d, s32 e);                         // 0x8024D59C
void GXSetTevAlphaIn(s32 a, s32 b, s32 c, s32 d, s32 e);                         // 0x8024D5DC
void GXSetTevColorOp(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);                 // 0x8024D61C
void GXSetTevAlphaOp(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);                 // 0x8024D674
void GXSetTevColorS10(s32 reg, const void* color);                                // 0x8024D72C
void GXSetTevKColor(s32 reg, const void* color);                                // 0x8024D790
void GXSetTevKColorSel(s32 stage, s32 sel);                                        // 0x8024D7EC
void GXSetTevKAlphaSel(s32 stage, s32 sel);                                        // 0x8024D83C
void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);                         // 0x8024D88C
void GXSetTevSwapModeTable(s32 table, s32 r, s32 g, s32 b, s32 a);                     // 0x8024D8C8
void GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);                                // 0x8024DA08
void GXSetNumTevStages(s32 a);                                                     // 0x8024DB64
void GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);                                // 0x8024DED8

extern u8*  gBattle;                // 0x805FBBB8
extern u8*  gGameDb;                // 0x805FBBC0
extern u8*  lbl_805FBBE0;           // 0x805FBBE0 (the save)
extern f32  lbl_80349020[];         // 0x80349020
extern f32  lbl_80349040[];         // 0x80349040
extern s32  lbl_80349060[];         // 0x80349060 (slot ids 0..4)
extern s32  lbl_80349D90[];         // 0x80349D90
extern s32  lbl_80349DA0[];         // 0x80349DA0
extern f32  lbl_80527100[];         // 0x80527100 (texture matrix, 3x4)
extern f32  lbl_80527120[];         // 0x80527120 (texture matrix, 3x4)
extern u16  lbl_80600438;           // 0x80600438
extern u16  lbl_8060043A;           // 0x8060043A
extern u16  lbl_8060043C;           // 0x8060043C
extern u16  lbl_8060043E;           // 0x8060043E
extern u8   lbl_80600440;           // 0x80600440
extern u8   lbl_80600441;           // 0x80600441
extern u8   lbl_80600442;           // 0x80600442
extern u8   lbl_80600443;           // 0x80600443
extern u8   lbl_80600444;           // 0x80600444
extern u8   lbl_80600445;           // 0x80600445
extern u8   lbl_80600446;           // 0x80600446
extern u8   lbl_80600447;           // 0x80600447
extern u8   lbl_80600448;           // 0x80600448
extern u8   lbl_80600449;           // 0x80600449
extern u8   lbl_8060044A;           // 0x8060044A
extern u8   lbl_8060044B;           // 0x8060044B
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


// 0x8020D0E8
// Builds the AI's list of candidate action ids for this fighter (0x15 when the battle value at
// gBattle+0xA10 exceeds the tuning threshold, 0x14 when one of five per-slot values exceeds the
// integer threshold, 0x13/0x12 for wounded opponent slots) and adds each action record's s16
// modifiers (record +0xC/+0xE/+0x10/+0x12/+0x14) into the five float fields at +0xC..+0x1C.
s32 AiSelection_ListStrategies(u8* obj) {
    s32 list[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    s32 count = 0;
    u8* tune = *(u8**)(GameDbData() + 0x99D0);
    f32 hpThreshold = *(f32*)(tune + 0x1D4);

    if ((f32)*(s32*)(gBattle + 0xA10) > hpThreshold) {
        u8* rec = *(u8**)(GameDbData() + 0x18F8) + *(s32*)(obj + 0x8) * 0x1C;
        count = 1;
        list[0] = 0x15;
        *(f32*)(obj + 0x10) = *(f32*)(obj + 0x10) + (f32)*(s16*)(rec + 0xE);
        rec = *(u8**)(GameDbData() + 0x18F8) + *(s32*)(obj + 0x8) * 0x1C;
        *(f32*)(obj + 0x14) = *(f32*)(obj + 0x14) + (f32)*(s16*)(rec + 0x10);
    } else {
        *(f32*)(obj + 0x10) = 0.0f;
        *(f32*)(obj + 0x14) = 0.0f;
    }

    {
        u8* rec = *(u8**)(GameDbData() + 0x18F8) + *(s32*)(obj + 0x8) * 0x1C;
        *(f32*)(obj + 0xC) = *(f32*)(obj + 0xC) + (f32)*(s16*)(rec + 0xC);
        rec = *(u8**)(GameDbData() + 0x18F8) + *(s32*)(obj + 0x8) * 0x1C;
        *(f32*)(obj + 0x18) = *(f32*)(obj + 0x18) + (f32)*(s16*)(rec + 0x12);
        rec = *(u8**)(GameDbData() + 0x18F8) + *(s32*)(obj + 0x8) * 0x1C;
        *(f32*)(obj + 0x1C) = *(f32*)(obj + 0x1C) + (f32)*(s16*)(rec + 0x14);
    }

    // Five (u32, s32) pairs at +0x104..: the first whose second word exceeds the threshold counts.
    {
        s32 thr = (s32)*(f32*)(*(u8**)(GameDbData() + 0x99D0) + 0x1D4);
        u8* p = obj;
        for (s32 i = 0; i < 5; i++) {
            if (*(s32*)(p + 0x10C) > thr) {
                list[count++] = 0x14;
                break;
            }
            p += 8;
        }
    }

    // Opponent slots (the other side): a living fighter whose hp fraction is below the first
    // threshold adds 0x13 once (or 0x12 for slot 4).
    {
        s32 slotIdx = count;
        s32 flag = 0;
        for (s32 i = 0; i < 5; i++) {
            s32 side = *(s32*)(*(u8**)obj + 0x44);
            u8** enemies = *(u8***)(gBattle + (1 - side) * 4 + 0xA00);
            u8* f = enemies[i];
            if (f != NULL && FighterPartIsBroken((u8**)(f + 0x28)) == 0) {
                s32* hp = *(s32**)(f + 0x28);
                u8* t = *(u8**)(GameDbData() + 0x99D0);
                f32 ratio = (f32)hp[0] / (f32)hp[1];
                f32 lowThr = *(f32*)(t + 0xE4);
                s32 band;
                if (ratio < lowThr) {
                    band = 0;
                } else {
                    f32 midThr = *(f32*)(t + 0xDC);
                    band = (ratio < midThr) ? 1 : 2;
                }
                if (band == 0) {
                    if (i == 4) {
                        list[slotIdx++] = 0x12;
                        count++;
                    } else if (flag == 0) {
                        list[slotIdx++] = 0x13;
                        flag = 1;
                        count++;
                    }
                }
            }
        }
    }

    for (s32 k = 0; k < count; k++) {
        u8* rec = *(u8**)(GameDbData() + 0x18F8) + list[k] * 0x1C;
        *(f32*)(obj + 0x10) = *(f32*)(obj + 0x10) + (f32)*(s16*)(rec + 0xE);
        rec = *(u8**)(GameDbData() + 0x18F8) + list[k] * 0x1C;
        *(f32*)(obj + 0x14) = *(f32*)(obj + 0x14) + (f32)*(s16*)(rec + 0x10);
        rec = *(u8**)(GameDbData() + 0x18F8) + list[k] * 0x1C;
        *(f32*)(obj + 0xC) = *(f32*)(obj + 0xC) + (f32)*(s16*)(rec + 0xC);
        rec = *(u8**)(GameDbData() + 0x18F8) + list[k] * 0x1C;
        *(f32*)(obj + 0x18) = *(f32*)(obj + 0x18) + (f32)*(s16*)(rec + 0x12);
        rec = *(u8**)(GameDbData() + 0x18F8) + list[k] * 0x1C;
        *(f32*)(obj + 0x1C) = *(f32*)(obj + 0x1C) + (f32)*(s16*)(rec + 0x14);
    }
    return AiSelection_WeightedPick(obj, 5);
}

// 0x8020D788
// Picks which of the five opponent slots the AI targets for action mode `mode`:
// 0 = slot where the planned attacks (entries at obj+0x34, 8 bytes each, count at +0x84) do the
//     most damage relative to its hp, 1/2 = slot with the largest value at +0x10C+8*i /
//     +0x110+8*i, 3 = slot 4, 4 and others = none. If nothing is chosen a random living slot is
//     taken. Returns the slot, or -1 if none is left; AiSelection_FilterActionsForSlot may reject a slot, then the
//     next one is tried.
s32 AiSelection_PickTargetSlot(u8* obj, s32 mode) {
    s32 cand[5];
    s32 score[5];
    u8* tgtOwner[5];
    s32 tgtAction[5];
    s32 left = 5;
    s32 pick;
    u8** enemies = *(u8***)(gBattle + (1 - *(s32*)(obj + 0x4)) * 4 + 0xA00);

    for (s32 i = 0; i < 5; i++) cand[i] = lbl_80349060[i];
    for (s32 i = 0; i < 5; i++) {
        u8* f = enemies[i];
        if (f == NULL || **(s32**)(f + 0x28) <= 0) {
            cand[i] = -1;
            left--;
        }
    }

    for (;;) {
        pick = -1;
        switch (mode) {
        case 0: {
            for (s32 i = 0; i < 5; i++) {
                tgtOwner[i] = NULL;
                tgtAction[i] = 0;
                score[i] = 0;
            }
            u8* entry = obj;
            for (s32 k = 0; k < *(s32*)(obj + 0x84); k++) {
                u8* action = *(u8**)(GameDbData() + 0x430) + *(s32*)(entry + 0x38) * 0x14;
                struct { s32 limbs[5]; s32 count; } t;
                TargetListInit(&t);
                u32 mask = *(u32*)(action + 8);
                TargetListDecode(&t, &mask, *(s32*)(*(u8**)(entry + 0x34) + 4));
                s32 dmg = 0;
                if (t.count > 1) {
                    f32 scale = *(f32*)(*(u8**)(GameDbData() + 0x99D0) + 0x8C);
                    dmg = (s32)((f32)*(s16*)(action + 0xE) * scale) / t.count;
                }
                for (s32 j = 0; j < t.count; j++) {
                    s32 limb = t.limbs[j];
                    if (dmg > 0 && limb == cand[limb] && score[limb] < dmg) {
                        tgtOwner[limb] = *(u8**)(entry + 0x34);
                        score[limb] = dmg;
                        tgtAction[limb] = *(s32*)(entry + 0x38);
                    }
                }
                TargetListDestroy(&t, -1);
                entry += 8;
            }
            f32 best = 0.0f;
            s32 bestSlot = 0;
            for (s32 i = 0; i < 5; i++) {
                if (i == cand[i] && i != 4) {
                    f32 v = 0.0f;
                    if (enemies[i] != NULL) {
                        v = (f32)score[i] / (f32)**(s32**)(enemies[i] + 0x28);
                    }
                    if (best < v) {
                        best = v;
                        bestSlot = i;
                    }
                }
            }
            if (best > 0.0f) {
                *(u8**)(obj + 0x34) = tgtOwner[bestSlot];
                *(s32*)(obj + 0x38) = tgtAction[bestSlot];
                *(s32*)(obj + 0x84) = 1;
                *(f32*)(obj + 0xC) = 1.0f;
                return bestSlot;
            }
            break;
        }
        case 1:
        case 2: {
            // mode 1 compares the values at +0x10C + 8*i, mode 2 those at +0x110 + 8*i.
            s32 base = (mode == 1) ? 0x10C : 0x110;
            s32 bestVal = -1;
            for (s32 i = 0; i < 5; i++) {
                if (cand[i] == i) {
                    s32 v = *(s32*)(obj + base + i * 8);
                    if (v > bestVal) {
                        pick = i;
                        bestVal = v;
                    }
                }
            }
            break;
        }
        case 3:
            if (cand[4] == 4) pick = 4;
            break;
        default:
            break;
        }

        if (pick == -1) {
            if (left < 1) return pick;
            pick = (s32)((u32)RandomRoll() % (u32)left);
            for (s32 i = 0; i <= pick; i++) {
                if (i != cand[i]) pick++;
            }
        }
        cand[pick] = -1;
        left--;
        if (AiSelection_FilterActionsForSlot(obj, pick) != 0) return pick;
    }
}


}  // extern "C"
