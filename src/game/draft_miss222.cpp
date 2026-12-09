// Small functions from the draft_miss222 batch: slot-array helpers, a controller reset,
// a world-entity lookup, and a few flag and state helpers.
#include "types.h"

typedef s32 (*VCallS32)(u8*);
typedef u8* (*VCallPtr)(u8*);

extern "C" {

void  fn_800A63B4(u8* p);                       // 0x800A63B4 (small_800A.cpp)
u8*   fn_80138864(u8* p, s32 idx);              // 0x80138864
s32   Zone_IndexFromId(s32 zone);                    // 0x801D3A60
u8*   GetGlobalSettings(void);                  // 0x801D2BF8 (world_alloc.cpp)
void* memcpy(void* d, const void* s, u32 n);
}

extern u8 gWorldState[];          // 0x803E6D00 (holds the world pointer)

extern f32 lbl_805FDE98;          // 0x805FDE98 (float constant)

extern "C" {

// 0x800A4320
// Checks the current entry in the list at +0x338 against the value at arg1; when the
// test passes it calls fn_800A63B4 on that entry and advances the index at +0x360.
s32 fn_800A4320(u8* arg0, f32* arg1) {
    s32 idx = *(s32*)(arg0 + 0x360);

    if (idx < *(s32*)(arg0 + 0x26C)) {
        u8* elem = *(u8**)(arg0 + 0x338 + idx * 4);
        u8* rec = *(u8**)(elem + 0x4);

        if ((*arg1 - lbl_805FDE98) > *(f32*)(rec + 0x0)) {
            fn_800A63B4(elem);
            *(s32*)(arg0 + 0x360) = *(s32*)(arg0 + 0x360) + 1;
        }
    }
    return 0;
}

// 0x80107120
// Reads the world's +0x24 count; the entity sync loop that follows it is unreachable in the
// original (the branch skips it), so nothing else happens.
void fn_80107120(void) {
    u8* world = *(u8**)gWorldState;
    s32 count = *(s32*)(world + 0x24);

    (void)count;
}

// 0x8012847C
// Detaches the object from its owner: when bit 2 of arg1 is set and the owner's vtable call
// at +0xC succeeds, clears bit 1 in the returned sub-object's +0x8. Then clears arg1 bits
// in the flags at +0x20 of the object at +0x4.
void fn_8012847C(u8* arg0, u32 arg1) {
    if (arg1 & 2) {
        if ((*(VCallS32*)(*(u8**)arg0 + 0xC))(arg0) != 0) {
            u8* sub = (*(VCallPtr*)(*(u8**)arg0 + 0xC))(arg0);
            *(u32*)(sub + 0x8) &= ~2u;
        }
    }
    {
        u8* obj = *(u8**)(arg0 + 0x4);
        *(u32*)(obj + 0x20) &= ~arg1;
    }
}

// 0x80132FE4
// For each of the three slots: when a source entry is present, creates an entry from the
// matching record (fn_80138864), copies its fields, and copies the source data block into the
// buffer the entry points to, sized by the global settings.
void fn_80132FE4(u8* arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        u8* src = *(u8**)(arg0 + i * 4 + 0x14);
        u8* rec = arg0 + i * 0x30;

        if (src != 0) {
            u8* dst = fn_80138864(arg0, Zone_IndexFromId(*(s32*)(src + 0x18)));
            u8* gs;

            *(s32*)(dst + 0x0) = *(s32*)(rec + 0x20);
            *(s32*)(dst + 0x4) = *(s32*)(rec + 0x24);
            *(s32*)(dst + 0x8) = *(s32*)(rec + 0x28);
            *(s32*)(dst + 0xC) = *(s32*)(rec + 0x2C);
            *(s32*)(dst + 0x10) = *(s32*)(rec + 0x30);
            *(f32*)(dst + 0x14) = *(f32*)(rec + 0x34);
            *(u16*)(dst + 0x18) = *(u16*)(rec + 0x38);
            *(s32*)(dst + 0x1C) = *(s32*)(rec + 0x3C);
            *(s32*)(dst + 0x20) = *(s32*)(rec + 0x40);
            *(s32*)(dst + 0x24) = *(s32*)(rec + 0x44);
            *(void**)(dst + 0x28) = *(void**)(rec + 0x48);
            *(s32*)(dst + 0x2C) = *(s32*)(rec + 0x4C);
            gs = GetGlobalSettings();
            memcpy(*(void**)(dst + 0x28), src, *(s32*)(gs + 0x34) * 0x54 + 0x148);
        }
    }
}

}  // extern "C"
