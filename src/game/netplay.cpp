#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include "engine/math.h"
#include <math.h>
#include <string.h>
#include "game/node_ref.h"
#include <stddef.h>
#include "engine/rend.h"
#include "revolution.h"
#include "game/character.h"
#include "game/script_callbacks.h"
#include "port/port.h"
#include "engine/engine.h"
#include <stdlib.h>
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
f32 cosf(f32 x);                                                // 0x8033EC98 (MSL)

f32 sinf(f32 x);                                                // 0x8033F0A4 (MSL)

void* EventPost(s32 id, void* sender);

void FriendListSort(BOOL a0);

void MatchupCleanup(void);

void SetResponse(u32 a3);

u64 DWC_CreateFriendKey(u8* rec);                                    // own friend code

s32 DWC_GetFriendStatusData(u8* rec, void* code, u32* state);            // 0x802E63E4

s32 fn_802E9AB0(u8* p, s32 a, s32 b, s32 c, void* cb, s32 d, s32 e, s32 f);

void NetSession_Start(s32 a, s32 b);                              // matchup callback

void FriendList_RefreshSlots(void);

void OSLockMutex(u8* p);

void OSUnlockMutex(u8* p);

s32 Net_HasCurrentPacket(void);

void Net_PumpPackets(void);

s32 NetMatchTimer_IsRunning(void);

void NetMatchTimer_Stop(void);

void NetMatchTimer_Start(void);

extern u8 lbl_80375C48[];       // "Match Friend", "Match Anybody", "No idea!" at +0, +0x10, +0x20

extern u8 gNetLock[];       // connection lock object

extern u8 gNetPlayerData[];       // player data block

extern u32 gFriendSlotFlags[];      // per-slot state flags

extern u32 gAlertPlayerWord;

extern s32 gFriendListSortMode;

extern s32 gMatchupRequestPending;

extern s32 lbl_805FB97C;

extern const char gStrOffline[];   // "Offline"

extern const char gStrOnline[];   // "Online"

extern const char gStrPlaying[];   // "Playing"

extern const char gStrClient[];   // "Client"

extern const char gStrServer[];   // "Server"

extern void* gNetDriver;

extern s32 gNetActive;

extern s32 gNetEnabled;
}

typedef s32 (*MovieFn0)(void*);

struct MatchupStartArg {
    u8 slot;
    u8 pad[3];
    u32 state;
    u64 code;
};

extern u8           gWorldState[];               // 0x803E6D00 (first word: pointer to the world block)

extern u8           gSirLoader[];                   // 0x8048A8F0

extern void*        gScreenSets;                 // 0x805FB654

extern void*        gVoiceSfxHandle;                // 0x805FBBAC (voice SFX handle)

extern u8           gAsyncFileQueue[];              // 0x8048A8B4 (object checked by SirLoader_IsBusy)

extern s32          gCurrentScreenHash;                // 0x805F90D8

extern const u32    gAlertWidgetHashes[];              // 0x80375D80 (6 widget hashes)

extern "C" {
u8*    GetGlobalSettings(void);                                  // 0x801D2BF8

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70

void*  ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34

void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void   UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8

void*  UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

void   UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38

void   ZoneLog(void* loader, const char* fmt, ...);              // 0x801D7340

void   World_InitZoneSlot(u8* world, s32 slot, s32 a);                  // 0x801384B0

s32    ZoneSlot_Acquire(u8* world, s32 slot);                         // 0x80138250

void   AlertScreen_UpdateButtons(void* widget, s32 a);                         // 0x8013F45C

BOOL   ScreenSet_HasScreen(void* set, void* w);                          // 0x80198C34

u8*    fn_8019BF64(u8* widget, u32 hash);                        // 0x8019BF64

void*  MemAllocCounted(s32 n);                                       // 0x801D40E0

void   AsyncFile_PumpQueue(u8* obj, s32 a, f32 t);                       // 0x801E4918

void   SirLoader_Update(u8* obj, s32 a, f32 t);                       // 0x801E5C3C

BOOL   SirLoader_IsBusy(u8* p);                                       // 0x801E5E24

u8*    AudioListeners_Reset(u8* v);                                     // 0x80209814
}

typedef void (*UiVFn)(u8*, s32);

struct StringTable;

extern "C" {
void  UIPlayAnim(void* el, u32 anim);                                  // 0x8019BE40

extern "C++" StringTable* gStringTable;   // 0x805FB910

extern const char gEmptyString[];  // 0x805F8200 (empty string)
}

static const u32 kHashDeactivate = 0xF5A9CE6Cu;   // "deactivate"

static const u32 kHashConnecting = 0x42AFE7BCu;   // "connecting"

static const u32 kHashAttention = 0x4CE15F62u;    // "attention"

static const u32 kHashAlertSound = 0xB74304F3u;   // "ui_general_action_alert"

extern "C" {
extern s32  gConnectionFlags;                               // 0x805FB418 (connection flags)

extern s32 gPadChannelState[];                               // 0x80400FE0 (4-entry table)

void  CombatHud_SetLimbWidgetsFlag(s32 on);                                  // 0x800493A8

void  fn_8004947C(void);                                    // 0x8004947C

void  fn_80049494(void);                                    // 0x80049494

void  fn_80139FD0(s32 on);                                  // 0x80139FD0

void  FriendList_EnableHitBoxes(s32 on);                                  // 0x8013C444

void  Matchup_EnableHitBoxes(s32 on);                                  // 0x8013E264

void  fn_8013EADC(s32 on);                                  // 0x8013EADC

void  MatchupSetReady(BOOL ready);

void  Vec3Copy(Vec3* out, const Vec3* v);

void  Vec3Dot(f32* out, const Vec3* a, const Vec3* b);

BOOL  ScalarLess(const f32* a, const f32* b);

void  ScalarZero(f32* out);

void  Vec3CrossNormalized(Vec3* out, const Vec3* a, const Vec3* b);           // 0x8005A244 (cross)

BOOL  fn_80058BE8(const f32* a, const f32* b);                        // 0x80058BE8 (a < b)

void  fn_800636A0(void);                                              // 0x800636A0 (no-op scalar ctor)

void  Vec3NormalizeGetLength(Vec3* out, const Vec3* v, f32* len);                // 0x800676E0 (normalize, length out)

BOOL  fn_80142358(void);                                              // 0x80142358

void  ScalarAbs(u8* out, u8* in);                                   // 0x80144F78 (fabs)

BOOL  StatusFlags_Test(s32 flags);                                         // 0x801F56FC

void  StatusFlags_Clear(s32 flags);                                         // 0x801F5714

void  StatusFlags_Set(u32 button);                                        // 0x801F5724

s32   HomeButtonIcon_Show(f32 x, f32 y);                                      // 0x801FCA38

extern f32     sMatchupCountdown;        // 0x805FB410 (matchup countdown)

extern u8      sMatchupCountdownOn;        // 0x805FB414 (matchup ready flag)

extern s32     lbl_805FB42C;        // 0x805FB42C

extern u8      lbl_805FB43C;        // 0x805FB43C

extern f32     gFrameTime;        // 0x805FB918 (frame time step)

extern s32     gAudioOverride;        // 0x805FBA30 (home button icon state)

extern f32     gScreenWidthScale;        // 0x805FBA80

extern f32     lbl_806002D8;        // 0x806002D8
}

static const u32 kHashMultiplayerScreen = 0x8D7C9EE0u;  // "UI_MSA_Multiplayer"

static const u32 kHashWidget = 0x28DCC9E9u;             // widget on the multiplayer screen

extern "C" {
extern u32  gMersenneState[];         // 0x803F6890 (Mersenne Twister state, 624 words)

extern s32  gRandomIndex;           // 0x805F91D0 (MT index; 0x271 = uninitialised)

extern u32  gRandomMag01[];         // 0x805F91D8 (MT mag01 table {0, 0x9908B0DF})

extern s32  gRandomSeed;           // 0x805FB468 (MT seed, 0 = pick one)

void   Matchup_FreeMonsterEntries(void);                                                                      // 0x8013E2DC

s32    fn_80333424(const char* s, void* file);                       // 0x80333424 (fputs-like)

extern u8   gInput[];                // 0x803F22D8

extern const char gStrEndTest[];          // 0x80375E18 ("EndTest\n")

s32 DvdStream_Seek(u8* p, s32 mode, s32 val);                      // 0x80146DD8

void* UTF8ToUCS2String(const char* path, const char* mode);          // 0x80333D50 (fopen)

s32 fn_80334290(void* obj);                                     // 0x80334290

void fn_80334458(void* obj, s32 x, s32 y);                      // 0x80334458

char* fn_80338BC0(char* s, const char* sub);                    // 0x80338BC0 (strstr)

extern u8 lbl_805F91E0[];

extern const char lbl_805F91E8[];

s32     DVDOpen(char* path, u8* p);
}

extern void* gStringTable2;  // 0x805FB90C (C++ linkage)

extern "C" {
void* fn_8033AE04(u32* out);                    // 0x8033AE04

extern const char gStrNotFound[];               // 0x80354800 (string)

extern const char gStrNotFoundUpper[];               // 0x8035480C (string)

s32    UIElement_SetHitTestFlag(void* el, u32 flag);

extern s32 gQuitToMainMenuRequested;               // 0x805FAE8C

extern s32 gPendingResponseId;               // 0x805FB438 (pending response id)

extern s32 lbl_805FB978;               // 0x805FB978

extern u32  gCrc32Table[];                // 0x80347E68 (CRC32 table)

extern u8   lbl_803B4DD0[];                // 0x803B4DD0 (+0x38: locale block, +0xC: case-fold table)

void fn_8010A374(void);                                        // 0x8010A374

void DebugRecord_SetAllocHook(void (*cb)(void));                            // 0x802209D0

void fn_80220A1C(s32 a);                                       // 0x80220A1C

void DWC_ClearError(void);                                        // 0x802E4970

extern u8 gConnectionLock[];                // 0x80556AB0

extern s32 gConnectionNesting;                 // 0x805FBB48

extern s32 gWiiDriverThreadKeepRunning;                 // 0x805FBB6C

void  fn_8013A6F4(s32 a, s32 b);                                 // 0x8013A6F4 (callback)

s32   fn_802E99C4(s32 a, void* cb1, s32 b, void* cb2, s32 c, void* cb3, s32 d);  // 0x802E99C4

extern s32 gConnectionState;                // 0x805FB368

extern s32 gFriendsLoginSucceeded;                // 0x805FB36C

extern s32 gLoginResultHandled;                // 0x805FB37C

extern s32 gWiiDriverInitDone;                // 0x805FB380

extern s32 lbl_805FB384;                // 0x805FB384

extern s32 gWiiDriverThreadStarting;                // 0x805FBB64

void   fn_802E65C0(u8* rec);

s32      PadRegRead(u8* table, s32 idx);                        // 0x801478C8

extern u8* gPadRegTable;          // 0x805FB490 (current register table)

extern u8* gPadRegTableSpare;          // 0x805FB494 (spare register table)

extern f32 lbl_805FF084;          // 0x805FF084 (0.0f)

s32 ZoneSlot_Release(u8* world, s32 slot);                        // 0x80138380

extern u8  gCollectedTriangles[];   // 0x803EA0D0 (array of 0x48-byte collision shapes)

extern s32 gCollectedTriangleCount;     // 0x805FB330 (number of recorded shapes)

extern f32 lbl_805FEF68;     // 0x805FEF68 (1.0f)

extern s32 gLaggedFibonacciNextIndex[];          // 0x80376008 (random generator index table)

extern s32 lbl_80376084[];          // 0x80376084 (random generator index table)

f64         fn_8032F9E8(u32 hi, u32 lo);                          // 0x8032F9E8 (u64 to f64)

u32         NetError_IsActive(void);                              // 0x80142468

u32         IsMultiPlayer(void);                            // src/game/small_800Fc.cpp

extern u8* gSaveSystem;

void SaveManager_SaveData(void);  // 0x80123B78

void*  CharacterFind(s32 id);                                       // 0x800E876C

void*  ScreenSetFindElement(void* set, u32 hash);                   // 0x80198F18

s32    __cvt_fp2signed(s32 v);                                      // 0x80332ED0 (integer abs)

void   LimbRelease(u8* p);

void   CharacterSetLimb(u8* p, s32 idx, u8* elem);

void   CharacterSetMonster(u8* c, u8* monster);

void*  CharacterBuildFighter(void* c, s32 a, s32 b);

void   CharacterResolveLimbHandle(u8* p, s32 idx);

u8*    Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);

void*  LimbCreateSlot(u8* id, u8* part);

s32    UIEntity_SwapEntity(void* obj, void* data);

s32    Net_IsShutdownPending(void);                                           // 0x801F38F0

s32    NetMatchTimer_Tick(f32 dt);

void   Opponent_InitPartSlots(u8* dst, u8* src);

extern u8   gCombatPartZoneLoaded[];

extern u8   gMatchupRemoteMonster[];

extern u8   gMatchupMonsterPreset[];

extern s32  gCombatPartZonesRequested;

extern s32  gCombatPartZonesExpected;

extern u8   sMatchupRemoteReady;

extern u8*  sMatchupRemotePreview;

extern u8*  gMatchupRemoteCharacter;

extern void* lbl_805FB3D0;

extern s32  lbl_805FB3D4;

extern u8   gMatchupRemotePartsReceived;

extern u8   gCreaturePreviewActive;

extern s32  sMatchupRemoteDelay;

extern s32  lbl_805FB3EC;

extern s32  gNetErrorType;

extern u8   gNetErrorActive;

extern s32  gNetErrorCode;

extern s32  gNetErrorShown;

extern u8   gSpecialAlertBoxGone;
}

typedef s32 (*VSlotFn)(void* self, s32 arg);

extern "C" {
s32   Creatures_GetSelectedIndex(void);                                    // 0x801138F8

void  fn_8013E454(u8* mon);                                  // 0x8013E454

u8    PartGetTier(const PartInstance* p);

s8    PartGetQuality(const PartInstance* p);

extern s32 gSelectedMPMonster;

extern char gMonsterNameText[];

extern f32 gSelectedMonsterHealth;

extern f32 gMyMonsterEnergy;

extern f32 gMyMonsterAttack;

extern f32 gSelectedMonsterDefense;

void  __div2i(u32 nhi, u32 nlo, u32 dhi, u32 dlo);              // 0x8032F678 (64-bit divide, result unused here)

s32   GetRegion(void);                                            // 0x8001425C

void  MemFreeSmall(void* p);

void  operator_delete(void* p);

extern u8  lbl_8037617C[];

void  Pad_WpadConnectCallback(s32 a, s32 b);                                 // 0x80147990

void  PadReg_SwapTables(void);                                         // 0x80148228

void  fn_8027FF24(void);                                         // 0x8027FF24

void  WPADSetConnectCallback(s32 chan, void (*cb)(s32, s32));    // SDK call, no game address

extern s32   gFrameCallbackCount;                                       // 0x805FB458 (callback table count)

extern void* gFrameCallbacks[];                                     // 0x803F2830 (callback table)

extern u8    gPadStreamBuffer[];                                     // 0x80400240 (stream buffer)

extern f32   lbl_805FF080;                                       // 0x805FF080 (float constant)

extern f32   lbl_805FF088;                                       // 0x805FF088 (float scale)

void*  MemAllocSmall(u32 size);                                                 // 0x801D41CC

void*  fn_8032F028(void* mem, void* ctor, void* a, s32 size, s32 count);        // 0x8032F028

extern void* gWiiInputHistories;         // particle pool block pointer

void   PadRegWrite(u8* table, s32 idx, s32 val);                      // 0x8014792C

extern u8*     gPadRegUpdateList;               // 0x805F91F0 (register update list)

extern s32     gPadRegUpdateCount;               // 0x805F91F4 (register update count)
}

extern u8   lbl_805FB450[];

extern u8 lbl_80376138[];

extern "C" void SaveManager_SaveOptions(void);

extern u8 gInOverwriteScreen;
extern u8 gPartInfoRankAllowed;
extern u8 lbl_805FB41C;
extern u8 lbl_805FB41D;
extern u8 lbl_805FB238;
extern u8 gFaderInitialized;

extern "C" void fn_801F5814(s32);

extern f32 gInviteTimeLeft;

extern f32 lbl_805FEFF0;

void PauseSFX(u32 a3);  // 0x8020A69C

extern "C" s32 TestLog_OpenFile(u8*);

extern "C" {
void HideAlertBox(void);  // 0x80141EEC

int SysSprintf(char* buf, const char* fmt, ...);  // 0x80142EF8

void NetError_PollAndAlert(void);  // 0x8014210C

void SetHitBoxes(BOOL a0);  // 0x80140B9C

BOOL PadButtonPressedEdge(s32 button);  // 0x80147554

s32 FileStream_NormalizePath(u8* p, const char* path);  // 0x80146A7C

void WiiInputHistories_Alloc(s32 arg0, u8* arg1);  // 0x80148314
}

extern "C" void WiiInputHistory_Construct(u8* a3);  // 0x801483CC

extern "C" {
u8* WiiInputHistory_Delete(u8* obj, s32 del);  // 0x801483FC

static f32 WrapEuler(f32 v) {
    if (v > -0.0001f && v < 0.0001f) {
        v = 0.0f;
    } else if (v > 4.0f) {
        v = v - 4.0f;
    } else if (v < 0.0f) {
        v = 4.0f + v;
    }
    return v;
}
}

// True when the movie/session object exists, is active and reports vtable slot 0x34 as set.
static BOOL SessionObjectReady(void) {
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL) {
        if ((*(MovieFn0*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) return TRUE;
    }
    return FALSE;
}

// Sum of the 13 consecutive global-settings counters starting at byte offset `first`
// (the original reads them one by one through GetGlobalSettings()).
static s32 SettingsSum13(u32 first) {
    s32 sum = 0;
    for (u32 i = 0; i < 13; i++) sum += *(s32*)(GetGlobalSettings() + first + i * 4);
    return sum;
}

// True when the button or pad combination that cancels the matchup countdown is pressed.
static inline BOOL MatchupCancelPressed(void) {
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) return 1;
    if ((StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0) return 1;
    return 0;
}

// True when the session is ready: movie player flags set and its virtual ready check (+0x34) passes.
static inline bool Net_IsDriverReady() {
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
        (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0)
        return true;
    return false;
}

// Connection-state check: (flag 0x10 and fn_80142358) or ((flag 4 or flag 8) and fn_80142358).
static bool FriendsOnlineCheck() {
    bool a = StatusFlags_Test(0x10) != 0 && fn_80142358() != 0;
    if (a) return true;
    bool b = (StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0;
    return b;
}

// Hides one child widget of w if it exists.
static inline void HideChildWidget(void* w, u32 hash) {
    void* c = UIWidgetFindChild(w, hash);
    if (c != NULL) UIElement_SetHitTestFlag(c, 0);
}

extern "C" {
// Register-table query: the top three bits of the entry select the form (1: bit 0; 2: the entry
// shifted left 3 read as a float is greater than 0.0; else false).
static BOOL RegisterHeld(u8* table, s32 button) {
    u32 v = (u32)PadRegRead(table, button);
    u32 kind = v >> 29;
    if (kind == 1) return (BOOL)(v & 1);
    if (kind == 2) {
        u32 bits = v << 3;
        f32 f = *(f32*)&bits;
        return f > lbl_805FF084;
    }
    return 0;
}

// Pad register entry query used by PadButtonPressedEdge: the top three bits select the form (1: bit 0,
// 2: the entry shifted left 3 read as a float is greater than lbl_805FF084, else 0).
static BOOL PadEntryHeld(u8* table, s32 idx) {
    u32 v = (u32)PadRegRead(table, idx);
    u32 kind = v >> 29;
    if (kind == 1) {
        return (BOOL)(v & 1);
    }
    if (kind == 2) {
        u32 bits = v << 3;
        f32 f;
        memcpy(&f, &bits, sizeof(f));
        return f > lbl_805FF084;
    }
    return 0;
}

// Hue-to-channel helper for HslToColor (standard HSL conversion, t already offset).
static inline f32 HslChan(f32 t, f32 p, f32 q) {
    if (t < 0.0f) {
        t += 1.0f;
    }
    if (t > 1.0f) {
        t -= 1.0f;
    }
    if (6.0f * t < 1.0f) {
        return p + t * (6.0f * (q - p));
    }
    if (2.0f * t < 1.0f) {
        return q;
    }
    if (3.0f * t < 2.0f) {
        return p + 6.0f * ((0.6666667f - t) * (q - p));
    }
    return p;
}
}

// Reinterprets a register-table word as an f32 bit pattern (no numeric conversion).
static inline f32 RegBitsToF32(u32 v) {
    union {
        u32 u;
        f32 f;
    } cv;
    cv.u = v;
    return cv.f;
}

// Reinterprets (v << 3) as a float.
static inline f32 BitsToF32(u32 v) {
    return *(f32*)&v;
}

// max(f1, f0), clamped to [0, 1], returned as packed register bits (float bits >> 3, kind 2 in the top bits).
static inline u32 PackClamped(f32 f1, f32 f0) {
    f32 lo = lbl_805FF084;
    f32 hi = lbl_805FF080;
    if (!(f1 > f0)) f1 = f0;
    if (f1 < lo) {
        f1 = lo;
    } else if (f1 > hi) {
        f1 = hi;
    }
    return (*(u32*)&f1 >> 3) | 0x40000000;
}

extern "C" {
// 0x80131A20
// Picks a zone slot to load into: waits on the id pool lock, then scans the world slot table
// (0x30 bytes each, state at +4) preferring state 0, then 2, then 3, and starts it. Returns the
// slot index, or -1. `world` is gWorldState (callers leave it in r3).
s32 AcquireZoneSlot(u8* world) {
    s32 free0 = -1;
    s32 free2 = -1;
    s32 free3 = -1;
    BOOL first = TRUE;
    while (SirLoader_IsBusy(gSirLoader)) {
        if (first) {
            ZoneLog(gSirLoader, "lock_available_zone_slot waiting...");
            first = FALSE;
        }
        SirLoader_Update(gSirLoader, 1, 0.01f);
        AsyncFile_PumpQueue(gAsyncFileQueue, 1, 0.01f);
    }
    if (!first) ZoneLog(gSirLoader, "lock_available_zone_slot wait finished");

    for (s32 i = 0; i < SettingsSum13(0x34); i++) {
        switch (*(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 4)) {
        case 0:
            free0 = i;
            // fallthrough
        case 2:
            free2 = i;
            // fallthrough
        case 3:
            free3 = i;
            break;
        default:
            break;
        }
    }
    s32 slot = -1;
    if (free0 != -1) slot = free0;
    else if (free2 != -1) slot = free2;
    else if (free3 != -1) slot = free3;
    if (slot != -1) {
        World_InitZoneSlot(world, slot, 0);
        ZoneSlot_Acquire(world, slot);
    }
    return slot;
}

// 0x80131C28
// Releases the zone slot (tail call).
s32 ReleaseZoneSlot(u8* world, s32 slot) {
    return ZoneSlot_Release(world, slot);
}

// 0x80139514
// Records a collision shape (4 corner points, a flag word from the owner, and a mask test) in the
// global 0x48-byte shape array. Returns 0 if the array (0x180 entries) is full, else 1.
s32 CollectedTriangles_Add(u8* arg0, u8* arg1) {
    s32 count = gCollectedTriangleCount;
    if (count > 0x17F) {
        return 0;
    }
    u8* entry;
    u8* a;
    if (arg1 != NULL && (a = *(u8**)(arg1 + 0x4C)) != NULL &&
        *(s32*)(*(u8**)(*(u8**)(a + 0x4C) + 0x1C) + 0xC) > 0) {
        u32 flags = **(u32**)(arg0 + 0x14);
        *(u32*)(arg1 + 0x48) = flags;
        entry = gCollectedTriangles + gCollectedTriangleCount * 0x48;
        *(u32*)(entry + 0x44) = flags;
    } else {
        entry = gCollectedTriangles + count * 0x48;
        *(s32*)(entry + 0x44) = -1;
    }
    u32 mask = (*(u32*)(arg1 + 0x48) >> 16) & 0xF;
    s32 ok = 0;
    if ((*(u32*)(arg1 + 0x50) & ~mask) == 0 && (*(u32*)(arg1 + 0x54) & mask) != 0) {
        ok = 1;
    }
    if (ok == 0) {
        return 1;
    }
    u8* p = *(u8**)(arg0 + 0x18);
    entry = gCollectedTriangles + count * 0x48;
    f32 one = lbl_805FEF68;
    s32 idx = gCollectedTriangleCount;
    *(f32*)(entry + 0x24) = *(f32*)(p + 0x0);
    *(f32*)(entry + 0x28) = *(f32*)(p + 0x4);
    *(f32*)(entry + 0x2C) = *(f32*)(p + 0x8);
    u8* e2 = gCollectedTriangles + idx * 0x48;
    p = *(u8**)(arg0 + 0x1C);
    *(f32*)(e2 + 0x30) = *(f32*)(p + 0x0);
    *(f32*)(e2 + 0x34) = *(f32*)(p + 0x4);
    *(f32*)(e2 + 0x38) = *(f32*)(p + 0x8);
    p = *(u8**)(arg0 + 0x1C);
    *(f32*)(e2 + 0x18) = *(f32*)(p + 0x0);
    *(f32*)(e2 + 0x1C) = *(f32*)(p + 0x4);
    *(f32*)(e2 + 0x20) = *(f32*)(p + 0x8);
    p = *(u8**)(arg0 + 0x20);
    *(f32*)(e2 + 0xC) = *(f32*)(p + 0x0);
    *(f32*)(e2 + 0x10) = *(f32*)(p + 0x4);
    *(f32*)(e2 + 0x14) = *(f32*)(p + 0x8);
    p = *(u8**)(arg0 + 0x24);
    *(f32*)(e2 + 0x0) = *(f32*)(p + 0x0);
    *(f32*)(e2 + 0x4) = *(f32*)(p + 0x4);
    *(f32*)(e2 + 0x8) = *(f32*)(p + 0x8);
    gCollectedTriangleCount = idx + 1;
    *(f32*)(arg1 + 0x18) = one;
    return 1;
}

// 0x8013A0A4
// Matchup callback: slot a's connection event b (0 offline, 1 online, 2 playing, 3 match anybody,
// 4 match friend, 5 client, 6 server). Records the event name and slot state in gFriendSlotFlags[a]
// (0x10 offline, 2 online, 8 playing, 4 match friend), runs the matchup clean-up when the current
// slot goes offline/online, starts a match with a friend whose code matches our own, or answers
// an invitation when playing, then refreshes the friend list (or re-sorts it when gFriendListSortMode == 1).
void GetFriendStatusString(s32 a, s32 b) {
    char text[0x100];
    s32 slot = a;
    OSLockMutex(gNetLock);
    switch ((u32)b) {
    case 0:
        SysSprintf(text, gStrOffline);
        gFriendSlotFlags[slot] = 0x10;
        if (gAlertPlayerWord == (u32)slot && NetMatchTimer_IsRunning() != 0) {
            NetMatchTimer_Stop();
            MatchupCleanup();
        }
        break;
    case 1:
        SysSprintf(text, gStrOnline);
        gFriendSlotFlags[slot] = 2;
        if (gAlertPlayerWord == (u32)slot && NetMatchTimer_IsRunning() != 0) {
            NetMatchTimer_Stop();
            MatchupCleanup();
        }
        break;
    case 2:
        gFriendSlotFlags[slot] = 8;
        SysSprintf(text, gStrPlaying);
        if (SessionObjectReady() && gAlertPlayerWord != 0x40 && gMatchupRequestPending != 0) {
            BOOL inCall = SessionObjectReady() && lbl_805FB97C != 0;
            if (inCall) {
                SetResponse(0x099E8EEDu);
                HideAlertBox();
            }
            if (Net_HasCurrentPacket() == 0) Net_PumpPackets();
            u8* ev = (u8*)EventPost(0x36, NULL);
            if (ev != NULL) {
                u64 own = DWC_CreateFriendKey(gNetPlayerData);
                *(u32*)(ev + 0x8) = (u32)(own >> 32);
                *(u32*)(ev + 0xC) = (u32)own;
            }
        }
        break;
    case 3:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x10));
        break;
    case 4:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x0));
        gFriendSlotFlags[slot] = 4;
        if (!SessionObjectReady() && gMatchupRequestPending == 0 && NetMatchTimer_IsRunning() == 0) {
            MatchupStartArg arg;
            arg.state = 0;
            arg.code = 0;
            u8* rec = gNetPlayerData + slot * 0xC + 0x40;
            DWC_GetFriendStatusData(rec, NULL, &arg.state);
            if (arg.state == 8) DWC_GetFriendStatusData(rec, &arg.code, &arg.state);
            if (arg.code == DWC_CreateFriendKey(gNetPlayerData)) {
                gAlertPlayerWord = (u32)slot;
                NetMatchTimer_Start();
                arg.slot = (u8)slot;
                fn_802E9AB0((u8*)&arg, 1, 2, 0, (void*)NetSession_Start, 0, 0, 0);
            }
        }
        break;
    case 5:
        SysSprintf(text, gStrClient);
        break;
    case 6:
        SysSprintf(text, gStrServer);
        break;
    default:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x20));
        break;
    }
    if (gFriendListSortMode == 1) {
        FriendListSort(1);
    } else {
        gFriendSlotFlags[slot] = gFriendSlotFlags[slot] | 1;
        FriendList_RefreshSlots();
    }
    OSUnlockMutex(gNetLock);
}

// 0x8013A654
// Clears the player record at gNetPlayerData + arg0*0x20 under the lock, clears its counters,
// marks the movie player's flag at +0xB1, and re-sorts the friend list.
void NetPlayerRecord_Clear(s32 arg0) {
    OSLockMutex(gNetLock);
    u8* rec = gNetPlayerData + (arg0 << 5);
    *(u8*)(rec + 0x340) = 0;
    *(s32*)(rec + 0x354) = 0;
    *(s32*)(rec + 0x350) = 0;
    *(s32*)(rec + 0x35C) = 0;
    *(s32*)(rec + 0x358) = 0;
    fn_802E65C0(gNetPlayerData + arg0 * 0xC + 0x40);
    if (gNetDriver != NULL && *(u8*)((u8*)gNetDriver + 0xB1) != 0) {
        *(u8*)((u8*)gNetDriver + 0xB1) = 1;
    }
    FriendListSort((BOOL)gFriendListSortMode);
    OSUnlockMutex(gNetLock);
}

// 0x8013B9E8
// Script callback: online login poll. Once per connect attempt, signals the game flow depending on
// the connection state (disconnect / error screens, or runs the login wait with the lock held).
void LoginPoller(void) {
    if (fn_80142358() == 0) return;
    s32 ready = 0;
    if (gWiiDriverInitDone != 0) {
        NetError_PollAndAlert();
        ready = 1;
    } else if (lbl_805FB384 != 0 || gWiiDriverThreadStarting == 0) {
        ready = 1;
    }
    if (ready == 0 || gLoginResultHandled != 0) return;

    gLoginResultHandled = 1;
    if (gConnectionState == 0 || gFriendsLoginSucceeded == 0) {
        if (StatusFlags_Test(2) != 0) {
            GameFlowSignal(0x0A22EBA3, 0, 0);
            return;
        }
        if (IsShowingError() == 0) GameFlowSignal((s32)0xF82C50DEu, 0, 0);
    } else {
        if (StatusFlags_Test(2) != 0) {
            GameFlowSignal(0x0A22EBA3, 0, 0);
            return;
        }
        OSLockMutex(gConnectionLock);
        gConnectionNesting += 1;
        SaveManager_SaveOptions();
        GameFlowSignal((s32)0xB90F7B7Du, 0, 0);
        fn_802E99C4(0, (void*)fn_8013A6F4, 0, (void*)GetFriendStatusString, 0, (void*)NetPlayerRecord_Clear, 0);
        OSUnlockMutex(gConnectionLock);
        gConnectionNesting -= 1;
    }
}

// 0x8013BD7C
// Tears down multiplayer state: resets the sub-systems and signals the game flow.
void MultiplayerCleanup(void) {
    fn_8010A374();
    DebugRecord_SetAllocHook(NULL);
    fn_80220A1C(0);
    MatchupCleanup();
    if (gNetDriver != NULL && *(u8*)((u8*)gNetDriver + 0xB0) == 0) {
        DWC_ClearError();
    }
    gWiiDriverThreadKeepRunning = 0;
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
    OSUnlockMutex(gNetLock);
    GameFlowSignal((s32)0xCF1260FE, 0, 0);
}
}

// Multiplayer flags.
// 0x8013BE0C
void MultiplayerLevelLoaded(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x3B, 0);
}

// Multiplayer screens.
// 0x8013BF94
void CancelMatchup(void) {
    GameFlowSignal((s32)0xF326D6AF, 0, 0);
}

// 0x8013C6BC
void InspectOpponentDeInit(void) {
    UIElement_SetVisibleFlag(0x60B15D91u, 0);
}

extern "C" {
// 0x8013DE7C
// Leaves the creature preview: if no zone-loaded flag is clear, drops the preview parts back
// to the character, clears the flag list, re-enables the four hit-test groups.
void CreaturePreview_Leave(void) {
    if (gCreaturePreviewActive != 0 && Creatures_GetCreatureLoaded() != 0) {
        s32* flags = (s32*)gCombatPartZoneLoaded;
        s32 n = gCombatPartZonesRequested;
        if (n > 0) {
            for (s32 i = 0; i < n; i++) {
                if (flags[i] == 0) return;
            }
        }
        for (s32 i = 0; i < 5; i++) {
            CharacterResolveLimbHandle(gMatchupRemoteCharacter, i);
            u8* part = *(u8**)(gMatchupRemoteCharacter + 0xC6C + i * 4);
            if (part != NULL) {
                void* p2 = LimbCreateSlot((u8*)part, (u8*)(*(void**)(gMatchupRemoteMonster + 4 + i * 4)));
                if (p2 != NULL) {
                    CharacterSetLimb(gMatchupRemoteCharacter, i, NULL);
                    CharacterSetLimb(gMatchupRemoteCharacter, i, (u8*)p2);
                    u8* obj = *(u8**)(gMatchupRemoteCharacter + 0xC50 + i * 4);
                    if (obj != NULL) {
                        Entity_CompositeCharacterPart_SetActive(obj, 0, 0);
                        u8* obj2 = *(u8**)(gMatchupRemoteCharacter + 0xC50 + i * 4);
                        *(u32*)(obj2 + 0x15C) |= 0x400000;
                    }
                }
                *(void**)(gMatchupRemoteCharacter + 0xC6C + i * 4) = NULL;
            }
        }
        for (s32 i = 0; i < gCombatPartZonesRequested; i++) flags[i] = 0;
        gCombatPartZonesRequested = 0;
        gCombatPartZonesExpected = 0;
        if (sMatchupRemotePreview != NULL) {
            UIEntity_SwapEntity(sMatchupRemotePreview, gMatchupRemoteCharacter);
            (*(VSlotFn*)(*(u8**)(sMatchupRemotePreview + 0x138) + 0x2C))(sMatchupRemotePreview, 0x18);
            sMatchupRemoteDelay = 5;
        }
        gCreaturePreviewActive = 0;
        sMatchupRemoteReady = 1;
        UIGroup_EnableHitTest(0x4DD41D3Du);
        UIGroup_EnableHitTest(0x4D2C3770u);
        UIGroup_EnableHitTest(0x7CC42DEDu);
        UIGroup_EnableHitTest(0x38569AA8u);
    }
}

// 0x8013E0EC
// Enters the creature preview: disables the four hit-test groups, finds the preview element and
// character, clears old parts, and loads the preview creature setup.
void CreaturePreview_Enter(void) {
    if (gMatchupRemotePartsReceived == 1 && gCreaturePreviewActive == 0) {
        UIGroup_DisableHitTest(0x4DD41D3Du);
        UIGroup_DisableHitTest(0x4D2C3770u);
        UIGroup_DisableHitTest(0x7CC42DEDu);
        UIGroup_DisableHitTest(0x38569AA8u);
        lbl_805FB3D4 = 0;
        void* set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            sMatchupRemotePreview = (u8*)ScreenSetFindElement(set, 0x6530D136u);
            if (sMatchupRemotePreview != NULL) {
                UIEntity_SwapEntity(sMatchupRemotePreview, NULL);
                (*(VSlotFn*)(*(u8**)(sMatchupRemotePreview + 0x138) + 0x30))(sMatchupRemotePreview, 0x1A);
            }
            if (gMatchupRemoteCharacter != NULL) {
                for (s32 i = 0; i < 5; i++) {
                    u8* obj = *(u8**)(gMatchupRemoteCharacter + 0xC50 + i * 4);
                    CharacterSetLimb(gMatchupRemoteCharacter, i, NULL);
                    LimbRelease(obj);
                }
            }
            gMatchupRemoteCharacter = (u8*)CharacterFind(0x3E5D2A8E);
            if (gMatchupRemoteCharacter != NULL) {
                Opponent_InitPartSlots(gMatchupRemoteMonster, gMatchupMonsterPreset);
                *(s32*)(gMatchupRemoteMonster + 0x44) = 0x39;
                CharacterSetMonster(gMatchupRemoteCharacter, gMatchupRemoteMonster);
                lbl_805FB3D0 = CharacterBuildFighter(gMatchupRemoteCharacter, 1, 1);
            }
        }
        gMatchupRemotePartsReceived = 0;
        lbl_805FB3EC = 0;
        gCreaturePreviewActive = 1;
    }
}
}

// 0x8013E734
void MonsterSelectDeInit(void) {
    UIElement_SetVisibleFlag(0x60B15D91u, 0);
}

extern "C" {
// 0x8013E780
// Fills the 0x3F event payload with the current monster: name string, four floats, and for each
// of the 5 part slots (stride 0x10 from +0x24) the part def index, tier, quality, enhancement
// and defect (-1 / 0 when the slot is empty).
void TransmitMonster(void) {
    u8* ev = (u8*)EventPost(0x3F, NULL);
    if (ev == NULL) return;
    strcpy((char*)(ev + 0x14), gMonsterNameText);
    *(f32*)(ev + 0x4) = gSelectedMonsterHealth;
    *(f32*)(ev + 0x8) = gMyMonsterEnergy;
    *(f32*)(ev + 0xC) = gMyMonsterAttack;
    *(f32*)(ev + 0x10) = gSelectedMonsterDefense;
    s32 idx = Creatures_GetSelectedIndex();
    gSelectedMPMonster = idx;
    u8* mon = *(u8**)(gSaveSystem + 0xA30 + idx * 4);
    fn_8013E454(mon);
    *(u8**)(gSaveSystem + 0x114) = mon;
    for (s32 i = 0; i < 5; i++) {
        u8* part = *(u8**)(mon + 4 + i * 4);
        u8* o = ev + i * 0x10;
        if (part == NULL) {
            *(s32*)(o + 0x24) = -1;
            *(u8*)(o + 0x28) = 0;
            *(u8*)(o + 0x29) = 0;
            *(s32*)(o + 0x2C) = -1;
            *(s32*)(o + 0x30) = -1;
        } else {
            *(s32*)(o + 0x24) = *(s32*)(part + 0x0);
            *(u8*)(o + 0x28) = PartGetTier((PartInstance*)*(u8**)(mon + 4 + i * 4));
            *(s8*)(o + 0x29) = PartGetQuality((PartInstance*)*(u8**)(mon + 4 + i * 4));
            *(s32*)(o + 0x2C) = *(s32*)(*(u8**)(mon + 4 + i * 4) + 0x8);
            *(s32*)(o + 0x30) = *(s32*)(*(u8**)(mon + 4 + i * 4) + 0x4);
        }
    }
}
}

// 0x8013EB1C
BOOL CheckPlayerName(void) {
    return *(s8*)(gNetPlayerData + 0xB40) != 0;
}

extern "C" {
// 0x8013FC1C
// After a multiplayer fight: save options or save data unless the game is quitting.
void PostMultiplayerFight(void) {
    if (IsGameFlowQuiting() != 0) return;
    BOOL c1 = StatusFlags_Test(0x10) && fn_80142358();
    BOOL c2 = FALSE;
    BOOL any;
    if (c1) {
        any = TRUE;
    } else {
        c2 = (StatusFlags_Test(4) || StatusFlags_Test(8)) && fn_80142358();
        any = c2 || NetError_IsActive() == 1;
    }
    if (any && IsMultiPlayer() != 0) return;
    if ((StatusFlags_Test(4) || StatusFlags_Test(8)) && fn_80142358()) return;
    if (*(s32*)(gSaveSystem + 0x138) == 1) {
        SaveManager_SaveOptions();
        return;
    }
    SaveManager_SaveData();
}

// 0x8013FD3C
// Script callback: true when the connection flag 2 is set and fn_80142358 reports true.
ScriptValue DidOpponentDeclineRematch(void) {
    if ((gConnectionFlags & 2) && fn_80142358() != 0) return 1;
    return 0;
}

// 0x8013FD7C
// Script callback: true when the connection flag 4 is set and fn_80142358 reports true.
ScriptValue DidOpponentAcceptRematch(void) {
    if ((gConnectionFlags & 4) && fn_80142358() != 0) return 1;
    return 0;
}

// 0x8013FDBC
// Sets the flag from StatusFlags_Clear and posts event 0x46 (rematch declined).
void SendRematchDeclined(void) {
    StatusFlags_Clear(1);
    EventPost(0x46, NULL);
}
}

// 0x8013FDEC
void SendRematchAccepted(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x47, 0);
}

extern "C" {
// 0x8013FDF8
// Sets the flag from StatusFlags_Clear and posts event 0x4A (time is up).
void SendTimeIsUp(void) {
    StatusFlags_Clear(1);
    EventPost(0x4A, NULL);
}

// 0x8013FE60
ScriptValue WasPacketDelivered(void) {
    return (ScriptValue)(StatusFlags_Test(1) == 1);
}

// 0x8013FE90
// Script callback InitProgressScreen: plays the deactivate anim on the screen-set element at +0x74,
// pushes the "connecting" screen and, for the known progress ids, sets its text from the string
// table and sends a state message to the widget, then switches hit boxes off and plays the alert sound.
void InitProgressScreen(u32 a0) {
    typedef void (*Fn)(u8*, s32);
    u8* anim = *(u8**)((u8*)gScreenSets + 0x74);
    if (anim != NULL) UIPlayAnim(anim, kHashDeactivate);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* widget = (u8*)ScreenSetFindWidget(set, kHashConnecting);
    if (widget == NULL) return;
    UIScreen_Push(kHashConnecting);
    u8* text = (u8*)UIWidgetFindChild(widget, kHashAttention);
    u8* ctl = (u8*)UIWidgetFindChild(widget, 0xAF6D8A6Du);
    if (text == NULL || ctl == NULL) return;
    u32 strIdx;
    s32 vslot;
    switch (a0) {
        case 0xE6E5D82Fu: strIdx = 0x579; vslot = 0x2C; break;
        case 0x880B96BDu: strIdx = 0x560; vslot = 0x30; break;
        case 0x97580311u: strIdx = 0x58B; vslot = 0x30; break;
        case 0xD259F014u: strIdx = 0x57A; vslot = 0x2C; break;
        case 0x19C5DBC6u: strIdx = 0x597; vslot = 0x30; break;
        case 0x1DB3F980u: strIdx = 0x68B; vslot = 0x30; break;
        default: return;
    }
    {
        u8* t = (u8*)gStringTable;
        const char** arr = *(const char***)t;
        const char* str = gEmptyString;
        if (arr != NULL && *(u32*)(t + 0xC) > strIdx) str = arr[strIdx];
        UISetText(text, str, 1);
    }
    (*(Fn*)(*(u8**)(ctl + 0x138) + vslot))(ctl, 2);
    SetHitBoxes(0);
    if (gVoiceSfxHandle == NULL) {
        void* p = MemAllocCounted(1);
        if (p != NULL) p = (void*)AudioListeners_Reset((u8*)p);
        gVoiceSfxHandle = p;
    }
    PlaySound(kHashAlertSound, 0, 0, 0, 0, 0);
}

// 0x801401FC
// Text for an id: 0xFFFFFFFF gives gStrNotFound; ids with bit 31 index gStringTable2 (id & 0x7FFFFFFF),
// others index gStringTable; anything else gives the empty string.
const char* GetText(s32 id) {
    u32 uid = (u32)id;
    if (uid + 0x10000u == 0xFFFFu) {
        return gStrNotFound;
    }
    if ((uid & 0x80000000u) && (*(StringTable**)&gStringTable2) != NULL) {
        u8* tbl2 = (u8*)(*(StringTable**)&gStringTable2);
        const char** strings2 = *(const char***)tbl2;
        u32 idx = uid & 0x7FFFFFFFu;
        if (strings2 != NULL && idx < *(u32*)(tbl2 + 0xC)) {
            return strings2[idx];
        }
        return gEmptyString;
    }
    {
        u8* tbl = (u8*)gStringTable;
        const char** strings = *(const char***)tbl;
        if (strings != NULL && uid < *(u32*)(tbl + 0xC)) {
            return strings[uid];
        }
    }
    if (uid + 0x10000u == 0xFFFFu) {
        return gStrNotFoundUpper;
    }
    return gEmptyString;
}

// 0x8014029C
// Plays the hide animation on the progress screen widget if its state check passes, then turns
// the hit boxes on.
void HideProgressScreen(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0x42AFE7BCu);
        if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
            UIWidgetPlayAnim(w, 0x39440BA2u);
            SetHitBoxes(1);
        }
    }
}
}

// 0x80140320
extern "C" void OnlineRecordWin(s32, s32) { SaveManager_SaveOptions(); }

// 0x80140324
extern "C" void OnlineRecordLoss(s32, s32) { SaveManager_SaveOptions(); }

// 0x80140328
void PauseSoundEffects(BOOL a3) {
    if (a3 == 0) {
        PauseSFX(0);
    } else if (a3 == 1) {
        PauseSFX(1);
    }
}

// 0x801403C0
void SendMonsterChangeCancel(void) {  // lint:ok callers ignore the result of EventPost
    EventPost(0x49, 0);
}

// 0x801403FC
void CancelConnect(void) {
    StatusFlags_Set(2);
}

extern "C" {
// 0x80140404
void CleanupMonsters(void) {
    Matchup_FreeMonsterEntries();
}
}

// 0x80140498
void ClearNetworkStall(void) {
    StatusFlags_Clear(0x10000);
}

extern "C" {
// 0x801404F4
// Script check: returns 0 (do not head to the friends list) while the movie player is running,
// while online play is active, or while a connection state forbids it; otherwise 1.
ScriptValue HeadToFriendslist(void) {
    if (StatusFlags_Test(0x80) == 0 && gQuitToMainMenuRequested == 0) {
        bool ready = Net_IsDriverReady();
        if (ready && lbl_805FB978 != 0) return 0;
    }
    if (FriendsOnlineCheck()) return 0;
    if (StatusFlags_Test(0x100) != 0 && !FriendsOnlineCheck()) return 0;
    if ((gConnectionFlags & 2) != 0 && fn_80142358() != 0) return 0;
    return 1;
}

// 0x80140700
// Returns 1 when flag 0x100 is set and neither the 0x10 nor the 0x4/0x8 flag check passes
// with fn_80142358; otherwise 0.
ScriptValue LeaveInterlabLink(void) {
    s32 r31 = 0;
    if (StatusFlags_Test(0x100) == 0) {
        return 0;
    }
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) {
        r31 = 1;
    } else if ((StatusFlags_Test(0x4) != 0 || StatusFlags_Test(0x8) != 0) && fn_80142358() != 0) {
        r31 = 1;
    }
    return (r31 == 0) ? 1 : 0;
}

// 0x801408F8
ScriptValue ShouldWeLeaveCombat(void) {
    s32 ok = 0;
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) {
        ok = 1;
    }
    if (ok != 1) {
        if ((StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0) {
            ok = 1;
        }
    }
    if (ok != 1) {
        if (NetError_IsActive() != 1) {
            return 0;
        }
    }
    return IsMultiPlayer() != 0 ? 1 : 0;
}

// 0x801409A8
// Script callback IsThisPAL: true when the region is not 0 (NTSC).
ScriptValue IsThisPAL(void) {
    return GetRegion() != 0;
}
}

// 0x801409D4
BOOL SelectingMonster(void) {
    return gCurrentScreenHash == 0x13E20C39;
}

// 0x80140A04
void SetHomeButtonGone(void) {
    lbl_805FB41D = 1;
}

// 0x80140A54
BOOL IsOpponentPreparing(void) {
    return (gConnectionFlags & 8) == 0;
}

// 0x80140AEC
void ClearNoMonstersFlag(void) {
    StatusFlags_Clear(0x400);
}

// 0x80140AFC
void ClearBattleRequest(void) {
    StatusFlags_Clear(0x800);
}

// 0x80140B04
BOOL OpponentCancelled(void) {
    return StatusFlags_Test(0x1000);
}

// 0x80140B14
BOOL OpponentMatchupTimerIsUp(void) {
    return StatusFlags_Test(0x4000);
}

// 0x80140B1C
BOOL OpponentReadyForBattle(void) {
    return StatusFlags_Test(0x8000);
}

// 0x80140B28
void SetClosingConnection(void) {
    fn_801F5814(1);
}

// 0x80140B3C
void SetInviteTimeout(void) {
    gInviteTimeLeft = lbl_805FEFF0;
}

// 0x80140B58
extern "C" s32 AlertGetLastError(void) { return gCurrentScreenHash; }

// 0x80140B60
BOOL DidOpponentCancelDuringPreparing(void) {
    return (gConnectionFlags & 0x10) != 0;
}

extern "C" {
// 0x80140B8C
// Clears the given bits in the connection flags gConnectionFlags.
void Net_ClearConnectionFlags(s32 mask) {
    gConnectionFlags &= ~mask;
}

// 0x80140B9C
// Enables or disables hit boxes for the active screen (switch on its hash); the combat screen also
// toggles combat HUD input.
void SetHitBoxes(BOOL a0) {
    s32 on = (a0 != 0) ? 1 : 0;
    switch ((u32)gCurrentScreenHash) {
    case 0xF5F0817Au:
        FriendListHideFloaty(1);
        FriendList_EnableHitBoxes(on);
        break;
    case 0x9D31BDABu:
        Matchup_EnableHitBoxes(on);
        break;
    case 0x13E20C39u:
        fn_8013EADC(on);
        break;
    case 0x89CE136Au:
        fn_80139FD0(on);
        break;
    case 0xE38C521Fu:
        CombatHud_SetLimbWidgetsFlag(on);
        if (on == 0) {
            fn_8004947C();
            CombatHUDDisableInput(0xAD4C5703u);
        } else {
            fn_80049494();
            CombatHUDEnableInput();
        }
        break;
    default:
        break;
    }
}
}

// 0x80140CE0
extern "C" s32 AlertBox_GetPendingResponseId(void) {
    return gPendingResponseId;
}

extern "C" {
// 0x80140D3C
// Per-frame options/multiplayer screen update: saves pending option changes, tracks the
// multiplayer screen's widget state, and runs the matchup-ready countdown.
void OptionsScreen_Update(void) {
    if (lbl_805FB42C == 0) return;

    if (gNetDriver != NULL && *(u8*)((u8*)gNetDriver + 0xB1) != 0) {
        SaveManager_SaveOptions();
        *(u8*)((u8*)gNetDriver + 0xB1) = 0;
    }
    void* set = *(void**)((u8*)gScreenSets + 0x88);
    if (set != NULL && *(u32*)set == kHashMultiplayerScreen) {
        StatusFlags_Set(0x20);
        void* w = ScreenSetFindWidget(set, kHashWidget);
        if (w != NULL) {
            lbl_805FB43C = (u8)ScreenSet_HasScreen(set, w);
        }
    } else {
        StatusFlags_Clear(0x20);
        lbl_805FB43C = 0;
    }
    if (gAudioOverride == 1 && PadButtonPressedEdge(0x108B) != 0) {
        HomeButtonIcon_Show(gScreenWidthScale, lbl_806002D8);
    }
    if (IsShowingError() != 0 || MatchupCancelPressed()) {
        if (sMatchupCountdownOn != 0) {
            MatchupSetReady(0);
        }
    }
    if (sMatchupCountdownOn != 0 && sMatchupCountdown > 0.0f) {
        f32 t = sMatchupCountdown - gFrameTime;
        sMatchupCountdown = t;
        if (t <= 0.0f) {
            sMatchupCountdown = 0.0f;
        }
    }
}

// 0x80141CA4
// Shows the alert popup: pops three overlay screens, pushes screen 0x28DCC9E9, sets its title and
// message texts, plays the alert sound, then shows or hides the "backing" child (depending on
// whether one of six watched screens is open) and animates the popup in.
void AlertShowScreen(const char* title, const char* text, s32 a2) {
    UIScreen_PopScreen(0x42AFE7BCu);   // "connecting"
    UIScreen_PopScreen(0x21D18DCBu);
    UIScreen_PopScreen(0x4E1A118Du);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* screen = (u8*)ScreenSetFindWidget(set, 0x28DCC9E9u);
    if (screen == NULL) return;
    UIScreen_Push(0x28DCC9E9u);
    void* titleEl = UIWidgetFindChild(screen, 0x4CE15F62u);   // "attention"
    void* textEl = UIWidgetFindChild(screen, 0x7E654778u);
    if (titleEl == NULL || textEl == NULL) return;
    UISetText(titleEl, title, 1);
    UISetText(textEl, text, 1);
    AlertScreen_UpdateButtons(screen, a2);
    SetHitBoxes(0);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xB74304F3u, 0, 0, 0, 0, 0);   // "ui_general_action_alert"
    u8* group = (u8*)UIWidgetFindChild(screen, 0x38569AA8u);
    if (group == NULL) return;
    u8* backing = fn_8019BF64(group, 0x20B39FB5u);   // "backing"
    if (backing != NULL) {
        BOOL watched = FALSE;
        void* cur = ScreenSetsCurrent(gScreenSets);
        if (cur != NULL) {
            for (u32 i = 0; i < 6; i++) {
                void* w = ScreenSetFindWidget(cur, gAlertWidgetHashes[i]);
                if (w != NULL && ScreenSet_HasScreen(cur, w)) {
                    watched = TRUE;
                    break;
                }
            }
        }
        if (watched || (u32)gCurrentScreenHash == 0xE38B521Fu) {
            (*(UiVFn*)(*(u8**)(backing + 0x138) + 0x2C))(backing, 2);   // show
        } else {
            (*(UiVFn*)(*(u8**)(backing + 0x138) + 0x30))(backing, 2);   // hide
        }
    }
    (*(UiVFn*)(*(u8**)(group + 0x138) + 0x2C))(group, 0x1A);
    UIWidgetPlayAnim(screen, 0x197F3A14u);
}

// 0x80141EEC
// Hides the alert box widget's buttons and plays its close animation; if the box is not shown,
// signals the pending response (or the default one) to the game flow.
void HideAlertBox(void) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* box = ScreenSetFindWidget(set, 0x28DCC9E9u);
    if (box == NULL) return;
    if (ScreenSet_HasScreen(set, box) != 0) {
        if (UIWidgetFindChild(box, 0x38569AA8u) == NULL) return;
        HideChildWidget(box, 0x123437AAu);
        HideChildWidget(box, 0x2C9F854Eu);
        HideChildWidget(box, 0xA992CF63u);
        HideChildWidget(box, 0x0980A68Du);
        UIWidgetPlayAnim(box, 0x7C61C5F9u);
    } else {
        if (gPendingResponseId != 0) {
            GameFlowSignal(gPendingResponseId, 0, 0);
            gPendingResponseId = 0;
        } else {
            GameFlowSignal(0x0CAA6159, 0, 0);
        }
    }
}
}

// 0x801420BC
void DummyFunctionVV1(void) {
}

// 0x801420C0
void DummyFunctionVV2(void) {
}

// 0x801420C4
void DummyFunctionVU1(BOOL a3) {
}

// 0x801420C8
void DummyFunctionVU2(BOOL a3) {
}

extern "C" {
// 0x8014210C
// Online-session poll: ticks the connection through the object's virtual status call (vtable
// +0x58) and, on an error state, shows the alert box that matches the error code.
void NetError_PollAndAlert(void) {
    if (gNetDriver != NULL && fn_80142358() != 0 && Net_IsShutdownPending() == 0) {
        if (StatusFlags_Test(2) != 0) return;
        if (NetMatchTimer_Tick(gFrameTime) == 0) {
            NetMatchTimer_Stop();
            MatchupCleanup();
        }
        typedef u8 (*StatusFn)(void* self, s32* mode, s32* code);
        gNetErrorActive = (*(StatusFn*)(*(u8**)gNetDriver + 0x58))(gNetDriver, &gNetErrorType, &gNetErrorCode);
        if (gNetErrorActive != 0 && gNetErrorType < 7 && gNetErrorType >= 3) {
            MultiplayerCleanup();
        }
        if (gNetErrorActive == 1 && gNetErrorShown == 0) {
            gNetErrorShown = 1;
            s32 c = __cvt_fp2signed(gNetErrorCode);
            if ((c >= 0x4E86 && c <= 0x4E8D) || (c >= 0x4E8F && c <= 0x5207)) {
                ShowAlertBox(0x8554F56Cu);
            } else if (c == 0x4E85 || (c >= 0x59D8 && c <= 0x5DBF)) {
                ShowAlertBox(0x0FDD8F3Au);
            } else if (c == 0x4E8E) {
                ShowAlertBox(0x8F2E6505u);
            } else if (c == 0x7148) {
                ShowAlertBox(0x0D84AA48u);
            } else if (c == 0x7149) {
                ShowAlertBox(0x340550DDu);
            } else if (c == 0x4E84 || (c >= 0xC350 && c <= 0xEA5F)) {
                ShowAlertBox(0xEB4BCABFu);
            } else if ((u32)(c - 0x10000) == 0x3A2Eu) {
                ShowAlertBox(0xD48D7CA1u);
            } else if (gNetErrorType == 7) {
                ShowAlertBox(0xBD65120Au);
            } else if ((u32)(gNetErrorType - 3) <= 3u) {
                ShowAlertBox(0xC0189F1Eu);
            } else if (c < 0x7918 || c > 0x7CFF) {
                ShowAlertBox(0x5A9872D0u);
            } else {
                ShowAlertBox(0x5639D127u);
            }
        }
        if (gSpecialAlertBoxGone == 1) {
            gSpecialAlertBoxGone = 0;
            UIScreen_PopScreen(0x28DCC9E9u);
        }
    }
}
}

// 0x8014241C
void SpecialAlertBoxGone(void) {
    gSpecialAlertBoxGone = 1;
    StatusFlags_Set(0x140);
}

// Rend and video cells.
// 0x80142460
extern "C" s32 AlertGetTimer(void) { return gNetErrorCode; }

// 0x80142470
extern "C" void NetError_ClearState(void) {
    gNetErrorType = 0;
    gNetErrorActive = 0;
    gNetErrorCode = 0;
    gNetErrorShown = 0;
    *(s32*)lbl_805FB450 = 0;
    gSpecialAlertBoxGone = 0;
}

extern "C" {
// 0x80142538
f32 TimerGetSeconds(u8* arg0) {
    u64 now = (u64)OSGetTime();
    u64 saved = ((u64)*(u32*)arg0 << 32) | *(u32*)(arg0 + 4);
    if (saved - now < 60000000ULL) {
        saved = now;
        *(u32*)arg0 = (u32)(now >> 32);
        *(u32*)(arg0 + 4) = (u32)now;
    }
    u64 elapsed = now - saved;
    f64 ticksPerSec = (f64)(OSGetBusClock() >> 2);
    return (f32)(fn_8032F9E8((u32)(elapsed >> 32), (u32)elapsed) / ticksPerSec);
}

// 0x801425DC
// Timer: keeps the stored timestamp (u64 at +0) from running up to 60000000 ticks ahead of the
// current time, then returns the elapsed time since it in milliseconds.
u64 TimeStamp_ElapsedMicros(u8* timer) {
    // The timer's time is stored the way the PowerPC wrote it: high word at +0, low word at +4
    // (TimerReset, TimeStamp_SetNow); a native u64 here would read the words swapped.
    OSTime now = OSGetTime();
    OSTime last = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    if ((u64)(last - now) < 60000000ull) {
        *(u32*)(timer + 4) = (u32)now;
        *(u32*)(timer + 0) = (u32)((u64)now >> 32);
    }
    OSTime stored = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    OSTime elapsed = now - stored;
    return (u64)(((s64)elapsed * 8) / (s64)(OSGetBusClock() / 4 / 125000));
}

// 0x80142680
// Returns the seconds since the timer's stored time and stores the current time. When the stored
// time is slightly in the future (the clock went back by less than 60000000 ticks) it is first reset
// to now. The timebase is the bus clock / 4.
f32 TimerReset(u8* timer) {
    OSTime now = OSGetTime();
    u64 last = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    if ((u64)last - (u64)now < 60000000ull) {
        *(u32*)(timer + 4) = (u32)now;
        *(u32*)(timer + 0) = (u32)((u64)now >> 32);
    }
    u64 stored = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    f64 ticks = (f64)(s64)((u64)now - stored);   // fn_8032F9E8: s64 to f64
    *(u32*)(timer + 4) = (u32)now;
    *(u32*)(timer + 0) = (u32)((u64)now >> 32);
    f64 timebase = (f64)(OSGetBusClock() >> 2);
    return (f32)(ticks / timebase);
}

// 0x80142744
// Elapsed-time helper: the 64-bit timestamp at +0 (hi) / +4 (lo) is reset to now if it is less than 60000000 ticks away from now,
// then set to now; the elapsed ticks times 8 go to __div2i with divisor (bus clock / 4) * 2^50 / 1e6 style, result unused.
void TimeStamp_LapMicros(u8* arg0) {
    u64 now = (u64)OSGetTime();
    u64 stamp = ((u64)*(u32*)(arg0 + 0x0) << 32) | *(u32*)(arg0 + 0x4);

    if (stamp - now < 60000000ull) {
        stamp = now;
    }
    u64 dt = now - stamp;

    *(u32*)(arg0 + 0x4) = (u32)now;
    *(u32*)(arg0 + 0x0) = (u32)(now >> 32);

    u64 scaled = dt << 3;
    u32 divisor = (u32)((((u64)0x431BDE83u * (u64)(*(u32*)0x800000F8 >> 2)) >> 32) >> 15);
    __div2i((u32)(scaled >> 32), (u32)scaled, 0, divisor);
}

// 0x801427F0
// Random seed: the original passes an uninitialised stack word to fn_8033AE04 (MSL localtime,
// which only reads it) and returns that word, so on the console the seed is whatever the stack
// held, the same at every boot. The PC build gives it a fixed value: a stack word there changes
// from run to run (address layout), which made battles play out differently each time.
u32 GetRandomSeed(void) {
    u32 seed = 0;
    fn_8033AE04(&seed);
    return seed;
}

// 0x80142878
// Appends a callback pointer to the callback table (count in gFrameCallbackCount).
void FrameCallbacks_Add(u8* arg0) {
    gFrameCallbacks[gFrameCallbackCount] = arg0;
    gFrameCallbackCount += 1;
}

// 0x80142898
// Removes `arg0` from the callback table (first match), shifting later entries down by one.
void FrameCallbacks_Remove(void* arg0) {
    s32 i = 0;
    s32 n = gFrameCallbackCount;

    if (n > 0) {
        for (; i < n; i++) {
            if (gFrameCallbacks[i] == arg0) break;
        }
    }
    if (i < gFrameCallbackCount) {
        s32 last = gFrameCallbackCount - 1;
        gFrameCallbackCount = last;
        for (s32 k = i; k < last; k++) {
            gFrameCallbacks[k] = gFrameCallbacks[k + 1];
        }
    }
}
}

// 0x80142E94
// Pushes a 16-bit value onto the write cursor at +0x0 of a3 (the cursor moves two bytes on).
extern "C" void WriteCursor_PushU16(u8* a3, s32 a4) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 2);
    *(u16*)cursor = (u16)a4;
}

// 0x80142EA8
// Pushes a 32-bit value onto the write cursor at +0x0 of a3 (the cursor moves four bytes on).
extern "C" void WriteCursor_PushU32(u8* a3, s32 a4) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 4);
    *(s32*)cursor = a4;
}

// 0x80142EBC
// Pushes a float onto the write cursor at +0x0 of a3 (the cursor moves four bytes on).
extern "C" void WriteCursor_PushF32(u8* a3, f32 f1) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 4);
    *(f32*)cursor = f1;
}

extern "C" {
// 0x80142EF8
// sprintf (formats into buf, returns the length).
int SysSprintf(char* buf, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsprintf(buf, fmt, ap);
    va_end(ap);
    return r;
}
}

// 0x80142F84
BOOL StartTest(void) {
    return TestLog_OpenFile(gInput);
}

extern "C" {
// 0x80142F90
// Script callback: clears the word at gInput+0x304 and, when the log file handle in the first
// word is set, writes the line "EndTest\n" to it.
void EndTest(void) {
    void* file = *(void**)gInput;
    *(s32*)(gInput + 0x304) = 0;
    if (file == NULL) return;
    fn_80333424(gStrEndTest, file);
}

// 0x80143158
// Initializes a log/file record: clears state fields, default path "./", and the month and
// weekday abbreviation tables. Returns the record.
u8* LogFile_Init(u8* arg0) {
    *(s32*)(arg0 + 0x304) = 0;
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x104) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0x308) = 0;
    strcpy((char*)(arg0 + 0x458), "./");
    strcpy((char*)(arg0 + 0x30C), "Jan");
    strcpy((char*)(arg0 + 0x310), "Feb");
    strcpy((char*)(arg0 + 0x314), "Mar");
    strcpy((char*)(arg0 + 0x318), "Apr");
    strcpy((char*)(arg0 + 0x31C), "May");
    strcpy((char*)(arg0 + 0x320), "Jun");
    strcpy((char*)(arg0 + 0x324), "Jul");
    strcpy((char*)(arg0 + 0x328), "Aug");
    strcpy((char*)(arg0 + 0x32C), "Sep");
    strcpy((char*)(arg0 + 0x330), "Oct");
    strcpy((char*)(arg0 + 0x334), "Nov");
    strcpy((char*)(arg0 + 0x338), "Dec");
    strcpy((char*)(arg0 + 0x33C), "Sun");
    strcpy((char*)(arg0 + 0x340), "Mon");
    strcpy((char*)(arg0 + 0x344), "Tue");
    strcpy((char*)(arg0 + 0x348), "Wed");
    strcpy((char*)(arg0 + 0x34C), "Thu");
    strcpy((char*)(arg0 + 0x350), "Fri");
    strcpy((char*)(arg0 + 0x354), "Sat");
    return arg0;
}

// 0x80143460
// Mersenne Twister (MT19937 variant seeded with the 69069 LCG): returns the next tempered word,
// regenerating the 624-word state when the index runs out.
u32 RandomU32(void) {
    if (gRandomIndex >= 0x270) {
        if (gRandomIndex == 0x271) {
            if (gRandomSeed == 0) gRandomSeed = GetRandomSeed();
            u32 s = gRandomSeed;
            for (s32 i = 0; i < 0x270; i++) {
                u32 hi = s & 0xFFFF0000;
                s = s * 0x10DCD + 1;
                gMersenneState[i] = hi | (s >> 16);
                s = s * 0x10DCD + 1;
            }
            gRandomSeed = s + 1;
        }
        s32 k;
        for (k = 0; k < 0xE3; k++) {
            u32 y = (gMersenneState[k] & 0x80000000) | (gMersenneState[k + 1] & 0x7FFFFFFF);
            gMersenneState[k] = (y >> 1) ^ gMersenneState[k + 0x18D] ^ gRandomMag01[y & 1];
        }
        for (; k < 0x26F; k++) {
            u32 y = (gMersenneState[k] & 0x80000000) | (gMersenneState[k + 1] & 0x7FFFFFFF);
            gMersenneState[k] = (y >> 1) ^ gMersenneState[k - 0xE3] ^ gRandomMag01[y & 1];
        }
        u32 y = (gMersenneState[0x26F] & 0x80000000) | (gMersenneState[0] & 0x7FFFFFFF);
        gRandomIndex = 0;
        gMersenneState[0x26F] = gMersenneState[0x18C] ^ (y >> 1) ^ gRandomMag01[y & 1];
    }
    u32 y = gMersenneState[gRandomIndex];
    gRandomIndex += 1;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    return y ^ (y >> 18);
}

// 0x80143974
// CRC-32 (reflected, poly 0xEDB88320) of len bytes at data, continuing from seed. NULL data gives 0.
// Length is compared as signed (ble in the asm): len <= 0 returns the seed unchanged.
u32 Crc32Update(s32 seed, void* data, u32 len) {
    const u8* buf = (const u8*)data;
    if (buf == NULL) return 0;
    u32 c = (u32)seed ^ 0xFFFFFFFFu;
    if ((s32)len > 0) {
        for (u32 i = 0; i < len; i++) {
            c = (c >> 8) ^ gCrc32Table[(c ^ buf[i]) & 0xFF];
        }
    }
    return c ^ 0xFFFFFFFFu;
}

// 0x80143A5C
// Case-folded CRC32 of a string (up to 0x3FF chars): maps bytes through the locale case table, then
// runs the standard table CRC. Returns 0 for NULL or too long strings.
u32 Crc32CaseFolded(const char* s) {
    char buf[0x400];
    if (s == NULL) return 0;
    u32 len = (u32)strlen(s);
    if (len >= 0x400) return 0;
    u8* locale = *(u8**)(lbl_803B4DD0 + 0x38);
    for (u32 i = 0; i < len; i++) {
        s8 c = (s8)s[i];
        if (c >= 0) c = (s8)(*(u8**)(locale + 0xC))[c];
        buf[i] = c;
    }
    buf[len] = 0;
    s32 n = (s32)strlen(buf);
    u32 crc = 0xFFFFFFFFu;
    for (s32 i = 0; i < n; i++) {
        crc = (crc >> 8) ^ gCrc32Table[(crc ^ (u8)buf[i]) & 0xFF];
    }
    return crc ^ 0xFFFFFFFFu;
}

// 0x80144C60
// Normalises three basis vectors (at +0, +0xC, +0x18) and re-orthogonalises them with cross
// products, keeping the two best-aligned axes: the axis with the smallest |dot of the other two|
// is rebuilt last. Writes the result back.
void Basis_Orthonormalize(f32* basis) {
    Vec3 v0, v1, v2, tmp;
    f32 len0, len1, len2;
    f32 z0, z1, z2;
    f32 d0, d1, d2;
    f32 a0, a1, a2;

    fn_800636A0();
    fn_800636A0();
    fn_800636A0();
    Vec3NormalizeGetLength(&v0, (Vec3*)basis, &len0);
    Vec3NormalizeGetLength(&v1, (Vec3*)(basis + 3), &len1);
    Vec3NormalizeGetLength(&v2, (Vec3*)(basis + 6), &len2);
    ScalarZero(&z0);
    if (fn_80058BE8(&len0, &z0) != 0) {
        ScalarZero(&z1);
        if (fn_80058BE8(&len1, &z1) != 0) {
            ScalarZero(&z2);
            if (fn_80058BE8(&len2, &z2) != 0) {
                Vec3Dot(&d0, &v1, &v2);
                ScalarAbs((u8*)&a0, (u8*)&d0);
                Vec3Dot(&d1, &v2, &v0);
                ScalarAbs((u8*)&a1, (u8*)&d1);
                Vec3Dot(&d2, &v0, &v1);
                ScalarAbs((u8*)&a2, (u8*)&d2);
                if (ScalarLess(&a0, &a1) != 0) {
                    if (ScalarLess(&a0, &a2) != 0) {
                        Vec3CrossNormalized(&tmp, &v1, &v2);
                        Vec3Copy(&v0, &tmp);
                        Vec3CrossNormalized(&tmp, &v0, &v1);
                        Vec3Copy(&v2, &tmp);
                    } else {
                        Vec3CrossNormalized(&tmp, &v0, &v1);
                        Vec3Copy(&v2, &tmp);
                        Vec3CrossNormalized(&tmp, &v2, &v0);
                        Vec3Copy(&v1, &tmp);
                    }
                } else if (ScalarLess(&a1, &a2) != 0) {
                    Vec3CrossNormalized(&tmp, &v2, &v0);
                    Vec3Copy(&v1, &tmp);
                    Vec3CrossNormalized(&tmp, &v1, &v2);
                    Vec3Copy(&v0, &tmp);
                } else {
                    Vec3CrossNormalized(&tmp, &v0, &v1);
                    Vec3Copy(&v2, &tmp);
                    Vec3CrossNormalized(&tmp, &v2, &v0);
                    Vec3Copy(&v1, &tmp);
                }
            } else {
                Vec3CrossNormalized(&tmp, &v0, &v1);
                Vec3Copy(&v2, &tmp);
                Vec3CrossNormalized(&tmp, &v2, &v0);
                Vec3Copy(&v1, &tmp);
            }
        } else {
            Vec3CrossNormalized(&tmp, &v2, &v0);
            Vec3Copy(&v1, &tmp);
            Vec3CrossNormalized(&tmp, &v1, &v2);
            Vec3Copy(&v0, &tmp);
        }
    } else {
        Vec3CrossNormalized(&tmp, &v1, &v2);
        Vec3Copy(&v0, &tmp);
        Vec3CrossNormalized(&tmp, &v0, &v1);
        Vec3Copy(&v2, &tmp);
    }
    Vec3Copy((Vec3*)basis, &v0);
    Vec3Copy((Vec3*)(basis + 3), &v1);
    Vec3Copy((Vec3*)(basis + 6), &v2);
}

// 0x80145B00
// Euler angles (units of quarter turns, wrapped to 0..4) to a quaternion: builds the X, Y and Z
// half-angle quaternions and multiplies them as (Z * Y) * X.
void EulerToQuat(Quat* arg0, const Vec3* arg1) {
    f32 ax[3] = {1.0f, 0.0f, 0.0f};
    f32 ay[3] = {0.0f, 1.0f, 0.0f};
    f32 az[3] = {0.0f, 0.0f, 1.0f};

    f32 hx = 1.5707964f * (0.5f * WrapEuler(arg1->x));
    f32 cxw = cosf(hx);
    f32 sx = sinf(hx);
    f32 ax0 = sx * ax[0];
    f32 ax1 = sx * ax[1];
    f32 ax2 = sx * ax[2];

    f32 hy = 1.5707964f * (0.5f * WrapEuler(arg1->y));
    f32 cyw = cosf(hy);
    f32 sy = sinf(hy);
    f32 by0 = sy * ay[0];
    f32 by1 = sy * ay[1];
    f32 by2 = sy * ay[2];

    f32 hz = 1.5707964f * (0.5f * WrapEuler(arg1->z));
    f32 czw = cosf(hz);
    f32 sz = sinf(hz);
    f32 cz0 = sz * az[0];
    f32 cz1 = sz * az[1];
    f32 cz2 = sz * az[2];

    f32 tx = ((cz1 * by2) + ((czw * by0) + (cz0 * cyw))) - (cz2 * by1);
    f32 tw = (((czw * cyw) - (cz0 * by0)) - (cz1 * by1)) - (cz2 * by2);
    f32 ty = (cz2 * by0) + ((cz1 * cyw) + ((czw * by1) - (cz0 * by2)));
    f32 tz = (cz2 * cyw) + (((czw * by2) + (cz0 * by1)) - (cz1 * by0));

    arg0->x = ((ty * ax2) + ((tw * ax0) + (tx * cxw))) - (tz * ax1);
    arg0->y = (tz * ax0) + ((ty * cxw) + ((tw * ax1) - (tx * ax2)));
    arg0->z = (tz * cxw) + (((tw * ax2) + (tx * ax1)) - (ty * ax0));
    arg0->w = (((tw * cxw) - (tx * ax0)) - (ty * ax1)) - (tz * ax2);
}

// 0x80146328
// Seeds a 31-word lagged-Fibonacci generator state (index at +0x7C) from a 32-bit seed.
void LaggedFibonacciRng_Seed(u32* arg0, u32 arg1) {
    s32 i;
    if (gLaggedFibonacciNextIndex[0] == -1) {
        for (i = 0; i < 31; i++) {
            gLaggedFibonacciNextIndex[i] = (i + 1) % 31;
            lbl_80376084[i] = (i + 0x18) % 31;
        }
    }
    u32 seed = arg1 ^ 0xBA530000u ^ 0xBA11u;
    u8 k = (u8)(seed ^ (seed >> 8) ^ ((seed >> 24) ^ (seed >> 16)));
    for (i = 0; i < 31; i++) {
        arg0[i] = gCrc32Table[k];
        k++;
    }
    arg0[0] ^= seed;
    for (i = 1; i < 31; i++) {
        arg0[i] ^= arg0[i - 1];
    }
    *(s32*)((u8*)arg0 + 0x7C) = 0;
    for (i = 0; i < 31; i++) {
        s32 cur = *(s32*)((u8*)arg0 + 0x7C);
        s32 a = lbl_80376084[cur];
        s32 b = gLaggedFibonacciNextIndex[cur];
        *(s32*)((u8*)arg0 + 0x7C) = b;
        arg0[b] += arg0[a];
    }
}

// 0x80146808
// Opens a file (path, mode) through the stdio wrapper and stores the handle at +4 and its
// size at +8; in the alternate mode (global == 1, mode lacks 'w') it uses the sub-reader at +0xC.
s32 FileStream_Open(u8* p, const char* path, const char* mode) {
    s32 kind = *(s32*)lbl_805F91E0;
    s32 size;
    *(s32*)(p + 0x0) = kind;
    *(void**)(p + 0x4) = NULL;
    if (kind == 1 && fn_80338BC0((char*)mode, lbl_805F91E8) == NULL) {
        return FileStream_NormalizePath(p + 0xC, path);
    }
    void* fp = UTF8ToUCS2String(path, mode);
    *(void**)(p + 0x4) = fp;
    if (fp == NULL) {
        return 0;
    }
    if (fp != NULL) {
        fn_80334458(fp, 0, 2);
        size = fn_80334290(*(void**)(p + 0x4));
    } else if (*(s32*)(p + 0x0) == 1) {
        size = DvdStream_Seek(p + 0xC, 2, 0);
    } else {
        size = 0;
    }
    void* fp2 = *(void**)(p + 0x4);
    *(s32*)(p + 0x8) = size;
    if (fp2 != NULL) {
        fn_80334458(fp2, 0, 0);
        fn_80334290(*(void**)(p + 0x4));
    } else if (*(s32*)(p + 0x0) == 1) {
        DvdStream_Seek(p + 0xC, 0, 0);
    }
    return 1;
}
}

// 0x80146A58
// Returns the word at +0x48 when the word at +0x0 is 1, else the word at +0x8.
extern "C" s32 FileStream_GetSize(u8* a3) {
    if (*(s32*)(a3 + 0x0) == 1) {
        return *(s32*)(a3 + 0x48);
    }
    return *(s32*)(a3 + 0x8);
}

extern "C" {
// Copies the path with backslashes turned into slashes, then resolves it.
// 0x80146A7C
s32 FileStream_NormalizePath(u8* p, const char* path) {
    char buf[0x404];
    char* c;

    strcpy(buf, path);
    for (c = buf; *c != 0; c++) {
        if (*c == 0x5C) *c = 0x2F;
    }
    if (DVDOpen(buf, p) == 0) return 0;
    *(s32*)(p + 0x48) = 0;
    *(s32*)(p + 0x3C) = *(s32*)(p + 0x34);
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x44) = 0;
    *(s32*)(p + 0x4C) = 0;
    *(s32*)(p + 0x50) = 0;
    return 1;
}

// 0x801472A8
// Applies the update list (gPadRegUpdateList, gPadRegUpdateCount entries of two u16 register ids): combines the
// current values of the two registers (kind in the top 3 bits: 0 plain, 1 bit, 2 float) and writes the
// result to the second register.
void PadReg_ApplyUpdateList(void) {
    s32 count = gPadRegUpdateCount;
    u8* e = gPadRegUpdateList;
    for (s32 i = 0; i < count; i++, e += 4) {
        u32 a = (u32)PadRegRead(gPadRegTable, *(u16*)(e + 0));
        u32 b = (u32)PadRegRead(gPadRegTable, *(u16*)(e + 2));
        u32 kb = b >> 29;
        u32 ka = a >> 29;
        u32 out = b;
        if (kb == 0) {
            out = a;
        } else if (kb == 1) {
            if (ka == 1) {
                out = (((a & 1) | (b & 1)) != 0) | 0x20000000;
            } else if (ka == 2) {
                f32 f0 = (b & 1) ? lbl_805FF080 : lbl_805FF084;
                out = PackClamped(BitsToF32(a << 3), f0);
            }
        } else if (kb == 2) {
            if (ka == 1) {
                f32 f0 = (a & 1) ? lbl_805FF080 : lbl_805FF084;
                out = PackClamped(BitsToF32(b << 3), f0);
            } else if (ka == 2) {
                out = PackClamped(BitsToF32(a << 3), BitsToF32(b << 3));
            }
        }
        PadRegWrite(gPadRegTable, *(u16*)(e + 2), (s32)out);
    }
}

// 0x80147554
// Pad edge query: the button is held in the current register table but not in the spare one.
BOOL PadButtonPressedEdge(s32 button) {
    if (PadEntryHeld(gPadRegTableSpare, button)) {
        return 0;
    }
    return PadEntryHeld(gPadRegTable, button) != 0;
}

// 0x8014762C
// Button released: held in the spare (previous) register table and not held in the current one.
s32 PadButtonReleasedEdge(s32 button) {
    if (RegisterHeld(gPadRegTableSpare, button) == 0) return 0;
    return RegisterHeld(gPadRegTable, button) == 0;
}

// 0x80147704
// Reads a stick from its register entry (top 3 bits must be 3): bits 0-15 are the angle (signed, 1/4096
// of a half turn per step), bits 16-28 the magnitude (0..8191, scaled to 0..1). Writes x and y, or
// zeros when the entry is not a stick.
void StickRead(s32 arg0, f32* x, f32* y) {
    u32 v = (u32)PadRegRead(gPadRegTable, arg0);
    if ((v >> 29) != 3) {
        *x = 0.0f;
        *y = 0.0f;
        return;
    }
    f32 angle = 0.00024414062f * (f32)(s16)(v & 0xFFFF);
    f32 mag = 0.00012208521f * (f32)((v >> 16) & 0x1FFF);
    *x = mag * (f32)cosf(1.5707964f * angle);
    *y = mag * (f32)sinf(1.5707964f * angle);
}

// 0x80147800
// Decodes a register-table entry as a float: the top 3 bits pick the encoding.
f32 PadRegReadFloat(s32 arg0) {
    u32 v = (u32)PadRegRead(gPadRegTable, arg0);

    switch (v >> 29) {
    case 1:
        return (v & 1) ? lbl_805FF080 : lbl_805FF084;
    case 2:
    case 4:
        return RegBitsToF32(v << 3);
    case 3:
        return lbl_805FF088 * (f32)(s32)((v >> 16) & 0x1FFF);
    default:
        return lbl_805FF084;
    }
}

// 0x801481FC
// Returns entry idx (0..3) of the 4-word table at gPadChannelState, or 0 if out of range.
s32 PadChannelState_Get(s32 idx) {
    if (idx < 0 || idx >= 4) {
        return 0;
    }
    return (&(*(s32*)gPadChannelState))[idx];
}

// 0x8014826C
// Sets up pad state: clears the pad block, hooks connect callbacks, inits register tables.
void PadInit(void) {
    s32 i;

    fn_8027FF24();
    memset(&(*(s32*)gPadChannelState), 0, 0x10);
    for (i = 0; i <= 3; i++) {
        WPADSetConnectCallback(i, Pad_WpadConnectCallback);
    }
    FrameCallbacks_Add((u8*)(uintptr_t)&PadReg_SwapTables);
    memset(gPadStreamBuffer, 0, 0xDA0);
    gPadRegTableSpare = gPadStreamBuffer;
    gPadRegTable = gPadStreamBuffer + 0x6D0;
    WiiInputHistories_Alloc(0x64, gPadStreamBuffer);
}

// 0x80148314
// Allocates the 4-entry particle pool (stride 0x1C) with arg0 slots of 0x84 bytes each.
void WiiInputHistories_Alloc(s32 arg0, u8* arg1) {
    s32 i = 0;
    s32 off = 0;
    gWiiInputHistories = fn_8032F028(MemAllocSmall(0x80), (void*)WiiInputHistory_Construct, (void*)WiiInputHistory_Delete, 0x1C, 4);
    do {
        u8* e = (u8*)gWiiInputHistories + off;
        *(s32*)(e + 0xC) = arg0;
        *(void**)(e + 0x4) = MemAllocSmall(arg0 * 0x84);
        i += 1;
        *(void**)(e + 0x8) = MemAllocSmall(*(s32*)(e + 0xC) * 4);
        off += 0x1C;
    } while (i < 4);
}
}

// Record initialisers.
// 0x801483CC
extern "C" void WiiInputHistory_Construct(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    *(s32*)(a3 + 20) = 0;
    *(s32*)(a3 + 24) = 1;
    *(void**)a3 = lbl_80376138;
}

extern "C" {
// 0x801483FC
// Base destructor: restores the vtable, frees the two owned buffers (+4, +8) and clears their slots;
// deletes the object when del > 0. Returns obj.
u8* WiiInputHistory_Delete(u8* obj, s32 del) {
    if (obj != NULL) {
        u8* buf = *(u8**)(obj + 0x4);
        *(void**)obj = lbl_8037617C;
        if (buf != NULL) {
            MemFreeSmall(buf);
            *(void**)(obj + 0x4) = NULL;
        }
        u8* buf2 = *(u8**)(obj + 0x8);
        if (buf2 != NULL) {
            MemFreeSmall(buf2);
            *(void**)(obj + 0x8) = NULL;
        }
        *(s32*)(obj + 0xC) = 0;
        if (del > 0) {
            operator_delete(obj);
        }
    }
    return obj;
}

// 0x80148498
// Resets a two-buffer record: frees both buffers, clears the count, frees the object if del > 0.
void * KPADRingBuffer_Delete(u8 * p, s32 del) {
    if (p != NULL) {
        u8 * buf4 = *(u8**)(p + 0x4);
        *(void**)(p + 0x0) = lbl_8037617C;
        if (buf4 != NULL) {
            MemFreeSmall(buf4);
            *(void**)(p + 0x4) = NULL;
        }
        {
            u8 * buf8 = *(u8**)(p + 0x8);
            if (buf8 != NULL) {
                MemFreeSmall(buf8);
                *(void**)(p + 0x8) = NULL;
            }
        }
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8014B1A8
// HSL (h, s, l fractions) -> packed color 0xAARRGGBB-style word: alpha 0xFF in the top byte,
// then the bytes of the three channels (r from h+1/3, g from h, b from h-1/3).
u32 HslToColor(f32 h, f32 s, f32 l) {
    f32 r, g, b;
    if (s == 0.0f) {
        r = g = b = 255.0f * l;
    } else {
        f32 q;
        if (l < 0.5f) {
            q = l * (1.0f + s);
        } else {
            q = (l + s) - (s * l);
        }
        f32 p = (2.0f * l) - q;
        r = 255.0f * HslChan(0.33333334f + h, p, q);
        g = 255.0f * HslChan(h, p, q);
        b = 255.0f * HslChan(h - 0.33333334f, p, q);
    }
    return 0xFF000000u | ((u32)(u8)(s32)b << 16) | ((u32)(u8)(s32)g << 8) | (u32)(u8)(s32)r;
}
}

extern "C" {
f32    fn_8033F1FC(f32 y, f32 x);                                    // 0x8033F1FC (atan2)

// gamepad polling
s32    KPADRead(s32 chan, u8* buf, s32 count);                    // 0x8027F504

s32    WPADProbe(s32 chan, u32* out);                              // 0x802728A4

u8*    WiiInputHistory_Get(s32 idx);                                         // 0x801483BC

s32    DWC_SetOwnStatusData(s32* args, s32 a, s32 b, s32 c, s32 d);      // 0x802E6528, signature guessed by draft_batch

extern u8   gAlertPlayer;

void   NetDriver_SetServerMode(s32 flag);

void   NetDriver_SetConnected(void* arg);

void   NetBattle_SetIsGuest(s32 a);

s32    DWC_GetNumConnectionHost(void);                                           // 0x802E9EE0

u8     DWC_GetMyAID(void);                                           // 0x802E9F3C

s32    DWC_SetRecvBuffer(u8 idx, u8* buf, s32 size);                      // 0x802F79BC

s32    fn_8033ADCC(s32* out);                                       // 0x8033ADCC (time)

extern u8   lbl_803F1068[];

extern s32  gMultiplayerLevel;
}

extern s32 lbl_805FB420;

extern s32 gIsPostMatchupScreen;

extern s32 gMPNameInputActive;

extern s32 lbl_805FB434;

// Raw bit pattern of a float.
static inline u32 FloatBits(f32 v) {
    u32 u;
    memcpy(&u, &v, sizeof(u));
    return u;
}

extern "C" {
// 0x8013A780
// Starts the multiplayer/online session when neither argument is set: reads each other
// player's 0x1000-byte block, and if the stored code is below our own, seeds the RNG and posts
// event 0x3D with a random 0-5 value; otherwise sets the alternate state.
void NetSession_Start(s32 arg0, s32 arg1) {
    OSLockMutex(gNetLock);
    s32 off = 0;
    gMultiplayerLevel = 0;
    if (arg0 == 0 && arg1 == 0) {
        s32 i = 0;
        while (i < DWC_GetNumConnectionHost()) {
            if (i != (s32)DWC_GetMyAID()) {
                u8* buf = lbl_803F1068 + off;
                off += 0x1000;
                DWC_SetRecvBuffer((u8)i, buf, 0x1000);
            }
            i++;
        }
        NetDriver_SetConnected((void*)1);
        bool start = false;
        if ((u32)(*(s32*)&gAlertPlayerWord) != 0x40) {
            u64 mine = DWC_CreateFriendKey(gNetPlayerData);
            u8* ent = gNetPlayerData + ((*(s32*)&gAlertPlayerWord) << 5);
            u64 stored = ((u64)*(u32*)(ent + 0x350) << 32) | *(u32*)(ent + 0x354);
            start = stored < mine;
        }
        if (start) {
            NetDriver_SetServerMode(1);
            srand((u32)fn_8033ADCC(NULL));
            if (Net_HasCurrentPacket() == 0) Net_PumpPackets();
            u8* ev = (u8*)EventPost(0x3D, NULL);
            if (ev != NULL) {
                gMultiplayerLevel = rand() % 6;
                *(s32*)(ev + 0x4) = gMultiplayerLevel;
            }
            NetBattle_SetIsGuest(0);
        } else {
            NetDriver_SetServerMode(0);
            NetBattle_SetIsGuest(1);
        }
    }
    OSUnlockMutex(gNetLock);
}

// 0x8013BB68
// Starts a matchup request under the connection lock: when the request is accepted, copies the
// two player-data words for the matchup slot and sends them with DWC_SetOwnStatusData.
void SendMatchupRequest(void) {
    s32 args[2];
    s32 res;
    u8* slot;

    MatchupCleanup();
    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;
    res = fn_802E9AB0(&gAlertPlayer, 1, 2, 0, (void*)NetSession_Start, 0, 0, 0);
    if (res != 0) {
        slot = gNetPlayerData + (gAlertPlayer << 5);
        gMatchupRequestPending = 1;
        args[1] = *(s32*)(slot + 0x354);
        (*(s32*)&gAlertPlayerWord) = (s32)gAlertPlayer;
        args[0] = *(s32*)(slot + 0x350);
        DWC_SetOwnStatusData(args, 8, args[1], gAlertPlayer, 1);
    }
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
}
}

// 0x8013BE74
BOOL GetMultiplayerLevel(void) {
    return gMultiplayerLevel;
}

// 0x8013E2D4
s32 WeArePostMatchupScreen(void) {
    return gIsPostMatchupScreen;
}

// 0x8013E744
void SetMyMonsterHitpoints(f32 f1) {
    gSelectedMonsterHealth = f1;
}

// 0x8013E74C
void SetMyMonsterEnergy(f32 f1) {
    gMyMonsterEnergy = f1;
}

// 0x8013E754
void SetMyMonsterAttack(f32 f1) {
    gMyMonsterAttack = f1;
}

// 0x8013E75C
void SetMyMonsterDefense(f32 f1) {
    gSelectedMonsterDefense = f1;
}

// 0x8013EC58
void EnterScientistNameDeInit(void) {
    gMPNameInputActive = 0;
}

// 0x8013EF6C
BOOL MPNameInput(void) {
    return gMPNameInputActive;
}

// 0x8013FC10
void InitRematchFlow(void) {
    gConnectionFlags = 0;
}

// 0x801403A0
void DisableHomeButton(void) {
    lbl_805FB434 = gAudioOverride;
    gAudioOverride = 1;
}

// 0x801403B4
void ReturnHomeButton(void) {
    gAudioOverride = lbl_805FB434;
}

// 0x80140828
void SetErrorType(BOOL a3) {
    lbl_805FB420 = a3;
}

// 0x80140830
BOOL GetErrorType(void) {
    return lbl_805FB420;
}

// 0x80140B48
void SetInterlabLink(BOOL a3) {
    lbl_805FB42C = a3;
}

// 0x80140B50
void SetMPSection(u32 a3) {
    (*(u32*)&gCurrentScreenHash) = a3;
}

// 0x80140CC4
void SetResponse(u32 a3) {
    (*(u32*)&gPendingResponseId) = a3;
}

// 0x80140CCC
BOOL GotResponse(void) {
    return (*(u32*)&gPendingResponseId) != 0;
}

// 0x8014205C
BOOL IsNetThreadRunning(void) {
    if ((*(u8**)&gNetDriver) == 0) return 1;
    return *(u8*)((*(u8**)&gNetDriver) + 0xB0) == 0;
}

// 0x80142490
u32 IsShowingError(void) {
    return gNetErrorShown;
}

extern "C" {
// 0x801479D0
// Polls the four Wii remote channels: reads up to 16 KPAD status records per channel, pushes them
// into the channel's history ring (0x84-byte entries), and converts the newest record into the
// register block at gPadRegTable + 0x400 + chan * 0xB4 (button bits as 0x2000000x words, analog values
// as float bits >> 3 with the top bit set). gPadChannelState[chan] gets the controller state
// (0 none, 6 plain remote, 7 with nunchuk-style stick, 8 other extension).
void Pad_PollRemotes(void) {
    u32 words[0x840 / 4];
    u8* buf = (u8*)words;

    for (s32 chan = 0; chan < 4; chan++) {
        s32 off = chan * 0xB4;
        s32* state = &gPadChannelState[chan];
        s32 n = KPADRead(chan, buf, 0x10);
        u8* ring = WiiInputHistory_Get(chan);
        if (ring != NULL) {
            *(s32*)(ring + 0x14) = n;
            for (s32 k = 0; k < n; k++) {
                s32 cap = *(s32*)(ring + 0xC);
                s32 head = (cap + *(s32*)(ring + 0x10) - 1) % cap;
                *(s32*)(ring + 0x10) = head;
                memcpy(*(u8**)(ring + 0x4) + head * 0x84, buf + (n - (k + 1)) * 0x84, 0x84);
                *(s32*)(*(u8**)(ring + 0x8) + head * 4) = *(s32*)(ring + 0x18);
                s32 serial = *(s32*)(ring + 0x18) + 1;
                *(s32*)(ring + 0x18) = serial;
                if (serial == 0) {
                    *(s32*)(ring + 0x18) = *(s32*)(ring + 0x18) + 1;
                }
            }
        }
        s8 err = *(s8*)(buf + 0x5D);
        if (n < 1 || err != 0) {
            if (err == -1) {
                memset(gPadRegTable + off + 0x400, 0, 0xB4);
                *state = 0;
            } else {
                memcpy(gPadRegTable + off + 0x400, gPadRegTableSpare + off + 0x400, 0xB4);
                u32 type = 0;
                if (WPADProbe(0, &type) == -1) {
                    *state = 0;
                }
            }
        } else {
            u8 ext = *(u8*)(buf + 0x5C);
            if (ext == 1) {
                *state = 7;
            } else if (ext == 2) {
                *state = 8;
            } else if (ext == 0xFD) {
                *state = 0;
            } else {
                *state = 6;
            }
            u32 hold = *(u32*)(buf + 0x0);
            u8* rec = gPadRegTable + off + 0x400;
            *(u32*)(rec + 0x00) = ((hold >> 3) & 1) | 0x20000000u;
            *(u32*)(rec + 0x04) = ((hold >> 2) & 1) | 0x20000000u;
            *(u32*)(rec + 0x08) = (hold & 1) | 0x20000000u;
            *(u32*)(rec + 0x0C) = ((hold >> 1) & 1) | 0x20000000u;
            *(u32*)(rec + 0x10) = ((hold >> 11) & 1) | 0x20000000u;
            *(u32*)(rec + 0x14) = ((hold >> 10) & 1) | 0x20000000u;
            *(u32*)(rec + 0x18) = ((hold >> 15) & 1) | 0x20000000u;
            *(u32*)(rec + 0x1C) = ((hold >> 4) & 1) | 0x20000000u;
            *(u32*)(rec + 0x20) = ((hold >> 12) & 1) | 0x20000000u;
            *(u32*)(rec + 0x24) = ((hold >> 9) & 1) | 0x20000000u;
            *(u32*)(rec + 0x28) = ((hold >> 8) & 1) | 0x20000000u;
            *(u32*)(rec + 0x2C) = (FloatBits(*(f32*)(buf + 0xC)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x30) = (FloatBits(*(f32*)(buf + 0x10)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x34) = (FloatBits(*(f32*)(buf + 0x14)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x38) = (FloatBits(*(f32*)(buf + 0x20)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x3C) = (FloatBits(*(f32*)(buf + 0x24)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x40) = (FloatBits((f32)*(s8*)(buf + 0x5E)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x44) = (FloatBits(*(f32*)(buf + 0x34)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x48) = (FloatBits(*(f32*)(buf + 0x38)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x4C) = (FloatBits(*(f32*)(buf + 0x48)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x50) = (FloatBits(*(f32*)(buf + 0x54)) >> 3) | 0x80000000u;
            *(u32*)(rec + 0x54) = (FloatBits(*(f32*)(buf + 0x58)) >> 3) | 0x80000000u;
            if (*state == 7) {
                *(u32*)(rec + 0x58) = ((hold >> 13) & 1) | 0x20000000u;
                *(u32*)(rec + 0x5C) = ((hold >> 14) & 1) | 0x20000000u;
                f32 sy = *(f32*)(buf + 0x64);
                f32 sx = *(f32*)(buf + 0x60);
                f32 ang = 0.63661975f * fn_8033F1FC(sy, sx);
                f32 len2 = sx * sx + sy * sy;
                f32 len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);   // original: frsqrte with two Newton steps
                u32 packed;
                if (len < 0.2f) {
                    packed = 0x60000000u;
                } else {
                    f32 t = (len - 0.2f) / 0.8f;
                    if (t < 0.0f) {
                        t = 0.0f;
                    } else if (t > 1.0f) {
                        t = 1.0f;
                    }
                    f32 scaled = 8191.0f * t;
                    s32 mag;
                    if ((s32)scaled < 0) {
                        mag = 0;
                    } else if ((s32)scaled > 0x1FFF) {
                        mag = 0x1FFF;
                    } else {
                        mag = (s32)scaled;
                    }
                    f32 bias = (ang < 0.0f) ? -0.5f : 0.5f;
                    packed = ((u32)mag << 16) | ((u32)(u16)(s32)(4096.0f * ang + bias) | 0x60000000u);
                }
                *(u32*)(rec + 0x60) = packed;
                *(u32*)(rec + 0x64) = (FloatBits(*(f32*)(buf + 0x68)) >> 3) | 0x80000000u;
                *(u32*)(rec + 0x68) = (FloatBits(*(f32*)(buf + 0x6C)) >> 3) | 0x80000000u;
                *(u32*)(rec + 0x6C) = (FloatBits(*(f32*)(buf + 0x70)) >> 3) | 0x80000000u;
            } else {
                *(u32*)(rec + 0x58) = 0;
                *(u32*)(rec + 0x5C) = 0;
                *(u32*)(rec + 0x60) = 0;
                *(u32*)(rec + 0x64) = 0;
                *(u32*)(rec + 0x68) = 0;
                *(u32*)(rec + 0x6C) = 0;
            }
            for (s32 o = 0x70; o <= 0xB0; o += 4) {
                *(u32*)(rec + o) = 0;
            }
        }
    }
}
}

#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash

extern "C" {
u32    Crc32CaseFolded(const char* s);                               // 0x80143A5C

BOOL   CreaturePreview_IsActive(void);                                                                       // 0x8013E464

u64     TimeStamp_ElapsedMicros(u8* timer);                              // 0x801425DC

extern u8   gPlayTimeTimer[];     // 0x805FB768 (static object)

extern s32  gPlayTimeHi;       // 0x805FB928

extern u32  gPlayTimeLo;       // 0x805FB92C

extern u8   lbl_805FB930;       // 0x805FB930
}

// C++ linkage: defined in small_8013.cpp outside extern "C".
void fn_8013A03C(void);

extern "C" {
void   DWC_SetBuddyFriendCallback(void* cb, s32 a);


void   MotionRecognizers_Update(void);                               // 0x801B327C

extern void* gMotionRecognizers;

u32    PadGetHeld(s32 chan);                                          // 0x801B9B98

void   StickRead(s32 channel, f32* x, f32* y);                        // 0x80147704

extern u8      gScriptCtx[];         // 0x803C4298 (+4: camera object, +0x38 controller)

u32   RandomU32(void);                                              // 0x80143460

extern u8*  lbl_805FB488;

extern u8 lbl_803E6CA0[];  // 0x803E6CA0 (vec3 global)

extern u8 lbl_803F22B8[];  // 0x803F22B8 (vec3 global)
}

extern "C++" const char gStrFileVersionError[];   // 0x80376980, file version error format

extern "C++" u8 gGame[];                        // 0x803B53A0

extern const char lbl_80375950[];               // SysSprintf format string

extern const char lbl_805F98FC[];     // 0x805F98FC (file mode string)

extern u8 gDiscAttentionCallback[];             // 0x805FB470 (function-pointer slot, called with 0)

extern "C" {
// Callee prototypes (C linkage).
s32  FileStream_Open(u8* file, const char* name, const char* mode);  // 0x80146808

s32  FileStream_Read(u8* p, void* a, s32 c);                         // 0x80146930 (src/engine/small_8014c.cpp)

void FileStream_Close(u8* p);                                         // 0x801469FC (src/engine/small_8014c.cpp)

BOOL   PadButtonHeld(s32 button);                                  // 0x801474EC

s32    PadButtonReleasedEdge(s32 button);                                    // 0x8014762C (button released)

s32    PadChannelState_Get(s32 chan);                                      // 0x801481FC

extern u32  gPadWords[];         // 0x80413410 (3 x 4 pad words: held, pressed, released)
}

extern s32 gNetShutdownPending;

extern u8 lbl_805FBBD9[];

extern f32 gNetMatchTimeLeft;

extern u8  lbl_806000D0[];

extern "C" void UIGroup_DisableHitTest(u32);

extern "C" void UIGroup_EnableHitTest(u32);

extern "C" void Net_Shutdown(void);

extern u8 gFlag805FB948;

extern "C" void ScriptCtx_RequestPause(u8*, s32, s32);

// Frees a slot list: zeroes its pointer array (count at +0, array at +4), then frees array and object.
static void FreeSlotList(u8* list) {
    s32 n = *(s32*)(list + 0x0);
    for (s32 i = 0; i < n; i++) {
        *(s32*)(*(u8**)(list + 0x4) + i * 4) = 0;
    }
    *(s32*)(list + 0x0) = 0;
    MemFreeSmall(*(u8**)(list + 0x4));
    operator_delete(list);
}

extern "C" {
// Builds a pad bit mask for one 16-button group starting at button index b: for each of the 14
// button slots (offsets 0xA, 0xB, 7, 5, 4, 6, 9, 8, 2, 1, 3, 0, 0xC, 0xD) calls test(slot) and sets
// the matching mask bit (0x10, 0x20, 0x200, 0x80, 0x40, 0x100, 0x800, 0x400, 1, 8, 2, 4, 0x1000,
// 0x2000).
static u32 PadMask(s32 (*test)(s32), s32 b) {
    u32 m = 0;
    if (test(b + 0xA)) m |= 0x10;
    if (test(b + 0xB)) m |= 0x20;
    if (test(b + 7)) m |= 0x200;
    if (test(b + 5)) m |= 0x80;
    if (test(b + 4)) m |= 0x40;
    if (test(b + 6)) m |= 0x100;
    if (test(b + 9)) m |= 0x800;
    if (test(b + 8)) m |= 0x400;
    if (test(b + 2)) m |= 0x1;
    if (test(b + 1)) m |= 0x8;
    if (test(b + 3)) m |= 0x2;
    if (test(b + 0)) m |= 0x4;
    if (test(b + 0xC)) m |= 0x1000;
    if (test(b + 0xD)) m |= 0x2000;
    return m;
}

static s32 PadTestHeld(s32 b) { return PadButtonHeld(b); }

static s32 PadTestPressed(s32 b) { return PadButtonPressedEdge(b); }
}

extern "C" {
// 0x8000CDF4
s32 IsGameFlowQuiting(void) {
    if (gQuitToMainMenuRequested != 0) {
        return 1;
    }
    return 0;
}
}

// 0x8004947C
extern "C" void fn_8004947C(void) { ScriptCtx_RequestPause(gScriptCtx, 16, 0x20CE505D); }

// 0x8010A374
extern "C" void fn_8010A374(void) {
    gFlag805FB948 = 0;
    Net_Shutdown();
}

extern "C" {
// 0x80122A10
// Registers a 32-bit handle in the active list at gGame+0x1C4 (count at +0x1C0, max 0xFF) and
// writes its slot index to p+0x40 (0xFF when the list is full).
void Game_RegisterHandle(u8* p, u32 handle) {
    u8* g = gGame;
    u8 count = g[0x1C0];
    for (u8 i = 0; i < count; i++) {
        if (*(u32*)(g + 0x1C4 + i * 4) == handle) {
            p[0x40] = i;
            return;
        }
    }
    for (u8 i = 0; i < count; i++) {
        if (*(u32*)(g + 0x1C4 + i * 4) == 0) {
            *(u32*)(g + 0x1C4 + i * 4) = handle;
            p[0x40] = i;
            return;
        }
    }
    if (count < 0xFF) {
        *(u32*)(g + 0x1C4 + count * 4) = handle;
        g[0x1C0] = (u8)(count + 1);
        p[0x40] = count;
        return;
    }
    char msg[256];
    SysSprintf(msg, lbl_80375950, 0xFF);
    p[0x40] = 0xFF;
}

// 0x80122B3C
// Resets the global vec3 to (0, 1, 0).
void fn_80122B3C(void) {
    *(f32*)(lbl_803E6CA0 + 0x0) = 0.0f;
    *(f32*)(lbl_803E6CA0 + 0x4) = 1.0f;
    *(f32*)(lbl_803E6CA0 + 0x8) = 0.0f;
}
}

// 0x80122B98
extern "C" void fn_80122B98(void*) {}

extern "C" {
// 0x80122BD8
// Polls one nunchuk (pad index at +0x18, valid 0..3): +0/+4/+8 = normalized stick direction,
// +0xC = stick magnitude clamped to 1, +0x10 = button bits (previous in +0x14).
void NunchukUpdate(void* nunchuk) {
    u8* n = (u8*)nunchuk;
    f32 sx;
    f32 sy;
    f32 len;
    f32 len2;
    f32 inv;
    f32 d[3];
    s32 pad = *(s32*)(n + 0x18);

    if (pad >= 0 && pad < 4) {
        *(f32*)(n + 0x0) = 0.0f;
        *(f32*)(n + 0x4) = 0.0f;
        *(f32*)(n + 0x8) = 0.0f;
        *(f32*)(n + 0xC) = 0.0f;
        *(s32*)(n + 0x14) = *(s32*)(n + 0x10);
        *(s32*)(n + 0x10) = 0;
        StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &sx, &sy);
        *(f32*)(n + 0x0) = sx;
        if (sx != sx) {
            *(f32*)(n + 0x0) = 0.0f;
        }
        *(f32*)(n + 0x4) = sy;
        if (sy != sy) {
            *(f32*)(n + 0x4) = 0.0f;
        }
        len2 = (*(f32*)(n + 0x8) * *(f32*)(n + 0x8)) +
               ((*(f32*)(n + 0x0) * *(f32*)(n + 0x0)) + (*(f32*)(n + 0x4) * *(f32*)(n + 0x4)));
        len = 0.0f;
        if (len2 == 0.0f) {
            d[2] = 0.0f;
            d[1] = 0.0f;
            d[0] = 0.0f;
        } else {
            len = sqrtf(len2);
            inv = 1.0f / len;
            d[0] = *(f32*)(n + 0x0) * inv;
            d[1] = *(f32*)(n + 0x4) * inv;
            d[2] = *(f32*)(n + 0x8) * inv;
        }
        *(f32*)(n + 0x0) = d[0];
        *(f32*)(n + 0x4) = d[1];
        *(f32*)(n + 0x8) = d[2];
        if (len >= 1.0f) {
            len = 1.0f;
        }
        *(f32*)(n + 0xC) = len;
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x40) {
            *(s32*)(n + 0x10) |= 1;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x100) {
            *(s32*)(n + 0x10) |= 2;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x200) {
            *(s32*)(n + 0x10) |= 4;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x80) {
            *(s32*)(n + 0x10) |= 8;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x20) {
            *(s32*)(n + 0x10) |= 0x10;
        }
    }
}
}

// The next three enable the group when the argument is 1, else disable it.
// 0x80139FD0
extern "C" void fn_80139FD0(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0x91198EF5);
        return;
    }
    UIGroup_EnableHitTest(0x91198EF5);
}

extern "C" {
// 0x8013A6F4
// Under the lock: when arg0 == 0, registers fn_8013A03C; then if arg1 is set, sets the movie
// player flag at +0xB1 (when it is already non-zero).
void fn_8013A6F4(s32 arg0, s32 arg1) {
    OSLockMutex(gNetLock);
    if (arg0 == 0) {
        DWC_SetBuddyFriendCallback((void*)fn_8013A03C, 0);
        if (arg1 != 0 && gNetDriver != NULL && *(u8*)((u8*)gNetDriver + 0xB1) != 0) {
            *(u8*)((u8*)gNetDriver + 0xB1) = 1;
        }
    }
    OSUnlockMutex(gNetLock);
}

// 0x80142358
// True when the HUD has the widget 0x28DCC9E9 but the other widget (0x1B6732BB) does not report
// a state, no combat part zones remain and CreaturePreview_IsActive is false.
BOOL fn_80142358(void) {
    BOOL result = FALSE;
    BOOL a = FALSE;
    BOOL b = FALSE;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* wa = ScreenSetFindWidget(set, 0x1B6732BBu);
        void* wb = ScreenSetFindWidget(set, 0x28DCC9E9u);
        if (wa != NULL) a = ScreenSet_HasScreen(set, wa);
        if (wb != NULL) b = TRUE;
    }
    if (gCombatPartZonesExpected <= 0 && !a && b && !CreaturePreview_IsActive()) result = TRUE;
    return result;
}
}

// 0x80142468
extern "C" u32 NetError_IsActive(void) { return gNetErrorActive; }

extern "C" {
// 0x80142498
// Resets the global vec3 to (0, 1, 0).
void fn_80142498(void) {
    *(f32*)(lbl_803F22B8 + 0x0) = 0.0f;
    *(f32*)(lbl_803F22B8 + 0x4) = 1.0f;
    *(f32*)(lbl_803F22B8 + 0x8) = 0.0f;
}
}

// 0x80146FB8
extern "C" void fn_80146FB8(u8* a3) {
    *(u16*)(a3 + 0x0) = 0;
    *(u16*)(a3 + 0x2) = 0;
    *(u16*)(a3 + 0x0) = 1;
    *(u32*)(a3 + 0x4) = 0;
}

extern "C" {
// 0x80146FD8
// Base destructor: unregisters the object from the global table at lbl_805FB488 (count at +0xA0,
// pointers from +0x20, compacting the list) when its id (u16 at +0) is nonzero, then frees if
// del > 0. Returns the object.
u8* fn_80146FD8(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (*(s32*)(arg0 + 0x4) != 0) {
            u16 id = *(u16*)(arg0 + 0x0);
            *(s32*)(arg0 + 0x4) = 0;
            *(s32*)(arg0 + 0x8) = 1;
            s32 found = (id != 0);
            if (found) {
                s32 f = 0;
                u8* t = lbl_805FB488;
                if (t != NULL) {
                    u32 n = *(u32*)(t + 0xA0);
                    for (u32 i = 0; i < n; i++) {
                        if (*(u8**)(t + 0x20 + i * 4) == arg0) {
                            f = 1;
                            break;
                        }
                    }
                }
                found = (f != 0);
            }
            if (found && lbl_805FB488 != NULL) {
                u8* t = lbl_805FB488;
                u32 n = *(u32*)(t + 0xA0);
                for (u32 i = 0; i < n; i++) {
                    if (*(u8**)(t + 0x20 + i * 4) == arg0) {
                        u8* slot = t + i * 4;
                        *(void**)(slot + 0x20) = NULL;
                        *(u32*)(t + 0xA0) = *(u32*)(t + 0xA0) - 1;
                        while (i < *(u32*)(t + 0xA0)) {
                            *(void**)(slot + 0x20) = *(void**)(slot + 0x24);
                            i++;
                            slot += 4;
                        }
                        *(void**)(t + *(u32*)(t + 0xA0) * 4 + 0x20) = NULL;
                        break;
                    }
                }
            }
        }
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}
}

// 0x80147130
extern "C" void fn_80147130(u8* a3) {
    *(u16*)(a3 + 0x0) = 0;
    *(u16*)(a3 + 0x2) = 0;
    *(u16*)(a3 + 0x0) = 2;
    *(u32*)(a3 + 0x4) = 0;
}

// 0x80148308
extern "C" void Pad_Shutdown(void) { FrameCallbacks_Remove((u8*)PadReg_SwapTables); }

// 0x801483BC
extern "C" u8* WiiInputHistory_Get(s32 a3) { return *(u8**)&gWiiInputHistories + a3 * 28; }

extern "C" {
// 0x8016B5E0
s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2) {
    u32 tagA = *(u32*)arg1;
    u32 tagB = *(u32*)(arg1 + 0x4);
    *(u8**)(arg0 + 0x4) = arg1;
    *(u8**)(arg0 + 0x0) = arg1;
    *(s32*)(arg0 + 0x8) = arg2;
    *(u8**)(arg0 + 0x4) = arg1 + 8;
    if (tagA != 0x53473231u || tagB != 0x57493030u) {  // "SG21", "WI00"
        char buf[0x10C];
        s32 a0 = (s8)(u8)(tagA >> 24);
        s32 a1 = (s8)(u8)(tagA >> 16);
        s32 a2 = (s8)(u8)(tagA >> 8);
        s32 a3 = (s8)(u8)tagA;
        s32 b0 = (s8)(u8)(tagB >> 24);
        s32 b1 = (s8)(u8)(tagB >> 16);
        s32 b2 = (s8)(u8)(tagB >> 8);
        s32 b3 = (s8)(u8)tagB;
        SysSprintf(buf, gStrFileVersionError, a0, a1, a2, a3, b0, b1, b2, b3,
                   'S', 'G', '2', '1', 'W', 'I', '0', '0');
        return 0;
    }
    return 1;
}

// 0x801B31F0
void MotionRecognizers_Shutdown(void) {
    FrameCallbacks_Remove((u8*)MotionRecognizers_Update);
    u8* list = (u8*)gMotionRecognizers;
    if (list != NULL) {
        FreeSlotList(list);
        gMotionRecognizers = NULL;
    }
}

// 0x801B9278
// Per-frame pad state update for a UI input block (dt in f1 is clamped to [0, 0.0333]).
// Layout: +0 u32 button mask (this block's pad), +4/+8 f32 stick scale x/y, +0xC u32 buttons now,
// +0x10 u32 buttons previous, +0x14 f32 idle time, +0x18 s32 pad index, +0x24 + 0xC*i (i<=64)
// entries whose bit 0 is cleared each frame, +0x328/+0x32C f32 stick x/y, +0x330 u8 disable flag.
void InputBlockUpdate(u8* p, f32 dt) {
    f32 step = 0.0f;
    if (dt >= 0.0f) {
        step = 0.0333f;
        if (dt <= 0.0333f) {
            step = dt;
        }
    }
    s32 idx = *(s32*)(p + 0x18);
    *(u32*)(p + 0x10) = *(u32*)(p + 0xC);
    u32 padMask;
    if (idx < 0 || idx >= 4) {
        padMask = 0;
    } else {
        padMask = gPadWords[idx];
    }
    *(u32*)(p + 0xC) = padMask & *(u32*)(p + 0);
    StickRead(*(s32*)(p + 0x18) * 0x10 + 0xE, (f32*)(p + 0x328), (f32*)(p + 0x32C));
    *(f32*)(p + 0x328) = *(f32*)(p + 0x328) * *(f32*)(p + 4);
    *(f32*)(p + 0x32C) = *(f32*)(p + 0x32C) * *(f32*)(p + 8);
    for (s32 i = 0; i <= 0x40; i++) {
        *(u32*)(p + 0x24 + i * 0xC) &= 0xFFFFFFFEu;
    }
    s32 xActive = 1;
    s32 active = 1;
    if (*(u32*)(p + 0xC) == 0) {
        f32 x = *(f32*)(p + 0x328);
        if (x > -0.0001f && x < 0.0001f) {
            xActive = 0;
        }
    }
    if (xActive == 0) {
        f32 y = *(f32*)(p + 0x32C);
        if (y > -0.0001f && y < 0.0001f) {
            active = 0;
        }
    }
    if (active != 0) {
        *(f32*)(p + 0x14) = 0.0f;
    } else {
        *(f32*)(p + 0x14) = *(f32*)(p + 0x14) + step;
    }
    if (*(u8*)(p + 0x330) != 0) {
        *(u32*)(p + 0xC) = 0;
        *(f32*)(p + 0x328) = 0.0f;
        *(f32*)(p + 0x32C) = 0.0f;
    }
}

// 0x801B94F8
// Input-bit mask for button id (0..22): ids 1..16 give the same mask as ButtonToMask; ids 17..22
// pick a record index (0, 8, 4, 0xC, 0x14, 0x10 for ids 17..22; word at obj + idx * 12 + 0x1C) whose
// value is OR-ed in. Other ids give 0.
u32 InputButtonMask(void* obj, u32 flags) {
    u32 mask = 0;
    s32 rec = 0x41;
    switch (flags) {
    case 1:  mask |= 0x40; break;
    case 2:  mask |= 0x80; break;
    case 3:  mask |= 0x100; break;
    case 4:  mask |= 0x200; break;
    case 5:  mask |= 0x1; break;
    case 6:  mask |= 0x2; break;
    case 7:  mask |= 0x4; break;
    case 8:  mask |= 0x8; break;
    case 9:  mask |= 0x20; break;
    case 10: mask |= 0x10; break;
    case 11: mask |= 0x800; break;
    case 12: mask |= 0x400; break;
    case 13: mask |= 0x3C0; break;
    case 14: mask |= 0xF; break;
    case 15: mask |= 0x30; break;
    case 16: mask |= 0xFFF; break;
    case 17: rec = 0; break;
    case 18: rec = 8; break;
    case 19: rec = 4; break;
    case 20: rec = 0xC; break;
    case 21: rec = 0x14; break;
    case 22: rec = 0x10; break;
    default: break;
    }
    if (rec != 0x41) {
        mask |= *(u32*)((u8*)obj + rec * 12 + 0x1C);
    }
    return mask;
}

// 0x801B95EC
// Rebuilds the pad word arrays gPadWords[chan] (held), [4 + chan] (pressed), [8 + chan]
// (released) for the four pad channels from the per-button queries; a channel that
// PadChannelState_Get reports as unavailable gets zeros. Each channel owns 16 button indices.
void InputRebuildPadWords(void) {
    for (s32 chan = 0; chan < 4; chan++) {
        s32 b = chan * 0x10;
        if (PadChannelState_Get(chan) == 0) {
            gPadWords[chan] = 0;
            gPadWords[4 + chan] = 0;
            gPadWords[8 + chan] = 0;
        } else {
            gPadWords[chan] = PadMask(PadTestHeld, b);
            gPadWords[4 + chan] = PadMask(PadTestPressed, b);
            gPadWords[8 + chan] = PadMask(PadButtonReleasedEdge, b);
        }
    }
}

// 0x801BCD88
// Midpoint displacement of the bolt's points between indices lo and hi (points are 0xC bytes
// apart from +0x4C): the middle point is the average of the ends plus a random offset in
// +-(scale * obj[0x34] * proto[0x4C]), then both halves recurse with a quarter of the scale.
void Lightning_DisplaceBolt(u8* obj, s32 lo, s32 hi, f32 scale) {
    s32 span = hi - lo;
    s32 mid = lo + ((s32)(((u32)span >> 31) + span) >> 1);
    if (span <= 1) return;

    u8* ph = obj + hi * 0xC;
    u8* pl = obj + lo * 0xC;
    f32 amp = scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
    f32 sx = *(f32*)(pl + 0x4C) + *(f32*)(ph + 0x4C);
    f32 sy = *(f32*)(pl + 0x50) + *(f32*)(ph + 0x50);
    f32 sz = *(f32*)(pl + 0x54) + *(f32*)(ph + 0x54);
    f32 hx = sx * 0.5f;
    f32 hy = sy * 0.5f;
    f32 hz = sz * 0.5f;
    f32 ox = (amp * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp;
    f32 oy = (amp * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp;
    u8* pm = obj + mid * 0xC;
    f32 r = 2.0f * (2.3283064e-10f * (f32)RandomU32());
    *(f32*)(pm + 0x4C) = hx + ox;
    *(f32*)(pm + 0x50) = hy + oy;
    f32 oz = (amp * r) - amp;
    *(f32*)(pm + 0x54) = hz + oz;
    if (span <= 2) return;

    // Lower half (lo..mid).
    s32 span2 = mid - lo;
    s32 mid2 = lo + ((s32)(((u32)span2 >> 31) + span2) >> 1);
    if (span2 > 1) {
        f32 ax = *(f32*)(pl + 0x4C) + *(f32*)(pm + 0x4C);
        f32 ay = *(f32*)(pl + 0x50) + *(f32*)(pm + 0x50);
        f32 az = *(f32*)(pl + 0x54) + *(f32*)(pm + 0x54);
        f32 amp2 = 0.5f * scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
        f32 bx = ax * 0.5f;
        f32 by = ay * 0.5f;
        f32 bz = az * 0.5f;
        f32 px = (amp2 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp2;
        f32 py = (amp2 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp2;
        u8* pq = obj + mid2 * 0xC;
        f32 r2 = 2.0f * (2.3283064e-10f * (f32)RandomU32());
        *(f32*)(pq + 0x4C) = bx + px;
        *(f32*)(pq + 0x50) = by + py;
        *(f32*)(pq + 0x54) = bz + ((amp2 * r2) - amp2);
        if (span2 > 2) {
            Lightning_DisplaceBolt(obj, lo, mid2, 0.5f * (0.5f * scale));
            Lightning_DisplaceBolt(obj, mid2, mid, 0.5f * (0.5f * scale));
        }
    }

    // Upper half (mid..hi).
    s32 span3 = hi - mid;
    s32 mid3 = mid + ((s32)(((u32)span3 >> 31) + span3) >> 1);
    if (span3 > 1) {
        u8* pm2 = obj + mid * 0xC;
        f32 ax = *(f32*)(pm + 0x4C) + *(f32*)(ph + 0x4C);
        f32 ay = *(f32*)(pm2 + 0x50) + *(f32*)(ph + 0x50);
        f32 az = *(f32*)(pm2 + 0x54) + *(f32*)(ph + 0x54);
        f32 amp3 = 0.5f * scale * *(f32*)(obj + 0x34) * *(f32*)(*(u8**)obj + 0x4C);
        f32 bx = ax * 0.5f;
        f32 by = ay * 0.5f;
        f32 bz = az * 0.5f;
        f32 px = (amp3 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp3;
        f32 py = (amp3 * (2.0f * (2.3283064e-10f * (f32)RandomU32()))) - amp3;
        u8* pq = obj + mid3 * 0xC;
        f32 r3 = 2.0f * (2.3283064e-10f * (f32)RandomU32());
        *(f32*)(pq + 0x4C) = bx + px;
        *(f32*)(pq + 0x50) = by + py;
        *(f32*)(pq + 0x54) = bz + ((amp3 * r3) - amp3);
        if (span3 > 2) {
            Lightning_DisplaceBolt(obj, mid, mid3, 0.5f * (0.5f * scale));
            Lightning_DisplaceBolt(obj, mid3, hi, 0.5f * (0.5f * scale));
        }
    }
}

// 0x801E5F48
// Looks up a named entry: hashes the first 0x37 chars of name, then scans the 0x18-byte entries of the
// table at obj+0x7B4 (base at +0, count at +4) for one whose key matches and whose hash matches. Returns its value at +8.
s32 SirLoader_GetFileSize(u8* obj, const char* name, u32 key) {
    char buf[0x38];
    const char* src = name;
    u32 n = 0;
    memset(buf, 0, 0x38);
    while (*src != '\0' && n < 0x38) {
        buf[n] = *src;
        src++;
        n++;
    }
    buf[0x37] = '\0';
    u32 hash = Crc32CaseFolded(buf);

    u8* tbl = *(u8**)(obj + 0x7B4);
    u8* base = *(u8**)tbl;
    u32 count = *(u32*)(tbl + 4);
    u8* found = NULL;
    for (u32 i = 0; i < count; i++) {
        u8* e = base + i * 0x18;
        if (key == *(u32*)e && hash == *(u32*)(e + 0xC)) {
            found = e;
            break;
        }
    }
    if (found == NULL) {
        return 0;
    }
    return *(s32*)(found + 0x8);
}

// 0x801EB704
// Tail call to the string hash function.
u32 StringHash(const char* s) {
    return Crc32CaseFolded(s);
}

// 0x801F052C
void PlayTimeStopwatch_Latch(void) {
    u64 ret = TimeStamp_ElapsedMicros(gPlayTimeTimer);
    gPlayTimeHi = (s32)(u32)(ret >> 32);
    gPlayTimeLo = (u32)ret;
    lbl_805FB930 = 0;
}
}

// 0x801F38F0
extern "C" s32 Net_IsShutdownPending(void) {
    return gNetShutdownPending;
}

// The next two pick one of two constants for the same cell.
// 0x801F57AC
extern "C" void NetMatchTimer_Start(void) { gNetMatchTimeLeft = *(f32*)lbl_806000D0; }

extern "C" {
// 0x80204978
// Opens the named file in read-binary mode and, if that works, reads one item and closes it.
// Otherwise calls the function stored in gDiscAttentionCallback with 0 (when it is set).
void ReadFileOrReportDisc(const char* name) {
    u8 file[0x60];      // file handle block (size from the stack frame)
    s32 sp8;

    if (FileStream_Open(file, name, lbl_805F98FC) != 0) {
        FileStream_Read(file, &sp8, 1);
        FileStream_Close(file);
        return;
    }
    {
        void* cb = *(void**)gDiscAttentionCallback;
        if (cb != NULL) {
            ((void (*)(s32))cb)(0);
        }
    }
}
}

// 0x80220A1C
extern "C" void fn_80220A1C(s32 a3) {
    *(u8*)lbl_805FBBD9 = (u8)a3;
}

extern "C" {
void   FrameCallbacks_Add(u8* cb);                             // 0x80142878

void    MotionRecognizer_UpdateTree(s32 word, f32 t);                                                              // 0x801B3494
}

extern "C" {
// 0x801B313C
void MotionRecognizers_Init(void) {
    u8* list = (u8*)gMotionRecognizers;
    if (list != NULL) {
        FreeSlotList(list);
    }
    list = (u8*)MemAllocCounted(8);
    if (list != NULL) {
        *(s32*)(list + 0x0) = 0;
        *(void**)(list + 0x4) = MemAllocSmall(0x80);
    }
    gMotionRecognizers = list;
    FrameCallbacks_Add((u8*)MotionRecognizers_Update);
}

// 0x801B327C
// Sends the world frame delta (gWorldState +0xC) to each entry of the global list at gMotionRecognizers.
void MotionRecognizers_Update(void) {
    u8* list = (u8*)gMotionRecognizers;
    if (list == NULL) return;
    f32 t = *(f32*)(gWorldState + 0xC);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(list + 0x0)) {
        MotionRecognizer_UpdateTree(*(s32*)(*(u8**)(list + 0x4) + off), t);
        off += 4;
        i += 1;
    }
}

// 0x801B3308
u8* MotionRecognizers_GetList(void) {
    return (u8*)gMotionRecognizers;
}
}
