// Prop and quest script callbacks, small math helpers and debug print helpers (0x800Exxxx, 0x801Dxxxx).
#include "types.h"
#include "game/node_ref.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*   Entity_GetName(u8* a3);                                          // 0x801B6E74
}

extern "C" {

// 0x801DDEDC
// Debug print helper: runs Entity_GetName on each non-null pointer argument.
void Print_v_E_E_i_f(void* a0, void* a1, s32 a2, f32 a3) {
    if (a0 != NULL) {
        Entity_GetName((u8*)a0);
    }
    if (a1 != NULL) {
        Entity_GetName((u8*)a1);
    }
}

}  // extern "C"
