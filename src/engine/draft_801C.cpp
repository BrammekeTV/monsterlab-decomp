// Collision math helpers (box / segment tests) and a scene-list buffer reset in 0x801Cxxxx.
#include "types.h"
#include "engine/math.h"

extern "C" {

extern f32 lbl_805FFC30;  // 0x805FFC30 (float constant, zero)

extern f32 lbl_805FFC80;  // 0x805FFC80 (float constant, zero)

// Distance from point arg2 to the box centred at arg0 with half extents arg1:
// negative (largest axis penetration) when inside, else the distance to the box.
// 0x801C065C
f32 BoxSignedDistance(u8* arg0, u8* arg1, u8* arg2) {
    f32 dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 ex = *(f32*)(arg1 + 0x0);
    f32 ey = *(f32*)(arg1 + 0x4);
    f32 ez = *(f32*)(arg1 + 0x8);
    f32 ax = fabsf(dx);
    f32 ay = fabsf(dy);
    f32 az = fabsf(dz);
    f32 ox = ax - ex;
    f32 oy = ay - ey;
    f32 oz = az - ez;
    if (ex >= ax && ey >= ay && ez >= az) {
        f32 m = ox > oy ? ox : oy;
        m = m > oz ? m : oz;
        return m;
    }
    f32 cx = ox > lbl_805FFC30 ? ox : lbl_805FFC30;
    f32 cy = oy > lbl_805FFC30 ? oy : lbl_805FFC30;
    f32 cz = oz > lbl_805FFC30 ? oz : lbl_805FFC30;
    f32 len2 = cz * cz + (cx * cx + cy * cy);
    f32 len = 0.0f;
    if (!(len2 <= lbl_805FFC30)) len = sqrtf(len2);
    return len;
}

// Returns 1 if point arg2 lies inside the box at arg0 with half extents arg1.
// 0x801C0830
s32 PointInBox(u8* arg0, u8* arg1, u8* arg2) {
    f32 ax = fabsf(*(f32*)(arg2 + 0x0) - *(f32*)(arg0 + 0x0));
    f32 ay = fabsf(*(f32*)(arg2 + 0x4) - *(f32*)(arg0 + 0x4));
    f32 az = fabsf(*(f32*)(arg2 + 0x8) - *(f32*)(arg0 + 0x8));
    s32 r = 0;
    if (*(f32*)(arg1 + 0x0) >= ax && *(f32*)(arg1 + 0x4) >= ay && *(f32*)(arg1 + 0x8) >= az) r = 1;
    return r;
}

// Returns 1 if point arg0 is within radius farg0 of the segment arg1 -> arg1+arg2.
// 0x801C2B40
s32 PointNearSegment(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    f32 dx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 vx = *(f32*)(arg2 + 0x0);
    f32 vy = *(f32*)(arg2 + 0x4);
    f32 vz = *(f32*)(arg2 + 0x8);
    f32 dot = dz * vz + (dx * vx + dy * vy);
    if (!(dot <= lbl_805FFC80)) {
        f32 len2 = vz * vz + (vx * vx + vy * vy);
        if (dot >= len2) {
            dx = dx - vx;
            dy = dy - vy;
            dz = dz - vz;
        } else {
            f32 t = dot / len2;
            dx = dx - vx * t;
            dy = dy - vy * t;
            dz = dz - vz * t;
        }
    }
    return (dz * dz + (dx * dx + dy * dy)) <= farg0 * farg0;
}

}  // extern "C"
