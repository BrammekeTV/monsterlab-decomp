#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern u8 lbl_805FB1A0;
extern u8 gSpecialCameraSlerping;
}

extern "C" {

// 0x800DD85C
// For states 5..8: sets the state field at +0x8 for 6 and 7, then raises both global flags.
void GameCamera_StartSpecialMode(u8* arg0, s32 arg1) {
    if (arg1 <= 4 || arg1 >= 9) {
        return;
    }
    if (arg1 == 6) {
        *(s32*)(arg0 + 0x8) = 3;
    } else if (arg1 == 7) {
        *(s32*)(arg0 + 0x8) = 4;
    }
    gSpecialCameraSlerping = 1;
    lbl_805FB1A0 = 1;
}

}  // extern "C"
