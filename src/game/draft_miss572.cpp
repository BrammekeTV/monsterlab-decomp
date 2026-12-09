#include "types.h"

// Vec3 constant writers: each function stores a 3-float vector {x, y, x} into a global
// record (x and z come from the first sdata2 float, y from the second).

extern "C" {
extern u8 lbl_803C6B50[];
extern u8 lbl_803C6BA0[];

extern u8 lbl_803C6BC0[];

extern u8 lbl_803C6BE0[];

extern u8 lbl_803C6C48[];

extern u8 lbl_803C6CF8[];
extern u8 lbl_803C6D08[];
extern u8 lbl_803C6D38[];

extern f32 lbl_805FDCA8;
extern f32 lbl_805FDCAC;
extern f32 lbl_805FDD0C;
extern f32 lbl_805FDD10;

extern f32 lbl_805FDD78;
extern f32 lbl_805FDDBC;

extern f32 lbl_805FDE08;
extern f32 lbl_805FDE0C;

extern f32 lbl_805FDE9C;
extern f32 lbl_805FDEA0;

extern f32 lbl_805FE0B0;
extern f32 lbl_805FE0BC;
extern f32 lbl_805FE0E8;
extern f32 lbl_805FE100;
extern f32 lbl_805FE170;
extern f32 lbl_805FE174;

}

extern "C" {

// 0x8009B244
void fn_8009B244(void) {
    f32 x = lbl_805FDCA8, y = lbl_805FDCAC;
    *(f32*)(lbl_803C6B50 + 0x0) = x;
    *(f32*)(lbl_803C6B50 + 0x4) = y;
    *(f32*)(lbl_803C6B50 + 0x8) = x;
}

// 0x8009C2A8
void fn_8009C2A8(void) {
    f32 x = lbl_805FDD0C, y = lbl_805FDD10;
    *(f32*)(lbl_803C6BA0 + 0x0) = x;
    *(f32*)(lbl_803C6BA0 + 0x4) = y;
    *(f32*)(lbl_803C6BA0 + 0x8) = x;
}

// 0x8009E144
void fn_8009E144(void) {
    f32 x = lbl_805FDD78, y = lbl_805FDDBC;
    *(f32*)(lbl_803C6BC0 + 0x0) = x;
    *(f32*)(lbl_803C6BC0 + 0x4) = y;
    *(f32*)(lbl_803C6BC0 + 0x8) = x;
}

// 0x8009F64C
void fn_8009F64C(void) {
    f32 x = lbl_805FDE08, y = lbl_805FDE0C;
    *(f32*)(lbl_803C6BE0 + 0x0) = x;
    *(f32*)(lbl_803C6BE0 + 0x4) = y;
    *(f32*)(lbl_803C6BE0 + 0x8) = x;
}

// 0x800A5BAC
void fn_800A5BAC(void) {
    f32 x = lbl_805FDE9C, y = lbl_805FDEA0;
    *(f32*)(lbl_803C6C48 + 0x0) = x;
    *(f32*)(lbl_803C6C48 + 0x4) = y;
    *(f32*)(lbl_803C6C48 + 0x8) = x;
}

// 0x800B1EBC
void fn_800B1EBC(void) {
    f32 x = lbl_805FE0B0, y = lbl_805FE0BC;
    *(f32*)(lbl_803C6CF8 + 0x0) = x;
    *(f32*)(lbl_803C6CF8 + 0x4) = y;
    *(f32*)(lbl_803C6CF8 + 0x8) = x;
}

// 0x800B2364
void fn_800B2364(void) {
    f32 x = lbl_805FE0E8, y = lbl_805FE100;
    *(f32*)(lbl_803C6D08 + 0x0) = x;
    *(f32*)(lbl_803C6D08 + 0x4) = y;
    *(f32*)(lbl_803C6D08 + 0x8) = x;
}

// 0x800B5E44
void fn_800B5E44(void) {
    f32 x = lbl_805FE170, y = lbl_805FE174;
    *(f32*)(lbl_803C6D38 + 0x0) = x;
    *(f32*)(lbl_803C6D38 + 0x4) = y;
    *(f32*)(lbl_803C6D38 + 0x8) = x;
}

}  // extern "C"
