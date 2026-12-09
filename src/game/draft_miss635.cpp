// Missing functions batch 635: debug-line ring buffer fill, world ray sweep, scene-tree walk,
// bone-attached transform helper, sphere/point approach solver, memory-card style init wait loop.
// Every body is checked against the asm (sh tools/dump.sh).
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

u8*  TimeStamp_SetNow(void* p);                                          // 0x80142500
f32  TimerReset(u8* timer);                                         // 0x80142744
f32  TimerGetSeconds(void* timer);                                  // 0x80142538
void OSSleepTicks(s32 hi, u32 lo);                                   // 0x8023D3C8 (sleep ticks)
void WiiDriver_OnLoginDone(s32 flag);                                         // 0x80207BE4
s32  DWC_CheckUserData(u8* p);                                            // 0x802FAC0C
void DWC_CreateUserData(u8* p);                                            // 0x802FABD4
void DWC_InitFriendsMatch(s32 a, u8* buf, s32 b, const void* str, void* c, s32 d, s32 e, u8* buf2, s32 f);  // 0x802E8FD4
s32  DWC_LoginAsync(s16* name, s32 a, void* cb, s32 b);                // 0x802E9668
void DWC_ProcessFriendsMatch(void);                                             // 0x802E93CC
s32  DWC_GetState(void);                                             // 0x802EA048
s32  DWC_GetLastErrorEx(s32* a, s32* b);                                   // 0x802E48B8
void DWC_ClearError(void);                                             // 0x802E4970

extern s32 lbl_805FB36C;            // 0x805FB36C
extern s32 lbl_805FB374;            // 0x805FB374
extern s32 lbl_805FB380;            // 0x805FB380
extern u8  gNetPlayerData[];          // player data block
extern u8  gNetErrorText[];          // 0x80386ED0 (debug string block)
extern u8  lbl_805F9950;            // 0x805F9950
extern f32 lbl_80600478;            // 0x80600478 (timeout, seconds)

// 0x80207DCC
// One-time init of the 0x40-byte player data block and its record stream, then waits (5 ms
// sleeps, up to lbl_80600478 seconds) for the init callback WiiDriver_OnLoginDone to set lbl_805FB374,
// servicing the pending event (1: DWC_ClearError, 2..7: mark the init as failed). Returns 0 when
// the stream could not be opened, else 1.
s32 WiiDriver_LoginFriendsMatch(void) {
    s16 name[16];
    u8 timer[8];
    s32 ev;
    s32 aux;
    s32 got;
    s32 prev;

    if (lbl_805FB380 != 0) {
        return 1;
    }
    if (DWC_CheckUserData(gNetPlayerData) == 0) {
        DWC_CreateUserData(gNetPlayerData);
        memset(gNetPlayerData + 0x40, 0, 0x300);
    }
    DWC_InitFriendsMatch(0, gNetPlayerData, 0x2C61, (const void*)(gNetErrorText + 0x56C), (void*)&lbl_805F9950,
                0x3E80, 0x3E80, gNetPlayerData + 0x40, 0x40);
    lbl_805FB374 = 0;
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
    while (lbl_805FB374 == 0 && TimerGetSeconds(timer) < lbl_80600478) {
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
                lbl_805FB374 = 1;
                lbl_805FB36C = 0;
            }
        }
    }
    return 1;
}

}  // extern "C"
