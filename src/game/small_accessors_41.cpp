// Round 25 of leaves: more small named accessors and setters (rend/video cells, battle listeners, catch minigame,
// save and reward cells, round and effect records). The globals keep their lbl_ names.
#include "types.h"

struct RendVideo;

extern "C" void DebugMenu_FormatLabel(u8*, char*);

extern "C" s32  CharacterPlayLimbAnim(void*, char*, s32, s32);

extern "C" void PathAdvanceWaypoint(u8**);

extern "C" void MEMFreeToAllocator(u8*, void*);
extern "C" void RendQueue_SetRetraceRate(u8*, s32);
extern "C" void RendQueue_SetScreenOn(u8*, s32);

extern s32 lbl_805FB448;
extern s32 gFrameStartCallback;
extern s32 gCanRenderCallback;
extern s32 gFrameBufferHeight;
extern s32 gFrameBufferWidth;
extern s32 sEngineSuspendRequest;
extern u8* gGlobalSettings;
extern u8* gSirInvalidHandle;
extern s32 gWorldLockFlag;

extern u8 lbl_805FBBD9;

extern u8* gBattle;
extern u8 lbl_805F86F8[];

extern "C" u8 gSysMEM2Allocator[];
extern s32 gRendThreadState;

// Rend and video cells.
// 0x80142460
extern "C" s32 AlertGetTimer(void) { return lbl_805FB448; }

// 0x8014DD74
extern "C" void RendSetCallbackA(s32 a3) { gFrameStartCallback = a3; }

// 0x8014DD7C
extern "C" void RendSetCallbackB(s32 a3) { gCanRenderCallback = a3; }

// 0x8015DE24
extern "C" s32 VideoIsPal50(RendVideo*) { return gFrameBufferHeight == 0x208; }

// 0x8015DE48
extern "C" s32 VideoGetWidth(RendVideo*) { return gFrameBufferWidth; }

// 0x8015DE50
extern "C" s32 VideoGetHeight(RendVideo*) { return gFrameBufferHeight; }

// 0x80148540
extern "C" void RendDefaultFree(u8* a3) { MEMFreeToAllocator(gSysMEM2Allocator, a3); }

// 0x8015124C
extern "C" void RendSetFlagA(s32 a3) { RendQueue_SetRetraceRate((u8*)&gRendThreadState, a3); }

// 0x80151258
extern "C" void SetRenderEnabled(s32 a3) { RendQueue_SetScreenOn((u8*)&gRendThreadState, a3); }

// Engine cells.
// 0x801D1830
extern "C" void EngineRequestSuspend(s32 a3) { sEngineSuspendRequest = a3; }

// 0x801D2BF8
extern "C" u8* GetGlobalSettings(void) { return gGlobalSettings; }

// 0x801E6EB0
extern "C" u8* IdPoolNext(void*) { return gSirInvalidHandle; }

// 0x801F5384
extern "C" void ScopedLockCtor(u8* a3) {
    if (gWorldLockFlag != 0) {
        *(s32*)a3 = 1;
        return;
    }
    gWorldLockFlag = 1;
    *(s32*)a3 = 0;
}

// 0x80220A24
extern "C" s32 IsOnlineBattle(void) { return lbl_805FBBD9; }

// 0x80043800
extern "C" void CombatOMatic_OwnerNameText(u8* a3) {
    u8* o = *(u8**)(a3 + 0xD4);
    u8* who = *(u8**)(gBattle + *(s32*)(o + 4) * 4 + 0xA00);
    DebugMenu_FormatLabel(a3, (char*)(*(u8**)(who + 0x20) + 0xC));
}

// 0x8004D2B8
extern "C" void CharacterSetInCombat(u8* a3, s32) { CharacterPlayLimbAnim(a3, (char*)lbl_805F86F8, 1, 1); }  // lint:ok CharacterPlayLimbAnim is fn_8004D3F8 in the asm

// 0x800D6A00
extern "C" void PathReverse(u8* a3) {  // lint:ok PathAdvanceWaypoint is fn_800D6A24 in the asm
    u8* p = *(u8**)a3;
    p[4] = p[4] == 0;
    PathAdvanceWaypoint((u8**)a3);
}

// 0x801B70E8
extern "C" u32 EntityIsFrozen(u8* a3) { return (*(u32*)(*(u8**)(a3 + 4) + 0x2C) >> 7) & 1; }

// 0x8019F3AC
extern "C" u8* UITextGetString(u8* a3) { return *(u8**)(a3 + 0x170); }

// 0x801AC164
extern "C" u8* AnimSetGetClip(u8* a3, s32 a4) {
    if (a4 < 0) return 0;
    return *(u8**)(a3 + 0xC) + a4 * 0x44;
}

// 0x801D8ACC
extern "C" void CameraSetFov(u8* a3, f32 f1) { *(f32*)(a3 + 0xAC) = f1; }

// 0x80169838
extern "C" u8* ParticleSystemFirst(u8* a3) {
    u8* n = *(u8**)(a3 + 0x10);
    return n ? n - 0x10 : 0;
}

// 0x80214F48
extern "C" s32 RoundGetAttacker(u8* a3) { return *(s32*)(a3 + 0x7C); }

// 0x802152B4
extern "C" void RoundNoteAbility(u8* a3, s32 a4, s32 a5, s32 a6) { *(s32*)(a3 + a4 * 0x14 + a5 * 4 + 0x80) = a6; }

// 0x8021DA80
extern "C" void PartSetDefect(u8* a3, s32 a4) { *(s32*)(a3 + 4) = a4; }

// 0x8021DA88
extern "C" void PartSetEnhancement(u8* a3, s32 a4) { *(s32*)(a3 + 8) = a4; }

// 0x8021EF68
extern "C" s32 PartGetCurrentHealth(u8* a3) { return *(s32*)(a3 + 0x28); }
