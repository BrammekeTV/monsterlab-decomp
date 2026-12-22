// Round 34 of leaves: small named script functions: the empty and constant-return script callbacks that take
// arguments (DS_*, state and camera scripts), plus simple global cell getters and setters of the save manager,
// multiplayer screens and tutorial state. script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern s32 gCurrentTutorialConversation;
extern s32 gInputGate;
extern s32 gScriptResultRegister;

extern char* gDefectText;

extern u8 lbl_805FB41C;
extern u8 lbl_805FB41D;

extern u8 gFaderInitialized;

extern u8 gWorldState[];

// 0x8018A944
void DefaultAnimLoopCallback(u32 a3) {
}

// 0x801D664C
void UpdateFader(void) {
}

// 0x801DB490
void Noop(void) {
}

// 0x802215B8
void AddPlayerMonster(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
}

// 0x80221B5C
u32 IsRegionComplete(u32 a3) {
    return 1;
}

// 0x80221BD4
void SetRegionComplete(u32 a3) {
}

// 0x80221E28
u32 Is_WiiBuild(void) {
    return 1;
}

// 0x80221E30
u32 Is_DSBuild(void) {
    return 0;
}

// 0x80222000
void SetQuestGiverIcon(u32 a3) {
}

// 0x801E1B94
s32 GetResultRegister(void) {
    return gScriptResultRegister;
}

// 0x801E1B9C
void SetResultRegister(s32 a3) {
    gScriptResultRegister = a3;
}

// 0x80116858
BOOL PartInfo_GetEnhanceDefectDesc(void) {
    return (*(s32*)&gDefectText);
}

// 0x801D667C
void ReleaseFader(void) {
    if (gFaderInitialized == 0) return;
    gFaderInitialized = 0;
}

// 0x801F2B1C
void SetSpawningMode(u32 a3) {
    *(u32*)(gWorldState + 0x100) = a3;
}

// 0x801F2B2C
void ResetSpawningMode(void) {
    *(u32*)(gWorldState + 0x100) = *(u32*)(gWorldState + 0x104);
}
