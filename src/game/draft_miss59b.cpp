#include "types.h"
#include "game/fp_convert.h"
#include <string.h>

// Callees and globals used by the functions below. Addresses in the comments.
extern "C" {

}

extern "C" {

// Sets the slot at +0x2CB0 to arg1 steps further, wrapped into 0..5 (with a skip over 3
// in the direction of the step), and derives the displayed index at +4 from it.
// 0x8011BCF8
void PartsBook_IncrementBodyPart(u8* arg0, s32 arg1) {
    s32 v = *(s32*)(arg0 + 0x2CB0) + arg1;
    s32 dir = (arg1 >= 0) ? 1 : -1;
    v = ((v % 6) + 6) % 6;
    if (v == 3) v += dir;
    *(s32*)(arg0 + 0x2CB0) = v;
    if (v == 5) {
        *(s32*)(arg0 + 0x4) = 1;
    } else if (v >= 3) {
        *(s32*)(arg0 + 0x4) = v + 1;
    } else {
        *(s32*)(arg0 + 0x4) = v + 2;
    }
    *(s32*)(arg0 + 0x25A0) = 0;
}

}  // extern "C"
