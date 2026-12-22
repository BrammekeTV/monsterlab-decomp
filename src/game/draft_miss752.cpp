// Misc game functions in 0x8006xxxx-0x800Cxxxx (object cleanup, camera setup, rail/ledge helpers).
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

typedef s32  (*VirtPtrFn)(u8*, u8*);

extern "C" {

// 0x800C2628
// Tail call: virtual slot 0x20 of the vtable at a+0xC, called with (a, b's +0x9C node's +8 value or NULL).
s32 TrackPieceGroups_ContainsPiece(u8* a, u8* b) {
    u8* n = *(u8**)(b + 0x9C);
    u8* v;
    if (n != NULL) {
        v = *(u8**)(n + 0x8);
    } else {
        v = NULL;
    }
    return (*(VirtPtrFn*)(*(u8**)(a + 0xC) + 0x20))(a, v);
}

}  // extern "C"
