#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "types.h"
#include "game/part.h"
#include <string.h>
#include "game/node_ref.h"
#include "engine/math.h"
#include "revolution.h"
#include <stdlib.h>
#include "game/fp_convert.h"
#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash
#include "game/character.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8* gLabBooksSections;           // 0x805FB248 (lab books section table pointer)
}

static const u32 kHashBadges = 0x880E941Cu;          // "badges"

extern "C" {
int     SysSprintf(char* buf, const char* fmt, ...);                    // 0x80142EF8

void*   TextureLoadShared(const char* name);

extern const char* gQuestIconPrefix;// 0x805F8F90
}

extern void* gQuestCounterState;          // 0x805FB1C8 (quest counter state record pointer)

extern "C" {
void  TextureRelease(void* tex);                                    // 0x80184028

s32   IdNameRecord_Reset(s32 a0);                                          // 0x801098DC

s32   fn_80109A0C(s32 id);                                            // 0x80109A0C
}

typedef u8* (*QueryFn)(u8* obj, u32 hash);

// Section hashes passed to the lab-book section objects (vfunc 0x28).
static const u32 kHashQuestLog = 0x0FD3AF4D;  // "QuestLog"

extern "C" {
s32 TextureLoadQueue_Poll(void*);  // 0x80109600

extern u8 gBadgesBookTextureLoaded;             // 0x805FB2A8 (flag byte)

void  operator_delete(void* p);

u8*   section_Delete(u8* p, s32 del);                              // 0x80116C04

s32   WorldGetPhase(void* world);                                   // 0x800D83A8

s32   Conversation_IsActive(void);                                            // 0x800517C0

void  TexturePopup_Update(void* rec, f32 dt);                               // 0x800E6468

void  TexturePopup_Close(s32 arg0);                                        // 0x800E6A84
}

extern u8 gGame[];                // 0x803B53A0

extern u8 gScriptCtx[];         // 0x803C4298

// Save block pointer: the global holds a pointer to the save block (read as *(u8**)gSaveSystem).
extern "C++" u8* gSaveSystem;

extern "C++" u8 gQuestLogVtable[];           // 0x8036D314, address stored into object vtable slot

extern "C++" const char gQuestCounterFormat[];   // 0x805F8F94, "%d/%d" format

extern "C" {
u8*  SaveGetJournalMessage(u8* s, s32 a, s32 b);  // 0x80222704

void section_Construct(u8* p);     // 0x80116BE8
}

extern u8 gBadgesBookPageVtable[];              // 0x8036D230 (UI page vtable)

extern "C" {
void book_Init(u8* p);                   // 0x80116CA8

u8* SharedTexture_FindOrRegister(char*, s32);  // 0x801094F4

extern const char  lbl_8036D2E4[];  // format string

extern const char  lbl_8036D2F8[];  // format string
}

extern "C" void SliderReadTopAndBottom(u8*, u32, u32);

extern "C" u32 QuestLogBook_HasSubQuest(u8* a3, s32 a4);  // 0x8011EFE0

extern "C" {
s32 QuestLogBook_HasCounter(u8* arg0, s32 arg1);  // 0x8011F080

s32 QuestLogBook_IsComplete(u8* arg0, s32 arg1);  // 0x8011EFFC

void BadgesBook_StepType(u8* self, s32 delta);  // 0x8011CE04
}

// Section lookup shared by the QuestLog_* and Recipes_* callbacks:
// gLabBooksSections -> table pointer -> +8 sub-object -> vfunc 0x28(hash). NULL when a step is missing.
static u8* SectionQuery(u32 hash) {
    u8* top = *(u8**)((u8*)&gLabBooksSections);
    u8* obj = top ? *(u8**)(top + 0x8) : NULL;
    if (obj == NULL) {
        return NULL;
    }
    return (*(QueryFn*)(*(u8**)obj + 0x28))(obj, hash);
}

// List record lookup shared by QuestLogBook_IsComplete, QuestLogBook_HasCounter and QuestLogBook_GetCounter. NULL when index >= count (+0x2C).
static u8* GetListRecord(u8* arg0, s32 arg1) {
    if (arg1 >= *(s32*)(arg0 + 0x2C)) return NULL;
    u8* save = *(u8**)((u8*)&gSaveSystem);
    if (*(u8*)(arg0 + 0x2B) != 0) return SaveGetJournalMessage(save, arg1 + 1, 0);
    return SaveGetJournalMessage(save, 0, *(s32*)(arg0 + 0x2C) - arg1 - 1);
}

extern "C" {
// 0x800E6360
// Per-frame hook: updates the state record at gQuestCounterState while in world phase 1 or 2 (and idle),
// otherwise tears it down; then promotes a pending handle (+0xC) to current (+8) once it is ready.
void QuestCounterState_FrameUpdate(f32 dt) {
    s32 run = 0;
    if ((WorldGetPhase(gGame + 0xD5F0) == 1 || WorldGetPhase(gGame + 0xD5F0) == 2)
        && *(s32*)(gScriptCtx + 0x18) == 5
        && Conversation_IsActive() == 0
        && *(u8*)((u8*)gQuestCounterState + 0x10) == 0) {
        run = 1;
    }
    if (run != 0) {
        TexturePopup_Update(gQuestCounterState, dt);
    } else {
        TexturePopup_Close(0);
    }
    if (*(s32*)((u8*)gQuestCounterState + 0xc) != 0 && fn_80109A0C(*(s32*)((u8*)gQuestCounterState + 0xc)) == 0
        && TextureLoadQueue_Poll((u8*)gQuestCounterState + 0xc) != 0) {
        u8* r = (u8*)gQuestCounterState;
        *(s32*)(r + 0x8) = *(s32*)(r + 0xc);
        *(s32*)((u8*)gQuestCounterState + 0xc) = 0;
    }
}

// 0x800E695C
// Clears the quest counter state: resets the flag at +0x1D, releases the texture at +0x8 when its
// refcount hits zero, and frees the handle at +0xC.
void QuestCounterCleanUp(void) {
    u8* st = (u8*)gQuestCounterState;
    s32 temp_r0;
    u8* temp_r3;

    st[0x1D] = 0;
    temp_r3 = *(u8**)(st + 0x8);
    if (temp_r3 != NULL) {
        temp_r0 = *(s32*)(temp_r3 + 0x24) - 1;
        *(s32*)(temp_r3 + 0x24) = temp_r0;
        if (temp_r0 == 0) {
            TextureRelease(temp_r3);
        }
        *(void**)(st + 0x8) = NULL;
    }
    if (*(s32*)(st + 0xC) != 0) {
        if (fn_80109A0C(*(s32*)(st + 0xC)) == 0) {
            IdNameRecord_Reset(*(s32*)(st + 0xC));
        }
        *(s32*)(st + 0xC) = 0;
    }
}

// 0x801146DC
s32 QuestLog_HasSubQuest(s32 a0) {
    u8* sub = SectionQuery(kHashQuestLog);
    if (sub == NULL) {
        return 0;
    }
    return QuestLogBook_HasSubQuest(sub, a0);
}

// 0x80114768
s32 QuestLog_HasCounter(s32 a0) {
    u8* sub = SectionQuery(kHashQuestLog);
    if (sub == NULL) {
        return 0;
    }
    return QuestLogBook_HasCounter(sub, a0);
}

// 0x80114880
s32 QuestLog_IsComplete(s32 a0) {
    u8* sub = SectionQuery(kHashQuestLog);
    if (sub == NULL) {
        return 0;
    }
    return QuestLogBook_IsComplete(sub, a0);
}

// 0x80115D60
// Increments the given badge type if the lab books section table has an object that answers the
// "badges" query.
void Badges_IncType(s32 a0) {
    u8* table = *(u8**)((u8*)&gLabBooksSections);
    u8* obj = NULL;
    if (table != NULL) obj = *(u8**)(table + 8);
    u8* badges = NULL;
    if (obj != NULL) badges = (*(u8* (**)(u8*, u32))(*(u8**)obj + 0x28))(obj, kHashBadges);
    if (badges != NULL) BadgesBook_StepType(badges, a0);
}

// 0x8011C460
// Constructor of a UI page: 150 rows of 0x1C bytes at +0x1C (all zero except -1 at +0x10), then
// a word table at +0x1084..+0x12F0 cleared and a sub-object at +0x1318.
u8* BadgesBook_Init(u8* p) {
    section_Construct(p);
    *(void**)p = (void*)gBadgesBookPageVtable;
    for (u8* row = p + 0x1C; row < p + 0x1084; row += 0x1C) {
        for (s32 i = 0; i < 0x1C; i += 4) *(s32*)(row + i) = 0;
        *(s32*)(row + 0x10) = -1;
    }
    *(s32*)(p + 0x1084) = 0;
    *(s32*)(p + 0x12EC) = 0;
    *(s32*)(p + 0x12F0) = 0;
    book_Init(p + 0x1318);
    for (u8* w = p + 0x1088; w <= p + 0x12E8; w += 4) *(s32*)w = 0;
    return p;
}

// 0x8011CB0C
// Walks the entry table (stride 0x1C, count at +0x12F0): releases the texture at +0x30 and the handle at +0x34.
void BadgesBook_Close(u8* arg0) {
    s32 i;
    u8* e = arg0;

    for (i = 0; i < *(s32*)(arg0 + 0x12F0); i++, e += 0x1C) {
        u8* tex = *(u8**)(e + 0x30);
        if (tex != NULL) {
            s32 refs = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = refs;
            if (refs == 0) {
                TextureRelease(tex);
            }
            *(u8**)(e + 0x30) = NULL;
        }
        s32 h = *(s32*)(e + 0x34);
        if (h != 0) {
            if (fn_80109A0C(h) == 0) {
                IdNameRecord_Reset(h);
            }
            *(s32*)(e + 0x34) = 0;
        }
    }
}

// 0x8011CBBC
// Walks 0x1C-byte slots (count at +0x12F0, id at +0x34 of each slot): a slot whose id fails fn_80109A0C and
// passes TextureLoadQueue_Poll moves its id to +0x30 and clears +0x34. Sets gBadgesBookTextureLoaded when a slot moved.
void BadgesBook_Update(u8* arg0) {
    u8* slot = arg0;
    u8* key = arg0 + 0x34;
    s32 i;

    ((u8*)&gBadgesBookTextureLoaded)[0] = 0;
    for (i = 0; i < *(s32*)(arg0 + 0x12F0); i++) {
        s32 id = *(s32*)(slot + 0x34);
        if (id != 0 && fn_80109A0C(id) == 0 && TextureLoadQueue_Poll(key) != 0) {
            *(s32*)(slot + 0x30) = *(s32*)(slot + 0x34);
            *(s32*)(slot + 0x34) = 0;
            ((u8*)&gBadgesBookTextureLoaded)[0] = 1;
        }
        slot += 0x1C;
        key += 0x1C;
    }
}

// 0x8011CE04
// Steps the 4-way selection at +0x12F4 by `delta`, wrapping into 0..3 (the original unrolls
// "add 4 until non-negative"), stores it also at +4 (as 1 when it is 3, else value + 2).
void BadgesBook_StepType(u8* self, s32 delta) {
    s32 x = *(s32*)(self + 0x12F4) + delta;
    if (x < 0) x &= 3;
    else if (x >= 4) x %= 4;
    *(s32*)(self + 0x12F4) = x;
    *(s32*)(self + 4) = x;
    if (x == 3) {
        *(s32*)(self + 4) = 1;
        return;
    }
    *(s32*)(self + 4) = x + 2;
}
}

// 0x8011D028
extern "C" void BadgesBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x1318, a4, a5); }  // lint:ok SliderReadTopAndBottom is SliderReadTopAndBottom in the asm

extern "C" {
// 0x8011EA20
u8* QuestLogBook_Init(u8* arg0) {
    section_Construct(arg0);
    *(u8*)(arg0 + 0x2B) = 0;
    *(u8**)(arg0 + 0x0) = gQuestLogVtable;
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    return arg0;
}

// 0x8011EA6C
// Deleting destructor: releases the sub-object via section_Delete, frees arg0 if del > 0. Returns arg0.
u8* QuestLogBook_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        section_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8011EC6C
// Drops one reference on the texture at +0x30 (releasing it at zero) and clears the pointer.
void QuestLogBook_Close(u8* arg0) {
    u8* tex = *(u8**)(arg0 + 0x30);
    if (tex != NULL) {
        s32 refs = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = refs;
        if (refs == 0) {
            TextureRelease(tex);
        }
        *(u8**)(arg0 + 0x30) = NULL;
    }
}

// Loads the quest icon texture for the index, falling back to the placeholder.
// 0x8011ECCC
void* QuestFormatIconName(s8 arg0) {
    char buf[0x108];
    void* tex;

    SysSprintf(buf, "%squest_icon_%03d", gQuestIconPrefix, arg0);
    tex = TextureLoadShared(buf);
    if (tex == NULL) {
        SysSprintf(buf, "%squest_icon_placeholder", gQuestIconPrefix);
        tex = TextureLoadShared(buf);
    }
    return tex;
}

// 0x8011ED38
// Builds "quest_icon_<n>" (falls back to the placeholder name) and looks it up.
u8* QuestLoadIcon(s32 arg0) {
    char name[0x100];
    SysSprintf(name, lbl_8036D2E4, gQuestIconPrefix, (s32)(s8)arg0);
    u8* r = SharedTexture_FindOrRegister(name, 0);
    if (r == 0) {
        SysSprintf(name, lbl_8036D2F8, gQuestIconPrefix);
        r = SharedTexture_FindOrRegister(name, 0);
    }
    return r;
}
}

// 0x8011EFE0
extern "C" u32 QuestLogBook_HasSubQuest(u8* a3, s32 a4) { return *(s32*)(a3 + 0x2C) > a4; }

extern "C" {
// 0x8011EFFC
s32 QuestLogBook_IsComplete(u8* arg0, s32 arg1) {
    u8* rec = GetListRecord(arg0, arg1);
    if (rec != NULL && *(s32*)(rec + 0x8) == 2) return 1;
    return 0;
}

// 0x8011F080
s32 QuestLogBook_HasCounter(u8* arg0, s32 arg1) {
    u8* rec = GetListRecord(arg0, arg1);
    if (rec != NULL && *(s32*)(rec + 0x10) > 0) return 1;
    return 0;
}

// 0x8011F104
char* QuestLogBook_GetCounter(u8* arg0, s32 arg1) {
    u8* rec = GetListRecord(arg0, arg1);
    if (rec == NULL) return NULL;
    s32 total = *(s32*)(rec + 0x10);
    if (total <= 0) return NULL;
    char* buf = (char*)(arg0 + arg1 * 5 + 0x1C);
    SysSprintf(buf, gQuestCounterFormat, *(s32*)(rec + 0xC), total);
    return buf;
}
}

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C++" StringTable* gStringTable;    // 0x805FB910

extern "C" {
s32    TextIdFromHash(u32 hash);                                       // 0x80120D34
}

extern void* gStringTable2;            // 0x805FB90C

extern const char   gStrNotFound[];           // "Not found"

extern const char   gStrNotFoundUpper[];           // "NOT FOUND"

extern const char   gEmptyString[];           // empty string

extern "C" {
s32  SaveGetCurrentQuest(u8* s);     // 0x80222994

s32  SaveGetNextQuestLocation(u8* s);     // 0x80226C2C

// String for a text hash (or the "Not found" marker strings): the high bit of the id selects the
// second string table.
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        if ((*(StringTable**)&gStringTable2)->strings != NULL && ((u32)id & 0x7FFFFFFFu) < (*(StringTable**)&gStringTable2)->count) {
            return (*(StringTable**)&gStringTable2)->strings[(u32)id & 0x7FFFFFFFu];
        }
        return gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) {
        return gStringTable->strings[id];
    }
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}

// String 0x43F of the main string table, or empty.
static const char* TextOther(void) {
    if (gStringTable->strings != NULL && gStringTable->count > 0x43F) {
        return gStringTable->strings[0x43F];
    }
    return gEmptyString;
}
}

// 0x8011CF64
// True when a4 plus the offset at +0x12EC lies in 0 .. the count at +0x1084 (exclusive).
extern "C" s32 BadgesBook_DoesBadgeExist(u8* a3, s32 a4) {
    s32 index = *(s32*)(a3 + 0x12EC) + a4;
    if (index < 0) {
        return 0;
    }
    if (index >= *(s32*)(a3 + 0x1084)) {
        return 0;
    }
    return 1;
}

extern "C" {
// 0x8011D038
// Name text of the current selection (+0x12F4, 0..2) from the table at data+0x14D0 (8-byte
// rows, hash at +4); larger values return string 0x43F of the main table.
const char* BadgesBook_GetCurrentTypeName(u8* self) {
    s32 sel = *(s32*)(self + 0x12F4);
    if (sel < 3) {
        u8* row = *(u8**)(gGameDb->data + 0x14D0) + sel * 8;
        return TextFromHash(*(u32*)(row + 4));
    }
    return TextOther();
}

// 0x8011EDAC
s32 QuestLogBook_HasQuest(u8* arg0) {
    s32 id = SaveGetCurrentQuest(*(u8**)((u8*)&gSaveSystem));
    return id != -1;
}
}

// 0x8011F1C4
extern "C" u32 QuestLogBook_HasMainIcon(u8* a3) {
    return *(u32*)(a3 + 0x30) != 0;
}

extern "C" {
// 0x8011F2FC
s32 QuestLogBook_HasNextQuestLocationString(u8* arg0) {
    return SaveGetNextQuestLocation(*(u8**)((u8*)&gSaveSystem)) != 0;
}
}

extern "C" {
extern const char* gBadgeIconPrefix;    // 0x805F8F50
}

// 0x8011CC58
extern "C" void fn_8011CC58(void) {}

extern "C" {
// 0x8011CC5C
// Looks up the badge texture "<prefix>inventory_badge_%03d" for entry idx (0x18-byte records at
// db+0x10A8, id at +0x14), falling back to the placeholder badge.
void* PartFormatBadgeIconName(s32 idx) {
    char buf[0x100];
    u8* rec = *(u8**)(gGameDb->data + 0x10A8) + idx * 0x18;
    void* r;
    SysSprintf(buf, "%sinventory_badge_%03d", gBadgeIconPrefix, (s32)*(s16*)(rec + 0x14));
    r = SharedTexture_FindOrRegister(buf, 0);
    if (r == NULL) {
        SysSprintf(buf, "%sinventory_badge_placeholder", gBadgeIconPrefix);
        r = SharedTexture_FindOrRegister(buf, 0);
    }
    return r;
}
}

// 0x8011D030
extern "C" void fn_8011D030(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x1330) = a4;
}

// 0x8011ECC4
extern "C" void fn_8011ECC4(void) {}

// 0x8011ECC8
extern "C" void fn_8011ECC8(void) {}

// 0x8011F1D8
extern "C" s32 fn_8011F1D8(u8* a3) {
    return *(s32*)(a3 + 0x30);
}

extern "C" {
u32  SaveHasBadge(u8* s, u32 badge);                                 // 0x80223308

// Looks a text id up in the string tables (ids with the top bit set use the second table),
// as the inlined text lookup in the callers below does.
static const char* TextLookup(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((u32)id & 0x80000000u) {
        StringTable* t2 = (*(StringTable**)&gStringTable2);
        if (t2 != NULL) {
            if (t2->strings != NULL && ((u32)id & 0x7FFFFFFFu) < t2->count) {
                return t2->strings[(u32)id & 0x7FFFFFFFu];
            }
            return gEmptyString;
        }
    }
    StringTable* t = gStringTable;
    if (t->strings != NULL && (u32)id < t->count) return t->strings[id];
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}
}

// Resolve a string id; bit 31 selects the secondary table.
static const char* BadgeText(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = (u32)id & 0x7FFFFFFF;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count) return (*(StringTable**)&gStringTable2)->strings[index];
        return gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) return gStringTable->strings[(u32)id];
    return id == -1 ? gStrNotFoundUpper : gEmptyString;
}

extern "C" {
// 0x8011C7A0
// Builds the badge inventory list: one 0x1C-byte row per owned badge (name, description,
// category, icon), plus per-category owned/total counters.
void BadgesBook_Open(u8* arg0) {
    s32 i = 0;
    s32 off = 0;
    *(s32*)(arg0 + 0x4) = 3;
    *(s32*)(arg0 + 0x8) = 4;
    *(s32*)(arg0 + 0x12F0) = 0;
    *(s32*)(arg0 + 0x12F4) = 3;
    *(s32*)(arg0 + 0x4) = 1;
    *(s32*)(arg0 + 0x12F8) = 0;
    *(s32*)(arg0 + 0x12FC) = 0;
    *(s32*)(arg0 + 0x1300) = 0;
    *(s32*)(arg0 + 0x1304) = 0;
    *(s32*)(arg0 + 0x1308) = 0;
    *(s32*)(arg0 + 0x130C) = 0;
    *(s32*)(arg0 + 0x1310) = 0;
    *(s32*)(arg0 + 0x1314) = 0;
    while (i < *(s32*)(gGameDb->data + 0x10AC)) {
        u8* ent = *(u8**)(gGameDb->data + 0x10A8) + off;
        s32 id    = *(s32*)(ent + 0x0);
        u32 hash1 = *(u32*)(ent + 0x4);
        u32 hash2 = *(u32*)(ent + 0x8);
        s32 cat   = *(s32*)(ent + 0xC);
        if (SaveHasBadge(gSaveSystem, (u32)i) != 0) {
            u8* row = arg0 + *(s32*)(arg0 + 0x12F0) * 0x1C;
            char path[0x58];
            *(u32*)(row + 0x1C) = hash1;
            *(const char**)(row + 0x20) = BadgeText(TextIdFromHash(hash1));
            *(u32*)(row + 0x24) = hash2;
            *(const char**)(row + 0x28) = BadgeText(TextIdFromHash(hash2));
            *(s32*)(row + 0x2C) = cat;
            u8* rec = *(u8**)(gGameDb->data + 0x10A8) + id * 0x18;
            SysSprintf(path, "%sinventory_badge_%03d", gBadgeIconPrefix, (int)*(s16*)(rec + 0x14));
            u8* icon = SharedTexture_FindOrRegister(path, 0);
            if (icon == NULL) {
                SysSprintf(path, "%sinventory_badge_placeholder", gBadgeIconPrefix);
                icon = SharedTexture_FindOrRegister(path, 0);
            }
            *(u8**)(row + 0x34) = icon;
            if (fn_80109A0C((s32)(intptr_t)icon) != 0) {
                *(u8**)(row + 0x30) = *(u8**)(row + 0x34);
                *(u8**)(row + 0x34) = NULL;
            }
            *(s32*)(arg0 + 0x12F0) = *(s32*)(arg0 + 0x12F0) + 1;
            *(s32*)(arg0 + cat * 8 + 0x12FC) = *(s32*)(arg0 + cat * 8 + 0x12FC) + 1;
            *(s32*)(arg0 + 0x1314) = *(s32*)(arg0 + 0x1314) + 1;
        }
        off += 0x18;
        i++;
        *(s32*)(arg0 + cat * 8 + 0x12F8) = *(s32*)(arg0 + cat * 8 + 0x12F8) + 1;
        *(s32*)(arg0 + 0x1310) = *(s32*)(arg0 + 0x1310) + 1;
    }
    gBadgesBookTextureLoaded = 0;
}
}

// 0x8011CD10
extern "C" u32 BadgesBook_IsTextureAsyncLoaded(void) { return gBadgesBookTextureLoaded; }

extern "C" {
// 0x8011F1E0
// Text of the entry found by SaveGetJournalMessage: counted from the front (+1) when the flag byte at
// +0x2B is set, otherwise counted from the back of the +0x2C entries. NULL when out of range.
const char* QuestLogBook_GetSubQuestDescription(u8* arg0, s32 arg1) {
    u8* e = NULL;
    if (arg0[0x2B] != 0) {
        e = SaveGetJournalMessage(gSaveSystem, arg1 + 1, 0);
    } else {
        s32 n = *(s32*)(arg0 + 0x2C);
        if (arg1 < n) e = SaveGetJournalMessage(gSaveSystem, 0, n - arg1 - 1);
    }
    if (e == NULL) return NULL;
    return TextLookup(TextIdFromHash(*(u32*)e));
}
}

extern "C" {
char* QuestLogBook_GetCounter(u8* obj, s32 idx);                               // 0x8011F104
}

extern "C" {
// 0x801147F4
ScriptValue QuestLog_GetCounter(s32 a0) {
    u8* sub = SectionQuery(kHashQuestLog);
    if (sub == NULL) {
        return 0;
    }
    return (ScriptValue)(void*)QuestLogBook_GetCounter(sub, a0);
}
}

extern "C" {
extern u8 gConversationStarted;        // 0x805FB0E0
}

extern "C" {
// 0x800E6BD4
// TRUE when the world is in phase 6 and (flag byte or the state record's byte +0x10 is set), or
// in another phase and (Conversation_IsActive or the state record's byte +0x10 is set).
BOOL Conversation_IsActiveOrPending(void) {
    BOOL r = 0;
    if (WorldGetPhase(gGame + 0xD5F0) == 6) {
        if (((u8*)&gConversationStarted)[0] != 0 || *(u8*)((u8*)gQuestCounterState + 0x10) != 0) r = 1;
    } else if (Conversation_IsActive() != 0 || *(u8*)((u8*)gQuestCounterState + 0x10) != 0) {
        r = 1;
    }
    return r;
}
}
