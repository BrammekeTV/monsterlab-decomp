#include "types.h"

extern "C" {
u8* DistanceTrackRing_Delete(u8* p, s32 del);
void operator_delete(void* p);

extern f32 lbl_805FD0D8;
extern f32 lbl_805FD0DC;
extern f32 lbl_805FD0F0;
extern f32 lbl_805FD0F4;
extern f32 lbl_805FD0F8;
extern f32 lbl_805FD108;
extern f32 lbl_805FD110;
extern f32 lbl_805FD114;

extern f32 lbl_803C4EF0[4];
extern f32 lbl_803C4F00[4];
extern f32 lbl_803C4F10[4];
extern f32 lbl_803C4F20[4];

// 0x8003FB04
// Sets the vector at lbl_803C4EF0 to (c0, c1, c0).
void fn_8003FB04(void) {
    lbl_803C4EF0[0] = lbl_805FD0D8;
    lbl_803C4EF0[1] = lbl_805FD0DC;
    lbl_803C4EF0[2] = lbl_805FD0D8;
}

// 0x80040070
// Sets the vector at lbl_803C4F00 to (c0, c1, c0).
void fn_80040070(void) {
    lbl_803C4F00[0] = lbl_805FD0F0;
    lbl_803C4F00[1] = lbl_805FD0F4;
    lbl_803C4F00[2] = lbl_805FD0F0;
}

// 0x80040618
// Sets the vector at lbl_803C4F10 to (c0, c1, c0).
void fn_80040618(void) {
    lbl_803C4F10[0] = lbl_805FD0F8;
    lbl_803C4F10[1] = lbl_805FD108;
    lbl_803C4F10[2] = lbl_805FD0F8;
}

// 0x80040804
// Sets the vector at lbl_803C4F20 to (c0, c1, c0).
void fn_80040804(void) {
    lbl_803C4F20[0] = lbl_805FD110;
    lbl_803C4F20[1] = lbl_805FD114;
    lbl_803C4F20[2] = lbl_805FD110;
}

}  // extern "C"
