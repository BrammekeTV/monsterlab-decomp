// Sound and effect script callbacks (monster voices, spray, particles, sound FX dispatch), plus
// a few small UI and battle helpers. Verified against the asm.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void    Entity_PlayLoopingSound(void* a0, u32 a1, s32 a2, s32 a3);
void    GameLog(int level, int category, const char* fmt, ...);             // 0x8000B2F0

extern const char lbl_805F9648[];
}

typedef void (*SoundGroupFn4)(void* self, u32 a1, s32 a2, s32 a3);
typedef void (*SoundGroupFn5)(void* self, u32 a1, s32 a2, s32 a3, s32 a4);

extern "C" {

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
