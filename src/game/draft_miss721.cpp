#include "types.h"

// Script callback prototypes (UIEvent_SendToAllScreens, SetPartSelected, TimedRumble, ...).
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8*     XNonInventoryMonster_Construct(u8* arg0);                   // 0x8020EAD4 (element ctor passed to __construct_array)
void    OwnedMonster_Delete(u8* p, s32 del);             // 0x8020EB44 (element dtor passed to __construct_array)
void    __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8
u8*     fn_80007A8C(u8* p, s32 del);             // 0x80007A8C (global object dtor)
void    fn_80052504(u8* p);                      // 0x80052504
u8*     SaveCtor(u8* s);                         // 0x80222228
u8*     LabConstruct(u8* a);               // 0x8021818C
void    fn_800D7F24(u8* p);                      // 0x800D7F24

void    __register_global_object(void* obj, void (*dtor)(void*), void* handle);

extern u8    gGame[];
extern u8    lbl_803C29D8[];                     // 12-byte float vector
extern u8    lbl_803B5390[];                     // global object handle
extern f32   lbl_805FC600;                       // float constant (0.0)
extern f32   lbl_805FC604;                       // float constant (1.0)

}

extern "C" {

// 0x80007814
// Init of the global game-state block gGame: clears the state words and the 256-entry
// table at +0x1C4, sets the global float vector, builds the two sub-object tables and
// registers the global object destructor.
void Game_InitState(void) {
    s32 i;
    u8* base = gGame + 0x5C8;

    *(u8*)(gGame + 0x13C) = 0;
    for (i = 0x140; i <= 0x1BC; i += 4) *(s32*)(gGame + i) = 0;
    *(f32*)(lbl_803C29D8 + 0) = lbl_805FC600;
    *(f32*)(lbl_803C29D8 + 4) = lbl_805FC604;
    *(f32*)(lbl_803C29D8 + 8) = lbl_805FC600;
    *(u8*)(gGame + 0x1C0) = 0;
    for (i = 0; i < 255; i++) *(s32*)(gGame + 0x1C4 + i * 4) = 0; // asm clears 255 entries (index u8-wrapped), the 256th is left alone

    for (u8* p = gGame + 0xA918; p < gGame + 0xAB48; p += 0x1C) fn_80052504(p);
    __construct_array(gGame + 0xAB98, (void (*)(void))XNonInventoryMonster_Construct, (void (*)(void*, s32))OwnedMonster_Delete, 0x13C, 0x14);
    SaveCtor(base + 0xBEA8);
    *(s32*)(base + 0xBE94) = 1;
    LabConstruct(gGame + 0xD570); // asm also passes base+0x10000 in r4 (ignored by callee)
    fn_800D7F24(gGame + 0xD5F0);
    __register_global_object(gGame, (void (*)(void*))fn_80007A8C, lbl_803B5390);
}

}  // extern "C"
