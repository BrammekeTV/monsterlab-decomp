// Small functions from the draft batch miss521: deleting destructors, a per-object update wrapper,
// a few record lookups and float table fills, and registration of global objects.
#include "types.h"

extern "C" {

extern u32 lbl_805F8C78[]; // 0x805F8C78 (two record tags)
}

extern "C" {

// 0x800CD6E0
// Returns 1 when the object's record at +0x9C has the tag of either of the two global tags, else 0.
s32 fn_800CD6E0(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0x9C);
    u32 tag = (rec != NULL) ? *(u32*)(rec + 0x8) : 0U;
    if (lbl_805F8C78[0] == tag) {
        return 1;
    }
    if (lbl_805F8C78[1] == tag) {
        return 1;
    }
    return 0;
}

}  // extern "C"
