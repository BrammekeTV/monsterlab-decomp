// Camera ray/orbit helpers, a quaternion rotate and a static initializer (drafts verified against asm).
#include <math.h>

#include "types.h"
#include "game/clip_ring.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void __register_global_object(void* obj, void (*dtor)(void*), void* handle);  // 0x8032EFC8

void* fn_80108FB4(void* p, s32 del);                          // 0x80108FB4
void* fn_80108FF4(void* p, s32 del);                          // 0x80108FF4
void* fn_80109034(void* p, s32 del);                          // 0x80109034
void* fn_80109074(void* p, s32 del);                          // 0x80109074
void* fn_801090B4(void* p, s32 del);                          // 0x801090B4
void* fn_801090F4(void* p, s32 del);                          // 0x801090F4
void* fn_80109134(void* p, s32 del);                          // 0x80109134
void* fn_80109174(void* p, s32 del);                          // 0x80109174

extern u8  lbl_803C7390[];                                    // 0x803C7390
extern f32 lbl_803C75A8[];                                    // 0x803C75A8
}

typedef void (*VFn)();

extern "C" {

// 0x80108CB4
// Static initializer: sets the global vector (0,1,0), registers the destructors of the static
// objects in lbl_803C7390 and builds the "PNP0" table at +0xF8 (2 entries of 0x18 bytes, 4 of 0x10).
void fn_80108CB4(void) {
    u8* base = lbl_803C7390;
    lbl_803C75A8[0] = 0.0f;
    lbl_803C75A8[1] = 1.0f;
    lbl_803C75A8[2] = 0.0f;
    __register_global_object(base + 0x5C, (void (*)(void*))fn_80108FF4, base + 0x50);
    __register_global_object(base + 0x74, (void (*)(void*))fn_80109134, base + 0x68);
    __register_global_object(base + 0x8C, (void (*)(void*))fn_801090F4, base + 0x80);
    __register_global_object(base + 0xA4, (void (*)(void*))fn_801090B4, base + 0x98);
    __register_global_object(base + 0xBC, (void (*)(void*))fn_80109074, base + 0xB0);
    __register_global_object(base + 0xD4, (void (*)(void*))fn_80109034, base + 0xC8);
    __register_global_object(base + 0xEC, (void (*)(void*))fn_80109174, base + 0xE0);

    u8* t = base + 0xF8;
    *(s32*)(t + 0x40) = 0;
    *(s32*)(t + 0x44) = 0;
    *(s32*)(t + 0x48) = 0;
    *(s32*)(t + 0x4C) = 0;
    // Inlined array-constructor zero fill of t+0x50 .. t+0x80 (unrolled by the compiler).
    for (u8* p = t + 0x50; p < t + 0x80; p += 4) *(s32*)p = 0;

    *(s32*)(t + 0x0) = 0x504E5030;  // "PNP0"
    *(s32*)(t + 0x4) = 2;
    *(s32*)(t + 0x8) = 4;
    *(s32*)(t + 0xC) = 0;
    u8* e = t;
    for (int i = 0; i < 2; i++) {
        *(s32*)(e + 0x10) = 0;
        *(s32*)(e + 0x14) = 0;
        *(s32*)(e + 0x18) = 0;
        *(s32*)(e + 0x1C) = 0;
        *(s32*)(e + 0x20) = 0;
        *(s32*)(e + 0x24) = 0;
        e += 0x18;
    }
    u8* c = t;
    for (u32 i = 0; i < (u32)*(s32*)(t + 0x8); i++) {
        *(s32*)(c + 0x40) = 0;
        *(s32*)(c + 0x44) = 0;
        *(s32*)(c + 0x48) = 0;
        *(s32*)(c + 0x4C) = 0;
        c += 0x10;
    }
    __register_global_object(base + 0x20C, (void (*)(void*))fn_80108FB4, base + 0x200);
}

}  // extern "C"
