// Small accessors (real bodies, not tail calls): the saved options values (volumes, brightness,
// rumble) from the save block, the game progress marker, an entity's health, a prop's current
// and previous state, the string-hash validity test and the input gate. Each one reads a field
// at the offset in the comment; the save block is lbl_805FBBE0 (0x805FBBE0).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" u8* lbl_805FBBE0;          // 0x805FBBE0 (save block pointer)
extern "C++" u8  lbl_805FB25C[];        // 0x805FB25C (input gate word, written by the setter at 0x8010FDA4)

// 0x800FAB38
BOOL GetOptionsMusicVolume(void) {
    return (BOOL)*(u16*)(lbl_805FBBE0 + 0x916);
}

// 0x800FACB4
BOOL GetOptionsSfxVolume(void) {
    return (BOOL)*(u16*)(lbl_805FBBE0 + 0x914);
}

// 0x800FAE68
BOOL GetOptionsVoiceVolume(void) {
    return (BOOL)*(u16*)(lbl_805FBBE0 + 0x918);
}

// 0x800FB24C
BOOL GetOptionsBrightness(void) {
    return (BOOL)*(u16*)(lbl_805FBBE0 + 0x91A);
}

// 0x800FB42C
u32 GetOptionsRumble(void) {
    return (u32)*(u8*)(lbl_805FBBE0 + 0x91C);
}

// 0x80221E90
BOOL GetGameProgressMarker(void) {
    return (BOOL)*(s32*)(lbl_805FBBE0 + 0x118);
}

// 0x800E8430
f32 GetEntityHealth(void* a3) {
    // the entity keeps a pointer to its data at +4; the health is the float at +0x24 of that data
    u8* data = *(u8**)((u8*)a3 + 4);
    return *(f32*)(data + 0x24);
}

// 0x8006BB24
BOOL GetPropCurrentState(u32 a3) {
    u8* data = *(u8**)((u8*)(uintptr_t)a3 + 4);
    return (BOOL)*(u8*)(data + 0x35);
}

// 0x8006BB30
BOOL GetPropPreviousState(u32 a3) {
    u8* data = *(u8**)((u8*)(uintptr_t)a3 + 4);
    return (BOOL)*(u8*)(data + 0x36);
}

// 0x800747E4
s32 StringHashValid(u32 a3) {
    // 1 when a3 is non-zero, 0 when it is zero: the top bit of (-a3 | a3) is set exactly then
    u32 x = (0u - a3) | a3;
    return (s32)(x >> 31);
}

// 0x80111704
s32 CanProcessInput(void) {
    return *(s32*)lbl_805FB25C == 0;
}
