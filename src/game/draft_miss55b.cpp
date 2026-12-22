// Ctors and state setters, list walkers and small helpers in 0x800ADxxx-0x800CDxxx.
#include "types.h"

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

void fn_801B6F34(u8* p);                           // 0x801B6F34

}

extern u8  gEntityMysticBrewVortexVtable[];          // 0x8035EC08 (vtable)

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
    *(u8**)(p + 0x0) = gEntityMysticBrewVortexVtable;
    *(f32*)(p + 0x264) = 50.0f;
    *(f32*)(p + 0x268) = 50.0f;
    return arg0;
}

}
