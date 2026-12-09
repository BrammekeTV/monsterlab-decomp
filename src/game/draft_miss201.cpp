#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {

void    CameraSetFov(void* camera, f32 fov);                            // 0x801D8ACC

f64     fn_8033E8EC(f64 x);

extern u8  gCamera[];      // 0x8047C640 (camera)

extern f32 lbl_805FD5E0;        // 0x805FD5E0
extern f32 lbl_805FD5E4;        // 0x805FD5E4
extern f32 lbl_805FD5E8;        // 0x805FD5E8
extern f32 lbl_805FD5EC;        // 0x805FD5EC

}

extern "C" {

// Sets the camera FOV from a vertical distance-style value.
// 0x8006FB68
void fn_8006FB68(u8* p, f32 v) {
    f32 r = (f32)fn_8033E8EC((f64)(lbl_805FD5E0 / v));
    CameraSetFov(gCamera, lbl_805FD5E8 * (lbl_805FD5EC * (lbl_805FD5E4 * r)));
}

}  // extern "C"
