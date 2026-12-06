// Wrappers that call a shared engine routine with constant arguments: music starts, event sends, game-flow
// signals and experiment sounds (the 32-bit values are name hashes, left as numbers until the names are known),
// and a few thiscall shims that step back to the enclosing object. Functions that return a value return the
// target's result.
#include "types.h"

extern "C" s32 PlaySound(u32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8004CB10(u8*);
extern "C" s32 fn_8004E8CC(u8*);
extern "C" u8* fn_8004B500(u8*, s32);
extern "C" u8* fn_800C253C(u8**, s32);
extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);
extern "C" void EventSendTo(void*, u32, void*, u32, int, int);
extern "C" void GameFlowSignal(s32, s32, s32);
extern "C" void PlayExperimentSound(void*, u32, s32);
extern "C" void StopExperimentSound(void*, u32);
extern "C" void app_PlayMusic(u32, f32);
extern f32 lbl_805FD788;
extern f32 lbl_805FD934;
extern f32 lbl_805FDAA0;
extern f32 lbl_805FDB64;
extern f32 lbl_805FDC58;
extern f32 lbl_805FDE50;
extern f32 lbl_805FDF1C;
extern f32 lbl_805FE238;
extern f32 lbl_805FE598;
extern void* gEventMgr;

// 0x8007E0CC
extern "C" void fn_8007E0CC(void) {
    app_PlayMusic(0xA4308887, lbl_805FD788);
}

// 0x80087ADC
extern "C" void fn_80087ADC(void) {
    app_PlayMusic(0x82C91C02, lbl_805FD934);
}

// 0x8008F908
extern "C" void fn_8008F908(void) {
    app_PlayMusic(0x74B93DC2, lbl_805FDAA0);
}

// 0x80094FA8
extern "C" void fn_80094FA8(void) {
    app_PlayMusic(0xEC22BE9E, lbl_805FDB64);
}

// 0x8009A64C
extern "C" void fn_8009A64C(void) {
    app_PlayMusic(0xADA72C85, lbl_805FDC58);
}

// 0x800A19B0
extern "C" void fn_800A19B0(void) {
    app_PlayMusic(0x8D4B9D04, lbl_805FDE50);
}

// 0x800A8AEC
extern "C" void fn_800A8AEC(void) {
    app_PlayMusic(0x02DFC379, lbl_805FDF1C);
}

// 0x800BA680
extern "C" void fn_800BA680(void) {
    app_PlayMusic(0x05F60DC3, lbl_805FE238);
}

// 0x800CF22C
extern "C" void fn_800CF22C(void) {
    app_PlayMusic(0x95F4DBAB, lbl_805FE598);
}

// 0x80076278
extern "C" void fn_80076278(void) {
    GameFlowSignal(0x88C6E941, 0, 0);
}

// 0x8007628C
extern "C" void fn_8007628C(void) {
    GameFlowSignal(0x88C6E941, 0, 0);
}

// 0x8009A9B0
extern "C" void fn_8009A9B0(void) {
    PlayExperimentSound((void*)0, 0x8144FA8F, 0);
}

// 0x8009ABAC
extern "C" void fn_8009ABAC(void) {
    StopExperimentSound((void*)0, 0x8144FA8F);
}

// 0x800AFBCC
extern "C" s32 fn_800AFBCC(void) {
    return PlaySound(0x4486FB2F, 0, 0, 0, 0, 1);
}

// 0x80087BD4
extern "C" void fn_80087BD4(void) {
    EventSendTo(gEventMgr, 0x016A38A5, (void*)0, 0xF15918A6, 0, 0);
}

// 0x800B42EC
extern "C" void fn_800B42EC(void) {
    EventSendTo(gEventMgr, 0x016A38A5, (void*)0, 0xF15918A6, 0, 0);
}

// 0x800CF2C8
extern "C" void fn_800CF2C8(void) {
    EventSendTo(gEventMgr, 0x757B006F, (void*)0, 0xF15918A6, 0, 0);
}

// 0x8008CAFC
extern "C" void fn_8008CAFC(u8* a3, s32 a4) {
    *(u32*)(a3 + 612) = a4;
    EventSend(gEventMgr, a3, (void*)0, 0xE3AB4F6A, 0, 0, 1, 0);
}

// 0x800BD440
extern "C" void fn_800BD440(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xC6827D7D, 0, 0, 1, 0);
}

// 0x800BD468
extern "C" void fn_800BD468(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0x88DEB2D1, 0, 0, 1, 0);
}

// 0x800BDFD8
extern "C" void fn_800BDFD8(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xB47A4644, 0, 0, 1, 0);
}

// 0x800BF158
extern "C" void fn_800BF158(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xB47A4644, 0, 0, 1, 0);
}

// 0x800C69DC
extern "C" void fn_800C69DC(u8* a3) {
    *(u32*)(a3 + 616) = -1;
    EventSend(gEventMgr, a3, (void*)0, 0x2244D1AE, 0, 0, 0, 0);
}

// 0x800C6A28
extern "C" void fn_800C6A28(u8* a3) {
    *(u32*)(a3 + 616) = 4;
    EventSend(gEventMgr, a3, (void*)0, 0xFC4C54FE, 0, 0, 0, 0);
}

// 0x800A71C8
extern "C" void fn_800A71C8(u8* a3, s32 a4) {
    EventSend(gEventMgr, a3, (void*)0, a4, 0, 0, 1, 0);
}

// 0x800A23EC
extern "C" u8* fn_800A23EC(u8* a3) {
    return fn_800C253C((u8**)a3, 2);
}

// 0x800A23F4
extern "C" u8* fn_800A23F4(u8* a3) {
    return fn_800C253C((u8**)a3, 1);
}

// 0x800CD778
extern "C" u8* fn_800CD778(u8* a3) {
    return fn_800C253C((u8**)a3, 0);
}

// 0x800CD780
extern "C" u8* fn_800CD780(u8* a3) {
    return fn_800C253C((u8**)a3, 4);
}

// 0x8004B5F4
extern "C" s32 fn_8004B5F4(u8* a3) {
    u8* t0 = a3 + -3144;
    return (s32)(fn_8004CB10(t0));
}

// 0x8004B5FC
extern "C" u8* fn_8004B5FC(u8* a3, s32 a4) {
    u8* t0 = a3 + -3144;
    return fn_8004B500(t0, a4);
}

// 0x800505E0
extern "C" s32 fn_800505E0(u8* a3) {
    u8* t0 = a3 + -612;
    return (s32)(fn_8004E8CC(t0));
}
