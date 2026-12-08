// Missing functions batch 192: file wrapper open, conversation intro, part/limb setup helpers.
#include <math.h>
#include <string.h>

#include "types.h"
#include "game/character.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VFnI)(u8*, s32);
typedef void (*VFnIF)(u8*, s32, f32);
typedef void (*VFnF)(u8*, f32);
typedef void (*VFnPP)(u8*, f32*, f32*);

extern "C" {
f32 AnimGetLength(void* anim);                                  // 0x8021EB4C
f32 AnimGetTime(void* anim);                                    // 0x8021EB44

void ExplorationPromptClear(BOOL animate);
void HudShowConversation(void* hud, s32 conversation);

void ScopedLockCtor(ScopedLock* l);                             // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                  // 0x801F53B0

void* ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34
void ScreenSetsActivate(void* sets, u32 hash);                  // 0x8018CD8C
void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8

void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC
s32 WorldGetPhase(void* world);                                 // 0x800D83A8

void Battle_ReapplyStoredFighters(void);                                         // 0x8003E0A4
u8* BattleScene_Init(u8* p);                                         // 0x80040824
void BattleScene_Start(u8* arg0, u8* arg1, u8* arg2);                         // 0x80040ACC
u8* AttackSequence_Init(u8* p);                                         // 0x800497F4

u8*  fn_801265F4(void);                                         // 0x801265F4
void EventTargetList_FireNext(void);                                         // 0x80126808
void fn_801458B0(f32* quat, f32* a, f32* b);                    // 0x801458B0

void UIText_NextPage(void* el);                                      // 0x8019DB14
u32 UIText_IsLastPageShown(void* el);                                      // 0x8019DC10
s32 fn_8019DC48(void* el);                                      // 0x8019DC48
s32 fn_8019DC50(void* el);                                      // 0x8019DC50

void* MemAllocCounted(s32 n);                                       // 0x801D40E0

void BattleIntroOutro_BaseInit(u8* p);                                         // 0x8020F2A4
s32 BattleAddListener(u8* battle, u8* x);                             // 0x80213130
void BattleSetIntroOutro(u8* battle, u8* x);                             // 0x80213150

extern u8 gGame[];

extern u8 lbl_80347A78[];

extern s32 lbl_803582E0[];

extern u8 gScriptCtx[];
extern s32 gCombatPartZoneLoaded[];
extern f32 lbl_805F8738;
extern const char lbl_805F873C[];

extern f32 lbl_805F9408;

extern u8* lbl_805FB010;
extern u8* gBattleScene;
extern u8* gStoredFighterA;
extern u8* gStoredFighterB;
extern u8 lbl_805FB024;
extern u8 lbl_805FB025;
extern u8 lbl_805FB030;
extern s32 lbl_805FB038;
extern void* gActiveConversation;
extern u8 gConversationStarted;
extern u8 gPlayerOptionFlag;
extern u8 lbl_805FB0E3;
extern u8 lbl_805FB0E4;
extern s32 lbl_805FB0E8;
extern s32 gPendingConversationId;
extern u32 gConversationFlags;
extern u8* gConversationTextWidget;
extern u8* gConversationBoxText;

extern f32 lbl_803475E0[];

}

extern "C++" void* gScreenSets;                                 // 0x805FB654
extern "C++" u8* gBattle;                                       // 0x805FBBB8
extern "C++" u8* gSaveSystem;                                   // 0x805FBBE0

extern "C" {

// Marks the object's transform (at +4) dirty: ORs the four update flags into +0x20.
static void ObjTransformDirty(u8* o) {
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
}

// 0x8003CF7C
// Per-frame update of the two-fighter camera object: (once all slots are filled and the
// scene is active) on the first frame builds the camera/battle objects, aims the camera at the
// midpoint of the two fighters, then ticks the camera object with dt.
void fn_8003CF7C(f32 dt) {
    if (lbl_805FB025 == 0) {
        return;
    }
    for (s32 i = 0; i < lbl_805FB038; i++) {
        if (gCombatPartZoneLoaded[i] == 0) {
            return;
        }
    }
    if (lbl_805FB024 == 0) {
        Battle_ReapplyStoredFighters();
        u8* g = *(u8**)(gGame + 0xD614);
        if (*(u32*)(g + 0x2C) == 0xC595F858u) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VFnI*)(*(u8**)g + 0x18))(g, 1);
            ScopedLockDtor(&lock, -1);
        }
        if (gScriptCtx[0x1C] != 0x1C) {
            u8* obj = (u8*)MemAllocCounted(0x4F8);
            if (obj != NULL) {
                obj = BattleScene_Init(obj);
            }
            gBattleScene = obj;
            BattleScene_Start(obj, gStoredFighterA, gStoredFighterB);
        } else if (gBattle != NULL) {
            u8* a = (u8*)MemAllocCounted(0x48);
            u8* a2 = a;
            if (a != NULL) {
                a2 = AttackSequence_Init(a);
            }
            BattleAddListener(gBattle, a2);
            u8* b = (u8*)MemAllocCounted(4);
            u8* b2 = b;
            if (b != NULL) {
                BattleIntroOutro_BaseInit(b);
                b2 = b;
            }
            BattleSetIntroOutro(gBattle, b2);
        }
        u8* f1 = *(u8**)(gStoredFighterA + 0x1C);
        if (f1 != NULL) f1 -= 0xC48;
        (*(VFnIF*)(*(u8**)f1 + 0x20))(f1, 0, 0.0f);
        u8* f2 = *(u8**)(gStoredFighterB + 0x1C);
        if (f2 != NULL) f2 -= 0xC48;
        (*(VFnIF*)(*(u8**)f2 + 0x20))(f2, 0, 0.0f);

        u8* o2 = *(u8**)(gStoredFighterB + 0x1C);
        if (o2 != NULL) o2 -= 0xC48;
        u8* pos2 = *(u8**)(o2 + 0x4);
        u8* o1 = *(u8**)(gStoredFighterA + 0x1C);
        f32 x2 = *(f32*)(pos2 + 0x0);
        f32 y2 = *(f32*)(pos2 + 0x4);
        f32 z2 = *(f32*)(pos2 + 0x8);
        if (o1 != NULL) o1 -= 0xC48;
        u8* pos1 = *(u8**)(o1 + 0x4);
        f32 x1 = *(f32*)(pos1 + 0x0);
        f32 y1 = *(f32*)(pos1 + 0x4);
        f32 z1 = *(f32*)(pos1 + 0x8);
        f32 dx = x2 - x1;
        f32 dy = y2 - y1;
        f32 dz = z2 - z1;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 dir[3];
        if (len2 == 0.0f) {
            dir[0] = 0.0f;
            dir[1] = 0.0f;
            dir[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            dir[0] = dx * inv;
            dir[1] = dy * inv;
            dir[2] = dz * inv;
        }
        f32 mx = (x2 + x1) / 2.0f;
        f32 my = (y2 + y1) / 2.0f;
        f32 mz = (z2 + z1) / 2.0f;
        u8* cam = *(u8**)(gBattleScene + 0x4D4);
        u8* t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0x0) = mx;
        *(f32*)(t + 0x4) = my;
        *(f32*)(t + 0x8) = mz;
        ObjTransformDirty(cam);
        f32 up[3];
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        f32 quat[4];
        fn_801458B0(quat, dir, up);
        cam = *(u8**)(gBattleScene + 0x4D4);
        t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0xC) = quat[0];
        *(f32*)(t + 0x10) = quat[1];
        *(f32*)(t + 0x14) = quat[2];
        *(f32*)(t + 0x18) = quat[3];
        ObjTransformDirty(cam);
        if (((u8*)&lbl_805FB030)[0] != 0) {
            for (s32 i = 0; i < 6; i++) {
                if (gScriptCtx[0x1C] == lbl_803582E0[i]) {
                    f32 k = lbl_803475E0[i];
                    f32 ox = dir[0] * k;
                    f32 oy = dir[1] * k;
                    f32 oz = dir[2] * k;
                    f32 tx = x2 + ox;
                    f32 ty = y2 + oy;
                    f32 tz = z2 + oz;
                    u8* o = *(u8**)(gStoredFighterB + 0x1C);
                    if (o != NULL) o -= 0xC48;
                    u8* tp = *(u8**)(o + 0x4);
                    *(f32*)(tp + 0x0) = tx;
                    *(f32*)(tp + 0x4) = ty;
                    *(f32*)(tp + 0x8) = tz;
                    ObjTransformDirty(o);
                    break;
                }
            }
        }
    }
    if (lbl_805FB010 != NULL) {
        (*(VFnF*)(*(u8**)lbl_805FB010 + 0xC))(lbl_805FB010, dt);
    }
}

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

extern "C" void PortModPopupTick(void);   // PC port: port_modpopup.cpp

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
        if (((gConversationFlags >> 1) & 1) && lbl_805FB0E8 != 0 && (*(u8**)&gActiveConversation) != NULL) {
            u8* d = (*(u8**)&gActiveConversation);
            f32 len = AnimGetLength((*(void* (**)(u8*))(*(u8**)d + 0x10))(d));
            f32 t = AnimGetTime((*(void* (**)(u8*))(*(u8**)(*(u8**)&gActiveConversation) + 0x10))((*(u8**)&gActiveConversation)));
            if (t / len >= 1.0f) {
                d = (*(u8**)&gActiveConversation);
                if (*(u32*)(*(u8**)(d + 0x4) + 0x1C) & 0x10) {
                    (*(VFnI*)(*(u8**)d + 0x84))(d, lbl_805FB0E8);
                } else {
                    (*(VFnI*)(*(u8**)d + 0x88))(d, lbl_805FB0E8);
                }
                gConversationFlags &= 0xFFFFFFFD;
            }
        }
    }
    if (lbl_805F8738 >= 0.0f) {
        if (UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            lbl_805F8738 = lbl_805F8738 - dt;
        }
        if (lbl_805F8738 <= 0.0f) {
            lbl_805F8738 = -1.0f;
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

}  // extern "C"
