// Game start-up / shutdown of the world systems (0x8000xxxx) and the skull puzzle texture table lookup.
// fn_80009BE0 (inlined GX FIFO writes plus dead code) was not decompiled.
#include "types.h"

extern "C" {

s32   LoadingScreenTick(int, f32);                            // 0x8000E254
void* MemAllocDefault(u32 size);                              // 0x801D4650

s32 EffectEntry_AssignBuffer(u8* arg0);                                     // 0x80007C20 (event callback)
void  GameDbRestorePointer(void);                                      // 0x80052384
u8* GameCamera_Construct(u8* p);                                     // 0x800DB9A4
void VoiceIdTable_Init(s32 arg5);                                      // 0x80109A20

void  PropBlasts_Init(void);                                      // 0x80122220
void  fn_80122B98(u8* p);                                     // 0x80122B98

void  RumbleInit(void);                                      // 0x801B27F4

void  MotionRecognizers_Init(void);                                      // 0x801B313C

void* NodePoolHolder_Init(void* obj);                                 // 0x801BA3C4

void  EffectEntryBuffers_Reset(void);                                      // 0x801BC870
void  fn_801BD97C(u8* p);                                     // 0x801BD97C
void  ResetListBuffers(u8* p);                                     // 0x801C383C
void  ParticleLibrary_Init(u8* p);                                     // 0x801C767C
void  ParticleEffectMgr_CreatePools(u8* p, void* a, u32 aSize, void* b, u32 bSize, void* c, u32 cSize);  // 0x801C76FC

void  LineStrips_Reset(u8* p);                                     // 0x801E27D0
void  TaskTable_Init(u8* pool);                                  // 0x801E74AC

void  LevelStartHook_Run(void);                                      // 0x801EB6E0
void  fn_801EB908(u8* p, u8* src);                            // 0x801EB908
void  NodePool_ForEachFree(u8* a, void* fn, u8* entry);                // 0x801EBC74

extern u8   gGameSession[];         // 0x803C2A00

extern u8   gScriptCtx[];         // 0x803C4298 (+4 and +8: objects with vtables)
extern u8   gParticleEffectMgr[];         // 0x8047C760 (effect manager)
extern u8   gEffectEntryList[];         // 0x8047C790
extern u8   gEffectTable[];         // 0x8047C7AC

extern "C" s32  gCurrentMemPool;           // 0x805F95F8
extern u8   gLineStrips[];         // 0x805FB8A8
extern void* lbl_805FB6D0;          // 0x805FB6D0
extern u8*  gTaskTable;           // 0x805FB8D8 (effect pool)
extern f32  lbl_805FC630;           // 0x805FC630 (0.0f)
extern f32  lbl_805FC634;           // 0x805FC634 (-1.0f)
extern f32  lbl_805FC638;           // 0x805FC638 (0.1f)
}

extern "C++" u8 gParticleLibrary[];     // 0x8047C730 (combat results state)

extern "C" {

// 0x80007D68
// Start of a game session: clears the loading state, allocates the pools and manager objects
// (ticking the loading screen between steps), links the screen-set / effect lists back to their
// owners and drains the event queue. Returns 0 if already started, else 1.
s32 GameSession_Start(void* p) {
    u8* a = (u8*)p;
    u8* g = gGameSession;
    s32 flags = *(s32*)(a + 0x3C);
    if (flags & 1) return 0;
    *(s32*)(a + 0x3C) = flags & ~0x182;
    LoadingScreenTick(0, lbl_805FC638);

    *(f32*)(a + 0x140) = lbl_805FC630;
    *(s32*)(a + 0x148) = 0;
    *(s32*)(a + 0x14C) = 0;
    *(s32*)(a + 0x150) = 0;
    *(s32*)(a + 0x154) = 0;
    *(s32*)(a + 0x158) = 0;
    *(s32*)(a + 0x15C) = 0;
    *(f32*)(a + 0x160) = lbl_805FC634;
    *(f32*)(a + 0x164) = lbl_805FC630;
    LoadingScreenTick(0, lbl_805FC638);
    LoadingScreenTick(0, lbl_805FC638);
    LoadingScreenTick(0, lbl_805FC638);
    VoiceIdTable_Init(0);  // arg is the caller's leftover r5

    // 16 records of 0xF4 bytes: pointer table at +0x1600, in-use flags at +0x1640
    *(u8**)(g + 0x1600) = (u8*)MemAllocDefault(0xF40);
    for (s32 i = 0; i < 16; i++) {
        *(s32*)(g + 0x1640 + i * 4) = 1;
        *(u8**)(g + 0x1600 + i * 4) = *(u8**)(g + 0x1600) + i * 0xF4;
    }
    LoadingScreenTick(0, lbl_805FC638);

    u8* obj = (u8*)MemAllocDefault(0x2C4);
    *(u8**)(gScriptCtx + 0x8) = obj;
    if (obj != NULL) GameCamera_Construct(obj);
    *(u8**)(gScriptCtx + 0x4) = *(u8**)(gScriptCtx + 0x8);

    void* ev = MemAllocDefault(4);
    lbl_805FB6D0 = ev;
    if (ev != NULL) NodePoolHolder_Init(ev);
    LoadingScreenTick(0, lbl_805FC638);
    PropBlasts_Init();
    LoadingScreenTick(0, lbl_805FC638);
    LineStrips_Reset(gLineStrips);
    LoadingScreenTick(0, lbl_805FC638);
    LoadingScreenTick(0, lbl_805FC634);
    ParticleLibrary_Init(gParticleLibrary);
    LoadingScreenTick(0, lbl_805FC638);

    *(void**)(a + 0xC)  = MemAllocDefault(0x158000);
    *(void**)(a + 0x10) = MemAllocDefault(0x20000);
    *(void**)(a + 0x14) = MemAllocDefault(0x6800);
    LoadingScreenTick(0, lbl_805FC638);
    ParticleEffectMgr_CreatePools(gParticleEffectMgr, *(void**)(a + 0xC), 0x158000, *(void**)(a + 0x10), 0x20000,
                *(void**)(a + 0x14), 0x6800);
    *(u8**)(gParticleEffectMgr + 0x1C) = gParticleLibrary;
    LoadingScreenTick(0, lbl_805FC638);
    fn_801BD97C(gEffectEntryList);
    ResetListBuffers(gEffectTable);
    LoadingScreenTick(0, lbl_805FC638);

    u8* src = g + 0x20;
    *(s32*)(gEffectEntryList + 0x10) = *(s32*)(src + 0x830);
    *(s32*)(gEffectEntryList + 0xC)  = *(s32*)(src + 0x82C);
    *(u8*)(gEffectEntryList + 0x14)  = *(u8*)(src + 0x834);
    *(s32*)(gEffectTable + 0x1C) = *(s32*)(src + 0x83C);
    *(s32*)(gEffectTable + 0x18) = *(s32*)(src + 0x838);
    *(u8*)(gEffectTable + 0x20)  = *(u8*)(src + 0x840);

    // point each 0x80-byte entry back at its owner and register its two resources
    for (s32 i = 0; i < *(s32*)(gEffectTable + 0x18); i++) {
        u8* e = *(u8**)(gEffectTable + 0x1C) + i * 0x80;
        *(u8**)(e + 0x6C) = gEffectTable;
        if (*(u8**)(e + 0x7C) != NULL) fn_801EB908(*(u8**)(e + 0x7C), *(u8**)(*(u8**)(e + 0x6C) + 0x14));
        if (*(u8**)(e + 0x78) != NULL) fn_801EB908(*(u8**)(e + 0x78), *(u8**)(*(u8**)(e + 0x6C) + 0x10));
    }
    // same for the 0x70-byte entries of the second manager
    for (s32 i = 0; i < *(s32*)(gEffectEntryList + 0xC); i++) {
        u8* e = *(u8**)(gEffectEntryList + 0x10) + i * 0x70;
        *(u8**)(e + 0x64) = gEffectEntryList;
        if (*(u8**)(e + 0x68) != NULL) fn_801EB908(*(u8**)(e + 0x68), *(u8**)(*(u8**)(e + 0x64) + 0x4));
    }
    // 0x1F4-byte result entries point back at the results state
    for (s32 i = 0; i < *(s32*)gParticleLibrary; i++) {
        *(u8**)(*(u8**)(gParticleLibrary + 0x4) + i * 0x1F4 + 0x1DC) = gParticleLibrary;
    }
    LoadingScreenTick(0, lbl_805FC638);
    LoadingScreenTick(0, lbl_805FC638);
    EffectEntryBuffers_Reset();
    NodePool_ForEachFree(*(u8**)(gEffectEntryList + 0x4), (void*)EffectEntry_AssignBuffer, NULL);

    // drain the ring queue (head +0x5C, tail +0x60, capacity +0x64)
    *(s32*)(a + 0x50) = 0;
    while (!(*(s32*)(a + 0x5C) < 0 || *(s32*)(a + 0x60) < 0)) {
        s32 head = *(s32*)(a + 0x5C);
        if (*(s32*)(a + 0x60) == head) {
            *(s32*)(a + 0x60) = -1;
            *(s32*)(a + 0x5C) = -1;
        } else {
            *(s32*)(a + 0x5C) = (head + 1) % *(s32*)(a + 0x64);
        }
    }
    fn_80122B98(a + 0x20);
    *(u32*)(a + 0x3C) = (*(u32*)(a + 0x3C) & ~8u) | 1;
    LoadingScreenTick(0, lbl_805FC638);
    LevelStartHook_Run();
    *(u8*)(a + 0x1C) = *(u8*)(a + 0x1D);
    *(u8*)(a + 0x1D) = 0;
    *(s32*)(a + 0x18) = 1;
    LoadingScreenTick(0, lbl_805FC638);

    gCurrentMemPool = -1;
    gTaskTable = (u8*)MemAllocDefault(0x8384);
    TaskTable_Init(gTaskTable);
    RumbleInit();
    MotionRecognizers_Init();
    GameDbRestorePointer();
    return 1;
}

}  // extern "C"
