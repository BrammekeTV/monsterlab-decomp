// Small functions around 0x80027Axx-0x8008Axxx (batch miss691), verified against asm.
#include "types.h"

extern "C" {

u8*      fn_801B3308(void);
void     PtrArray_Remove(u8* p, u8* key);

void*    DebugRecord_Alloc(s32 kind);
s32      fn_80220A2C(void);
u32      Crc32_Buffer(u8* data, s32 len);

extern f32 lbl_805FD194;     // 0x805FD194 (0.0f)

}

extern "C" {

// 0x8004434C
// Per-frame state step: a latched flag at +0x45 returns the value at +0x46; otherwise
// a countdown at +0x4CC is advanced by farg0 and, when it runs out, a record is queued.
u8 PlayerChargeCallback_Poll(u8* arg0, f32 farg0) {
    if (*(u8*)(arg0 + 0x45) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        return *(u8*)(arg0 + 0x46);
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        f32 f2 = *(f32*)(arg0 + 0xDC);
        if (f2 > lbl_805FD194) {
            *(f32*)(arg0 + 0x50) = f2;
        }
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        PtrArray_Remove(fn_801B3308(), arg0 + 0x48);
        u8* r = (u8*)DebugRecord_Alloc(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 1;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)Crc32_Buffer(r, 0x28);
        }
        return 1;
    }
    f32 cd = *(f32*)(arg0 + 0x4CC);
    if (!(cd >= lbl_805FD194)) {
        *(u8*)(arg0 + 0x44) = 1;
        PtrArray_Remove(fn_801B3308(), arg0 + 0x48);
        u8* r = (u8*)DebugRecord_Alloc(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 0;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)Crc32_Buffer(r, 0x28);
        }
        return 0;
    }
    *(f32*)(arg0 + 0x4CC) = cd - farg0;
    return 0;
}

}  // extern "C"
