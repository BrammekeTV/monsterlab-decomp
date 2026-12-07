// Small functions from draft batch miss481: cached texture release, timed sequence step,
// object destructors and flag walkers.
#include "types.h"

extern "C" {

s32   Experiment_GetGrade(void* ray);                                  // 0x80070458

}

extern "C++" f32    lbl_803473F0[];      // 0x803473F0 (f32 table indexed by Experiment_GetGrade)
extern "C++" f32    lbl_805FE47C;        // 0x805FE47C (lower clamp)
extern "C++" f32    lbl_805FE488;        // 0x805FE488 (upper clamp)

extern "C" {

// 0x800C8900
// Adds delta times the table entry for Experiment_GetGrade(p) to the float at +0 and clamps the result
// to [lbl_805FE47C, lbl_805FE488].
void fn_800C8900(u8* p, f32 delta) {
    f32 v = *(f32*)p + delta * lbl_803473F0[Experiment_GetGrade(p)];
    f32 out;
    if (v < lbl_805FE47C) {
        out = lbl_805FE47C;
    } else if (v > lbl_805FE488) {
        out = lbl_805FE488;
    } else {
        out = v;
    }
    *(f32*)p = out;
}

// 0x8019CE58
// Calls the function pointer at +0x2C of the object stored at p+0x138 with the value *arg.
// Returns -2 when p is null, otherwise 0.
s32 fn_8019CE58(u8* p, void* arg) {
    if (p == NULL) {
        return -2;
    }
    void* fn = *(void**)(*(u8**)(p + 0x138) + 0x2C);
    ((void (*)(u8*, s32))fn)(p, *(s32*)arg);
    return 0;
}

// 0x801C7E0C
// Sets (on != 0) or clears bit 0x2 of the flags at p+0, then sets or clears bit 0x8 of +0x98 on
// every entry of the linked list reached from p+0x60 (entry link at -4 from the entry body).
void fn_801C7E0C(u8* p, s32 on) {
    if (on != 0) {
        *(s32*)p = *(s32*)p | 2;
    } else {
        *(s32*)p = *(s32*)p & ~2;
    }
    u8* head = *(u8**)(p + 0x60);
    u8* first = *(u8**)head;
    u8* obj = (first != NULL) ? first + 8 : NULL;
    while (obj != NULL) {
        u8* nextLink = *(u8**)(obj - 4);
        if (on != 0) {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) & ~8;
        } else {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) | 8;
        }
        obj = (nextLink != NULL) ? nextLink + 8 : NULL;
    }
}

}  // extern "C"
