#include "types.h"

// Prototypes copied from their existing definitions / other files.
extern "C" {

void Experiment_UpdateMeterBars(u8* obj);                                        // 0x80070FD8

extern f32 lbl_805FD5F0;           // 0x805FD5F0

}

extern "C" {

typedef void (*VoidFn1)(u8*);

typedef f32 (*F32Fn1)(u8*);

// 0x8006FC88
// Advances the two animation timers at +0x74 and +0x78 through the vtable at +4, runs Experiment_UpdateMeterBars,
// then adds the frame delta to the accumulator at +0x88. Slot 0x58 is the experiment's own update: the asm
// calls it with the frame delta still in f1 (the Robo-Evolver's RobotEvolution_UpdateGame counts its round timer with it).
typedef void (*VoidF32Fn1)(u8*, f32);
void ExperimentBase_Update(u8* arg0, f32 farg0) {
    (*(VoidF32Fn1*)(*(u8**)(arg0 + 0x4) + 0x58))(arg0, farg0);
    f32 d = (*(F32Fn1*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    *(f32*)(arg0 + 0x74) = *(f32*)(arg0 + 0x74) + d;
    *(f32*)(arg0 + 0x78) = *(f32*)(arg0 + 0x78) + lbl_805FD5F0;
    Experiment_UpdateMeterBars(arg0);
    *(f32*)(arg0 + 0x88) = *(f32*)(arg0 + 0x88) + farg0;
}

}  // extern "C"
