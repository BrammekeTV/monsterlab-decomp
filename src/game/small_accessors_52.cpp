// Round 36 of leaves: the remaining small script and shim functions: script-table registrations, label
// getters, ingredient selection forwards, UI de-init, fader and allocator shims. script_callbacks.h gives
// them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" void ChangeVacuumAnim(void);
extern "C" void ChestSmash_ScriptChestHitTest(void);
extern "C" s32 fn_8006F5B8(u8*);
extern "C" void fn_801467D4(void);
extern "C" s32 RegisterScriptFunc(char*, s32, void*);
extern "C" char* strcpy(char*, char*);
extern "C" void BrazierSymbol_UpdateRising(u8*, f32);
extern "C" void BrazierSymbol_UpdateOrbiting(u8*, f32);
extern "C" void BrazierSymbol_UpdateMovingBack(u8*, f32);
extern "C" void RegisterGameScriptSigs(void);
extern "C" BOOL ScriptDispatch(s32, u32, u32*, u32*);
extern "C" s32 IngredientSelection_End(void);
extern "C" s32 IngredientSelection_GetKeyIngredient(void);
extern "C" s32 IngredientSelection_GetSecondaryIngredient(void);
extern "C" s32 IngredientSelection_GetPart(void);
extern "C" s32 IngredientSelection_GetEnhancementDefect(void);
extern "C" void IngredientSelection_SetErrorTransition(void);
extern "C" void IngredientSelection_ClearErrorTransition(void);
extern "C" u32 IngredientSelection_IsErrorTransition(void);
extern "C" void SysInit(void);
extern "C" void DCFlushRange(void*, u32);
extern "C" void* fn_80330D80(s32);
extern "C" void fn_80330E20(void*);
extern "C" void* fn_80330F50(u8*, u32, s32, s32, s32, s32, s32, s32);
extern "C" s32 TestLog_OpenFile(u8*);
extern "C" void __construct_array(u8*, void*, void*, s32, s32);
extern "C" BOOL DVDInit(void);
extern "C" BOOL NetDriver_IsServerOrOffline(void);
extern "C" s32 PlaySoundAt(void*, int, void*, int);
extern "C" void fn_801B6AA4(u8*);
extern "C" void Entity_StopLoopingSound(u8*);
extern "C" void* MemAllocDefault(u32);
extern "C" void BufferFree(void*);
extern "C" u32 RngNext(void*);
extern "C" char* StrCopy(char*, char*);

extern u8 lbl_80357950[];
extern u8 lbl_80357FF0[];
extern u8 lbl_8035A4B8[];
extern u8 lbl_80358630[];
extern u8 lbl_8035863C[];
extern u8 lbl_80358648[];
extern u8 lbl_80358654[];
extern u8 lbl_805FB0A8[];
extern u8 lbl_805FB0A9[];
extern u8 gWorldState[];
extern void* gQuestCounterState;
extern u8 lbl_803C2A20[];
extern u8* lbl_805FBBE0;
extern u8 lbl_803F22D8[];
extern u8 lbl_803F7250[];
extern f32 gFaderDuration;
extern u8 gFaderInitialized;
extern f32 gFaderElapsed;

// Script-table registrations.
// 0x8002E370
extern "C" s32 RegisterCatchMinigameScriptFuncs(void) {
    return RegisterScriptFunc((char*)lbl_80357950, 0x8F, (void*)&ChangeVacuumAnim);
}

// 0x80038A8C
extern "C" s32 ChestSmash_RegisterScriptFuncs(void) {
    return RegisterScriptFunc((char*)lbl_80357FF0, 0x8F, (void*)&ChestSmash_ScriptChestHitTest);
}

// 0x8006F5A0
extern "C" void fn_8006F5A0(void) {  // lint:ok callers ignore the result of RegisterScriptFunc
    RegisterScriptFunc((char*)lbl_8035A4B8, 0x16, (void*)&fn_8006F5B8);
}

// 0x80106884
extern "C" void fn_80106884(void) {
    RegisterGameScriptSigs();
}

// 0x8010CD18
extern "C" BOOL fn_8010CD18(s32 a3, s32 a4, u8* a5, u8* a6) {
    return ScriptDispatch(a3, (u32)a4, (u32*)a5, (u32*)a6);
}

// Battle labels and HUD.
// 0x80040EFC
extern "C" char* BattleSideLabel(s32 a3, u8* a4) {
    if (a3 != 0) return strcpy((char*)a4, (char*)lbl_8035863C);
    return strcpy((char*)a4, (char*)lbl_80358630);
}

// 0x80040F20
extern "C" char* BattleRoleLabel(s32 a3, u8* a4) {
    if (a3 == 0) return strcpy((char*)a4, (char*)lbl_80358654);
    return strcpy((char*)a4, (char*)lbl_80358648);
}

// 0x80048A8C
void ReleaseHUD(void) {
    u8 t = lbl_805FB0A9[0];
    lbl_805FB0A8[0] = 0;
    if (t == 0) return;
    lbl_805FB0A9[0] = 0;
    ShowSelectionHUD();
}

// 0x8004E8D4
extern "C" char* LimbSetPendingAnim(u8* a3, u8* a4, s32 a5) {
    a3[0x38D] = (u8)a5;
    a3[0x28C] = 1;
    return strcpy((char*)(a3 + 0x28D), (char*)a4);
}

// 0x80074984
void LoadExperimentUI(s32 a3) {
    UIEngine_LoadUIScreenSet(a3, 0xF611F736u);
}

// 0x800E6934
void HideQuestCounter(void) {
    if (*((u8*)gQuestCounterState + 0x1D) == 0) return;
    UIEvent_SendToScreen(0xA737B200u, 0xDB1E4D0Cu);
}

// Brazier symbols.
// 0x8008E880
void BrazierSymbolUpdateRising(void* a3) {  // lint:ok the callee is fn_8008D7C8 in the asm
    BrazierSymbol_UpdateRising((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008E890
void BrazierSymbolUpdateOrbiting(void* a3) {  // lint:ok the callee is fn_8008DF44 in the asm
    BrazierSymbol_UpdateOrbiting((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// 0x8008EC20
void BrazierSymbolUpdateMovingBack(void* a3) {  // lint:ok the callee is fn_8008E340 in the asm
    BrazierSymbol_UpdateMovingBack((u8*)a3, *(f32*)(gWorldState + 0xC));
}

// Entities and registers.
// 0x800E8600
void SetEntityAggressive(void* a3, u32 a4) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x20)) return;
    *((u8*)a3 + 0xBDF) = (a4 != 0);
}

// 0x800F0168
void set_reg(BOOL a3, s32 a4) {
    if ((u32)a3 >= 4) return;
    u8* base = *(u8**)(lbl_803C2A20 + 0xD98);
    if (base == 0) return;
    *(s32*)(base + (u32)a3 * 4 + 0x2C) = a4;
}

// 0x800F0218
void set_reg0(void* a3, s32 a4) {
    if (a3 == 0) return;
    u8* p = *(u8**)((u8*)a3 + 0xA4);
    if (p == 0) return;
    u8* q = *(u8**)p;
    if (q == 0) return;
    *(s32*)(q + 0x2C) = a4;
}

// 0x800FB468
u32 IsCurrentInteractionID(u32 a3) {
    if (lbl_805FBBE0 == 0) return 0;
    return a3 == *(u32*)(lbl_805FBBE0 + 0x130);
}

// Ingredient selection forwards.
// 0x801124BC
void EndIngredientsSelection(void) {  // lint:ok the callee is fn_80119C58 in the asm
    IngredientSelection_End();
}

// 0x801124C0
u32 GetSelectedKeyIngredient(void) {  // lint:ok the callee is fn_80119FFC in the asm
    return IngredientSelection_GetKeyIngredient();
}

// 0x801124C4
u32 GetSelectedSecondaryIngredient(void) {  // lint:ok the callee is fn_8011A004 in the asm
    return IngredientSelection_GetSecondaryIngredient();
}

// 0x801124C8
u32 GetSelectedPartForIngredients(void) {  // lint:ok the callee is fn_8011A00C in the asm
    return IngredientSelection_GetPart();
}

// 0x801124CC
u32 GetEnhancementDefectForIngredients(void) {  // lint:ok the callee is fn_8011A014 in the asm
    return IngredientSelection_GetEnhancementDefect();
}

// 0x801124D0
void IngredientSelectionSetErrorTransition(void) {  // lint:ok the callee is fn_8011A01C in the asm
    IngredientSelection_SetErrorTransition();
}

// 0x801124D4
void IngredientSelectionClearErrorTransition(void) {  // lint:ok the callee is fn_8011A028 in the asm
    IngredientSelection_ClearErrorTransition();
}

// 0x801124E0
s32 IngredientSelectionIsErrorTransition(void) {  // lint:ok the callee is fn_8011A034 in the asm
    return IngredientSelection_IsErrorTransition();
}

// Multiplayer screens.
// 0x8013BF94
void CancelMatchup(void) {
    GameFlowSignal((s32)0xF326D6AF, 0, 0);
}

// 0x8013C6BC
void InspectOpponentDeInit(void) {
    UIElement_SetVisibleFlag(0x60B15D91u, 0);
}

// 0x8013E734
void MonsterSelectDeInit(void) {
    UIElement_SetVisibleFlag(0x60B15D91u, 0);
}

// Shims.
// 0x80142E90
extern "C" void fn_80142E90(void) {
    SysInit();
}

// 0x80142ED0
extern "C" void fn_80142ED0(u8* a3, s32 a4) {
    DCFlushRange(a3, (u32)a4);
}

// 0x80142EEC
extern "C" void* fn_80142EEC(s32 a3) {
    return fn_80330D80(a3);
}

// 0x80142EF0
extern "C" void fn_80142EF0(u8* a3) {
    fn_80330E20(a3);
}

// 0x80142F84
BOOL StartTest(void) {
    return TestLog_OpenFile(lbl_803F22D8);
}

// 0x801467D8
extern "C" void fn_801467D8(void) {
    __construct_array(lbl_803F7250, (void*)&fn_801467D4, 0, 0x10, 0xFF);
}

// 0x80146A74
extern "C" void fn_80146A74(void) {  // lint:ok callers ignore the result of DVDInit
    DVDInit();
}

// 0x801732A4
extern "C" void* fn_801732A4(s32 a3) {
    return fn_80330D80(a3);
}

// 0x801732A8
extern "C" void* fn_801732A8(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    return fn_80330F50(a3, (u32)a4, a5, a6, a7, a8, a9, a10);
}

// 0x801732AC
extern "C" void fn_801732AC(u8* a3) {
    fn_80330E20(a3);
}

// 0x801D6650
s32 FaderFinished(void) {
    if (gFaderInitialized == 0) return 1;
    return gFaderElapsed >= gFaderDuration;
}

// 0x801DB4BC
void PrintResult(void) {  // lint:ok callers ignore the result of GetResultRegister
    GetResultRegister();
}

// 0x801DB4C0
void PrintFResult(void) {  // lint:ok callers ignore the result of fGetResultRegister
    fGetResultRegister();
}

// 0x801DBED0
u32 IsHost(void) {
    return NetDriver_IsServerOrOffline();
}

// 0x801DC1AC
void PlayGlobalSound(u32 a3) {  // lint:ok callers ignore the result of PlaySoundAt
    PlaySoundAt((void*)(uintptr_t)a3, 0, 0, 0);
}

// 0x801DDECC
void PrintPosition(void* a3) {
    if (a3 == 0) return;
    fn_801B6AA4((u8*)a3);
}

// 0x801DDF38
void StopLoopingSoundFX(void* a3) {
    if (a3 == 0) return;
    Entity_StopLoopingSound((u8*)a3);
}

// 0x801DDF48
void StopLoopingSoundGroupFX(void* a3) {
    if (a3 == 0) return;
    Entity_StopLoopingSound((u8*)a3);
}

// 0x801EE134
extern "C" void* fn_801EE134(s32 a3) {
    return MemAllocDefault((u32)a3);
}

// 0x801EE138
extern "C" void fn_801EE138(u8* a3) {
    BufferFree(a3);
}

// 0x801EE13C
extern "C" void* fn_801EE13C(s32 a3) {
    return MemAllocDefault((u32)a3);
}

// 0x80204470
extern "C" void* fn_80204470(s32 a3) {
    return MemAllocDefault((u32)a3);
}

// 0x80204474
extern "C" void fn_80204474(u8* a3) {
    BufferFree(a3);
}

// 0x8022123C
extern "C" u32 fn_8022123C(u8* a3) {
    return RngNext(a3);
}

// 0x8022E3D8
extern "C" void fn_8022E3D8(u8* a3, u8* a4) {  // lint:ok callers ignore the result of StrCopy
    StrCopy((char*)a3, (char*)a4);
}
