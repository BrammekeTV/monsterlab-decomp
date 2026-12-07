#include "types.h"
#include "game/script_callbacks.h"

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
