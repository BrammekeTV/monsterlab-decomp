// Small functions from the miss461 batch (checked against the asm).
#include "types.h"

extern "C" {

void*   EventPost(s32 id, void* sender);                       // 0x801F3918

void    operator_delete(void* p);                               // 0x801D426C

void    fn_8017493C(void* p);                                   // 0x8017493C

u8*     AnimActor_FindSlotByKey(u8* base, u32 key);                         // 0x8018C48C
void    UpperBodyAnims_ClearSlot(u8* p);                                     // 0x8018C4D8

extern u8  lbl_805FBB34;            // 0x805FBB34 (flag byte)

// 0x8007CF54
// Deleting-destructor tail: frees p when del > 0, returns p.
u8* fn_8007CF54(u8* p, s32 del) {
    if (p != NULL && del > 0) {
        operator_delete(p);
    }
    return p;
}

// 0x801AC8A0
// Releases the entry for key arg1 in the table at arg0 (frees its +0x4 object, marks the slot -1),
// then posts event 0x7C to arg2 unless the flag 0x04000000 is set in arg2's +0x4 object.
void UpperBodyAnims_Release(u8* arg0, s32 arg1, u8* arg2) {
    u8* slot = AnimActor_FindSlotByKey(arg0, (u32)arg1);
    if (slot != NULL) {
        u8* sub = *(u8**)(slot + 0x4);
        if (sub != NULL) {
            fn_8017493C(sub);
        }
        *(void**)(slot + 0x4) = NULL;
        *(s32*)(slot + 0x0) = -1;
        UpperBodyAnims_ClearSlot(slot);
    }
    if (!(*(s32*)(*(u8**)(arg2 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x7C, arg2);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = -1;
            *(s32*)(ev + 0x8) = arg1;
        }
    }
}

// 0x80126718
// Resets the state block: a few counters, the 0x100-byte table at +0x0 and the words at +0x118..+0x13C.
void EventTargetList_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x140) = 4;
    *(s32*)(arg0 + 0x144) = 4;
    *(s32*)(arg0 + 0x148) = 0;
    *(s32*)(arg0 + 0x110) = 0;
    *(s32*)(arg0 + 0x114) = 0;
    *(s32*)(arg0 + 0x108) = 0;
    *(s32*)(arg0 + 0x100) = 0;
    *(s32*)(arg0 + 0x104) = 0x40;
    for (s32 off = 0; off < 0x100; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    for (s32 off = 0x118; off <= 0x13C; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
}

// 0x802085C8
// Copies the record arg1 (0x95 bytes) into arg0 at +0xC, sets arg0+4 = 1, copies the word at
// arg1+0x98 and float at arg1+0x9C to +0xA4 / +0xA8, and sets lbl_805FBB34. Returns 1.
s32 fn_802085C8(u8* arg0, u8* arg1) {
    lbl_805FBB34 = 1;
    *(s32*)(arg0 + 0x4) = 1;
    for (s32 i = 0; i < 0x95; i++) {
        arg0[0xC + i] = arg1[i];
    }
    *(s32*)(arg0 + 0xA4) = *(s32*)(arg1 + 0x98);
    *(f32*)(arg0 + 0xA8) = *(f32*)(arg1 + 0x9C);
    return 1;
}

}  // extern "C"
