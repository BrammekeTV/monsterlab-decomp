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

s32    PlaySoundAt(void* sound, void* owner, const void* pos, int b);     // 0x80209ABC

s32    Experiment_GetGrade(void* ray);                                           // 0x80070458
void   ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

void*  UIWidgetFindChild(void* widget, u32 hash);                         // 0x80199AEC

s32    fn_80063D6C(u8* self, u8* a, void* pos, u8* b, s32 c, s32 d, s32 e);   // 0x80063D6C
void   fn_800645C8(u8* self, void* pos);                                  // 0x800645C8
void   ProjectileAnimate(u8* self, s32 a, s32 b, s32 c);                        // 0x800653F4
void*  ExperimentHud_FindWidget(void);                                                 // 0x80070F4C

void*  MemAllocCounted(s32 n);                                                // 0x801D40E0

u32    fn_801F38F8(u8* a3);                                               // 0x801F38F8
void*  AudioListeners_Reset(void* v);                                              // 0x80209814

extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level

extern u8 lbl_80346AB8[];                    // 0x80346AB8 (f32 table)

extern void* gVoiceSfxHandle;                   // 0x805FBBAC (voice SFX handle)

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

// 0x8010720C
// Returns the word at +4 of level `arg0`'s 0x20-byte level record, or 0 for ids >= 0x43.
u32 fn_8010720C(u32 arg0) {
    if (arg0 < 0x43u) {
        return *(u32*)(gLevelFlags + ((arg0 & 0xFF) << 5) + 0x4);
    }
    return 0;
}

}  // extern "C"
