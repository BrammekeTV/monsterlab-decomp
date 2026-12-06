// Small functions in 0x802200EC-0x8022E3E0 (battle object records, notice queue, debug hooks).
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"

// Debug hook globals (C++ linkage, like the other lbl_ globals). Null in retail builds.
extern void* lbl_805FBBD0;   // 0x805FBBD0 (allocator hook, called with r3 passed through)
extern void* lbl_805FBBD4;   // 0x805FBBD4 (finish hook, called with r3/r4 passed through)

extern "C" {
void  fn_8021F35C(u8* p);                     // 0x8021F35C

// 0x802200EC
// Clears the four 0x1004-byte slots starting at +0x5C, then the block at +0x406C.
void fn_802200EC(u8* arg0) {
    u8* slot = arg0 + 0x5C;
    for (s32 i = 0; i < 4; i++) {
        fn_8021F35C(slot);
        slot += 0x1004;
    }
    fn_8021F35C(arg0 + 0x406C);
}

// 0x802209D8
// Debug record allocator: forwards to the hook in lbl_805FBBD0, or returns NULL when none is set.
void* fn_802209D8(s32 kind) {
    if (lbl_805FBBD0 == nullptr) {
        return nullptr;
    }
    return ((void* (*)(s32))lbl_805FBBD0)(kind);
}

// 0x802209F4
// Debug record finish: forwards (data, len) to the hook in lbl_805FBBD4 when one is set.
void fn_802209F4(u8* data, s32 len) {
    if (lbl_805FBBD4 != nullptr) {
        ((void (*)(u8*, s32))lbl_805FBBD4)(data, len);
    }
}

}  // extern "C"
