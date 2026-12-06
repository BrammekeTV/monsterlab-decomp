// Battle: which actions a fighter can use right now, the computer opponent's random pick, and the
// destructors of the fighter status and limb status objects.
// Original: 0x80213DC4, 0x8021415C, 0x802147E0, 0x802149AC
#include "types.h"
#include "game/part.h"

extern "C" {
void  operator_delete(void* p);                           // 0x801D426C
void* ChoiceDestroy(void* c, s32 del);                    // 0x8020F394
void  ValueBoxDestroy(void* box, s32 del);                // 0x80213CE0
void  EffectDestroy(u8* e, s32 del);                      // 0x80216318
void  LimbEffectDestroy(u8* e, s32 del);                  // 0x802165A0
void  EffectExpire(u8* e);                                // 0x802164A8
BOOL  FighterStatsHasStatus(PartInstance** p, s32 status);   // 0x80214EE0
BOOL  FighterPartIsBroken(u8** slot);                             // 0x80212E28 (reaction_names.cpp)
s32   PartActionCost(PartInstance* p, u32 actionKey, void* fighter);  // 0x8021E280
s32   RandomUpTo(s32 max);
void  fn_8020F384(void* choice, s32 action, s32 flag, s32 limb);   // choice init
}
extern u8* gBattle;     // 0x805FBBB8

struct ActionOption { u8* limb; s32 action; };   // a usable limb and the action key it can run

extern "C" {

// 0x80213DC4
// Destroy a fighter's status object: its 8 effect slots (+0x28) are expired and freed, then its
// choice (+0x18) and two value boxes (+0x0C, +0x04).
u8* FighterStatsDestroy(u8* stats, s32 del) {
    if (stats != NULL) {
        for (s32 i = 0; i < 8; i++) {
            u8* e = *(u8**)(stats + 0x28 + i * 4);
            if (e != NULL) {
                EffectExpire(e);
                EffectDestroy(*(u8**)(stats + 0x28 + i * 4), 1);
                *(u8**)(stats + 0x28 + i * 4) = NULL;
            }
        }
        ChoiceDestroy(stats + 0x18, -1);
        ValueBoxDestroy(stats + 0xC, -1);
        ValueBoxDestroy(stats + 0x4, -1);
        if (del > 0) operator_delete(stats);
    }
    return stats;
}

// 0x802149AC
// Destroy a limb status object: 3 effects (+0x08), the limb effect (+0x14) and its value box.
u8* LimbStatusDestroy(u8* obj, s32 del) {
    if (obj != NULL) {
        for (s32 i = 0; i < 3; i++) {
            u8* e = *(u8**)(obj + 8 + i * 4);
            if (e != NULL) {
                EffectDestroy(e, 1);
                *(u8**)(obj + 8 + i * 4) = NULL;
            }
        }
        if (*(u8**)(obj + 0x14) != NULL) {
            LimbEffectDestroy(*(u8**)(obj + 0x14), 1);
            *(u8**)(obj + 0x14) = NULL;
        }
        ValueBoxDestroy(obj, -1);
        if (del > 0) operator_delete(obj);
    }
    return obj;
}

// 0x8021415C
// List the (limb, action) pairs a fighter can use now into `out`, returning how many. `stats` is
// the fighter's status block (fighter + 0x20). Each working limb with a part offers its two
// actions if the energy cost fits what the fighter has; an action of type kind 5 needs the
// fighter's byte +0x18, and a kind-3 action is not offered while an effect 14 is active. If
// nothing fits, action 0x136 on the object at fighter +0x10 is offered.
s32 BattleListActions(u8* stats, ActionOption* out) {
    u8* fighter = NULL;
    if (gBattle != NULL) {
        u8* f0 = ((u8**)(gBattle + 0xA00))[0];
        u8* f1 = ((u8**)(gBattle + 0xA00))[1];
        if (f0 != NULL && f0 + 0x20 == stats) fighter = f0;
        else if (f1 != NULL && f1 + 0x20 == stats) fighter = f1;
    }
    if (fighter == NULL) return 0;
    s32 energy = *(s32*)(*(u8**)(fighter + 0x24) + 0xC);
    s32 n = 0;
    const u8* db = gGameDb->data;
    for (s32 i = 0; i < 5; i++) {
        u8* obj = ((u8**)fighter)[i];
        if (obj == NULL) continue;
        PartInstance* part = *(PartInstance**)obj;
        if (part == NULL) continue;
        PartDef def;
        PartDbGetDef(&def, gGameDb, part->defIndex);
        u8** slot = (u8**)(obj + 0x28);
        if (FighterStatsHasStatus((PartInstance**)slot, 0xD)) continue;
        if (FighterPartIsBroken(slot)) continue;
        for (s32 k = 0; k < 2; k++) {
            s32 actionIdx = (k == 0) ? def.action1 : def.action2;
            const u8* row = *(const u8**)(db + 0x430) + actionIdx * 0x14;
            u32 key = *(const u32*)row;
            s32 type = *(const s32*)(row + 4);
            s32 kind = *(const s32*)(*(const u8**)(db + 0x08) + type * 0x24 + 8);
            if (!(kind != 5 || fighter[0x18] != 0)) continue;
            BOOL has14 = FALSE;
            for (s32 e = 0; e < 8; e++) {
                u8* eff = *(u8**)(stats + 0x28 + e * 4);
                if (eff != NULL && *(s32*)(eff + 8) == 0xE) { has14 = TRUE; break; }
            }
            if (has14 && kind == 3) continue;
            if (PartActionCost(part, key, fighter) > energy) continue;
            out[n].limb = obj;
            out[n].action = (s32)key;
            n++;
        }
    }
    if (n == 0) {
        out[0].action = 0x136;
        out[0].limb = *(u8**)(fighter + 0x10);
        n = 1;
    }
    return n;
}

// 0x802147E0
// The computer opponent's choice: of the usable actions whose action type has kind 0, pick one
// at random into `choice` (action, limb flag 0, limb from the owner object's +0x04); if none,
// the choice is left as (0, 0, 4).
void BattleAiPickAction(void* choice, u8* stats) {
    ActionOption opts[10];
    s32 n = BattleListActions(stats, opts);
    const u8* db = gGameDb->data;
    for (s32 i = 0; i < n; i++) {
        const u8* row = *(const u8**)(db + 0x430) + opts[i].action * 0x14;
        s32 type = *(const s32*)(row + 4);
        if (*(const s32*)(*(const u8**)(db + 0x08) + type * 0x24 + 8) != 0) {
            opts[i] = opts[n - 1];
            i--;
            n--;
        }
    }
    fn_8020F384(choice, 0, 0, 4);
    if (n > 0) {
        s32 r = RandomUpTo(n - 1);
        *(s32*)choice = opts[r].action;
        *(s32*)((u8*)choice + 8) = *(s32*)(opts[r].limb + 4);
    }
}

}  // extern "C"

#include "game/fp_convert.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "revolution.h"
#include "system/sys.h"
#include "engine/rend.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
struct ChoicePair {
    u8* p;
    u32 v;
};

s32   FighterStatsGet(u8* stats, s32 i);                        // 0x80214950

s32   PartGetBattleEnergy(const PartInstance* torso, u8** limbs);   // 0x8021ED90

s32   fn_80220974(f32 r);                                       // 0x80220974

extern f32  lbl_8060055C;                                       // 0x8060055C (0.999999)
}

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
s32  RandomRoll(void);                                                       // 0x80220800 (raw 32-bit random, used unsigned)

void TargetListInit(void* t);                                                // 0x802161DC

void TargetListDecode(void* t, const u32* mask, s32 side);                   // 0x80216240

void* TargetListDestroy(void* t, s32 del);                                   // 0x80216200


extern s32  lbl_80349060[];         // 0x80349060 (slot ids 0..4)
}


extern "C" {
void   ChoiceInit(u8* c);                                           // 0x8020F36C

void   AiSelection_PrepareTables(u8* obj);                                        // 0x8020C164

void   fn_8020E30C(u8* obj, void* choice, s32 v);                   // 0x8020E30C

ChoicePair AiSelection_PickByMode(u8* arg0, s32 arg1);  // 0x8020C614

s32 AiSelection_WeightedPick(u8* arg0, s32 n);  // 0x8020DD90

s32 AiSelection_ListStrategies(u8* obj);  // 0x8020D0E8

s32 AiSelection_PickTargetSlot(u8* obj, s32 mode);  // 0x8020D788

ChoicePair AiSelection_PickAction(u8* arg0, s32 arg1);  // 0x8020E04C

s32 AiSelection_FilterActionsForSlot(u8* arg0, s32 arg1);  // 0x8020DEA0
}

extern "C" {
// 0x8020BE20
// Initializes the input-mapping table of the child object: owner pointer, default button index table
// (+0x88..+0x108), ten zeroed floats at +0xC..+0x30 and zeroed ints at +0x10C..+0x130.
void* AiSelection_Init(u8* obj, u8* owner) {
    *(s32*)(obj + 0xD0) = 0xB;
    *(u8**)obj = owner;
    *(s32*)(obj + 0x88) = 0;
    *(s32*)(obj + 0x8C) = 1;
    *(s32*)(obj + 0x90) = 1;
    *(s32*)(obj + 0x94) = 2;
    *(s32*)(obj + 0x98) = -1;
    *(s32*)(obj + 0x9C) = 3;
    *(s32*)(obj + 0xA0) = -1;
    *(s32*)(obj + 0xA4) = -1;
    *(s32*)(obj + 0xA8) = 9;
    *(s32*)(obj + 0xB4) = 7;
    *(s32*)(obj + 0xC0) = 5;
    *(s32*)(obj + 0xCC) = 3;
    *(s32*)(obj + 0xD8) = 1;
    *(s32*)(obj + 0xAC) = 0xE;
    *(s32*)(obj + 0xB8) = 0xD;
    *(s32*)(obj + 0xC4) = 0xC;
    *(s32*)(obj + 0xDC) = 0xA;
    *(s32*)(obj + 0xB0) = 8;
    *(s32*)(obj + 0xBC) = 6;
    *(s32*)(obj + 0xC8) = 4;
    *(s32*)(obj + 0xD4) = 2;
    *(s32*)(obj + 0xE0) = 0;
    *(s32*)(obj + 0xE4) = 0x11;
    *(s32*)(obj + 0xE8) = 0x11;
    *(s32*)(obj + 0xEC) = 0x10;
    *(s32*)(obj + 0xF0) = 0xF;
    *(s32*)(obj + 0xF4) = 0xF;
    *(s32*)(obj + 0xF8) = 2;
    *(s32*)(obj + 0xFC) = 2;
    *(s32*)(obj + 0x100) = 1;
    *(s32*)(obj + 0x104) = 0;
    *(s32*)(obj + 0x108) = 0;
    for (s32 off = 0xC; off <= 0x30; off += 4) *(f32*)(obj + off) = 0.0f;
    for (s32 off = 0x10C; off <= 0x130; off += 4) *(s32*)(obj + off) = 0;
    *(s32*)(obj + 0x4) = *(s32*)(owner + 0x44);
    return obj;
}

// 0x8020BFBC
// Battle: credits the fighter's pending hit counters (battle +0x9CC/0x9D0/0x9D4) to the object,
// clears them, resets the object's float block, picks the next choice via AiSelection_PickByMode and
// registers it with fn_8020E30C.
void AiSelection_Choose(u8* arg0, u8* arg1) {
    u8* b = gBattle + *(s32*)(arg1 + 0x4) * 0xC;
    if (*(s32*)(b + 0x9CC) != -1) {
        u8* e = arg1 + *(s32*)(b + 0x9D0) * 8;
        *(s32*)(e + 0x10C) = *(s32*)(e + 0x10C) + 1;
        b = gBattle + *(s32*)(arg1 + 0x4) * 0xC;
        e = arg1 + *(s32*)(b + 0x9D0) * 8;
        *(s32*)(e + 0x110) = *(s32*)(e + 0x110) + *(s32*)(b + 0x9D4);
        b = gBattle + *(s32*)(arg1 + 0x4) * 0xC;
        *(s32*)(b + 0x9CC) = -1;
        b = gBattle + *(s32*)(arg1 + 0x4) * 0xC;
        *(s32*)(b + 0x9D0) = -1;
        b = gBattle + *(s32*)(arg1 + 0x4) * 0xC;
        *(s32*)(b + 0x9D4) = 0;
    }
    for (s32 off = 0xC; off <= 0x30; off += 4) {
        *(f32*)(arg1 + off) = 0.0f;
    }
    AiSelection_PrepareTables(arg1);
    s32 k = AiSelection_WeightedPick(arg1, 4);
    for (s32 off = 0xC; off <= 0x30; off += 4) {
        *(f32*)(arg1 + off) = 0.0f;
    }
    ChoicePair r = AiSelection_PickByMode(arg1, k);
    ChoiceInit(arg0);
    *(u8*)(arg0 + 0x4) = 0;
    s32 x = *(s32*)(r.p + 0x4);
    *(s32*)(arg0 + 0x8) = x;
    *(u32*)(arg0 + 0x0) = r.v;
    u8 tmp[0xC];
    *(u32*)(tmp + 0x0) = r.v;
    *(u8*)(tmp + 0x4) = *(u8*)(arg0 + 0x4);
    *(s32*)(tmp + 0x8) = *(s32*)(arg0 + 0x8);
    fn_8020E30C(arg1, tmp, x);
    ChoiceDestroy(tmp, -1);
}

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


// 0x8020DD90
// Weighted random pick: n weights at stride 4 from +0xC (negatives count as 0). Rolls a value in
// [0,1) times the total and returns the first index whose running sum reaches it (0 if none).
// Note: the running sum starts with weight 0 and adds it again in the first step (as the original does).
s32 AiSelection_WeightedPick(u8* arg0, s32 n) {
    if (n < 1) return 0;
    f32 total = 0.0f;
    u8* p = arg0;
    for (s32 i = 0; i < n; i++) {
        f32 w = *(f32*)(p + 0xc);
        if (w < 0.0f) w = 0.0f;
        total += w;
        p += 4;
    }
    f32 sum = *(f32*)(arg0 + 0xc);
    f32 target = ((f32)(s32)((u32)RandomRoll() % 1000u) / 1000.0f) * total;
    s32 idx = 0;
    p = arg0;
    for (s32 i = 0; i < n; i++) {
        sum += *(f32*)(p + 0xc);
        if (target <= sum) break;
        p += 4;
        idx++;
    }
    if (idx >= n) return 0;
    return idx;
}

// 0x8020DEA0
// Filters the 8-byte action-target records of arg0 (count at +0x84) down to those whose decoded
// target list hits fighter slot arg1 (or, for arg1 == 4, any empty / dead slot). Returns 1 and
// the new count when any record survived.
s32 AiSelection_FilterActionsForSlot(u8* arg0, s32 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    u8* rec = arg0;
    s32 kept = 0;
    s32 outOff = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x84); i++, rec += 8) {
        PartAction* actions = *(PartAction**)(gGameDb->data + 0x430);
        PartAction* a = &actions[*(s32*)(rec + 0x38)];
        s32 list[6];
        u32 act[5] = {a->key, (u32)a->type, a->unk08, a->unk0C, a->unk10};
        TargetListInit(list);
        u32 mask = act[2];
        TargetListDecode(list, &mask, *(s32*)(*(u8**)(rec + 0x34) + 0x4));
        s32 count = list[5];
        s16 hits = *(const s16*)((const u8*)a + 0xE);   // damage: its own s16 column (asm: lha 0x36(r1) of the copy)
        for (s32 k = 0; k < count; k++) {
            s32 id = list[k];
            if (hits > 0) {
                u8** fighters = (u8**)(gBattle + 0xA00);
                u8** limbs = (u8**)fighters[1 - *(s32*)(arg0 + 0x4)];
                u8* slot = limbs[id];
                s32 empty = 1;
                if (slot != NULL) {
                    if (**(s32**)(slot + 0x28) > 0) {
                        empty = 0;
                    }
                }
                if (id == arg1 || (empty != 0 && arg1 == 4)) {
                    u8* dst = arg0 + outOff;
                    kept++;
                    outOff += 8;
                    *(u8**)(dst + 0x34) = *(u8**)(rec + 0x34);
                    *(s32*)(dst + 0x38) = *(s32*)(rec + 0x38);
                    break;
                }
            }
        }
        TargetListDestroy(list, -1);
    }
    if (kept != 0) {
        *(s32*)(arg0 + 0x84) = kept;
        return 1;
    }
    return 0;
}

// 0x8020E04C
// Picks one of the object's candidate actions (count at +0x84, pairs at +0x34) according to
// the mode from AiSelection_WeightedPick: mode 0 the highest signed half-word at +0xE of the action record,
// mode 1 the highest signed byte at +0x10, mode 2 resets all scores to 1.0 and takes the pick
// of AiSelection_WeightedPick; anything else returns entry 0. Also loads three signed bytes of the
// object's action-data record (table at data + 0x1D20) into float slots +0xC/+0x10/+0x14.
ChoicePair AiSelection_PickAction(u8* arg0, s32 arg1) {
    s32 i;
    s32 best;
    s32 bestIdx;
    ChoicePair r;

    *(f32*)(arg0 + 0xC) = (f32)*(s8*)(*(u8**)(gGameDb->data + 0x1D20) + arg1 * 8 + 4);
    *(f32*)(arg0 + 0x10) = (f32)*(s8*)(*(u8**)(gGameDb->data + 0x1D20) + arg1 * 8 + 5);
    *(f32*)(arg0 + 0x14) = (f32)*(s8*)(*(u8**)(gGameDb->data + 0x1D20) + arg1 * 8 + 6);
    s32 mode = AiSelection_WeightedPick(arg0, 3);
    switch (mode) {
    case 0: {
        s32 count = *(s32*)(arg0 + 0x84);
        best = -1;
        bestIdx = -1;
        for (i = 0; i < count; i++) {
            u8* act = *(u8**)(gGameDb->data + 0x430) + *(s32*)(arg0 + 0x38 + i * 8) * 0x14;
            s32 v = *(s16*)(act + 0xE);
            if (best < v) {
                best = v;
                bestIdx = i;
            }
        }
        break;
    }
    case 1: {
        s32 count = *(s32*)(arg0 + 0x84);
        best = -1;
        bestIdx = -1;
        for (i = 0; i < count; i++) {
            u8* act = *(u8**)(gGameDb->data + 0x430) + *(s32*)(arg0 + 0x38 + i * 8) * 0x14;
            s32 v = *(s8*)(act + 0x10);
            if (best < v) {
                best = v;
                bestIdx = i;
            }
        }
        break;
    }
    case 2:
        for (i = 0; i < *(s32*)(arg0 + 0x84); i++) {
            *(f32*)(arg0 + 0xC + i * 4) = 1.0f;
        }
        bestIdx = AiSelection_WeightedPick(arg0, *(s32*)(arg0 + 0x84));
        break;
    default:
        r.p = *(u8**)(arg0 + 0x34);
        r.v = *(u32*)(arg0 + 0x38);
        return r;
    }
    r.p = *(u8**)(arg0 + 0x34 + bestIdx * 8);
    r.v = *(u32*)(arg0 + 0x38 + bestIdx * 8);
    return r;
}
}
