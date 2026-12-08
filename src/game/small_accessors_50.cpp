// Round 34 of leaves: small named script functions: the empty and constant-return script callbacks that take
// arguments (DS_*, state and camera scripts), plus simple global cell getters and setters of the save manager,
// multiplayer screens and tutorial state. script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern s32 gSaveContinueSlot;
extern s32 gSaveCurrentSlot;
extern s32 lbl_805FB02C;
extern s32 gInputGate;
extern s32 gScriptResultRegister;
extern s32 lbl_805FB420;
extern s32 lbl_805FB42C;
extern s32 gCurrentScreenHash;
extern s32 gPendingResponseId;
extern s32 lbl_805FB23C;
extern s32 lbl_805FB3E0;
extern s32 lbl_805FB40C;
extern s32 lbl_805FB44C;
extern u8* gNameEntryState;
extern u8* gPartModelTexture;
extern u8* gPartDefectTexture;
extern char* gDefectText;
extern s32 gFriendListScrollActive;
extern s32 gConnectionFlags;
extern s32 lbl_805FB434;
extern s32 gAudioOverride;
extern u8 gInOverwriteScreen;
extern u8 lbl_805FB24D;
extern u8 lbl_805FB41C;
extern u8 lbl_805FB41D;
extern u8 lbl_805FB238;
extern u8 gFaderInitialized;
extern f32 gSelectedMonsterHealth;
extern f32 lbl_805FB3F4;
extern f32 lbl_805FB3F8;
extern f32 gSelectedMonsterDefense;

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

// 0x801038C8
void SaveManager_SetContinueSlot(s32 a3) {
    gSaveContinueSlot = a3;
}

// 0x801038D0
void SaveManager_SetCurrentSlot(s32 a3) {
    gSaveCurrentSlot = a3;
}

// 0x801038D8
void SaveManager_SetInOverwriteScreen(u32 a3) {
    gInOverwriteScreen = (u8)a3;
}

// 0x801038A0
u32 SaveManager_CanContinue(void) {
    return ((u32)gSaveContinueSlot >> 31) ^ 1;
}

// 0x801E1B94
s32 GetResultRegister(void) {
    return gScriptResultRegister;
}

// 0x801E1B9C
void SetResultRegister(s32 a3) {
    gScriptResultRegister = a3;
}

// 0x80140828
void SetErrorType(BOOL a3) {
    lbl_805FB420 = a3;
}

// 0x80140830
BOOL GetErrorType(void) {
    return lbl_805FB420;
}

// 0x80140B48
void SetInterlabLink(BOOL a3) {
    lbl_805FB42C = a3;
}

// 0x80140B50
void SetMPSection(u32 a3) {
    (*(u32*)&gCurrentScreenHash) = a3;
}

// 0x80140CC4
void SetResponse(u32 a3) {
    (*(u32*)&gPendingResponseId) = a3;
}

// 0x80140CCC
BOOL GotResponse(void) {
    return (*(u32*)&gPendingResponseId) != 0;
}

// 0x8013BE74
BOOL GetMultiplayerLevel(void) {
    return lbl_805FB23C;
}

// 0x8013E2D4
s32 WeArePostMatchupScreen(void) {
    return lbl_805FB3E0;
}

// 0x8013EF6C
BOOL MPNameInput(void) {
    return lbl_805FB40C;
}

// 0x80142490
u32 IsShowingError(void) {
    return lbl_805FB44C;
}

// 0x80120CBC
BOOL EnterName_GetName(void) {
    return (*(s32*)&gNameEntryState);
}

// 0x80103610
u32 EnterName_EnteringPlayerName(void) {
    return (*(s32*)&gNameEntryState) != 0;
}

// 0x80120D00
void EnterName_NameInputDone(u32 a3) {
    if ((*(s32*)&gNameEntryState) == 0) return;
    *(u8*)((u8*)(uintptr_t)(*(s32*)&gNameEntryState) + 0x14) = (u8)a3;
}

// 0x80116848
BOOL PartInfo_GetTexture(void) {
    return (*(s32*)&gPartModelTexture);
}

// 0x80116850
BOOL PartInfo_GetEnhanceDefectTexture(void) {
    return (*(s32*)&gPartDefectTexture);
}

// 0x80116858
BOOL PartInfo_GetEnhanceDefectDesc(void) {
    return (*(s32*)&gDefectText);
}

// 0x80116860
s32 PartInfo_PlayerNeedsMoreRanks(void) {
    return lbl_805FB24D == 0;
}

// 0x8013E744
void SetMyMonsterHitpoints(f32 f1) {
    gSelectedMonsterHealth = f1;
}

// 0x8013E74C
void SetMyMonsterEnergy(f32 f1) {
    lbl_805FB3F4 = f1;
}

// 0x8013E754
void SetMyMonsterAttack(f32 f1) {
    lbl_805FB3F8 = f1;
}

// 0x8013E75C
void SetMyMonsterDefense(f32 f1) {
    gSelectedMonsterDefense = f1;
}

// 0x8013B984
void FriendListDisableAutoScroll(void) {
    gFriendListScrollActive = 0;
}

// 0x8013EC58
void EnterScientistNameDeInit(void) {
    lbl_805FB40C = 0;
}

// 0x8013FC10
void InitRematchFlow(void) {
    gConnectionFlags = 0;
}

// 0x8010A380
void SavedGameMCSentCallback(u32 a3) {
    lbl_805FB238 = 0;
}

// 0x801403A0
void DisableHomeButton(void) {
    lbl_805FB434 = gAudioOverride;
    gAudioOverride = 1;
}

// 0x801403B4
void ReturnHomeButton(void) {
    gAudioOverride = lbl_805FB434;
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
