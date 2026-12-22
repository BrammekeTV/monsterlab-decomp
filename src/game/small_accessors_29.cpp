// Plain small-data cells, eleventh round of leaves: setters of one int or byte cell and functions that store a
// constant into one. The cells keep their lbl_ names (nothing that reads them names them yet). Byte setters
// store the low byte of their argument. Pointers are 32-bit in the Win32 build.
#include "types.h"

extern s32 gCameraSetCounter;

extern s32 gNetDispatchHeld;

extern u8 lbl_805FB688[];
extern u8 lbl_805FB6A8[];

extern u8 lbl_805FB6E8[];
extern u8 lbl_805FB6F0[];

extern u8 gFaderDisabled;
extern u8 lbl_805FB868[];
extern u8 lbl_805FB86C[];
extern u8 lbl_805FB870[];

extern u8 gScriptFallbackDispatcher[];

extern u8 lbl_805FB8A0[];
extern u8 lbl_805FB908[];
extern u8 lbl_805FB9E0[];
extern u8 gSaveErrorCallback[];

extern u8* gAnimSetTable;
extern void* gPadConnectCallback;
extern void* lbl_805FB898;

// 0x801ABD48
extern "C" void fn_801ABD48(s32 a3) {
    *(s32*)lbl_805FB688 = a3;
}

// 0x801ABD50
extern "C" void fn_801ABD50(s32 a3) {
    *(s32*)&gAnimSetTable = a3;
}

// 0x801B432C
extern "C" void fn_801B432C(s32 a3) {
    *(s32*)lbl_805FB6A8 = a3;
}

// 0x801BC868
extern "C" void fn_801BC868(s32 a3) {
    *(s32*)lbl_805FB6E8 = a3;
}

// 0x801C37EC
extern "C" void fn_801C37EC(s32 a3) {
    *(s32*)lbl_805FB6F0 = a3;
}

// 0x801DC574
extern "C" void fn_801DC574(s32 a3) {
    *(s32*)lbl_805FB86C = a3;
}

// 0x801DC57C
extern "C" void ScriptType_SetWordCountHook(s32 a3) {
    *(s32*)lbl_805FB868 = a3;
}

// 0x801DC584
extern "C" void fn_801DC584(s32 a3) {
    *(s32*)lbl_805FB870 = a3;
}

// 0x801E0320
extern "C" void Script_SetFallbackDispatcher(s32 a3) {
    *(s32*)gScriptFallbackDispatcher = a3;
}

// 0x801E0328
extern "C" void fn_801E0328(s32 a3) {
    *(s32*)&lbl_805FB898 = a3;
}

// 0x801E27C8
extern "C" void fn_801E27C8(s32 a3) {
    *(s32*)lbl_805FB8A0 = a3;
}

// 0x801EFC74
extern "C" void fn_801EFC74(s32 a3) {
    *(s32*)lbl_805FB908 = a3;
}

// 0x80207164
extern "C" void fn_80207164(s32 a3) {
    *(s32*)gSaveErrorCallback = a3;
}

// 0x80147988
extern "C" void Pad_SetConnectCallback(s32 a3) {
    *(s32*)&gPadConnectCallback = a3;
}

// 0x801F5814
extern "C" void fn_801F5814(s32 a3) {
    *(u8*)lbl_805FB9E0 = (u8)a3;
}

// 0x801704E8
extern "C" void fn_801704E8(void) {
    gCameraSetCounter = 0;
}

// 0x801D65C0
extern "C" void Fader_Enable(void) {
    gFaderDisabled = 0;
}

// 0x801F5528
extern "C" void Net_HoldDispatch(void) {
    gNetDispatchHeld = 1;
}
