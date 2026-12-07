// Small functions in 0x800C09D8 - 0x800C2028 (camera target pointer table, ray/sphere tests,
// frustum visibility flag, zone object list builders).
#include <math.h>
#include "types.h"

extern "C" {

void   operator_delete(void* p);                                      // 0x801D426C

// 0x801BFE38: ray/ray closest-approach style test; r3/r5/r6 are pointers, r4 a float vector,
// r7/r8 receive the two parameters, returns the squared distance in f1.
f32    SegmentSegmentDistSq(u8* a, f32* b, u8* c, u8* d, f32* outT0, f32* outT1);

}

extern "C" {

// 0x800C09D8
// Switches the active entry of a pointer table (index at +0): the old entry's node is parked 100 units
// below its target and flagged, the new entry's node is moved onto its target; stores the new blend value.
void MysticBrewZones_SwitchActive(u8* arg0, s32 arg1, f32 farg0) {
    u8* old = *(u8**)(arg0 + *(s32*)(arg0 + 0x0) * 4 + 0x4);
    if (old != NULL) {
        f32 tx = *(f32*)(old + 0xC8);
        f32 ty = *(f32*)(old + 0xCC);
        f32 tz = *(f32*)(old + 0xD0);
        u8* node = *(u8**)(old + 0x4);
        *(f32*)(node + 0x0) = tx;
        *(f32*)(node + 0x4) = ty - 100.0f;
        *(f32*)(node + 0x8) = tz;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    *(s32*)(arg0 + 0x0) = arg1;
    u8* cur = *(u8**)(arg0 + arg1 * 4 + 0x4);
    if (cur != NULL) {
        u8* node = *(u8**)(cur + 0x4);
        *(f32*)(node + 0x0) = *(f32*)(cur + 0xC8);
        *(f32*)(node + 0x4) = *(f32*)(cur + 0xCC);
        *(f32*)(node + 0x8) = *(f32*)(cur + 0xD0);
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    *(f32*)(arg0 + 0x168) = farg0;
}

// 0x800C0BA4
// Deleting destructor: clears the 9 pairs of words, frees the block if del > 0.
u8* fn_800C0BA4(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(s32*)(arg0 + 0x0) = 0;
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0x10) = 0;
        *(s32*)(arg0 + 0x18) = 0;
        *(s32*)(arg0 + 0x20) = 0;
        *(s32*)(arg0 + 0x28) = 0;
        *(s32*)(arg0 + 0x30) = 0;
        *(s32*)(arg0 + 0x38) = 0;
        *(s32*)(arg0 + 0x40) = 0;
        *(s32*)(arg0 + 0x4) = 0;
        *(s32*)(arg0 + 0xC) = 0;
        *(s32*)(arg0 + 0x14) = 0;
        *(s32*)(arg0 + 0x1C) = 0;
        *(s32*)(arg0 + 0x24) = 0;
        *(s32*)(arg0 + 0x2C) = 0;
        *(s32*)(arg0 + 0x34) = 0;
        *(s32*)(arg0 + 0x3C) = 0;
        *(s32*)(arg0 + 0x44) = 0;
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800C10D0
// Ray/sphere style test between two points: true if the closest-approach squared distance is within
// (farg2 + lerp(farg0, farg1, t))^2. arg2/arg3 are the caller's leftover r5/r6, forwarded to SegmentSegmentDistSq.
s32 fn_800C10D0(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 t1 = 0.0f;
    f32 t0 = 0.0f;
    f32 d[3];
    d[0] = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    d[1] = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    d[2] = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 dist2 = SegmentSegmentDistSq(arg0, d, arg2, arg3, &t1, &t0);
    f32 r = farg2 + ((1.0f - t1) * farg0 + t1 * farg1);
    return dist2 <= r * r;
}

// 0x800C124C
// Ray vs sphere: points arg0/arg1 give the sphere offset, arg2/arg3 the ray direction, radius
// farg0 + farg1. Writes the first hit parameter to *arg4; returns 1 on hit (or already inside), else 0.
s32 fn_800C124C(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32* arg4, f32 farg0, f32 farg1) {
    f32 rad = farg1 + farg0;
    f32 cx = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 cy = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 cz = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 dx = *(f32*)(arg3 + 0x0) - *(f32*)(arg2 + 0x0);
    f32 dy = *(f32*)(arg3 + 0x4) - *(f32*)(arg2 + 0x4);
    f32 dz = *(f32*)(arg3 + 0x8) - *(f32*)(arg2 + 0x8);
    f32 c = (cz * cz + (cx * cx + cy * cy)) - rad * rad;
    if (c < 0.0f) {
        *arg4 = 0.0f;
        return 1;
    }
    f32 a = dz * dz + (dx * dx + dy * dy);
    if (a < 0.0001f) {
        return 0;
    }
    f32 b = dz * cz + (dx * cx + dy * cy);
    if (b >= 0.0f) {
        return 0;
    }
    f32 disc = b * b - a * c;
    if (disc < 0.0f) {
        return 0;
    }
    f32 root = 0.0f;
    if (disc > 0.0f) {
        root = sqrtf(disc);  // original: frsqrte with two Newton steps
    }
    *arg4 = (-b - root) / a;
    return 1;
}

}  // extern "C"
