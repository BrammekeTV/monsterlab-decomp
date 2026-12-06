// Misc object functions: bug-catching minigame setup, object reset/activate, active-character
// list registration, and locator effect update.
#include <stdint.h>

#include "types.h"

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

extern "C" {

u32  RandomU32(void);                                              // 0x80143460

u32  StringHash(const char* s);                                    // 0x801EB704

extern u8  gWorldState[];      // 0x803E6D00 (first word: world block pointer)

// 0x800294BC
// Bug-catching setup: stores the owner/target pointers, derives two radii from the target's
// size (max of +0x74/+0x78 scaled by 0.6/0.7 and halved), offsets the second object's +0x70,
// randomizes a speed factor, then finds the "bug_catchingA" object in the current zone.
void BugCatchTarget_Setup(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4) {
    *(u8**)(arg0 + 0x114) = arg2;
    *(u8**)(arg0 + 0x118) = arg3;
    *(s32*)(arg0 + 0x8) = arg4;
    *(u8**)(arg0 + 0x104) = arg1;

    f32 a = *(f32*)(arg1 + 0x74);
    f32 b = *(f32*)(arg1 + 0x78);
    f32 m = (a > b) ? a : b;
    *(f32*)(arg0 + 0x34) = (f32)(0.6 * (f64)m * 0.5);

    u8* o2 = *(u8**)(arg0 + 0x114);
    f32 c = *(f32*)(o2 + 0x74);
    f32 d = *(f32*)(o2 + 0x78);
    f32 m2 = (c > d) ? c : d;
    *(f32*)(arg0 + 0x38) = (f32)(0.7 * (f64)m2 * 0.5);

    *(f32*)(*(u8**)(arg0 + 0x114) + 0x70) = (f32)(0.1 + (f64)*(f32*)(*(u8**)(arg0 + 0x104) + 0x70));

    f32 r = 2.3283064e-10f * (f32)RandomU32();
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0x34) * (1.0f + (1.0f + ((5.0f - 1.0f) * r)));

    u32 hash = StringHash("bug_catchingA");
    u8* slot = *(u8**)(*(u8**)gWorldState + 0x1A4) + ((gZoneResourceSize * 2) - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 0x4); i++) {
        for (s32 j = 0; j < *(s32*)(slot + 0x98); j++) {
            u8* ent = *(u8**)(*(u8**)(slot + 0x12C) + j * 4);
            u8* info = *(u8**)(ent + 0x9C);
            u32 h = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            if (hash == h) *(u8**)(arg0 + 0x120) = ent;
        }
    }
}

}  // extern "C"
