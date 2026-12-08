// Decompiled helpers from several systems (UI quad batcher, ray/box clipping, allocator frees, ...):
// 0x80188768, 0x801C19F4 and others, see each marker.
#include <math.h>
#include "game/fp_convert.h"
#include "types.h"
#include "revolution.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*   StridedArray_GetAt(u8* list, s32 index);      // 0x8019552C (leaf)
s32  fn_8019555C(u8* list);                 // 0x8019555C (leaf)
f32  UIAnimKey_GetTime(u8* entry);                // 0x801AA728 (leaf)
s32  fn_801AA784(u8* entry);                // 0x801AA784 (leaf)
s32  fn_801AA78C(u8* entry);                // 0x801AA78C (leaf)
s32  fn_801AA794(u8* entry);                // 0x801AA794 (leaf)
void fn_801ABD48(s32 v);                    // 0x801ABD48 (leaf)
void fn_801AB3DC(u8* obj, f32 pos, s32 loop, s32 rev);  // 0x801AB3DC
void UIEvent_SendToAllScreens(u32 a0);      // 0x80195104
s32  PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC
s32  TriggerDoAction(void* action, void* a1, void* a2);        // 0x801E0054
void* MemAllocCounted(s32 n);                   // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                 // 0x80209814
s32  BattleListActions(u8* stats, void* out);  // 0x8021415C
s32  FighterStatsGet(u8* stats, s32 i);     // 0x80214950
s32  PartGetBattleEnergy(const PartInstance* torso, u8** limbs);  // 0x8021ED90
s32  fn_80220974(f32 r);                    // 0x80220974

void NoticePosted(u8* p, s32 idx);          // 0x8022DF3C
u64  __shl2i(s32, s32, s32);                // 0x8032F9A0
u64  __shr2u(s32, s32, s32);                // 0x8032F9C4

}

extern "C" {

extern u8*  gBattle;       // 0x805FBBB8 (+0xA00 fighters[2])
extern f32 lbl_8060055C;   // 0x8060055C (float constant)
extern void* gVoiceSfxHandle;  // 0x805FBBAC (voice SFX handle)

extern u8* gSaveSystem;   // 0x805FBBE0 (save block pointer)
extern s32 lbl_80600620;   // 0x80600620 (table index)
extern s32 lbl_80600624;   // 0x80600624 (table index)
extern s32 lbl_80600628;   // 0x80600628 (flag id)
extern s32 lbl_8060062C;   // 0x8060062C (flag id)

}

extern "C" {

extern "C" void BadgeWhy(const char* fmt, ...);   // port: badge award log (progress.cpp)
extern "C" void BadgeLogAward(s32 id);

// Bit `id` (0..255) of the 256-bit flag set at p+0x20: four big-endian 64-bit groups, the highest
// ids first (ids 0..63 at +0x38, 64..127 at +0x30, 128..191 at +0x28, 192..255 at +0x20).
static inline u8* FlagGroup(u8* p, u32 id, u32* shift) {
    if (id < 0x40) { *shift = id;        return p + 0x38; }
    if (id < 0x80) { *shift = id - 0x40; return p + 0x30; }
    if (id < 0xC0) { *shift = id - 0x80; return p + 0x28; }
    *shift = id - 0xC0;
    return p + 0x20;
}

static inline bool FlagTest(u8* p, u32 id) {
    u32 sh;
    u8* g = FlagGroup(p, id, &sh);
    return ((*(u64*)g >> sh) & 1) != 0;   // native u64, as SaveHasBadge (progress.cpp)
}

static inline void FlagSet(u8* p, u32 id) {
    u32 sh;
    u8* g = FlagGroup(p, id, &sh);
    *(u64*)g |= (u64)1 << sh;             // native u64, as SaveAddBadge (progress.cpp)
}

// Queues a notice record (up to 15) of the given type and id in the save block's notice list.
static inline void PostNotice(u8* p, s32 type, s32 id) {
    s32 n = *(s32*)(p + 0x8E8);
    if (n < 0xF) {
        u8* rec = p + n * 0x1C;
        *(s32*)(rec + 0x744) = type;
        *(s32*)(rec + 0x748) = id;
        *(s32*)(rec + 0x74C) = 0;
        *(s32*)(rec + 0x750) = 0;
        *(s32*)(rec + 0x754) = 0;
        *(s32*)(rec + 0x758) = -1;
        s32 serial = *(s32*)(p + 0x910) + 1;
        *(s32*)(p + 0x910) = serial;
        *(s32*)(rec + 0x75C) = serial;
        *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) + 1;
        NoticePosted(p, n);
    }
}

// 0x80229030
// Adds `amount` to the running total at +0x9D8 and unlocks (flag set, counter at +0x120, notice of
// type 4, bonus added to the capped total at gSaveSystem+0x12C) each of the two milestone entries
// whose threshold the total now reaches; then raises the level (+0x128, max 0x31) through the
// level table while its thresholds are below the new total, posting a type-1 notice.
void SaveCountFullFieldRepairs(u8* p, s32 amount) {
    s32 total = *(s32*)(p + 0x9D8) + amount;
    *(s32*)(p + 0x9D8) = total;
    s32 ids[2] = {lbl_80600628, lbl_8060062C};
    s32 idxs[2] = {lbl_80600620, lbl_80600624};
    for (s32 i = 1; i >= 0; i--) {
        s32 id = ids[i];
        if (FlagTest(p, (u8)id)) continue;
        u8* entry = *(u8**)(gGameDb->data + 0x99D0) + idxs[i] * 8;
        if (total < (s32)*(f32*)(entry + 4)) continue;
        if (id == -1) continue;
        if (FlagTest(p, (u8)id)) continue;
        *(s32*)(p + 0x120) = *(s32*)(p + 0x120) + 1;
        FlagSet(p, (u8)id);
        BadgeWhy("counter +0x9D8 = %d (+%d) >= %d", total, amount, (s32)*(f32*)(entry + 4));
        BadgeLogAward(id);
        PostNotice(p, 4, id);
        u8* reward = *(u8**)(gGameDb->data + 0x10A8) + id * 0x18;
        u8* g = gSaveSystem;
        u32 sum = *(u32*)(g + 0x12C) + FloatToU32(*(f32*)(reward + 0x10));
        *(u32*)(g + 0x12C) = sum;
        if (sum > 0x5F5E0FFu) *(u32*)(g + 0x12C) = 0x5F5E0FFu;
        s32 level = *(s32*)(g + 0x128);
        if (level < 0x31) {
            u32 next = (u32)level + 1;
            bool raised = false;
            u8* levels = *(u8**)(gGameDb->data + 0x63C8);
            while (next <= 0x31u &&
                   *(f32*)(levels + next * 0x10 + 8) < (f32)*(u32*)(g + 0x12C)) {
                *(s32*)(g + 0x128) = (s32)next;
                next++;
                raised = true;
            }
            if (raised) PostNotice(g, 1, *(s32*)(g + 0x128));
        }
    }
}

// Classifies the energy ratio into a band 0..4 (0 if fn_80220974 flags it, else by the thresholds
// in the tuning block).
static s32 EnergyBand(f32 ratio) {
    if (fn_80220974(ratio) != 0) return 0;
    u8* tune = *(u8**)(gGameDb->data + 0x99D0);
    if (ratio < *(f32*)(tune + 0xB4)) return 1;
    if (ratio < *(f32*)(tune + 0xAC)) return 2;
    if (ratio < lbl_8060055C) return 3;
    return 4;
}

// 0x8020C164
// Prepares the battle-AI choice tables for fighter obj[0]: picks a health tier (0..2) from its
// torso health fraction, an energy band (0..4) for itself and for its opponent, stores the chosen
// entry at +8, sums the stat modifiers of the two chosen entries into four shorts, lists the
// fighter's usable actions (+0x34, count at +0x84) and writes the matching summed value into the
// float slot at +0xC of each action's stat kind.
void AiSelection_PrepareTables(u8* obj) {
    u8* fighter = *(u8**)obj;
    u8* torso = *(u8**)(fighter + 0x10);
    s32* health = *(s32**)(torso + 0x28);
    u8* tune = *(u8**)(gGameDb->data + 0x99D0);
    f32 hpRatio = (f32)health[0] / (f32)health[1];
    s32 tier;
    if (hpRatio < *(f32*)(tune + 0xE4)) tier = 0;
    else if (hpRatio < *(f32*)(tune + 0xDC)) tier = 1;
    else tier = 2;

    f32 energy = (f32)FighterStatsGet(fighter + 0x20, 3);
    energy = energy / (f32)PartGetBattleEnergy(*(PartInstance**)torso, (u8**)fighter);
    s32 band = EnergyBand(energy);
    *(s32*)(obj + 0x8) = *(s32*)(obj + 0xA8 + band * 0xC + tier * 4);

    u8* opp = *(u8**)(gBattle + 0xA00 + (1 - *(s32*)(fighter + 0x44)) * 4);
    f32 oppEnergy = (f32)FighterStatsGet(opp + 0x20, 3);
    oppEnergy = oppEnergy / (f32)PartGetBattleEnergy(*(PartInstance**)torso, (u8**)opp);
    s32 oppBand = EnergyBand(oppEnergy);

    s32 ids[2];
    ids[0] = *(s32*)(obj + 0x8);
    ids[1] = *(s32*)(obj + 0xE4 + oppBand * 4);
    s16 acc[4] = {0, 0, 0, 0};
    for (s32 k = 0; k < 2; k++) {
        u8* e = *(u8**)(gGameDb->data + 0x18F8) + ids[k] * 0x1C;
        acc[0] = (s16)(acc[0] + *(s16*)(e + 0x4));
        acc[1] = (s16)(acc[1] + *(s16*)(e + 0x6));
        acc[2] = (s16)(acc[2] + *(s16*)(e + 0x8));
        acc[3] = 0;
    }
    *(s32*)(obj + 0x84) = BattleListActions(fighter + 0x20, obj + 0x34);
    for (s32 i = 0; i < *(s32*)(obj + 0x84); i++) {
        s32 action = *(s32*)(obj + 0x38 + i * 8);
        u8* row = *(u8**)(gGameDb->data + 0x430) + action * 0x14;
        u8* type = *(u8**)(gGameDb->data + 0x8) + *(s32*)(row + 4) * 0x24;
        s32 slot = *(s32*)(obj + 0x88 + *(s32*)(type + 8) * 4);
        *(f32*)(obj + 0xC + slot * 4) = (f32)acc[slot];
    }
}

static inline u8* ListEntry(u8* list, s32 i) {
    return StridedArray_GetAt(list, i);
}

// Fires the event stored in an anim-list entry, by its kind (+0x24): 1 triggers an action if the
// entry's word has any of bits 27..30 set, 2 sends a UI event to all screens, 3 plays a voice sound.
static void AnimEntryFire(u8* self, u8* e) {
    switch (*(s32*)(e + 0x24)) {
    case 1: {
        u32 action = (u32)fn_801AA784(e);
        if (((action >> 27) & 0xF) != 0) {
            fn_801ABD48(*(s32*)(self + 0x10));
            TriggerDoAction(&action, NULL, NULL);
            fn_801ABD48(0);
        }
        break;
    }
    case 2:
        UIEvent_SendToAllScreens((u32)fn_801AA78C(e));
        break;
    case 3: {
        s32 snd = fn_801AA794(e);
        if (snd != 0) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySoundAt((u8*)((void*)(uintptr_t)snd), 0, NULL, 0);
        }
        break;
    }
    default:
        break;
    }
}

// 0x801AAF14
// Advances an anim-track player from oldPos to newPos (rev = playing backwards): first the entries
// passed when the position wrapped (current index +8 .. end, or down to 0 when reversed; the entry
// at the current index is fired each time, as in the original), then every following entry whose
// time (UIAnimKey_GetTime) lies up to newPos (down to it when reversed), moving the index (+8; -2 = none).
s32 fn_801AAF14(u8* self, f32 oldPos, f32 newPos, s32 loop, s32 rev) {
    if (*(s32*)(self + 0x8) <= -1) fn_801AB3DC(self, oldPos, loop, rev);
    s32 n = fn_8019555C(*(u8**)(self + 0x4));
    if ((rev == 0 && oldPos > newPos) || (rev != 0 && oldPos < newPos)) {
        if (rev == 0) {
            s32 i = *(s32*)(self + 0x8);
            if (i != -2) {
                for (; i < n; i++) {
                    AnimEntryFire(self, ListEntry(*(u8**)(self + 0x4), *(s32*)(self + 0x8)));
                }
            }
            *(s32*)(self + 0x8) = (n > 0) ? 0 : -2;
        } else {
            s32 i = *(s32*)(self + 0x8);
            if (i != -2) {
                for (; i >= 0; i--) {
                    AnimEntryFire(self, ListEntry(*(u8**)(self + 0x4), *(s32*)(self + 0x8)));
                }
            }
            *(s32*)(self + 0x8) = (n > 0) ? n - 1 : -2;
        }
    }
    s32 cur = *(s32*)(self + 0x8);
    u8* e = (cur == -2) ? NULL : ListEntry(*(u8**)(self + 0x4), cur);
    while (e != NULL) {
        if (rev == 0) {
            if (!(UIAnimKey_GetTime(e) <= newPos)) { e = NULL; continue; }
            AnimEntryFire(self, e);
            s32 next = *(s32*)(self + 0x8) + 1;
            *(s32*)(self + 0x8) = next;
            if (next < n) {
                e = ListEntry(*(u8**)(self + 0x4), next);
            } else {
                *(s32*)(self + 0x8) = -2;
                e = NULL;
            }
        } else {
            if (!(UIAnimKey_GetTime(e) >= newPos)) { e = NULL; continue; }
            AnimEntryFire(self, e);
            s32 next = *(s32*)(self + 0x8) - 1;
            *(s32*)(self + 0x8) = next;
            if (next < n) {
                e = ListEntry(*(u8**)(self + 0x4), next);
            } else {
                *(s32*)(self + 0x8) = -2;
                e = NULL;
            }
        }
    }
    return 0;
}

}  // extern "C"
