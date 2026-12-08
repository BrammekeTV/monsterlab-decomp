// Script callbacks and part-action target queries (0x800743A8 - 0x800F9A48 range).
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

}

extern "C" {

extern u8* gCurrentExperiment;                                                                      // 0x805FB134
}

extern "C" {

// 0x800743A8
// Calls the virtual slot 0x60 of the object in gCurrentExperiment (its secondary vtable at +4). The
// object is only used when its first word is 1; otherwise it is passed as NULL.
void OnExperimentFadeIn(void) {
    u8* obj = gCurrentExperiment;
    if (obj != NULL && *(s32*)obj != 1) obj = NULL;
    (*(void (**)(u8*))(*(u8**)(obj + 4) + 0x60))(obj);
}

// PartQuery_GetDefectName (0x800F99B4) and PartQuery_GetEnhancementName (0x800F9A48) are not
// written here: they read sQueryPart, which is static in part_query.cpp.

}  // extern "C"
