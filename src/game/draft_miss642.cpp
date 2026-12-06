// Mallet minigame style battle helpers: target spawn placement, slot animation, slot picking,
// attack start debug trace and a dispatch-table reset.
#include <string.h>

#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*OverlaySetFn)(void*, s32, u32);   // lbl_80348F38 + type*4 + 0x24
typedef s32 (*OverlayGetFn)(void*, s32);         // lbl_80348F38 + type*4 + 0x30

extern "C" {

extern u8 lbl_80348F38[];             // 0x80348F38 (overlay dispatch table)

extern f32 lbl_805FD274;   // 1.0
}

static inline u32 F32Bits(f32 f) {
    u32 r;
    memcpy(&r, &f, 4);
    return r;
}

extern "C" {

// 0x80050164
// Resets the widget record chain through the per-type dispatch table: bumps the entry counter
// (id 0x3C) and clears/initializes the fields of the new entry, unless the last entry already is
// the terminator pattern (7,0,6,7 -> nothing to do; 7,7,7,0 -> keep the counter).
// `arg0` is unused; `ctx` holds the object handle (+8) and its dispatch type (+0xC).
void fn_80050164(u8* arg0, u8* ctx) {
    void* obj = *(void**)(ctx + 8);
    u8 type = *(u8*)(ctx + 0xC);
    s32 n = (*(OverlayGetFn*)(lbl_80348F38 + type * 4 + 0x30))(obj, 0x3C);
    if (n == 0) return;
    s32 base = (n - 1) * 0x1A;
    s32 a = (*(OverlayGetFn*)(lbl_80348F38 + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16B);
    s32 b = (*(OverlayGetFn*)(lbl_80348F38 + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16C);
    s32 c = (*(OverlayGetFn*)(lbl_80348F38 + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16D);
    s32 d = (*(OverlayGetFn*)(lbl_80348F38 + *(u8*)(ctx + 0xC) * 4 + 0x30))(*(void**)(ctx + 8), base + 0x16E);
#define SETF(id, v) (*(OverlaySetFn*)(lbl_80348F38 + *(u8*)(ctx + 0xC) * 4 + 0x24))(*(void**)(ctx + 8), (id), (v))
    if (a == 7 && b == 0 && c == 6 && d == 7) return;
    if (!(a == 7 && b == 7 && c == 7 && d == 0)) {
        SETF(0x3C, n + 1);
        base = n * 0x1A;
        SETF(base + 0x158, 0);
        SETF(base + 0x160, 0);
        SETF(base + 0x161, 0);
        SETF(base + 0x162, 0xF);
        SETF(base + 0x163, 0xF);
        SETF(base + 0x164, 0xF);
        SETF(base + 0x165, 0);
    }
    SETF(base + 0x15C, 0x16);
    SETF(base + 0x169, 0);
    SETF(base + 0x16A, 0);
    SETF(base + 0x16B, 7);
    SETF(base + 0x16C, 0);
    SETF(base + 0x16D, 6);
    SETF(base + 0x16E, 7);
    SETF(0x13E, 1);
    SETF(0x13F, 0);
    SETF(0x140, 0);
    SETF(0x141, 0);
    SETF(0x142, F32Bits(lbl_805FD274));
#undef SETF
}

}  // extern "C"
