// Renderer matrix load and the colour-ramp (fade) object: 0x801561C0, 0x8015ECA8, 0x8015F224,
// 0x8015F4CC.
#include <math.h>
#include "../engine/rend_dl_inline.h"

extern "C" {

// 0x8015ECA8
// Copies the fade object's saved settings block (0x00..0x78, with its two flag bytes) into the
// working copy at +0xA0.., and 9 floats from +0x7C into +0x11C; +0x9C also goes to +0x13C.
void fn_8015ECA8(u8* p) {
    for (s32 i = 0; i < 8; i++) {
        *(f32*)(p + 0x11C + i * 4) = *(f32*)(p + 0x7C + i * 4);
    }
    f32 last = *(f32*)(p + 0x9C);
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 30; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x13C) = last;
}

}  // extern "C"
