// Functions of src/game/draft_miss25.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Queries and small helpers from the miss25 batch (0x8000CDF4-0x801B2DFC): game flow flags,
// inventory and monster checks, opponent inspect setup, UI animation state, rumble channels.
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;

extern "C++" void* gScreenSets;          // 0x805FB654
extern "C++" StringTable* gStringTable;  // 0x805FB910

extern "C" {

s32 MonsterGetName(u8* m, char* out, s32 size);                     // 0x8021C968
BOOL     MonsterHasPart(u8* m, const PartInstance* p);
u8*      PartFindOwner(PartInstance* p);
s32      PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster);
u8       LabBooks_8021EE94(u8* p);                                             // 0x8021EE94
void*    PartTextGetString(u8* out, s32 idx, u8* end);                         // 0x8011AEE8

s32      fn_80074D48(void);                                              // 0x80074D48 (current minigame object, may be 0)
s32      fn_80075298(u8* p);                                             // 0x80075298
void     fn_800752F4(u8* p);                                             // 0x800752F4
void*    ScreenSetsCurrent(void* sets);                                  // 0x8018D1E4

void*    ScreenSetFindElement(void* set, u32 hash);                      // 0x80198F18

extern u8*   lbl_805FBBE0;     // 0x805FBBE0 (save/inventory block pointer)
extern u8*   lbl_805FAF78;     // 0x805FAF78 (monster block pointer)
extern s32   lbl_805FAE8C;     // 0x805FAE8C (global word, game flow flag)
extern void* lbl_805FB208[];   // 0x805FB208 (splash screen slots)

extern char  lbl_803C7120[];   // 0x803C7120 (monster name buffer)
extern const char lbl_805F8200[];  // 0x805F8200 (empty string, fallback text)
extern u8    lbl_804133D8[];   // 0x804133D8 (rumble channel slots, 4 entries)
}

// Copies the 0x50-byte PartDef image, as the original does with its word loop.
static void CopyPartDef(u8* dst, const PartDef* src) {
    s32 i;
    for (i = 0; i < 0x50; i++) {
        dst[i] = ((const u8*)src)[i];
    }
}

// Shared body of InventoryPartAction1GetCost / InventoryPartAction2GetCost: absolute action cost of
// the inventory part at index a0, with the action key read from the copied def at keyOff.
static ScriptValue InventoryPartCostAbs(s32 a0, s32 keyOff) {
    PartDef def;
    u8 copy[0x50];
    PartInstance* part;
    s32 cost;
    s32 sign;

    if (a0 >= 0 && a0 < *(s32*)((u8*)lbl_805FBBE0 + 0x10EC)) {
        part = *(PartInstance**)((u8*)lbl_805FBBE0 + a0 * 4 + 0xA58);
        if (part != NULL) {
            PartDbGetDef(&def, gGameDb, part->defIndex);
            CopyPartDef(copy, &def);
            cost = PartComputeActionCost(part, *(u32*)(copy + keyOff), PartFindOwner(part));
            sign = cost >> 31;
            return (cost ^ sign) - sign;
        }
    }
    return 0;
}

extern "C" {









// 0x800F1F04
// Name of the inventory part at index a0 (fallback text when the index or string table is unusable).
ScriptValue InventoryGetPartName(s32 a0) {
    PartDef def;
    u8 copy[0x50];
    PartInstance* part;
    u8* strs;

    if (a0 >= 0 && a0 < *(s32*)((u8*)lbl_805FBBE0 + 0x10EC)) {
        part = *(PartInstance**)((u8*)lbl_805FBBE0 + a0 * 4 + 0xA58);
        if (part != NULL) {
            PartDbGetDef(&def, gGameDb, part->defIndex);
            CopyPartDef(copy, &def);
            return (ScriptValue)PartTextGetString(copy, part->tier, copy + 0x4C);
        }
    }
    strs = *(u8**)gStringTable;
    if (strs != NULL && (u32)*(s32*)((u8*)gStringTable + 0xC) > 0x476U) {
        return *(s32*)(strs + 0x11D8);
    }
    return (ScriptValue)lbl_805F8200;
}

// 0x800F2A98
ScriptValue InventoryPartAction1GetCost(s32 a0) {
    return InventoryPartCostAbs(a0, 0x14);
}

// 0x800F36E8
ScriptValue InventoryPartAction2GetCost(s32 a0) {
    return InventoryPartCostAbs(a0, 0x2C);
}

// 0x800F2488
// Name of the first monster (in the monster list) that has the inventory part at index a0.
ScriptValue InventoryPartGetMonsterName(s32 a0) {
    PartInstance* part;
    u8* m;
    s32 i;
    s32 off;
    s32 count;

    if (a0 >= 0 && a0 < *(s32*)((u8*)lbl_805FBBE0 + 0x10EC)) {
        part = *(PartInstance**)((u8*)lbl_805FBBE0 + a0 * 4 + 0xA58);
        if (part != NULL && LabBooks_8021EE94((u8*)part) != 0) {
            count = *(s32*)((u8*)lbl_805FBBE0 + 0x10E8);
            off = 0;
            for (i = 0; i < count; i++) {
                m = *(u8**)((u8*)lbl_805FBBE0 + off + 0xA30);
                if (m != NULL && MonsterHasPart(m, part)) {
                    MonsterGetName(m, lbl_803C7120, 0x10);
                    return (ScriptValue)lbl_803C7120;
                }
                off += 4;
            }
        }
    }
    return 0;
}



}  // extern "C"
