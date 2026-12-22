// Data addresses and object initialisers, seventeenth round of leaves: functions that return the address of a
// data table, store a table address (a vtable-like pointer) into the first word of a new object, or hand the
// address of a global object to a shared routine. The globals keep their lbl_ names.
#include "types.h"

extern "C" u8*  fn_801EF894(u8*);
extern "C" void BumpPool_Free(u8*);

extern u8 gFriendCodeDashedText[];
extern u8 lbl_803F2890[];
extern u8 lbl_804FB5F8[];

extern u8 lbl_8036D008[];

extern u8 lbl_80383C68[];
extern u8 lbl_805FFB08[];

extern u8 gWiiDriverHeap[];

extern u8 gBumpPoolBlock[];

// Data table addresses.
// 0x8013A010
extern "C" u8* FriendCode_GetDashedText(void) { return gFriendCodeDashedText; }

// 0x80142ED4
extern "C" u8* Rend_GetScratchBuffer(void) { return lbl_803F2890; }

// 0x801F5408
extern "C" u8* fn_801F5408(void) { return lbl_804FB5F8; }

// 0x80116BE8
extern "C" void section_Construct(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036D008;
    *(s32*)(a3 + 8) = 0;
}

// 0x801B3430
extern "C" void ControllerAction_Construct(u8* a3, s32 a4) {
    f32 v = *(f32*)lbl_805FFB08;
    *(void**)a3 = lbl_80383C68;
    *(s32*)(a3 + 4) = a4;
    *(f32*)(a3 + 8) = v;
    *(s32*)(a3 + 0x8C) = 0;
}

// 0x80208CDC
extern "C" u8* fn_80208CDC(void) { return fn_801EF894(gWiiDriverHeap); }

// 0x801EFA18
extern "C" void BumpPool_Shutdown(void* a3) { BumpPool_Free(gBumpPoolBlock); }
