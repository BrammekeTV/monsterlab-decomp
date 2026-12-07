#include "types.h"

struct StringTable;
struct GameDb;
struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
void CatchMinigame_UpdatePointer(void* g);
void CatchMinigame_UpdateBase(void* g, f32 dt);
s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);
void ScopedLockCtor(ScopedLock* l);
void ScopedLockDtor(ScopedLock* l, s32 flags);

s32 TextIdFromHash(u32 hash);

void Challenge_LatchCountdown(void* a0);
void BugCatching_UpdateTargets(u8* p, f32 v);
void BugCatchHand_Update(u8* p, f32 dt);   // 0x8002B94C, result unused here

void fn_8004B938(u8* chr);
void Entity_Enemy_Activate(u8* a0, s32 a1);  // 0x8005DB64, tail-calls CharacterBase_Activate (not decompiled)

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

extern f64 lbl_805FCA48;
extern f32 lbl_805FCA58;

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

// 0x80028974
// Per-frame update of the catch minigame: updates the base and pointer state, arms the
// almost-caught flag when the ratio of +0xB4 / +0xCC drops below one half at stage 10,
// then updates the timer-driven part while the object at +0xAC is not active.
void BugCatching_Update(u8* arg0, f32 farg0) {
    CatchMinigame_UpdatePointer(arg0);
    CatchMinigame_UpdateBase(arg0, farg0);
    if (*(u8*)(arg0 + 0xFC) == 0 && (s32)*(f32*)(arg0 + 0x6C) == 10) {
        f32 ratio = (f32)*(s32*)(arg0 + 0xB4) / (f32)*(s32*)(arg0 + 0xCC);
        if (ratio < lbl_805FCA48) {
            *(u8*)(arg0 + 0xFC) = 1;
            Challenge_LatchCountdown(arg0);
        }
    }
    *(s32*)(arg0 + 0x120) = 1;
    if (*(u8*)(arg0 + 0xAC) == 0) {
        BugCatchHand_Update(*(u8**)(arg0 + 0xA0), farg0);
        if (*(u8*)(arg0 + 0xFD) != 0) {
            *(u8*)(arg0 + 0xFD) = 0;
            *(f32*)(arg0 + 0x100) = lbl_805FCA58;
        }
    }
    BugCatching_UpdateTargets(arg0, farg0);
}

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

// 0x8004CB1C
// Updates the five attached child objects (slots at +0xC50): each one that is not flagged
// gets its 0x30 hook run, then the arg1 callback under a scoped lock. Afterwards, if the
// owner flag at +0xC87 is set, the two dirty bits are cleared, then the owner is refreshed.
void Character_Activate(u8* arg0, s32 arg1) {
    Entity_Enemy_Activate(arg0, arg1);
    for (s32 i = 0; i < 5; i++) {
        u8* obj = *(u8**)(arg0 + 0xC50 + i * 4);
        if (obj != NULL) {
            u8* hdr = *(u8**)(obj + 0x4);
            if (!(*(s32*)(hdr + 0x20) & 0x200000) && !(*(s32*)(obj + 0xB8) & 1)) {
                (*(void (**)(void*, s32, s32))(*(u8**)obj + 0x30))(obj, 0, 0);
            }
            u8* cur = *(u8**)(arg0 + 0xC50 + i * 4);
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(void (**)(void*, s32))(*(u8**)cur + 0x14))(cur, arg1);
            ScopedLockDtor(&lock, -1);
        }
    }
    if (*(u8*)(arg0 + 0xC87) != 0) {
        if ((*(u8* (**)(void*))(*(u8**)arg0 + 0xC))(arg0) != NULL) {
            u8* p = (*(u8* (**)(void*))(*(u8**)arg0 + 0xC))(arg0);
            *(s32*)(p + 0x8) &= ~2;
        }
        u8* hdr = *(u8**)(arg0 + 0x4);
        *(s32*)(hdr + 0x20) &= ~2;
    }
    fn_8004B938(arg0);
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
