// Small tail-call wrappers that the draft pipeline skipped (jump-through / forwarding stubs).
#include <stdarg.h>
#include <stdio.h>
#include "types.h"
#include "revolution.h"

extern u8* gSgMem;     // 0x805FB608 (global object pointer)

extern "C" {

}

extern "C" {

// 0x8017385C
// Clears +0x60 of the record, then tail-calls the free function at +4 of the heap object (gSgMem).
void fn_8017385C(void* p) {
    *(s32*)((u8*)p + 0x60) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

}
