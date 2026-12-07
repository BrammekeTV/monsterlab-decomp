// Vector helpers (vec4 mul, min, max, to-int) and the per-slot float state handlers around
// 0x80162D70..0x801691E4 (accumulate / step / wait, used by the slot dispatcher).
#include "types.h"

extern "C++" f32 lbl_805FF390;      // 0x805FF390 (float constant)
extern "C++" f32 lbl_805FF394;      // 0x805FF394 (float constant)
extern "C++" f32 lbl_805FF3A0;      // 0x805FF3A0 (float constant)
extern "C++" f32 lbl_805FF3A4;      // 0x805FF3A4 (float constant)

extern "C++" f32 lbl_805FF500;      // 0x805FF500 (float constant)
extern "C++" f32 lbl_805FF504;      // 0x805FF504 (float constant)

extern "C" {

// 0x8015FD48
// out = (f32)v (signed int to float).
void fn_8015FD48(f32* out, s32 v) {
    *out = (f32)v;
}

// 0x80163010
// Slot step handler on slot[+0x18] (mirrored to slot[+0x1C]): same state machine as 0x80162D70.
void fn_80163010(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + *dt;
        *dt = lbl_805FF390;
        if (*(f32*)(slot + 0x18) >= lbl_805FF394) {
            *(f32*)(slot + 0x18) = lbl_805FF394;
            *state = 2;
        }
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x18);
        return;
    case 2:
        if (flag != 0) {
            *(f32*)(slot + 0x18) = lbl_805FF394;
            *(f32*)(slot + 0x1C) = lbl_805FF394;
            *state = 3;
        }
        *dt = lbl_805FF390;
        return;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - *dt;
        *(f32*)(slot + 0x1C) = *(f32*)(slot + 0x18);
        *dt = lbl_805FF390;
        if (*(f32*)(slot + 0x18) <= lbl_805FF390) {
            *state = 4;
        }
        return;
    }
}

// 0x8016344C
// Slot step handler on slot[+0x14], dt divided by slot[+0] (up) or slot[+4] (down).
void fn_8016344C(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) + (*dt / *(f32*)(slot + 0x0));
        *dt = lbl_805FF3A0;
        if (*(f32*)(slot + 0x14) >= lbl_805FF3A4) {
            *(f32*)(slot + 0x14) = lbl_805FF3A4;
            *state = 2;
        }
        return;
    case 2:
        *state = 3;
        return;
    case 3:
        *(f32*)(slot + 0x14) = *(f32*)(slot + 0x14) - (*dt / *(f32*)(slot + 0x4));
        *dt = lbl_805FF3A0;
        if (*(f32*)(slot + 0x14) <= lbl_805FF3A0) {
            *state = 4;
        }
        return;
    }
}

// 0x80166EEC
// Slot step handler on slot[+0x18], capped at slot[+0] (up) and stepping down to lbl_805FF500.
void fn_80166EEC(u8* mgr, u8* slot, s32* state, f32* dt, u32 flag) {
    switch (*state) {
    case 1:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) + *dt * lbl_805FF504;
        *dt = lbl_805FF500;
        if (*(f32*)(slot + 0x18) >= *(f32*)(slot + 0x0)) {
            *(f32*)(slot + 0x18) = *(f32*)(slot + 0x0);
            *state = 2;
        }
        return;
    case 2:
        if (flag != 0) {
            *state = 3;
            return;
        }
        *dt = lbl_805FF500;
        return;
    case 3:
        *(f32*)(slot + 0x18) = *(f32*)(slot + 0x18) - *dt * lbl_805FF504;
        *dt = lbl_805FF500;
        if (*(f32*)(slot + 0x18) <= lbl_805FF500) {
            *state = 4;
        }
        return;
    }
}

}  // extern "C"
