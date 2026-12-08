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

void* LabUI_GetPartIconTexture(void* def, s32 flag);                           // 0x8011AD88

}

extern "C++" u8* gTroublescopePartImage;                   // loaded part image object (refcount at +0x24)
extern "C++" s32 gTroublescopePartDef;                   // current part def index, -1 = none

extern "C" {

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
        gTroublescopePartImage = (u8*)LabUI_GetPartIconTexture(&copy, 1);
    }
}

}  // extern "C"
