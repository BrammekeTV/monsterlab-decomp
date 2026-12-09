// Save game: Wii NAND save file "game.msa", banner/icon setup and the loading picture
// drawn while saving.
// Original object: .text 0x80011018 - 0x80011C90 (auto_03_80011018_text.s)
//
// The save code was inherited from the studio's previous game: the default banner names
// are "SAVEDATA_TITLE" / "DEATHJR2" (Death Jr. 2).
//
// PC port note: the platform layer maps the save file API (fopen/fread/fwrite on the
// "Wii NAND" wrapper, 0x80206xxx) to a file in the user's save folder.
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "engine/engine.h"
#include "game/game.h"

extern "C" {
s32   NANDCheck(u32 fsBlock, u32 inode, u32* answer);       // 0x80268194
void  SaveSetParams(void* state, void* params);              // 0x80206AA0
s32   SaveSetBanner(const char* title, const char* sub, s32* out);   // 0x80206AA4
s32   SaveOpen(const char* name, const char* mode);          // 0x80206474
s32   SaveRead(s32 handle, void* buf, u32 size);             // 0x8020681C
s32   SaveWriteData(s32 handle, const void* buf, u32 size);  // 0x8020690C
s32   SaveClose(s32 handle);                                 // 0x802067BC
s32   SaveSetup(const char* name);                           // 0x802069CC
int  SysSprintf(char* buf, const char* fmt, ...);           // 0x80142EFC
void  BufferFree(void* p);                                   // 0x801D4980
void* TextureLoad(const char* name);                         // 0x801D8E80
void  TextureRelease(void* tex);                             // 0x80184028
void  TextureCacheRemove(void* cache, void* tex);            // 0x80169704
void  Rend_ResetTexBindCache(void);
void  RendBeginFrame(void);  void RendEndFrame(void);  void RendFlush(void);   // 0x8014F0A0 / 0x801508AC / 0x80150148
void  RendClear(int flags, int a, int b, f32 depth);         // 0x801534F0
void  RendSetDefaultState(void);                             // 0x8014855C
void  DrawFullscreenTexture(void* tex);                      // 0x80011C90
void  fn_80150DEC(void); void fn_80151014(void); void PlayTimeStopwatch_Update(void);
void  HomeButtonIcon_UpdateFade(void); void HomeButtonIcon_Draw(void);
}

// Parameters handed to the save wrapper (0x40 bytes).
struct SaveParams {
    u32 unk00[6];
    u32 unk18;        // = 1
    u8  unk1C;        // = 1
    u8  pad1D[3];
    u32 unk20[8];
};

static inline void SaveParamsInit(SaveParams& p) {
    memset(p.unk00, 0, sizeof(p.unk00));
    p.unk18 = 1;
    p.unk1C = 1;
    memset(p.unk20, 0, sizeof(p.unk20));
}

s32  DrawLoadingImage(BOOL draw);
void SaveSetNames(const char* title, const char* file);
void SaveSelectBannerLayout(void);

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

// ---- data ----
#define SAVE_SLOT_COUNT 20
static const char kSaveIcon[]     = "ui\\NEWICON";   ORIG(0x803547A8)
static const char kSaveSlotFormat[]   = "%s_%c_%02d";    ORIG(0x803547B4)
static const char kSaveFile[]     = "game.msa";      ORIG(0x803547C0)
static const char kSaveComment[]  = "New Game";      ORIG(0x803547CC)

extern "C" { extern u8   sSaveState; }
u8   sSaveState;                ORIG(0x805FAEF8)
static u8   sBannerInit;               ORIG(0x805FAEF9)
static char sBannerTitle[0x58];        ORIG(0x803C49C4)
static char sBannerFile[0x58];         ORIG(0x803C4A1C)
char        gLoadingImage[0x58];       ORIG(0x803C4A74)
static char sSaveIconPath[0x58];       ORIG(0x803C4ACC)
static char sSaveCommentText[0x58];    ORIG(0x803C4B24)
u32         gBannerRect[8];            ORIG(0x805FAEFC)   // active layout
static u32  lbl_805FAF1C;                ORIG(0x805FAF1C)
static u32  sBannerRectA[8];           ORIG(0x805FAF20)
static u32  sBannerRectB[8];           ORIG(0x805FAF40)
extern u8   gFlag805FB948;               ORIG(0x805FB948)
extern StringTable* gStringTable;      // 0x805FB910
extern void* gStringTable2;     ORIG(0x805FB90C)
extern u8*  gSaveSystem;               ORIG(0x805FBBE0)
extern "C" s32  lbl_805FB51C;
extern void* gTextureCache;            ORIG(0x805FB5A8)
extern u8   gGame[];                   // 0x803B53A0

static inline const char* GetString(StringTable* t, u32 id, const char* missing) {
    if (t->strings != NULL && id < t->count) return t->strings[id];
    return missing;
}

// Resolve a string id; bit 31 selects the secondary table.
static inline const char* LookupString(u32 id) {
    if (id == 0xFFFFFFFF) return "Not found";
    if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        u32 index = id & 0x7FFFFFFF;
        if ((*(StringTable**)&gStringTable2)->strings != NULL && index < (*(StringTable**)&gStringTable2)->count) return (*(StringTable**)&gStringTable2)->strings[index];
        return index == 0x7FFFFFFF ? "NOT FOUND" : "";
    }
    if (gStringTable->strings != NULL && id < gStringTable->count) return gStringTable->strings[id];
    return id == 0xFFFFFFFF ? "NOT FOUND" : "";
}

static inline void SetIconAndComment(const char* icon, const char* comment) {
    if (icon != NULL) {
        strncpy(sSaveIconPath, icon, 0x55);
        strcat(sSaveIconPath, ".png");
    } else {
        sSaveIconPath[0] = '\0';
    }
    if (comment != NULL) strncpy(sSaveCommentText, comment, 0x55);
    else                 sSaveCommentText[0] = '\0';
}

// The save banner variant ("a" or "b") follows the coin flip made in GameStart.
static inline void SetBannerVariant(void) {
    char buf[0x58];
    s32 variant = gGame[0xC460] ? *(s32*)(gGame + 0xC464) : *(s32*)(gGame + 0xC468);
    snprintf(buf, 0x55, "%s", variant == 0 ? "a" : "b");
    SaveSetNames(buf, NULL);
}

// Slot names "<name>_S_01" .. "_S_20" (allocated and freed again; unused by the wrapper).
static inline void BuildSlotNames(char** names, const char* name) {
    for (int i = 0; i < SAVE_SLOT_COUNT; i++) {
        names[i] = (char*)MemAllocDefault(strlen(name) + 6);
        if (names[i] == NULL) {
            // The original writes the previous slot (bug). For the first slot that is the word below
            // the array: there the tail of the banner-variant text buffer, which nothing reads any
            // more. On the PC that word is whatever the compiler put there, so it is left alone.
            if (i > 0) names[i - 1] = (char*)"";
            break;
        }
        SysSprintf(names[i], kSaveSlotFormat, name, 'S', i + 1);
    }
}

static inline void FreeSlotNames(char** names) {
    for (int i = 0; i < SAVE_SLOT_COUNT; i++) BufferFree(names[i]);
}

// If the NAND has no save data yet, write the banner using string #0x5B5 as its title.
static inline void SetupBannerIfNew(void) {
    u32 answer;
    NANDCheck(4, 1, &answer);
    if (answer == 0) {
        char title[0x100], sub[0x100];
        strcpy(title, GetString(gStringTable, 0x5B5, ""));
        strcpy(sub, "");
        s32 out = 0;
        SaveSetBanner(title, sub, &out);
        *(s32*)(gSaveSystem + 0x924) = out;
    }
}

// 0x80011018
void SaveResetBanner(void) {
    sBannerInit = 0;
}

// 0x80011024
// Write the save file. Returns -1 on error.
s32 SaveGameWrite(const char* name, const void* data, u32 size) {
    SaveParams params;
    SaveParamsInit(params);
    if (data == NULL || size == 0) return -1;

    SetIconAndComment(kSaveIcon, LookupString(*(u32*)(sSirHeader + 8)));
    SaveSelectBannerLayout();
    SetBannerVariant();

    char* slots[SAVE_SLOT_COUNT];
    BuildSlotNames(slots, name);
    SaveSetParams(&sSaveState, &params);

    s32 f = SaveOpen(kSaveFile, "wb");
    if (f < 0) return -1;
    if (SaveWriteData(f, data, size) < 0) return -1;
    if (SaveClose(f) < 0) return -1;

    FreeSlotNames(slots);
    SetupBannerIfNew();
    return DrawLoadingImage(FALSE);
}

// 0x800113CC
// Read the save file. Returns a negative NAND error code, or 3 on success.
s32 SaveGameRead(const char* name, void* data, u32 size) {
    SaveParams params;
    SaveParamsInit(params);

    SetIconAndComment(kSaveIcon, kSaveComment);
    SaveSelectBannerLayout();
    SetBannerVariant();

    char* slots[SAVE_SLOT_COUNT];
    BuildSlotNames(slots, name);
    SaveSetParams(&sSaveState, &params);

    s32 f = SaveOpen(kSaveFile, "rb");
    s32 result = SaveRead(f, data, size);
    SaveClose(f);
    FreeSlotNames(slots);

    switch (result) {
    case -4: case -1: case -15: case -5: case -8:   // NAND_RESULT_* errors
        return result;
    }
    return DrawLoadingImage(FALSE);
}

// 0x8001161C
s32 SaveInit(const char* name) {
    SaveParams params;
    SaveParamsInit(params);

    SaveSelectBannerLayout();
    SaveSetNames(NULL, NULL);
    SaveSetParams(&sSaveState, &params);

    char* slots[SAVE_SLOT_COUNT];
    BuildSlotNames(slots, name);
    SaveSetup(name);
    FreeSlotNames(slots);
    return DrawLoadingImage(FALSE);
}

// 0x80011754
extern "C" s32 SaveInitDefault(void) {
    return SaveInit(kSaveFile);
}

// 0x80011760
// Draw gLoadingImage (extension stripped) full screen for one frame when `draw` is set.
s32 DrawLoadingImage(BOOL draw) {
    u8* tex = NULL;
    if (draw) {
        char name[0x58];
        strncpy(name, gLoadingImage, 0x55);
        name[0x55] = '\0';
        for (s32 i = (s32)strlen(name); i >= 0; i--) {
            if (name[i] == '.') { name[i] = '\0'; break; }
        }
        tex = strlen(name) == 0 ? NULL : (u8*)TextureLoad(name);
        Rend_ResetTexBindCache();
        if (lbl_805FB51C == 0) RendBeginFrame();
    }

    if (draw) {
        DrawFullscreenTexture(tex);
        fn_80150DEC();
        fn_80151014();
    }
    PlayTimeStopwatch_Update();
    if (draw) {
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
        RendBeginFrame();
        RendFlush();
        RendClear(7, 0, 0, 1.0f);
    }
    if (draw) {
        if (tex != NULL) {
            TextureCacheRemove(gTextureCache, tex);
            if (--*(s32*)(tex + 0x24) == 0) TextureRelease(tex);
        }
        RendSetDefaultState();
    }
    return 3;
}

// 0x800118C4
s32 SaveSetupBanner(void) {
    SetupBannerIfNew();
    return 0;
}

// 0x80011960
// TRUE if <dir><file> exists ("game.msa" when file is "").
BOOL SaveFileExists(const char* dir, const char* file) {
    if (dir == NULL) return FALSE;
    char path[0x80];
    strncpy(path, dir, 0x7D);
    path[0x7C] = '\0';
    strcat(path, file);
    if (strcmp(file, "") == 0) strcpy(path, kSaveFile);

    s32 f = SaveOpen(path, "rb");
    if (f < 0) return FALSE;
    SaveClose(f);
    return TRUE;
}

// 0x80011A08
extern "C" void fn_80011A08(void) {
}

static inline void ToUpper(char* s) {
    for (u32 i = 0; i < strlen(s); i++) {
        s32 c = (s8)s[i];
        if (c >= 0 && c < 0x100) c = toupper(c);
        s[i] = (char)c;
    }
}

// 0x80011A0C
// Banner title and file base name ("<base>.BIN", base truncated to 8 characters), upper case.
void SaveSetNames(const char* title, const char* file) {
    if (title == NULL) title = "SAVEDATA_TITLE";
    if (file == NULL)  file = "DEATHJR2";

    strncpy(sBannerTitle, title, 0x55);
    sBannerTitle[0x55] = '\0';
    strncpy(sBannerFile, file, 0x55);
    sBannerFile[0x55] = '\0';

    if (strlen(sBannerFile) <= 8) strcat(sBannerFile, ".BIN");
    else                          strcpy(sBannerFile + 8, ".BIN");
    sBannerFile[0x55] = '\0';

    ToUpper(sBannerTitle);
    ToUpper(sBannerFile);
}

// 0x80011BC0
void SaveSelectBannerLayout(void) {
    if (!sBannerInit) {
        for (int i = 0; i < 8; i += 2) { sBannerRectA[i] = 0; sBannerRectB[i] = 0; }
        lbl_805FAF1C = 0;
        sBannerInit = 1;
    }
    memcpy(gBannerRect, gFlag805FB948 ? sBannerRectB : sBannerRectA, sizeof(gBannerRect));
}

// Accessors of the save system block (gSaveSystem): int fields read or written by offset.
// 0x800FB438
extern "C" void fn_800FB438(s32 a3) { *(s32*)(gSaveSystem + 0xA28) = a3; }

// 0x800FB444
extern "C" s32 fn_800FB444(void) { return *(s32*)(gSaveSystem + 0xA28); }

// 0x800FB450
extern "C" void fn_800FB450(s32 a3) { *(s32*)(gSaveSystem + 0xA2C) = a3; }

// 0x800FB45C
extern "C" s32 fn_800FB45C(void) { return *(s32*)(gSaveSystem + 0xA2C); }

// 0x8011D71C
extern "C" s32 StatisticsBook_GetPlayerMSP(void) { return *(s32*)(gSaveSystem + 0x12C); }

// 0x8011D97C
extern "C" s32 StatisticsBook_GetMonstersBuilt(void) { return *(s32*)(gSaveSystem + 0x8EC); }

// 0x8011D988
extern "C" s32 StatisticsBook_GetBattlesWon(void) { return *(s32*)(gSaveSystem + 0x8F0); }

// 0x8011D994
extern "C" s32 StatisticsBook_GetBattlesLost(void) { return *(s32*)(gSaveSystem + 0x8F4); }

// 0x8011D9A8
extern "C" s32 StatisticsBook_GetExperimentSuccess(void) { return *(s32*)(gSaveSystem + 0x908); }

// 0x8011D9B4
extern "C" s32 StatisticsBook_GetExperimentFailure(void) { return *(s32*)(gSaveSystem + 0x90C); }

#include "types.h"
#include "game/part.h"
#include <math.h>
#include "engine/math.h"
#include <stdint.h>
#include "game/node_ref.h"
#include "engine/rend.h"
#include "revolution.h"
#include "game/fp_convert.h"
#include <stdlib.h>
#include "game/character.h"
#include <stdarg.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   RandomUpTo(s32 max);

void* MemCopy(void* dst, const void* src, u32 n);               // 0x802209C8 (tail call memcpy)
}

extern "C++" void* gLab;               // 0x805FBBC8

extern "C" {
void LabQuestFinished(void* lab, s32 id);

void SaveRollRewardKind0(u8* s, const u8* spec, void** parts);   // progress.cpp

void SaveRollRewardKind1(u8* s, const u8* spec);                 // progress.cpp

s32 SaveUnlockReward(u8* s, const u8* reward, BOOL notify);

void   operator_delete(void* p);                                 // 0x801D426C
}

extern "C++" {
s32   SaveGameRead(const char* name, void* data, u32 size);           // 0x800113CC

s32   SaveGameWrite(const char* name, const void* data, u32 size);    // 0x80011024
}

extern "C" {
void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);   // 0x8032F2E0

void* MemAllocCounted(s32 n);                                              // 0x801D40E0

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);   // 0x8032F1E8

void* memcpy(void* d, const void* s, size_t n);

extern s32  gSaveCurrentSlot;          // 0x805FB2C8

extern s32  gSaveContinueSlot;          // 0x805FB2CC

extern u8*  lbl_805FB2D0;          // 0x805FB2D0

extern u8   gSaveErrorFlag;          // 0x805FB2D5

extern u8*  gSaveSystem;          // 0x805FBBE0 (save block pointer)

void LabInventoryReset(u8* inv);                                      // lab_inventory.cpp

void   SaveAddBadge(u8* s, s32 badge);                                // 0x802233D4

u32    SaveHasBadge(u8* s, u32 badge);                                // 0x80223308

extern const s32 lbl_80349C30[];         // 0x80349C30 (play-time badge: threshold table rows)

extern const s32 lbl_80349C44[];         // 0x80349C44 (play-time badge ids)

extern "C" void BadgeWhy(const char* fmt, ...);   // port: badge award log (progress.cpp)
}

extern "C++" u8* gSaveSystem;        // 0x805FBBE0

extern "C" void BadgeLogAward(s32 id);

extern "C++" {
BOOL  SaveFileExists(const char* dir, const char* file);          // 0x80011960
}

extern "C" {
extern const char gSaveDirString[];  // 0x805F8FD4 (save directory string)

extern const s32 lbl_80349D00[3];                               // 0x80349D00 (flag ids)

extern const s32 lbl_80349D0C[3];                               // 0x80349D0C (flag ids)

BOOL LabAddMaterial(u8* inv, s32 index, s32 kind, s32 amount, BOOL notify);   // 0x80219C44

BOOL LabTakeMaterial(u8* inv, s32 index, s32 kind, u32 amount); // 0x80219ED4

s32  LabFindPart(u8* inv, PartInstance* p);                     // 0x80219B48

s32  PartGetCurrentHealth(u8* p);               // 0x8021EF68

s8   PartGetQuality(const PartInstance* p);                     // 0x8021EF60

u8   PartGetTier(const PartInstance* p);                        // 0x8021EF58

u8*  SaveGetQuestRecord(u8* s, s32 q);                          // 0x80222F8C

void SaveCopyQuestRewards(const u8* s, u8* out);                // 0x80223004

u8*  SaveGetCurrentMonster(u8* s);                              // 0x8022E170

s32  fn_802280B0(u8* s, s32 idx);                               // 0x802280B0

s32  fn_802285FC(u8* s);                                        // 0x802285FC

s32  fn_8022CD2C(u8* s);                                        // 0x8022CD2C

u32  fn_8022CD34(u8* s, s32 idx);                               // 0x8022CD34

u32  fn_8022D93C(u8* s, s32 idx);                               // 0x8022D93C

s32  fn_8022DE84(u8* s);                                        // 0x8022DE84
}

#define SAVE_SLOT_DTOR ((void (*)(void*, s32))SaveSnapshot_Delete)

extern "C" {
void OSReturnToDataManager(void);

void SaveEndQuest(u8* s, BOOL abandon);          // 0x802229D8
}

extern u8 lbl_805FB238;         // 0x805FB238, byte flag

extern u8 gSaveErrorMessages[];         // 0x80386C10

extern u8 gSaveBuffer[];         // 0x80527140, save buffer

extern "C" {
void*  MemAllocDefault(u32 size);

u32    Crc32Update(s32 seed, void* data, u32 len);    // 0x80143974, checksum

s32    fn_80265F80(u8* h, void* buf, u32 n);          // 0x80265F80

s32    fn_80266060(u8* h, void* buf, u32 n);          // 0x80266060

s32    NANDGetLength(u8* h, u32* out);                  // 0x80266614

s32    fn_80267A54(u32* buf);                         // 0x80267A54

s32 NANDGetHomeDir(void*);  // 0x80267B14

s32    NANDDelete(void* p);                          // 0x80265D78

void   Save_ReportError(s32 code, const u8* msg);          // 0x80206B6C

void*  fn_802209CC(void* dst, s32 val, u32 n);

s32 Save_LoadIntoBuffer(const char* title, const char* subtitle, u32* outSize);

s32    fn_802665B0(u8* a, char* b);

extern const char gStrDirPathFormat[];   // format string "%s/%s"

extern const char lbl_805F9914[];   // second path component

extern u8   lbl_80386CA0[];
}

extern "C++" {
void SaveResetBanner(void);                                      // 0x80011018

s32 SaveSetupBanner(void);                                       // 0x800118C4
}

extern "C" {
void fn_80142870(s32 a3);                  // 0x80142870

s32 SaveManager_CheckBannerFile(void);                     // 0x80206DA4

s32 NANDOpen(const char* name, u8* handle, s32 a);  // 0x80266BA4

s32 NANDClose(u8* handle);               // 0x80266E24

void* MemAllocSmall(u32 size);             // 0x801D41CC

void MemFreeSmall(void* p);                // 0x801D4340

void fn_800FB438(s32 a3);                  // 0x800FB438

void fn_800FB450(s32 a3);                  // 0x800FB450

extern const char* lbl_805F8FD0;

extern u8 gNetPlayerData[];

extern "C" void PortModGrantSaved(void);   // src/port/port_modgrant.cpp

void SetOptionsBrightness(BOOL a0);  // 0x800FB0B4

s32   fn_800FB444(void);                                    // 0x800FB444

s32   fn_800FB45C(void);                                    // 0x800FB45C

void Save_BuildBanner(u8* p, const char* title, const char* subtitle);   // 0x80206F14

extern const char gEmptyString[];
}

extern f32 lbl_805FC6C4;

extern f32 lbl_805FC6C8;

extern "C" {
extern u8 lbl_803C49A8[];

extern u8 sDiscErrorTimer[];

u8* TimeStamp_SetNow(void* p);                                    // 0x80142500

s32    fn_8026829C(u32* freeBlocks, u32* freeInodes);            // 0x8026829C

void   fn_80142ED0(u8* base, s32 size);                                   // 0x80142ED0 (DCFlushRange)

void   fn_8015EA40(void* p);                                              // 0x8015EA40

extern "C" u8   sRendDLs[];              // 0x80401108 (display-list records, 0x94 bytes each)

extern u8   sRendDLRecords[];        // 0x80401ADC (submit records, 0x14 bytes each)

extern s32  gViewportIndex;          // 0x805FB4BC (display list being recorded)

extern s32  gViewportCount;          // 0x805FB4C0 (1 while recording)

extern s32  sRendDLCapacity;            // 0x805FB4C4 (display-list capacity)

extern s32  gFrameBudget;            // 0x805FB4C8 (bytes still needing a cache flush start here)

extern s32  sRendDLBytesLeft;            // 0x805FB4CC

extern u8*  sRendDLCursor;            // 0x805FB4D0 (display-list write cursor)

extern s32  sRendDeferSubmit;            // 0x805FB4D4 (defer-submit flag)

extern s32  sRendDeferHead;            // 0x805FB4D8 (defer queue head)

extern s32  sRendDeferCount;            // 0x805FB4DC (defer queue count)

extern s32  sRendKeepDLs;            // 0x805FB4E0 (keep-display-lists flag)

extern s32  sRendKeptDLCount;            // 0x805FB4E8 (kept display-list count)

extern s32  sRendDLBalance;            // 0x805FB4EC (display-list balance)

extern s32  gRendThreadState;            // 0x805FB594 (render-thread object)
}

extern u8 gInOverwriteScreen;        // 0x805FB2D4 (overwrite screen flag)

extern "C" {
void NoticePosted(u8* p, s32 idx);  // 0x8022DF3C

u32 SaveManager_IsSaveDataCorrupted(void);  // 0x80123550

u8* SaveSnapshot_Init(u8* p);  // 0x8022ED60

u8* SaveSnapshot_Delete(u8* p, s32 del);  // 0x8022ED98
}

extern "C" u8* fn_8022E3DC(u8* a3);  // 0x8022E3DC

extern "C" {
void SaveCaptureSnapshot(u8* snap);  // 0x8022F50C

void SaveReset(u8* s);  // 0x80222300

void SaveAddTieredBadges(u8* save, s32 value, s32 n, const s32* rows, const s32* badges);  // 0x80228604
}

// Flags: 256-bit set at save + 0x20 (four u64 words, highest 64 ids first). The words are read
// as native u64s, the same way as SaveHasBadge / SaveAddBadge (progress.cpp): on the Wii that is
// the asm's high-word-first pair, on the PC reading them as two halves would swap them and set
// badge `id ^ 32` instead.
static u64 SaveFlagWord(const u8* s, u32 base) { return *(const u64*)(s + base); }

static u32 SaveFlagBase(u32 i) {
    return i < 0x40 ? 0x38 : i < 0x80 ? 0x30 : i < 0xC0 ? 0x28 : 0x20;
}

static BOOL SaveFlagGet(const u8* s, s32 id) {
    u32 i = (u8)id;
    return (BOOL)((SaveFlagWord(s, SaveFlagBase(i)) >> (i & 0x3F)) & 1);
}

static void SaveFlagSet(u8* s, s32 id) {
    u32 i = (u8)id;
    u32 base = SaveFlagBase(i);
    *(u64*)(s + base) = SaveFlagWord(s, base) | ((u64)1 << (i & 0x3F));
}

// Notice queue (save + 0x744, 15 entries of 0x1C; count +0x8E8, sequence +0x910).
static void SavePostNotice(u8* s, s32 type, s32 a) {
    s32 n = *(s32*)(s + 0x8E8);
    if (n >= 15) return;
    s32* rec = (s32*)(s + 0x744 + n * 0x1C);
    rec[0] = type; rec[1] = a; rec[2] = 0; rec[3] = 0; rec[4] = 0; rec[5] = -1;
    rec[6] = ++*(s32*)(s + 0x910);
    *(s32*)(s + 0x8E8) = n + 1;
    NoticePosted(s, n);
}

// Unlocks achievement `id` once the counter reaches the threshold in the table at
// gGameDb->data + 0x99D0 (8 bytes each, f32 limit at +4): bumps the unlock count, sets the flag,
// posts a notice, adds the achievement's score (table at +0x10A8, 0x18 each, f32 at +0x10) to the
// save's total (capped at 99999999) and posts a rank-up notice when the total passes the next
// rank limit (table at +0x63C8, 0x10 each, f32 at +8; rank at save + 0x128).
static void SaveAchievementCheck(u8* s, s32 id, s32 thr, s32 total) {
    if (SaveFlagGet(s, id)) return;
    const u8* t = *(u8**)(gGameDb->data + 0x99D0) + thr * 8;
    if (total < (s32)*(const f32*)(t + 4)) return;
    if (id == -1) return;
    *(s32*)(s + 0x120) += 1;
    SaveFlagSet(s, id);
    BadgeWhy("counter = %d >= tuning row 0x%X (%d)", total, thr, (s32)*(const f32*)(t + 4));
    BadgeLogAward(id);
    SavePostNotice(s, 4, id);
    const u8* e = *(u8**)(gGameDb->data + 0x10A8) + id * 0x18;
    u32 score = *(u32*)(gSaveSystem + 0x12C) + FloatToU32(*(const f32*)(e + 0x10));
    *(u32*)(gSaveSystem + 0x12C) = score;
    if (score > 0x05F5E0FFu) *(u32*)(gSaveSystem + 0x12C) = 0x05F5E0FFu;
    s32 rank = *(s32*)(gSaveSystem + 0x128);
    if (rank < 0x31) {
        u32 next = (u32)rank + 1;
        BOOL changed = FALSE;
        f32 limit = *(f32*)(*(u8**)(gGameDb->data + 0x63C8) + next * 0x10 + 8);
        while (limit < (f32)*(u32*)(gSaveSystem + 0x12C) && next <= 0x31) {
            *(s32*)(gSaveSystem + 0x128) = (s32)next;
            next += 1;
            changed = TRUE;
            if (next <= 0x31) limit = *(f32*)(*(u8**)(gGameDb->data + 0x63C8) + next * 0x10 + 8);
        }
        if (changed) SavePostNotice(gSaveSystem, 1, *(s32*)(gSaveSystem + 0x128));
    }
}

// Adds `n` to the counter at `counterOff` and checks each (id, threshold) pair, last first.
static void SaveCountAchievements(u8* s, s32 counterOff, const s32* ids, const s32* thr, s32 count, s32 total) {
    for (s32 i = count - 1; i >= 0; i--) SaveAchievementCheck(s, ids[i], thr[i], total);
}

// Bit `id` (0..255) of the 256-bit flag set at p+0x20: four big-endian 64-bit groups, the highest
// ids first (ids 0..63 at +0x38, 64..127 at +0x30, 128..191 at +0x28, 192..255 at +0x20).
static inline u8* FlagGroup(u8* p, u32 id, u32* shift) {
    if (id < 0x40) { *shift = id;        return p + 0x38; }
    if (id < 0x80) { *shift = id - 0x40; return p + 0x30; }
    if (id < 0xC0) { *shift = id - 0x80; return p + 0x28; }
    *shift = id - 0xC0;
    return p + 0x20;
}

static inline bool FlagTest(u8* p, u32 id) {
    u32 sh;
    u8* g = FlagGroup(p, id, &sh);
    return ((*(u64*)g >> sh) & 1) != 0;   // native u64, as SaveHasBadge (progress.cpp)
}

static inline void FlagSet(u8* p, u32 id) {
    u32 sh;
    u8* g = FlagGroup(p, id, &sh);
    *(u64*)g |= (u64)1 << sh;             // native u64, as SaveAddBadge (progress.cpp)
}

// Queues a notice record (up to 15) of the given type and id, then calls NoticePosted.
static inline void PostNotice(u8* p, s32 type, s32 id) {
    s32 n = *(s32*)(p + 0x8E8);
    if (n < 0xF) {
        u8* rec = p + n * 0x1C;
        *(s32*)(rec + 0x744) = type;
        *(s32*)(rec + 0x748) = id;
        *(s32*)(rec + 0x74C) = 0;
        *(s32*)(rec + 0x750) = 0;
        *(s32*)(rec + 0x754) = 0;
        *(s32*)(rec + 0x758) = -1;
        s32 serial = *(s32*)(p + 0x910) + 1;
        *(s32*)(p + 0x910) = serial;
        *(s32*)(rec + 0x75C) = serial;
        *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) + 1;
        NoticePosted(p, n);
    }
}

// Counter-driven badges: unlock `id` once the counter reaches the threshold in the tuning table
// (8-byte entries at game db + 0x99D0, float threshold at +4).
static void CheckCounterBadge(u8* s, s32 id, s32 tuning, s32 count) {
    if (SaveHasBadge(s, (u8)id)) return;
    s32 need = (s32)*(f32*)(*(u8**)(gGameDb->data + 0x99D0) + tuning * 8 + 4);
    if (count < need || id == -1) return;
    BadgeWhy("counter = %d >= tuning row 0x%X (%d)", count, tuning, need);
    SaveAddBadge(s, id);
}

extern "C" {
// 0x80010FF4
// Sets the 3-float state block lbl_803C49A8 (c1, c2, c1), then tail-calls TimeStamp_SetNow on sDiscErrorTimer.
u8* fn_80010FF4(void) {
    *(f32*)(lbl_803C49A8 + 0x0) = lbl_805FC6C4;
    *(f32*)(lbl_803C49A8 + 0x4) = lbl_805FC6C8;
    *(f32*)(lbl_803C49A8 + 0x8) = lbl_805FC6C4;
    return TimeStamp_SetNow(sDiscErrorTimer);
}
}

// 0x801038C0
s32 SaveManager_IsInOverwriteScreen(void) {
    return (s32)*(u8*)((u8*)&gInOverwriteScreen);
}

extern "C" {
// 0x8010A38C
// Memory card callback: clears the flag byte and copies the received 0xCFA8-byte save block
// into gGame at +0x5C8.
void SavedGameMCReceivedCallback(u8* a0) {
    ((u8*)&lbl_805FB238)[0] = 0;
    memcpy(gGame + 0x5C8, *(void**)(a0 + 0x8), 0x10000 - 0x3058);
}

// 0x801230DC
// Loads the save file into the live state: options (volumes, brightness, rumble), profile
// records and the per-slot name/stat table gNetPlayerData; defaults when there is no valid save.
void SaveManager_Init(void) {
    alignas(32) u8 save[0x31C0];
    gSaveErrorFlag = 0;
    gSaveCurrentSlot = 0;
    SaveResetBanner();
    if (SaveFileExists(gSaveDirString, gSaveDirString) != 0 && SaveManager_IsSaveDataCorrupted() == 0) {
        u8* slots = save + 0xB98;
        __construct_array((u8*)slots, (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
        SaveGameRead("save", save, 0x31C0);
        gSaveContinueSlot = *(s16*)(save + 0xB80);
        SetOptionsMusicVolume(*(u16*)(save + 0xB84));
        SetOptionsVoiceVolume(*(u16*)(save + 0xB86));
        SetOptionsSfxVolume(*(u16*)(save + 0xB82));
        SetOptionsBrightness(*(u16*)(save + 0xB88));
        SetOptionsRumble(*(u8*)(save + 0xB8A));
        fn_800FB438(*(s32*)(save + 0x0));
        fn_800FB450(*(s32*)(save + 0x4));
        *(s32*)(gSaveSystem + 0x920) = *(s32*)(save + 0xB8C);
        *(s32*)(gSaveSystem + 0x924) = *(s32*)(save + 0xB90);
        for (s32 k = 0; k < 16; k++) *(s32*)(gNetPlayerData + k * 4) = *(s32*)(save + 0x20 + k * 4);
        u8* src = save;
        u8* dst = gNetPlayerData;
        for (s32 i = 0; i < 0x40; i++) {
            *(s32*)(dst + 0x40) = *(s32*)(src + 0x60);
            *(s32*)(dst + 0x44) = *(s32*)(src + 0x64);
            *(s32*)(dst + 0x48) = *(s32*)(src + 0x68);
            strcpy((char*)(gNetPlayerData + 0x340 + i * 0x20), (const char*)(save + 0x360 + i * 0x20));
            *(s32*)(gNetPlayerData + 0x354 + i * 0x20) = *(s32*)(save + 0x374 + i * 0x20);
            *(s32*)(gNetPlayerData + 0x350 + i * 0x20) = *(s32*)(save + 0x370 + i * 0x20);
            *(s32*)(gNetPlayerData + 0x35C + i * 0x20) = *(s32*)(save + 0x37C + i * 0x20);
            *(s32*)(gNetPlayerData + 0x358 + i * 0x20) = *(s32*)(save + 0x378 + i * 0x20);
            src += 0xC;
            dst += 0xC;
        }
        memcpy(gNetPlayerData + 0xB40, save + 0xB60, 0x10);
        __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
    } else {
        gSaveContinueSlot = -1;
        SetOptionsMusicVolume(4);
        SetOptionsSfxVolume(5);
        SetOptionsVoiceVolume(7);
        SetOptionsBrightness(5);
        SetOptionsRumble(1);
        fn_800FB438(0);
        fn_800FB450(0);
        memset(gNetPlayerData, 0, 0xB60);
    }
}

// 0x801233CC
// Returns to the data manager (tail call).
void SaveManager_ReturnToMainMenu(void) {
    OSReturnToDataManager();
}

// 0x8012341C
// Number of save blocks that still have to be freed: the blocks needed (5, or 4 when the save
// directory exists but the save file does not) minus the free ones, in units of 8 (rounded up);
// 0 when enough are free.
ScriptValue SaveManager_GetNumBlocksNeededToBeFreed(void) {
    u32 freeBlocks, freeInodes;
    fn_8026829C(&freeBlocks, &freeInodes);
    u32 needed = 5;
    if (SaveFileExists(gSaveDirString, gSaveDirString) && !SaveFileExists(gSaveDirString, lbl_805F8FD0)) {
        needed = 4;
    }
    if (freeBlocks >= needed) return 0;
    return (ScriptValue)((needed - freeBlocks + 7) >> 3);
}

// 0x8012349C
// 1 when the save directory and the save file both exist, or when the NAND check (blocks 5/inodes 2
// without a save directory, 4/1 with one) reports nothing to free. Otherwise sets the save error flag
// and returns 0.
u32 /*0x06*/ SaveManager_HasEnoughFreeMemory(void) {
    if (SaveFileExists(gSaveDirString, gSaveDirString) && SaveFileExists(gSaveDirString, lbl_805F8FD0)) {
        return 1;
    }
    u32 answer;
    if (!SaveFileExists(gSaveDirString, gSaveDirString)) {
        NANDCheck(5, 2, &answer);
    } else {
        NANDCheck(4, 1, &answer);
    }
    BOOL ok = (answer == 0);
    if (!ok) gSaveErrorFlag = 1;
    return ok;
}

// 0x80123550
// Validates the save file. Returns 1 (and sets the save-error flag) when reading it fails;
// otherwise checks the save media and the CRC of the data block, resetting the save media and
// setting up the banner when invalid. Returns 0 if the file exists and was not rejected.
u32 SaveManager_IsSaveDataCorrupted(void) {
    alignas(32) u8 save[0x31C0];
    u8 handle[0xA0];
    if (SaveFileExists(gSaveDirString, gSaveDirString) == 0) return 0;
    u8* slots = save + 0xB98;
    s32 bad = 0;
    __construct_array((u8*)slots, (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
    s32 r = SaveGameRead("save", save, 0x31C0);
    if (r == -4 || r == -1 || r == -0xF || r == -5 || r == -8) {
        gSaveErrorFlag = 1;
        __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
        return 1;
    }
    if (SaveManager_CheckBannerFile() == 0) bad = 1;
    if (NANDOpen(lbl_805F8FD0, handle, 1) != 0) bad = 1;
    u8* mem = (u8*)MemAllocSmall(0xF0C0);
    u8* aligned = (u8*)(((uintptr_t)mem + 0x1F) & ~(uintptr_t)0x1F);
    if (mem == NULL) bad = 1;
    if (bad == 0) {
        r = fn_80265F80(handle, aligned, 0xF0A0);
        NANDClose(handle);
        if (r == -4 || r == -1 || r == -0xF || r == -5 || r == -8) bad = 1;
    }
    if (bad == 0) {
        u32 crc = Crc32Update(0, aligned, *(u32*)(save + 0xB90));
        if (crc != *(u32*)(save + 0xB8C) || (u32)r != *(u32*)(save + 0xB90)) bad = 1;
    }
    if (mem != NULL) MemFreeSmall(mem);
    if (bad != 0) {
        NANDDelete((void*)lbl_805F8FD0);
        SaveSetupBanner();
    }
    __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
    return 0;
}

// 0x80123818
// Returns 1 when the current save block reports a flag and saving is not blocked (gSaveErrorFlag clear).
u32 SaveManager_CanSaveGame(void) {
    u32 r = 0;
    if ((s8)*fn_8022E3DC(gSaveSystem) != 0 && gSaveErrorFlag == 0) {
        r = 1;
    }
    return r;
}

// 0x80123954
// Fills a save-file header/body buffer (r4 = buf): the slot id (a0), the five options (brightness,
// music, voice, sfx volumes, rumble), two words from fn_800FB444 / fn_800FB45C, a copy of the
// 0xB60-byte settings block, and - when the save has a payload (word +0x924 of the save block) -
// its checksum (+0xB8C) and size (+0xB90), computed over a 32-byte aligned scratch copy built
// from the game-name / title strings.
void SaveManager_FillSaveBuffer(s32 arg0, u8* arg1) {
    char title[0x100];
    char name[0x100];
    *(s16*)(arg1 + 0xB80) = (s16)arg0;
    *(s16*)(arg1 + 0xB88) = (s16)GetOptionsBrightness();
    *(s16*)(arg1 + 0xB84) = (s16)GetOptionsMusicVolume();
    *(s16*)(arg1 + 0xB86) = (s16)GetOptionsVoiceVolume();
    *(s16*)(arg1 + 0xB82) = (s16)GetOptionsSfxVolume();
    *(u8*)(arg1 + 0xB8A) = (u8)GetOptionsRumble();
    *(s32*)(arg1 + 0x0) = fn_800FB444();
    *(s32*)(arg1 + 0x4) = fn_800FB45C();
    *(s32*)(arg1 + 0xB8C) = 0;
    *(s32*)(arg1 + 0xB90) = 0;
    memcpy(arg1 + 0x20, gNetPlayerData, 0xB60);
    u8* tbl = (u8*)gStringTable;
    const char* src;
    if (*(u8**)tbl != NULL && *(u32*)(tbl + 0xC) > 0x5B5u) {
        src = *(const char**)(*(u8**)tbl + 0x16D4);
    } else {
        src = gEmptyString;
    }
    strcpy(title, src);
    strcpy(name, gSaveDirString);
    if (*(s32*)(gSaveSystem + 0x924) != 0) {
        u8* raw = (u8*)MemAllocSmall(0xF0C0);
        u8* aligned = (u8*)(((uintptr_t)raw + 0x1F) & ~(uintptr_t)0x1F);
        Save_BuildBanner(aligned, title, name);
        *(u32*)(arg1 + 0xB8C) = Crc32Update(0, aligned, *(u32*)(gSaveSystem + 0x924));
        *(s32*)(arg1 + 0xB90) = *(s32*)(gSaveSystem + 0x924);
        MemFreeSmall(raw);
    }
}

// 0x80123A88
// Writes the options to the save file: builds the save buffer (0x31C0 bytes, with the four
// 0x988-byte slots at +0xB98), loads the existing file if there is one, fills in the options and
// writes it; writes a second time when the save block has no completed flag (+0x924).
void SaveManager_SaveOptions(void) {
    alignas(32) u8 save[0x31C0];
    if (gSaveErrorFlag == 0) {
        __construct_array((u8*)(save + 0xB98), (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
        if (SaveFileExists(gSaveDirString, gSaveDirString) != 0) {
            SaveGameRead("save", save, 0x31C0);
        }
        s32 complete = *(s32*)(gSaveSystem + 0x924);
        SaveManager_FillSaveBuffer(gSaveContinueSlot, save);
        SaveGameWrite("save", save, 0x31C0);
        if (complete == 0) {
            SaveManager_FillSaveBuffer(gSaveContinueSlot, save);
            SaveGameWrite("save", save, 0x31C0);
        }
        __destroy_arr(save + 0xB98, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
    }
}

// 0x80123B78
// Writes the current profile slot (gSaveCurrentSlot) into the save file (loading the existing file
// first if there is one); writes a second time with the previous slot when the save block has no
// completed flag (+0x924).
void SaveManager_SaveData(void) {
    alignas(32) u8 save[0x31C0];
    if (gSaveErrorFlag != 0) return;
    u8* slots = save + 0xB98;
    fn_80142870(0);
    __construct_array((u8*)slots, (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
    if (SaveFileExists(gSaveDirString, gSaveDirString) != 0) SaveGameRead("save", save, 0x31C0);
    s32 complete = *(s32*)(gSaveSystem + 0x924);
    SaveManager_FillSaveBuffer(gSaveCurrentSlot, save);
    SaveCaptureSnapshot(slots + gSaveCurrentSlot * 0x988);
    SaveGameWrite("save", save, 0x31C0);
    if (complete == 0) {
        SaveManager_FillSaveBuffer(gSaveContinueSlot, save);
        SaveGameWrite("save", save, 0x31C0);
    }
    PortModGrantSaved();   // PC port: record the mod parts this save holds
    gSaveContinueSlot = gSaveCurrentSlot;
    fn_80142870(1);
    __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
}

// 0x80123D60
// Ends the current quest, resets the save block and resets its inventory.
void SaveManager_ResetCurrentData(void) {
    SaveEndQuest(gSaveSystem, 1);
    SaveReset(gSaveSystem);
    LabInventoryReset(gSaveSystem + 0xA30);
}

// 0x80123D9C
// Script callback SaveManager_EraseData: removes save slot a0 (-1 = the current one): fixes up the
// current/last slot indices, loads the save file, shifts the later slots down, resets the last
// slot to a fresh one, rewrites the file (twice when the save block has no completed flag).
void SaveManager_EraseData(s32 a0) {
    s32 slot = a0;
    if (gSaveErrorFlag != 0) return;
    if (a0 == -1) slot = gSaveCurrentSlot;
    if (gSaveCurrentSlot == slot) gSaveCurrentSlot = 0;
    else if (slot < gSaveCurrentSlot) gSaveCurrentSlot = gSaveCurrentSlot - 1;
    if (gSaveContinueSlot == slot) gSaveContinueSlot = -1;
    else if (slot < gSaveContinueSlot) gSaveContinueSlot = gSaveContinueSlot - 1;
    u8* save = lbl_805FB2D0;
    if (save == NULL) {
        save = (u8*)MemAllocCounted(0x31C0);
        if (save != NULL) {
            __construct_array((u8*)(save + 0xB98), (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
        }
        SaveGameRead("save", save, 0x31C0);
    }
    if (slot < 3) {
        for (; slot < 3; slot++) {
            memcpy(save + 0xB98 + slot * 0x988, save + 0xB98 + (slot + 1) * 0x988, 0x988);
        }
    }
    u8 fresh[0x988];
    SaveSnapshot_Init(fresh);
    memcpy(save + 0x2830, fresh, 0x988);
    SaveSnapshot_Delete(fresh, -1);
    s32 complete = *(s32*)(gSaveSystem + 0x924);
    SaveManager_FillSaveBuffer(gSaveContinueSlot, save);
    SaveGameWrite("save", save, 0x31C0);
    if (complete == 0) {
        SaveManager_FillSaveBuffer(gSaveContinueSlot, save);
        SaveGameWrite("save", save, 0x31C0);
    }
    if (lbl_805FB2D0 == NULL && save != NULL) {
        __destroy_arr(save + 0xB98, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
        operator_delete(save);
    }
}

// 0x80124130
// TRUE if one of the first gSaveCurrentSlot saved profiles has the given name (profile name at
// +0x268 of each 0x988-byte slot). The save buffer is 0x31C0 bytes with the four slots at +0xB98.
u32 SaveManager_DoesProfileNameExist(BOOL a0) {
    alignas(32) u8 save[0x31C0];
    if (gSaveErrorFlag != 0) return 0;
    u8* slots = save + 0xB98;
    __construct_array((u8*)slots, (void (*)(void))SaveSnapshot_Init, (void (*)(void*, s32))((void (*)(void))SaveSnapshot_Delete), 0x988, 4);
    SaveGameRead("save", save, 0x31C0);
    s32 count = gSaveCurrentSlot;
    u8* slot = slots;
    for (s32 i = 0; i < 4; i++, slot += 0x988) {
        if (i != count && strcmp((const char*)(intptr_t)a0, (const char*)(slot + 0x268)) == 0) {
            __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
            return 1;
        }
    }
    __destroy_arr(slots, (void (*)(void*, s32))SaveSnapshot_Delete, 0x988, 4);
    return 0;
}

// 0x80124340
// Destroys the temporary save data block (slot array and buffer) and clears the pointer.
void SaveManager_FreeTmpData(void) {
    u8* tmp = lbl_805FB2D0;
    if (tmp != NULL) {
        __destroy_arr(tmp + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
        operator_delete(tmp);
    }
    lbl_805FB2D0 = NULL;
}

// 0x80151014
// Same display-list flush as Rend_NextDisplayList (skipped when nothing is being recorded), then always
// runs fn_8015EA40 on the render-thread object.
void fn_80151014(void) {
    if (gViewportCount != 0) {
        RendDLEnd((RendDL*)(sRendDLs + gViewportIndex * 0x94));
        s32 unflushed = 0x24000 - gFrameBudget;
        if (unflushed != 0) {
            fn_80142ED0(RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94)) + gFrameBudget, unflushed);
        }
        if (sRendDeferSubmit != 0) {
            sRendDeferCount += 1;
        } else {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14), sRendKeepDLs == 0);
        }
        gViewportCount = 0;
        sRendDLCursor = NULL;
        sRendDLCapacity = 0;
        gFrameBudget = 0;
        sRendDLBytesLeft = 0;
        if (sRendKeepDLs != 0) {
            sRendKeptDLCount += 1;
        }
        gViewportIndex = gViewportIndex + 1;
        if (gViewportIndex >= 0x11) {
            gViewportIndex = 0;
        }
        if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
            RendThreadSync();
            while (sRendDeferCount > 0) {
                RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendDeferHead * 0x14), sRendKeepDLs == 0);
                sRendDeferHead = sRendDeferHead + 1;
                if (sRendDeferHead >= 0x11) {
                    sRendDeferHead = 0;
                }
                sRendDeferCount = sRendDeferCount - 1;
            }
            sRendDeferSubmit = 0;
            sRendDeferHead = 0;
            sRendDeferCount = 0;
        }
        RendWaitFreeDL();
        RendDLBegin((RendDL*)(sRendDLs + gViewportIndex * 0x94), (RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14));
        gViewportCount = 1;
        sRendDLCapacity = 0x24000;
        gFrameBudget = 0x24000;
        sRendDLBytesLeft = 0;
        sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94));
        sRendDLBalance -= 1;
    }
    fn_8015EA40(&gRendThreadState);
}

// 0x8020681C
// Reads a save block: allocates an aligned buffer, reads it through the NAND wrapper,
// checks the checksum word and copies the payload out. Returns the byte count or a negative error.
s32 SaveRead(s32 handle, void* buf, u32 size) {
    (void)handle;  // unused: the wrapper always uses gSaveBuffer
    u32 total = (size + 0x23) & ~(u32)0x1F;
    s32 result = -1;
    u8* raw = (u8*)MemAllocDefault(total + 0x20);
    if (raw != NULL) {
        u32 sz = 0;
        if (NANDGetLength(gSaveBuffer, &sz) == 0 && sz == total) {
            u8* data = (u8*)(((uintptr_t)raw + 0x1F) & ~(uintptr_t)0x1F);
            result = fn_80265F80(gSaveBuffer, data, total);
            if (result > 0) {
                if (*(u32*)data == Crc32Update(0, data + 4, total - 4)) {
                    memcpy(buf, data + 4, size);
                } else {
                    result = -4;
                }
            }
        } else {
            result = -4;
        }
        BufferFree(raw);
    }
    return (result < (s32)size) ? result : (s32)size;
}

// 0x8020690C
// Writes a save block: copies the payload behind a checksum word, then sends it through the wrapper.
// Returns the wrapper's byte count, or -1.
s32 SaveWriteData(s32 handle, const void* buf, u32 size) {
    (void)handle;  // unused: the wrapper always uses gSaveBuffer
    u32 total = (size + 0x23) & ~(u32)0x1F;
    s32 result = -1;
    u8* raw = (u8*)MemAllocDefault(total + 0x20);
    if (raw != NULL) {
        u8* data = (u8*)(((uintptr_t)raw + 0x1F) & ~(uintptr_t)0x1F);
        memset(data, 0, total);
        memcpy(data + 4, buf, size);
        *(u32*)data = Crc32Update(0, data + 4, total - 4);
        result = fn_80266060(gSaveBuffer, data, total);
        if (result <= 0) result = -1;
        BufferFree(raw);
    }
    return result;
}

// 0x802069CC
// Sets up the save file name and shows the save error banner if the device check fails.
// Returns -1 when the error banner was shown, else 0.
s32 SaveSetup(const char* name) {
    u32 buf[16];
    memset(buf, 0, sizeof buf);
    s32 r = NANDGetHomeDir(buf);
    if (r != 0) {
        Save_ReportError(r, gSaveErrorMessages + 0x38);
    } else {
        r = fn_80267A54(buf);
        if (r != 0) Save_ReportError(r, gSaveErrorMessages + 0x48);
    }
    r = NANDDelete((void*)name);
    if (r != 0) {
        Save_ReportError(r, gSaveErrorMessages + 0x80);
        return -1;
    }
    return 0;
}

// 0x80206AA4
// Builds the save-banner path from the save name (NANDGetHomeDir) and checks it with fn_802665B0.
// Returns 1 when the path lookup finds nothing, 0 otherwise; returns 0 early if Save_LoadIntoBuffer fails.
// The title, subtitle and size pointer go on to Save_LoadIntoBuffer untouched (r3-r5 are not changed before
// the call), which writes the banner to /tmp and stores its length in *out.
s32 SaveSetBanner(const char* title, const char* sub, s32* out) {
    u32  name[16];
    char path[0x40];
    s32  i;

    if (Save_LoadIntoBuffer(title, sub, (u32*)out) == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        name[i] = 0;
    }
    NANDGetHomeDir(name);
    SysSprintf(path, gStrDirPathFormat, (char*)name, lbl_805F9914);
    return fn_802665B0(lbl_80386CA0, path) == 0;
}

// 0x80222300
// Resets a save block to its new-game defaults (counters zeroed, id slots set to -1).
void SaveReset(u8* s) {
    *(s32*)(s + 0xFC) = 0;
    *(s32*)(s + 0xF8) = 0;
    *(s32*)(s + 0xF4) = 0;
    *(s32*)(s + 0xF0) = 0;
    *(s32*)(s + 0xE4) = 0;
    *(s32*)(s + 0xE0) = 0;
    // Castle access 0 and 19 are open in a new save: bits 0 and 19 of the 64-bit set at +0xE8 (SaveCheckFlag2).
    // The original stores 0x80001 at +0xEC, the low word on the Wii; the set is a native u64 here.
    *(u64*)(s + 0xE8) = 0x80001;
    *(s32*)(s + 0x104) = -1;
    *(s32*)(s + 0x108) = -1;
    *(s32*)(s + 0x10C) = -1;
    *(s32*)(s + 0x6AC) = -1;
    *(s32*)(s + 0x6A8) = 0;
    *(s32*)(s + 0x1C) = 0;
    *(s32*)(s + 0x18) = 0;
    *(s32*)(s + 0x14) = 0;
    *(s32*)(s + 0x10) = 0;
    *(s32*)(s + 0x120) = 0;
    *(s32*)(s + 0x11C) = 0;
    *(u8*)(s + 0x124) = 0;
    *(s32*)(s + 0x3C) = 0;
    *(s32*)(s + 0x38) = 0;
    *(s32*)(s + 0x34) = 0;
    *(s32*)(s + 0x30) = 0;
    *(s32*)(s + 0x2C) = 0;
    *(s32*)(s + 0x28) = 0;
    *(s32*)(s + 0x24) = 0;
    *(s32*)(s + 0x20) = 0;
    *(s32*)(s + 0x128) = 0;
    *(s32*)(s + 0x12C) = 0;
    *(s32*)(s + 0x8EC) = 0;
    *(s32*)(s + 0x8F0) = 0;
    *(s32*)(s + 0x8F4) = 0;
    *(s32*)(s + 0x8F8) = 0;
    *(s32*)(s + 0x908) = 0;
    *(s32*)(s + 0x90C) = 0;
    *(s32*)(s + 0x134) = 0;
    *(s32*)(s + 0x904) = 0;
    *(s32*)(s + 0x900) = 0;
    *(s32*)(s + 0x144) = 0;
    *(s32*)(s + 0x140) = 0;
    *(s32*)(s + 0x118) = 0;
    *(s32*)(s + 0x138) = -1;
    *(s32*)(s + 0x148) = 0;
    *(u8*)(s + 0xA24) = 0;
    *(s32*)(s + 0x110) = 0;
    *(s32*)(s + 0x6B8) = 0;
    *(s32*)(s + 0x6B4) = 0;
    *(s32*)(s + 0x114) = 0;
    *(s32*)(s + 0x910) = 1;
    *(s32*)(s + 0xA20) = 0;
    *(s32*)(s + 0x8E8) = 0;
    // 0x9C bytes of byte flags at +0x40
    for (s32 i = 0; i < 0x9C; i++) *(u8*)(s + 0x40 + i) = 0;
    // 47 records of 6 words at +0x150, stride 0x18
    for (s32 i = 0; i < 0x2F; i++) {
        u8* r = s + i * 0x18;
        *(s32*)(r + 0x160) = 0;
        *(s32*)(r + 0x15C) = 0;
        *(s32*)(r + 0x158) = 0;
        *(s32*)(r + 0x154) = 0;
        *(s32*)(r + 0x150) = 0;
        *(s32*)(r + 0x164) = 0;
    }
    for (s32 o = 0x5B8; o <= 0x6A4; o += 4) *(s32*)(s + o) = 0;
    for (s32 o = 0x6BC; o <= 0x738; o += 4) *(s32*)(s + o) = -1;
    LabInventoryReset(s + 0xA30);
    *(s32*)(s + 0x928) = 0;
    *(s32*)(s + 0x92C) = 0;
    *(s32*)(s + 0x930) = 0;
    *(s32*)(s + 0x934) = 0;
    *(s32*)(s + 0x938) = 0;
    *(s32*)(s + 0x93C) = 0;
    *(s32*)(s + 0x940) = 0;
    *(s32*)(s + 0x944) = 0;
    *(s32*)(s + 0x948) = 0;
    *(s32*)(s + 0x94C) = 0;
    *(s32*)(s + 0x950) = 0;
    *(s32*)(s + 0x954) = 0;
    *(s32*)(s + 0x958) = 0;
    *(s32*)(s + 0x980) = 0;
    *(s32*)(s + 0x9A8) = 0;
    *(s32*)(s + 0x95C) = 0;
    *(s32*)(s + 0x984) = 0;
    *(s32*)(s + 0x9AC) = 0;
    for (s32 o = 0x960; o <= 0x97C; o += 4) {
        *(s32*)(s + o) = 0;
        *(s32*)(s + o + 0x28) = 0;
        *(s32*)(s + o + 0x50) = 0;
    }
    for (s32 o = 0xA04; o <= 0xA18; o += 4) *(s32*)(s + o) = 0;
    for (s32 o = 0x9D0; o <= 0xA00; o += 4) *(s32*)(s + o) = 0;
    *(s32*)(s + 0xA1C) = 0;
    *(u8*)(s + 0xA25) = 1;
}

// 0x80222704
// Returns the slot at (a, b) of the 4x3 table at +0x5B8 (stride 0x3C by row, 0x14 by column), or NULL if out of range.
u8* SaveGetJournalMessage(u8* p, s32 a, s32 b) {
    if (a <= -1 || a >= 4 || b < 0 || b >= 3) {
        return NULL;
    }
    return p + a * 0x3C + b * 0x14 + 0x5B8;
}

// Copies five words from arg3 into the entry at arg0 + arg1 * 0x3C + arg2 * 0x14 (+0x5B8..+0x5C8);
// indices outside 0..3 (arg1) and 0..2 (arg2) are ignored.
// 0x80222744
void SaveSetJournalMessage(u8* arg0, s32 arg1, s32 arg2, u8* arg3) {
    if (arg1 <= -1 || arg1 >= 4 || arg2 < 0 || arg2 >= 3) {
        return;
    }
    u8* dst = arg0 + arg1 * 0x3C + arg2 * 0x14;
    *(s32*)(dst + 0x5B8) = *(s32*)(arg3 + 0x0);
    *(s32*)(dst + 0x5BC) = *(s32*)(arg3 + 0x4);
    *(s32*)(dst + 0x5C0) = *(s32*)(arg3 + 0x8);
    *(s32*)(dst + 0x5C4) = *(s32*)(arg3 + 0xC);
    *(s32*)(dst + 0x5C8) = *(s32*)(arg3 + 0x10);
}
}

// 0x80222994
extern "C" s32 fn_80222994(u8* a3) {
    return *(s32*)(a3 + 0x6AC);
}

// 0x8022299C
// Stores a4 at +0x6A8 and a5 at +0x6AC.
extern "C" void SaveRestoreActiveQuest(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x6A8) = a4;
    *(s32*)(a3 + 0x6AC) = a5;
}

extern "C" {
// 0x802233CC
s32 SaveCountBadges(u8* a3) {
    return *(s32*)(a3 + 0x120);
}
}

// 0x802239C8
extern "C" s32 fn_802239C8(u8* a3) {
    return *(s32*)(a3 + 0x11C);
}

extern "C" {
// 0x802255FC
// Maps the 0..35 score-type code at +0x108 to a save score slot 0..5; -1 when out of range or unmapped.
s32 SaveCurrentScoreSlot(u8* s) {
    // Index is the jump-table case; values are the slot each case loads into r3 (-1 for the default).
    static const s8 kSlotByType[36] = {
        0, 1, 2, 3, -1, 4, 5,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        0, 1, 2, 3, -1, 4, 5,
    };
    u32 idx = *(u32*)(s + 0x108);
    if (idx > 0x23) return -1;
    return kSlotByType[idx];
}

// 0x80225654
s32 SaveGetNextRegion(u8* a3) {
    return *(s32*)(a3 + 0x110);
}

// 0x80225664
// The 64-bit value at save +0x900 (high word) / +0x904 (low word).
u64 SaveGetPlayTime(u8* s) {
    return ((u64)*(u32*)(s + 0x900) << 32) | *(u32*)(s + 0x904);
}

// 0x80225674
// Adds the time since the last call (`now` is in seconds, kept at +0x140) to the total play time
// (+0x900) and awards the five play-hours badges whose thresholds the total has reached.
void SaveAddPlayTime(void* save, s64 now) {
    u8* s = (u8*)save;
    s64 delta = now - *(s64*)(s + 0x140);
    *(s64*)(s + 0x140) = now;
    s64 total = *(s64*)(s + 0x900) + delta;
    *(s64*)(s + 0x900) = total;
    s32 hours = (s32)(u32)((u64)total / 60) / 60;
    SaveAddTieredBadges(s, hours, 5, lbl_80349C30, lbl_80349C44);
}

// 0x80225F60
u32 SaveIsVerticalSlice(u8* a3) {
    return (u32)*(u8*)(a3 + 0xA24);
}

// 0x802262E0
// Rolls the reward of a finished challenge: `table` is the challenge's row (0x28 bytes at
// db+0x7468). When a monster is given and the save has a pending unlock reward whose id (word at
// +0x10 of its 0x3C-byte row at db+0x8D58) equals the save's word at +0x130, that reward is
// given instead (and removed from the pending list). Otherwise rolls a random number of rewards
// (s16 range at +4..+6): kind 0 material (needs the monster), else kind 1/2 via SaveRollRewardKind1.
// Returns the MSP given by the unlock reward (0 otherwise).
s32 SaveRollChallengeReward(u8* s, s32 table, u8* monster) {
    s32 result = 0;
    LabQuestFinished(gLab, table);
    if (table == -1) return 0;

    u8 rec[0x28];
    memcpy(rec, *(u8**)(gGameDb->data + 0x7468) + table * 0x28, 0x28);

    if (monster != NULL) {
        s32 found = 0;
        for (s32 i = 0; i < (s32)s[0x124]; i++) {
            u8 row[0x3C];
            memcpy(row, *(u8**)(gGameDb->data + 0x8D58) + *(s32*)(s + 0x6BC + i * 4) * 0x3C, 0x3C);
            u32 id = *(u32*)(row + 0x10);
            if (id != 0 && id == *(u32*)(s + 0x130)) {
                result = SaveUnlockReward(s, row, 0);
                if ((u32)i < s[0x124]) {
                    // Remove from the pending list by moving the last entry into the hole.
                    *(s32*)(s + 0x6BC + i * 4) = *(s32*)(s + 0x6BC + (s[0x124] - 1) * 4);
                    *(s32*)(s + 0x6BC + (s[0x124] - 1) * 4) = -1;
                    s[0x124] = (u8)(s[0x124] - 1);
                }
                found = 1;
                break;
            }
        }
        if (found) return result;
    }

    if (table > 0x3A) return result;

    s32 count = *(s16*)(rec + 0x6);
    s32 minCount = *(s16*)(rec + 0x4);
    if (count - minCount > 0) count = minCount + RandomUpTo(count - minCount);

    s32 w0 = *(s16*)(rec + 0x8);
    s32 w01 = w0 + *(s16*)(rec + 0xA);
    s32 total = *(s16*)(rec + 0xC) + w01;
    for (s32 n = 0; n < count; n++) {
        s32 r = RandomUpTo(total - 1);
        if (r < w0) SaveRollRewardKind0(s, rec, (void**)monster);
        else SaveRollRewardKind1(s, rec);   // both the r < w01 and the remaining branch call this
    }
    return result;
}
}

// 0x80226C24
extern "C" s32 fn_80226C24(u8* a3) {
    return *(s32*)(a3 + 0x6B4);
}

// 0x80226C2C
extern "C" s32 fn_80226C2C(u8* a3) {
    return *(s32*)(a3 + 0x6B8);
}

// 0x80226C3C
// Adds a4 to the word at +0x8EC.
extern "C" void fn_80226C3C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x8EC) = *(s32*)(a3 + 0x8EC) + a4;
}

extern "C" {
// 0x80226C4C
// Records battle wins: resets the loss streak (save + 0x8F8), adds to the win counter
// (+0x8F0) and unlocks the win achievements.
void SaveRecordBattleWin(u8* s, s32 n) {
    static const s32 ids[7] = { 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52 };
    static const s32 thr[7] = { 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E };
    s32 total = *(s32*)(s + 0x8F0) + n;
    *(s32*)(s + 0x8F8) = 0;
    *(s32*)(s + 0x8F0) = total;
    SaveCountAchievements(s, 0x8F0, ids, thr, 7, total);
}

// 0x802271BC
// Records battle losses: adds to the loss counter (save + 0x8F4) and the loss streak (+0x8F8)
// and unlocks the loss achievements.
void SaveRecordBattleLoss(u8* s, s32 n) {
    static const s32 ids[3] = { 0x8D, 0x8E, 0x8F };
    static const s32 thr[3] = { 0x96, 0x97, 0x98 };
    s32 total = *(s32*)(s + 0x8F4) + n;
    s32 streak = *(s32*)(s + 0x8F8) + n;
    *(s32*)(s + 0x8F4) = total;
    *(s32*)(s + 0x8F8) = streak;
    SaveCountAchievements(s, 0x8F4, ids, thr, 3, total);
}

// 0x80228604
// Awards the tiered badges `badges[0..n-1]`: a badge is given when it is not yet owned and `value`
// has reached the threshold in row `rows[i]` of the tuning table at gGameDb->data + 0x99D0 (8-byte
// rows, float at +4). Goes from the last tier down.
void SaveAddTieredBadges(u8* save, s32 value, s32 n, const s32* rows, const s32* badges) {
    for (s32 i = n - 1; i >= 0; i--) {
        s32 badge = badges[i];
        if (SaveHasBadge(save, (u8)badge)) continue;
        s32 threshold = (s32)*(f32*)(*(u8**)(gGameDb->data + 0x99D0) + rows[i] * 8 + 4);
        if (value < threshold) continue;
        if (badge == -1) continue;
        BadgeWhy("value %d >= tuning row 0x%X (%d)", value, rows[i], threshold);
        SaveAddBadge(save, badge);
    }
}

// 0x80228AFC
// Adds `delta` to the progress counter at +0x9D4, then for each of three (flag id, threshold index)
// pairs: when the counter reaches the threshold and the flag is not yet set, sets it, posts a
// type-4 notice, adds the reward amount to the save block's total (capped at 99999999) and
// advances the save block's milestone index past every milestone the total now reaches.
void SaveCountFieldRepairs(u8* arg0, s32 delta) {
    s32 ids[3];
    s32 thr[3];
    s32 i;
    s32 progress = *(s32*)(arg0 + 0x9D4) + delta;
    *(s32*)(arg0 + 0x9D4) = progress;
    for (i = 0; i < 3; i++) { thr[i] = lbl_80349D00[i]; ids[i] = lbl_80349D0C[i]; }
    for (i = 2; i >= 0; i--) {
        s32 id = ids[i];
        if (FlagTest(arg0, (u8)id)) continue;
        u8* limit = *(u8**)(gGameDb->data + 0x99D0) + thr[i] * 8;
        f32 lim = *(f32*)(limit + 4);
        if (progress < (s32)lim || id == -1) continue;
        if (FlagTest(arg0, (u8)id)) continue;
        *(s32*)(arg0 + 0x120) = *(s32*)(arg0 + 0x120) + 1;
        FlagSet(arg0, (u8)id);
        BadgeWhy("counter +0x9D4 = %d (+%d) >= %d", progress, delta, (s32)lim);
        BadgeLogAward(id);
        PostNotice(arg0, 4, id);

        u8* reward = *(u8**)(gGameDb->data + 0x10A8) + id * 0x18;
        u8* save = gSaveSystem;
        u32 total = *(u32*)(save + 0x12C) + FloatToU32(*(f32*)(reward + 0x10));
        *(u32*)(save + 0x12C) = total;
        if (total > 99999999u) *(u32*)(save + 0x12C) = 99999999u;
        s32 cur = *(s32*)(save + 0x128);
        if (cur < 0x31) {
            u32 n = cur + 1;
            bool advanced = false;
            u8* tbl = *(u8**)(gGameDb->data + 0x63C8);
            f32 mile = *(f32*)(tbl + n * 0x10 + 8);
            while (mile < (f32)*(u32*)(save + 0x12C) && n <= 0x31) {
                *(s32*)(save + 0x128) = (s32)n;
                n++;
                advanced = true;
                if (n <= 0x31) mile = *(f32*)(*(u8**)(gGameDb->data + 0x63C8) + n * 0x10 + 8);
            }
            if (advanced) PostNotice(save, 1, *(s32*)(save + 0x128));
        }
    }
}
}

// 0x80229028
extern "C" s32 fn_80229028(u8* a3) {
    return *(s32*)(a3 + 0x9D4);
}

// 0x80229544
extern "C" s32 fn_80229544(u8* a3) {
    return *(s32*)(a3 + 0x9D8);
}

extern "C" {
// 0x8022A3D8
// Counts limbs lost (save + 0x9E0) and unlocks the limbs-lost achievements.
void SaveCountLimbsLost(u8* s, s32 n) {
    static const s32 ids[3] = { 0x90, 0x91, 0x92 };
    static const s32 thr[3] = { 0x99, 0x9A, 0x9B };
    s32 total = *(s32*)(s + 0x9E0) + n;
    *(s32*)(s + 0x9E0) = total;
    SaveCountAchievements(s, 0x9E0, ids, thr, 3, total);
}
}

// 0x8022A904
extern "C" s32 fn_8022A904(u8* a3) {
    return *(s32*)(a3 + 0x9E0);
}

extern "C" {
// 0x8022A90C
// Counts limbs broken (save + 0x9E4) and unlocks the limbs-broken achievements.
void SaveCountLimbsBroken(u8* s, s32 n) {
    static const s32 ids[6] = { 0x53, 0x54, 0x55, 0x56, 0x57, 0x58 };
    static const s32 thr[6] = { 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74 };
    s32 total = *(s32*)(s + 0x9E4) + n;
    *(s32*)(s + 0x9E4) = total;
    SaveCountAchievements(s, 0x9E4, ids, thr, 6, total);
}
}

// 0x8022AE68
extern "C" s32 fn_8022AE68(u8* a3) {
    return *(s32*)(a3 + 0x9E4);
}

extern "C" {
// 0x8022AE70
// Counts blocked attacks (save + 0x9E8) and unlocks the block achievements.
void SaveCountBlocks(u8* s, s32 n) {
    static const s32 ids[2] = { 0x5B, 0x5D };
    static const s32 thr[2] = { 0x75, 0x77 };
    s32 total = *(s32*)(s + 0x9E8) + n;
    *(s32*)(s + 0x9E8) = total;
    SaveCountAchievements(s, 0x9E8, ids, thr, 2, total);
}
}

// 0x8022B384
extern "C" s32 fn_8022B384(u8* a3) {
    return *(s32*)(a3 + 0x9E8);
}

extern "C" {
// 0x8022B38C
// Counts dodged attacks (save + 0x9EC) and unlocks the dodge achievements.
void SaveCountDodges(u8* s, s32 n) {
    static const s32 ids[2] = { 0x5C, 0x5E };
    static const s32 thr[2] = { 0x76, 0x78 };
    s32 total = *(s32*)(s + 0x9EC) + n;
    *(s32*)(s + 0x9EC) = total;
    SaveCountAchievements(s, 0x9EC, ids, thr, 2, total);
}
}

// 0x8022B8A0
extern "C" s32 fn_8022B8A0(u8* a3) {
    return *(s32*)(a3 + 0x9EC);
}

extern "C" {
// 0x8022B8A8
// Counts battles fought (save + 0x9F0) and unlocks the battle-count achievements.
void SaveCountBattleResult(u8* s, s32 n) {
    static const s32 ids[3] = { 0x93, 0x94, 0x95 };
    static const s32 thr[3] = { 0x9C, 0x9D, 0x9E };
    s32 total = *(s32*)(s + 0x9F0) + n;
    *(s32*)(s + 0x9F0) = total;
    SaveCountAchievements(s, 0x9F0, ids, thr, 3, total);
}
}

// 0x8022BDD4
extern "C" s32 fn_8022BDD4(u8* a3) {
    return *(s32*)(a3 + 0x9F0);
}

extern "C" {
// 0x8022BDDC
u32 SaveGetBestHit(u8* a3) {
    return (u32)*(s32*)(a3 + 0x9F4);
}

// 0x8022BDE4
// Stores the best single hit (save + 0x9F4) and unlocks the best-hit achievement.
void SaveSetBestHit(u8* s, s32 hit) {
    *(s32*)(s + 0x9F4) = hit;
    SaveAchievementCheck(s, 0x5F, 0x79, hit);
}

// 0x8022C2BC
// Add to the counter at +0x9F8 and unlock any of the three badges (0x49-0x4B) it now reaches.
void fn_8022C2BC(u8* s, s32 amount) {
    static const s32 ids[3]    = { 0x49, 0x4A, 0x4B };
    static const s32 tuning[3] = { 0x7A, 0xA7, 0xA8 };
    s32 count = *(s32*)(s + 0x9F8) + amount;
    *(s32*)(s + 0x9F8) = count;
    for (s32 i = 2; i >= 0; i--) CheckCounterBadge(s, ids[i], tuning[i], count);
}
}

// 0x8022C7E8
extern "C" s32 fn_8022C7E8(u8* a3) {
    return *(s32*)(a3 + 0x9F8);
}

extern "C" {
// 0x8022DE8C
// Appends a 0x1C-byte record to the queue at +0x744 (max 15 entries) and posts it.
// Record: a, b, three zeros, -1, then the running sequence number (+0x910) at +0x75C.
void SaveQueueNotice(u8* p, s32 a, s32 b) {
    s32 count = *(s32*)(p + 0x8E8);
    if (count >= 0xF) {
        return;
    }
    u8* rec = p + count * 0x1C;
    *(s32*)(rec + 0x744) = a;
    *(s32*)(rec + 0x748) = b;
    *(s32*)(rec + 0x74C) = 0;
    *(s32*)(rec + 0x750) = 0;
    *(s32*)(rec + 0x754) = 0;
    *(s32*)(rec + 0x758) = -1;
    s32 seq = *(s32*)(p + 0x910) + 1;
    *(s32*)(p + 0x910) = seq;
    *(s32*)(rec + 0x75C) = seq;
    *(s32*)(p + 0x8E8) = count + 1;
    return NoticePosted(p, count);
}

// 0x8022DEE8
// Appends an event to the save queue (up to 15 entries of 0x1C bytes at +0x744) and posts a notice.
void SaveQueueEvent(u8* s, u32 a, u32 b, u32 c, s32 d, s32 e, s32 f) {
    s32 n = *(s32*)(s + 0x8E8);
    if (n >= 0xF) return;
    u8* ev = s + n * 0x1C;
    *(u32*)(ev + 0x744) = a;
    *(s32*)(ev + 0x748) = d;
    *(s32*)(ev + 0x74C) = e;
    *(u32*)(ev + 0x750) = b;
    *(u32*)(ev + 0x754) = c;
    *(s32*)(ev + 0x758) = f;
    s32 cnt = *(s32*)(s + 0x910) + 1;
    *(s32*)(s + 0x910) = cnt;
    *(s32*)(ev + 0x75C) = cnt;
    *(s32*)(s + 0x8E8) = n + 1;
    NoticePosted(s, n);
}

// 0x8022DF3C
// Removes older queued notices (type 2, subtype 0) that match the same owner id as entry `idx`.
void NoticePosted(u8* p, s32 idx) {
    s32 count = *(s32*)(p + 0x8E8);
    if (count != 0) {
        u8* e = p + idx * 0x1C;
        if (*(s32*)(e + 0x744) == 2 && *(s32*)(e + 0x748) == 0) {
            s32 i = count - 1;
            s32 id = *(s32*)(e + 0x758);
            u8* cur = p + i * 0x1C;
            while (i >= 0) {
                if (i != idx) {
                    bool match;
                    if (id == 0) match = *(s32*)(cur + 0x744) == 2;
                    else         match = *(s32*)(cur + 0x744) == 2 && id == *(s32*)(cur + 0x758);
                    if (match) {
                        s32 n = *(s32*)(p + 0x8E8);
                        if (i == n - 1) {
                            *(s32*)(p + 0x8E8) = n - 1;
                        } else if (i < n && i >= 0) {
                            MemCopy(cur + 0x744, p + (i + 1) * 0x1C + 0x744, (n - i - 1) * 0x1C);
                            *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) - 1;
                        }
                    }
                }
                cur -= 0x1C;
                i--;
            }
        }
    }
}

// 0x8022E0B0
// Removes the queued notice whose id (+0x75C) equals `id`, shifting the rest down.
void SaveRemoveNotice(u8* p, u32 id) {
    s32 n = *(s32*)(p + 0x8E8);
    s32 i;
    u8* cur = p;
    if (n > 0) {
        for (i = 0; i < n; i++, cur += 0x1C) {
            if (id == *(u32*)(cur + 0x75C)) {
                if (i == n - 1) {
                    *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) - 1;
                    return;
                }
                if (i < n && i >= 0) {
                    MemCopy(p + i * 0x1C + 0x744, p + (i + 1) * 0x1C + 0x744, (n - i - 1) * 0x1C);
                    *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) - 1;
                }
                return;
            }
        }
    }
}

// 0x8022E178
// Pushes a new message into slot `slot` (0..3) of the 0x3C-byte table at +0x5B8 (old one is kept
// as previous at +0x5CC) and optionally queues a type-2 notice.
void SaveAddJournalEntry(u8* p, s32 slot, s32 a, s32 b, s32 c, s32 queue) {
    if (slot >= 0) {
        u8* e;
        u8 tmp[0x28];
        if (slot >= 4) return;
        e = p + slot * 0x3C;
        if (*(s32*)(e + 0x5C0) == 1) *(s32*)(e + 0x5C0) = 2;
        MemCopy(tmp, e + 0x5B8, 0x28);
        MemCopy(e + 0x5CC, tmp, 0x28);
        *(s32*)(e + 0x5C0) = 1;
        *(s32*)(e + 0x5B8) = a;
        *(s32*)(e + 0x5BC) = b;
        *(s32*)(e + 0x5C4) = 0;
        *(s32*)(e + 0x5C8) = c;
        if (queue != 0) {
            s32 n = *(s32*)(p + 0x8E8);
            if (n < 0xF) {
                u8* q = p + n * 0x1C;
                s32 id;
                *(s32*)(q + 0x744) = 2;
                *(s32*)(q + 0x748) = c;
                *(s32*)(q + 0x74C) = 0;
                *(s32*)(q + 0x750) = a;
                *(s32*)(q + 0x754) = b;
                *(s32*)(q + 0x758) = slot;
                id = *(s32*)(p + 0x910) + 1;
                *(s32*)(p + 0x910) = id;
                *(s32*)(q + 0x75C) = id;
                *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) + 1;
                NoticePosted(p, n);
            }
        }
        if (c > 0) *(s32*)(p + 0xA20) = 1;
    }
}

// 0x8022E2A4
// Sets (or, when accumulate is nonzero, adds to) the value at +0x5C4 of entry `idx` (stride 0x3C,
// 4 entries) and marks the record dirty at +0xA20. Out-of-range indices are ignored.
void SaveUpdateJournalEntryCount(u8* p, s32 idx, s32 value, s32 accumulate) {
    if (idx < 0 || idx >= 4) {
        return;
    }
    u8* entry = p + idx * 0x3C;
    if (accumulate != 0) {
        *(s32*)(entry + 0x5C4) = *(s32*)(entry + 0x5C4) + value;
    } else {
        *(s32*)(entry + 0x5C4) = value;
    }
    *(s32*)(p + 0xA20) = 1;
}

// 0x8022E2F0
// Scans rows from the last to the first (rows at +0xB4, stride 0x3C, flag at +0x5C8) and returns the first slot whose flag is positive.
u8* SaveFindCountedJournalEntry(u8* p) {
    for (s32 i = 0; i < 4; i++) {
        u8* e = p + 0xB4 - i * 0x3C;
        if (*(s32*)(e + 0x5C8) > 0) {
            return p + (3 - i) * 0x3C + 0x5B8;
        }
    }
    return NULL;
}

// 0x8022E354
// Re-queues the current message of slot `slot` as a type-2 notice (owner -1); tail-calls NoticePosted.
void SaveCompleteJournalEntryStep(u8* p, s32 slot) {
    u8* e;
    s32 n, a, b, c, id;
    u8* q;
    if (slot < 0) return;
    if (slot >= 4) return;
    e = p + slot * 0x3C;
    *(s32*)(e + 0x5C0) = 2;
    n = *(s32*)(p + 0x8E8);
    a = *(s32*)(e + 0x5B8);
    b = *(s32*)(e + 0x5BC);
    c = *(s32*)(e + 0x5C8);
    if (n >= 0xF) return;
    q = p + n * 0x1C;
    *(s32*)(q + 0x744) = 2;
    *(s32*)(q + 0x748) = c;
    *(s32*)(q + 0x74C) = c;
    *(s32*)(q + 0x750) = a;
    *(s32*)(q + 0x754) = b;
    *(s32*)(q + 0x758) = -1;
    id = *(s32*)(p + 0x910) + 1;
    *(s32*)(p + 0x910) = id;
    *(s32*)(q + 0x75C) = id;
    *(s32*)(p + 0x8E8) = *(s32*)(p + 0x8E8) + 1;
    NoticePosted(p, n);
}
}

// 0x8022E3DC
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_8022E3DC(u8* a3) {
    return a3;
}

extern "C" {
// 0x8022E3E0
// Stores the level index at +0x128 and the rank limit (f32 at +8 of 0x10-byte entry `index` of the
// game-DB table at +0x63C8) truncated to u32 plus one at +0x12C.
void SaveDebugSetRank(u8* p, s32 index) {
    *(s32*)(p + 0x128) = index;
    u8* table = *(u8**)(gGameDb->data + 0x63C8);
    f32 limit = *(f32*)(table + index * 0x10 + 8);
    *(s32*)(p + 0x12C) = (s32)(FloatToU32(limit) + 1);
}
}

// 0x8022E430
extern "C" s32 fn_8022E430(u8* a3) {
    return *(s32*)(a3 + 0x740);
}

// 0x8022E438
extern "C" s32 fn_8022E438(u8* a3) {
    return *(s32*)(a3 + 0x73C);
}

extern "C" {
// 0x8022E440
// Picks one random entry from each of two filtered subsets of the 0x2D 16-byte records at
// db+0x4F00 (matching arg1/-1 and level <= +0x118, or matching the per-entry counter at +0xBF0);
// stores the picks at +0x73C / +0x740. Returns 1 on success, 0 (picks -1) if either set is empty.
s32 SaveInitMerchantIngredients(u8* p, s32 arg1) {
    s32 cntA = 0, cntB = 0;
    u64 maskA = 0, maskB = 0;
    u8 i;
    u8* ent;
    u8* cnt = p;
    *(s32*)(p + 0x73C) = -1;
    *(s32*)(p + 0x740) = -1;
    ent = *(u8**)(gGameDb->data + 0x4F00);
    i = 0;
    do {
        s16 lvl = *(s16*)(ent + 0x8);
        s8 key = *(s8*)(ent + 0xB);
        if (key == -1 || key == arg1) {
            if ((u32)(s32)lvl <= *(u32*)(p + 0x118)) {
                maskA |= (u64)1 << i;
                cntA++;
            }
        } else if (key > 0 && (s32)*(u8*)(cnt + 0xBF0) >= key) {
            maskB |= (u64)1 << i;
            cntB++;
        }
        i++;
        ent += 0x10;
        cnt += 0xC;
    } while ((s32)i < 0x2D);
    if (cntA > 0 && cntB > 0) {
        s32 ia = 0, ib = 0;
        s32 pickA = RandomUpTo(cntA - 1);
        s32 pickB = RandomUpTo(cntB - 1);
        for (i = 0; (s32)i < 0x2D; i++) {
            if ((maskA >> i) & 1) {
                if (ia == pickA) {
                    *(s32*)(p + 0x740) = (s8)i;
                    if (*(s32*)(p + 0x73C) != -1) break;
                }
                ia++;
            } else if ((maskB >> i) & 1) {
                if (ib == pickB) {
                    *(s32*)(p + 0x73C) = (s8)i;
                    if (*(s32*)(p + 0x740) != -1) break;
                }
                ib++;
            }
        }
        return 1;
    }
    *(s32*)(p + 0x73C) = -1;
    *(s32*)(p + 0x740) = -1;
    return 0;
}

// 0x8022E658
// Consume the item picked at +0x73C (give back the one at +0x740), bump the counter at +0x9FC
// and unlock any of the four badges (0x83-0x86) it now reaches.
void SaveDoMerchantTrade(u8* s) {
    static const s32 tuning[4] = { 0x8C, 0x8D, 0x8E, 0x8F };
    static const s32 ids[4]    = { 0x83, 0x84, 0x85, 0x86 };
    if (*(s32*)(s + 0x740) == -1) return;
    s32 item = *(s32*)(s + 0x73C);
    if (item == -1) return;
    const u8* rec = *(u8**)(gGameDb->data + 0x4F00) + item * 0x10;
    LabTakeMaterial(s + 0xA30, item, 0, rec[0xB]);
    LabAddMaterial(s + 0xA30, *(s32*)(s + 0x740), 0, 1, TRUE);
    s32 count = *(s32*)(s + 0x9FC) + 1;
    *(s32*)(s + 0x9FC) = count;
    for (s32 i = 3; i >= 0; i--) CheckCounterBadge(s, ids[i], tuning[i], count);
}

// 0x8022ED60
// Zeroes the 0x988-byte block at p and returns p.
u8* SaveSnapshot_Init(u8* p) {
    fn_802209CC(p, 0, 0x988);
    return p;
}

// 0x8022ED98
// Deleting-destructor stub: frees p if del > 0; returns p.
u8* SaveSnapshot_Delete(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}

// 0x8022F50C
// Capture the live save into a flat snapshot record (inverse of SaveRestoreFromSnapshot).
void SaveCaptureSnapshot(u8* snap) {
    u8* g = gSaveSystem;
    *(s32*)(snap + 0x20) = *(s32*)(g + 0x10);
    *(s32*)(snap + 0x24) = *(s32*)(g + 0x14);
    *(s32*)(snap + 0x28) = *(s32*)(g + 0x18);
    *(s32*)(snap + 0x2C) = *(s32*)(g + 0x1C);
    for (s32 i = 0; i < 8; i++) *(s32*)(snap + i * 4) = *(s32*)(g + 0x20 + i * 4);
    for (s32 i = 0; i < 0x9D; i++) snap[0x278 + i] = gSaveSystem[0x40 + i];
    for (s32 i = 0; i < 10; i++) {
        *(u32*)(snap + 0x318 + i * 4) = fn_8022D93C(gSaveSystem, i);
        *(u32*)(snap + 0x388 + i * 4) = *(u32*)(gSaveSystem + 0x9A8 + i * 4);
        snap[0x3B0 + i] = (u8)fn_802280B0(gSaveSystem, i);
    }
    for (s32 i = 0; i < 6; i++) *(u32*)(snap + 0x340 + i * 4) = *(u32*)(gSaveSystem + 0xA04 + i * 4);
    for (s32 i = 0; i < 12; i++) *(u32*)(snap + 0x358 + i * 4) = fn_8022CD34(gSaveSystem, i);

    g = gSaveSystem;
    for (s32 i = 0; i < 4; i++) *(s32*)(snap + 0x40 + i * 4) = *(s32*)(g + 0xF0 + i * 4);
    for (s32 i = 0; i < 4; i++) *(s32*)(snap + 0x30 + i * 4) = *(s32*)(g + 0xE0 + i * 4);
    *(s32*)(snap + 0x58) = *(s32*)(g + 0x118);
    *(s32*)(snap + 0x5C) = fn_802239C8(gSaveSystem);
    *(s32*)(snap + 0x60) = SaveCountBadges(gSaveSystem);

    // Index of the current monster in the lab monster list, -1 if it is not there.
    u8* cur = SaveGetCurrentMonster(gSaveSystem);
    u8* list = gSaveSystem + 0xA30;
    s32 count = *(s32*)(list + 0x6B8);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u8**)(list + i * 4) == cur) { idx = i; break; }
    }
    snap[0x314] = (u8)idx;
    snap[0x315] = gSaveSystem[0x124];
    *(s32*)(snap + 0x84) = *(s32*)(gSaveSystem + 0x128);
    *(s32*)(snap + 0x64) = *(s32*)(gSaveSystem + 0x12C);
    *(s32*)(snap + 0x68) = *(s32*)(gSaveSystem + 0x8EC);
    *(s32*)(snap + 0x6C) = *(s32*)(gSaveSystem + 0x8F0);
    *(s32*)(snap + 0x70) = *(s32*)(gSaveSystem + 0x8F4);
    *(s32*)(snap + 0x74) = *(s32*)(gSaveSystem + 0x8F8);
    *(s32*)(snap + 0x78) = *(s32*)(gSaveSystem + 0x908);
    *(s32*)(snap + 0x7C) = *(s32*)(gSaveSystem + 0x90C);
    u64 v50 = SaveGetPlayTime(gSaveSystem);   // r3:r4 = high:low, stored high word first (SaveRestoreFromSnapshot reads them back that way)
    *(u32*)(snap + 0x50) = (u32)(v50 >> 32);
    *(u32*)(snap + 0x54) = (u32)v50;
    *(s32*)(snap + 0x88) = fn_80222994(gSaveSystem);
    *(s32*)(snap + 0x80) = *(s32*)(gSaveSystem + 0x6A8);
    if (fn_80222994(gSaveSystem) != -1) {
        u8* r = SaveGetQuestRecord(gSaveSystem, fn_80222994(gSaveSystem));
        if (r != NULL) {
            r = SaveGetQuestRecord(gSaveSystem, fn_80222994(gSaveSystem));
            memcpy(snap + 0x90, r, 0x18);
        }
    }
    memcpy(snap + 0xA8, SaveGetQuestRecord(gSaveSystem, 0x16), 0x18);
    memcpy(snap + 0xC0, SaveGetQuestRecord(gSaveSystem, 0x17), 0x18);
    memcpy(snap + 0xD8, SaveGetQuestRecord(gSaveSystem, 0x18), 0x18);
    *(s32*)(snap + 0xF0) = fn_80226C2C(gSaveSystem);
    *(s32*)(snap + 0xF4) = fn_80226C24(gSaveSystem);
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 3; j++) {
            memcpy(snap + 0x178 + i * 0x3C + j * 0x14, SaveGetJournalMessage(gSaveSystem, i, j), 0x14);
        }
    }
    SaveCopyQuestRewards(gSaveSystem, snap + 0xF8);
    memcpy(snap + 0x268, fn_8022E3DC(gSaveSystem), 0x10);
    snap[0x3BA] = (u8)fn_8022DE84(gSaveSystem);
    snap[0x3BB] = (u8)fn_80229028(gSaveSystem);
    snap[0x3BC] = (u8)fn_80229544(gSaveSystem);
    snap[0x3BD] = (u8)fn_8022A904(gSaveSystem);
    snap[0x3BE] = (u8)fn_8022AE68(gSaveSystem);
    snap[0x3BF] = (u8)fn_8022B384(gSaveSystem);
    snap[0x3C0] = (u8)fn_8022B8A0(gSaveSystem);
    snap[0x3C1] = (u8)fn_8022BDD4(gSaveSystem);
    snap[0x3C2] = (u8)fn_8022C7E8(gSaveSystem);
    snap[0x3C3] = (u8)fn_8022CD2C(gSaveSystem);
    snap[0x3C4] = (u8)fn_802285FC(gSaveSystem);

    // Lab part/monster section at +0x400.
    u8* b = snap + 0x400;
    g = gSaveSystem;
    *(s32*)(snap + 0x404) = *(s32*)(g + 0x10DC);
    *(s32*)(snap + 0x400) = *(s32*)(g + 0x10D8);
    *(s32*)(snap + 0x40C) = *(s32*)(g + 0x10E4);
    *(s32*)(snap + 0x408) = *(s32*)(g + 0x10E0);
    *(s32*)(snap + 0x410) = *(s32*)(g + 0x10E8);
    *(s32*)(snap + 0x414) = *(s32*)(gSaveSystem + 0x10EC);
    *(s32*)(snap + 0x418) = *(s32*)(gSaveSystem + 0x10F0);
    for (s32 i = 0; i < *(s32*)(b + 0x14); i++) {
        PartInstance* p = *(PartInstance**)(gSaveSystem + 0xA58 + i * 4);
        if (p == NULL) continue;
        u8* rec = b + i * 8;
        rec[0x1FE] = (u8)p->defIndex;
        *(s16*)(rec + 0x1FC) = (s16)PartGetCurrentHealth((u8*)p);
        rec[0x1FF] = (u8)PartGetQuality(p);
        rec[0x200] = PartGetTier(p);
        rec[0x201] = (u8)p->enhancement;
        rec[0x202] = (u8)p->defect;
    }
    for (s32 i = 0; i < *(s32*)(b + 0x10); i++) {
        u8* m = *(u8**)(gSaveSystem + 0xA30 + i * 4);
        if (m == NULL) continue;
        u8* mr = b + i * 0x30;
        for (s32 k = 0; k < 5; k++) {
            mr[0x46 + k] = (u8)LabFindPart(gSaveSystem + 0xA30, *(PartInstance**)(m + 4 + k * 4));
        }
        *(s32*)(mr + 0x1C) = *(s32*)(m + 0x18);
        *(s32*)(mr + 0x20) = *(s32*)(m + 0x1C);
        *(u16*)(mr + 0x44) = *(u16*)(m + 0x20);
        for (s32 j = 0; j < 16; j++) *(u16*)(mr + 0x24 + j * 2) = *(u16*)(m + 0x22 + j * 2);
    }
    // Ingredient counts: 105 bytes, stride 0xC in the save.
    for (s32 i = 0; i < 0x69; i++) b[0x51C + i] = gSaveSystem[0xBF0 + i * 0xC];
}
}

// 0x802255F0
extern "C" void SaveRewardCombat(u8* a3) { *(s32*)(a3 + 0x138) = 0; }

// 0x8022565C
extern "C" void SaveSetNextRegion(u8* a3, s32 a4) { *(s32*)(a3 + 0x110) = a4; }

// 0x80225F68
extern "C" void SaveSetVerticalSlice(u8* a3, s32 a4) { a3[0xA24] = (u8)a4; }

// 0x80226C1C
extern "C" void SaveSetQuestDescription(u8* a3, s32 a4) { *(s32*)(a3 + 0x6B4) = a4; }

// 0x80226C34
extern "C" void SaveSetNextQuestLocation(u8* a3, s32 a4) { *(s32*)(a3 + 0x6B8) = a4; }

// 0x8022E170
extern "C" u8* SaveGetCurrentMonster(u8* a3) { return *(u8**)(a3 + 0x114); }

// 0x8022E330
extern "C" void SaveSetJournalEntryIcon(u8* a3, s32 a4, s32 a5) {
    if (a4 < 0) return;
    if (a4 >= 4) return;
    *(s32*)(a3 + a4 * 0x3C + 0x5BC) = a5;
}

#include "system/sys.h"

extern "C" {
void  OSReport(const char* fmt, ...);

extern void (*gSaveErrorCallback)(s32);                               // 0x805FBB24 (error callback)

s32   NANDInitBanner(u8* p, s32 a, s16* name, s16* comment);         // 0x80267F44

void  fn_80206E40(const char* name, u8* dst, s32 w, s32 h, s32 size, s32 fmt);  // 0x80206E40

s32   fn_80265C18(const char* path, s32 mode, s32 a);            // 0x80265C18

extern const char gStrSaveBannerPath[];   // 0x80386E98 ("wiisave/banner")

extern const char gSaveIconNameFormat[];   // 0x80386EA8 (icon file name format)

extern u8   gSaveFileBuffer[];         // 0x805271E0 (save file buffer)

extern u8   lbl_805FBB28;           // 0x805FBB28
}

extern "C" void Checkpoint_Snapshot(u8*);

// 0x800EF7D4
void SaveCheckPoint(void) {
    Checkpoint_Snapshot(gGame + 0x5C8);
}

// 0x801242E4
s32 SaveManager_GetPlayerRankFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xC1C);
}

// 0x801242F8
s32 SaveManager_GetPlayerTimeHourFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xBEC);
}

// 0x8012430C
s32 SaveManager_GetPlayerTimeMinFromTmp(s32 a3) {
    return *(s32*)(lbl_805FB2D0 + a3 * 0x988 + 0xBEC);
}

// 0x80124320
u32 SaveManager_CheckIfSlotEmptyFromTmp(s32 a3) {
    return *(s8*)(lbl_805FB2D0 + a3 * 0x988 + 0xE00) == 0;
}

// 0x80206AA0
extern "C" void SaveSetParams(void*, void*) {}

extern "C" {
// 0x80206B6C
// Reports a save/IO error code through OSReport (message chosen by code), then calls the
// registered error callback if there is one.
void Save_ReportError(s32 code, const u8* msg) {
    const char* m = (const char*)msg;
    if (msg == NULL) m = lbl_805F9914;
    s32 off;
    switch (code) {
    case -1:   off = 0xA0;  break;
    case -2:   off = 0xB8;  break;
    case -3:   off = 0xD8;  break;
    case -4:   off = 0xF0;  break;
    case -5:   off = 0x10C; break;
    case -6:   off = 0x128; break;
    case -8:   off = 0x140; break;
    case -9:   off = 0x15C; break;
    case -10:  off = 0x178; break;
    case -11:  off = 0x190; break;
    case -12:  off = 0x1AC; break;
    case -13:  off = 0x1C8; break;
    case -14:  off = 0x1E8; break;
    case -15:  off = 0x200; break;
    case -64:  off = 0x220; break;
    case -128: off = 0x23C; break;
    default:
        OSReport((const char*)(gSaveErrorMessages + 0x260), code);
        goto done;
    }
    OSReport((const char*)(gSaveErrorMessages + off), m);
done:
    if (gSaveErrorCallback != NULL) gSaveErrorCallback(code);
}

// 0x80206F14
// Builds the Wii save-file banner: widens the two titles to UTF-16 (s16 per char), then loads the banner
// texture (0xC0x0x40) and 7 icon textures, marking each icon in the 2-bit-per-icon field at +0x8.
void Save_BuildBanner(u8* p, const char* title, const char* subtitle) {
    s16 wTitle[0x100];
    s16 wSub[0x100];
    char name[0x80];
    s16* d = wTitle;
    while (*title != 0) *d++ = (s16)(s8)*title++;
    *d = 0;
    d = wSub;
    while (*subtitle != 0) *d++ = (s16)(s8)*subtitle++;
    *d = 0;
    NANDInitBanner(p, 0x11, wTitle, wSub);
    fn_80206E40(gStrSaveBannerPath, p + 0xA0, 0xC0, 0x40, 0x6000, 0x17);
    u8* icon = p + 0x60A0;
    s32 shift = 0;
    for (s32 i = 0; i < 7; i++) {
        SysSprintf(name, gSaveIconNameFormat, i);
        fn_80206E40(name, icon, 0x30, 0x30, 0x1200, 0x17);
        u16 v = *(u16*)(p + 0x8);
        *(u16*)(p + 0x8) = (u16)((v & ~(3 << shift)) | (1 << shift));
        shift += 2;
        icon += 0x1200;
    }
}

// 0x8020703C
// Loads the save file into gSaveFileBuffer (building the banner on first use); *outSize gets the read size.
// Returns 1 on success, 0 after reporting the failing step via Save_ReportError.
s32 Save_LoadIntoBuffer(const char* title, const char* subtitle, u32* outSize) {
    u8 handle[0x98];
    s32 r = fn_80265C18((const char*)(gSaveErrorMessages + 0x90), 0x30, 0);
    if (r != 0) {
        Save_ReportError(r, gSaveErrorMessages + 0x68);
        return 0;
    }
    r = NANDOpen((const char*)(gSaveErrorMessages + 0x90), handle, 2);
    if (r != 0) {
        Save_ReportError(r, gSaveErrorMessages + 0x74);
        return 0;
    }
    if (lbl_805FBB28 == 0) {
        Save_BuildBanner(gSaveFileBuffer, title, subtitle);
        lbl_805FBB28 = 1;
    }
    u32 n = (u32)fn_80266060(handle, gSaveFileBuffer, 0xDEA0);
    *outSize = n;
    if (n != 0xDEA0) {
        Save_ReportError((s32)n, gSaveErrorMessages + 0x2A8);
        NANDClose(handle);
        return 0;
    }
    r = NANDClose(handle);
    if (r != 0) {
        Save_ReportError(r, gSaveErrorMessages + 0x2B4);
        return 0;
    }
    return 1;
}
}

extern "C" char* StrCopy(char*, char*);

// 0x8022E3D8
extern "C" void fn_8022E3D8(u8* a3, u8* a4) {  // lint:ok callers ignore the result of StrCopy
    StrCopy((char*)a3, (char*)a4);
}

// 0x801038A0
u32 SaveManager_CanContinue(void) {
    return ((u32)gSaveContinueSlot >> 31) ^ 1;
}

// 0x801038B0
s32 SaveManager_GetContinueSlot(void) {
    return *(s32*)((u8*)&gSaveContinueSlot);
}

// 0x801038B8
s32 SaveManager_GetCurrentSlot(void) {
    return *(s32*)((u8*)&gSaveCurrentSlot);
}

// 0x801038C8
void SaveManager_SetContinueSlot(s32 a3) {
    gSaveContinueSlot = a3;
}

// 0x801038D0
void SaveManager_SetCurrentSlot(s32 a3) {
    gSaveCurrentSlot = a3;
}

// 0x801038D8
void SaveManager_SetInOverwriteScreen(u32 a3) {
    gInOverwriteScreen = (u8)a3;
}

// 0x8010A380
void SavedGameMCSentCallback(u32 a3) {
    lbl_805FB238 = 0;
}

extern "C" {
// 0x8011BC40
// Scans the save block's list of part slots and writes the index of every slot whose
// PartDef field at +0x18 equals target into out (s32 array). Returns the number written.
s32 SaveFindPartsOfDef(u8* out, s32 target) {
    u8 def[0x50];
    u8* save;
    s32 count = 0;
    s32 idx = 0;
    s32 i = 0;
    s32 n;

    save = *(u8**)((u8*)&gSaveSystem);
    n = *(s32*)(save + 0x10EC);
    while (i < n) {
        u8* ent = *(u8**)(save + i * 4 + 0xA58);
        PartDbGetDef((PartDef*)def, gGameDb, *(s32*)ent);
        if (*(s32*)(def + 0x18) == target) {
            *(s32*)(out + idx) = i;
            count += 1;
            idx += 4;
        }
        i += 1;
    }
    return count;
}
}

#include "port/port.h"

extern "C" {
extern u8* lbl_805FAF78;                     // monster-builder UI state

u8* LabAllocMonster(u8* inv);

void MonsterSetName(void* monster, const char* name);

void fn_80226C3C(u8* save, s32 a);            // 0x80226C3C
}

// Current value of a monster-builder slot list: the item at index +0x190 when it is within the
// count at +0x198, else -1.
static inline s32 SaveMonsterSlotValue(u8* slot) {
    s32 count = *(s32*)(slot + 0x198);
    if (count > 0) {
        s32 idx = *(s32*)(slot + 0x190);
        if (idx < count) return *(s32*)(slot + idx * 4);
    }
    return -1;
}

extern "C" {
// 0x8001E03C
// Commits the monster being built in the lab UI (lbl_805FAF78) into the save: a new monster
// when the selected slot (+0xAD8) is negative, else updates the existing one, then sets its name.
void SaveMonster(void) {
    u8* ui = lbl_805FAF78;
    u8* save;
    if (*(s32*)ui == 0) return;
    s32 sel = *(s32*)(ui + 0xAD8);
    if (sel < 0) {
        u8* mon = LabAllocMonster(gSaveSystem + 0xA30);
        for (s32 i = 0; i < 5; i++) {
            u8* cur = lbl_805FAF78;
            (*(void (**)(void*, s32))(*(u8**)(cur + 0x940) + 0x18))(cur + 0x940, i);
            u8* slot = lbl_805FAF78 + i * 0x1A4 + 8;
            s32 v = SaveMonsterSlotValue(slot);
            if (v >= 0) {
                s32 v2 = SaveMonsterSlotValue(slot);
                (*(void (**)(void*, s32, s32))(*(u8**)mon + 0x14))(mon, i, *(s32*)(gSaveSystem + v2 * 4 + 0xA58));
            }
        }
        MonsterSetName(mon, (const char*)(lbl_805FAF78 + 0xAE8));
        fn_80226C3C(gSaveSystem, 1);
        *(u8**)(gSaveSystem + 0x114) = mon;
        return;
    }
    save = gSaveSystem;
    u8* mon = *(u8**)(save + sel * 4 + 0xA30);
    if (mon == NULL) return;
    for (s32 i = 0; i < 5; i++) (*(void (**)(void*, s32))(*(u8**)mon + 0x18))(mon, i);
    for (s32 i = 0; i < 5; i++) {
        s32 part = 0;
        u8* ui2 = lbl_805FAF78;
        u8* slot = ui2 + i * 0x1A4 + 8;
        if (SaveMonsterSlotValue(slot) >= 0 && *(s32*)(ui2 + i * 4 + 0x944) != 0) {
            s32 v2 = SaveMonsterSlotValue(slot);
            part = *(s32*)(gSaveSystem + v2 * 4 + 0xA58);
        }
        if (part != 0) {
            (*(void (**)(void*, s32))(*(u8**)(ui2 + 0x940) + 0x18))(ui2 + 0x940, i);
            (*(void (**)(void*, s32, s32))(*(u8**)mon + 0x14))(mon, i, part);
        }
    }
    MonsterSetName(mon, (const char*)(lbl_805FAF78 + 0xAE8));
    *(u8**)(gSaveSystem + 0x114) = mon;
}
}

extern "C" {
void PortModPartEnsureRow(s32 def);   // src/port/port_modpatch.cpp

PartInstance* PartInventoryAlloc(u8* inv);                      // 0x80219AE8

void PartSetDef(PartInstance* p, s32 def);                      // 0x8021D43C

void PartSetDefect(PartInstance* p, s32 d);                     // 0x8021DA80

void PartSetEnhancement(PartInstance* p, s32 e);                // 0x8021DA88

void PartSetQuality(PartInstance* p, s32 q);                    // 0x8021DA40

void PartSetTier(PartInstance* p, u8 tier);                     // 0x8021DA68

void PartSetHealth(PartInstance* p, s32 hp);                    // 0x8021D8EC

void MonsterSetNameChars(u8* m, const u16* chars, u16 len);     // 0x8021C898

void SaveSetQuestRecord(u8* s, s32 q, const u8* r);             // 0x80222FB4

void SaveSetQuestRewards(u8* s, const u8* in);                  // 0x8022309C

void SaveSetNextQuestLocation(u8* s, s32 text);                 // 0x80226C34

void SaveSetQuestDescription(u8* s, s32 text);                  // 0x80226C1C

void SaveRecordBestTime(u8* s, s32 i, u32 t);

void SaveRecordBestScore(u8* s, s32 i, u32 score);              // 0x80225C5C

void SaveCountLimbsLost(u8* s, s32 n);                          // 0x8022A3D8

void SaveCountLimbsBroken(u8* s, s32 n);

void SaveCountBlocks(u8* s, s32 n);

void SaveCountDodges(u8* s, s32 n);

void SaveCountBattleResult(u8* s, s32 n);                       // 0x8022B8A8

void fn_80227C20(u8* s, s32 idx, s32 amount);                   // 0x80227C20

void fn_802280D0(u8* s, s32 amount);                            // 0x802280D0

void SaveCountFieldRepairs(u8* s, s32 a1);                                // 0x80228AFC

void SaveCountFullFieldRepairs(u8* s, s32 n);                                 // 0x80229030

void SaveRestoreActiveQuest(u8* s, s32 a, s32 b);                          // 0x8022299C

void SaveSetJournalMessage(u8* s, s32 a, s32 b, u8* rec);           // 0x80222744

void SaveCountMerchantTrades(u8* s, s32 n);                                 // 0x8022C7F0

void fn_8022CD54(u8* s, s32 idx, u32 value);                    // 0x8022CD54

void fn_8022D460(u8* s, s32 idx, s32 value);                    // 0x8022D460

void fn_8022D94C(u8* s, s32 amount);                            // 0x8022D94C

void fn_8022E3D8(u8* save, u8* name);                         // 0x8022E3D8
}

typedef void (*MonsterSetPartFn)(u8* m, s32 slot, void* part);

extern "C" {
void fn_8022C2BC(u8* s, s32 amount);  // 0x8022C2BC
}

#define SAVE_SLOT_CTOR ((void (*)(void))SaveSnapshot_Init)

extern "C" {
void ConversationHud_Tick(void* w);                       // 0x800D81AC

void* fn_80123364(u8* p, s32 del);               // 0x80123364

void fn_8032F358(void* obj, void* cb);           // 0x8032F358

extern const char lbl_805F8FD8[];

extern "C" void PortModGrantLoaded(void);   // src/port/port_modgrant.cpp

void SaveRestoreFromSnapshot(u8* snap);  // 0x8022EDD8
}

extern "C" {
// 0x8012375C
// Returns whether a save file exists and its first slot is flagged in use (reads the save into a local buffer).
u32 SaveManager_CanLoadGame(void) {
    u8 buf[0x31C0];
    u8 flag;
    if (SaveFileExists(gSaveDirString, gSaveDirString) == 0 || gSaveErrorFlag != 0) {
        return 0;
    }
    __construct_array(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    flag = buf[0xE00];
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
    return (s8)flag != 0;
}

// 0x80123868
// Scans the save file's four slots for the first unused one; stores its index in gSaveCurrentSlot.
s32 SaveManager_SelectFirstEmptySlot(void) {
    u8 buf[0x31C0];
    u8* p;
    s32 i;
    if (SaveFileExists(gSaveDirString, gSaveDirString) == 0) {
        gSaveCurrentSlot = 0;
        return 1;
    }
    __construct_array(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    p = buf;
    for (i = 0; i < 4; i++) {
        if ((s8)p[0xE00] == 0) {
            gSaveCurrentSlot = i;
            __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
            return 1;
        }
        p += 0x988;
    }
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
    return 0;
}

// 0x80123C94
// Loads the save file into a local buffer and copies the current slot's data into the game state.
void SaveManager_LoadData(void) {
    u8 buf[0x31C0];
    s32 t;
    if (gSaveErrorFlag != 0) return;
    fn_80142870(0);
    __construct_array(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    SaveRestoreFromSnapshot(buf + 0xB98 + gSaveCurrentSlot * 0x988);
    PortModGrantLoaded();   // PC port: parts that mods add
    t = *(s32*)(gSaveSystem + 0x6A8);
    if (t != 0) {
        *(s32*)(gGame + 0xD5F0) = t;
        ConversationHud_Tick(gGame + 0xD5F0);
    }
    fn_80142870(1);
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
}

// 0x8012423C
// Loads the save file into a freshly allocated temporary block (kept in lbl_805FB2D0).
void SaveManager_LoadDataToTmp(void) {
    u8* t;
    if (gSaveErrorFlag != 0) return;
    if (lbl_805FB2D0 != NULL) {
        fn_8032F358(lbl_805FB2D0, (void*)fn_80123364);
    }
    t = (u8*)MemAllocCounted(0x31C0);
    if (t != NULL) {
        __construct_array(t + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    }
    lbl_805FB2D0 = t;
    SaveGameRead(lbl_805F8FD8, t, 0x31C0);
}

// 0x8022EDD8
// Rebuild the live save from a flat snapshot record: header ints, part-seen bytes, records,
// quest state, counters, then the part inventory, the monsters, and the ingredient counts.
void SaveRestoreFromSnapshot(u8* snap) {
    u8* g = gSaveSystem;
    SaveEndQuest(g, TRUE);
    SaveReset(g);
    LabInventoryReset(g + 0xA30);
    *(s32*)(g + 0x10) = *(s32*)(snap + 0x20);
    *(s32*)(g + 0x14) = *(s32*)(snap + 0x24);
    *(s32*)(g + 0x18) = *(s32*)(snap + 0x28);
    *(s32*)(g + 0x1C) = *(s32*)(snap + 0x2C);
    for (s32 i = 0; i < 8; i++) *(s32*)(g + 0x20 + i * 4) = *(s32*)(snap + i * 4);
    for (s32 i = 0; i < 0x9D; i++) gSaveSystem[0x40 + i] = snap[0x278 + i];
    for (s32 i = 0; i < 10; i++) {
        fn_8022D460(gSaveSystem, i, *(s32*)(snap + 0x318 + i * 4));
        SaveRecordBestTime(gSaveSystem, i, *(u32*)(snap + 0x388 + i * 4));
        fn_80227C20(gSaveSystem, i, snap[0x3B0 + i]);
    }
    for (s32 i = 0; i < 6; i++) SaveRecordBestScore(gSaveSystem, i, *(u32*)(snap + 0x340 + i * 4));
    for (s32 i = 0; i < 12; i++) fn_8022CD54(gSaveSystem, i, *(u32*)(snap + 0x358 + i * 4));

    g = gSaveSystem;
    for (s32 i = 0; i < 4; i++) *(s32*)(g + 0xF0 + i * 4) = *(s32*)(snap + 0x40 + i * 4);
    for (s32 i = 0; i < 4; i++) *(s32*)(g + 0xE0 + i * 4) = *(s32*)(snap + 0x30 + i * 4);
    *(s32*)(gSaveSystem + 0x118) = *(s32*)(snap + 0x58);
    *(s32*)(gSaveSystem + 0x11C) = *(s32*)(snap + 0x5C);
    *(s32*)(gSaveSystem + 0x120) = *(s32*)(snap + 0x60);
    *(u8*) (gSaveSystem + 0x124) = snap[0x315];
    *(s32*)(gSaveSystem + 0x128) = *(s32*)(snap + 0x84);
    *(s32*)(gSaveSystem + 0x12C) = *(s32*)(snap + 0x64);
    *(s32*)(gSaveSystem + 0x8EC) = *(s32*)(snap + 0x68);
    *(s32*)(gSaveSystem + 0x8F0) = *(s32*)(snap + 0x6C);
    *(s32*)(gSaveSystem + 0x8F4) = *(s32*)(snap + 0x70);
    *(s32*)(gSaveSystem + 0x8F8) = *(s32*)(snap + 0x74);
    *(s32*)(gSaveSystem + 0x908) = *(s32*)(snap + 0x78);
    *(s32*)(gSaveSystem + 0x90C) = *(s32*)(snap + 0x7C);
    *(s32*)(gSaveSystem + 0x904) = *(s32*)(snap + 0x54);
    *(s32*)(gSaveSystem + 0x900) = *(s32*)(snap + 0x50);

    g = gSaveSystem;
    s32 q = *(s32*)(snap + 0x88);
    if (q != -1) SaveSetQuestRecord(g, q, snap + 0x90);
    SaveSetQuestRecord(gSaveSystem, 0x16, snap + 0xA8);
    SaveSetQuestRecord(gSaveSystem, 0x17, snap + 0xC0);
    SaveSetQuestRecord(gSaveSystem, 0x18, snap + 0xD8);
    SaveSetNextQuestLocation(gSaveSystem, *(u32*)(snap + 0xF0));
    SaveSetQuestDescription(gSaveSystem, *(u32*)(snap + 0xF4));
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 3; j++) SaveSetJournalMessage(gSaveSystem, i, j, (u8*)(snap + 0x178 + i * 0x3C + j * 0x14));
    }
    SaveSetQuestRewards(gSaveSystem, snap + 0xF8);
    fn_8022E3D8((u8*)gSaveSystem, snap + 0x268);
    fn_8022D94C(gSaveSystem, snap[0x3BA]);
    SaveCountFieldRepairs(gSaveSystem, snap[0x3BB]);
    SaveCountFullFieldRepairs(gSaveSystem, snap[0x3BC]);
    SaveCountLimbsLost(gSaveSystem, snap[0x3BD]);
    SaveCountLimbsBroken(gSaveSystem, snap[0x3BE]);
    SaveCountBlocks(gSaveSystem, snap[0x3BF]);
    SaveCountDodges(gSaveSystem, snap[0x3C0]);
    SaveCountBattleResult(gSaveSystem, snap[0x3C1]);
    fn_8022C2BC(gSaveSystem, snap[0x3C2]);
    SaveCountMerchantTrades(gSaveSystem, snap[0x3C3]);
    fn_802280D0(gSaveSystem, snap[0x3C4]);

    // Lab part/monster section of the snapshot starts at +0x400.
    u8* b = snap + 0x400;
    g = gSaveSystem;
    *(s32*)(g + 0x10DC) = *(s32*)(snap + 0x404);
    *(s32*)(g + 0x10D8) = *(s32*)(snap + 0x400);
    *(s32*)(g + 0x10E4) = *(s32*)(snap + 0x40C);
    *(s32*)(g + 0x10E0) = *(s32*)(snap + 0x408);
    for (s32 i = 0; i < *(s32*)(b + 0x14); i++) {
        const u8* rec = b + i * 8;
        s32 def = rec[0x1FE];
        if (def == 0xFF) def = -1;
        PortModPartEnsureRow(def);   // PC port: a row mods added (nothing for the game's own parts)
        PartInstance* p = PartInventoryAlloc(gSaveSystem + 0xA30);
        if (p != NULL) PartSetDef(p, def);
        s32 enh = rec[0x201];
        if (enh == 0xFF) enh = -1;
        PartSetEnhancement(p, enh);
        s32 dfc = rec[0x202];
        if (dfc == 0xFF) dfc = -1;
        PartSetDefect(p, dfc);
        PartSetQuality(p, (s8)rec[0x1FF]);
        PartSetTier(p, rec[0x200]);
        PartSetHealth(p, *(s16*)(rec + 0x1FC));
    }
    *(s32*)(gSaveSystem + 0x10EC) = *(s32*)(b + 0x14);
    for (s32 i = 0; i < *(s32*)(b + 0x10); i++) {
        const u8* mr = b + i * 0x30;
        u8* m = LabAllocMonster(gSaveSystem + 0xA30);
        for (s32 k = 0; k < 5; k++) {
            u8 pi = mr[0x46 + k];
            if (pi != 0xFF) {
                (*(MonsterSetPartFn*)(*(u8**)m + 0x14))(m, k, *(void**)(gSaveSystem + 0xA58 + pi * 4));
            }
        }
        *(s32*)(m + 0x18) = *(const s32*)(mr + 0x1C);
        *(s32*)(m + 0x1C) = *(const s32*)(mr + 0x20);
        MonsterSetNameChars(m, (const u16*)(b + 0x24 + i * 0x30), *(const u16*)(mr + 0x44));
    }
    *(s32*)(gSaveSystem + 0x10E8) = *(s32*)(b + 0x10);
    s32 sel = (s8)snap[0x314];
    s32 monsters = *(s32*)(b + 0x10);
    if (monsters > sel && sel > 0) {
        *(s32*)(gSaveSystem + 0x114) = *(s32*)(gSaveSystem + 0xA30 + sel * 4);
    } else if (monsters == 0) {
        *(s32*)(gSaveSystem + 0x114) = 0;
    } else {
        *(s32*)(gSaveSystem + 0x114) = *(s32*)(gSaveSystem + 0xA30);
    }
    for (s32 i = 0; i < 0x69; i++) {
        if (i < 0x2D) LabAddMaterial(gSaveSystem + 0xA30, i, 0, b[0x51C + i], FALSE);
        else          LabAddMaterial(gSaveSystem + 0xA30, i - 0x2D, 1, b[0x51C + i], FALSE);
    }
    *(s32*)(gSaveSystem + 0x10F0) = *(s32*)(b + 0x18);
    SaveRestoreActiveQuest(gSaveSystem, *(s32*)(snap + 0x80), *(s32*)(snap + 0x88));
}
}

extern u8           lbl_8040D4C0[];              // 0x8040D4C0 (OSSemaphore)

extern u8           lbl_8040D4D8[];              // 0x8040D4D8 (OSSemaphore)

extern "C" {
f32    __cvt_ull_flt(u64 v);                            // 0x8032FA98 (u64 -> float)

u64    TimeStamp_ElapsedMicros(u8* timer);                          // 0x801425DC (64-bit timer read)

extern u8   gPlayTimeTimer[];                             // 0x805FB768 (timer object)

extern f32  lbl_805F97F0;                               // 0x805F97F0 (float scale)

extern f32  lbl_805F95E0;                               // 0x805F95E0

extern f32  gFrameTime;

extern f32  gEventMgrTimeStep;

extern f32  lbl_805FB920;

extern f32  lbl_805FB924;

extern s32  gPlayTimeHi;                               // timer high word

extern u32  gPlayTimeLo;                               // timer low word

extern u8   lbl_805FB930;                               // timer-averaging flag

extern f32  lbl_80600088;                               // 1000000.0f

extern f32  lbl_80600090;                               // lower clamp

extern f32  lbl_8060008C;                               // upper clamp (0.125f)

s32    VideoGetHeight(RendVideo* video);                             // 0x8015DE50

s32    VideoGetWidth(RendVideo* video);                              // 0x8015DE48

// GX / display list
void   Rend_NextDisplayList(void);                                            // 0x8014DE68

void   fn_8014E3EC(s32 n);                                           // 0x8014E3EC

void   Fog_Disable(void);                                            // 0x801514F0

void    fn_80151644(s32 a, s32 b, u8* quad);                          // 0x80151644

void   fn_80154290(void);                                           // 0x80154290

void   ShadowDepthTest_Disable(void);                                            // 0x801542DC

void   fn_80154974(void);                                            // 0x80154974

void   Rend_LoadIdentityMatrix(void);                                            // 0x80155D70

void   Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);        // 0x801566E8

s32    DisplayList_BytesWritten(void* p);                                         // 0x8015BA30

extern u8  gGXShadowFlags;            // 0x805FB50C (GX shadow flags byte)

extern s32 gGXShadowWord;            // 0x805FB514 (GX shadow word)
}

extern const char lbl_80386E80[];     // 0x80386E80 (string appended to the buffer)

extern "C" {
s32  fn_80266944(u8* path, s32* out);                            // 0x80266944 (return used as status)

char* strcat(char* d, const char* s);

void* TextureLoadShared(const char* name);                                    // 0x80109330
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// One XF/CP load (opcode 0x10, two halfwords, one data word).
static void GxXfWrite(u16 count, u16 addr, u32 value) {
    GXWGFifo._u8  = 0x10;
    GXWGFifo._u16 = count;
    GXWGFifo._u16 = addr;
    GXWGFifo._u32 = value;
}

static inline s32 ClampByte(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

extern "C" {
// 0x80011C90
// Draws one fullscreen textured quad: sets up the GX state, programs the BP registers for texture
// `tex` (or switches the texture stage off when NULL), reserves 0x60 bytes in the display list for
// the four vertices (corners -1..1, aspect-ratio U), and submits them.
void DrawFullscreenTexture(void* tex) {
    f32 col[4];

    ShadowDepthTest_Disable();
    Rend_LoadIdentityMatrix();
    fn_80154974();
    Rend_SetOrthoProjection(-1.0f, 1.0f, 1.0f, -1.0f, 0.0f, -1.0f);
    col[0] = 1.0f;
    col[1] = 1.0f;
    col[2] = 1.0f;
    col[3] = 1.0f;
    if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x1107 > gFrameBudget) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94);
    }
    if (gGXShadowFlags & 1) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & 0xFE;
        if (old & 2) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(1);
            GxXfWrite(0, 0x103F, 1);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x100E, 0x442);
            GxXfWrite(0, 0x1010, 0x442);
            GxBpWrite(0x28380040);
            GxBpWrite(0xC008F8AF);
            GxBpWrite(0xC108F2F0);
        } else {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x100E, 0x442);
            GxXfWrite(0, 0x1010, 0x442);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008FFFA);
            GxBpWrite(0xC108FFD0);
        }
    }
    // Constant color register (XF 0x100C) from the 0..1 color, clamped to bytes.
    s32 r = ClampByte((s32)(255.0f * col[0]));
    s32 g = ClampByte((s32)(255.0f * col[1]));
    s32 b = ClampByte((s32)(255.0f * col[2]));
    s32 a = ClampByte((s32)(255.0f * col[3]));
    GxXfWrite(0, 0x100C, (u32)((r << 24) | (g << 16) | (b << 8) | a));
    if (gGXShadowFlags & 4) {
        gGXShadowFlags = gGXShadowFlags & ~4;
        s32 v = gGXShadowWord | 0x40;
        gGXShadowWord = v;
        GxBpWrite((u32)v | 0x43000000u);
        GxBpWrite(0xF33F0000);
    }
    Fog_Disable();
    gGXShadowFlags = gGXShadowFlags & ~8;
    GxBpWrite(0xFE00C000);
    GxBpWrite(0);
    GxBpWrite(0xFE000001);
    GxBpWrite(0x41000000);
    fn_80154290();
    if (tex != NULL) {
        if (!(gGXShadowFlags & 2)) {
            u8 flags = gGXShadowFlags | 2;
            gGXShadowFlags = flags;
            if (flags & 1) {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0, 0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0x400);
                GxXfWrite(0, 0x1010, 0x441);
                GxBpWrite(0x283C0000);
                GxBpWrite(0xC008F2A4);
                GxBpWrite(0xC108E6F0);
                GxBpWrite(0xC208F80F);
                GxBpWrite(0xC308F070);
            } else {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0, 0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0);
                GxXfWrite(0, 0x100E, 0x442);
                GxXfWrite(0, 0x1010, 0x442);
                GxBpWrite(0x28380040);
                GxBpWrite(0xC008F8AF);
                GxBpWrite(0xC108F2F0);
            }
        }
    } else if (gGXShadowFlags & 2) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & ~2;
        if (old & 1) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x1010, 0x441);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008F2A4);
            GxBpWrite(0xC108E6F0);
        } else {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x100E, 0x442);
            GxXfWrite(0, 0x1010, 0x442);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008FFFA);
            GxBpWrite(0xC108FFD0);
        }
    }
    if (sRendDLBytesLeft < 0x60) {
        fn_8014E3EC(0x60);
    }
    s32 cap = sRendDLCapacity;
    s32 left = sRendDLBytesLeft;
    u8* base = sRendDLCursor;
    sRendDLCapacity = cap + 0x60;
    u8* p = base + cap;
    sRendDLBytesLeft = left - 0x60;

    // Vertex 0: u, v, color, x, y, z
    *(f32*)(p + 0x0)  = 0.0f;
    *(f32*)(p + 0x4)  = 1.0f;
    *(u32*)(p + 0x8)  = 0xFFFFFFFFu;
    *(f32*)(p + 0xC)  = -1.0f;
    *(f32*)(p + 0x10) = 1.0f;
    *(f32*)(p + 0x14) = -1.0f;
    // Vertex 1
    s32 h = VideoGetHeight(&gVideo);
    s32 ratio = VideoGetWidth(&gVideo) / h;
    *(f32*)(p + 0x18) = (f32)ratio;
    *(f32*)(p + 0x1C) = 1.0f;
    *(u32*)(p + 0x20) = 0xFFFFFFFFu;
    *(f32*)(p + 0x24) = 1.0f;
    *(f32*)(p + 0x28) = 1.0f;
    *(f32*)(p + 0x2C) = -1.0f;
    // Vertex 2
    *(f32*)(p + 0x30) = 0.0f;
    *(f32*)(p + 0x34) = 0.0f;
    *(u32*)(p + 0x38) = 0xFFFFFFFFu;
    *(f32*)(p + 0x3C) = -1.0f;
    *(f32*)(p + 0x40) = -1.0f;
    *(f32*)(p + 0x44) = -1.0f;
    // Vertex 3
    s32 h2 = VideoGetHeight(&gVideo);
    s32 ratio2 = VideoGetWidth(&gVideo) / h2;
    *(f32*)(p + 0x48) = (f32)ratio2;
    *(f32*)(p + 0x4C) = 0.0f;
    *(u32*)(p + 0x50) = 0xFFFFFFFFu;
    *(f32*)(p + 0x54) = 1.0f;
    *(f32*)(p + 0x58) = -1.0f;
    *(f32*)(p + 0x5C) = -1.0f;
    fn_80151644(0x98, 4, p);
}
}

// 0x80051EFC
extern "C" u8* fn_80051EFC(void) { return fn_8022E3DC(gSaveSystem); }

extern "C" {
// 0x80150DEC
// Finishes the display list being recorded (flush, submit or defer), advances to the next
// display-list slot and starts recording into it.
// (The original passes the render-thread object &gRendThreadState as a hidden first argument to the
// Rend* thread calls; the repo's prototypes drop it.)
void fn_80150DEC(void) {
    if (gViewportCount == 0) {
        return;
    }
    RendDLEnd((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    s32 unflushed = 0x24000 - gFrameBudget;
    if (unflushed != 0) {
        fn_80142ED0(RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94)) + gFrameBudget, unflushed);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount += 1;
    } else {
        RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14), sRendKeepDLs == 0);
    }
    gViewportCount = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    gFrameBudget = 0;
    sRendDLBytesLeft = 0;
    if (sRendKeepDLs != 0) {
        sRendKeptDLCount += 1;
    }
    gViewportIndex = gViewportIndex + 1;
    if (gViewportIndex >= 0x11) {
        gViewportIndex = 0;
    }
    if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
        RendThreadSync();
        while (sRendDeferCount > 0) {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendDeferHead * 0x14), sRendKeepDLs == 0);
            sRendDeferHead = sRendDeferHead + 1;
            if (sRendDeferHead >= 0x11) {
                sRendDeferHead = 0;
            }
            sRendDeferCount = sRendDeferCount - 1;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
    RendWaitFreeDL();
    RendDLBegin((RendDL*)(sRendDLs + gViewportIndex * 0x94), (RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14));
    gViewportCount = 1;
    sRendDLCapacity = 0x24000;
    gFrameBudget = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    sRendDLBalance -= 1;
}

// 0x8015EA40
// Blocks until the render command queue semaphore is full again (0x40 free slots).
void fn_8015EA40(void* unused) {
    (void)unused;
    while (OSGetSemaphoreCount((OSSemaphore*)lbl_8040D4C0) < 0x40) OSWaitSemaphore((OSSemaphore*)lbl_8040D4D8);
}

// 0x801F0564
// Per-frame timer update: measures the 64-bit timer delta since the previous call,
// converts it to a clamped float interval (lbl_805FB920, max 0.125) and refreshes the
// smoothed values gEventMgrTimeStep/918 (when lbl_805FB930 is 0) and lbl_805F95E0.
void PlayTimeStopwatch_Update(void) {
    u64 now = TimeStamp_ElapsedMicros(gPlayTimeTimer);
    u64 old = ((u64)(u32)gPlayTimeHi << 32) | (u64)gPlayTimeLo;
    u64 delta = now - old;
    u64 stamp = TimeStamp_ElapsedMicros(gPlayTimeTimer);
    gPlayTimeHi = (s32)(stamp >> 32);
    gPlayTimeLo = (u32)stamp;
    lbl_805FB920 = (__cvt_ull_flt(delta) * lbl_805F97F0) / lbl_80600088;
    f32 rate = (lbl_805F97F0 * __cvt_ull_flt(TimeStamp_ElapsedMicros(gPlayTimeTimer))) / lbl_80600088;
    lbl_805FB924 = rate;
    if (lbl_805FB920 < lbl_80600090) {
        lbl_805FB920 = lbl_8060008C;
    }
    if (lbl_805FB920 > lbl_8060008C) {
        lbl_805FB920 = lbl_8060008C;
    }
    if (lbl_805FB930 == 0) {
        gEventMgrTimeStep = rate * lbl_805F97F0;
        gFrameTime = lbl_805FB920 * lbl_805F97F0;
    }
    lbl_805F95E0 = gFrameTime;
}

// 0x80206DA4
// Builds a 64-byte path buffer with NANDGetHomeDir, appends lbl_80386E80 and checks it with fn_80266944.
// Returns 1 when that check reports success (status 0), 0 otherwise.
s32 SaveManager_CheckBannerFile(void) {
    u32 buf[16] = {0};
    s32 sp8;

    if (NANDGetHomeDir((u8*)buf) != 0) {
        return 0;
    }
    strcat((char*)buf, lbl_80386E80);
    return fn_80266944((u8*)buf, &sp8) == 0;
}

// Looks up a cached texture entry by name. If the entry matches the requested
// size, format and dimensions, copies its data into dst. Drops one reference and
// releases the entry when the count reaches zero. dst is cleared first.
// 0x80206E40
void fn_80206E40(const char* name, u8* dst, s32 w, s32 h, s32 size, s32 fmt) {
    u8* ent;
    s32 refs;

    if (dst == NULL) {
        return;
    }
    memset(dst, 0, (u32)size);
    ent = (u8*)TextureLoadShared(name);
    if (ent != NULL) {
        u8* p = ent + 4;
        if (p != NULL && *(u32*)(p + 0x14) == (u32)size && w == (s32)*(u16*)(p + 0x4) &&
            h == (s32)*(u16*)(p + 0x6) && fmt == (s32)*(u8*)(p + 0x9)) {
            memcpy(dst, *(void**)(p + 0x18), (u32)size);
        }
        refs = *(s32*)(ent + 0x24) - 1;
        *(s32*)(ent + 0x24) = refs;
        if (refs == 0) {
            TextureRelease(ent);
        }
    }
}
}

// 0x802285FC
extern "C" s32 fn_802285FC(u8* a3) {
    return *(s32*)(a3 + 0xA00);
}

// 0x8022CD2C
extern "C" s32 fn_8022CD2C(u8* a3) {
    return *(s32*)(a3 + 0x9FC);
}

// 0x8022DE84
extern "C" s32 fn_8022DE84(u8* a3) {
    return *(s32*)(a3 + 0x9D0);
}
