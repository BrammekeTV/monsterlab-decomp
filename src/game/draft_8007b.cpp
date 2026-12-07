// Experiment sound table and small helpers in 0x8007xxxx.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

s32     PlaySoundAt(void* sound, int a, const void* pos, int b);  // 0x80209ABC

void*   MemAllocCounted(s32 n);                                       // 0x801D40E0
void*   AudioListeners_Reset(void* v);                                     // 0x80209814
void    SoundVoiceHandle_Release(s32 handle);                                  // 0x8020A398
u32     SoundVoice_IsActive(s32 handle);                                  // 0x8020A9A8 (signature guessed)
void SoundSetVolume(s32 id, f32 v);                                       // 0x8020B0AC (signature guessed)

extern u8 gExperimentSounds[];     // 0x803C5740 (experiment sound table, 0x10 bytes per entry)
extern s32 gExperimentSoundCount;      // 0x805FB12C (entry count)
extern void* gVoiceSfxHandle;    // 0x805FBBAC (voice SFX handle)

// Entry layout: +0 sound, +4 owner, +8 id, +0xC handle (-1 = none).

// Creates the voice SFX handle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
}

// 0x80070270
// Maps a single-bit mask (0x1..0x8000) to a name hash; 0 for anything else.
u32 ExperimentUIScreenHash(s32 mask) {
    switch (mask) {
    case 0x1:    return 0x634B9C91;
    case 0x2:    return 0x4A0420DE;
    case 0x4:    return 0xEB9E9819;
    case 0x8:    return 0xC4DF2204;
    case 0x10:   return 0xAF5709C6;
    case 0x20:   return 0x8016B3DB;
    case 0x40:   return 0xEB80FD6F;
    case 0x80:   return 0xFA1F900C;
    case 0x100:  return 0xD55E2A11;
    case 0x200:  return 0x2066CC8C;
    case 0x400:  return 0x0F277691;
    case 0x800:  return 0xB7CAF015;
    case 0x1000: return 0x39FFF8CF;
    case 0x2000: return 0x16BE42D2;
    case 0x4000: return 0x4AD84AA2;
    case 0x8000: return 0xF89709F6;
    default:     return 0;
    }
}

// 0x80070978
// Adds (owner, sound, id) to the experiment sound table if not present yet (max 99 entries).
void RegisterExperimentSound(void* owner, u32 sound, u32 id) {
    s32 n = gExperimentSoundCount;
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < n; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id && *(u32*)(e + 0) == sound) return;
    }
    if (n + 1 >= 0x64) return;
    e = gExperimentSounds + n * 0x10;
    gExperimentSoundCount = gExperimentSoundCount + 1;
    *(void**)(e + 4) = owner;
    *(u32*)(e + 8) = id;
    *(u32*)(e + 0) = sound;
    *(s32*)(e + 0xC) = -1;
}

// 0x800709FC
// For each matching entry: stop its handle, set the sound's byte at +0x2E, restart it. With an
// owner the position is read from owner+4.
void PlayExperimentSoundAttached(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        if (owner != NULL) {
            *(s32*)(e + 0xC) = PlaySoundAt(*(void**)(e + 0), 0, *(void**)(*(u8**)(e + 4) + 4), 0);
        } else {
            *(s32*)(e + 0xC) = PlaySoundAt(*(void**)(e + 0), 0, NULL, 0);
        }
    }
}

// 0x80070B18
// Like PlayExperimentSoundAttached, but a non-null owner value is passed as the second argument
// of PlaySoundAt (prop location) with no position.
void PlayExperimentSoundAtPropLocation(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        if (owner != NULL) {
            *(s32*)(e + 0xC) = PlaySoundAt(*(void**)(e + 0), (int)(intptr_t)owner, NULL, 0);
        } else {
            *(s32*)(e + 0xC) = PlaySoundAt(*(void**)(e + 0), 0, NULL, 0);
        }
    }
}

// 0x80070C30
// Restarts every matching entry's sound at volume byte vol, no position.
void PlayExperimentSound(void* owner, u32 id, s32 vol) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) != owner || *(u32*)(e + 8) != id) continue;
        s32 h = *(s32*)(e + 0xC);
        if (h != -1) SoundVoiceHandle_Release(h);
        u8* snd = *(u8**)(e + 0);
        if (snd != NULL) *(u8*)(snd + 0x2E) = (u8)vol;
        EnsureVoiceHandle();
        *(s32*)(e + 0xC) = PlaySoundAt(*(void**)(e + 0), 0, NULL, 0);
    }
}

// 0x80070D00
// Stops and clears the handle of every matching entry.
void StopExperimentSound(void* owner, u32 id) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id) {
            s32 h = *(s32*)(e + 0xC);
            if (h != -1) {
                SoundVoiceHandle_Release(h);
                *(s32*)(e + 0xC) = -1;
            }
        }
    }
}

// 0x80070D88
// First matching entry: if it has a live handle, query it via SoundVoice_IsActive; otherwise 0.
u32 ExperimentSound_IsPlaying(void* owner, u32 id) {
    u8* e = gExperimentSounds;
    for (s32 n = gExperimentSoundCount; n > 0; n--, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id) {
            if (*(s32*)(e + 0xC) == -1) return 0;
            EnsureVoiceHandle();
            return SoundVoice_IsActive(*(s32*)(e + 0xC));
        }
    }
    return 0;
}

// 0x80070E30
// Calls SoundSetVolume(v) once per matching entry that has a live handle.
void SetExperimentSoundVolume(void* owner, u32 id, f32 v) {
    u8* e = gExperimentSounds;
    for (s32 i = 0; i < gExperimentSoundCount; i++, e += 0x10) {
        if (*(void**)(e + 4) == owner && *(u32*)(e + 8) == id && *(s32*)(e + 0xC) != -1) {
            SoundSetVolume(*(s32*)(e + 0xC), v);
        }
    }
}

}  // extern "C"
