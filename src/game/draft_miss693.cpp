#include "types.h"

extern "C" {

void  __register_global_object(void* obj, void (*dtor)(void*), void* handle);    // 0x8032EFC8

void  fn_801B4028(u8* p);                   // asm passes one pointer (leaf decl says void(void))
void  fn_801BF36C(u8* p);
void  fn_801C37F4(u8* p);
void  fn_801C7614(u8* p);
void  fn_801C763C(u8* p);
void  AudioSystem_ResetState(u8* p);
u8*   fn_801FCF74(u8* p, s32 del);
void  fn_8020441C(u8* p);
u8*   fn_801EF894(u8* p);
u8*   fn_801D57FC(u8* p, s32 del);
u8*   fn_80204430(u8* p, s32 del);
void  __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c);

extern u8  lbl_8047C630[];                  // global object block

extern u8  gMoviePlayer[];

extern f32 lbl_805FFE90;
extern f32 lbl_805FFE94;
extern f32 lbl_805FFE98;
extern f32 lbl_805FFE9C;
}

extern "C" {

// 0x801D56A4
// Initializes the global object block at lbl_8047C630 (+0x10 subobject) and registers its
// destructors and sub-objects with the global-constructor runtime.
void fn_801D56A4(void) {
    u8* base = lbl_8047C630;
    u8* o = base + 0x10;

    *(f32*)(o + 0xBC) = lbl_805FFE90;
    *(s32*)(o + 0xC4) = 0;
    *(f32*)(base + 0x10) = lbl_805FFE94;
    *(f32*)(o + 0x4) = lbl_805FFE94;
    *(f32*)(o + 0x8) = lbl_805FFE94;
    *(f32*)(o + 0xC) = lbl_805FFE94;
    *(f32*)(o + 0x1C) = lbl_805FFE90;
    *(f32*)(o + 0x20) = lbl_805FFE90;
    *(f32*)(o + 0x24) = lbl_805FFE90;
    *(f32*)(o + 0x28) = lbl_805FFE90;
    *(f32*)(o + 0x2C) = lbl_805FFE90;
    *(f32*)(o + 0x30) = lbl_805FFE90;
    *(f32*)(o + 0x34) = lbl_805FFE90;
    *(f32*)(o + 0x38) = lbl_805FFE90;
    *(f32*)(o + 0x3C) = lbl_805FFE90;
    *(u8*)(o + 0x40) = 0;
    *(f32*)(o + 0x50) = lbl_805FFE90;
    *(f32*)(o + 0x54) = lbl_805FFE90;
    *(f32*)(o + 0x58) = lbl_805FFE90;
    *(f32*)(o + 0x5C) = lbl_805FFE90;
    *(f32*)(o + 0x60) = lbl_805FFE98;
    *(f32*)(o + 0x64) = lbl_805FFE9C;
    *(f32*)(o + 0x68) = lbl_805FFE9C;
    *(s32*)(o + 0x78) = 0;
    *(s32*)(o + 0x70) = 0;
    *(s32*)(o + 0x80) = 0;
    __register_global_object(o, (void (*)(void*))fn_801D57FC, base);
    fn_801C7614(base + 0x100);
    fn_801C763C(base + 0x130);
    fn_801BF36C(base + 0x160);
    fn_801C37F4(base + 0x17C);
    fn_801B4028(base + 0x1A8);
    AudioSystem_ResetState(base + 0x1C0);
    __register_global_object(base + 0x1C0, (void (*)(void*))fn_801FCF74, base + 0x1B4);
    fn_8020441C(gMoviePlayer);
    __register_global_object(gMoviePlayer, (void (*)(void*))fn_80204430, base + 0x484);
    __construct_array(base + 0x490, (void (*)(void))fn_801EF894, (void (*)(void*, s32))0, 0x394, 2);
}

}  // extern "C"
