// Input-binding helpers in 0x8002xxxx (remote input sequencing, axis/button combiners).
#include "types.h"

extern "C" {

extern u8 lbl_805FC8BC[];          // 0x805FC8BC (0.0f)

typedef void (*InputStepFn)(u8* step);

// 0x80020070
// Steps a sequence of input prompts (array of step objects at +0x10, count at +0). Advances to
// the next step when the current one finishes, wraps/resets when past the end.
void RemoteInputUpdate(u8* p, f32 dt) {
    f32 zero = *(f32*)lbl_805FC8BC;
    s32 count = *(s32*)(p + 0x0);
    if (count == 1) {
        *(f32*)(p + 0x38) = *(f32*)(p + 0x38) + dt;
        u8* step = *(u8**)(p + 0x10);
        (*(InputStepFn*)(*(u8**)(step + 0x4C) + 0xC))(step);
        step = *(u8**)(p + 0x10);
        f32 t = *(f32*)(p + 0x38);
        f32 tmin = *(f32*)(p + 0x3C);
        *(f32*)(p + 0xC) = *(f32*)(step + 0x4);
        if (t < tmin) {
            *(f32*)(p + 0xC) = zero;
        } else {
            f32 tmax = *(f32*)(p + 0x40);
            if (t > tmax && tmax > zero) {
                *(f32*)(p + 0x38) = zero;
                *(s32*)(p + 0x4) = 0;
                *(f32*)(p + 0xC) = zero;
                *(f32*)(p + 0x8) = zero;
                (*(InputStepFn*)(*(u8**)(step + 0x4C) + 0x10))(step);
            }
        }
        *(f32*)(p + 0x8) = *(f32*)(p + 0xC);
        return;
    }
    s32 idx = *(s32*)(p + 0x4);
    if (idx < count) {
        u8* step = *(u8**)(p + 0x10 + idx * 4);
        (*(InputStepFn*)(*(u8**)(step + 0x4C) + 0xC))(step);
        if (*(s32*)(p + 0x44) == 1) {
            *(f32*)(p + 0x38) = *(f32*)(p + 0x38) + dt;
        }
        if (*(s32*)(p + 0x44) == 0 && *(s32*)(p + 0x4) == 0 &&
            zero != *(f32*)(*(u8**)(p + 0x10) + 0x4) && zero == *(f32*)(p + 0x8)) {
            *(f32*)(p + 0x38) = zero;
            *(s32*)(p + 0x44) = 1;
            *(f32*)(p + 0x8) = *(f32*)(*(u8**)(p + 0x10) + 0x4);
        } else {
            idx = *(s32*)(p + 0x4);
            f32 cur = *(f32*)(*(u8**)(p + 0x10 + idx * 4) + 0x4);
            if (zero != cur) {
                *(f32*)(p + 0x8) = cur;
            } else if (zero == cur) {
                f32 prev = *(f32*)(p + 0x8);
                if (zero != prev) {
                    s32 n = *(s32*)(p + 0x0);
                    *(s32*)(p + 0x4) = idx + 1;
                    if (idx + 1 >= n) {
                        if (*(f32*)(p + 0x38) >= *(f32*)(p + 0x3C)) {
                            *(f32*)(p + 0xC) = prev;
                        }
                    }
                    idx = *(s32*)(p + 0x4);
                    if (idx < *(s32*)(p + 0x0)) {
                        step = *(u8**)(p + 0x10 + idx * 4);
                        (*(InputStepFn*)(*(u8**)(step + 0x4C) + 0x10))(step);
                    }
                    *(f32*)(p + 0x8) = zero;
                }
            }
        }
        f32 tmax = *(f32*)(p + 0x40);
        if (tmax > zero) {
            if (*(f32*)(p + 0x38) >= tmax) {
                *(f32*)(p + 0x38) = zero;
                *(s32*)(p + 0x44) = 0;
                *(s32*)(p + 0x4) = 0;
                *(f32*)(p + 0xC) = zero;
                *(f32*)(p + 0x8) = zero;
            }
        }
    } else {
        u8* step = *(u8**)(p + 0x10);
        (*(InputStepFn*)(*(u8**)(step + 0x4C) + 0x10))(step);
        *(s32*)(p + 0x44) = 0;
        *(s32*)(p + 0x4) = 0;
        *(f32*)(p + 0xC) = zero;
        RemoteInputUpdate(p, dt);
    }
}

}  // extern "C"
