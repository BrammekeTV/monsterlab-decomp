// Castle minigame score/combo update, creature bump, spin-bob effect and sphere-ray hit tests
// (0x8008xxxx-0x800Axxxx).
#include "types.h"
#include "engine/math.h"

extern "C" {

void QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);                              // 0x80145EE8

u8* fn_8006FBDC(void);                                                                        // 0x8006FBDC

f32 fn_8033F200(f32 a, f32 b);                                                                // 0x8033F200 (fmod)
f32 sinf(f32 x);

}

extern "C" {

// 0x8009E308
// Bobbing/spinning motion of the attached transform while the manager's value at +0x3EC is negative;
// otherwise clears the active flag (bit 0 of +0x15C).
void AstralPickUp_UpdateMotion(u8* p, f32 dt) {
    u8* mgr = fn_8006FBDC();
    f32 gate = *(f32*)(*(u8**)(mgr + 0x198) + 0x3EC);
    if (!(gate >= 0.0f)) {
        f32 offX = 0.0f;
        f32 offY = 0.0f;
        f32 offZ = 0.0f;
        *(u32*)(p + 0x15C) = *(u32*)(p + 0x15C) | 1;
        *(f32*)(p + 0x290) = *(f32*)(p + 0x290) + dt;
        f32 per = *(f32*)(p + 0x294);
        f32 ph = fn_8033F200(*(f32*)(p + 0x290), per) / *(f32*)(p + 0x294);
        offX = sinf(1.5707964f * (0.63661975f * (6.2831855f * ph))) * (0.75f * 6.0f);
        f32 half = 0.5f * *(f32*)(p + 0x294);
        f32 ph2 = fn_8033F200(*(f32*)(p + 0x290), half) / (0.5f * *(f32*)(p + 0x294));
        offZ = sinf(1.5707964f * (0.63661975f * (6.2831855f * ph2))) * (0.2f * 6.0f);
        f32 px = *(f32*)(p + 0x274) + offX;
        f32 py = *(f32*)(p + 0x278) + offY;
        f32 pz = *(f32*)(p + 0x27C) + offZ;
        u8* xf = *(u8**)(p + 4);
        *(f32*)(xf + 0) = px;
        *(f32*)(xf + 4) = py;
        *(f32*)(xf + 8) = pz;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x8000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x4000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;

        *(f32*)(p + 0x298) = *(f32*)(p + 0x298) + 15.0f * dt;
        Vec3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        Quat spin;
        QuatFromAxisAngle(&spin, &axis, 0.63661975f * *(f32*)(p + 0x298));

        // rot = base * spin, base quaternion at +0x280 (x, y, z, w)
        f32 bw = *(f32*)(p + 0x28C);
        f32 bx = *(f32*)(p + 0x280);
        f32 by = *(f32*)(p + 0x284);
        f32 bz = *(f32*)(p + 0x288);
        xf = *(u8**)(p + 4);
        f32 qx = (by * spin.z) + ((bw * spin.x) + (bx * spin.w)) - (bz * spin.y);
        f32 qy = (bz * spin.x) + ((by * spin.w) + ((bw * spin.y) - (bx * spin.z)));
        f32 qz = (bz * spin.w) + (((bw * spin.z) + (bx * spin.y)) - (by * spin.x));
        f32 qw = (((bw * spin.w) - (bx * spin.x)) - (by * spin.y)) - (bz * spin.z);
        *(f32*)(xf + 0xC) = qx;
        *(f32*)(xf + 0x10) = qy;
        *(f32*)(xf + 0x14) = qz;
        *(f32*)(xf + 0x18) = qw;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x8000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x4000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        return;
    }
    *(u32*)(p + 0x15C) = *(u32*)(p + 0x15C) & ~1u;
}

}  // extern "C"
