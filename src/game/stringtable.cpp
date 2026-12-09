#include "types.h"
#include <string.h>
#include "revolution.h"
#include <math.h>

struct StringTable;

struct GameDb;

extern "C" {
s32 TextIdFromHash(u32 hash);

s32 fn_8022E430(u8* a3);

s32 fn_8022E438(u8* a3);

extern "C++" GameDb* gGameDb;

extern "C++" StringTable* gStringTable;

extern "C++" void* gStringTable2;

extern u8* gSaveSystem;

extern const char lbl_805F8748[];

extern const char gEmptyString[];

extern const char gStrNotFound[];

extern const char gStrNotFoundUpper[];
}

typedef void (*TagFn)(u8* rec, u8* text);

extern "C" {
s32   fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)

extern u8     gTextTagTable[];           // 0x80385F58 (text tag table, 0x10-byte entries)

extern s32    gTextTagCount;             // 0x805F9738 (text tag table count)

s32    String_ReplaceFirst(char* text, const char* pattern, const char* replacement);  // 0x801F0448
}

extern u8 lbl_805F8740[];

extern u8 lbl_805F8744[];

// 0x80051EEC
extern "C" u8* TextVar_Newline(void) { return lbl_805F8740; }

// 0x80051EF4
extern "C" u8* TextVar_CarriageReturn(void) { return lbl_805F8744; }

extern "C" {
// 0x80051F44
// Looks up the display string of the entry selected by fn_8022E438 in the game database
// (16-byte entries at table +0x4F00): text id from the entry hash, then the string table
// (high bit set = the second table). Falls back to a placeholder when nothing matches.
const char* TextVar_MerchantIngredientName(void) {
    const char* str = lbl_805F8748;
    s32 idx = fn_8022E438(*(u8**)((u8*)&gSaveSystem));
    if (idx != -1) {
        u8* table = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x4F00);
        u8* entry = table + idx * 0x10;
        u32 hash = *(u32*)(entry + 0x4);
        s32 id = TextIdFromHash(hash);
        if (id == -1) {
            str = gStrNotFound;
        } else if ((id & 0x80000000) && (u8*)(*(StringTable**)&gStringTable2) != NULL) {
            u8* st2 = (u8*)(*(StringTable**)&gStringTable2);
            u8* strs = *(u8**)st2;
            u32 k = (u32)id & 0x7FFFFFFF;
            if (strs != NULL && k < *(u32*)(st2 + 0xC)) {
                str = (const char*)*(u8**)(strs + k * 4);
            } else {
                str = gEmptyString;
            }
        } else {
            u8* st = (u8*)gStringTable;
            u8* strs = *(u8**)st;
            if (strs != NULL && (u32)id < *(u32*)(st + 0xC)) {
                str = (const char*)*(u8**)(strs + (u32)id * 4);
            } else {
                str = gEmptyString;
                if (id == -1) str = gStrNotFoundUpper;
            }
        }
    }
    return str;
}

// 0x800520F0
// Same lookup as TextVar_MerchantIngredientName, using the selector fn_8022E430.
const char* TextVar_MerchantIngredient2Name(void) {
    const char* str = lbl_805F8748;
    s32 idx = fn_8022E430(*(u8**)((u8*)&gSaveSystem));
    if (idx != -1) {
        u8* table = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x4F00);
        u8* entry = table + idx * 0x10;
        u32 hash = *(u32*)(entry + 0x4);
        s32 id = TextIdFromHash(hash);
        if (id == -1) {
            str = gStrNotFound;
        } else if ((id & 0x80000000) && (u8*)(*(StringTable**)&gStringTable2) != NULL) {
            u8* st2 = (u8*)(*(StringTable**)&gStringTable2);
            u8* strs = *(u8**)st2;
            u32 k = (u32)id & 0x7FFFFFFF;
            if (strs != NULL && k < *(u32*)(st2 + 0xC)) {
                str = (const char*)*(u8**)(strs + k * 4);
            } else {
                str = gEmptyString;
            }
        } else {
            u8* st = (u8*)gStringTable;
            u8* strs = *(u8**)st;
            if (strs != NULL && (u32)id < *(u32*)(st + 0xC)) {
                str = (const char*)*(u8**)(strs + (u32)id * 4);
            } else {
                str = gEmptyString;
                if (id == -1) str = gStrNotFoundUpper;
            }
        }
    }
    return str;
}

// 0x801F00DC
// Parses a text line in place: "[Tag...]" sequences matching the tag table (gTextTagTable, 0x10-byte
// entries: name, id, parse fn, skip) are removed from the text and recorded in the 0xC-byte records
// at table (id, offset into the stripped text, parse fn output); the list ends with id -1.
void StringTable_ParseLineTags(u8* self, u8* line, u8* table) {
    u8* rec = table;
    u8* rd = line;
    u8* wr = line;
    if (rec == NULL) return;
    while ((s8)*rd != 0) {
        u8 c = *rd;
        if ((s8)c == 0x5B) {
            u8* ent = gTextTagTable;
            s32 off = (s32)(wr - line);
            rd += 1;
            for (s32 i = 0; i < gTextTagCount; i++) {
                const char* name = *(const char**)ent;
                u32 n = (u32)strlen(name);
                if (fn_80338A2C((const char*)rd, name, n) == 0) {
                    rd = rd + n + *(s32*)(ent + 0xC);
                    (*(TagFn*)(ent + 0x8))(rec, rd);
                    *(s32*)(rec + 0x0) = *(s32*)(ent + 0x4);
                    *(s32*)(rec + 0x4) = off;
                    rec += 0xC;
                    while (*rd != 0x5D) {
                        rd += 1;
                    }
                    rd += 1;
                }
                ent += 0x10;
            }
        } else {
            if (rd > wr) {
                *wr = c;
            }
            wr += 1;
            rd += 1;
        }
    }
    *(s32*)(rec + 0x4) = (s32)(wr - line);
    *(s32*)(rec + 0x0) = -1;
    *wr = 0;
}

// 0x801F020C
// Text markup: replaces the button tags ([XB], [CB], [TB], [SB], [UP], [DN], [LE], [RI], [ST],
// [SE], [HO], [L1], [R1], [NBSP], $nonbreakingspace) with their font glyph characters and the
// literal "\n" with a newline, repeating each replacement until none is left. self is unused.
void StringTable_ReplaceButtonTags(u8* self, char* line) {
    static const char* const kTags[13] = {
        "[XB]", "[CB]", "[TB]", "[SB]", "[UP]", "[DN]", "[LE]", "[RI]", "[ST]", "[SE]", "[HO]", "[L1]", "[R1]"
    };
    static const char* const kGlyphs[13] = {
        "\xA4", "\xBA", "\x89", "\x7F", "\x86", "\x87", "\xAB", "\xBB", "\xA7", "\xB1", "\xB6", "\xF7", "\xAC"
    };
    for (s32 i = 0; i < 13; i++) {
        while (String_ReplaceFirst(line, kTags[i], kGlyphs[i]) != 0) {}
    }
    while (String_ReplaceFirst(line, "[NBSP]", "\xA0") != 0) {}
    while (String_ReplaceFirst(line, "$nonbreakingspace", "\xA0") != 0) {}
    while (String_ReplaceFirst(line, "\\n", "\n") != 0) {}
}
}

extern "C" void StringTable_LoadLanguageFile(u8*, s32, char*);

// 0x801EFC7C
extern "C" void StringTableInit(u8* a3, s32 a4, u8* a5) {
    *(s32*)a3 = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    gStringTable2 = a3;
    StringTable_LoadLanguageFile(a3, a4, (char*)a5);
}

extern "C" {
char* fn_80338BC0(char* s, const char* sub);                    // 0x80338BC0 (strstr)

u32   strlen(const char* s);
}

extern "C" {
// 0x801F0448
// Replaces the first occurrence of `pattern` in `text` with `repl` (in place). Returns 1 if replaced.
s32 String_ReplaceFirst(char* text, const char* pattern, const char* repl) {
    s32 ok;
    char* dst;
    char* tail;
    char* end;
    if (text == NULL || *text == 0 || pattern == NULL || *pattern == 0) {
        return 0;
    }
    ok = 0;
    dst = fn_80338BC0(text, pattern);
    if (dst != NULL) {
        tail = dst + strlen(pattern);
        end = text + strlen(text);
        while (*repl != 0) {
            *dst++ = *repl++;
        }
        while (tail < end && *tail != 0) {
            *dst++ = *tail++;
        }
        ok = 1;
        *dst = 0;
    }
    return ok;
}
}
