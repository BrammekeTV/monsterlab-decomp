#include <math.h>
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   ChoiceInit(u8* c);                                         // 0x8020F36C
}

// 0x801B4090 (C++ linkage in small_801Bb.cpp)
void DebugActionMenu_AllocNode(u8* p, u8* val);

extern "C" {
char*   strncpy(char* dst, const char* src, size_t n);

void*   DebugMenu_Construct(void* p);                                   // 0x801B373C

u8*     fn_801B3938(u8* a3);                                    // 0x801B3938

void*   MemAllocCounted(s32 n);                                     // 0x801D40E0

extern const char lbl_80358538[];   // 0x80358538 (name string)

extern u8  gInputLock[];          // 0x8047C7D8

// Callees (matched to existing definitions where they exist).
void*  ChoiceDestroy(void* c, s32 del);                               // 0x8020F394

u8*    DebugMenu_Delete(u8* p, s32 del);                                   // 0x801B37C4

void   operator_delete(void* p);                                      // 0x801D426C

s32    BattleListActions(u8* stats, void* out);   // 0x8021415C (asm also sets r5 = 10, r6 = 0)

const char* ReactionName(s32 id);

int    SysSprintf(char* buf, const char* fmt, ...);   // 0x80142EF8

char*  BattleSideLabel(s32 idx, u8* buf);

void   DebugMenu_AddEntry(u8* menu, const char* name, void* a, void* b, void* c, void* d, void* e, void* user);   // 0x801B381C

void   DebugMenu_FreeEntries(u8* p);   // 0x801B38BC

const char* PartDefEnumName(s32 idx);   // 0x8020E438

u32    fn_8021EF70(u8* part);   // 0x8021EF70

int    strcmp(const char* a, const char* b);

extern void* gCombatOMatic;

extern f32 lbl_805FCEF8;
extern f32 lbl_805FD0E0;
extern f32 lbl_805FD300;
}

extern "C" s32 DebugActionMenu_OnItemPicked(u8* a3);  // 0x8003FF7C

extern "C" {
// 0x8003FB24
// Constructor: clears the state fields, inits the choice at +0x8C, and points ten link slots
// (every 0xC bytes from +0) back at the object.
u8* DebugActionMenu_Init(u8* p) {
    *(s32*)(p + 0x84) = 0;
    *(u8*)(p + 0x88) = 0;
    ChoiceInit(p + 0x8C);
    *(u8*)(p + 0x98) = 0;
    *(u8**)(p + 0x0)  = p;
    *(u8**)(p + 0xC)  = p;
    *(u8**)(p + 0x18) = p;
    *(u8**)(p + 0x24) = p;
    *(u8**)(p + 0x30) = p;
    *(u8**)(p + 0x3C) = p;
    *(u8**)(p + 0x48) = p;
    *(u8**)(p + 0x54) = p;
    *(u8**)(p + 0x60) = p;
    *(u8**)(p + 0x6C) = p;
    return p;
}

// 0x8003FB98
// Deleting destructor: releases the pointer at +0x84 (DebugMenu_Delete), destroys the choice at +0x8C, frees if del > 0.
u8* DebugActionMenu_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        DebugMenu_Delete(*(u8**)(arg0 + 0x84), 1);
        ChoiceDestroy(arg0 + 0x8C, -1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8003FC00
// Allocates the 0x70-byte record (MemAllocCounted, then DebugMenu_Construct), stores it at +0x84 and copies
// the name string into it (0x5F bytes, NUL at +0x5F).
void DebugActionSelectionMenu(u8* arg0) {
    u8* rec = (u8*)MemAllocCounted(0x70);
    if (rec != NULL) {
        rec = (u8*)DebugMenu_Construct(rec);
    }
    *(void**)(arg0 + 0x84) = rec;
    strncpy((char*)rec, lbl_80358538, 0x5F);
    rec[0x5F] = 0;
}

// 0x8003FC6C
// Rebuilds the action menu (menu object at self + 0x84): a title, the fighter's name line, then
// one entry per usable (limb, action) pair of fighter `arg1` with the action name, the limb part
// name and its two stats (scaled by the part's tier when the limb has a part). Each entry's user
// data is a 0xC record in self + 4.. (limb, action). If the previously selected entry is no longer
// present the selection resets to the first list node.
void DebugActionMenu_Build(u8* self, u8* arg1) {
    char nameBuf[0x40];
    char title[0x100];
    char line[0x100];
    char limbName[0x80];
    char actName[0x80];
    u8 opts[0x50];
    PartDef def;
    u8* sel;
    s32 found = 0;

    DebugMenu_FreeEntries(*(u8**)(self + 0x84));
    DebugMenu_AddEntry(*(u8**)(self + 0x84), lbl_80358538 + 0x18, NULL, NULL, NULL, NULL,
                *(void**)((u8*)gCombatOMatic + 0x260), self);
    BattleSideLabel(*(s32*)(arg1 + 0x44), (u8*)nameBuf);   // result unused, the text is in nameBuf
    SysSprintf(title, lbl_80358538 + 0x28, nameBuf);
    DebugMenu_AddEntry(*(u8**)(self + 0x84), title, NULL, NULL, NULL, NULL, NULL, self);
    s32 n = BattleListActions(arg1 + 0x20, opts);
    u8* list = *(u8**)(*(u8**)(*(u8**)(self + 0x84) + 0x60) + 0x14);
    sel = list != NULL ? list + 8 : NULL;
    u8* ent = opts;
    u8* rec = self;
    for (s32 i = 0; i < n; i++) {
        u8** limb = *(u8***)ent;
        s32 defIdx = **(s32**)limb;
        PartDbGetDef(&def, gGameDb, defIdx);
        const u8* row = *(const u8**)(gGameDb->data + 0x430) + *(s32*)(ent + 4) * 0x14;
        s32 type = *(const s32*)(row + 4);
        SysSprintf(actName, "%s", ReactionName(type));
        SysSprintf(limbName, "%s", PartDefEnumName(defIdx));
        s32 s1 = *(const s8*)(row + 0x10);    // cost byte (asm: first byte of the copied word +0x10)
        s32 s2 = *(const s16*)(row + 0xE);    // damage (asm: second half of the copied word +0xC)
        if (*limb != NULL) {
            u8 tier = fn_8021EF70(*(u8**)limb);
            s1 = (s32)((f32)(s1 * tier) / lbl_805FD0E0);
            s2 = (s32)((f32)(s2 * tier) / lbl_805FD0E0);
        }
        SysSprintf(line, lbl_80358538 + 0x4C, limbName, actName, s1, s2);
        *(void**)(rec + 0x4) = *(void**)ent;
        *(s32*)(rec + 0x8) = *(s32*)(ent + 4);
        DebugMenu_AddEntry(*(u8**)(self + 0x84), line, NULL, NULL, NULL, (void*)DebugActionMenu_OnItemPicked, NULL, rec);
        if (strcmp((const char*)(fn_801B3938(*(u8**)(self + 0x84)) + 0x60), line) == 0) found = 1;
        ent += 8;
        rec += 0xC;
    }
    if (found == 0) *(u8**)(*(u8**)(self + 0x84) + 0x64) = sel;
}

// 0x8003FF30
// Once only (while the first byte of gInputLock is 0): registers the record at +0x84 and sets +0x98.
void DebugActionMenu_Open(u8* arg0) {
    if (gInputLock[0] == 0) {
        DebugActionMenu_AllocNode(gInputLock, *(u8**)(arg0 + 0x84));
        *(u8*)(arg0 + 0x98) = 1;
    }
}
}

// 0x8003FF7C
// Copies two words of the object at the first word of the block at +0xD4 into its block, sets the flag
// at +0x88 and returns the word that was last copied.
extern "C" s32 DebugActionMenu_OnItemPicked(u8* a3) {
    u8* block = *(u8**)(a3 + 0xD4);
    u8* owner = *(u8**)(block + 0x0);
    *(s32*)(owner + 0x8C) = *(s32*)(block + 0x8);
    s32 last = *(s32*)(*(u8**)(block + 0x4) + 0x4);
    *(s32*)(owner + 0x94) = last;
    *(u8*)(owner + 0x88) = 1;
    return last;
}

// 0x8003FFA4
// When the byte at +0x88 is 1, copies the sub-record (+0x8C word, +0x90 byte, +0x94 word) into a4;
// returns the byte at +0x88.
extern "C" u32 DebugActionMenu_TakeChoice(u8* a3, u8* a4) {
    if (*(u8*)(a3 + 0x88) == 1) {
        *(u32*)(a4 + 0x0) = *(u32*)(a3 + 0x8C);
        *(u8*)(a4 + 0x4) = *(u8*)(a3 + 0x90);
        *(u32*)(a4 + 0x8) = *(u32*)(a3 + 0x94);
    }
    return *(u8*)(a3 + 0x88);
}

extern "C" {
// 0x8003FFD0
// Returns the word at +0x8 of the sub-record at +0xD4, or -1 when the record, that sub-record
// or the flag word at +0xCC is missing.
s32 DebugActionMenu_SelectedValue(u8* arg0) {
    u8* r = fn_801B3938(*(u8**)(arg0 + 0x84));
    if (r == NULL) {
        return -1;
    }
    u8* sub = *(u8**)(r + 0xD4);
    if (sub == NULL || *(s32*)(r + 0xCC) == 0) {
        return -1;
    }
    return *(s32*)(sub + 0x8);
}
}

// 0x8021EF70
// Returns the byte at offset (the byte at +0x11) + 0x11 from a3: the byte at +0x11 is a relative offset.
extern "C" u32 fn_8021EF70(u8* a3) {
    u32 offset = *(u8*)(a3 + 0x11);
    return *(u8*)(a3 + offset + 0x11);
}
