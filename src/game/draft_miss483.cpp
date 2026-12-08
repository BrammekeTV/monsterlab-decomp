#include "types.h"
#include "revolution.h"

extern "C" {

u8*   SaveDtor(u8* s, s32 del);                                 // defined in player_api.cpp

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count); // 0x8032F2E0
void  __div2i(u32 nhi, u32 nlo, u32 dhi, u32 dlo);              // 0x8032F678 (64-bit divide, result unused here)

u8* fn_800D7FB0(u8* p, s32 del);                              // 0x800D7FB0 (return unused)

u8*   fn_8021824C(u8* lab, s32 del);                            // 0x8021824C
void  OwnedMonster_Delete(u8* p, s32 del);                              // 0x8020EB44
s32   fn_80338A2C(const char* a, const char* b, u32 n);        // 0x80338A2C (strncmp)
s32   fn_8033861C(const char* s, const char* fmt, ...);         // 0x8033861C (sscanf)
void  operator_delete(void* p);                                 // 0x801D426C

extern const char gStrDefault[];  // 0x805F9708 ("default")
extern const char lbl_80385F40[];  // 0x80385F40 ("emphasis")
extern const char gStrHexScanFormat[];  // 0x805F9710 (scan format "%x")
}

extern "C" {

// 0x80007A8C
// Deleting destructor: base-destroys the sub-objects at +0xD5F0, +0xD570, +0xC470 and the array at +0xAB98, frees if del > 0. Returns p.
u8* fn_80007A8C(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        fn_800D7FB0(arg0 + 0xD5F0, -1);
        fn_8021824C(arg0 + 0xD570, -1);
        if (arg0 + 0x5C8 != NULL) {
            SaveDtor(arg0 + 0xC470, -1);
            if (arg0 + 0xFD8 != NULL) {
                __destroy_arr(arg0 + 0xAB98, (void (*)(void*, s32))OwnedMonster_Delete, 0x13C, 0x14);
            }
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80142744
// Elapsed-time helper: the 64-bit timestamp at +0 (hi) / +4 (lo) is reset to now if it is less than 60000000 ticks away from now,
// then set to now; the elapsed ticks times 8 go to __div2i with divisor (bus clock / 4) * 2^50 / 1e6 style, result unused.
void TimeStamp_LapMicros(u8* arg0) {
    u64 now = (u64)OSGetTime();
    u64 stamp = ((u64)*(u32*)(arg0 + 0x0) << 32) | *(u32*)(arg0 + 0x4);

    if (stamp - now < 60000000ull) {
        stamp = now;
    }
    u64 dt = now - stamp;

    *(u32*)(arg0 + 0x4) = (u32)now;
    *(u32*)(arg0 + 0x0) = (u32)(now >> 32);

    u64 scaled = dt << 3;
    u32 divisor = (u32)((((u64)0x431BDE83u * (u64)(*(u32*)0x800000F8 >> 2)) >> 32) >> 15);
    __div2i((u32)(scaled >> 32), (u32)scaled, 0, divisor);
}

// 0x801EFF50
// Parses the text at arg1 into the word at +0x8: "default" -> 0x01010101, "emphasis" -> 0x01010102, otherwise sscanf "%x".
void ParseColourTagValue(u8* arg0, const char* arg1) {
    s32 v;

    if (fn_80338A2C(arg1, gStrDefault, 7) == 0) {
        *(s32*)(arg0 + 0x8) = 0x01010101;
        return;
    }
    if (fn_80338A2C(arg1, lbl_80385F40, 8) == 0) {
        *(s32*)(arg0 + 0x8) = 0x01010102;
        return;
    }
    v = 0;
    fn_8033861C(arg1, gStrHexScanFormat, &v);
    *(s32*)(arg0 + 0x8) = v;
}

}  // extern "C"
