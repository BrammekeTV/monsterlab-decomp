// Miscellaneous functions from the eighth "missing" draft batch: reaction names for limbs, prop
// hit handling and state steps, HUD tint pushes, small object-array helpers, conversation HUD
// hooks, effect spawn/despawn and a callback-table removal.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

typedef void (*VisFn)(void*, s32);                 // object vtable slot (self, arg)
typedef void (*UIAngleFn)(void*, s32, f32, f32);   // UI element (+0x138) vtable +0x2C

extern "C" {

void*  EventPost(s32 id, void* sender);                                   // 0x801F3918

void   HudShowConversation(void* hud, s32 conversation);                  // 0x8001B0B8
void   HudUpdateScreens(void* screens, f32 dt);                           // 0x801BB5BC

s32    PlaySoundAt(void* sound, void* owner, const void* pos, int b);     // 0x80209ABC

s32    Experiment_GetGrade(void* ray);                                           // 0x80070458
void   ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

u32    StringHash(const char* s);                                         // 0x801EB704
int    SysSprintf(char* buf, const char* fmt, ...);                       // 0x80142EFC
void*  UIWidgetFindChild(void* widget, u32 hash);                         // 0x80199AEC
void   fn_8001B09C(u8* hud, s32 a);                                       // 0x8001B09C
s32    fn_8001B094(u8* hud);                                              // 0x8001B094
u8*    fn_8001B044(u8* hud, u32 key);                                     // 0x8001B044
void   fn_8001B128(void* hud);                                            // 0x8001B128
void   fn_8001B164(u8* hud);                                              // 0x8001B164

u8*    Entity_Game_Construct(u8* p, s32 type, u8* rec, s32 reset);                                                // 0x80062C80
s32    fn_80063D6C(u8* self, u8* a, void* pos, u8* b, s32 c, s32 d, s32 e);   // 0x80063D6C
void   fn_800645C8(u8* self, void* pos);                                  // 0x800645C8
void   ProjectileAnimate(u8* self, s32 a, s32 b, s32 c);                        // 0x800653F4
void*  ExperimentHud_FindWidget(void);                                                 // 0x80070F4C

void   SphereGraph_Construct(u8* p);                                                // 0x800DE5B4

void*  MemAllocCounted(s32 n);                                                // 0x801D40E0

u32    fn_801F38F8(u8* a3);                                               // 0x801F38F8
void*  AudioListeners_Reset(void* v);                                              // 0x80209814

extern void* gLab;                           // 0x805FBBC8

extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level
extern u8 gWorldState[];                     // 0x803E6D00 (first word: pointer to the world block)
extern u8 lbl_80346AB8[];                    // 0x80346AB8 (f32 table)

extern u8 lbl_8035A4C8[];                    // 0x8035A4C8 (vtable)
extern u8 lbl_8035FDF8[];                    // 0x8035FDF8 (vtable)
extern u8 gScriptCtx[];                    // 0x803C4298
extern void* gFrameCallbacks[];                 // 0x803F2830 (callback table)

extern void* gQuestCounterState;                   // 0x805FB1C8 (state record pointer)
extern s32 gFrameCallbackCount;                     // 0x805FB458 (callback table count)

extern void* gVoiceSfxHandle;                   // 0x805FBBAC (voice SFX handle)
extern f32 lbl_805FE8B0;                     // 0x805FE8B0
extern f32 lbl_805FEAF8;                     // 0x805FEAF8
extern u8 lbl_803C68B0[];                    // 0x803C68B0
extern u8 lbl_803C6900[];                    // 0x803C6900
extern u8 lbl_803C6970[];                    // 0x803C6970
extern u8 lbl_803C69E8[];                    // 0x803C69E8
extern u8 lbl_803C6A38[];                    // 0x803C6A38
extern u8 lbl_803C6AA0[];                    // 0x803C6AA0
extern u8 lbl_803C6B30[];                    // 0x803C6B30
extern u8 lbl_803C6BF0[];                    // 0x803C6BF0
extern u8 lbl_803C6C78[];                    // 0x803C6C78
extern u8 lbl_803C6D18[];                    // 0x803C6D18
extern u8 lbl_803C6D98[];                    // 0x803C6D98
extern u8 lbl_803C6F10[];                    // 0x803C6F10
extern u8 lbl_803C6F40[];                    // 0x803C6F40

static const u32 kHashBuzzsawNeedle = 0x1C42349Au;   // "Buzzsaw_needle"

// 0x80065200
// Prop hit: runs the hit test under the lock, plays the hit sound, calls the prop's vtable +0x14
// handler and posts an event with the prop's two vectors. Returns 0 when the test fails, else 1.
s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6) {
    ScopedLock lock;

    ScopedLockCtor(&lock);
    if (fn_80063D6C(arg0, arg1, arg2, arg3, arg4, arg5, arg6) == 0) {
        ScopedLockDtor(&lock, -1);
        return 0;
    }
    fn_800645C8(arg0, arg2);
    u8* snd = *(u8**)(*(u8**)(arg0 + 0x228) + 0x108);
    if (snd != NULL) {
        if (*(u8*)(snd + 0x5) & 1) {
            if (*(s32*)(arg0 + 0x250) < 0) {
                if (gVoiceSfxHandle == NULL) {
                    void* v = MemAllocCounted(1);
                    if (v != NULL) v = AudioListeners_Reset(v);
                    gVoiceSfxHandle = v;
                }
                *(s32*)(arg0 + 0x250) = PlaySoundAt(*(u8**)(*(u8**)(arg0 + 0x228) + 0x108), arg0, *(void**)(arg0 + 0x4), 0);
            }
        } else {
            PlaySoundAt(snd, NULL, *(void**)(arg0 + 0x4), 0);
        }
    }
    (*(VisFn*)(*(u8**)arg0 + 0x14))(arg0, 0);
    s32 x = *(s32*)(*(u8**)(arg0 + 0x228) + 0x10);
    if (x != 0) {
        ProjectileAnimate(arg0, x, 1, 1);
    }
    ScopedLockDtor(&lock, -1);
    if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev;
        if (*(u8**)(arg0 + 0x23C) != NULL && fn_801F38F8(*(u8**)(arg0 + 0x23C)) != 0) {
            ev = (u8*)EventPost(0, *(u8**)(arg0 + 0x23C));
        } else {
            ev = (u8*)EventPost(0, NULL);
        }
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = *(f32*)(arg0 + 0x194);
            *(f32*)(ev + 0x8) = *(f32*)(arg0 + 0x198);
            *(f32*)(ev + 0xC) = *(f32*)(arg0 + 0x19C);
            *(f32*)(ev + 0x10) = *(f32*)(arg0 + 0x1AC);
            *(f32*)(ev + 0x14) = *(f32*)(arg0 + 0x1B0);
            *(f32*)(ev + 0x18) = *(f32*)(arg0 + 0x1B4);
            *(u8**)(ev + 0x1C) = *(u8**)(arg0 + 0x228);
            *(s32*)(ev + 0x20) = *(s32*)(arg0 + 0x30);
        }
    }
    return 1;
}

// 0x8006F61C
// Constructor: base constructor, sets the vtable and, if the child at +4 exists, flags it (|4) and
// sets its state byte to 2. Returns the object.
u8* Entity_Static_Construct(u8* arg0, s32 type, u8* rec, s32 reset) {
    Entity_Game_Construct(arg0, type, rec, reset);
    u8* child = *(u8**)(arg0 + 0x4);
    *(void**)arg0 = lbl_8035A4C8;
    if (child != NULL) {
        *(u32*)(child + 0x1C) = *(u32*)(child + 0x1C) | 4;
        *(u8*)(*(u8**)(arg0 + 0x4) + 0x34) = 2;
    }
    return arg0;
}

// 0x800701A4
// Returns the HUD config block for the current lab state (gLab+0x48, -1..11), or NULL.
void* Lab_GetHudConfig(void) {
    switch (*(s32*)((u8*)gLab + 0x48)) {
    case -1: return lbl_803C6F40;
    case 0:  return lbl_803C6970;
    case 1:  return lbl_803C6BF0;
    case 2:  return lbl_803C6AA0;
    case 3:  return lbl_803C6A38;
    case 4:  return lbl_803C6900;
    case 5:  return lbl_803C68B0;
    case 6:  return lbl_803C6B30;
    case 7:  return lbl_803C69E8;
    case 8:  return lbl_803C6F10;
    case 9:  return lbl_803C6D18;
    case 10: return lbl_803C6D98;
    case 11: return lbl_803C6C78;
    }
    return NULL;
}

// 0x800A75C8
// Swings the HUD needle widget: maps the ratio at +0x264 (over the table entry) to an angle between
// -62.68 and 108.04 degrees (via 26.4 at the midpoint), stores it in radians and refreshes the widget.
void SawBlade_UpdateNeedle(u8* arg0) {
    u8* hud = (u8*)ExperimentHud_FindWidget();
    if (hud != NULL) {
        u8* needle = (u8*)UIWidgetFindChild(hud, kHashBuzzsawNeedle);
        f32 t = *(f32*)(arg0 + 0x264) / *(f32*)(lbl_80346AB8 + Experiment_GetGrade(needle) * 4);
        f32 lo, hi, k;
        if (t > 0.5f) {
            lo = 26.4f;
            hi = 108.04f;
            k = (f32)(2.0 * ((f64)t - 0.5));
        } else {
            lo = -62.68f;
            k = 2.0f * t;
            hi = 26.4f;
        }
        *(f32*)(needle + 0x90) = 0.0f;
        *(f32*)(needle + 0x94) = 0.0f;
        f32 deg = lo + k * (hi - lo);
        *(f32*)(needle + 0x98) = 0.017453292f * deg;
        (*(UIAngleFn*)(*(u8**)(needle + 0x138) + 0x2C))(needle, 0x18, 0.0f, deg);
    }
}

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
            if (fn_8001B044(*(u8**)(arg0 + 0x44), (u32)conv) != 0) {
                HudShowConversation(*(u8**)(arg0 + 0x44), *(s32*)(arg0 + 0x30));
                fn_8001B128(*(u8**)(arg0 + 0x44));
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
        if (fn_8001B044(*(u8**)(arg0 + 0x44), hash) != 0 && *(s32*)(gScriptCtx + 0x18) == 5) {
            u8* hud = *(u8**)(arg0 + 0x44);
            s32 saved = fn_8001B094(*(u8**)(arg0 + 0x44));
            u8 flag = *(u8*)(hud + 0x430);
            HudShowConversation(hud, (s32)hash);
            fn_8001B128(*(u8**)(arg0 + 0x44));
            HudUpdateScreens(*(void**)(*(u8**)(arg0 + 0x44) + 0x434), 1.0f);
            *(u8*)(*(u8**)(arg0 + 0x44) + 0x430) = 1;
            fn_8001B164(*(u8**)(arg0 + 0x44));
            if (saved != 0) {
                fn_8001B09C(*(u8**)(arg0 + 0x44), saved);
            }
            if (flag != 0) {
                *(u8*)(*(u8**)(arg0 + 0x44) + 0x430) = 1;
            }
        }
    }
}

// 0x800DEC78
// Constructor: sets the vtable, initialises the subobject at +0xC, stores the owner at +8 and
// zeroes three floats. Returns the object.
u8* CameraMode_Construct(u8* arg0, s32 arg1) {
    *(void**)arg0 = lbl_8035FDF8;
    SphereGraph_Construct(arg0 + 0xC);
    *(s32*)(arg0 + 0x8) = arg1;
    *(f32*)(arg0 + 0x50) = lbl_805FE8B0;
    *(f32*)(arg0 + 0x34) = lbl_805FE8B0;
    *(f32*)(arg0 + 0x3C) = lbl_805FE8B0;
    return arg0;
}

// 0x800E03F0
// Switches the object's state (+0xD4) unless locked (+0x60): state 0 re-arms from states 2/3,
// state 2 and 3 snapshot the position floats and reset the motion fields.
void FollowCamera_SetState(u8* arg0, s32 arg1) {
    s32 old = *(s32*)(arg0 + 0xD4);
    if (old != arg1 && *(u8*)(arg0 + 0x60) == 0) {
        if (arg1 == 0) {
            if ((u32)(old - 2) <= 1U) {
                *(u8*)(arg0 + 0x95) = 1;
                *(f32*)(arg0 + 0x50) = lbl_805FE8B0;
            }
        } else if (arg1 == 2) {
            f32 z = lbl_805FE8B0;
            *(f32*)(arg0 + 0x5C) = *(f32*)(arg0 + 0x4C);
            *(f32*)(arg0 + 0x64) = *(f32*)(arg0 + 0x68);
            *(f32*)(arg0 + 0xA4) = z;
            *(f32*)(arg0 + 0xA8) = z;
            *(f32*)(arg0 + 0xAC) = z;
            *(f32*)(arg0 + 0x50) = z;
            *(s32*)(arg0 + 0x54) = 0;
            *(u8*)(arg0 + 0x95) = 0;
            *(u8*)(arg0 + 0x78) = 0;
            *(u8*)(arg0 + 0x94) = 0;
            *(s32*)(arg0 + 0xB0) = 0;
            *(f32*)(arg0 + 0xB4) = z;
        } else if (arg1 == 3) {
            f32 a = *(f32*)(arg0 + 0x4C);
            f32 b = *(f32*)(arg0 + 0x68);
            f32 z = lbl_805FE8B0;
            *(f32*)(arg0 + 0x5C) = a;
            *(f32*)(arg0 + 0x64) = b;
            *(u8*)(arg0 + 0x95) = 0;
            *(u8*)(arg0 + 0x78) = 0;
            *(u8*)(arg0 + 0x94) = 0;
            *(s32*)(arg0 + 0xB0) = 0;
            *(f32*)(arg0 + 0xB4) = z;
        }
        *(s32*)(arg0 + 0xD4) = arg1;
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

// 0x8010720C
// Returns the word at +4 of level `arg0`'s 0x20-byte level record, or 0 for ids >= 0x43.
u32 fn_8010720C(u32 arg0) {
    if (arg0 < 0x43u) {
        return *(u32*)(gLevelFlags + ((arg0 & 0xFF) << 5) + 0x4);
    }
    return 0;
}

// 0x80142898
// Removes `arg0` from the callback table (first match), shifting later entries down by one.
void FrameCallbacks_Remove(void* arg0) {
    s32 i = 0;
    s32 n = gFrameCallbackCount;

    if (n > 0) {
        for (; i < n; i++) {
            if (gFrameCallbacks[i] == arg0) break;
        }
    }
    if (i < gFrameCallbackCount) {
        s32 last = gFrameCallbackCount - 1;
        gFrameCallbackCount = last;
        for (s32 k = i; k < last; k++) {
            gFrameCallbacks[k] = gFrameCallbacks[k + 1];
        }
    }
}

}  // extern "C"
