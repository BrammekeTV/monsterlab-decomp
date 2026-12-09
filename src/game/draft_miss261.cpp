// UI helpers in 0x8019-0x801B: colour space conversion, track cursor search, UI model stubs.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32   BounceOverlayAlphaTask_Update(u8* a, void* b, f32 dt);                                // 0x801B7C5C

// 0x801B7C58
// Thunk to BounceOverlayAlphaTask_Update (vtable entry), same arguments.
s32 BounceOverlayAlphaTask_UpdateThunk(u8* a, void* b, f32 dt) {
    return BounceOverlayAlphaTask_Update(a, b, dt);
}

}  // extern "C"
