// Missing functions batch 18: operating table (lightning manager) setup/teardown, entity part and
// pooled entity callbacks, lab book teardown, rematch queries, debug stats overlay, defect textures.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

int    SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EFC

u8*   Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                           // 0x8005CA88

void*  TextureLoadShared(const char* name);                                // 0x80109330 (texture lookup by name)

extern const char gDefectTexturePathPieces[];          // 0x8036CF70 (defect texture path pieces)

extern const char gStrNotFound[];          // 0x80354800 ("Not found")
extern const char gStrNotFoundUpper[];          // 0x8035480C ("NOT FOUND")
extern const char gEmptyString[];          // 0x805F8200 (empty string)
extern u8   lbl_80359ED8[];                // 0x80359ED8 (vtable)
extern const char lbl_80359ECC[];          // 0x80359ECC ("projectile")

extern const char* gDefectText;           // 0x805FB258 (last defect text)

}

struct StringTable;
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" void* gStringTable2;         // 0x805FB90C

extern "C" {

// 0x80068EE8
// Script callback (type 0x7): constructs a projectile entity (base ctor, vtable lbl_80359ED8, child
// flags |= 0x80 and state 7), sets bits 3 of +0xB8 and names it "projectile". Always returns true.
u32 /*0x06*/ CreateProjectileEntityCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (obj != NULL) {
        Entity_Dynamic_Construct(obj, 7, NULL, 0);
        u8* child = *(u8**)(obj + 0x4);
        *(void**)obj = lbl_80359ED8;
        if (child != NULL) {
            *(u32*)(child + 0x1C) |= 0x80;
            *(u8*)(*(u8**)(obj + 0x4) + 0x34) = 7;
        }
    }
    *(u32*)(obj + 0xB8) |= 3;
    strcpy((char*)(obj + 0x108), lbl_80359ECC);
    return 1;
}

// 0x80116A20
// Looks up the texture of defect `arg0`: builds "<prefix><formatted defect record>" and finds it by
// name (falling back to "<prefix><default suffix>"), and stores the defect's display text (string
// table lookup of its name hash) in gDefectText.
void* DefectGetTexture(s32 arg0) {
    char sp128[0x100];
    char sp28[0x100];

    u8* e = *(u8**)(gGameDb->data + 0x31E8) + (arg0 << 5);
    u32 hash = *(u32*)(e + 0x8);
    SysSprintf(sp128, gDefectTexturePathPieces + 0x58, (s32)*(s8*)(e + 0x1C), *(s32*)(e + 0x14), *(s32*)(e + 0x10),
               *(s32*)(e + 0xC), *(s32*)(e + 0x8), *(s32*)(e + 0x4));
    strcpy(sp28, gDefectTexturePathPieces + 0x48);
    strcat(sp28, sp128);
    void* tex = TextureLoadShared(sp28);
    s32 id = TextIdFromHash(hash);
    const char* str;
    if (id == -1) {
        str = gStrNotFound;
    } else if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        u32 i = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && i < *(u32*)((u8*)gStringTable2 + 0xC)) str = arr[i];
        else str = gEmptyString;
    } else {
        const char** arr = *(const char***)((u8*)gStringTable + 0x0);
        if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) {
            str = arr[id];
        } else {
            str = gEmptyString;
            if (id == -1) str = gStrNotFoundUpper;
        }
    }
    gDefectText = str;
    if (tex == NULL) {
        strcpy(sp28, gDefectTexturePathPieces + 0x48);
        strcat(sp28, gDefectTexturePathPieces + 0x68);
        tex = TextureLoadShared(sp28);
    }
    return tex;
}

}  // extern "C"
