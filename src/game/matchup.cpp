// Online matchup screen (script callback MatchupUpdate): the two monster previews, the
// waiting / ready panels, the countdown, and, once the connect bar fills, building the
// opponent's monster from the received part list and starting the fight.
// Original: MatchupUpdate 0x8013CFA8 (auto_03_8013CF8C_text.s)
#include <stddef.h>

#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

extern "C" {
BOOL   MatchupIsActive(void);                              // 0x801409FC
void*  EntityHandle_Resolve(void* anim, s32 a);
s32    fn_8004E300(void* a, s32 b);
void*  MatchupGetRemoteData(void);                         // 0x80113974
s32    UIEntity_SwapEntity(void* obj, void* data);
void   CreaturePreview_Enter(void);  void CreaturePreview_Leave(void);
void   MatchupShowStatus(BOOL waiting);                    // 0x8013DC54
void   MatchupSetReady(BOOL ready);                        // 0x8013F2A4
void   MatchupSetHighlight(void* panel, u32 hash, BOOL on);   // 0x8013FBCC
void*  ScreenSetsCurrent(void* sets);                      // 0x8018D1E4
void*  ScreenSetFindWidget(void* set, u32 hash);           // 0x80198E34
void*  UIWidgetFindChild(void* w, u32 hash);
void   UIWidgetPlayAnim(void* w, u32 anim);                // 0x80199B38
void   UISetText(void* el, const char* text, s32 a);       // 0x8019EFC8
void   UISetProgress(void* widget, f32 t);                 // 0x801A3FA0
void   StatusFlags_Set(u32 button);
int   SysSprintf(char* buf, const char* fmt, ...);
void*  EventPost(s32 id, void* target);                    // 0x801F3918
void   PartInit(PartInstance* p);                          // 0x8021D320
void   PartDestroy(PartInstance* p, s32 del);              // 0x8021D374
void   PartClear(PartInstance* p);                         // 0x8021D408
void   PartSetDef(PartInstance* p, s32 def);               // 0x8021D43C
void   PartSetQuality(PartInstance* p, s32 q);             // 0x8021DA40
void   PartSetTier(PartInstance* p, u8 tier);              // 0x8021DA68
void   PartSetDefect(PartInstance* p, s32 d);              // 0x8021DA80
void   PartSetEnhancement(PartInstance* p, s32 e);         // 0x8021DA88
void   MonsterSetName(void* monster, const char* name);    // 0x8021C8E0
void   MonsterCopyName(void* dst, void* src);              // 0x8020EBB8
}

extern "C++" void*  gScreenSets;          // 0x805FB654
extern u8     gGame[];              // 0x803B53A0
extern u8     gPlayerNames[];       // 0x80556E80 (+0x340: 32-byte names)
extern u32    gAlertPlayerWord;     ORIG(0x805F9030)
extern f32    gFrameTime;           ORIG(0x805FB918)
extern char   gLocalMonsterName[];  ORIG(0x803F2088)

// Our own monster as stored on the save (5 limbs).
struct SavedPart { s32 def; u8 tier; s8 quality; u8 pad[2]; s32 enhancement; s32 defect; };
extern SavedPart gLocalParts[5];    ORIG(0x803E69D8)

u8*   sMatchupLocalPreview;         ORIG(0x805FB3BC)
extern "C" { extern u8*   sMatchupRemotePreview; }
u8*   sMatchupRemotePreview;        ORIG(0x805FB3C8)
extern "C" { extern u8*   sMatchupRemoteData; }
u8*   sMatchupRemoteData;           ORIG(0x805FB3C0)
s32   sMatchupLocalDelay;           ORIG(0x805FB3E8)
extern "C" { extern s32   sMatchupRemoteDelay; }
s32   sMatchupRemoteDelay;          ORIG(0x805FB3E4)
extern "C" { extern u8    sMatchupRemoteReady; }
u8    sMatchupRemoteReady;          ORIG(0x805FB3B5)
s32   sMatchupOpponentWaiting;      ORIG(0x805FB3B8)   // non-zero once the opponent chose
u8    sMatchupLocalConfirmed;       ORIG(0x805FB3B3)
u8    sMatchupWaitPanelUp;          ORIG(0x805FB3B1)
u8    sMatchupReadyPanelUp;         ORIG(0x805FB3B0)
extern "C" { extern u8    sMatchupConnecting; }
u8    sMatchupConnecting;           ORIG(0x805FB3B2)
u8    sMatchupNamesShown;           ORIG(0x805FB3DE)
u8    sMatchupSearchShown = 1;      ORIG(0x805F9081)
u8    sMatchupLocalSpinner = 1;     ORIG(0x805F9080)
extern "C" { extern u8    sMatchupCountdownOn; }
u8    sMatchupCountdownOn;          ORIG(0x805FB414)
extern "C" { extern f32   sMatchupCountdown; }
f32   sMatchupCountdown;            ORIG(0x805FB410)
extern "C" { extern f32   sMatchupConnectTime; }
f32   sMatchupConnectTime;          ORIG(0x805FB3D8)
f32   sMatchupLocalPos[3]  = { -1.0f, -1.0f, -1.0f };   ORIG(0x805F9084)
f32   sMatchupRemotePos[3] = { -1.0f, -1.0f, -1.0f };   ORIG(0x805F9090)

static const f32 kCrouchOffset[3] = { 0.0f, 0.0f, -0.2f };   // 0x80345FFC
#define CONNECT_SECONDS 5.0f

#define W_PANEL         0x9631294E
#define W_PANEL_ROOT    0x4DD41D3D
#define W_WAIT          0x01AAFF52
#define W_READY         0xA3556852
#define W_HIGHLIGHT     0xCC13FD8B
#define W_STATUS_A      0xE24CF5B1
#define W_STATUS_B      0x00682601
#define W_NAMES         0x5AFA58C8
#define W_SEARCHING     0xAF32EE45

typedef void (*VisFn)(void*, s32);
static inline void Show(u8* obj, s32 mode) { (*(VisFn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, mode); }

// Keep a preview monster at its spot; lower it while it plays the crouch animation (13).
static void PlacePreview(u8* obj, f32 saved[3]) {
    f32* pos = (f32*)(obj + 0x68);
    if (saved[0] == -1.0f && saved[1] == -1.0f && saved[2] == -1.0f) {
        saved[0] = pos[0]; saved[1] = pos[1]; saved[2] = pos[2];
    }
    f32 p[3] = { saved[0], saved[1], saved[2] };
    void* anim = EntityHandle_Resolve(obj + 0x140, 0);
    if (anim != NULL && fn_8004E300(anim, 1) == 0xD) {
        p[0] += kCrouchOffset[0]; p[1] += kCrouchOffset[1]; p[2] += kCrouchOffset[2];
    }
    pos[0] = p[0]; pos[1] = p[1]; pos[2] = p[2];
    Show(obj, 0x18);
}

static void* Panel(void) {
    void* set = ScreenSetsCurrent(gScreenSets);
    return set != NULL ? ScreenSetFindWidget(set, W_PANEL) : NULL;
}

// Play an animation on one of the panel's sub-panels if it exists.
static BOOL PanelAnim(u32 child, u32 anim) {
    void* p = Panel();
    if (p == NULL || UIWidgetFindChild(p, W_PANEL_ROOT) == NULL || UIWidgetFindChild(p, child) == NULL) return FALSE;
    UIWidgetPlayAnim(p, anim);
    return TRUE;
}

static void SetStatus(BOOL visible) {
    UIElement_SetVisibleFlag(W_STATUS_A, visible);
    UIElement_SetVisibleFlag(W_STATUS_B, visible);
    MatchupShowStatus(!visible);
}

static void HideWaitPanel(void) {
    if (sMatchupWaitPanelUp && PanelAnim(W_WAIT, 0x4A36C76E)) sMatchupWaitPanelUp = 0;
}
static void HideReadyPanel(void) {
    if (sMatchupReadyPanelUp && PanelAnim(W_READY, 0xA51E8C39)) sMatchupReadyPanelUp = 0;
}
static void ClearHighlight(void) {
    if (void* p = Panel()) {
        UIElement_Reset(W_HIGHLIGHT);
        MatchupSetHighlight(p, W_HIGHLIGHT, FALSE);
    }
}

static void BuildMonsters(void) {
    EventPost(0x4D, NULL);
    PartInstance tmp;
    PartInit(&tmp);
    *(s32*)(gGame + 0xD62C) = 0;
    u8* remote = gGame + 0xAB98;
    MonsterCopyName(remote, sMatchupRemoteData + 0x898);
    for (s32 i = 0; i < 5; i++) {
        PartClear(&tmp);
        PartInstance* p = ((PartInstance**)(sMatchupRemoteData + 0x89C))[i];
        if (p != NULL && p->defIndex != -1) {
            PartSetDef(&tmp, p->defIndex);
            PartSetTier(&tmp, p->tier);
            PartSetQuality(&tmp, p->quality);
            PartSetEnhancement(&tmp, p->enhancement);
            PartSetDefect(&tmp, p->defect);
        }
        (*(void (**)(void*, s32, PartInstance*))(*(u8**)remote + 0x14))(remote, i, &tmp);
    }

    *(s32*)(gGame + 0xD630) = 1;
    u8* local = gGame + 0xACD4;
    for (s32 i = 0; i < 5; i++) {
        const SavedPart& s = gLocalParts[i];
        PartSetDef(&tmp, s.def);
        PartSetTier(&tmp, s.tier);
        PartSetQuality(&tmp, s.quality);
        PartSetEnhancement(&tmp, s.enhancement);
        PartSetDefect(&tmp, s.defect);
        (*(void (**)(void*, s32, PartInstance*))(*(u8**)local + 0x14))(local, i, &tmp);
    }
    MonsterSetName(local, gLocalMonsterName);

    UIElement_SetVisibleFlag(W_STATUS_A, 0);
    UIElement_SetVisibleFlag(W_STATUS_B, 0);
    MatchupShowStatus(FALSE);
    GameFlowSignal((s32)0xF7E43ED2, 0, 0);
    PartDestroy(&tmp, -1);
}

// 0x8013CFA8
void MatchupUpdate(void) {
    if (!MatchupIsActive()) return;

    if (sMatchupLocalPreview != NULL) PlacePreview(sMatchupLocalPreview, sMatchupLocalPos);
    if (sMatchupRemotePreview != NULL) PlacePreview(sMatchupRemotePreview, sMatchupRemotePos);

    if (sMatchupLocalPreview != NULL) {
        if (Creatures_GetCreatureLoaded() && !(*(u32*)(sMatchupLocalPreview + 0x64) & 2) && sMatchupLocalDelay == 0) {
            sMatchupRemoteData = (u8*)MatchupGetRemoteData();
            if (sMatchupRemoteData != NULL) {
                UIEntity_SwapEntity(sMatchupLocalPreview, sMatchupRemoteData);
                sMatchupLocalDelay = 3;
            }
        }
        if (sMatchupLocalDelay > 0 && --sMatchupLocalDelay == 0) {
            if (sMatchupLocalSpinner) {
                sMatchupLocalSpinner = 0;
                UIElement_SetVisibleFlag(0x363BBFFF, 0);
            }
            Show(sMatchupLocalPreview, 2);
        }
    }

    CreaturePreview_Enter();
    CreaturePreview_Leave();

    if (sMatchupRemotePreview != NULL) {
        if (!(*(u32*)(sMatchupRemotePreview + 0x64) & 2) && sMatchupRemoteReady && sMatchupRemoteDelay == 0) sMatchupRemoteDelay = 3;
        if (sMatchupRemoteDelay > 0 && --sMatchupRemoteDelay == 0) Show(sMatchupRemotePreview, 2);
    }

    if (sMatchupRemoteReady && sMatchupRemoteDelay <= 0) {
        if (sMatchupSearchShown) {
            sMatchupSearchShown = 0;
            UIElement_SetVisibleFlag(W_SEARCHING, 0);
        }
        if (sMatchupNamesShown != 1) {
            sMatchupNamesShown = 1;
            UIElement_SetVisibleFlag(W_NAMES, 1);
        }
        if (!sMatchupOpponentWaiting) {
            SetStatus(TRUE);
            if (sMatchupWaitPanelUp != 1 && PanelAnim(W_WAIT, 0x2F283883)) sMatchupWaitPanelUp = 1;
            if (void* p = Panel()) MatchupSetHighlight(p, W_HIGHLIGHT, TRUE);
            MatchupSetReady(sMatchupLocalConfirmed == 1);
        } else {
            HideWaitPanel();
            ClearHighlight();
            if (!sMatchupLocalConfirmed) {
                SetStatus(TRUE);
                if (sMatchupReadyPanelUp != 1 && PanelAnim(W_READY, 0x63CC8B0B)) sMatchupReadyPanelUp = 1;
            } else {
                MatchupSetReady(FALSE);
                HideReadyPanel();
                SetStatus(FALSE);
            }
        }
    } else {
        ClearHighlight();
        UIElement_SetVisibleFlag(0x6530D136, 0);
        if (sMatchupNamesShown) {
            sMatchupNamesShown = 0;
            UIElement_SetVisibleFlag(W_NAMES, 0);
        }
        if (sMatchupSearchShown != 1) {
            sMatchupSearchShown = 1;
            UIElement_SetVisibleFlag(W_SEARCHING, 1);
        }
        HideWaitPanel();
        HideReadyPanel();
        SetStatus(TRUE);
        if (!sMatchupLocalConfirmed) MatchupSetReady(FALSE);
    }

    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;

    // Countdown "0:SS"; at zero, press A for the player.
    if (sMatchupCountdownOn == 1) {
        void* w = ScreenSetFindWidget(set, 0x43538242);
        if (w != NULL && UIWidgetFindChild(w, 0x9D841CAA) != NULL) {
            void* text = UIWidgetFindChild(w, 0x29DD4A4E);
            if (text != NULL) {
                if (sMatchupCountdown == 0.0f) StatusFlags_Set(0x2000);
                char buf[0x20];
                SysSprintf(buf, "0:%0.02d", (s32)sMatchupCountdown);
                UISetText(text, buf, 1);
            }
        }
    }

    void* panel = ScreenSetFindWidget(set, W_PANEL);
    if (panel == NULL || UIWidgetFindChild(panel, W_PANEL_ROOT) == NULL) return;

    void* bar;
    if (sMatchupConnecting == 1 && UIWidgetFindChild(panel, 0xDE4906B0) != NULL &&
        (bar = UIWidgetFindChild(panel, 0x25E15199)) != NULL) {
        sMatchupConnectTime += gFrameTime;
        UISetProgress(bar, sMatchupConnectTime / CONNECT_SECONDS);
        if (sMatchupConnectTime / CONNECT_SECONDS >= 1.0f && !IsShowingError()) BuildMonsters();
    }

    if (UIWidgetFindChild(panel, 0x7CC42DED) == NULL) return;
    void* theirName = UIWidgetFindChild(panel, 0xC8487776);
    void* ourName = UIWidgetFindChild(panel, W_NAMES);
    if (theirName == NULL || ourName == NULL) return;
    if (gAlertPlayerWord != 0x40)
        UISetText(theirName, (const char*)(gPlayerNames + 0x340 + gAlertPlayerWord * 32), 1);
    UISetText(ourName, gLocalMonsterName, 1);
}

#include <math.h>
#include <stdint.h>
#include "game/node_ref.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "revolution.h"
#include <string.h>
#include "game/character.h"
#include "engine/engine.h"
#include <stdlib.h>

extern "C" {
u32   AlertGetLastError(void);                                         // 0x80140B58

void* ScreenSetFindElement(void* set, u32 hash);                       // 0x80198F18

const char* Matchup_GetLocalMonsterName(void);                                         // 0x8013E3F0 (returns &gLocalMonsterName)

u32    Matchup_IsLocalConfirmed(void);                                               // 0x8013E444 (returns sMatchupLocalConfirmed)

s32   Matchup_GetRemoteCharacter(void);                                               // 0x8013E44C (returns gMatchupRemoteCharacter)

const char* Matchup_GetMonsterNameText(void);                                         // 0x8013E774 (returns &gMonsterNameText)

void  Net_ClearConnectionFlags(s32 mask);                                           // 0x80140B8C (clears bits in gConnectionFlags)

extern s8   gMatchupTextBuffer[];        // 0x803F2098 (text buffer)

extern u8   gMatchupRemoteMonster[];        // 0x803F20C4

extern f32  lbl_80346014[];        // 0x80346014 (3-float offset)

extern u8   gNetPlayerData[];        // 0x80556E80

extern f32  gInspectWidgetPosX;          // 0x805F9070 (inspect widget position x, -1 = unset)

extern f32  lbl_805F9074;          // 0x805F9074

extern f32  lbl_805F9078;          // 0x805F9078

extern u8   sMatchupLocalSpinner;          // 0x805F9080

extern u8   sMatchupSearchShown;          // 0x805F9081


extern f32  lbl_805F9088;          // 0x805F9088

extern f32  lbl_805F908C;          // 0x805F908C


extern f32  lbl_805F9094;          // 0x805F9094

extern f32  lbl_805F9098;          // 0x805F9098

extern s32  lbl_805FB3A8;          // 0x805FB3A8

extern s32  lbl_805FB3AC;          // 0x805FB3AC

extern s8   gInspectOpponentFilled;          // 0x805FB390

extern s32  gInspectOpponentHideDelay;          // 0x805FB394



extern u8   sMatchupConnecting;          // 0x805FB3B2

extern u8*  sMatchupLocalPreview;          // 0x805FB3BC

extern u8*  sMatchupRemotePreview;          // 0x805FB3C8

extern u8* gMatchupRemoteCharacter;          // 0x805FB3CC

extern s32  gIsPostMatchupScreen;          // 0x805FB3E0

extern s32  sMatchupLocalDelay;          // 0x805FB3E8

extern f32  sMatchupCountdown;          // 0x805FB410

extern u8   sMatchupCountdownOn;          // 0x805FB414

extern u8*  gSaveSystem;          // 0x805FBBE0 (save block pointer)

extern f32  lbl_805FEFA0;          // 0x805FEFA0 (-1.0f sentinel)

extern f32  lbl_805FEFA4;          // 0x805FEFA4 (0.0f)

extern f32  lbl_805FEFB0;          // 0x805FEFB0 (-1.0f sentinel)
}

static const u32 kHashHealth = 0x3E22E495u;   // "health"

static const u32 kHashEnergy = 0x67E9BE17u;   // "energy"

static const u32 kHashAttack = 0xB738EABDu;   // "attack"

static const u32 kHashDefense = 0xE4E00B6Fu;  // "defense"

static const u32 kHashTimer = 0x9D841CAAu;    // "timer"

extern "C" {
void  NetError_PollAndAlert(void);                                              // 0x8014210C

BOOL  fn_80142358(void);                                              // 0x80142358

void  Net_Update(f32 a, f32 b);                                      // 0x801F33C8

BOOL  StatusFlags_Test(s32 flags);                                         // 0x801F56FC

extern f32     gMatchupCleanupTimer;        // 0x805FB424

extern f32     gInviteTimeLeft;        // 0x805FB428

extern f32     gFrameTime;        // 0x805FB918 (frame time step)

extern f32     gEventMgrTimeStep;        // 0x805FB91C
}

static const u32 kEventMatchupTimeout = 0x11A4EB2Bu;

// True when the button or pad combination that cancels the matchup countdown is pressed.
static inline BOOL MatchupCancelPressed(void) {
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) return 1;
    if ((StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0) return 1;
    return 0;
}

extern "C" {
s32    UIElement_HitTestCursor(void* el);                                                                  // 0x8019CD14

extern u8          lbl_80375C48[];        // 0x80375C48 (friend list hash tables at +0xE8/+0xF8/+0x108)

extern char        gNameEditBuffer[];        // 0x803F2230 (name edit buffer)
}

typedef void (*ObjFn)(u8*);

typedef void (*ObjIntFn)(u8*, s32);

extern "C" {
s32    Creatures_GetSelectedIndex(void);                                            // 0x801138F8

extern s32  gSelectedMPMonster;                  // 0x805F90A0
}

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C++" StringTable* gStringTable;    // 0x805FB910

extern "C" {
extern const char  gEmptyString[];           // 0x805F8200 (empty string)

extern f32         gNameCursorStartX;             // 0x805F90C0

extern f32         gNameCursorStartY;             // 0x805F90C4

extern f32         gNameCursorStartZ;             // 0x805F90C8

extern char        lbl_805F90CC[];           // 0x805F90CC

extern s32         gMPNameLength;             // 0x805FB408

extern s32         gMPNameInputActive;             // 0x805FB40C

void     FriendList_RefreshSlots(void);                                  // 0x8013AFF0

char*    strcpy(char* d, const char* s);

extern u32  gAlertPlayerWord;

extern u32  gFriendDisplayOrder[];

extern u32  gFriendSlotFlags[];

extern s32  gFriendListIndex;

s32   FriendCode_IsVerified(void);                                             // 0x80139FF0 (friend code verified flag == 1)

u64   FriendCodeInput_GetVerifiedCode(void);                                             // 0x8013A004 (verified friend code, hi:lo)

char* FriendCode_GetDashedText(void);                                             // 0x8013A010 (friend code display buffer)

void  GetFriendStatusString(s32 a, s32 b);                                     // 0x8013A0A4 (callback)

void  NetPlayerRecord_Clear(s32 a);                                            // 0x8013A654 (callback)

void  fn_8013A6F4(s32 a, s32 b);                                     // 0x8013A6F4 (callback)

void  OSLockMutex(u8* p);                                            // 0x8023A5B0

void  OSUnlockMutex(u8* p);                                            // 0x8023A68C

s32   fn_802E99C4(s32 a, void* cb1, s32 b, void* cb2, s32 c, void* cb3, s32 d);  // 0x802E99C4

s32   DWC_IsValidFriendData(u8* rec);                                          // 0x802FABA4 (record slot is unused)

void  DWC_CreateFriendKeyToken(u8* rec, u64 code);                                // 0x802FB13C (store a friend code)

extern u8   gConnectionLock[];         // 0x80556AB0 (connection lock object)

extern s32  gFriendListScrollOffset;           // 0x805FB360 (list scroll offset)

extern s32  gConnectionNesting;           // 0x805FBB48 (connection nesting counter)
}

// Virtual slot calls: the vtable pointer is read from the object, the callee gets the object as this.
typedef void (*VFnThis)(void*);

typedef void (*VFnThisS32)(void*, s32);

extern void* gNetDriver;              // 0x805FB964 network driver

extern s32  gMatchupRequestPending;               // 0x805FB378

extern s32  gInvitedFriendCodeHi;               // 0x805FB388 (invited code, high word)

extern s32  gInvitedFriendCodeLo;               // 0x805FB38C (invited code, low word)

extern f32  lbl_805FEFE8;               // 0x805FEFE8 float constant (countdown start)

extern u32  gAlertPlayerWord;           // 0x805F9030

extern "C" {
s32    UIElement_SetHitTestFlag(void* el, u32 flag);                              // 0x8019CC7C

s32    NetMatchTimer_IsRunning(void);                                            // 0x801F57C4

void   StatusFlags_Clear(s32 flags);                                       // 0x801F5714

void   NetDriver_SetConnected(void* arg);                                       // 0x801F5734

void   fn_801F5794(s32 a);                                           // 0x801F5794

void   NetDriver_SetServerMode(s32 flag);                                        // 0x801F51DC

void   NetMatchTimer_Stop(void);                                            // 0x801F57B8

BOOL    ScreenSet_HasScreen(void* set, void* w);
}

static const u32 kHashNAME = 0x68B693B2u;  // "NAME"

extern "C" {
extern u8 sMatchupLocalConfirmed;                  // 0x805FB3B3

extern s32 sMatchupOpponentWaiting;                 // 0x805FB3B8

extern u8* sMatchupRemoteData;                 // 0x805FB3C0

typedef s32 (*MonsterVFn)(u8* obj, s32 arg);

static const u32 kHashName = 0x68B693B2u;  // "NAME"

// Refreshes the name text element on the current screen set from the name buffer.
static void NameRefreshText(void) {
    u8* list = *(u8**)((u8*)gScreenSets + 0x88);
    if (list != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(list, kHashName);
        if (w != NULL) {
            u8* el = (u8*)UIWidgetFindChild(w, kHashName);
            if (el != NULL) UISetText(el, gNameEditBuffer, 1);
        }
    }
}
}

typedef void (*WidgetVFn)(void* self, s32 arg);

extern "C" {
void  fn_801F5814(s32 a);                                        // 0x801F5814

void* CharacterFind(s32 id);                                     // 0x800E876C

extern char gLocalMonsterName[];             // 0x803F2088 (local monster name)

extern char gMonsterNameText[];             // 0x803F2210 (monster name text buffer)

extern u8 gMatchupMonsterPreset[];               // 0x803F2250 (matchup monster preset copy, 0x45 bytes)

extern f32 gMonsterSelectPreviewX;                // 0x805F90A4

extern f32 gMonsterSelectPreviewY;                // 0x805F90A8

extern f32 gMonsterSelectPreviewZ;                // 0x805F90AC

extern u8 lbl_805FB3B4;                 // 0x805FB3B4

extern u8 sMatchupRemoteReady;                 // 0x805FB3B5

extern u8 gMatchupRemotePartsReceived;                 // 0x805FB3DC

extern u8 gCreaturePreviewActive;                 // 0x805FB3DD

extern u8 sMatchupNamesShown;                 // 0x805FB3DE

extern f32 gSelectedMonsterHealth;                // 0x805FB3F0 (selected monster health)

extern f32 gMyMonsterEnergy;                // 0x805FB3F4 (energy)

extern f32 gMyMonsterAttack;                // 0x805FB3F8 (attack)

extern f32 gSelectedMonsterDefense;                // 0x805FB3FC (defense)

extern s32 gMonsterSelectHideCountdown;                // 0x805FB400 (monster select hide countdown)

extern s32 gMatchupPushedScreenHash;                // 0x805FB430 (hash of the pushed matchup screen)

extern const f32 lbl_80346008[];        // 0x80346008 (3 floats: 0, 0, -0.2)
}

extern u8          lbl_803F2298[];            // 0x803F2298 (empty text)

extern "C" {
void   NetError_Init(void);                                             // 0x801420EC

extern s32     gCombatPartZoneLoaded[];         // 0x803C4E28 (combat part zone-loaded flags)

extern f32     lbl_805F90D0;           // 0x805F90D0

extern s32     gCombatPartZonesRequested;           // 0x805FB034

extern s32     gCombatPartZonesExpected;           // 0x805FB038 (number of combat part zones)

extern s32     gPendingResponseId;           // 0x805FB438

s32    LabBooks_SelectCreature(s32 v);

extern const char lbl_805F90D4[];

extern u8 lbl_805FB41C;
}

typedef s32 (*VSlotFn)(void* self, s32 arg);

static const u32 kHashAlertIcon     = 0x207AC964u;  // "Alert_icon"

extern "C" {
void     __register_global_object(void* obj, void (*dtor)(void*), void* handle);

u8*      XNonInventoryMonster_Construct(u8* p);                            // 0x8020EAD4

void     OwnedMonster_Delete(u8* p, s32 del);                   // 0x8020EB44 (deleting dtor)

extern f32 lbl_805FEFB4;   // 0x805FEFB4 (float constant)

extern f32 lbl_805FEFBC;   // 0x805FEFBC (float constant)

extern u8  lbl_803F2200[]; // 0x803F2200 (three-float block)

extern u8  lbl_803F20B8[]; // 0x803F20B8 (global object handle)

extern u8 lbl_803F2078[];  // 0x803F2078 (vec3 global)

extern u8 lbl_803F2220[];  // 0x803F2220 (vec3 global)

extern u8 lbl_803F2240[];  // 0x803F2240 (vec3 global)
}

extern u8 lbl_805FB398[];

extern u8 lbl_805FB39C[];

extern u8 lbl_805FB3A0[];

extern u8 lbl_805FB3A4[];

extern u8 lbl_805FB3C4[];

extern "C" f32 Matchup_GetOpponentFloat0(void);  // 0x8013E3FC

extern "C" f32 Matchup_GetOpponentFloat1(void);  // 0x8013E404

extern "C" f32 Matchup_GetOpponentFloat2(void);  // 0x8013E40C

extern "C" f32 Matchup_GetOpponentFloat3(void);  // 0x8013E414

extern "C" {
void fn_8013F394(s32 arg0);  // 0x8013F394
}

extern "C" {
// 0x8013BFA8
// Matchup teardown: when no error is up and the movie player is idle, stops it, clears the
// matchup state words and resets the alert word, then signals the matchup-exit event.
void MatchupCleanup(void) {
    if ((NetMatchTimer_IsRunning() == 0) && ((StatusFlags_Test(0x800) == 0) || (IsShowingError() != 0))) {
        if ((gNetDriver != NULL) && (*(u8*)((u8*)gNetDriver + 0xB0) == 0)) {
            (*(VFnThis*)(*(u8**)gNetDriver + 0x54))(gNetDriver);
        }
        gMatchupRequestPending = 0;
        NetDriver_SetConnected(NULL);
        fn_801F5794(0);
        NetDriver_SetServerMode(0);
        NetMatchTimer_Stop();
        gInvitedFriendCodeLo = 0;
        gAlertPlayerWord = 0x40;
        gInvitedFriendCodeHi = 0;
        StatusFlags_Clear(-1);
    }
    GameFlowSignal(0x32984033, 0, 0);
}

// 0x8013C06C
// Stores the name string into the active slot record (+0x340), clears bit 0 of +0x35C and
// sets the flag bit for the four slots that follow the current list index.
void NetSlot_SetName(u8* name) {
    u8* rec;
    s32 k;

    if (gAlertPlayerWord != 0x40) {
        rec = gNetPlayerData + (gAlertPlayerWord << 5);
        strcpy((char*)(rec + 0x340), (const char*)name);
        rec = gNetPlayerData + (gAlertPlayerWord << 5);
        *(u32*)(rec + 0x35C) &= ~1u;
        *(u32*)(rec + 0x358) &= ~0u;
        SaveManager_SaveOptions();
        for (k = 0; k < 4; k++) {
            u32 slot = gFriendDisplayOrder[gFriendListIndex + k];
            gFriendSlotFlags[slot] |= 1;
        }
        FriendList_RefreshSlots();
    }
}

// 0x8013C1A4
// Shows the four floaty elements of the selected row (hash tables at +0xD8/+0xE8/+0xF8/+0x108)
// and highlights the last one.
void FriendListShowFloaty(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* w = (u8*)ScreenSetFindWidget(set, 0x9DE0B3FEu);
    if (w == NULL) return;

    u8* a = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0xD8 + gFriendListScrollOffset * 4));
    if (a == NULL) return;
    (*(ObjIntFn*)(*(u8**)(a + 0x138) + 0x2C))(a, 2);

    u8* b = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0xE8 + gFriendListScrollOffset * 4));
    if (b != NULL) {
        (*(ObjIntFn*)(*(u8**)(b + 0x138) + 0x2C))(b, 2);
    }
    u8* c = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0xF8 + gFriendListScrollOffset * 4));
    if (c != NULL) {
        (*(ObjIntFn*)(*(u8**)(c + 0x138) + 0x2C))(c, 2);
    }
    u8* hashes = lbl_80375C48 + 0x108;
    u8* d = (u8*)UIWidgetFindChild(w, *(u32*)(hashes + gFriendListScrollOffset * 4));
    if (d != NULL) {
        (*(ObjIntFn*)(*(u8**)(d + 0x138) + 0x2C))(d, 2);
        MatchupSetHighlight(w, *(u32*)(hashes + gFriendListScrollOffset * 4), TRUE);
    }
}

// 0x8013C2E4
// Hides the 4 friend-list floaty entries (hide slot 2 on the name widget, plus slots 0xC/0x30
// on the other two) unless they are active and `force` != 1.
void FriendListHideFloaty(BOOL force) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* w = (u8*)ScreenSetFindWidget(set, 0x9DE0B3FEu);
    if (w == NULL) return;
    for (s32 i = 0; i < 4; i++) {
        u8* a = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0xE8 + i * 4));
        u8* b = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0xF8 + i * 4));
        u8* c = (u8*)UIWidgetFindChild(w, *(u32*)(lbl_80375C48 + 0x108 + i * 4));
        if (a != NULL && ((u32)force == 1 || UIElement_HitTestCursor(a) == 0)) {
            (*(ObjIntFn*)(*(u8**)(a + 0x138) + 0x30))(a, 2);
            if (b != NULL) {
                (*(ObjFn*)(*(u8**)(b + 0x138) + 0xC))(b);
                (*(ObjIntFn*)(*(u8**)(b + 0x138) + 0x30))(b, 2);
            }
            if (c != NULL) {
                (*(ObjFn*)(*(u8**)(c + 0x138) + 0xC))(c);
                (*(ObjIntFn*)(*(u8**)(c + 0x138) + 0x30))(c, 2);
            }
        }
    }
}

// 0x8013C464
// Adds the verified friend code to the first free friend record, with the display name,
// flag bit 0 set; saves the options.
void FriendsListAddFriend(void) {
    if (FriendCode_IsVerified() == 0) return;

    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;
    u64 code = FriendCodeInput_GetVerifiedCode();
    for (s32 i = 0; i < 64; i++) {
        if (DWC_IsValidFriendData(gNetPlayerData + 0x40 + i * 0xC) == 0) {
            DWC_CreateFriendKeyToken(gNetPlayerData + i * 0xC + 0x40, code);
            u8* e = gNetPlayerData + i * 0x20;
            strcpy((char*)(e + 0x340), FriendCode_GetDashedText());
            *(u32*)(e + 0x354) = (u32)code;
            *(u32*)(e + 0x350) = (u32)(code >> 32);
            *(u32*)(e + 0x35C) = *(u32*)(e + 0x35C) | 1;
            break;
        }
    }
    SaveManager_SaveOptions();
    fn_802E99C4(0, (void*)fn_8013A6F4, 0, (void*)GetFriendStatusString, 0, (void*)NetPlayerRecord_Clear, 0);
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
}

// 0x8013C600
// Once per opponent inspect: caches three float values from the inspect widget (only while they
// still hold the sentinel) and selects section 0x7B89ED91. Skipped when the last alert error is 0x7B89ED91.
void InspectOpponentInit(void) {
    void* set;
    void* w;
    void* c;

    if (AlertGetLastError() != 0x7B89ED91U) {
        gInspectOpponentFilled = 0;
        gInspectOpponentHideDelay = 0;
        set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            w = ScreenSetFindWidget(set, 0xFEE5B157U);
            if (w != NULL) {
                c = UIWidgetFindChild(w, 0x60B15D91U);
                if (c != NULL && gInspectWidgetPosX == lbl_805FEFA0 && lbl_805F9074 == lbl_805FEFA0 &&
                    lbl_805F9078 == lbl_805FEFA0) {
                    gInspectWidgetPosX = *(f32*)((u8*)c + 0x68);
                    lbl_805F9074 = *(f32*)((u8*)c + 0x6C);
                    lbl_805F9078 = *(f32*)((u8*)c + 0x70);
                }
            }
        }
        SetMPSection(0x7B89ED91U);
    }
}

// 0x8013C6CC
// Script callback InspectOpponentUpdate: while a matchup is active, fills the stat bars and name
// text once, keeps the inspect widget positioned (with the +0x80346014 offset while its animation
// is in state 13), and updates the matchup ready flag and the countdown text.
void InspectOpponentUpdate(void) {
    typedef void (*Fn)(u8*, s32);
    if (MatchupIsActive() == 0) return;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* widget = (u8*)ScreenSetFindWidget(set, 0xFEE5B157u);
    if (widget != NULL) {
        if (gInspectOpponentFilled == 0) {
            gInspectOpponentFilled = 1;
            u8* bar = (u8*)UIWidgetFindChild(widget, kHashHealth);
            if (bar != NULL) UISetProgress(bar, Matchup_GetOpponentFloat0());
            bar = (u8*)UIWidgetFindChild(widget, kHashEnergy);
            if (bar != NULL) UISetProgress(bar, Matchup_GetOpponentFloat1());
            bar = (u8*)UIWidgetFindChild(widget, kHashAttack);
            if (bar != NULL) UISetProgress(bar, Matchup_GetOpponentFloat2());
            bar = (u8*)UIWidgetFindChild(widget, kHashDefense);
            if (bar != NULL) UISetProgress(bar, Matchup_GetOpponentFloat3());
            bar = (u8*)UIWidgetFindChild(widget, 0x2EADCD52u);
            if (bar != NULL) UISetText(bar, Matchup_GetLocalMonsterName(), 1);
        }
        u8* el = (u8*)UIWidgetFindChild(widget, 0x60B15D91u);
        if (el != NULL) {
            if (lbl_805FEFA0 == gInspectWidgetPosX) {
                gInspectWidgetPosX = *(f32*)(el + 0x68);
                lbl_805F9074 = *(f32*)(el + 0x6C);
                lbl_805F9078 = *(f32*)(el + 0x70);
            }
            UIEntity_SwapEntity(el, (void*)(intptr_t)Matchup_GetRemoteCharacter());
            f32 pos[3];
            pos[1] = lbl_805F9074;
            pos[0] = gInspectWidgetPosX;
            pos[2] = lbl_805F9078;
            void* anim = EntityHandle_Resolve(el + 0x140, 0);
            if (anim != NULL && fn_8004E300(anim, 1) == 0xD) {
                pos[0] = pos[0] + lbl_80346014[0];
                pos[1] = pos[1] + lbl_80346014[1];
                pos[2] = pos[2] + lbl_80346014[2];
            }
            *(f32*)(el + 0x68) = pos[0];
            *(f32*)(el + 0x6C) = pos[1];
            *(f32*)(el + 0x70) = pos[2];
            (*(Fn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
            if (!(*(s32*)(el + 0x64) & 2) && gInspectOpponentHideDelay == 0) gInspectOpponentHideDelay = 3;
            if (gInspectOpponentHideDelay > 0) {
                gInspectOpponentHideDelay = gInspectOpponentHideDelay - 1;
                if (gInspectOpponentHideDelay == 0) {
                    UIElement_SetVisibleFlag(0x379F79BDu, 0);
                    (*(Fn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
                }
            }
        }
    }
    if (Matchup_IsLocalConfirmed() == 1) MatchupSetReady(1);
    else MatchupSetReady(0);
    if (sMatchupCountdownOn == 1) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0x43538242u);
        if (w != NULL && UIWidgetFindChild(w, kHashTimer) != NULL) {
            u8* txt = (u8*)UIWidgetFindChild(w, 0x29DD4A4Eu);
            if (txt != NULL) {
                if (lbl_805FEFA4 == sMatchupCountdown) StatusFlags_Set(0x2000);
                char buf[16];
                SysSprintf(buf, "0:%0.02d", (s32)sMatchupCountdown);
                UISetText(txt, buf, 1);
            }
        }
    }
}

// 0x8013CA54
// Resets the global vec3 to (0, 1, 0).
void fn_8013CA54(void) {
    *(f32*)(lbl_803F2078 + 0x0) = 0.0f;
    *(f32*)(lbl_803F2078 + 0x4) = 1.0f;
    *(f32*)(lbl_803F2078 + 0x8) = 0.0f;
}

// 0x8013CA74
// Script callback: resets the matchup state, opens the "inventory"/"creatures" lab book section
// and copies the 0x45-byte matchup monster preset (record at gGameDb data +0x9180, +0x35C) into
// gMatchupMonsterPreset.
void MatchupPreInit(void) {
    gLocalMonsterName[0] = 0;
    sMatchupOpponentWaiting = 0;
    sMatchupLocalConfirmed = 0;
    sMatchupCountdownOn = 0;
    lbl_805FB3B4 = 0;
    sMatchupRemoteReady = 0;
    gMatchupRemotePartsReceived = 0;
    gCreaturePreviewActive = 0;
    sMatchupNamesShown = 0;
    (*(s32*)&gMatchupRemoteCharacter) = 0;
    gIsPostMatchupScreen = 0;
    InitLabBooks();
    SetBook(0xF5EF54D9u);     // "inventory"
    SetSection(0xE5368B8Bu);  // "creatures"

    u8* src = *(u8**)(gGameDb->data + 0x9180) + 0x35C + 4;
    for (s32 k = 0; k <= 0x30; k += 4) *(u32*)(gMatchupMonsterPreset + k) = *(u32*)(src + k);
    for (s32 k = 0x34; k <= 0x44; k++) gMatchupMonsterPreset[k] = src[k];

    fn_8013F394(0);
    MatchupSetReady(0);
    fn_801F5794(1);
    fn_801F5814(0);
}

// 0x8013CC60
// Script callback MatchupInit: resets the matchup UI state, caches the two screen elements'
// positions, fills the name/stat texts of the matchup widget, then clears two flag bits and
// switches to the MP section with hit boxes on. Does nothing while the last alert is 0x9D31BDAB.
void MatchupInit(void) {
    if (AlertGetLastError() == 0x9D31BDABu) return;
    sMatchupReadyPanelUp = 0;
    sMatchupWaitPanelUp = 0;
    sMatchupConnecting = 0;
    sMatchupLocalSpinner = 1;
    sMatchupSearchShown = 1;
    sMatchupLocalDelay = 0;
    gIsPostMatchupScreen = 1;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* el = (u8*)ScreenSetFindElement(set, 0x8FB60C54u);
        sMatchupLocalPreview = el;
        if (el != NULL && lbl_805FEFB0 == sMatchupLocalPos[0] && lbl_805FEFB0 == lbl_805F9088 && lbl_805FEFB0 == lbl_805F908C) {
            sMatchupLocalPos[0] = *(f32*)(el + 0x68);
            lbl_805F9088 = *(f32*)(el + 0x6C);
            lbl_805F908C = *(f32*)(el + 0x70);
        }
        el = (u8*)ScreenSetFindElement(set, 0x6530D136u);
        sMatchupRemotePreview = el;
        if (el != NULL) {
            sMatchupRemotePos[0] = *(f32*)(el + 0x68);
            lbl_805F9094 = *(f32*)(el + 0x6C);
            lbl_805F9098 = *(f32*)(el + 0x70);
        }
        if ((*(s32*)&gMatchupRemoteCharacter) != 0) *(s32*)(gMatchupRemoteMonster + 0x44) = 0x39;
        u8* widget = (u8*)ScreenSetFindWidget(set, 0x9631294Eu);
        if (widget != NULL && UIWidgetFindChild(widget, 0x4DD41D3Du) != NULL) {
            u8* a = (u8*)UIWidgetFindChild(widget, 0x514126CCu);
            u8* b = (u8*)UIWidgetFindChild(widget, 0xC3F30972u);
            if (a != NULL && b != NULL) {
                UISetText(a, (const char*)(gNetPlayerData + 0xB40), 1);
                UISetText(b, Matchup_GetMonsterNameText(), 1);
            }
            char buf[16];
            a = (u8*)UIWidgetFindChild(widget, 0x9C492A14u);
            b = (u8*)UIWidgetFindChild(widget, 0x674FFA87u);
            if (a != NULL && b != NULL) {
                SysSprintf(buf, "%d", *(s32*)(gSaveSystem + 0xA28));
                UISetText(a, buf, 1);
                SysSprintf(buf, "%d", *(s32*)(gSaveSystem + 0xA2C));
                UISetText(b, buf, 1);
            }
            a = (u8*)UIWidgetFindChild(widget, 0xC8487776u);
            if (a != NULL) UISetText(a, (const char*)gMatchupTextBuffer, 1);
            a = (u8*)UIWidgetFindChild(widget, 0xEBD7F8E4u);
            b = (u8*)UIWidgetFindChild(widget, 0xDA859649u);
            if (a != NULL && b != NULL) {
                SysSprintf(buf, "%d", lbl_805FB3A8);
                UISetText(a, buf, 1);
                SysSprintf(buf, "%d", lbl_805FB3AC);
                UISetText(b, buf, 1);
            }
        }
    }
    Net_ClearConnectionFlags(0x10);
    Net_ClearConnectionFlags(8);
    SetMPSection(0x9D31BDABu);
    SetHitBoxes(1);
}

// 0x8013DD1C
// Posts event 0x40 and clears the two monster-change flags.
void SendMonsterChangePacket(void) {
    EventPost(0x40, NULL);
    sMatchupOpponentWaiting = 0;
    sMatchupLocalConfirmed = 0;
}

// 0x8013DD50
// Accept button for a matchup: posts event 0x41 and sets the accepted flag.
void MatchupAcceptFight(void) {
    EventPost(0x41, NULL);
    sMatchupOpponentWaiting = 1;
}

// 0x8013DD80
// Cancel button for a matchup: posts event 0x42 and clears the flags.
void MatchupCancel(void) {
    EventPost(0x42, NULL);
    sMatchupOpponentWaiting = 0;
    sMatchupLocalConfirmed = 0;
}

// 0x8013DDB4
// Per-frame matchup update: fetches the remote monster once the local creature is loaded,
// counts down the wait timer and then plays the follow-up virtual call on the monster object.
void MatchupShowMyMonster(void) {
    if (sMatchupLocalPreview != NULL) {
        if (Creatures_GetCreatureLoaded() != 0 && !(*(u32*)(sMatchupLocalPreview + 0x64) & 2) && sMatchupLocalDelay == 0) {
            u8* remote = (u8*)MatchupGetRemoteData();
            sMatchupRemoteData = remote;
            if (remote != NULL) {
                UIEntity_SwapEntity(sMatchupLocalPreview, remote);
                sMatchupLocalDelay = 3;
            }
        }
        if (sMatchupLocalDelay > 0) {
            sMatchupLocalDelay -= 1;
            if (sMatchupLocalDelay == 0) {
                if (sMatchupLocalSpinner != 0) {
                    sMatchupLocalSpinner = 0;
                    UIElement_SetVisibleFlag(0x363BBFFF, 0);
                }
                (*(MonsterVFn*)(*(u8**)(sMatchupLocalPreview + 0x138) + 0x2C))(sMatchupLocalPreview, 2);
            }
        }
    }
}

// 0x8013E264
// Enables the three hit-test groups when arg0 == 1, otherwise disables them.
void Matchup_EnableHitBoxes(s32 arg0) {
    if ((u32)arg0 == 1U) {
        UIGroup_EnableHitTest(0x4DD41D3DU);
        UIGroup_EnableHitTest(0x4D2C3770U);
        UIGroup_EnableHitTest(0x7CC42DEDU);
        return;
    }
    UIGroup_DisableHitTest(0x4DD41D3DU);
    UIGroup_DisableHitTest(0x4D2C3770U);
    UIGroup_DisableHitTest(0x7CC42DEDU);
}

}

// 0x8013E3D0
extern "C" void Matchup_SetOpponentFloat0(f32 f1) {
    *(f32*)lbl_805FB398 = f1;
}

// 0x8013E3D8
extern "C" void Matchup_SetOpponentFloat1(f32 f1) {
    *(f32*)lbl_805FB39C = f1;
}

// 0x8013E3E0
extern "C" void Matchup_SetOpponentFloat2(f32 f1) {
    *(f32*)lbl_805FB3A0 = f1;
}

// 0x8013E3E8
extern "C" void Matchup_SetOpponentFloat3(f32 f1) {
    *(f32*)lbl_805FB3A4 = f1;
}

// 0x8013E3FC
extern "C" f32 Matchup_GetOpponentFloat0(void) {
    return *(f32*)lbl_805FB398;
}

// 0x8013E404
extern "C" f32 Matchup_GetOpponentFloat1(void) {
    return *(f32*)lbl_805FB39C;
}

// 0x8013E40C
extern "C" f32 Matchup_GetOpponentFloat2(void) {
    return *(f32*)lbl_805FB3A0;
}

// 0x8013E414
extern "C" f32 Matchup_GetOpponentFloat3(void) {
    return *(f32*)lbl_805FB3A4;
}

// 0x8013E41C
extern "C" void fn_8013E41C(s32 a3) {
    lbl_805FB3A8 = a3;
}

// 0x8013E424
extern "C" void fn_8013E424(s32 a3) {
    lbl_805FB3AC = a3;
}

// 0x8013E42C
extern "C" void Matchup_SetRemoteReady(s32 a3) {
    sMatchupRemoteReady = (u8)a3;
}

// 0x8013E434
extern "C" void Matchup_SetOpponentWaiting(s32 a3) {
    sMatchupOpponentWaiting = a3;
}

// 0x8013E43C
extern "C" void Matchup_SetLocalConfirmed(s32 a3) {
    sMatchupLocalConfirmed = (u8)a3;
}

// 0x8013E454
extern "C" void fn_8013E454(s32 a3) {
    *(s32*)lbl_805FB3C4 = a3;
}

// 0x8013E45C
extern "C" void Matchup_SetRemotePartsReceived(s32 a3) {
    gMatchupRemotePartsReceived = (u8)a3;
}

extern "C" {
// 0x8013E46C
// Same as World_StaticInit for the second global object: sets its three-float block, runs its init, then
// registers its deleting destructor.
void fn_8013E46C(void) {
    u8* st = lbl_803F2200;
    *(f32*)(st + 0x0) = lbl_805FEFB4;
    *(f32*)(st + 0x4) = lbl_805FEFBC;
    *(f32*)(st + 0x8) = lbl_805FEFB4;
    XNonInventoryMonster_Construct(gMatchupRemoteMonster);
    __register_global_object(gMatchupRemoteMonster, (void (*)(void*))OwnedMonster_Delete, lbl_803F20B8);
}

// 0x8013E4D0
// Script callback: monster select screen set-up. Resets the displayed stats, remembers the
// preview's position and fills the stat bars (health, energy, attack, defense), the monster name
// and the "n/m" counter, then enters the multiplayer section.
void MonsterSelectInit(void) {
    if ((u32)AlertGetLastError() == 0x13E20C39u) return;
    gMonsterSelectHideCountdown = 0;
    gSelectedMonsterHealth = 0.0f;
    gMyMonsterEnergy = 0.0f;
    gMyMonsterAttack = 0.0f;
    gSelectedMonsterDefense = 0.0f;
    gMonsterNameText[0] = 0;
    if (WeArePostMatchupScreen() == 0) gSelectedMPMonster = -1;

    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* root = ScreenSetFindWidget(set, 0x2C434515u);
        if (root != NULL) {
            u8* preview = (u8*)UIWidgetFindChild(root, 0x60B15D91u);
            if (preview != NULL && gMonsterSelectPreviewX == -1.0f && gMonsterSelectPreviewY == -1.0f && gMonsterSelectPreviewZ == -1.0f) {
                gMonsterSelectPreviewX = *(f32*)(preview + 0x68);
                gMonsterSelectPreviewY = *(f32*)(preview + 0x6C);
                gMonsterSelectPreviewZ = *(f32*)(preview + 0x70);
            }
            void* bar = UIWidgetFindChild(root, 0x3E22E495u);  // "Health"
            if (bar != NULL) {
                gSelectedMonsterHealth = Creatures_GetCurrentHP();
                UISetProgress(bar, gSelectedMonsterHealth);
            }
            bar = UIWidgetFindChild(root, 0x67E9BE17u);  // "energy"
            if (bar != NULL) {
                gMyMonsterEnergy = Creatures_GetCurrentEnergy();
                UISetProgress(bar, gMyMonsterEnergy);
            }
            bar = UIWidgetFindChild(root, 0xB738EABDu);  // "attack"
            if (bar != NULL) {
                gMyMonsterAttack = Creatures_GetCurrentAttack();
                UISetProgress(bar, gMyMonsterAttack);
            }
            bar = UIWidgetFindChild(root, 0xE4E00B6Fu);  // "Defense"
            if (bar != NULL) {
                gSelectedMonsterDefense = Creatures_GetCurrentDefense();
                UISetProgress(bar, gSelectedMonsterDefense);
            }
            void* nameText = UIWidgetFindChild(root, 0x2EADCD52u);
            if (nameText != NULL) {
                SysSprintf(gMonsterNameText, "%s", (const char*)Creatures_GetMonsterName());
                UISetText(nameText, gMonsterNameText, 1);
            }
            void* counter = UIWidgetFindChild(root, 0x524A7A53u);
            if (counter != NULL) {
                char buf[24];
                s32 n = Creatures_GetSelectedIndex();
                SysSprintf(buf, "%d/%d", n + 1, *(s32*)(gSaveSystem + 0x10E8));
                UISetText(counter, buf, 1);
            }
        }
    }
    SetMPSection(0x13E20C39u);
    SetHitBoxes(1);
}

// 0x8013E764
// Copies the monster name a0 into the monster name buffer and returns the buffer.
char* SetMyMonsterName(const char* a0) {
    return strcpy(gMonsterNameText, a0);
}

// 0x8013E898
// Script callback: per-frame update of the monster select preview. Keeps the preview monster at
// its saved position (lowered while it plays animation 13), refreshes its visibility and, after
// the hide countdown (gMonsterSelectHideCountdown) runs out, hides the stat overlay and the preview.
void MonsterSelectUpdate(void) {
    if (MatchupIsActive() == 0) return;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* root = ScreenSetFindWidget(set, 0x2C434515u);
    if (root == NULL) return;
    u8* preview = (u8*)UIWidgetFindChild(root, 0x60B15D91u);
    if (preview == NULL) return;

    if (gMonsterSelectPreviewX == -1.0f) {
        gMonsterSelectPreviewX = *(f32*)(preview + 0x68);
        gMonsterSelectPreviewY = *(f32*)(preview + 0x6C);
        gMonsterSelectPreviewZ = *(f32*)(preview + 0x70);
    }
    UIEntity_SwapEntity(preview, CharacterFind((s32)0xA9638202u));
    f32 pos[3] = { gMonsterSelectPreviewX, gMonsterSelectPreviewY, gMonsterSelectPreviewZ };
    void* anim = EntityHandle_Resolve(preview + 0x140, 0);
    if (anim != NULL && fn_8004E300(anim, 1) == 0xD) {
        pos[0] += lbl_80346008[0];
        pos[1] += lbl_80346008[1];
        pos[2] += lbl_80346008[2];
    }
    *(f32*)(preview + 0x68) = pos[0];
    *(f32*)(preview + 0x6C) = pos[1];
    *(f32*)(preview + 0x70) = pos[2];
    (*(WidgetVFn*)(*(u8**)(preview + 0x138) + 0x2C))(preview, 0x18);

    if (!(*(u32*)(preview + 0x64) & 2) && gMonsterSelectHideCountdown == 0) gMonsterSelectHideCountdown = 3;
    if (gMonsterSelectHideCountdown > 0) {
        gMonsterSelectHideCountdown -= 1;
        if (gMonsterSelectHideCountdown == 0) {
            UIElement_SetVisibleFlag(0x379F79BDu, 0);
            (*(WidgetVFn*)(*(u8**)(preview + 0x138) + 0x2C))(preview, 2);
        }
    }
}

// 0x8013EA68
// Script callback: true when the current lab selection equals gSelectedMPMonster.
ScriptValue CurrentlySelected(void) {
    return Creatures_GetSelectedIndex() == gSelectedMPMonster;
}

// 0x8013EA98
// Switches the current MP monster to gSelectedMPMonster when it differs from Creatures_GetSelectedIndex().
void SetCurrentMPMonster(void) {
    s32 idx = gSelectedMPMonster;
    if (idx != Creatures_GetSelectedIndex()) {
        LabBooks_SelectCreature(idx);
    }
}

// 0x8013EAFC
// Resets the global vec3 to (0, 1, 0).
void fn_8013EAFC(void) {
    *(f32*)(lbl_803F2220 + 0x0) = 0.0f;
    *(f32*)(lbl_803F2220 + 0x4) = 1.0f;
    *(f32*)(lbl_803F2220 + 0x8) = 0.0f;
}

// 0x8013EB3C
// Opens the scientist-name screen: clears the edit buffer, captures the name field's original
// colour on first use, sets the header text from the string table (index 0x5A4) and the name
// text to its default.
void EnterScientistNameInit(void) {
    gNameEditBuffer[0] = 0;
    gMPNameLength = 0;
    void* set = *(void**)((u8*)gScreenSets + 0x88);
    if (set != NULL) {
        void* w = ScreenSetFindWidget(set, 0x68B693B2u);   // "NAME"
        if (w != NULL) {
            void* title = UIWidgetFindChild(w, 0x2D6ECFDEu);
            void* field = UIWidgetFindChild(w, 0xC0E2E2ABu);
            if (title != NULL && field != NULL) {
                if (gNameCursorStartX == -1.0f) {
                    gNameCursorStartX = *(f32*)((u8*)field + 0x68);
                    gNameCursorStartY = *(f32*)((u8*)field + 0x6C);
                    gNameCursorStartZ = *(f32*)((u8*)field + 0x70);
                }
                const char* text;
                if (gStringTable->strings != NULL && gStringTable->count > 0x5A4) {
                    text = gStringTable->strings[0x5A4];
                } else {
                    text = gEmptyString;
                }
                UISetText(title, text, 1);
            }
            void* name = UIWidgetFindChild(w, 0x68B693B2u);   // "NAME"
            if (name != NULL) UISetText(name, lbl_805F90CC, 1);
        }
    }
    gMPNameInputActive = 1;
}

// 0x8013EC64
// Name entry confirm: empty name signals one flow event; otherwise the name is stored in the
// player data (+0xB40), options are saved, and another flow event is signalled.
void CheckName(void) {
    if (gNameEditBuffer[0] == 0) {
        GameFlowSignal(0x68F56B4B, 0, 0);
        return;
    }
    strcpy((char*)(gNetPlayerData + 0xB40), gNameEditBuffer);
    SaveManager_SaveOptions();
    GameFlowSignal(0x72C954E3, 0, 0);
}

// 0x8013ECD4
// Appends one character (*a0) to the name buffer (max 15) and refreshes the name widget.
void MPNameAddLetter(u8* a0) {
    s32 idx = gMPNameLength;
    u8* screens;
    if ((u32)idx >= 0xFU) {
        return;
    }
    gNameEditBuffer[idx] = (char)*a0;
    gMPNameLength = idx + 1;
    gNameEditBuffer[idx + 1] = 0;
    screens = *(u8**)((u8*)gScreenSets + 0x88);
    if (screens != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(screens, kHashNAME);
        if (w != NULL) {
            u8* child = (u8*)UIWidgetFindChild(w, kHashNAME);
            if (child != NULL) {
                UISetText(child, gNameEditBuffer, 1);
            }
        }
    }
}

// 0x8013ED6C
// Deletes the last letter of the multiplayer name entry and refreshes the name text.
void MPNameDeleteLetter(void) {
    if (gMPNameLength != 0) {
        gMPNameLength -= 1;
        gNameEditBuffer[gMPNameLength] = 0;
        NameRefreshText();
    }
}

// 0x8013EDFC
// Script callback: moves the name-entry cursor widget. With an empty name it sits at the default
// position; otherwise it is placed at the world position of the "NAME" child transformed by that
// widget's matrix (3x4 at +0x17C), offset 2.0 in x.
void MPNameEntryUpdateCursor(void) {
    u8* set = *(u8**)((u8*)gScreenSets + 0x88);
    if (set == NULL) return;
    void* root = ScreenSetFindWidget(set, 0x68B693B2u);  // "NAME"
    if (root == NULL) return;
    u8* name = (u8*)UIWidgetFindChild(root, 0x68B693B2u);
    u8* cursor = (u8*)UIWidgetFindChild(root, 0xC0E2E2ABu);
    if (cursor == NULL || name == NULL) return;

    if (gNameEditBuffer[0] == 0) {
        *(f32*)(cursor + 0x68) = gNameCursorStartX;
        *(f32*)(cursor + 0x6C) = gNameCursorStartY;
        *(f32*)(cursor + 0x70) = gNameCursorStartZ;
        return;
    }
    f32 x = *(f32*)(name + 0x1D4);
    f32 y = *(f32*)(name + 0x1D8);
    f32 z = *(f32*)(name + 0x1DC);
    f32 px = *(f32*)(name + 0x1A0) + (*(f32*)(name + 0x194) * z + (*(f32*)(name + 0x17C) * x + *(f32*)(name + 0x188) * y));
    *(f32*)(cursor + 0x68) = 2.0f + px;
    *(f32*)(cursor + 0x6C) = gNameCursorStartY;
    *(f32*)(cursor + 0x70) = gNameCursorStartZ;
}

// 0x8013EF74
// Adds a space to the multiplayer name entry (up to 15 chars) and refreshes the name text.
void MPNameAddSpace(void) {
    s32 n = gMPNameLength;
    if (n != 0 && (u32)n < 0xF) {
        gNameEditBuffer[n] = 0x20;
        gMPNameLength = n + 1;
        gNameEditBuffer[n + 1] = 0;
        NameRefreshText();
    }
}

// 0x8013F014
// Resets the global vec3 to (0, 1, 0).
void fn_8013F014(void) {
    *(f32*)(lbl_803F2240 + 0x0) = 0.0f;
    *(f32*)(lbl_803F2240 + 0x4) = 1.0f;
    *(f32*)(lbl_803F2240 + 0x8) = 0.0f;
}

// 0x8013F034
// Resets the multiplayer state: clears the combat part zone flags, the zone counters, audio and
// friend-list state, and the pending response and cursor values.
void MultiPlayerInit(void) {
    s32 i;

    for (i = 0; i < gCombatPartZonesExpected; i++) {
        gCombatPartZoneLoaded[i] = 0;
    }
    gCombatPartZonesExpected = 0;
    gCombatPartZonesRequested = 0;
    StatusFlags_Clear(-1);
    fn_801F5814(0);
    PauseSFX(1U);
    FriendListPreInit();
    lbl_805F90D0 = 10.0f;
    NetError_Init();
    gPendingResponseId = 0;
    gMatchupCleanupTimer = 0.0f;
    gInviteTimeLeft = 0.0f;
    MultiplayerCleanup();
}

// 0x8013F160
// Per-frame timers: the matchup cleanup countdown (runs MatchupCleanup at zero) and the second
// countdown that raises the matchup timeout event unless an error or the cancel input is active.
void Matchup_UpdateTimers(void) {
    Net_Update(gFrameTime, gEventMgrTimeStep);
    NetError_PollAndAlert();
    if (gMatchupCleanupTimer > 0.0f) {
        f32 t = gMatchupCleanupTimer - gFrameTime;
        gMatchupCleanupTimer = t;
        if (t <= 0.0f) {
            gMatchupCleanupTimer = 0.0f;
            MatchupCleanup();
        }
    }
    if (gInviteTimeLeft > 0.0f) {
        if (IsShowingError() == 0 && !MatchupCancelPressed()) {
            f32 t = gInviteTimeLeft - gFrameTime;
            gInviteTimeLeft = t;
            if (t <= 0.0f) {
                gInviteTimeLeft = 0.0f;
                GameFlowSignal((s32)kEventMatchupTimeout, 0, 0);
            }
        } else {
            gInviteTimeLeft = 0.0f;
        }
    }
}

// 0x8013F2A4
// Shows the matchup "ready" state on the countdown widget. Going ready starts the 60 s-style
// countdown and calls slot 0x2C of the widget; un-ready calls slot 0x30 and clears the flag.
void MatchupSetReady(BOOL ready) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    u8* panel;
    u8* btn;

    if (set == NULL) return;
    panel = (u8*)ScreenSetFindWidget(set, 0x43538242u);
    if (panel == NULL) return;
    if (UIWidgetFindChild(panel, 0x29DD4A4Eu) == NULL) return;
    btn = (u8*)UIWidgetFindChild(panel, 0x9D841CAAu);
    if (btn == NULL) return;

    if ((u32)ready == 1u) {
        if (sMatchupCountdownOn == 0) {
            sMatchupCountdown = lbl_805FEFE8;
            (*(VFnThisS32*)(*(u8**)(btn + 0x138) + 0x2C))(btn, 2);
            sMatchupCountdownOn = 1;
        }
    } else if (sMatchupCountdownOn == 1) {
        (*(VFnThisS32*)(*(u8**)(btn + 0x138) + 0x30))(btn, 2);
        sMatchupCountdownOn = 0;
    }
}

// 0x8013F394
// Sets the text of the widget with hash 0x645DBC95 under the current screen set's widget
// 0x43538242, then calls the child 0xFE89BC8F's sub-object method (0x2C when arg0 == 1, else 0x30).
void fn_8013F394(s32 arg0) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* w = (u8*)ScreenSetFindWidget(set, 0x43538242u);
    if (w == NULL) return;
    u8* t = (u8*)UIWidgetFindChild(w, 0x645DBC95u);
    if (t == NULL) return;
    UISetText(t, (const char*)lbl_803F2298, 1);
    u8* c = (u8*)UIWidgetFindChild(w, 0xFE89BC8Fu);
    if (c == NULL) return;
    if ((u32)arg0 == 1u) {
        ((void (*)(void*, s32))(*(void**)(*(u8**)(c + 0x138) + 0x2C)))(c, 2);
        return;
    }
    ((void (*)(void*, s32))(*(void**)(*(u8**)(c + 0x138) + 0x30)))(c, 2);
}

// 0x8013F45C
// Updates a widget group: enables four child buttons (if the group exists), then shows/hides
// four icon children from bits 0/1/3/2 of arg1 and swaps the Alert_icon pair from bit 4.
void AlertScreen_UpdateButtons(u8* arg0, s32 arg1) {
    if (ScreenSetsCurrent(gScreenSets) == NULL) return;
    void* w;
    if (arg0 != NULL) {
        w = UIWidgetFindChild(arg0, 0x123437AAu);
        if (w != NULL) UIElement_SetHitTestFlag(w, 1);
    }
    if (arg0 != NULL) {
        w = UIWidgetFindChild(arg0, 0x2C9F854Eu);
        if (w != NULL) UIElement_SetHitTestFlag(w, 1);
    }
    if (arg0 != NULL) {
        w = UIWidgetFindChild(arg0, 0xA992CF63u);
        if (w != NULL) UIElement_SetHitTestFlag(w, 1);
    }
    if (arg0 != NULL) {
        w = UIWidgetFindChild(arg0, 0x0980A68Du);
        if (w != NULL) UIElement_SetHitTestFlag(w, 1);
    }
    w = UIWidgetFindChild(arg0, 0xDBC1241Fu);
    if (w != NULL) {
        s32 off = (arg1 & 1) ? 0x2C : 0x30;
        (*(VSlotFn*)(*(u8**)((u8*)w + 0x138) + off))(w, 2);
    }
    w = UIWidgetFindChild(arg0, 0x888C7061u);
    if (w != NULL) {
        s32 off = (arg1 & 2) ? 0x2C : 0x30;
        (*(VSlotFn*)(*(u8**)((u8*)w + 0x138) + off))(w, 2);
    }
    w = UIWidgetFindChild(arg0, 0x346927D7u);
    if (w != NULL) {
        s32 off = (arg1 & 8) ? 0x2C : 0x30;
        (*(VSlotFn*)(*(u8**)((u8*)w + 0x138) + off))(w, 2);
    }
    w = UIWidgetFindChild(arg0, 0xAF6D8A6Du);
    if (w != NULL) {
        s32 off = (arg1 & 4) ? 0x2C : 0x30;
        (*(VSlotFn*)(*(u8**)((u8*)w + 0x138) + off))(w, 2);
    }
    u8* a = (u8*)UIWidgetFindChild(arg0, kHashAlertIcon);
    u8* b = (u8*)UIWidgetFindChild(arg0, 0x6BEE3EBAu);
    if (a != NULL && b != NULL) {
        if (arg1 & 0x10) {
            (*(VSlotFn*)(*(u8**)(a + 0x138) + 0x30))(a, 2);
            (*(VSlotFn*)(*(u8**)(b + 0x138) + 0x2C))(b, 2);
        } else {
            (*(VSlotFn*)(*(u8**)(a + 0x138) + 0x2C))(a, 2);
            (*(VSlotFn*)(*(u8**)(b + 0x138) + 0x30))(b, 2);
        }
    }
}

// 0x8013F71C
// Pushes a screen (if the current screen set has it) and resets its widgets for a few known screens.
void ShowScreen(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* widget = ScreenSetFindWidget(set, a0);
    if (widget == NULL) return;
    UIScreen_Push(a0);
    lbl_805FB41C = 0;
    switch (a0) {
    case 0x7D12C9EEu: {
        void* c = UIWidgetFindChild(widget, 0x6C2E9B73u);
        if (c != NULL) UISetText(c, lbl_805F90D4, 1);
        break;
    }
    case 0x9631294Eu:
        UIElement_SetVisibleFlag(0x8FB60C54u, 0);
        UIElement_SetVisibleFlag(0x6530D136u, 0);
        break;
    case 0xFEE5B157u: {
        UIElement_SetVisibleFlag(0x60B15D91u, 0);
        void* c = UIWidgetFindChild(widget, 0x3E22E495u);  // "Health"
        if (c != NULL) UISetProgress(c, 0.0f);
        c = UIWidgetFindChild(widget, 0x67E9BE17u);  // "energy"
        if (c != NULL) UISetProgress(c, 0.0f);
        c = UIWidgetFindChild(widget, 0xB738EABDu);  // "attack"
        if (c != NULL) UISetProgress(c, 0.0f);
        c = UIWidgetFindChild(widget, 0xE4E00B6Fu);  // "Defense"
        if (c != NULL) UISetProgress(c, 0.0f);
        c = UIWidgetFindChild(widget, 0x2EADCD52u);
        if (c != NULL) UISetText(c, lbl_805F90D4, 1);
        break;
    }
    case 0x2C434515u:
        UIElement_SetVisibleFlag(0x60B15D91u, 0);
        break;
    default:
        break;
    }
}

// 0x8013F8E4
// Script callback: the opponent left. Pops the previously pushed matchup screen, then pushes the
// popup (0x9DE0B3FE) over whichever matchup screen is showing and remembers it in gMatchupPushedScreenHash;
// signals the game flow when none is up.
void LostOpponent(void) {
    if (gMatchupPushedScreenHash != 0) {
        UIScreen_PopScreen((u32)gMatchupPushedScreenHash);
        gMatchupPushedScreenHash = 0;
    }
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;

    void* w = ScreenSetFindWidget(set, 0x9DE0B3FEu);
    if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
        GameFlowSignal(0x0CAA6159, 0, 0);
        return;
    }
    static const u32 kScreens[3] = { 0x2C434515u, 0x9631294Eu, 0xFEE5B157u };
    for (s32 i = 0; i < 3; i++) {
        w = ScreenSetFindWidget(set, kScreens[i]);
        if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
            UIWidgetPlayAnim(w, 0x39440BA2u);  // "HideScreen"
            UIScreen_Push(0x9DE0B3FEu);
            gMatchupPushedScreenHash = (s32)kScreens[i];
            return;
        }
    }
    UIScreen_Push(0x9DE0B3FEu);
    GameFlowSignal(0x0CAA6159, 0, 0);
}

// 0x8013FAAC
// Pops the pushed matchup screen (hash gMatchupPushedScreenHash), if any.
void PopOldScreen(void) {
    if (gMatchupPushedScreenHash != 0) {
        UIScreen_PopScreen((u32)gMatchupPushedScreenHash);
        gMatchupPushedScreenHash = 0;
    }
}

// 0x8013FAE0
// Plays the hide animation on the widget with hash a0 in the current screen set when its state check passes.
void HideScreen(u32 a0) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, a0);
        if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
            UIWidgetPlayAnim(w, 0x39440BA2u);
        }
    }
}

// 0x8013FB5C
void HideKeyboard(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0x68B693B2u);
        if (w != NULL && UIWidgetFindChild(w, 0x01F44EB8u) != NULL) {
            UIWidgetPlayAnim(w, 0x8040F3FDu);
        }
    }
}

// 0x8013FBCC
// Sets the highlight on a matchup panel: finds the child widget by hash and applies the flag.
void MatchupSetHighlight(void* panel, u32 hash, BOOL on) {
    if (panel != NULL) {
        void* child = UIWidgetFindChild(panel, hash);
        if (child != NULL) {
            UIElement_SetHitTestFlag(child, (u32)on);
        }
    }
}
}

// 0x8013E444
extern "C" u32 Matchup_IsLocalConfirmed(void) { return sMatchupLocalConfirmed; }

// 0x8013E44C
extern "C" s32 Matchup_GetRemoteCharacter(void) { return (*(s32*)&gMatchupRemoteCharacter); }

// 0x8013E464
extern "C" u32 CreaturePreview_IsActive(void) { return gCreaturePreviewActive; }

extern s32 gConnectionFlags;               // 0x805FB418

// 0x80140B7C
extern "C" void Net_SetConnectionFlags(s32 a3) { gConnectionFlags = gConnectionFlags | a3; }

extern "C" void UIGroup_DisableHitTest(u32);

extern "C" void UIGroup_EnableHitTest(u32);

// 0x8013C444
extern "C" void FriendList_EnableHitBoxes(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0xAF03B431);
        return;
    }
    UIGroup_EnableHitTest(0xAF03B431);
}

// 0x8013EADC
extern "C" void fn_8013EADC(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0x0A38E5BD);
        return;
    }
    UIGroup_EnableHitTest(0x0A38E5BD);
}

// 0x8013F38C
extern "C" void* AlertGetScreenSets(void) { return gScreenSets; }

// 0x80140B0C
BOOL MatchupTimerIsUp(void) {
    return StatusFlags_Test(0x2000);
}

extern "C" {
void  LimbRelease(u8* p);                                        // 0x8003DCE0

void  CharacterSetLimb(u8* p, s32 idx, u8* elem);                   // 0x8004C718

void  OwnedMonster_Reset(u8* p);                                        // 0x8020EDAC
}

extern "C" {
// 0x8013E2DC
// Frees the five entries of both entry tables (table pointers at +0xC50), then resets the tables.
void Matchup_FreeMonsterEntries(void) {
    s32 i;

    if (sMatchupRemoteData != NULL) {
        for (i = 0; i < 5; i++) {
            u8* elem = *(u8**)(sMatchupRemoteData + 0xC50 + i * 4);
            CharacterSetLimb(sMatchupRemoteData, i, NULL);
            LimbRelease(elem);
        }
        sMatchupRemoteData = NULL;
    }
    *(s32*)lbl_805FB3C4 = 0;
    if (gMatchupRemoteCharacter != NULL) {
        for (i = 0; i < 5; i++) {
            u8* elem = *(u8**)(gMatchupRemoteCharacter + 0xC50 + i * 4);
            CharacterSetLimb(gMatchupRemoteCharacter, i, NULL);
            LimbRelease(elem);
        }
        gMatchupRemoteCharacter = NULL;
    }
    OwnedMonster_Reset(gMatchupRemoteMonster);
}
}

extern "C" {
void   Net_Shutdown(void);                                           // 0x801F31A8

void   fn_801F5E48(void* a, s32 b);                                 // 0x801F5E48

void   fn_801F5E4C(void* a, s32 b);                                 // 0x801F5E4C

extern u8 gNetFoundGames[];           // 0x804DD180

extern s32 gNetActive;            // 0x805FB970

extern s32 gNetEnabled;            // 0x805FB974

extern f32 gNetTime;            // 0x805FB99C

extern f32 lbl_805FB9A0;            // 0x805FB9A0

extern s32 gNetShutdownRequested;            // 0x805FB9A8

extern s32 gNetShutdownPending;            // 0x805FB9EC

extern s32 gWiiDriverThreadStarting;            // 0x805FBB64

extern s32 gWiiDriverThreadRunning;            // 0x805FBB68
}

extern s32  gNetErrorType;

extern u8   gNetErrorActive;

extern s32  gNetErrorCode;

extern s32  gNetErrorShown;

extern u8   lbl_805FB450[];

extern u8   gSpecialAlertBoxGone;

// The next two clear the same six cells; two copies at two addresses.
// 0x801420EC
extern "C" void NetError_Init(void) {
    gNetErrorType = 0;
    gNetErrorActive = 0;
    gNetErrorCode = 0;
    gNetErrorShown = 0;
    *(s32*)lbl_805FB450 = 0;
    gSpecialAlertBoxGone = 0;
}

extern "C" {
// 0x801F33C8
// Per-frame update of the list/overlay object gNetDriver: runs its virtual slot 0x10 and expires
// slots (3 per 0x1E0-byte record, flag byte set and time older than 10s) decrementing the counter
// at gNetFoundGames+0x3C0. Stores the two time arguments first; defers to Net_Shutdown on the
// one-shot flags.
void Net_Update(f32 a0, f32 a1) {
    if (gNetShutdownRequested != 0) {
        Net_Shutdown();
        gNetShutdownRequested = 0;
        return;
    }
    lbl_805FB9A0 = a0;
    gNetTime = a1;
    if (gNetShutdownPending != 0 && gNetDriver != NULL && gWiiDriverThreadStarting == 0 && gWiiDriverThreadRunning == 0) {
        Net_Shutdown();
        gNetShutdownPending = 0;
        return;
    }
    if (gNetActive == 0) {
        return;
    }
    (*(void (**)(void*))(*(u8**)gNetDriver + 0x10))(gNetDriver);
    if (gNetEnabled == 0) {
        return;
    }
    fn_801F5E4C(gNetFoundGames + 0x3C4, 0);
    u8* rec = gNetFoundGames;
    for (s32 i = 0; i < 2; i++) {
        static const s32 kFlag[3] = {0x94, 0x134, 0x1D4};
        static const s32 kTime[3] = {0x9C, 0x13C, 0x1DC};
        for (s32 j = 0; j < 3; j++) {
            if (*(u8*)(rec + kFlag[j]) != 0 && a1 > 10.0f + *(f32*)(rec + kTime[j])) {
                *(u8*)(rec + kFlag[j]) = 0;
                s32 n = *(s32*)(gNetFoundGames + 0x3C0) - 1;
                *(s32*)(gNetFoundGames + 0x3C0) = n;
                if (n < 0) {
                    *(s32*)(gNetFoundGames + 0x3C0) = 0;
                }
            }
        }
        rec += 0x1E0;
    }
    fn_801F5E48(gNetFoundGames + 0x3C4, 0);
}
}
