// Mixed small/medium functions: battle character render passes (0x8003ED08, 0x8003F1B8), a
// zone-slot object constructor (0x800DB9A4), a stat-table init (0x80122220), an entity zone
// switch (0x80128348), a light-table accumulator (0x80133A84) and the zone-slot lookups
// (0x80137684, 0x80138964).
#include "types.h"
#include <math.h>

extern "C" {

}

extern "C" {

extern u8   lbl_803E6C20[];        // 0x803E6C20 (4 records of 0x1C bytes)

}

extern "C" {

// 0x80122220
// Fills the four 0x1C-byte records at lbl_803E6C20 with per-level values: three floats at
// +0xC/+0x10/+0x14, a halfword at +0x1A and the constant 0xB at +0x18.
void fn_80122220(void) {
    u8* r = lbl_803E6C20;
    for (s32 i = 0; i < 4; i++) {
        switch (i + 1) {
        case 1: *(f32*)(r + 0xC) = 4.0f; break;
        case 2: *(f32*)(r + 0xC) = 4.0f; break;
        case 3: *(f32*)(r + 0xC) = 6.0f; break;
        case 4: *(f32*)(r + 0xC) = 10.0f; break;
        default: *(f32*)(r + 0xC) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(f32*)(r + 0x10) = 5.0f; break;
        case 2: *(f32*)(r + 0x10) = 8.0f; break;
        case 3: *(f32*)(r + 0x10) = 20.0f; break;
        case 4: *(f32*)(r + 0x10) = 30.0f; break;
        default: *(f32*)(r + 0x10) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(f32*)(r + 0x14) = 10.0f; break;
        case 2: *(f32*)(r + 0x14) = 10.0f; break;
        case 3: *(f32*)(r + 0x14) = 15.0f; break;
        case 4: *(f32*)(r + 0x14) = 20.0f; break;
        default: *(f32*)(r + 0x14) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(u16*)(r + 0x1A) = 3; break;
        case 2: *(u16*)(r + 0x1A) = 2; break;
        case 3: *(u16*)(r + 0x1A) = 4; break;
        case 4: *(u16*)(r + 0x1A) = 5; break;
        default: *(u16*)(r + 0x1A) = 0; break;
        }
        *(u16*)(r + 0x18) = 0xB;
        r += 0x1C;
    }
}

}
