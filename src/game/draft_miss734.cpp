// Grow juice weapon / animation-track functions in 0x800Bxxxx-0x800Cxxxx (spawn, matrix concat, ring walk, sorts).
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

extern "C" {

// 0x800C9CF0
// Sorts an array of pointers by the f32 key at +0x0 of what they point to (quicksort with an
// explicit stack, median-of-three pivot; ranges of 5 or fewer are left for the insertion pass).
void Stitching_SortPointsByKey0(u8** arg0, u32 arg1) {
    u8** stk[34];
    s32 sp = 0;
    u8** lo;
    u8** hi;
    u8** last = arg0 + arg1 - 1;
    if (arg1 > 4) {
        lo = arg0;
        hi = last;
        for (;;) {
            u8** mid = lo + (s32)((hi - lo) / 2);
            u8* a = *lo;
            u8* b = *mid;
            if (*(f32*)b < *(f32*)a) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (*(f32*)a < *(f32*)b) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (*(f32*)b < *(f32*)a) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* piv = *mid;
                u8* x = *i;
                while (*(f32*)x < *(f32*)piv) {
                    i++;
                    piv = *mid;
                    x = *i;
                }
                u8* y = *j;
                while (*(f32*)piv < *(f32*)y) {
                    j--;
                    y = *j;
                }
                if (i < j) {
                    *i = y;
                    *j = x;
                    if (mid == i) mid = j;
                    else if (mid == j) mid = i;
                    i++;
                    j--;
                    if (!(i <= j)) break;
                } else {
                    if (i == j) {
                        i++;
                        j--;
                    }
                    break;
                }
            }
            s32 nl = (s32)(j - lo);
            s32 nr = (s32)(hi - i);
            if (nl <= 4) {
                if (nr <= 4) {
                    if (sp == 0) break;
                    lo = stk[sp - 1];
                    hi = stk[sp - 2];
                    sp -= 2;
                } else {
                    lo = i;
                }
            } else if (nr <= 4) {
                hi = j;
            } else if (nl > nr) {
                stk[sp + 1] = lo;
                lo = i;
                stk[sp] = j;
                sp += 2;
            } else {
                stk[sp + 1] = i;
                stk[sp] = hi;
                hi = j;
                sp += 2;
            }
        }
    }
    // Pull the smallest of the first five to the front, then insertion sort the rest.
    u8** lim = arg0 + 4;
    if (lim > last) lim = last;
    u8** minp = arg0;
    for (u8** p = arg0 + 1; p <= lim; p++) {
        if (*(f32*)*p < *(f32*)*minp) minp = p;
    }
    if (minp != arg0) {
        u8* t = *minp;
        *minp = *arg0;
        *arg0 = t;
    }
    for (u8** cur = arg0 + 2; cur <= last; cur++) {
        u8* v = *cur;
        u8** pos = cur - 1;
        while (*(f32*)v < *(f32*)*pos) pos--;
        pos++;
        if (pos != cur) {
            for (u8** q = cur; q > pos; q--) *q = *(q - 1);
            *pos = v;
        }
    }
}

// 0x800C9FC0
// Same sort as Stitching_SortPointsByKey0 but keyed on the f32 at +0x8 of each pointed-to record.
void Stitching_SortPointsByKey8(u8** arg0, u32 arg1) {
    u8** stk[34];
    s32 sp = 0;
    u8** lo;
    u8** hi;
    u8** last = arg0 + arg1 - 1;
    if (arg1 > 4) {
        lo = arg0;
        hi = last;
        for (;;) {
            u8** mid = lo + (s32)((hi - lo) / 2);
            u8* a = *lo;
            u8* b = *mid;
            if (*(f32*)(b + 8) < *(f32*)(a + 8)) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (*(f32*)(a + 8) < *(f32*)(b + 8)) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (*(f32*)(b + 8) < *(f32*)(a + 8)) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* piv = *mid;
                u8* x = *i;
                while (*(f32*)(x + 8) < *(f32*)(piv + 8)) {
                    i++;
                    piv = *mid;
                    x = *i;
                }
                u8* y = *j;
                while (*(f32*)(piv + 8) < *(f32*)(y + 8)) {
                    j--;
                    y = *j;
                }
                if (i < j) {
                    *i = y;
                    *j = x;
                    if (mid == i) mid = j;
                    else if (mid == j) mid = i;
                    i++;
                    j--;
                    if (!(i <= j)) break;
                } else {
                    if (i == j) {
                        i++;
                        j--;
                    }
                    break;
                }
            }
            s32 nl = (s32)(j - lo);
            s32 nr = (s32)(hi - i);
            if (nl <= 4) {
                if (nr <= 4) {
                    if (sp == 0) break;
                    lo = stk[sp - 1];
                    hi = stk[sp - 2];
                    sp -= 2;
                } else {
                    lo = i;
                }
            } else if (nr <= 4) {
                hi = j;
            } else if (nl > nr) {
                stk[sp + 1] = lo;
                lo = i;
                stk[sp] = j;
                sp += 2;
            } else {
                stk[sp + 1] = i;
                stk[sp] = hi;
                hi = j;
                sp += 2;
            }
        }
    }
    u8** lim = arg0 + 4;
    if (lim > last) lim = last;
    u8** minp = arg0;
    for (u8** p = arg0 + 1; p <= lim; p++) {
        if (*(f32*)(*p + 8) < *(f32*)(*minp + 8)) minp = p;
    }
    if (minp != arg0) {
        u8* t = *minp;
        *minp = *arg0;
        *arg0 = t;
    }
    for (u8** cur = arg0 + 2; cur <= last; cur++) {
        u8* v = *cur;
        u8** pos = cur - 1;
        while (*(f32*)(v + 8) < *(f32*)(*pos + 8)) pos--;
        pos++;
        if (pos != cur) {
            for (u8** q = cur; q > pos; q--) *q = *(q - 1);
            *pos = v;
        }
    }
}

}  // extern "C"
