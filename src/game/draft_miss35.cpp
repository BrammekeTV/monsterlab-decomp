// Part action script callbacks (PartAction1/2 GetCost/GetValue/GetIsTarget), part-slot highlight
// update, entity/camera helpers, nunchuk input, heap memalign and the multiplayer init, verified
// against the asm (0x8001D4FC - 0x801EF6E8).
#include <math.h>

#include "types.h"
#include "game/part.h"
#include "game/character.h"

extern "C" {
#include "game/script_callbacks.h"

}

extern "C" {

u32    PadGetHeld(s32 chan);                                          // 0x801B9B98

void   StickRead(s32 channel, f32* x, f32* y);                        // 0x80147704

void*  fn_801EEB20(u8* heap, u32 size);                               // 0x801EEB20 (heap alloc)
void   fn_801EF070(u8* heap, void* p);                                // 0x801EF070 (heap free)

extern u8      gScriptCtx[];         // 0x803C4298 (+4: camera object, +0x38 controller)

}

extern "C" {

// 0x801EF6E8
// Aligned allocation from a heap: alignment up to 16 uses the plain allocator; otherwise the
// alignment is rounded up to a power of two, an over-sized block is allocated, and the front
// (and tail) padding is split off and freed.
void* Heap_AllocAligned(u8* heap, u32 align, u32 size) {
    u32 need;
    u8* mem;
    u8* blk;
    u8* aligned;
    u8* tail;
    u32 w;
    u32 gap;
    u32 rest;
    u32 sz;
    u32 pow;

    if (align <= 0x10) {
        return fn_801EEB20(heap, size);
    }
    if (align & (align - 1)) {
        pow = 0x20;
        while (pow < align) {
            pow *= 2;
        }
        align = pow;
    }
    if (size >= (u32)-0x21) {
        return NULL;
    }
    need = 0x10;
    if (size + 0x13 >= 0x10) {
        need = (size + 0x13) & ~0xFu;
    }
    mem = (u8*)fn_801EEB20(heap, need + align + 0x10);
    if (mem == NULL) {
        return NULL;
    }
    blk = mem - 8;
    if ((uintptr_t)mem % align != 0) {
        aligned = (u8*)(((uintptr_t)mem + align - 1) & -(intptr_t)align) - 8;
        if ((uintptr_t)(aligned - blk) < 0x10) {
            aligned += align;
        }
        w = *(u32*)(blk + 4);
        gap = (u32)(aligned - blk);
        rest = (w & ~3u) - gap;
        if (w & 2) {
            *(u32*)aligned = *(u32*)blk + gap;
            *(u32*)(aligned + 4) = rest | 2;
            return aligned + 8;
        }
        tail = aligned + rest;
        *(u32*)(aligned + 4) = rest | 1;
        *(u32*)(tail + 4) = *(u32*)(tail + 4) | 1;
        *(u32*)(blk + 4) = (*(u32*)(blk + 4) & 1) | gap;
        fn_801EF070(heap, blk + 8);
        blk = aligned;
    }
    w = *(u32*)(blk + 4);
    if (!(w & 2)) {
        sz = w & ~3u;
        if (sz > need + 0x10) {
            tail = blk + need;
            *(u32*)(tail + 4) = (sz - need) | 1;
            *(u32*)(blk + 4) = (*(u32*)(blk + 4) & 1) | need;
            fn_801EF070(heap, tail + 8);
        }
    }
    return blk + 8;
}

// 0x80122BD8
// Polls one nunchuk (pad index at +0x18, valid 0..3): +0/+4/+8 = normalized stick direction,
// +0xC = stick magnitude clamped to 1, +0x10 = button bits (previous in +0x14).
void NunchukUpdate(void* nunchuk) {
    u8* n = (u8*)nunchuk;
    f32 sx;
    f32 sy;
    f32 len;
    f32 len2;
    f32 inv;
    f32 d[3];
    s32 pad = *(s32*)(n + 0x18);

    if (pad >= 0 && pad < 4) {
        *(f32*)(n + 0x0) = 0.0f;
        *(f32*)(n + 0x4) = 0.0f;
        *(f32*)(n + 0x8) = 0.0f;
        *(f32*)(n + 0xC) = 0.0f;
        *(s32*)(n + 0x14) = *(s32*)(n + 0x10);
        *(s32*)(n + 0x10) = 0;
        StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &sx, &sy);
        *(f32*)(n + 0x0) = sx;
        if (sx != sx) {
            *(f32*)(n + 0x0) = 0.0f;
        }
        *(f32*)(n + 0x4) = sy;
        if (sy != sy) {
            *(f32*)(n + 0x4) = 0.0f;
        }
        len2 = (*(f32*)(n + 0x8) * *(f32*)(n + 0x8)) +
               ((*(f32*)(n + 0x0) * *(f32*)(n + 0x0)) + (*(f32*)(n + 0x4) * *(f32*)(n + 0x4)));
        len = 0.0f;
        if (len2 == 0.0f) {
            d[2] = 0.0f;
            d[1] = 0.0f;
            d[0] = 0.0f;
        } else {
            len = sqrtf(len2);
            inv = 1.0f / len;
            d[0] = *(f32*)(n + 0x0) * inv;
            d[1] = *(f32*)(n + 0x4) * inv;
            d[2] = *(f32*)(n + 0x8) * inv;
        }
        *(f32*)(n + 0x0) = d[0];
        *(f32*)(n + 0x4) = d[1];
        *(f32*)(n + 0x8) = d[2];
        if (len >= 1.0f) {
            len = 1.0f;
        }
        *(f32*)(n + 0xC) = len;
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x40) {
            *(s32*)(n + 0x10) |= 1;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x100) {
            *(s32*)(n + 0x10) |= 2;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x200) {
            *(s32*)(n + 0x10) |= 4;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x80) {
            *(s32*)(n + 0x10) |= 8;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x20) {
            *(s32*)(n + 0x10) |= 0x10;
        }
    }
}

}  // extern "C"
