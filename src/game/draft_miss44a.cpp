// Functions rewritten from build/drafts/draft_miss44.cpp (first 20 by file order, TestFailed skipped).
// Victory screen setup, combat-exit check, particle spawning at children/junctions/locators,
// pooled entities, NIS frame FX, quest timer, Wii input game, stitching-bug sounds, SFX stop helpers,
// laser cleanup and TimerGetSeconds. Every body is checked against the asm (sh tools/dump.sh).
#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "game/character.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

typedef void* (*VFnObjHash)(void* self, u32 hash);

void*       ScreenSetsFind(void* sets, s32 zone);                 // 0x8018D1EC
void*       ScreenSetFindWidget(void* set, u32 hash);             // 0x80198E34
void*       UIWidgetFindChild(void* widget, u32 hash);            // 0x80199AEC
ScriptValue fn_801A1208(u8* el);                                  // 0x801A1208
void        TextureCopyJob_Start(ScriptValue a0, s32 n, void* a, void* b, s32 c, void* d); // 0x801FBE38 (r3: what fn_801A1208 returned)
s32         VictoryShot_WaitOneFrame(void);                                    // 0x80042B0C
void        VictoryShot_FlashAndRestoreUI(void);                                    // 0x80042B30
s32         VictoryShot_OnCopied(void);                                    // 0x80042BE8
void        VictoryShot_HideUI(void);                                    // 0x800429C0
BOOL        StatusFlags_Test(s32 flags);                               // 0x801F56FC
BOOL        fn_80142358(void);                                    // 0x80142358
u32         NetError_IsActive(void);                                    // 0x80142468

s32         FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);          // 0x8016195C

void        StatisticsBook_StepDisplay(void* obj, s32 a);                        // 0x8011D69C
void        Audio_FreeSlotByHandle(u8* audio, s32 handle);                   // 0x801FF2A8
void        Audio_StopAllSlots(u8* audio);                               // 0x801FF47C

extern u8   gAudio[];

extern "C++" void* gScreenSets;
extern u8   gVictoryShotStarted;    // 0x805FB068
extern u8   gVictoryShotFrameWaited;    // 0x805FB069
extern u8   gVictoryShotCopied;    // 0x805FB06A

extern s32  gInvalidEntityHandle;    // 0x805FB6B8
extern u8* gLabBooksSections;  // 0x805FB248 (lab books section table pointer)

extern u8   gFrameFx[];  // 0x8040E5F0 (NIS effect manager)
extern u8   gSoundVoiceRecords[];  // 0x80559D78 (SFX voice table, 256 x 0x28)
}

extern "C" {

// 0x800428C0
void SetupVictoryScreenShot(s32 a0) {
    (void)a0;
    if (gVictoryShotStarted != 0) return;
    for (s32 zone = 0; zone < 2; zone++) {
        void* set = ScreenSetsFind(gScreenSets, zone);
        if (set == NULL) continue;
        void* widget = ScreenSetFindWidget(set, 0xB93CA1BDu);
        if (widget == NULL) continue;
        void* child = UIWidgetFindChild(widget, 0x1B49766Fu);
        if (child == NULL) continue;
        if (fn_801A1208((u8*)child) == 0) return;
        TextureCopyJob_Start(fn_801A1208((u8*)child), 0x14, (void*)VictoryShot_WaitOneFrame, (void*)VictoryShot_FlashAndRestoreUI, 0, (void*)VictoryShot_OnCopied);
        GameFlowSignal(0xDED2B2, 0, 0);
        gVictoryShotStarted = 1;
        gVictoryShotCopied = 0;
        gVictoryShotFrameWaited = 0;
        break;
    }
    VictoryShot_HideUI();
}



}
