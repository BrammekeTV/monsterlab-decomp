// Misc 0x8014xxxx / 0x8015xxxx / 0x8016xxxx functions: random generator seeding, frame effects.
#include "types.h"
#include <math.h>

extern "C" {

f64  fn_8033F20C(f64 x, f64 y);                                 // 0x8033F20C (pow)
u8*  fn_80156AAC(s32* width);                                   // 0x80156AAC
void fn_80156ABC(void);                                         // 0x80156ABC

extern u32 gCrc32Table[];          // 0x80347E68 (CRC32 table)
extern s32 lbl_80376008[];          // 0x80376008 (random generator index table)
extern s32 lbl_80376084[];          // 0x80376084 (random generator index table)

// 0x80146328
// Seeds a 31-word lagged-Fibonacci generator state (index at +0x7C) from a 32-bit seed.
void LaggedFibonacciRng_Seed(u32* arg0, u32 arg1) {
    s32 i;
    if (lbl_80376008[0] == -1) {
        for (i = 0; i < 31; i++) {
            lbl_80376008[i] = (i + 1) % 31;
            lbl_80376084[i] = (i + 0x18) % 31;
        }
    }
    u32 seed = arg1 ^ 0xBA530000u ^ 0xBA11u;
    u8 k = (u8)(seed ^ (seed >> 8) ^ ((seed >> 24) ^ (seed >> 16)));
    for (i = 0; i < 31; i++) {
        arg0[i] = gCrc32Table[k];
        k++;
    }
    arg0[0] ^= seed;
    for (i = 1; i < 31; i++) {
        arg0[i] ^= arg0[i - 1];
    }
    *(s32*)((u8*)arg0 + 0x7C) = 0;
    for (i = 0; i < 31; i++) {
        s32 cur = *(s32*)((u8*)arg0 + 0x7C);
        s32 a = lbl_80376084[cur];
        s32 b = lbl_80376008[cur];
        *(s32*)((u8*)arg0 + 0x7C) = b;
        arg0[b] += arg0[a];
    }
}

// 0x8015EF64
// Samples the 48x36 frame buffer (scaled by +0xAC/+0xB0), computes average luma and
// stores pow(luma, +0xC4) + +0xC8 at +0x154.
void ColorRampFade_SampleLuma(u8* arg0) {
    s32 width = 0;
    s32 w = (s32)(0.5f + 48.0f * *(f32*)(arg0 + 0xAC));
    s32 h = (s32)(0.5f + 36.0f * *(f32*)(arg0 + 0xB0));
    s32 sumB = 0;
    s32 sumG = 0;
    s32 sumR = 0;
    s32 y;
    u8* row = fn_80156AAC(&width) + ((((0x30 - w) >> 1) + ((0x24 - h) >> 1) * width) * 4);
    for (y = 0; y < h; y++) {
        s32 x;
        u8* px = row;
        for (x = 0; x < w; x++) {
            sumG += px[1];
            sumR += px[2];
            sumB += px[3];
            px += 4;
        }
        row += width * 4;
    }
    fn_80156ABC();
    f32 lum = (0.11f * (f32)sumB + (0.3f * (f32)sumG + 0.59f * (f32)sumR)) / (255.0f * (f32)(w * h));
    *(f32*)(arg0 + 0x154) = (f32)fn_8033F20C((f64)lum, (f64) * (f32*)(arg0 + 0xC4)) + *(f32*)(arg0 + 0xC8);
}

// 0x80160054
// Rebuilds three 1024-entry gamma tables (+0x15C, +0x55C, +0x95C) when the gamma at +0xA4 changes.
void ColorRampFade_BuildGammaTables(u8* arg0) {
    f32 gamma = *(f32*)(arg0 + 0xA4);
    if (*(f32*)(arg0 + 0x158) != gamma) {
        s32 i;
        *(f32*)(arg0 + 0x158) = gamma;
        for (i = 0; i < 0x400; i++) {
            f32 e = 0.8f * *(f32*)(arg0 + 0xA4);
            f32 t = (f32)i / 1023.0f;
            u8* p = arg0 + i;
            *(u8*)(p + 0x15C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
            *(u8*)(p + 0x55C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
            *(u8*)(p + 0x95C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
        }
    }
}

}  // extern "C"
