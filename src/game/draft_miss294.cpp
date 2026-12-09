// Missing functions batch 294: world draw pass (GameSession_DrawWorld), boot-time world/settings setup
// (Engine_BootSetup), brain-lab chunk throw target (BrainToss_ThrowChunk).
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/view.h"
#include "game/game.h"

extern "C" {

u8*  GetGlobalSettings(void);                              // 0x801D2BF8
void* MemAllocDefault(u32 size);                           // 0x801D4650

void fn_8018A3E4(void* blk);                               // 0x8018A3E4
void fn_8018C8EC(void* blk);                               // 0x8018C8EC

void fn_801B432C(void* blk);                               // 0x801B432C
void fn_801BB3CC(void* blk);                               // 0x801BB3CC
void fn_801BC868(void* blk);                               // 0x801BC868

void fn_801C37EC(void* blk);                               // 0x801C37EC

void MemPools_Init(void* blk);  // 0x801D2C00

void fn_801D66BC(void* blk);                               // 0x801D66BC

void fn_801E27C8(void* blk);                               // 0x801E27C8

void AsyncFile_InitPools(void* pool);                              // 0x801E47D8
void fn_801E5478(void* pool, void* fn);                    // 0x801E5478
void fn_801E5480(void* pool, void* fn);                    // 0x801E5480
void SirLoader_Startup(void* pool, const char* name, u8* buf, u32 a, u32 size);  // 0x801E54E4
void fn_801EFC74(void* blk);                               // 0x801EFC74
void fn_801ABD50(void* blk);                               // 0x801ABD50
void fn_80204478(void);                                    // 0x80204478
void fn_80208CF0(void* blk);                               // 0x80208CF0
void* memset(void* p, int c, unsigned long n);

extern u8  gSirLoader[];                  // 0x8048A8F0
extern u8  gWorldState[];              // 0x803E6D00

extern s32 gDefaultSettings[];             // 0x803C44A0 (default settings, 13 words)

extern u8  gAsyncFileQueue[];             // 0x8048A8B4 (SIR loader object)
extern const char lbl_8035374C[];      // 0x8035374C ("catalog.sir")

}

extern "C++" s32  fn_80014328(void);   // 0x80014328
extern "C++" void AudioUpdateListener(void);    // 0x8001011C
extern "C++" void SysRequestReset(void);        // 0x80010FE8
extern "C++" void DiscErrorHandlerExt(void);    // 0x80010FF0
struct WorldParams;
extern "C++" void WorldDataCreate(WorldParams* params);  // 0x801F0704

extern "C++" LoadedBuffer gBuffer803C73EC, gBuffer803C7404, gBuffer803C741C, gBuffer803C7434,
                          gBuffer803C744C, gBuffer803C7464, gBuffer803C747C;

extern "C" {

// Sum of the per-category zone counts in the global settings (13 fields), the capacity base
// for every zone table.
static inline s32 ZoneTotal(void) {
    s32 n = *(s32*)(GetGlobalSettings() + 0x80);
    n = *(s32*)(GetGlobalSettings() + 0x68) + n;
    n += *(s32*)(GetGlobalSettings() + 0x84);
    n += *(s32*)(GetGlobalSettings() + 0x88);
    n += *(s32*)(GetGlobalSettings() + 0x8C);
    n += *(s32*)(GetGlobalSettings() + 0x90);
    n += *(s32*)(GetGlobalSettings() + 0x94);
    n += *(s32*)(GetGlobalSettings() + 0x98);
    n += *(s32*)(GetGlobalSettings() + 0x6C);
    n += *(s32*)(GetGlobalSettings() + 0x70);
    n += *(s32*)(GetGlobalSettings() + 0x74);
    n += *(s32*)(GetGlobalSettings() + 0x78);
    n += *(s32*)(GetGlobalSettings() + 0x7C);
    return n;
}

// 0x8000E488
// Boot-time engine setup: builds the global settings block (default record plus fixed values),
// registers a series of small configuration blocks with their setters, initializes the SIR
// loader ("catalog.sir" at MEM2 0x90400000) and allocates the per-zone tables sized from the
// settings (the original also had an ObjAlloc branch for buffer kind 2, never taken here).
void Engine_BootSetup(void) {
    u8* blk = (u8*)MemAllocDefault(0x9C);
    for (u32 i = 0; i < 13; i++) {
        *(s32*)(blk + i * 4) = gDefaultSettings[i];
    }
    *(s32*)(blk + 0x34) = 1;
    *(s32*)(blk + 0x38) = 2;
    *(s32*)(blk + 0x3C) = 2;
    *(s32*)(blk + 0x40) = 2;
    *(s32*)(blk + 0x44) = 2;
    *(s32*)(blk + 0x48) = 2;
    *(s32*)(blk + 0x4C) = 1;
    *(s32*)(blk + 0x50) = 1;
    *(s32*)(blk + 0x54) = 1;
    *(s32*)(blk + 0x58) = 0;
    *(s32*)(blk + 0x5C) = 0;
    *(s32*)(blk + 0x60) = 0;
    *(s32*)(blk + 0x64) = 0;
    *(s32*)(blk + 0x68) = 0x14;
    *(s32*)(blk + 0x6C) = 0x48;
    *(s32*)(blk + 0x70) = 0x3C;
    *(s32*)(blk + 0x74) = 0x78;
    *(s32*)(blk + 0x78) = 0x78;
    *(s32*)(blk + 0x7C) = 0x3C;
    *(s32*)(blk + 0x80) = 0x13;
    *(s32*)(blk + 0x84) = 9;
    *(s32*)(blk + 0x88) = 0xC;
    *(s32*)(blk + 0x8C) = 0;
    *(s32*)(blk + 0x90) = 0;
    *(s32*)(blk + 0x94) = 0;
    *(s32*)(blk + 0x98) = 0;
    MemPools_Init(blk);

    blk = (u8*)MemAllocDefault(0x14);
    *(f32*)(blk + 0x8) = 0.4f;
    *(f32*)(blk + 0xC) = 100.0f;
    *(f32*)(blk + 0x0) = 0.4f;
    *(f32*)(blk + 0x4) = 100.0f;
    *(f32*)(blk + 0x10) = 120000.0f;
    fn_801D66BC(blk);

    blk = (u8*)MemAllocDefault(4);
    *(s32*)blk = 4;
    fn_801E27C8(blk);

    blk = (u8*)MemAllocDefault(2);
    *(u8*)blk = 1;
    fn_8018C8EC(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801EFC74(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801BC868(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801B432C(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_801BB3CC(blk);

    blk = (u8*)MemAllocDefault(1);
    *(u8*)blk = 0;
    fn_8018A3E4(blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x0) = 1;
    *(void**)(blk + 0x8) = (void*)fn_80014328;
    *(u8*)(blk + 0x4) = 0;
    fn_801ABD50(blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x4) = 0xC8;
    *(s32*)(blk + 0x0) = 0x1F4;
    *(void**)(blk + 0x8) = gWorldState;
    WorldDataCreate((WorldParams*)blk);

    blk = (u8*)MemAllocDefault(0xC);
    *(s32*)(blk + 0x0) = 1;
    *(f32*)(blk + 0x4) = 0.3f;
    *(void**)(blk + 0x8) = (void*)AudioUpdateListener;
    fn_80208CF0(blk);

    blk = (u8*)MemAllocDefault(4);
    *(s32*)blk = 1;
    fn_801C37EC(blk);

    AsyncFile_InitPools(gAsyncFileQueue);
    fn_801E5478(gAsyncFileQueue, (void*)SysRequestReset);
    fn_801E5480(gAsyncFileQueue, (void*)DiscErrorHandlerExt);
    SirLoader_Startup(gSirLoader, lbl_8035374C, (u8*)(uintptr_t)0x90400000u, *(u32*)GetGlobalSettings(), 0x40000);
    fn_80204478();   // the original also passes gMoviePlayer in r3, which the callee ignores

    // Per-zone tables, each {data, count, kind} with count = zones + 1 and kind 1 (owned).
    s32 n;
    n = ZoneTotal() + 1;
    gBuffer803C73EC.kind = 1;
    gBuffer803C73EC.size = (u32)n;
    gBuffer803C73EC.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C741C.kind = 1;
    gBuffer803C741C.size = (u32)n;
    gBuffer803C741C.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C7434.kind = 1;
    gBuffer803C7434.size = (u32)n;
    gBuffer803C7434.data = MemAllocDefault((u32)n * 4);

    n = ZoneTotal() + 1;
    gBuffer803C744C.kind = 1;
    gBuffer803C744C.size = (u32)n;
    gBuffer803C744C.data = MemAllocDefault((u32)n);

    n = ZoneTotal() + 1;
    gBuffer803C7404.kind = 1;
    gBuffer803C7404.size = (u32)n;
    gBuffer803C7404.data = MemAllocDefault((u32)n << 5);
    memset(gBuffer803C7404.data, 0, gBuffer803C7404.size << 5);

    n = ZoneTotal() + 1;
    gBuffer803C7464.kind = 1;
    gBuffer803C7464.size = (u32)n;
    gBuffer803C7464.data = MemAllocDefault((u32)n * 4);
    memset(gBuffer803C7464.data, 0, gBuffer803C7464.size * 4);

    n = ZoneTotal() + 1;
    gBuffer803C747C.kind = 1;
    gBuffer803C747C.size = (u32)n;
    gBuffer803C747C.data = MemAllocDefault((u32)n * 4);
    memset(gBuffer803C747C.data, 0, gBuffer803C747C.size * 4);
}

}  // extern "C"
