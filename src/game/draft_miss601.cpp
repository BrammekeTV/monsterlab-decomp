// Functions 0x80029B28-0x80079ADC (draft_miss601 batch), verified against the asm.
#include "types.h"

// Globals (defined in C++ files).
extern "C++" {
extern u8* gBattle;                 // 0x805FBBB8

extern void* gScreenSets;
extern s32 gSelectedPart;

extern u8 gSelectionHudVisible;             // 0x805FB0BE

extern u32 gCombatRewardsHashes[];           // 0x803589D8 (screen element hash table)
}

extern "C" {
void* ScreenSetsCurrent(void* sets);
void* ScreenSetFindElement(void* set, u32 hash);
void ExplorationHudSetFighter(void* set, void* fighter, s32 a);
u8** FighterStatsGetPart(u8* stats, s32 slot);
BOOL FighterPartIsBroken(u8** slot);

s32 Experiment_GetGrade(void* ray);

void SoundVoiceHandle_Release(s32 handle);
void GameFlowSignal(s32 id, s32 arg1, s32 arg2);
u32 UIScreen_Is_Pushed(u32 hash);

s32 UIElement_SetHitTestFlag(void* el, u32 flag);

void* memset(void* p, int c, unsigned long n);

void fn_801B55F4(u8* obj, u8* out, s32 idx); // 0x801B55F4

s32 fn_801DA780(u8* a3);                    // 0x801DA780
u8* fn_801DA788(u8* a3, s32 i);             // 0x801DA788
void fn_80050164(u8* a0, u8* ctx);                  // 0x80050164
u32 XMidiSongReader_GetTicksPerSecond(u8* p);                     // 0x8021F7E8
u32 XMidiSongReader_GetDivision(u8* p);                     // 0x8021F7C0
void XMidiSongReader_SetLeadIn(u8* p, f32 v);             // 0x8021F94C
void fn_8014474C(u8* src, f32* out);        // 0x8014474C
u8* PathCamera_GetPosition(u8* a, u8* out);            // 0x800D8F70
void fn_800D8CB0(u8* a, f32* o0, f32* o1, f32* o2, f32* o3); // 0x800D8CB0
f32 fn_800D8F90(u8* a);                     // 0x800D8F90
f32 WeldingMeter_GetScaledValue(u8* h);                     // 0x8007CF94
s32 WeldingPlate_TallyIntoMeter(u8* p, s32 h, f32 t);       // 0x8007CDBC
void WeldingPlate_Place(u8* obj, f32* pt);         // 0x8007C958
s32 fn_8007D2C4(s32 h, f32 t);              // 0x8007D2C4
void Welding_UpdateMeterHud(u8* p);                     // 0x8007D2C8

extern f32 lbl_805FD3FC;   // 0x805FD3FC

extern f32 lbl_805FD670;   // 0x805FD670
extern f32 lbl_805FD674;   // 0x805FD674
extern f32 lbl_805FD68C;   // 0x805FD68C
extern f32 lbl_805FD6B8;   // 0x805FD6B8
extern f32 lbl_80347230[]; // 0x80347230
extern f32 lbl_80347240[]; // 0x80347240
extern f32 gSpiritDrumsDifficultyTable[]; // 0x80347250

}

extern "C" {

// 0x8004784C
// Clears the fighter HUD elements of the current screen when that screen is the expected type.
void CombatHud_DisableBrokenLimbWidgets(void) {
    void* screen = ScreenSetsCurrent(gScreenSets);
    if (screen == NULL) {
        return;
    }
    if (*(u32*)screen != 0x1B66AC94U) {
        return;
    }
    for (s32 i = 0; i < 5; i++) {
        u8* fset = *(u8**)(gBattle + 0xA00);
        u8** part = FighterStatsGetPart(fset + 0x20, i);
        if (FighterPartIsBroken(part) != 0 || *(s32*)(fset + i * 4) == 0) {
            void* scr = ScreenSetsCurrent(gScreenSets);
            if (scr != NULL && *(u32*)scr == 0x1B66AC94U) {
                void* el = ScreenSetFindElement(scr, *(u32*)(((u8*)gCombatRewardsHashes) + i * 4));
                if (el != NULL) {
                    UIElement_SetHitTestFlag(el, 0U);
                }
            }
        }
    }
    u8* e1 = (u8*)ScreenSetFindElement(screen, 0x382C6918U);
    if (e1 != NULL) {
        (*(void (**)(void*, s32))(*(u8**)(e1 + 0x138) + 0x30))(e1, 2);
    }
    u8* e2 = (u8*)ScreenSetFindElement(screen, 0x7A1060A7U);
    if (e2 != NULL) {
        (*(void (**)(void*, s32))(*(u8**)(e2 + 0x138) + 0x30))(e2, 2);
    }
    if (UIScreen_Is_Pushed(0x3AB51700U) != 0) {
        for (s32 i = 0; i < 2; i++) {
            ExplorationHudSetFighter(ScreenSetsCurrent(gScreenSets), *(void**)(gBattle + 0xA00 + i * 4), i);
        }
    }
    gSelectedPart = -1;
    gSelectionHudVisible = 0;
}

// 0x80077218
// Walks the four child slots, then sets the three layer offsets from lookup tables and resets the matrix state.
void fn_80077218(u8* arg0) {
    void* cur = arg0;
    for (s32 i = 0; i < 4; i++) {
        s32 k = Experiment_GetGrade(cur);
        u8* e = *(u8**)(arg0 + i * 4 + 0x14);
        cur = (*(void* (**)(void*, s32))(*(u8**)(e + 0x1C) + 0xC))(e, k);
    }
    s32 a = Experiment_GetGrade(cur);
    f32 f31v = gSpiritDrumsDifficultyTable[a];
    s32 b = Experiment_GetGrade((void*)(s64)a);
    f32 f30v = f31v + lbl_80347230[b];
    s32 c = Experiment_GetGrade((void*)(s64)b);
    f32 f31n = f31v + lbl_80347240[c];
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x14), f31v);
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x1C), f30v);
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x20), f31n);
    memset(arg0 + 0x1028, 0xFF, 0x200);
    *(f32*)(arg0 + 0x8) = lbl_805FD670;
    *(f32*)(arg0 + 0x0) = lbl_805FD670;
    SoundVoiceHandle_Release(*(s32*)(arg0 + 0x12E4));
    SoundVoiceHandle_Release(*(s32*)(arg0 + 0x12E8));
    *(s32*)(arg0 + 0x12E4) = -1;
    *(s32*)(arg0 + 0x12E8) = -1;
    f32 v4 = (f32)XMidiSongReader_GetTicksPerSecond(*(u8**)(arg0 + 0x14));
    *(f32*)(arg0 + 0x4) = v4;
    *(f32*)(arg0 + 0xC) = v4;
    f32 d = (f32)XMidiSongReader_GetDivision(*(u8**)(arg0 + 0x14));
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0xC) * (lbl_805FD674 / d);
}

// 0x80079ADC
// Updates the object list at +0x90 against the current frame value and signals the game flow when done.
void Welding_UpdateGame(u8* arg0, f32 farg0) {
    f32 sp14, spC, sp10, sp8;
    u8 sp18[16];
    PathCamera_GetPosition(*(u8**)(arg0 + 0x758), sp18);
    fn_800D8CB0(*(u8**)(arg0 + 0x758), &sp14, &spC, &sp10, &sp8);
    for (s32 i = *(s32*)(arg0 + 0x250); i < *(s32*)(arg0 + 0x8C); i++) {
        u8* p = *(u8**)(arg0 + i * 4 + 0x90);
        if (WeldingPlate_TallyIntoMeter(p, *(s32*)(arg0 + 0x760), sp14) != 0) {
            s32 n = *(s32*)(arg0 + 0x8C);
            for (s32 j = i + 1; j < n; j++) {
                if (*(u8**)(arg0 + i * 4 + 0x90) == *(u8**)(arg0 + j * 4 + 0x90)) {
                    WeldingPlate_Place(*(u8**)(arg0 + j * 4 + 0x90), (f32*)(arg0 + j * 0xC + 0xE0));
                    break;
                }
            }
            *(s32*)(arg0 + 0x250) = *(s32*)(arg0 + 0x250) + 1;
        }
    }
    WeldingPlate_TallyIntoMeter(arg0 + 0x1D0, *(s32*)(arg0 + 0x760), sp14);
    WeldingPlate_TallyIntoMeter(arg0 + 0x210, *(s32*)(arg0 + 0x760), sp14);
    fn_8007D2C4(*(s32*)(arg0 + 0x760), farg0);
    Welding_UpdateMeterHud(*(u8**)(arg0 + 0x760));
    if (fn_800D8F90(*(u8**)(arg0 + 0x758)) == lbl_805FD6B8) {
        GameFlowSignal(-0x39F737BE, 0, 0);
    }
    if (WeldingMeter_GetScaledValue((u8*)(*(s32*)(arg0 + 0x760))) <= lbl_805FD68C) {
        GameFlowSignal(0x117741C3, 0, 0);
    }
}

}  // extern "C"
