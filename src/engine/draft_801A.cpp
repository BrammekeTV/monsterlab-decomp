// UI element functions in 0x801Axxxx: screen copy pass, slideshow, model and entity elements.
#include "types.h"
#include "revolution.h"

extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFnI)(void*, s32);
typedef void (*VFnF)(void*, f32);

typedef void (*VFnII)(void*, s32, s32);

extern "C" {

u8*     StridedArray_GetAt(u8* list, s32 index);                         // 0x8019552C
s32    fn_8019555C(u8* list);                                    // 0x8019555C
u8*    UIGridItem_FindGroupType(u8* element, s32 type);                       // 0x801A9EFC

void   UISetText(void* element, const char* text, s32 mode);      // 0x8019EFC8

char lbl_805F94A8[8]; ORIG(0x805F94A8)

// The following functions operate on the cells owned by a UIGrid.  The grid stores
// its dimensions at +0x13C/+0x140, the current cell at +0x14C/+0x150 and the
// scroll offset at +0x15C/+0x160.
static u8* UIGridCell(u8* grid, s32 index) {
    u8** slot = (u8**)StridedArray_GetAt(*(u8**)(grid + 0x1BC), index);
    return slot != NULL ? *slot : NULL;
}

// 0x801A7490
s32 UIGrid_SetTextListImpl(u8* grid, const char* const* strings, s32 limit) {
    if (strings == NULL) return -2;
    (*(VFnF*)(*(u8**)(grid + 0x138) + 0x18))(grid, 0.0f);
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    s32 used = 0;
    s32 stringIndex = 0;
    for (s32 i = 0; i < count && used < limit; i++) {
        u8* cell = UIGridCell(grid, i);
        const char* text = strings[stringIndex];
        if (cell != NULL) {
            u8* label = UIGridItem_FindGroupType(cell, 1);
            if (label != NULL) {
                if (text == NULL) {
                    (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 1);
                    UISetText(label, (const char*)&lbl_805F94A8, 0);
                } else {
                    (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 1);
                    UISetText(label, text, 0);
                }
                used++;
                stringIndex++;
            }
        }
    }
    (*(VFnF*)(*(u8**)(grid + 0x138) + 0x18))(grid, 0.0f);
    return 0;
}

}  // extern "C"
