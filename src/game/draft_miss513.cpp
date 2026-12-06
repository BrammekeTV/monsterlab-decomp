#include "types.h"
#include "game/fp_convert.h"

// Globals defined in C++ files (C++ linkage).
extern "C++" void* gEventMgr;   // 0x805FB6C8 (ai_states.cpp)

extern "C" {

s32    RaySceneTest(void* ray);                                       // 0x80070458
void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void   BrazierWand_PlaceAtScreenPoint(u8* p, f32 fa, f32 fb); // 0x8008C41C

void*  fn_800C0BA4(void* p, s32 del);                                 // 0x800C0BA4 (element dtor, returns this)
void   fn_800C5F50(u8* p);                                            // 0x800C5F50

void   operator_delete(void* p);                                      // 0x801D426C
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d); // 0x801BA190

// Data
extern u8  lbl_8035FD14[];        // 0x8035FD14 (vtable)
extern f32 lbl_80346428[];        // 0x80346428 (float divisor table)

}

extern "C" {

typedef u8* (*GetFn)(u8*);
typedef void (*DtorFn)(u8*, s32);

// 0x8008C148
// Stores two float args (as ints) at +0x364/+0x368 and forwards them to BrazierWand_PlaceAtScreenPoint.
s32 BrazierWand_SetScreenPoint(u8* arg0, f32 farg0, f32 farg1) {
    s32 x = (s32)farg0;
    s32 y = (s32)farg1;
    *(s32*)(arg0 + 0x364) = x;
    *(s32*)(arg0 + 0x368) = y;
    // r4 carries the 0x43300000 float-convert high word left over from the conversion.
    BrazierWand_PlaceAtScreenPoint(arg0, (f32)x, (f32)y);
    return 1;
}

// 0x8009DA24
// Divides the float at +0xB0 of the sub-object returned by virtual slot 0x10 by a table entry.
void fn_8009DA24(u8* arg0) {
    u8* sub = (*(GetFn*)(*(u8**)arg0 + 0x10))(arg0);
    if (sub != NULL) {
        *(f32*)(sub + 0xB0) = *(f32*)(sub + 0xB0) / lbl_80346428[RaySceneTest(sub)];
    }
    fn_800C5F50(arg0);
}

// 0x800BFA58
// Deleting destructor: destroys the 4-element array at +0x14 (0x48-byte elements), frees if del > 0.
u8* fn_800BFA58(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        __destroy_arr(arg0 + 0x14, (void (*)(void*, s32))fn_800C0BA4, 0x48u, 4u);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800DBC64
// Deleting destructor: sets the vtable to lbl_8035FD14, calls its slot 0x90 with (this, del), frees if del > 0.
u8* fn_800DBC64(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = lbl_8035FD14;
        (*(DtorFn*)(lbl_8035FD14 + 0x90))(arg0, arg1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8008BA14
// Bumps the counter at +0x4CC, clears the flag at +0x264 when set, then sends an event to gEventMgr
// (tail call) if the state at +0x35C is 0x32.
void fn_8008BA14(u8* arg0) {
    s32 flag;
    s32 ok;

    *(s32*)(arg0 + 0x4CC) = *(s32*)(arg0 + 0x4CC) + 1;
    flag = *(s32*)(arg0 + 0x264);
    if (flag == 1) {
        *(s32*)(arg0 + 0x264) = 0;
    }
    ok = (*(s32*)(arg0 + 0x35C) == 0x32);
    if (ok == 0) {
        return;
    }
    EventSend(gEventMgr, arg0, NULL, 0x4C3FEC1Cu, 0, 0, 1, 0);
}

}  // extern "C"
