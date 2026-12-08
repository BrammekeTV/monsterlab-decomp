// Round 33 of leaves: small named script functions: empty callbacks, constant returns, entity flag tests and
// stores (character / prop / hazard / turret bits at +0x1C of the type record), thin wrappers over game helpers.
// script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" s32 ExperimentMgr_GetDifficulty(void);

extern "C" void ExperimentMgr_SetNextDifficulty(s32);

extern "C" void TriggerEndCamera(u8*, int);

extern s32 lbl_805FB02C;

// 0x80074CA0
s32 GetExperimentDifficulty(void) {  // lint:ok ExperimentMgr_GetDifficulty is fn_80070448 in the asm
    return ExperimentMgr_GetDifficulty();
}

// 0x80074CA4
void SetNextExperimentDifficulty(s32 a3) {  // lint:ok ExperimentMgr_SetNextDifficulty is fn_80070450 in the asm
    ExperimentMgr_SetNextDifficulty(a3);
}

// 0x8006F5F4
void DisableTrigger(u32 a3) {
    TriggerEndCamera((u8*)(uintptr_t)a3, 0);
}

// 0x80050F80
void StartCombatConversationID(u32 a3, s32 a4) {
    lbl_805FB02C = a4;
    StartConversationID(a3);
}
