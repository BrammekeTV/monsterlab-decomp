// Round 34 of leaves: small named script functions: the empty and constant-return script callbacks that take
// arguments (DS_*, state and camera scripts), plus simple global cell getters and setters of the save manager,
// multiplayer screens and tutorial state. script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern s32 gSaveContinueSlot, gSaveCurrentSlot, lbl_805FB02C, gInputGate, gScriptResultRegister, lbl_805FB420, lbl_805FB42C;
extern u32 gCurrentScreenHash, gPendingResponseId;
extern s32 lbl_805FB23C, lbl_805FB3E0, lbl_805FB40C, lbl_805FB44C, gNameEntryState, gPartModelTexture, gPartDefectTexture;
extern s32 gDefectText, gFriendListScrollActive, gConnectionFlags, lbl_805FB434, gAudioOverride;
extern u8 gInOverwriteScreen, lbl_805FB24D, lbl_805FB41C, lbl_805FB41D, lbl_805FB238, gFaderInitialized;
extern f32 gSelectedMonsterHealth, lbl_805FB3F4, lbl_805FB3F8, gSelectedMonsterDefense;
extern u8* gBattle;
extern u8 gWorldState[];
extern u8* lbl_805FB2D0;

// 0x800EC458
void CheckPoint(void* a3, void* a4) {
}

// 0x800ED350
void PlayerClearOverrideTarget(void) {
}

// 0x800EF87C
void MegaChunkReceivedCallback(u32 a3) {
}

// 0x800EFCD0
void MoveCursorToContinueButtonPS2(void) {
}

// 0x800F6060
void prop_selected(void) {
}

// 0x800FA9C4
u32 EnableMainMenuDebugOptions(void) {
    return 0;
}

// 0x800FB6EC
void ActivateListEntry(u32 a3, u32 a4) {
}

// 0x800FB6F0
u32 CheckIsCurrentCollisionEntity(void* a3) {
    return 0;
}

// 0x800FB6F8
u32 CheckIsCurrentCollisionEntityByName(u32 a3) {
    return 0;
}

// 0x800FB700
void CreateDoubleTransitionToScreen(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
}

// 0x800FB704
void CreateDoubleTransitionToFrontEndScreen(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
}

// 0x800FB708
void CreateDoubleTransitionToScreenAndSetDisplayEnvironment(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8) {
}

// 0x800FB70C
void CreateTransitionToScreen(u32 a3, u32 a4, u32 a5, u32 a6) {
}

// 0x800FB710
void DeactivateListEntry(u32 a3, u32 a4) {
}

// 0x800FB714
void DefineStateOnEnemy(u32 a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB718
void DefineStateOnEnemyByThis(void* a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB71C
void DefineStateOnPlayer(u32 a3, u32 a4, s32 a5, u32 a6, u32 a7, u32 a8) {
}

// 0x800FB720
void DefineStateOnProp(u32 a3, u32 a4, u32 a5, s32 a6, u32 a7, u32 a8, u32 a9) {
}

// 0x800FB724
void DespawnEntity(void* a3, u32 a4) {
}

// 0x800FB728
void DespawnEntityByName(u32 a3, u32 a4) {
}

// 0x800FB72C
void DisablePlayerControls(u32 a3) {
}

// 0x800FB730
void DS_AdjustExplorationTimer(BOOL a3, f32 f1) {
}

// 0x800FB734
u32 DS_AreAllSaveSlotsCorrupt(void) {
    return 0;
}

// 0x800FB73C
u32 DS_AnySaveSlotsPlayable(void) {
    return 0;
}

// 0x800FB744
void DS_AssociateFlagWithComponent(BOOL a3, u32 a4) {
}

// 0x800FB748
void DS_DeleteOperatingTableMonster(void) {
}

// 0x800FB74C
u32 DS_DeleteCorruptSaveSlots(void) {
    return 0;
}

// 0x800FB754
void DS_DisplayNISText(BOOL a3, u32 a4) {
}

// 0x800FB758
u32 DS_DoesFSMPopMatchFSMPush(void) {
    return 0;
}

// 0x800FB760
u32 DS_DoesSaveDataDiffer(u32 a3) {
    return 0;
}

// 0x800FB768
void DS_EnableFieldRepair(u32 a3) {
}

// 0x800FB76C
void DS_ExplorationPrepareForTransition(u32 a3, u32 a4) {
}

// 0x800FB770
void DS_GameFlowPopTo(BOOL a3) {
}

// 0x800FB774
s32 DS_GetLastPDAScreen(void) {
    return 1;
}

// 0x800FB77C
u32 DS_IsGlobalSaveSlotCorrupt(void) {
    return 0;
}

// 0x800FB784
void DS_SetLastPDAScreen(s32 a3) {
}

// 0x800FB788
void DS_HandleEnemyFledCombat(void) {
}

// 0x800FB78C
void DS_HandlePlayerFledCombat(void) {
}

// 0x800FB790
void DS_HandlePlayerLostCombat(void) {
}

// 0x800FB794
void DS_HandlePlayerWonCombat(void) {
}

// 0x800FB798
u32 DS_HasExperimentSecondary(void) {
    return 1;
}

// 0x800FB7A0
u32 DS_HasExperimentKey(void) {
    return 1;
}

// 0x800FB7A8
u32 DS_IsEepromNotLoaded(void) {
    return 1;
}

// 0x800FB7B0
s32 DS_IsKeyIngredientSelected(void) {
    return 1;
}

// 0x800FB7B8
u32 DS_IsNewestSaveSlotCorrupt(void) {
    return 1;
}

// 0x800FB7C0
u32 DS_IsOperatingTableMonsterValid(void) {
    return 1;
}

// 0x800FB7C8
u32 DS_IsOperatingTableMonsterLoaded(void) {
    return 1;
}

// 0x800FB7D0
u32 DS_IsOperatingTableMonsterTooMad(void) {
    return 1;
}

// 0x800FB7D8
u32 DS_IsPlayerMadEnoughForCurrentRecipe(void) {
    return 1;
}

// 0x800FB7E0
s32 DS_IsSecondaryIngredientSelected(void) {
    return 1;
}

// 0x800FB7E8
u32 DS_IsSaveSlotPlayable(s32 a3) {
    return 1;
}

// 0x800FB7F0
u32 DS_IsSaveSlotCorrupt(s32 a3) {
    return 1;
}

// 0x800FB7F8
void DS_KillEnemy(u32 a3) {
}

// 0x800FB7FC
void DS_LoadDatabaseTable(u32 a3) {
}

// 0x800FB800
void DS_LoadSavedGame(BOOL a3) {
}

// 0x800FB804
void DS_LoadSavedGamesFromEeprom(void) {
}

// 0x800FB808
u32 DS_MonsterConstructorMonsterHasChanged(void) {
    return 1;
}

// 0x800FB810
void DS_PlayNISMovie(BOOL a3, u32 a4) {
}

// 0x800FB814
void DS_PlayNISFromXML(u32 a3, u32 a4, BOOL a5) {
}

// 0x800FB818
void DS_PopDisplayScreenComponent(u32 a3, u32 a4) {
}

// 0x800FB81C
void DS_PositionPlayerAtSafeNode(void) {
}

// 0x800FB820
void DS_PushConversationFSM(void) {
}

// 0x800FB824
void DS_PushDisplayScreenComponent(u32 a3, u32 a4) {
}

// 0x800FB828
void DS_RemoveExperimentIngredients(void) {
}

// 0x800FB82C
void DS_SaveOptionsSettings(void) {
}

// 0x800FB830
void DS_SendEntityNameAsSignal(void* a3) {
}

// 0x800FB834
void DS_SendObjectNameAsSignalByThis(void* a3) {
}

// 0x800FB838
void DS_SendSignalToEnemy(u32 a3, u32 a4) {
}

// 0x800FB83C
void DS_SetAppropriateExplorationLocation(void) {
}

// 0x800FB840
void DS_SetCanPause(u32 a3) {
}

// 0x800FB844
void DS_SetHazardCollision(u32 a3, u32 a4) {
}

// 0x800FB848
void DS_SetHazardCollisionByThis(void* a3, u32 a4) {
}

// 0x800FB84C
void DS_SetHazardIdleTime(u32 a3, f32 f1) {
}

// 0x800FB850
void DS_SetHazardRepeatCount(u32 a3, s32 a4) {
}

// 0x800FB854
void DS_SetKeyIngredient(u32 a3) {
}

// 0x800FB858
void DS_SetNextExperiment(u32 a3, BOOL a4) {
}

// 0x800FB85C
void DS_SetChallengeNodeInactiveTime(s32 a3) {
}

// 0x800FB860
void DS_SetPausedQuestFSM(u32 a3) {
}

// 0x800FB864
void DS_SetupOperatingTable(s32 a3) {
}

// 0x800FB868
void DS_SetScreenShake(f32 f1, f32 f2, f32 f3, u32 a3) {
}

// 0x800FB86C
void DS_SetSpriteIdleAnim(u32 a3, u32 a4) {
}

// 0x800FB870
void DS_SetStateSpriteIdleAnim(u32 a3, u32 a4, u32 a5) {
}

// 0x800FB874
void DS_SetButtonPulsing(u32 a3, u32 a4) {
}

// 0x800FB878
void DS_StartCurrentExperiment(void) {
}

// 0x800FB87C
void DS_StartStoredNISFSM(void) {
}

// 0x800FB880
void DS_StartWiiMoteMiniGame(BOOL a3, u32 a4, s32 a5, f32 f1) {
}

// 0x800FB884
void DS_StartWiiMoteMiniGameWithEntity(BOOL a3, void* a4, s32 a5, f32 f1) {
}

// 0x800FB888
void DS_EndWiiMoteMiniGame(u32 a3) {
}

// 0x800FB88C
void DS_ReversePlayerDirection(void) {
}

// 0x800FB890
void DS_SetWiimoteSequenceInput(u32 a3) {
}

// 0x800FB894
void DS_StoreAndTransitionToNISFSM(u32 a3) {
}

// 0x800FB898
void DS_StoreLastButtonPressed(u32 a3) {
}

// 0x800FB89C
void DS_StoreLastNISConvFSMPop(u32 a3) {
}

// 0x800FB8A0
void DS_TeleportPlayerToNode(u32 a3) {
}

// 0x800FB8A4
void DS_UnlockAllCastle(void) {
}

// 0x800FB8A8
BOOL GetLastCombatResult(void) {
    return 0;
}

// 0x800FB8B0
void HideMessageBox(void) {
}

// 0x800FB8B4
u32 IsLastCombatResult(BOOL a3) {
    return 1;
}

// 0x800FB8BC
u32 IsPlayerOffJunction(void) {
    return 0;
}

// 0x800FB8C4
void InitPlayerData(void) {
}

// 0x800FB8C8
void PanCameraToEntity(u32 a3, f32 f1) {
}

// 0x800FB8CC
void PanCameraToPlayer(f32 f1) {
}

// 0x800FB8D0
void PauseGame(u32 a3) {
}

// 0x800FB8D4
void PlayAnimation(u32 a3, u32 a4) {
}

// 0x800FB8D8
void PlayStateOnEnemy(u32 a3, u32 a4) {
}

// 0x800FB8DC
void PlayStateOnEnemyByThis(void* a3, u32 a4) {
}

// 0x800FB8E0
void PlayStateOnPlayer(u32 a3) {
}

// 0x800FB8E4
void PlayStateOnProp(u32 a3, u32 a4) {
}

// 0x800FB8E8
void PlayStateOnPropByThis(void* a3, u32 a4) {
}

// 0x800FB8EC
void PrintHash(u32 a3) {
}

// 0x800FB8F0
void SetEntityAI(void* a3, BOOL a4, u32 a5) {
}

// 0x800FB8F4
void SetEntityCollisionOnOff(void* a3, u32 a4) {
}

// 0x800FB8F8
void SetEntityCollisionOnOffByName(u32 a3, u32 a4) {
}

// 0x800FB8FC
void SetEntityVisible(u32 a3, u32 a4) {
}

// 0x800FB900
void SetJunctionSpriteVisible(u32 a3, u32 a4, u32 a5) {
}

// 0x800FB904
void SetNodeHighlightVisible(u32 a3, u32 a4) {
}

// 0x800FB908
void SetPlayerBaseSpeed(f32 f1) {
}

// 0x800FB90C
void SetPlayerCollisionEnabled(u32 a3) {
}

// 0x800FB910
void SetPlayerMovementAI(BOOL a3, u32 a4) {
}

// 0x800FB914
void SetPlayerPathRunMode(u32 a3) {
}

// 0x800FB918
void SetTappingObjectSFX(u32 a3, u32 a4) {
}

// 0x800FB91C
void SetTappingObjectSFXByThis(void* a3, u32 a4) {
}

// 0x800FB920
void SetTappingObjectSpriteEffect(u32 a3, u32 a4) {
}

// 0x800FB924
void SetTappingObjectSpriteEffectByThis(void* a3, u32 a4) {
}

// 0x800FB928
void ShowMessageBox(u32 a3, u32 a4, u32 a5, u32 a6) {
}

// 0x800FB92C
void SpawnDatabaseMonsterAtNodeGroup(u32 a3, u32 a4, s32 a5, s32 a6, s32 a7) {
}

// 0x800FB930
void SpawnProjectileAtLocationAndFireAtTarget(u32 a3, s32 a4, s32 a5, u32 a6, s32 a7, s32 a8) {
}

// 0x800FB934
void StartEngine(u32 a3, u32 a4, u32 a5) {
}

// 0x80107234
u32 IsLevelRoamable(void) {
    return 1;
}

// 0x8010723C
u32 IsCurrentLevel(u32 a3) {
    return 1;
}

// 0x8010A1C4
void StartLobbyCallback(void) {
}

// 0x8010C750
u32 CloneRenderObjectCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x8010C810
u32 CreatePooledEntityCallback(u32 a3, u32 a4) {
    return 0;
}

// 0x8010CC98
u32 CloneFSMCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x8010CCA0
u32 DemolishFSMCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x8010CCA8
u32 DeallocFSMPoolCallback(u32 a3, u32 a4) {
    return 1;
}

// 0x80139B0C
void FriendCodeInputDeInit(void) {
}

// 0x801420BC
void DummyFunctionVV1(void) {
}

// 0x801420C0
void DummyFunctionVV2(void) {
}

// 0x801420C4
void DummyFunctionVU1(BOOL a3) {
}

// 0x801420C8
void DummyFunctionVU2(BOOL a3) {
}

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

// 0x801038E0
void SetCurrentTutorialConversation(s32 a3) {
    lbl_805FB02C = a3;
}

// 0x801036D0
u32 IsCurrentTutorialConversation(s32 a3) {
    return a3 == lbl_805FB02C;
}

// 0x80103908
void SetInBasicTutorialFlag(void) {
    *(s32*)(gBattle + 0xAD0) = 4;
}

// 0x801036A8
u32 IsCombatTutorialActive(void) {
    if (gBattle == 0) return 0;
    return *(s32*)(gBattle + 0xAD0) == 4;
}

// 0x801116FC
void LockInput(s32 a3) {
    gInputGate = a3;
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
    gCurrentScreenHash = a3;
}

// 0x80140CC4
void SetResponse(u32 a3) {
    gPendingResponseId = a3;
}

// 0x80140CCC
BOOL GotResponse(void) {
    return gPendingResponseId != 0;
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
    return gNameEntryState;
}

// 0x80103610
u32 EnterName_EnteringPlayerName(void) {
    return gNameEntryState != 0;
}

// 0x80120D00
void EnterName_NameInputDone(u32 a3) {
    if (gNameEntryState == 0) return;
    *(u8*)((u8*)(uintptr_t)gNameEntryState + 0x14) = (u8)a3;
}

// 0x80116848
BOOL PartInfo_GetTexture(void) {
    return gPartModelTexture;
}

// 0x80116850
BOOL PartInfo_GetEnhanceDefectTexture(void) {
    return gPartDefectTexture;
}

// 0x80116858
BOOL PartInfo_GetEnhanceDefectDesc(void) {
    return gDefectText;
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

// 0x801409F0
void ScreenIsOpen(void) {
    lbl_805FB41C = 1;
}

// 0x80140A04
void SetHomeButtonGone(void) {
    lbl_805FB41D = 1;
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

// 0x801038F4
void SetGroupSize(u32 a3, s32 a4) {
    if (a3 == 0) return;
    *(s32*)((u8*)(uintptr_t)a3 + 0x208) = a4;
}

// 0x8010394C
void SetRenderObjectAttachPoint(u32 a3, u32 a4) {
    *(u32*)((u8*)(uintptr_t)a3 + 0xC28) = *(u32*)(uintptr_t)a4;
}

// 0x801242E4
s32 SaveManager_GetPlayerRankFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xC1C);
}

// 0x801242F8
s32 SaveManager_GetPlayerTimeHourFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xBEC);
}

// 0x8012430C
s32 SaveManager_GetPlayerTimeMinFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xBEC);
}

// 0x80124320
u32 SaveManager_CheckIfSlotEmptyFromTmp(s32 a3) {
    return *(s8*)(lbl_805FB2D0 + a3 * 0x988 + 0xE00) == 0;
}
