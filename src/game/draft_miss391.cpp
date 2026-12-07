// Frame-effect dispatcher, skeleton/bone buffer copy, sphere-vs-triangle test, bone matrix
// builder and the per-pass draw hook runner.
#include "types.h"
#include <math.h>

extern "C" {

void Sg_DrawRecordedMesh(u8* a, s32 b, s32 c);                  // 0x801873C0

extern u8 lbl_80348F38[];     // 0x80348F38 (shader/object dispatch table)
extern u8 gSgDrawStats[];     // 0x804129E8 (counters)
extern u8 gSgDrawListPassEnabled;       // 0x805F9328 (draw enable byte)

extern u8* gSgCurrentObject;      // 0x805FB610 (object being drawn)
}

typedef void (*DispatchFn)(void* obj, u8* buf, u8* entry);

// Triangle edge test for fn_8016CD60: p, q, other are sphere-relative vertices. Takes the
// foot of the perpendicular from the sphere centre onto line p-q (as the offset perp from p);
// true when that point is outside the sphere and the third vertex lies beyond it.
static bool EdgeRejects(const f32* p, const f32* q, const f32* other, f32 r2) {
    f32 ex = q[0] - p[0];
    f32 ey = q[1] - p[1];
    f32 ez = q[2] - p[2];
    f32 len2 = ez * ez + (ex * ex + ey * ey);
    f32 t = (ez * p[2] + (ex * p[0] + ey * p[1])) / len2;
    f32 px = p[0] - ex * t;
    f32 py = p[1] - ey * t;
    f32 pz = p[2] - ez * t;
    f32 d = pz * pz + (px * px + py * py);
    if (d > r2) {
        f32 o = pz * other[2] + (px * other[0] + py * other[1]);
        if (d < o) return true;
    }
    return false;
}

extern "C" {

// 0x8016CD60
// Sphere (centre arg0[0..2], radius arg0[3]) against triangle arg1/arg2/arg3. On a hit stores the
// travel fraction (-dist / radius) in *t, the triangle normal in normal, and returns 1.
s32 fn_8016CD60(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32* t, u8* normal) {
    f32 cx = *(f32*)(arg0 + 0x0);
    f32 cy = *(f32*)(arg0 + 0x4);
    f32 cz = *(f32*)(arg0 + 0x8);
    f32 r = *(f32*)(arg0 + 0xC);
    f32 v1x = *(f32*)(arg1 + 0x0), v1y = *(f32*)(arg1 + 0x4), v1z = *(f32*)(arg1 + 0x8);
    f32 v2x = *(f32*)(arg2 + 0x0), v2y = *(f32*)(arg2 + 0x4), v2z = *(f32*)(arg2 + 0x8);
    f32 v3x = *(f32*)(arg3 + 0x0), v3y = *(f32*)(arg3 + 0x4), v3z = *(f32*)(arg3 + 0x8);

    // Vertices relative to the sphere centre.
    f32 A[3] = {v1x - cx, v1y - cy, v1z - cz};
    f32 B[3] = {v2x - cx, v2y - cy, v2z - cz};
    f32 C[3] = {v3x - cx, v3y - cy, v3z - cz};
    // Triangle edges v2-v1 and v3-v1.
    f32 ux = v2x - v1x, uy = v2y - v1y, uz = v2z - v1z;
    f32 wx = v3x - v1x, wy = v3y - v1y, wz = v3z - v1z;

    // Bounding box of the triangle against the sphere's cube.
    f32 minx = (A[0] < B[0]) ? A[0] : B[0];
    f32 miny = (A[1] < B[1]) ? A[1] : B[1];
    f32 minz = (A[2] < B[2]) ? A[2] : B[2];
    f32 maxx = (A[0] > B[0]) ? A[0] : B[0];
    f32 maxy = (A[1] > B[1]) ? A[1] : B[1];
    f32 maxz = (A[2] > B[2]) ? A[2] : B[2];
    minx = (minx < C[0]) ? minx : C[0];
    miny = (miny < C[1]) ? miny : C[1];
    minz = (minz < C[2]) ? minz : C[2];
    maxx = (maxx > C[0]) ? maxx : C[0];
    maxy = (maxy > C[1]) ? maxy : C[1];
    maxz = (maxz > C[2]) ? maxz : C[2];
    f32 negr = -r;
    if (!(minx < r && miny < r && minz < r)) return 0;
    if (!(maxx >= negr && maxy >= negr && maxz >= negr)) return 0;

    // Triangle normal = u x w, normalised (zero if degenerate).
    f32 nx0 = uy * wz - uz * wy;
    f32 ny0 = uz * wx - ux * wz;
    f32 nz0 = ux * wy - uy * wx;
    f32 nlen2 = nz0 * nz0 + (nx0 * nx0 + ny0 * ny0);
    f32 nx, ny, nz;
    if (nlen2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 inv = (f32)(1.0 / sqrt((f64)nlen2));  // original: frsqrte with two Newton steps
        nx = nx0 * inv;
        ny = ny0 * inv;
        nz = nz0 * inv;
    }
    *(f32*)(normal + 0x0) = nx;
    *(f32*)(normal + 0x4) = ny;
    *(f32*)(normal + 0x8) = nz;
    if (nx == 0.0f && ny == 0.0f && nz == 0.0f) return 0;

    // Signed distance of the centre from the triangle plane.
    f32 dist = A[2] * nz + (A[0] * nx + A[1] * ny);
    if (!(dist <= r && dist >= negr)) return 0;

    f32 r2 = r * r;
    f32 dA = A[2] * A[2] + (A[0] * A[0] + A[1] * A[1]);
    f32 dB = B[2] * B[2] + (B[0] * B[0] + B[1] * B[1]);
    f32 dC = C[2] * C[2] + (C[0] * C[0] + C[1] * C[1]);
    if (dA > r2 && dB > r2 && dC > r2) {
        // All three vertices are outside the sphere: check the nearest vertex region, then edges.
        if (dA < dB) {
            if (dC < dA) {
                f32 ca = C[2] * A[2] + (C[0] * A[0] + C[1] * A[1]);
                if (ca > dC) {
                    f32 cb = C[2] * B[2] + (C[0] * B[0] + C[1] * B[1]);
                    if (cb > dC) return 0;
                }
            } else {
                f32 ab = A[2] * B[2] + (A[0] * B[0] + A[1] * B[1]);
                if (ab > dA) {
                    f32 ac = A[2] * C[2] + (A[0] * C[0] + A[1] * C[1]);
                    if (ac > dA) return 0;
                }
            }
        } else {
            if (dC < dB) {
                f32 ca = C[2] * A[2] + (C[0] * A[0] + C[1] * A[1]);
                if (ca > dC) {
                    f32 cb = C[2] * B[2] + (C[0] * B[0] + C[1] * B[1]);
                    if (cb > dC) return 0;
                }
            } else {
                f32 ba = B[2] * A[2] + (B[0] * A[0] + B[1] * A[1]);
                if (ba > dB) {
                    f32 bc = B[2] * C[2] + (B[0] * C[0] + B[1] * C[1]);
                    if (bc > dB) return 0;
                }
            }
        }
        if (EdgeRejects(A, B, C, r2)) return 0;
        if (EdgeRejects(B, C, A, r2)) return 0;
        if (EdgeRejects(C, A, B, r2)) return 0;
    }
    *t = (-dist) / r;
    return 1;
}

// 0x80173438
// Runs the pre/post draw hooks around the draw of every object in list whose pass byte (+0xD)
// equals type, and counts the draws.
void Sg_DrawListPass(u8* list, s32 type, s32 flag, u8* buf) {
    if (gSgDrawListPassEnabled == 0) return;
    if (type == 1) {
        if (flag != 0) {
            *(s32*)(gSgDrawStats + 0x10) += 1;
        } else {
            *(s32*)(gSgDrawStats + 0x20) += 1;
        }
    }
    u8* node = list;
    for (s32 i = 0; i < *(s32*)(list + 0x6C); i++, node += 8) {
        u8* obj = *(u8**)(node + 0x70);
        if (type == *(u8*)(obj + 0xD)) {
            gSgCurrentObject = obj;
            *(s32*)(gSgDrawStats + 0x34) += 1;
            u8* e = lbl_80348F38 + *(u8*)(obj + 0xC) * 4;
            (*(DispatchFn*)(e + 0x48))(*(void**)(obj + 0x8), buf, e);
            gSgCurrentObject = obj;
            Sg_DrawRecordedMesh(*(u8**)(node + 0x74), flag, 1);
            gSgCurrentObject = NULL;
            e = lbl_80348F38 + *(u8*)(obj + 0xC) * 4;
            (*(DispatchFn*)(e + 0x54))(*(void**)(obj + 0x8), buf, e);
        }
    }
}

}  // extern "C"
