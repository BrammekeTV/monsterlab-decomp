// Small functions from draft miss511 (fixed against the asm).
#include "types.h"
#include "game/part.h"

extern "C" {

s32 Experiment_GetGrade(void* ray);                                                // 0x80070458
void __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8

u8* fn_80146EEC(u8* p);                                                     // 0x80146EEC
void fn_80146FB8(u8* p);                                                    // 0x80146FB8
void fn_80147130(u8* p);                                                    // 0x80147130

u8* fn_801F5D34(u8* p, s32 del);                                            // 0x801F5D34
u8* fn_801F5D8C(u8* p, s32 del);                                            // 0x801F5D8C
u8* fn_801F5DE4(u8* p, s32 del);                                            // 0x801F5DE4

extern const f32 lbl_803460B8[];                                            // 0x803460B8

extern u8 lbl_804FB718[];                                                   // 0x804FB718 (global object)

extern u32 lbl_805FB9F0;                                                    // 0x805FB9F0

extern f32 lbl_805FE178;                                                    // 0x805FE178 (float constant, 0.0)

}

extern "C" {

// 0x800B6510
// Drains +0x2F4 by delta = m * farg0, where m is farg1 or, when farg1 is the 0 constant, a table value
// picked by Experiment_GetGrade. Adds delta to +0x2F0 and clamps +0x2F4 at 0.
void fn_800B6510(u8* p, f32 farg0, f32 farg1) {
    f32 m = farg1;
    if (farg1 == lbl_805FE178) {
        m = lbl_803460B8[Experiment_GetGrade(p)];
    }
    f32 delta = m * farg0;
    f32 left = *(f32*)(p + 0x2F4) - delta;
    *(f32*)(p + 0x2F4) = left;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) + delta;
    if (left < lbl_805FE178) {
        *(f32*)(p + 0x2F4) = lbl_805FE178;
    }
}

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
