// Missing-function batch 103: movie-player command flush, UI/world helpers, rbtree erase fixup.
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8* fn_801ED684(u8* handle);
f64 fn_8033F1F8(f64 x);   // 0x8033F1F8, takes the ratio in f1, returns an angle in f1
f32 fn_8033F1FC(f32 y, f32 x);

}

extern "C" {

// 0x800E5684
// Recomputes the cached aim data of the record: unit vectors (+0x68, +0x74) from the vectors of the
// entities at +0xB0 / +0xB4, the direction from entity +0xA8 to entity +0xAC, its heading (+0x98)
// and pitch (+0x9C) angles, the point 0.8 along that direction from entity +0xA8 (+0x80), a zero
// vector (+0x8C) and the heading again at +0xA0. (Returns nothing; r3 is left over from a call.)
u8* fn_800E5684(u8* p) {
    u8* e = fn_801ED684(p + 0xB0);
    f32 vx = *(f32*)(e + 0x8), vy = *(f32*)(e + 0xC), vz = *(f32*)(e + 0x10);
    f32 inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x68) = vx * inv;
    *(f32*)(p + 0x6C) = vy * inv;
    *(f32*)(p + 0x70) = vz * inv;

    e = fn_801ED684(p + 0xB4);
    vx = *(f32*)(e + 0x8);
    vy = *(f32*)(e + 0xC);
    vz = *(f32*)(e + 0x10);
    inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x74) = vx * inv;
    *(f32*)(p + 0x78) = vy * inv;
    *(f32*)(p + 0x7C) = vz * inv;

    u8* from = fn_801ED684(p + 0xA8);
    u8* to = fn_801ED684(p + 0xAC);
    f32 dx = *(f32*)(to + 0x8) - *(f32*)(from + 0x8);
    f32 dy = *(f32*)(to + 0xC) - *(f32*)(from + 0xC);
    f32 dz = *(f32*)(to + 0x10) - *(f32*)(from + 0x10);
    inv = 1.0f / sqrtf(dz * dz + (dx * dx + dy * dy));
    f32 ux = dx * inv, uy = dy * inv, uz = dz * inv;

    *(f32*)(p + 0x98) = fn_8033F1FC(uy, ux);
    f32 len2 = uz * uz + (ux * ux + uy * uy);
    f32 len = 0.0f;
    if (!(len2 <= 0.0f)) len = sqrtf(len2);
    if (len < 0.001f) {
        *(f32*)(p + 0x9C) = 0.0f;
        *(f32*)(p + 0x98) = 0.0f;
    } else {
        f32 ratio = uz / len;
        if (ratio < -1.0f) *(f32*)(p + 0x9C) = -3.1415927f;
        if (ratio > 1.0f) *(f32*)(p + 0x9C) = 3.1415927f;
        else *(f32*)(p + 0x9C) = (f32)fn_8033F1F8((f64)ratio);
    }

    u8* origin = fn_801ED684(p + 0xA8);
    f32 ox = *(f32*)(origin + 0x8), oy = *(f32*)(origin + 0xC), oz = *(f32*)(origin + 0x10);
    *(f32*)(p + 0x80) = ox + ux * 0.8f;
    *(f32*)(p + 0x84) = oy + uy * 0.8f;
    *(f32*)(p + 0x88) = oz + uz * 0.8f;
    *(f32*)(p + 0x8C) = 0.0f;
    *(f32*)(p + 0x90) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0xA0) = *(f32*)(p + 0x98);
    return origin;  // r3 is left holding the last lookup result; callers pass it on
}

}  // extern "C"
