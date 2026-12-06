// Functions of src/game/draft_miss62.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Decompiled leftovers: battle action choice, pickup/object helpers, UI and zone helpers.
#include "types.h"
#include <string.h>

#include "game/part.h"
#include "game/character.h"

extern "C++" void* gScreenSets;        // 0x805FB654
extern void* gObjDb;                   // 0x805FB180
extern u8 gWorldState[];               // 0x803E6D00
extern u8 lbl_8036D1BC[];              // 0x8036D1BC (UI page vtable)
extern u8 lbl_8036D230[];              // 0x8036D230 (UI page vtable)
extern u8 lbl_8036D348[];              // 0x8036D348 (UI page vtable)
extern const char lbl_80354800[];      // 0x80354800 (string)
extern const char lbl_8035480C[];      // 0x8035480C (string)
extern const char lbl_805F8200[];      // 0x805F8200 (empty string)
struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" StringTable* gStringTable2;   // 0x805FB90C
extern u8 lbl_8047C640[];              // 0x8047C640 (camera)
extern u8 lbl_805FB2C0;                // 0x805FB2C0
extern u8* lbl_805FB75C;               // 0x805FB75C (camera)
extern u8 lbl_803C4298[];              // 0x803C4298 (+4: camera object with vtable, +8: object with vtable)
extern u8 lbl_8047C7D8[];              // 0x8047C7D8
extern u8 lbl_805FB1A1;                // 0x805FB1A1
extern u8* lbl_805FB2E8;               // 0x805FB2E8 (marker state record)
extern "C++" void* gEventMgr;          // 0x805FB6C8
extern "C++" s32 gZoneResourceSize;    // 0x805FB94C
extern u8 gGame[];                     // 0x80xxxxxx
extern u8 gLevelFlags[];               // 0x80369D60: 0x20 bytes per level, name pointer at +0
extern char lbl_80384390[];            // 0x80384390 (asset path buffer, initially "RW_ASSETS_nolevel")
extern const char lbl_805F8FE8[];      // 0x805F8FE8
extern "C++" void* lbl_805FB5A8;       // 0x805FB5A8 (handle passed to TextureDescribe)
extern u8* lbl_805FB188;               // 0x805FB188 (spawn record table)
extern u8* lbl_805FBBE0;               // 0x805FBBE0 (save block pointer)
extern void* lbl_805FB1C8;             // 0x805FB1C8 (state record pointer)

extern "C++" void WorldStateInit(u8* w, s32 level);   // 0x80127680 (world_alloc.cpp)
extern "C++" void* SpawnHelperAttached(void* a, void* owner, void* b);   // 0x8000C508 (game_spawn.cpp)

extern "C" {

void fn_800C69DC(u8* obj);                 // 0x800C69DC
void fn_800C6A28(u8* obj);                 // 0x800C6A28
void fn_800C9500(u8* p, u8* item);         // 0x800C9500
s32 ObjDbPickFreeNodeInGroup(void* db, s32 id);         // 0x800D4730
u8* ObjDbLookup(void* db, s32 id);         // 0x800D39BC
void LabBooks_80116BE8(u8* p);                   // 0x80116BE8 (base ctor, sets vtable)
void LabBooks_80116CA8(u8* p);                   // 0x80116CA8
void LabBooks_80116E54(u8* p, s32 a, s32 b);     // 0x80116E54
void LabBooks_80116EF0(u8* p, s32 a);            // 0x80116EF0
void PartDbGetDef(PartDef* out, GameDb* db, s32 index);   // 0x80216838
void RendClear(int flags, int a, int b, f32 depth);       // 0x801534F0
void fn_8015B7D4(void);                    // 0x8015B7D4
void Session_8016FB20(void* cam);               // 0x8016FB20
void Session_80170044(void* cam);               // 0x80170044
void Session_8012112C(void);                    // 0x8012112C
void fn_800526D0(u8* out);                 // 0x800526D0 (leaf, takes an out matrix)
void Session_800557B4(u8* out);                 // 0x800557B4
void Mtx34Copy(u8* dst, const u8* src);  // 0x8005535C
void fn_80121490(u8* m, f32 a, f32 b, f32 c);   // 0x80121490 (blr)
void Session_80155724(u8* m);                   // 0x80155724
u8* Session_80044634(s32 n);                    // 0x80044634
void Session_800446BC(void* cam, s32 v);        // 0x800446BC
void Session_80121434(u8* v, f32 a, f32 b);     // 0x80121434: texture coords
void Session_80121440(u8* v, s32 r, s32 g, s32 b, s32 a);   // 0x80121440: packs the vertex colour
void Session_8012145C(u8* v, f32 x, f32 y, f32 z);          // 0x8012145C: position
void Session_80151644(s32 a, s32 b, u8* quad);   // 0x80151644
s32 WorldGetPhase(void* world);            // 0x800D83A8
u32 fn_8000B888(u8* ctx);                    // 0x8000B888
extern u8 gScriptCtx[];                                          // 0x803C4298
BOOL fn_800E6BD4(void);                    // 0x800E6BD4
u8* Session_8019BF64(u8* container, u32 hash);  // 0x8019BF64
void fn_80125970(u8* self, f32 dt);        // 0x80125970
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void* WorldFindLocator(void* world, u32 hash);   // 0x8012AA50
void* Session_800E60BC(void);                   // 0x800E60BC
void ScopedLockCtor(u8* l);                // 0x801F5384
void ScopedLockDtor(u8* l, s32 flags);     // 0x801F53B0
void TextureDescribe(void* a0, s32 a1);        // 0x80169C6C
void WorldLoadLevelFiles(u8* w, s32 level, const char* dir, const char* name);   // 0x801294CC
u8* GetGlobalSettings(void);               // 0x801D2BF8
s32 fn_801D3A60(s32 zone);                 // 0x801D3A60
void UI_801384B0(u8* world, s32 slot, s32 a);   // 0x801384B0
u8* Session_800E5684(u8* p);                     // 0x800E5684
u8* Session_800E4D7C(u32 a0);                   // 0x800E4D7C
u8* ObjRefDtor(u8* ref, s32 flags);        // 0x800D50D0
void* ScreenSetsCurrent(void* sets);       // 0x8018D1E4
void* ScreenSet_FindScreen(void* set, u32 hash);    // 0x80198E68
u8* SaveFindCountedJournalEntry(u8* save);                 // 0x8022E2F0
u8* QuestLoadIcon(s32 a);                    // 0x8011ED38
s32 LabBooks_80109A0C(s32 id);                   // 0x80109A0C
s32 TextIdFromHash(u32 hash);              // 0x80120D34: -1 if unknown
s32 GetObj_6AC_80222994(u8* s);                    // 0x80222994
u8* SaveGetJournalMessage(u8* s, s32 a, s32 b);      // 0x80222704
void UIImage_SetTexture(u32 hash, BOOL tex);            // 0x80191B68
void UIEvent_SendToScreen(u32 event, u32 screen);
void UIText_SetString(u32 hash, const char* text);       // 0x80190E48
int SysSprintf(char* buf, const char* fmt, ...);         // 0x80142EF8
}

extern "C" {


// Timed-entry table row: 0x28 bytes each, count at +0x320; out-of-range indexes fall back to row 0.
static inline u8* TimedEntry(u8* tbl, s32 i) {
    s32 count = *(s32*)(tbl + 0x320);
    s32 j = (i < 0) ? 0 : (i > count ? count : i);
    return (i != j) ? tbl : tbl + i * 0x28;
}





// Looks a text id up in the string tables (ids with the top bit set use the second table),
// as the inlined text lookup in the callers below does.
static const char* TextLookup(s32 id) {
    if (id == -1) return lbl_80354800;
    if ((u32)id & 0x80000000u) {
        StringTable* t2 = gStringTable2;
        if (t2 != NULL) {
            if (t2->strings != NULL && ((u32)id & 0x7FFFFFFFu) < t2->count) {
                return t2->strings[(u32)id & 0x7FFFFFFFu];
            }
            return lbl_805F8200;
        }
    }
    StringTable* t = gStringTable;
    if (t->strings != NULL && (u32)id < t->count) return t->strings[id];
    if (id == -1) return lbl_8035480C;
    return lbl_805F8200;
}

// 0x8011EDE0
// Text of the entry (0x1C bytes each, table at data + 0x8508) selected by GetObj_6AC_80222994(save).
const char* LabBooks_8011EDE0(u8* arg0) {
    u8* rec = *(u8**)(gGameDb->data + 0x8508) + GetObj_6AC_80222994(lbl_805FBBE0) * 0x1C;
    return TextLookup(TextIdFromHash(*(u32*)(rec + 0x4)));
}







// True when the four floats at +0x80..+0x8C of a UI element are all within +-0.0001 of zero.
static BOOL FourFloatsNearZero(const u8* el) {
    for (s32 i = 0; i < 4; i++) {
        f32 v = *(const f32*)(el + 0x80 + i * 4);
        if (!(v <= 0.0001f)) return 0;
        if (!(v >= -0.0001f)) return 0;
    }
    return 1;
}





// Start of the cumulative zone ranges: sum of the first n 32-bit counts at global settings +0x68.
static s32 SettingPrefix(s32 n) {
    s32 sum = 0;
    for (s32 i = 0; i < n; i++) sum += *(s32*)(GetGlobalSettings() + 0x68 + i * 4);
    return sum;
}

// True when zone id x lies in the ranges of the 7th, 8th or 9th zone counts (checked in the
// order 8th, 7th, 9th).
static BOOL InLateZoneRanges(s32 x) {
    return (SettingPrefix(7) + 1 <= x && x <= SettingPrefix(8)) ||
           (SettingPrefix(6) + 1 <= x && x <= SettingPrefix(7)) ||
           (SettingPrefix(8) + 1 <= x && x <= SettingPrefix(9));
}





}  // extern "C"
