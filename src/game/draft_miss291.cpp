// Game mode 0/2/4/8 update, movie hand-off command queue and a UI element state machine.
#include <string.h>

#include "types.h"
#include "engine/engine.h"
#include "game/game.h"

extern "C" {
void  RendClear(int flags, int a, int b, f32 depth);               // 0x801534F0
void  View_PushCamera(void*);                                          // 0x8016FB20
void  CameraStack_Pop(void*);                                          // 0x80170044
void  MemStats_Reset(void*);                                          // 0x801B42B4
void  fn_801B420C(void*);                                          // 0x801B420C
f32   TimerReset(u8* timer);                                       // 0x80142744
s32   LoadingScreenTick(int, f32);                                 // 0x8000E254
s32   GameSession_Start(void* p);                                        // 0x80007D68
void  GameSession_Shutdown(void* p);                                        // 0x80008298
void  fn_80122B9C(u8* p, s32 v);                                   // 0x80122B9C
void* ScreenSetsCurrent(void* sets);                               // 0x8018D1E4
void* ScreenSetGetStrings(void* set);                              // 0x80198E20
void* ScreenSetFindWidget(void* set, u32 hash);                    // 0x80198E34

void  UIEngine_ShowCursor(void* sets, s32 a);                              // 0x8018DBB8
BOOL  ZoneIsLoaded(void* world, s32 zone);                         // 0x8012F408
void  UpdateZoneEntities(s32 zone);                                // 0x800108B8
void  EngineRequestSuspend(int on);                                // 0x801D1830
void  fn_80121254(void*);                                          // 0x80121254
void  SysRequestExit(int mode);                                    // 0x80142DE8
void  Fader_Update(f32 dt);                                         // 0x801D5F98

extern u8  lbl_805FAEC9;      // 0x805FAEC9
extern u8  lbl_805FAEB0[];    // 0x805FAEB0
extern u32 lbl_805FAEB8;      // 0x805FAEB8 (pad channel)
extern f32 gFrameTime;      // 0x805FB918 (frame time step)
extern f32 gEventMgrTimeStep;      // 0x805FB91C
extern f32 lbl_805FC698;      // 0x805FC698
extern f32 lbl_805FC69C;      // 0x805FC69C
extern f32 lbl_805FC6A0;      // 0x805FC6A0
extern f32 lbl_805FC6A4;      // 0x805FC6A4

}

struct GameSession;
void GameSessionUpdate(GameSession* s, f32 a, f32 dt);   // 0x80008544
void GameUpdateModeTransition(void);                      // 0x8000D148
extern u8  gScriptCtx[];                 // 0x803C4298
extern u8  gInputLock[];               // 0x8047C7D8
extern u8  gWorldState[];                // 0x803E6D00
extern "C++" void* gScreenSets;          // 0x805FB654
struct View;
extern "C" View* gMainView;        // 0x805FB75C
class LoadingAnim;
extern "C++" LoadingAnim* gLoadingAnim;         // 0x805FAECC
extern "C++" u8    gLoadingActive;       // 0x805FAEC8
extern "C" u8    gLoadingTimer[8];     // 0x805FAEC0
extern "C++" u8    lbl_805F81BC;         // 0x805F81BC
extern "C++" s32   gLastSysEvent;        // 0x805FAEAC

static const u32 kHashLoading = 0x6825C6AEu;   // "Loading"

typedef void (*VFnI)(u8*, s32);

// Calls slot 0x2c / 0x30 of the secondary vtable at +0x138 of an element.

extern "C" {

// ---------------------------------------------------------------- 0x8000B340

// ---------------------------------------------------------------- 0x8000D3AC

static void DrawWorldScene(void) {
    RendClear(7, 0, 0, lbl_805FC698);
    View_PushCamera(gMainView);
    MemStats_Reset(gInputLock);
    fn_801B420C(gInputLock);
    CameraStack_Pop(gMainView);
}

// Mode 0 sub-state 3 / 5 tail: when a movie is queued, request the next mode (3).
static void RequestModeAfterMovie(void) {
    BOOL empty = TRUE;
    if (gMovieQueue.head >= 0 && gMovieQueue.tail >= 0) empty = FALSE;
    if (empty) return;
    if (gNextGameMode == NEXT_MODE_LOCKED) return;
    if (EngineGetGameSettings()->field_0x38 == 1) gNextGameMode = 3;
    else                                          gNextGameMode = 3;
}

// 0x8000D3AC
// Per-frame body of the game-mode update for modes 0 (script/session run), 2 and 8 (loading
// screen), 4 (world draw).
void Game_UpdateMode(void) {
    lbl_805F81BC = 1;
    GameUpdateModeTransition();
    switch (gGameMode) {
    case 0: {
        ModeState* st = &sModeTable[gGameMode];
        switch (st->sub) {
        case 0:
            DrawWorldScene();
            break;
        case 1:
            lbl_805F81BC = 0;
            TimerReset(gLoadingTimer);
            gLoadingActive = 1;
            if (LoadingScreenTick(0, lbl_805FC698) == 0) {
                GameSession_Start(gScriptCtx);
                fn_80122B9C(gScriptCtx + 0x20, lbl_805FAEB8);
                st = &sModeTable[gGameMode];
                st->unkC &= ~2;
                st->sub = 3;
            }
            break;
        case 2:
            lbl_805F81BC = 0;
            TimerReset(gLoadingTimer);
            gLoadingActive = 1;
            if (LoadingScreenTick(0, lbl_805FC698) == 0) sModeTable[gGameMode].sub = 3;
            break;
        case 3: {
            lbl_805F81BC = 0;
            void* set = ScreenSetsCurrent(gScreenSets);
            BOOL show = TRUE;
            if (set) {
                void* strings = ScreenSetGetStrings(set);
                void* w = ScreenSetFindWidget(set, kHashLoading);
                if (w && strings != w) show = FALSE;
            }
            u8* sets = (u8*)gScreenSets;
            if (*(u8**)(sets + 0x7c) != NULL && show) {
                lbl_805FAEC9 = (*(u32*)(*(u8**)(sets + 0x7c) + 0x64) & 2) == 0;
                UIEngine_ShowCursor(sets, 0);
            }
            if (gLoadingActive == 0) {
                TimerReset(gLoadingTimer);
                gLoadingActive = 1;
                LoadingScreenTick(0, lbl_805FC698);
            } else {
                LoadingScreenTick(0, lbl_805FC69C);
            }
            GameSessionUpdate((GameSession*)gScriptCtx, gEventMgrTimeStep, gFrameTime);
            u32 flags = sModeTable[gGameMode].unkC;
            if (flags & 2) {
                sets = (u8*)gScreenSets;
                if (*(u8**)(sets + 0x7c) != NULL && lbl_805FAEC9 == 0) UIEngine_ShowCursor(sets, 1);
                LoadingScreenTick(0, lbl_805FC6A0);
                void* anim = gLoadingAnim;
                if (anim) (*(VFnI*)(*(u8**)anim + 8))((u8*)anim, 1);   // delete
                gLoadingAnim = NULL;
                EngineRequestSuspend(0);
                st = &sModeTable[gGameMode];
                st->sub = 5;
                st->unkC &= ~6;
                UpdateZoneEntities(0);
                for (s32 z = 1; z <= *(s32*)(*(u8**)gWorldState + 4); z++) {
                    if (ZoneIsLoaded(gWorldState, z)) UpdateZoneEntities(z);
                }
            } else if (flags & 4) {
                EngineRequestSuspend(0);
            } else {
                RequestModeAfterMovie();
            }
            break;
        }
        case 5:
            if (*(s32*)(gScriptCtx + 0x18) == 4) LoadingScreenTick(0, lbl_805FC698);
            else                                 gLoadingActive = 0;
            GameSessionUpdate((GameSession*)gScriptCtx, gEventMgrTimeStep, gFrameTime);
            RequestModeAfterMovie();
            break;
        case 6:
            if (LoadingScreenTick(0, lbl_805FC6A4) == 0) {
                st = &sModeTable[gGameMode];
                st->unkC &= ~2;
                st->sub = 3;
            }
            break;
        case 7:
            st->request = 8;
            RendClear(7, 0, 0, lbl_805FC698);
            break;
        case 8:
            fn_80121254(lbl_805FAEB0);
            GameSessionUpdate((GameSession*)gScriptCtx, gEventMgrTimeStep, gFrameTime);
            break;
        case 9:
            RendClear(7, 0, 0, lbl_805FC698);
            GameSession_Shutdown(gScriptCtx);
            sModeTable[gGameMode].sub = 0;
            break;
        }
        break;
    }
    case 8:
        if (sModeTable[gGameMode].sub == 1) {
            EngineRequestSuspend(1);
            RendClear(7, 0, 0, lbl_805FC698);
            sModeTable[8].request = 5;
            SysRequestExit(gLastSysEvent);
        }
        // fall through
    case 2:
        Fader_Update(gFrameTime);
        gLoadingActive = 1;
        LoadingScreenTick(0, lbl_805FC69C);
        break;
    case 4:
        DrawWorldScene();
        break;
    default:
        break;
    }
}

// ---------------------------------------------------------------- 0x8002A158 / 0x8002A31C

}  // extern "C"
