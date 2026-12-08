// Functions of src/game/draft_miss47a.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Troublescope part-picker state (gTroublescopeState), its part-image load/unload, the UI screen and
// element helpers (0x8001xxxx-0x8019xxxx), a 20-slot table search (0x800D3C60) and a CRC-32 helper
// (0x80143974). Verified against the asm.
//
// Note: the state struct and the save-block table hold 32-bit guest values, so 4-byte slots are
// read as u32 and turned into pointers with TsHandle (PC port needs a handle mapping there).
#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32 MonsterGetName(u8* m, char* out, s32 size);                  // 0x8021C968
s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70
int SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EF8
void operator_delete(void* p);                                    // 0x801D426C
void* ScreenSetsCurrent(void* sets);                              // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);                   // 0x80198E34
void* ScreenSetFindElement(void* set, u32 hash);                  // 0x80198F18
void TextureRelease(void* tex);                                   // 0x80184028
void LimbRelease(u8* p);                                          // 0x8003DCE0
void CharacterSetLimb(u8* p, s32 idx, u8* elem);                     // 0x8004C718
void* LabUI_GetPartIconTexture(void* def, s32 flag);                           // 0x8011AD88
void GameLogDebug(const char* fmt, ...);                           // 0x8018D1FC
void UILogDebugf(const char* fmt, ...);                           // 0x8018D2B8
void UIDebugLog(const char* fmt, ...);                           // 0x8018D370
s32 ScreenSet_PopScreen(u8* set);                                      // 0x8019892C
s32 UIScreenSet_CloseAllWidgets(u8* set);                                      // 0x80198C78
void* MemAllocCounted(s32 n);                                         // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                                       // 0x80209814
const char* FormatHashString(u32 hash);                                // 0x801EB708
}

extern "C++" void* gScreenSets;                  // 0x805FB654
extern "C++" u8* gTroublescopeState;                   // Troublescope state (struct pointer, NULL when closed)
extern "C++" s32 gTroublescopeSlot;                   // selected slot index in the save-block table
extern "C++" u8* gTroublescopePartImage;                   // loaded part image object (refcount at +0x24)
extern "C++" s32 gTroublescopePartDef;                   // current part def index, -1 = none
extern "C++" u8* gSaveSystem;                  // save block pointer (*(u8**)gSaveSystem)
extern "C++" void* gVoiceSfxHandle;                 // voice SFX handle
extern "C++" u32 gCrc32Table[];                 // CRC-32 table, 256 entries
extern "C++" const char gUIStrNoActiveScreenSet[];
extern "C++" const char gUIStrWidgetNotFound[];
extern "C++" const char lbl_80381994[];
extern "C++" const char lbl_80381AA0[];
extern "C++" const char gUIStrPopNoActiveScreenSet[];
extern "C++" const char lbl_8038195C[];

static inline u8* TsHandle(u32 h) { return (u8*)(uintptr_t)h; }

extern "C" {









// Shared body of the Troublescope_Set* selectors: st+0x4 names a record whose field at `off` is a
// part handle. gTroublescopePartDef gets that handle's def index (-1 when missing) and gTroublescopeSlot the
// position of the handle in the save-block table (+0xA58, count at +0x10EC).
static void TroublescopeSetSlot(s32 off) {
    u8* st = gTroublescopeState;
    if (st == NULL) return;
    u32 p = *(u32*)(st + 0x4);
    if (p == 0) {
        gTroublescopePartDef = -1;
        gTroublescopeSlot = 0;
        return;
    }
    u32 q = *(u32*)(TsHandle(p) + off);
    if (q == 0) {
        gTroublescopePartDef = -1;
        gTroublescopeSlot = 0;
        return;
    }
    s32 idx = *(s32*)TsHandle(q);
    gTroublescopePartDef = idx;
    gTroublescopeSlot = 0;
    if (idx == -1) return;
    u8* save = *(u8**)((u8*)&gSaveSystem);
    s32 count = *(s32*)(save + 0x10EC);
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(save + 0xA58 + i * 4) == q) gTroublescopeSlot = i;
    }
}

// 0x8001F9A4
void Troublescope_SetHead(void) {
    TroublescopeSetSlot(0x4);
}

// 0x8001FA40
void Troublescope_SetLeftArm(void) {
    TroublescopeSetSlot(0xC);
}

// 0x8001F86C
void Troublescope_SetLegs(void) {
    TroublescopeSetSlot(0x8);
}

// 0x8001F908
void Troublescope_SetTorso(void) {
    TroublescopeSetSlot(0x14);
}

// 0x8001FADC
void Troublescope_SetRightArm(void) {
    TroublescopeSetSlot(0x10);
}







}  // extern "C"
