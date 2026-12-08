// Sound and effect script callbacks (monster voices, spray, particles, sound FX dispatch), plus
// a few small UI and battle helpers. Verified against the asm.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32     PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);            // 0x80209ABC

void*   MemAllocCounted(s32 n);
u8*     AudioListeners_Reset(u8* v);
void    Entity_PlayLoopingSound(void* a0, u32 a1, s32 a2, s32 a3);
void    GameLog(int level, int category, const char* fmt, ...);             // 0x8000B2F0

extern void* gVoiceSfxHandle;

extern const char lbl_805F9648[];
}

typedef void (*SoundGroupFn4)(void* self, u32 a1, s32 a2, s32 a3);
typedef void (*SoundGroupFn5)(void* self, u32 a1, s32 a2, s32 a3, s32 a4);

extern "C" {

// Lazily creates the shared voice SFX handle (gVoiceSfxHandle) on first use.
static void VoiceSfxEnsureHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// 0x8010FA4C
// Plays sound a0 on the voice channel. Returns 0 without playing if the sound is flagged (bit 0
// of +0x5).
s32 PlaySoundEffect(u32 a0) {
    u8* snd = (u8*)(uintptr_t)a0;
    if (snd != NULL && (snd[0x5] & 1)) return 0;
    VoiceSfxEnsureHandle();
    return PlaySoundAt((u8*)snd, 0, NULL, 0);
}

// 0x8010FAC8
// Like PlaySoundEffect, but first stores a1 (low byte) at +0x2E of the sound.
s32 PlaySoundEffectWithEffect(u32 a0, s32 a1) {
    u8* snd = (u8*)(uintptr_t)a0;
    if (snd != NULL) {
        if (snd[0x5] & 1) return 0;
        snd[0x2E] = (u8)a1;
    }
    VoiceSfxEnsureHandle();
    return PlaySoundAt((u8*)snd, 0, NULL, 0);
}

// 0x801DB498
// Logs a0 as a string at level 1, category 3. Does nothing if a0 is NULL.
void Print(u32 a0) {
    if (a0 == 0) return;
    GameLog(1, 3, lbl_805F9648, (const char*)(uintptr_t)a0);
}

// 0x801DDDDC
// Sets the byte at +0x2E of sound a1 to a3, then tail-calls Entity_PlayLoopingSound.
void PlayLoopingSoundFXWithEffect(void* a0, u32 a1, s32 a2, s32 a3) {
    if (a0 == NULL) return;
    *(u8*)((u8*)(uintptr_t)a1 + 0x2E) = (u8)a3;
    Entity_PlayLoopingSound(a0, a1, a2, a3);
}

// 0x801DDDF0
void PlayLoopingSoundGroupFX(void* a0, u32 a1, s32 a2) {
    if (a0 == NULL) return;
    (*(SoundGroupFn4*)(*(u8**)a0 + 0xA8))(a0, a1, 1, a2);
}

// 0x801DDE14
void PlayLoopingSoundGroupFXWithEffect(void* a0, u32 a1, s32 a2, s32 a3) {
    if (a0 == NULL) return;
    (*(SoundGroupFn5*)(*(u8**)a0 + 0xAC))(a0, a1, 1, a2, a3);
}

}  // extern "C"
