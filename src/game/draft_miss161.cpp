// Small functions from the missing-symbol batch 161: GX FIFO packing helpers, UI cursor and
// timer helpers, list comparators, a pad-button mask table lookup, a ring-buffer push and a
// few flag tests.
#include "types.h"
#include "revolution.h"

extern "C" {
u32     PadGetHeld(s32 chan);                                   // 0x801B9B98
u32     fn_801B9B6C(s32 chan);                                  // 0x801B9B6C

void    UIDebugLog(const char* fmt, ...);                      // 0x8018D370 (debug log)
void*   UIEngineAlloc(s32 size, const char* file, void* tag, s32 line);  // 0x8018D428

s32     UIHashTree_InsertNode(u8* list, u8* node);                        // 0x8018E0CC
void    UIInput_StickToDirection(s32 a, u32 held, u8* p);                    // 0x80198350
void    HudSendEvent(void* mgr, s32 id, s32 a, s32 b);           // 0x801BBB68

extern char  lbl_80381410[];            // 0x80381410 debug message block

extern s32   lbl_805F9370;              // 0x805F9370 allocation tag

extern f32   lbl_805FF918;              // 0x805FF918 zero constant
extern u32   lbl_80413430[];            // 0x80413430 pad button mask table
}

extern "C" {

// 0x80158C94
// Packs one 32-bit GX FIFO word from the eleven inputs and writes it with a 0x61 command byte.
// When bit 1 of arg7 is set, the packing uses the alternate field layout (bit 18 from arg7 bit 0,
// bits 20..31 from arg7 bits 2..13, and bit 19 of arg10 masked off bit 18).
void fn_80158C94(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    u32 val;

    (void)arg1;
    if (arg7 & 2) {
        val = (((u32)arg10 << 19) & ~0x40000u) | (((u32)arg7 & 1u) << 18) | 0x30000u;
        val |= (u32)arg3 << 12;
        val |= (u32)arg4 << 8;
        val |= (u32)arg5 << 4;
        val |= (u32)arg6;
        val |= (((u32)arg7 >> 2) & 0xFFFu) << 20;
        val |= (u32)arg11 << 22;
        val |= (((u32)arg2 << 1) + 0xC0u) << 24;
    } else {
        val = (u32)arg6;
        val |= (u32)arg5 << 4;
        val |= (u32)arg4 << 8;
        val |= (u32)arg3 << 12;
        val |= (u32)arg8 << 16;
        val |= (u32)arg7 << 18;
        val |= (u32)arg10 << 19;
        val |= (u32)arg9 << 20;
        val |= (u32)arg11 << 22;
        val |= (((u32)arg2 << 1) + 0xC0u) << 24;
    }
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = val;
}

// 0x80158F04
// Writes three GX FIFO words (each with a 0x61 command byte) built from the three 32-bit fields at
// arg2+0x0/0x4/0x8 and the matching shifted fields at +0xC/+0x10/+0x14, with the base index arg1+6..8
// in the top byte and two bits of arg3+0x11 in each word.
void fn_80158F04(u32 arg0, s32 arg1, u8* arg2, u32 arg3) {
    u32 t = arg3 + 0x11u;

    (void)arg0;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = *(u32*)(arg2 + 0x0) | (*(u32*)(arg2 + 0xC) << 0xB)
                  | ((t << 0x16) & 0xC00000u) | ((u32)(arg1 + 6) << 0x18);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = *(u32*)(arg2 + 0x4) | (*(u32*)(arg2 + 0x10) << 0xB)
                  | ((u32)(arg1 + 7) << 0x18) | (((t >> 2) & 3u) << 0x16);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = *(u32*)(arg2 + 0x8) | (*(u32*)(arg2 + 0x14) << 0xB)
                  | ((u32)(arg1 + 8) << 0x18) | (((t >> 4) & 3u) << 0x16);
}

// 0x8018CA04
// Calls vtable slot 0x18 of the object at +0x138 with self and the float *arg1.
s32 fn_8018CA04(u8* arg0, f32* arg1) {
    (*(void (**)(u8*, f32))(*(u8**)(arg0 + 0x138) + 0x18))(arg0, *arg1);
    return 0;
}

// 0x8018E208
// Allocates a 0x14-byte node, stores arg1 and arg2 in it and links it into the list at arg0.
// Returns -2 for a NULL list, -3 when the allocation fails, otherwise the link result.
s32 fn_8018E208(u8* arg0, u32 arg1, u8* arg2) {
    u8* node;

    if (arg0 == NULL) {
        UIDebugLog(lbl_80381410 + 0x90, arg1);
        return -2;
    }
    node = (u8*)UIEngineAlloc(0x14, lbl_80381410, &lbl_805F9370, 0x93);
    if (node == NULL) {
        UIDebugLog(lbl_80381410 + 0xC0);
    } else {
        *(u32*)(node + 0x0) = 0xDEADBEEFu;
        *(u32*)(node + 0x4) = 0;
        *(u32*)(node + 0x8) = 0;
        *(u32*)(node + 0xC) = 0;
        *(u32*)(node + 0x10) = 0;
    }
    if (node == NULL) {
        UIDebugLog(lbl_80381410 + 0xEC);
        return -3;
    }
    *(u32*)(node + 0x0) = arg1;
    *(void**)(node + 0x4) = arg2;
    return UIHashTree_InsertNode(arg0, node);
}

// 0x801981FC
// Advances the timer at +0x18 by arg1 while the limit at +0x1C is positive. When the timer reaches
// the limit, or +0xC is zero, the timer and +0x14 are reset. Then polls the pad (channel 0) into the
// input block at +0xC. Returns 0.
s32 UIInput_Update(u8* arg0, f32 arg1) {
    f32 limit;
    f32 t;

    *(s32*)(arg0 + 0x10) = *(s32*)(arg0 + 0xC);
    *(s32*)(arg0 + 0x14) = *(s32*)(arg0 + 0xC);
    limit = *(f32*)(arg0 + 0x1C);
    if (limit > lbl_805FF918) {
        t = *(f32*)(arg0 + 0x18) + arg1;
        *(f32*)(arg0 + 0x18) = t;
        if (t >= limit || *(s32*)(arg0 + 0xC) == 0) {
            *(f32*)(arg0 + 0x18) = lbl_805FF918;
            *(s32*)(arg0 + 0x14) = 0;
        }
    }
    UIInput_StickToDirection(0, PadGetHeld(0), arg0 + 0xC);
    return 0;
}

// 0x801B9B6C
// Returns the pad button mask for channel arg0 (0..3) from the table at lbl_80413430, else 0.
u32 fn_801B9B6C(s32 arg0) {
    if (arg0 < 0 || arg0 >= 4) {
        return 0;
    }
    return lbl_80413430[arg0];
}

// 0x801B9F14
// Returns 1 when the object at +0x4 may be used for arg1. Sets flag 0x200 on the first match and
// returns 1. Otherwise, when the pointer at +0xA4 holds a non-zero word, returns the inverse of the
// active flag, or 1 when the flag 0x100 or 0x400 is set. Returns 1 otherwise.
s32 EventTargetAccepts(u8* arg0, u32 arg1) {
    u8* obj;
    s32 flags;
    s32 r7;
    s32* p;

    if (arg0 == NULL) {
        return 1;
    }
    obj = *(u8**)(arg0 + 0x4);
    flags = *(s32*)(obj + 0x20);
    r7 = flags & 0x100;
    if (r7 != 0 && !(flags & 0x200) && arg1 == *(u32*)(arg0 + 0xEC)) {
        *(s32*)(obj + 0x20) = flags | 0x200;
        return 1;
    }
    p = *(s32**)(arg0 + 0xA4);
    if (p != NULL && *p != 0) {
        if (r7 != 0) {
            return 1;
        }
        if (flags & 0x400) {
            return 1;
        }
        return (flags & 1) ^ 1;
    }
    return 1;
}

// 0x801BB3D4
// When the object at +0x4 of arg0 has none of the flags 0x20500 set, and arg4 has bit 1 set at
// +0x28, forwards arg4 with the caller's arguments to HudSendEvent. Returns 0 when flagged,
// otherwise 1.
s32 fn_801BB3D4(u8* arg0, s32 arg1, s32 arg2, s32 arg3, u8* arg4) {
    u8* obj;

    if (arg0 != NULL) {
        obj = *(u8**)(arg0 + 0x4);
        if (*(s32*)(obj + 0x20) & 0x20500) {
            return 0;
        }
        if (*(s32*)(arg4 + 0x28) & 2) {
            HudSendEvent(arg4, arg1, arg2, arg3);
        }
    }
    return 1;
}

}  // extern "C"
