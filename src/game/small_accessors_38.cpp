// Data addresses and object initialisers, seventeenth round of leaves: functions that return the address of a
// data table, store a table address (a vtable-like pointer) into the first word of a new object, or hand the
// address of a global object to a shared routine. The globals keep their lbl_ names.
#include "types.h"

extern "C" void fn_8000C314(u8*);
extern "C" void fn_8000B6A0(u8*, s32);
extern "C" u8*  fn_801EF894(u8*);
extern "C" void fn_801EE2C4(u8*);
extern "C" void fn_80162840(u8*);
extern u8 lbl_803F0CF0[];
extern u8 lbl_803F2890[];
extern u8 lbl_804FB5F8[];
extern u8 lbl_803589B8[];
extern u8 lbl_803839F0[];
extern u8 lbl_8035ED08[];
extern u8 lbl_8036CF40[];
extern u8 lbl_8036D008[];
extern u8 lbl_80384430[];
extern u8 lbl_80388D98[];
extern u8 lbl_80383C68[];
extern u8 lbl_805FFB08[];
extern u8 lbl_803C4298[];
extern u8 lbl_80556AE0[];
extern u8 lbl_80412BF8[];
extern u8 lbl_804DD100[];
extern u8 lbl_8040E5F0[];

// Data table addresses.
// 0x8013A010
extern "C" u8* fn_8013A010(void) { return lbl_803F0CF0; }

// 0x80142ED4
extern "C" u8* fn_80142ED4(void) { return lbl_803F2890; }

// 0x801F5408
extern "C" u8* fn_801F5408(void) { return lbl_804FB5F8; }

// Object initialisers: the first word (or +0xC, +0x10) gets a table address.
// 0x800445E4
extern "C" void fn_800445E4(u8* a3) { *(void**)a3 = lbl_803589B8; }

// 0x8005678C
extern "C" void fn_8005678C(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_803839F0;
}

// 0x800C20FC
extern "C" void fn_800C20FC(u8* a3) { *(void**)(a3 + 0xC) = lbl_8035ED08; }

// 0x8010FD14
extern "C" void fn_8010FD14(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036CF40;
}

// 0x80116BE8
extern "C" void fn_80116BE8(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(void**)a3 = lbl_8036D008;
    *(s32*)(a3 + 8) = 0;
}

// 0x801D9028
extern "C" void fn_801D9028(u8* a3) { *(void**)a3 = lbl_80384430; }

// 0x8020EA34
extern "C" void fn_8020EA34(u8* a3) { *(void**)a3 = lbl_80388D98; }

// 0x801B3430
extern "C" void fn_801B3430(u8* a3, s32 a4) {
    f32 v = *(f32*)lbl_805FFB08;
    *(void**)a3 = lbl_80383C68;
    *(s32*)(a3 + 4) = a4;
    *(f32*)(a3 + 8) = v;
    *(s32*)(a3 + 0x8C) = 0;
}

// Clears a byte of the second object in the table at lbl_803C4298 and returns that object.
// 0x800D01C0
extern "C" u8* fn_800D01C0(void) {
    u8* o = *(u8**)(lbl_803C4298 + 4);
    o[0xFC] = 0;
    return o;
}

// 0x800D83B8
extern "C" void fn_800D83B8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x28) = a4;
    fn_8000C314(lbl_803C4298);
}

// 0x8010F784
extern "C" void fn_8010F784(s32 a3) { fn_8000B6A0(lbl_803C4298, a3); }

// 0x80208CDC
extern "C" u8* fn_80208CDC(void) { return fn_801EF894(lbl_80556AE0); }

// 0x8018E0C0
extern "C" u8* fn_8018E0C0(void) { return fn_801EF894(lbl_80412BF8); }

// 0x801EFA18
extern "C" void fn_801EFA18(void* a3) { fn_801EE2C4(lbl_804DD100); }

// 0x80162C1C
extern "C" void fn_80162C1C(void) { fn_80162840(lbl_8040E5F0); }
