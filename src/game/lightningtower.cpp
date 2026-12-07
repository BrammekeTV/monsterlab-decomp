#include <math.h>
#include <stdint.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/math.h"
#include <string.h>
#include "engine/rend.h"
#include <stddef.h>
#include <stdlib.h>
#include "game/character.h"
#include "engine/engine.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  LT_RefreshSlotHighlights(u8* mgr);

void  CharacterSetLimb(u8* p, s32 idx, void* elem);

s32   CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);

u8*   Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);

extern u8*  lbl_805FAF78;          // 0x805FAF78 (lightning manager)

extern u8*  lbl_805FBBE0;          // 0x805FBBE0 (save block pointer)

u32 StringHash(const char* s);                                   // 0x801EB704

s32 LightningEffectTask_Callback(u8* p, void* owner, f32 dt);                             // 0x800ED944 (lightning callback)

void fn_801B55F4(u8* obj, u8* out, s32 idx);                     // 0x801B55F4

void TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74

extern u8 gWorldState[];                                         // 0x803E6D00

extern u32 gLightningHashCache;                                         // 0x805FB1EC (StringHash cache)

extern u8 gLightningHashCached;                                          // 0x805FB1F0 (cache valid flag)

extern const char gLightningEffectName[];                                // 0x8036045C (effect name string)
}

extern "C++" u8* fn_801B55A8(u8* ent);                           // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

void UpdateAllZoneEntities(void);  // 0x80010228 (C++ linkage, defined in game_flow.cpp)

extern "C" {
s32  LT_SelectPartIndex(s32 idx);                    // 0x8001E508 (result returned to the script)

s32  fn_8006C664(u8* obj);                    // 0x8006C664

void Prop_SetHighlight(u8* obj, s32 state);         // 0x8006C66C

s32  PlaySoundAt(void* sound, int a, const void* pos, int b);  // 0x80209ABC

u8*  SaveGetCurrentMonster(u8* s);            // 0x8022E170

void LabReleaseMonster(u8* inv, u8* m);       // 0x80219908

s32  MonsterPartsAllowedAtRank(u8* m);        // part_instance.cpp (BOOL)

void SoundVoice_ReleaseSound(s32 handle);                 // 0x8020A474

void* MemAllocCounted(s32 n);                     // 0x801D40E0

void* AudioListeners_Reset(void* v);                   // 0x80209814

extern void* gVoiceSfxHandle;                    // 0x805FBBAC (voice SFX handle)

s32    MonsterGetEnergy(u8* m);                                          // 0x8021CB78

s32    PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster); // 0x8021E6EC

extern u8*    gSaveSystem;          // 0x805FBBE0

extern f32 lbl_805FEB0C;                   // 0.0f

extern f32 lbl_805FEB04;                   // 1.0f

s32   NodeRef_IsValid(u8* ref);                                 // 0x801ED368

u32   NodeRef_GetKind(u8* ref);                                 // 0x801ED2FC

s32   fn_801ED538(u8* ref);                                 // 0x801ED538

void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

s32 NodeRef_Resolve(u8* ref);  // 0x801EDF58
}

extern "C++" {
extern u8 lbl_803C4298[];
}

extern "C" {
void StickRead(s32 channel, f32* x, f32* y);

// Part list entry t (state + slot*0x1A4 + 8): returns the first word of the save-block part
// record for the entry's current list item, or -1 when the list is empty or the item is unset.
static s32 ListEntryPartWord(u8* t) {
    s32 cnt = *(s32*)(t + 0x198);
    if (cnt > 0) {
        s32 pos = *(s32*)(t + 0x190);
        if (pos >= 0) {
            s32 pid = *(s32*)(t + pos * 4);
            if (pid >= 0) {
                return *(s32*)(*(u8**)(lbl_805FBBE0 + pid * 4 + 0xA58));
            }
        }
    }
    return -1;
}

// Stops the tutorial voice SFX (state + 0xC44 handle) and clears the slot.
static void StopTutorialVoiceSlot(u8* hl) {
    u8* h = *(u8**)(hl + 0xC44);
    if (h != NULL) {
        SoundVoice_ReleaseSound(*(s32*)h);
        *(u8**)(hl + 0xC44) = NULL;
    }
}
}

// Selected item of a lightning manager slot entry (0x1A4 bytes): the list lives at +8, the selected
// index at +0x198 and the item count at +0x1A0. Returns the item id, or -1 when the index is invalid.
static s32 EntrySelectedItem(u8* entry) {
    u8* base = entry + 8;
    s32 count = *(s32*)(base + 0x198);
    s32 idx = *(s32*)(base + 0x190);
    if (count > 0 && idx < count) return *(s32*)(base + idx * 4);
    return -1;
}

// Resolves the child locator selected by spec (u16 flags at +0: bit 0 = bone index in byte +2,
// bit 1 = locator-table index in byte +2) into out (0x30 bytes; position at +0x24). False if
// the index is out of range / unset.
static BOOL GetChildLocator48(u8* ent, u8* spec, u8* out) {
    u16 flags = *(u16*)spec;
    s32 idx = (flags & 1) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(ent)) {
            fn_801B55F4(ent, out, idx);
            return 1;
        }
        return 0;
    }
    idx = (flags & 2) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        u8* r = *(u8**)(ent + 0x98) + idx * 0xC8;
        for (s32 i = 0; i < 12; i++) *(f32*)(out + i * 4) = *(f32*)(r + 0x38 + i * 4);
        return 1;
    }
    return 0;
}

// Hash of the lightning effect name, computed once and cached in gLightningHashCache.
static u32 LightningHash48(void) {
    if ((s8)gLightningHashCached == 0) {
        gLightningHashCache = StringHash(gLightningEffectName);
        gLightningHashCached = 1;
    }
    return gLightningHashCache;
}

extern "C" {
// 0x8001BB90
// Script callback LightningTowerShowMonster: for each of the 5 tower slots either shows the monster
// (assigning the selected one) or, with a0 == 0, hides all of them; then triggers the "hanging" anim.
void LightningTowerShowMonster(u32 /*0x06*/ a0) {
    typedef u8* (*VFn)(u8*);
    if (lbl_805FAF78 != NULL && *(u8**)lbl_805FAF78 != NULL) {
        if (a0 != 0) {
            for (s32 i = 0; i < 5; i++) {
                u8* e = lbl_805FAF78 + i * 0x1A4;
                s32 sel = -1;
                if (*(s32*)(e + 0x1A0) > 0) {
                    s32 idx = *(s32*)(e + 8 + 0x190);
                    if (idx >= 0) {
                        s32 v = *(s32*)(e + 8 + idx * 4);
                        if (v >= 0) sel = **(s32**)(lbl_805FBBE0 + v * 4 + 0xA58);
                    }
                }
                u8* cur = *(u8**)(*(u8**)lbl_805FAF78 + i * 4 + 0xC50);
                u8* want = *(u8**)(lbl_805FAF78 + i * 4 + 0xC04);
                if (sel != -1 && cur != want) {
                    if (cur != NULL) Entity_CompositeCharacterPart_SetActive(cur, 1, 0);
                    u8* vobj = *(u8**)(lbl_805FAF78 + i * 0x1A4 + 0x1A8);
                    if ((*(VFn*)(*(u8**)vobj + 0xC))(vobj) != NULL) {
                        u8* r = (*(VFn*)(*(u8**)vobj + 0xC))(vobj);
                        *(u32*)(r + 8) = *(u32*)(r + 8) & 0xFFFFFFFDu;
                    }
                    u8* o = *(u8**)(vobj + 4);
                    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) & 0xFFFFFFFDu;
                    o = *(u8**)(*(u8**)(lbl_805FAF78 + i * 0x1A4 + 0x1A8) + 4);
                    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x8000u;
                } else if (sel == -1) {
                    u8* mgr = lbl_805FAF78;
                    u8* m = *(u8**)mgr;
                    u8* cur2 = *(u8**)(m + i * 4 + 0xC50);
                    u8* want2 = *(u8**)(mgr + i * 4 + 0xC04);
                    if (cur2 != want2 && cur2 == NULL) {
                        *(s32*)(mgr + i * 0x1A4 + 0x1A4) = 0;
                        CharacterSetLimb(m, i, NULL);
                        if (want2 != NULL) {
                            u8* elem = (*(VFn*)(*(u8**)want2 + 0xCC))(want2);
                            CharacterSetLimb(m, i, elem);
                            u8* cur3 = *(u8**)(m + i * 4 + 0xC50);
                            if (cur3 != NULL) Entity_CompositeCharacterPart_SetActive(cur3, 0, 1);
                            if (lbl_805FAF78 != NULL && *(u8**)lbl_805FAF78 != NULL) {
                                CharacterPlayLimbAnim(*(u8**)lbl_805FAF78, "hanging", 0, 1);
                            }
                        }
                    }
                }
            }
        } else {
            for (s32 i = 0; i < 5; i++) {
                u8* cur = *(u8**)(*(u8**)lbl_805FAF78 + i * 4 + 0xC50);
                if (cur != NULL) Entity_CompositeCharacterPart_SetActive(cur, 0, 1);
                u8* vobj = *(u8**)(lbl_805FAF78 + i * 0x1A4 + 0x1A8);
                if ((*(VFn*)(*(u8**)vobj + 0xC))(vobj) != NULL) {
                    u8* r = (*(VFn*)(*(u8**)vobj + 0xC))(vobj);
                    *(u32*)(r + 8) = *(u32*)(r + 8) | 2u;
                }
                u8* o = *(u8**)(vobj + 4);
                *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 2u;
                o = *(u8**)(*(u8**)(lbl_805FAF78 + i * 0x1A4 + 0x1A8) + 4);
                *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x8000u;
                LT_RefreshSlotHighlights(lbl_805FAF78);
            }
        }
    }
    if (lbl_805FAF78 != NULL && *(u8**)lbl_805FAF78 != NULL) {
        CharacterPlayLimbAnim(*(u8**)lbl_805FAF78, "hanging", 0, 1);
    }
}

// 0x8001BEF0
// Looks up the current entry of the list at lbl_805FAF78+0x698 and writes byte a0 to its
// record's +0x1F (record pointer from gSaveSystem table at +0xA58).
void LightningTowerChargeMonster(u32 a0) {
    u8* w = lbl_805FAF78;
    u8* p;
    s32 count;
    s32 idx = -1;
    if (w == NULL || *(s32*)w == 0) {
        return;
    }
    p = w + 0x698;
    count = *(s32*)(p + 0x198);
    if (count > 0) {
        s32 i = *(s32*)(p + 0x190);
        if (i < count) {
            idx = *(s32*)(p + i * 4);
        }
    }
    if (idx < 0) {
        return;
    }
    *(u8*)(*(u8**)(gSaveSystem + idx * 4 + 0xA58) + 0x1F) = (u8)a0;
}

// 0x8001BFC0
s32 LT_ReadStickDirection(void) {
    s32 result = 4;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 ax;
    f32 ay;

    StickRead(*(s32*)(lbl_803C4298 + 0x38) * 16 + 0xE, &x, &y);
    ax = x < 0.0f ? -x : x;
    ay = y < 0.0f ? -y : y;
    if (ax > ay) {
        if (x > 0.2f) {
            result = 2;
        } else if (x < -0.2f) {
            result = 3;
        }
    } else if (y > 0.2f) {
        result = 0;
    } else if (y < -0.2f) {
        result = 1;
    }
    return result;
}

// 0x8001C084
// Plays the part-selection sound when the selected part is highlighted, then forwards the index to LT_SelectPartIndex.
s32 LT_UpdatePartSelectionForInput(void) {
    s32 idx = LT_ReadStickDirection();
    u8* hl = lbl_805FAF78;
    if (idx != -1 && hl != NULL) {
        u8* obj = *(u8**)(hl + idx * 0x1A4 + 0x1A8);
        if (obj != NULL && fn_8006C664(obj) == 8) GameFlowSignal(0x3977C22B, 0, 0);
    }
    return LT_SelectPartIndex(idx);
}

// 0x8001C104
// True when a monster is being edited: selected index is valid and below the save's monster count.
s32 LT_IsEdittingMonster(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) {
        s32 m = *(s32*)(hl + 0xAD8);
        if (m >= 0 && m < *(s32*)(lbl_805FBBE0 + 0x10E8)) return 1;
    }
    return 0;
}

// 0x8001C13C
// True when the required slot pair (+0x698 and +0x1AC) both have usable parts.
s32 LT_MonsterHasRequiredParts(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL || *(s32*)(hl + 0) == 0) return 0;
    if (ListEntryPartWord(hl + 0x698) == -1) return 0;
    return ListEntryPartWord(hl + 0x1AC) != -1;
}

// 0x8001C20C
// True when the player's monster state is set and all its parts are allowed at the current rank.
s32 LT_PlayerCanUseAllMonsterParts(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL && *(s32*)hl != 0 && MonsterPartsAllowedAtRank(hl + 0x940) != 0) return 1;
    return 0;
}

// 0x8001C25C
// Script callback: true when the monster has enough energy for both part actions of every part
// slot; otherwise stores the first failing slot at +0xA88 and returns false.
s32 LT_MonsterHasEnoughEnergyForPartActions(void) {
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return 0;
    s32 energy = MonsterGetEnergy(mgr + 0x940);
    *(s32*)(mgr + 0xA88) = -1;
    for (s32 i = 0;;) {
        if (i != 4) {
            PartInstance* p = *(PartInstance**)(mgr + i * 4 + 0x944);
            if (p != NULL && p->defIndex != -1) {
                PartDef tmp;
                PartDef def;
                PartDbGetDef(&tmp, gGameDb, p->defIndex);
                def = tmp;
                s32 c1 = PartComputeActionCost(p, (u32)def.action1, mgr + 0x940);
                s32 c2 = PartComputeActionCost(p, (u32)def.action2, mgr + 0x940);
                if (c1 > energy || c2 > energy) {
                    *(s32*)(mgr + 0xA88) = i;
                    return 0;
                }
            }
        }
        i++;
        if (i >= 5) return 1;
    }
}

// 0x8001C37C
// Stores the current body part index at +0xA84.
void LT_MarkCurrentBodyPart(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) *(s32*)(hl + 0xA84) = LT_ReadStickDirection();
}

// 0x8001C3CC
// True when the given part slot holds a usable part.
s32 LT_PartSlotHasValidPart(u32 a0) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return 0;
    return ListEntryPartWord(hl + (s32)a0 * 0x1A4 + 8) != -1;
}

// 0x8001C440
// True when all five part slots have a usable part in the save.
s32 LT_MonsterHasAllParts(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return 0;
    for (s32 i = 0; i < 5; i++) {
        u8* t = hl + 8 + i * 0x1A4;
        if (ListEntryPartWord(t) == -1) return 0;
    }
    return 1;
}

// 0x8001C500
// Highlights (state 8) every filled part slot, then refreshes the zone entities.
void LT_HighlightAllPartsForStickTutorial(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) {
        for (s32 i = 0; i < 5; i++) {
            u8* p = *(u8**)(hl + i * 0x1A4 + 0x1A8);
            if (p != NULL) Prop_SetHighlight(p, 8);
        }
    }
    UpdateAllZoneEntities();
}

// 0x8001C570
// True when none of the five part slots holds a highlighted (state 8) object.
s32 LT_AllPartsForStickTutorialSelected(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return 0;
    for (s32 i = 0; i < 5; i++) {
        u8* p = *(u8**)(hl + i * 0x1A4 + 0x1A8);
        if (p != NULL && fn_8006C664(p) == 8) return 0;
    }
    return 1;
}

// 0x8001C5F4
// Sets the tutorial text, stops the previous tutorial voice and plays the new voice clip (unless flagged).
void LT_SetTutorialText(u32 a0, u32 a1) {
    u8* hl = lbl_805FAF78;
    u8* snd = (u8*)(uintptr_t)a1;
    if (hl != NULL) StopTutorialVoiceSlot(hl);
    UIText_SetString_TextID(0xF8F01FECu, 0x557u);
    UIText_SetString_TextID(0xF8F01FECu, a0);
    if (hl != NULL && snd != NULL && !(*(u8*)(snd + 5) & 1)) {
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = AudioListeners_Reset(v);
            gVoiceSfxHandle = v;
        }
        PlaySoundAt(snd, 0, NULL, 2);
        *(u8**)(hl + 0xC44) = snd;
    }
}

// 0x8001C6D8
// Stops the tutorial voice and resets the tutorial text to the default string.
void LT_ClearTutorialText(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) StopTutorialVoiceSlot(hl);
    UIText_SetString_TextID(0xF8F01FECu, 0x557u);
}

// 0x8001C730
// Stops the tutorial voice SFX only.
void LT_ConversationStopVoiceSFX(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) StopTutorialVoiceSlot(hl);
}

// 0x8001C778
// True when the given part slot equals the current body part selection.
s32 LT_PartSelectionMatches(u32 a0) {
    return (s32)a0 == LT_ReadStickDirection();
}

// 0x8001C7B0
// Returns the save inventory index of the part at the current selection, or -1.
s32 LT_GetCurrentPartInventoryIndex(void) {
    u8* hl = lbl_805FAF78;
    if (hl != NULL) {
        s32 cur = *(s32*)(hl + 0xA80);
        if (cur != -1) {
            u8* t = hl + cur * 0x1A4 + 8;
            s32 cnt = *(s32*)(t + 0x198);
            if (cnt > 0) {
                s32 pos = *(s32*)(t + 0x190);
                if (pos < cnt) return *(s32*)(t + pos * 4);
            }
            return -1;
        }
    }
    return -1;
}

// 0x8001C808
// Script callback: false when the currently selected part's action 1 (a0 == 0) or action 2 costs
// more energy than the monster has.
s32 LT_GetMonsterHasEnergyForCurrentPartAction(s32 a0) {
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return 0;
    s32 cur = *(s32*)(mgr + 0xA80);
    if (cur == -1) return 0;
    s32 item = EntrySelectedItem(mgr + cur * 0x1A4);
    if (item >= 0 && item < *(s32*)(lbl_805FBBE0 + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(lbl_805FBBE0 + item * 4 + 0xA58);
        PartDef tmp;
        PartDef def;
        PartDbGetDef(&tmp, gGameDb, p->defIndex);
        def = tmp;
        s32 ai = (a0 == 0) ? def.action1 : def.action2;
        u32 key = *(u32*)(*(u8**)(gGameDb->data + 0x430) + ai * 0x14);
        s32 cost = PartComputeActionCost(p, key, mgr + 0x940);
        if (cost > MonsterGetEnergy(mgr + 0x940)) return 0;
    }
    return 1;
}
}

// Challenge and catch minigame.
// 0x8001E020
extern "C" u8* LightningTowerGetMonster(void) { return lbl_805FAF78 ? lbl_805FAF78 + 0x940 : 0; }

extern "C" {
// 0x8001E2AC
// Deletes the currently selected monster: runs the slot-0x18 virtual on the selected part and
// on the sub-object at +0x940 for all five slots, releases the monster, and fixes the save's current pointer.
void LT_DeleteMonster(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return;
    u8* sel = NULL;
    s32 idx = *(s32*)(hl + 0xAD8);
    if (idx >= 0) sel = *(u8**)(lbl_805FBBE0 + idx * 4 + 0xA30);
    for (s32 i = 0; i < 5; i++) {
        if (sel != NULL) (*(void (**)(u8*, s32))(*(u8**)sel + 0x18))(sel, i);
        u8* sub = hl + 0x940;
        (*(void (**)(u8*, s32))(*(u8**)sub + 0x18))(sub, i);
    }
    s32 isCurrent = (sel == SaveGetCurrentMonster(lbl_805FBBE0));
    if (sel != NULL) LabReleaseMonster(lbl_805FBBE0 + 0xA30, sel);
    if (isCurrent) {
        if (*(s32*)(lbl_805FBBE0 + 0x10E8) != 0) {
            *(s32*)(lbl_805FBBE0 + 0x114) = *(s32*)(lbl_805FBBE0 + 0xA30);
            return;
        }
        *(s32*)(lbl_805FBBE0 + 0x114) = 0;
    }
}

// 0x800EE768
// Spawns a lightning bolt between two node refs a0 / a1 (both must resolve to the same zone and
// be valid) with width a2 and effect hash a3 (default 0x62AECFDE). The owner object is the first
// ref that is a live entity (kind 1).
void SpawnLightningBetweenNodes(u32 a0, u32 a1, f32 a2, u32 a3) {
    u8* n0 = (u8*)(uintptr_t)a0;
    u8* n1 = (u8*)(uintptr_t)a1;
    u32 hash = a3;
    s32 z1 = NodeRef_Resolve(n1);
    s32 z0 = NodeRef_Resolve(n0);
    if (z0 != z1) return;
    if (hash == 0) hash = 0x62AECFDE;
    if (NodeRef_IsValid(n0) == 0) return;
    if (NodeRef_IsValid(n1) == 0) return;
    s32 idx = NodeRef_Resolve(n0);
    u8* owner = NULL;
    if (NodeRef_GetKind(n0) == 1) {
        s32 id = fn_801ED538(n0);
        owner = (u8*)EntityHandle_Resolve(&id, 0);
        idx = *(u16*)(*(u8**)(owner + 4) + 0x32);
    } else if (NodeRef_GetKind(n1) == 1) {
        s32 id = fn_801ED538(n1);
        owner = (u8*)EntityHandle_Resolve(&id, 0);
        idx = *(u16*)(*(u8**)(owner + 4) + 0x32);
    }
    s32 v1 = *(s32*)n1;
    s32 v0 = *(s32*)n0;
    u8 d[0x80];
    u8 out[0x28];
    memset(d, 0, 0x64);
    *(f32*)(d + 0x70) = lbl_805FEB0C;
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    *(s32*)(d + 0x74) = 0;
    *(u8*)(d + 0x7E) = 0;
    *(u8*)(d + 0x7F) = 0;
    *(s32*)(d + 0x68) = 0;
    *(void**)(d + 0x6C) = (void*)LightningEffectTask_Callback;   // callback slot (32-bit on the original)
    *(u32*)(d + 0x48) = hash;
    *(s32*)(d + 0x4C) = 0;
    *(s32*)(d + 0x08) = v0;
    *(s32*)(d + 0x0C) = v1;
    *(f32*)(d + 0x10) = lbl_805FEB0C;
    *(f32*)(d + 0x14) = lbl_805FEB0C;
    *(f32*)(d + 0x18) = lbl_805FEB04;
    *(f32*)(d + 0x1C) = lbl_805FEB0C;
    *(f32*)(d + 0x20) = lbl_805FEB0C;
    *(f32*)(d + 0x24) = lbl_805FEB0C;
    *(s32*)(d + 0x40) = 0;
    *(s32*)(d + 0x44) = 0;
    *(s32*)(d + 0x00) = 0;
    *(s32*)(d + 0x04) = 0;
    *(f32*)(d + 0x3C) = lbl_805FEB0C;
    *(f32*)(d + 0x28) = (a2 >= lbl_805FEB0C) ? a2 : lbl_805FEB0C;
    *(f32*)(d + 0x2C) = lbl_805FEB0C;
    *(f32*)(d + 0x30) = lbl_805FEB0C;
    *(f32*)(d + 0x34) = lbl_805FEB0C;
    *(f32*)(d + 0x38) = lbl_805FEB0C;
    *(s32*)(d + 0x50) = ((a2 < lbl_805FEB0C) ? 1 : 0) | 8;
    *(u32*)(d + 0x64) = LightningHash48();
    TaskList_AddTail(out, *(u8**)(*(u8**)gWorldState + 0x1C8) + idx * 0xC, owner, d);
}

// 0x800EE9D0
// Spawns a lightning effect between two locators of an object (each given by locator index or
// by a model-node index); a0 = object, a1/a2 = locator records, a3 = duration (< 0: flag),
// a4 = effect name hash (0 = default), a5 = extra argument.
void SpawnLightningBetweenChildren(void* a0, u32 /*0x30*/ a1, u32 /*0x30*/ a2, f32 a3, u32 a4, u32 a5) {
    u8* obj = (u8*)a0;
    u8* recA = (u8*)(uintptr_t)a1;
    u8* recB = (u8*)(uintptr_t)a2;
    u32 hash = a4;
    if (obj == NULL) return;

    f32 locA[12];
    f32 locB[12];
    u16 flags = *(u16*)recA;
    s32 idx = (flags & 1) ? *(u8*)(recA + 2) : -1;
    s32 have;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(obj)) {
            fn_801B55F4(obj, (u8*)locA, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 idx2 = (flags & 2) ? *(u8*)(recA + 2) : -1;
        if (idx2 != -1) {
            have = 1;
            u8* src = *(u8**)(obj + 0x98) + idx2 * 0xC8;
            for (s32 i = 0; i < 12; i++) locA[i] = *(f32*)(src + 0x38 + i * 4);
        } else {
            have = 0;
        }
    }
    if (have == 0) return;

    flags = *(u16*)recB;
    idx = (flags & 1) ? *(u8*)(recB + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(obj)) {
            fn_801B55F4(obj, (u8*)locB, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 idx2 = (flags & 2) ? *(u8*)(recB + 2) : -1;
        if (idx2 != -1) {
            have = 1;
            u8* src = *(u8**)(obj + 0x98) + idx2 * 0xC8;
            for (s32 i = 0; i < 12; i++) locB[i] = *(f32*)(src + 0x38 + i * 4);
        } else {
            have = 0;
        }
    }
    if (have == 0) return;

    if (hash == 0) hash = 0xC20F6A80u;
    s32 idB = *(s32*)recB;
    s32 idA = *(s32*)recA;
    u32 entBuf[0x20];
    u8* ent = (u8*)entBuf;
    memset(ent, 0, 0x64);
    *(s32*)(ent + 0x64) = 0;
    *(s32*)(ent + 0x68) = 0;
    *(void**)(ent + 0x6C) = (void*)LightningEffectTask_Callback;
    *(f32*)(ent + 0x70) = 0.0f;
    *(u16*)(ent + 0x78) = 0xFFFF;
    *(u16*)(ent + 0x7A) = 0xFFFF;
    *(u16*)(ent + 0x7C) = 0xFFFF;
    *(s32*)(ent + 0x74) = 0;
    ent[0x7E] = 0;
    ent[0x7F] = 0;
    *(u32*)(ent + 0x48) = hash;
    *(u32*)(ent + 0x4C) = a5;
    *(s32*)(ent + 0x0) = idA;
    *(s32*)(ent + 0x4) = idB;
    *(f32*)(ent + 0x10) = 0.0f;
    *(f32*)(ent + 0x14) = 0.0f;
    *(f32*)(ent + 0x18) = 1.0f;
    *(f32*)(ent + 0x1C) = 0.0f;
    *(f32*)(ent + 0x20) = 0.0f;
    *(f32*)(ent + 0x24) = 0.0f;
    *(f32*)(ent + 0x28) = (a3 >= 0.0f) ? a3 : 0.0f;
    *(f32*)(ent + 0x2C) = 0.0f;
    *(f32*)(ent + 0x30) = 0.0f;
    *(f32*)(ent + 0x34) = 0.0f;
    *(f32*)(ent + 0x38) = 0.0f;
    *(f32*)(ent + 0x3C) = 0.0f;
    *(s32*)(ent + 0x40) = 0;
    *(s32*)(ent + 0x44) = 0;
    *(s32*)(ent + 0x50) = (a3 < 0.0f ? 1 : 0) | 2;
    ent[0x8] = 0;
    ent[0x9] = 0;
    *(u16*)(ent + 0xA) = 0xFFFF;
    ent[0xC] = 0;
    ent[0xD] = 0;
    *(u16*)(ent + 0xE) = 0xFFFF;
    if ((s8)gLightningHashCached == 0) {
        gLightningHashCache = StringHash(gLightningEffectName);
        gLightningHashCached = 1;
    }
    *(u32*)(ent + 0x64) = gLightningHashCache;
    u32 tween[8];
    f32* tw = (f32*)tween;
    tw[1] = 0.0f;
    tw[2] = 0.0f;
    tw[3] = 1.0f;
    tw[4] = 0.0f;
    tw[5] = 0.0f;
    tw[6] = 0.0f;
    u8* wl = *(u8**)(*(u8**)gWorldState + 0x1C8);
    TaskList_AddTail(tween, wl + *(u16*)(*(u8**)(obj + 4) + 0x32) * 0xC, obj, ent);
}

// 0x800EED80
// Spawns a lightning bolt from a child locator of entity a0 (spec a1) to node ref a2, with width
// a3, hash a4 (default 0x62AECFDE) and extra word a5. The entity is the owner.
void SpawnLightningFromChildToNode(void* a0, u32 a1, u32 a2, f32 a3, u32 a4, u32 a5) {
    u8* e = (u8*)a0;
    u8* spec = (u8*)(uintptr_t)a1;
    u8* node = (u8*)(uintptr_t)a2;
    u32 hash = a4;
    u8 loc[0x30];
    if (e == NULL) return;
    if (!GetChildLocator48(e, spec, loc)) return;
    if (NodeRef_IsValid(node) == 0) return;
    if (hash == 0) hash = 0x62AECFDE;
    s32 nodeVal = *(s32*)node;
    s32 specVal = *(s32*)spec;
    u8 d[0x80];
    u8 out[0x28];
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    memset(d, 0, 0x64);
    *(s32*)(d + 0x64) = 0;
    *(s32*)(d + 0x68) = 0;
    *(f32*)(d + 0x70) = lbl_805FEB0C;
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    *(s32*)(d + 0x74) = 0;
    *(u8*)(d + 0x7E) = 0;
    *(u8*)(d + 0x7F) = 0;
    *(void**)(d + 0x6C) = (void*)LightningEffectTask_Callback;   // callback slot (32-bit on the original)
    *(u32*)(d + 0x48) = hash;
    *(u32*)(d + 0x4C) = a5;
    *(s32*)(d + 0x00) = specVal;
    *(s32*)(d + 0x0C) = nodeVal;
    *(f32*)(d + 0x10) = lbl_805FEB0C;
    *(f32*)(d + 0x14) = lbl_805FEB0C;
    *(f32*)(d + 0x18) = lbl_805FEB04;
    *(f32*)(d + 0x1C) = lbl_805FEB0C;
    *(f32*)(d + 0x20) = lbl_805FEB0C;
    *(f32*)(d + 0x24) = lbl_805FEB0C;
    *(s32*)(d + 0x44) = 0;
    *(f32*)(d + 0x3C) = lbl_805FEB0C;
    *(s32*)(d + 0x04) = 0;
    *(u16*)(d + 0x0A) = 0xFFFF;
    *(u8*)(d + 0x08) = 0;
    *(u8*)(d + 0x09) = 0;
    *(f32*)(d + 0x28) = (a3 >= lbl_805FEB0C) ? a3 : lbl_805FEB0C;
    *(f32*)(d + 0x2C) = lbl_805FEB0C;
    *(f32*)(d + 0x30) = lbl_805FEB0C;
    *(f32*)(d + 0x34) = lbl_805FEB0C;
    *(f32*)(d + 0x38) = lbl_805FEB0C;
    *(s32*)(d + 0x40) = 0;
    *(s32*)(d + 0x50) = ((a3 < lbl_805FEB0C) ? 1 : 0) | 4;
    *(u32*)(d + 0x64) = LightningHash48();
    TaskList_AddTail(out, *(u8**)(*(u8**)gWorldState + 0x1C8) + *(u16*)(*(u8**)(e + 4) + 0x32) * 0xC, e, d);
}
}
