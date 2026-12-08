// Missing functions batch 10: UI graphic/anim helpers, effect-item lists, fader, sorted queue, sound slot free.
#include <string.h>

#include "types.h"

extern "C" {

void        fn_801F5E48(void* a, s32 b);                                        // 0x801F5E48
void        fn_801F5E4C(void* a, s32 b);                                        // 0x801F5E4C

extern u32 lbl_804DD140[];          // 0x804DD140 (sorted queue, 10 entries)
extern u8  lbl_804DD168[];          // 0x804DD168 (queue lock object)

extern s32 gEventQueueCount;            // 0x805FB950 (queue count)
extern s32 lbl_805FB954;            // 0x805FB954
extern s32 lbl_805FB958;            // 0x805FB958 (queue serial)
extern s32 lbl_805FB9A8;            // 0x805FB9A8
extern u32 lbl_805FB9F0;            // 0x805FB9F0

// 0x801EF894
// Clears the 0x394-byte record unless its tag at +0x390 is already "init" (0x696E6974); returns the record.
u8* fn_801EF894(u8* p) {
    if (*(u32*)(p + 0x390) != 0x696e6974u) {
        memset(p, 0, 0x394);
    }
    return p;
}

// 0x801F2C10
// Inserts a key into the sorted queue (max 10 entries, ordered by byte 2 of the key, then tagged with a serial in
// the low byte). Returns the stored entry, or lbl_805FB9F0 if the queue is full.
u32 EventQueue_InsertSorted(u32 key) {
    fn_801F5E4C(lbl_804DD168, 0);
    s32 n = gEventQueueCount;
    if ((u32)n == 0xa) {
        fn_801F5E48(lbl_804DD168, 0);
        return lbl_805FB9F0;
    }
    s32 idx = n;
    u32 prio = (key >> 16) & 0xff;
    if (n > 0) {
        for (s32 i = 0; i < n; i++) {
            u32 e = lbl_804DD140[i];
            u32 k = 0xffffffffu;
            if ((u32)(e + 0x10000) != 0xffffu) {
                k = (e >> 16) & 0xff;
            }
            if (k < prio) {
                idx = i;
                break;
            }
        }
    }
    for (s32 i = n; i > idx; i--) {
        lbl_804DD140[i] = lbl_804DD140[i - 1];
    }
    u32 serial = (u32)(lbl_805FB958 + 1) & 0xff;
    lbl_805FB958 = (s32)serial;
    lbl_804DD140[idx] = key | serial;
    if (idx == 0) {
        lbl_805FB954 = 1;
    }
    u32 e = lbl_804DD140[idx];
    u32 k = 0xffffffffu;
    gEventQueueCount = gEventQueueCount + 1;
    if ((u32)(e + 0x10000) != 0xffffu) {
        k = (e >> 8) & 0xff;
    }
    if (k & 4) {
        lbl_805FB9A8 = 1;
    }
    fn_801F5E48(lbl_804DD168, 0);
    return lbl_804DD140[idx];
}

}  // extern "C"
