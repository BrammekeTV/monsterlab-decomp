// Small functions: render/HUD/audio/pad-connect helpers (pz4a batch).
#include "types.h"

extern "C" {

void HudUpdateScreens(void* screens, f32 dt);                   // 0x801BB5BC

void InputBlockUpdate(u8* p, f32 dt);                                      // 0x801B9278 (arg = *(hud + 4))

}

extern "C" {

// 0x801ACBEC
// If the HUD has a screens object (+0): run InputBlockUpdate on +4 when set, then update the screens.
void fn_801ACBEC(u8* hud, f32 dt) {
    if (*(void**)(hud + 0x0) != NULL) {
        void* p = *(void**)(hud + 0x4);
        if (p != NULL) InputBlockUpdate((u8*)p, dt);
        HudUpdateScreens(*(void**)(hud + 0x0), dt);
    }
}

}  // extern "C"
