// Misc. game helpers: bug splat / goo effects, world pick tests, small struct copies.
#include "types.h"
#include <math.h>

extern "C" {

u32      Entity_AttachToBoneWithRotation(u8* a, u8* b, s32 c, f32* v0, f32* v1, s32 d);  // 0x801B5420

}

// Calls the object's slot at +0x2C of the vtable stored at +0x138.

extern "C" {

// 0x800B8624
// Sets the target at +0x28C and tests it from the entity's position relative to the current record's origin;
// on a hit clears bit 0 of the entity flags.
s32 ArmWrestleMechArm_AttachHand(u8* arg0, u8* arg1) {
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
    if (Entity_AttachToBoneWithRotation(*(u8**)(arg0 + 0x28C), arg0, *(s32*)(arg0 + 0x298), a, b, 1) == 1) {
        u8* e = *(u8**)(arg0 + 0x4);
        *(u32*)(e + 0x20) &= 0xFFFFFFFE;
        return 1;
    }
    return 0;
}

}  // extern "C"
