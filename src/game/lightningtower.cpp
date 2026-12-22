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

void  CharacterSetLimb(u8* p, s32 idx, u8* elem);

BOOL  CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);

u8*   Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);

extern u8*  gOperatingTable;          // 0x805FAF78 (lightning manager)

extern u8*  gSaveSystem;          // 0x805FBBE0 (save block pointer)

u32 StringHash(const char* s);                                   // 0x801EB704

s32 LightningEffectTask_Callback(u8* p, void* owner, f32 dt);                             // 0x800ED944 (lightning callback)

void Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                     // 0x801B55F4

void TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74

extern u8 gWorldState[];                                         // 0x803E6D00

extern u32 gLightningHashCache;                                         // 0x805FB1EC (StringHash cache)

extern u8 gLightningHashCached;                                          // 0x805FB1F0 (cache valid flag)

extern const char gLightningEffectName[];                                // 0x8036045C (effect name string)
}

extern "C++" u8* Entity_GetBoneCount(u8* ent);                           // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

void UpdateAllZoneEntities(void);  // 0x80010228 (C++ linkage, defined in game_flow.cpp)

extern "C" {
s32  LT_SelectPartIndex(s32 idx);                    // 0x8001E508 (result returned to the script)

s32  fn_8006C664(u8* obj);                    // 0x8006C664

void Prop_SetHighlight(u8* obj, s32 state);         // 0x8006C66C

s32  PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

u8*  SaveGetCurrentMonster(u8* s);            // 0x8022E170

void LabReleaseMonster(u8* inv, u8* m);       // 0x80219908

s32  MonsterPartsAllowedAtRank(u8* m);        // part_instance.cpp (BOOL)

void SoundVoice_ReleaseSound(s32 handle);                 // 0x8020A474

void* MemAllocCounted(s32 n);                     // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                   // 0x80209814

extern void* gVoiceSfxHandle;                    // 0x805FBBAC (voice SFX handle)

s32    MonsterGetEnergy(u8* m);                                          // 0x8021CB78

s32    PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster); // 0x8021E6EC

extern u8*    gSaveSystem;          // 0x805FBBE0

extern f32 lbl_805FEB0C;                   // 0.0f

extern f32 lbl_805FEB04;                   // 1.0f

s32   NodeRef_IsValid(u8* ref);                                 // 0x801ED368

u32   NodeRef_GetKind(u8* ref);                                 // 0x801ED2FC

s32   NodeRef_GetHandle(u8* ref);                                 // 0x801ED538

void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

s32 NodeRef_Resolve(u8* ref);  // 0x801EDF58
}

extern "C++" {
extern u8 gScriptCtx[];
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
                return *(s32*)(*(u8**)(gSaveSystem + pid * 4 + 0xA58));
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
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(ent)) {
            Entity_GetBoneMatrix(ent, out, idx);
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
    if (gOperatingTable != NULL && *(u8**)gOperatingTable != NULL) {
        if (a0 != 0) {
            for (s32 i = 0; i < 5; i++) {
                u8* e = gOperatingTable + i * 0x1A4;
                s32 sel = -1;
                if (*(s32*)(e + 0x1A0) > 0) {
                    s32 idx = *(s32*)(e + 8 + 0x190);
                    if (idx >= 0) {
                        s32 v = *(s32*)(e + 8 + idx * 4);
                        if (v >= 0) sel = **(s32**)(gSaveSystem + v * 4 + 0xA58);
                    }
                }
                u8* cur = *(u8**)(*(u8**)gOperatingTable + i * 4 + 0xC50);
                u8* want = *(u8**)(gOperatingTable + i * 4 + 0xC04);
                if (sel != -1 && cur != want) {
                    if (cur != NULL) Entity_CompositeCharacterPart_SetActive(cur, 1, 0);
                    u8* vobj = *(u8**)(gOperatingTable + i * 0x1A4 + 0x1A8);
                    if ((*(VFn*)(*(u8**)vobj + 0xC))(vobj) != NULL) {
                        u8* r = (*(VFn*)(*(u8**)vobj + 0xC))(vobj);
                        *(u32*)(r + 8) = *(u32*)(r + 8) & 0xFFFFFFFDu;
                    }
                    u8* o = *(u8**)(vobj + 4);
                    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) & 0xFFFFFFFDu;
                    o = *(u8**)(*(u8**)(gOperatingTable + i * 0x1A4 + 0x1A8) + 4);
                    *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x8000u;
                } else if (sel == -1) {
                    u8* mgr = gOperatingTable;
                    u8* m = *(u8**)mgr;
                    u8* cur2 = *(u8**)(m + i * 4 + 0xC50);
                    u8* want2 = *(u8**)(mgr + i * 4 + 0xC04);
                    if (cur2 != want2 && cur2 == NULL) {
                        *(s32*)(mgr + i * 0x1A4 + 0x1A4) = 0;
                        CharacterSetLimb(m, i, NULL);
                        if (want2 != NULL) {
                            u8* elem = (*(VFn*)(*(u8**)want2 + 0xCC))(want2);
                            CharacterSetLimb(m, i, (u8*)elem);
                            u8* cur3 = *(u8**)(m + i * 4 + 0xC50);
                            if (cur3 != NULL) Entity_CompositeCharacterPart_SetActive(cur3, 0, 1);
                            if (gOperatingTable != NULL && *(u8**)gOperatingTable != NULL) {
                                CharacterPlayLimbAnim(*(u8**)gOperatingTable, "hanging", 0, 1);
                            }
                        }
                    }
                }
            }
        } else {
            for (s32 i = 0; i < 5; i++) {
                u8* cur = *(u8**)(*(u8**)gOperatingTable + i * 4 + 0xC50);
                if (cur != NULL) Entity_CompositeCharacterPart_SetActive(cur, 0, 1);
                u8* vobj = *(u8**)(gOperatingTable + i * 0x1A4 + 0x1A8);
                if ((*(VFn*)(*(u8**)vobj + 0xC))(vobj) != NULL) {
                    u8* r = (*(VFn*)(*(u8**)vobj + 0xC))(vobj);
                    *(u32*)(r + 8) = *(u32*)(r + 8) | 2u;
                }
                u8* o = *(u8**)(vobj + 4);
                *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 2u;
                o = *(u8**)(*(u8**)(gOperatingTable + i * 0x1A4 + 0x1A8) + 4);
                *(u32*)(o + 0x20) = *(u32*)(o + 0x20) | 0x8000u;
                LT_RefreshSlotHighlights(gOperatingTable);
            }
        }
    }
    if (gOperatingTable != NULL && *(u8**)gOperatingTable != NULL) {
        CharacterPlayLimbAnim(*(u8**)gOperatingTable, "hanging", 0, 1);
    }
}

// 0x8001BEF0
// Looks up the current entry of the list at gOperatingTable+0x698 and writes byte a0 to its
// record's +0x1F (record pointer from gSaveSystem table at +0xA58).
void LightningTowerChargeMonster(u32 a0) {
    u8* w = gOperatingTable;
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

    StickRead(*(s32*)(gScriptCtx + 0x38) * 16 + 0xE, &x, &y);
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
    u8* hl = gOperatingTable;
    if (idx != -1 && hl != NULL) {
        u8* obj = *(u8**)(hl + idx * 0x1A4 + 0x1A8);
        if (obj != NULL && fn_8006C664(obj) == 8) GameFlowSignal(0x3977C22B, 0, 0);
    }
    return LT_SelectPartIndex(idx);
}

// 0x8001C104
// True when a monster is being edited: selected index is valid and below the save's monster count.
s32 LT_IsEdittingMonster(void) {
    u8* hl = gOperatingTable;
    if (hl != NULL) {
        s32 m = *(s32*)(hl + 0xAD8);
        if (m >= 0 && m < *(s32*)(gSaveSystem + 0x10E8)) return 1;
    }
    return 0;
}

// 0x8001C13C
// True when the required slot pair (+0x698 and +0x1AC) both have usable parts.
s32 LT_MonsterHasRequiredParts(void) {
    u8* hl = gOperatingTable;
    if (hl == NULL || *(s32*)(hl + 0) == 0) return 0;
    if (ListEntryPartWord(hl + 0x698) == -1) return 0;
    return ListEntryPartWord(hl + 0x1AC) != -1;
}

// 0x8001C20C
// True when the player's monster state is set and all its parts are allowed at the current rank.
s32 LT_PlayerCanUseAllMonsterParts(void) {
    u8* hl = gOperatingTable;
    if (hl != NULL && *(s32*)hl != 0 && MonsterPartsAllowedAtRank(hl + 0x940) != 0) return 1;
    return 0;
}

// 0x8001C25C
// Script callback: true when the monster has enough energy for both part actions of every part
// slot; otherwise stores the first failing slot at +0xA88 and returns false.
s32 LT_MonsterHasEnoughEnergyForPartActions(void) {
    u8* mgr = gOperatingTable;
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
    u8* hl = gOperatingTable;
    if (hl != NULL) *(s32*)(hl + 0xA84) = LT_ReadStickDirection();
}

// 0x8001C3CC
// True when the given part slot holds a usable part.
s32 LT_PartSlotHasValidPart(u32 a0) {
    u8* hl = gOperatingTable;
    if (hl == NULL) return 0;
    return ListEntryPartWord(hl + (s32)a0 * 0x1A4 + 8) != -1;
}

// 0x8001C440
// True when all five part slots have a usable part in the save.
s32 LT_MonsterHasAllParts(void) {
    u8* hl = gOperatingTable;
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
    u8* hl = gOperatingTable;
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
    u8* hl = gOperatingTable;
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
    u8* hl = gOperatingTable;
    u8* snd = (u8*)(uintptr_t)a1;
    if (hl != NULL) StopTutorialVoiceSlot(hl);
    UIText_SetString_TextID(0xF8F01FECu, 0x557u);
    UIText_SetString_TextID(0xF8F01FECu, a0);
    if (hl != NULL && snd != NULL && !(*(u8*)(snd + 5) & 1)) {
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySoundAt((u8*)snd, 0, NULL, 2);
        *(u8**)(hl + 0xC44) = snd;
    }
}

// 0x8001C6D8
// Stops the tutorial voice and resets the tutorial text to the default string.
void LT_ClearTutorialText(void) {
    u8* hl = gOperatingTable;
    if (hl != NULL) StopTutorialVoiceSlot(hl);
    UIText_SetString_TextID(0xF8F01FECu, 0x557u);
}

// 0x8001C730
// Stops the tutorial voice SFX only.
void LT_ConversationStopVoiceSFX(void) {
    u8* hl = gOperatingTable;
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
    u8* hl = gOperatingTable;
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
    u8* mgr = gOperatingTable;
    if (mgr == NULL) return 0;
    s32 cur = *(s32*)(mgr + 0xA80);
    if (cur == -1) return 0;
    s32 item = EntrySelectedItem(mgr + cur * 0x1A4);
    if (item >= 0 && item < *(s32*)(gSaveSystem + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(gSaveSystem + item * 4 + 0xA58);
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
extern "C" u8* LightningTowerGetMonster(void) { return gOperatingTable ? gOperatingTable + 0x940 : 0; }

extern "C" {
// 0x8001E2AC
// Deletes the currently selected monster: runs the slot-0x18 virtual on the selected part and
// on the sub-object at +0x940 for all five slots, releases the monster, and fixes the save's current pointer.
void LT_DeleteMonster(void) {
    u8* hl = gOperatingTable;
    if (hl == NULL) return;
    u8* sel = NULL;
    s32 idx = *(s32*)(hl + 0xAD8);
    if (idx >= 0) sel = *(u8**)(gSaveSystem + idx * 4 + 0xA30);
    for (s32 i = 0; i < 5; i++) {
        if (sel != NULL) (*(void (**)(u8*, s32))(*(u8**)sel + 0x18))(sel, i);
        u8* sub = hl + 0x940;
        (*(void (**)(u8*, s32))(*(u8**)sub + 0x18))(sub, i);
    }
    s32 isCurrent = (sel == SaveGetCurrentMonster(gSaveSystem));
    if (sel != NULL) LabReleaseMonster(gSaveSystem + 0xA30, sel);
    if (isCurrent) {
        if (*(s32*)(gSaveSystem + 0x10E8) != 0) {
            *(s32*)(gSaveSystem + 0x114) = *(s32*)(gSaveSystem + 0xA30);
            return;
        }
        *(s32*)(gSaveSystem + 0x114) = 0;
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
        s32 id = NodeRef_GetHandle(n0);
        owner = (u8*)EntityHandle_Resolve(&id, 0);
        idx = *(u16*)(*(u8**)(owner + 4) + 0x32);
    } else if (NodeRef_GetKind(n1) == 1) {
        s32 id = NodeRef_GetHandle(n1);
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
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)locA, idx);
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
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(obj)) {
            Entity_GetBoneMatrix(obj, (u8*)locB, idx);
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

typedef void (*WidgetVFn)(void* self, s32 arg);

extern "C" {
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70

void* ScreenSetFindWidget(void* set, u32 hash);                  // 0x80198E34

void* ScreenSetsCurrent(void* sets);                             // 0x8018D1E4

int   SysSprintf(char* buf, const char* fmt, ...);               // 0x80142EF8

void  UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8

void* UIWidgetFindChild(void* widget, u32 hash);                 // 0x80199AEC
}

extern "C++" void* gScreenSets;         // 0x805FB654

extern "C" {
BOOL   PartAllowedAtRank(void* coll, s32 defIndex, s32 tier);         // 0x802191CC

void   Prop_ClearHighlight(u8* obj);                                          // 0x8006C6AC

void   fn_8006CB54(u8* out, u8* obj);                                 // 0x8006CB54 (writes a vec3)

extern void*   gLab;                   // 0x805FBBC8
}

// Lightning Tower.
// 0x8001BF78
s32 LT_GetShowingPartsInformation(void) {
    if (gOperatingTable == 0) return 0;
    if (gOperatingTable[0xC19] == 0) return 0;
    return 1;
}

// 0x8001BFA0
void LT_TogglePartsMonsterInformation(void) {
    u8* t = gOperatingTable;
    if (t == 0) return;
    t[0xC19] = t[0xC19] == 0;
}

// Lightning Tower and Troublescope.
// 0x8001C100
void LT_ForceSelectPart(u32 a3) {  // lint:ok LT_SelectPartIndex is the target in the asm
    LT_SelectPartIndex((s32)a3);
}

// 0x8001C3B0
u32 LT_GetMarkedBodyPart(void) {
    if (gOperatingTable == 0) return (u32)-1;
    return *(s32*)(gOperatingTable + 0xA84);
}

// 0x8001C4D0
s32 LT_IsHoveringOverEnhancementDefect(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)(gOperatingTable + 0xA7C);
}

// 0x8001C4EC
void LT_SetHoveringOverEnhancementDefect(s32 a3) {
    if (gOperatingTable == 0) return;
    *(s32*)(gOperatingTable + 0xA7C) = a3;
}

// 0x8001D4E8
void LT_UpdateHighlight(void) {
    if (gOperatingTable == 0) return;
    LT_RefreshSlotHighlights(gOperatingTable);
}

extern "C" {
// 0x8001D4FC
// Refreshes the highlight state of the five part slots of the selection screen: a slot whose
// current part is not allowed at the monster's rank is shown as state 7 (6 when not selected),
// the selected slot gets state 5, others none. Then moves each slot's marker to its object.
void LT_RefreshSlotHighlights(u8* mgr) {
    u8* p;
    s32 i;
    s32 want;
    s32 other;
    s32 pid;
    s32 cnt;
    s32 pos;
    u8* rec;
    u8* obj28;
    u8* obj27;
    u8* attach;
    f32 v[4];

    if (*(s32*)mgr != 0) {
        p = mgr;
        for (i = 0; i < 5; i++) {
            want = 5;
            other = -1;
            cnt = *(s32*)(p + 0x1A0);
            obj27 = *(u8**)(p + 0x1A8);
            obj28 = *(u8**)(*(u8**)mgr + i * 4 + 0xC50);
            if (cnt > 0 && (pos = *(s32*)(p + 0x198)) < cnt) {
                pid = *(s32*)(p + pos * 4 + 8);
            } else {
                pid = -1;
            }
            if (pid >= 0 && pid < *(s32*)(gSaveSystem + 0x10EC)) {
                rec = *(u8**)(gSaveSystem + pid * 4 + 0xA58);
                if (rec != NULL && PartAllowedAtRank(gLab, *(s32*)rec, *(u8*)(rec + 0x11) - 1) == 0) {
                    want = 7;
                    other = 6;
                }
            }
            if (*(s32*)(mgr + 0xA80) == i) {
                if (obj28 != NULL && want != fn_8006C664(obj28)) {
                    Prop_SetHighlight(obj28, want);
                }
                if (obj27 != NULL && want != fn_8006C664(obj27)) {
                    Prop_SetHighlight(obj27, want);
                }
            } else {
                if (obj28 != NULL && other != fn_8006C664(obj28)) {
                    if (other != -1) {
                        Prop_SetHighlight(obj28, other);
                    } else {
                        Prop_ClearHighlight(obj28);
                    }
                }
                if (obj27 != NULL && other != fn_8006C664(obj27) && fn_8006C664(obj27) != 8) {
                    if (other != -1) {
                        Prop_SetHighlight(obj27, other);
                    } else {
                        Prop_ClearHighlight(obj27);
                    }
                }
            }
            if (obj27 != NULL) {
                fn_8006CB54((u8*)v, obj27);
                v[3] = 1.0f;
                attach = *(u8**)(obj27 + 0x90);
                *(f32*)(attach + 0x38) = v[0];
                *(f32*)(attach + 0x3C) = v[1];
                *(f32*)(attach + 0x40) = v[2];
                *(f32*)(attach + 0x44) = v[3];
            }
            p += 0x1A4;
        }
        UpdateAllZoneEntities();
    }
}
}

// 0x8001E3D0
void LightningTowerSetSelectingMonster(s32 a3) {
    if (gOperatingTable == 0) return;
    *(s32*)(gOperatingTable + 0xAE0) = a3;
}

// 0x8001E3E4
s32 LightningTowerGetSelectingMonster(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)(gOperatingTable + 0xAE0);
}

// 0x8001E400
void LightningTowerSetSelectingPart(s32 a3) {
    if (gOperatingTable == 0) return;
    *(s32*)(gOperatingTable + 0xADC) = a3;
}

// 0x8001E430
s32 LightningTowerGetOnOperatingTable(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)(gOperatingTable + 0xAE4);
}

extern "C" {
// 0x8001E508
// Lightning manager: selects part index arg0 in the part picker. Deselects the old entry's widget,
// selects the new one, writes the "n/m" counter text and plays the select sound. Returns 1 if the
// selection changed.
s32 LT_SelectPartIndex(s32 arg0) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL || *(s32*)(mgr + 0xA80) == arg0) return 0;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return 0;
    void* root = ScreenSetFindWidget(set, 0xAD57FC00u);
    if (root == NULL) return 0;

    s32 prev = *(s32*)(mgr + 0xA80);
    if (prev != -1) {
        u8* w = (u8*)UIWidgetFindChild(root, *(u32*)(mgr + prev * 4 + 0xC1C));
        if (w != NULL) (*(WidgetVFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
    }
    *(s32*)(gOperatingTable + 0xA80) = arg0;
    mgr = gOperatingTable;
    s32 cur = *(s32*)(mgr + 0xA80);
    if (cur != -1) {
        u8* w = (u8*)UIWidgetFindChild(root, *(u32*)(mgr + cur * 4 + 0xC1C));
        if (w != NULL) (*(WidgetVFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 2);

        void* text = UIWidgetFindChild(root, *(u32*)(mgr + cur * 4 + 0xC30));
        if (text != NULL) {
            char buf[16] = { 0 };
            u8* entry = mgr + *(s32*)(mgr + 0xA80) * 0x1A4;
            s32 sel = *(s32*)(entry + 0x198);
            s32 last = *(s32*)(entry + 0x1A0) - 1;
            SysSprintf(buf, "%d/%d", (sel + 1) % (last + 1), last, sel + 1);
            UISetText(text, buf, 1);
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x175183F7u, 0, 0, 0, 0, 0);
    }
    LT_RefreshSlotHighlights(gOperatingTable);
    return 1;
}
}

#include "game/fp_convert.h"

extern "C" {
f32 PadRegReadFloat(s32 id);                      // 0x80147800: analogue value of input id

f32 fn_8033F1FC(f32 y, f32 x);

u32     fn_8021EFE8(u8* a3);                                          // 0x8021EFE8

void   LT_UpdateSlotPart(u8* mgr, s32 index, u8* slot);                                              // 0x8001D718

void   MonsterBuildPreset(u8* m, s32 preset);                        // 0x8021E4B0

void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3);         // 0x8004D2C8

u8*    Fighter_Init(u8* p, s32 a);                                    // 0x8020E530 (a is really an owner pointer)
}

struct Locator;

extern "C" {
void  CharacterResolveLimbHandle(u8* p, s32 idx);                          // 0x8004DCEC

void* LimbCreateSlot(u8* id, u8* part);                    // 0x8004FFB4

void  MtxFromLocatorRotation(f32 out[12], const void* rot); // 0x80143CA8

void  QuatFromMtx(Quat* out, const f32 m[12]);              // 0x801456E4

void*    WorldFindLocator(u8* world, u32 hash);           // 0x8012AA50

extern s32  gCombatPartZoneLoaded[];      // 0x803C4E28 (combat part zone-loaded flags)

extern s32  gCombatPartZonesRequested;        // 0x805FB034 (number of combat part zones)
}

typedef u8* (*ObjGetFn)(u8*);

extern "C" {
void* CharacterFind(s32 id);                                    // 0x800E876C

void PartInit(u8* p);                                           // 0x8021D320

void PartDestroy(PartInstance* p, s32 del);                               // 0x8021D374

u8* XNonInventoryMonster_Construct(u8* arg0);                                      // 0x8020EAD4

void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);

extern const char lbl_80355530[];
}

extern "C++" s32 gZoneResourceSize;                             // 0x805FB94C

struct StringTable;

extern StringTable* gStringTable;   // C++ linkage

extern "C" {
void*   PartTextGetString(u8* out, s32 idx, u8* end);

extern const char gEmptyString[];

extern f32  lbl_805FC894;                     // 0x805FC894 (float constant, 1.0f)
}

// Virtual call on the manager's first object.
typedef s32 (*VLoadFn)(void* self, void* slot, s32 a);

extern "C" {
s32 MonsterGetName(u8* m, char* out, s32 size);                       // 0x8021C968

s32    fn_8001D104(u8* mgr);                                             // 0x8001D104

void   CharacterSetMonster(u8* c, u8* monster);                                  // 0x8004D760

void*  CharacterBuildFighter(void* c, s32 a, s32 b);                               // 0x8004DAF8

void   OwnedMonster_Copy(u8* p, u8* b);                                        // 0x8020ECB0

extern s32  gCombatPartZonesExpected;                  // 0x805FB038 (number of combat part zones)

extern u8 gNameSpaceChar;                  // 0x805F8280 (character appended by NameAddSpace)
}

extern "C" f32 MonsterRateHealth(u8*);

extern "C" f32 MonsterRateEnergy(u8*);

extern "C" f32 MonsterRateAttack(u8*);

extern "C" f32 MonsterRateDefence(u8*);

extern "C" f32 MonsterRateMadness(u8*);

extern "C" f32 PlayerRankFraction(void);

extern f32 lbl_805FC890;

// Input-source value helpers (dead zone 0.005): positive-only, negative-only, and dead-zoned.
static f32 InputPositive(f32 v) { return v > 0.005f ? v : 0.0f; }

static f32 InputNegative(f32 v) { return v >= -0.005f ? 0.0f : -v; }

static f32 InputNegativeStrict(f32 v) {
    if (v > -0.005f) v = 0.0f;
    return v < 0.0f ? -v : 0.0f;
}

static f32 InputDeadZone(f32 v) {
    if (v < 0.005f && v > -0.005f) v = 0.0f;
    return v;
}

// Wraps the selected index of a manager slot entry into [0, count) after adding delta.
static void EntryStepIndex(u8* entry, s32 delta) {
    if (*(s32*)(entry + 0x1A0) > 1) {
        s32 v = *(s32*)(entry + 0x198) + delta;
        *(s32*)(entry + 0x198) = v;
        s32 count = *(s32*)(entry + 0x1A0);
        if (v >= count) {
            *(s32*)(entry + 0x198) = *(s32*)(entry + 0x198) % count;
        }
        while (*(s32*)(entry + 0x198) < 0) {
            *(s32*)(entry + 0x198) = *(s32*)(entry + 0x198) + *(s32*)(entry + 0x1A0);
        }
    }
}

extern "C" {
// Appends one character to the name buffer (max 15 letters; past that it overwrites the last slot).
static void NameAppendChar(u8 c) {
    u8* name = gOperatingTable;
    if (name == NULL) return;
    s32 count = *(s32*)(name + 0xBF8);
    if (count == 0 && c == 0x20) return;
    if (c == 0) return;
    if (count < 0xF) {
        *(u8*)(name + 0xAE8 + count) = c;
        count += 1;
        *(s32*)(name + 0xBF8) = count;
        *(u8*)(name + 0xAE8 + count) = 0;
    } else {
        *(u8*)(name + 0xAE7 + count) = c;
    }
}
}

extern "C" {
// 0x8001B20C
// Constructor for the lab character record: clears fields, builds the 5 parts, resets the
// zone-object pointers (+0x1A8, +0x34C, +0x4F0, +0x694, +0x838) and slot ids.
u8* OperatingTable_Init(u8* p) {
    *(s32*)(p + 0x0) = 0;
    *(u8*)(p + 0x4) = 0;
    __construct_array((u8*)(p + 0x83C), (void (*)(void))PartInit, (void (*)(void*, s32))((void (*)(void))PartDestroy), 0x30, 5);
    XNonInventoryMonster_Construct(p + 0x940);
    *(s32*)(p + 0xA7C) = 0;
    *(s32*)(p + 0xA80) = -1;
    *(s32*)(p + 0xA84) = -1;
    *(s32*)(p + 0xA88) = -1;
    *(u8*)(p + 0xA8C) = 0;
    *(s32*)(p + 0xA90) = 0;
    *(s32*)(p + 0xAD4) = 0;
    *(s32*)(p + 0xAD8) = -1;
    *(s32*)(p + 0xADC) = 0;
    *(s32*)(p + 0xAE0) = 0;
    *(s32*)(p + 0xAE4) = 0;
    *(s32*)(p + 0xBF8) = 0;
    *(u8*)(p + 0xBFC) = 0;
    *(s32*)(p + 0xC00) = 0;
    *(u8*)(p + 0xC18) = 1;
    *(u8*)(p + 0xC19) = 1;
    *(s32*)(p + 0xC44) = 0;
    *(s32*)(p + 0x1A4) = 0;
    *(s32*)(p + 0x1A8) = 0;
    *(s32*)(p + 0x92C) = 0;
    *(s32*)(p + 0xC04) = 0;
    *(s32*)(p + 0x348) = 0;
    *(s32*)(p + 0x34C) = 0;
    *(s32*)(p + 0x930) = 0;
    *(s32*)(p + 0xC08) = 0;
    *(s32*)(p + 0x4EC) = 0;
    *(s32*)(p + 0x4F0) = 0;
    *(s32*)(p + 0x934) = 0;
    *(s32*)(p + 0xC0C) = 0;
    *(s32*)(p + 0x690) = 0;
    *(s32*)(p + 0x694) = 0;
    *(s32*)(p + 0x938) = 0;
    *(s32*)(p + 0xC10) = 0;
    *(s32*)(p + 0x834) = 0;
    *(s32*)(p + 0x838) = 0;
    *(s32*)(p + 0x93C) = 0;
    *(s32*)(p + 0xC14) = 0;
    return p;
}

// 0x8001BA70
// Finds the lab character, then scans the zone's object list for flagged objects (bit 0x40)
// whose name matches one of five known names and stores them in the record.
void* OperatingTable_FindZoneObjects(u8* p) {
    void* ch = CharacterFind(0x4CF9FE5B);
    s32 off = 0;
    for (s32 i = 0;; i++) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        if (i >= *(s32*)(zone + 0x98)) {
            break;
        }
        u8* o = *(u8**)(*(u8**)(zone + 0x12C) + off);
        if (*(u32*)(*(u8**)(o + 0x4) + 0x1C) & 0x40) {
            if (strcmp((char*)(o + 0x108), lbl_80355530) == 0) {
                *(u8**)(p + 0x1A8) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x10) == 0) {
                *(u8**)(p + 0x4F0) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x24) == 0) {
                *(u8**)(p + 0x694) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x38) == 0) {
                *(u8**)(p + 0x838) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x50) == 0) {
                *(u8**)(p + 0x34C) = o;
            }
        }
        off += 4;
    }
    return ch;
}

// 0x8001C968
// Script callback: gives the current fighter object (first word of the manager) an empty monster:
// builds preset 0 at +0x898, allocates its 0x68-byte record and resets the five per-slot counters.
void CreateEmptyMonster(void) {
    u8* mgr = gOperatingTable;
    if (mgr != NULL && *(u8**)mgr != NULL) {
        u8* obj = *(u8**)mgr;
        CharacterQueueLimbAnim(obj, "hanging", 0, 1);
        obj = *(u8**)gOperatingTable;
        if ((*(s32(**)(void*))(*(u8**)obj + 0xF0))(obj) == 0) {
            obj = *(u8**)gOperatingTable;
            if (!(*(s32*)(*(u8**)(obj + 0x4) + 0x1C) & 0x4000)) {
                *(f32*)(obj + 0x9F4) = 6.0f;
            } else {
                *(f32*)(obj + 0x9F4) = 3.5f;
            }
            MonsterBuildPreset(*(u8**)gOperatingTable + 0x898, 0);
            *(u8*)(*(u8**)gOperatingTable + 0xC84) = 1;
            u8* rec = (u8*)MemAllocCounted(0x68);
            if (rec != NULL) {
                u8* owner = *(u8**)gOperatingTable;
                if (owner != NULL) owner += 0xC48;
                Fighter_Init(rec, (s32)(intptr_t)owner);  // lint:ok owner pointer passed through an s32 parameter
            }
            *(s32*)(rec + 0x14) = *(s32*)(*(u8**)gOperatingTable + 0x8DC);
            *(u8**)(*(u8**)gOperatingTable + 0xC4C) = rec;
        }
        for (s32 i = 0; i < 5; i++) {
            u8* slot = gOperatingTable + i * 0x1A4;
            *(s32*)(slot + 0x198) = *(s32*)(slot + 0x1A0) - 1;
            LT_UpdateSlotPart(gOperatingTable, i, slot);
        }
        *(s32*)(gOperatingTable + 0xBF8) = 0;
        *(s32*)(gOperatingTable + 0xAD8) = -1;
    }
}

// 0x8001CAC0
// Script callback: loads the selected inventory monster into the operating table: builds its
// character, copies five values, points each slot's selection at the matching part and caches the name length.
void LoadInventoryMonster(void) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL || *(u8**)mgr == NULL) return;
    s32 sel = *(s32*)(mgr + 0xAD8);
    if (sel < 0) return;
    for (s32 k = 0; k < 10; k++) gCombatPartZoneLoaded[k] = 0;
    s32 loaded = 0;
    gCombatPartZonesExpected = 10;
    gCombatPartZonesRequested = 0;
    u8* obj = *(u8**)mgr;
    u8* slot = gSaveSystem + sel * 4;
    u8* m = *(u8**)(slot + 0xA30);
    if ((*(VLoadFn*)(*(u8**)obj + 0xF0))(obj, slot, 0) == 0) {
        loaded = 1;
        CharacterSetMonster(*(u8**)mgr, m);
        CharacterBuildFighter(*(void**)mgr, 1, 0);
        *(s32*)(mgr + 0x92C) = *(s32*)(*(u8**)mgr + 0x89C);
        *(s32*)(mgr + 0x930) = *(s32*)(*(u8**)mgr + 0x8A0);
        *(s32*)(mgr + 0x934) = *(s32*)(*(u8**)mgr + 0x8A4);
        *(s32*)(mgr + 0x938) = *(s32*)(*(u8**)mgr + 0x8A8);
        *(s32*)(mgr + 0x93C) = *(s32*)(*(u8**)mgr + 0x8AC);
    }
    OwnedMonster_Copy(mgr + 0x940, m);
    u8* mp = m;
    s32 i = 0;
    s32 off = 0;
    do {
        void* want = *(void**)(mp + 4);
        if (want != NULL) {
            s32 found = 0;
            s32 j = 0;
            while (j < *(s32*)(mgr + off + 0x1A0) && found == 0) {
                *(s32*)(mgr + off + 0x198) = j;
                *(s32*)(mgr + off + 0x19C) = j;
                s32 item = EntrySelectedItem(mgr + off);
                if (item >= 0 && *(void**)(gSaveSystem + item * 4 + 0xA58) == want) found = 1;
                j++;
            }
        } else {
            *(s32*)(mgr + off + 0x198) = *(s32*)(mgr + off + 0x1A0) - 1;
        }
        if (loaded == 0) {
            *(s32*)(mgr + off + 0x19C) = *(s32*)(mgr + off + 0x1A0);
            LT_UpdateSlotPart(mgr, i, NULL);
        }
        i++;
        off += 0x1A4;
        mp += 4;
    } while (i < 5);
    MonsterGetName(m, (char*)(mgr + 0xAE8), 0x10);
    *(s32*)(mgr + 0xBF8) = 0;
    while (*(s8*)(mgr + *(s32*)(mgr + 0xBF8) + 0xAE8) != 0) {
        *(s32*)(mgr + 0xBF8) = *(s32*)(mgr + 0xBF8) + 1;
    }
}

// 0x8001CD4C
// Resets the 5 lightning slots: sets each slot's +0x198 to (+0x1A0 - 1), then re-initialises it.
void ClearMonster(void) {
    s32 off = 0;
    for (s32 i = 0; i < 5; i++) {
        u8* slot = gOperatingTable + off;
        *(s32*)(slot + 0x198) = *(s32*)(slot + 0x1A0) - 1;
        LT_UpdateSlotPart(gOperatingTable, i, slot);
        off += 0x1A4;
    }
}
}

// Lightning Tower and Troublescope.
// 0x8001CDE4
void SetMonsterInventoryPos(s32 a3) {
    if (gOperatingTable == 0) return;
    if (a3 < 0) return;
    if (a3 >= *(s32*)(gSaveSystem + 0x10E8)) return;
    *(s32*)(gOperatingTable + 0xAD8) = a3;
}

extern "C" {
// 0x8001CE10
// Moves the monster inventory cursor by a0 and wraps it into [0, count) (count from the save block).
void IncMonsterInventoryPos(s32 a0) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL) return;
    s32 pos = *(s32*)(mgr + 0xAD8);
    if (pos < 0) return;
    s32 count = *(s32*)(gSaveSystem + 0x10E8);
    if (count <= 0) return;
    *(s32*)(mgr + 0xAD8) = pos + a0;
    mgr = gOperatingTable;
    pos = *(s32*)(mgr + 0xAD8);
    if (pos >= count) {
        *(s32*)(mgr + 0xAD8) = pos % count;
    }
    while (*(s32*)(gOperatingTable + 0xAD8) < 0) {
        *(s32*)(gOperatingTable + 0xAD8) = *(s32*)(gOperatingTable + 0xAD8) + count;
    }
}

// 0x8001CE84
// Script callback: steps the selected option of the current manager slot by a0 (skipping entries
// fn_8001D104 rejects) and updates the "n/count" label on the screen.
void IncrementOption(s32 a0) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL || *(u8**)mgr == NULL) return;
    s32 cur = *(s32*)(mgr + 0xA80);
    u8* entry = mgr + cur * 0x1A4;
    if (*(s32*)(entry + 0x1A0) > 1 && a0 != 0) {
        if (cur == 4) {
            s32 item = EntrySelectedItem(mgr + 4 * 0x1A4);
            if (item >= 0) {
                u8* part = *(u8**)(gSaveSystem + item * 4 + 0xA58);
                *(u8*)(part + 0x1F) = 0;
            }
        }
        EntryStepIndex(gOperatingTable + *(s32*)(gOperatingTable + 0xA80) * 0x1A4, a0);
        s32 dir = (a0 < 0) ? -1 : 1;
        while (fn_8001D104(gOperatingTable) == 0) {
            EntryStepIndex(gOperatingTable + *(s32*)(gOperatingTable + 0xA80) * 0x1A4, dir);
        }
    }
    void* sets = ScreenSetsCurrent(gScreenSets);
    if (sets == NULL) return;
    void* widget = ScreenSetFindWidget(sets, 0xAD57FC00u);
    if (widget == NULL) return;
    void* label = UIWidgetFindChild(widget, *(u32*)(gOperatingTable + *(s32*)(gOperatingTable + 0xA80) * 4 + 0xC30));
    if (label == NULL) return;
    s32 text[4] = {0, 0, 0, 0};
    u8* e = gOperatingTable + *(s32*)(gOperatingTable + 0xA80) * 0x1A4;
    s32 sel = *(s32*)(e + 0x198);
    s32 last = *(s32*)(e + 0x1A0) - 1;
    SysSprintf((char*)text, "%d/%d", (sel + 1) % (last + 1), last);
    UISetText(label, (const char*)text, 1);
}
}

// 0x8001D2A8
void NameClear(void) {
    u8* t = gOperatingTable;
    if (t == 0) return;
    *(s32*)(t + 0xBF8) = 0;
    t = gOperatingTable;
    t[*(s32*)(t + 0xBF8) + 0xAE8] = 0;
}

extern "C" {
// 0x8001D2D0
// Adds the character at a0 to the name entry (NameAppendChar rules).
void NameAddLetter(const char* a0) {
    if (gOperatingTable == NULL) return;  // the character is only read once the name entry exists
    NameAppendChar(*(u8*)a0);
}

// 0x8001D344
// Adds the space character stored at gNameSpaceChar to the name entry.
void NameAddSpace(void) {
    NameAppendChar(gNameSpaceChar);
}

// 0x8001D3BC
// Deletes the last character of the name entry.
void NameDelLetter(void) {
    u8* name = gOperatingTable;
    if (name == NULL) return;
    s32 count = *(s32*)(name + 0xBF8);
    if (count > 0) {
        count -= 1;
        *(s32*)(name + 0xBF8) = count;
        *(u8*)(name + 0xAE8 + count) = 0;
    }
}

// 0x8001D3F4
// Clears the highlight state of the five part slots and refreshes the zone entities.
void KillHighlights(void) {
    u8* hl = gOperatingTable;
    if (hl == NULL) return;
    *(s32*)(hl + 0xA80) = -1;
    for (s32 i = 0; i < 5; i++) {
        u8* a = *(u8**)(*(u8**)hl + i * 4 + 0xC50);
        if (a != NULL) Prop_ClearHighlight(a);
        u8* b = *(u8**)(hl + i * 0x1A4 + 0x1A8);
        if (b != NULL) {
            Prop_ClearHighlight(b);
            f32 v[4];
            fn_8006CB54((u8*)v, b);
            v[3] = lbl_805FC894;
            u8* d = *(u8**)(b + 0x90);
            *(f32*)(d + 0x38) = v[0];
            *(f32*)(d + 0x3C) = v[1];
            *(f32*)(d + 0x40) = v[2];
            *(f32*)(d + 0x44) = v[3];
        }
    }
    UpdateAllZoneEntities();
}

// 0x8001DCEC
// Returns 1 if the current entry's record passes fn_8021EFE8, else 0.
s32 LightningMonsterCharged(void) {
    u8* w = gOperatingTable;
    u8* p;
    s32 count;
    s32 idx = -1;
    if (w == NULL || *(s32*)w == 0) {
        return 0;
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
        return 0;
    }
    if (fn_8021EFE8(*(u8**)(gSaveSystem + idx * 4 + 0xA58)) != 0) {
        return 1;
    }
    return 0;
}

// 0x8001DDA0
// Checks the five monster slots at gOperatingTable+8 (stride 0x1A4): each slot must reference a
// valid entry in the save block list (+0xA58) or the check fails.
s32 IsValidMonster(void) {
    u8* m = gOperatingTable;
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

// 0x8001DE30
// True when all five slots of the lightning manager hold a valid entry and the current selection
// of the second list is not an effect that blocks charging (fn_8021EFE8).
s32 CanChargeMonster(void) {
    u8* mgr = gOperatingTable;
    s32 allValid;
    if (mgr != NULL && *(s32*)mgr != 0) {
        u8* save = gSaveSystem;
        u8* q = mgr + 8;
        allValid = 1;
        for (s32 n = 5; n > 0; n--, q += 0x1A4) {
            s32 x = -1;
            if (*(s32*)(q + 0x198) > 0) {
                s32 idx = *(s32*)(q + 0x190);
                if (idx >= 0) {
                    s32 v = *(s32*)(q + idx * 4);
                    if (v >= 0) x = **(s32**)(save + v * 4 + 0xA58);
                }
            }
            if (x == -1) {
                allValid = 0;
                break;
            }
        }
    } else {
        allValid = 0;
    }
    if (allValid == 0) return 0;

    s32 blocked = 0;
    if (mgr != NULL && *(s32*)mgr != 0) {
        s32 cnt = *(s32*)(mgr + 0x830);
        u8* list = mgr + 0x698;
        s32 v = -1;
        if (cnt > 0 && *(s32*)(list + 0x190) < cnt) v = *(s32*)(list + *(s32*)(list + 0x190) * 4);
        if (v >= 0) {
            if (fn_8021EFE8(*(u8**)(gSaveSystem + v * 4 + 0xA58)) != 0) blocked = 1;
        }
    }
    if (blocked == 1) return 0;
    return 1;
}

// 0x8001DF90
s32 IsInventoryMonster(void) {
    s32 idx;

    if (gOperatingTable != NULL) {
        idx = *(s32*)(gOperatingTable + 0xAD8);
        if (idx >= 0 && idx < *(s32*)((u8*)gSaveSystem + 0x10E8)) {
            return 1;
        }
    }
    return 0;
}

// 0x8001DFC8
// 1 when the count at +0x10E8 of the save block is positive, else 0.
s32 GetMonstersAvailableToModify(void) {
    return *(s32*)(gSaveSystem + 0x10E8) > 0;
}
}

// 0x8001DFE0
s32 CanCreateNewMonster(void) {
    s32 t = *(s32*)(gSaveSystem + 0x10E8) ^ 0xA;
    return ((u32)((t >> 1) - (t & 0xA))) >> 31;
}

// 0x8001E000
BOOL GetCurrentMonster(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)gOperatingTable;
}

// 0x8001E414
s32 LighthingTowerGetSelectingPart(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)(gOperatingTable + 0xADC);
}

extern "C" {
// 0x8001E44C
// Script callback LightningGetInventoryPos: inventory index stored in the selected slot, or -1.
s32 LightningGetInventoryPos(void) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL) return -1;
    u8* inv = mgr + *(s32*)(mgr + 0xA80) * 0x1A4 + 0x8;
    s32 count = *(s32*)(inv + 0x198);
    if (count > 0) {
        s32 sel = *(s32*)(inv + 0x190);
        if (sel < count) {
            return *(s32*)(inv + sel * 4);
        }
    }
    return -1;
}

// 0x8001E49C
// Script callback LightningGetInventoryPartID: id of the part in the selected lightning inventory
// slot (looked up in the save block), or -1.
s32 LightningGetInventoryPartID(void) {
    u8* mgr = gOperatingTable;
    if (mgr == NULL) return -1;
    u8* inv = mgr + *(s32*)(mgr + 0xA80) * 0x1A4 + 0x8;
    if (*(s32*)(inv + 0x198) > 0) {
        s32 sel = *(s32*)(inv + 0x190);
        if (sel >= 0) {
            s32 part = *(s32*)(inv + sel * 4);
            if (part >= 0) {
                return **(s32**)(gSaveSystem + part * 4 + 0xA58);
            }
        }
    }
    return -1;
}
}

// 0x8001E6F0
void SetNameScreen(u32 a3) {
    if (gOperatingTable == 0) return;
    gOperatingTable[0xBFC] = (u8)a3;
}

extern "C" {
// 0x8001E704
// Name for the script: the +0xA90 value when +0xBF8 is 0 and +0xAD8 is -1, otherwise a pointer to
// the name text at +0xAE8; 0 when there is no current monster.
ScriptValue GetMonsterName(void) {
    u8* p = gOperatingTable;
    if (p == NULL) {
        return 0;
    }
    if (*(s32*)(p + 0xBF8) == 0 && *(s32*)(p + 0xAD8) == -1) {
        return (ScriptValue)*(s32*)(p + 0xA90);
    }
    return (ScriptValue)(p + 0xAE8);
}

// 0x8001E740
// Trims trailing spaces (0x20) from the name at gOperatingTable+0xAE8, shrinking the length at +0xBF8.
s32 IsValidName(void) {
    u8* m = gOperatingTable;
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
}

// 0x8001E7AC
f32 GetMonsterHP(void) {  // lint:ok MonsterRateHealth is the target in the asm
    if (gOperatingTable == 0) return lbl_805FC890;
    return MonsterRateHealth(gOperatingTable + 0x940);
}

// 0x8001E7C8
f32 GetMonsterEnergy(void) {
    if (gOperatingTable == 0) return lbl_805FC890;
    return MonsterRateEnergy(gOperatingTable + 0x940);
}

// 0x8001E7E4
f32 GetMonsterAttack(void) {
    if (gOperatingTable == 0) return lbl_805FC890;
    return MonsterRateAttack(gOperatingTable + 0x940);
}

// 0x8001E800
f32 GetMonsterDefense(void) {
    if (gOperatingTable == 0) return lbl_805FC890;
    return MonsterRateDefence(gOperatingTable + 0x940);
}

// 0x8001E81C
f32 GetMonsterMadness(void) {
    if (gOperatingTable == 0) return lbl_805FC890;
    return MonsterRateMadness(gOperatingTable + 0x940);
}

// 0x8001E838
f32 GetMaxPlayerMadness(void) {
    if (gOperatingTable == 0) return lbl_805FC890;
    return PlayerRankFraction();
}

extern "C" {
// 0x8001E854
// Battery status text: formats the tier of the selected part slot into the manager's text buffer.
ScriptValue GetBatteryString(void) {
    PartDef def;
    PartDef copy;
    u8* mgr = gOperatingTable;
    if (mgr == NULL) return 0;
    u8* st = (u8*)gStringTable;
    const char* fmt = gEmptyString;
    if (*(u8**)st != NULL && *(u32*)(st + 0xC) > 0x4BFu) {
        fmt = *(const char**)(*(u8**)st + 0x12FC);
    }
    s32 idx = *(s32*)(mgr + 0xA88);
    if (idx < 5 && idx != -1) {
        u8* slot = *(u8**)(mgr + idx * 4 + 0x944);
        if (slot != NULL) {
            PartDbGetDef(&def, gGameDb, *(s32*)slot);
            copy = def;
            // r5 is left over from the part-def copy in the original; the callee ignores it for this call.
            void* ret = PartTextGetString((u8*)&copy, PartGetTier((const PartInstance*)slot), (u8*)&copy + 0x4C);
            SysSprintf((char*)(mgr + 0xAF8), fmt, ret);
            return (ScriptValue)(intptr_t)(mgr + 0xAF8);
        }
    }
    return 0;
}

// 0x8001E954
// Finishes the part loading of the lightning table: when every zone is loaded, attaches the
// loaded part of each of the five slots (clears flags on the slot object, shows it) and parks the
// pointer entity at the "hanging" locator, then resets the zone flags.
void UpdatePartLoading(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        LT_UpdateSlotPart(gOperatingTable, i, NULL);
    }
    for (i = 0; i < gCombatPartZonesRequested; i++) {
        if (gCombatPartZoneLoaded[i] == 0) return;
    }
    for (i = 0; i < 5; i++) {
        s32 off = i * 4;
        s32 soff = i * 0x1A4;
        CharacterResolveLimbHandle(*(u8**)gOperatingTable, i);
        void* ent = *(void**)(*(u8**)gOperatingTable + off + 0xC6C);
        if (ent != NULL) {
            *(void**)(gOperatingTable + soff + 0x1A4) = LimbCreateSlot((u8*)ent, (u8*)(*(void**)(gOperatingTable + off + 0x92C)));
            u8* slot = gOperatingTable + soff + 8;
            s32 count = *(s32*)(slot + 0x198);
            s32 sel;
            if (count > 0 && *(s32*)(slot + 0x194) < count) {
                sel = *(s32*)(slot + *(s32*)(slot + 0x194) * 4);
            } else {
                sel = -1;
            }
            if (sel >= 0) {
                u8* body = *(u8**)(*(u8**)gOperatingTable + off + 0xC50);
                if (body != NULL) *(u8*)(body + 0x28C) = 0;
                CharacterSetLimb(*(u8**)gOperatingTable, i, NULL);
                CharacterSetLimb(*(u8**)gOperatingTable, i, (u8*)(*(void**)(gOperatingTable + soff + 0x1A4)));
                u8* obj = *(u8**)(gOperatingTable + soff + 0x1A8);
                if ((*(ObjGetFn*)(*(u8**)obj + 0xC))(obj) != NULL) {
                    u8* c = (*(ObjGetFn*)(*(u8**)obj + 0xC))(obj);
                    *(u32*)(c + 8) &= ~2u;
                }
                *(u32*)(*(u8**)(obj + 4) + 0x20) &= ~2u;
                *(u32*)(*(u8**)(*(u8**)(gOperatingTable + soff + 0x1A8) + 4) + 0x20) |= 0x8000;
                Entity_CompositeCharacterPart_SetActive(*(u8**)(*(u8**)gOperatingTable + off + 0xC50), 1, 0);
                u8* body2 = *(u8**)(*(u8**)gOperatingTable + off + 0xC50);
                *(u32*)(body2 + 0x15C) |= 0x400000;
            }
            *(void**)(*(u8**)gOperatingTable + off + 0xC6C) = NULL;
            u8* mgr = gOperatingTable;
            if (*(u8**)mgr != NULL) {
                u8* loc = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0x42BCE9A5u);
                if (loc != NULL) {
                    f32* dst = *(f32**)(*(u8**)mgr + 4);
                    f32 rot[15];
                    f32 m[12];
                    dst[0] = *(f32*)(loc + 0x8);
                    dst[1] = *(f32*)(loc + 0xC);
                    dst[2] = *(f32*)(loc + 0x10);
                    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
                    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
                    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
                    m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
                    rot[0] = *(f32*)(loc + 0x14) * 0.63661975f;
                    rot[1] = *(f32*)(loc + 0x18) * 0.63661975f;
                    rot[2] = *(f32*)(loc + 0x1C) * 0.63661975f;
                    rot[3] = 0.0f; rot[4] = 0.0f; rot[5] = 0.0f; rot[6] = 0.0f; rot[7] = 0.0f;
                    rot[8] = 1.0f; rot[9] = 0.0f; rot[10] = 1.0f; rot[11] = 0.0f; rot[12] = 1.0f;
                    rot[13] = 0.0f; rot[14] = 0.0f;
                    MtxFromLocatorRotation(m, rot);
                    QuatFromMtx((Quat*)(*(u8**)(*(u8**)mgr + 4) + 0xC), m);
                }
                *(u32*)(*(u8**)(*(u8**)mgr + 4) + 0x20) |= 0x8000;
                *(u8*)(*(u8**)mgr + 0xC83) = 0;
            }
            CharacterQueueLimbAnim(*(u8**)gOperatingTable, "hanging", 0, 1);
            if (gOperatingTable != NULL) {
                u8* chr = *(u8**)gOperatingTable;
                if (chr != NULL) (s32)CharacterPlayLimbAnim(chr, "hanging", 0, 1);
            }
            *(u8*)(gOperatingTable + 0xA8C) = 1;
            if (i == *(s32*)(gOperatingTable + 0xA80)) LT_RefreshSlotHighlights(gOperatingTable);
        }
    }
    *(u8*)(gOperatingTable + 0xA8C) = 1;
    for (i = 0; i < gCombatPartZonesRequested; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesRequested = 0;
}
}

// 0x8001EDE4
void SetMonsterSelected(s32 a3) {
    if (gOperatingTable == 0) return;
    if ((u32)a3 > 1u) return;
    *(s32*)(gOperatingTable + 0xC00) = a3;
}

// 0x8001EE00
s32 GetMonsterSelected(void) {
    if (gOperatingTable == 0) return 0;
    return *(s32*)(gOperatingTable + 0xC00);
}

// 0x8001EE1C
u32 IsPartLoaded(void) { return gOperatingTable[0xA8C]; }

extern "C" {
// 0x8001FCA8
// Updates one input source record: p[0] = source id (channel), p[8] = source kind, result stored
// as a float at +4. Kinds 0-13 are digital buttons (analogue value above 0.005 gives 1, else 0);
// 14-21 are stick half-axes (left/right/up/down for both sticks, giving the magnitude on that
// side); 22 does nothing; 23-26 are full stick axes with a 0.005 dead zone; 27 and 28 are the
// negated stick angle (atan2 of y and x).
void InputSource_Update(u8* p) {
    s32 channel = *(s32*)(p + 0x0);
    f32 x, y;
    switch (*(u32*)(p + 0x8)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        *(f32*)(p + 0x4) = PadRegReadFloat(channel) > 0.005f ? 1.0f : 0.0f;
        break;
    case 14:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegative(x);
        break;
    case 15:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(x);
        break;
    case 16:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegativeStrict(y);
        break;
    case 17:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(y);
        break;
    case 18:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegative(x);
        break;
    case 19:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(x);
        break;
    case 20:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegativeStrict(y);
        break;
    case 21:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(y);
        break;
    case 23:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(x);
        break;
    case 24:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(y);
        break;
    case 25:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(x);
        break;
    case 26:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(y);
        break;
    case 27:
    case 28:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = -fn_8033F1FC(y, x);
        break;
    default:
        break;
    }
}
}

extern "C" {
// 0x8001CDB0
// Copies the monster's +0xA30 block entry (indexed by the current monster slot) into the save
// block's +0x114 field, when a save block exists and has a non-zero count at +0x10E8.
void SetCurrentMonster(void) {
    u8* save = *(u8**)((u8*)&gSaveSystem);
    if (gOperatingTable != NULL && *(s32*)(save + 0x10E8) > 0) {
        s32 idx = *(s32*)(gOperatingTable + 0xAD8);
        *(s32*)(save + 0x114) = *(s32*)(save + (idx << 2) + 0xA30);
    }
}
}

#include "revolution.h"

extern "C" {
void  LimbRelease(u8* p);                                      // 0x8003DCE0

void* LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);   // 0x8003DDE8

extern const char gStrHanging[];   // 0x805F8270 ("hanging")

typedef void* (*MgrVFn0)(void*);

typedef void* (*MgrVFn1)(void*, s32);

typedef void (*MgrVFn2)(void*, s32, void*);
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
void   ScopedLockCtor(ScopedLock* l);                                // 0x801F5384

void   ScopedLockDtor(ScopedLock* l, s32 flags);                     // 0x801F53B0

s32    WorldGetPhase(void* world);                                   // 0x800D83A8

void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0

void   operator_delete(void* p);                                     // 0x801D426C

void   CharacterClearPendingLimbAnims(u8* p);                                           // 0x8004D39C

void   fn_800D83B8(u8* a3, s32 a4);                                  // 0x800D83B8

void   FighterSlot_Delete(u8* p, s32 del);                                  // 0x8020E864

void   OwnedMonster_Delete(u8* p, s32 del);                                  // 0x8020EB44

extern u8   gGame[];                       // 0x803B53A0
}

typedef void (*VFnA)(void* self, s32 a);

extern "C" {
// Unhooks the part at mgr slot idx: resets the part pointer, re-registers the part's template
// (virtual slot 0xCC), and un-hangs the figure ("hanging" anim) when present.
static void LightningSlotClear(u8* mgr, s32 idx) {
    s32 off = idx * 4;
    CharacterSetLimb(*(u8**)mgr, idx, NULL);
    u8* obj = *(u8**)(mgr + off + 0xC04);
    if (obj != NULL) {
        CharacterSetLimb(*(u8**)mgr, idx, (u8*)((*(MgrVFn0*)(*(u8**)obj + 0xCC))(obj)));
        u8* t = *(u8**)(*(u8**)mgr + off + 0xC50);
        if (t != NULL) Entity_CompositeCharacterPart_SetActive(t, 0, 1);
        if (gOperatingTable != NULL) {
            u8* x = *(u8**)gOperatingTable;
            if (x != NULL) (s32)CharacterPlayLimbAnim(x, gStrHanging, 0, 1);
        }
    }
}
}

extern "C" {
// 0x8001B898
// Script callback: tears down the operating table manager: clears the zone-loaded flags, leaves the
// phase-7 world state, releases the five slot records and finally deletes the manager.
void DeInitializeOperatingTable(void) {
    if (gOperatingTable != NULL) {
        for (s32 i = 0; i < 10; i++) gCombatPartZoneLoaded[i] = 0;
        gCombatPartZonesExpected = 0;
        gCombatPartZonesRequested = 0;
        if (WorldGetPhase(gGame + 0xD5F0) == 7) {
            fn_800D83B8(gGame + 0xD5F0, *(s32*)(*(u8**)gWorldState + 0x1E0));
        }
        if (*(u8**)gOperatingTable != NULL) {
            CharacterClearPendingLimbAnims(*(u8**)gOperatingTable);
        }
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)gOperatingTable;
            u8* rec = *(u8**)(obj + 0xC50 + i * 4);
            if (rec != NULL) {
                CharacterSetLimb(obj, i, NULL);
                LimbRelease(rec);
            }
        }
        *(s32*)(gOperatingTable + 0xAE4) = 0;
        if (*(u8**)gOperatingTable != NULL) {
            *(u8**)gOperatingTable = NULL;
        }
        u8* mgr = gOperatingTable;
        if (mgr != NULL) {
            u8* obj = *(u8**)mgr;
            if (obj != NULL) {
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFnA*)(*(u8**)obj + 0x18))(obj, 0);
                ScopedLockDtor(&lock, -1);
                u8* slot = mgr;
                for (s32 i = 0; i < 5; i++) {
                    u8* rec = *(u8**)(slot + 0x1A4);
                    if (rec != NULL) {
                        FighterSlot_Delete(rec, 1);
                        *(s32*)(slot + 0x1A4) = 0;
                    }
                    slot += 0x1A4;
                }
            }
            OwnedMonster_Delete(mgr + 0x940, -1);
            __destroy_arr(mgr + 0x83C, (void (*)(void*, s32))PartDestroy, 0x30, 5);
            operator_delete(mgr);
        }
        gOperatingTable = NULL;
    }
}

// 0x8001D718
// Updates the lightning/operating-table manager for slot idx: refreshes the hit-test flag of the
// three table buttons from gCombatPartZoneLoaded (all parts loaded), and when the slot's selection index
// (+0x198) differs from the applied one (+0x19C) swaps the slot's part: the old one is released
// (unless it is one of the five preset parts), the new one is created with LimbSpawnForPart and the
// slot object's flags updated (bit 1 cleared/set, 0x8000 set). Slot stride 0x1A4, list at +8.
void LT_UpdateSlotPart(u8* mgr, s32 idx, u8* slot) {
    s32 allLoaded = 1;
    for (s32 i = 0; i < gCombatPartZonesRequested; i++) {
        if (gCombatPartZoneLoaded[i] == 0) allLoaded = 0;
    }
    gOperatingTable[0xA8C] = (u8)allLoaded;
    u8 v = gOperatingTable[0xA8C];
    if (v != 0 && gOperatingTable[0xC18] == 0) {
        gOperatingTable[0xC18] = 1;
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x60), gOperatingTable[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x6C), gOperatingTable[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x78), gOperatingTable[0xC18]);
    } else if (v == 0 && gOperatingTable != NULL) {
        gOperatingTable[0xC18] = 0;
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x60), gOperatingTable[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x6C), gOperatingTable[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x78), gOperatingTable[0xC18]);
    }

    u8* sl = mgr + idx * 0x1A4;
    s32 cnt = *(s32*)(sl + 0x1A0);
    s32 cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
    s32 prev = (cnt > 0 && *(s32*)(sl + 0x19C) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x19C) * 4) : -1;
    if (cur == prev) return;

    s32 ok = 1;
    for (s32 i = 0; i < gCombatPartZonesRequested; i++) {
        if (gCombatPartZoneLoaded[i] == 0) ok = 0;
    }
    if (cnt <= 0) return;
    if (ok != 0) {
        uintptr_t w = (uintptr_t) * (void**)(*(u8**)mgr + idx * 4 + 0xC6C);
        if (w != 0 && w < 0x3E8) ok = 0;
    }
    if (ok == 0) return;

    s32 off = idx * 4;
    u8* old = *(u8**)(*(u8**)mgr + off + 0xC50);
    if (old != NULL) {
        *(s32*)(sl + 0x1A4) = 0;
        LightningSlotClear(mgr, idx);
        s32 release = 1;
        if (old == *(u8**)(mgr + 0xC04)) release = 0;
        if (old == *(u8**)(mgr + 0xC08)) release = 0;
        if (old == *(u8**)(mgr + 0xC0C)) release = 0;
        if (old == *(u8**)(mgr + 0xC10)) release = 0;
        if (old == *(u8**)(mgr + 0xC14)) release = 0;
        if (release != 0) {
            LimbRelease(old);
            if (*(s32*)(sl + 0x1A4) != 0) *(s32*)(sl + 0x1A4) = 0;
        }
        (*(MgrVFn1*)(*(u8**)(mgr + 0x940) + 0x18))(mgr + 0x940, idx);
    }

    cnt = *(s32*)(sl + 0x1A0);
    cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
    if (cur >= 0) {
        cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
        u8* tbl = gSaveSystem + 0xA58;
        u8* part = *(u8**)(tbl + cur * 4);
        s32 def;
        if (cnt > 0 && *(s32*)(sl + 0x198) >= 0 && *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) >= 0) {
            def = **(s32**)(tbl + *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) * 4);
        } else {
            def = -1;
        }
        *(void**)(*(u8**)mgr + off + 0xC6C) = LimbSpawnForPart(part, idx, def, 0, 0);
        (*(MgrVFn2*)(*(u8**)(mgr + 0x940) + 0x14))(mgr + 0x940, idx, part);
        *(s32*)(mgr + off + 0x92C) = *(s32*)(mgr + off + 0x944);
        u8* obj = *(u8**)(sl + 0x1A8);
        if ((*(MgrVFn0*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* r = (u8*)(*(MgrVFn0*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(r + 8) &= 0xFFFFFFFDu;
        }
        *(u32*)(*(u8**)(obj + 4) + 0x20) &= 0xFFFFFFFDu;
        *(u32*)(*(u8**)(*(u8**)(sl + 0x1A8) + 4) + 0x20) |= 0x8000;
    } else {
        *(s32*)(sl + 0x1A4) = 0;
        LightningSlotClear(mgr, idx);
        u8* obj = *(u8**)(sl + 0x1A8);
        if ((*(MgrVFn0*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* r = (u8*)(*(MgrVFn0*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(r + 8) |= 2;
        }
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 2;
        *(u32*)(*(u8**)(*(u8**)(sl + 0x1A8) + 4) + 0x20) |= 0x8000;
        if (gOperatingTable != NULL) LT_RefreshSlotHighlights(gOperatingTable);
    }
    gOperatingTable[0xA8C] = 0;
    *(s32*)(sl + 0x19C) = *(s32*)(sl + 0x198);
}
}

extern "C" {
BOOL  MonsterHasPart(u8* m, const PartInstance* p);

u32    fn_8021EE94(u8* p);                               // 0x8021EE94
}

extern "C" {
// 0x8001D104
// Returns 0 when the currently selected part (from the list at +0x8+idx*0x1A4, index into the
// save block's part table +0xA58) is already equipped in one of the slots +0x944/+0x948/
// +0x94C/+0x950/+0x954 (compared by id at +0xC); returns 1 when the owning monster already has
// it, else whether fn_8021EE94 says the part is not usable (== 0).
s32 fn_8001D104(u8* g) {
    u8* list = g + *(s32*)(g + 0xA80) * 0x1A4 + 0x8;
    s32 count = *(s32*)(list + 0x198);
    s32 sel = (count > 0 && *(s32*)(list + 0x190) < count) ? *(s32*)(list + *(s32*)(list + 0x190) * 4) : -1;
    if (sel < 0) return 1;
    sel = (count > 0 && *(s32*)(list + 0x190) < count) ? *(s32*)(list + *(s32*)(list + 0x190) * 4) : -1;
    u8* save = gSaveSystem;
    u8* part = *(u8**)(save + sel * 4 + 0xA58);
    u32 id = *(u32*)(part + 0xC);
    u8* slot;
    slot = *(u8**)(g + 0x944);
    if (slot != NULL && *(u32*)(slot + 0xC) == id) return 0;
    slot = *(u8**)(g + 0x948);
    if (slot != NULL && *(u32*)(slot + 0xC) == id) return 0;
    slot = *(u8**)(g + 0x94C);
    if (slot != NULL && *(u32*)(slot + 0xC) == id) return 0;
    slot = *(u8**)(g + 0x950);
    if (slot != NULL && *(u32*)(slot + 0xC) == id) return 0;
    slot = *(u8**)(g + 0x954);
    if (slot != NULL && *(u32*)(slot + 0xC) == id) return 0;
    s32 cur = *(s32*)(gOperatingTable + 0xAD8);
    if (cur != -1) {
        u8* mon = *(u8**)(save + cur * 4 + 0xA30);
        if (mon != NULL && MonsterHasPart(mon, (const PartInstance*)part)) return 1;
    }
    return fn_8021EE94(part) == 0;
}
}

// 0x8006CB54
extern "C" void fn_8006CB54(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x210);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x214);
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x218);
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x21C);
}

extern "C" {
void*  ChoiceDestroy(void* c, s32 del);                         // 0x8020F394

void   ChoiceInit(u8* c);

// Globals (declared with the type each file loads them as)
extern u8*  gBattle;

extern f32  lbl_805FD1E8;
}

extern "C" {
// 0x800489D4
// Starts the enemy tutorial action: builds a choice record (0x124, 0, 3), stores it in the battle
// tutorial block, sets the enemy action timer from the game data, then destroys the choice.
void SetEnemyTutorialAction(void) {
    u8 choice[0xC];
    u8* tut;
    u8* gdata;
    u8* row;

    ChoiceInit(choice);
    *(s32*)(choice + 0x0) = 0x124;
    *(u8*)(choice + 0x4)  = 0;
    *(s32*)(choice + 0x8) = 3;

    tut = *(u8**)(gBattle + 0xA04);
    *(s32*)(tut + 0x38) = 0x124;
    *(u8*)(tut + 0x3C)  = *(u8*)(choice + 0x4);
    *(s32*)(tut + 0x40) = *(s32*)(choice + 0x8);

    gdata = gGameDb->data;
    row = *(u8**)(gdata + 0x99D0);
    *(f32*)(gBattle + 0xAE0) = *(f32*)(row + 0xDC) - lbl_805FD1E8;
    *(s32*)(gBattle + 0xAE8) = 1;
    *(s32*)(gBattle + 0xAD8) = 1;
    ChoiceDestroy(choice, -1);
}
}
