// Mixed small/medium functions: battle character render passes (0x8003ED08, 0x8003F1B8), a
// zone-slot object constructor (0x800DB9A4), a stat-table init (0x80122220), an entity zone
// switch (0x80128348), a light-table accumulator (0x80133A84) and the zone-slot lookups
// (0x80137684, 0x80138964).
#include "types.h"
#include <math.h>

extern "C" {

}

extern "C" {

u8*    GetGlobalSettings(void);                                     // 0x801D2BF8

void fn_8006D774(u8* p);                              // 0x8006D774

extern u8   gWorldState[];         // 0x803E6D00 (first word: world block pointer)

extern u8   lbl_803E6C20[];        // 0x803E6C20 (4 records of 0x1C bytes)

}
extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

// Is slot a valid zone-slot index (0 .. total of the 13 global-settings counters)?
static BOOL SlotInRange(s32 slot) {
    BOOL ok = FALSE;
    if (slot >= 0) {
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
        if (slot < m + (l + (k + (j + (i + (h + (g + (f + (e + (d + (c + (b + a))))))))))))
            ok = TRUE;
    }
    return ok;
}

extern "C" {

// 0x80122220
// Fills the four 0x1C-byte records at lbl_803E6C20 with per-level values: three floats at
// +0xC/+0x10/+0x14, a halfword at +0x1A and the constant 0xB at +0x18.
void fn_80122220(void) {
    u8* r = lbl_803E6C20;
    for (s32 i = 0; i < 4; i++) {
        switch (i + 1) {
        case 1: *(f32*)(r + 0xC) = 4.0f; break;
        case 2: *(f32*)(r + 0xC) = 4.0f; break;
        case 3: *(f32*)(r + 0xC) = 6.0f; break;
        case 4: *(f32*)(r + 0xC) = 10.0f; break;
        default: *(f32*)(r + 0xC) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(f32*)(r + 0x10) = 5.0f; break;
        case 2: *(f32*)(r + 0x10) = 8.0f; break;
        case 3: *(f32*)(r + 0x10) = 20.0f; break;
        case 4: *(f32*)(r + 0x10) = 30.0f; break;
        default: *(f32*)(r + 0x10) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(f32*)(r + 0x14) = 10.0f; break;
        case 2: *(f32*)(r + 0x14) = 10.0f; break;
        case 3: *(f32*)(r + 0x14) = 15.0f; break;
        case 4: *(f32*)(r + 0x14) = 20.0f; break;
        default: *(f32*)(r + 0x14) = 0.0f; break;
        }
        switch (i + 1) {
        case 1: *(u16*)(r + 0x1A) = 3; break;
        case 2: *(u16*)(r + 0x1A) = 2; break;
        case 3: *(u16*)(r + 0x1A) = 4; break;
        case 4: *(u16*)(r + 0x1A) = 5; break;
        default: *(u16*)(r + 0x1A) = 0; break;
        }
        *(u16*)(r + 0x18) = 0xB;
        r += 0x1C;
    }
}

// 0x80137684
// For the zone assigned to the given slot, walks all its objects (first the table at
// +0x8C/+0x120, then the extra table at +0x90/+0x12C) and calls fn_8006D774 for those whose
// record has flags 0x100 (+0x1C) and bit 0 (+0x20) set, with an owner (+4) that also has 0x100.
void fn_80137684(u8* world, s32 slot) {
    s32 zone = SlotInRange(slot) ? *(s32*)(*(u8**)(world + 0xB0) + slot * 0x30 + 0x8) : -2;
    if (zone > 0) {
        s32 off4 = 0;
        s32 off64 = 0;
        u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
        for (s32 n = 0; n < total; n++) {
            res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 first = *(s32*)(res + 0x94);
            u8* ent;
            u8* rec;
            if (n < first) {
                ent = *(u8**)(*(u8**)(res + 0x120) + off4);
                rec = *(u8**)(res + 0x8C) + off64;
            } else {
                s32 m = n - first;
                ent = *(u8**)(*(u8**)(res + 0x12C) + m * 4);
                rec = *(u8**)(res + 0x90) + (m << 6);
            }
            if ((*(u32*)(rec + 0x1C) & 0x100) != 0 && (*(u32*)(rec + 0x20) & 1) != 0 && ent != NULL) {
                u8* owner = *(u8**)(ent + 0x4);
                if (owner != NULL && (*(u32*)(owner + 0x1C) & 0x100) != 0) {
                    fn_8006D774(ent);
                }
            }
            off64 += 0x40;
            off4 += 4;
        }
    }
}

}
