#include "types.h"

extern "C" {

}

extern "C" {

// 0x801DA798
void* fn_801DA798(void* p) {
    u8* obj = (u8*)p;
    u8* tbl = *(u8**)(obj + 0x5C);
    if (tbl == NULL) {
        return NULL;
    }
    return *(void**)(tbl + *(s32*)(obj + 0x50) * 4);
}

// 0x8019C6DC
// Component-wise scales the three vector slots of arg0 by the float triple arg1.
void Mtx33ScaleRows(u8* arg0, const f32* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * arg1[0];
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) * arg1[1];
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) * arg1[2];
}

}  // extern "C"
