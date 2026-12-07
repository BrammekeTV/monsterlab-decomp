#include "types.h"

struct StringTable;
struct GameDb;

extern "C" {

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);

s32 TextIdFromHash(u32 hash);

void* MemAllocCounted(s32 n);

void* AudioListeners_Reset(void* v);
s32 fn_8022E430(u8* a3);
s32 fn_8022E438(u8* a3);

extern "C++" GameDb* gGameDb;

extern "C++" StringTable* gStringTable;
extern "C++" StringTable* gStringTable2;

extern u8 lbl_805FAFE8[];

extern void* gVoiceSfxHandle;
extern u8 gSaveSystem[];
extern const char lbl_805F8748[];
extern const char gEmptyString[];
extern const char gStrNotFound[];
extern const char gStrNotFoundUpper[];

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if that
// returned something). Same helper as in small_801Dc.cpp.
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
}

}  // extern "C"

extern "C" {

// 0x80031F84
// Adds delta to the global progress counter (+0xD0), recomputes the clamped fraction (+0xB0 scaled
// by progress over +0x9C) into the object at +0xAC, pushes its position (+0xB4..+0xBC) there,
// calls its show slot, bumps the event counter and plays the chime.
void GemMiningAddProgress(s32 arg0) {
    u8* g = *(u8**)lbl_805FAFE8;
    *(s32*)(g + 0xD0) += arg0;
    f32 b0 = *(f32*)(g + 0xB0);
    f32 frac = (b0 * (f32)*(s32*)(g + 0xD0)) / (f32)*(s32*)(g + 0x9C);
    if (!(frac < b0)) frac = b0;
    *(f32*)(*(u8**)(g + 0xAC) + 0x74) = frac;
    f32 x = *(f32*)(g + 0xB4);
    f32 y = *(f32*)(g + 0xB8);
    f32 z = *(f32*)(g + 0xBC);
    u8* obj = *(u8**)(g + 0xAC);
    *(f32*)(obj + 0x68) = x;
    *(f32*)(obj + 0x6C) = y;
    *(f32*)(obj + 0x70) = z;
    obj = *(u8**)(g + 0xAC);
    (*(void (**)(void*, s32, f32, f32))(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A, y, x);
    *(s32*)(g + 0xE4) += 1;
    EnsureVoiceSfxHandle();
    PlaySound(0x11550A70u, 0, 0, 0, 0, 0);
}

// 0x80051F44
// Looks up the display string of the entry selected by fn_8022E438 in the game database
// (16-byte entries at table +0x4F00): text id from the entry hash, then the string table
// (high bit set = the second table). Falls back to a placeholder when nothing matches.
const char* TextVar_MerchantIngredientName(void) {
    const char* str = lbl_805F8748;
    s32 idx = fn_8022E438(*(u8**)gSaveSystem);
    if (idx != -1) {
        u8* table = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x4F00);
        u8* entry = table + idx * 0x10;
        u32 hash = *(u32*)(entry + 0x4);
        s32 id = TextIdFromHash(hash);
        if (id == -1) {
            str = gStrNotFound;
        } else if ((id & 0x80000000) && (u8*)gStringTable2 != NULL) {
            u8* st2 = (u8*)gStringTable2;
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
    s32 idx = fn_8022E430(*(u8**)gSaveSystem);
    if (idx != -1) {
        u8* table = *(u8**)(*(u8**)((u8*)gGameDb + 0xC) + 0x4F00);
        u8* entry = table + idx * 0x10;
        u32 hash = *(u32*)(entry + 0x4);
        s32 id = TextIdFromHash(hash);
        if (id == -1) {
            str = gStrNotFound;
        } else if ((id & 0x80000000) && (u8*)gStringTable2 != NULL) {
            u8* st2 = (u8*)gStringTable2;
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

}  // extern "C"
