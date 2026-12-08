// Assorted small functions from 0x8002BFDC - 0x80138864 (object helpers, path link-up, aim direction).
#include <math.h>
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*    GetGlobalSettings(void);                                   // 0x801D2BF8

void*  LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);   // 0x8003DDE8
void*  LimbCreateSlot(u8* id, u8* part);                         // 0x8004FFB4

u8*    fn_801F06FC(void);                                         // 0x801F06FC (returns the world params block)

}

extern "C" {

// 0x8003DA7C
// Walks the world param list and bumps each entry's value at +8 to (id + 1) when the id at +0xC
// lies within the global settings' summed count ranges.
void fn_8003DA7C(void) {
    s32 i = 0;
    s32 off = 0;
    u8* list = **(u8***)(fn_801F06FC() + 0x8);   // the level header: part list at +0x44, count +0x48
    while (i < *(s32*)(list + 0x48) && *(s32*)(*(u8**)(list + 0x44) + off) != 0) {
        u32 id = *(u32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0xC) & 0xFFFF;
        if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= (s32)id) {
            s32 a = *(s32*)(GetGlobalSettings() + 0x68);
            s32 b = *(s32*)(GetGlobalSettings() + 0x7C);
            s32 c = *(s32*)(GetGlobalSettings() + 0x6C);
            s32 d = *(s32*)(GetGlobalSettings() + 0x70);
            s32 e = *(s32*)(GetGlobalSettings() + 0x74);
            s32 f = *(s32*)(GetGlobalSettings() + 0x78);
            if ((s32)id <= f + (e + (d + (c + (b + a))))) {
                *(s32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0x8) = id + 1;
            }
        }
        off += 4;
        i++;
    }
}

// 0x8003DFCC
// Builds the part for the given args and registers it (forwarding the caller's own arguments).
void* LimbSpawnWithSlot(u8* part, s32 slot, s32 def, s32 flag, s32 a) {
    return LimbCreateSlot((u8*)(LimbSpawnForPart(part, slot, def, flag, a)), (u8*)part);
}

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
