// UI anim track stepping, list membership filter, bezier smoothing, text measuring, effect spawn.
#include "types.h"
#include "engine/engine.h"
#include "engine/math.h"

extern "C" {

u8*    StridedArray_GetAt(u8* list, s32 index);                  // 0x8019552C (leaf)
s32   fn_8019555C(u8* list);                             // 0x8019555C (leaf)

f32   UIAnimKey_GetTime(u8* entry);                            // 0x801AA728 (leaf)

// 0x801AA974
// Steps a keyframe cursor (list at +4, index +8, current key +0xC, next key +0x10) toward time t.
// dir == 0 walks forward, otherwise backward. Always returns 0.
s32 fn_801AA974(u8* p, s32 unused, s32 dir, f32 t) {
    s32 done = 0;
    if (*(s32*)(p + 0xC) == 0 && *(s32*)(p + 0x10) == 0) {
        if (dir == 0) {
            *(s32*)(p + 0x8) = 0;
        } else {
            *(s32*)(p + 0x8) = fn_8019555C(*(u8**)(p + 0x4)) - 1;
        }
        do {
            s32 idx = *(s32*)(p + 0x8);
            if (fn_8019555C(*(u8**)(p + 0x4)) > idx) {
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), idx);
            } else {
                *(u8**)(p + 0xC) = 0;
            }
            if (dir == 0) {
                s32 n = *(s32*)(p + 0x8) + 1;
                if (fn_8019555C(*(u8**)(p + 0x4)) > n) {
                    *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
                } else {
                    *(u8**)(p + 0x10) = 0;
                }
                u8* e = *(u8**)(p + 0x10);
                if (e != 0 && UIAnimKey_GetTime(e) <= t) {
                    *(s32*)(p + 0x8) = *(s32*)(p + 0x8) + 1;
                } else {
                    done = 1;
                }
            } else {
                u8* e = StridedArray_GetAt(*(u8**)(p + 0x4), *(s32*)(p + 0x8) - 1);
                *(u8**)(p + 0x10) = e;
                if (e != 0 && UIAnimKey_GetTime(e) >= t) {
                    *(s32*)(p + 0x8) = *(s32*)(p + 0x8) - 1;
                } else {
                    done = 1;
                }
            }
        } while (*(s32*)(p + 0xC) != 0 && *(s32*)(p + 0x10) != 0 && done == 0);
        return 0;
    }
    if (dir == 0) {
        u8* e = *(u8**)(p + 0x10);
        if (e != 0 && t >= UIAnimKey_GetTime(e)) {
            s32 n = *(s32*)(p + 0x8) + 1;
            *(s32*)(p + 0x8) = n;
            if (n + 1 >= fn_8019555C(*(u8**)(p + 0x4))) {
                s32 last = fn_8019555C(*(u8**)(p + 0x4)) - 1;
                *(s32*)(p + 0x8) = last;
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), last);
                *(u8**)(p + 0x10) = 0;
                return 0;
            }
            *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
            *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n + 1);
            return 0;
        }
    }
    if (dir != 0) {
        u8* e = *(u8**)(p + 0x10);
        if (e != 0 && t <= UIAnimKey_GetTime(e)) {
            s32 n = *(s32*)(p + 0x8) - 1;
            *(s32*)(p + 0x8) = n;
            if (n - 1 < 0) {
                *(s32*)(p + 0x8) = 0;
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), 0);
                *(u8**)(p + 0x10) = 0;
                return 0;
            }
            *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
            *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n - 1);
        }
    }
    return 0;
}

}  // extern "C"
