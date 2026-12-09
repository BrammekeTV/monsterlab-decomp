#include "types.h"

extern "C" {

void fn_8017493C(void* p);
void UpperBodyAnims_ClearSlot(u8* p);
void* EventPost(s32 id, void* sender);
void BufferFree(void* p);

// 0x801ACB98
// Clears the count at +0x0 and frees the buffer at +0x4 if present.
void fn_801ACB98(u8* arg0) {
    if (*(s32*)(arg0 + 0x0) != 0) {
        *(s32*)(arg0 + 0x0) = 0;
    }
    if (*(void**)(arg0 + 0x4) != NULL) {
        BufferFree(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
}

// 0x801AC7F0
// Clears up to three 0x24-byte slots at arg0+4 (freeing their payload) and posts event 0x7C to arg1 unless its flag 0x04000000 is set.
void UpperBodyAnims_ClearAll(u8* arg0, u8* arg1) {
    s32 n = 0;
    u8* slot = arg0 + 0x4;
    while (n < 3 && ((u32)*(s32*)slot + 0x10000u) != 0xFFFFu) {
        u8* payload = *(u8**)(slot + 0x4);
        if (payload != NULL) {
            fn_8017493C(payload);
        }
        *(void**)(slot + 0x4) = NULL;
        *(s32*)(slot + 0x0) = -1;
        UpperBodyAnims_ClearSlot(slot);
        slot += 0x24;
        n++;
    }
    if (!(*(s32*)(*(u8**)(arg1 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x7C, arg1);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = -2;
        }
    }
}

}  // extern "C"
