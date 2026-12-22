// Small functions in 0x8020xxxx (incl. save file close).
#include <string.h>
#include "types.h"
#include "revolution.h"   // OSReport

extern "C" {
void  operator_delete(void* p);                                  // 0x801D426C
void  Audio_SetReverbPreset(void* p, s32 zero, s32 idx);                   // 0x80200920
void  BinkSetSoundSystem(void* fn, s32* args);                          // 0x802B4140
void  BinkOpenAX(void);                                         // 0x802B7DDC
void  radfree(void* h);                                      // 0x802BE220
s32   GXReadDrawSync(void);                                         // 0x8024B34C
s32   NANDClose(u8* buf);                                      // 0x80266E24
void  OSLockMutex(u8* p);                                        // 0x8023A5B0
void  OSUnlockMutex(u8* p);                                        // 0x8023A68C
void  Heap_Free(u8* obj, s32 v);                               // 0x801EF070
void* Heap_AllocAligned(u8* obj, u32 a, u32 v);                        // 0x801EF6E8
void  DWC_SetConnectionClosedCallback(void* fn, s32 arg);                            // 0x802E9C94
void  DWC_SetUserSendCallback(void* fn);                                     // 0x802F7A2C
void  DWC_SetUserRecvCallback(void* fn);                                     // 0x802F7A4C
void WiiDriver_OnConnectionClosed(s32 arg);                                         // 0x80207AB8
void  fn_80207A28(void);                                         // 0x80207A28
void WiiDriver_OnPacketReceived(u32 unusedR3, const void* src);                                         // 0x80207A2C
void  fn_802063E4(...);                                         // 0x802063E4

extern s32 lbl_8051E5F0[];          // 0x8051E5F0 (s32 table)
extern u8  gWpadSpeakerStates[];          // 0x8051E680 (0x28-byte records)
extern s32 gWpadSpeakerRetryDelay;            // 0x805FBAC8
extern void* gWpadSpeakerRetryCallback;          // 0x805FBACC
extern s32 gWpadSpeakerRetryCommand;            // 0x805FBAD0
extern f32 lbl_80600354;            // 0x80600354
extern s32 gInvalidEntityHandle;            // 0x805FB6B8
extern s32 lbl_806003F8;            // 0x806003F8
extern s32 lbl_806003FC;            // 0x806003FC
extern void* lbl_805FBB20;          // 0x805FBB20
extern u8  gSaveErrorMessages[];          // 0x80386C10
extern u8  gSaveBuffer[];          // 0x80527140 (save buffer, 0x8C bytes)
extern u8  gWiiDriverHeapLock[];          // 0x80556A98 (lock)
extern u8  gWiiDriverHeap[];          // 0x80556AE0
extern const char lbl_80387380[];   // 0x80387380 (debug message)
extern s32 gFriendsLoginFinished;            // 0x805FB374
extern s32 gFriendsLoginSucceeded;            // 0x805FB36C
extern s32 lbl_805FBB30;            // 0x805FBB30
}

extern "C" {

// 0x802014D4
// Sets the first argument's record through Audio_SetReverbPreset and clears entry [idx] of the s32 table.
void Audio_ClearReverb(u8* p, s32 idx) {
    Audio_SetReverbPreset(p, 0, idx);
    lbl_8051E5F0[idx] = 0;
}

// 0x80202FA4
// flag == 0: if record[idx] is in state 5, reset it to 0.
// flag == -1: nothing. Otherwise: register this function as a pending callback in state 5.
void Audio_WpadSpeakerOffCallback(s32 idx, s32 flag) {
    if (flag == 0) {
        u8* rec = gWpadSpeakerStates + idx * 0x28;
        if (*(s32*)(rec + 0x24) == 5) *(s32*)(rec + 0x24) = 0;
        return;
    }
    if (flag == -1) return;
    gWpadSpeakerRetryDelay = 5;
    gWpadSpeakerRetryCallback = (void*)&Audio_WpadSpeakerOffCallback;
    gWpadSpeakerRetryCommand = 0;
}

// 0x802041B0
// Resets a 0x58-byte record: ids to -1, counters to 0, a float to its default, and a global copied in.
void fn_802041B0(u8* p) {
    *(s32*)(p + 0x0)  = -1;
    *(s32*)(p + 0x4)  = -1;
    *(s32*)(p + 0x8)  = -1;
    *(s32*)(p + 0xc)  = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x14) = -1;
    *(s32*)(p + 0x44) = gInvalidEntityHandle;
    *(s32*)(p + 0x4c) = 0;
    *(s32*)(p + 0x50) = 0;
    *(s32*)(p + 0x30) = 0;
    *(f32*)(p + 0x34) = lbl_80600354;
    *(s32*)(p + 0x54) = 0;
}

// 0x80204430
// Deleting destructor: frees p when del > 0. Returns p.
u8* fn_80204430(u8* p, s32 del) {
    if (p && del > 0) operator_delete(p);
    return p;
}

// 0x80204478
// Registers BinkOpenAX with a two-word argument block copied from two globals.
void Bink_UseAxSound(void) {
    s32 args[2];
    args[0] = lbl_806003F8;
    args[1] = lbl_806003FC;
    BinkSetSoundSystem((void*)&BinkOpenAX, args);
}

// 0x8020506C
// If the handle at +0x178 is set, releases it and clears the slot.
void fn_8020506C(u8* p) {
    void* h = *(void**)(p + 0x178);
    if (h) {
        radfree(h);
        *(void**)(p + 0x178) = nullptr;
    }
}

// 0x80206308
// Advances the index at +0x114 (wrapping at the count at +0x100) and, if the slot there is set,
// polls GXReadDrawSync until its low halfword no longer matches idx + 0x4444, then clears the slot.
// The advanced index is not written back (original behaviour).
void Movie_WaitDrawSync(u8* p) {
    s32 idx = *(s32*)(p + 0x114) + 1;
    if (idx >= *(s32*)(p + 0x100)) idx = 0;
    s32* slots = (s32*)(p + 0x1d0);
    if (slots[idx] != 0) {
        s32 want = idx + 0x4444;
        s32 v;
        do {
            v = GXReadDrawSync();
        } while ((v & 0xFFFF) == want);
        slots[idx] = 0;
    }
}

// 0x8020637C
// First call: records p in lbl_805FBB20 and clears the 0x8C-byte save buffer.
// Later calls: stash varargs through fn_802063E4 instead. Returns p.
u8* fn_8020637C(u8* p) {
    if (lbl_805FBB20 != nullptr) {
        fn_802063E4(gSaveErrorMessages);
    } else {
        lbl_805FBB20 = p;
        memset(gSaveBuffer, 0, 0x8c);
    }
    return p;
}

// 0x802063E4
// Variadic register-spill helper. It only stores its arguments to its own stack frame, so it has no effect.
void fn_802063E4(...) {
}

// 0x80206434
// Deleting destructor: frees p when del > 0. Returns p.
u8* fn_80206434(u8* p, s32 del) {
    if (p && del > 0) operator_delete(p);
    return p;
}

// 0x802067BC
// Closes the save file. Returns 0 on success, or -1 if the close call fails (buffer is cleared on success).
s32 SaveClose(s32 handle) {
    (void)handle;
    s32 r = NANDClose(gSaveBuffer);
    if (r != 0) return -1;
    memset(gSaveBuffer, 0, 0x8c);
    return 0;
}

// 0x802077B8
// If value != 0, passes it to Heap_Free on the gWiiDriverHeap object, under the lock on gWiiDriverHeapLock.
void WiiDriverHeap_Free(void* unused, s32 value) {
    (void)unused;
    if (value != 0) {
        OSLockMutex(gWiiDriverHeapLock);
        Heap_Free(gWiiDriverHeap, value);
        OSUnlockMutex(gWiiDriverHeapLock);
    }
}

// 0x80207814
// Calls Heap_AllocAligned (size 0x20, value) on gWiiDriverHeap under the lock; reports a debug message on failure.
// Returns the call's result.
void* WiiDriverHeap_AllocAligned(void* unused, s32 value) {
    (void)unused;
    OSLockMutex(gWiiDriverHeapLock);
    void* r = Heap_AllocAligned(gWiiDriverHeap, 0x20, value);
    OSUnlockMutex(gWiiDriverHeapLock);
    if (r == NULL) OSReport(lbl_80387380);
    return r;
}

// 0x8020788C
// Same as WiiDriverHeap_Free: if value != 0, passes it to Heap_Free under the lock.
void WiiDriverHeap_FreeAligned(void* unused, s32 value) {
    (void)unused;
    if (value != 0) {
        OSLockMutex(gWiiDriverHeapLock);
        Heap_Free(gWiiDriverHeap, value);
        OSUnlockMutex(gWiiDriverHeapLock);
    }
}

// 0x80207BE4
// Sets the global flag gFriendsLoginFinished to 1. With flag == 0 registers the three callbacks and sets
// gFriendsLoginSucceeded/lbl_805FBB30 to 1; otherwise clears gFriendsLoginSucceeded and sets lbl_805FBB30 to 7.
void WiiDriver_OnLoginDone(s32 flag) {
    gFriendsLoginFinished = 1;
    if (flag == 0) {
        DWC_SetConnectionClosedCallback((void*)&WiiDriver_OnConnectionClosed, 0);
        DWC_SetUserSendCallback((void*)&fn_80207A28);
        DWC_SetUserRecvCallback((void*)&WiiDriver_OnPacketReceived);
        gFriendsLoginSucceeded = 1;
        lbl_805FBB30 = 1;
    } else {
        gFriendsLoginSucceeded = 0;
        lbl_805FBB30 = 7;
    }
}

// 0x80208140
// Deleting destructor: frees p when del > 0. Returns p.
u8* WiiDriver_Delete(u8* p, s32 del) {
    if (p && del > 0) operator_delete(p);
    return p;
}

}
