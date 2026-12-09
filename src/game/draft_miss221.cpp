// Small battle, debug-menu and UI-state helpers from the 0x800293C8-0x8004415C range
// (battle record reset, object teardown, fighter and part status pushes, toggle state).
#include "types.h"

extern "C" {

char* StrCopy(char* dst, const char* src);

u8* DebugActionMenu_Init(u8* p);              // 0x8003FB24

void* MemAllocCounted(s32 n);

u8* SelectionCallback_Init(u8* p, u8* arg1);     // 0x8020F3D4

extern u8 lbl_803584D4[];   // 0x803584D4 (vtable)

extern const char lbl_803584C0[];  // 0x803584C0 (string)

}

extern "C" {

// Debug menu callback: initialises the object, allocates a 0x9C-byte helper
// and stores it at +0x4C. Returns arg0.
// 0x8003F91C
u8* DebugMenuSelection_Init(u8* arg0, u8* arg1) {
    u8* var_r3;
    SelectionCallback_Init(arg0, arg1);
    *(void**)(arg0 + 0x4C) = NULL;
    *(void**)arg0 = lbl_803584D4;
    *(u8*)(arg0 + 0x50) = 0;
    var_r3 = (u8*)MemAllocCounted(0x9C);
    if (var_r3 != NULL) {
        var_r3 = DebugActionMenu_Init(var_r3);  // constructs in the new allocation
    }
    *(u8**)(arg0 + 0x4C) = var_r3;
    *(u8*)(arg0 + 0x5) = 1;
    StrCopy((char*)(arg0 + 0xC), lbl_803584C0);
    return arg0;
}

}  // extern "C"
