// Missing functions batch 12: arm-wrestle arm movement, brain chunk updates, astral pickup,
// field-repair health assignment, battle HUD turn marker, limb loss sequence, misc script callbacks.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

void  BrainChunk_UpdateFlight(u8* chunk, s32 a, f32 dt);                         // 0x80082474

extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

}

extern "C++" {

}

extern "C" {

// 0x8008345C
// Bounce state update: clears the timer at +0x2B8 and runs the shared brain chunk update with dt.
void BrainChunkUpdateBounce(u32 /*0x56*/ a0) {
    u8* chunk = (u8*)(uintptr_t)a0;
    *(s32*)(chunk + 0x2B8) = 0;
    BrainChunk_UpdateFlight(chunk, 1, *(f32*)(gWorldState + 0xC));
}

}  // extern "C"
