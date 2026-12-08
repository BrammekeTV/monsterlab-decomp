// Round 23 of leaves: event sends with a fixed hash, data-address getters, allocator wrappers and small stores.
#include "types.h"
#include "revolution.h"

extern "C" void fn_801EF980(s32);

extern "C" void RenderObjectWorld_AddModelEx(void*, void*, s32);
extern "C" void RenderObjectWorld_AddLightEx(void*, void*, s32);
extern "C" void UIRfFont_MeasureString(u8*, s8*, s32*, s32*);
extern "C" s32  NodePool_ForEachUsed(u8*, void*, u8*);
extern "C" s32 fn_801BA470(void*, void*);
extern "C" void SoundVoiceHandle_SetCallback(s32, u8*);
extern "C" s32  fn_800A7960(void*, void*, void*, f32*);
extern "C" void RendQueue_WaitIdle(void);
extern "C" void UIElement_GetParentScale(u8*, u8*);

extern f32 lbl_805FFA3C;
extern OSSemaphore gVideoDrawDone;
extern "C" MEMAllocator gSysMEM2Allocator;
extern u8 lbl_80412BC0[];

extern u8 lbl_80388DB0[];
extern u8 gLocalMonsterName[];
extern u8 gMonsterNameText[];
extern u8 gUIRenderMatrix[];
extern u8 gCameraMatrixCopy[];

// 0x800A660C
extern "C" void fn_800A660C(u8* a3) {
    *(s32*)(a3 + 0x28C) = -1;
    *(u32*)(a3 + 0x15C) |= 0x600000;
    SoundVoiceHandle_SetCallback(-1, (u8*)fn_800A7960);
}

// 0x800D3D50
extern "C" u32 ObjDbClearCounts(u8* a3) {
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
extern "C" void RenderObjectWorld_AddModel(u8* a3, u8* a4) { RenderObjectWorld_AddModelEx(a3, a4, 0); }

// 0x80184488
extern "C" void RenderObjectWorld_AddLight(u8* a3, u8* a4) { RenderObjectWorld_AddLightEx(a3, a4, 0); }

// 0x80188EDC
extern "C" void fn_80188EDC(u8* a3, u8* a4, u8* a5) {
    UIRfFont_MeasureString(*(u8**)(lbl_80412BC0 + 0x10), (s8*)a3, (s32*)a4, (s32*)a5);
}

// 0x801BA4A0
extern "C" s32 fn_801BA4A0(u8* a3) {
    u8* o = *(u8**)a3;
    return NodePool_ForEachUsed(o, (void*)fn_801BA470, o);
}

// 0x80151244
extern "C" void fn_80151244(void) { RendQueue_WaitIdle(); }

// 0x8015D2E0
extern "C" s32 fn_8015D2E0(void) { return OSSignalSemaphore(&gVideoDrawDone); }

// 0x80173284
extern "C" void* fn_80173284(s32 a3) { return MEMAllocFromAllocator(&gSysMEM2Allocator, a3); }

// 0x80173294
extern "C" void fn_80173294(u8* a3) { MEMFreeToAllocator(&gSysMEM2Allocator, a3); }

// 0x801A883C
extern "C" void UIParticleEffect_GetParentScale(u8* a3, u8* a4) {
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
extern "C" void XIBasePart_Construct(u8* a3) { *(void**)a3 = lbl_80388DB0; }

// 0x8013E3F0
extern "C" u8* fn_8013E3F0(void) { return gLocalMonsterName; }

// 0x8013E774
extern "C" u8* fn_8013E774(void) { return gMonsterNameText; }

// 0x801D6790
extern "C" u8* fn_801D6790(u8* cam) { return gUIRenderMatrix; }

// 0x801D6808
extern "C" u8* fn_801D6808(u8* cam) { return gCameraMatrixCopy; }
