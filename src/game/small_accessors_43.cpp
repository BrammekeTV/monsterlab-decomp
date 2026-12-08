// Round 27 of leaves: GX register writes through the write-gather pipe (src/port/port_gx.cpp), and a few thin
// wrappers. In each GX function the first byte is the FIFO command (0x61 = load BP register, 0x10 = load XF
// registers) followed by its words.
#include "types.h"

extern "C" { void PortGxWrite8(u8 v); void PortGxWrite16(u16 v); void PortGxWrite32(u32 v); void PortGxWriteF32(f32 v); }

extern "C" void SaveManager_SaveOptions(void);

// 0x80159058
extern "C" s32 fn_80159058(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000FE0u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000420u);
    return 0x41000000;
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

// 0x80140320
extern "C" void OnlineRecordWin(s32, s32) { SaveManager_SaveOptions(); }

// 0x80140324
extern "C" void OnlineRecordLoss(s32, s32) { SaveManager_SaveOptions(); }
