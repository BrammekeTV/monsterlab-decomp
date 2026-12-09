// Missing functions batch 583: vector constant writers. Each one stores a constant
// (x, y, z) = (a, b, a) into a 12-byte global Vec3 at 0x803E6Axx / 0x803E6Bxx.
#include "types.h"
#include "engine/math.h"

extern "C" {

extern Vec3 lbl_803E6A68;                 // 0x803E6A68
extern Vec3 lbl_803E6A78;                 // 0x803E6A78
extern Vec3 lbl_803E6A88;                 // 0x803E6A88
extern Vec3 lbl_803E6A98;                 // 0x803E6A98
extern Vec3 lbl_803E6AA8;                 // 0x803E6AA8

extern Vec3 lbl_803E6AD8;                 // 0x803E6AD8

extern Vec3 lbl_803E6B60;                 // 0x803E6B60

extern f32 lbl_805FEC18;                  // 0x805FEC18 (float constant)
extern f32 lbl_805FEC1C;                  // 0x805FEC1C (float constant)
extern f32 lbl_805FEC50;                  // 0x805FEC50 (float constant)
extern f32 lbl_805FEC68;                  // 0x805FEC68 (float constant)
extern f32 lbl_805FEC70;                  // 0x805FEC70 (float constant)
extern f32 lbl_805FEC90;                  // 0x805FEC90 (float constant)
extern f32 lbl_805FEC98;                  // 0x805FEC98 (float constant)
extern f32 lbl_805FEC9C;                  // 0x805FEC9C (float constant)
extern f32 lbl_805FECA0;                  // 0x805FECA0 (float constant)
extern f32 lbl_805FECA4;                  // 0x805FECA4 (float constant)

extern f32 lbl_805FECBC;                  // 0x805FECBC (float constant)
extern f32 lbl_805FECC0;                  // 0x805FECC0 (float constant)

extern f32 lbl_805FED00;                  // 0x805FED00 (float constant)
extern f32 lbl_805FED04;                  // 0x805FED04 (float constant)

}

extern "C" {

// 0x8010B14C
void fn_8010B14C(void) {
    lbl_803E6A68.x = lbl_805FEC18;
    lbl_803E6A68.y = lbl_805FEC1C;
    lbl_803E6A68.z = lbl_805FEC18;
}

// 0x8010B48C
void fn_8010B48C(void) {
    lbl_803E6A78.x = lbl_805FEC50;
    lbl_803E6A78.y = lbl_805FEC68;
    lbl_803E6A78.z = lbl_805FEC50;
}

// 0x8010C730
void fn_8010C730(void) {
    lbl_803E6A88.x = lbl_805FEC70;
    lbl_803E6A88.y = lbl_805FEC90;
    lbl_803E6A88.z = lbl_805FEC70;
}

// 0x8010CCF8
void fn_8010CCF8(void) {
    lbl_803E6A98.x = lbl_805FEC9C;
    lbl_803E6A98.y = lbl_805FEC98;
    lbl_803E6A98.z = lbl_805FEC9C;
}

// 0x8010FA28
void fn_8010FA28(void) {
    lbl_803E6AA8.x = lbl_805FECA0;
    lbl_803E6AA8.y = lbl_805FECA4;
    lbl_803E6AA8.z = lbl_805FECA0;
}

// 0x80116BC8
void fn_80116BC8(void) {
    lbl_803E6AD8.x = lbl_805FECBC;
    lbl_803E6AD8.y = lbl_805FECC0;
    lbl_803E6AD8.z = lbl_805FECBC;
}

// 0x8011C440
void fn_8011C440(void) {
    lbl_803E6B60.x = lbl_805FED00;
    lbl_803E6B60.y = lbl_805FED04;
    lbl_803E6B60.z = lbl_805FED00;
}

}  // extern "C"
