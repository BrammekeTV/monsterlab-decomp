// Small functions in 0x80020000-0x80032FFF: each one resets a 0x10-byte float
// triple in .bss (x = f1, y = f0, z = f1) from float constants in .sdata2.
#include "types.h"

extern "C" {
extern u8 lbl_803C4C78[];           // 0x803C4C78 (vec3 state)
extern u8 lbl_803C4C88[];           // 0x803C4C88
extern u8 lbl_803C4C98[];           // 0x803C4C98

extern u8 lbl_803C4CD8[];           // 0x803C4CD8
extern u8 lbl_803C4CE8[];           // 0x803C4CE8

extern u8 lbl_803C4D18[];           // 0x803C4D18

extern u8 lbl_803C4D90[];           // 0x803C4D90

extern u8 lbl_803C4DB0[];           // 0x803C4DB0

extern f32 lbl_805FC8B8;  // 0x805FC8B8 (float constant)
extern f32 lbl_805FC8BC;  // 0x805FC8BC (float constant)
extern f32 lbl_805FC8C8;  // 0x805FC8C8 (float constant)
extern f32 lbl_805FC8CC;  // 0x805FC8CC (float constant)
extern f32 lbl_805FC8D8;  // 0x805FC8D8 (float constant)
extern f32 lbl_805FC8DC;  // 0x805FC8DC (float constant)

extern f32 lbl_805FC990;  // 0x805FC990 (float constant)
extern f32 lbl_805FCA34;  // 0x805FCA34 (float constant)
extern f32 lbl_805FCA38;  // 0x805FCA38 (float constant)
extern f32 lbl_805FCA60;  // 0x805FCA60 (float constant)

extern f32 lbl_805FCB34;  // 0x805FCB34 (float constant)
extern f32 lbl_805FCB38;  // 0x805FCB38 (float constant)

extern f32 lbl_805FCD00;  // 0x805FCD00 (float constant)
extern f32 lbl_805FCD04;  // 0x805FCD04 (float constant)

extern f32 lbl_805FCD38;  // 0x805FCD38 (float constant)
extern f32 lbl_805FCD80;  // 0x805FCD80 (float constant)
}

extern "C" {

// 0x80020460
void fn_80020460(void) {
    u8* g = lbl_803C4C78;
    *(f32*)(g + 0x0) = lbl_805FC8BC;
    *(f32*)(g + 0x4) = lbl_805FC8B8;
    *(f32*)(g + 0x8) = lbl_805FC8BC;
}

// 0x800214B4
void fn_800214B4(void) {
    u8* g = lbl_803C4C88;
    *(f32*)(g + 0x0) = lbl_805FC8C8;
    *(f32*)(g + 0x4) = lbl_805FC8CC;
    *(f32*)(g + 0x8) = lbl_805FC8C8;
}

// 0x80021574
void fn_80021574(void) {
    u8* g = lbl_803C4C98;
    *(f32*)(g + 0x0) = lbl_805FC8D8;
    *(f32*)(g + 0x4) = lbl_805FC8DC;
    *(f32*)(g + 0x8) = lbl_805FC8D8;
}

// 0x80028018
void fn_80028018(void) {
    u8* g = lbl_803C4CD8;
    *(f32*)(g + 0x0) = lbl_805FC990;
    *(f32*)(g + 0x4) = lbl_805FCA34;
    *(f32*)(g + 0x8) = lbl_805FC990;
}

// 0x800293A8
void fn_800293A8(void) {
    u8* g = lbl_803C4CE8;
    *(f32*)(g + 0x0) = lbl_805FCA38;
    *(f32*)(g + 0x4) = lbl_805FCA60;
    *(f32*)(g + 0x8) = lbl_805FCA38;
}

// 0x8002B56C
void fn_8002B56C(void) {
    u8* g = lbl_803C4D18;
    *(f32*)(g + 0x0) = lbl_805FCB34;
    *(f32*)(g + 0x4) = lbl_805FCB38;
    *(f32*)(g + 0x8) = lbl_805FCB34;
}

// 0x800314D8
void fn_800314D8(void) {
    u8* g = lbl_803C4D90;
    *(f32*)(g + 0x0) = lbl_805FCD00;
    *(f32*)(g + 0x4) = lbl_805FCD04;
    *(f32*)(g + 0x8) = lbl_805FCD00;
}

// 0x80032EBC
void fn_80032EBC(void) {
    u8* g = lbl_803C4DB0;
    *(f32*)(g + 0x0) = lbl_805FCD38;
    *(f32*)(g + 0x4) = lbl_805FCD80;
    *(f32*)(g + 0x8) = lbl_805FCD38;
}

}  // extern "C"
