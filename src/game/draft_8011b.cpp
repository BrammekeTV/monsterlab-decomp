// Lab books: current science, recipe selection and recipe ingredient checks (0x8011xxxx).
#include "types.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8* gLabBooksSections;                // 0x805FB248 (lab books section table pointer)

s32  fn_8011BB20(u8* p);                  // 0x8011BB20 (reads +0x2CAC)
s32  LabBooks_GetCurrentScience(u8* p);                  // 0x8012096C (reads +0x1A650)

}

extern "C" {

static const u32 kHashParts       = 0x9E14654Eu;  // "parts"
static const u32 kHashRecipes     = 0x9C2C1CAFu;  // "recipes"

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

// Shared body of CurrentScience_*: true when the active screen (parts or recipes) is showing
// the given science (0 mechanical, 1 biological, 2 alchemy).
static s32 CurrentScienceIs(s32 science) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return 0;
    if (*(s32*)top == 0 && CallVirt(*(u8**)(top + 4), 0x24, kHashParts) != 0) {
        u8* parts = SubQuery(4, kHashParts);
        if (parts != 0 && fn_8011BB20(parts) == science) return 1;
        return 0;
    }
    top = *(u8**)((u8*)&gLabBooksSections);
    if (top != 0 && *(s32*)top == 1 && CallVirt(*(u8**)(top + 4 + 1 * 4), 0x24, kHashRecipes) != 0) {
        u8* recipes = SubQuery(8, kHashRecipes);
        if (recipes != 0 && LabBooks_GetCurrentScience(recipes) == science) return 1;
    }
    return 0;
}

// 0x801102D8
// True when the current science is alchemy.
s32 CurrentScience_Alchemy(void) {
    return CurrentScienceIs(2);
}

// 0x80110470
// True when the current science is biological.
s32 CurrentScience_Biological(void) {
    return CurrentScienceIs(1);
}

// 0x80110608
// True when the current science is mechanical.
s32 CurrentScience_Mechanical(void) {
    return CurrentScienceIs(0);
}

}  // extern "C"
