#include "types.h"
#include "game/fp_convert.h"
#include "engine/rend.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* UIWidgetFindChild(void* widget, u32 hash);                  // 0x80199AEC

void* ScreenSetsCurrent(void* sets);                              // 0x8018D1E4

void* ScreenSetFindWidget(void* set, u32 hash);                   // 0x80198E34

void  FriendListHideFloaty(s32 a);

void  FriendList_RefreshSlots(void);                                          // 0x8013AFF0

s32   DWC_GetFriendNum(u8* p, s32 n);                                  // 0x802E64A0

void  OSLockMutex(u8* p);                                         // 0x8023A5B0

void  OSUnlockMutex(u8* p);                                         // 0x8023A68C

int   strcmp(const char* a, const char* b);

extern u32 gFriendDisplayOrder[];         // 0x803F0E30 (friend display order, 64 entries)

extern u32  gFriendSlotFlags[];         // 0x803F0F30 (per-friend flags/sort keys)

extern u8   gConnectionLock[];         // 0x80556AB0 (lock)

extern u8   gNetPlayerData[];         // 0x80556E80 (friend records, 0x20 bytes each from +0x340)

extern s32  gFriendListSortMode;           // 0x805F9028 (friend list sort mode)

extern s32  gFriendListIndex;           // 0x805FB35C

extern s32  gConnectionNesting;           // 0x805FBB48 (lock depth)
}

extern "C++" void* gScreenSets;      // 0x805FB654

typedef s32 (*WidgetVFn)(u8* w, s32 a);

extern "C" {
u32   AlertGetLastError(void);                                       // 0x80140B58

void  MatchupSetReady(BOOL ready);                                   // 0x8013F2A4

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70

int   SysSprintf(char* buf, const char* fmt, ...);                   // 0x80142EFC

void  UISetText(void* el, const char* text, s32 a);                  // 0x8019EFC8

void  SliderReadTopAndBottom(u8* p, u32 a, u32 b);                              // 0x80116D40

void  fn_80116E54(u8* p, s32 a, s32 b);                              // 0x80116E54 (return value unused here)

void  fn_80116EF0(u8* p, s32 a);                                     // 0x80116EF0

void  fn_8013F394(s32 a);                                            // 0x8013F394

void  NetError_ClearState(void);                                             // 0x80142470

void* MemAllocCounted(s32 n);                                            // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                          // 0x80209814

s32   DWC_CheckFriendKey(u8* rec, u64 code);                                // 0x802FA5BC

u64   DWC_CreateFriendKey(u8* rec);                                          // 0x802FB094 (own friend code)

s32   fn_8033861C(const char* s, const char* fmt, ...);              // 0x8033861C (sscanf)

extern u8   gFriendCodeDigits[];         // 0x803F0CE0 (typed digits, NUL terminated)

extern u8   gFriendCodeDashedText[];         // 0x803F0CF0 (typed digits with dashes, NUL terminated)

extern u8   lbl_803F103C[];         // 0x803F103C (global object)

extern u8   lbl_803F2298[];         // 0x803F2298 (own friend code, dashed)

extern s32  gQuitToMainMenuRequested;           // 0x805FAE8C

extern s32  gFriendCodeDigitCount;           // 0x805FB338 (typed digit count)

extern s32  gFriendCodeTextLength;           // 0x805FB33C (typed text length incl. dashes)

extern u8   gFriendCodeVerified;           // 0x805FB340 (friend code verified)

extern s32  gVerifiedFriendCodeHi;           // 0x805FB348 (verified code, high word)

extern s32  gVerifiedFriendCodeLo;           // 0x805FB34C (verified code, low word)

extern s32  gFriendListScrollActive;           // 0x805FB350 (scroll active)

extern s32  gFriendListScrollOffset;           // 0x805FB360 (list scroll offset)

extern s32  lbl_805FB364;           // 0x805FB364

extern s32  gMatchupRequestPending;           // 0x805FB378

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

extern f32  gFriendCodeSavedCursorX;           // 0x805F9010 (saved cursor position x)

extern f32  gFriendCodeSavedCursorY;           // 0x805F9014 (saved cursor position y)

extern f32  gFriendCodeSavedCursorZ;           // 0x805F9018 (saved cursor position z)

extern char gFriendCodeEmptyText[];         // 0x805F901C (empty text)
}

typedef void (*ObjIntFn)(u8*, s32);

static const u32 kWidgetCodeEntry = 0x7D12C9EEu;   // friend code entry screen

static const u32 kWidgetCodeText  = 0x6C2E9B73u;   // typed text element

static const u32 kWidgetCursor    = 0x924D5809u;   // cursor element

extern "C" {
void FriendListSort(BOOL a0);  // 0x8013B53C

// Number of valid friend records (counted under the friend-list lock).
static s32 FriendListCount(void) {
    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;
    s32 n = DWC_GetFriendNum(gNetPlayerData + 0x40, 0x40);
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
    return n;
}
}

// Friend record layout inside the player data block: 64 entries of 0xC bytes at +0x40 (codes),
// 64 entries of 0x20 bytes at +0x340 (name at +0, code hi/lo at +0x10/+0x14, flags at +0x1C).
static inline u64 ReadCode(const u8* e) {
    return ((u64)*(const u32*)(e + 0x350 - 0x340) << 32) | *(const u32*)(e + 0x354 - 0x340);
}

extern "C" {
// 0x801399EC
// Friend code entry screen init (skipped when the last alert is the 0x89CE136A one): clears the
// typed code, remembers the cursor element position once, clears the text.
void FriendCodeInputInit(void) {
    if (AlertGetLastError() == 0x89CE136Au) return;

    gFriendCodeDigitCount = 0;
    gFriendCodeDigits[0] = 0;
    gFriendCodeTextLength = 0;
    gFriendCodeDashedText[0] = 0;
    gFriendCodeVerified = 0;
    gVerifiedFriendCodeLo = 0;
    gVerifiedFriendCodeHi = 0;

    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* w = ScreenSetFindWidget(set, kWidgetCodeEntry);
        if (w != NULL) {
            if (gFriendCodeSavedCursorX == -1.0f && gFriendCodeSavedCursorY == -1.0f && gFriendCodeSavedCursorZ == -1.0f) {
                u8* cursor = (u8*)UIWidgetFindChild(w, kWidgetCursor);
                if (cursor != NULL) {
                    gFriendCodeSavedCursorX = *(f32*)(cursor + 0x68);
                    gFriendCodeSavedCursorY = *(f32*)(cursor + 0x6C);
                    gFriendCodeSavedCursorZ = *(f32*)(cursor + 0x70);
                }
            }
            void* text = UIWidgetFindChild(w, kWidgetCodeText);
            if (text != NULL) {
                UISetText(text, gFriendCodeEmptyText, 1);
            }
        }
    }
    fn_8013F394(1);
    MatchupSetReady(FALSE);
    SetMPSection(0x89CE136Au);
    SetHitBoxes(TRUE);
}

// 0x80139B10
// Friend code entry keypad: key 10 deletes the last digit, keys 0..9 append a digit (max 12,
// dash after the 4th and 8th). The text element is refreshed afterwards.
void FriendCodeInputClickedKey(BOOL a0) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xCA084594u, 0, 0, 0, 0, 0);

    if ((u32)a0 == 10) {
        // Backspace
        if (gFriendCodeDigitCount != 0) {
            s32 pos = gFriendCodeTextLength;
            s32 count = gFriendCodeDigitCount - 1;
            gFriendCodeDigitCount = count;
            gFriendCodeDigits[count] = 0;
            if (gFriendCodeDashedText[pos - 1] == '-') {
                pos -= 1;
                gFriendCodeDashedText[pos] = 0;
            }
            gFriendCodeTextLength = pos - 1;
            gFriendCodeDashedText[pos - 1] = 0;
        }
    } else if ((u32)a0 <= 9) {
        if ((u32)gFriendCodeDigitCount < 12u) {
            u8 digit = (u8)"0123456789"[a0];
            s32 n = gFriendCodeDigitCount;
            s32 pos = gFriendCodeTextLength;
            gFriendCodeDigits[n] = digit;
            gFriendCodeDigitCount = n + 1;
            gFriendCodeDigits[n + 1] = 0;
            gFriendCodeDashedText[pos] = digit;
            pos += 1;
            gFriendCodeTextLength = pos;
            if (n + 1 == 4 || n + 1 == 8) {
                gFriendCodeDashedText[pos] = '-';
                pos += 1;
                gFriendCodeTextLength = pos;
            }
            gFriendCodeDashedText[pos] = 0;
        }
    } else {
        return;
    }

    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* w = ScreenSetFindWidget(set, kWidgetCodeEntry);
        if (w != NULL) {
            void* text = UIWidgetFindChild(w, kWidgetCodeText);
            if (text != NULL) {
                UISetText(text, (const char*)gFriendCodeDashedText, 1);
            }
        }
    }
}

// 0x80139CC4
// Friend code entry per-frame update: shows the cursor element and, when digits are typed,
// moves it (x) to the right end of the text element (text world position + 2.0).
void FriendCodeInputUpdate(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* w = (u8*)ScreenSetFindWidget(set, kWidgetCodeEntry);
    if (w == NULL) return;
    u8* text = (u8*)UIWidgetFindChild(w, kWidgetCodeText);
    u8* cursor = (u8*)UIWidgetFindChild(w, kWidgetCursor);
    if (cursor == NULL) return;
    if (text == NULL) return;

    (*(ObjIntFn*)(*(u8**)(cursor + 0x138) + 0x2C))(cursor, 2);

    if (strlen((const char*)gFriendCodeDashedText) == 0) {
        *(f32*)(cursor + 0x68) = gFriendCodeSavedCursorX;
        *(f32*)(cursor + 0x6C) = gFriendCodeSavedCursorY;
        *(f32*)(cursor + 0x70) = gFriendCodeSavedCursorZ;
        return;
    }

    // Transform the text element's local point (+0x1D4..) by its matrix (+0x17C..+0x1A8);
    // only x is used (the y/z results go to unused locals in the original).
    f32 x = *(f32*)(text + 0x1D4);
    f32 y = *(f32*)(text + 0x1D8);
    f32 z = *(f32*)(text + 0x1DC);
    f32 wx = *(f32*)(text + 0x1A0) + ((*(f32*)(text + 0x194) * z) + ((*(f32*)(text + 0x17C) * x) + (*(f32*)(text + 0x188) * y)));
    *(f32*)(cursor + 0x68) = 2.0f + wx;
    *(f32*)(cursor + 0x6C) = gFriendCodeSavedCursorY;
    *(f32*)(cursor + 0x70) = gFriendCodeSavedCursorZ;
}

// 0x80139E54
// Friend code entry confirm: needs 12 digits. Own code or a code already rejected by the lib
// signals 0x94B1685F; a code already in the friends list signals 0xF719853A; otherwise the
// code is stored as the verified one and 0xD919921E is signalled.
void FriendCodeInputVerify(void) {
    if ((u32)gFriendCodeDigitCount != 12u) {
        GameFlowSignal((s32)0x94B1685Fu, 0, 0);
        return;
    }
    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;

    u64 code;
    fn_8033861C((const char*)gFriendCodeDigits, "%012llu", &code);

    if (code == DWC_CreateFriendKey(gNetPlayerData) || DWC_CheckFriendKey(gNetPlayerData, code) == 0) {
        GameFlowSignal((s32)0x94B1685Fu, 0, 0);
    } else {
        for (s32 i = 0; i < 64; i++) {
            if (ReadCode(gNetPlayerData + i * 0x20 + 0x340) == code) {
                GameFlowSignal((s32)0xF719853Au, 0, 0);
                OSUnlockMutex(gConnectionLock);
                gConnectionNesting -= 1;
                return;
            }
        }
        gFriendCodeVerified = 1;
        gVerifiedFriendCodeLo = (s32)(u32)code;
        gVerifiedFriendCodeHi = (s32)(u32)(code >> 32);
        GameFlowSignal((s32)0xD919921Eu, 0, 0);
    }
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
}

// 0x8013A910
// Fills the 64-entry flag table (indexed by slot) with 0x10.
void FriendListPreInit(void) {
    for (s32 i = 0; i < 64; i++) {
        gFriendSlotFlags[i] = 0x10;
    }
}

// 0x8013A9B0
// Friends list init (skipped when the last alert is 0xF5F0817A): resets list state, builds the
// player's own friend code as "XXXX-XXXX-XXXX", sets up the list scroller and sorts the list.
void FriendListInit(void) {
    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;
    if (AlertGetLastError() != 0xF5F0817Au) {
        gQuitToMainMenuRequested = 0;
        lbl_805FB364 = 1;
        gMatchupRequestPending = 0;
        gFriendListIndex = 0;
        gFriendListScrollOffset = 0;
        gFriendListScrollActive = 0;
        NetError_ClearState();

        char digits[16];
        SysSprintf(digits, "%012llu", DWC_CreateFriendKey(gNetPlayerData));
        u8* out = lbl_803F2298;
        for (s32 i = 0; i < 12; i++) {
            if (i % 4 == 0 && i != 0) *out++ = '-';
            *out++ = (u8)digits[i];
        }
        *out = 0;

        fn_8013F394(1);
        MatchupSetReady(FALSE);
        *(u32*)(lbl_803F103C + 0x18) = 0xC792EC44u;
        SliderReadTopAndBottom(lbl_803F103C, 0x0B0260DEu, 0x8891E387u);
        fn_80116E54(lbl_803F103C, 4, 0x40);
        fn_80116EF0(lbl_803F103C, gFriendListIndex);
        FriendListSort(gFriendListSortMode);
        SetMPSection(0xF5F0817Au);
        SetHitBoxes(TRUE);
    }
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
}

// 0x8013B53C
// Rebuilds the friend display order (all used records), sorts it by name (mode 0) or by key
// (mode 1) with a shrinking-gap bubble sort, then updates the sort toggle buttons and marks the
// four visible entries.
void FriendListSort(BOOL a0) {
    s32 i;
    s32 n = 0;
    s32 count;
    s32 gap;
    s32 swapped;
    gFriendListSortMode = a0;
    for (i = 0; i < 0x40; i++) {
        ((s32*)gFriendDisplayOrder)[i] = -1;
        if ((s8)gNetPlayerData[i * 0x20 + 0x340] != 0) ((s32*)gFriendDisplayOrder)[n++] = i;
    }
    swapped = 1;
    gap = FriendListCount();
    if (a0 == 0) {
        while (swapped != 0 || gap > 1) {
            s32* lo = ((s32*)gFriendDisplayOrder);
            gap = (gap + 1) / 2;
            s32* hi = ((s32*)gFriendDisplayOrder) + gap;
            swapped = 0;
            for (i = 0; i < FriendListCount() - gap; i++, lo++, hi++) {
                s32 x = *lo;
                s32 y = *hi;
                if (strcmp((const char*)(gNetPlayerData + y * 0x20 + 0x340),
                           (const char*)(gNetPlayerData + x * 0x20 + 0x340)) < 0) {
                    *hi = x;
                    swapped = 1;
                    *lo = y;
                }
            }
        }
    } else if (a0 == 1) {
        while (swapped != 0 || gap > 1) {
            s32* lo = ((s32*)gFriendDisplayOrder);
            gap = (gap + 1) / 2;
            s32* hi = ((s32*)gFriendDisplayOrder) + gap;
            swapped = 0;
            for (i = 0; i < FriendListCount() - gap; i++, lo++, hi++) {
                s32 y = *hi;
                s32 x = *lo;
                if (gFriendSlotFlags[y] < gFriendSlotFlags[x]) {
                    *hi = x;
                    swapped = 1;
                    *lo = y;
                }
            }
        }
    }
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0x9DE0B3FEu);
        if (w != NULL && UIWidgetFindChild(w, 0xAF03B431u) != NULL) {
            u8* byName = (u8*)UIWidgetFindChild(w, 0x365A0BEFu);
            u8* byKey = (u8*)UIWidgetFindChild(w, 0xC2F01FBFu);
            if (byName != NULL && byKey != NULL) {
                if (a0 == 0) {
                    (*(WidgetVFn*)(*(u8**)(byName + 0x138) + 0x2c))(byName, 2);
                    (*(WidgetVFn*)(*(u8**)(byKey + 0x138) + 0x30))(byKey, 2);
                } else {
                    (*(WidgetVFn*)(*(u8**)(byName + 0x138) + 0x30))(byName, 2);
                    (*(WidgetVFn*)(*(u8**)(byKey + 0x138) + 0x2c))(byKey, 2);
                }
            }
        }
    }
    FriendListHideFloaty(1);
    gFriendSlotFlags[((s32*)gFriendDisplayOrder)[gFriendListIndex]] |= 1;
    gFriendSlotFlags[((s32*)gFriendDisplayOrder)[gFriendListIndex + 1]] |= 1;
    gFriendSlotFlags[((s32*)gFriendDisplayOrder)[gFriendListIndex + 2]] |= 1;
    gFriendSlotFlags[((s32*)gFriendDisplayOrder)[gFriendListIndex + 3]] |= 1;
    FriendList_RefreshSlots();
}
}

#include <math.h>
#include <stdlib.h>
#include "revolution.h"

extern "C" {
extern u8   lbl_803F0D10[];
}

static const u32 kHashMenuHighlight = 0x6719867Eu;  // "ui_general_menu_highlight"

extern "C" void* EventPost(s32, void*);

// 0x80139B0C
void FriendCodeInputDeInit(void) {
}

extern "C" {
// 0x8013A004
// The verified friend code as one 64-bit value (the Wii returns the high word in r3, the low word in r4).
u64 FriendCodeInput_GetVerifiedCode(void) {
    return ((u64)(u32)gVerifiedFriendCodeHi << 32) | (u32)gVerifiedFriendCodeLo;
}

// 0x8013ADD8
// Steps the list index (gFriendListIndex) by dir (-1 / +1), clamped to 0..0x3C, and marks the four
// table entries at the new position as dirty; refreshes the UI when the index changed.
void FriendList_Scroll(s32 arg0) {
    u8* base = lbl_803F0D10;
    u32 old = (u32)gFriendListIndex;
    if (arg0 == -1) {
        if (old != 0) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(kHashMenuHighlight, 0, 0, 0, 0, 0);
            s32 idx = gFriendListIndex - 1;
            gFriendListIndex = idx;
            for (s32 k = 0; k < 4; k++) {
                s32 e = *(s32*)(base + 0x120 + (idx + k) * 4);
                *(u32*)(base + 0x220 + e * 4) |= 1;
            }
            FriendList_RefreshSlots();
        } else {
            gFriendListScrollActive = 0;
        }
    } else if (arg0 == 1) {
        if (old < 0x3C) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(kHashMenuHighlight, 0, 0, 0, 0, 0);
            s32 idx = gFriendListIndex + 1;
            gFriendListIndex = idx;
            for (s32 k = 0; k < 4; k++) {
                s32 e = *(s32*)(base + 0x120 + (idx + k) * 4);
                *(u32*)(base + 0x220 + e * 4) |= 1;
            }
            FriendList_RefreshSlots();
        } else {
            gFriendListScrollActive = 0;
        }
    }
    if ((u32)gFriendListIndex != old) fn_80116EF0(base + 0x32C, gFriendListIndex);
}
}

// 0x8013BC5C
void FriendsListSendAccept(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x38, 0);
}

#include "engine/math.h"
#include "game/part.h"

struct StringTable;

extern "C++" StringTable* gStringTable;       // 0x805FB910

extern "C" {
s32 DWC_IsBuddyFriendData(u8* rec);                                             // 0x802FA554

s32 DWC_IsValidFriendData(u8* rec);                                             // 0x802FABA4

extern u8 lbl_80375C48[];                    // 0x80375C48

extern const char gEmptyString[];            // 0x805F8200 (empty string)

extern const char lbl_805F9068[];            // 0x805F9068

void  GetFriendStatusString(s32 a, s32 b);                                     // 0x8013A0A4 (callback)

void  NetPlayerRecord_Clear(s32 a);                                            // 0x8013A654 (callback)

void  fn_8013A6F4(s32 a, s32 b);                                     // 0x8013A6F4 (callback)

BOOL  StatusFlags_Test(s32 flags);                                        // 0x801F56FC

void  StatusFlags_Clear(s32 flags);                                        // 0x801F5714

void  fn_802E65C0(u8* rec);                                          // 0x802E65C0 (clears a 12-byte friend record)

s32   fn_802E99C4(s32 a, void* cb1, s32 b, void* cb2, s32 c, void* cb3, s32 d);  // 0x802E99C4

extern s32  gInvitedFriendCodeHi;           // 0x805FB388 (invited code, high word)

extern s32  gInvitedFriendCodeLo;           // 0x805FB38C (invited code, low word)
}

extern "C" {
// 0x8013ABDC
// Deletes the selected friend: clears its record and name, saves the options, re-sorts the list
// and, when a pending invite (+0x800 flag) is no longer from any listed friend, cancels it.
void FriendListDelete(void) {
    OSLockMutex(gConnectionLock);
    u32 slot = gFriendDisplayOrder[gFriendListIndex + gFriendListScrollOffset];
    gConnectionNesting = gConnectionNesting + 1;

    u8* e = gNetPlayerData + slot * 0x20;
    *(u8*)(e + 0x340) = 0;
    *(u32*)(e + 0x354) = 0;
    *(u32*)(e + 0x350) = 0;
    *(u32*)(e + 0x35C) = 0;
    *(u32*)(e + 0x358) = 0;
    gFriendSlotFlags[slot] = 0;
    fn_802E65C0(gNetPlayerData + slot * 0xC + 0x40);
    SaveManager_SaveOptions();
    fn_802E99C4(0, (void*)fn_8013A6F4, 0, (void*)GetFriendStatusString, 0, (void*)NetPlayerRecord_Clear, 0);
    FriendListSort(gFriendListSortMode);
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;

    if (StatusFlags_Test(0x800) != 0) {
        u64 invited = ((u64)(u32)gInvitedFriendCodeHi << 32) | (u32)gInvitedFriendCodeLo;
        bool found = false;
        for (s32 i = 0; i < 64; i++) {
            u64 c = ReadCode(gNetPlayerData + i * 0x20 + 0x340);
            if (c != 0 && c == invited) {
                found = true;
                break;
            }
        }
        if (!found) {
            StatusFlags_Clear(0x800);
            gInvitedFriendCodeLo = 0;
            gInvitedFriendCodeHi = 0;
            MatchupCleanup();
        }
    }
    GameFlowSignal((s32)0x30B41BCAu, 0, 0);
}

// 0x8013AFF0
// Refreshes the four lab-select slot widgets: for each slot whose dirty flag is set, clears it
// and shows/hides the child widgets and texts according to the slot's save state.
void FriendList_RefreshSlots(void) {
    typedef void (*WidgetFn)(void*, s32);
    u8* set = *(u8**)((u8*)gScreenSets + 0x88);
    if (set == NULL) return;
    u8* page = (u8*)ScreenSetFindWidget(set, 0x9DE0B3FEu);
    if (page == NULL) return;
    for (s32 i = 0; i < 4; i++) {
        s32 slot = (s32)gFriendDisplayOrder[gFriendListIndex + i];
        u32 flags = gFriendSlotFlags[slot];
        if (!(flags & 1)) continue;
        gFriendSlotFlags[slot] = flags & ~1u;
        u8* w0 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x48 + i * 4));
        u8* w1 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x58 + i * 4));
        u8* w2 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x68 + i * 4));
        u8* w3 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x78 + i * 4));
        u8* w4 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x88 + i * 4));
        u8* w5 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xB8 + i * 4));
        u8* w6 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xC8 + i * 4));
        u8* w7 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x98 + i * 4));
        u8* w8 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xA8 + i * 4));
        if (!w0 || !w1 || !w2 || !w3 || !w4 || !w5 || !w6 || !w7 || !w8) continue;
        u8* rec = gNetPlayerData + slot * 0xC + 0x40;
        if (DWC_IsValidFriendData(rec) == 0) {
            (*(WidgetFn*)(*(u8**)(w3 + 0x138) + 0x30))(w3, 2);
            (*(WidgetFn*)(*(u8**)(w2 + 0x138) + 0x2C))(w2, 2);
            continue;
        }
        (*(WidgetFn*)(*(u8**)(w5 + 0x138) + 0x30))(w5, 2);
        (*(WidgetFn*)(*(u8**)(w4 + 0x138) + 0x30))(w4, 2);
        (*(WidgetFn*)(*(u8**)(w6 + 0x138) + 0x30))(w6, 2);
        (*(WidgetFn*)(*(u8**)(w8 + 0x138) + 0x30))(w8, 2);
        if (DWC_IsBuddyFriendData(rec) == 0) {
            UISetText(w0, (const char*)(gNetPlayerData + slot * 0x20 + 0x340), 1);
            UISetText(w1, lbl_805F9068, 1);
            u8* st = (u8*)gStringTable;
            const char* str;
            if (*(u8**)st != NULL && *(u32*)(st + 0xC) > 0x68Au) {
                str = *(const char**)(*(u8**)st + 0x1A28);
            } else {
                str = gEmptyString;
            }
            UISetText(w7, str, 1);
            (*(WidgetFn*)(*(u8**)(w8 + 0x138) + 0x2C))(w8, 2);
        } else {
            UISetText(w0, lbl_805F9068, 1);
            UISetText(w1, (const char*)(gNetPlayerData + slot * 0x20 + 0x340), 1);
            UISetText(w7, lbl_805F9068, 1);
            u32 f = gFriendSlotFlags[slot];
            if (f & 2) {
                (*(WidgetFn*)(*(u8**)(w4 + 0x138) + 0x2C))(w4, 2);
            } else if (f & 0x10) {
                (*(WidgetFn*)(*(u8**)(w5 + 0x138) + 0x2C))(w5, 2);
            } else if ((f & 4) || (f & 8)) {
                (*(WidgetFn*)(*(u8**)(w6 + 0x138) + 0x2C))(w6, 2);
            }
        }
        (*(WidgetFn*)(*(u8**)(w2 + 0x138) + 0x30))(w2, 2);
        (*(WidgetFn*)(*(u8**)(w3 + 0x138) + 0x2C))(w3, 2);
    }
}
}

// 0x8013B984
void FriendListDisableAutoScroll(void) {
    gFriendListScrollActive = 0;
}

extern "C" {
// 0x8013BCE8
// Script callback (type 0x2E): true when the selected list entry is a buddy.
ScriptValue FriendsListIsBuddy(void) {
    OSLockMutex(gConnectionLock);
    gConnectionNesting = gConnectionNesting + 1;
    u32 slot = gFriendDisplayOrder[gFriendListIndex + gFriendListScrollOffset];
    s32 buddy = DWC_IsBuddyFriendData(gNetPlayerData + slot * 0xC + 0x40) != 0;
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
    return (ScriptValue)buddy;
}
}
