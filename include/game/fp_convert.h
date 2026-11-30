#pragma once
// Float -> unsigned conversion as the original does it (__cvt_fp2unsigned, called for every
// `(u32)f`, `(u16)f` and `(u8)f` of a float). A plain C cast is undefined for values outside the
// range and on x86 wraps a negative float to a large unsigned value; the original gives 0 for
// negative and NaN inputs and 0xFFFFFFFF for values of 2^32 and up. Narrower types truncate the
// clamped 32-bit result, so `(u8)FloatToU32(f)` matches `(u8)f` on the Wii.
#include "types.h"

static inline u32 FloatToU32(f32 v) {
    if (!(v > 0.0f)) return 0;               // negative, zero and NaN
    if (v >= 4294967296.0f) return 0xFFFFFFFFu;
    return (u32)v;
}
