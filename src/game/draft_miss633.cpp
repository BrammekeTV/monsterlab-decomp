// Small functions in 0x800B9138-0x800C324C (camera-follow target helper, grow-juice style
// object bookkeeping, sorted-by-key object list).
#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };                                   // as in props.cpp

extern "C" {

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

void  ScopedLockCtor(ScopedLock* l);                                // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);

void  fn_801455E0(f32* out, u8* quat);                              // 0x801455E0

}

extern "C++" void* gEventMgr;                                       // 0x805FB6C8

extern f32 lbl_805FE348;            // 0x805FE348 (timer threshold)
extern f32 lbl_805FE350;            // 0x805FE350 (vertical drop)
extern f32 lbl_805FE354;            // 0x805FE354 (scale)

// Marks a scene object's transform dirty (four flag ORs at +0x20, as the original emits them).
static inline void XformTouch(u8* xf) {
    *(u32*)(xf + 0x20) |= 0x8000;
    *(u32*)(xf + 0x20) |= 0x10000000;
    *(u32*)(xf + 0x20) |= 0x4000;
    *(u32*)(xf + 0x20) |= 0x10000000;
}

// Sort key of an object in the list at +0xC of TrackRing_AttachSorted's owner.
static inline f32 SortKey(u8* o) {
    return *(f32*)(o + 0x264);
}

extern "C" {

// 0x800BFF64
// Counts down the timer at +0x168 by dt. When it expires and a target is selected (index at
// +0x0 into the list at +0x4), drops the target's transform to its saved position minus a
// vertical offset, snaps the first entry's transform to its saved position, clears the
// selection and sends event 0x5520DBE9. Then advances the follow position at +0x14C along the
// axis of the quaternion at +0x158.
void fn_800BFF64(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x168) - dt;
    *(f32*)(arg0 + 0x168) = t;
    if (t < lbl_805FE348) {
        s32 idx = *(s32*)(arg0 + 0x0);
        if (idx != 0) {
            u8** list = (u8**)(arg0 + 0x4);
            u8* target = list[idx];
            if (target != NULL) {
                f32 sy = *(f32*)(target + 0xCC);
                f32 sx = *(f32*)(target + 0xC8);
                f32 sz = *(f32*)(target + 0xD0);
                u8* xf = *(u8**)(target + 0x4);
                *(f32*)(xf + 0x0) = sx;
                *(f32*)(xf + 0x4) = sy - lbl_805FE350;
                *(f32*)(xf + 0x8) = sz;
                XformTouch(*(u8**)(target + 0x4));
            }
            *(s32*)(arg0 + 0x0) = 0;
            u8* first = list[0];
            if (first != NULL) {
                u8* xf = *(u8**)(first + 0x4);
                *(f32*)(xf + 0x0) = *(f32*)(first + 0xC8);
                *(f32*)(xf + 0x4) = *(f32*)(first + 0xCC);
                *(f32*)(xf + 0x8) = *(f32*)(first + 0xD0);
                XformTouch(*(u8**)(first + 0x4));
            }
            EventSend(gEventMgr, list[*(s32*)(arg0 + 0x0)], NULL, 0x5520DBE9u, 0, 0, 1, 0);
        }
    }
    f32 ax = *(f32*)(arg0 + 0x14C);
    f32 ay = *(f32*)(arg0 + 0x150);
    f32 az = *(f32*)(arg0 + 0x154);
    *(f32*)(arg0 + 0x140) = ax;
    *(f32*)(arg0 + 0x144) = ay;
    *(f32*)(arg0 + 0x148) = az;
    f32 k = lbl_805FE354;
    f32 axis[3];
    fn_801455E0(axis, arg0 + 0x158);
    f32 mx = axis[0] * k;
    f32 my = axis[1] * k;
    f32 mz = axis[2] * k;
    *(f32*)(arg0 + 0x14C) = *(f32*)(arg0 + 0x134) + mx;
    *(f32*)(arg0 + 0x150) = *(f32*)(arg0 + 0x138) + my;
    *(f32*)(arg0 + 0x154) = *(f32*)(arg0 + 0x13C) + mz;
}

// 0x800C324C
// Registers object arg1 (with sort key dt at +0x264) in the owner arg0's list (count at +0x5C,
// entries from +0xC), then keeps that list sorted ascending by the key at +0x264 (an inlined
// quicksort for large lists followed by an insertion sort).
void TrackRing_AttachSorted(u8* arg0, u8* arg1, f32 dt) {
    typedef void (*VFn1)(u8*);
    typedef void (*VFn2)(u8*, s32);
    // Slot 0x24 writes the position through r3 (DistanceTrackRing_GetPosition, fn_800C4490 are void (out, obj, t)); a
    // by-value return type here would make the caller read the result through eax, which those leave unset.
    typedef void (*PosFn)(Vec3* out, u8*, f32);
    *(f32*)(arg1 + 0x264) = dt;
    *(u8*)(arg1 + 0x270) = 1;
    (*(VFn1*)(*(u8**)arg1 + 0xBC))(arg1);
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(VFn2*)(*(u8**)arg1 + 0x14))(arg1, 1);
    ScopedLockDtor(&lock, -1);
    *(u8**)(arg1 + 0x26C) = arg0;
    Vec3 pos;
    (*(PosFn*)(*(u8**)(arg0 + 0xD4) + 0x24))(&pos, arg0, dt);
    u8* xf = *(u8**)(arg1 + 0x4);
    *(f32*)(xf + 0x0) = pos.x;
    *(f32*)(xf + 0x4) = pos.y;
    *(f32*)(xf + 0x8) = pos.z;
    XformTouch(*(u8**)(arg1 + 0x4));

    u8** arr = (u8**)(arg0 + 0xC);
    arr[*(u32*)(arg0 + 0x5C)] = arg1;
    u32 count = *(u32*)(arg0 + 0x5C) + 1;
    *(u32*)(arg0 + 0x5C) = count;

    if (count > 4) {
        struct Range { u8** hi; u8** lo; };
        Range stk[64];
        Range* sp = &stk[1];     // stk[0] is the terminating sentinel
        u8** lo = arr;
        u8** hi = arr + count - 1;
        while (&stk[0] < sp) {
            s32 n = (s32)(hi - lo);
            u8** mid = lo + ((u32)n >> 1);
            u8** pv = mid;
            // median of three: order lo, mid, hi
            u8* a = *lo;
            u8* b = *mid;
            if (SortKey(b) < SortKey(a)) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (SortKey(a) < SortKey(b)) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (SortKey(b) < SortKey(a)) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* pivot = *pv;
                u8* vi = *i;
                if (SortKey(vi) < SortKey(pivot)) {
                    i++;
                    continue;
                }
                u8* vj;
                for (;;) {
                    vj = *j;
                    if (SortKey(pivot) < SortKey(vj)) {
                        j--;
                    } else {
                        break;
                    }
                }
                if (i < j) {
                    *i = vj;
                    *j = vi;
                    if (pv == i) {
                        pv = j;
                    } else if (pv == j) {
                        pv = i;
                    }
                    i++;
                    j--;
                    if (i <= j) {
                        continue;
                    }
                } else if (i == j) {
                    i++;
                    j--;
                }
                break;
            }
            s32 nLeft = (s32)(j - lo);
            s32 nRight = (s32)(hi - i);
            if (nLeft <= 4) {
                if (nRight <= 4) {
                    sp--;
                    lo = sp->lo;
                    hi = sp->hi;
                } else {
                    lo = i;
                }
            } else if (nRight <= 4) {
                hi = j;
            } else if (nLeft > nRight) {
                sp->lo = lo;
                sp->hi = j;
                sp++;
                lo = i;
            } else {
                sp->lo = i;
                sp->hi = hi;
                sp++;
                hi = j;
            }
        }
    }

    // Insertion sort; the smallest of the first five goes to the front as a sentinel.
    u8** last = arr + count - 1;
    u8** end = arr + 4;
    if (end > last) {
        end = last;
    }
    u8** minp = arr;
    for (u8** p = arr + 1; p <= end; p++) {
        if (SortKey(*p) < SortKey(*minp)) {
            minp = p;
        }
    }
    if (minp != arr) {
        u8* t = *minp;
        *minp = *arr;
        *arr = t;
    }
    for (u8** p = arr + 2; p <= last; p++) {
        u8* v = *p;
        u8** j = p - 1;
        while (SortKey(v) < SortKey(*j)) {
            j--;
        }
        u8** dst = j + 1;
        if (dst != p) {
            for (u8** q = p; q > dst; q--) {
                *q = *(q - 1);
            }
            *dst = v;
        }
    }
}

}  // extern "C"
