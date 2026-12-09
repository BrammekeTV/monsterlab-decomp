// Second half of the miss44 drafts: screen-set UI element helpers (UIActivationGrid_*,
// UIElement_*), Statistics display hook, NIS frame effects, the combat-leave check and the
// SFX voice table reset. Checked against the asm (sh tools/dump.sh <name>).
#include "types.h"

extern "C" {

s32         FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);    // 0x8016195C

}

extern u8   gFrameFx[];                                 // 0x8040E5F0 (frame effects object)

extern "C" {

// 0x801DBBC0
void StartNISFrameFx(void) {
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
}

// 0x801DBC98
void StartNISTVStaticFrameFx(void) {
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x10, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
    FrameFx_StartEffect(gFrameFx, 0x12, 0, NULL);
}

}  // extern "C"
