// Small functions batch (miss682): verified against asm.
#include "types.h"
#include <math.h>

extern "C" {

s32  TrackPieceGroups_ContainsPiece(s32 a, s32 b);            // 0x800C2628 (a = word at obj+0x60, b = node value)

extern f32 lbl_805FE390;

}

extern "C" {

// 0x800C2EE4
// Looks up the element at index 0x6C in the 0x78 array (range 0x70..0x70+0x74) and, if valid,
// passes its value through TrackPieceGroups_ContainsPiece; returns the byte at obj+0x26D after a virtual call.
s32 TrackRing_NeedsPiece(u8* arg0, u8* arg1) {   // r3 = lbz in the asm: the caller tests all of r3
    typedef void (*FnF32)(u8*, f32);
    s32 v = 0;
    s32 idx = *(s32*)(arg0 + 0x6C);

    if (idx >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 size = *(s32*)(arg0 + 0x74);
        s32 start = *(s32*)(arg0 + 0x70);
        s32 inRange = 0;
        u8* node = NULL;

        if (idx < size) {
            if (start < idx) {
                start += size;
            }
            inRange = (idx <= start);
        }
        if (inRange) {
            node = *(u8**)(arg0 + 0x78) + idx * 4;
        }
        *(u8**)(arg0 + 0x7C) = node;
        if (node != NULL) {
            v = *(s32*)node;
        }
    }
    if (TrackPieceGroups_ContainsPiece(*(s32*)(arg0 + 0x60), v) != 0) {
        return 0;
    }
    (*(FnF32*)(*(u8**)arg1 + 0xC4))(arg1, lbl_805FE390);
    return *(u8*)(arg1 + 0x26D);
}

}  // extern "C"
