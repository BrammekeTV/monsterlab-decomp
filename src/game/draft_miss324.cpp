// Save-block bookkeeping / battle part helpers (0x8020xxxx, 0x8022xxxx).
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"

extern "C" {
u64   __shl2i(s32, s32, s32);                                   // 0x8032F9A0
u64   __shr2u(s32, s32, s32);                                   // 0x8032F9C4

struct ChoicePair {
    u8* p;
    u32 v;
};
s32   FighterStatsGet(u8* stats, s32 i);                        // 0x80214950
s32   PartGetBattleEnergy(const PartInstance* torso, u8** limbs);   // 0x8021ED90
s32   fn_80220974(f32 r);                                       // 0x80220974
s32   AiSelection_ListStrategies(u8* obj);                                     // 0x8020D0E8
s32   AiSelection_PickTargetSlot(u8* obj, s32 a);                              // 0x8020D788
s32   AiSelection_WeightedPick(u8* obj, s32 a);                              // 0x8020DD90
ChoicePair AiSelection_PickAction(u8* obj, s32 a);                         // 0x8020E04C
extern f32  lbl_8060055C;                                       // 0x8060055C (0.999999)

}

extern "C++" u8* gBattle;                                       // 0x805FBBB8

// Kind (+8 of the action type) of action `id`.
static inline s32 ActionKind(s32 id) {
    u8* data = gGameDb->data;
    u8* act = *(u8**)(data + 0x430) + id * 0x14;
    return *(s32*)(*(u8**)(data + 0x8) + *(s32*)(act + 4) * 0x24 + 0x8);
}

// Energy band 0..4 of a fighter: stat 3 over its torso battle energy, classified by the tuning block.
static s32 FighterEnergyBand(u8* fighter) {
    u8* torso = *(u8**)(fighter + 0x10);
    f32 ratio = (f32)FighterStatsGet(fighter + 0x20, 3);
    ratio = ratio / (f32)PartGetBattleEnergy(*(PartInstance**)torso, (u8**)fighter);
    if (fn_80220974(ratio) != 0) return 0;
    u8* tune = *(u8**)(gGameDb->data + 0x99D0);
    if (ratio < *(f32*)(tune + 0xB4)) return 1;
    if (ratio < *(f32*)(tune + 0xAC)) return 2;
    if (ratio < lbl_8060055C) return 3;
    return 4;
}

// Entry i of the candidate list at +0x34 (8 bytes each: object pointer, action id).
static inline ChoicePair ChoiceAt(u8* p, s32 i) {
    ChoicePair r;
    r.p = *(u8**)(p + 0x34 + i * 8);
    r.v = *(u32*)(p + 0x38 + i * 8);
    return r;
}

extern "C" {

// 0x8020C614
// Battle-AI pick of an entry from the candidate list (count at +0x84, entries at +0x34):
// mode 0 asks AiSelection_PickTargetSlot/AiSelection_PickAction; mode 1 scores each candidate's float slot (+0xC) from the
// energy band of the opponent; mode 2 scores them from the band of the own fighter; mode 3
// returns the first candidate whose action kind is 5; anything else returns entry 0.
ChoicePair AiSelection_PickByMode(u8* arg0, s32 arg1) {
    s32 i;
    s32 n;
    switch (arg1) {
    case 0: {
        s32 pick = AiSelection_ListStrategies(arg0);
        for (i = 0xC; i <= 0x30; i += 4) *(f32*)(arg0 + i) = 0.0f;
        if (AiSelection_PickTargetSlot(arg0, pick) == -1) {
            ChoicePair r;
            r.p = *(u8**)(*(u8**)(gBattle + 0xA04) + 0x10);
            r.v = 0x4F;
            return r;
        }
        return AiSelection_PickAction(arg0, pick);
    }
    case 1: {
        s32 cntKind2 = 0;
        s32 cntKind1 = 0;
        u8* opp = *(u8**)(gBattle + 0xA00 + (1 - *(s32*)(*(u8**)arg0 + 0x44)) * 4);
        s32 band = FighterEnergyBand(opp);
        s32 sel = *(s32*)(arg0 + 0xE4 + band * 4);
        n = *(s32*)(arg0 + 0x84);
        for (i = 0; i < n; i++) {
            s32 kind = ActionKind(*(s32*)(arg0 + 0x38 + i * 8));
            *(f32*)(arg0 + 0xC + i * 4) = 0.0f;
            if (kind == 2) cntKind2++;
            else if (kind == 1) cntKind1++;
        }
        for (i = 0; i < n; i++) {
            s32 kind = ActionKind(*(s32*)(arg0 + 0x38 + i * 8));
            f32* slot = (f32*)(arg0 + 0xC + i * 4);
            if (kind == 2) {
                u8* tbl = *(u8**)(gGameDb->data + 0x18F8);
                *slot = (f32)*(s16*)(tbl + *(s32*)(arg0 + 0x8) * 0x1C + 0x16);
                *slot = *slot + (f32)*(s16*)(tbl + sel * 0x1C + 0x16);
                u8* tune = *(u8**)(gGameDb->data + 0x99D0);
                if ((f32)*(s32*)(gBattle + 0xA10) > *(f32*)(tune + 0x1D4)) {
                    *slot = *slot + (f32)*(s16*)(*(u8**)(gGameDb->data + 0x18F8) + 0x24C + 0x16);
                }
                *slot = *slot / (f32)cntKind2;
            } else if (kind == 1) {
                u8* tbl = *(u8**)(gGameDb->data + 0x18F8);
                *slot = (f32)*(s16*)(tbl + *(s32*)(arg0 + 0x8) * 0x1C + 0x18);
                *slot = *slot + (f32)*(s16*)(tbl + sel * 0x1C + 0x18);
                u8* tune = *(u8**)(gGameDb->data + 0x99D0);
                if ((f32)*(s32*)(gBattle + 0xA10) > *(f32*)(tune + 0x1D4)) {
                    *slot = *slot + (f32)*(s16*)(*(u8**)(gGameDb->data + 0x18F8) + 0x24C + 0x18);
                }
                *slot = *slot / (f32)cntKind1;
            }
        }
        return ChoiceAt(arg0, AiSelection_WeightedPick(arg0, *(s32*)(arg0 + 0x84)));
    }
    case 2: {
        s32 band = FighterEnergyBand(*(u8**)arg0);
        s32 sel = *(s32*)(arg0 + 0xF8 + band * 4);
        n = *(s32*)(arg0 + 0x84);
        for (i = 0; i < n; i++) {
            s32 kind = ActionKind(*(s32*)(arg0 + 0x38 + i * 8));
            f32* slot = (f32*)(arg0 + 0xC + i * 4);
            if (kind == 2) {
                u8* e = *(u8**)(gGameDb->data + 0x2570) + sel * 8;
                *slot = (f32)*(s8*)(e + 4);
                e = *(u8**)(gGameDb->data + 0x2570) + sel * 8;
                *slot = *slot + (f32)((s32)*(s8*)(e + 6) / 2);
            } else if (kind == 3) {
                u8* e = *(u8**)(gGameDb->data + 0x2570) + sel * 8;
                *slot = (f32)*(s8*)(e + 5);
                e = *(u8**)(gGameDb->data + 0x2570) + sel * 8;
                *slot = *slot + (f32)*(s8*)(e + 6) * 0.5f;
            } else {
                *slot = 0.0f;
            }
        }
        return ChoiceAt(arg0, AiSelection_WeightedPick(arg0, *(s32*)(arg0 + 0x84)));
    }
    case 3:
        n = *(s32*)(arg0 + 0x84);
        for (i = 0; i < n; i++) {
            if (ActionKind(*(s32*)(arg0 + 0x38 + i * 8)) == 5) return ChoiceAt(arg0, i);
        }
        return ChoiceAt(arg0, 0);
    default:
        return ChoiceAt(arg0, 0);
    }
}

}  // extern "C"
