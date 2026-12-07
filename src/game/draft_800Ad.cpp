// Functions in 0x800A34xx-0x800A42xx (saw-blade prop family: init, anim states, spawn-slot setup).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

static const u32 kHashCastleSaw = 0x5AADD230u;       // "castle_saw"

extern "C" {

void  fn_8006FA44(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);            // 0x8006FA44

void  fn_800C2174(u8* a3, void* a4, s32 a5);                                  // 0x800C2174

extern u8   lbl_803C6BF0[];   // 0x803C6BF0 (block passed to fn_8006FA44)
extern u8   lbl_803C6C08[];   // 0x803C6C08 (three 8-byte pairs)
extern f32  lbl_803C6C2C[];   // 0x803C6C2C (3-float table)
extern u8   lbl_805F8B08[];   // 0x805F8B08 (symbol address used as value)
extern u8   lbl_805F8B0C[];   // 0x805F8B0C
extern u8   lbl_805F8B10[];   // 0x805F8B10

extern f32  lbl_805FDE40;     // 0x805FDE40
extern f32  lbl_805FDE50;     // 0x805FDE50

// 0x800A3418
// Sets the 3-float table to {a, b, a}, registers the saw hashes, and fills three pointer pairs.
void fn_800A3418(void) {
    f32 a = lbl_805FDE40;
    lbl_803C6C2C[0] = a;
    lbl_803C6C2C[1] = lbl_805FDE50;
    lbl_803C6C2C[2] = a;
    fn_8006FA44(lbl_803C6BF0, 0x27A7F2C6, 3, (s32)kHashCastleSaw, (s32)0x85AB5092u, (s32)0x8D4B9D04u);
    fn_800C2174(lbl_803C6C08, lbl_805F8B08, 1);
    fn_800C2174(lbl_803C6C08 + 0x8, lbl_805F8B0C, 1);
    fn_800C2174(lbl_803C6C08 + 0x10, lbl_805F8B10, 1);
}

}  // extern "C"
