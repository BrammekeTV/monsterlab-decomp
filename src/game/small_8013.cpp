// Small functions in 0x8013xxxx (online friends list, matchup).
#include <string.h>

#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  operator_delete(void* p);                                  // 0x801D426C
void  OSLockMutex(u8* p);                                        // 0x8023A5B0
void  OSUnlockMutex(u8* p);                                        // 0x8023A68C
void  StatusFlags_Clear(s32 flags);                                    // 0x801F5714
void  NetDriver_SetConnected(void* arg);                                    // 0x801F5734
void  NetDriver_SetServerMode(s32 flag);                                     // 0x801F51DC
void* EventPost(s32 id, void* flags);                              // 0x801F3918
void  __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c); // 0x8032F1E8
void  fn_801399E8(void);                                         // 0x801399E8
void  FriendList_Scroll(s32 step);                                     // 0x8013ADD8 (friends list scroll step)
s32   UIScreen_RemoveFocusEntry(void* sets, void* widget);                     // 0x8018CF1C
void  ScreenSets_CloseSet(void* sets, s32 idx);                          // 0x8018D648
s32   DWC_GetFriendNum(u8* p, s32 n);                                 // 0x802E64A0
void  book_Init(u8* p);                                        // 0x80116CA8
u8*   fn_80116D00(u8* p, s32 del);                               // 0x80116D00
void  __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8

extern "C++" void* gScreenSets;           // 0x805FB654
extern f32   gFrameTime;            // 0x805FB918
extern u8    gConnectionLock[];        // 0x80556AB0 (connection lock object)
extern u8    gNetLock[];        // 0x80556AC8 (lock object)
extern u8    gNetPlayerData[];        // 0x80556E80 (player data block)
extern s32   gConnectionNesting;          // 0x805FBB48 (connection nesting counter)
extern u8* gSaveSystem;        // 0x805FBBE0 (save block pointer)
extern void* gNetDriver;          // 0x805FB964 (object with flag at +0xB1)
extern s32   gFriendListScrollActive;          // 0x805FB350 (scroll active)
extern s32   gFriendListScrollDir;          // 0x805FB354 (scroll direction)
extern f32   gFriendListScrollTimer;          // 0x805FB358 (scroll repeat timer)
extern s32   gFriendListIndex;          // 0x805FB35C (list index)
extern s32   gFriendListScrollOffset;          // 0x805FB360 (list scroll offset)
extern s32   gConnectionState;          // 0x805FB368 (connection state, cleared on connect)
extern s32   gFriendsLoginSucceeded;          // 0x805FB36C
extern s32   lbl_805FB370;          // 0x805FB370
extern s32   gFriendsLoginFinished;          // 0x805FB374
extern s32   gMatchupRequestPending;          // 0x805FB378
extern s32   gLoginResultHandled;          // 0x805FB37C
extern s32   lbl_805FB384;          // 0x805FB384
extern u32   gFriendDisplayOrder[];        // 0x803F0E30 (slot table)
extern u32   gFriendSlotFlags[];        // 0x803F0F30 (flag table, indexed by slot table value)
extern f32   lbl_803F0CD0[3];       // 0x803F0CD0 (three float slots)
extern u8    gCollectedTriangles[];        // 0x803EA0D0 (object passed to __construct_array)
extern f32   lbl_803F2068[3];       // 0x803F2068 (three float slots)
extern u8    lbl_803F103C[];        // 0x803F103C (global object)
extern u8    lbl_803F1030[];        // 0x803F1030 (global object handle)
extern f32   lbl_805FEF68;          // 0x805FEF68 (float constant)
extern f32   lbl_805FEF6C;          // 0x805FEF6C (float constant)
extern f32   lbl_805FEF90;          // 0x805FEF90 (float constant, zero)
extern f32   lbl_805FEF94;          // 0x805FEF94 (float constant, scroll timer reset)
extern f32   lbl_805FEF98;          // 0x805FEF98 (float constant, scroll timer start)
extern f32   lbl_805FEF9C;          // 0x805FEF9C (float constant)
}

// 0x80132BD8
// Clears the three screen-set widgets listed at obj+0x14 (each entry's widget at +0x100),
// then resets the three screen sets.
extern "C" void fn_80132BD8(u8* p) {
    for (s32 i = 0; i < 3; i++) {
        u8* slot = *(u8**)(p + 0x14 + i * 4);
        if (slot != 0) {
            UIScreen_RemoveFocusEntry(gScreenSets, *(void**)(slot + 0x100));
        }
    }
    for (s32 i = 0; i < 3; i++) {
        ScreenSets_CloseSet(gScreenSets, i);
    }
}

// 0x801330E4
// Looks through the three pointer slots at p+0x14 for one whose id (+0x18) matches the key's
// id (+0x18). A match is cleared and the address of the slot's index (p + 4*k) is returned;
// otherwise p is returned.
u8* World_ClearZoneSlot(u8* p, u8* key) {
    s32 want = *(s32*)(key + 0x18);
    for (s32 k = 0; k < 3; k++) {
        u8* elem = *(u8**)(p + 0x14 + k * 4);
        if (elem != 0 && *(s32*)(elem + 0x18) == want) {
            *(void**)(p + 0x14 + k * 4) = 0;
            return p + k * 4;
        }
    }
    return p;
}

// 0x80135300
// Deleting-destructor tail: frees p when del > 0 (no base destructor); returns p.
u8* fn_80135300(u8* p, s32 del) {
    if (p != 0 && del > 0) operator_delete(p);
    return p;
}

// 0x80135340
// Deleting-destructor tail: frees p when del > 0 (no base destructor); returns p.
u8* fn_80135340(u8* p, s32 del) {
    if (p != 0 && del > 0) operator_delete(p);
    return p;
}

// 0x80135380
// Deleting-destructor tail: frees p when del > 0 (no base destructor); returns p.
u8* fn_80135380(u8* p, s32 del) {
    if (p != 0 && del > 0) operator_delete(p);
    return p;
}

// 0x801399AC
// Sets up the three-float state at lbl_803F0CD0 (values A, B, A) and starts the
// __construct_array animation on gCollectedTriangles with fn_801399E8 as its callback.
void CollectedTriangles_StaticInit(void) {
    lbl_803F0CD0[0] = lbl_805FEF6C;
    lbl_803F0CD0[1] = lbl_805FEF68;
    lbl_803F0CD0[2] = lbl_805FEF6C;
    __construct_array(gCollectedTriangles, fn_801399E8, (void (*)(void*, s32))0, 0x48, 0x180);
}

// 0x8013A03C
// Under the lock at gNetLock: sends a flow signal, and sets the flag at +0xB1 of the
// object at gNetDriver to 1 when that flag is non-zero.
void fn_8013A03C(void) {
    OSLockMutex(gNetLock);
    GameFlowSignal((s32)0xE2C48A06, 0, 0);
    u8* obj = (*(u8**)&gNetDriver);
    if (obj != 0 && obj[0xB1] != 0) {
        obj[0xB1] = 1;
    }
    OSUnlockMutex(gNetLock);
}

// 0x8013B434
// While the friends list is held (gFriendListScrollActive), counts the repeat timer down by frame
// time. When the button is released the hold ends; when the timer runs out, it steps the
// list again (FriendList_Scroll with gFriendListScrollDir) and restarts the timer.
void FriendListUpdate(void) {
    if (gFriendListScrollActive == 0) return;
    if (!IsButtonDown(1)) {
        gFriendListScrollActive = 0;
        return;
    }
    f32 t = gFriendListScrollTimer - gFrameTime;
    gFriendListScrollTimer = t;
    if (t <= lbl_805FEF90) {
        FriendList_Scroll(gFriendListScrollDir);
        gFriendListScrollTimer = lbl_805FEF94;
    }
}

// 0x8013B990
// Clears the connection state words, resets the link layer (NetDriver_SetConnected, NetDriver_SetServerMode,
// StatusFlags_Clear) and starts the network.
void ServerConnect(void) {
    gConnectionState = 0;
    gFriendsLoginSucceeded = 0;
    lbl_805FB370 = 0;
    gFriendsLoginFinished = 0;
    gMatchupRequestPending = 0;
    gLoginResultHandled = 0;
    lbl_805FB384 = 0;
    NetDriver_SetConnected(0);
    NetDriver_SetServerMode(0);
    StatusFlags_Clear(-1);
    InitNetwork();
}

// 0x8013BC2C
// Sends the friend-list decline event (0x37) after raising the link flag 1.
void FriendsListSendDecline(void) {
    StatusFlags_Clear(1);
    EventPost(0x37, 0);
}

// 0x8013BC68
// Looks up the current list entry's status word (through the two tables) and returns its
// online bit (bit 1).
BOOL FriendsListIsPlayerOnline(void) {
    s32 slot = gFriendListIndex + gFriendListScrollOffset;
    u32 v = gFriendDisplayOrder[slot];
    u32 w = gFriendSlotFlags[v];
    return (BOOL)((w >> 1) & 1);
}

// 0x8013BC9C
// Same lookup as FriendsListIsPlayerOnline; returns 1 when the entry's bit 2 or bit 3 is set
// (busy), otherwise 0.
BOOL FriendsListIsPlayerBusy(void) {
    s32 slot = gFriendListIndex + gFriendListScrollOffset;
    u32 v = gFriendDisplayOrder[slot];
    u32 w = gFriendSlotFlags[v];
    if ((w & 0x4) != 0 || (w & 0x8) != 0) return 1;
    return 0;
}

// 0x8013BE18
// Fills the local-player record from EventPost(0x3E): two words from the save block (0xA28,
// 0xA2C) and the name string at gNetPlayerData+0xB40.
void TransmitMe(void) {
    u8* p = (u8*)EventPost(0x3E, 0);
    if (p == 0) return;
    u8* save = *(u8**)((u8*)&gSaveSystem);
    *(s32*)(p + 0x4) = *(s32*)(save + 0xA28);
    *(s32*)(p + 0x8) = *(s32*)(save + 0xA2C);
    strcpy((char*)(p + 0xC), (const char*)(gNetPlayerData + 0xB40));
}

// 0x8013BE7C
// Sends the aggressor-declined event (0x3C) after raising the link flag 1.
void AggressorDeclined(void) {
    StatusFlags_Clear(1);
    EventPost(0x3C, 0);
}

// 0x8013BEAC
// Under the lock at gConnectionLock (with the nesting counter bumped), reports whether the list
// at gNetPlayerData+0x40 is full: DWC_GetFriendNum returns its count, full when that is 0x40.
u32 IsListFull(void) {
    OSLockMutex(gConnectionLock);
    s32 count = gConnectionNesting;
    gConnectionNesting = count + 1;
    s32 n = DWC_GetFriendNum(gNetPlayerData + 0x40, 0x40);
    u32 full = (n == 0x40) ? 1 : 0;
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting = gConnectionNesting - 1;
    return full;
}

// 0x8013BF20
// Starts a continuous scroll of the friends list upward (step +1).
void FriendListScrollUp(void) {
    FriendList_Scroll(1);
    gFriendListScrollActive = 1;
    gFriendListScrollDir = 1;
    gFriendListScrollTimer = lbl_805FEF98;
}

// 0x8013BF58
// Starts a continuous scroll of the friends list downward (step -1).
void FriendListScrollDown(void) {
    FriendList_Scroll(-1);
    gFriendListScrollActive = 1;
    gFriendListScrollDir = -1;
    gFriendListScrollTimer = lbl_805FEF98;
}

// 0x8013C16C
// Sends a flow signal for the challenge: one id when the save's flag at +0x10E8 is 0,
// another when it is set.
void FriendListChallenge(void) {
    u8* save = *(u8**)((u8*)&gSaveSystem);
    if (*(s32*)(save + 0x10E8) == 0) {
        GameFlowSignal((s32)0x6D46D31D, 0, 0);
        return;
    }
    GameFlowSignal((s32)0x21AB8636, 0, 0);
}

// 0x8013C59C
// Static initializer for the global object at lbl_803F103C: sets the three-float state, runs
// its constructor book_Init, and registers its destructor fn_80116D00.
void fn_8013C59C(void) {
    lbl_803F2068[0] = lbl_805FEF90;
    lbl_803F2068[1] = lbl_805FEF9C;
    lbl_803F2068[2] = lbl_805FEF90;
    book_Init(lbl_803F103C);
    __register_global_object(lbl_803F103C, (void (*)(void*))fn_80116D00, lbl_803F1030);
}

// 0x8013CF6C
// Hides the two matchup panels (UI hashes 0x8FB60C54 and 0x6530D136).
void MatchupDeInit(void) {
    UIElement_SetVisibleFlag(0x8FB60C54, 0);
    UIElement_SetVisibleFlag(0x6530D136, 0);
}
