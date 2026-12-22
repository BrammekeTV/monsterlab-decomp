#include <stdint.h>
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/character.h"
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;

extern "C++" {
extern void*        gLab;            // 0x805FBBC8

extern StringTable* gStringTable;    // 0x805FB910

extern void*        gStringTable2;   // 0x805FB90C
}

extern "C" {
int    SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EFC

BOOL   PartAllowedAtRank(void* coll, s32 defIndex, s32 tier);        // 0x802191CC

void   PartComputeRequiredRank(void* lab, s32 defIndex, s32 tierIndex);

BOOL   SavePartTierOwned(u8* s, u32 part, s32 tier);                 // 0x802241F0

void*  DefectGetTexture(s32 defect);                                 // 0x80116A20

// lab / part info
void*  TextureLoadShared(const char* name);                                // 0x80109330

void*  LabUI_GetPartIconTexture(void* def, s32 flag);                             // 0x8011AD88

s32    PartsBook_GetSelectedRecordIndex(u8* p);                                           // 0x8011C214

s32    RecipesBook_GetSelectedPartId(u8* recipes);                                     // 0x80120390

u32    RecipesBook_GetSelectedTier(u8* p);                                           // 0x801203C0

s32    RecipesBook_GetSelectedRecipeIndex(u8* p);                                           // 0x80120504

extern const char gDefectTexturePathPieces[];   // 0x8036CF70 (texture path pieces)

extern u8* gLabBooksSections;            // 0x805FB248 (lab books section table)

extern u8  gPartInfoRankAllowed;            // 0x805FB24D

extern u8* gPartModelTexture;            // 0x805FB250 (model texture)

extern u8* gPartDefectTexture;            // 0x805FB254 (enhancement / defect texture)

extern const char* gDefectText;    // 0x805FB258 (enhancement / defect text)

extern u8* gSaveSystem;            // 0x805FBBE0 (save block pointer)
}

typedef u8* (*HashMethod)(u8* self, u32 hash);

static const u32 kHashParts   = 0x9E14654Eu;   // "parts"

static const u32 kHashRecipes = 0x9C2C1CAFu;   // "recipes"

// Globals with C++ linkage (same declarations as their defining files).
extern "C++" void* gScreenSets;               // 0x805FB654

extern "C" {
extern "C" s32 PortPartRows(void);   // PC port: 186, more with mod parts (port_modpatch.cpp)

void*  ScreenSetsCurrent(void* sets);

void*  ScreenSetFindElement(void* set, u32 hash);

s32    UISetTexture(u8* el, s32 tex);

void   TextureRelease(void* tex);

ScriptValue fn_801A1208(u8* el);
}

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C" {
u8    Parts_GetSelectedPartTier(void);                              // 0x80112FFC

u32   Recipes_GetSelectedTier(void);                              // 0x80114E14

void* PartFormatSecondaryIconName(s32 index);                         // 0x80118A6C: texture of ingredient record `index`

extern const char gStrNotFound[];   // 0x80354800 ("Not found")

extern const char gStrNotFoundUpper[];   // 0x8035480C ("NOT FOUND")

extern const char gEmptyString[];   // 0x805F8200 (empty string)
}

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

// Calls the virtual slot at byte offset `off` of obj with a hash argument.
static u8* CallVirtHash(u8* obj, s32 off, u32 hash) {
    HashMethod fn = *(HashMethod*)(*(u8**)obj + off);
    return fn(obj, hash);
}

// True when the lab books screen is on page `state` and that page answers to `hash` (vfunc 0x24).
static s32 PageActive(s32 state, u32 hash) {
    u8* top = gLabBooksSections;
    if (top == NULL) return 0;
    if (*(s32*)top != state) return 0;
    return CallVirtHash(*(u8**)(top + 4 + state * 4), 0x24, hash) != NULL;
}

// Sub-object at +off of the lab books table, queried for `hash` (vfunc 0x28), or NULL.
static u8* SubQuery(s32 off, u32 hash) {
    u8* top = gLabBooksSections;
    u8* sub = (top != NULL) ? *(u8**)(top + off) : NULL;
    if (sub == NULL) return NULL;
    return CallVirtHash(sub, 0x28, hash);
}

// Texture for the enhancement record `e` (0x24 bytes): builds "<prefix><formatted record>", falls back
// to "<prefix><default suffix>", and stores the enhancement's display text in gDefectText.
static u8* EnhancementTexture(u8* e) {
    char name[0x100];
    char path[0x100];
    SysSprintf(name, gDefectTexturePathPieces + 0x18, (s32)*(s8*)(e + 0x20), *(s32*)(e + 0x18), *(s32*)(e + 0x14),
               *(s32*)(e + 0x10), *(s32*)(e + 0xC), *(s32*)(e + 0x8));
    strcpy(path, gDefectTexturePathPieces);
    strcat(path, name);
    u8* tex = (u8*)TextureLoadShared(path);
    gDefectText = TextFromHash(*(u32*)(e + 0x8));
    if (tex == NULL) {
        strcpy(path, gDefectTexturePathPieces);
        strcat(path, gDefectTexturePathPieces + 0x30);
        tex = (u8*)TextureLoadShared(path);
    }
    return tex;
}

// Resolve a text id from TextIdFromHash; bit 31 selects the secondary table.
static inline ScriptValue LookupText(s32 id) {
    if ((u32)(id + 0x10000) == 0xFFFFu) return (ScriptValue)gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = (u32)id & 0x7FFFFFFFu;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count)
            return (ScriptValue)(*(StringTable**)&gStringTable2)->strings[index];
        return (ScriptValue)gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count)
        return (ScriptValue)gStringTable->strings[(u32)id];
    if ((u32)(id + 0x10000) == 0xFFFFu) return (ScriptValue)gStrNotFoundUpper;
    return (ScriptValue)gEmptyString;
}

extern "C" {
// 0x800F1E3C
// Sets the UI element for hash a0 to the texture of part a1 (0..0xB9); releases the element's
// previous texture (refcount at +0x24) when it drops to zero.
void PartSetPartUIImage(u32 a0, s32 a1) {
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), a0);
    if (a1 >= 0 && a1 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a1);
        PartDef copy = def;
        void* tex = LabUI_GetPartIconTexture(&copy, 0);
        u8* old = (u8*)(intptr_t)fn_801A1208(el);
        s32 refs = *(s32*)(old + 0x24) - 1;
        *(s32*)(old + 0x24) = refs;
        if (refs == 0) TextureRelease(old);
        UISetTexture((u8*)el, (s32)tex);
    }
}

// 0x800F3F80
// Display name of the part's enhancement, or NULL if it has none.
ScriptValue PartGetEnhancementName(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a0);
        s32 enhancement = def.unk20;
        if (enhancement != -1) {
            u8* entry = *(u8**)(gGameDb->data + 0x3610) + enhancement * 0x24;
            return LookupText(TextIdFromHash(*(u32*)(entry + 0x4)));
        }
    }
    return 0;
}

// 0x800F4168
// Texture of the secondary ingredient record matching the part's entry and the screen's tier.
ScriptValue PartGetSecondaryIngredientTexture(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        for (s32 i = 0; i < 0x9C; i++) {
            u8* entry = *(u8**)(gGameDb->data + 0x6C18) + i * 0x24;
            if (*(s32*)(entry + 0x20) != a0) continue;
            s32 tier = 0;
            if (CurrentScreen_Recipes() != 0) tier = (s32)Recipes_GetSelectedTier();
            else if (CurrentScreen_Parts() == 1) tier = (s32)Parts_GetSelectedPartTier();
            for (s32 j = 0; j < 0x3C; j++) {
                u8* rec = *(u8**)(gGameDb->data + 0x5328) + j * 0x18;
                if (*(s32*)(rec + 0x8) == *(s32*)(entry + 0x14) &&
                    *(s32*)(rec + 0xC) == *(s32*)(entry + 0x8) &&
                    *(s8*)(rec + 0x13) == tier)
                    return (ScriptValue)PartFormatSecondaryIconName(j);
            }
        }
    }
    return 0;
}

// 0x800F434C
// Name of the secondary ingredient record matching the part's entry and the screen's tier.
ScriptValue PartGetSecondaryIngredientName(s32 a0) {
    if (a0 >= 0 && a0 < PortPartRows()) {
        for (s32 i = 0; i < 0x9C; i++) {
            u8* entry = *(u8**)(gGameDb->data + 0x6C18) + i * 0x24;
            if (*(s32*)(entry + 0x20) != a0) continue;
            s32 tier = 0;
            if (CurrentScreen_Recipes() != 0) tier = (s32)Recipes_GetSelectedTier();
            else if (CurrentScreen_Parts() == 1) tier = (s32)Parts_GetSelectedPartTier();
            for (s32 j = 0; j < 0x3C; j++) {
                u8* rec = *(u8**)(gGameDb->data + 0x5328) + j * 0x18;
                if (*(s32*)(rec + 0x8) == *(s32*)(entry + 0x14) &&
                    *(s32*)(rec + 0xC) == *(s32*)(entry + 0x8) &&
                    *(s8*)(rec + 0x13) == tier)
                    return LookupText(TextIdFromHash(*(u32*)(rec + 0x4)));
            }
        }
    }
    return 0;
}

// 0x80115F28
// Loads the model info shown on the lab part page: finds the selected part (parts page, recipes
// page, or the operating table's selection), asks the model cache for its texture (gPartModelTexture),
// and loads the enhancement/defect texture and text (gPartDefectTexture / gDefectText). Also stores
// whether the part is allowed at its tier in gPartInfoRankAllowed.
void PartInfo_LoadModel(void) {
    s32 partId;
    if (PageActive(0, kHashParts)) {
        u8* page = SubQuery(4, kHashParts);
        if (page != NULL) {
            s32 idx = PartsBook_GetSelectedRecordIndex(page);
            partId = **(s32**)(gSaveSystem + 0xA58 + idx * 4);
        } else {
            partId = 0;
        }
    } else if (PageActive(1, kHashRecipes)) {
        u8* page = SubQuery(8, kHashRecipes);
        partId = (page != NULL) ? RecipesBook_GetSelectedPartId(page) : 0;
    } else if (LighthingTowerGetSelectingPart() == 1) {
        partId = LightningGetInventoryPartID();
    } else {
        partId = 0;
    }
    PartDef def;
    PartDbGetDef(&def, gGameDb, partId);
    PartDef copy = def;
    gPartModelTexture = (u8*)LabUI_GetPartIconTexture(&copy, 1);
    gPartDefectTexture = NULL;
    if (PageActive(1, kHashRecipes)) {
        u8* page = SubQuery(8, kHashRecipes);
        u8 tier = (u8)RecipesBook_GetSelectedTier(page);
        s32 part = RecipesBook_GetSelectedRecipeIndex(page);
        s32 recipePart = RecipesBook_GetSelectedPartId(page);
        if (SavePartTierOwned(gSaveSystem, (u32)part, (s32)tier)) {
            PartDef def2;
            PartDbGetDef(&def2, gGameDb, partId);
            PartDef copy2 = def2;
            if (copy2.unk20 != -1) {
                u8* rec = *(u8**)(gGameDb->data + 0x3610) + copy2.unk20 * 0x24;
                gPartDefectTexture = EnhancementTexture(rec);
            }
        }
        s32 tierIndex = (s32)tier - 1;
        PartComputeRequiredRank(gLab, recipePart, tierIndex);
        gPartInfoRankAllowed = (u8)PartAllowedAtRank(gLab, recipePart, tierIndex);
        return;
    }
    s32 idx;
    if (PageActive(0, kHashParts)) {
        u8* page = SubQuery(4, kHashParts);
        idx = PartsBook_GetSelectedRecordIndex(page);
    } else {
        idx = LightningGetInventoryPos();
    }
    u8* slot = *(u8**)(gSaveSystem + 0xA58 + idx * 4);
    s32 enh = *(s32*)(slot + 0x8);
    if (enh != -1) {
        u8* rec = *(u8**)(gGameDb->data + 0x3610) + enh * 0x24;
        gPartDefectTexture = EnhancementTexture(rec);
    } else {
        s32 defect = *(s32*)(slot + 0x4);
        if (defect != -1) {
            gPartDefectTexture = (u8*)DefectGetTexture(defect);
        }
    }
    PartComputeRequiredRank(gLab, *(s32*)slot, (s32)*(u8*)(slot + 0x11) - 1);
    gPartInfoRankAllowed = (u8)PartAllowedAtRank(gLab, *(s32*)slot, (s32)*(u8*)(slot + 0x11) - 1);
}
}

// 0x80116848
BOOL PartInfo_GetTexture(void) {
    return (*(s32*)&gPartModelTexture);
}

// 0x80116850
BOOL PartInfo_GetEnhanceDefectTexture(void) {
    return (*(s32*)&gPartDefectTexture);
}

// 0x80116860
s32 PartInfo_PlayerNeedsMoreRanks(void) {
    return gPartInfoRankAllowed == 0;
}

// 0x8021DA80
extern "C" void PartSetDefect(u8* a3, s32 a4) { *(s32*)(a3 + 4) = a4; }

// 0x8021DA88
extern "C" void PartSetEnhancement(u8* a3, s32 a4) { *(s32*)(a3 + 8) = a4; }

// 0x8021EF68
extern "C" s32 PartGetCurrentHealth(u8* a3) { return *(s32*)(a3 + 0x28); }

#include <stddef.h>
#include "game/node_ref.h"

extern "C" {
// 0x80116A20
// Looks up the texture of defect `arg0`: builds "<prefix><formatted defect record>" and finds it by
// name (falling back to "<prefix><default suffix>"), and stores the defect's display text (string
// table lookup of its name hash) in gDefectText.
void* DefectGetTexture(s32 arg0) {
    char sp128[0x100];
    char sp28[0x100];

    u8* e = *(u8**)(gGameDb->data + 0x31E8) + (arg0 << 5);
    u32 hash = *(u32*)(e + 0x8);
    SysSprintf(sp128, gDefectTexturePathPieces + 0x58, (s32)*(s8*)(e + 0x1C), *(s32*)(e + 0x14), *(s32*)(e + 0x10),
               *(s32*)(e + 0xC), *(s32*)(e + 0x8), *(s32*)(e + 0x4));
    strcpy(sp28, gDefectTexturePathPieces + 0x48);
    strcat(sp28, sp128);
    void* tex = TextureLoadShared(sp28);
    s32 id = TextIdFromHash(hash);
    const char* str;
    if (id == -1) {
        str = gStrNotFound;
    } else if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        u32 i = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && i < *(u32*)((u8*)gStringTable2 + 0xC)) str = arr[i];
        else str = gEmptyString;
    } else {
        const char** arr = *(const char***)((u8*)gStringTable + 0x0);
        if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) {
            str = arr[id];
        } else {
            str = gEmptyString;
            if (id == -1) str = gStrNotFoundUpper;
        }
    }
    gDefectText = str;
    if (tex == NULL) {
        strcpy(sp28, gDefectTexturePathPieces + 0x48);
        strcat(sp28, gDefectTexturePathPieces + 0x68);
        tex = TextureLoadShared(sp28);
    }
    return tex;
}
}
