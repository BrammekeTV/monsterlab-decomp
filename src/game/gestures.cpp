#include <stdint.h>
#include "types.h"
#include "revolution.h"
#include <math.h>
#include <string.h>
#include "engine/math.h"
#include "game/clip_ring.h"
#include "game/part.h"
#include "game/fp_convert.h"
#include "system/sys.h"
#include "engine/rend.h"
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8*    WiiInputHistory_Get(s32 idx);

extern f32  lbl_8060022C;           // 0x8060022C (0.0)

extern f32  lbl_80600224;           // 0x80600224 (-1.0)

u8* AccelerometerMotionRecognizer_Construct(u8* p, s32 a4);                                  // 0x801FA7CC

extern u8 gCyclicRotationRecognizerVtable[];    // 0x80386428 (vtable)

extern u8 gMultidirectionalSpikeRecognizerVtable[];          // 0x80386320 (vtable)

extern f32 lbl_80600280;

extern f32 lbl_80600284;

extern f32 lbl_80600288;

extern f32 lbl_8060028C;

s32   fn_801F8764(u8* list, s32 mode, f32* normal, s32 index, f32* outT, u32* outU, f32* start, f32 f1);  // 0x801F8764

s32   fn_801FA0A8(u8* list, s32 mode, f32* plane, s32 index, f32* outT, f32* start, f32 f1);               // 0x801FA0A8

extern f32 lbl_806001DC;  // 0x806001DC (0.0)

extern f32 lbl_806001D4;  // 0x806001D4 (-1.0)

extern f32 lbl_80600208;  // 0x80600208 (5.0)

extern f32 lbl_80600270;  // 0x80600270 (-1.0)

extern f32 lbl_80600258;  // 0x80600258 (0.0)

extern f32 lbl_8060025C;  // 0x8060025C (1.0)

extern f32 lbl_80600274;  // 0x80600274 (0.1)

extern f32 lbl_805F9880;  // 0x805F9880

extern f32 lbl_805FBA00;  // 0x805FBA00

void   BufferFree(void* p);                                                 // 0x801D4980

void*  MemAllocDefault(u32 size);                                           // 0x801D4650

extern f32 lbl_806001AC;             // 0x806001AC (1.0)

extern f32 lbl_806001C0;             // 0x806001C0 (0.0)

// Result of ThrowRecognizer_FindPeak (peak scan over a ring of floats), 0x1C bytes.
struct RingScan {
    s32 i0;
    f32 f4;
    s32 i8;
    s32 iC;
    f32 f10;
    s32 i14;
    f32 f18;
};

extern f32 lbl_80600130;

extern f32 lbl_80600150;

extern f32 lbl_80600154;

s32 MotionDetector_AverageAccel(u8* arg0, f32* arg1, s8* arg2);                           // 0x801F72F0

f64 fn_8033F1F4(f64 x);                                                   // 0x8033F1F4 (MSL acos)
}

extern u8 gDrumMotionRecognizerVtable[];           // 0x803864E0 (table, stored as an object's first word)

extern f32 lbl_80600290;            // 0x80600290 (float default)

extern "C" {
void    operator_delete(void* p);                               // 0x801D426C

u8*     AccelerometerMotionRecognizer_Delete(u8* p, s32 del);                            // 0x801FA82C (deleting dtor)

extern s32  lbl_803861A8[];         // 0x803861A8 (3 columns x 4 rows of s32/f32 defaults)

extern u8   gThrowRecognizerVtable[];         // 0x803861D8 (vtable)

extern u8 gPlanarTiltDetectorVtable[];           // 0x80386128 (vtable)

u8*    PositionDetector_Construct(u8* p, s32 a);                                 // 0x801B35C8

extern u8   gTiltDetectorVtable[];     // 0x80386190 (vtable)

u8* TiltDetector_Construct(u8* p, s32 a);  // 0x801F70AC

void TiltDetector_SetReferenceVector(u8* p, f32* v);  // 0x801F7240
}

// Sign of an edge (A -> B, both relative to the point) against the plane with normal (nx,ny,nz):
// -1 if A is in front and B behind (or on), 1 for the reverse, else 0.
static s32 PlaneSide(f32 nx, f32 ny, f32 nz, const f32* a, const f32* b) {
    f32 da = (nz * a[2]) + ((nx * a[0]) + (ny * a[1]));
    f32 db = (nz * b[2]) + ((nx * b[0]) + (ny * b[1]));
    if (da > 0.0f && db <= 0.0f) return -1;
    if (da < 0.0f && db >= 0.0f) return 1;
    return 0;
}

extern "C" {
// Reads the five floats of a path point (+0xC.. or the alternate copy at +0x68..).
static void LoadPathPoint(const u8* e, s32 alt, f32* out) {
    const f32* s = (const f32*)(e + (alt != 0 ? 0x68 : 0xC));
    out[0] = s[0];
    out[1] = s[1];
    out[2] = s[2];
    out[3] = s[3];
    out[4] = s[4];
}

// Fetches the track point `idx` (stride 0x84, ring of capacity +0xC starting at +0x10) into v[5]
// (x, y, z, w, extra): fields +0xC..+0x1C normally, +0x68..+0x78 when the mode at +0x98 is set.
static void TrackPoint(u8* q, s32 idx, s32 mode, f32* v, u8** recOut) {
    s32 cap = *(s32*)(q + 0xC);
    u8* rec = *(u8**)(q + 0x4) + (((*(s32*)(q + 0x10) + idx) % cap) * 0x84);
    if (mode == 0) {
        v[0] = *(f32*)(rec + 0xC);
        v[1] = *(f32*)(rec + 0x10);
        v[2] = *(f32*)(rec + 0x14);
        v[3] = *(f32*)(rec + 0x18);
        v[4] = *(f32*)(rec + 0x1C);
    } else {
        v[0] = *(f32*)(rec + 0x68);
        v[1] = *(f32*)(rec + 0x6C);
        v[2] = *(f32*)(rec + 0x70);
        v[3] = *(f32*)(rec + 0x74);
        v[4] = *(f32*)(rec + 0x78);
    }
    if (recOut != NULL) *recOut = rec;
}
}

// Normalize with 1/sqrt (original: frsqrte with two Newton steps); zero stays zero.
static inline void Normalize3(f32* out, const f32* v) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (len2 == 0.0f) {
        out[0] = 0.0f; out[1] = 0.0f; out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = v[0] * inv; out[1] = v[1] * inv; out[2] = v[2] * inv;
    }
}

extern "C" {
// 0x801F6848
// Constructor: runs the base constructor, sets the vtable and builds an orthonormal frame:
// forward (+0xA8..0xB0) = normalized (0,0,1), and +0xB4..0xBC = forward x (+0x90..0x98).
u8* PlanarTiltDetector_Construct(u8* arg0, s32 arg1) {
    TiltDetector_Construct(arg0, arg1);
    *(void**)arg0 = gPlanarTiltDetectorVtable;
    f32 x = 0.0f, y = 0.0f, z = 1.0f;
    f32 len2 = z * z + (x * x + y * y);
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 r = (f32)(1.0 / sqrt((double)len2));
        nx = x * r;
        ny = y * r;
        nz = z * r;
    }
    f32 c = *(f32*)(arg0 + 0x98);
    f32 a = *(f32*)(arg0 + 0x90);
    f32 b = *(f32*)(arg0 + 0x94);
    *(f32*)(arg0 + 0xA8) = nx;
    *(f32*)(arg0 + 0xAC) = ny;
    *(f32*)(arg0 + 0xB0) = nz;
    *(f32*)(arg0 + 0xB8) = nz * a - nx * c;
    *(f32*)(arg0 + 0xB4) = ny * c - nz * b;
    *(f32*)(arg0 + 0xBC) = nx * b - ny * a;
    return arg0;
}

// 0x801F6A10
// Normalises the vector at arg1 and, if it is nearly perpendicular to the axis at +0xA8..+0xB0,
// stores the cross product of the (rotated) axis with it at +0xB4..+0xBC.
void PlanarTiltDetector_SetReferenceVector(u8* arg0, u8* arg1) {
    f32 vx = *(f32*)(arg1 + 0x0);
    f32 vy = *(f32*)(arg1 + 0x4);
    f32 vz = *(f32*)(arg1 + 0x8);
    f32 len2 = (vz * vz) + ((vx * vx) + (vy * vy));
    f32 n[3];
    if (lbl_80600130 == len2) {
        n[0] = lbl_80600130;
        n[1] = lbl_80600130;
        n[2] = lbl_80600130;
    } else {
        f32 r = 1.0f / sqrtf(len2);
        n[0] = vx * r;
        n[1] = vy * r;
        n[2] = vz * r;
    }
    f32 dot = (n[2] * *(f32*)(arg0 + 0xB0)) + ((n[0] * *(f32*)(arg0 + 0xA8)) + (n[1] * *(f32*)(arg0 + 0xAC)));
    if (dot > lbl_80600150 && dot < lbl_80600154) {
        TiltDetector_SetReferenceVector(arg0, n);
        f32 ac = *(f32*)(arg0 + 0xAC);
        f32 a98 = *(f32*)(arg0 + 0x98);
        f32 a90 = *(f32*)(arg0 + 0x90);
        f32 b0 = *(f32*)(arg0 + 0xB0);
        f32 a94 = *(f32*)(arg0 + 0x94);
        f32 a8 = *(f32*)(arg0 + 0xA8);
        *(f32*)(arg0 + 0xB4) = (ac * a98) - (b0 * a94);
        *(f32*)(arg0 + 0xB8) = (b0 * a90) - (a8 * a98);
        *(f32*)(arg0 + 0xBC) = (a8 * a94) - (ac * a90);
    }
}

// 0x801F6CC4
// Sets the +0xA8 basis rows of an object from two direction vectors a and b: when the
// normalized vectors are (nearly) perpendicular (|dot| < 0.0001) it calls TiltDetector_SetReferenceVector with a,
// stores b at +0xA8 and b x (object's +0x90 axis) at +0xB4.
void PlanarTiltDetector_SetBasis(u8* obj, const f32* a, const f32* b) {
    f32 na[3];
    f32 nb[3];
    Normalize3(na, a);
    Normalize3(nb, b);
    f32 d = na[2] * nb[2] + (na[0] * nb[0] + na[1] * nb[1]);
    if (d > -0.0001f && d < 0.0001f) {
        TiltDetector_SetReferenceVector(obj, na);
        f32 ax = *(f32*)(obj + 0x90);
        f32 ay = *(f32*)(obj + 0x94);
        f32 az = *(f32*)(obj + 0x98);
        *(f32*)(obj + 0xA8) = nb[0];
        *(f32*)(obj + 0xAC) = nb[1];
        f32 cy = nb[2] * ax - nb[0] * az;
        f32 cx = nb[1] * az - nb[2] * ay;
        *(f32*)(obj + 0xB0) = nb[2];
        f32 cz = nb[0] * ay - nb[1] * ax;
        *(f32*)(obj + 0xB4) = cx;
        *(f32*)(obj + 0xB8) = cy;
        *(f32*)(obj + 0xBC) = cz;
    }
}

// 0x801F70AC
// Constructor: base init (PositionDetector_Construct), vtable, direction (0,-1,0) normalised at +0x90, zero +0x9C/+0xA0/+0xA4.
u8* TiltDetector_Construct(u8* p, s32 a) {
    PositionDetector_Construct(p, a);
    *(void**)p = (void*)gTiltDetectorVtable;
    f32 x = 0.0f, y = -1.0f, z = 0.0f;
    f32 len2 = y * y + x * x + z * z;
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        nx = x * inv;
        ny = y * inv;
        nz = z * inv;
    }
    *(f32*)(p + 0x90) = nx;
    *(f32*)(p + 0x94) = ny;
    *(f32*)(p + 0x98) = nz;
    *(s32*)(p + 0x9c) = 0;
    *(f32*)(p + 0xa0) = 0.0f;
    *(u8*)(p + 0xa4)  = 0;
    return p;
}

// 0x801F7240
// Normalizes the vector *v and stores it at +0x90 (zero vector stays zero).
void TiltDetector_SetReferenceVector(u8* p, f32* v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 len2 = z * z + (x * x + y * y);
    f32 ox, oy, oz;
    if (len2 == 0.0f) {
        ox = 0.0f;
        oy = 0.0f;
        oz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        ox = x * inv;
        oy = y * inv;
        oz = z * inv;
    }
    *(f32*)(p + 0x90) = ox;
    *(f32*)(p + 0x94) = oy;
    *(f32*)(p + 0x98) = oz;
}

// 0x801F74C8
// Angle between the vector at +0x90 and the one from MotionDetector_AverageAccel, stored as acos(cos) in
// (2/pi)*(pi/2) units at +0xA0 (0 if either vector is degenerate); +0xA4 is 1 when a valid
// vector was found, 0 when MotionDetector_AverageAccel flagged it invalid.
void TiltDetector_Update(u8* arg0) {
    f32 v[3];
    u8 flag = 0;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (MotionDetector_AverageAccel(arg0, v, (s8*)(&flag)) != 0) {
        if (flag != 0) {
            *(u8*)(arg0 + 0xA4) = 0;
            return;
        }
        f32 x = *(f32*)(arg0 + 0x90);
        f32 y = *(f32*)(arg0 + 0x94);
        *(u8*)(arg0 + 0xA4) = 1;
        f32 z = *(f32*)(arg0 + 0x98);
        f32 l1sq = z * z + (x * x + y * y);
        f32 dot = z * v[2] + (x * v[0] + y * v[1]);
        f32 len1 = 0.0f;
        if (!(l1sq <= 0.0f)) {
            // original: frsqrte with two Newton steps, then x * rsqrt(x)
            len1 = l1sq * (1.0f / sqrtf(l1sq));
        }
        f32 l2sq = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 len2 = 0.0f;
        if (!(l2sq <= 0.0f)) {
            len2 = l2sq * (1.0f / sqrtf(l2sq));
        }
        f32 ang = 0.0f;
        f32 prod = len1 * len2;
        if (!(prod <= 0.0f)) {
            f32 c = dot / prod;
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            ang = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0xA0) = 1.5707964f * ang;
    }
}

// 0x801F76D4
// Scans the value array (+0x10) over the index range [start, end] for the best (max) entry,
// counting ties, and writes the summary record into arg1 (range, best, averages).
void ThrowRecognizer_FindPeak(u8* arg0, u8* arg1) {
    s32 start;
    s32 end;
    s32 best;
    s32 cnt;
    s32 i;
    s32 mid;
    u8* arr;

    start = *(s32*)(arg0 + 0x8) - *(s32*)(arg0 + 0xC);
    end = *(s32*)(arg0 + 0x8) + *(s32*)(arg0 + 0x4) - 1;
    arr = *(u8**)(arg0 + 0x10);
    best = start;
    cnt = 0;
    for (i = start; i <= end; i++) {
        f32 vi = *(f32*)(arr + i * 4);
        f32 vb = *(f32*)(arr + best * 4);
        if (vi > vb) {
            best = i;
            cnt = 1;
        } else if (vi == vb) {
            cnt += 1;
        }
    }
    *(s32*)(arg1 + 0x0) = *(s32*)(arg0 + 0xC) + *(s32*)(arg0 + 0x4);
    *(f32*)(arg1 + 0x4) = *(f32*)(arr + best * 4);
    *(s32*)(arg1 + 0x8) = cnt;
    *(s32*)(arg1 + 0xC) = best - start;
    *(f32*)(arg1 + 0x10) = (*(f32*)(arr + best * 4) - *(f32*)(arr + start * 4)) / (f32)(best - start);
    mid = best + cnt;
    *(s32*)(arg1 + 0x14) = end - mid;
    *(f32*)(arg1 + 0x18) = (*(f32*)(arr + end * 4) - *(f32*)(arr + mid * 4)) / (f32)(end - mid);
}

// 0x801F7800
// Constructor: base init, vtable, default floats at +0xAC..+0xC4, zeroes +0xF8..+0x120, and copies the
// 4x3 default table lbl_803861A8 into +0xC8..+0xF4.
u8* ThrowRecognizer_Construct(u8* p, s32 a4) {
    AccelerometerMotionRecognizer_Construct(p, a4);
    *(u8**)p = gThrowRecognizerVtable;
    *(f32*)(p + 0xAC) = 0.5f;
    *(f32*)(p + 0xB0) = 1.0f;
    *(u8*)(p + 0xB4) = 0;
    *(f32*)(p + 0xB8) = 0.2f;
    *(f32*)(p + 0xBC) = 0.4f;
    *(f32*)(p + 0xC0) = 0.25f;
    *(f32*)(p + 0xC4) = 0.05f;
    *(u8*)(p + 0xF8) = 0;
    for (s32 off = 0xFC; off <= 0x120; off += 4) *(s32*)(p + off) = 0;
    s32* t = lbl_803861A8;
    *(s32*)(p + 0xC8) = t[0];
    *(f32*)(p + 0xD4) = *(f32*)&t[3];
    *(s32*)(p + 0xE0) = t[6];
    *(f32*)(p + 0xEC) = *(f32*)&t[9];
    *(s32*)(p + 0xCC) = t[1];
    *(f32*)(p + 0xD8) = *(f32*)&t[4];
    *(s32*)(p + 0xE4) = t[7];
    *(f32*)(p + 0xF0) = *(f32*)&t[10];
    *(s32*)(p + 0xD0) = t[2];
    *(f32*)(p + 0xDC) = *(f32*)&t[5];
    *(s32*)(p + 0xE8) = t[8];
    *(f32*)(p + 0xF4) = *(f32*)&t[11];
    return p;
}

// 0x801F7920
// Releases the two buffers held by the object (at +0x120 and +0x10C), clears the fields
// that describe them, runs AccelerometerMotionRecognizer_Delete on the object and frees it when arg1 > 0.
// Returns arg0.
u8* ThrowRecognizer_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* buf = *(u8**)(arg0 + 0x120);
        if (buf != NULL) {
            BufferFree(buf);
            *(s32*)(arg0 + 0x120) = 0;
        }
        *(s32*)(arg0 + 0x110) = 0;
        *(s32*)(arg0 + 0x114) = 0;
        *(s32*)(arg0 + 0x118) = 0;
        *(s32*)(arg0 + 0x11C) = 0;

        buf = *(u8**)(arg0 + 0x10C);
        if (buf != NULL) {
            BufferFree(buf);
            *(s32*)(arg0 + 0x10C) = 0;
        }
        *(s32*)(arg0 + 0xFC) = 0;
        *(s32*)(arg0 + 0x100) = 0;
        *(s32*)(arg0 + 0x104) = 0;
        *(s32*)(arg0 + 0x108) = 0;

        AccelerometerMotionRecognizer_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801F79E4
// Scans the recorded track (newest to oldest). While recording (+0xF8) it appends height (v[2])
// and v[1] to two sample rings (+0xFC / +0x110) until the height drops below the limit at +0xB0;
// once recording stopped it classifies the peaks into bucket indices and sets +0x90 / +0xA8 from
// their weighted sum. Otherwise it looks for a downward crossing and starts a new recording
// (re-creating the sample rings), pre-filling them from the next 99 points.
void ThrowRecognizer_Recognize(u8* p) {
    u8* q = WiiInputHistory_Get(*(s32*)(p + 0x4));
    for (s32 i = *(s32*)(q + 0x14) - 1; i >= 0; i--) {
        f32 cur[5];
        u8* curRec;
        TrackPoint(q, i, *(s32*)(p + 0x98), cur, &curRec);
        if (*(u8*)(p + 0xF8) != 0) {
            f32 h = cur[2];
            if (h >= *(f32*)(p + 0xB0)) {
                s32 pushed;
                s32 n = *(s32*)(p + 0x100);
                if (n >= *(s32*)(p + 0xFC)) {
                    pushed = 0;
                } else {
                    pushed = 1;
                    *(f32*)(*(u8**)(p + 0x10C) + (*(s32*)(p + 0x104) + n) * 4) = h;
                    *(s32*)(p + 0x100) = *(s32*)(p + 0x100) + 1;
                }
                if (pushed == 0) *(u8*)(p + 0xF8) = 0;
                s32 n2 = *(s32*)(p + 0x11C) + 1;
                s32 cap2 = *(s32*)(p + 0x118);
                *(s32*)(p + 0x11C) = n2;
                if (n2 < cap2) *(f32*)(*(u8**)(p + 0x120) + (cap2 - n2) * 4) = cur[1];
            } else {
                *(u8*)(p + 0xF8) = 0;
            }
            if (*(u8*)(p + 0xF8) != 0) continue;

            RingScan s1, s2;
            ThrowRecognizer_FindPeak(p + 0xFC, (u8*)&s1);
            ThrowRecognizer_FindPeak(p + 0x110, (u8*)&s2);
            s32 bucketF;
            if (s1.f4 >= *(f32*)(p + 0xDC)) bucketF = 3;
            else if (s1.f4 >= *(f32*)(p + 0xD8)) bucketF = 2;
            else if (s1.f4 >= *(f32*)(p + 0xD4)) bucketF = 1;
            else bucketF = 0;
            s32 bucketC;
            if (s1.i8 >= *(s32*)(p + 0xE8)) bucketC = 3;
            else if (s1.i8 >= *(s32*)(p + 0xE4)) bucketC = 2;
            else if (s1.i8 >= *(s32*)(p + 0xE0)) bucketC = 1;
            else bucketC = 0;
            s32 bucketD;
            if (s1.i0 >= *(s32*)(p + 0xD0)) bucketD = 3;
            else if (s1.i0 >= *(s32*)(p + 0xCC)) bucketD = 2;
            else if (s1.i0 >= *(s32*)(p + 0xC8)) bucketD = 1;
            else bucketD = 0;
            f32 negPeak = -s2.f18;
            s32 bucketE;
            if (negPeak >= *(f32*)(p + 0xF4)) bucketE = 3;
            else if (negPeak >= *(f32*)(p + 0xF0)) bucketE = 2;
            else if (negPeak >= *(f32*)(p + 0xEC)) bucketE = 1;
            else bucketE = 0;
            f32 sum = ((f32)bucketF * *(f32*)(p + 0xBC)) + ((f32)bucketC * *(f32*)(p + 0xC0));
            sum = ((f32)bucketD * *(f32*)(p + 0xB8)) + sum;
            sum = ((f32)bucketE * *(f32*)(p + 0xC4)) + sum;
            s32 score = (s32)lrintf(sum);
            if (score != 0) {
                *(u8*)(p + 0x90) = 1;
                *(s32*)(p + 0xA8) = score - 1;
            }
        } else {
            f32 nxt[5];
            TrackPoint(q, i + 1, *(s32*)(p + 0x98), nxt, NULL);
            f32 zero = lbl_806001C0;
            f32 one = lbl_806001AC;
            f32 dn = (zero * nxt[2]) + ((zero * nxt[0]) + (one * nxt[1]));
            f32 dc = (zero * cur[2]) + ((zero * cur[0]) + (one * cur[1]));
            s32 dir;
            if (dn > zero && dc <= zero) dir = -1;
            else if (dn < zero && dc >= zero) dir = 1;
            else dir = 0;
            if (dir != -1) continue;

            f32 prevH = cur[2];
            if (!(prevH >= *(f32*)(p + 0xAC))) continue;
            if (*(u8*)(p + 0xB4) != 0 && !(*(f32*)(curRec + 0x58) < zero)) continue;

            // (Re)create the two sample rings: 200 heights (+0xFC, buffer +0x10C) and 4 values.
            if (*(void**)(p + 0x10C) != NULL) {
                if (*(s32*)(p + 0xFC) + *(s32*)(p + 0x104) != 0x190) {
                    BufferFree(*(void**)(p + 0x10C));
                    *(void**)(p + 0x10C) = NULL;
                    *(s32*)(p + 0xFC) = 0;
                    *(s32*)(p + 0x100) = 0;
                    *(s32*)(p + 0x104) = 0;
                    *(s32*)(p + 0x108) = 0;
                }
            }
            *(s32*)(p + 0xFC) = 0xC8;
            *(s32*)(p + 0x100) = 0;
            *(s32*)(p + 0x104) = 0xC8;
            *(s32*)(p + 0x108) = 0;
            if (*(void**)(p + 0x10C) == NULL) *(void**)(p + 0x10C) = MemAllocDefault(0x640);
            if (*(void**)(p + 0x120) != NULL) {
                if (*(s32*)(p + 0x110) + *(s32*)(p + 0x118) != 8) {
                    BufferFree(*(void**)(p + 0x120));
                    *(void**)(p + 0x120) = NULL;
                    *(s32*)(p + 0x110) = 0;
                    *(s32*)(p + 0x114) = 0;
                    *(s32*)(p + 0x118) = 0;
                    *(s32*)(p + 0x11C) = 0;
                }
            }
            *(s32*)(p + 0x110) = 4;
            *(s32*)(p + 0x114) = 0;
            *(s32*)(p + 0x118) = 4;
            *(s32*)(p + 0x11C) = 0;
            if (*(void**)(p + 0x120) == NULL) *(void**)(p + 0x120) = MemAllocDefault(0x20);

            // Pre-fill from the following points while the height keeps falling.
            for (s32 j = i + 1; j < i + 0x64; j++) {
                f32 pt[5];
                TrackPoint(q, j, *(s32*)(p + 0x98), pt, NULL);
                if (prevH >= pt[2] && pt[2] >= *(f32*)(p + 0xAC)) {
                    s32 n3 = *(s32*)(p + 0x108) + 1;
                    s32 cap3 = *(s32*)(p + 0x104);
                    *(s32*)(p + 0x108) = n3;
                    if (n3 < cap3) *(f32*)(*(u8**)(p + 0x10C) + (cap3 - n3) * 4) = pt[2];
                    s32 n4 = *(s32*)(p + 0x11C) + 1;
                    s32 cap4 = *(s32*)(p + 0x118);
                    *(s32*)(p + 0x11C) = n4;
                    if (n4 < cap4) *(f32*)(*(u8**)(p + 0x120) + (cap4 - n4) * 4) = pt[1];
                    prevH = pt[2];
                } else {
                    *(u8*)(p + 0xF8) = 1;
                    break;
                }
            }
        }
    }
}

// 0x801F8238
// Object init: base init, vtable, tuning floats at +0x3EC.., 26 slot floats cleared at +0x31C and
// set to -1 at +0x384, slot timers at +0x2B4 set to 15.0 and decay floats at +0x1E4 set to 0.2.
void MultidirectionalSpikeRecognizer_Construct(u8* arg0, s32 arg1) {
    AccelerometerMotionRecognizer_Construct(arg0, arg1);
    *(void**)arg0 = gMultidirectionalSpikeRecognizerVtable;
    *(s32*)(arg0 + 0x1E0) = 0;
    *(f32*)(arg0 + 0x3EC) = 0.001f;
    *(f32*)(arg0 + 0x3F0) = -1.0f;
    *(f32*)(arg0 + 0x3F4) = 0.05f;
    *(f32*)(arg0 + 0x3F8) = 0.0f;
    *(f32*)(arg0 + 0x3FC) = 0.0f;
    *(f32*)(arg0 + 0x400) = 0.0f;
    *(f32*)(arg0 + 0x404) = 1.0f;
    *(f32*)(arg0 + 0x408) = 0.0f;
    *(f32*)(arg0 + 0x474) = -1.0f;
    for (s32 i = 0; i < 26; i++) {
        *(f32*)(arg0 + 0x31C + i * 4) = 0.0f;
        *(f32*)(arg0 + 0x384 + i * 4) = -1.0f;
    }
    f32 zx = 0.0f, zy = 0.0f, zz = 0.0f;  // sp20..sp28
    f32 ox = 0.0f, oy = 0.0f, oz = 0.0f;  // sp8..sp10
    s32 allZero = 0;
    if (ox == ox && oy == oy && oz == oz) allZero = 1;
    if (allZero != 0) {
        for (s32 i = 0; i < 26; i++) *(f32*)(arg0 + 0x2B4 + i * 4) = 15.0f;
    } else {
        s32 n = *(s32*)(arg0 + 0x1E0);
        for (s32 i = 0; i < n; i++) {
            u8* e = arg0 + i * 0xC;
            if (zx == *(f32*)(e + 0xA8) && zy == *(f32*)(e + 0xAC) && zz == *(f32*)(e + 0xB0)) {
                *(f32*)(arg0 + 0x2B4 + i * 4) = 15.0f;
            }
        }
    }
    for (s32 i = 0; i < 52; i++) *(f32*)(arg0 + 0x1E4 + i * 4) = 0.2f;
    *(f32*)(arg0 + 0x9C) = 0.0f;
    *(f32*)(arg0 + 0xA0) = -1.0f;
    *(f32*)(arg0 + 0xA4) = 0.0f;
}

// 0x801F8628
// Stores the count at +0x1E0 and fills the unit vectors at +0xA8 (stride 0xC) from n signed-byte
// xyz triples (zero length stays zero).
void MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n) {
    *(s32*)(obj + 0x1E0) = n;
    u8* dst = obj;
    for (s32 i = 0; i < *(s32*)(obj + 0x1E0); i++) {
        Vec3 v = Vec3Normalized(Vec3{ (f32)src[0], (f32)src[1], (f32)src[2] });
        src += 3;
        *(f32*)(dst + 0xA8) = v.x;
        *(f32*)(dst + 0xAC) = v.y;
        *(f32*)(dst + 0xB0) = v.z;
        dst += 0xC;
    }
}

// 0x801F8A00
// Per-frame update of a hit tracker: counts the timers down and sweeps the path segments
// (newest first) against the six planes of the object, recording the best crossing in +0x474.
void MultidirectionalSpikeRecognizer_Recognize(u8* obj, f32 dt) {
    f32 t0 = *(f32*)(obj + 0x3F0);
    if (t0 >= lbl_806001DC) {
        *(f32*)(obj + 0x3F0) = t0 + dt;
    } else {
        *(f32*)(obj + 0x474) = lbl_806001D4;
        for (s32 i = 0; i < *(s32*)(obj + 0x1E0); i++) *(f32*)(obj + 0x40C + i * 4) = lbl_806001D4;
    }
    f32 span = *(f32*)(obj + 0x3F4);
    if (span > lbl_806001DC) {
        f32 left = *(f32*)(obj + 0x3F8) - dt;
        *(f32*)(obj + 0x3F8) = left;
        f32 v = *(f32*)(obj + 0x3FC) * (left / span);
        *(f32*)(obj + 0x400) = v;
        if (v <= lbl_806001DC) *(f32*)(obj + 0x400) = lbl_806001DC;
    } else {
        *(f32*)(obj + 0x400) = lbl_806001DC;
    }
    for (s32 i = 0; i < *(s32*)(obj + 0x1E0); i++) {
        u8* p = obj + i * 4;
        f32 cd = *(f32*)(p + 0x384);
        if (cd > lbl_806001DC) {
            if (cd - dt <= lbl_806001DC) *(f32*)(p + 0x31C) = lbl_806001DC;
        }
        *(f32*)(p + 0x384) = *(f32*)(p + 0x384) - dt;
    }
    u8* path = WiiInputHistory_Get(*(s32*)(obj + 0x4));
    f32 start[3];
    start[0] = *(f32*)(obj + 0x9C) * lbl_806001D4;
    start[1] = *(f32*)(obj + 0xA0) * lbl_806001D4;
    start[2] = *(f32*)(obj + 0xA4) * lbl_806001D4;
    for (s32 seg = *(s32*)(path + 0x14) - 1; seg >= 0; seg--) {
        s32 base = *(s32*)(path + 0x10);
        s32 count = *(s32*)(path + 0xC);
        s32 alt = *(s32*)(obj + 0x98);
        u8* ents = *(u8**)(path + 0x4);
        f32 P1[5], P2[5];
        LoadPathPoint(ents + ((base + seg) % count) * 0x84, alt, P1);
        LoadPathPoint(ents + ((base + seg + 1) % count) * 0x84, alt, P2);
        f32 ox = *(f32*)(obj + 0x9C);
        f32 oy = *(f32*)(obj + 0xA0);
        f32 oz = *(f32*)(obj + 0xA4);
        P1[0] -= ox;
        P1[1] -= oy;
        P1[2] -= oz;
        P2[0] -= ox;
        P2[1] -= oy;
        P2[2] -= oz;
        f32 key = P1[4];
        for (s32 i = 0; i < *(s32*)(obj + 0x1E0); i++) {
            u8* sl = obj + i * 4;
            u8* pl = obj + i * 0xC;
            if (key >= *(f32*)(sl + 0x1E4)) {
                f32 n0 = *(f32*)(pl + 0xA8);
                f32 n1 = *(f32*)(pl + 0xAC);
                f32 n2 = *(f32*)(pl + 0xB0);
                f32 d1 = (n2 * P2[2]) + ((n0 * P2[0]) + (n1 * P2[1]));
                f32 d0 = (n2 * P1[2]) + ((n0 * P1[0]) + (n1 * P1[1]));
                s32 side;
                if (d1 > lbl_806001DC && d0 <= lbl_806001DC) {
                    side = -1;
                } else if (d1 < lbl_806001DC && d0 >= lbl_806001DC) {
                    side = 1;
                } else {
                    side = 0;
                }
                if (side > 0) {
                    f32 hitT = lbl_806001DC;
                    u32 hitU = FloatToU32(*(f32*)(sl + 0x31C));
                    f32 from[3] = { start[0], start[1], start[2] };
                    f32 nrm[3] = { -*(f32*)(pl + 0xA8), -*(f32*)(pl + 0xAC), -*(f32*)(pl + 0xB0) };
                    fn_801F8764(path, *(s32*)(obj + 0x98), nrm, seg + 1, &hitT, &hitU, from, *(f32*)(sl + 0x24C));
                    f32 frac = hitT / *(f32*)(sl + 0x2B4);
                    if (frac > *(f32*)(obj + 0x404) + *(f32*)(obj + 0x400)) {
                        *(f32*)(sl + 0x40C) = hitT;
                        *(f32*)(sl + 0x31C) = (f32)hitU;
                        *(f32*)(sl + 0x384) = lbl_80600208;
                        if (frac > *(f32*)(obj + 0x474)) {
                            f32 cur = *(f32*)(obj + 0x3F0);
                            *(f32*)(obj + 0x474) = frac;
                            if (cur < lbl_806001DC) *(f32*)(obj + 0x3F0) = lbl_806001DC;
                        }
                    }
                }
            }
        }
    }
    *(f32*)(obj + 0x408) = *(f32*)(obj + 0x408) + dt;
    if (*(f32*)(obj + 0x3F0) >= *(f32*)(obj + 0x3EC)) {
        f32 best = *(f32*)(obj + 0x474);
        if (best > lbl_806001DC) {
            *(u8*)(obj + 0x90) = 1;
            *(f32*)(obj + 0x3F8) = *(f32*)(obj + 0x3F4);
            *(f32*)(obj + 0x3FC) = best - *(f32*)(obj + 0x404);
            *(f32*)(obj + 0x408) = lbl_806001DC;
        }
        *(f32*)(obj + 0x3F0) = lbl_806001D4;
    }
}

// Direction/slot picker on a table of candidate vectors (count +0x1E0, vectors at +0xA8 with 0xC
// stride, scores at +0x40C). Writes to out the vector with the highest score that is above -1 and
// below a limit. depth 0: the limit is 1e10 (no restriction). depth > 0: the limit is the score of
// the vector the previous depth-1 call returned (falling back to the depth 0 result when that was
// the zero vector, -1 if it is not in the table). The zero-vector normalisations the original
// computes from constant zeros are folded to 0.
// 0x801F916C
void MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* obj, s32 depth) {
    f32 limit;
    if (depth == 0) {
        limit = 1e10f;
    } else {
        f32 v[3];
        MultidirectionalSpikeRecognizer_PickDirection(v, obj, depth - 1);
        f32 w[3];
        w[0] = v[0];
        w[1] = v[1];
        w[2] = v[2];
        if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
            MultidirectionalSpikeRecognizer_PickDirection(w, obj, 0);
        }
        limit = -1.0f;
        s32 n = *(s32*)(obj + 0x1E0);
        for (s32 i = 0; i < n; i++) {
            u8* e = obj + 0xA8 + i * 0xC;
            if (w[0] == *(f32*)(e + 0x0) && w[1] == *(f32*)(e + 0x4) && w[2] == *(f32*)(e + 0x8)) {
                limit = *(f32*)(obj + 0x40C + i * 4);
                break;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    f32 best = -1.0f;
    for (s32 i = 0; i < *(s32*)(obj + 0x1E0); i++) {
        f32 d = *(f32*)(obj + 0x40C + i * 4);
        if (!(d >= limit) && !(d <= best)) {
            u8* e = obj + 0xA8 + i * 0xC;
            best = d;
            out[0] = *(f32*)(e + 0x0);
            out[1] = *(f32*)(e + 0x4);
            out[2] = *(f32*)(e + 0x8);
        }
    }
}

// 0x801F95F0
// Walks the recorded path points (newest first) and checks whether the segment to the next point
// crosses the three axis planes around the position at +0x9C; on a crossing the progress at +0xAC is
// clamped to >= 0. When progress reaches the limit at +0xA8 the done flag (+0x90) is set.
// Recogniser update, vtable slot 0x10: called by MotionRecognizer_Update with (this, f1 = dt); the asm reads no r4.
void SpikeRecognizer_Recognize(u8* p, f32 dt) {
    f32 prog = *(f32*)(p + 0xAC);
    if (prog >= lbl_8060022C) *(f32*)(p + 0xAC) = prog + dt;

    u8* path = WiiInputHistory_Get(*(s32*)(p + 0x4));
    s32 i = *(s32*)(path + 0x14) - 1;
    for (; i >= 0; i--) {
        s32 head = *(s32*)(path + 0x10);
        s32 cnt = *(s32*)(path + 0xC);
        s32 alt = *(s32*)(p + 0x98);
        u8* base = *(u8**)(path + 0x4);
        f32 a[3], b[3], limit;
        u8* e = base + ((head + i) % cnt) * 0x84;
        if (alt == 0) {
            b[0] = *(f32*)(e + 0xC);  b[1] = *(f32*)(e + 0x10); b[2] = *(f32*)(e + 0x14);
            limit = *(f32*)(e + 0x1C);
        } else {
            b[0] = *(f32*)(e + 0x68); b[1] = *(f32*)(e + 0x6C); b[2] = *(f32*)(e + 0x70);
            limit = *(f32*)(e + 0x78);
        }
        e = base + ((head + i + 1) % cnt) * 0x84;
        if (alt == 0) {
            a[0] = *(f32*)(e + 0xC);  a[1] = *(f32*)(e + 0x10); a[2] = *(f32*)(e + 0x14);
        } else {
            a[0] = *(f32*)(e + 0x68); a[1] = *(f32*)(e + 0x6C); a[2] = *(f32*)(e + 0x70);
        }
        f32 px = *(f32*)(p + 0x9C), py = *(f32*)(p + 0xA0), pz = *(f32*)(p + 0xA4);
        b[0] -= px; b[1] -= py; b[2] -= pz;
        a[0] -= px; a[1] -= py; a[2] -= pz;
        if (limit >= *(f32*)(p + 0xB0)) {
            if (PlaneSide(0.0f, -1.0f, 0.0f, a, b) == 0 &&
                PlaneSide(1.0f, 0.0f, 0.0f, a, b) == 0 &&
                PlaneSide(0.0f, 0.0f, -1.0f, a, b) == 0) {
                continue;
            }
            if (*(f32*)(p + 0xAC) < lbl_8060022C) *(f32*)(p + 0xAC) = lbl_8060022C;
            break;
        }
    }
    if (*(f32*)(p + 0xAC) >= *(f32*)(p + 0xA8)) {
        *(u8*)(p + 0x90) = 1;
        *(f32*)(p + 0xAC) = lbl_80600224;
    }
}

// 0x801F9D3C
// Init: runs AccelerometerMotionRecognizer_Construct, sets the vtable and some scalars, then builds an orthonormal basis
// around the +Z axis stored at +0xA8 (forward at +0xA8, right/up vectors at +0xB4 and +0xC0).
u8* CyclicRotationRecognizer_Construct(u8* p, s32 a4) {
    AccelerometerMotionRecognizer_Construct(p, a4);
    *(void**)p = gCyclicRotationRecognizerVtable;
    *(s32*)(p + 0xCC) = 0;
    *(s32*)(p + 0xD4) = -1;
    *(f32*)(p + 0xE8) = 0.0f;
    *(s32*)(p + 0xEC) = 0;
    *(s32*)(p + 0xF0) = 3;
    *(s32*)(p + 0xF4) = 0;
    *(f32*)(p + 0xF8) = 1.0f;
    *(f32*)(p + 0xFC) = 0.0f;
    Vec3 axis = Vec3Normalized(Vec3{ 0.0f, 0.0f, 1.0f });
    *(f32*)(p + 0xA8) = axis.x;
    *(f32*)(p + 0xAC) = axis.y;
    *(f32*)(p + 0xB0) = axis.z;
    if (axis.x == 0.0f && axis.y == 0.0f && axis.z == 1.0f) {
        *(f32*)(p + 0xB4) = 0.0f;
        *(f32*)(p + 0xB8) = 1.0f;
        *(f32*)(p + 0xBC) = 0.0f;
        *(f32*)(p + 0xC0) = -1.0f;
        *(f32*)(p + 0xC4) = 0.0f;
        *(f32*)(p + 0xC8) = 0.0f;
    } else {
        // Project (1,1,1) off the axis, normalise, then cross with the axis.
        f32 s = 1.0f * axis.x + 1.0f * axis.y + 1.0f * axis.z;
        Vec3 v = Vec3Normalized(Vec3{ 1.0f - axis.x * s, 1.0f - axis.y * s, 1.0f - axis.z * s });
        *(f32*)(p + 0xB4) = v.x;
        *(f32*)(p + 0xB8) = v.y;
        *(f32*)(p + 0xBC) = v.z;
        *(f32*)(p + 0xC0) = axis.y * v.z - axis.z * v.y;
        *(f32*)(p + 0xC4) = axis.z * v.x - axis.x * v.z;
        *(f32*)(p + 0xC8) = axis.x * v.y - axis.y * v.x;
    }
    *(f32*)(p + 0xD8) = 0.0f;
    *(f32*)(p + 0xDC) = 0.0f;
    *(f32*)(p + 0xE0) = 0.0f;
    *(f32*)(p + 0xE4) = 0.0f;
    return p;
}

// 0x801FA304
// Per-frame update of the four-direction hit detector: advances the timers (+0xD8..+0xE4, +0xFC),
// sweeps the path segments against the four planes (+0xB4, negated copies) and records which
// direction was crossed last (+0xD4), its repeat count (+0xF4) and the result (+0xCC).
void CyclicRotationRecognizer_Recognize(u8* obj, f32 dt) {
    f32 planes[12];
    for (s32 i = 0; i < 6; i++) planes[i] = *(f32*)(obj + 0xB4 + i * 4);
    for (s32 i = 0; i < 6; i++) planes[6 + i] = -*(f32*)(obj + 0xB4 + i * 4);
    f32 age = *(f32*)(obj + 0xFC) + dt;
    *(f32*)(obj + 0xD8) = *(f32*)(obj + 0xD8) + dt;
    *(f32*)(obj + 0xDC) = *(f32*)(obj + 0xDC) + dt;
    *(f32*)(obj + 0xE0) = *(f32*)(obj + 0xE0) + dt;
    *(f32*)(obj + 0xE4) = *(f32*)(obj + 0xE4) + dt;
    *(f32*)(obj + 0xFC) = age;
    if (age > *(f32*)(obj + 0xF8) && *(s32*)(obj + 0xCC) != 0) *(s32*)(obj + 0xCC) = 0;
    lbl_805FBA00 = lbl_805FBA00 + dt;
    u8* path = WiiInputHistory_Get(*(s32*)(obj + 0x4));
    f32 start[3];
    start[0] = *(f32*)(obj + 0x9C) * lbl_80600270;
    start[1] = *(f32*)(obj + 0xA0) * lbl_80600270;
    start[2] = *(f32*)(obj + 0xA4) * lbl_80600270;
    for (s32 seg = *(s32*)(path + 0x14) - 1; seg >= 0; seg--) {
        s32 base = *(s32*)(path + 0x10);
        s32 count = *(s32*)(path + 0xC);
        s32 alt = *(s32*)(obj + 0x98);
        u8* ents = *(u8**)(path + 0x4);
        f32 P1[5], P2[5];
        LoadPathPoint(ents + ((base + seg) % count) * 0x84, alt, P1);
        LoadPathPoint(ents + ((base + seg + 1) % count) * 0x84, alt, P2);
        f32 ox = *(f32*)(obj + 0x9C);
        f32 oy = *(f32*)(obj + 0xA0);
        f32 oz = *(f32*)(obj + 0xA4);
        P1[0] -= ox;
        P1[1] -= oy;
        P1[2] -= oz;
        P2[0] -= ox;
        P2[1] -= oy;
        P2[2] -= oz;
        for (s32 i = 0; i < 4; i++) {
            if (lbl_80600258 == *(f32*)(obj + 0xD8 + i * 4)) continue;
            f32* pl = &planes[i * 3];
            f32 n0 = pl[0];
            f32 n1 = pl[1];
            f32 n2 = pl[2];
            f32 d1 = (n2 * P2[2]) + ((n0 * P2[0]) + (n1 * P2[1]));
            f32 d0 = (n2 * P1[2]) + ((n0 * P1[0]) + (n1 * P1[1]));
            s32 side;
            if (d1 > lbl_80600258 && d0 <= lbl_80600258) {
                side = -1;
            } else if (d1 < lbl_80600258 && d0 >= lbl_80600258) {
                side = 1;
            } else {
                side = 0;
            }
            if (side > 0) {
                f32 hitT = lbl_80600258;
                f32 from[3] = { start[0], start[1], start[2] };
                lbl_805FBA00 = lbl_80600258;
                fn_801FA0A8(path, *(s32*)(obj + 0x98), pl, seg + 1, &hitT, from, lbl_80600274);
                if (hitT > lbl_805F9880) {
                    s32 count2 = *(s32*)(obj + 0xF4) + 1;
                    s32 last = *(s32*)(obj + 0xD4);
                    *(f32*)(obj + 0xD0) = lbl_8060025C / *(f32*)(obj + 0xD8 + i * 4);
                    *(f32*)(obj + 0xFC) = lbl_80600258;
                    *(s32*)(obj + 0xF4) = count2;
                    s32 dir;
                    if (last == ((i + 3) & 3)) {
                        dir = 1;
                    } else {
                        dir = 0;
                        if (last == ((i + 1) & 3)) dir = 2;
                    }
                    if (*(s32*)(obj + 0xEC) != dir) *(s32*)(obj + 0xF4) = 0;
                    *(s32*)(obj + 0xEC) = dir;
                    if (*(s32*)(obj + 0xF4) >= *(s32*)(obj + 0xF0)) *(s32*)(obj + 0xCC) = dir;
                    *(f32*)(obj + 0xD8 + i * 4) = lbl_80600258;
                    *(s32*)(obj + 0xD4) = i;
                }
            }
        }
    }
    if (*(s32*)(obj + 0xCC) == 0) *(f32*)(obj + 0xD0) = lbl_80600258;
}

// 0x801FA920
void DirectionalMotionRecognizer_Recognize(u8* arg0) {
    u8* list = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
    s32 idx = *(s32*)(list + 0x14) - 1;
    f32 thr = lbl_80600280;
    f32 zero = lbl_8060028C;

    for (; idx >= 0; idx--) {
        u8* e;
        f32 px, py, pz;
        s32 c;

        e = *(u8**)(list + 0x4) + (((*(s32*)(list + 0x10) + idx) % *(s32*)(list + 0xC)) * 0x84);
        if (*(s32*)(arg0 + 0x98) == 0) {
            px = *(f32*)(e + 0xC);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6C);
            pz = *(f32*)(e + 0x70);
        }
        c = *(s32*)(arg0 + 0xA8);
        if (c != 0) {
            if (px > thr || py > thr || pz > thr) {
                *(s32*)(arg0 + 0xA8) = 0x3C;
            } else {
                *(s32*)(arg0 + 0xA8) = c - 1;
            }
        } else if ((f32)fabs(px) > thr) {
            *(s32*)(arg0 + 0xA8) = 0x3C;
            *(f32*)(arg0 + 0xAC) = (px > zero) ? lbl_80600284 : lbl_80600288;
            *(f32*)(arg0 + 0xB0) = zero;
            *(u8*)(arg0 + 0x90) = 1;
        } else if ((f32)fabs(py) > thr) {
            *(s32*)(arg0 + 0xA8) = 0x3C;
            *(f32*)(arg0 + 0xAC) = zero;
            *(f32*)(arg0 + 0xB0) = (py > zero) ? lbl_80600284 : lbl_80600288;
            *(u8*)(arg0 + 0x90) = 1;
        }
    }
}

// 0x801FAAE0
// Constructor: runs the base constructor AccelerometerMotionRecognizer_Construct on arg0, then sets the vtable-like
// table pointer at +0x0 and two float fields (+0xAC, +0xB4) to lbl_80600290 and two int
// fields (+0xB0, +0xB8) to 40. Clears +0xA8.
void DrumMotionRecognizer_Construct(u8* arg0, s32 arg1) {
    AccelerometerMotionRecognizer_Construct(arg0, arg1);
    *(s32*)(arg0 + 0xA8) = 0;
    *(void**)(arg0 + 0x0) = (void*)gDrumMotionRecognizerVtable;
    *(f32*)(arg0 + 0xAC) = lbl_80600290;
    *(s32*)(arg0 + 0xB0) = 0x28;
    *(f32*)(arg0 + 0xB4) = lbl_80600290;
    *(s32*)(arg0 + 0xB8) = 0x28;
}

// 0x801FAB3C
// Deleting destructor: base cleanup AccelerometerMotionRecognizer_Delete with del 0, then operator_delete when arg1 > 0.
// Returns arg0.
u8* DrumMotionRecognizer_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        AccelerometerMotionRecognizer_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801FAB94
// Camera-path state machine: walks the path points from the last down to 0 and runs a 3-state
// machine at +0xA8 (0 = wait for the point's Y to exceed +0xAC, 1 = hold while it stays above
// +0xAC counting at +0xBC, 2 = cool down until Y drops below +0xB4). Sets the byte at +0x90 when
// state 2 ends because Y dropped below +0xB4.
void DrumMotionRecognizer_Recognize(u8* arg0) {
    u8* T = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
    *(u8*)(arg0 + 0x90) = 0;
    for (s32 i = *(s32*)(T + 0x14) - 1; i >= 0; i--) {
        s32 state = *(s32*)(arg0 + 0xA8);
        if (state == 0) {
            u8* t = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
            u8* e = *(u8**)(t + 0x4) + ((*(s32*)(t + 0x10) + i) % *(s32*)(t + 0xC)) * 0x84;
            f32 y = (*(s32*)(arg0 + 0x98) == 0) ? *(f32*)(e + 0x10) : *(f32*)(e + 0x6C);
            if (y > *(f32*)(arg0 + 0xAC)) {
                *(s32*)(arg0 + 0xA8) = 1;
                *(s32*)(arg0 + 0xBC) = 0;
            }
        } else if (state == 1) {
            u8* t = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
            u8* e = *(u8**)(t + 0x4) + ((*(s32*)(t + 0x10) + i) % *(s32*)(t + 0xC)) * 0x84;
            f32 y = (*(s32*)(arg0 + 0x98) == 0) ? *(f32*)(e + 0x10) : *(f32*)(e + 0x6C);
            if (y < *(f32*)(arg0 + 0xAC)) {
                if (*(s32*)(arg0 + 0xBC) > *(s32*)(arg0 + 0xB0)) {
                    *(s32*)(arg0 + 0xA8) = 2;
                    *(s32*)(arg0 + 0xBC) = 0;
                } else {
                    *(s32*)(arg0 + 0xA8) = 0;
                }
            } else {
                *(s32*)(arg0 + 0xBC) = *(s32*)(arg0 + 0xBC) + 1;
            }
        } else if (state == 2) {
            u8* t = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
            u8* e = *(u8**)(t + 0x4) + ((*(s32*)(t + 0x10) + i) % *(s32*)(t + 0xC)) * 0x84;
            f32 y = (*(s32*)(arg0 + 0x98) == 0) ? *(f32*)(e + 0x10) : *(f32*)(e + 0x6C);
            u8 flag;
            if (y < *(f32*)(arg0 + 0xB4)) {
                *(s32*)(arg0 + 0xA8) = 0;
                flag = 1;
                *(s32*)(arg0 + 0xBC) = 0;
            } else {
                s32 n = *(s32*)(arg0 + 0xBC) + 1;
                *(s32*)(arg0 + 0xBC) = n;
                if (n > *(s32*)(arg0 + 0xB8)) {
                    *(s32*)(arg0 + 0xA8) = 0;
                    *(s32*)(arg0 + 0xBC) = 0;
                }
                flag = 0;
            }
            *(u8*)(arg0 + 0x90) = flag;
        }
    }
}
}

extern "C" {
f32  fn_8033F1FC(f32 y, f32 x);

extern f32 lbl_80600158;

extern f32 lbl_8060015C;

extern f32 lbl_80600160;
}

extern "C" {
// 0x801F6EC4
// Projects the axis at +0xA8..+0xB0 onto the surface normal from MotionDetector_AverageAccel and, when it is
// not too steep, stores the resulting angle at +0xA0 (flag at +0xA4).
void PlanarTiltDetector_Update(u8* arg0) {
    f32 v[3];
    u8 flag = 0;
    v[0] = lbl_80600130;
    v[1] = lbl_80600130;
    v[2] = lbl_80600130;
    if (MotionDetector_AverageAccel(arg0, v, (s8*)&flag) != 0) {
        if (flag != 0) {
            *(u8*)(arg0 + 0xA4) = 0;
            return;
        }
        f32 a8 = *(f32*)(arg0 + 0xA8);
        f32 ac = *(f32*)(arg0 + 0xAC);
        f32 b0 = *(f32*)(arg0 + 0xB0);
        f32 d = (b0 * v[2]) + ((a8 * v[0]) + (ac * v[1]));
        if (d > lbl_80600158) {
            *(u8*)(arg0 + 0xA4) = 0;
            return;
        }
        f32 w0 = v[0] - (a8 * d);
        f32 w1 = v[1] - (ac * d);
        f32 w2 = v[2] - (b0 * d);
        f32 l2 = (w2 * w2) + ((w0 * w0) + (w1 * w1));
        if (lbl_80600130 == l2) {
            v[0] = lbl_80600130;
            v[1] = lbl_80600130;
            v[2] = lbl_80600130;
        } else {
            f32 r = 1.0f / sqrtf(l2);
            v[0] = w0 * r;
            v[1] = w1 * r;
            v[2] = w2 * r;
        }
        *(u8*)(arg0 + 0xA4) = 1;
        f32 y = (v[2] * *(f32*)(arg0 + 0xBC)) + ((v[0] * *(f32*)(arg0 + 0xB4)) + (v[1] * *(f32*)(arg0 + 0xB8)));
        f32 x = (v[2] * *(f32*)(arg0 + 0x98)) + ((v[0] * *(f32*)(arg0 + 0x90)) + (v[1] * *(f32*)(arg0 + 0x94)));
        f32 ang = fn_8033F1FC(y, x);
        *(f32*)(arg0 + 0xA0) = lbl_80600160 * (lbl_8060015C * ang);
    }
}
}

extern "C" {
extern f32 lbl_80600188;

extern f32 lbl_8060018C;
}

extern "C" {
// 0x801F72F0
// Walks the segment list of the object at +0x4 (count at +0x14), sums the offsets of entries
// (ring buffer starting at +0x10) into arg1, averages them, and flags arg2 when the sum or any
// entry's weight exceeds 0.5. Returns 1 when there are segments.
s32 MotionDetector_AverageAccel(u8* arg0, f32* arg1, s8* arg2) {
    u8* obj = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
    *arg2 = 0;
    s32 cnt = *(s32*)(obj + 0x14);
    if (cnt <= 0) {
        return 0;
    }
    for (s32 k = cnt - 1; k >= 0; k--) {
        u8* base = *(u8**)(obj + 0x4);
        s32 idx = (*(s32*)(obj + 0x10) + k) % *(s32*)(obj + 0xC);
        u8* e = base + idx * 0x84;
        f32 ax;
        f32 ay;
        f32 az;
        f32 wt;
        if (*(s32*)(arg0 + 0x9C) == 0) {
            ax = *(f32*)(e + 0xC);
            ay = *(f32*)(e + 0x10);
            az = *(f32*)(e + 0x14);
            wt = *(f32*)(e + 0x1C);
        } else {
            ax = *(f32*)(e + 0x68);
            ay = *(f32*)(e + 0x6C);
            az = *(f32*)(e + 0x70);
            wt = *(f32*)(e + 0x78);
        }
        if (wt > lbl_80600188) {
            *arg2 = 1;
        }
        arg1[0] = arg1[0] + ax;
        arg1[1] = arg1[1] + ay;
        arg1[2] = arg1[2] + az;
    }
    f32 fc = (f32)cnt;
    arg1[0] = arg1[0] / fc;
    arg1[1] = arg1[1] / fc;
    arg1[2] = arg1[2] / fc;
    f32 l2 = (arg1[0] * arg1[0]) + ((arg1[1] * arg1[1]) + (arg1[2] * arg1[2]));
    if (l2 > lbl_8060018C) {
        *arg2 = 1;
    }
    return 1;
}

// 0x801F8764
// Walks the hit-plane ring buffer (count +0xC, head +0x10, 0x84-byte entries at +4, ids at +8) from
// index while the entry position (plus start) stays on the near side of the plane, then keeps
// walking while it is past threshold f1, summing |distance| into *outT. Returns the number of
// entries stepped, or -1 if none was found or the entry id equals *outU (otherwise stored there).
s32 fn_801F8764(u8* list, s32 mode, f32* normal, s32 index, f32* outT, u32* outU, f32* start, f32 f1) {
    f32 px, py, pz;
    s32 n;
    *outT = lbl_806001DC;
    n = *(s32*)(list + 0xc);
    while (index < n) {
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % n) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        if (normal[2] * pz + (normal[0] * px + normal[1] * py) > f1) break;
        index++;
    }
    n = *(s32*)(list + 0xc);
    if (index == n) return -1;
    u32 id = ((u32*)*(u8**)(list + 0x8))[(*(s32*)(list + 0x10) + index) % n];
    if (*outU == id) return -1;
    *outU = id;
    s32 first = index;
    while (index < *(s32*)(list + 0xc)) {
        s32 cnt = *(s32*)(list + 0xc);
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % cnt) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        f32 d = normal[2] * pz + (normal[0] * px + normal[1] * py);
        if (d < f1) break;
        index++;
        *outT += fabsf(d);
    }
    n = *(s32*)(list + 0xc);
    if (index >= n) index = n - 1;
    return index - first;
}

// 0x801FA0A8
// Same ring-buffer walk as fn_801F8764 but on |distance| to the plane and without the id check:
// skips entries closer than f1, then counts entries at least f1 away (summing |distance| into
// *outT). Returns that count, or -1 if the whole ring was skipped.
s32 fn_801FA0A8(u8* list, s32 mode, f32* plane, s32 index, f32* outT, f32* start, f32 f1) {
    f32 px, py, pz;
    s32 n;
    *outT = lbl_80600258;
    n = *(s32*)(list + 0xc);
    while (index < n) {
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % n) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        if (fabsf(plane[2] * pz + (plane[0] * px + plane[1] * py)) > f1) break;
        index++;
    }
    if (index == *(s32*)(list + 0xc)) return -1;
    s32 first = index;
    while (index < *(s32*)(list + 0xc)) {
        s32 cnt = *(s32*)(list + 0xc);
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % cnt) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        f32 d = plane[2] * pz + (plane[0] * px + plane[1] * py);
        if (fabsf(d) < f1) break;
        index++;
        *outT += fabsf(d);
    }
    return index - first;
}
}
