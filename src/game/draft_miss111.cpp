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

}  // extern "C"
