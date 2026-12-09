// Engine functions 0x801C: ray/box test, sphere-vs-frustum flag, entry lookup, hook jump.
#include "types.h"

extern "C" {

}

extern "C++" {

extern void* lbl_805FB898;  // 0x805FB898 (hook function pointer, may be null)

}

extern "C" {

// 0x801DFE7C
// Calls the hook stored in lbl_805FB898 (if any), forwarding the caller's arguments.
void fn_801DFE7C(s32 a) {
    if (lbl_805FB898 != NULL) {
        ((void (*)(s32))lbl_805FB898)(a);
    }
}

}  // extern "C"
