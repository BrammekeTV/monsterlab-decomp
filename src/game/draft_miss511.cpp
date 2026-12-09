// Small functions from draft miss511 (fixed against the asm).
#include "types.h"
#include "game/part.h"

extern "C" {

void __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8

u8* fn_80146EEC(u8* p);                                                     // 0x80146EEC
void fn_80146FB8(u8* p);                                                    // 0x80146FB8
void fn_80147130(u8* p);                                                    // 0x80147130

u8* fn_801F5D34(u8* p, s32 del);                                            // 0x801F5D34
u8* fn_801F5D8C(u8* p, s32 del);                                            // 0x801F5D8C
u8* fn_801F5DE4(u8* p, s32 del);                                            // 0x801F5DE4

extern u8 lbl_804FB718[];                                                   // 0x804FB718 (global object)

extern u32 lbl_805FB9F0;                                                    // 0x805FB9F0

}

extern "C" {

// 0x801F5CAC
// Sets the shared handle to -1, initializes the three global objects inside lbl_804FB718 and registers
// their destructors.
void fn_801F5CAC(void) {
    lbl_805FB9F0 = (u32)-1;
    fn_80146EEC(lbl_804FB718 + 0x10);
    __register_global_object(lbl_804FB718 + 0x10, (void (*)(void*))fn_801F5D34, lbl_804FB718);
    fn_80146FB8(lbl_804FB718 + 0xD4);
    __register_global_object(lbl_804FB718 + 0xD4, (void (*)(void*))fn_801F5D8C, lbl_804FB718 + 0xC8);
    fn_80147130(lbl_804FB718 + 0x110);
    __register_global_object(lbl_804FB718 + 0x110, (void (*)(void*))fn_801F5DE4, lbl_804FB718 + 0x100);
}

}  // extern "C"
