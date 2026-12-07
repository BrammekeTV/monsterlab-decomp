// Small functions batch (miss512): deleting destructors, init helpers, and a few record updaters.
#include "types.h"

extern "C" {

u8*   GameEntity_Delete(u8* p, s32 del);                              // 0x80062CE0

void  __construct_array(u8* obj, void (*cb)(void), s32 a, s32 b, s32 c);  // 0x8032F1E8
void  fn_800526D0(u8* p);                                       // 0x800526D0
void  fn_801467D4(void);                                        // 0x801467D4

u8*   DebugActionMenu_Delete(u8* p, s32 del);                             // 0x8003FB98 (deleting dtor)
u8*   SelectionCallback_Delete(u8* p, s32 del);                              // 0x8020F42C
void* memcpy(void* d, const void* s, unsigned long n);
void  operator_delete(void* p);                                 // 0x801D426C

extern u8  lbl_8035A3C8[];   // 0x8035A3C8 (vtable)

extern u8  lbl_803584D4[];   // 0x803584D4 (vtable)
extern u8  lbl_80478570[];   // 0x80478570

extern f32 lbl_805FFD98;     // 0x805FFD98

}

extern "C" {

// 0x8006D34C
// Deleting destructor: sets vtable, calls the virtual slot at +0x40 of the vtable (this = arg0),
// then base-dtor GameEntity_Delete on arg0, then frees if del > 0.
u8* Entity_Sensor_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = lbl_8035A3C8;
        ((void (*)(u8*))(*(void**)(lbl_8035A3C8 + 0x40)))(arg0);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801EE50C
// Copies up to arg2 elements of size arg3 from the buffer at arg0 (read cursor at +0xC, end at +0x8)
// into arg1, advances the cursor, and returns the number of elements copied.
s32 ReadCursor_Read(u8* arg0, u8* arg1, s32 arg2, u32 arg3) {
    s32 cursor;
    u32 count;
    u32 bytes;

    cursor = *(s32*)(arg0 + 0xC);
    count = (u32)(*(u32*)(arg0 + 0x8) - (u32)cursor) / arg3;
    if (arg2 < (s32)count) {
        count = (u32)arg2;
    }
    bytes = count * arg3;
    memcpy(arg1, *(u8**)(arg0 + 0x4) + cursor, bytes);
    *(s32*)(arg0 + 0xC) = cursor + (s32)bytes;
    return (s32)count;
}

// 0x801CD718
// Zeroes three float fields of the global block and sets up two pooled arrays with their callbacks.
void fn_801CD718(void) {
    *(f32*)(lbl_80478570 + 0x24) = lbl_805FFD98;
    *(f32*)(lbl_80478570 + 0x28) = lbl_805FFD98;
    *(f32*)(lbl_80478570 + 0x2C) = lbl_805FFD98;
    __construct_array(lbl_80478570 + 0x48, (void (*)(void))fn_800526D0, 0, 0x30, 0x100);
    __construct_array(lbl_80478570 + 0x3048, fn_801467D4, 0, 0x10, 0x100);
}

// 0x8003F994
// Deleting destructor: sets vtable, calls DebugActionMenu_Delete on the pointer at +0x4C, then base-dtor
// SelectionCallback_Delete, frees if del > 0.
u8* DebugMenuSelection_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = lbl_803584D4;
        DebugActionMenu_Delete(*(u8**)(arg0 + 0x4C), 1);
        SelectionCallback_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
