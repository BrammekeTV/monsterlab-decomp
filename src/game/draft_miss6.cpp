// Miscellaneous functions from the sixth "missing" draft batch: combat HUD selection, prop state
// step and effects, trigger camera/zone events, footstep and music sounds, save free-space checks,
// UI cursor flush, texture loading, render default state, stick and timer helpers.
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

typedef void (*UIVisFn)(void*, s32);                             // element vtable (+0x138): 0x2C show, 0x30 hide

typedef s32  (*ShapeFn)(u8*, u8*);

extern "C" {
void   CharacterStartReaction(void* ch);                         // 0x8004E3D0

void   LimbPlayReaction(void* limb, u8* reaction, BOOL special); // 0x8004F398

void   ReactionBuildRecover(u8* out, void* fighter);             // 0x802159C4
void   ScopedLockCtor(ScopedLock* l);                            // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                 // 0x801F53B0
void*  ScreenSetFindElement(void* set, u32 hash);                // 0x80198F18
void   ScreenSetsActivate(void* sets, u32 hash);                 // 0x8018D70C
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

s32 TriggerDoAction(void* action, void* a1, void* a2);        // 0x801E0054
void   UIPlayAnim(void* el, u32 anim);                           // 0x8019BE40

void   PropPlayFx(void* prop, u32 key);                         // 0x801254F8
BOOL   SpawnEffectAtPos(u8* mgr, u8* effect, const f32* pos, u8** owner);   // 0x801C81D8

s32    PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

u32    fn_8003F858(void);                                        // 0x8003F858
s32    fn_8003F8D4(void);                                        // 0x8003F8D4

void   CombatHud_ResetSelection(void);                                        // 0x80046F5C

void   Prop_SetState(u8* prop, u32 state, f32 t);                  // 0x800699E4
void   Prop_Kill(u8* prop);                                    // 0x80069EEC

void   PropBlast_Trigger(u8* prop, u8* data, s32 a, s32 b);            // 0x801225F4
s32    Debris_AddVolume(u8* collider);                                // 0x80124824 (adds the collider volume to gDebrisVolumeUnit)
BOOL   DebrisSpawnForCollider(u8* collider);                     // 0x801249C4

void   fn_801B154C(u8* group, u32 key, ShapeFn fn, u8* arg);     // 0x801B154C

void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C

void*  MemAllocCounted(s32 n);                                       // 0x801D40E0

void   EffectRows_FreeAllItems(void* p);                                     // 0x801ED130

u8*    AudioListeners_Reset(u8* v);                                     // 0x80209814
void   SoundVoiceHandle_Release(s32 handle);                                  // 0x8020A398

}

// Defined in save.cpp with C++ linkage.
extern "C++" {

}

extern u8*  gBattle;                     // 0x805FBBB8
extern f32  gDebrisVolume;               // 0x805FB2E0
extern f32  gDebrisVolumeUnit;           // 0x805FB2DC
extern u8*  gDebrisEffect;               // 0x805FB2E4

extern "C++" void* gScreenSets;          // 0x805FB654

extern const u32  gBattleHudAnimHashes[];        // 0x80358A08 (HUD animation hashes)
extern const u32  gSelectionHudNotReadyEvents[];        // 0x805F85E8 (UI events sent while an action is not ready)
extern const u32  gBattleHudElementHashes[];        // 0x805F8630 (HUD element hashes)

extern "C" u8   sCombatHudActionReady[];              // 0x805FB09C (per action: ready flag, sActionReady in combat_hud.cpp)
extern u8   lbl_805FB0A8[];              // 0x805FB0A8
extern u8   lbl_805FB0A9[];              // 0x805FB0A9
extern s32  lbl_805FB0B0[];              // 0x805FB0B0
extern u8 gSelectionHudVisible;              // 0x805FB0BE

extern s32  lbl_805FB2D8;                // 0x805FB2D8

extern void* gVoiceSfxHandle;               // 0x805FBBAC (sound context)

extern u8   gParticleEffectMgr[];              // 0x8047C760 (effect manager)

#define HUD_COMBAT 0x1B66AC94   // "UI_MSA_Combat_HUD"

static const u32 kHashBase = 0xF62113D5u;   // "Base"

// Creates the sound context on first use.
static void EnsureSoundContext(void) {
    if (gVoiceSfxHandle == NULL) {
        void* p = MemAllocCounted(1);
        if (p != NULL) p = (void*)AudioListeners_Reset((u8*)p);
        gVoiceSfxHandle = p;
    }
}

extern "C" {

// 0x80046BA4
// Shows the combat selection HUD: re-selects the HUD screen, plays the cursor animations, restarts
// the reactions of every fighter's limbs and starts the camera animation.
void ShowSelectionHUD(void) {
    CombatHud_ResetSelection();
    if (lbl_805FB0A8[0] != 0) {
        lbl_805FB0A9[0] = 1;
        return;
    }
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    if (*(u32*)set != HUD_COMBAT) return;

    UIEvent_SendToAllScreens(0x94B21702);
    ScreenSetsActivate(gScreenSets, 0x7A1060A7);
    for (s32 i = 0; i < 2; i++) {
        if (sCombatHudActionReady[i] == 0) UIEvent_SendToAllScreens(gSelectionHudNotReadyEvents[i]);
    }

    u8* cur = (u8*)ScreenSetsCurrent(gScreenSets);
    if (cur != NULL && *(u32*)cur == HUD_COMBAT) {
        void* el = ScreenSetFindElement(cur, gBattleHudElementHashes[0]);
        if (el != NULL && lbl_805FB0B0[0] != 1) {
            lbl_805FB0B0[0] = 1;
            UIPlayAnim(el, gBattleHudAnimHashes[1]);
        }
    }
    cur = (u8*)ScreenSetsCurrent(gScreenSets);
    if (cur != NULL && *(u32*)cur == HUD_COMBAT) {
        void* el = ScreenSetFindElement(cur, gBattleHudElementHashes[1]);
        if (el != NULL && lbl_805FB0B0[1] != 1) {
            lbl_805FB0B0[1] = 1;
            UIPlayAnim(el, gBattleHudAnimHashes[3]);
        }
    }

    u8* el = (u8*)ScreenSetFindElement(set, 0x7A1060A7);
    if (el != NULL) (*(UIVisFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);

    for (s32 f = 0; f < 2; f++) {
        u8* fighter = *(u8**)(gBattle + f * 4 + 0xA00);
        u8 reactions[5 * 0x100];
        ReactionBuildRecover(reactions, fighter);
        for (s32 j = 0; j < 5; j++) {
            u8* limb = *(u8**)(fighter + j * 4);
            if (limb != NULL) {
                u8* obj = *(u8**)(limb + 0x20);
                if (obj != NULL) obj -= 0x264;
                LimbPlayReaction(obj, reactions + j * 0x100, 1);
            }
        }
        u8* ch = *(u8**)(fighter + 0x1C);
        if (ch != NULL) ch -= 0xC48;
        CharacterStartReaction(ch);
    }

    if (fn_8003F8D4() != 0) {
        PlayBossCameraAnimation(fn_8003F858());
    } else {
        PlayCameraAnimation(fn_8003F858());
    }
    SendNISSignal(0x10A8EECC);
    ((u8*)&gSelectionHudVisible)[0] = 1;
}

// 0x80069FDC
// Advances a prop to its next state. Plays the current state's effect and sound, releases its emitter
// and handle, then (when a next state exists) fires the state actions, sets the new state and adds the
// state's size. Returns 1 when it advanced, 0 when there was no next state (the prop is finished).
BOOL PropIncrementState(void* prop) {
    u8* p = (u8*)prop;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    u8* def = *(u8**)(p + 0x9C);
    if (def == NULL) {
        ScopedLockDtor(&lock, -1);
        return 0;
    }

    u32 fx = *(u32*)(def + 0xB4);
    if (fx != 0) PropPlayFx(p, fx);
    EnsureSoundContext();
    PlaySoundAt((u8*)(*(void**)(def + 0xB8)), 0, (u8*)(*(u8**)(p + 4)), 0);
    s8 effectDuration = *(s8*)(def + 0xC0);
    if (effectDuration > 0) PropBlast_Trigger(p, *(u8**)(p + 4), 0, effectDuration);
    u8* emitter = *(u8**)(p + 0xA8);
    if (emitter != NULL) {
        fn_801C849C(gParticleEffectMgr, emitter);
        *(u8**)(p + 0xA8) = NULL;
    }
    EffectRows_FreeAllItems(p + 0x94);
    s32 handle = *(s32*)(p + 0xAC);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(p + 0xAC) = -1;
    }

    u8* state = *(u8**)(p + 4);
    if ((s32)(*(u8*)(state + 0x35) + 1) >= *(s32*)(p + 0x1A4)) {
        Prop_Kill(p);
        ScopedLockDtor(&lock, -1);
        return 0;
    }

    u8* d = *(u8**)(p + 0x9C);
    if (d != NULL && ((*(u32*)(d + 0x94) >> 27) & 0xF)) TriggerDoAction(d + 0x94, p, NULL);
    if ((*(u32*)(p + 0x64) >> 27) & 0xF) TriggerDoAction(p + 0x64, p, NULL);
    f32 t = 0.0f;
    if (*(s32*)(p + 0xA0) != 0) t = (f32)*(u8*)(*(u8**)(p + 4) + 0x38) / 255.0f;
    Prop_SetState(p, *(u8*)(*(u8**)(p + 4) + 0x35) + 1, t);
    d = *(u8**)(p + 0x9C);
    if (d != NULL && ((*(u32*)(d + 0x98) >> 27) & 0xF)) TriggerDoAction(d + 0x98, p, NULL);
    if ((*(u32*)(p + 0x68) >> 27) & 0xF) TriggerDoAction(p + 0x68, p, NULL);
    u8* cur = *(u8**)(p + 4);
    *(f32*)(cur + 0x24) = *(f32*)(cur + 0x24) + *(f32*)(*(u8**)(p + 0x9C) + 0x24);
    *(f32*)(p + 0x158) = *(f32*)(*(u8**)(p + 0x9C) + 0x24);
    ScopedLockDtor(&lock, -1);
    return 1;
}

// 0x801254F8
// Plays the effect with the given key from the effect table (0xEC bytes per record, sorted when the
// table's flag at +0x14 is set, else searched linearly). Remembers it for the debris code, then spawns
// it at the prop's collider shapes ("Base" group) or, without collider, at its position.
void PropPlayFx(void* prop, u32 key) {
    u8* p = (u8*)prop;
    lbl_805FB2D8 = 0;
    gDebrisVolumeUnit = 0.0f;
    gDebrisVolume = 0.0f;

    u8* table = *(u8**)(gParticleEffectMgr + 0x1C);
    s32 idx = -1;
    if (*(u8*)(table + 0x14) != 0) {
        s32 hi = *(s32*)(table + 0xC);
        s32 lo = -1;
        while (hi - lo > 1) {
            s32 sum = hi + lo;
            s32 mid = (sum + (s32)((u32)sum >> 31)) >> 1;
            u32 k = *(u32*)(*(u8**)(table + 0x10) + mid * 0xEC);
            if (key <= k) hi = mid;
            if (key > k) lo = mid;
        }
        if (key == *(u32*)(*(u8**)(table + 0x10) + hi * 0xEC)) idx = hi;
    } else {
        s32 count = *(s32*)(table + 0xC);
        for (s32 i = 0; i < count; i++) {
            if (key == *(u32*)(*(u8**)(table + 0x10) + i * 0xEC)) {
                idx = i;
                break;
            }
        }
    }
    u8* effect = NULL;
    if (idx >= 0) effect = *(u8**)(table + 0x10) + idx * 0xEC;
    gDebrisEffect = effect;
    if (effect == NULL) return;

    u8* collider = *(u8**)(p + 0x8C);
    if (collider != NULL) {
        if (*(s32*)(effect + 8) == 1) {
            f32 pos[4] = { *(f32*)(p + 0x18), *(f32*)(p + 0x1C), *(f32*)(p + 0x20), 0.0f };
            SpawnEffectAtPos(gParticleEffectMgr, effect, pos, NULL);
            return;
        }
        fn_801B154C(collider, kHashBase, (ShapeFn)Debris_AddVolume, NULL);
        fn_801B154C(*(u8**)(p + 0x8C), kHashBase, (ShapeFn)DebrisSpawnForCollider, NULL);
    } else {
        u8* at = *(u8**)(p + 4);
        f32 pos[4] = { *(f32*)(at + 0), *(f32*)(at + 4), *(f32*)(at + 8), 0.0f };
        SpawnEffectAtPos(gParticleEffectMgr, effect, pos, NULL);
    }
}

}  // extern "C"
