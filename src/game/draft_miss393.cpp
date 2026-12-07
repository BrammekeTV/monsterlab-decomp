// Drafts miss393: scene-object submit loop (0x80183BD0), light-slot selection for point and spot
// lights (0x80185200, 0x8018542C) and the billboard/matrix basis builder (0x801868D4).
#include <math.h>

#include "types.h"

extern "C" {

extern u8  lbl_80400FF0[];               // 0x80400FF0 (renderer matrix block; floats at +0..+8 = camera vector)
extern f32 gViewMatrix[12];             // 0x804010D8 (3x4 matrix)
extern s32 gMatrixBuildFlags;                 // 0x805F920C (matrix build flags)

}

extern "C" {

// 0x801868D4
// Builds a 3x4 basis into arg0 from gMatrixBuildFlags: bit 0 = camera-facing basis from the 3x4
// matrix and the camera vector (else identity), bit 1 = +1 in z, bit 2 = scale (3,3,4) with a
// -3.14 z offset.
void fn_801868D4(u8* arg0) {
    f32* m = gViewMatrix;
    f32* o = (f32*)arg0;
    if (gMatrixBuildFlags & 1) {
        f32 c0 = *(f32*)(lbl_80400FF0 + 0x0);
        f32 c1 = *(f32*)(lbl_80400FF0 + 0x4);
        f32 c2 = *(f32*)(lbl_80400FF0 + 0x8);
        f32 x = m[9] + (m[6] * c2 + (m[0] * c0 + m[3] * c1));
        f32 y = m[10] + (m[7] * c2 + (m[1] * c0 + m[4] * c1));
        f32 z = -(m[11] + (m[8] * c2 + (m[2] * c0 + m[5] * c1)));
        f32 nx, ny, nz;
        f32 len2 = z * z + (x * x + y * y);
        if (len2 == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));   // original: frsqrte with two Newton steps
            nx = x * r;
            ny = y * r;
            nz = z * r;
        }
        o[6] = nx;
        o[7] = ny;
        o[8] = nz;
        // w = n x up (up = +Z), normalised
        f32 ax = 0.0f * nx - 0.0f * nz;
        f32 ay = 1.0f * nz - 0.0f * ny;
        f32 az = 0.0f * ny - 1.0f * nx;
        f32 wx, wy, wz;
        len2 = az * az + (ay * ay + ax * ax);
        if (len2 == 0.0f) {
            wx = 0.0f;
            wy = 0.0f;
            wz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));
            wx = ay * r;
            wy = ax * r;
            wz = az * r;
        }
        o[0] = wx;
        o[1] = wy;
        o[2] = wz;
        // u = n x w, normalised
        f32 bx = ny * wz - nz * wy;
        f32 by = nz * wx - nx * wz;
        f32 bz = nx * wy - ny * wx;
        f32 ux, uy, uz;
        len2 = bz * bz + (bx * bx + by * by);
        if (len2 == 0.0f) {
            ux = 0.0f;
            uy = 0.0f;
            uz = 0.0f;
        } else {
            f32 r = (f32)(1.0 / sqrt((f64)len2));
            ux = bx * r;
            uy = by * r;
            uz = bz * r;
        }
        o[3] = ux;
        o[4] = uy;
        o[5] = uz;
        // first row = u x n
        o[0] = uy * nz - uz * ny;
        o[1] = uz * nx - ux * nz;
        o[2] = ux * ny - uy * nx;
        o[9] = 0.0f;
        o[10] = 0.0f;
        o[11] = 0.0f;
    } else {
        o[0] = 1.0f;
        o[1] = 0.0f;
        o[2] = 0.0f;
        o[3] = 0.0f;
        o[4] = 1.0f;
        o[5] = 0.0f;
        o[6] = 0.0f;
        o[7] = 0.0f;
        o[8] = 1.0f;
        o[9] = 0.0f;
        o[10] = 0.0f;
        o[11] = 0.0f;
    }
    if (gMatrixBuildFlags & 2) {
        o[9] = o[9] + 0.0f;
        o[10] = o[10] + 0.0f;
        o[11] = o[11] + 1.0f;
    }
    if (gMatrixBuildFlags & 4) {
        f32 tx = o[9] * 3.0f;
        f32 ty = o[10] * 3.0f;
        f32 tz = o[11] * 4.0f;
        o[9] = tx;
        o[10] = ty;
        o[11] = tz;
        o[0] = o[0] * 3.0f;
        o[1] = o[1] * 3.0f;
        o[2] = o[2] * 4.0f;
        o[3] = o[3] * 3.0f;
        o[4] = o[4] * 3.0f;
        o[5] = o[5] * 4.0f;
        o[6] = o[6] * 3.0f;
        o[7] = o[7] * 3.0f;
        o[8] = o[8] * 4.0f;
        o[9] = tx + 0.0f;
        o[10] = ty + 0.0f;
        o[11] = tz + -3.14f;
    }
}

}  // extern "C"
