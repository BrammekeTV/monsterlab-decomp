// Mixed leftovers: record constructors, tree insert, UI texture lookups, direction -> angles.
#include "types.h"
#include "game/part.h"

extern "C" {
u8*   CameraMode_Construct(u8* arg0, s32 arg1);                          // 0x800DEC78

void* SharedTexture_FindOrRegister(char* name, s32 flags);                       // 0x801094F4

int   SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EFC

extern u8 lbl_80360200[];           // 0x80360200 (vtable)

extern const char* gBadgeIconPrefix;    // 0x805F8F50

// 0x800E5550
// Constructor: base init with kind 0x10, sets the vtable, zeroes the float block, scale = 1.
void CIPanner_Construct(u8* p) {
    CameraMode_Construct(p, 0x10);
    *(f32*)(p + 0x68) = 0.0f;
    *(void**)p = lbl_80360200;
    *(f32*)(p + 0x6C) = 0.0f;
    *(f32*)(p + 0x70) = 0.0f;
    *(f32*)(p + 0x74) = 0.0f;
    *(f32*)(p + 0x78) = 0.0f;
    *(f32*)(p + 0x7C) = 0.0f;
    *(f32*)(p + 0x80) = 0.0f;
    *(f32*)(p + 0x84) = 0.0f;
    *(f32*)(p + 0x88) = 0.0f;
    *(f32*)(p + 0x98) = 0.0f;
    *(f32*)(p + 0x9C) = 0.0f;
    *(f32*)(p + 0xA0) = 0.0f;
    *(u8*)(p + 0xA4) = 0;
    *(s32*)(p + 0x64) = 0;
    *(s32*)(p + 0x60) = 0;
    *(s32*)(p + 0x5C) = 0;
    *(s32*)(p + 0x58) = 0;
    *(f32*)(p + 0x44) = 1.0f;
}

// 0x8011CC5C
// Looks up the badge texture "<prefix>inventory_badge_%03d" for entry idx (0x18-byte records at
// db+0x10A8, id at +0x14), falling back to the placeholder badge.
void* PartFormatBadgeIconName(s32 idx) {
    char buf[0x100];
    u8* rec = *(u8**)(gGameDb->data + 0x10A8) + idx * 0x18;
    void* r;
    SysSprintf(buf, "%sinventory_badge_%03d", gBadgeIconPrefix, (s32)*(s16*)(rec + 0x14));
    r = SharedTexture_FindOrRegister(buf, 0);
    if (r == NULL) {
        SysSprintf(buf, "%sinventory_badge_placeholder", gBadgeIconPrefix);
        r = SharedTexture_FindOrRegister(buf, 0);
    }
    return r;
}

}  // extern "C"
