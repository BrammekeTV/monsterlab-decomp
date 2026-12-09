// Small float functions of the "vector copy / store" kind and plain int cell accessors, tenth round of leaves.
// The vector copies, sums and stores only put a value into memory: the PowerPC leaves some float in f1 that
// nobody reads, so they are `void` here (an `f32` result would stay on the x87 stack of the Win32 build, see
// small_float_leftover.cpp). Every copy reads all its source words before it writes. Pointers are 32-bit in
// the Win32 build. The int cells keep their lbl_ names: nothing in the code that touches them names them yet.
#include "types.h"

extern u8 lbl_805FB650[];

extern u8 lbl_805FE478[];
extern f32 lbl_805FE47C;

// 0x800C8300
extern "C" void fn_800C8300(u8* a3) {
    f32 v = lbl_805FE47C;
    f32 w = *(f32*)lbl_805FE478;
    *(f32*)(a3 + 0x4) = v;
    *(f32*)a3 = w;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0x10) = v;
}

// 0x8016F75C
extern "C" void fn_8016F75C(u8* dst, u8* a, u8* b, u8* c) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)b;
    f32 z = *(f32*)c;
    *(f32*)dst = x;
    *(f32*)(dst + 0x4) = y;
    *(f32*)(dst + 0x8) = z;
}

// 0x8016F718
extern "C" void fn_8016F718(u8* dst, u8* a) {
    f32 x = *(f32*)a;
    f32 y = *(f32*)(a + 0x4);
    f32 z = *(f32*)(a + 0x8);
    *(f32*)dst = z * z + (x * x + y * y);
}

// 0x8018C8EC
extern "C" void fn_8018C8EC(s32 a3) {
    *(s32*)lbl_805FB650 = a3;
}
