// Zone slot loading/copying (0x80135854/0x80135BC0), draw-list sort, 3x4 matrix rotations and
// the line-strip vertex builder dispatch (0x8014DB90).
#include "types.h"
#include <string.h>

extern "C" {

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

}  // extern "C"
