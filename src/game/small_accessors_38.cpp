// Data addresses and object initialisers, seventeenth round of leaves: functions that return the address of a
// data table, store a table address (a vtable-like pointer) into the first word of a new object, or hand the
// address of a global object to a shared routine. The globals keep their lbl_ names.
#include "types.h"

extern "C" void fn_8000B6A0(u8*, s32);
extern "C" u8*  fn_801EF894(u8*);
extern "C" void fn_801EE2C4(u8*);
extern "C" void FrameFx_InitRecords(u8*);
extern u8 gFriendCodeDashedText[];
extern u8 lbl_803F2890[];
extern u8 lbl_804FB5F8[];
extern u8 lbl_803589B8[];

extern u8 lbl_8036CF40[];
extern u8 lbl_8036D008[];
extern u8 gRenderObjectVtable[];
extern u8 lbl_80388D98[];
extern u8 lbl_80383C68[];
extern u8 lbl_805FFB08[];
extern u8 gScriptCtx[];
extern u8 lbl_80556AE0[];
extern u8 lbl_80412BF8[];
extern u8 gBumpPoolBlock[];
extern u8 gFrameFx[];

// Data table addresses.
// 0x8013A010
extern "C" u8* fn_8013A010(void) { return gFriendCodeDashedText; }

// 0x80142ED4
extern "C" u8* fn_80142ED4(void) { return lbl_803F2890; }

// 0x801F5408
extern "C" u8* fn_801F5408(void) { return lbl_804FB5F8; }

// Object initialisers: the first word (or +0xC, +0x10) gets a table address.
// 0x800445E4
extern "C" void HudPowerMeter_Construct(u8* a3) { *(void**)a3 = lbl_803589B8; }

// 0x8010FD14
extern "C" void book_Construct(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036CF40;
}

// 0x80116BE8
extern "C" void section_Construct(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036D008;
    *(s32*)(a3 + 8) = 0;
}

// 0x801D9028
extern "C" void fn_801D9028(u8* a3) { *(void**)a3 = gRenderObjectVtable; }

// 0x8020EA34
extern "C" void XIBaseEntity_Construct(u8* a3) { *(void**)a3 = lbl_80388D98; }

// 0x801B3430
extern "C" void ControllerAction_Construct(u8* a3, s32 a4) {
    f32 v = *(f32*)lbl_805FFB08;
    *(void**)a3 = lbl_80383C68;
    *(s32*)(a3 + 4) = a4;
    *(f32*)(a3 + 8) = v;
    *(s32*)(a3 + 0x8C) = 0;
}

// Clears a byte of the second object in the table at gScriptCtx and returns that object.
// 0x800D01C0
extern "C" u8* fn_800D01C0(void) {
    u8* o = *(u8**)(gScriptCtx + 4);
    o[0xFC] = 0;
    return o;
}

// 0x8010F784
extern "C" void fn_8010F784(s32 a3) { fn_8000B6A0(gScriptCtx, a3); }

// 0x80208CDC
extern "C" u8* fn_80208CDC(void) { return fn_801EF894(lbl_80556AE0); }

// 0x8018E0C0
extern "C" u8* fn_8018E0C0(void) { return fn_801EF894(lbl_80412BF8); }

// 0x801EFA18
extern "C" void fn_801EFA18(void* a3) { fn_801EE2C4(gBumpPoolBlock); }

// 0x80162C1C
extern "C" void fn_80162C1C(void) { FrameFx_InitRecords(gFrameFx); }
