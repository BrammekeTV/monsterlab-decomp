// Small accessors (real bodies, not tail calls): the last damage a monster took, prop state
// counts, brain chunk and brain hand fields, the reactor fastener and heart fields, the arm
// wrestle mech, an entity's health setter, the controller and random-roll globals, the save
// manager slots and the save block's badge, region and vertical-slice fields. Each one reads
// or writes one field at the offset in its comment; the object is passed as an address.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern u8  lbl_803C4298[];        // 0x803C4298 (level info block: +0x38 the controller)
extern u8  lbl_805FB1E8[];        // 0x805FB1E8 (last random roll)
extern u8  lbl_805FB1F4[];        // 0x805FB1F4 (playtest flag)
extern u8  lbl_805FB1A1[];        // 0x805FB1A1 (camera moving flag)
extern u8  lbl_805FB2CC[];        // 0x805FB2CC (continue slot)
extern u8  lbl_805FB2C8[];        // 0x805FB2C8 (current slot)
extern u8  lbl_805FB2D4[];        // 0x805FB2D4 (overwrite screen flag)
extern u8* lbl_805FBBE0;          // 0x805FBBE0 (save block pointer)
extern f32 lbl_805FDC28;          // 0x805FDC28 (float constant: the reset time)

// The script passes object addresses as integers (Win32 build: pointers are 32-bit).
static inline u8* Obj(u32 a) { return (u8*)(uintptr_t)a; }

// 0x8005C814
s32 GetLastHitstunTaken(u32 a3) {
    return *(s32*)(Obj(a3) + 0x600);
}

// 0x8005C81C
f32 GetLastDamageAmountTaken(u32 a3) {
    return *(f32*)(Obj(a3) + 0x604);
}

// 0x8005C824
s32 GetLastDamageTypeTaken(u32 a3) {
    return *(s32*)(Obj(a3) + 0x608);
}

// 0x8006BB1C
BOOL GetNumPropStates(u32 a3) {
    return (BOOL)*(s32*)(Obj(a3) + 0x1A4);
}

// 0x80083660
u32 BrainChunkGetChunkType(u32 a3) {
    return (u32)*(s32*)(Obj(a3) + 0x264);
}

// 0x80086844
u32 BrainHandGetHeldChunk(u32 a3) {
    return (u32)*(s32*)(Obj(a3) + 0x264);
}

// 0x8008682C
s32 BrainHandGetTossStrength(u32 a3) {
    return *(s32*)(Obj(a3) + 0x268);
}

// 0x8008237C
u32 BrainChunkIsInUse(u32 a3) {
    return (u32)*(u8*)(Obj(a3) + 0x268);
}

// 0x800980B8
u32 ReactorFastenerIsDecoy(void* a3) {
    return (u32)*(u8*)((u8*)a3 + 0x26D);
}

// 0x800980C0
s32 ReactorFastenerAdjustmentsRequired(void* a3) {
    return (s32)*(u8*)((u8*)a3 + 0x26C);
}

// 0x80099A90
void ReactorHeartResetTimer(void* a3) {
    *(f32*)((u8*)a3 + 0x270) = lbl_805FDC28;
}

// 0x800B8C2C
s32 ArmWrestleMechArmIsWhichArm(void* a3) {
    return *(s32*)((u8*)a3 + 0x2E0);
}

// 0x800E8424
void SetEntityHealth(void* a3, f32 f1) {
    // the entity keeps a pointer to its data at +4; the health is the float at +0x24 of that data
    u8* data = *(u8**)((u8*)a3 + 4);
    *(f32*)(data + 0x24) = f1;
}

// 0x800E965C
s32 GetCurrentController(void) {
    return *(s32*)(lbl_803C4298 + 0x38);
}

// 0x800ED3F8
s32 GetLastRandomZeroToMax(void) {
    return *(s32*)lbl_805FB1E8;
}

// 0x800F0160
u32 GetIsPlaytest(void) {
    return (u32)*(s32*)lbl_805FB1F4;
}

// 0x800F656C
u32 IsCameraMoving(void) {
    return (u32)*(u8*)lbl_805FB1A1;
}

// 0x801038B0
s32 SaveManager_GetContinueSlot(void) {
    return *(s32*)lbl_805FB2CC;
}

// 0x801038B8
s32 SaveManager_GetCurrentSlot(void) {
    return *(s32*)lbl_805FB2C8;
}

// 0x801038C0
s32 SaveManager_IsInOverwriteScreen(void) {
    return (s32)*(u8*)lbl_805FB2D4;
}

// 0x80221E9C
void SetGameProgressMarker(BOOL a3) {
    // the marker is the word at +0x118 of the save block
    *(u32*)(lbl_805FBBE0 + 0x118) = (u32)a3;
}

// The save block functions keep C linkage: the callers declare them that way.
extern "C" {
// 0x802233CC
s32 SaveCountBadges(u8* a3) {
    return *(s32*)(a3 + 0x120);
}

// 0x80225654
s32 SaveGetNextRegion(u8* a3) {
    return *(s32*)(a3 + 0x110);
}

// 0x80225F60
u32 SaveIsVerticalSlice(u8* a3) {
    return (u32)*(u8*)(a3 + 0xA24);
}

// 0x8022BDDC
u32 SaveGetBestHit(u8* a3) {
    return (u32)*(s32*)(a3 + 0x9F4);
}
}
