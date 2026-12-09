// Small functions batch (miss351): event dispatch, float helper, table lookups and a
// fixed-block pool. Verified against tools/dump.sh asm.
#include "types.h"

extern "C" {

void    fn_801B3494(s32 word, f32 t);                                                              // 0x801B3494

extern u8     gWorldState[];         // 0x803E6D00
extern u8     lbl_80478470[];        // 0x80478470 (256 used flags)
extern u8     lbl_80415470[];        // 0x80415470 (records of 0x21 * 0x30 bytes)

extern void*  lbl_805FB6A0;          // 0x805FB6A0 (list head)

}

extern "C" {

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
