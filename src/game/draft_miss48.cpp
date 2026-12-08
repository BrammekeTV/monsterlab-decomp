// Decompiled functions: UI script callbacks, spawn helpers, lightning/laser, camera/NIS misc.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "game/character.h"
#include "engine/engine.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)
s32   WorldGetPhase(void* world);                           // 0x800D83A8

void  SessionResetUnk204(u8* s);                            // 0x80013684
void  SoundVoice_ReleaseSound(s32 handle);                              // 0x8020A474
void  UnPauseAllExplorationEnemies(void);                   // 0x80016DB0
void  GameFlowSignal(s32 id, s32 a, s32 b);                 // 0x8000C7F4
BOOL  PathIsAtJunction(PathFollower* p);                    // 0x800D5924
void  PathSetNodeLoopEffect(u8* arg0, s32 arg1);
void  fn_80016FD0(Character* c, int animate);
void* ScreenSetFindWidget(void* set, u32 hash);             // 0x80198E34
void  ScreenSetsFlush(void* sets);

void  fn_802188A8(u8* lab, u8* entry);                      // 0x802188A8 (stores r4 at lab+0x48)

extern u8 gGame[];                         // 0x803B53A0

extern s32* gConversationVoiceHandle;
extern u32 gConversationFlags;
extern void* gActiveConversation;
extern u8 gConversationStarted;
extern s32 lbl_805FB0E8;
extern s32 gConversationTextWidget;

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)
s32   WorldGetPhase(void* world);                           // 0x800D83A8

void  SessionResetUnk204(u8* s);                            // 0x80013684
void  SoundVoice_ReleaseSound(s32 handle);                              // 0x8020A474
BOOL  PathIsAtJunction(PathFollower* p);                    // 0x800D5924
void  PathSetNodeLoopEffect(u8* arg0, s32 arg1);
void  fn_80016FD0(Character* c, int animate);
void* ScreenSetFindWidget(void* set, u32 hash);             // 0x80198E34
void  ScreenSetsFlush(void* sets);

void  fn_802188A8(u8* lab, u8* entry);                      // 0x802188A8 (stores r4 at lab+0x48)

s32   fn_801138F8(void);                                    // 0x801138F8
void  fn_8013E454(u8* mon);                                  // 0x8013E454
u8    PartGetTier(const PartInstance* p);
s8    PartGetQuality(const PartInstance* p);

extern u8 gGame[];                         // 0x803B53A0

extern s32* gConversationVoiceHandle;
extern u32 gConversationFlags;
extern void* gActiveConversation;
extern u8 gConversationStarted;
extern s32 lbl_805FB0E8;
extern s32 gConversationTextWidget;

extern u8* gSaveSystem;                   // save block pointer
extern s32 lbl_805F90A0;
extern char gMonsterNameText[];

extern f32 gSelectedMonsterHealth;
extern f32 lbl_805FB3F4;
extern f32 lbl_805FB3F8;
extern f32 gSelectedMonsterDefense;
void  ScopedLockCtor(ScopedLock* l);
void  ScopedLockDtor(ScopedLock* l, s32 flags);
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0
extern u8 gParticleEffectMgr[];
extern f32 lbl_805FD598;                   // 0.0f
extern f32 lbl_805FD5A0;                   // 0.0001f
extern f32 lbl_805FD5A4;                   // -0.0001f
extern f32 lbl_805FD5A8;                   // 1.0f

u8* fn_801C3EA4(u8* table, s32 key);                            // 0x801C3EA4
s32   EffectBeam_Start(s32 a);                                   // 0x801C5C60

extern u8 gEffectTable[];
extern s32 gLaserLocators[];
extern s32 gLaserEffects[];

s32 BounceAlphaTask_Step(u8* arg0, f32 dt);                                 // 0x801F1EB0

char* fn_80338BC0(char* s, const char* sub);                // 0x80338BC0 (MSL strstr)
void  RendBeginFrame(void);                                 // 0x8014F0A0
void  RendEndFrame(void);                                   // 0x801508AC
void  RendClear(int flags, int a, int b, f32 depth);        // 0x801534F0
void  fn_80150148(void);
void  HomeButtonIcon_UpdateFade(void);
void  HomeButtonIcon_Draw(void);
void  fn_80188ED4(s32 a);                                   // 0x80188ED4
void  ScreenText_DrawAtlas(u8* p);                                   // 0x80188E5C
void  ScreenText_MeasureString(const char* text, s32* w, s32* h);        // 0x80188EDC (text size)
void  ScreenText_Printf(const char* fmt, ...);                    // 0x80188F00

extern u8 lbl_80348F38[];                  // dispatch table
extern u8 gScreenSize[];                  // screen size record

extern const char gDefaultSystemMessage[];          // default system message
extern const char gSystemMessageLineSeparator[];          // line separator
extern const char gSystemMessageLineFormat[];          // line format
extern f32 lbl_80600078;
extern "C" s32 lbl_805FB51C;
extern s32 lbl_805FB63C;
extern s32 lbl_805FB630;
extern s32 lbl_805FB628;
extern s32 lbl_805FB62C;
extern s32 gAudioOverride;
// @@DECLS@@
}
extern "C++" {
extern "C" void FrameCallbacks_RunAll(void);                                    // 0x80142970 (runs registered per-frame callbacks)

}

extern "C++" void* gScreenSets;            // 0x805FB654
extern "C++" void* gEventMgr;              // 0x805FB6C8

extern "C++" void* gLab;                   // 0x805FBBC8

// @@HELPERS@@
// Hides the conversation widget (hash 0xE7667FBE) in the HUD screen set via its vtable slot 0x2C.
static void ConversationHideWidget48(void) {
    u8* set = *(u8**)((u8*)gScreenSets + 0x88);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
        if (w != NULL) {
            (*(void (**)(void*, s32))(*(u8**)(w + 0x138) + 0x2c))(w, 2);
        }
    }
}

extern "C" {

extern "C" {

}

// 0x800512FC
// Ends the current conversation: releases its handle and state, clears button presses, tells the
// player entity (event 0x6877205C), resumes exploration enemies and restores the HUD / path state.
void StopConversation(void) {
    if (gConversationVoiceHandle != NULL) {
        SoundVoice_ReleaseSound(*gConversationVoiceHandle);
        gConversationVoiceHandle = NULL;
    }
    SessionResetUnk204(gGame + 0x5C8);
    u32 flags = gConversationFlags & ~2u;
    gConversationTextWidget = 0;
    gConversationStarted = 0;
    lbl_805FB0E8 = 0;
    gConversationFlags = flags;
    if (gActiveConversation != NULL) gActiveConversation = NULL;
    WasButtonPressed(1);
    WasButtonPressed(0xC);
    WasButtonPressed(0xB);
    u8* player = *(u8**)(gGame + 0xD614);
    if (player != NULL) {
        EventSend(gEventMgr, player, NULL, 0x6877205Cu, 0, 0, 0, 0);
        UnPauseAllExplorationEnemies();
        GameFlowSignal(0x6877205C, 0, 0);
        u8* p = *(u8**)(gGame + 0xD614);
        if (WorldGetPhase(gGame + 0xD5F0) == 2 && PathIsAtJunction(*(PathFollower**)(p + 0xA00)) != 0) {
            PathSetNodeLoopEffect(*(u8**)(p + 0xA00), 1);
            if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                fn_80016FD0(*(Character**)(gGame + 0xD614), 1);
            } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
                ConversationHideWidget48();
            }
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            ConversationHideWidget48();
        }
        if (WorldGetPhase(gGame + 0xD5F0) == 2) ScreenSetsFlush(gScreenSets);
    }
}

// 0x800747F4
// Maps a castle experiment name hash to its experiment index (-1 if unknown) and stores it in the
// lab (tail call fn_802188A8).
void SetNextExperiment(u32 a0) {
    s32 idx = -1;
    switch (a0) {
        case 0x011581D3u: idx = 6; break;   // "castle_astral_reach"
        case 0xB4F82008u: idx = 8; break;   // (hash not resolved)
        case 0x9A1B7746u: idx = -1; break;  // "castle_empty"
        case 0x8BD3CCCEu: idx = 10; break;  // "castle_mystic_brew"
        case 0xA3D4805Au: idx = 0; break;   // "castle_brain_toss"
        case 0xC9ABAC90u: idx = 6; break;   // (hash not resolved)
        case 0xB7AEEBD1u: idx = 7; break;   // "castle_brazier"
        case 0x00F7B53Fu: idx = 5; break;   // "castle_spirit_drums"
        case 0x5AE4B3A6u: idx = 4; break;   // "castle_welding"
        case 0x0DA38580u: idx = 2; break;   // "castle_reactor"
        case 0x053BCBA4u: idx = 11; break;  // "castle_grow_juice"
        case 0x5AADD230u: idx = 1; break;   // "castle_saw"
        case 0x7A150909u: idx = 3; break;   // "castle_robot_evolution"
        case 0x5B291F8Cu: idx = 9; break;   // "castle_arm_wrestle"
        default: break;
    }
    fn_802188A8((u8*)gLab, (u8*)(intptr_t)idx);  // r4 is an int index here
}

// 0x8013E780
// Fills the 0x3F event payload with the current monster: name string, four floats, and for each
// of the 5 part slots (stride 0x10 from +0x24) the part def index, tier, quality, enhancement
// and defect (-1 / 0 when the slot is empty).
void TransmitMonster(void) {
    u8* ev = (u8*)EventPost(0x3F, NULL);
    if (ev == NULL) return;
    strcpy((char*)(ev + 0x14), gMonsterNameText);
    *(f32*)(ev + 0x4) = gSelectedMonsterHealth;
    *(f32*)(ev + 0x8) = lbl_805FB3F4;
    *(f32*)(ev + 0xC) = lbl_805FB3F8;
    *(f32*)(ev + 0x10) = gSelectedMonsterDefense;
    s32 idx = fn_801138F8();
    lbl_805F90A0 = idx;
    u8* mon = *(u8**)(gSaveSystem + 0xA30 + idx * 4);
    fn_8013E454(mon);
    *(u8**)(gSaveSystem + 0x114) = mon;
    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(mon + 4 + i * 4);
        u8* o = ev + i * 0x10;
        if (part == NULL) {
            *(s32*)(o + 0x24) = -1;
            *(u8*)(o + 0x28) = 0;
            *(u8*)(o + 0x29) = 0;
            *(s32*)(o + 0x2C) = -1;
            *(s32*)(o + 0x30) = -1;
        } else {
            *(s32*)(o + 0x24) = *(s32*)(part + 0x0);
            *(u8*)(o + 0x28) = PartGetTier((PartInstance*)*(u8**)(mon + 4 + i * 4));
            *(s8*)(o + 0x29) = PartGetQuality((PartInstance*)*(u8**)(mon + 4 + i * 4));
            *(s32*)(o + 0x2C) = *(s32*)(*(u8**)(mon + 4 + i * 4) + 0x8);
            *(s32*)(o + 0x30) = *(s32*)(*(u8**)(mon + 4 + i * 4) + 0x4);
        }
    }
}

// 0x8006ED68
// Shows a proximity text effect (hash a1) on entity a0: posts event 0xB (unless the entity is
// flagged 0x4000000), spawns the effect at the entity's anchor (+0x194) once, and copies the
// entity's tint vector (+0x1A0) onto the effect's children (a unit vector (0,0,1,0) when the
// tint is within 0.0001 of zero).
void TriggerShowProximityText(u8* arg0, s32 arg1) {
    if (arg1 == 0) return;
    if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0xB, arg0);
        if (ev != NULL) *(s32*)(ev + 0x4) = arg1;
    }
    if (*(s32*)(arg0 + 0x178) != 0) return;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    f32 pos[4];
    pos[0] = *(f32*)(arg0 + 0x194);
    pos[1] = *(f32*)(arg0 + 0x198);
    pos[2] = *(f32*)(arg0 + 0x19C);
    pos[3] = lbl_805FD598;
    SpawnEffectAt(gParticleEffectMgr, (u32)arg1, pos, (u8**)(arg0 + 0x178));
    u8* fx = *(u8**)(arg0 + 0x178);
    if (fx != NULL) {
        f32 c0 = *(f32*)(arg0 + 0x1A0);
        f32 c1 = *(f32*)(arg0 + 0x1A4);
        f32 c2 = *(f32*)(arg0 + 0x1A8);
        f32 c3 = lbl_805FD598;
        f32 hi = lbl_805FD5A0;   // +0.0001
        f32 lo = lbl_805FD5A4;   // -0.0001
        BOOL nearZero = (c0 <= hi && c0 >= lo && c1 <= hi && c1 >= lo && c2 <= hi && c2 >= lo &&
                         c3 <= hi && c3 >= lo);
        if (nearZero) {
            for (s32 i = 0; i < *(s32*)(fx + 0xC); i++) {
                u8* ch = *(u8**)(fx + 0x14 + i * 4);
                if (ch != NULL) {
                    *(f32*)(ch + 0x30) = lbl_805FD598;
                    *(f32*)(ch + 0x34) = lbl_805FD598;
                    *(f32*)(ch + 0x38) = lbl_805FD5A8;
                    *(f32*)(ch + 0x3C) = lbl_805FD598;
                }
            }
        } else {
            for (s32 i = 0; i < *(s32*)(fx + 0xC); i++) {
                u8* ch = *(u8**)(fx + 0x14 + i * 4);
                if (ch != NULL) {
                    *(f32*)(ch + 0x30) = c0;
                    *(f32*)(ch + 0x34) = c1;
                    *(f32*)(ch + 0x38) = c2;
                    *(f32*)(ch + 0x3C) = c3;
                }
            }
        }
    }
    ScopedLockDtor(&lock, -1);
}

// 0x800EC45C
// Starts laser a1 (slot 0 or 1) on entity a0: posts event 0x27 (unless flagged 0x4000000), then
// for player-type entities (state flag 0x40 uses the global slots gLaserLocators/1E0, flag 0x20
// uses the slots in the entity at +0xC2C/+0xC34) stores the target word *a2 and lazily
// creates the laser effect (fn_801C3EA4 with a3), then starts it (EffectBeam_Start).
void StartLaser(void* a0, s32 a1, u32 a2, u32 a3) {
    u8* e = (u8*)a0;
    if (!(*(s32*)(*(u8**)(e + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x27, e);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = a1;
            *(s32*)(ev + 0x8) = *(s32*)(uintptr_t)a2;
            *(u32*)(ev + 0xC) = a3;
        }
    }
    s32 flags = *(s32*)(*(u8**)(e + 0x4) + 0x1C);
    if (flags & 0x40) {
        if (a1 >= 0 && a1 < 2) {
            s32 had = gLaserEffects[a1];
            gLaserLocators[a1] = *(s32*)(uintptr_t)a2;
            if (had == 0) gLaserEffects[a1] = (s32)(intptr_t)fn_801C3EA4(gEffectTable, (s32)a3);  // lint:ok
            EffectBeam_Start(gLaserEffects[a1]);
        }
    } else if (flags & 0x20) {
        if (a1 >= 0 && a1 < 2) {
            u8* slot = e + a1 * 4;
            *(s32*)(slot + 0xC2C) = *(s32*)(uintptr_t)a2;
            if (*(s32*)(slot + 0xC34) == 0) *(s32*)(slot + 0xC34) = (s32)(intptr_t)fn_801C3EA4(gEffectTable, (s32)a3);  // lint:ok
            EffectBeam_Start(*(s32*)(slot + 0xC34));
        }
    }
}

// 0x801F1D64
// Per-frame tween callback for a bouncing alpha task (ref obj, kind byte at +0x7F):
//   0x20: delegates to BounceAlphaTask_Step;  0x08: returns 2;  0x40: returns 3;  0x10: bounce step:
// reads the current value (from the dispatch-table entry of obj+0 slot 0x30, or from the state
// at obj+4 +0x9C), clamps it into [obj+0xC, obj+0x10], writes it back (slot 0x24 or the state)
// and returns 2 (3 when no target exists); anything else returns 0.
s32 BounceAlphaTask_Callback(u8* obj, f32 dt) {
    switch (*(u8*)(obj + 0x7F)) {
        case 0x20:
            return BounceAlphaTask_Step(obj, dt);
        case 0x08:
            return 2;
        case 0x10: {
            u8* tgt = *(u8**)obj;
            f32 v;
            if (tgt != NULL) {
                typedef s32 (*GetFn)(void*, s32);
                GetFn get = *(GetFn*)(lbl_80348F38 + *(u8*)(tgt + 0xC) * 4 + 0x30);
                s32 bits = get(*(void**)(tgt + 0x8), 0x10);
                memcpy(&v, &bits, 4);
            } else {
                u8* st = *(u8**)(obj + 4);
                if (st == NULL) return 3;
                v = *(f32*)(st + 0x9C);
            }
            f32 hi = *(f32*)(obj + 0x10);
            f32 lo = *(f32*)(obj + 0xC);
            if (v >= hi) v = hi;
            f32 r = (lo <= v) ? v : lo;
            tgt = *(u8**)obj;
            if (tgt != NULL) {
                typedef void (*SetFn)(void*, s32, s32);
                SetFn set = *(SetFn*)(lbl_80348F38 + *(u8*)(tgt + 0xC) * 4 + 0x24);
                s32 bits;
                memcpy(&bits, &r, 4);
                set(*(void**)(tgt + 0x8), 0x10, bits);
            } else {
                *(f32*)(*(u8**)(obj + 4) + 0x9C) = r;
            }
            return 2;
        }
        case 0x40:
            return 3;
        default:
            return 0;
    }
}

// 0x801EE588
// Blocking system-message screen: shows text a0 (default gDefaultSystemMessage), one line per "\n"
// separator, centred on the screen, redrawing every frame until the callback a1 returns non-zero.
// Suspends the home-button state gAudioOverride while it runs and restores it afterwards.
void ShowSystemMessage(const char* a0, BOOL (*a1)(void)) {
    s32 savedHome = gAudioOverride;
    gAudioOverride = 0;
    const char* msg = a0;
    if (msg == NULL) msg = gDefaultSystemMessage;
    s32 wasRendering = 0;
    if (lbl_805FB51C != 0) {
        wasRendering = 1;
        fn_80150148();
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
    }
    s32 done = 0;
    while (done == 0) {
        char buf[0x400];
        RendBeginFrame();
        RendClear(7, (s32)0xFF000000, 0, lbl_80600078);
        fn_80150148();
        fn_80188ED4(2);
        ScreenText_DrawAtlas(NULL);
        strncpy(buf, msg, 0x400);
        buf[0x3FF] = 0;
        s32 lineH = lbl_805FB63C;
        s32 lines = 1;
        char* p = buf;
        while (p != NULL) {
            p = fn_80338BC0(p, gSystemMessageLineSeparator);
            if (p != NULL) {
                p += 1;
                lines += 1;
            }
        }
        lbl_805FB630 = -1;
        char* cur = buf;
        s32 y = 0;
        for (s32 i = 0; i < lines; i++) {
            char* line = cur;
            cur = fn_80338BC0(line, gSystemMessageLineSeparator);
            if (cur != NULL) {
                *cur = 0;
                cur += 1;
            }
            s32 w, h;
            ScreenText_MeasureString(line, &w, &h);
            lbl_805FB628 = (*(s32*)gScreenSize - w) / 2;
            lbl_805FB62C = y + (*(s32*)(gScreenSize + 4) / 2 - h);
            ScreenText_Printf(gSystemMessageLineFormat, line);
            y += lineH;
        }
        ScreenText_DrawAtlas(NULL);
        fn_80188ED4(0);
        ScreenText_DrawAtlas(NULL);
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
        if (a1() != 0) done = 1;
        FrameCallbacks_RunAll();
    }
    if (wasRendering) {
        RendBeginFrame();
        RendClear(7, (s32)0xFF000000, 0, lbl_80600078);
    }
    gAudioOverride = savedHome;
}

// @@APPEND@@
}  // extern "C"
