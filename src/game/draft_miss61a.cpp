#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash

extern "C" {

void TextureOwner_ReleaseSlot(u8* mgr, u8* tex);     // 0x8016964C
u8*  TextureRecord_ReadFromStream(u8* a, u8* b, s32 c);  // 0x801840E4
void TextureRelease(void* tex);         // 0x80184028

}

extern "C" {

// 0x8016B724
u8* ChunkReader_ReadTexture(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x4) += 8;
    u8* tex = TextureRecord_ReadFromStream(arg1, arg0 + 0x4, arg2);
    if (tex != NULL && arg1 != NULL) {
        TextureOwner_ReleaseSlot(arg1, tex);
        s32 refs = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = refs;
        if (refs == 0) TextureRelease(tex);
    }
    return tex;
}

}  // extern "C"
