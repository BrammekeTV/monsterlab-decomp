#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

struct StringTable;
extern void* gLab;                  // 0x805FBBC8 (C++ linkage)
extern void* gScreenSets;           // 0x805FB654 (C++ linkage)
extern StringTable* gStringTable;   // 0x805FB910 (C++ linkage)
extern StringTable* gStringTable2;  // 0x805FB90C (C++ linkage)

extern "C" {

void ScreenSetsFlush(void* sets);

BOOL fn_802188CC(u8* lab);                      // 0x802188CC
void* fn_8033AE04(u32* out);                    // 0x8033AE04

void fn_801ECDE8(u8* p, s32 idx, u32 a, s32 immediate);

extern u8*  lbl_805FAF78;                       // 0x805FAF78 (current monster record)
extern u8*  lbl_805FBBE0;                       // 0x805FBBE0 (save block pointer)
extern u8   lbl_805FB0E0;                       // 0x805FB0E0 (byte flag)

extern f32  lbl_80346C70[];                     // 0x80346C70 (float table)

extern const char lbl_805F8200[];               // 0x805F8200 (empty string)
extern const char lbl_80354800[];               // 0x80354800 (string)
extern const char lbl_8035480C[];               // 0x8035480C (string)

// 0x800FA564
// Table row (+0x8) of the chosen experiment ingredient; 0 when no ingredient is chosen.
s32 GetExperimentScienceType(void) {
    if (fn_802188CC((u8*)gLab) != 0) {
        s32 idx = *(s32*)((u8*)gLab + 0x48);
        u8* tbl = *(u8**)(gGameDb->data + 0x3E60);
        return *(s32*)(tbl + idx * 0xC + 0x8);
    }
    return 0;
}

// 0x801DC3A8
// Identity on a hash value.
u32 GetHash(u32 a0) {
    return a0;
}

// 0x8010366C
// Health of an entity: float at +0x24 of the sub-object at +0x4, truncated to an integer.
s32 GetHealth(void* a0) {
    return (s32)*(f32*)(*(u8**)((u8*)a0 + 0x4) + 0x24);
}

// 0x8006F514
// Number of the five intersector slots (+0x1D4 .. +0x1F4, step 8) that are set; 0 for a null object.
s32 GetIntersectorCount(void* a0) {
    u8* p = (u8*)a0;
    s32 n = 0;
    if (p == NULL) {
        return 0;
    }
    if (*(s32*)(p + 0x1D4) != 0) n = 1;
    if (*(s32*)(p + 0x1DC) != 0) n += 1;
    if (*(s32*)(p + 0x1E4) != 0) n += 1;
    if (*(s32*)(p + 0x1EC) != 0) n += 1;
    if (*(s32*)(p + 0x1F4) != 0) n += 1;
    return n;
}

// 0x8001E704
// Name for the script: the +0xA90 value when +0xBF8 is 0 and +0xAD8 is -1, otherwise a pointer to
// the name text at +0xAE8; 0 when there is no current monster.
ScriptValue GetMonsterName(void) {
    u8* p = lbl_805FAF78;
    if (p == NULL) {
        return 0;
    }
    if (*(s32*)(p + 0xBF8) == 0 && *(s32*)(p + 0xAD8) == -1) {
        return (ScriptValue)*(s32*)(p + 0xA90);
    }
    return (ScriptValue)(p + 0xAE8);
}

// 0x8001DFC8
// 1 when the count at +0x10E8 of the save block is positive, else 0.
s32 GetMonstersAvailableToModify(void) {
    return *(s32*)(lbl_805FBBE0 + 0x10E8) > 0;
}

// 0x801427F0
// Random seed: the original passes an uninitialised stack word to fn_8033AE04 (MSL localtime,
// which only reads it) and returns that word, so on the console the seed is whatever the stack
// held, the same at every boot. The PC build gives it a fixed value: a stack word there changes
// from run to run (address layout), which made battles play out differently each time.
u32 GetRandomSeed(void) {
    u32 seed = 0;
    fn_8033AE04(&seed);
    return seed;
}

// 0x800E76CC
// Identity on a pointer.
void* GetTHIS(void* a0) {
    return a0;
}

// 0x801401FC
// Text for an id: 0xFFFFFFFF gives lbl_80354800; ids with bit 31 index gStringTable2 (id & 0x7FFFFFFF),
// others index gStringTable; anything else gives the empty string.
const char* GetText(s32 id) {
    u32 uid = (u32)id;
    if (uid + 0x10000u == 0xFFFFu) {
        return lbl_80354800;
    }
    if ((uid & 0x80000000u) && gStringTable2 != NULL) {
        u8* tbl2 = (u8*)gStringTable2;
        const char** strings2 = *(const char***)tbl2;
        u32 idx = uid & 0x7FFFFFFFu;
        if (strings2 != NULL && idx < *(u32*)(tbl2 + 0xC)) {
            return strings2[idx];
        }
        return lbl_805F8200;
    }
    {
        u8* tbl = (u8*)gStringTable;
        const char** strings = *(const char***)tbl;
        if (strings != NULL && uid < *(u32*)(tbl + 0xC)) {
            return strings[uid];
        }
    }
    if (uid + 0x10000u == 0xFFFFu) {
        return lbl_8035480C;
    }
    return lbl_805F8200;
}

// 0x800EFB88
// Hides the instruction screen: flushes the screen sets unless lbl_805FB0E0 is set, hides three
// UI elements, pops the screen, and unpauses the exploration characters when a0 is nonzero.
void HideInstructionScreen(u32 a0) {
    if (lbl_805FB0E0 == 0) {
        ScreenSetsFlush(gScreenSets);
    }
    UIElement_SetVisibleFlag(0xBA036DE3u, 0u);
    UIElement_SetVisibleFlag(0x0C9524ACu, 0u);
    UIElement_SetVisibleFlag(0xFD805850u, 0u);
    UIScreen_PopScreen(0x0C4FC83Bu);
    if (a0 != 0) {
        UnPauseAllExplorationCharacters();
    }
}

}  // extern "C"
