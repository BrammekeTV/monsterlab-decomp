// Small functions from the miss211 batch: object constructors and resets (0x8002xxxx, 0x80032EDC),
// zone slot refresh (0x8004DD30), script-table registration (0x8009xxxx), 0x801Exxxx/0x801Fxxxx helpers.
#include "types.h"
#include "game/node_ref.h"

extern u8 gWorldState[];             // 0x803E6D00

extern "C" {

void    MultidirectionalSpikeRecognizer_Construct(u8* p, s32 a4);                          // 0x801F8238
void    fn_801F8F34(u8* p, f32 v);                           // 0x801F8F34
void    fn_801F8FA0(u8* p, f32 v);                           // 0x801F8FA0
void    MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, u8* src, s32 n);                // 0x801F8628
void    fn_801F900C(u8* p, const u8* src);                   // 0x801F900C
s32 fn_801EE1F8(u8* a, s32 n);                           // 0x801EE1F8
s32 BumpPool_AllocAligned(s32 a0, s32 a1);                                   // 0x801EFA24
s32 fn_801EFAA4(s32 a0, s32 a1, s32 a2);                                   // 0x801EFAA4
void    fn_801EFB44(void);                                   // 0x801EFB44
s32 BumpPool_Alloc(s32 a0);                                   // 0x801EFB48
s32 fn_801EFBB8(s32 a0, s32 a1);                                   // 0x801EFBB8
void    fn_801EFC28(void);                                   // 0x801EFC28
u64     TimeStamp_ElapsedMicros(u8* timer);                              // 0x801425DC

void    BufferFree(void* p);

// Globals
extern u8   lbl_80386288[];     // 0x80386288 (vtable)
extern s32  lbl_80349000[];     // 0x80349000 (4-word block)

extern f32  lbl_806001C8;       // 0x806001C8 (float constant)

extern u8   lbl_804DD0F0[];     // 0x804DD0F0
extern u8   gPlayTimeTimer[];     // 0x805FB768 (static object)
extern s32  gPlayTimeHi;       // 0x805FB928
extern u32  gPlayTimeLo;       // 0x805FB92C
extern u8   lbl_805FB930;       // 0x805FB930

// 0x801F8110
u8* AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4) {
    u8 flags[12] = {1, 0, 0, 0xFF, 0, 0, 0, 1, 0, 0, 0xFF, 0};
    s32 blk[4];

    MultidirectionalSpikeRecognizer_Construct(p, a4);
    *(void**)p = lbl_80386288;
    for (s32 i = 0; i < 4; i++) {
        blk[i] = lbl_80349000[i];
    }
    fn_801F8F34(p, lbl_806001C8);
    fn_801F8FA0(p, lbl_806001C8);
    MultidirectionalSpikeRecognizer_SetAxisDirections(p, flags, 4);
    fn_801F900C(p, (const u8*)blk);
    return p;
}

// 0x801ED624
// Decodes a packed 4-byte record at q into the 4-byte record at p (type 3 only).
void fn_801ED624(u8* p, u8* q) {
    *(u8*)(p + 0x0) = 0xFF;
    *(u8*)(p + 0x1) = 0;
    *(u16*)(p + 0x2) = 0;
    // The reference word is read as a whole so the code does not depend on byte order.
    u32 w = NodeRefWord(q);
    if (NodeRefKind(w) != 3) {
        return;
    }
    *(u8*)(p + 0x0) = (u8)NodeRefHalf2(w);
    *(u8*)(p + 0x1) = NodeRefByte1(w);
    *(u16*)(p + 0x2) = (u16)NodeRefNibble(w);
}

// 0x801ED684
// Returns the world-state entry addressed by the record at p, or NULL when out of range.
u8* fn_801ED684(u8* p) {
    // The reference word is read as a whole so the code does not depend on byte order.
    u32 w = NodeRefWord(p);
    u32 kind = NodeRefKind(w);
    u32 idx;
    if (kind == 4) {
        idx = NodeRefHalf2(w);
    } else {
        idx = 0xFFFFFFFFu;
    }
    u8* ws = *(u8**)gWorldState;
    if (idx < (u32)*(s32*)(ws + 0x24)) {
        return *(u8**)(ws + 0x28) + (idx << 5);
    }
    return NULL;
}

// 0x801EE2C4
// Frees the buffer at +0x4 (if owned) and clears the record.
void fn_801EE2C4(u8* arg0) {
    if (*(u8*)arg0 != 0) {
        u8* buf = *(u8**)(arg0 + 0x4);
        if (buf != NULL && *(u8*)(arg0 + 0x14) != 0) {
            BufferFree(buf);
        }
    }
    *(void**)(arg0 + 0x4) = NULL;
    *(u8*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(u8*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
}

// 0x801EF980
// Initialises the sub-object at lbl_804DD0F0+0x10 with arg0 and fills the two callback tables.
void fn_801EF980(s32 arg0) {
    u8* base = lbl_804DD0F0;
    fn_801EE1F8(base + 0x10, arg0);
    *(void**)(base + 0x28) = (void*)BumpPool_AllocAligned;
    *(void**)(base + 0x2C) = (void*)fn_801EFB44;
    *(void**)(base + 0x30) = (void*)BumpPool_Alloc;
    *(void**)(base + 0x34) = (void*)fn_801EFBB8;
    *(void**)(base + 0x38) = (void*)fn_801EFC28;
    *(void**)(base + 0x3C) = (void*)fn_801EFAA4;
    *(void**)(base + 0x40) = (void*)fn_801EFB44;
    *(void**)(base + 0x44) = (void*)BumpPool_Alloc;
    *(void**)(base + 0x48) = (void*)fn_801EFBB8;
    *(void**)(base + 0x4C) = (void*)fn_801EFC28;
}

// 0x801F052C
void PlayTimeStopwatch_Latch(void) {
    u64 ret = TimeStamp_ElapsedMicros(gPlayTimeTimer);
    gPlayTimeHi = (s32)(u32)(ret >> 32);
    gPlayTimeLo = (u32)ret;
    lbl_805FB930 = 0;
}

}  // extern "C"
