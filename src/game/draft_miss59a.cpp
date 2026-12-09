// Draft fixes (miss59a): robot evolution callbacks, small float helpers, zone and
// section-table lookups, and a few event/effect utilities. Verified against dump.sh.
#include "types.h"
#include <math.h>

extern "C++" f32 lbl_805FEC10;             // float constant

extern "C++" f32 lbl_803E6A48[];           // float table (4 entries)
extern "C++" u8* lbl_805FB240;             // pointer to a table with count at +0xC
extern "C++" u8 gScriptCtx[];            // table, sub-object at +4

extern "C" {

}

extern "C" {

// 0x8010A678
// Adds the offset table lbl_803E6A48 to the vector at (gScriptCtx[1]+4) and writes the
// result (4 floats, last one plus lbl_805FEC10) into +0x10..+0x1C of each non-null entry
// of the list at lbl_805FB240 (count at +0xC, pointers from +0x14).
void fn_8010A678(void) {
    u8* list = lbl_805FB240;
    if (list == 0) {
        return;
    }
    u8* a = *(u8**)(gScriptCtx + 4);
    if (a == 0) {
        return;
    }
    f32* v = *(f32**)(a + 4);
    f32 x = lbl_803E6A48[0] + v[0];
    f32 y = lbl_803E6A48[1] + v[1];
    f32 z = lbl_803E6A48[2] + v[2];
    f32 w = lbl_803E6A48[3] + lbl_805FEC10;

    s32 count = *(s32*)(list + 0xC);
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(list + 0x14 + i * 4);
        if (e != 0) {
            *(f32*)(e + 0x10) = x;
            *(f32*)(e + 0x14) = y;
            *(f32*)(e + 0x18) = z;
            *(f32*)(e + 0x1C) = w;
        }
    }
}

}  // extern "C"
