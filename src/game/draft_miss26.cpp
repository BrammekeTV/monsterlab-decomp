// Tutorial / part-selection callbacks (LT_*) and object kill helpers (KillX), verified against asm.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

void UpdateAllZoneEntities(void);  // 0x80010228 (C++ linkage, defined in game_flow.cpp)

extern "C" {

void Prop_ClearHighlight(u8* obj);                    // 0x8006C6AC
void fn_8006CB54(u8* out, u8* obj);           // 0x8006CB54 (writes a vec3)

extern u8*  lbl_805FAF78;                     // 0x805FAF78 (part-selection state pointer)

extern f32  lbl_805FC894;                     // 0x805FC894 (float constant, 1.0f)
}

extern "C" {

// 0x8001D3F4
// Clears the highlight state of the five part slots and refreshes the zone entities.
void KillHighlights(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return;
    *(s32*)(hl + 0xA80) = -1;
    for (s32 i = 0; i < 5; i++) {
        u8* a = *(u8**)(*(u8**)hl + i * 4 + 0xC50);
        if (a != NULL) Prop_ClearHighlight(a);
        u8* b = *(u8**)(hl + i * 0x1A4 + 0x1A8);
        if (b != NULL) {
            Prop_ClearHighlight(b);
            f32 v[4];
            fn_8006CB54((u8*)v, b);
            v[3] = lbl_805FC894;
            u8* d = *(u8**)(b + 0x90);
            *(f32*)(d + 0x38) = v[0];
            *(f32*)(d + 0x3C) = v[1];
            *(f32*)(d + 0x40) = v[2];
            *(f32*)(d + 0x44) = v[3];
        }
    }
    UpdateAllZoneEntities();
}

}  // extern "C"
