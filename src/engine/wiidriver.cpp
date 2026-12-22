#include "types.h"
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "game/part.h"
#include "engine/math.h"
#include "revolution.h"
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32  Heap_CreateFromMain(u8* p, s32 flags);

extern u8  gWiiDriverHeap[];

extern u8  gAudioManagerVtable[];   // vtable of the audio manager

extern s32 lbl_805FBB30;

extern u8  lbl_805FBB60;

u32   OSGetBusClock(void);                                      // *(u32*)0x800000F8

void  DWC_ProcessFriendsMatch(void);                                        // 0x802E93CC

void  OSLockMutex(u8* p);                                       // 0x8023A5B0

void  OSUnlockMutex(u8* p);                                       // 0x8023A68C

void  OSSleepTicks(s32 hi, u32 lo);                              // 0x8023D3C8

extern u8  gConnectionLock[];       // 0x80556AB0 (connection lock object)

extern s32 gWiiDriverInitDone;         // 0x805FB380

extern s32 gConnectionNesting;         // 0x805FBB48 (connection nesting counter)

extern s32 gWiiDriverThreadStarting;         // 0x805FBB64

extern s32 gWiiDriverThreadRunning;         // 0x805FBB68

extern s32 gWiiDriverThreadKeepRunning;         // 0x805FBB6C

extern s32 lbl_805FBB70;         // 0x805FBB70
}

extern "C" void WiiDriverHeap_Free(void* unused, s32 value);

extern "C" {
s32   NANDInit(void);                            // 0x802675BC

s32   WiiDriver_LoginFriendsMatch(void);                         // 0x80207DCC

void* WiiDriverHeap_Alloc(s32 user, s32 arg1, s32 arg2);     // 0x80207734

void  DWC_Init(s32 a, const char* name, s32 b, void* cb0, void* cb1, f32 timeout);  // 0x802E49B8

void  DWC_SetReportLevel(s32 id);                       // 0x802E4D98

extern u8  gWiiDriverHasError[];                       // 0x805FBB54 (byte flag)

extern u8  lbl_8038743C[];                       // 0x8038743C (string)

extern s32 gConnectionState;                         // 0x805FB368

extern s32 lbl_805FBB38;                         // 0x805FBB38

extern s32 lbl_805FBB40;                         // 0x805FBB40

extern f32 lbl_805F991C;                         // 0x805F991C

extern f32 gNetThrottleTimeLeft;                         // 0x805FBB3C

extern f32 lbl_8060047C;                         // 0x8060047C (float constant)

extern f32 lbl_80600480;                         // 0x80600480 (float constant)

s32   DWC_GetNumConnectionHost(void);                                                // 0x802E9EE0

u8    DWC_GetMyAID(void);                                                // 0x802E9F3C

void  DWC_SendUnreliable(u8 slot, s32 a, s32 b);                               // 0x802F78A0

extern s32  gNetSendsThisSecond;               // 0x805FB9E4 (counter)

void    DWC_ClearError(void);

s32     fn_802E925C(void);

void    DWC_CloseAllConnectionsHard(s32 counter);

void    DWC_Shutdown(void);

void    SOCleanup(void);

void    SOFinish(void);

extern s32 gFriendsLoginSucceeded;

extern s32 lbl_805FB370;

extern s32 gFriendsLoginFinished;

extern s32 lbl_805FB384;

void Net_ResetSession(void);                                                     // 0x801F5540

s32 DWC_SetOwnStatusData(s32* args, s32 a, s32 b, s32 c, s32 d);                     // 0x802E6528

s32 DWC_CancelMatching(void);                                                      // 0x802EB534

extern s32 gNetThrottled;                                                    // 0x805FB994

void OSReport(const char* fmt, ...);

void* WiiDriverHeap_AllocAligned(void* unused, s32 value);                  // 0x80207814

void WiiDriverHeap_FreeAligned(void* unused, s32 value);                   // 0x8020788C

const char* SoErrorName(s32 code);                                       // 0x8020716C

s32 SOInit(void* tbl, void* a, void* b);                // 0x80323644

s32 SOStartup(void);                                       // 0x80323908

extern u8 gNetErrorText[];       // 0x80386ED0 (debug string block)

extern s32 gSocketInitResult;        // 0x805FBB4C

extern s32 gSocketStartupResult;        // 0x805FBB50


u32 Crc32Update(s32 seed, void* data, u32 len);  // camera_collision.cpp

void Net_Shutdown(void);                          // src/leaf

void Net_SetShutdownPending(s32 a);                         // disc_error.cpp

s32 OSInitMutex(u8* p);

extern u8 gWiiDriverPacketRing[];

extern u8 gWiiDriverRingSync[];

extern u16 gWiiDriverRingCounter;

extern u16 gWiiDriverPacketCount;

extern u8 lbl_805FBB35;

void  StatusFlags_Set(u32 button);                                           // 0x801F5724

BOOL  StatusFlags_Test(s32 flags);                                            // 0x801F56FC

s32   Net_ReadPackets(void);                                       // 0x801F43B0 (result unused by callers here)

void  ConnectionLock_Step(u8* self);                                             // 0x8020890C

extern u8  gNetLock[];

extern void* gNetDriver;

extern s32 gNetActive;

extern s32 gNetEnabled;

extern s32 lbl_805FB978;

extern f32 gFrameTime;

extern f32 lbl_80600484;

s32 DWC_GetState(void);                                                    // 0x802EA048

s32 DWC_GetLastErrorEx(s32* a, s32* b);                                          // 0x802E48B8

void fn_80320968(void);                                                   // 0x80320968

s32 fn_8032D3C0(s32 code);                                                // 0x8032D3C0

extern const char lbl_805F9938[];    // 0x805F9938 "INIT"

extern const char gStrLoginState[];    // 0x805F9940 "LOGIN:"

extern const char gStrOnlineState[];    // 0x805F9948 "ONLINE"

extern s32 gDwcErrorCode;             // 0x805FBB58

extern s32 gDwcErrorType;             // 0x805FBB5C

BOOL  NetDriver_IsServerOrOffline(void);                                          // 0x801F5220

s32   fn_801F581C(void);                                          // 0x801F581C

void  fn_801F5814(s32 a);                                         // 0x801F5814

void  fn_801F5794(s32 a);                                         // 0x801F5794

void  NetDriver_SetConnected(void* arg);                                     // 0x801F5734

void  NetDriver_SetServerMode(s32 flag);                                      // 0x801F51DC
}

typedef s32 (*VBoolFn)(void* self);

extern "C" {
// 0x802078E8
// One-time setup: registers the two callbacks in a table and runs SOInit / SOStartup,
// logging the outcome. Returns 1 on success, 0 on failure.
s32 WiiDriver_InitSockets(void) { // lint:ok
    void* tbl[2];
    s32 r;
    s32 r2;

    if (gWiiDriverInitDone != 0) {
        return 1;
    }
    OSReport((const char*)(gNetErrorText + 0x4D0));
    tbl[0] = (void*)WiiDriverHeap_AllocAligned;
    tbl[1] = (void*)WiiDriverHeap_FreeAligned;
    gSocketInitResult = 0;
    gSocketStartupResult = 0;
    r = SOInit(tbl, (void*)WiiDriverHeap_FreeAligned, (void*)WiiDriverHeap_AllocAligned);
    gSocketInitResult = r;
    if (r == -28 || r == -49) {
        OSReport((const char*)(gNetErrorText + 0x4DC), gSocketInitResult, SoErrorName(gSocketInitResult));
        return 0;
    }
    OSReport((const char*)(gNetErrorText + 0x4F0));
    OSReport((const char*)(gNetErrorText + 0x4FC));
    r2 = SOStartup();
    gSocketStartupResult = r2;
    if (r2 != 0 && (r2 >= 0 || r2 != -7)) {
        OSReport((const char*)(gNetErrorText + 0x4DC), gSocketStartupResult, SoErrorName(gSocketStartupResult));
        return 0;
    }
    OSReport((const char*)(gNetErrorText + 0x4F0));
    return 1;
}

// 0x80207A2C
// Advances the u16 counter gWiiDriverRingCounter, copies one 0x400-byte block from src into the
// 129-slot ring at gWiiDriverPacketRing (slot = new counter % 129), then bumps gWiiDriverPacketCount under the sync object.
// r3 is overwritten before use; only r4 (src) is an input.
void WiiDriver_OnPacketReceived(u32 unusedR3, const void* src) {
    u32 slot;

    gWiiDriverRingCounter = (u16)(gWiiDriverRingCounter + 1);
    slot = gWiiDriverRingCounter % 129;
    memcpy(gWiiDriverPacketRing + (slot << 10), src, 0x400);
    OSLockMutex(gWiiDriverRingSync);
    gWiiDriverPacketCount = (u16)(gWiiDriverPacketCount + 1);
    OSUnlockMutex(gWiiDriverRingSync);
}

// 0x80207AB8
// Sends the home/A button request to the network driver when it is active (gNetDriver virtual +0x34),
// then clears the pending input state.
void WiiDriver_OnConnectionClosed(s32 arg) {
    if (arg == 0) NetDriver_IsServerOrOffline();
    if (fn_801F581C() == 0) {
        s32 active = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            (*(VBoolFn*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0)
            active = 1;
        if (active != 0 && lbl_805FB978 != 0) {
            StatusFlags_Set(8);
            goto done;
        }
    }
    {
        s32 active = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            (*(VBoolFn*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0)
            active = 1;
        if (active != 0) StatusFlags_Set(0x1000);
    }
done:
    fn_801F5814(0);
    fn_801F5794(0);
    NetDriver_SetConnected(NULL);
    NetDriver_SetServerMode(0);
}

// 0x80207C5C
// Loop while gWiiDriverThreadKeepRunning is set: lock/unlock gConnectionLock around a sleep of
// (bus clock / 4000) ticks, and clear +0xB4 once the flag is seen. Returns 0.
s32 WiiDriver_ThreadMain(u8* arg0, s32 arg_sp0) {
    typedef s32 (*Fn50)(void*);
    gWiiDriverThreadRunning = 1;
    s32 r = (*(Fn50*)(*(u8**)arg0 + 0x50))(arg0);
    gWiiDriverInitDone = 1;
    lbl_805FBB70 = r;
    gWiiDriverThreadStarting = 0;
    while (gWiiDriverThreadKeepRunning != 0) {
        OSLockMutex(gConnectionLock);
        gConnectionNesting += 1;
        if (gWiiDriverThreadKeepRunning != 0 && *(s32*)(arg0 + 0xB4) > 0) {
            DWC_ProcessFriendsMatch();
            *(s32*)(arg0 + 0xB4) = 0;
        }
        OSUnlockMutex(gConnectionLock);
        gConnectionNesting -= 1;
        OSSleepTicks(0, OSGetBusClock() / 4000);
    }
    gWiiDriverThreadRunning = 0;
    return 0;
}

// 0x80207D40
// Name of the current network state (DWC_GetState): jump table of 7 strings, default at +0x50C.
const char* WiiDriver_GetStateName(void) {
    const char* r;
    u8* base = gNetErrorText;
    switch ((u32)DWC_GetState()) {
    case 0: r = lbl_805F9938; break;            // "INIT"
    case 1: r = (const char*)(base + 0x518); break;
    case 2: r = gStrLoginState; break;            // "LOGIN:"
    case 3: r = gStrOnlineState; break;            // "ONLINE"
    case 4: r = (const char*)(base + 0x528); break;
    case 5: r = (const char*)(base + 0x538); break;
    case 6: r = (const char*)(base + 0x544); break;
    default: r = (const char*)(base + 0x50C); break;
    }
    return r;
}

// 0x802080B8
// Audio manager constructor: installs the vtable, clears the state, runs the base
// initializer (vtable slot 0x60) and sets up the global audio flags. Returns this.
void* WiiDriver_Construct(void* self) {
    u8* p = (u8*)self;

    *(u8*)(p + 0xA0) = 0;
    *(void**)p = gAudioManagerVtable;
    *(s32*)(p + 0xA4) = 0;
    (*(void (**)(void*))(gAudioManagerVtable + 0x60))(self);
    lbl_805FBB30 = 0;
    if (lbl_805FBB60 == 0 && Heap_CreateFromMain(gWiiDriverHeap, 0x80000) != 0) {
        lbl_805FBB60 = 1;
    }
    return self;
}

// 0x80208180
// Calls DWC_SendUnreliable for every slot below DWC_GetNumConnectionHost except the slot from DWC_GetMyAID, counting each call in
// gNetSendsThisSecond. Skipped entirely when virtual slot 0x5C returns nonzero. Always returns 0.
s32 WiiDriver_SendToPeers(u8* arg0, s32 arg1, s32 arg2) {
    s32 i;

    if ((*(s32 (**)(u8*))(*(u8**)arg0 + 0x5C))(arg0) == 0) {
        for (i = 0; i < DWC_GetNumConnectionHost(); i++) {
            if (i != (s32)DWC_GetMyAID()) {
                DWC_SendUnreliable((u8)i, arg1, arg2);
                gNetSendsThisSecond += 1;
            }
        }
    }
    return 0;
}

// 0x8020821C
// Pops the oldest entry from the 0x400-byte record ring at gWiiDriverPacketRing (under the lock
// gWiiDriverRingSync): checks its CRC, copies its payload to dst and writes the payload size to *outSize.
// Returns 0 on success, -1 when the ring is empty, -2 on a bad record. arg0 (r3) is unused.
s32 WiiDriver_Receive(u8* arg0, u8* dst, u32* outSize) {
    if (gWiiDriverPacketCount == 0) {
        return -1;
    }
    u32 slotOff = (u32)(((s32)gWiiDriverRingCounter - (s32)gWiiDriverPacketCount + 1) % 129) << 10;
    u8* rec = gWiiDriverPacketRing + slotOff;
    OSLockMutex(gWiiDriverRingSync);
    gWiiDriverPacketCount = (u16)(gWiiDriverPacketCount - 1);
    OSUnlockMutex(gWiiDriverRingSync);
    u32 len = *(u32*)(rec + 0x10);
    if (len > 0x400u) {
        return -2;
    }
    if (Crc32Update(0, rec + 0x18, len - 0x18) != *(u32*)rec) {
        return -2;
    }
    memcpy(dst, rec, *(u32*)(rec + 0x10));
    *outSize = *(u32*)(rec + 0x10);
    return 0;
}

// 0x8020832C
// Starts the background thread (gWiiDriverPacketRing+0x21760, entry WiiDriver_ThreadMain, param arg0). If a
// thread is already running (gWiiDriverThreadStarting or gWiiDriverThreadRunning), it only sets lbl_805FB384.
void WiiDriver_StartThread(u8* arg0) {
    u8* base = gWiiDriverPacketRing + 0x20000;
    if (gWiiDriverThreadStarting != 0 || gWiiDriverThreadRunning != 0) {
        Net_Shutdown();
        lbl_805FB384 = 1;
        return;
    }
    Net_SetShutdownPending(0);
    gWiiDriverThreadStarting = 1;
    gWiiDriverInitDone = 0;
    *(s32*)(arg0 + 0xB4) = 0;
    *(u8*)(arg0 + 0xB0) = 0;
    *(u8*)(arg0 + 0xB1) = 0;
    if (lbl_805FBB35 == 0) {
        OSInitMutex(base + 0x818);
        OSInitMutex(base + 0x800);
        OSInitMutex(base + 0x830);
        OSInitMutex(base + 0x848);
        lbl_805FBB35 = 1;
    }
    gWiiDriverThreadKeepRunning = 1;
    OSLockMutex(base + 0x830);
    if (gConnectionNesting < 0) {
        gConnectionNesting = 0;
    }
    gConnectionNesting += 1;
    OSCreateThread((OSThread*)(gWiiDriverPacketRing + 0x21760), (OSThreadFunc)WiiDriver_ThreadMain, arg0,
                   gWiiDriverPacketRing + 0x21A78 + 0x2000, 0x2000, 0xE, 1);
    OSResumeThread((OSThread*)(gWiiDriverPacketRing + 0x21760));
}

// 0x8020844C
// One-time startup of the monlabwii module: clears the state, runs the slot 0x30 virtual of
// arg0, initializes NAND and starts the module. Returns 1 when already started or started now.
s32 WiiDriver_Startup(u8* arg0) {
    if (gWiiDriverInitDone != 0) {
        return 1;
    }
    lbl_805FBB40 = 0;
    *(s32*)(arg0 + 0x4) = 0;
    {
        void* vt = *(void**)arg0;
        ((void (*)(u8*, s32))(*(void**)((u8*)vt + 0x30)))(arg0, 0);
    }
    *(u8*)gWiiDriverHasError = 0;
    NANDInit();
    if (WiiDriver_InitSockets() == 0) {
        gConnectionState = 0;
        lbl_805FBB30 = 7;
        return 0;
    }
    gConnectionState = 1;
    lbl_805F991C = lbl_8060047C;
    gNetThrottleTimeLeft = lbl_80600480;
    DWC_Init(1, (const char*)lbl_8038743C, lbl_805FBB38, (void*)WiiDriverHeap_Alloc, (void*)WiiDriverHeap_Free, lbl_8060047C);
    DWC_SetReportLevel(0x802A);
    return WiiDriver_LoginFriendsMatch() != 0;
}
}

// 0x80208524
// Stores the low byte of a4 at +0x8.
extern "C" void WiiDriver_SetConnected(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x8) = (u8)a4;
}

extern "C" {
// 0x8020852C
// Resets the global state of the 0x8020 subsystem (counters, timers and the pending flag).
void WiiDriver_Shutdown(u8* arg0) {
    gWiiDriverThreadKeepRunning = 0;
    OSUnlockMutex(gConnectionLock);
    DWC_ClearError();
    DWC_CloseAllConnectionsHard(fn_802E925C());
    DWC_Shutdown();
    SOCleanup();
    SOFinish();
    lbl_805FB384 = 0;
    gWiiDriverInitDone = 0;
    gFriendsLoginSucceeded = 0;
    lbl_805FB370 = 0;
    gConnectionState = 0;
    gFriendsLoginFinished = 0;
    gNetThrottleTimeLeft = lbl_80600480;
    if (lbl_805FBB30 != 0) {
        lbl_805FBB30 = 0;
        *(s32*)(arg0 + 0x4) = 0;
    }
}
}

// 0x802085BC
// Sets the word at +0x4 to 6.
extern "C" void WiiDriver_BecomeServer(u8* a3) {
    *(s32*)(a3 + 0x4) = 6;
}

extern "C" {
// 0x802086B8
void WiiDriver_Update(u8* arg0) {
    if (gWiiDriverInitDone == 0) {
        return;
    }
    if (((s32 (*)(u8*))(*(void**)(*(u8**)arg0 + 0x5C)))(arg0) == 0) {
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
        if (*(u8*)(arg0 + 0xB0) == 0) {
            OSUnlockMutex(gConnectionLock);
        } else {
            OSUnlockMutex(gNetLock);
        }
        OSSleepTicks(0, (OSGetBusClock() >> 2) / 4000);
        ConnectionLock_Step(arg0);
    } else {
        gWiiDriverThreadKeepRunning = 0;
        if (*(u8*)(arg0 + 0xB0) == 0) {
            OSUnlockMutex(gConnectionLock);
        } else {
            OSUnlockMutex(gNetLock);
        }
    }
    if (((s32 (*)(u8*))(*(void**)(*(u8**)arg0 + 0x34)))(arg0) == 0) {
        return;
    }
    if (StatusFlags_Test(4) != 0) {
        return;
    }
    if (gWiiDriverHasError[0] != 0) {
        return;
    }

    s32 movieOk = 0;
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
        ((s32 (*)(u8*))(*(void**)(*(u8**)gNetDriver + 0x34)))((u8*)gNetDriver) != 0) {
        movieOk = 1;
    }
    if (gNetThrottled != 0) {
        if (movieOk == 0) {
            gNetThrottled = 0;
        }
    }
    if (gNetThrottled != 0) {
        s32 movieOk2 = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            ((s32 (*)(u8*))(*(void**)(*(u8**)gNetDriver + 0x34)))((u8*)gNetDriver) != 0) {
            movieOk2 = 1;
        }
        s32 active = 0;
        if (movieOk2 != 0 && lbl_805FB978 != 0) {
            active = 1;
        }
        if (active != 0) {
            if (gNetThrottleTimeLeft > lbl_80600480) {
                f32 t = gNetThrottleTimeLeft - gFrameTime;
                gNetThrottleTimeLeft = t;
                if (!(t > lbl_80600480)) {
                    gNetThrottleTimeLeft = lbl_80600480;
                    StatusFlags_Set(0x84u);
                }
            } else {
                gNetThrottleTimeLeft = lbl_80600484;
            }
        } else {
            gNetThrottleTimeLeft = lbl_80600480;
        }
    } else {
        gNetThrottleTimeLeft = lbl_80600480;
    }
    Net_ReadPackets(); /* r3/r4 = 0 are unused by the callee */
}
}

// 0x80208904
extern "C" u32 WiiDriver_IsConnected(u8* a3) {
    return *(u8*)(a3 + 0x8);
}

// 0x80208A28
// Sets the word at +0x4 to 0.
extern "C" void WiiDriver_BecomeClient(u8* a3) {
    *(s32*)(a3 + 0x4) = 0;
}

// 0x80208A38
extern "C" void WiiDriver_ResetErrorState(u8* a3) {
    *(s32*)(a3 + 0xB8) = 0;
    *(s32*)(a3 + 0xBC) = -1;
    *(s32*)(a3 + 0xC0) = 0;
    gWiiDriverHasError[0] = 0;
}

extern "C" {
// 0x80208A54
// Network connection poll: error codes -0x1C/-0x31 (or a pending gSocketStartupResult) latch the
// "busy" flag and re-query; otherwise refreshes the cached state at +0xAC/+0xB8..0xC0 and runs
// the per-state action. Returns 1 while a connection is in progress (state not 0/1).
s32 WiiDriver_PollError(u8* arg0) {
    s32 code = gSocketInitResult;
    if (code == -0x1C || code == -0x31) {
        gWiiDriverHasError[0] = 1;
        gDwcErrorCode = fn_8032D3C0(code);
        return 1;
    }
    s32 pending = gSocketStartupResult;
    if (pending != 0) {
        gWiiDriverHasError[0] = 1;
        gDwcErrorCode = fn_8032D3C0(pending);
        return 1;
    }
    {
        s32 r = DWC_GetLastErrorEx(&gDwcErrorCode, &gDwcErrorType);
        *(s32*)(arg0 + 0xAC) = r;
        if (r != *(s32*)(arg0 + 0xB8) || gDwcErrorCode != *(s32*)(arg0 + 0xBC) ||
            gDwcErrorType != *(s32*)(arg0 + 0xC0)) {
            *(s32*)(arg0 + 0xB8) = *(s32*)(arg0 + 0xAC);
            *(s32*)(arg0 + 0xBC) = gDwcErrorCode;
            *(s32*)(arg0 + 0xC0) = gDwcErrorType;
            switch ((u32)gDwcErrorType) {
            case 0:
                gWiiDriverHasError[0] = 0;
                break;
            case 1:
                gWiiDriverHasError[0] = 0;
                DWC_ClearError();
                break;
            case 2:
                gWiiDriverHasError[0] = 1;
                break;
            case 3:
                gWiiDriverHasError[0] = 1;
                fn_802E925C();
                break;
            case 4:
                gWiiDriverHasError[0] = 1;
                break;
            case 5:
                gWiiDriverHasError[0] = 1;
                fn_80320968();
                break;
            case 6:
                gWiiDriverHasError[0] = 1;
                fn_802E925C();
                fn_80320968();
                break;
            case 7:
                gWiiDriverHasError[0] = 1;
                break;
            default:
                break;
            }
        }
    }
    if (*(s32*)(arg0 + 0xAC) != 0 && gDwcErrorType != 0 && gDwcErrorType != 1) {
        return 1;
    }
    return 0;
}
}

// 0x80208C04
extern "C" u32 WiiDriver_GetErrorState(s32 a3, u8* a4, u8* a5) {
    *(s32*)a4 = gDwcErrorType;
    *(s32*)a5 = gDwcErrorCode;
    return gWiiDriverHasError[0];
}

extern "C" {
// 0x80208C1C
// Takes the lock gConnectionLock when the byte at +0xB0 is 0, runs DWC_CloseAllConnectionsHard on the result of DWC_CancelMatching,
// releases the lock if it was taken, sends a zeroed two-word block to DWC_SetOwnStatusData, and clears two globals.
void WiiDriver_CloseConnections(u8* p) {
    s32 took = 0;
    s32 args[2];
    if (*(u8*)(p + 0xB0) == 0) {
        OSLockMutex(gConnectionLock);
        took = 1;
    }
    DWC_CloseAllConnectionsHard(DWC_CancelMatching());
    if (took != 0) {
        OSUnlockMutex(gConnectionLock);
    }
    args[0] = 0;
    args[1] = 0;
    // r5..r7 are not set in this function (stale), so they are passed as 0.
    DWC_SetOwnStatusData(args, 8, 0, 0, 0);
    Net_ResetSession();
    gNetThrottled = 0;
    gNetThrottleTimeLeft = lbl_80600480;
}
}

// 0x80208CA8
// Returns 1 when the byte at +0x8 is 0 or the word at +0x4 is 6, else 0.
extern "C" s32 WiiDriver_IsServerOrOffline(u8* a3) {
    if (*(u8*)(a3 + 0x8) == 0 || *(s32*)(a3 + 0x4) == 6) {
        return 1;
    }
    return 0;
}


extern "C" {
void* Heap_Alloc(u8* heap, u32 size); // 0x801EEB20 (heap_alloc.cpp)

s32   HeapInit(u8* arg0, u8* arg1, u32 arg2);  // 0x801EF8DC (engine.cpp)

extern u8   sMemPoolObj[]; // 0x805FB7A8 (heap selector record, +4 is the flag)

extern s32  lbl_805FB7E4;   // 0x805FB7E4 (running byte total)

extern u8   gMainHeap[]; // 0x8047CAC0 (main heap object, second heap at +0x394)

void* Heap_AllocAligned(u8* obj, u32 a, u32 v);

extern const char lbl_80387380[];

extern u8 gWiiDriverHeapLock[];

void NetPacketBuf_Reset(u8* slot);                    // 0x801F5B30

void Net_SubmitCurrentPacket(void);                        // 0x801F3BB8

s32 fn_801F5E3C(void);  // 0x801F5E3C

void fn_801F5E48(void* a, s32 b);              // 0x801F5E48

void fn_801F5E4C(void* a, s32 b);              // 0x801F5E4C

extern u8 gNetFoundGames[];

extern u8 gPacketRing[];

extern u8 gNetReceiveRing[];

extern u8 gNetOutgoingStream[];

extern u8 gNetIncomingStream[];

extern u8 gStrCreatedGameTrackerSema[];

extern u8* gNetCurrentPacket;

extern s32 gNetSendSequence;

extern s32 gNetExpectedSequence;

extern s32 gNetPacketsReceived;

extern s32 lbl_805FB984;

extern s32 gNetBytesReceived;

extern s32 lbl_805FB98C;

extern s32 gNetAckCount;

extern s32 gNetShutdownRequested;

extern s32 lbl_805FB9AC;

extern u32 gEventPostCurrentSize;

extern u32 gEventReceiveCurrentSize;

extern s32 gEventPostTotalSize;

extern u32 gEventReceiveTotalSize;

extern u32 gEventPostPeakSize;

extern u32 gEventReceivePeakSize;

extern u32 lbl_805FB9C8;

extern u32 lbl_805FB9CC;

extern s32 gNetDispatchResumeIndex;

extern u32 gNetEmptyPacketsSkipped;

u8*  TimeStamp_SetNow(void* p);                                          // 0x80142500

f32  TimerReset(u8* timer);                                         // 0x80142744

f32  TimerGetSeconds(void* timer);                                  // 0x80142538

void WiiDriver_OnLoginDone(s32 flag);                                         // 0x80207BE4

s32  DWC_CheckUserData(u8* p);                                            // 0x802FAC0C

void DWC_CreateUserData(u8* p);                                            // 0x802FABD4

void DWC_InitFriendsMatch(s32 a, u8* buf, s32 b, const void* str, void* c, s32 d, s32 e, u8* buf2, s32 f);  // 0x802E8FD4

s32  DWC_LoginAsync(s16* name, s32 a, void* cb, s32 b);                // 0x802E9668

extern u8  gNetPlayerData[];          // player data block

extern u8  lbl_805F9950;            // 0x805F9950

extern f32 lbl_80600478;            // 0x80600478 (timeout, seconds)

extern const char gStrSoErrorFallback[];  // 0x805F9920 ("?" fallback text)

extern const char lbl_805F9928[];  // 0x805F9928

extern const char lbl_805F9930[];  // 0x805F9930

s32 OSTryLockMutex(u8* p);

extern s32 gMatchupRequestPending;                         // small_8013.cpp
}

extern s32 gNetShutdownPending;

extern "C" {
// 0x801D54B0
// Adds size to lbl_805FB7E4, takes a block of that size from the main heap (or the second
// heap at +0x394 when sMemPoolObj+4 is set), zeroes obj+0x390 and initialises obj on the
// block with HeapInit. Returns 1 on success, 0 when no heap could supply the block.
s32 Heap_CreateFromMain(u8* obj, s32 size) {
    s32 pick = 0;
    u8* block;
    lbl_805FB7E4 += size;
    if (*(s32*)(sMemPoolObj + 4) == 0) {
        pick = 1;
        block = (u8*)Heap_Alloc(gMainHeap, (u32)size);
    } else {
        block = (u8*)Heap_Alloc(gMainHeap + 0x394, (u32)size);
    }
    if (block == NULL) {
        block = (u8*)Heap_Alloc(gMainHeap + pick * 0x394, (u32)size);
        if (block == NULL) {
            return 0;
        }
    }
    *(s32*)(obj + 0x390) = 0;
    HeapInit(obj, block, (u32)size);
    return 1;
}
}

// 0x801F38E8
extern "C" void Net_SetShutdownPending(s32 a3) {
    gNetShutdownPending = a3;
}

extern "C" {
// 0x801F5540
void Net_ResetSession(void) {
    u8* base = gNetFoundGames;
    s32 k;

    gNetPacketsReceived = 0;
    lbl_805FB984 = 0;
    gNetBytesReceived = 0;
    lbl_805FB98C = 0;
    gNetAckCount = 0;
    if (gNetCurrentPacket != NULL) {
        NetPacketBuf_Reset(gNetCurrentPacket);
        Net_SubmitCurrentPacket();
    }
    gNetSendSequence = 1;
    gNetExpectedSequence = 1;
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(base + 0x3C4, gStrCreatedGameTrackerSema, 1);
    *(s32*)(base + 0x3C0) = 0;
    fn_801F5E4C(base + 0x3C4, 0);
    for (k = 0; k < 2; k++) {
        u8* p = base + k * 0x1E0;
        if (*(u8*)(p + 0x94) != 0) {
            *(u8*)(p + 0x94) = 0;
            *(s32*)(base + 0x3C0) = *(s32*)(base + 0x3C0) - 1;
            if (*(s32*)(base + 0x3C0) < 0) {
                *(s32*)(base + 0x3C0) = 0;
            }
        }
        if (*(u8*)(p + 0x134) != 0) {
            *(u8*)(p + 0x134) = 0;
            *(s32*)(base + 0x3C0) = *(s32*)(base + 0x3C0) - 1;
            if (*(s32*)(base + 0x3C0) < 0) {
                *(s32*)(base + 0x3C0) = 0;
            }
        }
        if (*(u8*)(p + 0x1D4) != 0) {
            *(u8*)(p + 0x1D4) = 0;
            *(s32*)(base + 0x3C0) = *(s32*)(base + 0x3C0) - 1;
            if (*(s32*)(base + 0x3C0) < 0) {
                *(s32*)(base + 0x3C0) = 0;
            }
        }
    }
    fn_801F5E48(base + 0x3C4, 0);
    *(s32*)(gPacketRing + 0xC) = -1;
    *(s32*)(gPacketRing + 0x8) = -1;
    *(s32*)(gNetReceiveRing + 0xC) = -1;
    *(s32*)(gNetReceiveRing + 0x8) = -1;
    gNetShutdownRequested = 0;
    lbl_805FB9AC = 0;
    gNetEmptyPacketsSkipped = 0;
    gNetDispatchResumeIndex = 0;
    gEventPostCurrentSize = 0;
    gEventReceiveCurrentSize = 0;
    gEventPostTotalSize = 0;
    gEventReceiveTotalSize = 0;
    gEventPostPeakSize = 0;
    gEventReceivePeakSize = 0;
    lbl_805FB9C8 = 0;
    lbl_805FB9CC = 0;
    *(s32*)(gNetIncomingStream + 0x0) = 0;
    *(s32*)(gNetIncomingStream + 0xC) = 0;
    *(s32*)(gNetIncomingStream + 0x8) = 0;
    *(s32*)(gNetIncomingStream + 0x10) = 0;
    *(s32*)(gNetOutgoingStream + 0x0) = 0;
    *(s32*)(gNetOutgoingStream + 0xC) = 0;
    *(s32*)(gNetOutgoingStream + 0x8) = 0;
    *(s32*)(gNetOutgoingStream + 0x10) = 0;
    gNetThrottled = 0;
}

// 0x8020716C
// Maps an error code (0 and negative values) to its message text; unknown codes give "?".
const char* SoErrorName(s32 code) {
    switch (code) {
    case (-0x7FFFFFFF - 1): return (const char*)(gNetErrorText + 0xc);
    case -0x79: return (const char*)(gNetErrorText + 0x498);
    case -0x70: return (const char*)(gNetErrorText + 0x484);
    case -0x6F: return (const char*)(gNetErrorText + 0x46c);
    case -0x6D: return (const char*)(gNetErrorText + 0x460);
    case -0x6C: return (const char*)(gNetErrorText + 0x454);
    case -0x6B: return (const char*)(gNetErrorText + 0x448);
    case -0x66: return (const char*)(gNetErrorText + 0x438);
    case -0x65: return (const char*)(gNetErrorText + 0x420);
    case -0x64: return (const char*)(gNetErrorText + 0x40c);
    case -0x4E: return (const char*)(gNetErrorText + 0x400);
    case -0x4D: return (const char*)(gNetErrorText + 0x3f4);
    case -0x4C: return (const char*)(gNetErrorText + 0x3e4);
    case -0x4B: return (const char*)(gNetErrorText + 0x3d8);
    case -0x4A: return (const char*)(gNetErrorText + 0x3cc);
    case -0x49: return (const char*)(gNetErrorText + 0x3c0);
    case -0x48: return (const char*)(gNetErrorText + 0x3b4);
    case -0x47: return (const char*)(gNetErrorText + 0x3a8);
    case -0x46: return (const char*)(gNetErrorText + 0x39c);
    case -0x45: return (const char*)(gNetErrorText + 0x38c);
    case -0x44: return (const char*)(gNetErrorText + 0x378);
    case -0x43: return (const char*)(gNetErrorText + 0x36c);
    case -0x42: return (const char*)(gNetErrorText + 0x360);
    case -0x41: return (const char*)(gNetErrorText + 0x354);
    case -0x40: return (const char*)(gNetErrorText + 0x344);
    case -0x3F: return (const char*)(gNetErrorText + 0x334);
    case -0x3E: return (const char*)(gNetErrorText + 0x328);
    case -0x3D: return (const char*)(gNetErrorText + 0x31c);
    case -0x3C: return (const char*)(gNetErrorText + 0x310);
    case -0x3B: return (const char*)(gNetErrorText + 0x304);
    case -0x3A: return (const char*)(gNetErrorText + 0x2f4);
    case -0x39: return (const char*)(gNetErrorText + 0x2e8);
    case -0x38: return (const char*)(gNetErrorText + 0x2dc);
    case -0x37: return (const char*)(gNetErrorText + 0x2d0);
    case -0x36: return (const char*)(gNetErrorText + 0x2c4);
    case -0x35: return (const char*)(gNetErrorText + 0x2b8);
    case -0x34: return (const char*)(gNetErrorText + 0x2ac);
    case -0x33: return (const char*)(gNetErrorText + 0x29c);
    case -0x32: return (const char*)(gNetErrorText + 0x290);
    case -0x31: return (const char*)(gNetErrorText + 0x284);
    case -0x30: return (const char*)(gNetErrorText + 0x278);
    case -0x2F: return (const char*)(gNetErrorText + 0x26c);
    case -0x2E: return (const char*)(gNetErrorText + 0x260);
    case -0x2D: return (const char*)(gNetErrorText + 0x254);
    case -0x2C: return (const char*)(gNetErrorText + 0x248);
    case -0x2B: return (const char*)(gNetErrorText + 0x23c);
    case -0x2A: return (const char*)(gNetErrorText + 0x230);
    case -0x29: return (const char*)(gNetErrorText + 0x224);
    case -0x28: return (const char*)(gNetErrorText + 0x214);
    case -0x27: return (const char*)(gNetErrorText + 0x204);
    case -0x26: return (const char*)(gNetErrorText + 0x1f8);
    case -0x25: return (const char*)(gNetErrorText + 0x1e8);
    case -0x24: return (const char*)(gNetErrorText + 0x1d8);
    case -0x23: return (const char*)(gNetErrorText + 0x1cc);
    case -0x22: return (const char*)(gNetErrorText + 0x1c0);
    case -0x21: return (const char*)(gNetErrorText + 0x1b4);
    case -0x20: return (const char*)(gNetErrorText + 0x1a8);
    case -0x1F: return (const char*)(gNetErrorText + 0x19c);
    case -0x1E: return (const char*)(gNetErrorText + 0x190);
    case -0x1D: return lbl_805F9930;
    case -0x1C: return (const char*)(gNetErrorText + 0x184);
    case -0x1B: return (const char*)(gNetErrorText + 0x178);
    case -0x1A: return (const char*)(gNetErrorText + 0x168);
    case -0x19: return (const char*)(gNetErrorText + 0x15c);
    case -0x18: return (const char*)(gNetErrorText + 0x150);
    case -0x17: return (const char*)(gNetErrorText + 0x140);
    case -0x16: return (const char*)(gNetErrorText + 0x134);
    case -0x15: return (const char*)(gNetErrorText + 0x128);
    case -0x14: return (const char*)(gNetErrorText + 0x11c);
    case -0x13: return (const char*)(gNetErrorText + 0x110);
    case -0x12: return lbl_805F9928;
    case -0x11: return (const char*)(gNetErrorText + 0x100);
    case -0x10: return (const char*)(gNetErrorText + 0xf0);
    case -0xF: return (const char*)(gNetErrorText + 0xe0);
    case -0xE: return (const char*)(gNetErrorText + 0xd0);
    case -0xD: return (const char*)(gNetErrorText + 0xc0);
    case -0xC: return (const char*)(gNetErrorText + 0xb4);
    case -0xB: return (const char*)(gNetErrorText + 0xa4);
    case -0xA: return (const char*)(gNetErrorText + 0x98);
    case -0x9: return (const char*)(gNetErrorText + 0x8c);
    case -0x8: return (const char*)(gNetErrorText + 0x80);
    case -0x7: return (const char*)(gNetErrorText + 0x74);
    case -0x6: return (const char*)(gNetErrorText + 0x68);
    case -0x5: return (const char*)(gNetErrorText + 0x58);
    case -0x4: return (const char*)(gNetErrorText + 0x40);
    case -0x3: return (const char*)(gNetErrorText + 0x30);
    case -0x2: return (const char*)(gNetErrorText + 0x24);
    case -0x1: return (const char*)(gNetErrorText + 0x18);
    case 0: return (const char*)(gNetErrorText + 0x0);
    default: return gStrSoErrorFallback;
    }
}

// 0x80207734
// Runs Heap_AllocAligned on gWiiDriverHeap under the lock at gWiiDriverHeapLock and reports a debug message on
// failure. Returns the result of Heap_AllocAligned.
void* WiiDriverHeap_Alloc(s32 /*user*/, s32 arg1, s32 arg2) {
    OSLockMutex(gWiiDriverHeapLock);
    void* r = Heap_AllocAligned(gWiiDriverHeap, arg2, arg1);
    OSUnlockMutex(gWiiDriverHeapLock);
    if (r == NULL) {
        OSReport(lbl_80387380);
    }
    return r;
}

// 0x80207DCC
// One-time init of the 0x40-byte player data block and its record stream, then waits (5 ms
// sleeps, up to lbl_80600478 seconds) for the init callback WiiDriver_OnLoginDone to set gFriendsLoginFinished,
// servicing the pending event (1: DWC_ClearError, 2..7: mark the init as failed). Returns 0 when
// the stream could not be opened, else 1.
s32 WiiDriver_LoginFriendsMatch(void) {
    s16 name[16];
    u8 timer[8];
    s32 ev;
    s32 aux;
    s32 got;
    s32 prev;

    if (gWiiDriverInitDone != 0) {
        return 1;
    }
    if (DWC_CheckUserData(gNetPlayerData) == 0) {
        DWC_CreateUserData(gNetPlayerData);
        memset(gNetPlayerData + 0x40, 0, 0x300);
    }
    DWC_InitFriendsMatch(0, gNetPlayerData, 0x2C61, (const void*)(gNetErrorText + 0x56C), (void*)&lbl_805F9950,
                0x3E80, 0x3E80, gNetPlayerData + 0x40, 0x40);
    gFriendsLoginFinished = 0;
    // Widen the NUL-terminated byte string at +0xB40 into name[] (at most 16 entries).
    for (s32 i = 0; i < 16; i++) {
        s32 c = (s8) * (gNetPlayerData + 0xB40 + i);
        name[i] = (s16)c;
        if (c == 0) break;
    }
    if (DWC_LoginAsync(name, 0, (void*)WiiDriver_OnLoginDone, 0) == 0) {
        return 0;
    }
    prev = -1;
    TimeStamp_SetNow(timer);
    TimerReset(timer);
    while (gFriendsLoginFinished == 0 && TimerGetSeconds(timer) < lbl_80600478) {
        DWC_ProcessFriendsMatch();
        u64 ticks = (u64)(OSGetBusClock() / 4 / 1000) * 5;
        OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
        got = DWC_GetState();
        if (got != prev) {
            prev = got;  // the asm has a 7-entry jump table here; every entry goes to the next step
        }
        if (DWC_GetLastErrorEx(&aux, &ev) != 0) {
            if (ev == 1) {
                DWC_ClearError();
            } else if (ev >= 2 && ev < 8) {
                gFriendsLoginFinished = 1;
                gFriendsLoginSucceeded = 0;
            }
        }
    }
    return 1;
}

// 0x8020890C
// Per-frame step for the connection lock gConnectionLock: while the lock is free and the
// counter at +0xB4 is positive it spins (at most 1000 iterations) and then sets the flag at +0xB0.
void ConnectionLock_Step(u8* arg0) {
    if (OSTryLockMutex(gConnectionLock) == 0) {
        if (*(u8*)(arg0 + 0xB0) == 0) {
            s32 spin = 0;
            for (;;) {
                u32 ticks = *(u32*)0x800000F8;
                u32 hi = (u32)(((unsigned long long)(ticks >> 2) * 0x10624DD3ull) >> 32);
                OSSleepTicks(0, hi >> 6);
                if (OSTryLockMutex(gConnectionLock) != 0) {
                    break;
                }
                if (*(s32*)(arg0 + 0xB4) <= 0) {
                    OSLockMutex(gConnectionLock);
                    break;
                }
                spin += 1;
                if (spin >= 0x3E8) {
                    break;
                }
            }
            if (spin >= 0x3E8) {
                OSLockMutex(gNetLock);
                *(u8*)(arg0 + 0xB0) = 1;
                gWiiDriverThreadKeepRunning = 0;
                if (gMatchupRequestPending == 0) {
                    StatusFlags_Set(0x10000u);
                }
            }
        } else if (*(s32*)(arg0 + 0xB4) <= 0) {
            OSLockMutex(gConnectionLock);
            *(u8*)(arg0 + 0xB0) = 0;
        }
    } else if (*(u8*)(arg0 + 0xB0) != 0) {
        *(u8*)(arg0 + 0xB0) = 0;
    }
}
}
