// Round 27 of leaves: GX register writes through the write-gather pipe (src/port/port_gx.cpp), and a few thin
// wrappers. In each GX function the first byte is the FIFO command (0x61 = load BP register, 0x10 = load XF
// registers) followed by its words.
#include "types.h"

extern "C" { void PortGxWrite8(u8 v); void PortGxWrite16(u16 v); void PortGxWrite32(u32 v); void PortGxWriteF32(f32 v); }

extern "C" void SaveManager_SaveOptions(void);
extern "C" void* fn_80330D80(s32);
extern "C" void* fn_80330F50(u8*, u32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_80330E20(void*);

// BP register writes with fixed values.
// 0x80044694
extern "C" s32 Rend_DisableBlend(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000001u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000000u);
    return 0xFE000001;
}

// 0x80044C0C
extern "C" s32 Rend_EnableBlend(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000001u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000001u);
    return 0x41000000;
}

// 0x8010AAE0
extern "C" void Rend_SetBlendSrcAlphaInvSrcAlpha(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000FE0u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x410004A0u);
}

// 0x80149780
extern "C" void Rend_EnableColorAlphaWrite(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000018u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000018u);
}

// 0x80159058
extern "C" s32 fn_80159058(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000FE0u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000420u);
    return 0x41000000;
}

// 0x801759A8
extern "C" void Rend_DisableColorAlphaWrite(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000018u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000000u);
}

// BP register writes with a value built from the arguments.
// 0x8010AB0C
extern "C" void Rend_SetTex0Wrap(u32 a3, u32 a4) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE00000Fu);
    PortGxWrite8(0x61);
    PortGxWrite32((a3 | 0x80000000u) | (a4 << 2));
}

// 0x80148770
extern "C" void Rend_SetDepthFunc(u32 a3) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE00000Eu);
    PortGxWrite8(0x61);
    PortGxWrite32((a3 << 1) | 0x40000000u);
}

// 0x80158E64
extern "C" s32 fn_80158E64(s32 a3, u32 a4) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE070000u);
    PortGxWrite8(0x61);
    PortGxWrite32(a4 << 16);
    return 0xFE070000;
}

// 0x80159084
extern "C" s32 fn_80159084(s32 a3, u8* a4) {
    PortGxWrite8(0x61);
    PortGxWrite32((u32)(a4 + 16) << 24);
    return 0xCC010000;
}

// XF register writes.
// 0x8014EACC
extern "C" s32 fn_8014EACC(s32 a3, u32 a4, u32 a5, u8* a6) {
    PortGxWrite8(0x10);
    PortGxWrite16((u16)(u32)(a6 - 1));
    PortGxWrite16((u16)((a4 & 0xFFFF) | (a5 & 0xFFFF)));
    return a4 & 0xFFFF;
}

// 0x80175B60
extern "C" void Rend_WriteLightPos(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x60A));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175B8C
extern "C" void Rend_WriteLightDir(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x60D));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175BB8
extern "C" void Rend_WriteLightAngleAttn(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x604));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175BE4
extern "C" void Rend_WriteLightDistAttn(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x607));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175C24
extern "C" void Rend_WriteLightColor(s32 a3, u8* a4, s32 a5) {
    PortGxWrite8(0x10);
    PortGxWrite16(0);
    PortGxWrite16((u16)(u32)(a4 + 0x603));
    PortGxWrite32((u32)a5);
}

// 0x80140320
extern "C" void OnlineRecordWin(s32, s32) { SaveManager_SaveOptions(); }

// 0x80140324
extern "C" void OnlineRecordLoss(s32, s32) { SaveManager_SaveOptions(); }

// 0x80148550
extern "C" void* RendDefaultAllocTemp(s32 a3) { return fn_80330D80(a3); }

// 0x80148554
extern "C" void* RendDefaultRealloc(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    return fn_80330F50(a3, a4, a5, a6, a7, a8, a9, a10);
}

// 0x80148558
extern "C" void RendDefaultFreeAny(u8* a3) { fn_80330E20(a3); }
