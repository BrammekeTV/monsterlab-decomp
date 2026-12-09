// Functions from the miss41 draft batch, rewritten and checked against the asm.
#include "types.h"
#include <math.h>
#include <string.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

// Callees and globals used by this file.
s32       GetRegion(void);

int       SysSprintf(char* buf, const char* fmt, ...);
void*     TextureLoadShared(const char* name);

const char* SplashScreen_BuildAssetName(u32 a0, s32 lang, s32 flag);

extern "C++" s32   gTextLanguage;

extern void* gSplashScreenSlots[];

// 0x801B6DB0
// Sets (a1 != 0) or clears bit 0x2 in the render flags of object a0 and its sub-record at +4.
void SetRenderFlag(void* a0, u32 a1) {
    u8* obj = (u8*)a0;
    if (a1 != 0) {
        if ((*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* t = (u8*)(*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj);
            *(s32*)(t + 0x8) |= 2;
        }
        u8* sub = *(u8**)(obj + 0x4);
        *(s32*)(sub + 0x20) |= 2;
        return;
    }
    if ((*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj) != NULL) {
        u8* t = (u8*)(*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj);
        *(s32*)(t + 0x8) &= ~2;
    }
    u8* sub = *(u8**)(obj + 0x4);
    *(s32*)(sub + 0x20) &= ~2;
}

// 0x800FA860
// Builds the splash screen texture path for index a0 (region-dependent) and stores the texture
// in slot a1 (only slots 0..2).
void SetupSplashScreen(u32 a0, BOOL a1) {
    char buf[0x10C];   // stack space r1+0x8..r1+0x113
    if ((u32)a1 <= 2u) {
        s32 isDefaultRegion = (GetRegion() == 0);
        SysSprintf(buf, "%s", "ui/msa_legal/");
        strcat(buf, SplashScreen_BuildAssetName(a0, gTextLanguage, isDefaultRegion));
        gSplashScreenSlots[a1] = TextureLoadShared(buf);
    }
}

}  // extern "C"
