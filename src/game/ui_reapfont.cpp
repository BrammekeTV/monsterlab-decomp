#include "types.h"

extern "C" {
void operator_delete(void* p);                                    // 0x801D426C

void TextureRelease(void* tex);                                   // 0x80184028

extern u8 gUIReapFontVtable[];          // 0x803821D0 (vtable)
}

extern "C" void* FontDrawString(u8*, u8*, u32, u32, u32, u32);

extern "C" void TextureSlot_Release(void*);

extern "C" {
// 0x80196F1C
// Deleting destructor: sets the font vtable, drops the texture reference held at +0x8, frees if del > 0.
void* UIReapFont_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* ref = *(u8**)(arg0 + 0x8);
        *(void**)arg0 = gUIReapFontVtable;
        if (ref != NULL) {
            u8* tex = *(u8**)(ref + 0x4);
            s32 rc = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = rc;
            if (rc == 0) {
                TextureRelease(tex);
            }
            *(void**)(ref + 0x4) = NULL;
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x80196FB0
extern "C" void* UIReapFont_DrawString(u8* a3, u8* a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) {  // lint:ok FontDrawString is FontDrawString in the asm
    return FontDrawString(*(u8**)(a3 + 8), a4, a6, a7, a8, a9);
}

// 0x801970A4
extern "C" void UIReapFont_Release(u8* a3) { TextureSlot_Release(*(void**)(a3 + 8)); }  // lint:ok TextureSlot_Release is TextureSlot_Release in the asm

// 0x801970AC
// True when the block at +0x8 of a3 has both of its counts at +0x4 and +0x8 set.
extern "C" s32 UIReapFont_IsLoaded(u8* a3) {
    u8* block = *(u8**)(a3 + 0x8);
    if (*(s32*)(block + 0x4) == 0) {
        return 0;
    }
    if (*(s32*)(block + 0x8) == 0) {
        return 0;
    }
    return 1;
}
