// Troublescope part-picker state (gTroublescopeState), its part-image load/unload, the UI screen and
// element helpers (0x8001xxxx-0x8019xxxx), a 20-slot table search (0x800D3C60) and a CRC-32 helper
// (0x80143974). Verified against the asm.
//
// Note: the state struct and the save-block table hold 32-bit guest values, so 4-byte slots are
// read as u32 and turned into pointers with TsHandle (PC port needs a handle mapping there).
#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void TextureRelease(void* tex);                                   // 0x80184028

void* fn_8011AD88(void* def, s32 flag);                           // 0x8011AD88

}

extern "C++" u8* gTroublescopePartImage;                   // loaded part image object (refcount at +0x24)
extern "C++" s32 gTroublescopePartDef;                   // current part def index, -1 = none

extern "C++" u32 gCrc32Table[];                 // CRC-32 table, 256 entries

extern "C" {

// 0x800D3C60
// Searches 20 in-use slots (flag byte at +0x5748, slot k at +(k+1)*0x428) in ascending order for
// the one whose field at +0x24 equals path. On a match clears its flag and returns db + k,
// otherwise returns db. f1/f2 (a, b) are not read by the asm.
s32 ObjDbReleasePath(void* db, void* path, f32 a, f32 b) {
    u8* arg0 = (u8*)db;
    u8* arg1 = (u8*)path;
    (void)a;
    (void)b;
    for (s32 k = 0; k < 0x14; k++) {
        if (*(u8*)(arg0 + 0x5748 + k) == 0) continue;
        if (arg1 == arg0 + (k + 1) * 0x428 + 0x24) {
            *(u8*)(arg0 + 0x5748 + k) = 0;
            return (s32)(uintptr_t)(arg0 + k);  // lint:ok (guest address value, as the caller uses it)
        }
    }
    return (s32)(uintptr_t)arg0;  // lint:ok (guest address value)
}

// 0x80143974
// CRC-32 (reflected, poly 0xEDB88320) of len bytes at data, continuing from seed. NULL data gives 0.
// Length is compared as signed (ble in the asm): len <= 0 returns the seed unchanged.
u32 Crc32Update(s32 seed, void* data, u32 len) {
    const u8* buf = (const u8*)data;
    if (buf == NULL) return 0;
    u32 c = (u32)seed ^ 0xFFFFFFFFu;
    if ((s32)len > 0) {
        for (u32 i = 0; i < len; i++) {
            c = (c >> 8) ^ gCrc32Table[(c ^ buf[i]) & 0xFF];
        }
    }
    return c ^ 0xFFFFFFFFu;
}

// 0x8001FB88
// Releases the previous part image (refcount at +0x24, freed at zero), then loads the image for
// the current part def into gTroublescopePartImage.
void Troublescope_LoadPartImage(void) {
    if (gTroublescopePartImage != NULL) {
        s32 refs = *(s32*)(gTroublescopePartImage + 0x24) - 1;
        *(s32*)(gTroublescopePartImage + 0x24) = refs;
        if (refs == 0) TextureRelease(gTroublescopePartImage);
        gTroublescopePartImage = NULL;
    }
    if (gTroublescopePartDef != -1) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, gTroublescopePartDef);
        PartDef copy = def;
        gTroublescopePartImage = (u8*)fn_8011AD88(&copy, 1);
    }
}

}  // extern "C"
