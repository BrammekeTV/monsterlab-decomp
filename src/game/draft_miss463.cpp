// Small functions from the miss463 batch (0x8002xxxx to 0x8020xxxx).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" void fn_802041B0(u8* p);

extern u8 gSirLoader[];                             // 0x8048A8F0

extern "C" {

void* IdPoolNext(void* pool);                    // 0x801E6EB0

void  __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c);  // 0x8032F1E8
void  fn_8020415C(u8* a3);                       // 0x8020415C
void  fn_8020418C(u8* a3);                       // 0x8020418C

extern u8  lbl_804FDAA0[];                       // 0x804FDAA0

extern void* lbl_805FBA94;                       // 0x805FBA94

extern f32 lbl_80600348;                         // 0x80600348 (float constant)
extern f32 lbl_80600354;                         // 0x80600354 (float constant)
extern f32 lbl_80600358;                         // 0x80600358 (float constant)

extern f32 lbl_806003D0;                         // 0x806003D0 (float constant)
}

extern "C" {

// 0x80204080
// Initializes the global id pool slot and the two 0x20000-byte tables in lbl_804FDAA0 (their
// element constructors are fn_8020415C, fn_8020418C and fn_802041B0).
void fn_80204080(void) {
    u8* base = lbl_804FDAA0;
    u8* r31 = base + 0x20000;

    lbl_805FBA94 = IdPoolNext(gSirLoader);
    *(s32*)(r31 + 0x0) = 0;
    *(s32*)(r31 + 0x4) = 0;
    *(s32*)(r31 + 0x8) = 0;
    *(f32*)(r31 + 0xC) = lbl_80600358;
    *(f32*)(r31 + 0x10) = lbl_80600358;
    *(s32*)(r31 + 0x14) = 0;
    *(s32*)(r31 + 0x18) = 0;
    *(f32*)(r31 + 0x1C) = lbl_80600354;
    *(u8*)(r31 + 0x20) = 0;
    *(u8*)(r31 + 0x21) = 0;
    *(f32*)(r31 + 0x24) = lbl_806003D0;
    *(f32*)(r31 + 0x28) = lbl_80600348;
    __construct_array(r31 + 0x30, (void (*)(void))fn_8020415C, (void (*)(void*, s32))0, 0xC0, 2);
    __construct_array(base + 0x20C08, (void (*)(void))fn_8020418C, (void (*)(void*, s32))0, 0x114, 0x60);
    __construct_array(base + 0x27388, (void (*)(void))fn_802041B0, (void (*)(void*, s32))0, 0x58, 0x60);
}

}  // extern "C"
