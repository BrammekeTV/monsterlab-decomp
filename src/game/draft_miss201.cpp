#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
void    BufferFree(void* p);                                            // 0x801D4980
void    CameraSetFov(void* camera, f32 fov);                            // 0x801D8ACC
void*   MemAllocDefault(u32 size);                                      // 0x801D4650
u8*     MonsterCtor(u8* m);

void    __construct_array(void* obj, void (*ctor)(void), void (*dtor)(void), s32 size, s32 count);
f64     fn_8033E8EC(f64 x);

void    PartInit(PartInstance* p);                                      // 0x8021D320
void    PartDestroy(PartInstance* p, s32 del);                          // 0x8021D374

extern u8  lbl_80388DC0[];      // 0x80388DC0 (vtable)

extern u8  gCamera[];      // 0x8047C640 (camera)

extern f32 lbl_805FD5E0;        // 0x805FD5E0
extern f32 lbl_805FD5E4;        // 0x805FD5E4
extern f32 lbl_805FD5E8;        // 0x805FD5E8
extern f32 lbl_805FD5EC;        // 0x805FD5EC

}

extern "C" {

// Writes the object's vtable and part array, then runs its virtual slot 0xC.
// 0x8020EAD4
u8* XNonInventoryMonster_Construct(u8* arg0) {
    MonsterCtor(arg0);
    *(void**)arg0 = lbl_80388DC0;
    __construct_array(arg0 + 0x4C, (void (*)(void))PartInit, (void (*)(void))PartDestroy, 0x30, 5);
    (*(void (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
    return arg0;
}

// Sets the camera FOV from a vertical distance-style value.
// 0x8006FB68
void fn_8006FB68(u8* p, f32 v) {
    f32 r = (f32)fn_8033E8EC((f64)(lbl_805FD5E0 / v));
    CameraSetFov(gCamera, lbl_805FD5E8 * (lbl_805FD5EC * (lbl_805FD5E4 * r)));
}

// Replaces the array in arg0 with a copy of arg1's entries (0xC8 bytes each).
// 0x801EBFBC
void fn_801EBFBC(u8* arg0, u8* arg1) {
    s32 n;

    if (*(s32*)(arg0 + 0) > 0) {
        *(s32*)(arg0 + 0) = 0;
        BufferFree(*(void**)(arg0 + 4));
        *(void**)(arg0 + 4) = NULL;
    }
    n = *(s32*)(arg1 + 0);
    *(s32*)(arg0 + 0) = n;
    *(void**)(arg0 + 4) = MemAllocDefault(n * 0xC8);
    memcpy(*(void**)(arg0 + 4), *(void**)(arg1 + 4), *(s32*)(arg0 + 0) * 0xC8);
}

}  // extern "C"
