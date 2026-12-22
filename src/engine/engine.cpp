// Engine lifecycle: memory setup, renderer / scene-graph init, per-frame update, shutdown.
// Original object: .text 0x801D1504 - 0x801D1BCC (auto_03_801D0C04_text.s)
#include <string.h>

#include "engine/engine.h"
#include "engine/view.h"
#include "system/sys.h"

extern "C" int SysSprintf(char* buf, const char* fmt, ...);

// ---- not yet decompiled ----
extern "C" {
void* SysAllocMEM2Block(u32 size);          // 0x801FAEB0
void  SysFreeMEM2Block(void* ptr);           // 0x801FAEC0
s32 HeapInit(u8* arg0, u8* arg1, u32 arg2);   // 0x801EF8DC
void  Thunk_DVDInit(void);  void PadInit(void);  void Pad_Shutdown(void);  void fn_80146A78(void);
void  CameraInit(void* camera);              // 0x801D8B50
void  fn_801B402C(void*); void Audio_Teardown(void*);
void  Rend_SubmitDLAndWaitIdle(void);  void Rend_WaitIdle(void);
void  RendClear(int flags, int a, int b, f32 depth);   // 0x801534F0
void  RendInit(EngineMemCallbacks* mem);     // 0x8014E664
void  RendSetFlagA(int on);                  // 0x8015124C
void  SetRenderEnabled(int on);              // 0x80151258
void  SgInit(EngineMemCallbacks* mem);       // 0x801695A4
void  SgShutdown(void);                      // 0x80169604
void  CameraSetFov(void* camera, f32 fov);   // 0x801D8ACC
void  CameraUpdate(void* camera);            // 0x801D8C04
void  CameraEndFrame(void* camera);          // 0x801D8D48
void  GameStart(int argc, char** argv);      // 0x8000EF04 (src/game/game_init.cpp)
void  DebugDrawStats(void);                  // 0x8016DAF4: "FPS=%.1f/%d (%.2fmsec)"

void  FrameFx_Init(void);   void  FrameFx_InitSlots(void);
void  RendBeginFrame(void); // 0x8014F0A0
void  RendEndFrame(void);   // 0x801508AC: present
void  Audio_ResetState(void);
void  Rend_ApplyPendingMode(void);   void  fn_8014855C(void);
void  TextureCopyJob_Step(void);
void  fn_800446BC(void*, int);
void  CameraStack_Pop(void*);  void  Camera_Refresh(void);
void  Game_FrameUpdate(void);   void  View_PushCamera(void*);
void  fn_801D1BCC(void* out, void* view);
void  fn_801D2388(void* view, void* state);
void* fn_8013F38C(void);   void  fn_8018CD70(void*, int);
void  ParticleEffects_DrawSorted(void*, int);
void  TrailSystem_DrawAll(void*);  void  EffectTable_Draw(void*);
void  Fader_Draw(void);   void  HomeButtonIcon_UpdateFade(void);
void  HomeButtonIcon_Draw(void);   void  FrameCallbacks_RunAll(void);
void  InputRebuildPadWords(void);
s32   DisplayList_BytesWritten(void*);   void  Rend_NextDisplayList(void);
s32   Camera_GetCurrent(void);    // returns 0x805FB5F8
}

// ---- data ----
u8                  sEngineCtx[8];        ORIG(0x805FB760)
// 8 bytes in the original: the MEM2 block, then the start of the second heap (0 = none), which
// MemPools_Init and the allocator read as sMemPoolObj + 4.
extern "C" { extern void*               sMemPoolObj[2]; }
void*               sMemPoolObj[2];       ORIG(0x805FB7A8)
#define sMemPool sMemPoolObj[0]
static EngineMemCallbacks  sSgMemCallbacks;      ORIG(0x8047C600)
static EngineMemCallbacks  sRendMemCallbacks;    ORIG(0x8047C614)
extern u8                  gCamera[];            ORIG(0x8047C640)
extern u8                  gWorldState[];        ORIG(0x803E6D00) // byte at 0xF5: split-update mode
extern u8                  gLightFogSettings[];
extern u8                  gParticleEffectMgr[], gEffectEntryList[], gEffectTable[];
extern u8                  lbl_80401108[];
s32                        gRendInitialized = 1; ORIG(0x805F9610)
extern "C" { extern s32                        gCurrentMemPool; }
s32                        gCurrentMemPool = -1;   ORIG(0x805F95F8) // >= 0: texels/CLUTs get flag 0x80
extern "C" { extern s32                        gUseAltRenderSetup; }
s32                        gUseAltRenderSetup = 2; ORIG(0x805F9214)
extern "C" { extern View*                      gMainView; }
View*                      gMainView;            ORIG(0x805FB75C)
static EngineFrameCallback sFrameCallback;       ORIG(0x805FB784)
static s32                 sEngineSuspended;     ORIG(0x805FB788)
s32                 sEngineSuspendRequest; ORIG(0x805FB78C)
extern "C" { extern u8                         gMainHeap[0x728]; }
u8                         gMainHeap[0x728];     ORIG(0x8047CAC0) // two heap states of 0x394 bytes (see heap_alloc.cpp)
extern u8                  gInputLock[], lbl_8047C7F0[];
extern "C" { extern s32                        sPendingWorldReset; }
s32                        sPendingWorldReset;   ORIG(0x805FB790)
static GameSettings*       sGameSettings;        ORIG(0x805FB794)
extern "C" s32                 gRendFrameOpen;        ORIG(0x805FB51C)
extern "C" s32                 sRendRecording;       ORIG(0x805FB4C0)
extern "C" s32                 sRendCurDL;       ORIG(0x805FB4BC)
extern "C" s32                 sRendDLFlushedEnd;         ORIG(0x805FB4C8)
extern s32                 gArgc;                ORIG(0x805FB77C)
extern char**              gArgv;                ORIG(0x805FB780)

static const char* const sSgMemoryNames[] = {    ORIG(0x80384240)
    "SG_MEMORY_ALBUM", "SG_MEMORY_ANIM", "SG_MEMORY_ANIMPLAYER", "SG_MEMORY_ANIMSET",
    "SG_MEMORY_MODEL", "SG_MEMORY_COLLIDE", "SG_MEMORY_COLLIDE_VERTICES",
    "SG_MEMORY_COLLIDE_SURFACES", "SG_MEMORY_COLLIDE_TREE", "SG_MEMORY_COMPILED_BONES",
    "SG_MEMORY_FRUSTUM", "SG_MEMORY_GROUP", "SG_MEMORY_GROUP_MODEL_LIST", "SG_MEMORY_LIGHT",
    "SG_MEMORY_MESH", "SG_MEMORY_PIVOT", "SG_MEMORY_RIG", "SG_MEMORY_RIG_NODES",
    "SG_MEMORY_SHADER", "SG_MEMORY_SHADER_ANIM_MATRIX", "SG_MEMORY_TEXTURE", "SG_MEMORY_VOLUME",
    "SG_MEMORY_ZONE",
};

static const char* const sRendMemoryNames[] = {  ORIG(0x80384370)
    "REND_MEMORY_BLOCK_HEAP", "REND_MEMORY_DISPLAY_LIST", "REND_MEMORY_THUMBNAIL",
    "REND_MEMORY_COLOR_TABLE", "REND_MEMORY_TRANSFER_GRID",
    "REND_MEMORY_PRECOMPILED_COMMAND_LIST", "REND_MEMORY_TEXELS", "REND_MEMORY_CLUT",
};

enum { REND_MEMORY_TEXELS = 6, REND_MEMORY_CLUT = 7 };
enum { MEM_FLAG_0x80 = 0x80 };   // allocation flag, purpose not yet known (likely "MEM2 / GPU visible")

#define MEM2_POOL_END 0x90400000u

// 0x801D4094
void MemInit(void) {
    if (sMemPool == NULL) {
        sMemPool = SysAllocMEM2Block(0x3380000);
        // The heap runs up to the fixed address global_binary.sir is loaded at.
        HeapInit((u8*)gMainHeap, (u8*)sMemPool, MEM2_POOL_END - (u32)(uintptr_t)sMemPool);
    }
}

// 0x801D5638
void CoreInit(void* ctx) {
    (void)ctx;
    Thunk_DVDInit();
    PadInit();
    CameraInit(gCamera);
    fn_801B402C(gInputLock);
}

// 0x801D5674
void CoreShutdown(void* ctx) {
    (void)ctx;
    Audio_Teardown(lbl_8047C7F0);
    Pad_Shutdown();
    fn_80146A78();
}

// 0x801D1504
extern "C" void EngineStartup(void* ctx) {
    if (sMemPool == NULL) MemInit();
    CoreInit(ctx);
}

// 0x801D1538
extern "C" void EngineCleanup(void* ctx) {
    CoreShutdown(ctx);
    SysFreeMEM2Block(sMemPool);
}

// 0x801D1564
static void* SgMemAlloc(u32 size, u32 align, int type, const char* name, u32 extra) {
    char tag[0x108];
    SysSprintf(tag, "%s: %s", sSgMemoryNames[type], name);
    return MemAlloc(size, align, MEM_FLAG_0x80, tag, extra);
}

// 0x801D15DC
static void SgMemFree(void* ptr) {
    if (ptr) MemFree(ptr);
}

// 0x801D15EC
static void* EngineMemAllocTemp(u32 size) {
    return MemAlloc(size, 16, 0, "T*E*M*P", 0);
}

// 0x801D1600
static void* EngineMemRealloc(void* ptr, u32 size) {
    return MemRealloc(ptr, size, 0);
}

// 0x801D1608
static void EngineMemFree(void* ptr) {
    if (ptr) MemFree(ptr);
}

// 0x801D1618
static void* RendMemAlloc(u32 size, u32 align, int type, const char* name, u32 extra) {
    char tag[0x108];
    SysSprintf(tag, "%s: %s", sRendMemoryNames[type], name);
    u32 flags = 0;
    if (gCurrentMemPool >= 0 && (u32)(type - REND_MEMORY_TEXELS) <= 1) flags = MEM_FLAG_0x80;
    return MemAlloc(size, align, flags, tag, extra);
}

// 0x801D16D0
static void RendMemFree(void* ptr) {
    if (ptr) MemFree(ptr);
}

// 0x801D16E0
extern "C" void EngineInit(void) {
    sRendMemCallbacks.alloc     = RendMemAlloc;
    sRendMemCallbacks.free      = RendMemFree;
    sRendMemCallbacks.allocTemp = EngineMemAllocTemp;
    sRendMemCallbacks.realloc   = EngineMemRealloc;
    sRendMemCallbacks.freeAny   = EngineMemFree;
    RendInit(&sRendMemCallbacks);
    gRendInitialized = 1;
    RendSetFlagA(TRUE);

    sSgMemCallbacks.alloc     = SgMemAlloc;
    sSgMemCallbacks.free      = SgMemFree;
    sSgMemCallbacks.allocTemp = EngineMemAllocTemp;
    sSgMemCallbacks.realloc   = EngineMemRealloc;
    sSgMemCallbacks.freeAny   = EngineMemFree;
    FrameFx_Init();
    SgInit(&sSgMemCallbacks);

    gMainView = ViewCreate();
    CameraSetFov(gCamera, 0.9272953f);   // atan(4/3): 53.13 degrees
    gLightFogSettings[0] = 1;                  // via an inlined identity getter (0x8015EC9C)
    SetRenderEnabled(TRUE);
    RendBeginFrame();
    Audio_ResetState();
    if (gUseAltRenderSetup) Rend_ApplyPendingMode();
    else                    fn_8014855C();

    GameStart(gArgc, gArgv);
    RendEndFrame();
}

// 0x801D17FC
extern "C" void EngineShutdown(void) {
    ViewDestroy(gMainView);
    SgShutdown();
    FrameFx_InitSlots();
}

// 0x801D1828
void EngineSetFrameCallback(EngineFrameCallback cb) {
    sFrameCallback = cb;
}

// 0x801D19E8
// Applies a pending suspend/resume request. On resume, renders four cleared frames
// so stale framebuffer contents never reach the screen.
static void EngineApplySuspend(void) {
    if (sEngineSuspended == sEngineSuspendRequest) return;

    if (sEngineSuspendRequest == 1) {
        Rend_SubmitDLAndWaitIdle();
        Rend_WaitIdle();
        RendBeginFrame();
    } else {
        for (int i = 0; i < 4; i++) {
            if (i > 0) RendBeginFrame();
            RendClear(7, 0, 0, 1.0f);
            Rend_ApplyPendingMode();
            Fader_Draw();
            HomeButtonIcon_UpdateFade();
            HomeButtonIcon_Draw();
            RendEndFrame();
        }
    }
    sEngineSuspended = sEngineSuspendRequest;
}

// 0x801D1AA0
static s32 EngineIsSuspended(void) {
    return sEngineSuspended;
}

// 0x801D1AA8
static void EngineSuspendedTick(void) {
    if (sRendRecording) {
        s32 used = DisplayList_BytesWritten(lbl_80401108 + sRendCurDL * 0x94);
        if (used + 0x10C0 > sRendDLFlushedEnd) Rend_NextDisplayList();
    }
}

// 0x801D1BAC
static f32 WorldGetField0C(const u8* world) {
    return *(const f32*)(world + 0xC);
}

// 0x801D1BB4
static void EngineRunFrameCallback(void) {
    if (sFrameCallback) sFrameCallback();
}

// 0x801D1838
extern "C" void EngineFrame(void) {
    if (!gRendFrameOpen) TextureCopyJob_Step();
    EngineApplySuspend();

    if (!EngineIsSuspended()) {
        RendBeginFrame();
        CameraUpdate(gCamera);

        if (gWorldState[0xF5]) {
            if (Camera_GetCurrent()) {
                fn_800446BC(gCamera, 0);
                CameraStack_Pop(gMainView);
            }
            Camera_Refresh();
            Game_FrameUpdate();
            View_PushCamera(gMainView);
            CameraStack_Pop(gMainView);
        } else {
            if (Camera_GetCurrent()) {
                fn_800446BC(gCamera, 0);
                CameraStack_Pop(gMainView);
            }
            Camera_Refresh();
            Game_FrameUpdate();
        }

        CameraEndFrame(gCamera);

        u8 frameState[0x1B0];
        fn_801D1BCC(frameState, gMainView);
        if (!EngineGetGameSettings()->skipDebugOverlay) {
            fn_8018CD70(fn_8013F38C(), 1);
            fn_8018CD70(fn_8013F38C(), 2);
        }
        if (Camera_GetCurrent()) CameraStack_Pop(gMainView);
        fn_801D2388(gMainView, frameState);
        View_PushCamera(gMainView);

        if (sPendingWorldReset) {
            ParticleEffects_DrawSorted(gParticleEffectMgr, 0);
            WorldGetField0C(gWorldState);   // result unused
            TrailSystem_DrawAll(gEffectEntryList);
            EffectTable_Draw(gEffectTable);
            sPendingWorldReset = 0;
        }

        EngineRunFrameCallback();
        DebugDrawStats();
        Rend_ApplyPendingMode();
        Fader_Draw();
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
    } else {
        Game_FrameUpdate();
        EngineRunFrameCallback();
        EngineSuspendedTick();
    }

    FrameCallbacks_RunAll();
    InputRebuildPadWords();
}

// 0x801D2B44
GameSettings* EngineGetGameSettings(void) {
    return sGameSettings;
}

// 0x801D2B4C
void EngineSetGameSettings(GameSettings* settings) {
    sGameSettings = settings;
}
