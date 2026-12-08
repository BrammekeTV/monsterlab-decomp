#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

extern "C" {

void AttachedEffects_RemoveById(u8* p, s32 idx, u32 a, s32 immediate);

extern f32  lbl_80346C70[];                     // 0x80346C70 (float table)

// 0x801DC3A8
// Identity on a hash value.
u32 GetHash(u32 a0) {
    return a0;
}

}  // extern "C"
