// Small functions from the miss36 draft batch: ray hit init, reactor leak queries, sound queueing,
// QuestLog / Recipes section lookups and a few tail-call wrappers.
#include "types.h"
#include "game/node_ref.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef u8* (*QueryFn)(u8* obj, u32 hash);

// Section hashes passed to the lab-book section objects (vfunc 0x28).
static const u32 kHashQuestLog = 0x0FD3AF4D;  // "QuestLog"
static const u32 kHashRecipes = 0x9C2C1CAF;   // "Recipes"

extern "C" {

void    Entity_PlayLoopingSound(void* a0, u32 a1, s32 a2, s32 a3);                        // 0x801B6878

void* QuestLogBook_GetSubQuestDescription(u8* obj, s32 idx);                               // 0x8011F1E0
void* LabBooks_GetRecipeNameByIndex(u8* obj, s32 idx);                               // 0x8012029C

extern u8* gLabBooksSections;   // 0x805FB248 (lab books section table pointer)

}

// Section lookup shared by the QuestLog_* and Recipes_* callbacks:
// gLabBooksSections -> table pointer -> +8 sub-object -> vfunc 0x28(hash). NULL when a step is missing.
static u8* SectionQuery(u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    u8* obj = top ? *(u8**)(top + 0x8) : NULL;
    if (obj == NULL) {
        return NULL;
    }
    return (*(QueryFn*)(*(u8**)obj + 0x28))(obj, hash);
}

extern "C" {

// 0x801DDDCC
// Starts a looping sound on a valid handle; a NULL handle does nothing.
void PlayLoopingSoundFX(void* a0, u32 a1, s32 a2) {
    if (a0 == NULL) {
        return;
    }
    Entity_PlayLoopingSound(a0, a1, a2, 0);  // r6 is not read by the callee
}

// 0x80114A04
ScriptValue QuestLog_GetSubQuestDescription(s32 a0) {
    u8* sub = SectionQuery(kHashQuestLog);
    if (sub == NULL) {
        return 0;
    }
    return (ScriptValue)QuestLogBook_GetSubQuestDescription(sub, a0);
}

// 0x80114C80
ScriptValue Recipes_GetNameByIndex(s32 a0) {
    u8* sub = SectionQuery(kHashRecipes);
    if (sub == NULL) {
        return 0;
    }
    return (ScriptValue)LabBooks_GetRecipeNameByIndex(sub, a0);
}

}  // extern "C"
