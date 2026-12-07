// Missing functions batch 234: experiment/lab UI refresh (ChallengeRefreshRewardScreen), world object slot setup
// (GrowJuice_SetupZone), palette classification (WeldingPlate_ClassifyTexture), axis name lookup (GestureTest_DirectionName) and the
// combat HUD action name label (BattleHud_SetActionLabel).
#include "types.h"
#include "game/part.h"
#include "engine/math.h"

struct StringTable;

extern "C" {
#include "game/script_callbacks.h"

void* ChoiceDestroy(void* c, s32 del);                          // 0x8020F394
s32   RoundGetAttacker(void* round);                            // 0x80214F48

void* ScreenSetFindElement(void* set, u32 hash);                // 0x80198F18
void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
int   SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EFC

void  UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8

void  FighterStatsGetChoice(u8* dst, u8* src);                            // copy a choice (action, limb flag, limb)

s32   fn_80214F50(u8* p);                                       // 0x80214F50
s32   fn_80215274(u8* round, s32 side, s32 i);                  // 0x80215274
s32   fn_8021529C(u8* round, s32 side, s32 i);                  // 0x8021529C

extern u32 gBattleHudActionLabelHashes[];      // 0x805F8628 (HUD element hashes, one per side)

}

extern u8* gBattle;                        // 0x805FBBB8

extern "C++" void* gScreenSets;            // 0x805FB654
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" void* gStringTable2;          // 0x805FB90C

// Localized string for a text hash (as inlined in the HUD callbacks): "Not found" when the hash is
// unknown, otherwise the entry of the matching string table (empty string when out of range).
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return "Not found";
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        if (arr != NULL && ((u32)id & 0x7FFFFFFFu) < *(u32*)((u8*)gStringTable2 + 0xC)) {
            return arr[(u32)id & 0x7FFFFFFFu];
        }
        return "";
    }
    const char** arr = *(const char***)((u8*)gStringTable + 0x0);
    if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) return arr[id];
    if (id == -1) return "NOT FOUND";
    return "";
}

extern "C" {

}  // extern "C"

extern "C" {

}  // extern "C"

// True when the three floats equal the normalized axis vector.
static bool DirIs(const f32* d, f32 x, f32 y, f32 z) {
    Vec3 n = Vec3Normalized(Vec3{ x, y, z });
    return d[0] == n.x && d[1] == n.y && d[2] == n.z;
}

extern "C" {

// 0x800D2D38
// Name of the axis direction a vector points along ("Down", "Up", "Left", "Right", "Forward",
// "Back"); anything else is formatted into the buffer at +0x200 as "x y z" and returned.
const char* GestureTest_DirectionName(u8* p, f32* v) {
    if (DirIs(v, 0.0f, -1.0f, 0.0f)) return "Down";
    if (DirIs(v, 0.0f, 1.0f, 0.0f)) return "Up";
    if (DirIs(v, 1.0f, 0.0f, 0.0f)) return "Left";
    if (DirIs(v, -1.0f, 0.0f, 0.0f)) return "Right";
    if (DirIs(v, 0.0f, 0.0f, 1.0f)) return "Forward";
    if (DirIs(v, 0.0f, 0.0f, -1.0f)) return "Back";
    SysSprintf((char*)(p + 0x200), "%0.02f %0.02f %0.02f", v[0], v[1], v[2]);
    return (const char*)(p + 0x200);
}

// 0x80048CB4
// Fills the combat HUD action label of one side: the name of the selected action's item when one of
// its slots is usable (kind 5 or 7), otherwise a generic "no action" text; returns 1 when set.
s32 BattleHud_SetActionLabel(s32 side) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL || *(u32*)set != 0x1B66AC94u) return 0;   // "UI_MSA_Combat_HUD"
    u8* el = (u8*)ScreenSetFindElement(set, gBattleHudActionLabelHashes[side]);
    if (el == NULL) return 0;
    u8* round = *(u8**)(gBattle + 0xA0C);
    u8 choice[12];
    FighterStatsGetChoice(choice, *(u8**)(gBattle + 0xA00 + side * 4) + 0x20);
    s32 actionIdx = *(s32*)choice;
    ChoiceDestroy(choice, -1);
    u8* data = gGameDb->data;
    u8* selected = *(u8**)(gBattle + 0xA4C);
    u8* act = *(u8**)(data + 0x430) + actionIdx * 0x14;
    u8* type = *(u8**)(data + 0x8) + *(s32*)(act + 0x4) * 0x24;
    s32 statKey = *(s32*)(type + 0x8);
    u32 nameHash = *(u32*)(type + 0x10);
    if (selected != NULL && selected != *(u8**)(gBattle + 0xA00 + side * 4) && statKey != 5) return 0;
    for (s32 i = 0; i < 5; i++) {
        if (fn_80215274(round, side, i) != 0) {
            u8* rec = *(u8**)(data + 0x3610) + fn_8021529C(round, side, i) * 0x24;
            s32 kind = *(s32*)rec;
            if (kind == 7 || kind == 5) {
                UISetText(el, TextFromHash(*(u32*)(rec + 0x4)), 1);
                return 1;
            }
        }
    }
    s32 mode = *(s32*)round;
    if (((u32)(mode - 6) <= 1u && statKey != 3 && statKey != 5) || side == fn_80214F50(round)) {
        if (mode == 7) {
            if (statKey == 2) mode = 4;
            else if (statKey == 1) mode = 5;
        }
        s32 ok = 0;
        u8* ch = *(u8**)(gBattle + 0xA00 + RoundGetAttacker(round) * 4) + 0x20;
        u8 c2[12];
        FighterStatsGetChoice(c2, ch);
        s32 has = fn_80215274(round, RoundGetAttacker(round), *(s32*)(c2 + 8));
        ChoiceDestroy(c2, -1);
        if (has != 0) {
            u8 c3[12];
            FighterStatsGetChoice(c3, ch);
            u8* rec = *(u8**)(data + 0x3610) + fn_8021529C(round, RoundGetAttacker(round), *(s32*)(c3 + 8)) * 0x24;
            s32 kind = *(s32*)rec;
            ChoiceDestroy(c3, -1);
            if (kind != 5) ok = 1;
        }
        if (ok != 0) {
            u8 c4[12];
            FighterStatsGetChoice(c4, ch);
            u8* rec = *(u8**)(data + 0x3610) + fn_8021529C(round, RoundGetAttacker(round), *(s32*)(c4 + 8)) * 0x24;
            u32 hash = *(u32*)(rec + 0x4);
            ChoiceDestroy(c4, -1);
            UISetText(el, TextFromHash(hash), 1);
            return 1;
        }
        switch (mode) {
        case 4: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x570u); return 1;
        case 5: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x56Fu); return 1;
        case 3: UIText_SetString_TextID(gBattleHudActionLabelHashes[side], 0x572u); return 1;
        default: return 0;
        }
    }
    if (side == RoundGetAttacker(round) && *(u8*)(round + RoundGetAttacker(round) + 0x74) == 0) {
        UISetText(el, TextFromHash(nameHash), 1);
        return 1;
    }
    return 0;
}

}  // extern "C"
