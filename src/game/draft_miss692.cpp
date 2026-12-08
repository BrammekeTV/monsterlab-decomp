// Small functions batch (miss692): stick/timer update, ring-list lookups, event helpers,
// AI-state reset helpers and the 0x800B59E8 / 0x800B5B54 list builders.
#include "types.h"

extern "C" {

u32   RandomU32(void);                                          // 0x80143460
s32   Experiment_GetGrade(void* ray);                                  // 0x80070458

s32   ReactorLeakDirectionOctant(f32* pos);                                   // 0x80097064
void  ReactorLeak_SetLeakEffect(u8* obj, s32 mode);                          // 0x800980C8
void  ReactorHeart_SetTargetLeak(u8* p, u8* b);                               // 0x800995AC (asm passes a pointer)
void  ReactorHeart_SetMagnetLight(u8* p, u8* effect);                          // 0x80099874 (asm passes a pointer)
void  ReactorHeart_SetRollAngle(u8* obj, f32 angle);                         // 0x800998E4

s32   fn_800C2628(s32 a, s32 b);                               // 0x800C2628

extern f32 lbl_805FDB6C;
extern f32 lbl_805FDB70;
extern f32 lbl_805FDB74;

extern s32 lbl_80346A68[];

}

extern "C" {

// Looks up the entry for the index at +0x6C in the table at +0x78 (count +0x74, span +0x70).
// Stores the entry pointer at +0x7C and returns the entry value, or 0 when out of range.
static s32 RingLookupEntry(u8* p) {
    s32 idx = *(s32*)(p + 0x6C);
    s32 val = 0;

    if (idx >= 0 && *(s32*)(p + 0x70) >= 0) {
        s32 len = *(s32*)(p + 0x74);
        s32 hi = *(s32*)(p + 0x70);
        s32 pos = idx;
        s32 inRange = 0;

        if (idx < len) {
            if (hi < idx) {
                if (idx <= hi) {
                    pos = idx + len;
                }
                hi += len;
            }
            inRange = (idx <= pos && pos <= hi);
        }
        if (inRange) {
            u8* entry = *(u8**)(p + 0x78) + idx * 4;
            *(u8**)(p + 0x7C) = entry;
            if (entry != NULL) {
                val = *(s32*)entry;
            }
        } else {
            *(u8**)(p + 0x7C) = NULL;
        }
    }
    return val;
}

// Returns 1 when the span length from +0x6C fits the limit at +0xD0, else 0.
// 0x8009BFE4
s32 fn_8009BFE4(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 count = 0;

    if (fn_800C2628(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        count = (last - *(s32*)(p + 0x6C)) + 1;
    }
    return (count <= *(s32*)(p + 0xD0));
}

// 0x8009F730
s32 fn_8009F730(u8* p) {
    s32 val = RingLookupEntry(p);
    s32 last;
    s32 arg = 1;
    s32 cnt = 0;

    if (fn_800C2628(*(s32*)(p + 0x60), val) != 0) {
        return 0;
    }
    if (*(s32*)(p + 0x6C) >= 0 && *(s32*)(p + 0x70) >= 0) {
        last = *(s32*)(p + 0x70);
        if (last < *(s32*)(p + 0x6C)) {
            last += *(s32*)(p + 0x74);
        }
        arg = last - *(s32*)(p + 0x6C);
        cnt = arg + 1;
    }
    if (cnt > lbl_80346A68[Experiment_GetGrade((void*)(intptr_t)arg)]) {
        return 0;
    }
    return 1;
}

// 0x80096BDC
void fn_80096BDC(u8* p) {
    f32 pos[3];
    u32 n;
    u32 idx;
    u8* e;
    u8* src;
    u8* cur;
    s32 slot;
    u32 t;
    u32 sgn;
    u32 r0;
    u32 bucket;

    n = *(u32*)(p + 0x1B4);
    do {
        idx = RandomU32() % n;
        e = *(u8**)(p + 0x9C + idx * 4);
    } while (e == NULL || e == *(u8**)(p + 0x1D8) || *(u8*)(e + 0x26E) == 0);

    src = *(u8**)(e + 0x4);
    pos[0] = *(f32*)(src + 0x0);
    pos[1] = *(f32*)(src + 0x4);
    pos[2] = *(f32*)(src + 0x8);
    slot = ReactorLeakDirectionOctant(pos);
    ReactorHeart_SetRollAngle(*(u8**)(p + 0x90), lbl_805FDB6C + (lbl_805FDB70 * (f32)slot) * lbl_805FDB74);

    // Table index (slot + 4) mod 8, computed with the sign fixup the compiler emitted.
    t = (u32)(slot + 4);
    sgn = t >> 31;
    r0 = (t << 29) - sgn;
    bucket = ((r0 << 3) | (r0 >> 29)) + sgn;
    ReactorHeart_SetMagnetLight(*(u8**)(p + 0x90), *(u8**)(p + 0x194 + bucket * 4));

    ReactorHeart_SetTargetLeak(*(u8**)(p + 0x90), e);
    cur = *(u8**)(p + 0x1D8);
    if (cur != NULL) {
        ReactorLeak_SetLeakEffect(cur, 0);
        *(u8**)(p + 0x1DC) = *(u8**)(p + 0x1D8);
    }
    *(u8**)(p + 0x1D8) = NULL;
    *(u8*)(p + 0x370) = 0;
}

}  // extern "C"
