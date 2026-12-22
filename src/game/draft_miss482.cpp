// Small functions from the miss482 batch (0x800A..0x801F, mixed areas).
#include "types.h"

// Script callbacks (SetPropState, UpdateCombatHUD) come from the shared header with C linkage.
extern "C" {
#include "game/script_callbacks.h"
}

extern f32 lbl_805FDD08;            // 0x805FDD08 (float constant)

typedef f32 (*VFnObjRetF32)(u8*);

extern "C" {

}

extern "C" {

// 0x8009C134
// Counts the wrapped range [+0x70 .. +0x6C] (both must be >= 0), and if it exceeds +0xD0, returns
// whether +0xD8 is greater than the result of the object's vtable slot 0xD0 plus lbl_805FDD08.
s32 AstralTrack_ShouldDropPiece(u8* arg0, u8* arg1) {
    s32 t6 = *(s32*)(arg0 + 0x6C);
    s32 count;

    if (t6 >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 v = *(s32*)(arg0 + 0x70);
        if (v < t6) {
            v += *(s32*)(arg0 + 0x74);
        }
        count = (v - t6) + 1;
    } else {
        count = 0;
    }
    if (count > *(s32*)(arg0 + 0xD0)) {
        f32 ret = (*(VFnObjRetF32*)(*(u8**)arg1 + 0xD0))(arg1);
        return *(f32*)(arg0 + 0xD8) > (lbl_805FDD08 + ret);
    }
    return 0;
}

}  // extern "C"
