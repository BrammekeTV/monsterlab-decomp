// Small functions batch (miss351): event dispatch, float helper, table lookups and a
// fixed-block pool. Verified against tools/dump.sh asm.
#include "types.h"

// Global event manager (C++ linkage, as in ai_states.cpp).
extern "C++" void* gEventMgr;   // 0x805FB6C8

extern "C" {
void    EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
s32     TriggerDoAction(void* action, void* a1, void* a2);                                         // 0x801E0054

void    fn_801B3494(s32 word, f32 t);                                                              // 0x801B3494

extern u8     gWorldState[];         // 0x803E6D00
extern u8     lbl_80478470[];        // 0x80478470 (256 used flags)
extern u8     lbl_80415470[];        // 0x80415470 (records of 0x21 * 0x30 bytes)
extern f32    lbl_805FFA38;          // 0x805FFA38
extern f32    lbl_805FFA40;          // 0x805FFA40
extern void*  lbl_805FB6A0;          // 0x805FB6A0 (list head)

}

extern "C" {

// 0x8006D774
// Walks five 8-byte slots at +0x1D4. Each pending entry is cleared, its owner/self action
// bits (+0xA4 of the owner at +0x9C, and +0x74) are checked and TriggerDoAction runs,
// then the entity gets event 0xA29C69BA.
void fn_8006D774(u8* p) {
    for (u32 i = 0; i < 5; i++) {
        u8* entry = *(u8**)(p + 0x1D4 + i * 8);
        if (entry == NULL) continue;
        *(void**)(p + 0x1D4 + i * 8) = NULL;
        u8* owner = *(u8**)(p + 0x9C);
        if (owner != NULL && ((*(u32*)(owner + 0xA4) >> 27) & 0xF) != 0) {
            TriggerDoAction(owner + 0xA4, entry, p);
        }
        if (((*(u32*)(p + 0x74) >> 27) & 0xF) != 0) {
            TriggerDoAction(p + 0x74, entry, p);
        }
        EventSend(gEventMgr, p, p, 0xA29C69BAu, 0, 0, 1, 0);
    }
}

// 0x801A9114
// Calls the getter at slot +0x40 of the object at +0x138, scales the result by the float at +0x74
// and returns the absolute value.
f32 fn_801A9114(u8* arg0) {
    // The getter returns a three-float vector through its first argument (UIElement_GetParentScale, UIParticleEffect_GetParentScale); only x is used.
    // With one float here it wrote over the saved register and the return address on the PC.
    f32 sp8[3];
    u8* sub = *(u8**)(arg0 + 0x138);
    (*(void (**)(f32*, u8*))(sub + 0x40))(sp8, arg0);
    f32 v = *(f32*)(arg0 + 0x74) * sp8[0];
    if (v < lbl_805FFA38) {
        v = v * lbl_805FFA40;
    }
    return v;
}

// 0x801B327C
// Sends the world frame delta (gWorldState +0xC) to each entry of the global list at lbl_805FB6A0.
void fn_801B327C(void) {
    u8* list = (u8*)lbl_805FB6A0;
    if (list == NULL) return;
    f32 t = *(f32*)(gWorldState + 0xC);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(list + 0x0)) {
        fn_801B3494(*(s32*)(*(u8**)(list + 0x4) + off), t);
        off += 4;
        i += 1;
    }
}

// 0x801BC910
// Claims the first free slot (flag byte 0) of the 256-entry table at lbl_80478470, marks it used and
// returns its 0x21 * 0x30-byte record in lbl_80415470. Returns NULL when the table is full.
u8* fn_801BC910(void) {
    for (s32 i = 0; i < 256; i++) {
        if (lbl_80478470[i] == 0) {
            lbl_80478470[i] = 1;
            return lbl_80415470 + i * 0x21 * 0x30;
        }
    }
    return NULL;
}

}  // extern "C"
