// Small accessors (real bodies, not tail calls): the last damage a monster took, prop state
// counts, brain chunk and brain hand fields, the reactor fastener and heart fields, the arm
// wrestle mech, an entity's health setter, the controller and random-roll globals, the save
// manager slots and the save block's badge, region and vertical-slice fields. Each one reads
// or writes one field at the offset in its comment; the object is passed as an address.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern u8 lbl_805FB1A1;        // 0x805FB1A1 (camera moving flag)
extern s32 gSaveContinueSlot;        // 0x805FB2CC (continue slot)
extern s32 gSaveCurrentSlot;        // 0x805FB2C8 (current slot)

extern u8* gSaveSystem;          // 0x805FBBE0 (save block pointer)

// The script passes object addresses as integers (Win32 build: pointers are 32-bit).
static inline u8* Obj(u32 a) { return (u8*)(uintptr_t)a; }

// 0x8006BB1C
BOOL GetNumPropStates(u32 a3) {
    return (BOOL)*(s32*)(Obj(a3) + 0x1A4);
}

// 0x800F656C
u32 IsCameraMoving(void) {
    return (u32)*(u8*)((u8*)&lbl_805FB1A1);
}

// 0x801038B0
s32 SaveManager_GetContinueSlot(void) {
    return *(s32*)((u8*)&gSaveContinueSlot);
}

// 0x801038B8
s32 SaveManager_GetCurrentSlot(void) {
    return *(s32*)((u8*)&gSaveCurrentSlot);
}

// 0x80221E9C
void SetGameProgressMarker(BOOL a3) {
    // the marker is the word at +0x118 of the save block
    *(u32*)(gSaveSystem + 0x118) = (u32)a3;
}

// The save block functions keep C linkage: the callers declare them that way.
extern "C" {

}
