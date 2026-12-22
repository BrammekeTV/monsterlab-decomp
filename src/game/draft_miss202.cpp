// Object constructors in 0x8002xxxx..0x8003xxxx (UI/minigame controller objects) and ParticleEmitter_InitDirection.
#include <math.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

// defined in small_8003c.cpp (C++ linkage)
extern "C++" {

}

extern "C" {

}

extern "C" {

// 0x801CA30C
// Builds an orthonormal basis from the direction vector in arg1 (x,y,z,w; normalised, with an
// up vector of +Z, or +Y when the direction is parallel to it) and uses it to rotate the local
// offset stored at (obj+0x5C)+0x1BC; the result is written as a position to arg0+0x30 and +0x40.
void ParticleEmitter_InitDirection(u8* arg0, f32* arg1) {
    f32 x = arg1[0];
    f32 y = arg1[1];
    f32 z = arg1[2];
    f32 len2 = z * z + (x * x + y * y);
    f32 ux = 0.0f;
    f32 uy = 0.0f;
    f32 uz = 1.0f;
    f32 dx, dy, dz;
    if (len2 == 0.0f) {
        dx = 0.0f;
        dy = 0.0f;
        dz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        dx = x * inv;
        dy = y * inv;
        dz = z * inv;
    }
    f32 t = fabsf(uz * dz + (ux * dx + uy * dy)) - 1.0f;
    if (t > -0.0001f && t < 0.0001f) {
        ux = 0.0f;
        uy = 1.0f;
        uz = 0.0f;
    }
    u8* o = *(u8**)(arg0 + 0x5C);
    f32 vy = *(f32*)(o + 0x1C0);
    f32 vx = *(f32*)(o + 0x1BC);
    f32 vz = *(f32*)(o + 0x1C4);
    f32 A = dy * uz - dz * uy;
    f32 B = dz * ux - dx * uz;
    f32 C = dx * uy - dy * ux;
    f32 D = B * dz - C * dy;
    f32 E = C * dx - A * dz;
    f32 F = A * dy - B * dx;
    f32 out0 = 0.0f + (D * vz + (A * vx + dx * vy));
    f32 out1 = 0.0f + (E * vz + (B * vx + dy * vy));
    f32 out2 = 0.0f + (F * vz + (C * vx + dz * vy));
    *(f32*)(arg0 + 0x40) = out0;
    *(f32*)(arg0 + 0x44) = out1;
    *(f32*)(arg0 + 0x48) = out2;
    *(f32*)(arg0 + 0x4C) = 0.0f;
    *(f32*)(arg0 + 0x30) = out0;
    *(f32*)(arg0 + 0x34) = out1;
    *(f32*)(arg0 + 0x38) = out2;
    *(f32*)(arg0 + 0x3C) = 0.0f;
}

}  // extern "C"
