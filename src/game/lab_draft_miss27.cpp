// Functions of src/game/draft_miss27.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Missing functions batch 27: operating table (lightning manager) part/option callbacks, inventory
// part text/value queries, LoadDefaultLevel, a case-folding CRC, and the waypoint interpolation tasks.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)
struct StringTable;

// Callback stored in gScriptFuncs[i].fn used by the interpolation tasks: (value, user data, task).
typedef void (*TaskValueFn)(void* value, void* arg, void* task);
// Easing callback: called with its own table entry and an f32, returns the eased factor.
typedef f32 (*EaseFn)(void* self, f32 x);
// Virtual call on the manager's first object.
typedef s32 (*VLoadFn)(void* self, void* slot, s32 a);

extern "C" {
#include "game/script_callbacks.h"

s32 MonsterGetName(u8* m, char* out, s32 size);                       // 0x8021C968
s32    MonsterGetEnergy(u8* m);                                          // 0x8021CB78
s32    PartActionStat0(PartInstance* p, u32 actionKey);                  // 0x8021DBE8
s32    PartActionStat1(PartInstance* p, u32 actionKey);                  // 0x8021DE10
s32    PartComputeActionCost(PartInstance* p, u32 actionKey, void* monster); // 0x8021E6EC
void*  ScreenSetFindWidget(void* set, u32 hash);                         // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                    // 0x8018D1E4
u32    StringHash(const char* s);                                        // 0x801EB704
int    SysSprintf(char* buf, const char* fmt, ...);                      // 0x80142EFC
void   UISetText(void* el, const char* text, s32 a);                     // 0x8019EFC8
void*  UIWidgetFindChild(void* widget, u32 hash);                        // 0x80199AEC
void   UI_8000B7A8(u8* p, s32 a, s32 b);                                 // 0x8000B7A8
s32    fn_8001D104(u8* mgr);                                             // 0x8001D104
void   fn_8001D718(u8* mgr, s32 index, u8* slot);                        // 0x8001D718
void   CharacterSetMonster(u8* c, u8* monster);                                  // 0x8004D760
void*  CharacterBuildFighter(void* c, s32 a, s32 b);                               // 0x8004DAF8
void   Entity_80145F9C(f32* out, f32* a, f32* b, f32 t);                     // 0x80145F9C (quaternion slerp)
BOOL   ScreenSet_HasScreen(void* set, void* w);                                  // 0x80198C34
s32    Session_80198A8C(void* set, void* widget);                             // 0x80198A8C
void   AddCompoundTask(void* a0, f32* from, u8* a2, s32 a3, u8* color, s32 a5, f32 f); // 0x801B8DDC
u8*    fn_801C6BCC(u8* key);                                             // 0x801C6BCC
void   ZoneListPickNext(u8* out, u8* rec, u8* color, s32 a);                  // 0x801C6C80
u8*    fn_801E7424(u8* base, u16* id);                                   // 0x801E7424
BOOL   fn_801E7460(u8* base, u16* id);                                   // 0x801E7460
s32    WaypointFollowerSetupTasks(u8* task, f32 t);                                     // 0x801EAFA4
u32    fn_801ED2FC(u8* a3);                                              // 0x801ED2FC
void   fn_801ED554(u8* out, u8* color);                                  // 0x801ED554
void   fn_801ED788(f32* out, u8* a1);                                    // 0x801ED788
void   RecordKind(u8* out, u8* a1);                                     // 0x801EDA4C
s32    fn_80204210(u8* e);                                               // 0x80204210
void   OwnedMonster_Copy(u8* p, u8* b);                                        // 0x8020ECB0

extern u8   gLevelFlags[];                 // 0x80xxxxxx (0x20-byte records, hash at +4)
extern u8   gWorldState[];                 // 0x803E6D00 (first word: pointer to the world block)
extern ScriptFunc gScriptFuncs[];          // 0x80484230
extern u32  lbl_80347E68[];                // 0x80347E68 (CRC32 table)
extern u8   lbl_803B4DD0[];                // 0x803B4DD0 (+0x38: locale block, +0xC: case-fold table)
extern u8   lbl_803C4298[];                // 0x803C4298
extern s32  lbl_803C4E28[];                // 0x803C4E28 (combat part zone-loaded flags)
extern u8   lbl_80413400[];                // 0x80413400
extern u8   lbl_8048A8B4[];                // 0x8048A8B4 (ring buffer of 0x28-byte records)
extern const char lbl_80354800[];          // 0x80354800 ("Not found")
extern const char lbl_8035480C[];          // 0x8035480C ("NOT FOUND")
extern const char lbl_8036045C[];          // 0x8036045C
extern const char lbl_805F8200[];          // 0x805F8200 (empty string)
extern u8*  lbl_805FAF78;                  // 0x805FAF78 (operating table / lightning manager)
extern s32  lbl_805FB034;                  // 0x805FB034
extern s32  lbl_805FB038;                  // 0x805FB038 (number of combat part zones)
extern u32  lbl_805FB1EC;                  // 0x805FB1EC (cached string hash)
extern u8   lbl_805FB1F0;                  // 0x805FB1F0 (hash cached flag)
extern u8   lbl_805FB710[];                // 0x805FB710 (default id record)
extern u8*  lbl_805FB8D8;                  // 0x805FB8D8 (handle table)
extern u8*  lbl_805FBBE0;                  // 0x805FBBE0 (save block pointer)
extern f32  lbl_80600028;                  // 0x80600028 (0.0)
extern f32  lbl_8060002C;                  // 0x8060002C (0.0001)
extern f32  lbl_80600030;                  // 0x80600030 (-0.0001)
extern f32  lbl_80600034;                  // 0x80600034 (1.0)
}

extern "C++" void* gScreenSets;            // 0x805FB654
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" void* gStringTable2;          // 0x805FB90C

// Selected item of a lightning manager slot entry (0x1A4 bytes): the list lives at +8, the selected
// index at +0x198 and the item count at +0x1A0. Returns the item id, or -1 when the index is invalid.
static s32 EntrySelectedItem(u8* entry) {
    u8* base = entry + 8;
    s32 count = *(s32*)(base + 0x198);
    s32 idx = *(s32*)(base + 0x190);
    if (count > 0 && idx < count) return *(s32*)(base + idx * 4);
    return -1;
}

// Wraps the selected index of a manager slot entry into [0, count) after adding delta.
static void EntryStepIndex(u8* entry, s32 delta) {
    if (*(s32*)(entry + 0x1A0) > 1) {
        s32 v = *(s32*)(entry + 0x198) + delta;
        *(s32*)(entry + 0x198) = v;
        s32 count = *(s32*)(entry + 0x1A0);
        if (v >= count) {
            *(s32*)(entry + 0x198) = *(s32*)(entry + 0x198) % count;
        }
        while (*(s32*)(entry + 0x198) < 0) {
            *(s32*)(entry + 0x198) = *(s32*)(entry + 0x198) + *(s32*)(entry + 0x1A0);
        }
    }
}

// Localized string for a text hash (as inlined in the inventory text callbacks): "Not found" when
// the hash is unknown, otherwise the entry of the matching string table (empty string when out of range).
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return lbl_80354800;
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        if (arr != NULL && ((u32)id & 0x7FFFFFFFu) < *(u32*)((u8*)gStringTable2 + 0xC)) {
            return arr[(u32)id & 0x7FFFFFFFu];
        }
        return lbl_805F8200;
    }
    const char** arr = *(const char***)((u8*)gStringTable + 0x0);
    if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) return arr[id];
    if (id == -1) return lbl_8035480C;
    return lbl_805F8200;
}

// Value of action 1 (second == 0) or action 2 (second != 0) of inventory part a0, as shown in the
// part list: stat type 0 uses PartActionStat0, type 1 PartActionStat1, anything else gives 0.
static ScriptValue InventoryPartActionValue(s32 a0, s32 second) {
    if (a0 >= 0 && a0 < *(s32*)(lbl_805FBBE0 + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(lbl_805FBBE0 + a0 * 4 + 0xA58);
        PartDef tmp;
        PartDef def;
        PartDbGetDef(&tmp, gGameDb, p->defIndex);
        def = tmp;
        u8* data = gGameDb->data;
        u8* act = *(u8**)(data + 0x430) + (second ? def.action2 : def.action1) * 0x14;
        s32 type = *(s32*)(act + 0x4);
        s32 statKey = *(s32*)(*(u8**)(data + 0x8) + type * 0x24 + 0x8);
        if (p != NULL) {
            PartDbGetDef(&tmp, gGameDb, p->defIndex);
            def = tmp;
            u32 key = (u32)(second ? def.action2 : def.action1);
            // The original converts the float left in f1 by the callee; the integer result is the same value.
            if (statKey == 0) return PartActionStat0(p, key);
            if (statKey == 1) return PartActionStat1(p, key);
        }
    }
    return 0;
}

extern "C" {






// 0x800F2138
// Script callback: localized name of the enhancement on inventory part a0 (default string when none).
ScriptValue InventoryGetPartEnhancement(s32 a0) {
    if (a0 >= 0 && a0 < *(s32*)(lbl_805FBBE0 + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(lbl_805FBBE0 + a0 * 4 + 0xA58);
        if (p != NULL && p->enhancement != -1) {
            u8* e = *(u8**)(gGameDb->data + 0x3610) + p->enhancement * 0x24;
            return (ScriptValue)TextFromHash(*(u32*)(e + 0x4));
        }
    }
    u8* arr = *(u8**)gStringTable;
    if (arr != NULL && *(u32*)((u8*)gStringTable + 0xC) > 0x471u) return *(ScriptValue*)(arr + 0x11C4);
    return (ScriptValue)lbl_805F8200;
}

// 0x800F22B4
// Script callback: localized name of the defect on inventory part a0 (default string when none).
ScriptValue InventoryGetPartDefect(s32 a0) {
    if (a0 >= 0 && a0 < *(s32*)(lbl_805FBBE0 + 0x10EC)) {
        PartInstance* p = *(PartInstance**)(lbl_805FBBE0 + a0 * 4 + 0xA58);
        if (p != NULL && p->defect != -1) {
            u8* e = *(u8**)(gGameDb->data + 0x31E8) + (p->defect << 5);
            return (ScriptValue)TextFromHash(*(u32*)(e + 0x4));
        }
    }
    u8* arr = *(u8**)gStringTable;
    if (arr != NULL && *(u32*)((u8*)gStringTable + 0xC) > 0x470u) return *(ScriptValue*)(arr + 0x11C0);
    return (ScriptValue)lbl_805F8200;
}

// 0x800F2D14
// Script callback: value of part action 1 of inventory part a0.
ScriptValue InventoryPartAction1GetValue(s32 a0) {
    return InventoryPartActionValue(a0, 0);
}

// 0x800F3798
// Script callback: value of part action 2 of inventory part a0.
ScriptValue InventoryPartAction2GetValue(s32 a0) {
    return InventoryPartActionValue(a0, 1);
}



// Last record of the ring buffer q (head at +0x10, tail at +0x14, capacity at +0x18, records of
// 0x28 bytes at *(q + 0x1C)), or NULL when the tail is not a valid slot.
static u8* RingTail(u8* q) {
    s32 tail = *(s32*)(q + 0x14);
    s32 cap;
    if (tail < 0 || tail >= (cap = *(s32*)(q + 0x18))) return NULL;
    s32 head = *(s32*)(q + 0x10);
    s32 x = tail;
    s32 hi = tail;
    if (tail < head) {
        x = tail + cap;
        hi = tail + cap;
    }
    if (head <= x && x <= hi) return *(u8**)(q + 0x1C) + tail * 0x28;
    return NULL;
}






}  // extern "C"
