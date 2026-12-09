// Mixed small functions (UI text, loader slots, quaternion records, YCbCr row, node walker).
#include <string.h>

#include "types.h"
#include "game/node_ref.h"
#include "engine/math.h"

typedef void* (*AllocFn)(u32 size, const char* tag, void* self);

extern "C" {

u8*    GetGlobalSettings(void);                                 // 0x801D2BF8

int    SysSprintf(char* buf, const char* fmt, ...);             // 0x8033..

u8*    LoadTextFile(const char* path, s32* outSize, void* alloc);  // 0x801EBEFC (load file)

void   StringTable_ParseLineTags(u8* self, u8* line, u8* table);              // 0x801F00DC
void   StringTable_ReplaceButtonTags(u8* self, u8* line);                         // 0x801F020C
s32    fn_8033861C(const char* s, const char* fmt, ...);        // 0x8033861C (sscanf)

extern u8   gWorldState[];         // 0x803E6D00

extern u8*  lbl_805F96D8;          // 0x805F96D8 (default string slot)

extern u8*  gStringTableAlloc;          // 0x805FB914 (allocator object, first word = alloc fn)

}
extern "C++" s32 gZoneResourceSize;    // 0x805FB94C

extern "C" {

// Sum of the 13 zone-count words at +0x34..+0x64 of the global settings.
static s32 SettingsTotal(void) {
    u8* g = GetGlobalSettings();
    s32 sum = 0;
    for (s32 o = 0x34; o <= 0x64; o += 4) sum += *(s32*)(g + o);
    return sum;
}

// 0x801F4B6C
// Finds the live entity whose handle (+0x30) equals id: walks the zone table in the world state
// (one 0x30-byte record per zone, kind 6 = zone slot) and each zone's two entity lists.
void* World_FindEntityByHandle(s32 id) {
    if ((u32)id == 0xFFFFFFFFu) return NULL;
    u8* found = NULL;
    s32 i = 0;
    s32 off = 0;
    while (i < SettingsTotal() + 1) {
        s32 zone = -1;
        if (i == SettingsTotal()) {
            zone = 0;
        } else {
            u8* rec = *(u8**)(gWorldState + 0xB0) + off;
            if (*(s32*)(rec + 4) == 6) zone = *(s32*)(rec + 8);
        }
        if (zone >= 0) {
            u8* world = *(u8**)gWorldState;
            u8* zr = *(u8**)(world + 0x1A4) + zone * gZoneResourceSize;
            s32 count = *(s32*)(zr + 0x94) + *(s32*)(zr + 0x98);
            bool hit = false;
            if (count > 0) {
                s32 j = 0;
                s32 byteOff = 0;
                do {
                    u8* z2 = *(u8**)(world + 0x1A4) + zone * gZoneResourceSize;
                    s32 n1 = *(s32*)(z2 + 0x94);
                    u8* ent;
                    if (j < n1) ent = *(u8**)(*(u8**)(z2 + 0x120) + byteOff);
                    else        ent = *(u8**)(*(u8**)(z2 + 0x12C) + (j - n1) * 4);
                    if (ent != NULL && *(u32*)(ent + 0x30) == (u32)id) {
                        found = ent;
                        hit = true;
                        break;
                    }
                    byteOff += 4;
                    j++;
                } while (j < count);
            }
            if (hit) break;
        }
        off += 0x30;
        i++;
    }
    return found;
}

// 0x801EFC9C
// Loads the language text table "TEXT/STR_<lang>[_]<suffix>.TXT" (lang 1..4 = FR/GE/IT/SP, else EN)
// into self: +0x10 raw file, +0xC line count, +0x0 line pointers, +0x4 per-line '[' marker tables.
void StringTable_LoadLanguageFile(u8* self, s32 lang, const char* suffix) {
    const char* tag;
    switch (lang) {
    case 1: tag = "FR"; break;
    case 2: tag = "GE"; break;
    case 3: tag = "IT"; break;
    case 4: tag = "SP"; break;
    default: tag = "EN"; break;
    }
    const char* sep = (*suffix != 0) ? "_" : "";
    char path[0x100];
    s32 size;
    s32 lineCount;
    s32 hex;
    SysSprintf(path, "%s/STR_%s%s%s.TXT", "TEXT", tag, sep, suffix);
    u8* data = LoadTextFile(path, &size, gStringTableAlloc);
    *(u8**)(self + 0x10) = data;
    if (data == NULL) return;

    u8* p = data;
    u8* end = data + size;
    while (*p != 0xA && p < end) p++;
    if (p < end) {
        *p = 0;
        if (p[-1] == 0xD) p[-1] = 0;
    }
    u8* cur = p + 1;
    fn_8033861C((const char*)data, "%d\t%x", &lineCount, &hex);
    if (lineCount == 0) return;

    *(s32*)(self + 0xC) = lineCount;
    AllocFn alloc = *(AllocFn*)gStringTableAlloc;
    u8** lines = (u8**)alloc((u32)lineCount * 4, "LocalStringTable", gStringTableAlloc);
    *(u8***)(self + 0x0) = lines;
    if (lines == NULL) return;
    // the original leaves the third argument unset on this call
    u8** tables = (u8**)(*(AllocFn*)gStringTableAlloc)(*(u32*)(self + 0xC) * 4, "LocalStringTable", gStringTableAlloc);
    *(u8***)(self + 0x4) = tables;
    if (tables == NULL) return;

    for (u32 i = 0; i < *(u32*)(self + 0xC); i++) (*(u8***)(self + 0x0))[i] = lbl_805F96D8;

    u32 n = 0;
    s32 off = 0;
    while (n < *(u32*)(self + 0xC) && cur < end) {
        *(u8**)(*(u8**)(self + 0x0) + off) = cur;
        while (*cur != 0xA && cur < end) cur++;
        if (cur < end) {
            *cur = 0;
            if (cur[-1] == 0xD) cur[-1] = 0;
        }
        cur++;
        StringTable_ReplaceButtonTags(self, *(u8**)(*(u8**)(self + 0x0) + off));

        s32 brackets = 0;
        u8* t = *(u8**)(*(u8**)(self + 0x0) + off);
        while ((s8)*t != 0) {
            if ((s8)*t == 0x5B) brackets++;   // '['
            t++;
        }
        u8* table = NULL;
        if (brackets != 0) {
            table = (u8*)(*(AllocFn*)gStringTableAlloc)((u32)(brackets + 1) * 0xC, "LocalStringTable", gStringTableAlloc);
        }
        *(u8**)(*(u8**)(self + 0x4) + off) = table;
        StringTable_ParseLineTags(self, *(u8**)(*(u8**)(self + 0x0) + off), *(u8**)(*(u8**)(self + 0x4) + off));
        off += 4;
        n++;
    }
}

}  // extern "C"
