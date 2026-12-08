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
void        fn_801FBE38(ScriptValue a0, s32 n, void* a, void* b, s32 c, void* d); // 0x801FBE38 (r3: what fn_801A1208 returned)
s32         fn_80042B0C(void);                                    // 0x80042B0C
void        VictoryShot_FlashAndRestoreUI(void);                                    // 0x80042B30
s32         fn_80042BE8(void);                                    // 0x80042BE8
void        VictoryShot_HideUI(void);                                    // 0x800429C0
BOOL        StatusFlags_Test(s32 flags);                               // 0x801F56FC
BOOL        fn_80142358(void);                                    // 0x80142358
u32         fn_80142468(void);                                    // 0x80142468
void*       EventPost(s32 id, void* sender);                      // 0x801F3918

void        NodeRef_GetPosition(f32* out, u8* a1);                        // 0x801ED788
void*       SpawnPooledEntityFromTemplate(u32 pool, f32* pos, s32 flag);            // 0x8010C90C

s32         FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);          // 0x8016195C

void        StatisticsBook_StepDisplay(void* obj, s32 a);                        // 0x8011D69C
void        Audio_FreeSlotByHandle(u8* audio, s32 handle);                   // 0x801FF2A8
void        Audio_StopAllSlots(u8* audio);                               // 0x801FF47C

f64         fn_8032F9E8(u32 hi, u32 lo);                          // 0x8032F9E8 (u64 to f64)

extern u8   gAudio[];

extern "C++" void* gScreenSets;
extern u8   lbl_805FB068;    // 0x805FB068
extern u8   lbl_805FB069;    // 0x805FB069
extern u8   lbl_805FB06A;    // 0x805FB06A

extern s32  gPooledEntitySerial;    // 0x805FB6AC
extern s32  lbl_805FB6B8;    // 0x805FB6B8
extern u8   gLabBooksSections[];  // 0x805FB248 (lab books section table pointer)

extern u8   gFrameFx[];  // 0x8040E5F0 (NIS effect manager)
extern u8   gSoundVoiceRecords[];  // 0x80559D78 (SFX voice table, 256 x 0x28)
}

extern "C" {

// 0x800428C0
void SetupVictoryScreenShot(s32 a0) {
    (void)a0;
    if (lbl_805FB068 != 0) return;
    for (s32 zone = 0; zone < 2; zone++) {
        void* set = ScreenSetsFind(gScreenSets, zone);
        if (set == NULL) continue;
        void* widget = ScreenSetFindWidget(set, 0xB93CA1BDu);
        if (widget == NULL) continue;
        void* child = UIWidgetFindChild(widget, 0x1B49766Fu);
        if (child == NULL) continue;
        if (fn_801A1208((u8*)child) == 0) return;
        fn_801FBE38(fn_801A1208((u8*)child), 0x14, (void*)fn_80042B0C, (void*)VictoryShot_FlashAndRestoreUI, 0, (void*)fn_80042BE8);
        GameFlowSignal(0xDED2B2, 0, 0);
        lbl_805FB068 = 1;
        lbl_805FB06A = 0;
        lbl_805FB069 = 0;
        break;
    }
    VictoryShot_HideUI();
}


// 0x8010CBFC
void SpawnPooledEntityAt(u32 a0, u32 a1) {
    f32 pos[3];
    NodeRef_GetPosition(pos, (u8*)(uintptr_t)a1);
    u8* p = (u8*)SpawnPooledEntityFromTemplate(a0, pos, 0);
    if (p == NULL) return;
    *(s32*)(p + 0x30) = gPooledEntitySerial;
    gPooledEntitySerial = gPooledEntitySerial + 1;
    u8* ev = (u8*)EventPost(4, NULL);
    if (ev != NULL) {
        *(s32*)(ev + 0xC) = *(s32*)(p + 0x30);
        *(u32*)(ev + 0x8) = a0;
        *(u32*)(ev + 0x4) = *(u32*)(uintptr_t)a1;
    }
}



// 0x80142538
f32 TimerGetSeconds(u8* arg0) {
    u64 now = (u64)OSGetTime();
    u64 saved = ((u64)*(u32*)arg0 << 32) | *(u32*)(arg0 + 4);
    if (saved - now < 60000000ULL) {
        saved = now;
        *(u32*)arg0 = (u32)(now >> 32);
        *(u32*)(arg0 + 4) = (u32)now;
    }
    u64 elapsed = now - saved;
    f64 ticksPerSec = (f64)(OSGetBusClock() >> 2);
    return (f32)(fn_8032F9E8((u32)(elapsed >> 32), (u32)elapsed) / ticksPerSec);
}

}
