// Ingredient selection script callbacks in 0x80111Axx and 0x801124xx: start and end the lab's
// ingredient selection, confirm or cancel it, and query the selected key and secondary
// ingredients, the selected part and the enhancement defect. Each callback forwards its
// arguments unchanged to the implementation at the address given in the comment.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void IngredientSelection_Start(u8* lab);   // 0x80119798  start the ingredient selection (lab_books_e.cpp)
BOOL IngredientSelection_IsValid(void);      // 0x80119B00  both list records hold a valid entry (small_8011.cpp)
BOOL IngredientSelection_MadnessTooHigh(void);      // 0x80119B38  the selection is blocked by madness (small_8011.cpp)
void IngredientSelection_Cancel(void);      // 0x80119BA8  cancel the selection (lab_books_e.cpp)
void IngredientSelection_Confirm(void);      // 0x80119BFC  confirm the selection (lab_books_e.cpp)
}

// 0x80111A70
void StartIngredientsSelection(u32 a3) {
    IngredientSelection_Start((u8*)(uintptr_t)a3);
}

// 0x801124A4
s32 SelectedIngredientsValid(void) {
    return IngredientSelection_IsValid();
}

// 0x801124A8
s32 SelectedIngredientsMadnessTooHigh(void) {
    return IngredientSelection_MadnessTooHigh();
}

// 0x801124B4
void CancelIngredientSelection(void) {
    IngredientSelection_Cancel();
}

// 0x801124B8
void ConfirmIngredientSelection(void) {
    IngredientSelection_Confirm();
}
