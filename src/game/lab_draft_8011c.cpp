// Functions of src/game/draft_8011c.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Lab books: ingredient / recipe selection and active-part queries (0x8011xxxx).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8* gLabBooksSections;                // 0x805FB248 (lab books section table pointer)
extern u8* gSaveSystem;                // 0x805FBBE0 (save block pointer)

void CreaturesBook_Step(u8* arg0, s32 arg1);   // 0x8011726C
u8*  IngredientsBook_GetSelectedCount(u8* ingredients);        // 0x80118C24 (selected ingredient entry or NULL)
s32  IngredientsBook_HasValidIngredient(u8* p, s32 a, s32 b);    // 0x80118C54
void IngredientsBook_SelectIngredient(u8* p, s32 a, s32 b);    // 0x80118E88
void IngredientSelection_SetKeyIngredient(u8* entry);              // 0x80119810
void IngredientSelection_SetSecondaryIngredient(u8* entry);              // 0x80119858
void IngredientSelection_SetFromRecipe(s32 a, u32 b);           // 0x801198A0
s32  IngredientSelection_GetRecipe(void);                   // 0x80119FF4 (selected entry index)
BOOL PartsBook_GetSelectedRecordIndex(u8* p);                  // 0x8011C214
s32  RecipesBook_GetSelectedPartId(u8* recipes);            // 0x80120390
u32  RecipesBook_GetSelectedTier(u8* p);                  // 0x801203C0
s32  RecipesBook_GetSelectedRecipeIndex(u8* p);                  // 0x80120504
}

extern "C" {

// StringHash constants (CRC-32 of the upper-cased name, see tools/hashes.py).
static const u32 kHashIngredients = 0xC66383A7u;  // "ingredients"
static const u32 kHashParts       = 0x9E14654Eu;  // "parts"
static const u32 kHashRecipes     = 0x9C2C1CAFu;  // "recipes"
static const u32 kHashCreatures   = 0xE5368B8Bu;  // "creatures"

typedef u8* (*HashMethod)(u8* self, u32 hash);

// Calls the virtual slot at byte offset `off` of obj with a hash argument; returns r3.
static u8* CallVirt(u8* obj, s32 off, u32 hash) {
    HashMethod fn = *(HashMethod*)(*(u8**)obj + off);
    return fn(obj, hash);
}

// gLabBooksSections -> table pointer -> +off sub-object (NULL if the table is missing).
static u8* LabBooksSub(s32 off) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return 0;
    return *(u8**)(top + off);
}

// sub-object (+off)->vfunc[0x28](hash), or NULL when the sub-object is missing.
static u8* SubQuery(s32 off, u32 hash) {
    u8* sub = LabBooksSub(off);
    if (sub == 0) return 0;
    return CallVirt(sub, 0x28, hash);
}

// True when the active screen is the one named by `hash` (vfunc[0x24] on the current section).
static bool ScreenIs(s32 screen, u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return false;
    if (*(s32*)top != screen) return false;
    return CallVirt(*(u8**)(top + screen * 4 + 4), 0x24, hash) != 0;
}






// 0x8011239C
// Pushes the selected recipe's tier into the lab (IngredientSelection_SetFromRecipe).
void UpdateSelectedRecipe(void) {
    u8* recipes = SubQuery(8, kHashRecipes);
    if (recipes != 0) {
        u32 tier = RecipesBook_GetSelectedTier(recipes);
        s32 part = RecipesBook_GetSelectedRecipeIndex(recipes);
        IngredientSelection_SetFromRecipe(part, tier);
    }
}





}  // extern "C"
