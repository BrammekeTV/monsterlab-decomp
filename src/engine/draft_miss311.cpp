// Drafts miss311: script-function thunks, tween step, effect-list helpers.
#include "types.h"

extern "C" {
void* MemAllocDefault(u32 size);                               // 0x801D4650

void  fn_8025C650(void* a, u8* b);                             // 0x8025C650
void  fn_8025B780(void* a, u8* b);                             // 0x8025B780

extern u8   lbl_805FBA9C;       // 0x805FBA9C (platform/mode, 2 = alternate)

// 0x801FCDB4
// Tail call into the platform-specific variant (mode 2 = alternate).
void fn_801FCDB4(void* a, u8* b) {
    if (lbl_805FBA9C == 2) {
        fn_8025C650(a, b);
    } else {
        fn_8025B780(a, b);
    }
}

// 0x801E47D8
// Allocates the two pool buffers (0x1400 and 0xB200 bytes) and clears the first byte of every
// 0x164-byte slot in the 8 records (0xB20 bytes each) of the second buffer.
void AsyncFile_InitPools(void* pool) {
    u8* arg0 = (u8*)pool;
    *(void**)(arg0 + 0x4) = MemAllocDefault(0x1400);
    *(void**)(arg0 + 0x0) = MemAllocDefault(0xB200);
    *(void**)(arg0 + 0x1C) = *(void**)(arg0 + 0x4);
    *(s32*)(arg0 + 0x18) = 0x80;
    *(s32*)(arg0 + 0x14) = -1;
    *(s32*)(arg0 + 0x10) = -1;
    *(s32*)(arg0 + 0xC) = 0;
    s32 off = 0;
    for (s32 i = 0; i < 8; i++) {
        u8* rec = *(u8**)(arg0 + 0x0) + off;
        rec[0x0] = 0;
        rec[0x164] = 0;
        rec[0x2C8] = 0;
        rec[0x42C] = 0;
        rec[0x590] = 0;
        rec[0x6F4] = 0;
        rec[0x858] = 0;
        rec[0x9BC] = 0;
        off += 0xB20;
    }
    *(s32*)(arg0 + 0x20) = 0;
}

}  // extern "C"
