// Small functions: fix-up callbacks after load, frame effects, camera freeze, friend code entry,
// friends list (0x8004FE40 - 0x801DB7E0).
#include <string.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70

void RenderObject_TeardownByType(u8* p);                                     // 0x8012F818
void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                            // 0x8012F8B8

void  GetFriendStatusString(s32 a, s32 b);                                     // 0x8013A0A4 (callback)
void  NetPlayerRecord_Clear(s32 a);                                            // 0x8013A654 (callback)
void  fn_8013A6F4(s32 a, s32 b);                                     // 0x8013A6F4 (callback)

s32   fn_8016195C(void* p, s32 a, s32 b, void* c);                   // 0x8016195C
void  FrameFx_FlagById(void* obj, s32 n);                                 // 0x801629D0
void*  FSM_Fixup(void* p);                                          // 0x801BC574
void* MemAllocCounted(s32 n);                                            // 0x801D40E0
BOOL  StatusFlags_Test(s32 flags);                                        // 0x801F56FC
void  StatusFlags_Clear(s32 flags);                                        // 0x801F5714
void* AudioListeners_Reset(void* v);                                          // 0x80209814
void  OSLockMutex(u8* p);                                            // 0x8023A5B0
void  OSUnlockMutex(u8* p);                                            // 0x8023A68C
void  fn_802E65C0(u8* rec);                                          // 0x802E65C0 (clears a 12-byte friend record)
s32   fn_802E99C4(s32 a, void* cb1, s32 b, void* cb2, s32 c, void* cb3, s32 d);  // 0x802E99C4
s32   fn_802FA554(u8* rec);                                          // 0x802FA554 (record is a buddy)

extern u8   gAlertPlayer;           ORIG(0x805F902C)
extern u8   gConnectionLock[];         // 0x80556AB0 (connection lock object)
extern u8   gNetPlayerData[];         // 0x80556E80 (player data block)

extern u32  gFriendDisplayOrder[];         // 0x803F0E30 (slot table)
extern u32  gFriendSlotFlags[];         // 0x803F0F30 (flag table, indexed by slot table value)

extern u8   gFrameFx[];         // 0x8040E5F0 (frame effects object)

extern u8   lbl_805FB1A4[];         // 0x805FB1A4 ([0] != 0: camera frozen)

extern s32  gVerifiedFriendCodeHi;           // 0x805FB348 (verified code, high word)
extern s32  gVerifiedFriendCodeLo;           // 0x805FB34C (verified code, low word)

extern s32  gFriendListIndex;           // 0x805FB35C (list index)
extern s32  gFriendListScrollOffset;           // 0x805FB360 (list scroll offset)

extern s32  gInvitedFriendCodeHi;           // 0x805FB388 (invited code, high word)
extern s32  gInvitedFriendCodeLo;           // 0x805FB38C (invited code, low word)
extern s32  gConnectionNesting;           // 0x805FBB48 (connection nesting counter)
extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

extern s32  gFriendListSortMode;           // 0x805F9028
}

// Friend record layout inside the player data block: 64 entries of 0xC bytes at +0x40 (codes),
// 64 entries of 0x20 bytes at +0x340 (name at +0, code hi/lo at +0x10/+0x14, flags at +0x1C).
static inline u64 ReadCode(const u8* e) {
    return ((u64)*(const u32*)(e + 0x350 - 0x340) << 32) | *(const u32*)(e + 0x354 - 0x340);
}

extern "C" {

// 0x8010C8C8
// Script callback (type 0x7): re-fixes the entity's parts (kind 0, slot from +0x1C). Returns true.
u32 FixUpEntityCallback(u32 a0, u32 a1) {
    Entity_ConstructByType((u8*)a0, 0, *(s32*)((u8*)a1 + 0x1C));
    return 1;
}

// 0x8010C87C
// Script callback (type 0x7): re-fixes the pooled entity stored in the slot, if any. Returns true.
u32 FixUpPooledEntityCallback(u32 a0, u32 a1) {
    u8* ent = *(u8**)a0;
    if (ent != NULL) {
        Entity_ConstructByType(ent, 1, 0);
    }
    return 1;
}

// 0x8010C758
// Script callback (type 0x7): re-fixes the render object stored in the slot. Returns true.
u32 FixUpRenderObjectCallback(u32 a0, u32 a1) {
    RenderObject_TeardownByType(*(u8**)a0);
    return 1;
}

// 0x8010CCB0
// Script callback (type 0x7): calls FSM_Fixup on the object two pointer levels down the slot
// (when every level is non-null). Returns true.
u32 FixupFSMPoolCallback(u32 a0, u32 a1) {
    if (a0 != 0) {
        u8** pool = *(u8***)a0;
        if (pool != NULL) {
            u8* fsm = *pool;
            if (fsm != NULL) {
                FSM_Fixup(fsm);
            }
        }
    }
    return 1;
}

// 0x801DB7E0
// Screen blur effect: level clamped to 1..3, strength to 0..1, duration to 0.1..10.
void FrameFxBlur(s32 a0, f32 a1, f32 a2) {
    struct { s32 level; f32 strength; f32 duration; } args;

    s32 level = 1;
    if (a0 >= 1) {
        level = (a0 <= 3) ? a0 : 3;
    }
    args.level = level;

    f32 strength = 0.0f;
    if (a1 >= 0.0f) {
        strength = (a1 <= 1.0f) ? a1 : 1.0f;
    }
    args.strength = strength;

    f32 duration = 0.1f;
    if (a2 >= 0.1f) {
        duration = (a2 <= 10.0f) ? a2 : 10.0f;
    }
    args.duration = duration;

    FrameFx_FlagById(gFrameFx, 0);
    fn_8016195C(gFrameFx, 0, 0, &args);
}

// 0x801DB748
// Plays frame effect a0; effects 0..2 are stopped as a group first, otherwise only effect a0.
void FrameFxPlay(u32 a0) {
    s32 n = (s32)a0;
    if (n >= 0 && n < 3) {
        FrameFx_FlagById(gFrameFx, 0);
        FrameFx_FlagById(gFrameFx, 1);
        FrameFx_FlagById(gFrameFx, 2);
    } else {
        FrameFx_FlagById(gFrameFx, n);
    }
    fn_8016195C(gFrameFx, n, 0, NULL);
}

// 0x800F7808
// Script callback (type 0x67): freezes the camera when a0 > 0 (signed).
void FreezeCamera(u32 a0) {
    lbl_805FB1A4[0] = (s32)a0 > 0;
}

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

// 0x8013B4A8
// Selects list row a0 on the current page: hides the floaty, plays a click and records the
// friend slot's player index for alerts.
void FriendListSetSelectedSlot(BOOL a0) {
    FriendListHideFloaty(TRUE);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0xFBD5E144u, 0, 0, 0, 0, 0);
    s32 base = gFriendListIndex;
    gFriendListScrollOffset = a0;
    gAlertPlayer = (u8)gFriendDisplayOrder[base + a0];
}

// 0x8013BCE8
// Script callback (type 0x2E): true when the selected list entry is a buddy.
ScriptValue FriendsListIsBuddy(void) {
    OSLockMutex(gConnectionLock);
    gConnectionNesting = gConnectionNesting + 1;
    u32 slot = gFriendDisplayOrder[gFriendListIndex + gFriendListScrollOffset];
    s32 buddy = fn_802FA554(gNetPlayerData + slot * 0xC + 0x40) != 0;
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
    return (ScriptValue)buddy;
}

// 0x8013A004
// The verified friend code as one 64-bit value (the Wii returns the high word in r3, the low word in r4).
u64 FriendCodeInput_GetVerifiedCode(void) {
    return ((u64)(u32)gVerifiedFriendCodeHi << 32) | (u32)gVerifiedFriendCodeLo;
}

}  // extern "C"
