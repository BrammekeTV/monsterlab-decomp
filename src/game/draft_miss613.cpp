#include "types.h"
#include <math.h>

extern "C" {

void* MemAllocDefault(u32 size);

void PathCamera_BuildSegments(u8* obj, void* a1, s32 a2);   // 0x800D8D00
void fn_801458B0(f32* quat, f32* a, f32* b);   // 0x801458B0

extern u8 gPathCameraVtable[];

extern const char lbl_803827D8[];

extern f32 lbl_805FE668;
extern f32 lbl_805FE66C;

extern f32 lbl_805FED58;

}

extern "C" {

// 0x800D887C
u8* PathCamera_Create(u8* arg0, u8* arg1, s32 arg2) {
    f32 vecA[3];
    f32 vecB[3];
    u8* p;
    u8* m;
    f32 x, z, len2, inv;
    f32 a = lbl_805FE668;
    f32 b = lbl_805FE66C;

    *(s32*)(arg0 + 0x8) = 0;
    *(u8**)(arg0 + 0x0) = gPathCameraVtable;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(f32*)(arg0 + 0x14) = a;
    *(f32*)(arg0 + 0x18) = a;
    *(f32*)(arg0 + 0x1C) = a;
    *(f32*)(arg0 + 0x20) = a;
    p = (u8*)MemAllocDefault(0x40);
    *(u8**)(arg0 + 0x4) = p;
    *(f32*)(p + 0x0) = a;
    *(f32*)(p + 0x4) = a;
    *(f32*)(p + 0x8) = a;
    *(f32*)(p + 0xC) = a;
    *(f32*)(p + 0x10) = a;
    *(f32*)(p + 0x14) = a;
    *(f32*)(p + 0x18) = b;

    PathCamera_BuildSegments(arg0, arg1, arg2);
    m = *(u8**)(arg0 + 0x8);
    x = *(f32*)(m + 0xC);
    z = *(f32*)(m + 0x14);

    /* cross-style terms as in the asm: f9, f10, f8 */
    {
        f32 t1 = a * a;
        f32 t0 = a * x;
        f32 t4 = a * z;
        f32 t3 = b * a;
        f32 t2 = b * x;
        f32 f9 = t1 - t0;
        f32 f10 = t4 - t3;
        f32 f8 = t2 - t4;
        len2 = (f9 * f9) + ((f10 * f10) + (f8 * f8));
        vecB[0] = a;
        vecB[1] = a;
        vecB[2] = b;
        if (a == len2) {
            vecA[0] = a;
            vecA[1] = a;
            vecA[2] = a;
        } else {
            inv = (f32)(1.0 / sqrt((f64)len2));
            vecA[0] = f10 * inv;
            vecA[1] = f8 * inv;
            vecA[2] = f9 * inv;
        }
    }
    fn_801458B0((f32*)(*(u8**)(arg0 + 0x4) + 0xC), vecA, vecB);
    (*(void (**)(u8*))(*(u8**)arg0 + 0x94))(arg0);
    return arg0;
}

// 0x80120E00
void LoadProgressProjectile_Update(u8* arg0, f32 farg0) {
    f32 t30;
    f32 f31;
    u8 idx;

    if (*(s32*)(arg0 + 0x1C) == 0) {
        return;
    }
    t30 = *(f32*)(arg0 + 0x30);
    idx = *(u8*)(arg0 + 0x20);
    *(f32*)(arg0 + 0x4) = farg0;
    f31 = t30 + (farg0 * ((*(f32*)(arg0 + 0x34) - t30) / lbl_805FED58));

    if (idx < 5) {
        u8* nxt = *(u8**)(arg0 + 0x8 + (idx + 1) * 4);
        if (*(f32*)(nxt + 0x68) < f31) {
            u8* cur = *(u8**)(arg0 + 0x8 + idx * 4);
            u8 nidx;
            u8* cur2;
            u8* cur3;
            (*(void (**)(u8*, s32))(*(u8**)(cur + 0x138) + 0x30))(cur, 2);
            nidx = (u8)(*(u8*)(arg0 + 0x20) + 1);
            *(u8*)(arg0 + 0x20) = nidx;
            cur2 = *(u8**)(arg0 + 0x8 + nidx * 4);
            (*(void (**)(u8*, s32))(*(u8**)(cur2 + 0x138) + 0x2C))(cur2, 2);
            cur3 = *(u8**)(arg0 + 0x8 + *(u8*)(arg0 + 0x20) * 4);
            *(f32*)(arg0 + 0x24) = *(f32*)(cur3 + 0x68);
            *(f32*)(arg0 + 0x28) = *(f32*)(cur3 + 0x6C);
            *(f32*)(arg0 + 0x2C) = *(f32*)(cur3 + 0x70);
        }
    }

    idx = *(u8*)(arg0 + 0x20);
    if (idx >= 5) {
        return;
    }
    {
        u8* nx = *(u8**)(arg0 + 0x8 + (idx + 1) * 4);
        f32 f2 = *(f32*)(arg0 + 0x24);
        f32 f4 = (f31 - f2) / (*(f32*)(nx + 0x68) - f2);
        f32 f3 = *(f32*)(arg0 + 0x28);
        f32 f2b = *(f32*)(nx + 0x6C) - f3;
        f32 f0b = *(f32*)(arg0 + 0x2C);
        u8* cur = *(u8**)(arg0 + 0x8 + idx * 4);
        f32 v;
        u8* cur2;
        *(f32*)(cur + 0x68) = f31;
        v = f3 + (f4 * f2b);
        *(f32*)(cur + 0x6C) = v;
        *(f32*)(cur + 0x70) = f0b;
        cur2 = *(u8**)(arg0 + 0x8 + *(u8*)(arg0 + 0x20) * 4);
        (*(void (**)(u8*, s32, f32, f32, f32))(*(u8**)(cur2 + 0x138) + 0x2C))(cur2, 8, v, f2b, f3);
    }
}

}  // extern "C"
