// Missing-function batch 153: UI engine helpers (0x8017xxxx - 0x8019Bxxx).
#include <string.h>
#include "types.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void* fn_80330D80(s32 size);                                                // 0x80330D80

}

extern "C" {

// 0x801785A8
// Resets a render-state record: unit colour/scale floats, four 0x30-byte texture-stage entries
// with default wrap/filter/mapping bytes, then the blend and flag fields at +0x118.
void fn_801785A8(u8* p) {
    *(s32*)(p + 0x54) = 0;
    for (s32 i = 0; i < 0x50; i += 4) {
        f32 v = 1.0f;
        if (i >= 0x20 && i < 0x30) v = 0.0f;
        *(f32*)(p + i) = v;
    }
    u8* e = p;
    for (s32 i = 0; i < 4; i++) {
        *(u16*)(e + 0x58) = 0;
        *(u16*)(e + 0x5A) = 0xC00;
        *(s32*)(e + 0x5C) = 0;
        *(u16*)(e + 0x60) = 0;
        *(u8*)(e + 0x62) = 1;
        *(u8*)(e + 0x63) = 1;
        *(u8*)(e + 0x64) = 3;
        *(u8*)(e + 0x65) = 0;
        *(u8*)(e + 0x66) = 0;
        *(u8*)(e + 0x67) = 0;
        *(u8*)(e + 0x68) = 2;
        *(u8*)(e + 0x69) = 2;
        *(u8*)(e + 0x6A) = 2;
        *(u8*)(e + 0x6B) = 1;
        *(u8*)(e + 0x6C) = 7;
        *(u8*)(e + 0x6D) = 0;
        *(u16*)(e + 0x70) = 0;
        *(u16*)(e + 0x72) = 0xC00;
        *(s32*)(e + 0x74) = 0;
        *(u16*)(e + 0x78) = 0;
        *(u8*)(e + 0x7A) = 1;
        *(u8*)(e + 0x7B) = 1;
        *(u8*)(e + 0x7C) = 3;
        *(u8*)(e + 0x7D) = 0;
        *(u8*)(e + 0x7E) = 0;
        *(u8*)(e + 0x7F) = 0;
        *(u8*)(e + 0x80) = 2;
        *(u8*)(e + 0x81) = 2;
        *(u8*)(e + 0x82) = 2;
        *(u8*)(e + 0x83) = 1;
        *(u8*)(e + 0x84) = 7;
        *(u8*)(e + 0x85) = 0;
        e += 0x30;
    }
    *(f32*)(p + 0x118) = 1.0f;
    *(u16*)(p + 0x11C) = 0x8006;
    *(u16*)(p + 0x11E) = 0x302;
    *(u16*)(p + 0x120) = 0x303;
    *(u16*)(p + 0x122) = 0x8006;
    *(u16*)(p + 0x124) = 1;
    *(u16*)(p + 0x126) = 0;
    *(s32*)(p + 0x128) = 0;
    *(s32*)(p + 0x12C) = 0x01010101;
    *(u16*)(p + 0x130) = 0x405;
    *(u16*)(p + 0x132) = 0x203;
    *(u16*)(p + 0x134) = 0;
    *(u8*)(p + 0x136) = 0;
    *(u8*)(p + 0x137) = 1;
    *(u8*)(p + 0x138) = 0;
    *(u8*)(p + 0x139) = 1;
}

// 0x8017ABB8
// Fills the render-state block with defaults, then sets the byte flags at +0xCFC/+0xD10 from the
// mode index (0..3).
void PassStateRecord_InitDefaults(u8* p, s32 mode) {
    *(s32*)(p + 0x4) = 1;
    *(u8*)(p + 0x14) = 0;
    *(u8*)(p + 0x1C) = 0;
    *(u8*)(p + 0x24) = 1;
    *(u8*)(p + 0x25) = 0xF;
    *(s32*)(p + 0x28) = 1;
    *(s32*)(p + 0x2C) = 0;
    *(s32*)(p + 0x30) = 2;
    *(s32*)(p + 0x34) = 3;
    *(s32*)(p + 0x8) = 1;
    *(s32*)(p + 0x1F4) = 0;
    *(s32*)(p + 0xC) = 2;
    *(u8*)(p + 0x430) = 0;
    *(s32*)(p + 0x434) = 0;
    *(s32*)(p + 0x438) = 0;
    *(s32*)(p + 0x43C) = 0;
    *(s32*)(p + 0x458) = 0xF;
    *(s32*)(p + 0x45C) = 2;
    *(s32*)(p + 0x460) = 0xA;
    *(s32*)(p + 0x464) = 4;
    *(s32*)(p + 0x47C) = 7;
    *(s32*)(p + 0x480) = 1;
    *(s32*)(p + 0x484) = 5;
    *(s32*)(p + 0x488) = 7;
    *(u8*)(p + 0x498) = 1;
    *(s32*)(p + 0x49C) = 0;
    *(s32*)(p + 0x4A0) = 0;
    *(s32*)(p + 0x4A4) = 7;
    *(s32*)(p + 0x4C0) = 0xF;
    *(s32*)(p + 0x4C4) = 8;
    *(s32*)(p + 0x4C8) = 0;
    *(s32*)(p + 0x4CC) = 0xF;
    *(s32*)(p + 0x4E4) = 7;
    *(s32*)(p + 0x4E8) = 4;
    *(s32*)(p + 0x4EC) = 0;
    *(s32*)(p + 0x4F0) = 7;
    switch (mode) {
    case 0:
        *(u8*)(p + 0xCFC) = 0;
        *(u8*)(p + 0xD10) = 0;
        break;
    case 1:
    case 2:
        *(u8*)(p + 0xCFC) = 0;
        break;
    case 3:
        *(u8*)(p + 0xCFC) = 1;
        break;
    }
}

// 0x80187B68
// Pool init: count = n + 1, an entry pool of size nodes (0x14 bytes each) chained as a free list
// (head at +0xC), a zeroed table of count * 0xC bytes at +4, and the last node's link cleared.
void UIAtlasPool_Init(u8* p, s32 n, s32 size) {
    *(s32*)(p + 0x0) = n + 1;
    *(void**)(p + 0x8) = fn_80330D80(size * 0x14);
    void* tbl = fn_80330D80(*(s32*)(p + 0x0) * 0xC);
    *(void**)(p + 0x4) = tbl;
    memset(tbl, 0, *(s32*)(p + 0x0) * 0xC);
    *(void**)(p + 0xC) = *(void**)(p + 0x8);
    for (s32 i = 0; i < size - 1; i++) {
        u8* node = *(u8**)(p + 0x8) + i * 0x14;
        *(u8**)node = node + 0x14;
    }
    *(void**)(*(u8**)(p + 0x8) + (size - 1) * 0x14) = NULL;
    *(s32*)(p + 0x10) = 0;
    *(s16*)(p + 0x16) = -1;
    *(s16*)(p + 0x14) = -1;
    *(s16*)(p + 0x1A) = 0;
    *(s16*)(p + 0x18) = 0;
}

}  // extern "C"
