// Misc engine/audio/render helpers (batch miss82): tree free, audio shutdown, texture slot lookup,
// register-table updates and GX state/colour writers.
#include <stdint.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "system/sys.h"

extern "C" {

void   operator_delete(void* p);                                      // 0x801D426C

extern void*   lbl_805FB488;               // 0x805FB488

}

extern "C" {

// 0x80147150
// Base destructor: when the object (arg0) is live (+4 set), clears +4, sets +8, and if its u16 at +0
// is nonzero removes it from the pointer list of lbl_805FB488 (entries at +0x20, count at +0xA0).
// Frees arg0 when arg1 > 0. Returns arg0.
u8* fn_80147150(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (*(s32*)(arg0 + 0x4) != 0) {
            u16 flag = *(u16*)(arg0 + 0x0);
            *(s32*)(arg0 + 0x4) = 0;
            *(s32*)(arg0 + 0x8) = 1;
            u32 present = (flag != 0);
            if (present) {
                u8* list = (u8*)lbl_805FB488;
                s32 found = 0;
                if (list != NULL) {
                    u32 n = *(u32*)(list + 0xA0);
                    u8* e = list;
                    for (u32 k = 0; k < n; k++, e += 4) {
                        if (*(u8**)(e + 0x20) == arg0) {
                            found = 1;
                            break;
                        }
                    }
                }
                present = (found != 0);
            }
            if (present) {
                u8* list = (u8*)lbl_805FB488;
                if (list != NULL) {
                    u32 n = *(u32*)(list + 0xA0);
                    u8* e = list;
                    u32 i = 0;
                    for (u32 k = 0; k < n; k++, e += 4, i++) {
                        if (*(u8**)(e + 0x20) == arg0) {
                            u8* slot = list + i * 4;
                            *(u8**)(slot + 0x20) = NULL;
                            *(u32*)(list + 0xA0) = *(u32*)(list + 0xA0) - 1;
                            u32 cnt;
                            while (cnt = *(u32*)(list + 0xA0), i < cnt) {
                                i++;
                                *(u8**)(slot + 0x20) = *(u8**)(slot + 0x24);
                                slot += 4;
                            }
                            *(u8**)(list + cnt * 4 + 0x20) = NULL;
                            break;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
