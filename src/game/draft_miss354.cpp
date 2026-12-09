// Drafts miss354: network/movie setup (0x801F2EE4), audio stream refill and voice start
// (0x80201BD4, 0x80203ABC), a textured quad draw (0x802044C0), audio-mixer buffer setup
// (0x80205454), listener pan/volume helpers (0x802095B0, 0x8020B1E0) and the battle AI action
// pick (0x8020E04C).
#include <math.h>
#include "game/fp_convert.h"
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "game/part.h"

typedef void (*VFn)(void*);

extern "C" {

void* MemAllocSmall(u32 size);                                  // 0x801D41CC

void* MemAllocCounted(s32 n);                                       // 0x801D40E0
s32   fn_801F5E3C(void);               // 0x801F5E3C
void  fn_801F5E44(void);                                        // 0x801F5E44
void  fn_801F5E48(void* a, s32 b);                              // 0x801F5E48
void  fn_801F5E4C(void* a, s32 b);                              // 0x801F5E4C

void* WiiDriver_Construct(void* self);                                  // 0x802080B8 (constructor, returns this)

extern const char lbl_805F9828[];   // 0x805F9828 ("Receive")
extern const char gStrCreatedGameTrackerSema[];   // 0x80385FC0 ("CreatedGameTrackerSema")
extern const char gStrNetErrorManager[];   // 0x80385FD8 ("NetErrorManager")

extern u8   lbl_804DD140[];         // 0x804DD140 (network manager block)
extern u8   gMoviePacketRing[];         // 0x804EC590 (movie packet ring)

extern s32  lbl_805F97F8;           // 0x805F97F8
extern s32  lbl_805F97FC;           // 0x805F97FC

extern f32  gEventMgrTimeStep;           // 0x805FB91C
extern s32  gEventQueueCount;           // 0x805FB950
extern s32  lbl_805FB954;           // 0x805FB954
extern s32  lbl_805FB958;           // 0x805FB958
extern u8*  lbl_805FB95C;           // 0x805FB95C
extern void* lbl_805FB964;          // 0x805FB964 (movie player)
extern void* gMovieCurrentTarget;          // 0x805FB968
extern u32  lbl_805FB96C;           // 0x805FB96C
extern s32  lbl_805FB970;           // 0x805FB970
extern s32  lbl_805FB980;           // 0x805FB980
extern s32  lbl_805FB984;           // 0x805FB984
extern s32  lbl_805FB988;           // 0x805FB988
extern s32  lbl_805FB98C;           // 0x805FB98C
extern s32  lbl_805FB990;           // 0x805FB990
extern s32  lbl_805FB994;           // 0x805FB994
extern s32  lbl_805FB9A8;           // 0x805FB9A8
extern s32  lbl_805FB9AC;           // 0x805FB9AC
extern u32  gEventPostCurrentSize;           // 0x805FB9B0
extern u32  lbl_805FB9B4;           // 0x805FB9B4
extern s32  gEventPostTotalSize;           // 0x805FB9B8
extern u32  lbl_805FB9BC;           // 0x805FB9BC
extern u32  gEventPostPeakSize;           // 0x805FB9C0
extern u32  lbl_805FB9C4;           // 0x805FB9C4
extern u32  lbl_805FB9C8;           // 0x805FB9C8
extern u32  lbl_805FB9CC;           // 0x805FB9CC
extern s32  lbl_805FB9D4;           // 0x805FB9D4
extern s32  gLockDepth;           // 0x805FB9D8
extern u32  lbl_805FB9DC;           // 0x805FB9DC
extern u8   lbl_805FB9E0[];         // 0x805FB9E0 (byte flag)
extern u32  lbl_805FB9E4;           // 0x805FB9E4
extern s32  lbl_805FB9E8;           // 0x805FB9E8
extern s32  lbl_805FB9F4;           // 0x805FB9F4
extern u8*  lbl_805FB9F8;           // 0x805FB9F8

// 0x801F2EE4
// Network manager reset: allocates the receive buffer and the movie player once, sets up the
// semaphores and clears every queue counter.
void fn_801F2EE4(void) {
    u8* net = lbl_804DD140;
    u8* sema = net + 0x40;
    u8* base = net + 0x20000;

    if (lbl_805FB9F8 == NULL) {
        lbl_805FB9F4 = 0x20000;
        lbl_805FB9F8 = (u8*)MemAllocSmall(0x20000U);
    }
    lbl_805FB9E0[0] = 0;
    if (lbl_805FB964 == NULL) {
        void* player = MemAllocCounted(0xC4);
        if (player != NULL) {
            player = WiiDriver_Construct(player);
        }
        lbl_805FB964 = player;
        (*(VFn*)(*(u8**)player + 0xC))(player);
    }
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(base - 0x1B60, lbl_805F9828, 1);
    gLockDepth = 0;
    fn_801F5E44();
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(net + 0x28, gStrNetErrorManager, 1);
    gEventQueueCount = 0;
    lbl_805FB954 = 0;
    lbl_805FB958 = 0;
    lbl_805FB980 = 0;
    lbl_805FB984 = 0;
    lbl_805FB988 = 0;
    lbl_805FB98C = 0;
    lbl_805FB970 = 1;
    lbl_805FB990 = 0;
    lbl_805FB95C = NULL;
    lbl_805F97F8 = 1;
    lbl_805F97FC = 1;
    ((void (*)(void*, const void*, s32))fn_801F5E3C)(sema + 0x3C4, gStrCreatedGameTrackerSema, 1);
    *(s32*)(sema + 0x3C0) = 0;
    fn_801F5E4C(sema + 0x3C4, 0);
    // Two groups of three slots (stride 0xA0 inside a 0x1E0 block): clear the in-use bytes and
    // keep the live-slot counter at +0x3C0 from going negative.
    u8* blk = sema;
    for (s32 i = 0; i < 2; i++) {
        if (*(u8*)(blk + 0x94) != 0) {
            *(u8*)(blk + 0x94) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        if (*(u8*)(blk + 0x134) != 0) {
            *(u8*)(blk + 0x134) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        if (*(u8*)(blk + 0x1D4) != 0) {
            *(u8*)(blk + 0x1D4) = 0;
            s32 n = *(s32*)(sema + 0x3C0) - 1;
            *(s32*)(sema + 0x3C0) = n;
            if (n < 0) *(s32*)(sema + 0x3C0) = 0;
        }
        blk += 0x1E0;
    }
    fn_801F5E48(net + 0x40 + 0x3C4, 0);
    u8* peer = net + 0x428;
    *(s32*)(peer + 0xC) = -1;
    *(s32*)(peer + 0x8) = -1;
    *(s32*)(gMoviePacketRing + 0xC) = -1;
    *(s32*)(gMoviePacketRing + 0x8) = -1;
    lbl_805FB9A8 = 0;
    if (lbl_805FB970 != 0) {
        if (gLockDepth == 0) {
            fn_801F5E4C(base - 0x1B60, 6);
        }
        gMovieCurrentTarget = NULL;
        if (gLockDepth == 0) {
            fn_801F5E48(base - 0x1B60, 6);
        }
    }
    lbl_805FB9AC = 0;
    lbl_805FB96C = 0;
    lbl_805FB9D4 = 0;
    gEventPostCurrentSize = 0;
    lbl_805FB9B4 = 0;
    gEventPostTotalSize = 0;
    lbl_805FB9BC = 0;
    gEventPostPeakSize = 0;
    lbl_805FB9C4 = 0;
    lbl_805FB9C8 = 0;
    lbl_805FB9CC = 0;
    u8* ringB = base - 0x1B7C;
    u8* ringA = base - 0x1B98;
    u8* misc = base - 0x1B48;
    *(s32*)ringB = 0;
    *(s32*)(ringB + 0xC) = 0;
    *(s32*)(ringB + 0x8) = 0;
    *(s32*)(ringB + 0x10) = 0;
    *(s32*)ringA = 0;
    *(s32*)(ringA + 0xC) = 0;
    *(s32*)(ringA + 0x8) = 0;
    *(s32*)(ringA + 0x10) = 0;
    lbl_805FB994 = 0;
    lbl_805FB9DC = 0;
    lbl_805FB9E4 = 0;
    lbl_805FB9E8 = (s32)gEventMgrTimeStep;
    *(u8*)misc = 0;
    *(u8*)(misc + 0x80) = 0;
    *(s32*)(misc + 0x98) = 0;
}

}  // extern "C"
