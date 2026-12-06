// Round 23 of leaves: event sends with a fixed hash, data-address getters, allocator wrappers and small stores.
#include "types.h"
#include "revolution.h"

extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);
extern "C" void BufferFree(void*);
extern "C" void fn_801EF980(s32);
extern "C" void fn_801EF070(u8*, s32);
extern "C" void fn_80184314(void*, void*, s32);
extern "C" void fn_80184490(void*, void*, s32);
extern "C" void fn_8018979C(u8*, s8*, s32*, s32*);
extern "C" s32  fn_801EBBE0(u8*, void*, u8*);
extern "C" s32 fn_801BA470(void*, void*);
extern "C" void fn_8020A348(s32, u8*);
extern "C" s32  fn_800A7960(void*, void*, void*, f32*);
extern "C" void fn_8015EA90(void);
extern "C" void UIElement_GetParentScale(u8*, u8*);
extern void* gEventMgr;
extern s32 gZoneResourceSize;
extern s32 lbl_805F95F8;
extern f32 lbl_805FFA3C;
extern OSSemaphore gVideoDrawDone;
extern MEMAllocator lbl_803F2880;
extern u8 lbl_80412BC0[];
extern u8 lbl_80412BF8[];
extern u8 lbl_80388DB0[];
extern u8 lbl_803F2088[];
extern u8 lbl_803F2210[];
extern u8 lbl_8047D2E8[];
extern u8 lbl_8047D318[];

// 0x8007E0B8
extern "C" u8* fn_8007E0B8(u8* a3, s32 a4) { return *(u8**)a3 + a4 * gZoneResourceSize; }

// 0x80091EE8
extern "C" void fn_80091EE8(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    EventSend(gEventMgr, *(void**)a3, 0, 0x31F1D9BFu, 0, 0, 1, 0);
}

// 0x80093BF0
extern "C" void fn_80093BF0(u8* a3) {
    a3[0x1E] = 1;
    EventSend(gEventMgr, *(void**)(a3 + 4), 0, 0xD7A63AA2u, 0, 0, 1, 0);
}

// 0x801BBAC0
extern "C" void fn_801BBAC0(u8* a3, s32 a4, s32 a5, s32 a6) {
    void* o = *(void**)(a3 + 0x10);
    EventSend(gEventMgr, o, o, a4, a5, a6, 1, 0);
}

// 0x800A660C
extern "C" void fn_800A660C(u8* a3) {
    *(s32*)(a3 + 0x28C) = -1;
    *(u32*)(a3 + 0x15C) |= 0x600000;
    fn_8020A348(-1, (u8*)fn_800A7960);
}

// 0x800D3D50
extern "C" u32 fn_800D3D50(u8* a3) {
    u8* b = a3 + 0x30000;
    *(s32*)(a3 + 0x10000 + 12928) = 0;
    *(s32*)(b - 9000) = 0;
    *(s32*)(b + 25684) = 0;
    return (u32)b;
}

// 0x801210E4
extern "C" void fn_801210E4(u8* a3) {
    *(s32*)a3 = 0;
    fn_801EF980(0x20800);
}

// 0x8018430C
extern "C" void fn_8018430C(u8* a3, u8* a4) { fn_80184314(a3, a4, 0); }

// 0x80184488
extern "C" void fn_80184488(u8* a3, u8* a4) { fn_80184490(a3, a4, 0); }

// 0x80188EDC
extern "C" void fn_80188EDC(u8* a3, u8* a4, u8* a5) {
    fn_8018979C(*(u8**)(lbl_80412BC0 + 0x10), (s8*)a3, (s32*)a4, (s32*)a5);
}

// 0x8018D4CC
extern "C" void fn_8018D4CC(u8* a3) {
    if (lbl_805F95F8 <= 0) {
        fn_801EF070(lbl_80412BF8, (s32)a3);
        return;
    }
    BufferFree(a3);
}

// 0x801BA4A0
extern "C" s32 fn_801BA4A0(u8* a3) {
    u8* o = *(u8**)a3;
    return fn_801EBBE0(o, (void*)fn_801BA470, o);
}

// 0x80151244
extern "C" void fn_80151244(void) { fn_8015EA90(); }

// 0x8015D2E0
extern "C" s32 fn_8015D2E0(void) { return OSSignalSemaphore(&gVideoDrawDone); }

// 0x80173284
extern "C" void* fn_80173284(s32 a3) { return MEMAllocFromAllocator(&lbl_803F2880, a3); }

// 0x80173294
extern "C" void fn_80173294(u8* a3) { MEMFreeToAllocator(&lbl_803F2880, a3); }

// 0x801A883C
extern "C" void fn_801A883C(u8* a3, u8* a4) {
    if ((*(u32*)(a4 + 0x64) & 0x40000) == 0) {
        f32 v = lbl_805FFA3C;
        *(f32*)(a3 + 8) = v;
        *(f32*)(a3 + 4) = v;
        *(f32*)a3 = v;
        return;
    }
    UIElement_GetParentScale(a3, a4);
}

// 0x8020EA84
extern "C" void fn_8020EA84(u8* a3) { *(void**)a3 = lbl_80388DB0; }

// 0x8013E3F0
extern "C" u8* fn_8013E3F0(void) { return lbl_803F2088; }

// 0x8013E774
extern "C" u8* fn_8013E774(void) { return lbl_803F2210; }

// 0x801D6790
extern "C" u8* fn_801D6790(u8* cam) { return lbl_8047D2E8; }

// 0x801D6808
extern "C" u8* fn_801D6808(u8* cam) { return lbl_8047D318; }
