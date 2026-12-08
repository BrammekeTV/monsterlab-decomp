// Missing functions batch 27: operating table (lightning manager) part/option callbacks, inventory
// part text/value queries, LoadDefaultLevel, a case-folding CRC, and the waypoint interpolation tasks.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

void   fn_801B8DDC(void* a0, f32* from, u8* a2, s32 a3, u8* color, s32 a5, f32 f); // 0x801B8DDC

u32    NodeRef_GetKind(u8* a3);                                              // 0x801ED2FC
void   fn_801ED554(u8* out, u8* color);                                  // 0x801ED554
void   NodeRef_GetPosition(f32* out, u8* a1);                                    // 0x801ED788
void   fn_801EDA4C(u8* out, u8* a1);                                     // 0x801EDA4C
s32    DiscRead_StepRequest(u8* e);                                               // 0x80204210

extern u8   lbl_80413400[];                // 0x80413400
extern u8   gAsyncFileQueue[];                // 0x8048A8B4 (ring buffer of 0x28-byte records)

extern u8   gDefaultNodeRef[];                // 0x805FB710 (default id record)

}

extern "C" {

// Last record of the ring buffer q (head at +0x10, tail at +0x14, capacity at +0x18, records of
// 0x28 bytes at *(q + 0x1C)), or NULL when the tail is not a valid slot.
static u8* RingTail(u8* q) {
    s32 tail = *(s32*)(q + 0x14);
    s32 cap;
    if (tail < 0 || tail >= (cap = *(s32*)(q + 0x18))) return NULL;
    s32 head = *(s32*)(q + 0x10);
    s32 x = tail;
    s32 hi = tail;
    if (tail < head) {
        x = tail + cap;
        hi = tail + cap;
    }
    if (head <= x && x <= hi) return *(u8**)(q + 0x1C) + tail * 0x28;
    return NULL;
}

// 0x801E4918
// Drops finished records from the tail of the ring buffer q, then, if the new tail record is
// done (DiscRead_StepRequest == 1), clears it and pops one more entry off the global ring buffer.
// Only q is read; callers pass two more arguments that the asm ignores.
void AsyncFile_PumpQueue(u8* q, s32 /*unused*/ a, f32 /*unused*/ t) {
    s32 head = *(s32*)(q + 0x10);
    if (head < 0 || *(s32*)(q + 0x14) < 0) return;
    u8* rec = RingTail(q);
    while (rec != NULL && *(s32*)(rec + 0x20) != 0) {
        s32 tail = *(s32*)(q + 0x14);
        if (tail == *(s32*)(q + 0x10)) {
            *(s32*)(q + 0x14) = -1;
            *(s32*)(q + 0x10) = -1;
        } else {
            s32 v = tail - 1;
            if (v < 0) v = *(s32*)(q + 0x18) - 1;
            *(s32*)(q + 0x14) = v;
        }
        rec = RingTail(q);
    }
    if (rec != NULL && DiscRead_StepRequest(rec) == 1) {
        *(s32*)(rec + 0x4) = 0;
        if (*(s32*)(gAsyncFileQueue + 0x14) == *(s32*)(gAsyncFileQueue + 0x10)) {
            *(s32*)(gAsyncFileQueue + 0x14) = -1;
            *(s32*)(gAsyncFileQueue + 0x10) = -1;
            return;
        }
        s32 v = *(s32*)(gAsyncFileQueue + 0x14) - 1;
        if (v < 0) v = *(s32*)(gAsyncFileQueue + 0x18) - 1;
        *(s32*)(gAsyncFileQueue + 0x14) = v;
    }
}

// 0x801B916C
// Script callback InterpolateTo: reads the target position a1, picks the color record (default,
// or the one of a1 when it is of kind 2) and starts the interpolation of a0 over a2; a3 == 0 also
// passes the extra record built by fn_801EDA4C.
void InterpolateTo(void* a0, u32 /*0x17*/ a1, f32 a2, u32 /*0x06*/ a3) {
    f32 pos[3];
    u8 extra[0x10];   // fn_801EDA4C writes a four-float rotation (8 bytes here overran into the next locals on the PC)
    u8 tmp[4];
    u8 col[4];
    u8* v = (u8*)(uintptr_t)a1;
    NodeRef_GetPosition(pos, v);
    u8 c0 = gDefaultNodeRef[0];
    u8 c1 = gDefaultNodeRef[1];
    u16 c2 = *(u16*)(gDefaultNodeRef + 2);
    s32 id = -1;
    if (NodeRef_GetKind(v) == 2) {
        fn_801ED554(tmp, v);
        c2 = *(u16*)(tmp + 2);
        c1 = tmp[1];
        c0 = tmp[0];
        id = *(s32*)(lbl_80413400 + 8);
    }
    if (a3 == 0) {
        fn_801EDA4C(extra, v);
        *(u16*)(col + 2) = c2;
        col[1] = c1;
        col[0] = c0;
        fn_801B8DDC(a0, pos, extra, 1, col, id, a2);
        return;
    }
    *(u16*)(col + 2) = c2;
    col[1] = c1;
    col[0] = c0;
    fn_801B8DDC(a0, pos, NULL, 1, col, id, a2);
}

}  // extern "C"
