#include "types.h"

// Prototypes copied from their existing definitions / other files.
extern "C" {

void fn_80070FD8(u8* obj);                                        // 0x80070FD8

extern f32 lbl_805FD5F0;           // 0x805FD5F0

}

extern "C" {

typedef void (*VoidFn1)(u8*);
typedef u8* (*PtrFn1)(u8*);
typedef f32 (*F32Fn1)(u8*);

// 0x8006FC88
// Advances the two animation timers at +0x74 and +0x78 through the vtable at +4, runs fn_80070FD8,
// then adds the frame delta to the accumulator at +0x88. Slot 0x58 is the experiment's own update: the asm
// calls it with the frame delta still in f1 (the Robo-Evolver's RobotEvolution_UpdateGame counts its round timer with it).
typedef void (*VoidF32Fn1)(u8*, f32);
void ExperimentBase_Update(u8* arg0, f32 farg0) {
    (*(VoidF32Fn1*)(*(u8**)(arg0 + 0x4) + 0x58))(arg0, farg0);
    f32 d = (*(F32Fn1*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    *(f32*)(arg0 + 0x74) = *(f32*)(arg0 + 0x74) + d;
    *(f32*)(arg0 + 0x78) = *(f32*)(arg0 + 0x78) + lbl_805FD5F0;
    fn_80070FD8(arg0);
    *(f32*)(arg0 + 0x88) = *(f32*)(arg0 + 0x88) + farg0;
}

// 0x800A5D2C
// Sets the two flag bytes at +0x264/+0x265, lets the vtable slot 0xC return a sub-object and flags
// bit 2 on it, flags bit 2 on the object at +4, sets +0x266 and flags 0x600000 in +0x15C.
void BuzzsawQuicksand_Activate(u8* arg0) {
    *(u8*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x265) = 1;
    if ((*(PtrFn1*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* sub = (*(PtrFn1*)(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(sub + 0x8) = *(s32*)(sub + 0x8) | 2;
    }
    u8* obj = *(u8**)(arg0 + 0x4);
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 2;
    *(u8*)(arg0 + 0x266) = 1;
    *(s32*)(arg0 + 0x15C) = *(s32*)(arg0 + 0x15C) | 0x600000;
}

}  // extern "C"
