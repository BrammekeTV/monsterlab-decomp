// The last two functions that were generated src/leaf wrappers: a render-budget helper that reads the
// processor interface's FIFO write pointer, and a save-manager string getter that hands out an address.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* lbl_805FB2D0;

// Bytes between the display-list record's start pointer (*p) and the GX FIFO write pointer (the PI register
// at 0xCC003014 holds the physical address, so it is mapped back to the 0x80000000 cached range).
// 0x8015BA30
extern "C" s32 DisplayList_BytesWritten(void* p) {
    u32 wr = *(volatile u32*)(uintptr_t)0xCC003014u;
    return (s32)(((wr & 0x0FFFFFFFu) | 0x80000000u) - *(u32*)p);
}

// Name of the saved player in the temporary save slot a3 (slots are 0x988 bytes, the name is at +0xE00).
// The script value is the 32-bit address of the name.
// 0x801242D0
BOOL SaveManager_GetPlayerNameFromTmp(s32 a3) {
    return (BOOL)(uintptr_t)(lbl_805FB2D0 + a3 * 0x988 + 0xE00);  // lint:ok script values are 32-bit addresses
}
