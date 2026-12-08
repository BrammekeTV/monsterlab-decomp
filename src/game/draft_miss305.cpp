// Mixed leftovers: record constructors, tree insert, UI texture lookups, direction -> angles.
#include "types.h"
#include "game/part.h"

extern "C" {

void* SharedTexture_FindOrRegister(char* name, s32 flags);                       // 0x801094F4

int   SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EFC

extern const char* gBadgeIconPrefix;    // 0x805F8F50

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
