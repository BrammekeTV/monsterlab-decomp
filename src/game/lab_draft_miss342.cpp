// Functions of src/game/draft_miss342.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Small functions batch 342: id pool table, sound load, script dispatch, lab text lookups, test-failed report.
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"

extern "C++" u8 gFlag805FB948;
extern "C++" u8 gIdPool[];
extern "C++" MEMAllocator gSysAllocator;
extern "C++" u8* gWorldState;
extern "C++" s32 gZoneResourceSize;
struct StringTable;
extern "C++" StringTable* gStringTable;  // 0x805FB910
extern "C++" StringTable* gStringTable2;  // 0x805FB90C
extern "C++" u8* lbl_805FBBE0;

typedef void (*VFn)(void* self, ...);
typedef u8* (*VFnPtr)(void* self, ...);

extern "C" {
void*  IdPoolNext(void* pool);                                 // 0x801E6EB0
u32    StringHash(const char* s);                              // 0x801EB704
void   LabReleasePart(u8* inv, PartInstance* p);
int    SysSprintf(char* buf, const char* fmt, ...);
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);
s32    ScriptTableFindIndex(void* p);                                   // 0x801DC9B0
s32    LabBooks_801E5F48(u8* pool, const char* name, u32 hash);
void NetErrorManagerReset(void);                              // 0x801F2EE4
void   fn_801F5414(u8* p);                                     // 0x801F5414
void   fn_801F5270(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);  // 0x801F5270
void   fn_80333B34(char* dst, char* src);                      // 0x80333B34
void*  UTF8ToUCS2String(const char* path, const char* mode);        // 0x80333D50
void   fclose(void* obj);                                 // 0x80333B60
s32    fn_8010F880(u32 sig, s32 func, u32* args);              // 0x8010F880
BOOL   ScriptDispatch(s32 func, u32 sig, u32* args, u32* result);
void   fn_8012189C(void);                                      // 0x8012189C
u8*    GetGlobalSettings(void);                                // 0x801D2BF8

extern u8  lbl_803C4298[];
extern u8  lbl_803C75C8[];
extern u8  lbl_803F22D8[];

extern s32 lbl_805FB22C;
extern s32 lbl_805FB230;
extern s32 lbl_805FB234;
extern u8  lbl_805FB228;
extern u8* lbl_805FB220;
extern u8* lbl_805FB224;
extern s32 lbl_805FBB38;
extern const char lbl_805F8200[];
extern const char lbl_805F8EB8[];
extern const char lbl_805F8EC0[];
extern const char lbl_805F8EC8[];
extern const char lbl_805F8ECC[];
extern const char lbl_805F8ED0[];
extern const char lbl_805F8ED4[];
extern const char lbl_805F8ED8[];
extern const char lbl_805F8EDC[];
extern const char lbl_805F9178[];
extern const char lbl_8036C8B8[];
extern const char lbl_8036C8C8[];
extern const char lbl_80375E18[];
extern const char lbl_80354800[];
extern const char lbl_8035480C[];

// Fills the 0x7D0-entry id table (0x40 bytes each) and resets the table flags.
// arg5 is the caller's r5 (not set in these functions), passed on to SysSprintf.
static void ResetIdTable(s32 arg5) {
    u8* rec = lbl_803C75C8;
    s32 i = 0;

    lbl_805FB230 = 1;
    lbl_805FB22C = 1;
    lbl_805FB234 = 0;
    lbl_805FB228 = 0;
    do {
        *(void**)(rec + 0x0) = IdPoolNext(gIdPool);
        *(s32*)(rec + 0x4) = 0;
        *(s32*)(rec + 0x38) = 0;
        SysSprintf((char*)(rec + 0x8), lbl_805F8EDC, arg5);
        i += 1;
        *(s32*)(rec + 0x3C) = 0;
        rec += 0x40;
    } while (i < 0x7D0);
}

// Shared tail of the lab text getters: id -1 is "not found"; ids with bit 31 come from the second table.
static const char* LabTextFromId(s32 id) {
    u32 uid = (u32)id;
    u8* strs;
    u32 idx;

    if (id == -1) {
        return lbl_80354800;
    }
    if ((uid & 0x80000000u) != 0 && gStringTable2 != NULL) {
        strs = *(u8**)((u8*)gStringTable2 + 0x0);
        if (strs != NULL) {
            idx = uid & 0x7FFFFFFFu;
            if (idx < (u32)*(s32*)((u8*)gStringTable2 + 0xC)) {
                return *(const char**)(strs + idx * 4);
            }
        }
        return lbl_805F8200;
    }
    strs = *(u8**)((u8*)gStringTable + 0x0);
    if (strs != NULL && uid < (u32)*(s32*)((u8*)gStringTable + 0xC)) {
        return *(const char**)(strs + uid * 4);
    }
    return lbl_805F8200;
}











// 0x8011D79C
// Returns the text for the record selected by the save block index (0x128) in the game db table.
const char* LabBooks_8011D79C(void) {
    u8* data = *(u8**)((u8*)gGameDb + 0xC);
    u8* table = *(u8**)(data + 0x63C8);
    s32 idx = *(s32*)(lbl_805FBBE0 + 0x128);
    u8* rec = table + idx * 16;
    u32 hash = *(u32*)(rec + 0x4);

    return LabTextFromId(TextIdFromHash(hash));
}





}  // extern "C"
