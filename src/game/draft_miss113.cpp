// Missing functions batch 113: lab-book slider setters, candidate scoring, combat action
// selection and results screen, lightning between locators, conversation outro, per-frame
// game update and controller polling, save file open.
#include <string.h>

#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFn0)(u8*);

typedef void (*VFnF)(u8*, f32);
typedef u8* (*VFnP)(u8*);
typedef u8* (*HashMethod)(u8* self, u32 hash);

extern "C" {

void* ScreenSetFindWidget(void* set, u32 hash);                  // 0x80198E34

void* ScreenSetsCurrent(void* sets);                             // 0x8018D1E4

int SysSprintf(char* buf, const char* fmt, ...);                 // 0x80142EFC

void TextureRelease(void* tex);                                  // 0x80184028

s32 WorldGetPhase(void* world);                                  // 0x800D83A8

s32  Game_AdjustPauseCounter(u8* ctx, s32 a, s32 b, s32 c);                 // 0x8000AF80
void fn_8000B880(u8* ctx, s32 state);                            // 0x8000B880
u32 ScriptCtx_IsPauseRequested(u8* ctx);                                        // 0x8000B888
u32 fn_8000B894(u8* ctx);                                        // 0x8000B894
u32 fn_8000B8B8(u8* ctx);                                        // 0x8000B8B8
s32 fn_8000B8CC(u8* ctx);                                        // 0x8000B8CC
void ScriptCtx_ClearPauseRequest(u8* ctx);                                       // 0x8000B948
void ScriptCtx_ClearResumeRequest(u8* ctx);                                       // 0x8000B97C
void fn_8000B98C(u8* ctx);                                       // 0x8000B98C
void ControllerPrompt_Update(u8* ctx);                                       // 0x8000BD88
void fn_8000C17C(u8* ctx);                                       // 0x8000C17C
void Game_UpdateMode(void);                                          // 0x8000D3AC

u8* Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);                      // 0x8004EDD0
u8* fn_800E5684(u8* p);                                          // 0x800E5684
void* World_FindEntityType16(void);                                         // 0x800E60BC
void fn_8012649C(void);                                          // 0x8012649C
void EventTargetList_FireNext(void);                                          // 0x80126808
void Matchup_UpdateTimers(void);                                          // 0x8013F160
void OptionsScreen_Update(void);                                          // 0x80140D3C
s32 PadChannelState_Get(s32 chan);                                       // 0x801481FC
void Rend_NextDisplayList(void);                                          // 0x8014DE68
s32 DisplayList_BytesWritten(void* p);                                        // 0x8015BA30
s32 UIEngine_Update(u8* sets, f32 dt);                            // 0x8018CA38
void UIEngine_ShowCursor(void* sets, s32 a);                             // 0x8018DBB8
s32 UIScreenSet_RemoveWidget(void* set, void* widget);                       // 0x80198A8C
BOOL ScreenSet_HasScreen(void* set, void* w);                            // 0x80198C34

void fn_801B9C94(u8* mgr);                                       // 0x801B9C94
void fn_801B9CA8(u8* mgr);                                       // 0x801B9CA8
void EventMgrFilterQueue(void* mgr, BOOL (*cb)(void**));                 // 0x801B9CBC
void EventMgrRestoreQueue(u8* mgr);                                       // 0x801B9DD0
u8* FSMState_FindTransition(u8* node, s32 id);                               // 0x801BC1C0
void AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                         // 0x801E4918
void SirLoader_Update(u8* obj, s32 a, f32 t);                         // 0x801E5C3C

void PlayTimeStopwatch_Update(void);                                          // 0x801F0564
void Net_PumpPackets(void);                                          // 0x801F357C
void Net_SubmitCurrentPacket(void);                                          // 0x801F3BB8
void Net_FlushPackets(void);                                          // 0x801F401C
s32 Net_HasCurrentPacket(void);                                           // 0x801F525C
void ReadFileOrReportDisc(const char* s);                                 // 0x80204978
void Save_ReportError(s32 code, const u8* msg);                       // 0x80206B6C
void AudioUpdate(u8* p, f32 a, f32 b);                           // 0x8020B5E8

s32 fn_80265C18(const char* path, s32 mode, s32 a);              // 0x80265C18
s32 fn_8026631C(const char* path, s32 mode, s32 a);              // 0x8026631C
s32 NANDOpen(const char* name, u8* handle, s32 flags);        // 0x80266BA4
s32 fn_80267A54(u32* buf);                                       // 0x80267A54
s32 NANDGetHomeDir(u32* buf);                                       // 0x80267B14
void WPADDisconnect(s32 chan, s32 b);                               // 0x802727E0
s32 WPADProbe(s32 chan, u32* out);                             // 0x802728A4
s32 fn_80272B64(s32 chan, u8* out);                              // 0x80272B64
char* fn_80338A9C(char* s, const char* delim);                   // 0x80338A9C (strtok)

// lab books: ingredient / part / recipe / statistics / badge sections
void IngredientsBook_ReadSliderLayout(u8* sub, s32 a, s32 b);                         // 0x801195F0
void fn_801195F8(u8* sub, s32 a);                                // 0x801195F8
void PartsBook_ReadSliderLayout(u8* sub, s32 a, s32 b);                         // 0x8011BA6C
void fn_8011BA74(u8* sub, s32 a);                                // 0x8011BA74
void BadgesBook_ReadSliderLayout(u8* sub, s32 a, s32 b);                         // 0x8011D028
void fn_8011D030(u8* sub, s32 a);                                // 0x8011D030
void StatisticsBook_ReadSliderLayout(u8* sub, s32 a, s32 b);                         // 0x8011E9A8
void fn_8011E9B0(u8* sub, s32 a);                                // 0x8011E9B0
void LabBooks_SetSliderTopAndBottom(u8* sub, s32 a, s32 b);                         // 0x80120978
u32 LabBooks_SetSliderImage(u8* sub, s32 a);                                // 0x80120984

extern u8 gGame[];                                               // 0x803B53A0
extern u8 gSirLoader[];                                             // global id pool
extern u8 gScriptCtx[];                                          // 0x803C4298
extern u8 gWorldState[];                                         // 0x803E6D00
extern "C" u8 sSirHeader[0x1000];                                    // 0x803C2A20
extern u8* gLabBooksSections;                                        // 0x805FB248 (lab books section table pointer)
extern u8 gAsyncFileQueue[];                                        // 0x8048A8B4
extern u8 gSaveErrorMessages[];                                        // 0x80386C10 (save error messages)
extern u8 gSaveBuffer[];                                        // 0x80527140 (save buffer)

extern s32 gDiscErrorActive;                                         // 0x805FBAB0 (1 while the disc drive reports a problem)
extern f32 lbl_805F95E0;                                         // 0x805F95E0
extern f32 lbl_805FC698;                                         // 0x805FC698
extern f32 lbl_805FB920;                                         // 0x805FB920
extern f32 lbl_805FB924;                                         // 0x805FB924
extern f32 lbl_805FC610;                                         // 0x805FC610
extern f32 lbl_805FC614;                                         // 0x805FC614
extern f32 lbl_805FC630;                                         // 0x805FC630
extern f32 lbl_805FC634;                                         // 0x805FC634
extern f32 lbl_805FC658;                                         // 0x805FC658
extern f32 lbl_805FC660;                                         // 0x805FC660
extern f32 lbl_805FEB0C;                                         // 0x805FEB0C (0.0f)
extern f32 lbl_805FEB74;                                         // 0x805FEB74

extern const char lbl_80353758[];                                // 0x80353758 ("3_4_TowerDestroy_Village.bik")

extern const char lbl_805F81E0[];                                // 0x805F81E0 ("%s%s")
extern const char lbl_805F81E8[];                                // 0x805F81E8 ("fmv\")
extern const char gSavePathSeparators[];                                // 0x805F9908 (path separators)
extern const char gStrDirPathFormat[];                                // 0x805F990C (dir path format)
}

extern "C++" void UiUpdate(f32 dt);                              // 0x8000C838
extern "C++" BOOL fn_8000F25C(void** screens);                   // 0x8000F25C
extern "C++" void* gEventMgr;                                    // 0x805FB6C8
extern "C++" void* gScreenSets;                                  // 0x805FB654

extern "C++" f32 gFrameTime;                                     // 0x805FB918

extern "C++" s32 gViewportIndex;                                 // 0x805FB4BC
extern "C++" s32 gViewportCount;                                 // 0x805FB4C0
extern "C++" s32 gFrameBudget;                                   // 0x805FB4C8
extern "C" u8 sRendDLs[];                                      // 0x80401108 (display-list records, 0x94 bytes each)

// StringHash constants (CRC-32 of the upper-cased name, see tools/hashes.py).
static const u32 kHashIngredients = 0xC66383A7u;  // "ingredients"
static const u32 kHashParts       = 0x9E14654Eu;  // "parts"
static const u32 kHashRecipes     = 0x9C2C1CAFu;  // "recipes"
static const u32 kHashStatistics  = 0xE94C961Du;  // "Statistics"
static const u32 kHashBadges      = 0x880E941Cu;  // "badges"

static const u32 kHashCancelRing  = 0x1B6732BBu;  // widget polled by the controller update

// Calls the virtual slot at byte offset `off` of obj with a hash argument; returns r3.
static u8* CallVirt(u8* obj, s32 off, u32 hash) {
    HashMethod fn = *(HashMethod*)(*(u8**)obj + off);
    return fn(obj, hash);
}

// sub-object (+off of the lab books table)->vfunc[0x28](hash), or NULL when it is missing.
static u8* LabSubQuery(s32 off, u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return 0;
    u8* sub = *(u8**)(top + off);
    if (sub == 0) return 0;
    return CallVirt(sub, 0x28, hash);
}

// True when the active lab books section is `screen` and its vfunc[0x24](hash) agrees.
static bool LabScreenIs(s32 screen, u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    if (top == 0) return false;
    if (*(s32*)top != screen) return false;
    return CallVirt(*(u8**)(top + screen * 4 + 4), 0x24, hash) != 0;
}

// Score of a candidate entity: its squared distance to the world focus point plus its squared
// distance to a point ahead of the camera (camera position + camera Y axis * lbl_805FC610),
// both weighted by lbl_805FC614.
static f32 CandidateScore(u8* ent) {
    const f32* p = *(const f32**)(ent + 4);
    f32 px = p[0], py = p[1], pz = p[2];
    u8* cam = *(u8**)(*(u8**)(gScriptCtx + 4) + 4);
    Vec3 axis = QuatGetAxisY((const Quat*)(cam + 0xC));
    u8* w = *(u8**)gWorldState;
    w = *(u8**)(w + 8);
    const f32* c = *(const f32**)(w + 4);
    f32 k = lbl_805FC610;
    f32 kk = lbl_805FC614;
    f32 ax = axis.x * k, ay = axis.y * k, az = axis.z * k;
    f32 fx = *(f32*)(cam + 0) + ax;
    f32 fy = *(f32*)(cam + 4) + ay;
    f32 fz = *(f32*)(cam + 8) + az;
    f32 d1x = px - c[0], d1y = py - c[1], d1z = pz - c[2];
    f32 d2x = px - fx, d2y = py - fy, d2z = pz - fz;
    f32 s1 = (d1x * d1x + d1y * d1y) + d1z * d1z;
    f32 s2 = (d2x * d2x + d2y * d2y) + d2z * d2z;
    return kk * s2 + kk * s1;
}

extern "C" {

// 0x80006F48
// Camera target scoring, "activate" pass: skips entities that are not selectable; otherwise
// keeps the lowest-priority candidate (+0x24 of the record), ties broken by the larger score.
// (The asm has two identical score paths, selected by the byte at 0x805FB948.)
s32 ScoreActivateCandidate(u8* ent, s32 unused, u8* rec) {
    u8* def = *(u8**)(ent + 4);
    if ((*(u32*)(def + 0x20) & 3) == 0) return 1;
    u8* extra = *(u8**)(ent + 0x9C);
    if (extra == 0) return 1;
    *(f32*)rec = *(f32*)rec - *(f32*)(extra + 0xC0);
    def = *(u8**)(ent + 4);
    if (*(u32*)(def + 0x20) & 0x80000) return 1;
    if (*(u32*)(ent + 0x864) > *(u32*)(rec + 0x24) || *(s32*)(ent + 0x78C) == 1) return 1;
    f32 score = CandidateScore(ent);
    if (*(u32*)(rec + 0x24) > *(u32*)(ent + 0x864)) {
        *(u8**)(rec + 0xC) = ent;
        *(f32*)(rec + 0x10) = score;
        *(u32*)(rec + 0x24) = *(u32*)(ent + 0x864);
    } else if (score > *(f32*)(rec + 0x10)) {
        *(u8**)(rec + 0xC) = ent;
        *(f32*)(rec + 0x10) = score;
    }
    return 1;
}

// 0x80007464
// Camera target scoring, "cull" pass: keeps the highest-priority candidate (+0x20 of the
// record), ties broken by the smaller score.
s32 ScoreCullCandidate(u8* ent, s32 unused, u8* rec) {
    if (*(u32*)(ent + 0x864) < *(u32*)(rec + 0x20)) return 1;
    u8* def = *(u8**)(ent + 4);
    if (*(u32*)(def + 0x20) & 0x80) return 1;
    f32 score = CandidateScore(ent);
    if (*(u32*)(ent + 0x864) > *(u32*)(rec + 0x20)) {
        *(u8**)(rec + 4) = ent;
        *(f32*)(rec + 8) = score;
        *(u32*)(rec + 0x20) = *(u32*)(ent + 0x864);
        *(u32*)(rec + 0x24) = *(u32*)(ent + 0x864);
    } else if (score < *(f32*)(rec + 8)) {
        *(u8**)(rec + 4) = ent;
        *(f32*)(rec + 8) = score;
    }
    return 1;
}

// 0x8000B9CC
// Per-frame controller poll: tracks the controller connect state on channel 0, counts down the
// reconnect timer, and drives the "reconnect controller" prompt widget while the script
// context is in state 5 or 7.
void ControllerPrompt_PollConnection(u8* ctx, f32 dt) {
    for (s32 i = 1; i <= 3; i++) {
        if (PadChannelState_Get(i) != 0) WPADDisconnect(i, 0);
    }
    if (PadChannelState_Get(0) == 0) {
        u32 st = 0;
        if (WPADProbe(0, &st) == -1 && *(s32*)(ctx + 0x158) != 1) {
            *(s32*)(ctx + 0x158) = 1;
            *(f32*)(ctx + 0x164) = lbl_805FC658;
        }
    } else {
        u32 st = 0;
        if (WPADProbe(0, &st) == 0 && st != 0xFF) {
            if (st != 1 && *(f32*)(ctx + 0x164) <= lbl_805FC630) {
                if (*(s32*)(ctx + 0x158) != 2) *(s32*)(ctx + 0x158) = 2;
            } else if (*(f32*)(ctx + 0x164) > lbl_805FC630) {
                *(f32*)(ctx + 0x164) = *(f32*)(ctx + 0x164) - dt;
            } else if (*(s32*)(ctx + 0x158) != 0) {
                u32 st2 = 0;
                *(s32*)(ctx + 0x158) = 0;
                if (WPADProbe(0, &st2) == 0) {
                    u8 info[0x1C];
                    if (fn_80272B64(0, info) == 0 && *(s32*)(info + 0xC) != 0) {
                        *(s32*)(ctx + 0x154) = 1;
                    }
                }
            }
        }
    }
    if (*(s32*)(ctx + 0x18) != 5 && *(s32*)(ctx + 0x18) != 7) return;

    s32 on = 0;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != 0) {
        void* w = ScreenSetFindWidget(set, kHashCancelRing);
        if (w != 0 && ScreenSet_HasScreen(set, w) != 0) on = 1;
    }
    f32 t = *(f32*)(ctx + 0x160);
    if (t >= lbl_805FC630 && on != 0) {
        *(f32*)(ctx + 0x160) = t + gFrameTime;
    } else if (on == 0 && *(s32*)(ctx + 0x18) != 5 && (*(u32*)(ctx + 0x148) & 8) != 0) {
        *(u32*)(ctx + 0x148) = ((*(u32*)(ctx + 0x148) & ~8u) | 2u) & ~1u;
        GameFlowSignal(0x0FCE227A, 0, 0);
    }
    if (*(u8*)(ctx + 0x1C) != 0x2A) {
        if (*(s32*)(ctx + 0x158) != 0 || *(s32*)(ctx + 0x154) != 0) {
            fn_8000C17C(ctx);
            ControllerPrompt_Update(ctx);
        }
    }
    s32 pending = *(s32*)(ctx + 0x158) != 0;
    s32 hold = 0;
    if (*(s32*)(ctx + 0x154) != 0) {
        f32 t2 = *(f32*)(ctx + 0x160);
        if (t2 >= lbl_805FC630 && t2 < lbl_805FC660) hold = 1;
    }
    if (on != 0 && pending == 0 && hold == 0) {
        void* cur = ScreenSetsCurrent(gScreenSets);
        if (cur != 0) {
            void* w = ScreenSetFindWidget(cur, kHashCancelRing);
            if (w != 0 && ScreenSet_HasScreen(cur, w) != 0) UIScreenSet_RemoveWidget(cur, w);
            *(s32*)(ctx + 0x15C) = 0;
            UIEngine_ShowCursor(gScreenSets, 1);
        }
        if (*(f32*)(ctx + 0x160) >= lbl_805FC630) {
            *(s32*)(ctx + 0x154) = 0;
            *(f32*)(ctx + 0x160) = lbl_805FC634;
        }
        if (*(s32*)(ctx + 0x18) != 5) {
            *(u32*)(ctx + 0x148) = ((*(u32*)(ctx + 0x148) & ~8u) | 2u) & ~1u;
            GameFlowSignal(0x0FCE227A, 0, 0);
        }
    }
}

// 0x8000F298
// Per-frame game update: ticks the effect pools, runs the script context state machine
// (pause / resume / game-event hand-off), then the UI, input and event manager updates and the
// display-list budget check.
void Game_FrameUpdate(void) {
    PlayTimeStopwatch_Update();
    if (*(u32*)(gScriptCtx + 0x3C) & 2) lbl_805F95E0 = lbl_805FC698;
    // While the disc drive reports a problem (flag set by the audio callback Audio_FrameCallback), read from
    // a movie file every frame, so the game keeps asking the drive for data.
    if (gDiscErrorActive != 0) {
        char buf[0x400];
        SysSprintf(buf, lbl_805F81E0, lbl_805F81E8, lbl_80353758);   // "%s%s": fmv\3_4_TowerDestroy_Village.bik
        ReadFileOrReportDisc(buf);
    }
    AsyncFile_PumpQueue(gAsyncFileQueue, 0, gFrameTime);
    SirLoader_Update(gSirLoader, 0, gFrameTime);
    Matchup_UpdateTimers();
    OptionsScreen_Update();
    u8* world = *(u8**)(gGame + 0xD614);
    u8* arg = 0;
    if (world != 0 && *(u8**)(world + 4) != 0) arg = *(u8**)(world + 4);
    AudioUpdate(arg, lbl_805FB924, lbl_805FB920);
    fn_801B9C94((u8*)gEventMgr);

    if (ScriptCtx_IsPauseRequested(gScriptCtx) != 0) {
        u8* item = 0;
        u8* node = *(u8**)(sSirHeader + 0xD98);
        if (node != 0) {
            s32 idx = *(s32*)(node + 4);
            u8* cur = idx > -1 ? *(u8**)*(u8**)node + idx * 0x30 : 0;
            if (cur != 0 && fn_8000B8CC(gScriptCtx) != 0) {
                node = *(u8**)(sSirHeader + 0xD98);
                idx = *(s32*)(node + 4);
                cur = idx > -1 ? *(u8**)*(u8**)node + idx * 0x30 : 0;
                item = FSMState_FindTransition(cur, fn_8000B8CC(gScriptCtx));
            }
        }
        if (fn_8000B8CC(gScriptCtx) == 0x20CE505D || (item != 0 && CheckNoGameEventsActive() != 0)) {
            if (*(s32*)(gScriptCtx + 0x18) == 5) {
                EventMgrFilterQueue(gEventMgr, fn_8000F25C);
                fn_8000B880(gScriptCtx, 7);
                Game_AdjustPauseCounter(gScriptCtx, 1, 0, 0);
            }
            GameFlowSignal(fn_8000B8CC(gScriptCtx), 0, 0);
            fn_8000B98C(gScriptCtx);
            EventTargetList_FireNext();
        }
        ScriptCtx_ClearPauseRequest(gScriptCtx);
    } else if (fn_8000B894(gScriptCtx) != 0) {
        if (*(s32*)(gScriptCtx + 0x18) == 7 && fn_8000B8B8(gScriptCtx) != 0) {
            fn_8000B880(gScriptCtx, 5);
            Game_AdjustPauseCounter(gScriptCtx, 0, 0, 0);
            EventMgrRestoreQueue((u8*)gEventMgr);
            EventTargetList_FireNext();
        }
        ScriptCtx_ClearResumeRequest(gScriptCtx);
    }
    Game_UpdateMode();
    if (Net_HasCurrentPacket() == 0) Net_PumpPackets();
    UIEngine_Update((u8*)gScreenSets, gFrameTime);
    UiUpdate(gFrameTime);
    Net_SubmitCurrentPacket();
    Net_FlushPackets();
    fn_801B9CA8((u8*)gEventMgr);
    if (gViewportCount != 0) {
        if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x10C0 > gFrameBudget) Rend_NextDisplayList();
    }
}

// 0x800F7EB0
// Wii conversation outro: depending on the outro kind (a0: 0/1, 2/4, 3, others none) fades the
// camera/world out (camera slots 0x10 and 0x30, or fn_8012649C), kind 3 also sends the
// conversation-end UI event and drops one reference to the portrait texture; finally the player
// is re-enabled (parts reset and the controller flag set).
void Wii_PlayConversationOutro(BOOL a0) {
    void* chk = World_FindEntityType16();
    if (chk != 0) fn_800E5684((u8*)chk);

    s32 kind = a0;
    if (kind == 3) {
        UIEvent_SendToScreen(0xCB440EFA, 0xBEF77BAE);
    }
    if (kind == 0 || kind == 1) {
        s32 phase = WorldGetPhase(gGame + 0xD5F0);
        if (phase == 2) {
            *(s32*)(*(u8**)(gScriptCtx + 8) + 0x2C0) = *(s32*)(gGame + 0xD614);
            u8* cam = *(u8**)(gScriptCtx + 4);
            (*(VFn0*)(*(u8**)cam + 0x10))(cam);
            cam = *(u8**)(gScriptCtx + 4);
            (*(VFnF*)(*(u8**)cam + 0x30))(cam, lbl_805FEB0C);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            fn_8012649C();
        }
    } else if (kind == 2 || kind == 3 || kind == 4) {
        s32 phase = WorldGetPhase(gGame + 0xD5F0);
        if (phase == 2) {
            *(s32*)(*(u8**)(gScriptCtx + 8) + 0x2C0) = *(s32*)(gGame + 0xD614);
            u8* cam = *(u8**)(gScriptCtx + 4);
            (*(VFn0*)(*(u8**)cam + 0x10))(cam);
            cam = *(u8**)(gScriptCtx + 4);
            (*(VFnF*)(*(u8**)cam + 0x30))(cam, lbl_805FEB74);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1 || WorldGetPhase(gGame + 0xD5F0) == 7) {
            fn_8012649C();
        }
        if (kind == 3) {
            u8* tex = (u8*)(intptr_t)UIImage_GetTexture(0x5881687A);
            if (tex != 0) {
                s32 refs = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = refs;
                if (refs == 0) TextureRelease(tex);
            }
        }
    }

    u8* player = *(u8**)(gGame + 0xD614);
    if (WorldGetPhase(gGame + 0xD5F0) == 2 && player != 0 && (*(u32*)(*(u8**)(player + 4) + 0x20) & 2) == 0) {
        u8* p = *(u8**)(gGame + 0xD614);
        if (*(u32*)(*(u8**)(p + 4) + 0x1C) & 0x2000) {
            for (s32 i = 0; i < 5; i++) {
                u8* slot = *(u8**)(p + 0xC50 + i * 4);
                if (slot != 0) Entity_CompositeCharacterPart_SetActive(slot, 1, 0);
            }
        }
        u8* sub = (*(VFnP*)(*(u8**)p + 0xC))(p);
        if (sub != 0) {
            sub = (*(VFnP*)(*(u8**)p + 0xC))(p);
            *(u32*)(sub + 8) |= 2;
        }
        u8* def = *(u8**)(p + 4);
        *(u32*)(def + 0x20) |= 2;
    }
}

// 0x80110FAC
// Lab books: sets the top and bottom of the slider on the active section (ingredients, parts,
// recipes, statistics or badges).
void Slider_SetTopAndBottom(u32 a0, u32 a1) {
    if (LabScreenIs(0, kHashIngredients)) {
        u8* sub = LabSubQuery(4, kHashIngredients);
        if (sub != 0) IngredientsBook_ReadSliderLayout(sub, (s32)a0, (s32)a1);
    } else if (LabScreenIs(0, kHashParts)) {
        u8* sub = LabSubQuery(4, kHashParts);
        if (sub != 0) PartsBook_ReadSliderLayout(sub, (s32)a0, (s32)a1);
    } else if (LabScreenIs(1, kHashRecipes)) {
        u8* sub = LabSubQuery(8, kHashRecipes);
        if (sub != 0) LabBooks_SetSliderTopAndBottom(sub, (s32)a0, (s32)a1);
    } else if (LabScreenIs(1, kHashStatistics)) {
        u8* sub = LabSubQuery(8, kHashStatistics);
        if (sub != 0) StatisticsBook_ReadSliderLayout(sub, (s32)a0, (s32)a1);
    } else if (LabScreenIs(1, kHashBadges)) {
        u8* sub = LabSubQuery(8, kHashBadges);
        if (sub != 0) BadgesBook_ReadSliderLayout(sub, (s32)a0, (s32)a1);
    }
}

// 0x80111364
// Lab books: sets the slider image on the active section (same dispatch as above).
void Slider_SetImage(u32 a0) {
    if (LabScreenIs(0, kHashIngredients)) {
        u8* sub = LabSubQuery(4, kHashIngredients);
        if (sub != 0) fn_801195F8(sub, (s32)a0);
    } else if (LabScreenIs(0, kHashParts)) {
        u8* sub = LabSubQuery(4, kHashParts);
        if (sub != 0) fn_8011BA74(sub, (s32)a0);
    } else if (LabScreenIs(1, kHashRecipes)) {
        u8* sub = LabSubQuery(8, kHashRecipes);
        if (sub != 0) LabBooks_SetSliderImage(sub, (s32)a0);
    } else if (LabScreenIs(1, kHashStatistics)) {
        u8* sub = LabSubQuery(8, kHashStatistics);
        if (sub != 0) fn_8011E9B0(sub, (s32)a0);
    } else if (LabScreenIs(1, kHashBadges)) {
        u8* sub = LabSubQuery(8, kHashBadges);
        if (sub != 0) fn_8011D030(sub, (s32)a0);
    }
}

// 0x80206474
// Opens a save file by path ("dir/dir/file"), creating the directories on the way and the file
// itself when the mode contains 'w'; returns 0 on success, -1 on failure (after logging the
// error). `mode` letters: 'r' = 1, 'w' = 2.
s32 SaveOpen(char* path, const char* mode) {
    u32 stat0[16];
    u32 stat1[16];
    char* tok[6];
    char dir[0x40];
    s32 rc;

    memset(stat0, 0, sizeof(stat0));
    rc = NANDGetHomeDir(stat0);
    if (rc != 0) {
        Save_ReportError(rc, gSaveErrorMessages + 0x38);
    } else {
        rc = fn_80267A54(stat0);
        if (rc != 0) Save_ReportError(rc, gSaveErrorMessages + 0x48);
    }

    s32 n = 0;
    tok[0] = fn_80338A9C(path, gSavePathSeparators);
    while (tok[n] != 0) {
        if (n >= 5) return -1;
        tok[n + 1] = fn_80338A9C(0, gSavePathSeparators);
        n++;
    }
    if (n == 0) return -1;

    memset(dir, 0, sizeof(dir));
    for (s32 i = 0; i < n - 1; i++) {
        rc = fn_8026631C(tok[i], 0x30, 0);
        if (rc != 0 && rc != -6) {
            Save_ReportError(rc, gSaveErrorMessages + 0x58);
            return -1;
        }
        rc = fn_80267A54((u32*)tok[i]);
        if (rc != 0) {
            Save_ReportError(rc, gSaveErrorMessages + 0x48);
            return -1;
        }
        if (i == 0) {
            strcpy(dir, tok[i]);
        } else {
            SysSprintf(dir, gStrDirPathFormat, dir, tok[i]);
        }
    }
    if (n == 1) {
        dir[0] = 0;
    } else {
        path = tok[n - 1];
    }

    u8 flags = 0;
    if (mode != 0) {
        for (; *mode != 0; mode++) {
            if (*mode == 'r') flags |= 1;
            if (*mode == 'w') flags = (flags | 2) & 0xFF;
        }
    }
    if (flags & 2) {
        rc = fn_80265C18(path, 0x30, 0);
        if (rc != 0 && rc != -6) {
            Save_ReportError(rc, gSaveErrorMessages + 0x68);
            return -1;
        }
    }
    rc = NANDOpen(path, gSaveBuffer, flags);
    if (rc != 0) {
        Save_ReportError(rc, gSaveErrorMessages + 0x74);
        return -1;
    }

    memset(stat1, 0, sizeof(stat1));
    rc = NANDGetHomeDir(stat1);
    if (rc != 0) {
        Save_ReportError(rc, gSaveErrorMessages + 0x38);
    } else {
        rc = fn_80267A54(stat1);
        if (rc != 0) Save_ReportError(rc, gSaveErrorMessages + 0x48);
    }
    return 0;
}

}  // extern "C"
