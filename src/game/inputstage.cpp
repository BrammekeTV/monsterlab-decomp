#include "types.h"
#include "game/part.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void InputSource_Update(u8* p);           // 0x8001FCA8 (input source update, result stored at +4)

extern f32 lbl_805FC8C8;          // 0x805FC8C8 (0.0f)

extern f32 lbl_805FC8CC;          // 0x805FC8CC (1.0f)

extern u8 lbl_805FC8D0[];          // 0x805FC8D0 (0.15f)

void* InputStageAnalog_Init(void* a0);                            // 0x80020590

void* InputStageReleaseAll_Init(void* a0);                            // 0x80020480

void* InputStagePressAll_Init(void* a0);                            // 0x80020758

void* InputStageAlternate_Init(void* a0);                            // 0x80020864

void* InputStageAny_Init(void* a0);                            // 0x8002104C

void* InputStageAnyRelease_Init(void* a0);                            // 0x8002112C

void* InputStageAnyPress_Init(void* a0);                            // 0x80021240

void* InputStageRotateA_Init(void* a0);                            // 0x80020A04

void* InputStageRotateB_Init(void* a0);                            // 0x80020D28

void* InputStageToggle_Init(void* a0);                            // 0x80021354
}

extern f32 lbl_805FC8BC;

extern u8 gCAbstractInputEventStageVtable[];

// 0x800202EC
extern "C" void InputStage_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8BC;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
}

// 0x800202FC
extern "C" void InputStage_Init(u8* a3) { *(void**)(a3 + 0x4C) = gCAbstractInputEventStageVtable; }

// Value in [low +0x40, high +0x44] comes back unchanged, anything else (or NaN) gives the constant.
// 0x8002030C
extern "C" f32 InputStage_FilterRange(u8* a3, f32 f1) {
    if (!(f1 >= *(f32*)(a3 + 0x40))) return lbl_805FC8BC;
    if (f1 <= *(f32*)(a3 + 0x44)) return f1;
    return lbl_805FC8BC;
}

extern "C" {
// 0x80020334
// Runs the per-type update on every object in the list (count at +0, object pointers at +0x10):
// the object's type (+0x48, 0..9) selects one of ten handlers.
void InputStageList_Construct(u8* list) {
    for (s32 i = 0; i < *(s32*)list; i++) {
        u8* obj = *(u8**)(list + 0x10 + i * 4);
        if (obj == NULL) continue;
        switch (*(u32*)(obj + 0x48)) {
        case 0: InputStageAnalog_Init(obj); break;
        case 1: InputStageReleaseAll_Init(obj); break;
        case 2: InputStagePressAll_Init(obj); break;
        case 3: InputStageAlternate_Init(obj); break;
        case 4: InputStageAny_Init(obj); break;
        case 5: InputStageAnyRelease_Init(obj); break;
        case 6: InputStageAnyPress_Init(obj); break;
        case 7: InputStageRotateA_Init(obj); break;
        case 8: InputStageRotateB_Init(obj); break;
        case 9: InputStageToggle_Init(obj); break;
        default: break;
        }
    }
}

// 0x800204D0
// Product of all sources (count at +8, 12-byte entries from +0xC); +4 = 1.0 on the frame the
// product becomes zero after being non-zero.
void InputStageReleaseAll_Update(u8* p) {
    *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8CC);
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        *(f32*)(p + 0x0) = *(f32*)(p + 0x0) * *(f32*)(p + 0x10 + i * 0xC);
    }
    f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
    if (zero == *(f32*)(p + 0x0) && zero != *(f32*)(p + 0x50)) {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
    } else {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8C8);
    }
    *(f32*)(p + 0x50) = *(f32*)(p + 0x0);
}

// 0x800205CC
// Product of all sources, then clamped/dead-zoned to the [+0x40, +0x44] magnitude range
// (+0x3C selects zeroing vs clamping); result copied to +4.
void InputStageAnalog_Update(u8* p) {
    *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8CC);
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        *(f32*)(p + 0x0) = *(f32*)(p + 0x0) * *(f32*)(p + 0x10 + i * 0xC);
    }
    f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
    if (zero != *(f32*)(p + 0x40) || zero != *(f32*)(p + 0x44)) {
        if (*(s32*)(p + 0x3C) != 0) {
            f32 v = *(f32*)(p + 0x0);
            if (v < zero) {
                if (v > -*(f32*)(p + 0x40)) *(f32*)(p + 0x0) = zero;
                if (*(f32*)(p + 0x0) < -*(f32*)(p + 0x44)) *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8C8);
            } else {
                if (v < *(f32*)(p + 0x40)) *(f32*)(p + 0x0) = zero;
                if (*(f32*)(p + 0x0) > *(f32*)(p + 0x44)) *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8C8);
            }
        } else {
            f32 v = *(f32*)(p + 0x0);
            if (v < zero) {
                f32 lo = -*(f32*)(p + 0x40);
                if (v > lo) *(f32*)(p + 0x0) = lo;
                lo = -*(f32*)(p + 0x44);
                if (*(f32*)(p + 0x0) < lo) *(f32*)(p + 0x0) = lo;
            } else {
                f32 hi = *(f32*)(p + 0x40);
                if (v < hi) *(f32*)(p + 0x0) = hi;
                hi = *(f32*)(p + 0x44);
                if (*(f32*)(p + 0x0) > hi) *(f32*)(p + 0x0) = hi;
            }
        }
    }
    *(f32*)(p + 0x4) = *(f32*)(p + 0x0);
}

// 0x800207A8
// Product of all sources; +4 = product on the frame it becomes non-zero (was zero before), else 0.
void InputStagePressAll_Update(u8* p) {
    *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8CC);
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        *(f32*)(p + 0x0) = *(f32*)(p + 0x0) * *(f32*)(p + 0x10 + i * 0xC);
    }
    f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
    f32 v = *(f32*)(p + 0x0);
    if (zero != v && zero == *(f32*)(p + 0x50)) {
        *(f32*)(p + 0x4) = v;
    } else {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8C8);
    }
    *(f32*)(p + 0x50) = *(f32*)(p + 0x0);
}

// 0x800208C0
// Two-button toggle: tracks which of two sources (+0xC, +0x18) was pressed first (+0x50, -1 = none);
// +4 reports the first one's value once the second is pressed while the first is released.
void InputStageAlternate_Update(u8* p) {
    u8 pressed[2] = {0, 0};
    InputSource_Update(p + 0xC);
    InputSource_Update(p + 0x18);
    f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
    if (zero != *(f32*)(p + 0x10) && zero == *(f32*)(p + 0x54)) pressed[0] = 1;
    zero = *(f32*)((u8*)&lbl_805FC8C8);
    if (zero != *(f32*)(p + 0x1C) && zero == *(f32*)(p + 0x58)) pressed[1] = 1;
    if (*(s32*)(p + 0x50) == -1) {
        if (*(f32*)(p + 0x10) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 0;
        } else if (*(f32*)(p + 0x1C) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 1;
        }
    } else {
        zero = *(f32*)((u8*)&lbl_805FC8C8);
        *(f32*)(p + 0x4) = zero;
        if (pressed[0] && pressed[1]) {
            *(f32*)(p + 0x54) = zero;
            *(s32*)(p + 0x50) = -1;
            *(f32*)(p + 0x58) = zero;
        } else {
            s32 cur = *(s32*)(p + 0x50);
            if (pressed[cur]) {
                s32 other = cur ^ 1;
                if (!pressed[other]) {
                    *(f32*)(p + 0x4) = *(f32*)(p + cur * 0xC + 0x10);
                    *(s32*)(p + 0x50) = other;
                }
            }
        }
    }
    *(f32*)(p + 0x54) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x58) = *(f32*)(p + 0x1C);
}

// 0x80020A64
// Four-direction sequence input (sources at +0xC, +0x18, +0x24, +0x30 with values +0x10, +0x1C,
// +0x28, +0x34; current direction in +0x50, -1 = none). A press of the next direction in the
// rotation (1->3, 3->0, 0->2, 2->1) emits +4 = 1.0 and arms the +0x54 timer; any other press
// resets. +0x5C counts steps.
void InputStageRotateA_Update(u8* p, f32 dt) {
    *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8CC);
    f32 t = *(f32*)(p + 0x54) - dt;
    *(f32*)(p + 0x54) = t;
    if (t <= *(f32*)((u8*)&lbl_805FC8C8)) {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8C8);
        *(f32*)(p + 0x54) = *(f32*)((u8*)&lbl_805FC8C8);
    }
    *(f32*)(p + 0x58) = *(f32*)(p + 0x58) + dt;
    InputSource_Update(p + 0xC);
    InputSource_Update(p + 0x18);
    InputSource_Update(p + 0x24);
    InputSource_Update(p + 0x30);
    if (*(s32*)(p + 0x50) == -1) {
        f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
        *(f32*)(p + 0x58) = zero;
        *(f32*)(p + 0x5C) = zero;
        if (InputStage_FilterRange(p, *(f32*)(p + 0x10)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 0;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x1C)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 1;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x28)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 2;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x34)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 3;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
        }
    } else {
        if (InputStage_FilterRange(p, *(f32*)(p + 0x34)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 1) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 3;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x10)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 3) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 0;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x28)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 0) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 2;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x1C)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 2) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 1;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
        }
    }
}

// 0x80020D88
// Same as InputStageRotateA_Update with the opposite rotation (0->3, 2->0, 1->2, 3->1).
void InputStageRotateB_Update(u8* p, f32 dt) {
    *(f32*)(p + 0x0) = *(f32*)((u8*)&lbl_805FC8CC);
    f32 t = *(f32*)(p + 0x54) - dt;
    *(f32*)(p + 0x54) = t;
    if (t <= *(f32*)((u8*)&lbl_805FC8C8)) {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8C8);
        *(f32*)(p + 0x54) = *(f32*)((u8*)&lbl_805FC8C8);
    }
    *(f32*)(p + 0x58) = *(f32*)(p + 0x58) + dt;
    InputSource_Update(p + 0xC);
    InputSource_Update(p + 0x18);
    InputSource_Update(p + 0x24);
    InputSource_Update(p + 0x30);
    if (*(s32*)(p + 0x50) == -1) {
        f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
        *(f32*)(p + 0x58) = zero;
        *(f32*)(p + 0x5C) = zero;
        if (InputStage_FilterRange(p, *(f32*)(p + 0x10)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 0;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x1C)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 1;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x28)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 2;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x34)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            *(s32*)(p + 0x50) = 3;
            *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
        }
    } else {
        if (InputStage_FilterRange(p, *(f32*)(p + 0x34)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 0) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 3;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x10)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 2) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 0;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x28)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 1) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 2;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
            return;
        }
        if (InputStage_FilterRange(p, *(f32*)(p + 0x1C)) > *(f32*)((u8*)&lbl_805FC8C8)) {
            if (*(s32*)(p + 0x50) == 3) {
                *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
                *(f32*)(p + 0x54) = *(f32*)lbl_805FC8D0;
                *(s32*)(p + 0x50) = 1;
                *(f32*)(p + 0x5C) = *(f32*)(p + 0x5C) + *(f32*)((u8*)&lbl_805FC8CC);
                return;
            }
            *(s32*)(p + 0x50) = -1;
        }
    }
}

// 0x80021088
// Sum of all sources; +4 = 1.0 if the sum is positive, else 0.0.
void InputStageAny_Update(u8* p) {
    f32 sum = *(f32*)((u8*)&lbl_805FC8C8);
    *(f32*)(p + 0x4) = sum;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        sum += *(f32*)(p + 0x10 + i * 0xC);
    }
    if (sum > *(f32*)((u8*)&lbl_805FC8C8)) {
        *(f32*)(p + 0x4) = *(f32*)((u8*)&lbl_805FC8CC);
    }
}

// 0x80021188
// Edge detect over all sources: +4 = 1.0 if any source went from positive (previous values at
// +0x50 + i*4) to exactly zero this frame; previous values are updated.
void InputStageAnyRelease_Update(u8* p) {
    f32 zero = *(f32*)((u8*)&lbl_805FC8C8);
    f32 one = *(f32*)((u8*)&lbl_805FC8CC);
    *(f32*)(p + 0x4) = zero;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        if (*(f32*)(p + 0x50 + i * 4) > zero && zero == *(f32*)(p + 0x10 + i * 0xC)) {
            *(f32*)(p + 0x4) = one;
        }
        *(f32*)(p + 0x50 + i * 4) = *(f32*)(p + 0x10 + i * 0xC);
    }
}
}

extern u8 lbl_805FC8D4[];

// 0x800204BC
extern "C" void InputStageReleaseAll_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x50) = t0;
}

// 0x80020794
extern "C" void InputStagePressAll_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x50) = t0;
}

// 0x800208A0
extern "C" void InputStageAlternate_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(s32*)(a3 + 0x50) = -1;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x54) = t0;
    *(f32*)(a3 + 0x58) = t0;
}

// 0x80020A40
extern "C" void InputStageRotateA_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(s32*)(a3 + 0x50) = -1;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x54) = t0;
    *(f32*)(a3 + 0x58) = t0;
    *(f32*)(a3 + 0x5c) = t0;
}

// 0x80020D64
extern "C" void InputStageRotateB_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(s32*)(a3 + 0x50) = -1;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x54) = t0;
    *(f32*)(a3 + 0x58) = t0;
    *(f32*)(a3 + 0x5c) = t0;
}

// 0x80021168
extern "C" void InputStageAnyRelease_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x5c) = t0;
    *(f32*)(a3 + 0x58) = t0;
    *(f32*)(a3 + 0x54) = t0;
    *(f32*)(a3 + 0x50) = t0;
}

// 0x8002127C
extern "C" void InputStageAnyPress_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x5c) = t0;
    *(f32*)(a3 + 0x58) = t0;
    *(f32*)(a3 + 0x54) = t0;
    *(f32*)(a3 + 0x50) = t0;
}

extern "C" {
// 0x8002129C
// Updates every input source in the set; flag at +4 becomes 1 when one went from 0 to positive.
void InputStageAnyPress_Update(u8* p) {
    f32 zero = lbl_805FC8C8;
    f32 one = lbl_805FC8CC;
    *(f32*)(p + 0x4) = zero;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        if (zero == *(f32*)(p + 0x50 + i * 4) && *(f32*)(p + 0x10 + i * 0xC) > zero) {
            *(f32*)(p + 0x4) = one;
        }
        *(f32*)(p + 0x50 + i * 4) = *(f32*)(p + 0x10 + i * 0xC);
    }
}
}

// 0x80021390
extern "C" void InputStageToggle_ClearOutput(u8* a3) {
    f32 t0 = lbl_805FC8C8;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x0) = t0;
    *(f32*)(a3 + 0x50) = t0;
}

extern "C" {
// 0x800213A4
// Updates every input source; +0 is the product of their values, +4 toggles on a rising edge.
void InputStageToggle_Update(u8* p) {
    *(f32*)(p + 0x0) = lbl_805FC8CC;
    for (s32 i = 0; i < *(s32*)(p + 0x8); i++) {
        InputSource_Update(p + 0xC + i * 0xC);
        *(f32*)(p + 0x0) = *(f32*)(p + 0x0) * *(f32*)(p + 0x10 + i * 0xC);
    }
    f32 zero = lbl_805FC8C8;
    if (zero != *(f32*)(p + 0x0) && zero == *(f32*)(p + 0x50)) {
        if (zero == *(f32*)(p + 0x4)) {
            *(f32*)(p + 0x4) = lbl_805FC8CC;
        } else {
            *(f32*)(p + 0x4) = zero;
        }
    }
    *(f32*)(p + 0x50) = *(f32*)(p + 0x0);
}
}

// The next two functions are the same code at two addresses: with the divisor field at +0x58 equal to the
// first constant (zero) the result is that constant, otherwise (second constant * field +0x5C) / divisor.
// 0x8002146C
extern "C" f32 InputStageRotateB_GetRate(u8* a3) {
    f32 zero = lbl_805FC8C8;
    f32 div = *(f32*)(a3 + 0x58);
    if (zero == div) return zero;
    return (*(f32*)lbl_805FC8D4 * *(f32*)(a3 + 0x5C)) / div;
}

// 0x80021490
extern "C" f32 InputStageRotateA_GetRate(u8* a3) {
    f32 zero = lbl_805FC8C8;
    f32 div = *(f32*)(a3 + 0x58);
    if (zero == div) return zero;
    return (*(f32*)lbl_805FC8D4 * *(f32*)(a3 + 0x5C)) / div;
}
