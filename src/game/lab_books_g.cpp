// Lab books UI: string/texture/count getters for the quest log, recipes, badges and
// creatures pages (0x8011xxxx) and LightSetColor (0x801DB6E0). Their results are pointers
// (or counts) handed to the script engine, so they return ScriptValue.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8* gLabBooksSections;   // 0x805FB248 (lab books section table pointer)
extern f32 lbl_805FFF90;    // 0x805FFF90 (light colour alpha constant)

const char* QuestLogBook_GetQuestName(u8* page);   // 0x8011EDE0 (current quest name)
const char* QuestLogBook_GetQuestDescription(u8* page);   // 0x8011EEF4 (current quest description)
const char* QuestLogBook_GetNextQuestLocationString(u8* page);   // 0x8011F32C (next quest location string)
const char* RecipesBook_GetBodyPartSlotName(u8* page);   // 0x80120098 (body part slot name)
const char* RecipesBook_GetSelectedName(u8* page);   // 0x801201B4 (selected recipe name)
u8*         RecipesBook_GetTextureList(u8* page);   // 0x80120054 (recipe texture list address)
s32         BadgesBook_GetBadgeTexture(u8* p, s32 a);   // 0x8011CF8C (badge texture)
s32         BadgesBook_GetBadgeName(u8* p, s32 a);   // 0x8011CFC0 (badge name)
s32         BadgesBook_GetBadgeDescription(u8* p, s32 a);   // 0x8011CFF4 (badge description)
const char* BadgesBook_GetCurrentTypeName(u8* p);          // 0x8011D038 (current badge type name)
char*       BadgesBook_GetBadgesEarned(u8* p);          // 0x8011D150 (formats earned/total, returns the buffer)
const char* CreaturesBook_GetMonsterName(u8* p);          // 0x80117970 (monster name)
void        SgLight_Refresh(u8* obj);        // 0x80172E84 (light colour update)
}

extern "C" {

static const u32 kHashQuestLog = 0x0FD3AF4Du;  // "QuestLog"
static const u32 kHashRecipes  = 0x9C2C1CAFu;  // "recipes"
static const u32 kHashBadges   = 0x880E941Cu;  // "badges"
static const u32 kHashCreatures = 0xE5368B8Bu; // "creatures"

typedef u8* (*HashMethod)(u8* self, u32 hash);

// Section table (gLabBooksSections) -> sub-object at `off` -> vfunc[0x28](hash): the page object,
// or NULL if any step is missing.
static u8* PageObj(s32 off, u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return 0;
    u8* sec = *(u8**)(top + off);
    if (sec == 0) return 0;
    HashMethod fn = *(HashMethod*)(*(u8**)sec + 0x28);
    return fn(sec, hash);
}

// 0x80114568
ScriptValue QuestLog_GetQuestName(void) {
    u8* p = PageObj(8, kHashQuestLog);
    return p ? (ScriptValue)QuestLogBook_GetQuestName(p) : 0;
}

// 0x801145E4
ScriptValue QuestLog_GetQuestDescription(void) {
    u8* p = PageObj(8, kHashQuestLog);
    return p ? (ScriptValue)QuestLogBook_GetQuestDescription(p) : 0;
}

// 0x80114A90
ScriptValue QuestLog_GetNextQuestLocationString(void) {
    u8* p = PageObj(8, kHashQuestLog);
    return p ? (ScriptValue)QuestLogBook_GetNextQuestLocationString(p) : 0;
}

// 0x80114B88
ScriptValue Recipes_GetBodyPartSlotName(void) {
    u8* p = PageObj(8, kHashRecipes);
    return p ? (ScriptValue)RecipesBook_GetBodyPartSlotName(p) : 0;
}

// 0x80114C04
ScriptValue Recipes_GetSelectedName(void) {
    u8* p = PageObj(8, kHashRecipes);
    return p ? (ScriptValue)RecipesBook_GetSelectedName(p) : 0;
}

// 0x80114F04
ScriptValue Recipes_GetTextureList(void) {
    u8* p = PageObj(8, kHashRecipes);
    return p ? (ScriptValue)(intptr_t)RecipesBook_GetTextureList(p) : 0;
}

// 0x80115B68
ScriptValue Badges_GetBadgeTexture(s32 a0) {
    u8* p = PageObj(8, kHashBadges);
    return p ? (ScriptValue)BadgesBook_GetBadgeTexture(p, a0) : 0;
}

// 0x80115BE8
ScriptValue Badges_GetBadgeName(s32 a0) {
    u8* p = PageObj(8, kHashBadges);
    return p ? (ScriptValue)BadgesBook_GetBadgeName(p, a0) : 0;
}

// 0x80115C68
ScriptValue Badges_GetBadgeDescription(s32 a0) {
    u8* p = PageObj(8, kHashBadges);
    return p ? (ScriptValue)BadgesBook_GetBadgeDescription(p, a0) : 0;
}

// 0x80115DD8
ScriptValue Badges_GetCurrentTypeName(void) {
    u8* p = PageObj(8, kHashBadges);
    return p ? (ScriptValue)BadgesBook_GetCurrentTypeName(p) : 0;
}

// 0x80115E48
// Returns the page's formatted "earned/total" text buffer.
ScriptValue Badges_GetBadgesEarned(void) {
    u8* p = PageObj(8, kHashBadges);
    return p ? (ScriptValue)BadgesBook_GetBadgesEarned(p) : 0;
}

// 0x80113710
ScriptValue Creatures_GetMonsterName(void) {
    u8* p = PageObj(4, kHashCreatures);
    return p ? (ScriptValue)CreaturesBook_GetMonsterName(p) : 0;
}

// 0x801DB6E0
// Sets the RGB of a light (alpha constant) and refreshes it.
void LightSetColor(u8* light, f32 r, f32 g, f32 b) {
    if (light == 0) return;
    *(f32*)(light + 0x44) = r;
    *(f32*)(light + 0x48) = g;
    *(f32*)(light + 0x4C) = b;
    *(f32*)(light + 0x50) = lbl_805FFF90;
    SgLight_Refresh(light);
}

}  // extern "C"
