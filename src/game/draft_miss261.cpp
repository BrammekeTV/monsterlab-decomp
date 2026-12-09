// UI helpers in 0x8019-0x801B: colour space conversion, track cursor search, UI model stubs.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32   fn_8019555C(u8* list);                                              // 0x8019555C
s32   fn_801AA974(u8* self, s32 loop, s32 rev, f32 pos);                  // 0x801AA974
s32   UIAnimTrack_Evaluate(u8* self, f32 pos);                                     // 0x801AAC08

s32   BounceOverlayAlphaTask_Update(u8* a, void* b, f32 dt);                                // 0x801B7C5C

// 0x801AA7D8
// Updates a track at the given position when its list has at least two entries.
void fn_801AA7D8(void* track, s32 loop, s32 rev, f32 pos) {
    u8* self = (u8*)track;
    if (fn_8019555C(*(u8**)(self + 0x4)) < 2) {
        return;
    }
    fn_801AA974(self, loop, rev, pos);
    UIAnimTrack_Evaluate(self, pos);
}

// 0x801B7C58
// Thunk to BounceOverlayAlphaTask_Update (vtable entry), same arguments.
s32 BounceOverlayAlphaTask_UpdateThunk(u8* a, void* b, f32 dt) {
    return BounceOverlayAlphaTask_Update(a, b, dt);
}

}  // extern "C"
