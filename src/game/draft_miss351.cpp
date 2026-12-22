// Small functions batch (miss351): event dispatch, float helper, table lookups and a
// fixed-block pool. Verified against tools/dump.sh asm.
#include "types.h"

extern "C" {

extern u8     gEffectEntryBufferUsed[];        // 0x80478470 (256 used flags)
extern u8     gEffectEntryBuffers[];        // 0x80415470 (records of 0x21 * 0x30 bytes)

}

extern "C" {

// 0x801BC910
// Claims the first free slot (flag byte 0) of the 256-entry table at gEffectEntryBufferUsed, marks it used and
// returns its 0x21 * 0x30-byte record in gEffectEntryBuffers. Returns NULL when the table is full.
u8* EffectEntryBuffer_Alloc(void) {
    for (s32 i = 0; i < 256; i++) {
        if (gEffectEntryBufferUsed[i] == 0) {
            gEffectEntryBufferUsed[i] = 1;
            return gEffectEntryBuffers + i * 0x21 * 0x30;
        }
    }
    return NULL;
}

}  // extern "C"
