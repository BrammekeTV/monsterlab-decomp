// Ingredient selection script callbacks in 0x80111Axx and 0x801124xx: start and end the lab's
// ingredient selection, confirm or cancel it, and query the selected key and secondary
// ingredients, the selected part and the enhancement defect. Each callback forwards its
// arguments unchanged to the implementation at the address given in the comment.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void fn_80119798(u8* lab);   // 0x80119798  start the ingredient selection (lab_books_e.cpp)
BOOL fn_80119B00(void);      // 0x80119B00  both list records hold a valid entry (small_8011.cpp)
BOOL fn_80119B38(void);      // 0x80119B38  the selection is blocked by madness (small_8011.cpp)
void fn_80119BA8(void);      // 0x80119BA8  cancel the selection (lab_books_e.cpp)
void fn_80119BFC(void);      // 0x80119BFC  confirm the selection (lab_books_e.cpp)
}

// 0x80111A70
void StartIngredientsSelection(u32 a3) {
    fn_80119798((u8*)(uintptr_t)a3);
}

// 0x801124A4
s32 SelectedIngredientsValid(void) {
    return fn_80119B00();
}

// 0x801124A8
s32 SelectedIngredientsMadnessTooHigh(void) {
    return fn_80119B38();
}

// 0x801124B4
void CancelIngredientSelection(void) {
    fn_80119BA8();
}

// 0x801124B8
void ConfirmIngredientSelection(void) {
    fn_80119BFC();
}
