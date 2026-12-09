#include "types.h"

extern "C" {

extern f32 lbl_805FB168;
extern f32 lbl_805FDEB4;
extern f32 lbl_805FDEB8;

}

extern "C" {

// 0x800A7960
// Writes lbl_805FDEB4 + lbl_805FDEB8 * lbl_805FB168 to the float at the fourth argument.
s32 fn_800A7960(void* a0, void* a1, void* a2, f32* out) {
    *out = lbl_805FDEB4 + lbl_805FDEB8 * lbl_805FB168;
    return 0;
}

}  // extern "C"
