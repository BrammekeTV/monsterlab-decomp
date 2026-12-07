// Misc. game helpers: bug splat / goo effects, world pick tests, small struct copies.
#include "types.h"
#include <math.h>

struct Locator;

extern "C" {

Locator* WorldFindLocator(void* world, u32 hash);         // 0x8012AA50

u8*      fn_80138864(u8* p, s32 idx);

u32      fn_801B5420(u8* a, u8* b, s32 c, f32* v0, f32* v1, s32 d);  // 0x801B5420
s32      fn_801B5510(u8* a, u8* b, s32 c, f32* v, s32 d); // 0x801B5510

s32      fn_801D3A60(s32 zone);
u32      fn_801EC880(u8* p, u32 hash);

extern u8  gWorldState[];
}

// Calls the object's slot at +0x2C of the vtable stored at +0x138.

extern "C" {

// 0x80132F04
// Copies three 0x30-byte records (looked up per zone) into the slots at +0x20.
void fn_80132F04(u8* arg0) {
    s32 i;
    u8* pp = arg0;
    u8* dst = arg0;
    for (i = 0; i < 3; i++) {
        u8* z = *(u8**)(pp + 0x14);
        if (z != NULL) {
            u8* s = fn_80138864(arg0, fn_801D3A60(*(s32*)(z + 0x18)));
            *(s32*)(dst + 0x20) = *(s32*)(s + 0x0);
            *(s32*)(dst + 0x24) = *(s32*)(s + 0x4);
            *(s32*)(dst + 0x28) = *(s32*)(s + 0x8);
            *(s32*)(dst + 0x2C) = *(s32*)(s + 0xC);
            *(s32*)(dst + 0x30) = *(s32*)(s + 0x10);
            *(f32*)(dst + 0x34) = *(f32*)(s + 0x14);
            *(u16*)(dst + 0x38) = *(u16*)(s + 0x18);
            *(s32*)(dst + 0x3C) = *(s32*)(s + 0x1C);
            *(s32*)(dst + 0x40) = *(s32*)(s + 0x20);
            *(s32*)(dst + 0x44) = *(s32*)(s + 0x24);
            *(s32*)(dst + 0x48) = *(s32*)(s + 0x28);
            *(s32*)(dst + 0x4C) = *(s32*)(s + 0x2C);
        }
        dst += 0x30;
        pp += 4;
    }
}

// 0x800B8624
// Sets the target at +0x28C and tests it from the entity's position relative to the current record's origin;
// on a hit clears bit 0 of the entity flags.
s32 fn_800B8624(u8* arg0, u8* arg1) {
    f32 a[3];
    f32 b[3];
    *(u8**)(arg0 + 0x28C) = arg1;
    u8* ent = *(u8**)(arg0 + 0x4);
    u8* rec = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x290) * 0xC8;
    f32 dx = *(f32*)(ent + 0x0) - *(f32*)(rec + 0x5C);
    f32 dy = *(f32*)(ent + 0x4) - *(f32*)(rec + 0x60);
    f32 dz = *(f32*)(ent + 0x8) - *(f32*)(rec + 0x64);
    a[0] = 0.0f; a[1] = 0.0f; a[2] = 0.0f;
    b[0] = dx; b[1] = dy; b[2] = dz;
    if (fn_801B5420(*(u8**)(arg0 + 0x28C), arg0, *(s32*)(arg0 + 0x298), a, b, 1) == 1) {
        u8* e = *(u8**)(arg0 + 0x4);
        *(u32*)(e + 0x20) &= 0xFFFFFFFE;
        return 1;
    }
    return 0;
}

// 0x800B8708
// Tests the record named by hash arg2 (position = its translation row at +0x2C..0x34) against arg1; on a hit
// clears bit 0 of arg1's entity flags.
s32 fn_800B8708(u8* arg0, u8* arg1, u32 arg2) {
    f32 v[3];
    u32 idx = fn_801EC880(arg0 + 0x94, arg2);
    u8* rec = *(u8**)(arg0 + 0x98) + idx * 0xC8;
    f32 z = 0.0f;
    v[0] = *(f32*)(rec + 0x2C) + (*(f32*)(rec + 0x20) * z + (*(f32*)(rec + 0x8) * z + *(f32*)(rec + 0x14) * z));
    v[1] = *(f32*)(rec + 0x30) + (*(f32*)(rec + 0x24) * z + (*(f32*)(rec + 0xC) * z + *(f32*)(rec + 0x18) * z));
    v[2] = *(f32*)(rec + 0x34) + (*(f32*)(rec + 0x28) * z + (*(f32*)(rec + 0x10) * z + *(f32*)(rec + 0x1C) * z));
    if (fn_801B5510(arg0, arg1, *(s32*)(rec + 0x4), v, 1) != 0) {
        u8* e = *(u8**)(arg1 + 0x4);
        *(u32*)(e + 0x20) &= 0xFFFFFFFE;
        return 1;
    }
    return 0;
}

// 0x800B8D5C
// Resets the follow state and caches the distance between two world locators at +0x274.
void ArmWrestleLightBase_Init(u8* arg0) {
    *(f32*)(arg0 + 0x28C) = 0.0f;
    *(f32*)(arg0 + 0x290) = 1.0f;
    *(f32*)(arg0 + 0x294) = 0.0f;
    *(f32*)(arg0 + 0x298) = 1.0f;
    *(u8*)(arg0 + 0x2A8) = 1;
    *(u8*)(arg0 + 0x2A9) = 1;
    *(f32*)(arg0 + 0x2AC) = 1.0f;
    *(Locator**)(arg0 + 0x270) = WorldFindLocator(gWorldState, 0x372667E6u);
    u8* b = (u8*)WorldFindLocator(gWorldState, 0xB0381BDCu);
    u8* a = *(u8**)(arg0 + 0x270);
    f32 dx = *(f32*)(a + 0x8) - *(f32*)(b + 0x8);
    f32 dy = *(f32*)(a + 0xC) - *(f32*)(b + 0xC);
    f32 dz = *(f32*)(a + 0x10) - *(f32*)(b + 0x10);
    f32 sq = dz * dz + (dx * dx + dy * dy);
    f32 len = 0.0f;
    if (!(sq <= 0.0f)) len = sqrtf(sq);
    *(f32*)(arg0 + 0x274) = len;
}

}  // extern "C"
