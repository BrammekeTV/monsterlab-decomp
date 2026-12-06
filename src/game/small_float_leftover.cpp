// Three small functions the PowerPC leaves with a float in f1 that is not a result: the value was
// only on its way into a field. They are reached through vtables, by callers that take nothing
// back. Written as `f32` functions (what the instruction-by-instruction translation made of them)
// each call left its result on the x87 stack of the Win32 build, since a `void` call site never
// pops it; after eight such calls every float result in the game turns into NaN.
// Originals: 0x80020040 (auto_03_8001FCA8_text.s), 0x80085464 (auto_03_80084E94_text.s),
// 0x800DE49C (auto_03_800DB9A4_text.s).
#include "types.h"

extern f32 lbl_805FC8B8;   // 0x805FC8B8
extern f32 lbl_805FC8BC;   // 0x805FC8BC
extern f32 lbl_805FD8D0;   // 0x805FD8D0
extern f32 lbl_805FE70C;   // 0x805FE70C

// 0x80020040
// Input event stage (CAbstractInputEventStage, vtable slot 8 of every stage class): back to the
// start. Clears the progress pair at +0x0 / +0x4, the state at +0x8 and +0x3C, and sets the two
// time limits at +0x40 / +0x44.
extern "C" void InputStage_Restart(u8* stage) {
    f32 zero = lbl_805FC8BC;
    *(f32*)(stage + 0x40) = zero;
    *(f32*)(stage + 0x44) = lbl_805FC8B8;
    *(u32*)(stage + 0x3C) = 0;
    *(f32*)(stage + 0x0) = zero;
    *(f32*)(stage + 0x4) = zero;
    *(u32*)(stage + 0x8) = 0;
}

// 0x80085464
// "BTPU_Freeze" power-up, vtable slot 0xC (the per-frame update the other power-ups take as
// (this, dt); this one reads no dt). While the owner's target (+0x4 -> +0x29C) has its flag at
// +0x270 set, adds this power-up's amount (+0x10) to the target's value at +0x26C and resets the
// field at +0xC.
extern "C" void BrainPowerUpEffectFreeze_Update(u8* self) {
    u8* target = *(u8**)(*(u8**)(self + 0x4) + 0x29C);
    if (*(u8*)(target + 0x270) == 0) return;
    f32 reset = lbl_805FD8D0;
    *(f32*)(target + 0x26C) = *(f32*)(self + 0x10) + *(f32*)(target + 0x26C);
    *(f32*)(self + 0xC) = reset;
}

// 0x800DE49C
// Camera object, vtable slot 0xA8: sets the amount at +0x14, at most lbl_805FE70C.
extern "C" void fn_800DE49C(u8* cam, f32 amount) {
    f32 limit = lbl_805FE70C;
    if (!(amount < limit)) amount = limit;
    *(f32*)(cam + 0x14) = amount;
}
