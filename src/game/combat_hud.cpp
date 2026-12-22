// Combat HUD: the part card shown when the player highlights one of their monster's parts.
// Original: SetPartSelected 0x8004533C (auto_01_80006B40_text.s)
#include <stddef.h>

#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

// Element vtable (secondary, at +0x138): 0x2C show, 0x30 hide.
typedef void (*UIVisFn)(void* el, s32 mode);
static inline void UIShow(void* el) { (*(UIVisFn*)(*(u8**)((u8*)el + 0x138) + 0x2C))(el, 2); }
static inline void UIHide(void* el) { (*(UIVisFn*)(*(u8**)((u8*)el + 0x138) + 0x30))(el, 2); }
static inline void UISetVisible(void* el, BOOL v) { if (v) UIShow(el); else UIHide(el); }

// Stat rows to show for an action type: a key and one flag per stat (damage, defence, cost).
struct ActionDisplay {
    u32 key;
    u8  show[4];
};

extern "C" {
void*  ScreenSetsCurrent(void* sets);                          // 0x8018D1E4
void*  ScreenSetFindElement(void* set, u32 hash);                     // 0x80198F18
void   UISetText(void* el, const char* text, s32 a);           // 0x8019EFC8
void   UISetNumber(void* el, s32 n);                           // 0x8019F2A8
void   UISetNegativeNumber(void* el, s32 n);                   // 0x8019F2F4
s32    UISetTexture(u8* el, s32 tex);                       // 0x801A11FC
void   UIPlayAnim(void* el, u32 anim);                         // 0x8019BE40
int   SysSprintf(char* buf, const char* fmt, ...);            // 0x80142EFC
u8** FighterGetSlot(void*, s32);  // 0x8020E794
s32 FighterPartIsBroken(void*);
u8**           FighterStatsGetPart(u8* stats, s32 slot);     // 0x80213FE0
s32 FighterStatsGet(void*, s32);  // 0x80214950: 3 = energy
BOOL   FighterStatsHasStatus(PartInstance** p, s32 status);    // 0x80214EE0
ActionDisplay PartDbGetActionDisplay(GameDb* db, u32 key);     // 0x802165E8
s32    PartActionStat0(PartInstance* p, u32 actionKey);        // 0x8021DBE8
s32    PartActionStat1(PartInstance* p, u32 actionKey);        // 0x8021DE10
s32    PartActionCost(PartInstance* p, u32 actionKey, void* fighter);  // 0x8021E280
BOOL   CanAffordAction(s32 cost, s32 energy, u32 typeKey);     // 0x80048AB8
void   CombatHudRefreshActions(void);                          // 0x800476D8
}

extern "C++" void*        gScreenSets;     // 0x805FB654
extern u8*          gBattle;         ORIG(0x805FBBB8)
extern u8*          gSaveSystem;     ORIG(0x805FBBE0)
extern StringTable* gStringTable;    // 0x805FB910
extern void* gStringTable2;   ORIG(0x805FB90C)

#define HUD_COMBAT          0x1B66AC94   // "UI_MSA_Combat_HUD"
#define STATUS_DISABLED     0xD

// ---- data ----
extern "C" { extern u8  sCombatHudLocked; }
u8  sCombatHudLocked;                    ORIG(0x805FB099)
extern "C" { extern u8  sCombatHudEnabled; }
u8  sCombatHudEnabled = 1;               ORIG(0x805F865C)
s32        gSelectedPart = -1;            ORIG(0x805F8650)
s32        gHighlightedAction = -1;       ORIG(0x805F8654)
extern "C" { extern u8  sCombatHudDefectShown; }
u8  sCombatHudDefectShown;                  ORIG(0x805FB0BC)
extern "C" { extern u8  sCombatHudEnhancementShown; }
u8  sCombatHudEnhancementShown;             ORIG(0x805FB0BD)
extern "C" { extern u8  sCombatHudActionReady[2]; }
u8  sCombatHudActionReady[2];               ORIG(0x805FB09C)
s32        gPartSlotState[10];            ORIG(0x803C52E0)

static const u32 kDisciplineIcon[3] = { 0xF25835CB, 0x2D8AF405, 0x92825F01 };   // 0x803589EC
static const u32 kDisciplineName[3] = { 0x49829AB1, 0x4AE8C892, 0x87B52DD8 };   // 0x803589F8
static const u32 kStatValue[2][2]   = { { 0x5C9C9652, 0xC595C7E8 }, { 0x5BF1524B, 0xC2F803F1 } };
static const u32 kStatIcon[2][2][4] = {                                          // 0x80358A50
    { { 0x93BC3894, 0xA67617D1, 0x436D6C3E, 0xAFE27087 }, { 0x1D333F77, 0x9FFB2B14, 0xCDE26BDD, 0x9E0A6A1A } },
    { { 0x17F6366E, 0xFB9A46DD, 0xC72762C4, 0x5BAD5494 }, { 0x9979318D, 0xC2177A18, 0x49A86527, 0x6A454E09 } },
};
static const u32 kActionName[2]       = { 0x1D5D8016, 0x8454D1AC };
static const u32 kCostTooHigh[2]      = { 0x4E53F084, 0xD75AA13E };   // 0x805F8620
static const u32 kActionButton[2]     = { 0x78103316, 0xE11962AC };   // 0x805F85F0
static const u32 kActionReadyEvent[2] = { 0xE99A3E86, 0x70936F3C };   // 0x805F8608
static const u32 kActionLostEvent[2]  = { 0x265F1C00, 0xBF564DBA };   // 0x805F8600
static const u32 kActionElem[2]       = { 0x8B5466F5, 0x125D374F };   // 0x805F85F8
static const u32 kActionAnimOff[2]    = { 0xB86B5439, 0x05A138F7 };   // 0x805F8610
static const u32 kActionAnimOn[2]     = { 0x76B42FFE, 0xEF5649FF };   // 0x805F8618

// Resolve a string id; bit 31 selects the secondary table.
static inline const char* LookupString(u32 id) {
    if (id == 0xFFFFFFFF) return "Not found";
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = id & 0x7FFFFFFF;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count) return (*(StringTable**)&gStringTable2)->strings[index];
        return "";
    }
    if (gStringTable->strings != NULL && id < gStringTable->count) return gStringTable->strings[id];
    return id == 0xFFFFFFFF ? "NOT FOUND" : "";
}

static inline const PartAction& DbAction(s32 i) {
    return ((PartAction*)*(u8**)(gGameDb->data + 0x430))[i];
}
static inline const PartActionType& DbActionType(s32 i) {
    return ((PartActionType*)*(u8**)(gGameDb->data + 0x08))[i];
}

static inline BOOL InTutorialBattle(void) {
    return gBattle != NULL && *(s32*)(gBattle + 0xAD0) == 4;
}

// Defect / enhancement icon: show the texture and, the first time, the tutorial pop-up.
static void ShowPartModifier(void* set, u32 widget, s32 icon, BOOL tutorial, u32 nis,
                             u32 textureList, u8* shown, u32 showEvent, u32 hideEvent) {
    void* el = ScreenSetFindElement(set, widget);
    if (el == NULL) return;
    if (icon != -1) {
        if (tutorial && !InTutorialBattle() && !IsMultiPlayer()) {
            CombatHUDDisableInput(0xADBF3357);
            SendNISSignal(nis);
        }
        UISetTexture((u8*)el, UITextureList_GetTexture(textureList, icon));
        if (!*shown) {
            *shown = 1;
            UIEvent_SendToAllScreens(showEvent);
        }
    } else if (*shown) {
        *shown = 0;
        UIEvent_SendToAllScreens(hideEvent);
    }
}

// 0x8004533C
BOOL SetPartSelected(s32 slot) {
    if (sCombatHudLocked) return FALSE;
    if (slot <= -1 || slot >= 5) return FALSE;

    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL || *(u32*)set != HUD_COMBAT) return FALSE;

    u8* fighter = *(u8**)(gBattle + 0xA00);
    void* stats = fighter + 0x20;
    if (fighter == NULL || stats == NULL || ((u32*)fighter)[slot] == 0) return FALSE;
    if (FighterPartIsBroken((u8*)FighterGetSlot(fighter, slot))) return FALSE;
    if (!sCombatHudEnabled) return FALSE;

    gSelectedPart = slot;
    PartInstance* part = *((PartInstance***)fighter)[slot];
    PartDef def;
    PartDbGetDef(&def, gGameDb, part->defIndex);
    s32 discipline = def.discipline;

    char buf[0x100];
    if (void* el = ScreenSetFindElement(set, 0x18A9D495)) {
        s32* hp = *(s32**)(((u8**)fighter)[gSelectedPart] + 0x28);
        SysSprintf(buf, "%d/%d", hp[0], hp[1]);
        UISetText(el, buf, 1);
    }

    // Discipline icon and the part name in that discipline's colour.
    for (s32 i = 0; i < 3; i++) {
        if (void* el = ScreenSetFindElement(set, kDisciplineIcon[i])) UISetVisible(el, i == discipline);
        void* name = ScreenSetFindElement(set, kDisciplineName[i]);
        if (name == NULL) continue;
        if (i != discipline) { UIHide(name); continue; }
        UIShow(name);
        PartDef d;
        PartDbGetDef(&d, gGameDb, part->defIndex);
        if (part->tier >= 1 && part->tier <= PART_TIERS)
            UISetText(name, LookupString(TextIdFromHash(d.tierName[part->tier - 1])), 1);
    }

    // Action names.
    PartAction actions[2] = { DbAction(def.action1), DbAction(def.action2) };
    for (s32 a = 0; a < 2; a++) {
        if (void* el = ScreenSetFindElement(set, kActionName[a]))
            UISetText(el, LookupString(TextIdFromHash(DbActionType(actions[a].type).nameHash)), 1);
    }

    PartInstance* p = *(PartInstance**)FighterStatsGetPart((u8*)stats, gSelectedPart);
    ShowPartModifier(set, 0xCDC803FB, *(s32*)((u8*)p + 0x20),
                     *(u32*)(gSaveSystem + 0x118) > 300 && !CheckGameProgressBitFlag(0x13),
                     0x67DFB6AA, 0x15182BF7, &sCombatHudDefectShown, 0x96D26F95, 0x480CEFAF);
    p = *(PartInstance**)FighterStatsGetPart((u8*)stats, gSelectedPart);
    ShowPartModifier(set, 0x938AC70D, *(s32*)((u8*)p + 0x24),
                     !CheckGameProgressBitFlag(0x14),
                     0xC7395052, 0xFA143C1A, &sCombatHudEnhancementShown, 0xB98AADF8, 0xDC945215);

    // Per action: up to two stat rows, then the cost / availability state.
    for (s32 a = 0; a < 2; a++) {
        const PartActionType& type = DbActionType(actions[a].type);
        ActionDisplay disp = PartDbGetActionDisplay(gGameDb, type.unk00[2]);
        // asm copies the returned flag bytes permuted: row flags = {show[2], show[0], show[1]}
        u8 flags[3] = { disp.show[2], disp.show[0], disp.show[1] };
        s32 values[3];
        values[0] = PartActionStat0(part, actions[a].key);
        values[1] = PartActionStat1(part, actions[a].key);
        values[2] = PartActionCost(part, actions[a].key, fighter);

        s32 row = 0;
        for (s32 s = 0; s < 3; s++) {
            if (!flags[s]) continue;
            for (s32 j = 0; j < 4; j++)
                if (void* el = ScreenSetFindElement(set, kStatIcon[a][row][j])) UISetVisible(el, j == s);
            if (void* el = ScreenSetFindElement(set, kStatValue[a][row])) {
                if (values[s] < 0) UISetNegativeNumber(el, -values[s]);
                else UISetNumber(el, values[s]);
            }
            row++;
        }
        SysSprintf(buf, "");
        for (; row < 2; row++) {
            for (s32 j = 0; j < 4; j++)
                if (void* el = ScreenSetFindElement(set, kStatIcon[a][row][j])) UISetVisible(el, j == 3);
            if (void* el = ScreenSetFindElement(set, kStatValue[a][row])) UISetText(el, buf, 1);
        }

        s32 cost = PartActionCost(part, actions[a].key, fighter);
        PartInstance** sp = (PartInstance**)FighterStatsGetPart((u8*)stats, slot);
        BOOL usable = CanAffordAction(cost, FighterStatsGet(stats, 3), type.unk00[2]) &&
                      !(sp != NULL && FighterStatsHasStatus(sp, STATUS_DISABLED));
        if (usable) {
            if (void* el = ScreenSetFindElement(set, kCostTooHigh[a])) UIHide(el);
            if (!sCombatHudActionReady[a]) {
                if (void* el = ScreenSetFindElement(set, kActionButton[a])) {
                    UIPlayAnim(el, 0x42CCEF98);
                    UIEvent_SendToAllScreens(kActionReadyEvent[a]);
                    sCombatHudActionReady[a] = 1;
                }
            }
        } else {
            if (void* el = ScreenSetFindElement(set, kCostTooHigh[a]))
                UISetVisible(el, cost > FighterStatsGet(stats, 3));
            if (gHighlightedAction != -1) {
                UIElement_PlayUIAnim(kActionElem[gHighlightedAction], kActionAnimOff[gHighlightedAction]);
                gHighlightedAction = -1;
            }
            if (sCombatHudActionReady[a]) {
                if (void* el = ScreenSetFindElement(set, kActionButton[a])) {
                    UIPlayAnim(el, 0x88125C0F);
                    UIEvent_SendToAllScreens(kActionLostEvent[a]);
                    sCombatHudActionReady[a] = 0;
                }
            }
        }
    }

    for (s32 i = 0; i < 10; i++) gPartSlotState[i] = -1;
    gPartSlotState[slot] = 1;

    // Keep the highlighted action if the cursor is still over a usable one.
    for (s32 a = 0; a < 2; a++) {
        const PartActionType& type = DbActionType(actions[a].type);
        s32 cost = PartActionCost(part, actions[a].key, fighter);
        PartInstance** sp = (PartInstance**)FighterStatsGetPart((u8*)stats, slot);
        if (!UIElement_IsCursorOverItem(kActionElem[a])) continue;
        if (!CanAffordAction(cost, FighterStatsGet(stats, 3), type.unk00[2])) continue;
        if (sp != NULL && FighterStatsHasStatus(sp, STATUS_DISABLED)) continue;
        if (gHighlightedAction != a) {
            if (gHighlightedAction != -1)
                UIElement_PlayUIAnim(kActionElem[gHighlightedAction], kActionAnimOff[gHighlightedAction]);
            UIElement_PlayUIAnim(kActionElem[a], kActionAnimOn[a]);
        }
        SetActiveAction(a);
    }

    CombatHudRefreshActions();
    if (gSelectedPart != 4) SendNISSignal(0x1D81FBFA);
    return TRUE;
}

#include <string.h>
#include "engine/math.h"
#include "engine/rend.h"
#include "game/fp_convert.h"
#include "game/node_ref.h"
#include <math.h>
#include "engine/engine.h"
#include <stdint.h>
#include "game/character.h"
#include "revolution.h"

typedef void (*VFnI)(u8*, s32);

extern "C" {
void ChoiceInit(u8* c);                                          // 0x8020F36C

void* ChoiceDestroy(void* c, s32 del);                           // 0x8020F394

BOOL IsOnlineBattle(void);                                       // 0x80220A24

s32 MonsterGetName(u8* m, char* out, s32 size);                  // 0x80220394

void ScreenSetsActivate(void* sets, u32 hash);                   // 0x8018CD8C

void TargetListDecode(void* t, const u32* mask, s32 side);       // 0x80216240

void* TargetListDestroy(void* t, s32 del);                       // 0x80216200

void TargetListInit(void* t);                                    // 0x802161DC

ScriptValue fn_801A1208(u8* el);                                 // 0x801A1208 (image element -> texture)

s32 BattleFirstFighterWon(u8* battle);                                     // 0x80212E10

extern u8 gCombatHudSelection[];                                        // 0x803C529C (UI state block)

extern u8 gInTargetedPartTutorial[];                                        // 0x805FB0AA


extern u32 gLastDisabledHudInput;                                         // 0x805FB0A0 (last disabled HUD input hash)

extern const char lbl_80358AF0[];                                // 0x80358AF0
}

extern "C++" u8* gBattle;                                        // 0x805FBBB8

extern "C++" u8* gSaveSystem;                                    // 0x805FBBE0

extern "C++" s32 gPartSlotState[10];                             // 0x803C52E0

extern "C++" s32 gScreenHeight;                                  // 0x805F938C

static const u32 kHashCombatHud   = 0x1B66AC94u;  // "UI_MSA_Combat_HUD"

static const u32 kHashTitle       = 0xDC62BADBu;  // "Title"

static const u32 kHashWins        = 0x944D3C8Du;  // "Wins"

static const u32 kHashLosses      = 0xDBD52F87u;  // "Losses"

extern "C" {
s32   PartMatchup(s32 defA, s32 defB);                          // 0x80213988

extern "C" u8   sCombatHudActionReady[];                                     // 0x805FB09C (per action ready flags)

extern u8*  gSaveSystem;                                       // 0x805FBBE0 (save block pointer)

s32    UIElement_SetHitTestFlag(void* el, u32 flag);                                                        // 0x8019CC7C

extern const u32   gCombatRewardsHashes[];        // 0x803589D8 (HUD element hashes per limb)

extern const u32   lbl_80358AD8[];        // 0x80358AD8 (HUD element hashes)

extern const u32   kCombatHudActionElements[];        // 0x805F85F8 (HUD element hashes)

extern u8          sCombatHudEnabled;          // 0x805F865C
}

static const u32 kHudSetTag = 0x1B66AC94u;  // value at +0 of the combat HUD screen set

extern "C" {
void* Battle_GetAttackCameraAnim(void);                                    // 0x8003F7DC: (value is an id, not a pointer)

u32   Battle_GetBossCameraAnim(void);                                    // 0x8003F858

s32   Battle_IsBossFight(void);                                    // 0x8003F8D4

u8*   FighterFromStats(u8* stats);                          // 0x80213F8C

s32   PartGetBattleEnergy(const PartInstance* torso, u8** limbs);   // 0x8021ED90

extern u8*  gBattleScene;        // 0x805FB014 (battle camera object)

extern u8   lbl_805FB0BF;        // 0x805FB0BF

extern u8   lbl_805FB0C0;        // 0x805FB0C0

extern u8   gBattleMirrorY;        // 0x805FB1C0

extern u8   gBattleMirrorX;        // 0x805FB1C1

extern u32  gCombatHudEnergyNumberHashes[];      // 0x805F8638 (element hashes: energy numbers)

extern u32  gCombatHudNameHashes[];      // 0x805F8640 (element hashes: names)

extern u32  gCombatHudEnergyBarHashes[];      // 0x805F8648 (element hashes: energy bars)
}

// UI element virtual (table pointer at +0x138, slot +0x2C): notify the element of an event.
typedef void (*UIElemNotifyFn)(void*, s32);

typedef u8* (*ObjGetFn)(u8*);

extern "C" {
void*   MemAllocCounted(s32 n);                                  // 0x801D40E0

void*   DebugMenu_Construct(void* p);                                // 0x801B373C

extern u8* gCombatOMaticOwners[];     // 0x803C51D8

extern u8*  lbl_805FB078[];     // 0x805FB078 (pointer table)

extern u8*  lbl_805FB080[];     // 0x805FB080 (pointer table)

extern u8*  lbl_805FB088;       // 0x805FB088

void BattleReset(u8* b);

void PartAnimKey(char* out, s32 limb, s32 defId);

void PartSetDefect(u8* p, s32 d);

void PartSetEnhancement(u8* p, s32 e);

u8* fn_801B3938(u8* a3);              // 0x801B3938

void DebugMenu_FormatLabel(u8* p, const char* text);

const char* PartDefEnumName(s32 idx);

extern const char lbl_803588F8[];  // 0x803588F8 (format string)

// Three-state toggle on the record's flag bytes +0x4 / +0x5. alt != 0 is the entry at
// 0x8004415C; alt == 0 is the second entry at 0x8004415C + 8 (not defined separately here).
static void ToggleFlagsStep(u8* rec, s32 alt) {
    if (alt != 0) {
        if (*(u8*)(rec + 0x4) == 0) {
            *(u8*)(rec + 0x4) = 1;
            *(u8*)(rec + 0x5) = 0;
            return;
        }
        if (*(u8*)(rec + 0x5) == 0) {
            *(u8*)(rec + 0x5) = 1;
            return;
        }
        *(u8*)(rec + 0x5) = 0;
        return;
    }
    if (*(u8*)(rec + 0x4) == 0) {
        *(u8*)(rec + 0x4) = 1;
        *(u8*)(rec + 0x5) = 1;
        return;
    }
    if (*(u8*)(rec + 0x5) == 0) {
        *(u8*)(rec + 0x4) = 0;
        return;
    }
    *(u8*)(rec + 0x5) = 0;
}
}

typedef u8* (*GetRootFn)(u8* obj);          // vtable slot 0xC: the object's flag block (or NULL)

typedef s32 (*CanUseFn)(u8* obj, u8* arg);  // vtable slot 0xCC

void MonsterGenerateOpponent(void* builder, s32 tmplIndex);   // 0x8021A1D0 (C++ linkage)

extern "C" {
void PartSetDef(PartInstance* p, s32 def);                    // 0x8021D43C

void LimbRelease(u8* p);                                      // 0x8003DCE0

void* LimbSpawnWithSlot(void* part, s32 idx, s32 def, s32 zero, s32 side);  // 0x8003DFCC

void CharacterSetLimb(u8* p, s32 idx, u8* elem);                 // 0x8004C718
}

// Sets or clears flag bits in the object's root block (vtable slot 0xC, +8) and in its child (+4, +0x20).
static void ObjSetFlags(u8* o, u32 rootBits, u32 childBits, bool set) {
    if ((*(GetRootFn*)(*(u8**)o + 0xC))(o) != NULL) {
        u8* r = (*(GetRootFn*)(*(u8**)o + 0xC))(o);
        if (set) *(u32*)(r + 0x8) |= rootBits;
        else *(u32*)(r + 0x8) &= ~rootBits;
    }
    u8* c = *(u8**)(o + 0x4);
    if (set) *(u32*)(c + 0x20) |= childBits;
    else *(u32*)(c + 0x20) &= ~childBits;
}

extern "C" {
extern void* gLab;                                   // 0x805FBBC8

extern s32 gNextRewardItem;

extern u32 lbl_80358B30[];

extern u32 lbl_80358B40[];

void  TextureRelease(void* tex);                                // 0x80184028

void  operator_delete(void* p);                                 // 0x801D426C
}

// Globals (C++ linkage, as defined in the other files).
extern "C++" u8*    gRewardIconTextures[];      // 0x803C5308 (4 cached texture slots)

extern "C++" s32    gCombatHudStateRefs;        // 0x805FB090 (cache use counter)

extern "C++" void*  gCombatHudState;        // 0x805FB094 (cached block)

extern u8 lbl_803C5240[];           // 0x803C5240

extern f32 lbl_803C5318[];          // 0x803C5318 (3 floats)

extern f32 lbl_805FD1C0;            // 0x805FD1C0 (float constant)

extern f32 lbl_805FD1C4;            // 0x805FD1C4 (float constant)

extern "C" {
void  __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8
}

static const u32 kHashActions = 0x3A0D0FF5u;    // "actions"

extern "C" {
void  ScreenSetsFlush(void* sets);                                // flushes pending screen set events
}

extern const u32 lbl_80358A90[];           // 0x80358A90 (exploration HUD element hashes, 5 per side)

extern const u32 lbl_80358AB8[];           // 0x80358AB8 (exploration HUD animation hashes by state)

extern s32  gExplorationHudPartSlots[];                // 0x803C5268 (exploration HUD fighter states, 5 per side)

extern u8   sCombatHudDefectShown;                  // 0x805FB0BC

extern u8   sCombatHudEnhancementShown;                  // 0x805FB0BD

extern u8   gSelectionHudVisible;                  // 0x805FB0BE (selection HUD visible)

// Disables (flag 0) every HUD element whose hash is in the list.
static void HudDisableElements(void* set, const u32* hashes, s32 count) {
    for (s32 i = 0; i < count; i++) {
        void* el = ScreenSetFindElement(set, hashes[i]);
        if (el != NULL) UIElement_SetHitTestFlag(el, 0);
    }
}

extern "C" {
void PartDbGetDef(PartDef* out, GameDb* db, s32 index);   // 0x80216838
}

extern "C++" void UpdateAllZoneEntities(void);   // 0x80010228

extern "C" {
u32     Prop_IsHighlighted(u8* obj);                                     // 0x8006C65C

s32    fn_8006C664(u8* obj);                                     // 0x8006C664

void   Prop_SetHighlight(u8* obj, s32 state);                          // 0x8006C66C

void   Prop_ClearHighlight(u8* obj);                                     // 0x8006C6AC

void CombatHUDDisableInput(u32 a0);  // 0x800486A0

void BattleHud_MarkMatchupTargets(s32 which);  // 0x8004739C

void CombatHud_SetLimbWidgetsFlag(s32 on);  // 0x800493A8
}

extern "C" {
// 0x80042C38
// Clears the table globals and creates the object stored at +0x260.
u8* CombatOMatic_Init(u8* p) {
    void* obj;

    *(void**)(p + 0x260) = NULL;
    for (s32 i = 0; i < 6; i++) {
        ((s32*)gCombatOMaticOwners)[i] = 0;
    }
    lbl_805FB078[0] = NULL;
    lbl_805FB080[0] = NULL;
    lbl_805FB078[1] = NULL;
    lbl_805FB080[1] = NULL;
    lbl_805FB088 = NULL;
    obj = MemAllocCounted(0x70);
    if (obj != NULL) {
        obj = DebugMenu_Construct(obj);
    }
    *(void**)(p + 0x260) = obj;
    return p;
}

// Pushes the current owner's stat text to the record's text field via DebugMenu_FormatLabel.
// 0x80043400
void CombatOMatic_PartItemText(u8* arg0) {
    u8* temp_r31 = *(u8**)(arg0 + 0xD4);
    s32 var_r30 = *(s32*)(temp_r31 + 0xC);
    s32 side;
    s32 slot;
    u8* fighters;
    u8* entry;
    char sp8[0x20];
    char sp28[0x80];

    if (fn_801B3938(*(u8**)(*(u8**)temp_r31 + 0x260)) != arg0) {
        side = *(s32*)(temp_r31 + 0x4);
        slot = *(s32*)(temp_r31 + 0x8);
        fighters = *(u8**)(gBattle + side * 4 + 0xA00);
        entry = *(u8**)(fighters + slot * 4);
        if (entry != NULL) {
            u8* inner = *(u8**)entry;
            var_r30 = *(s32*)inner;
            *(s32*)(temp_r31 + 0xC) = var_r30;
        }
    }
    PartAnimKey(sp8, *(s32*)(temp_r31 + 0x8), var_r30);
    SysSprintf(sp28, lbl_803588F8, PartDefEnumName(var_r30), sp8);
    DebugMenu_FormatLabel(arg0, sp28);
}

// 0x80043538
// Battle callback: swaps the part in a fighter's slot (record at +0xD4: side +4, slot +8, def +0xC)
// for the given definition, rebuilds its battle object, flags it and resets the battle.
void CombatOMatic_PartItemApply(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0xD4);
    s32 idx = *(s32*)(rec + 0x8);
    u8* fighter = *(u8**)(gBattle + *(s32*)(rec + 0x4) * 4 + 0xA00);
    u8* ctx = *(u8**)(fighter + 0x1C);
    PartInstance* part = **(PartInstance***)(fighter + idx * 4);
    if (ctx != NULL) ctx -= 0xC48;
    u8* slot = *(u8**)(fighter + idx * 4);
    u8* obj;
    if (slot != NULL) obj = *(u8**)(slot + 0x20);
    else obj = NULL;
    if (obj != NULL) obj -= 0x264;
    CharacterSetLimb(ctx, idx, NULL);
    LimbRelease(obj);
    PartSetDef(part, *(s32*)(rec + 0xC));
    CharacterSetLimb(ctx, *(s32*)(rec + 0x8),
                (u8*)(LimbSpawnWithSlot(part, *(s32*)(rec + 0x8), *(s32*)(rec + 0xC), 0, *(s32*)(rec + 0x4))));
    u8* o = *(u8**)(ctx + *(s32*)(rec + 0x8) * 4 + 0xC50);
    ObjSetFlags(o, 2, 2, true);
    u8* c = *(u8**)(*(u8**)(ctx + *(s32*)(rec + 0x8) * 4 + 0xC50) + 0x4);
    *(u32*)(c + 0x20) |= 0x8000;
    BattleReset(gBattle);
}

// Applies the record's pending enhancement (kind 1, +0x10) or defect (kind -1, +0x14)
// to the fighter part at the record's slot, then resets the battle.
// 0x80043CF8
void CombatOMatic_ModItemApply(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0xD4);
    s32 side = *(s32*)(rec + 0x4);
    s32 slot = *(s32*)(rec + 0x8);
    u8* fighters = *(u8**)(gBattle + side * 4 + 0xA00);
    u8* entry = *(u8**)(fighters + slot * 4);
    if (entry != NULL) {
        s32 kind = *(s32*)(rec + 0x18);
        u8* part = *(u8**)entry;
        s32 v;
        if (kind == 1 && (v = *(s32*)(rec + 0x10)) != -1) {
            PartSetEnhancement(part, v);
        } else if (kind == -1) {
            v = *(s32*)(rec + 0x14);
            if (v != -1) {
                PartSetDefect(part, v);
            }
        }
    }
    BattleReset(gBattle);
}

// 0x80043D84
// Steps the two-phase counter in the record at +0xD4 (mode at +0x18: 1 uses the counter at
// +0x10 counting 0..15, -1 uses +0x14 counting 0..3, 0 idle). dir 0 steps forward, else back;
// running past an end switches phase. Stores the new mode/counters.
void CombatOMatic_ModItemStep(u8* obj, s32 dir) {
    u8* r = *(u8**)(obj + 0xD4);
    s32 mode = *(s32*)(r + 0x18);
    s32 cur;
    if (mode == 1) cur = *(s32*)(r + 0x10);
    else if (mode == -1) cur = *(s32*)(r + 0x14);
    else cur = -1;
    if (dir == 0) {
        cur++;
        if (mode == 1) {
            if (cur >= 0x10) { cur = 0; mode = -1; }
        } else if (mode == -1) {
            if (cur >= 4) { cur = -1; mode = 0; }
        } else {
            cur = 0;
            mode = 1;
        }
    } else {
        cur--;
        if (mode == 1) {
            if (cur < 0) { cur = -1; mode = 0; }
        } else if (mode == -1) {
            if (cur < 0) { cur = 0xF; mode = 1; }
        } else {
            cur = 3;
            mode = -1;
        }
    }
    if (mode == 1) {
        *(s32*)(r + 0x18) = mode;
        *(s32*)(r + 0x10) = cur;
        *(s32*)(r + 0x14) = -1;
    } else if (mode == -1) {
        *(s32*)(r + 0x18) = mode;
        *(s32*)(r + 0x14) = cur;
        *(s32*)(r + 0x10) = -1;
    } else {
        *(s32*)(r + 0x14) = -1;
        *(s32*)(r + 0x10) = -1;
        *(s32*)(r + 0x18) = 0;
    }
}

// 0x80043E94
// Battle callback: generates an opponent into the battle context (+0x898), then for each of the five
// slots whose object accepts the generated entry (vtable slot 0xCC) rebuilds the slot object.
void CombatOMatic_GenerateOpponent(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0xD4);
    u8* fighter = *(u8**)(gBattle + *(s32*)(rec + 0x0) * 4 + 0xA00);
    u8* ctx = *(u8**)(fighter + 0x1C);
    if (ctx != NULL) ctx -= 0xC48;
    MonsterGenerateOpponent(ctx + 0x898, *(s32*)(rec + 0x4));
    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(fighter + i * 4);
        u8* obj;
        if (slot != NULL) obj = *(u8**)(slot + 0x20);
        else obj = NULL;
        if (obj != NULL) obj -= 0x264;
        if (obj != NULL) {
            u8* gen = *(u8**)(ctx + i * 4 + 0x89C);
            s32 def = *(s32*)gen;
            if ((*(CanUseFn*)(*(u8**)obj + 0xCC))(obj, gen) != 0) {
                u8* part = *(u8**)(ctx + i * 4 + 0x89C);
                CharacterSetLimb(ctx, i, NULL);
                LimbRelease(obj);
                CharacterSetLimb(ctx, i, (u8*)(LimbSpawnWithSlot(part, i, def, 0, *(s32*)(rec + 0x0))));
                u8* o = *(u8**)(ctx + i * 4 + 0xC50);
                ObjSetFlags(o, 2, 2, true);
                u8* c = *(u8**)(*(u8**)(ctx + i * 4 + 0xC50) + 0x4);
                *(u32*)(c + 0x20) |= 0x8000;
            }
        }
    }
    BattleReset(gBattle);
}

// Decrements the counter at +0x4 of the record, wrapping to 0x10 below zero.
// 0x8004405C
void CombatOMatic_NumberItemPrev(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0xD4);
    s32 v = *(s32*)(rec + 0x4) - 1;
    if (v < 0) {
        v = 0x10;
    }
    *(s32*)(rec + 0x4) = v;
}

// Toggle step for the record at +0xD4 (first entry point).
// 0x8004415C
void CombatOMatic_ForcedChargeStep(u8* arg0) {
    ToggleFlagsStep(*(u8**)(arg0 + 0xD4), 1);
}

// 0x80044FA4
// Drops one use of the cached texture set; on the last use releases the four textures in
// gRewardIconTextures that reach zero references and frees the cached block.
void CombatHudState_Release(void) {
    gCombatHudStateRefs = gCombatHudStateRefs - 1;
    if (gCombatHudStateRefs != 0) {
        return;
    }
    void* block = gCombatHudState;
    if (block == NULL) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        u8* tex = gRewardIconTextures[i];
        if (tex != NULL) {
            s32 refs = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = refs;
            if (refs == 0) {
                TextureRelease(tex);
            }
            gRewardIconTextures[i] = NULL;
        }
    }
    operator_delete(block);
}

// 0x80045138
// Updates the five exploration HUD fighter badges of one side: from each fighter's health
// ratio picks a state (4 = KO'd, 3 = low, 2 = hurt, 0 = full, 1 = other) and plays the badge
// animation when the state changed.
void ExplorationHudSetFighter(u8* arg0, u8* arg1, s32 arg2) {
    if (arg1 == NULL || arg0 == NULL) return;

    s32 off = arg2 * 0x14;
    s32* states = (s32*)((u8*)gExplorationHudPartSlots + off);
    const u32* elems = (const u32*)((const u8*)lbl_80358A90 + off);

    for (s32 i = 0; i < 5; i++) {
        u8* fighter = *(u8**)(arg1 + i * 4);
        u8** slot = fighter != NULL ? (u8**)(fighter + 0x28) : NULL;
        f32 ratio = 0.0f;
        if (slot != NULL) {
            s32* hp = *(s32**)slot;
            ratio = (f32)hp[0] / (f32)hp[1];
        }

        s32 state;
        if (FighterPartIsBroken(slot)) {
            state = 4;
        } else {
            u8* tune = *(u8**)(gGameDb->data + 0x99D0);
            if (ratio < *(f32*)(tune + 0xE4)) {
                state = 3;
            } else if (ratio < *(f32*)(tune + 0xDC)) {
                state = 2;
            } else {
                f32 d = ratio - 1.0f;
                state = (d > -0.0001f && d < 0.0001f) ? 0 : 1;
            }
        }

        if (state != states[i]) {
            void* el = ScreenSetFindElement(arg0, elems[i]);
            if (el != NULL) UIPlayAnim(el, lbl_80358AB8[state]);
            states[i] = state;
        }
    }
}

// 0x800463D0
// Per-frame update of the combat HUD: round counter, the two "mutant is down" banners in
// multiplayer, the two fighters' names and energy numbers/bars, and the attack-hint flags.
void UpdateCombatHUD(f32 a0) {
    char buf[0x100];
    s32 i;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    if (*(u32*)set != HUD_COMBAT) return;
    void* el = ScreenSetFindElement(set, 0x08A85674u);
    if (el != NULL) {
        SysSprintf(buf, "Round: %d", *(s32*)(gBattle + 0xA10));
        UISetText(el, buf, 1);
        (*(UIElemNotifyFn*)(*(u8**)((u8*)el + 0x138) + 0x2C))(el, 2);
    }
    if (IsMultiPlayer() != 0) {
        u8* a = *(u8**)(gBattle + 0xA00);
        u8* b = *(u8**)(gBattle + 0xA04);
        u8* sa = *(u8**)(a + 0x20);
        if (sa != NULL) {
            u8* sb = *(u8**)(b + 0x20);
            if (sb != NULL) {
                if (*(u8*)(sa + 4) != 0 && *(u8*)(sb + 4) == 0) {
                    if (lbl_805FB0C0 == 0) {
                        lbl_805FB0C0 = 1;
                        UIEvent_SendToElement(0x63CC8B0Bu, 0xA3556852u);
                    }
                } else if (lbl_805FB0C0 != 0 && UIElement_IsUIAnimPlaying(0xA3556852u) == 0) {
                    lbl_805FB0C0 = 0;
                    UIEvent_SendToElement(0xA51E8C39u, 0xA3556852u);
                }
                if (*(u8*)(*(u8**)(a + 0x20) + 4) == 0 && *(u8*)(*(u8**)(b + 0x20) + 4) != 0) {
                    if (lbl_805FB0BF == 0) {
                        lbl_805FB0BF = 1;
                        UIEvent_SendToElement(0x8D64AB0Eu, 0x9F13DBBDu);
                    }
                } else if (lbl_805FB0BF != 0 && UIElement_IsUIAnimPlaying(0x9F13DBBDu) == 0) {
                    lbl_805FB0BF = 0;
                    UIEvent_SendToElement(0x45752889u, 0x9F13DBBDu);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        u8* stats = *(u8**)(gBattle + i * 4 + 0xA00) + 0x20;
        void* nameEl = ScreenSetFindElement(set, gCombatHudNameHashes[i]);
        if (nameEl != NULL) {
            u8* m = *(u8**)(FighterFromStats(stats) + 0x1C);
            if (m != NULL) m -= 0xC48;
            if (MonsterGetName(m + 0x898, buf, 0x100) <= 0) {
                SysSprintf(buf, "Mutant %d", 0);
            }
            UISetText(nameEl, buf, 1);
            (*(UIElemNotifyFn*)(*(u8**)((u8*)nameEl + 0x138) + 0x2C))(nameEl, 2);
        }
        void* barEl = ScreenSetFindElement(set, gCombatHudEnergyBarHashes[i]);
        if (barEl != NULL) {
            s32 cur = FighterStatsGet(stats, 3);
            if (cur > 0x3E7) cur = 0x3E7;
            PartInstance* torso = *(PartInstance**)*(u8**)(FighterFromStats(stats) + 0x10);
            s32 maxE = PartGetBattleEnergy(torso, (u8**)FighterFromStats(stats));
            if (maxE != 0) {
                if (maxE < cur) maxE = cur;
                void* numEl = ScreenSetFindElement(set, gCombatHudEnergyNumberHashes[i]);
                if (numEl != NULL) {
                    UISetNumber(numEl, cur);
                    (*(UIElemNotifyFn*)(*(u8**)((u8*)numEl + 0x138) + 0x2C))(numEl, 2);
                }
                *(f32*)((u8*)barEl + 0x78) = 32.0f * ((f32)cur / (f32)maxE);
                (*(UIElemNotifyFn*)(*(u8**)((u8*)barEl + 0x138) + 0x2C))(barEl, 0x18);
            }
        }
    }
    if (Battle_IsBossFight() != 0 && *(s32*)(gBattleScene + 0x4F4) == 1) {
        u8* cam = *(u8**)(gBattleScene + 0x4D4);
        u8* shot = (*(ObjGetFn*)(*(u8**)cam + 0x10))(cam);
        gBattleMirrorX = 1;
        if ((uintptr_t) * (u32*)(shot + 0xEC) == (uintptr_t)Battle_GetAttackCameraAnim()) {
            gBattleMirrorY = 1;
            return;
        }
        if (*(u32*)(shot + 0xEC) == Battle_GetBossCameraAnim()) {
            gBattleMirrorY = 0;
            gBattleMirrorX = 0;
        }
    }
}

// 0x80046808
// Combat HUD: the player picked action slot a0 (0 = first, else second action) of the selected
// part. Checks the action can target a limb, flags the turn as chosen and signals the HUD;
// the "special" action type is blocked until the tutorial flag is set.
void SetActionSelected(s32 a0) {
    PartDef def;
    u8** parts = *(u8***)(gBattle + 0xA00);
    PartDbGetDef(&def, gGameDb, **(s32**)parts[gSelectedPart]);
    s32 actionId = (a0 == 0) ? def.action1 : def.action2;
    u8* act = *(u8**)(gGameDb->data + 0x430) + actionId * 0x14;
    u32 key = *(u32*)act;
    s32 type = *(s32*)(act + 4);
    u32 targets = *(u32*)(act + 8);

    if (gInTargetedPartTutorial[0] != 0) {
        struct { s32 limbs[5]; s32 count; } list;
        TargetListInit(&list);
        u32 mask = targets;
        TargetListDecode(&list, &mask, gSelectedPart);
        s32 found = 0;
        for (s32 i = 0; i < list.count; i++) {
            if (list.limbs[i] == 3) { found = 1; break; }
        }
        if (found == 0) {
            SendNISSignal(0x42A334DC);
            TargetListDestroy(&list, -1);
            return;
        }
        gInTargetedPartTutorial[0] = 0;
        SendNISSignal(0xA9E9D05B);
        *(s32*)(gBattle + 0xAD4) = 1;
        **(s32**)FighterGetSlot(*(u8**)(gBattle + 0xA04), 3) = 1;
        u8 choice[0xC];
        ChoiceInit(choice);
        *(s32*)(choice + 8) = 4;
        choice[4] = 0;
        *(s32*)choice = 0x4A;
        u8* fighter = *(u8**)(gBattle + 0xA04);
        *(s32*)(fighter + 0x38) = *(s32*)choice;
        *(u8*)(fighter + 0x3C) = choice[4];
        *(s32*)(fighter + 0x40) = *(s32*)(choice + 8);
        ChoiceDestroy(choice, -1);
        TargetListDestroy(&list, -1);
    }

    s32 stat = *(s32*)(*(u8**)(gGameDb->data + 0x8) + type * 0x24 + 8);
    if (stat == 5 && *(s32*)(gBattle + 0xAD0) != 4 && CheckGameProgressBitFlag(0xF) == 0 && IsMultiPlayer() == 0) {
        CombatHUDDisableInput(0xADBF3357);
        SendNISSignal(0x6F0F0B93);
        return;
    }
    gCombatHudSelection[4] = 0;
    *(s32*)(gCombatHudSelection + 8) = gSelectedPart;
    *(u32*)gCombatHudSelection = key;
    sCombatHudLocked = 1;
    SendNISSignal(0x200523BE);
}

// 0x80046E00
// Hides the combat selection HUD: tells every screen set to hide the selection widgets,
// resets the part slot states and the highlighted action. Only while the combat HUD is current
// and the selection HUD is shown.
void HideSelectionHUD(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL || *(u32*)set != kHashCombatHud) return;
    if (gSelectionHudVisible == 0) return;

    UIEvent_SendToAllScreens(0x6F5C293Au);
    UIEvent_SendToAllScreens(0xFDD89CF0u);
    UIEvent_SendToAllScreens(0x3D77D92Du);
    if (sCombatHudDefectShown != 0) {
        sCombatHudDefectShown = 0;
        UIEvent_SendToAllScreens(0x480CEFAFu);
    }
    if (sCombatHudEnhancementShown != 0) {
        sCombatHudEnhancementShown = 0;
        UIEvent_SendToAllScreens(0xDC945215u);
    }
    ScreenSetsFlush(gScreenSets);
    u8* el = (u8*)ScreenSetFindElement(set, 0x7A1060A7u);
    if (el != NULL) {
        (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
    }
    gHighlightedAction = -1;
    for (s32 i = 0; i < 10; i++) gPartSlotState[i] = -1;
    CombatHudRefreshActions();
    gSelectionHudVisible = 0;
}

// 0x80046F30
// Copies the 12-byte UI state block gCombatHudSelection into p (s32, u8, s32 at +0/+4/+8).
void CombatHud_GetChoice(u8* p) {
    *(s32*)(p + 0x0) = *(s32*)(gCombatHudSelection + 0x0);
    *(u8*)(p + 0x4) = *(u8*)(gCombatHudSelection + 0x4);
    *(s32*)(p + 0x8) = *(s32*)(gCombatHudSelection + 0x8);
}

// 0x80046FE4
// Highlights an action (-1 clears it). For a real action it looks up the action type of the selected
// part's action (the second action when a0 is 1) and shows the first-use tutorial prompts: type 1
// disables the HUD input for the NIS unless already seen, type 2 sends its own NIS signal.
void SetActiveAction(s32 a0) {
    gHighlightedAction = a0;
    if (a0 == -1) {
        gPartSlotState[5] = -1;
        gPartSlotState[6] = -1;
        gPartSlotState[7] = -1;
        gPartSlotState[8] = -1;
        gPartSlotState[9] = -1;
        CombatHudRefreshActions();
        return;
    }
    BattleHud_MarkMatchupTargets(a0);
    CombatHudRefreshActions();

    PartDef def;
    PartDbGetDef(&def, gGameDb, ***(s32***)(*(u8**)(gBattle + 0xA00) + gSelectedPart * 4));
    u8* actions = *(u8**)(gGameDb->data + 0x430);
    s32 actionIndex = def.action1;
    if (a0 == 1) actionIndex = def.action2;
    s32 type = *(s32*)(actions + actionIndex * 0x14 + 4);
    u8* types = *(u8**)(gGameDb->data + 0x08);
    s32 typeKey = *(s32*)(types + type * 0x24 + 8);

    if (typeKey == 1 && !CheckGameProgressBitFlag(0xD)) {
        BOOL tutorial = FALSE;
        if (gBattle != NULL) tutorial = (*(s32*)(gBattle + 0xAD0) == 4);
        if (!tutorial && !IsMultiPlayer()) {
            CombatHUDDisableInput(0xADBF3357);
            SendNISSignal(0xBCF84BFA);
        }
    }
    if (typeKey == 2) {
        SendNISSignal(0x898BBA7B);
    }
}

// 0x80047230
// Builds the choice for the selected part: its first action (or the second when one is highlighted).
void SelectedAction_GetChoice(u8* arg0) {
    PartDef def;
    u32 key;
    u8* fighter = *(u8**)(gBattle + 0xA00);
    u8* part = ((u8**)fighter)[gSelectedPart];
    PartDbGetDef(&def, gGameDb, **(s32**)part);
    const PartAction* acts = *(const PartAction**)(gGameDb->data + 0x430);
    if (gHighlightedAction == 0) {
        key = acts[def.action1].key;
    } else {
        key = acts[def.action2].key;
    }
    ChoiceInit(arg0);
    arg0[4] = 0;
    *(s32*)(arg0 + 8) = gSelectedPart;
    *(u32*)arg0 = key;
}

// 0x8004739C
// Part matchup preview: marks every enemy limb targeted by the selected part's action
// (index 0 = first action, else second) in gPartSlotState (2 = strong/neutral/weak result),
// and fires the one-time tutorial NIS signals the first time a matchup is shown.
void BattleHud_MarkMatchupTargets(s32 which) {
    if (sCombatHudActionReady[which] == 0) return;

    u8** arr = *(u8***)(gBattle + 0xA00);
    u8* part = *(u8**)arr[gSelectedPart];
    PartDef def;
    PartDbGetDef(&def, gGameDb, *(s32*)part);
    s32 actionIdx = (which == 0) ? def.action1 : def.action2;
    PartAction* action = (PartAction*)*(u8**)(gGameDb->data + 0x430) + actionIdx;
    u32 mask = action->unk08;

    u8* fighter = *(u8**)(gBattle + 0xA04);
    for (s32 i = 0; i < 5; i++) {
        FighterPartIsBroken(FighterGetSlot(fighter, i));
        gPartSlotState[i + 5] = -1;
    }

    struct { s32 limbs[5]; s32 count; } t;
    TargetListInit(&t);
    TargetListDecode(&t, &mask, gSelectedPart);
    for (s32 k = 0; k < t.count; k++) {
        s32 limb = t.limbs[k];
        if (FighterPartIsBroken(FighterGetSlot(fighter, limb))) {
            limb = 4;
            if (CheckGameProgressBitFlag(0xE) == 0) {
                s32 inNis = (gBattle != NULL) ? (*(s32*)(gBattle + 0xAD0) == 4) : 0;
                if (inNis == 0 && IsMultiPlayer() == 0) {
                    CombatHUDDisableInput(0xADBF3357u);
                    SendNISSignal(0x2163BF35u);
                }
            }
        }
        if (*(u32*)(gSaveSystem + 0x118) > 0x12C && CheckGameProgressBitFlag(0x15) == 0) {
            s32 inNis = (gBattle != NULL) ? (*(s32*)(gBattle + 0xAD0) == 4) : 0;
            if (inNis == 0 && IsMultiPlayer() == 0) {
                CombatHUDDisableInput(0xADBF3357u);
                SendNISSignal(0xB9596C7Au);
            }
        }
        s32 off = limb * 4;
        s32 r = PartMatchup(*(s32*)part, **(s32**)(*(u8**)(fighter + off)));
        switch (r) {
        case 0:
        case 1:
        case 2:
            gPartSlotState[limb + 5] = 2;
            break;
        }
    }
    TargetListDestroy(&t, -1);
}

// 0x800476D8
// Re-syncs every combat HUD slot (2 sides x 5): resets a slot whose cached state is -1 and that is
// flagged, otherwise pushes the cached state when it differs from the current one.
void CombatHudRefreshActions(void) {
    s32* state = gPartSlotState;
    for (s32 side = 0; side < 2; side++) {
        u8* const* row = *(u8* const**)(gBattle + 0xA00 + side * 4);
        for (s32 i = 0; i < 5; i++) {
            u8* ent = row[i];
            u8* obj = NULL;
            if (ent != NULL) obj = *(u8**)(ent + 0x20);
            if (obj != NULL) obj -= 0x264;
            if (obj != NULL && Prop_IsHighlighted(obj) != 0 && state[i] == -1) {
                Prop_ClearHighlight(obj);
            } else if (obj != NULL && state[i] != fn_8006C664(obj)) {
                Prop_SetHighlight(obj, state[i]);
            }
        }
        state += 5;
    }
    UpdateAllZoneEntities();
}

// 0x800479D8
// Sets up the combat results screen: clears the part slot states, shows the result banner
// (text and event depend on the battle outcome), the monster name and win/loss counters, and
// rescales the vertical position of the banner image to the current screen height.
void SetUpCombatResultsScreen(void) {
    for (s32 i = 0; i < 10; i++) gPartSlotState[i] = -1;
    CombatHudRefreshActions();
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == 0) return;
    if (*(u32*)set != kHashCombatHud) return;

    ScreenSetsActivate(gScreenSets, 0x7A1060A7);
    u8* el = (u8*)ScreenSetFindElement(set, 0x7A1060A7);
    if (el != 0) (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
    CombatHud_SetLimbWidgetsFlag(1);
    CombatHUDDisableInput(gLastDisabledHudInput);
    if (BattleFirstFighterWon(gBattle) != 0) {
        UIText_SetString_TextID(0xF16D9879, 0x685);
        UIEvent_SendToScreen(0x89200344, 0xB93CA1BD);
    } else {
        UIText_SetString_TextID(0xF16D9879, 0x58C);
        UIEvent_SendToScreen(0xE53BC1BD, 0xB93CA1BD);
    }

    char name[0x100];
    memset(name, 0, sizeof(name));
    u8* title = (u8*)ScreenSetFindElement(set, kHashTitle);
    if (title != 0) {
        u8* mon = *(u8**)(*(u8**)(gBattle + 0xA00) + 0x1C);
        if (mon != 0) mon -= 0xC48;
        if (MonsterGetName(mon + 0x898, name, 0x100) <= 0) SysSprintf(name, lbl_80358AF0, 0);
        UISetText(title, name, 1);
        UIEvent_SendToScreen(0xD473317D, 0xB93CA1BD);
    }
    u8* wins = (u8*)ScreenSetFindElement(set, kHashWins);
    if (wins != 0) {
        s32 n = IsOnlineBattle() ? *(s32*)(gSaveSystem + 0xA28) : *(s32*)(gSaveSystem + 0x8F0);
        UISetNumber(wins, n);
        (*(VFnI*)(*(u8**)(wins + 0x138) + 0x2C))(wins, 2);
    }
    u8* losses = (u8*)ScreenSetFindElement(set, kHashLosses);
    if (losses != 0) {
        s32 n = IsOnlineBattle() ? *(s32*)(gSaveSystem + 0xA2C) : *(s32*)(gSaveSystem + 0x8F4);
        UISetNumber(losses, n);
        (*(VFnI*)(*(u8**)(losses + 0x138) + 0x2C))(losses, 2);
    }
    u8* banner = (u8*)ScreenSetFindElement(set, 0x1B49766F);
    if (banner != 0) {
        u8* tex = (u8*)(intptr_t)fn_801A1208(banner);
        f32 texH = (f32)*(u16*)(tex + 6);
        f32 screenH = (f32)gScreenHeight;
        f32 videoH = (f32)VideoGetHeight(&gVideo);
        *(f32*)(banner + 0x78) = (texH * screenH) / videoH;
        (*(VFnI*)(*(u8**)(banner + 0x138) + 0x2C))(banner, 0x18);
    }
}

// 0x8004859C
// Reward-screen step: pops the current reward item's element (when the active screen set is the
// reward screen) and sends the "next" event for the following slot, or the finish event when done.
void ShowNextRewardItem(void) {
    s32 start = -1;
    s32 end = *(s32*)((u8*)gLab + 0x8);
    if (*(s32*)((u8*)gLab + 0x3C) != 0) {
        start = 0;
        end += 1;
    }
    if (gNextRewardItem > start && gNextRewardItem < end) {
        u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
        if (set == NULL) return;
        if (*(u32*)set != 0x1B66AC94u) return;
        u8* el = (u8*)ScreenSetFindElement(set, lbl_80358B40[gNextRewardItem]);
        if (el != NULL) (*(void (**)(void*, s32))(*(u8**)(el + 0x138) + 0x2C))(el, 2);
    }
    s32 cur = gNextRewardItem;
    if (cur < end) {
        if (cur >= 4) return;
        UIEvent_SendToScreen(lbl_80358B30[cur], 0xCFBD5B9Eu);
        gNextRewardItem = cur + 1;
    } else {
        UIEvent_SendToScreen(0x629C1D26u, 0xCFBD5B9Eu);
    }
}

// 0x800486A0
// Greys out the combat HUD elements that belong to the input group a0 (remembered in
// gLastDisabledHudInput). Only acts while the combat HUD screen set is current.
void CombatHUDDisableInput(u32 a0) {
    gLastDisabledHudInput = a0;
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL || *(u32*)set != kHashCombatHud) return;

    switch (a0) {
    case 0xADBF3357u:  // "AlL": all limb elements, then fall through to the action buttons
        HudDisableElements(set, gCombatRewardsHashes, 5);
        sCombatHudEnabled = 0;
        // fall through
    case kHashActions:
        HudDisableElements(set, kCombatHudActionElements, 2);
        break;
    case 0x24E68B02u:
        SetPartSelected(gSelectedPart);
        break;
    case 0xAD4C5703u:
        HudDisableElements(set, lbl_80358AD8, 3);
        break;
    case 0x3F401183u:
    case 0x6A3C953Du: {
        void* el = ScreenSetFindElement(set, a0);
        if (el != NULL) UIElement_SetHitTestFlag(el, 0);
        break;
    }
    case 0x7B3219A5u: {
        HudDisableElements(set, gCombatRewardsHashes, 5);
        void* el = ScreenSetFindElement(set, gCombatRewardsHashes[4]);
        if (el != NULL) UIElement_SetHitTestFlag(el, 1);
        SetPartSelected(4);
        break;
    }
    default:
        break;
    }
}

// 0x800488E4
// Combat HUD: re-enables the HUD elements (limb elements + the 2 extra ones) and selects the part.
void CombatHUDEnableInput(void) {
    gLastDisabledHudInput = 0;
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    if (*(u32*)set != kHudSetTag) return;
    if (*(s32*)(gBattle + 0xA4C) == 0) {
        sCombatHudEnabled = 1;
        SetPartSelected(gSelectedPart);
    }
    for (s32 i = 0; i < 3; i++) {
        void* el = ScreenSetFindElement(set, lbl_80358AD8[i]);
        if (el != NULL) UIElement_SetHitTestFlag(el, 1);
    }
    for (s32 i = 0; i < 2; i++) {
        void* el = ScreenSetFindElement(set, kCombatHudActionElements[i]);
        if (el != NULL) UIElement_SetHitTestFlag(el, 1);
    }
}

// 0x8004937C
// Re-enables all HUD elements, then restores the last disabled input.
void CombatHUDRestoreDisableState(void) {
    CombatHud_SetLimbWidgetsFlag(1);
    CombatHUDDisableInput(gLastDisabledHudInput);
}

// 0x800493A8
// Sets the flag `on` on the 5 per-limb HUD elements and the 2 extra elements.
void CombatHud_SetLimbWidgetsFlag(s32 on) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    if (*(u32*)set != kHudSetTag) return;
    for (s32 i = 0; i < 5; i++) {
        void* el = ScreenSetFindElement(set, gCombatRewardsHashes[i]);
        if (el != NULL) UIElement_SetHitTestFlag(el, (u32)on);
    }
    for (s32 i = 0; i < 2; i++) {
        void* el = ScreenSetFindElement(set, kCombatHudActionElements[i]);
        if (el != NULL) UIElement_SetHitTestFlag(el, (u32)on);
    }
}

// 0x80049574
// Initialises the three-float block at lbl_803C5318 and the choice and float records in lbl_803C5240,
// and registers the choice destructor for shutdown.
void CombatHud_StaticInit(void) {
    u8* base = lbl_803C5240;
    f32 c0 = lbl_805FD1C0;
    f32 c4 = lbl_805FD1C4;

    lbl_803C5318[0] = c0;
    lbl_803C5318[1] = c4;
    lbl_803C5318[2] = c0;

    ChoiceInit(base + 0x5C);
    __register_global_object(base + 0x5C, (void (*)(void*))ChoiceDestroy, base + 0x50);

    *(f32*)(base + 0x68) = c0;
    *(f32*)(base + 0x6C) = c0;
    *(f32*)(base + 0x70) = c0;
    *(f32*)(base + 0x74) = c0;
    *(f32*)(base + 0x78) = c0;
    *(f32*)(base + 0x7C) = c0;
    *(f32*)(base + 0x80) = c0;
    *(f32*)(base + 0x84) = c0;
    *(f32*)(base + 0x88) = c0;
    *(f32*)(base + 0x8C) = c4;
    *(f32*)(base + 0x90) = c0;
    *(f32*)(base + 0x94) = c0;
    *(f32*)(base + 0x98) = c0;
    *(f32*)(base + 0x9C) = c4;
}
}

extern "C" {
void FighterStatsSetOwner(u8* stats, u32 owner);

void* PrescriptedSelection_Init(void* mem, u8* owner);  // 0x8020F564

extern u8 gInputLock[];

void FreeNodeList(u8* arg0);  // 0x801B4160
}

extern u8  gCanFieldRepair;

extern "C" {
// Gives both fighters a 0x4C-byte owner record and clears the Hit/charge counter of
// every battle entry whose state is 2; then resets the battle and the callback list.
// 0x80043824
void CombatOMatic_UsePrescripted(u8* arg0) {
    s32 i;
    s32 off;
    s32 n;
    s32 k;
    s32 off2;

    for (i = 0, off = 0; i < 2; i++, off += 4) {
        u8* fighter = *(u8**)(gBattle + off + 0xA00);
        void* owner = MemAllocCounted(0x4C);
        if (owner != NULL) {
            owner = PrescriptedSelection_Init(owner, fighter);
        }
        FighterStatsSetOwner(fighter + 0x20, (u32)owner);
    }
    n = *(s32*)(gBattle + 0xA30);
    off2 = 0;
    for (k = 0; k < n; k++, off2 += 4) {
        u8* ent;
        if (k >= *(s32*)(gBattle + 0xA30)) {
            ent = NULL;
        } else {
            ent = *(u8**)(gBattle + off2 + 0xA1C);
        }
        if (*(s32*)(ent + 0x8) == 2) {
            *(u8*)(ent + 0xC) = 0;
        }
    }
    BattleReset(gBattle);
    FreeNodeList(gInputLock);
}
}

// 0x80049364
extern "C" u32 SelectionHud_IsVisible(void) { return gSelectionHudVisible; }

// 0x8004936C
extern "C" u32 CombatHud_CanFieldRepair(void) { return gCanFieldRepair; }

extern "C" void CombatOMatic_ModItemStep(u8*, s32);

// Combat HUD, character, path.
// 0x800433F8
extern "C" void CombatOMatic_OnResetBattle(void) { BattleReset(gBattle); }

// Combat HUD.
// 0x80043CE8
extern "C" void CombatOMatic_ModItemPrev(u8* a3) { CombatOMatic_ModItemStep(a3, 1); }  // lint:ok CombatOMatic_ModItemStep is CombatOMatic_ModItemStep in the asm

// 0x80043CF0
extern "C" void CombatOMatic_ModItemNext(u8* a3) { CombatOMatic_ModItemStep(a3, 0); }  // lint:ok CombatOMatic_ModItemStep is CombatOMatic_ModItemStep in the asm

// 0x80044078
extern "C" u32 CombatOMatic_NumberItemNext(u8* a3) {
    u8* o = *(u8**)(a3 + 0xD4);
    s32 n = *(s32*)(o + 4) + 1;
    if (n < 0x11) {
        *(s32*)(o + 4) = n;
        return n;
    }
    *(s32*)(o + 4) = 0;
    return 0;
}

// 0x8004935C
extern "C" s32 CombatHud_GetSelectedPart(void) { return gSelectedPart; }

extern "C++" u8 gPartSelectionLocked;           // part selection lock flag

extern "C" u8 sCombatHudLocked;

extern "C" {
void  UIEvent_SendToAllScreens(u32 a0);             // src/game/draft_miss4.cpp

BOOL  SetPartSelected(s32 slot);                    // src/game/combat_hud.cpp

extern s32 gCombatPartZoneLoaded[];        // per-slot flags set by CombatPartZone_MarkLoaded
}

extern "C" {
// arg0 is never read (r3 is overwritten before use); arg1 is the slot index.
// 0x8003DB60
void CombatPartZone_MarkLoaded(u8* arg0, s32 arg1) {
    gCombatPartZoneLoaded[arg1] = 1;
}
}

// 0x80046F54
extern "C" u32 CombatHud_ChoiceMade(void) { return sCombatHudLocked; }

extern "C" {
// 0x80046F5C
// Resets the part-selection UI state: sends the UI reset event, clears the lock flags and all 10 part slots, selects slot 4.
void CombatHud_ResetSelection(void) {
    UIEvent_SendToAllScreens(0xD00B7E35u);
    gPartSelectionLocked = 0;
    *(s32*)(gCombatHudSelection + 0x0) = 0x4E;
    *(u8*)(gCombatHudSelection + 0x4) = 0;
    *(s32*)(gCombatHudSelection + 0x8) = 4;
    sCombatHudLocked = 0;
    for (s32 i = 0; i < 10; i++) {
        gPartSlotState[i] = -1;
    }
    SetPartSelected(4);
}
}

// 0x80049374
void CombatHUDStoreDisableState(void) {  // lint:ok CombatHud_SetLimbWidgetsFlag is CombatHud_SetLimbWidgetsFlag in the asm
    CombatHud_SetLimbWidgetsFlag(0);
}

#include "game/clip_ring.h"

extern "C" {
const char* PartSlotName(s32 slot);                              // 0x8020E7B4

char* BattleSideLabel(s32 idx, u8* buf);                             // 0x80040EFC

void DebugMenu_AddEntry(u8* menu, const char* name, void* a, void* b, void* c, void* d, void* e, void* user);  // 0x801B381C

u8* DebugMenuSelection_Init(u8* p, u8* owner);                               // 0x8003F91C

u8* AiSelectionCallback_Init(u8* p, u8* owner);                               // 0x8020BCEC

u8* HudSelection_Init(u8* p, u8* owner);                               // 0x80040090

void QueuedSelection_Init(u8* p, u8* owner);                              // 0x80040638

u8* PlayerChargeCallback_Init(u8* p, s32 arg1);                                  // 0x8004421C

void ChargeCallback_Init(u8* p, s32 a2);                                 // 0x8020F498

u8* NoChargeCallback_Init(u8* p, s32 a2);                                  // 0x800444FC

// Menu callbacks registered by DebugCombatOMaticOptionsMenu
void CombatOMatic_ForcedChargeText(u8* p);   // 0x800440E0

void CombatOMatic_ForcedChargeStep(u8* p);   // 0x8004415C (second entry point at +8)

void CombatOMatic_ApplyForcedCharge(u8* p);   // 0x80044098

void CombatOMatic_OnResetBattle(void);    // 0x800433F8

void CombatOMatic_UsePrescripted(u8* p);   // 0x80043824

void CombatOMatic_OwnerNameText(u8* p);   // 0x80043800

void CombatOMatic_ToggleSideOwner(u8* p);   // 0x800436A0

void CombatOMatic_NumberItemText(u8* p);   // 0x80044010

void CombatOMatic_NumberItemPrev(u8* p);   // 0x8004405C

u32 CombatOMatic_NumberItemNext(u8* p);    // 0x80044078

void CombatOMatic_GenerateOpponent(u8* p);   // 0x80043E94

void CombatOMatic_PartItemText(u8* p);   // 0x80043400

void CombatOMatic_PartItemNext(u8* p);   // 0x800434C8

void CombatOMatic_PartItemPrev(u8* p);   // 0x80043500

void CombatOMatic_PartItemApply(u8* p);   // 0x80043538

void CombatOMatic_ModItemText(u8* p);   // 0x80043964

void CombatOMatic_ModItemPrev(u8* p);   // 0x80043CE8

void CombatOMatic_ModItemNext(u8* p);   // 0x80043CF0

void CombatOMatic_ModItemApply(u8* p);   // 0x80043CF8

extern char gCombatOMaticMenuLabels[];  // 0x803587F0 (menu label strings)

extern char lbl_805F85A0[];  // 0x805F85A0 (" ")

u8* DebugMenu_Delete(u8* p, s32 del);            // 0x801B37C4
}

extern "C" {
// 0x80042CC0
// Releases the cached object slots, the table at +0x260 and optionally frees the object (del > 0).
void CombatOMatic_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        for (s32 i = 0; i < 6; i++) {
            u8* p = gCombatOMaticOwners[i];
            if (p != NULL) {
                (*(void (**)(void*, s32))(*(u8**)p + 8))(p, 1);
            }
            gCombatOMaticOwners[i] = NULL;
        }
        for (s32 i = 0; i < 2; i++) {
            u8* p0 = lbl_805FB078[i];
            if (p0 != NULL) {
                (*(void (**)(void*, s32))(*(u8**)p0 + 8))(p0, 1);
            }
            lbl_805FB078[i] = NULL;
            u8* p1 = lbl_805FB080[i];
            if (p1 != NULL) {
                (*(void (**)(void*, s32))(*(u8**)p1 + 8))(p1, 1);
            }
            lbl_805FB080[i] = NULL;
            u8* p2 = lbl_805FB088;
            if (p2 != NULL) {
                (*(void (**)(void*, s32))(*(u8**)p2 + 8))(p2, 1);
            }
            lbl_805FB088 = NULL;
        }
        DebugMenu_Delete(*(u8**)(arg0 + 0x260), 1);
        *(void**)(arg0 + 0x260) = NULL;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
}

// 0x80042E04
// Builds the battle debug menu: registers the per-fighter option rows (state, pad, mode, part
// rows) on the menu at +0x260, then allocates and constructs the HUD/helper objects stored in
// gCombatOMaticOwners, lbl_805FB078/80 and lbl_805FB088.
void DebugCombatOMaticOptionsMenu(u8* p) {
    char buf[0x40];
    u8* menu = *(u8**)(p + 0x260);
    strncpy((char*)menu, gCombatOMaticMenuLabels, 0x5F);
    *(u8*)(menu + 0x5F) = 0;
    for (s32 i = 0; i < 2; i++) {
        BattleSideLabel(i, (u8*)buf);
        strcat(buf, gCombatOMaticMenuLabels + 0x20);
        s32 st = *(s32*)(p + 0x250 + i * 8);
        if (st != 0 && st != 1) {
            *(u8*)(p + 0x254 + i * 8) = 0;
            *(u8*)(p + 0x255 + i * 8) = 0;
        }
        *(s32*)(p + 0x250 + i * 8) = i;
        DebugMenu_AddEntry(*(u8**)(p + 0x260), buf, (void*)CombatOMatic_ForcedChargeText, (void*)CombatOMatic_ForcedChargeStep,
                    (void*)((u8*)CombatOMatic_ForcedChargeStep + 8), (void*)CombatOMatic_ApplyForcedCharge, NULL, p + 0x250 + i * 8);
    }
    DebugMenu_AddEntry(*(u8**)(p + 0x260), gCombatOMaticMenuLabels + 0x34, NULL, NULL, NULL, (void*)CombatOMatic_OnResetBattle, NULL, p);
    DebugMenu_AddEntry(*(u8**)(p + 0x260), gCombatOMaticMenuLabels + 0x54, NULL, NULL, NULL, (void*)CombatOMatic_UsePrescripted, NULL, p);
    for (s32 i = 0; i < 2; i++) {
        BattleSideLabel(i, (u8*)buf);
        strcat(buf, gCombatOMaticMenuLabels + 0x70);
        *(u8**)(p + 0x230 + i * 8) = p;
        *(s32*)(p + 0x234 + i * 8) = i;
        DebugMenu_AddEntry(*(u8**)(p + 0x260), buf, (void*)CombatOMatic_OwnerNameText, (void*)CombatOMatic_ToggleSideOwner, (void*)CombatOMatic_ToggleSideOwner,
                    NULL, NULL, p + 0x230 + i * 8);
    }
    for (s32 i = 0; i < 2; i++) {
        BattleSideLabel(i, (u8*)buf);
        strcat(buf, gCombatOMaticMenuLabels + 0x88);
        s32 v = *(s32*)(p + 0x244 + i * 8);
        if (v < 0 || v >= 0x11) *(s32*)(p + 0x244 + i * 8) = 0;
        *(s32*)(p + 0x240 + i * 8) = i;
        DebugMenu_AddEntry(*(u8**)(p + 0x260), buf, (void*)CombatOMatic_NumberItemText, (void*)CombatOMatic_NumberItemPrev, (void*)CombatOMatic_NumberItemNext,
                    (void*)CombatOMatic_GenerateOpponent, NULL, p + 0x240 + i * 8);
    }
    DebugMenu_AddEntry(*(u8**)(p + 0x260), gCombatOMaticMenuLabels + 0xA4, NULL, NULL, NULL, NULL, NULL, NULL);
    for (s32 fi = 0; fi < 2; fi++) {
        for (s32 part = 0; part < 5; part++) {
            u8* e = p + fi * 0x8C + part * 0x1C;
            *(u8**)(e + 0x0) = p;
            *(s32*)(e + 0x4) = fi;
            *(s32*)(e + 0x8) = part;
            u8* fighter = *(u8**)(gBattle + 0xA00 + fi * 4);
            u8* partObj = *(u8**)(fighter + part * 4);
            if (partObj != NULL) {
                *(s32*)(e + 0xC) = **(s32**)partObj;
                BattleSideLabel(fi, (u8*)buf);
                strcat(buf, lbl_805F85A0);
                strcat(buf, PartSlotName(part));
                DebugMenu_AddEntry(*(u8**)(p + 0x260), buf, (void*)CombatOMatic_PartItemText, (void*)CombatOMatic_PartItemNext,
                            (void*)CombatOMatic_PartItemPrev, (void*)CombatOMatic_PartItemApply, NULL, e);
            }
        }
    }
    DebugMenu_AddEntry(*(u8**)(p + 0x260), gCombatOMaticMenuLabels + 0xCC, NULL, NULL, NULL, NULL, NULL, NULL);
    for (s32 fi = 0; fi < 2; fi++) {
        for (s32 part = 0; part < 5; part++) {
            u8* e = p + fi * 0x8C + part * 0x1C;
            *(u8**)(e + 0x118) = p;
            *(s32*)(e + 0x11C) = fi;
            *(s32*)(e + 0x120) = part;
            *(s32*)(e + 0x124) = *(s32*)(e + 0xC);
            u8* fighter = *(u8**)(gBattle + 0xA00 + fi * 4);
            u8* partObj = *(u8**)(fighter + part * 4);
            // (partObj + 0x28) is never null once partObj is non-null, so the asm's second test is moot.
            if (partObj != NULL) {
                *(s32*)(e + 0x124) = **(s32**)partObj;
                u8* info = *(u8**)(partObj + 0x28);
                s32 a = *(s32*)(info + 0x20);
                s32 b = *(s32*)(info + 0x24);
                if (a != -1) {
                    *(s32*)(e + 0x128) = a;
                    *(s32*)(e + 0x12C) = -1;
                    *(s32*)(e + 0x130) = 1;
                } else if (b != -1) {
                    *(s32*)(e + 0x128) = -1;
                    *(s32*)(e + 0x12C) = b;
                    *(s32*)(e + 0x130) = -1;
                } else {
                    *(s32*)(e + 0x128) = -1;
                    *(s32*)(e + 0x12C) = -1;
                    *(s32*)(e + 0x130) = 0;
                }
                BattleSideLabel(fi, (u8*)buf);
                strcat(buf, lbl_805F85A0);
                strcat(buf, PartSlotName(part));
                DebugMenu_AddEntry(*(u8**)(p + 0x260), buf, (void*)CombatOMatic_ModItemText, (void*)CombatOMatic_ModItemPrev,
                            (void*)CombatOMatic_ModItemNext, (void*)CombatOMatic_ModItemApply, NULL, e + 0x118);
            }
        }
    }
    u8* f0 = *(u8**)(gBattle + 0xA00);
    u8* f1 = *(u8**)(gBattle + 0xA04);
    u8* o = (u8*)MemAllocCounted(0x54);
    if (o != NULL) o = DebugMenuSelection_Init(o, f0);
    gCombatOMaticOwners[0] = o;
    o = (u8*)MemAllocCounted(0x50);
    if (o != NULL) o = AiSelectionCallback_Init(o, f0);
    gCombatOMaticOwners[1] = o;
    o = (u8*)MemAllocCounted(0x54);
    if (o != NULL) o = DebugMenuSelection_Init(o, f1);
    gCombatOMaticOwners[2] = o;
    o = (u8*)MemAllocCounted(0x50);
    if (o != NULL) o = AiSelectionCallback_Init(o, f1);
    gCombatOMaticOwners[3] = o;
    o = (u8*)MemAllocCounted(0x50);
    if (o != NULL) o = HudSelection_Init(o, f0);
    gCombatOMaticOwners[4] = o;
    // The asm stores r3 after the constructor call; the constructor leaves the object in r3.
    o = (u8*)MemAllocCounted(0x6C);
    if (o != NULL) QueuedSelection_Init(o, f1);
    gCombatOMaticOwners[5] = o;
    for (s32 i = 0; i < 2; i++) {
        o = (u8*)MemAllocCounted(0x4D4);
        if (o != NULL) o = PlayerChargeCallback_Init(o, 0)/*arg1 leftover*/;
        lbl_805FB078[i] = o;
        o = (u8*)MemAllocCounted(0x48);
        if (o != NULL) ChargeCallback_Init(o, 0);
        lbl_805FB080[i] = o;
    }
    o = (u8*)MemAllocCounted(0x48);
    if (o != NULL) o = NoChargeCallback_Init(o, 0);
    lbl_805FB088 = o;
}
}

extern "C" {
extern u8 gCombatOMaticOwnerToggled[];          // 0x805FB070
}

extern "C" {
// 0x800436A0
// Battle callback: toggles gCombatOMaticOwnerToggled[side], sets the fighter's owner from gCombatOMaticOwners
// (entry side*2+1 when set, side*2 when cleared), points the +0xA54 entry at the matching pointer
// table and flags every effect record of kind 2.
void CombatOMatic_ToggleSideOwner(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0xD4);
    s32 side = *(s32*)(rec + 0x4);
    u8* fighter = *(u8**)(gBattle + side * 4 + 0xA00);
    gCombatOMaticOwnerToggled[side] = (gCombatOMaticOwnerToggled[side] == 0);
    side = *(s32*)(rec + 0x4);
    if (gCombatOMaticOwnerToggled[side] != 0) {
        FighterStatsSetOwner(fighter + 0x20, (u32)((s32*)gCombatOMaticOwners)[side * 2 + 1]);
        *(s32*)(gBattle + *(s32*)(rec + 0x4) * 4 + 0xA54) = 0;
        s32 s = *(s32*)(rec + 0x4);
        *(u8**)(gBattle + s * 4 + 0xA54) = lbl_805FB080[s];
    } else {
        FighterStatsSetOwner(fighter + 0x20, (u32)((s32*)gCombatOMaticOwners)[side * 2]);
        *(s32*)(gBattle + *(s32*)(rec + 0x4) * 4 + 0xA54) = 0;
        s32 s = *(s32*)(rec + 0x4);
        *(u8**)(gBattle + s * 4 + 0xA54) = lbl_805FB078[s];
    }
    s32 count = *(s32*)(gBattle + 0xA30);
    for (s32 i = 0; i < count; i++) {
        u8* e;
        if (i >= *(s32*)(gBattle + 0xA30)) e = NULL;
        else e = *(u8**)(gBattle + i * 4 + 0xA1C);
        if (*(s32*)(e + 0x8) == 2) *(u8*)(e + 0xC) = 1;
    }
}
}

#include <stdio.h>

extern "C" {
char* StrCopy(char* dst, const char* src);

u8* DebugActionMenu_Init(u8* p);              // 0x8003FB24

u8* SelectionCallback_Init(u8* p, u8* arg1);     // 0x8020F3D4

extern u8 gDebugMenuActionSelectionCallbackVtable[];   // 0x803584D4 (vtable)

extern const char lbl_803584C0[];  // 0x803584C0 (string)

void  MultidirectionalSpikeRecognizer_Construct(u8* p, s32 a4);               // 0x801F8238 (small_801F.cpp)

void  fn_801F8F34(u8* p, f32 v);                // 0x801F8F34 (small_801F.cpp)

void  fn_801F8FA0(u8* p, f32 v);                // 0x801F8FA0 (small_801F.cpp)

void  MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n);     // 0x801F8628
}

extern u8 gPlayerInputGestureCallbackVtable[];         // 0x80358920 (vtable)

extern u8 gScriptCtx[];         // 0x803C4298 (level info block)

extern f32 lbl_805FD190;          // 0x805FD190 (float constant)

extern f32 lbl_805FD194;          // 0x805FD194 (float constant)

extern f32 lbl_805FD198;          // 0x805FD198 (float constant)

extern f32 lbl_805FD19C;          // 0x805FD19C (float constant)

extern f32 lbl_805FD1A0;          // 0x805FD1A0 (float constant)

extern void* gStringTable2;               // 0x805FB90C

extern "C" {
char* strcpy(char* d, const char* s);

extern const char gEmptyString[];  // 0x805F8200 (empty string)

extern const char gStrNotFound[];  // 0x80354800 ("Not found")

extern const char gStrNotFoundUpper[];  // 0x8035480C ("NOT FOUND")
}

extern const char gDebugMenuLabelFormat[];        // 0x805F9558 ("%s: %s")

extern "C" {
extern u8 lbl_803C51F0[];  // 0x803C51F0 (3-float record)

extern f32 lbl_805FD188;  // 0x805FD188

extern f32 lbl_805FD18C;  // 0x805FD18C
}

// String-table lookup by text id: -1 gives the not-found text, the high bit selects the second table.
static const char* LookupText(s32 id) {
    if (id == -1) return gStrNotFound;
    if (((u32)id & 0x80000000u) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x0);
        u32 idx = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && idx < *(u32*)(t + 0xC)) return arr[idx];
        return gEmptyString;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x0);
    if (arr != NULL && (u32)id < *(u32*)(t + 0xC)) return arr[id];
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}

extern "C" {
// Debug menu callback: initialises the object, allocates a 0x9C-byte helper
// and stores it at +0x4C. Returns arg0.
// 0x8003F91C
u8* DebugMenuSelection_Init(u8* arg0, u8* arg1) {
    u8* var_r3;
    SelectionCallback_Init(arg0, arg1);
    *(void**)(arg0 + 0x4C) = NULL;
    *(void**)arg0 = gDebugMenuActionSelectionCallbackVtable;
    *(u8*)(arg0 + 0x50) = 0;
    var_r3 = (u8*)MemAllocCounted(0x9C);
    if (var_r3 != NULL) {
        var_r3 = DebugActionMenu_Init(var_r3);  // constructs in the new allocation
    }
    *(u8**)(arg0 + 0x4C) = var_r3;
    *(u8*)(arg0 + 0x5) = 1;
    StrCopy((char*)(arg0 + 0xC), lbl_803584C0);
    return arg0;
}

// 0x80043964
// Battle callback: shows the name of the selected entry. The record (+0xD4) holds the kind at +0x18
// (1 = part action table +0x3610, -1 = table +0x31E8, 0 = none) and the indices at +0x10/+0x14;
// when the object at +0 is not the current one the selection is refreshed from the fighter status
// (+0x28 -> +0x20/+0x24). Formats " %s" with the name ("None" when nothing selected).
void CombatOMatic_ModItemText(u8* arg0) {
    char name[0x34];
    char text[0x90];
    s32 sel = -1;
    u8* rec = *(u8**)(arg0 + 0xD4);
    switch (*(s32*)(rec + 0x18)) {
    case -1:
        sel = *(s32*)(rec + 0x14);
        break;
    case 0:
        sel = -1;
        break;
    case 1:
        sel = *(s32*)(rec + 0x10);
        break;
    }
    if (fn_801B3938(*(u8**)(*(u8**)(rec + 0x0) + 0x260)) != arg0) {
        u8* fighter = *(u8**)(*(u8**)(gBattle + *(s32*)(rec + 0x4) * 4 + 0xA00) + *(s32*)(rec + 0x8) * 4);
        if (fighter != NULL) {
            u8* status = *(u8**)(fighter + 0x28);
            sel = *(s32*)(status + 0x20);
            s32 other = *(s32*)(status + 0x24);
            if (sel != -1) {
                *(s32*)(rec + 0x10) = sel;
                *(s32*)(rec + 0x14) = -1;
                *(s32*)(rec + 0x18) = 1;
            } else if (other != -1) {
                sel = other;
                *(s32*)(rec + 0x10) = -1;
                *(s32*)(rec + 0x14) = other;
                *(s32*)(rec + 0x18) = -1;
            } else {
                *(s32*)(rec + 0x10) = -1;
                sel = -1;
                *(s32*)(rec + 0x14) = -1;
                *(s32*)(rec + 0x18) = 0;
            }
        }
    }
    name[0] = 0;
    if (sel > -1) {
        s32 kind = *(s32*)(rec + 0x18);
        if (kind == 1) {
            u8* e = *(u8**)(gGameDb->data + 0x3610) + sel * 0x24;
            SysSprintf(name, "%s", LookupText(TextIdFromHash(*(u32*)(e + 0x4))));
        } else if (kind == -1) {
            u8* e = *(u8**)(gGameDb->data + 0x31E8) + (sel << 5);
            SysSprintf(name, "%s", LookupText(TextIdFromHash(*(u32*)(e + 0x4))));
        }
    } else {
        strcpy(name, "None");
    }
    SysSprintf(text, " %s", name);
    DebugMenu_FormatLabel(arg0, text);
}

// 0x800441FC
// Sets the record {a, b, a} from two constants.
void fn_800441FC(void) {
    f32 a = lbl_805FD188;
    f32 b = lbl_805FD18C;
    *(f32*)(lbl_803C51F0 + 0x0) = a;
    *(f32*)(lbl_803C51F0 + 0x4) = b;
    *(f32*)(lbl_803C51F0 + 0x8) = a;
}

// 0x8004421C
// Resets the controller sub-object at +0x48: sets the vtable, the two timers at +0x4CC/+0x4D0,
// the control bytes {-1, 0, 0}, a zero at +0xE0 and the float at +0xDC. Returns the record.
u8* PlayerChargeCallback_Init(u8* arg0, s32 arg1) {
    s8 ctl[3];

    ChargeCallback_Init(arg0, arg1);
    *(void**)arg0 = (void*)gPlayerInputGestureCallbackVtable;
    MultidirectionalSpikeRecognizer_Construct(arg0 + 0x48, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(arg0 + 0x4CC) = lbl_805FD190;
    *(f32*)(arg0 + 0x4D0) = lbl_805FD194;
    ctl[0] = -1;
    ctl[1] = 0;
    ctl[2] = 0;
    fn_801F8F34(arg0 + 0x48, lbl_805FD198);
    fn_801F8FA0(arg0 + 0x48, lbl_805FD19C);
    *(s32*)(arg0 + 0xE0) = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x48, ctl, 1);
    *(f32*)(arg0 + 0xDC) = lbl_805FD1A0;
    return arg0;
}

// 0x800477D0
// Script callback ActionSelectable: per-action flag byte table lookup.
u32 /*0x06*/ ActionSelectable(s32 a0) {
    return sCombatHudActionReady[a0];
}

// 0x801B4308
// Formats "%s: %s" (buffer, text) into the buffer's tail at +0x60 (0x5F bytes) and terminates it.
void DebugMenu_FormatLabel(u8* arg0, const char* arg1) {
    *(u8*)(arg0 + 0xBF) = 0;
    snprintf((char*)(arg0 + 0x60), 0x5F, gDebugMenuLabelFormat, (char*)arg0, arg1);
}
}

extern "C" {
extern u8 lbl_803C5200[];  // 0x803C5200 (3-float record)

extern f32 lbl_805FD1A4;  // 0x805FD1A4

u8*      MotionRecognizers_GetList(void);

void     PtrArray_Remove(u8* p, u8* key);

void*    DebugRecord_Alloc(s32 kind);

s32      fn_80220A2C(void);

u32      Crc32_Buffer(u8* data, s32 len);
}

extern "C" {
// 0x8004434C
// Per-frame state step: a latched flag at +0x45 returns the value at +0x46; otherwise
// a countdown at +0x4CC is advanced by farg0 and, when it runs out, a record is queued.
u8 PlayerChargeCallback_Poll(u8* arg0, f32 farg0) {
    if (*(u8*)(arg0 + 0x45) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        return *(u8*)(arg0 + 0x46);
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        f32 f2 = *(f32*)(arg0 + 0xDC);
        if (f2 > lbl_805FD194) {
            *(f32*)(arg0 + 0x50) = f2;
        }
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x48);
        u8* r = (u8*)DebugRecord_Alloc(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 1;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)Crc32_Buffer(r, 0x28);
        }
        return 1;
    }
    f32 cd = *(f32*)(arg0 + 0x4CC);
    if (!(cd >= lbl_805FD194)) {
        *(u8*)(arg0 + 0x44) = 1;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x48);
        u8* r = (u8*)DebugRecord_Alloc(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 0;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)Crc32_Buffer(r, 0x28);
        }
        return 0;
    }
    *(f32*)(arg0 + 0x4CC) = cd - farg0;
    return 0;
}

// 0x800444DC
// Sets the record {a, b, a} from two constants.
void fn_800444DC(void) {
    f32 a = lbl_805FD194;
    f32 b = lbl_805FD1A4;
    *(f32*)(lbl_803C5200 + 0x0) = a;
    *(f32*)(lbl_803C5200 + 0x4) = b;
    *(f32*)(lbl_803C5200 + 0x8) = a;
}
}
