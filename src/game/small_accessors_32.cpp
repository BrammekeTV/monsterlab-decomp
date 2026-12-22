// Plain small-data cells, twelfth round of leaves: byte and int getters, float constants copied into an
// object's fields, flag cells set or tested by mask, and a few paired setters. The cells keep their lbl_
// names (nothing that reads them names them yet).
#include "types.h"

extern u8 lbl_805FB131;

extern f32 gNetMatchTimeLeft;

extern u8  lbl_806000B4[];
extern u32 lbl_805FB9DC;

extern u32 gMusicLoops;
extern "C" u8  gSysExitEnabled[];

// 0x80074D50
extern "C" u32 fn_80074D50(void) { return ((u8*)&lbl_805FB131)[0]; }

// 0x801F57B8
extern "C" void NetMatchTimer_Stop(void) { gNetMatchTimeLeft = *(f32*)lbl_806000B4; }

// 0x801F5724
extern "C" void StatusFlags_Set(s32 a3) { lbl_805FB9DC = lbl_805FB9DC | (u32)a3; }

// The first argument is not used.
// 0x801FFC50
extern "C" void Audio_SetMusicLoops(s32 a3, s32 a4) { gMusicLoops = (u32)a4; }

// 0x80142870
extern "C" void SysExit_SetEnabled(s32 a3) { *gSysExitEnabled = (u8)a3; }
