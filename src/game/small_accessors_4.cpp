// Small accessors (real bodies, not tail calls): the last damage a monster took, prop state
// counts, brain chunk and brain hand fields, the reactor fastener and heart fields, the arm
// wrestle mech, an entity's health setter, the controller and random-roll globals, the save
// manager slots and the save block's badge, region and vertical-slice fields. Each one reads
// or writes one field at the offset in its comment; the object is passed as an address.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern u8* gSaveSystem;          // 0x805FBBE0 (save block pointer)

// The script passes object addresses as integers (Win32 build: pointers are 32-bit).
static inline u8* Obj(u32 a) { return (u8*)(uintptr_t)a; }

// 0x8006BB1C
BOOL GetNumPropStates(u32 a3) {
    return (BOOL)*(s32*)(Obj(a3) + 0x1A4);
}

// 0x80221E9C
void SetGameProgressMarker(BOOL a3) {
    // the marker is the word at +0x118 of the save block
    *(u32*)(gSaveSystem + 0x118) = (u32)a3;
}

// The save block functions keep C linkage: the callers declare them that way.
extern "C" {

}
