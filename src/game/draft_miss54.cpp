// Miscellaneous small functions (event broadcast, entity copy, ...), draft batch miss54.
#include "types.h"
#include "game/part.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void ReactorFastener_GetLocatorPos(u8* out, u8* obj);    // 0x80097BCC
f64 fn_8033F1F4(f64 x);                 // 0x8033F1F4

// @@DECLS
}

extern "C" {

// 0x800995AC
// Sets the target object (+0x268) and, if non-null, caches its rotation (+0x278..+0x284), the
// angle between its up vector and the world Y axis (+0x294, scaled by 2/pi) and the rotation
// axis (+0x288..+0x290, the normalized cross product). Clears the timer +0x270.
void ReactorHeart_SetTargetLeak(u8* arg0, u8* arg1) {
    *(u8**)(arg0 + 0x268) = arg1;
    if (arg1 != NULL) {
        u8* o = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x278) = *(f32*)(o + 0xC);
        *(f32*)(arg0 + 0x27C) = *(f32*)(o + 0x10);
        *(f32*)(arg0 + 0x280) = *(f32*)(o + 0x14);
        *(f32*)(arg0 + 0x284) = *(f32*)(o + 0x18);
        f32 v[3];
        ReactorFastener_GetLocatorPos((u8*)v, arg1);
        const f32 up[3] = {0.0f, 1.0f, 0.0f};
        f32 refLen2 = 0.0f * 0.0f + (0.0f * 0.0f + (1.0f * 1.0f));
        f32 dot = (0.0f * v[2]) + ((0.0f * v[0]) + (1.0f * v[1]));
        f32 refLen = 0.0f;
        if (!(refLen2 <= 0.0f)) refLen = (f32)sqrt((f64)refLen2);   // original: frsqrte, 2 Newton steps
        f32 vLen2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 vLen = 0.0f;
        if (!(vLen2 <= 0.0f)) vLen = (f32)sqrt((f64)vLen2);
        f32 denom = refLen * vLen;
        f32 angle = 0.0f;
        if (!(denom <= 0.0f)) {
            f32 c = dot / denom;
            if (!(c < -1.0f)) c = c > 1.0f ? 1.0f : c; else c = -1.0f;
            angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0x294) = angle;
        f32 cx = up[1] * v[2] - up[2] * v[1];
        f32 cy = up[2] * v[0] - up[0] * v[2];
        f32 cz = up[0] * v[1] - up[1] * v[0];
        f32 n2 = cz * cz + (cx * cx + cy * cy);
        f32 n[3] = {0.0f, 0.0f, 0.0f};
        if (n2 != 0.0f) {
            f32 inv = (f32)(1.0 / sqrt((f64)n2));   // original: frsqrte, 2 Newton steps
            n[0] = cx * inv;
            n[1] = cy * inv;
            n[2] = cz * inv;
        }
        *(f32*)(arg0 + 0x288) = n[0];
        *(f32*)(arg0 + 0x28C) = n[1];
        *(f32*)(arg0 + 0x290) = n[2];
    }
    *(f32*)(arg0 + 0x270) = 0.0f;
}

}
