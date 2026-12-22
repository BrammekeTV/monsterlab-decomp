// Functions of src/game/draft_miss37.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Dtor used by the 0x988-byte save slot array (SaveSnapshot_Delete is declared with a u8* return in another file).
#define SAVE_SLOT_DTOR ((void (*)(void*, s32))SaveSnapshot_Delete)
#define SAVE_SLOT_CTOR ((void (*)(void))SaveSnapshot_Init)

// save.cpp defines these with C++ linkage.
BOOL SaveFileExists(const char* dir, const char* file);  // 0x80011960
s32 SaveGameRead(const char* name, void* data, u32 size);  // asm also passes r6=1; the definition takes 3 args

extern "C" {

// Callee prototypes. Definitions live in other files; types follow those definitions.
u32 LabBooks_SetSelectedRecipeItem(u8* p, s32 a4);                 // 0x8012006C (leaf/auto_03_8011F410_text.cpp)
void LabBooks_IncrementRecipeRow(u8* p, s32 arg1);                 // 0x801205EC
u32 LabBooks_IsValidRecipeIndex(s32 a3, s32 a4);                 // 0x8012078C (leaf/auto_03_8011F410_text.cpp)
u32 LabBooks_IsRecipePopupOn(s32 a3, s32 a4);                 // 0x801207B8 (leaf/auto_03_8011F410_text.cpp)
u32 LabBooks_SetRecipePopup(u8* p, s32 a4);                 // 0x801207D0 (leaf/auto_03_8011F410_text.cpp)
void SysExit_SetEnabled(s32 a3);                        // 0x80142870
void ConversationHud_Tick(void* w);                       // 0x800D81AC
void* MemAllocCounted(s32 n);                        // 0x801D40E0
void* TaskList_FindByKey(void* p, u32 hash, s32 size);  // 0x801E9D18
BOOL Task_IsValidId(u8* base, u16* id);             // 0x801E7460
s32 TaskList_RemoveHandle(void* list, void* handle);       // 0x801E9678
u8* SaveGetPlayerName(u8* s);                          // 0x8022E3DC
u8* SaveSnapshot_Init(u8* p);                          // 0x8022ED60 (slot array ctor)
u8* SaveSnapshot_Delete(u8* p, s32 del);                 // 0x8022ED98 (slot array dtor)
void SaveRestoreFromSnapshot(u8* p);                         // 0x8022EDD8
void* SaveFileData_Delete(u8* p, s32 del);               // 0x80123364
void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8
void fn_8032F358(void* obj, void* cb);           // 0x8032F358
void __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0
s32 ZoneSlot_Release(u8* world, s32 slot);                        // 0x80138380
void OSReturnToDataManager(void);
void operator_delete(void* p);                   // 0x801D426C
u32 RandomU32(void);                             // 0x80143460
s32 AnimSetFindClip(void* set, s32 anim);        // 0x801AC2FC
void PropPlayAnim(void* prop, int a, int b, BOOL once);  // 0x80069350
void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);
void SaveEndQuest(u8* s, BOOL abandon);          // 0x802229D8
void SaveReset(u8* s);                           // 0x80222300
void LabInventoryReset(u8* inv);                 // lab_inventory.cpp (takes the inventory block)
s32 SaveCurrentScoreSlot(u8* s);                 // 0x802255FC

extern "C++" void* gEventMgr;
extern u8 gGame[];
extern u8* gRobotTable[3];
extern u8* gLabBooksSections;
extern u8* gSaveTmpData;
extern u8* gTaskTable;
extern u8* gSaveSystem;
extern u8 gSaveErrorFlag;
extern s32 gSaveCurrentSlot;
extern s32 gRobotEvolutionLastRandom;
extern const char gSaveDirString[];
extern const char lbl_805F8FD8[];

// Shared recipe-popup check: vtable slot 0x28 of the object at gLabBooksSections+8, asked with hash 0x9C2C1CAF.
// Returns 0 when the table or the object is missing (the asm's null-check chain).
static s32 RecipePopupQuery(void) {
    u8* tbl = gLabBooksSections;
    u8* obj;
    if (tbl == NULL) return 0;
    obj = *(u8**)(tbl + 0x8);
    if (obj == NULL) return 0;
    return (*(s32 (**)(u8*, u32))(*(u8**)obj + 0x28))(obj, 0x9C2C1CAF);
}

// 0x80114D90
void Recipes_IncrementRow(s32 a0) {
    s32 r = RecipePopupQuery();
    if (r != 0) LabBooks_IncrementRecipeRow((u8*)(uintptr_t)r, a0);
}

// 0x801158F4
// Returns the recipe-popup query result for a0 via LabBooks_IsRecipePopupOn (0 when the popup is off).
s32 Recipes_IsRecipePopupOn(s32 a0) {
    s32 r = RecipePopupQuery();
    if (r != 0) return (s32)LabBooks_IsRecipePopupOn(r, a0);
    return 0;
}

// 0x80115868
// Returns the recipe validity result for a0 via LabBooks_IsValidRecipeIndex (0 when the popup query is off).
s32 Recipes_IsValidRecipe(s32 a0) {
    s32 r = RecipePopupQuery();
    if (r != 0) return (s32)LabBooks_IsValidRecipeIndex(r, a0);
    return 0;
}

// 0x801157E4
// Forwards a0 to LabBooks_SetSelectedRecipeItem as the selected list item when the popup query is on.
void Recipes_RenderList_SetSelectedItem(s32 a0) {
    s32 r = RecipePopupQuery();
    if (r != 0) LabBooks_SetSelectedRecipeItem((u8*)r, a0);
}

// 0x80115980
// Forwards a0 to LabBooks_SetRecipePopup to set the recipe popup when the popup query is on.
void Recipes_SetRecipePopup(s32 a0) {
    s32 r = RecipePopupQuery();
    if (r != 0) LabBooks_SetRecipePopup((u8*)r, a0);
}









extern "C" void PortModGrantLoaded(void);   // src/port/port_modgrant.cpp








}  // extern "C"
