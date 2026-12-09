// Assorted small functions from 0x8002BFDC - 0x80138864 (object helpers, path link-up, aim direction).
#include <math.h>
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*    GetGlobalSettings(void);                                   // 0x801D2BF8

}

extern "C" {

// 0x80138864
// Returns element idx (0x30 bytes each, array at +0xB0) when idx is below the sum of the global
// settings' thirteen count fields, else NULL.
u8* fn_80138864(u8* obj, s32 idx) {
    s32 ok = 0;
    if (idx >= 0) {
        s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
        s32 b = *(s32*)(GetGlobalSettings() + 0x34);
        s32 c = *(s32*)(GetGlobalSettings() + 0x50);
        s32 d = *(s32*)(GetGlobalSettings() + 0x54);
        s32 e = *(s32*)(GetGlobalSettings() + 0x58);
        s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
        s32 g = *(s32*)(GetGlobalSettings() + 0x60);
        s32 h = *(s32*)(GetGlobalSettings() + 0x64);
        s32 i = *(s32*)(GetGlobalSettings() + 0x38);
        s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
        s32 k = *(s32*)(GetGlobalSettings() + 0x40);
        s32 l = *(s32*)(GetGlobalSettings() + 0x44);
        s32 m = *(s32*)(GetGlobalSettings() + 0x48);
        if (idx < m + (l + (k + (j + (i + (h + (g + (f + (e + (d + (c + (b + a))))))))))))
            ok = 1;
    }
    if (ok != 0) return *(u8**)(obj + 0xB0) + idx * 0x30;
    return NULL;
}

}  // extern "C"
