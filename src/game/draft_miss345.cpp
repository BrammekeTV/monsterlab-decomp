// Zone slot loading/copying (0x80135854/0x80135BC0), draw-list sort, 3x4 matrix rotations and
// the line-strip vertex builder dispatch (0x8014DB90).
#include "types.h"
#include <string.h>

extern "C" {

f32   cosf(f32 x);
f32   sinf(f32 x);

void  fn_8014B428(u8* dst, u8* src, s32 n);                                                 // 0x8014B428
void  fn_8014C8F0(u8* dst, u8* src);                                                        // 0x8014C8F0
void  fn_8014D190(u8* dst, u8* src);                                                        // 0x8014D190
void  fn_8014D834(u8* dst, u8* src);                                                        // 0x8014D834
void  fn_8014E3EC(s32 n);                                                                   // 0x8014E3EC
void   fn_80151644(s32 a, s32 b, u8* quad);                                                  // 0x80151644

extern s32 sRendDLCapacity;              // 0x805FB4C4 (temp buffer offset of the free area)
extern s32 sRendDLBytesLeft;              // 0x805FB4CC (temp buffer bytes left)
extern u8* sRendDLCursor;              // 0x805FB4D0 (temp buffer base)

}

// Draw-list ordering: entries whose owner flags (+0x20 of the object at +4) have 0x80000 or
// 0x04000000 set sort last; otherwise ascending by the float at +0x14.
static s32 DrawLess(u8* a, u8* b) {
    u32 fa = *(u32*)(*(u8**)(a + 0x4) + 0x20);
    if ((fa & 0x80000) || (fa & 0x04000000)) {
        return 0;
    }
    u32 fb = *(u32*)(*(u8**)(b + 0x4) + 0x20);
    if ((fb & 0x80000) || (fb & 0x04000000)) {
        return 1;
    }
    return *(f32*)(a + 0x14) < *(f32*)(b + 0x14);
}

extern "C" {

// 0x8012D468
// Sorts n draw-list entry pointers with DrawLess: median-of-three quicksort with an explicit
// stack down to partitions of <= 4, then a minimum swap and insertion sort to finish.
void DrawList_Sort(u8** arr, u32 n) {
    if (n > 4) {
        u8** stk[8][2] = {};   // [i][0] = hi, [i][1] = lo; entry 0 is the terminator
        s32 sp = 1;
        u8** lo = arr;
        u8** hi = arr + n - 1;
        while (sp > 0) {
            u8** mid = lo + (s32)(hi - lo) / 2;
            u8* p = *mid;
            if (DrawLess(p, *lo)) {
                *mid = *lo;
                *lo = p;
            }
            p = *hi;
            if (DrawLess(p, *mid)) {
                u8* t = *mid;
                *mid = p;
                *hi = t;
                p = *mid;
                if (DrawLess(p, *lo)) {
                    *mid = *lo;
                    *lo = p;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            u8** piv = mid;
            for (;;) {
                u8* vi;
                for (;;) {
                    vi = *i;
                    if (!DrawLess(vi, *piv)) break;
                    i++;
                }
                u8* pv = *piv;
                while (DrawLess(pv, *j)) {
                    j--;
                }
                if (i < j) {
                    *i = *j;
                    *j = vi;
                    if (piv == i) {
                        piv = j;
                    } else if (piv == j) {
                        piv = i;
                    }
                    i++;
                    j--;
                    if (i <= j) continue;
                } else if (i == j) {
                    i++;
                    j--;
                }
                break;
            }
            s32 leftN = (s32)(j - lo);
            s32 rightN = (s32)(hi - i);
            if (leftN <= 4) {
                if (rightN <= 4) {
                    sp--;
                    lo = stk[sp][1];
                    hi = stk[sp][0];
                } else {
                    lo = i;
                }
            } else if (rightN <= 4) {
                hi = j;
            } else if (leftN > rightN) {
                stk[sp][1] = lo;
                stk[sp][0] = j;
                sp++;
                lo = i;
            } else {
                stk[sp][1] = i;
                stk[sp][0] = hi;
                sp++;
                hi = j;
            }
        }
    }
    u8** end = arr + n - 1;
    u8** limit = arr + 4;
    if (limit > end) limit = end;
    u8** minp = arr;
    for (u8** q = arr + 1; q <= limit; q++) {
        if (DrawLess(*q, *minp)) minp = q;
    }
    if (minp != arr) {
        u8* t = *minp;
        *minp = *arr;
        *arr = t;
    }
    for (u8** q = arr + 1; q <= end; q++) {
        u8* v = *q;
        u8** k = q - 1;
        while (DrawLess(v, *k)) {
            k--;
        }
        u8** ins = k + 1;
        if (ins != q) {
            u8** dst = q;
            for (u8** s = q - 1; s >= ins; s--) {
                *dst = *s;
                dst = s;
            }
            *dst = v;
        }
    }
}

// 0x80144F8C
// Rotates the matrix rows' column pairs (1,2) of a 3x4 matrix by angle*(pi/2) (rotation about X).
void Mtx43RotateX(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m4 = *(f32*)(m + 0x4), m10 = *(f32*)(m + 0x10), m1c = *(f32*)(m + 0x1C);
    f32 m8 = *(f32*)(m + 0x8), m14 = *(f32*)(m + 0x14), m20 = *(f32*)(m + 0x20);
    f32 m28 = *(f32*)(m + 0x28), m2c = *(f32*)(m + 0x2C);
    *(f32*)(m + 0x4)  = c * m4 - s * m8;
    *(f32*)(m + 0x10) = c * m10 - s * m14;
    *(f32*)(m + 0x1C) = c * m1c - s * m20;
    *(f32*)(m + 0x28) = c * m28 - s * m2c;
    *(f32*)(m + 0x8)  = s * m4 + c * m8;
    *(f32*)(m + 0x14) = s * m10 + c * m14;
    *(f32*)(m + 0x20) = s * m1c + c * m20;
    *(f32*)(m + 0x2C) = s * m28 + c * m2c;
}

// 0x80145094
// Rotates a 3x4 matrix by angle*(pi/2) about Y (mixes columns 0 and 2 of rows 0..2 / column 3).
void Mtx43RotateY(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m8 = *(f32*)(m + 0x8), m0 = *(f32*)(m + 0x0), mc = *(f32*)(m + 0xC);
    f32 ns = -s;
    f32 m14 = *(f32*)(m + 0x14), m20 = *(f32*)(m + 0x20), m18 = *(f32*)(m + 0x18);
    f32 m24 = *(f32*)(m + 0x24), m2c = *(f32*)(m + 0x2C);
    *(f32*)(m + 0xC)  = c * mc + s * m14;
    *(f32*)(m + 0x0)  = c * m0 + s * m8;
    *(f32*)(m + 0x8)  = ns * m0 + c * m8;
    *(f32*)(m + 0x18) = c * m18 + s * m20;
    *(f32*)(m + 0x24) = c * m24 + s * m2c;
    *(f32*)(m + 0x14) = ns * mc + c * m14;
    *(f32*)(m + 0x20) = ns * m18 + c * m20;
    *(f32*)(m + 0x2C) = ns * m24 + c * m2c;
}

// 0x801451A0
// Rotates a 3x4 matrix by angle*(pi/2) about Z (mixes columns 0 and 1).
void Mtx43RotateZ(u8* m, f32 angle) {
    f32 a = 1.5707964f * angle;
    f32 c = cosf(a);
    f32 s = sinf(a);
    f32 m0 = *(f32*)(m + 0x0), mc = *(f32*)(m + 0xC), m18 = *(f32*)(m + 0x18);
    f32 m4 = *(f32*)(m + 0x4), m10 = *(f32*)(m + 0x10), m1c = *(f32*)(m + 0x1C);
    f32 m24 = *(f32*)(m + 0x24), m28 = *(f32*)(m + 0x28);
    *(f32*)(m + 0x0)  = c * m0 - s * m4;
    *(f32*)(m + 0xC)  = c * mc - s * m10;
    *(f32*)(m + 0x18) = c * m18 - s * m1c;
    *(f32*)(m + 0x24) = c * m24 - s * m28;
    *(f32*)(m + 0x4)  = s * m0 + c * m4;
    *(f32*)(m + 0x10) = s * mc + c * m10;
    *(f32*)(m + 0x1C) = s * m18 + c * m1c;
    *(f32*)(m + 0x28) = s * m24 + c * m28;
}

// 0x8014DB90
// Builds a strip of `count` (>= 2) points into the temp buffer and submits it (prim 0x98).
// Counts 2/3/4 use dedicated builders; larger counts (capped at 32) use the generic one.
// Each builder runs twice: once on the base data, once on the data at +0x18.
void fn_8014DB90(u8* verts, s32 count) {
    s32 pairs;
    u8* dst;
    if (count < 2) return;
    if (count == 2) {
        pairs = 2;
        if (sRendDLBytesLeft < 0x60) fn_8014E3EC(0x60);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x60;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x60;
        fn_8014D834(dst, verts);
        fn_8014D834(dst + 0x18, verts + 0x18);
    } else if (count == 3) {
        pairs = 0x11;
        if (sRendDLBytesLeft < 0x340) fn_8014E3EC(0x340);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x340;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x340;
        fn_8014D190(dst, verts);
        fn_8014D190(dst + 0x18, verts + 0x18);
    } else if (count == 4) {
        pairs = 0x19;
        if (sRendDLBytesLeft < 0x4C0) fn_8014E3EC(0x4C0);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + 0x4C0;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= 0x4C0;
        fn_8014C8F0(dst, verts);
        fn_8014C8F0(dst + 0x18, verts + 0x18);
    } else {
        if (count > 0x20) count = 0x20;
        s32 k = count - 5;
        pairs = k * 8 + 0x21;
        s32 size = (pairs * 2 * 0x18 + 0x1F) & ~0x1F;
        if (sRendDLBytesLeft < size) fn_8014E3EC(size);
        s32 off = sRendDLCapacity;
        sRendDLCapacity = off + size;
        dst = sRendDLCursor + off;
        sRendDLBytesLeft -= size;
        fn_8014B428(dst, verts, k);
        fn_8014B428(dst + 0x18, verts + 0x18, k);
    }
    fn_80151644(0x98, pairs * 2, dst);
}

}  // extern "C"
