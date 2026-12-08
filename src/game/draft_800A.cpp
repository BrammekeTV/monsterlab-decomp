// Functions in 0x800Axxxx (saw-blade boss prop: setup, state callbacks, std::map node insert/erase).
#include "game/clip_ring.h"
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFnSelf)(u8* self);              // virtual slot taking only the sub-object
typedef u8*  (*VFnRetPtr)(u8* self);            // virtual slot returning a pointer
typedef void (*VFnGetVec)(f32* out, u8* self);  // virtual slot writing a vec3

extern "C" {

void  EntitySyncTransform(void* entity, int a);                  // 0x801B4F4C
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                   // 0x80070458 (ignores its argument)
void  ExperimentBase_Reset(u8* p);                                        // 0x80070460
void  FloatStoreClamped(u8* p, f32 v);                                 // 0x80070FAC
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                          // 0x800712BC
void CastleSaw_AimCamera(u8* p);                                // 0x800A0BAC

s32   SawBlade_StartSound(u8* p);                                        // 0x800A6694 (returns a PlaySound handle)
void  SawBlade_Update(u8* a, u8* b, u8* c, f32 dt);                  // 0x800A7020

void  SawBlade_SendEvent(u8* p, s32 a);                                 // 0x800A71C8
void  SawBlade_UpdateNeedle(u8* p);                                        // 0x800A75C8
void  SawBlade_UpdateAnim(u8* p);                                        // 0x800A76B4
void  SawBlade_UpdateStateCue(u8* p);                                        // 0x800A7828
f32   SawBlade_GetPowerRatio(u8* p);                                        // 0x800A791C
u8*   TrackRing_GetCurrentPiece(u8* p);                                        // 0x800C2FF0

void  AnimPlayer_SetTimeFraction(u8* p, f32 t);                                 // 0x8018BEA4

void* MemAllocCounted(s32 n);                                        // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                                      // 0x80209814

extern u8   gWorldState[];          // 0x803E6D00 (holds a pointer to the world block; +0xC frame delta)

extern f32  lbl_80346A58[];         // 0x80346A58 (f32 table indexed by Experiment_GetGrade)

extern f32  lbl_80346B28[];         // 0x80346B28 (f32 table indexed by Experiment_GetGrade)

extern f32  lbl_805FDE40;           // 0x805FDE40 (0.0f)
extern f32  lbl_805FDE44;           // 0x805FDE44 (start value for +0xCF4)
extern f32  lbl_805FDE50;           // 0x805FDE50 (1.0f)

extern f32  lbl_805FDE7C;           // 0x805FDE7C (scale)
extern f32  lbl_805FDE80;           // 0x805FDE80 (threshold)

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

// Sets the "position written / dirty" flag bits on a transform block (0x20 word), one load/store each.
static void SetMoveFlags(u8* t) {
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x10000000;
}

// Creates the shared voice SFX handle if it does not exist yet.
static void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// 0x800A19C0
// Boss start state: signals the blade, starts the two voice sounds, picks the timer from the
// Experiment_GetGrade-indexed table, and places/animates the rollers relative to the boss.
void CastleSaw_Reset(u8* p) {
    f32 v[3];
    ExperimentBase_Reset(p);
    SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0xCA90298Eu);
    EnsureVoiceHandle();
    *(s32*)(p + 0xCF8) = PlaySound(0xE2DCC1BAu, 0, 0, 0, 0, 0);
    EnsureVoiceHandle();
    *(s32*)(p + 0xCFC) = PlaySound(0xE7E15D02u, 0, 0, 0, 0, 0);
    SawBlade_StartSound(*(u8**)(p + 0xC8C));
    f32 t = lbl_80346A58[Experiment_GetGrade(NULL)];
    *(f32*)(p + 0xCD0) = t;
    ExperimentHudSetCountdown(p, (s32)t, 0);
    u8* vt = *(u8**)(p + 0x160);
    ClipRingPoint(v, p + 0x8C);
    u8* roller = *(u8**)(p + 0xCAC);
    u8* xf = *(u8**)(roller + 0x4);
    *(f32*)(xf + 0x0) = *(f32*)(p + 0xCB0) + v[0];
    *(f32*)(xf + 0x4) = *(f32*)(p + 0xCB4) + v[1];
    *(f32*)(xf + 0x8) = *(f32*)(p + 0xCB8) + v[2];
    SetMoveFlags(roller);
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 phase = *(f32*)(p + 0xCCC) + dt * SawBlade_GetPowerRatio(*(u8**)(p + 0xC8C));
    *(f32*)(p + 0xCCC) = phase;
    if (phase > lbl_805FDE50) *(f32*)(p + 0xCCC) = phase - lbl_805FDE50;
    u8* r = *(u8**)(p + 0xCAC);
    AnimPlayer_SetTimeFraction((*(VFnRetPtr*)(*(u8**)r + 0x10))(r), *(f32*)(p + 0xCCC));
    EntitySyncTransform(*(u8**)(p + 0xCAC), 0);
}

// 0x800A1C2C
// Boss update: advances the +0xCF4 and +0xCD0 timers (signalling and notifying the blade when they
// run out), moves the blade/rollers while active, and refreshes the HUD timer.
void CastleSaw_UpdateGame(u8* p, f32 dt) {
    f32 v[3];
    f32 v2[3];
    // slot 0x14 is the clip ring's update (TrackRing_Update): it takes dt, still in f1 from the entry
    void* ray = (*(void*(**)(u8*, f32))(*(u8**)(p + 0x160) + 0x14))(p + 0x8C, dt);
    f32 t = *(f32*)(p + 0xCF4) + dt * lbl_80346B28[Experiment_GetGrade(ray)];
    *(f32*)(p + 0xCF4) = t;
    FloatStoreClamped(p, lbl_805FDE7C * t);
    if (*(f32*)(p + 0xCF4) <= lbl_805FDE40) {
        GameFlowSignal(0x117741C3, 0, 0);
        SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x50B782D3u);
    }
    if (*(f32*)(p + 0xCD0) <= lbl_805FDE40) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
        SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x50B782D3u);
    }
    if (*(u8*)(p + 0xCC8) != 0) {
        SawBlade_Update(*(u8**)(p + 0xC8C), p + 0x8C, p + 0xCE8, *(f32*)(gWorldState + 0xC));
        ClipRingPoint(v, p + 0x8C);
        ClipRingPoint(v2, p + 0x8C);
        u8* roller = *(u8**)(p + 0xCAC);
        u8* xf = *(u8**)(roller + 0x4);
        *(f32*)(xf + 0x0) = *(f32*)(p + 0xCB0) + v2[0];
        *(f32*)(xf + 0x4) = *(f32*)(p + 0xCB4) + v2[1];
        *(f32*)(xf + 0x8) = *(f32*)(p + 0xCB8) + v2[2];
        SetMoveFlags(roller);
        f32 delta = *(f32*)(gWorldState + 0xC);
        f32 phase = *(f32*)(p + 0xCCC) + delta * SawBlade_GetPowerRatio(*(u8**)(p + 0xC8C));
        *(f32*)(p + 0xCCC) = phase;
        if (phase > lbl_805FDE50) *(f32*)(p + 0xCCC) = phase - lbl_805FDE50;
        u8* r = *(u8**)(p + 0xCAC);
        AnimPlayer_SetTimeFraction((*(VFnRetPtr*)(*(u8**)r + 0x10))(r), *(f32*)(p + 0xCCC));
        EntitySyncTransform(*(u8**)(p + 0xCAC), 0);
        SawBlade_UpdateAnim(*(u8**)(p + 0xC8C));
    }
    SawBlade_UpdateStateCue(*(u8**)(p + 0xC8C));
    SawBlade_UpdateNeedle(*(u8**)(p + 0xC8C));
    CastleSaw_AimCamera(p);
    TrackRing_GetCurrentPiece(p + 0x8C);
    f32 left = *(f32*)(p + 0xCD0) - dt;
    *(f32*)(p + 0xCD0) = left;
    if (left < lbl_805FDE40) *(f32*)(p + 0xCD0) = lbl_805FDE40;
    f32 cur = *(f32*)(p + 0xCD0);
    ExperimentHudSetCountdown(p, (s32)cur, cur < lbl_805FDE80);
}

// 0x800A232C
// Resets the boss: +0xCF4 timer to lbl_805FDE44, clears +0xC88, runs two virtual slots on the
// sub-object, notifies the blade (0x9B51AA64) and reloads the +0xCD0 timer from the table.
void CastleSaw_ResetGame(u8* p) {
    *(f32*)(p + 0xCF4) = lbl_805FDE44;
    SawBlade_UpdateNeedle(*(u8**)(p + 0xC8C));
    *(s32*)(p + 0xC88) = 0;
    (*(VFnSelf*)(*(u8**)(p + 0x160) + 0x10))(p + 0x8C);
    (*(void (**)(u8*, u8*))(*(u8**)(p + 0x160) + 0xC))(p + 0x8C, p + 0xC74);
    SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x9B51AA64u);
    CastleSaw_AimCamera(p);
    f32 t = lbl_80346A58[Experiment_GetGrade(NULL)];
    *(f32*)(p + 0xCD0) = t;
    ExperimentHudSetCountdown(p, (s32)t, 0);
}

}  // extern "C"
