// Ctors and state setters, list walkers and small helpers in 0x800ADxxx-0x800CDxxx.
#include "types.h"

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

void fn_801B6F34(u8* p);                           // 0x801B6F34

void  Stitching_Tile_RemoveItem(u8* p, u8* item);                     // 0x800C9500
void  fn_800C69DC(u8* obj);                             // 0x800C69DC

}

extern u8  lbl_8035EC08[];          // 0x8035EC08 (vtable)

extern "C" {

// 0x800BF18C
// Sets the flag at +0x290, places the sub-object at (0, 0, -100) and sets its flag bits
// (0x1000C000), then returns fn_801B6F34(obj).
s32 MysticBrewProjectile_Hide(u8* arg0) {
    *(s32*)(arg0 + 0x290) = 1;
    u8* sub = *(u8**)(arg0 + 0x4);
    *(f32*)(sub + 0x0) = 0.0f;
    *(f32*)(sub + 0x4) = 0.0f;
    *(f32*)(sub + 0x8) = -100.0f;
    sub = *(u8**)(arg0 + 0x4);
    *(u32*)(sub + 0x20) |= 0x1000C000u;
    fn_801B6F34(arg0); return 0;  // r3 is left over from the callee
}

// 0x800BF654
// Ctor: base ctor, then vtable and two 50.0 slots at +0x264 and +0x268.
void* Entity_MysticBrewVortex_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = lbl_8035EC08;
    *(f32*)(p + 0x264) = 50.0f;
    *(f32*)(p + 0x268) = 50.0f;
    return arg0;
}

// 0x800C72C4
// If the item at +0x8 is set, clears it, passes it with this object to Stitching_Tile_RemoveItem, sets
// the flag at +0x10, places the sub-object at (sub+0xC8, sub+0xCC - 100, sub+0xD0) and sets
// its flag bits (0x1000C000). Then calls fn_800C69DC if the mode at +0xC is 2.
void fn_800C72C4(u8* arg0, u8* arg1) {  // arg1 is passed by callers but unused by the asm
    u8* item = *(u8**)(arg0 + 0x8);
    if (item != NULL) {
        *(u8**)(arg0 + 0x8) = NULL;
        Stitching_Tile_RemoveItem(item, arg0);
        *(s32*)(arg0 + 0x10) = 1;
        u8* sub = *(u8**)(arg0 + 0x4);
        f32 x = *(f32*)(sub + 0xC8) + 0.0f;
        f32 y = *(f32*)(sub + 0xCC) + -100.0f;
        f32 z = *(f32*)(sub + 0xD0) + 0.0f;
        u8* inner = *(u8**)(sub + 0x4);
        *(f32*)(inner + 0x0) = x;
        *(f32*)(inner + 0x4) = y;
        *(f32*)(inner + 0x8) = z;
        inner = *(u8**)(sub + 0x4);
        *(u32*)(inner + 0x20) |= 0x1000C000u;
        if (*(s32*)(arg0 + 0xC) == 2) {
            fn_800C69DC(*(u8**)(arg0 + 0x4));
        }
    }
}

}
