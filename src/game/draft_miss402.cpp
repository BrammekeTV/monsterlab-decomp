// Misc 0x8014xxxx / 0x8015xxxx / 0x8016xxxx functions: random generator seeding, frame effects.
#include "types.h"
#include <math.h>

extern "C" {

extern u32 gCrc32Table[];          // 0x80347E68 (CRC32 table)
extern s32 lbl_80376008[];          // 0x80376008 (random generator index table)
extern s32 lbl_80376084[];          // 0x80376084 (random generator index table)

// 0x80146328
// Seeds a 31-word lagged-Fibonacci generator state (index at +0x7C) from a 32-bit seed.
void LaggedFibonacciRng_Seed(u32* arg0, u32 arg1) {
    s32 i;
    if (lbl_80376008[0] == -1) {
        for (i = 0; i < 31; i++) {
            lbl_80376008[i] = (i + 1) % 31;
            lbl_80376084[i] = (i + 0x18) % 31;
        }
    }
    u32 seed = arg1 ^ 0xBA530000u ^ 0xBA11u;
    u8 k = (u8)(seed ^ (seed >> 8) ^ ((seed >> 24) ^ (seed >> 16)));
    for (i = 0; i < 31; i++) {
        arg0[i] = gCrc32Table[k];
        k++;
    }
    arg0[0] ^= seed;
    for (i = 1; i < 31; i++) {
        arg0[i] ^= arg0[i - 1];
    }
    *(s32*)((u8*)arg0 + 0x7C) = 0;
    for (i = 0; i < 31; i++) {
        s32 cur = *(s32*)((u8*)arg0 + 0x7C);
        s32 a = lbl_80376084[cur];
        s32 b = lbl_80376008[cur];
        *(s32*)((u8*)arg0 + 0x7C) = b;
        arg0[b] += arg0[a];
    }
}

}  // extern "C"
