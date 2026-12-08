// Matchup screen helpers, game-flow quit/cleanup, and small lookups in 0x8001xxxx-0x801Exxxx.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"

extern "C" s32  lbl_805FAE8C;               // 0x805FAE8C (quit-to-menu flag)

extern "C" {
#include "game/script_callbacks.h"

void   BufferFree(void* p);                                          // 0x801D4980

void   NodeRef_GetPosition(f32* out, u8* ref);                               // 0x801ED788

}

extern "C" {

// 0x801EC03C
// Clears the object's first word and frees its buffer at +4.
void EntityPart_FreeBuffer(u8* arg0) {
    *(s32*)(arg0 + 0x0) = 0;
    BufferFree(*(void**)(arg0 + 0x4));
    *(void**)(arg0 + 0x4) = NULL;
}

// 0x8000CDE8
// Flags that the game should quit to the main menu.
void GameFlowQuitToMainMenu(void) {
    lbl_805FAE8C = 1;
}

// 0x801DDD64
// Returns the state ID stored at +4 of the state entry for the current index (0 if none).
// The entry table is reached through two pointer loads from the script context.
u32 GetCurrentStateID(ScriptCtx* a0) {
    u8* ctx = (u8*)a0;
    u8* entry = NULL;

    if (ctx != NULL) {
        s32 idx = *(s32*)(ctx + 0x4);
        if (idx > -1) {
            u8* table = *(u8**)(*(u8**)ctx);
            entry = table + idx * 0x30;
        }
        if (entry != NULL) {
            return *(u32*)(entry + 0x4);
        }
        return 0U;
    }
    return 0U;
}

// 0x800ECADC
// Distance from the entity's position (at +4 of a0) to the point given by handle a1.
f32 GetDistanceTo(void* a0, u32 a1) {
    f32 ref[3];
    f32 dist = 0.0f;
    u8* pos;
    f32 dx, dy, dz, d2;

    NodeRef_GetPosition(ref, (u8*)(uintptr_t)a1);
    pos = *(u8**)((u8*)a0 + 0x4);
    dx = *(f32*)(pos + 0x0) - ref[0];
    dy = *(f32*)(pos + 0x4) - ref[1];
    dz = *(f32*)(pos + 0x8) - ref[2];
    d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (d2 > 0.0f) {
        dist = sqrtf(d2);
    }
    return dist;
}

}  // extern "C"
