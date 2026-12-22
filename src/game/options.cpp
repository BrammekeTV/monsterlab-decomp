#include <stdio.h>
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"
#include "engine/engine.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8*    fn_8015EC9C(u8* tbl, f32 a, f32 b);                  // 0x8015EC9C

extern u8  gLightFogSettings[];             // 0x8040D500

extern u8  gWorldState[];              // 0x803E6D00

extern u8* gSaveSystem;               // 0x805FBBE0 (options record)

void*   MemAllocCounted(s32 n);

u8*     AudioListeners_Reset(u8* v);

void    SetMusicLevelClamped(f32 v);

void    SetMasterVolumeFractionClamped(f32 v);

void    SetVoiceLevelClamped(f32 v);                              // 0x8020B160 (asm reads f1 only)

extern void*      gVoiceSfxHandle;

// Volume level 0..10 (values >= 10 clamp to 10) as a 0..1 scale.
static f32 VolumeLevelScale(BOOL level) {
    s32 v = 10;
    if ((u32)level < 10u) {
        v = level;
    }
    return (f32)v / 10.0f;   // divisor lbl_805FEB6C, assumed 10.0f
}

// Creates the voice SFX handle on first use (gVoiceSfxHandle).
static void EnsureVolumeHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) {
            h = (void*)AudioListeners_Reset((u8*)h);
        }
        gVoiceSfxHandle = h;
    }
}

// Maps a brightness level (0..10) onto the colour-curve entries at gLightFogSettings: entry +4 gets a
// gamma in [1.0, 1.4] and entry +8 a bias in [-0.15, 0.15] taken from the world block (+0x1A84/+0x1A88),
// interpolated around the middle level.
static void ApplyBrightness(u32 level) {
    s32 lv = 10;
    if (level < 10) lv = (s32)level;
    f32 t = (f32)lv / 10.0f;
    u8* world = *(u8**)gWorldState;
    f32 g = *(f32*)(world + 0x1A84);
    f32 gamma = 1.0f;
    if (!(g < 1.0f)) {
        gamma = 1.4f;
        if (!(g > 1.4f)) gamma = g;
    }
    f32 b = *(f32*)(world + 0x1A88);
    f32 bias = -0.15f;
    if (!(b < -0.15f)) {
        bias = 0.15f;
        if (!(b > 0.15f)) bias = b;
    }
    if (t < 0.5f) {
        f32 u = t / 0.5f;
        f32 v = 1.4f + u * (gamma - 1.4f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, 1.4f, u) + 4) = v;
        u = t / 0.5f;
        v = -0.15f + u * (bias - -0.15f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, -0.15f, u) + 8) = v;
    } else {
        f32 u = (t - 0.5f) / 0.5f;
        f32 v = gamma + u * (1.0f - gamma);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 4) = v;
        u = (t - 0.5f) / 0.5f;
        v = bias + u * (0.15f - bias);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 8) = v;
    }
}
}

extern "C" {
// 0x800FAA14
// Sets the music volume from level a0 (0..10) without saving it.
void SetOptionsMusicVolumeTmp(BOOL a0) {
    EnsureVolumeHandle();
    SetMusicLevelClamped(VolumeLevelScale(a0));
}

// 0x800FAA9C
// Sets the music volume from level a0 (0..10) and stores the level in the save block.
void SetOptionsMusicVolume(BOOL a0) {
    EnsureVolumeHandle();
    SetMusicLevelClamped(VolumeLevelScale(a0));
    *(s16*)(gSaveSystem + 0x916) = (s16)a0;
}
}

// 0x800FAB38
BOOL GetOptionsMusicVolume(void) {
    return (BOOL)*(u16*)(gSaveSystem + 0x916);
}

extern "C" {
// 0x800FAB44
// Music volume option: adds a0 to the saved level (clamped 0..10), applies level/10 to the audio
// bus and stores the new level.
void IncOptionsMusicVolume(s32 a0) {
    u8* sb = gSaveSystem;
    s32 v = (s32)*(u16*)(sb + 0x916) + a0;
    if (v < 0) {
        v = 0;
    } else if (v > 10) {
        v = 10;
    }
    s32 q = ((u32)v < 10u) ? v : 10;
    f32 f = (f32)q / 10.0f;
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) {
            h = (void*)AudioListeners_Reset((u8*)h);
        }
        gVoiceSfxHandle = h;
    }
    SetMusicLevelClamped(f);
    *(u16*)(gSaveSystem + 0x916) = (u16)v;
}

// 0x800FAC00
// Sets the sound effects volume from level a0 (0..10) without saving it.
void SetOptionsSfxVolumeTmp(BOOL a0) {
    SetMasterVolumeFractionClamped(VolumeLevelScale(a0));
}

// 0x800FAC50
// Sets the sound effects volume from level a0 (0..10) and stores the level in the save block.
void SetOptionsSfxVolume(BOOL a0) {
    SetMasterVolumeFractionClamped(VolumeLevelScale(a0));
    *(s16*)(gSaveSystem + 0x914) = (s16)a0;
}
}

// 0x800FACB4
BOOL GetOptionsSfxVolume(void) {
    return (BOOL)*(u16*)(gSaveSystem + 0x914);
}

extern "C" {
// 0x800FACC0
// Sfx volume option: adds a0 to the saved level (clamped 0..10), applies level/10, stores the level.
void IncOptionsSfxVolume(s32 a0) {
    u8* sb = gSaveSystem;
    s32 v = (s32)*(u16*)(sb + 0x914) + a0;
    if (v < 0) {
        v = 0;
    } else if (v > 10) {
        v = 10;
    }
    s32 q = ((u32)v < 10u) ? v : 10;
    f32 f = (f32)q / 10.0f;
    SetMasterVolumeFractionClamped(f);
    *(u16*)(gSaveSystem + 0x914) = (u16)v;
}

// 0x800FAD44
// Sets the voice volume from level a0 (0..10) without saving it.
void SetOptionsVoiceVolumeTmp(BOOL a0) {
    EnsureVolumeHandle();
    SetVoiceLevelClamped(VolumeLevelScale(a0));
}

// 0x800FADCC
// Sets the voice volume from level a0 (0..10) and stores the level in the save block.
void SetOptionsVoiceVolume(BOOL a0) {
    EnsureVolumeHandle();
    SetVoiceLevelClamped(VolumeLevelScale(a0));
    *(s16*)(gSaveSystem + 0x918) = (s16)a0;
}
}

// 0x800FAE68
BOOL GetOptionsVoiceVolume(void) {
    return (BOOL)*(u16*)(gSaveSystem + 0x918);
}

extern "C" {
// 0x800FAE74
// Voice volume option: adds a0 to the saved level (clamped 0..10), applies level/10, stores the level.
void IncOptionsVoiceVolume(s32 a0) {
    u8* sb = gSaveSystem;
    s32 v = (s32)*(u16*)(sb + 0x918) + a0;
    if (v < 0) {
        v = 0;
    } else if (v > 10) {
        v = 10;
    }
    s32 q = ((u32)v < 10u) ? v : 10;
    f32 f = (f32)q / 10.0f;
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) {
            h = (void*)AudioListeners_Reset((u8*)h);
        }
        gVoiceSfxHandle = h;
    }
    SetVoiceLevelClamped(f);
    *(u16*)(gSaveSystem + 0x918) = (u16)v;
}

// 0x800FAF30
// Applies the brightness level without saving it.
void SetOptionsBrightnessTmp(BOOL a0) {
    ApplyBrightness((u32)a0);
}

// 0x800FB0B4
// Applies the brightness option level and stores it (u16) in the save block at +0x91A.
void SetOptionsBrightness(BOOL a0) {
    ApplyBrightness((u32)a0);
    *(u16*)(gSaveSystem + 0x91A) = (u16)a0;
}
}

// 0x800FB24C
BOOL GetOptionsBrightness(void) {
    return (BOOL)*(u16*)(gSaveSystem + 0x91A);
}

extern "C" {
// 0x800FB258
// Changes the brightness option by a0 steps (0..10) and rewrites the two brightness curve
// points (+4, +8) of the table at gLightFogSettings from the world-state limits.
void IncOptionsBrightness(s32 a0) {
    s32 v = (s32)*(u16*)(gSaveSystem + 0x91A) + a0;
    if (v < 0) {
        v = 0;
    } else if (v > 10) {
        v = 10;
    }
    s32 step = 10;
    if ((u32)v < 10u) step = v;
    u8* ws = *(u8**)gWorldState;
    f32 t = (f32)(u32)step / 10.0f;
    f32 g = *(f32*)(ws + 0x1A84);
    f32 hi = 1.0f;
    if (!(g < 1.0f)) {
        hi = 1.4f;
        if (!(g > 1.4f)) hi = g;
    }
    f32 o = *(f32*)(ws + 0x1A88);
    f32 oHi = -0.15f;
    if (!(o < -0.15f)) {
        oHi = 0.15f;
        if (!(o > 0.15f)) oHi = o;
    }
    if (t < 0.5f) {
        f32 k = t / 0.5f;
        f32 val = 1.4f + k * (hi - 1.4f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, 1.4f, k) + 0x4) = val;
        f32 k2 = t / 0.5f;
        f32 val2 = -0.15f + k2 * (oHi - -0.15f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, -0.15f, k2) + 0x8) = val2;
    } else {
        f32 k = (t - 0.5f) / 0.5f;
        f32 val = hi + k * (1.0f - hi);
        *(f32*)(fn_8015EC9C(gLightFogSettings, k, 0.5f) + 0x4) = val;
        f32 k2 = (t - 0.5f) / 0.5f;
        oHi = oHi + k2 * (0.15f - oHi);
        *(f32*)(fn_8015EC9C(gLightFogSettings, k2, 0.5f) + 0x8) = oHi;
    }
    *(u16*)(gSaveSystem + 0x91A) = (u16)v;
}
}

// 0x800FB42C
u32 GetOptionsRumble(void) {
    return (u32)*(u8*)(gSaveSystem + 0x91C);
}

// 0x800FB410
void SetOptionsRumble(u32 a3) {
    *(u8*)(gSaveSystem + 0x91C) = ((a3 & 0xFF) != 0);
}
