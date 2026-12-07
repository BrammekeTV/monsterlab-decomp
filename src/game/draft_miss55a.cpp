// Game code from the m2c draft batch miss55 (verified against the asm).
// Functions: script registration, base-class constructors, tree lookup, small helpers.
#include "types.h"

extern "C" {
s32  RegisterScriptFunc(const char* name, s32 type, void* fn);  // 0x801DC91C

s32  CheckBugSound(void);
void ResetCounter(void);

}

extern u8  lbl_80357504[];       // script name "CheckBugSound"
extern u8  lbl_80357514[];       // script name "ResetCounter"

extern u8  gGrowJuiceTentacleVtable[];       // object vtable

extern f32 lbl_805FB168;         // mutable float global

extern "C" {

// 0x801DA788
u8* fn_801DA788(u8* arg0, s32 arg1) {
    return *(u8**)(*(u8**)(arg0 + 0x58) + arg1 * 4);
}

// 0x8002917C
s32 RegisterBugCatchingScriptFuncs(void) {
    RegisterScriptFunc((const char*)lbl_80357504, 0x1D, (void*)CheckBugSound);
    return RegisterScriptFunc((const char*)lbl_80357514, 0x4E, (void*)ResetCounter);
}

}  // extern "C"
