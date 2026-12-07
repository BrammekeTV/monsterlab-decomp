// Round 35 of leaves: small named script functions that wrap a game helper: Lightning Tower and Troublescope
// stat getters, event sends, save-cell and FSM cell wrappers, journal and merchant wrappers, ingredient
// selection, multiplayer flag checks and global sound calls. script_callbacks.h gives them the C linkage the
// script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" s32 LT_SelectPartIndex(s32);
extern "C" s32 CharacterPlayLimbAnim(void*, char*, s32, s32);
extern "C" f32 MonsterRateHealth(u8*);
extern "C" f32 MonsterRateEnergy(u8*);
extern "C" f32 MonsterRateAttack(u8*);
extern "C" f32 MonsterRateDefence(u8*);
extern "C" f32 MonsterRateMadness(u8*);
extern "C" f32 PlayerRankFraction(void);
extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);
extern "C" void EventSendTo(void*, u32, void*, u32, int, int);
extern "C" void* EventPost(s32, void*);
extern "C" void Token_UpdateMove(u8*, f32);
extern "C" void SpiritDrumsMidi_RegisterLoop(u8*, s32, s32);
extern "C" u32 WeldingGun_ShookThisFrame(u8*);
extern "C" void BrainChunk_UpdateFlight(u8*, s32, f32);
extern "C" void BrazierWand_UpdateOrientation(u8*, f32);
extern "C" s32 BrazierWand_AddSymbol(u8*, u8*);
extern "C" void SawBlade_Place(u8*, u8*);
extern "C" s32 VideoIsPal50(u8*);
extern "C" void SoundVoice_ReleaseSound(s32);
extern "C" u32 fn_8010720C(u32);
extern "C" s32 PathSetExitBlocked(u8*, s32, s32);
extern "C" void Fader_Start(u8, f32);
extern "C" void SaveQueueNotice(u8*, s32, s32);
extern "C" void HudShowConversation(void*, s32);
extern "C" void CharacterRemoveParticleEffect(u8*, s32);
extern "C" void SaveAddJournalEntry(u8*, s32, s32, s32, s32, s32);
extern "C" void SaveUpdateJournalEntryCount(u8*, s32, s32, s32);
extern "C" void SaveSetJournalEntryIcon(u8*, s32, s32);
extern "C" void SaveCompleteJournalEntryStep(u8*, s32);
extern "C" s32 SaveInitMerchantIngredients(u8*, s32);
extern "C" void SaveDoMerchantTrade(u8*);
extern "C" void SaveDebugSetRank(u8*, s32);
extern "C" s32 LoadingScreenTick(int, f32);
extern "C" void HomeButtonIcon_SetEnabled(s32);
extern "C" void ConversationHud_ShowInfo(s32);
extern "C" void fn_801DFEA8(u8*, s32, s32);
extern "C" s32 fn_801DFF00(u8*, u32);
extern "C" u8* fn_801DFF3C(u8*, s32, s32);
extern "C" s32 fn_801DFF54(u8*, s32);
extern "C" void fn_801DFF74(u8*, u32, f32);
extern "C" f32 fn_801DFF9C(u8*, u32);
extern "C" void fn_801DFFCC(u8*, s32, s32);
extern "C" void fn_801E0004(u8*, u32, f32);
extern "C" void fn_8006EC6C(u8*, s32);
extern "C" s32 fn_8006E99C(u8*, s32, s32);
extern "C" void AiCharacterSetRival(u8*, s32, s32);
extern "C" void SetTimeoutFromPropertyImpl(u8*, s32);
extern "C" void CharacterSetTurningRate(u8*, f32);
extern "C" void BufferFree(void*);
extern "C" void IngredientSelection_SetStoredText(s32);
extern "C" s32 IngredientSelection_GetStoredText(void);
extern "C" void StatusFlags_Set(u32);
extern "C" void StatusFlags_Clear(s32);
extern "C" BOOL StatusFlags_Test(s32);
extern "C" void fn_801F5814(s32);
extern "C" s32 TriggerDoAction(void*, void*, void*);
extern "C" void FrameFx_FlagById(void*, s32);
extern "C" void fn_80162A70(u8*);
extern "C" s32 PlaySoundAt(void*, int, void*, int);
extern "C" s32 PlaySound(u32, s32, s32, s32, s32, s32);
extern "C" void SoundVoiceHandle_Release(s32);
extern "C" void SetMasterVolumeFractionClamped(f32);
extern "C" void fn_801B6EC8(void*, s32);
extern "C" void fn_801FF908(u8*, s32);
extern "C" void AudioSetPaused(void*, int);
extern "C" void UIText_SetStringCommon(u32, char*, s32);

extern u8* lbl_805FAF78;
extern u8* gTroublescopeState;
extern u8* lbl_805FB158;
extern u8* lbl_805FBBE0;
extern u8* gDanceObject;
extern u8 gWorldState[];
extern u8 gGame[];
extern u8 gVideo[];
extern u8 gAudio[];
extern void* gEventMgr;
extern u8 gStrHanging[];
extern f32 lbl_805FC890;
extern f32 lbl_805FC8B0;
extern f32 lbl_805FEB04;
extern f32 lbl_805FEB4C;
extern u8 gDefaultFsmTable[];
extern u8 lbl_803C4298[];
extern u8 gNetPlayerData[];
extern u8* lbl_805FB964;
extern f32 lbl_805FB428;
extern f32 lbl_805FEFF0;
extern u8 gFrameFx[];
extern u8 lbl_805FBBB1;
extern u8 gSfxMuted;
extern u8 lbl_805FB454;
extern s32 gLoopingGroupSoundHandle;
extern s32 gCurrentScreenHash;
extern s32 gConnectionFlags;

// Lightning Tower and Troublescope.
// 0x8001C100
void LT_ForceSelectPart(u32 a3) {  // lint:ok LT_SelectPartIndex is the target in the asm
    LT_SelectPartIndex((s32)a3);
}

// 0x8001E3A4
void LightningTowerResetAnim(void) {  // lint:ok CharacterPlayLimbAnim is fn_8004D3F8 in the asm
    if (lbl_805FAF78 == 0) return;
    u8* t = *(u8**)lbl_805FAF78;
    if (t == 0) return;
    CharacterPlayLimbAnim(t, (char*)gStrHanging, 0, 1);
}

// 0x8001E7AC
f32 GetMonsterHP(void) {  // lint:ok MonsterRateHealth is the target in the asm
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return MonsterRateHealth(lbl_805FAF78 + 0x940);
}

// 0x8001E7C8
f32 GetMonsterEnergy(void) {
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return MonsterRateEnergy(lbl_805FAF78 + 0x940);
}

// 0x8001E7E4
f32 GetMonsterAttack(void) {
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return MonsterRateAttack(lbl_805FAF78 + 0x940);
}

// 0x8001E800
f32 GetMonsterDefense(void) {
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return MonsterRateDefence(lbl_805FAF78 + 0x940);
}

// 0x8001E81C
f32 GetMonsterMadness(void) {
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return MonsterRateMadness(lbl_805FAF78 + 0x940);
}

// 0x8001E838
f32 GetMaxPlayerMadness(void) {
    if (lbl_805FAF78 == 0) return lbl_805FC890;
    return PlayerRankFraction();
}

// 0x8001F5CC
f32 Troublescope_GetCurrentAttack(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateAttack(t);
}

// 0x8001F5F0
f32 Troublescope_GetCurrentDefense(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateDefence(t);
}

// 0x8001F614
f32 Troublescope_GetCurrentEnergy(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateEnergy(t);
}

// 0x8001F638
f32 Troublescope_GetCurrentHP(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateHealth(t);
}

// 0x8001F65C
f32 Troublescope_GetCurrentMadness(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    u8* t = *(u8**)(gTroublescopeState + 4);
    if (t == 0) return lbl_805FC8B0;
    return MonsterRateMadness(t);
}

// 0x8001F680
f32 Troublescope_GetMaxMadness(void) {
    if (gTroublescopeState == 0) return lbl_805FC8B0;
    if (*(u8**)(gTroublescopeState + 4) == 0) return lbl_805FC8B0;
    return PlayerRankFraction();
}

// Event sends.
// 0x80050F24
void SendPlayerSignal(u32 a3) {
    EventSend(gEventMgr, *(void**)(gGame + 0x10000 - 0x29EC), 0, a3, 0, 0, 1, 0);
}

// 0x80050F54
void SendEntitySignal(void* a3, u32 a4) {
    EventSend(gEventMgr, a3, 0, a4, 0, 0, 0, 0);
}

// 0x800ECBB4
void SendEvent(void* a3, void* a4, u32 a5, BOOL a6, BOOL a7) {
    EventSend(gEventMgr, a4, a3, a5, (int)a6, (int)a7, 1, 0);
}

// 0x801B6D80
void BroadcastToDstGroup(void* a3, u32 a4) {
    if (a3 == 0) return;
    u32 grp = *(u32*)((u8*)a3 + 0xF8);
    if (grp == 0) return;
    EventSendTo(gEventMgr, grp, a3, a4, 0, 0);
}


// Minigame objects.
// 0x80075F8C
void TokenUpdate(ScriptCtx* a3) {  // lint:ok the callee is fn_80076BA4 in the asm
    u8* t = *(u8**)((u8*)a3 + 0x10);
    Token_UpdateMove(t, *(f32*)(t + 0x24));
}

// 0x80075F98
void RegisterMidiLoop(u32 a3, u32 a4) {  // lint:ok the callee is fn_8007739C in the asm
    SpiritDrumsMidi_RegisterLoop(*(u8**)(gDanceObject + 0x6CC), (s32)a3, (s32)a4);
}

// 0x80077CC0
s32 WeldingShakeThisFrame(ScriptCtx* a3) {  // lint:ok the callee is fn_8007C124 in the asm
    return WeldingGun_ShookThisFrame(*(u8**)((u8*)a3 + 0x10));
}

// 0x80083444
void BrainChunkUpdateThrow(u32 a3) {  // lint:ok the callee is fn_80082474 in the asm
    BrainChunk_UpdateFlight((u8*)(uintptr_t)a3, 0, *(f32*)(gWorldState + 0xC));
}

// 0x8008C8F0
void BrazierWandUpdateMoving(void* a3) {  // lint:ok the callee is fn_8008BA80 in the asm
    BrazierWand_UpdateOrientation((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008EB38
s32 BrazierSymbolAddSymbolToWand(void* a3) {
    u8* w = *(u8**)((u8*)a3 + 0x284);
    if (w == 0) return 0;
    return BrazierWand_AddSymbol(w, (u8*)a3);
}

// 0x800A1988
void PlaceSaw(void) {  // lint:ok the callee is fn_800A6704 in the asm
    SawBlade_Place(*(u8**)(lbl_805FB158 + 0xC8C), lbl_805FB158 + 0x8C);
}

// Game helpers.
// 0x800E75D8
BOOL IsVideoModePAL(void) {
    return VideoIsPal50(gVideo);
}

// 0x800E9638
void StopVoiceSFX(u32 a3) {
    if (a3 == 0) return;
    if (*(u8*)((u8*)(uintptr_t)a3 + 5) & 1) return;
    SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a3);
}

// 0x8010FCE0
void StopSoundEffect(u32 a3) {
    if (a3 == 0) return;
    SoundVoice_ReleaseSound(*(s32*)(uintptr_t)a3);
}

// 0x800F0044
u32 GetCurrentLevelId(void) {
    return fn_8010720C(*(u8*)(lbl_803C4298 + 0x1C));
}

// 0x800F02FC
void LockCurrentJunctionPath(BOOL a3, u32 a4) {
    u8* p = *(u8**)(gGame + 0x10000 - 0x29EC);
    if (p == 0) return;
    PathSetExitBlocked(*(u8**)(p + 0xA00), (s32)a3, (s32)a4);
}

// 0x800F032C
void UnlockCurrentJunctionPath(BOOL a3) {
    u8* p = *(u8**)(gGame + 0x10000 - 0x29EC);
    if (p == 0) return;
    PathSetExitBlocked(*(u8**)(p + 0xA00), (s32)a3, 0);
}

// 0x800F1A10
void InitPreloadFader(s32 a3) {
    Fader_Start(a3 != 0, lbl_805FEB04);
}

// 0x801D663C
void InitFader(s32 a3, f32 f1) {
    Fader_Start(a3 != 0, f1);
}

// 0x800F7634
void PushFSM(u32 a3) {
    HudShowConversation(*(void**)(gGame + 0x10000 - 0x29CC), (s32)a3);
}

// 0x800F85F4
void RemoveCharacterParticleEffect(u32 a3, u32 a4) {  // lint:ok the callee is fn_800598E8 in the asm
    CharacterRemoveParticleEffect((u8*)(uintptr_t)a3, a4 != 0);
}

// 0x800FA9B8
void UpdateSplashScreen(void) {  // lint:ok callers ignore the result of LoadingScreenTick
    LoadingScreenTick(0, lbl_805FEB4C);
}

// 0x800FA9E4
void SetEnableHomeButtonDisableIcon(u32 a3) {
    HomeButtonIcon_SetEnabled(a3 != 0);
}

// 0x800FA9FC
void SetSpecialGameEvent(u32 a3) {
    ConversationHud_ShowInfo(a3 != 0);
}

// Save and journal wrappers.
// 0x800F49AC
void ShowQuestCompleteEvent(u32 a3) {  // lint:ok the callee is fn_8022DE8C in the asm
    SaveQueueNotice(lbl_805FBBE0, 3, (s32)a3);
}

// 0x800F969C
void AddJournalEntry(u32 a3, u32 a4, u32 a5, s32 a6) {  // lint:ok the callee is fn_8022E178 in the asm
    SaveAddJournalEntry(lbl_805FBBE0, (s32)a3, (s32)a4, (s32)a5, a6, 1);
}

// 0x800F96C4
void AddJournalEntryNoPopup(u32 a3, u32 a4, u32 a5, s32 a6) {  // lint:ok the callee is fn_8022E178 in the asm
    SaveAddJournalEntry(lbl_805FBBE0, (s32)a3, (s32)a4, (s32)a5, a6, 0);
}

// 0x800F96EC
void UpdateJournalEntryCount(u32 a3, s32 a4, u32 a5) {  // lint:ok the callee is fn_8022E2A4 in the asm
    SaveUpdateJournalEntryCount(lbl_805FBBE0, (s32)a3, a4, a5 != 0);
}

// 0x800F971C
void UpdateJournalEntryIcon(u32 a3, u32 a4) {  // lint:ok the callee is fn_8022E330 in the asm
    SaveSetJournalEntryIcon(lbl_805FBBE0, (s32)a3, (s32)a4);
}

// 0x800F9730
void CompleteJournalEntryStep(u32 a3) {  // lint:ok the callee is fn_8022E354 in the asm
    SaveCompleteJournalEntryStep(lbl_805FBBE0, (s32)a3);
}

// 0x800FA5E8
u32 InitializeMerchantIngredients(s32 a3) {  // lint:ok the callee is fn_8022E440 in the asm
    return SaveInitMerchantIngredients(lbl_805FBBE0, a3);
}

// 0x800FA5F4
void DoTradeWithMerchant(void) {  // lint:ok the callee is fn_8022E658 in the asm
    SaveDoMerchantTrade(lbl_805FBBE0);
}

// 0x800FA5FC
void DebugSetPlayerRank(u32 a3) {  // lint:ok the callee is fn_8022E3E0 in the asm
    SaveDebugSetRank(lbl_805FBBE0, (s32)a3);
}

// Script properties.
// 0x801035F8
void BroadcastEventFromProperty(u32 a3, u32 a4) {
    if (a3 == 0) return;
    fn_8006EC6C((u8*)(uintptr_t)a3, (s32)a4);
}

// 0x8010368C
s32 GetIntProperty(u32 a3, u32 a4) {
    if (a3 == 0) return 0;
    return fn_8006E99C((u8*)(uintptr_t)a3, (s32)a3, (s32)a4);
}

// 0x80103958
void SetRival(u32 a3, u32 a4, s32 a5) {  // lint:ok the callee is fn_800609E0 in the asm
    AiCharacterSetRival((u8*)(uintptr_t)a3, (s32)a4, a5 & 0xFF);
}

// 0x80103960
void SetTimeoutFromProperty(u32 a3, u32 a4) {
    if (a3 == 0) return;
    SetTimeoutFromPropertyImpl((u8*)(uintptr_t)a3, (s32)a4);
}

// 0x80103970
void SetTurningRate(u32 a3, f32 f1) {  // lint:ok the callee is fn_8005B648 in the asm
    CharacterSetTurningRate((u8*)(uintptr_t)a3, f1);
}

// Script variable cells: the global set at gGame+0x5C8, the level set at gGame+0x6C8 and the FSM set.
// 0x80106AA8
void SetBit(u32 a3, s32 a4) {
    fn_801DFEA8(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106AC0
s32 GetBit(u32 a3) {
    return fn_801DFF00(gGame + 0x5C8, a3);
}

// 0x80106AD4
void SetInt(u32 a3, s32 a4) {  // lint:ok callers ignore the result of fn_801DFF3C
    fn_801DFF3C(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106AEC
s32 GetInt(u32 a3) {
    return fn_801DFF54(gGame + 0x5C8, (s32)a3);
}

// 0x80106B00
void SetFloat(u32 a3, f32 f1) {
    fn_801DFF74(gGame + 0x5C8, a3, f1);
}

// 0x80106B14
f32 GetFloat(u32 a3) {
    return fn_801DFF9C(gGame + 0x5C8, a3);
}

// 0x80106B28
void AddToInt(u32 a3, s32 a4) {
    fn_801DFFCC(gGame + 0x5C8, (s32)a3, a4);
}

// 0x80106B40
void AddToFloat(u32 a3, f32 f1) {
    fn_801E0004(gGame + 0x5C8, a3, f1);
}

// 0x80106C70
void Level_SetBit(u32 a3, s32 a4) {
    fn_801DFEA8(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106C88
s32 Level_GetBit(u32 a3) {
    return fn_801DFF00(gGame + 0x6C8, a3);
}

// 0x80106C9C
void Level_SetInt(u32 a3, s32 a4) {  // lint:ok callers ignore the result of fn_801DFF3C
    fn_801DFF3C(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106CB4
s32 Level_GetInt(u32 a3) {
    return fn_801DFF54(gGame + 0x6C8, (s32)a3);
}

// 0x80106CC8
void Level_SetFloat(u32 a3, f32 f1) {
    fn_801DFF74(gGame + 0x6C8, a3, f1);
}

// 0x80106CDC
f32 Level_GetFloat(u32 a3) {
    return fn_801DFF9C(gGame + 0x6C8, a3);
}

// 0x80106CF0
void Level_AddToInt(u32 a3, s32 a4) {
    fn_801DFFCC(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106D08
void Level_AddToFloat(u32 a3, f32 f1) {
    fn_801E0004(gGame + 0x6C8, a3, f1);
}

// 0x80106E5C
s32 FSM_GetBit(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF00(t != 0 ? t : gDefaultFsmTable, a4);
}

// 0x80106E80
void FSM_SetInt(ScriptCtx* a3, u32 a4, s32 a5) {  // lint:ok callers ignore the result of fn_801DFF3C
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    fn_801DFF3C(t != 0 ? t : gDefaultFsmTable, (s32)a4, a5);
}

// 0x80106EA4
s32 FSM_GetInt(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF54(t != 0 ? t : gDefaultFsmTable, (s32)a4);
}

// 0x80106EEC
f32 FSM_GetFloat(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF9C(t != 0 ? t : gDefaultFsmTable, a4);
}

// 0x80106F34
void FSM_AddToFloat(ScriptCtx* a3, u32 a4, f32 f1) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    fn_801E0004(t != 0 ? t : gDefaultFsmTable, a4, f1);
}

// Entity pools and waypoints.
// 0x8010C8B4
u32 DeallocPooledEntityCallback(u32 a3, u32 a4) {
    *(s32*)(*(u8**)(uintptr_t)a3 + 4) = *(s32*)((u8*)(uintptr_t)a4 + 0x20);
    return 1;
}

// 0x8010C8F8
void DemolishEntityPoolCallback(u32 a3) {
    u8* p = *(u8**)((u8*)(uintptr_t)a3 + 0x20);
    if (p == 0) return;
    BufferFree(p);
}

// 0x801B8700
void EntityReachedWaypointCallback(u32 a3, u32 a4, u32 a5) {
    if (a3 == 0) return;
    if (((*(u32*)((u8*)(uintptr_t)a3 + 0x40) >> 27) & 0xF) == 0) return;
    TriggerDoAction((u8*)(uintptr_t)a3 + 0x40, (void*)(uintptr_t)a4, 0);
}

// 0x801B8724
void EntityWaypointTaskCompleteCallback(u32 a3, u32 a4) {
    *(u8*)(*(u8**)((u8*)(uintptr_t)a3 + 4) + 0x3A) = 0xFF;
}

// Ingredient selection.
// 0x801124D8
void SetStoredTextForIngredientSelection(u32 a3) {  // lint:ok the callee is fn_8011A03C in the asm
    IngredientSelection_SetStoredText((s32)a3);
}

// 0x801124DC
u32 GetStoredTextForIngredientSelection(void) {  // lint:ok the callee is fn_8011A044 in the asm
    return IngredientSelection_GetStoredText();
}

// Multiplayer flags.
// 0x8013BE0C
void MultiplayerLevelLoaded(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x3B, 0);
}

// 0x8013BC5C
void FriendsListSendAccept(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x38, 0);
}

// 0x8013EB1C
BOOL CheckPlayerName(void) {
    return *(s8*)(gNetPlayerData + 0xB40) != 0;
}

// 0x8013FDEC
void SendRematchAccepted(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x47, 0);
}

// 0x801403C0
void SendMonsterChangeCancel(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x49, 0);
}

// 0x80140328
void PauseSoundEffects(BOOL a3) {
    if (a3 == 0) {
        PauseSFX(0);
    } else if (a3 == 1) {
        PauseSFX(1);
    }
}

// 0x801403FC
void CancelConnect(void) {
    StatusFlags_Set(2);
}

// 0x80140498
void ClearNetworkStall(void) {
    StatusFlags_Clear(0x10000);
}

// 0x801409D4
BOOL SelectingMonster(void) {
    return gCurrentScreenHash == 0x13E20C39;
}

// 0x80140A54
BOOL IsOpponentPreparing(void) {
    return (gConnectionFlags & 8) == 0;
}

// 0x80140B60
BOOL DidOpponentCancelDuringPreparing(void) {
    return (gConnectionFlags & 0x10) != 0;
}

// 0x80140AE4
BOOL BattleRequestNoMonsters(void) {
    return StatusFlags_Test(0x400);
}

// 0x80140AEC
void ClearNoMonstersFlag(void) {
    StatusFlags_Clear(0x400);
}

// 0x80140AF4
BOOL BattleRequestOk(void) {
    return StatusFlags_Test(0x800);
}

// 0x80140AFC
void ClearBattleRequest(void) {
    StatusFlags_Clear(0x800);
}

// 0x80140B04
BOOL OpponentCancelled(void) {
    return StatusFlags_Test(0x1000);
}

// 0x80140B0C
BOOL MatchupTimerIsUp(void) {
    return StatusFlags_Test(0x2000);
}

// 0x80140B14
BOOL OpponentMatchupTimerIsUp(void) {
    return StatusFlags_Test(0x4000);
}

// 0x80140B1C
BOOL OpponentReadyForBattle(void) {
    return StatusFlags_Test(0x8000);
}

// 0x80140B28
void SetClosingConnection(void) {
    fn_801F5814(1);
}

// 0x80140B3C
void SetInviteTimeout(void) {
    lbl_805FB428 = lbl_805FEFF0;
}

// 0x8014205C
BOOL IsNetThreadRunning(void) {
    if (lbl_805FB964 == 0) return 1;
    return *(u8*)(lbl_805FB964 + 0xB0) == 0;
}

// 0x8014241C
void SpecialAlertBoxGone(void) {
    lbl_805FB454 = 1;
    StatusFlags_Set(0x140);
}

// Global sounds and effects.
// 0x801DBDB4
void FrameFxStop(u32 a3) {
    FrameFx_FlagById(gFrameFx, (s32)a3);
}

// 0x801DBDC4
void FrameFxStopAll(void) {
    fn_80162A70(gFrameFx);
}

// 0x801DC19C
void TestScriptCallback(void* a3, u32 a4, void* a5) {  // lint:ok callers ignore the result of TriggerDoAction
    TriggerDoAction((void*)(uintptr_t)a4, a3, a5);
}

// 0x801DC1BC
void PlayGlobalSoundWithEffect(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySoundAt
    *(u8*)((u8*)(uintptr_t)a3 + 0x2E) = (u8)a4;
    PlaySoundAt((void*)(uintptr_t)a3, 0, 0, 0);
}

// 0x801DC224
void PlayGlobalGroupSound_NoLoad(u32 a3) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, 0);
}

// 0x801DC2AC
void PlayGlobalGroupSoundWithEffect_NoLoad(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, a4 & 0xFF);
}

// 0x801DC298
void StopGlobalLoopingGroupSound(void) {
    if (gLoopingGroupSoundHandle == -1) return;
    SoundVoiceHandle_Release(gLoopingGroupSoundHandle);
}

// 0x801DC31C
void SetGlobalSfxVolume(f32 f1) {
    SetMasterVolumeFractionClamped(f1);
}

// 0x801DDF20
void SetSpawnCount(void* a3, s32 a4) {
    fn_801B6EC8(a3, a4);
}

// 0x801DDF24
void SetTimeout(ScriptCtx* a3, f32 f1) {
    if (a3 == 0) return;
    *(f32*)((u8*)a3 + 0x4C) = f1;
    *(f32*)((u8*)a3 + 0x50) = f1;
}

// 0x8020A69C
void PauseSFX(u32 a3) {
    lbl_805FBBB1 = (u8)a3;
    AudioSetPaused(gAudio, (int)a3);
}

// 0x8020A6B0
void SuspendSFX(u32 a3) {
    lbl_805FBBB1 = (u8)a3;
    gSfxMuted = (u8)a3;
    fn_801FF908(gAudio, (s32)a3);
}

// 0x80190E48
void UIText_SetString(u32 a3, BOOL a4) {
    UIText_SetStringCommon(a3, (char*)(uintptr_t)a4, 0);
}
