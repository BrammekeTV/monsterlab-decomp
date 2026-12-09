// Misc game functions from the miss40 batch: battle/match request helpers, script-callable
// setters for NIS and tutorial state, entity facing/transform callbacks, and the save banner.
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

extern "C" {

// 0x801B8658
// Copies the four orientation floats from the script argument block into the entity's
// transform (+0xC..+0x18) and sets the entity's update flags (+0x20).
void SetEntityOrientationCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0xC)  = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x10) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x14) = *(f32*)(src + 0x8);
    *(f32*)(ent + 0x18) = *(f32*)(src + 0xC);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

// 0x801B85B8
// Copies the three position floats from the script argument block into the entity's position
// (+0x0..+0x8) and sets the entity's update flags (+0x20).
void SetEntityPositionCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x8) = *(f32*)(src + 0x8);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

}  // extern "C"
