#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "game/character.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern void* gActiveConversation;                 // 0x805FB0DC (active conversation object)
}

extern f32 gEventPopupTimeLeft;

extern f32 lbl_805FD2B8;

typedef void (*VFnI)(void*, s32);

extern "C" {
void* ScreenSetFindWidget(void* set, u32 hash);                   // 0x80198E34

s32   WorldGetPhase(void* world);                                 // 0x800D83A8

void  Character_ShowNodePrompt(Character* c, int animate);                     // 0x80016FD0
}

extern u8   gGame[];                       // 0x803B53A0

extern "C++" void* gScreenSets;            // 0x805FB654

typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30

extern "C" {
void   ExplorationPromptClear(BOOL animate);                              // 0x80016EA0

void   EventTargetList_FireNext(void);                                                 // 0x80126808
}

extern s32 gConversationNameId;

extern u8  gConversationStarted;

extern u8  gNisFsmActive;

extern u8 lbl_805FB0E3;

// 0x800508D0
extern "C" s32 GetConversationNameId(void) {
    return gConversationNameId;
}

extern "C" {
// 0x8005150C
// Hides the HUD info panel of the current conversation phase: phase 2 clears the exploration
// prompt; phase 1 hides the widget 0xE7667FBE of the HUD screen set.
void ConversationHideHUDInfo(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        ExplorationPromptClear(1);
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        EventTargetList_FireNext();
        u8* set = *(u8**)((u8*)gScreenSets + 0x88);
        if (set != NULL) {
            u8* w = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
            if (w != NULL) {
                (*(UIFlagFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
            }
        }
    }
}

// 0x800515A8
// Conversation start: in phase 2 refreshes the player prompt, in phase 1 asks the conversation
// HUD widget (hash 0xE7667FBE) to run its slot 0x2C with 2.
void ConversationShowHUDInfo(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        Character_ShowNodePrompt(*(Character**)(gGame + 0xD614), 1);
    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        void* sets = *(void**)((u8*)gScreenSets + 0x88);
        if (sets != NULL) {
            u8* w = (u8*)ScreenSetFindWidget(sets, 0xE7667FBEu);
            if (w != NULL) {
                (*(VFnI*)(*(u8**)(w + 0x138) + 0x2C))(w, 2);
            }
        }
    }
}

// 0x80051724
// Script callback: forwards a0 to the active conversation object's virtual slot 0xA0 (tail call).
void EnqueIdleAnim(u32 a0) {
    void* obj = gActiveConversation;
    if (obj == NULL) return;
    (*(void (**)(void*, u32))(*(u8**)obj + 0xA0))(obj, a0);
}
}

// 0x800517C0
extern "C" s32 Conversation_IsActive(void) {
    if (gConversationStarted != 0) return 1;
    if (gNisFsmActive != 0) return 1;
    if (((u8*)&lbl_805FB0E3)[0] == 0) return 0;
    return 1;
}

extern "C" {
// 0x80051924
BOOL IsEventPopupVisible(void) {
    return gEventPopupTimeLeft >= lbl_805FD2B8;
}
}

extern "C" void UIText_SetString_TextID(u32, u32);

extern u8 lbl_805FB0D4[];

// Conversation.
// 0x800508D8
extern "C" void SetPlayerLineID(s32 a3) {
    *(s32*)lbl_805FB0D4 = a3;
    UIText_SetString_TextID(0xF8F01FECu, a3);
}

// 0x80050F08
extern "C" void ConversationSetEntity(void* a3) {
    if (gActiveConversation == a3) return;
    gActiveConversation = a3;
}

extern "C" {
void   HudShowConversation(void* hud, s32 conversation);                  // 0x8001B0B8

void   HudUpdateScreens(void* screens, f32 dt);                           // 0x801BB5BC

u32    StringHash(const char* s);                                         // 0x801EB704

int    SysSprintf(char* buf, const char* fmt, ...);                       // 0x80142EFC

void   fn_8001B09C(u8* hud, s32 a);                                       // 0x8001B09C

s32    fn_8001B094(u8* hud);                                              // 0x8001B094

u8*    Hud_FindConversation(u8* hud, u32 key);                                     // 0x8001B044

void   Hud_PushConversation(void* hud);                                            // 0x8001B128

void   Hud_PopConversation(u8* hud);                                              // 0x8001B164

extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level

extern u8 gWorldState[];                     // 0x803E6D00 (first word: pointer to the world block)

extern u8 gScriptCtx[];                    // 0x803C4298

extern void* gQuestCounterState;                   // 0x805FB1C8 (state record pointer)

extern f32 lbl_805FEAF8;                     // 0x805FEAF8
}

extern s32 gNpcDefaultAnimation;

extern u8* gConversationTextWidget;

// 0x800512D0
extern "C" void Conversation_ClearState(void) {
    if (*(s32*)&gActiveConversation != 0) *(s32*)&gActiveConversation = 0;
    gConversationStarted = 0;
    gNisFsmActive = 0;
    *(s32*)&gConversationTextWidget = 0;
    gNpcDefaultAnimation = 0;
}

extern "C" {
// 0x800D81AC
// Conversation HUD tick (world mode 1 or 2): moves a pending conversation id from +0 into +0x30
// and shows it on the HUD at +0x44, deferring it back to +0 while the HUD is busy.
void ConversationHud_Tick(u8* arg0) {
    if ((u32)(*(s32*)(*(u8**)gWorldState + 0x1E0) - 1) <= 1U) {
        s32 pending = *(s32*)arg0;
        if (pending != 0 && *(s32*)(arg0 + 0x30) == 0) {
            *(s32*)(arg0 + 0x30) = pending;
            *(s32*)arg0 = 0;
        }
        s32 conv = *(s32*)(arg0 + 0x30);
        if (conv != 0) {
            if (*(s32*)(gScriptCtx + 0x18) != 5) {
                u8* hud = *(u8**)(arg0 + 0x44);
                if (*(s32*)(hud + 0x42C) != 0) {
                    *(s32*)arg0 = conv;
                    *(s32*)(arg0 + 0x30) = 0;
                    return;
                }
                HudShowConversation(hud, conv);
                return;
            }
            if (Hud_FindConversation(*(u8**)(arg0 + 0x44), (u32)conv) != 0) {
                HudShowConversation(*(u8**)(arg0 + 0x44), *(s32*)(arg0 + 0x30));
                Hud_PushConversation(*(u8**)(arg0 + 0x44));
            }
        }
    }
}

// 0x800D8280
// Shows the "<level>_questgiver_fsm" conversation on the HUD at +0x44 (world mode 1 or 2, game
// state 5), restoring the HUD's saved state around the switch.
void ConversationHud_ShowQuestGiver(u8* arg0) {
    char name[0x100];

    if ((u32)(*(s32*)(*(u8**)gWorldState + 0x1E0) - 1) <= 1U) {
        SysSprintf(name, "%s_questgiver_fsm", *(const char**)(gLevelFlags + gScriptCtx[0x1C] * 0x20));
        u32 hash = StringHash(name);
        if (Hud_FindConversation(*(u8**)(arg0 + 0x44), hash) != 0 && *(s32*)(gScriptCtx + 0x18) == 5) {
            u8* hud = *(u8**)(arg0 + 0x44);
            s32 saved = fn_8001B094(*(u8**)(arg0 + 0x44));
            u8 flag = *(u8*)(hud + 0x430);
            HudShowConversation(hud, (s32)hash);
            Hud_PushConversation(*(u8**)(arg0 + 0x44));
            HudUpdateScreens(*(void**)(*(u8**)(arg0 + 0x44) + 0x434), 1.0f);
            *(u8*)(*(u8**)(arg0 + 0x44) + 0x430) = 1;
            Hud_PopConversation(*(u8**)(arg0 + 0x44));
            if (saved != 0) {
                fn_8001B09C(*(u8**)(arg0 + 0x44), saved);
            }
            if (flag != 0) {
                *(u8*)(*(u8**)(arg0 + 0x44) + 0x430) = 1;
            }
        }
    }
}

// 0x800E69EC
// Shows or hides the conversation HUD info: stores the flag byte, and when showing again cancels
// the pending hide animation first.
void ConversationHud_ShowInfo(s32 arg0) {
    *(u8*)((u8*)gQuestCounterState + 0x10) = (u8)arg0;
    if (arg0 == 0 && *(u8*)((u8*)gQuestCounterState + 0x11) != 0) {
        *(u8*)((u8*)gQuestCounterState + 0x11) = 0;
        u8* rec = (u8*)gQuestCounterState;
        UIElement_PlayUIAnim(0x24542991u, 0x9C543022u);
        *(f32*)(rec + 0x14) = lbl_805FEAF8;
        *(u8*)(rec + 0x11) = 0;
    }
    if (arg0 != 0) {
        ConversationHideHUDInfo();
    } else {
        ConversationShowHUDInfo();
    }
}
}

#include <math.h>
#include "engine/math.h"

extern "C" {
void fn_8001AFCC(u8* p);                                         // 0x8001AFCC

u8* Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                         // 0x8005CA88

u8* XNonInventoryMonster_Construct(u8* arg0);                                      // 0x8020EAD4

extern u8 gEntityCharacterVtable[];

extern "C" u8 gCurrentMemPool[];
}

extern "C++" void CharacterSetMode(Character* c, u32 hash);  // 0x80016284

extern u8 lbl_805FB0E4;

extern s32 gCurrentTutorialConversation;

extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);

extern void* gEventMgr;

// 0x80050F1C
extern "C" s32 GetTalkingToCharacterEntity(void) { return (s32)gActiveConversation; }

// Event sends.
// 0x80050F24
void SendPlayerSignal(u32 a3) {
    EventSend(gEventMgr, *(void**)(gGame + 0x10000 - 0x29EC), 0, a3, 0, 0, 1, 0);
}

// 0x80050F54
void SendEntitySignal(void* a3, u32 a4) {
    EventSend(gEventMgr, a3, 0, a4, 0, 0, 0, 0);
}

// 0x80050F7C
void SendChatTargetSignal(u32 a3, u32 a4) {}

// 0x80050F80
void StartCombatConversationID(u32 a3, s32 a4) {
    gCurrentTutorialConversation = a4;
    StartConversationID(a3);
}

// 0x80051648
BOOL NotDebugging(void) { return 1; }

// 0x80051650
void SetNPCDefaultAnimation(u32 a3) { gNpcDefaultAnimation = a3; }

// 0x80051EB8
extern "C" void SetConversationReady(s32 a3) { lbl_805FB0E4 = a3 != 0; }

extern "C" {
// 0x80052530
// Constructor of the experiment machine object: runs the base constructor, installs the
// vtable, clears state, and optionally snapshots the transform position into +0x74C.
u8* ExperimentMachine_Construct(u8* p, s32 a1, u8* a2, s32 a3) {
    Entity_Dynamic_Construct(p, a1, a2, a3);
    *(void**)(p + 0x0) = gEntityCharacterVtable;
    *(s32*)(p + 0x87C) = 0;
    *(s32*)(p + 0x880) = 0;
    *(s32*)(p + 0x884) = 0;
    *(s32*)(p + 0x888) = 0;
    *(s32*)(p + 0x88C) = 0;
    *(s32*)(p + 0x890) = 0;
    *(u8*)(p + 0x894) = 1;
    *(u8*)(p + 0x895) = 0;
    XNonInventoryMonster_Construct(p + 0x898);
    u8* t = *(u8**)(p + 0x4);
    if (t != NULL) {
        *(u32*)(t + 0x1C) |= 0x10;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 4;
    }
    if (a2 != NULL) {
        t = *(u8**)(p + 0x4);
        *(f32*)(p + 0x74C) = *(f32*)(t + 0x0);
        *(f32*)(p + 0x750) = *(f32*)(t + 0x4);
        *(f32*)(p + 0x754) = *(f32*)(t + 0x8);
        if (a3 != 0) {
            *(f32*)(t + 0x24) = *(f32*)(p + 0x5F4);
        }
    }
    if (*(s32*)gCurrentMemPool == -1) {
        CharacterSetMode((Character*)p, *(u32*)(*(u8**)(p + 0x9C) + 0x8));
        fn_8001AFCC(p + 0x170);
    }
    *(s32*)(p + 0x830) = -1;
    return p;
}
}

#include <stdlib.h>
#include "engine/engine.h"

typedef void (*VFnF)(u8*, f32);

typedef void (*VFnPP)(u8*, f32*, f32*);

extern "C" {
f32 AnimGetLength(void* anim);                                  // 0x8021EB4C

f32 AnimGetTime(void* anim);                                    // 0x8021EB44

void ScreenSetsActivate(void* sets, u32 hash);                  // 0x8018CD8C

void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8

void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

u8*  fn_801265F4(void);                                         // 0x801265F4

void UIText_NextPage(void* el);                                      // 0x8019DB14

u32 UIText_IsLastPageShown(void* el);                                      // 0x8019DC10

s32 fn_8019DC48(void* el);                                      // 0x8019DC48

s32 fn_8019DC50(void* el);                                      // 0x8019DC50

extern u8 lbl_80347A78[];

extern const char lbl_805F873C[];

extern f32 lbl_805F9408;

extern u8 gPlayerOptionFlag;

extern s32 gPendingConversationId;

extern u32 gConversationFlags;

extern u8* gConversationBoxText;
}

extern "C++" u8* gSaveSystem;                                   // 0x805FBBE0

extern "C" {
extern "C" void PortModPopupTick(void);   // PC port: port_modpopup.cpp

void  SessionResetUnk204(u8* s);                            // 0x80013684

void  SoundVoice_ReleaseSound(s32 handle);                              // 0x8020A474

void  UnPauseAllExplorationEnemies(void);                   // 0x80016DB0

void  GameFlowSignal(s32 id, s32 a, s32 b);                 // 0x8000C7F4

BOOL  PathIsAtJunction(PathFollower* p);                    // 0x800D5924

void  PathSetNodeLoopEffect(u8* arg0, s32 arg1);

void  ScreenSetsFlush(void* sets);

extern s32* gConversationVoiceHandle;

// Rotates the vector (a, 0, 0) by the quaternion stored at t+0xC (x, y, z, w), result in out.
static void TransformRotateAxisX(u8* t, f32 a, f32* out) {
    f32 qx = *(f32*)(t + 0xC);
    f32 qy = *(f32*)(t + 0x10);
    f32 qz = *(f32*)(t + 0x14);
    f32 qw = *(f32*)(t + 0x18);
    f32 zero = 0.0f;
    f32 w0 = qw * zero;
    f32 x0 = qx * zero;
    f32 y0 = qy * zero;
    f32 z0 = qz * zero;
    f32 tx = (y0 + ((qw * a) + x0)) - z0;
    f32 tw = ((w0 - (qx * a)) - y0) - z0;
    f32 ty = (qz * a) + (y0 + (w0 - x0));
    f32 tz = z0 + ((w0 + x0) - (qy * a));
    f32 cx = -qx;
    f32 cy = -qy;
    f32 cz = -qz;
    out[0] = ((ty * cz) + ((tw * cx) + (tx * qw))) - (tz * cy);
    out[1] = (tz * cx) + ((ty * qw) + ((tw * cy) - (tx * cz)));
    out[2] = (tz * qw) + (((tw * cz) + (tx * cy)) - (ty * cx));
}
}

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
// 0x800508EC
// Camera shot for the conversation: looks up the shot offsets (table keyed by the object's
// record id, 16 entries of key + 5 floats) and aims the camera at the lab object: eye = object
// position + its Y axis (rotated by the offset) * distance, target = object position shifted.
void ConversationAimCamera(void) {
    struct ShotEntry {
        u32 key;
        f32 v[5];
    };
    ShotEntry tbl[16];
    memcpy(tbl, lbl_80347A78, 0x180);
    u8* obj = (*(u8**)&gActiveConversation);
    if (obj == NULL) {
        return;
    }
    u8* t = *(u8**)(obj + 0x4);
    f32 pos[3];
    pos[0] = *(f32*)(t + 0x0);
    pos[1] = *(f32*)(t + 0x4);
    pos[2] = *(f32*)(t + 0x8);
    Vec3 ay = QuatGetAxisY((const Quat*)(*(u8**)(obj + 0x4) + 0xC));
    f32 v0 = tbl[0].v[0];
    f32 v1 = tbl[0].v[1];
    f32 v2 = tbl[0].v[2];
    f32 v3 = tbl[0].v[3];
    f32 v4 = tbl[0].v[4];
    for (s32 i = 0; i < 16; i++) {
        u8* rec = *(u8**)(obj + 0x9C);
        u32 key = (rec != NULL) ? *(u32*)(rec + 0x8) : 0;
        if (tbl[i].key == key) {
            v4 = tbl[i].v[4];
            v0 = tbl[i].v[0];
            v1 = tbl[i].v[1];
            v2 = tbl[i].v[2];
            v3 = tbl[i].v[3];
            break;
        }
    }
    t = *(u8**)(obj + 0x4);
    f32 r[3];
    TransformRotateAxisX(t, -v0, r);
    f32 sx = ay.x + r[0];
    f32 sy = ay.y + r[1];
    f32 sz = ay.z + r[2];
    f32 len2 = (sz * sz) + ((sx * sx) + (sy * sy));
    f32 dir[3];
    if (len2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = sx * inv;
        dir[1] = sy * inv;
        dir[2] = sz * inv;
    }
    f32 eye[3];
    eye[0] = (dir[0] * v4) + pos[0];
    eye[1] = (dir[1] * v4) + pos[1];
    eye[2] = v1 + ((dir[2] * v4) + pos[2]);
    t = *(u8**)(obj + 0x4);
    f32 r2[3];
    TransformRotateAxisX(t, -v2, r2);
    pos[2] = v3 + (pos[2] + r2[2]);
    pos[1] = pos[1] + r2[1];
    pos[0] = pos[0] + r2[0];
    u8* cam = gScriptCtx + 0;
    cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnI*)(*(u8**)cam + 0xC))(cam, 6);
    (*(VFnPP*)(*(u8**)cam + 0x2C))(cam, eye, pos);
    (*(VFnF*)(*(u8**)cam + 0x30))(cam, 0.7f);
    fn_801265F4();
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
    (*(s32*)&gConversationTextWidget) = 0;
    gConversationStarted = 0;
    gNpcDefaultAnimation = 0;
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
                Character_ShowNodePrompt(*(Character**)(gGame + 0xD614), 1);
            } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
                ConversationHideWidget48();
            }
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            ConversationHideWidget48();
        }
        if (WorldGetPhase(gGame + 0xD5F0) == 2) ScreenSetsFlush(gScreenSets);
    }
}
}

// 0x8005191C
extern "C" u32 IsConversationPopupVisible(void) { return lbl_805FB0E3; }

extern "C" {
// 0x80051940
// Per-frame update of the conversation overlay: creates the text widget when the screen is
// available, advances/skips the dialogue page on button 1, and runs the intro-animation,
// outro-animation and pop-screen state machines.
void ConversationUpdate(f32 dt) {
    PortModPopupTick();   // PC port: pages of mods in the game's popup boxes (port_modpopup.cpp)
    if (gConversationStarted != 0) {
        if (gConversationTextWidget == NULL) {
            void* w = ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu);
            s32 ok = 0;
            if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL
                && *(s32*)(gSaveSystem + 0xA1C) == 0 && lbl_805FB0E4 != 0
                && WorldGetPhase(gGame + 0xD5F0) != 4) {
                ok = 1;
            }
            if (ok != 0) {
                gConversationTextWidget = (u8*)UIWidgetFindChild(w, 0xF8F01FECu);
                UISetText(gConversationTextWidget, lbl_805F873C, 0);
                if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                    ScreenSetsActivate(gScreenSets, 0x7A1060A7u);
                }
                if (gPendingConversationId != 0) {
                    HudShowConversation(*(void**)(gGame + 0xD634), gPendingConversationId);
                    gPendingConversationId = 0;
                    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                        ExplorationPromptClear(1);
                    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
                        EventTargetList_FireNext();
                        u8* s = *(u8**)((u8*)gScreenSets + 0x88);
                        if (s != NULL) {
                            u8* w2 = (u8*)ScreenSetFindWidget(s, 0xE7667FBEu);
                            if (w2 != NULL) {
                                (*(VFnI*)(*(u8**)(w2 + 0x138) + 0x30))(w2, 2);
                            }
                        }
                    }
                }
            }
        }
        if (gConversationTextWidget != NULL && fn_8019DC48(gConversationTextWidget) > 1 && WasButtonPressed(1) != 0) {
            f32 pos = *(f32*)(gConversationTextWidget + 0x14C);
            if (*(u32*)(gConversationTextWidget + 0x64) & 0x10000) {
                pos *= lbl_805F9408;
            }
            if (fn_8019DC48(gConversationTextWidget) > 1) {
                s32 n = fn_8019DC48(gConversationTextWidget);
                s32 last = fn_8019DC50(gConversationTextWidget) / n;
                if (pos >= (f32)last) {
                    UIText_NextPage(gConversationTextWidget);
                    goto sendEvent;
                }
            }
            *(f32*)(gConversationTextWidget + 0x14C) = 1.0f + ((f32)*(s32*)(gConversationTextWidget + 0x150) / lbl_805F9408);
        sendEvent:
            UIEvent_SendToElement(0xEA6C53A1u, 0xF8F01FECu);
        }
        if (gPlayerOptionFlag != 0 && UIElement_IsUIAnimPlaying(0x246D223Fu) == 0) {
            UIActivationGrid_SetEnabled(1);
            gPlayerOptionFlag = 0;
        }
        if (((gConversationFlags >> 1) & 1) && gNpcDefaultAnimation != 0 && (*(u8**)&gActiveConversation) != NULL) {
            u8* d = (*(u8**)&gActiveConversation);
            f32 len = AnimGetLength((*(void* (**)(u8*))(*(u8**)d + 0x10))(d));
            f32 t = AnimGetTime((*(void* (**)(u8*))(*(u8**)(*(u8**)&gActiveConversation) + 0x10))((*(u8**)&gActiveConversation)));
            if (t / len >= 1.0f) {
                d = (*(u8**)&gActiveConversation);
                if (*(u32*)(*(u8**)(d + 0x4) + 0x1C) & 0x10) {
                    (*(VFnI*)(*(u8**)d + 0x84))(d, gNpcDefaultAnimation);
                } else {
                    (*(VFnI*)(*(u8**)d + 0x88))(d, gNpcDefaultAnimation);
                }
                gConversationFlags &= 0xFFFFFFFD;
            }
        }
    }
    if (gEventPopupTimeLeft >= 0.0f) {
        if (UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            gEventPopupTimeLeft = gEventPopupTimeLeft - dt;
        }
        if (gEventPopupTimeLeft <= 0.0f) {
            gEventPopupTimeLeft = -1.0f;
            UIElement_PlayUIAnim(0x24542991u, 0x9C543022u);
        }
    }
    if (((u8*)&lbl_805FB0E3)[0] != 0 && gConversationStarted == 0) {
        if (UIElement_IsUIAnimPlaying(0x3BD6A2A1u) == 0 && gConversationBoxText != NULL
            && WasButtonPressed(1) != 0) {
            f32 pos = *(f32*)(gConversationBoxText + 0x14C);
            if (*(u32*)(gConversationBoxText + 0x64) & 0x10000) {
                pos *= lbl_805F9408;
            }
            if (UIText_IsLastPageShown(gConversationBoxText) != 0) {
                ((u8*)&lbl_805FB0E3)[0] = 0;
            } else {
                if (fn_8019DC48(gConversationBoxText) > 1) {
                    s32 n = fn_8019DC48(gConversationBoxText);
                    s32 last = fn_8019DC50(gConversationBoxText) / n;
                    if (pos >= (f32)last) {
                        UIText_NextPage(gConversationBoxText);
                        goto doneInput;
                    }
                }
                *(f32*)(gConversationBoxText + 0x14C) =
                    1.0f + ((f32)*(s32*)(gConversationBoxText + 0x150) / lbl_805F9408);
            }
        }
    doneInput:
        if (((u8*)&lbl_805FB0E3)[0] == 0) {
            if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                UnPauseAllExplorationCharacters();
            }
            UIElement_PlayUIAnim(0x3BD6A2A1u, 0xC54D0D97u);
        }
    } else if (((u8*)&lbl_805FB0E3)[0] == 0 && gConversationBoxText != NULL
               && UIElement_IsUIAnimPlaying(0x3BD6A2A1u) == 0) {
        UIScreen_PopScreen(0xBEF77BAEu);
        gConversationBoxText = NULL;
    }
}
}

extern "C" {
void UIScreen_Push(u32 hash);

void UIElement_PlayUIAnim(u32 element, u32 anim);

void PauseAllExplorationCharacters(void);
}

extern "C" {
// 0x80051834
void ShowConversationPopup(u32 /*character*/, s32 textId) {   // script signature 0x73; the original reads only r4
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        PauseAllExplorationCharacters();
    }
    ((u8*)&lbl_805FB0E3)[0] = 1;
    UIScreen_Push(0xBEF77BAEU);
    UIElement_PlayUIAnim(0x3BD6A2A1U, 0xA0DD766CU);
    void* widget = ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEU);
    if (widget != NULL) {
        gConversationBoxText = (u8*)UIWidgetFindChild(widget, 0xF8F01FECU);
        void* other = UIWidgetFindChild(widget, 0x9D8A77U);
        UISetText(gConversationBoxText, NULL, 1);
        UISetText(other, NULL, 1);
    }
    UIText_SetString_TextID(0xF8F01FECU, textId);
}
}

extern u8*          gEventTargetList;                // 0x805FB2E8 (list of 0x40 event targets, count at +0x104)

extern "C" {
extern u8 lbl_803C5478[];  // 0x803C5478 (3-float record)

extern u8 lbl_803C5488[];  // 0x803C5488 (3-float record)

extern f32 lbl_805FD2F0;  // 0x805FD2F0

extern f32 lbl_805FD2F4;  // 0x805FD2F4

extern f32 lbl_805FD2F8;  // 0x805FD2F8

extern f32 lbl_805FD2FC;  // 0x805FD2FC
}

// 0x8001B094
extern "C" s32 fn_8001B094(u8* a3) {
    return *(s32*)(a3 + 0x42C);
}

// 0x8001B09C
extern "C" void fn_8001B09C(u8* a3, s32 a4) {
    u8* p = *(u8**)(a3 + 0x24);
    u8* q = *(u8**)p;
    *(u32*)(q + 0x28) |= 0x200u;
    *(s32*)(a3 + 0x42C) = a4;
}

extern "C" {
// 0x80052398
// Sets the record {a, b, a} from two constants.
void fn_80052398(void) {
    f32 a = lbl_805FD2F0;
    f32 b = lbl_805FD2F4;
    *(f32*)(lbl_803C5478 + 0x0) = a;
    *(f32*)(lbl_803C5478 + 0x4) = b;
    *(f32*)(lbl_803C5478 + 0x8) = a;
}

// 0x800524E4
// Sets the record {a, b, a} from two constants.
void fn_800524E4(void) {
    f32 a = lbl_805FD2F8;
    f32 b = lbl_805FD2FC;
    *(f32*)(lbl_803C5488 + 0x0) = a;
    *(f32*)(lbl_803C5488 + 0x4) = b;
    *(f32*)(lbl_803C5488 + 0x8) = a;
}
}

// 0x80052504
extern "C" void fn_80052504(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0xC) = 0;
    *(s32*)(a3 + 0x10) = 0;
    *(s32*)(a3 + 0x14) = 0;
    *(u8*)(a3 + 0x18) = 1;
    *(u8*)(a3 + 0x19) = 0;
}

// 0x801265F4
extern "C" u8* fn_801265F4(void) {
    u8* p = gEventTargetList;
    if (p == 0) return p;
    p[0x10C] = 0;
    return p;
}

extern "C" {
// 0x80126718
// Resets the state block: a few counters, the 0x100-byte table at +0x0 and the words at +0x118..+0x13C.
void EventTargetList_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x140) = 4;
    *(s32*)(arg0 + 0x144) = 4;
    *(s32*)(arg0 + 0x148) = 0;
    *(s32*)(arg0 + 0x110) = 0;
    *(s32*)(arg0 + 0x114) = 0;
    *(s32*)(arg0 + 0x108) = 0;
    *(s32*)(arg0 + 0x100) = 0;
    *(s32*)(arg0 + 0x104) = 0x40;
    for (s32 off = 0; off < 0x100; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    for (s32 off = 0x118; off <= 0x13C; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
}

// 0x80126808
// Fires event 0x7E57AD29 at the next pending target of the list at gEventTargetList (index at
// +0x104, 0x40 = done) and marks the list as finished.
void EventTargetList_FireNext(void) {
    u8* list = gEventTargetList;
    if (list != NULL) {
        s32 idx = *(s32*)(list + 0x104);
        if (idx < 0x40) {
            EventSend(gEventMgr, *(void**)(list + idx * 4), NULL, 0x7E57AD29u, 0, 0, 1, 1);
            *(s32*)(list + 0x104) = 0x40;
        }
    }
}
}

extern "C" {
extern u8 lbl_803C53D8[];  // 0x803C53D8 (3-float record)

extern f32 lbl_805FD2DC;  // 0x805FD2DC
}

extern "C" {
// 0x80050F88
// True when the screen set has the widget 0xBEF77BAE, the save block's +0xA1C field is zero, the
// lbl_805FB0E4 flag is set and the world phase is not 4.
BOOL fn_80050F88(void) {
    BOOL result = FALSE;
    if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL &&
        *(s32*)(*(u8**)((u8*)&gSaveSystem) + 0xA1C) == 0 &&
        lbl_805FB0E4 != 0 &&
        WorldGetPhase(gGame + 0xD5F0) != 4) {
        result = TRUE;
    }
    return result;
}

// 0x80051ECC
// Sets the record {a, b, a} from two constants.
void fn_80051ECC(void) {
    f32 a = lbl_805FD2B8;
    f32 b = lbl_805FD2DC;
    *(f32*)(lbl_803C53D8 + 0x0) = a;
    *(f32*)(lbl_803C53D8 + 0x4) = b;
    *(f32*)(lbl_803C53D8 + 0x8) = a;
}
}
