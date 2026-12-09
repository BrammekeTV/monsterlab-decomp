// Misc 0x8015xxxx-0x8016xxxx functions: render display-list ring, GX BP helpers, texture-manager
// cleanup, frame-timing stats.
#include <string.h>
#include "game/fp_convert.h"
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"

extern "C" {

void fn_8014ACCC(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH);              // 0x8014ACCC
u64    TimeStamp_ElapsedMicros(u8* timer);                                             // 0x801425DC
void   fn_8016A2B8(u8* p);                                                 // 0x8016A2B8
void   SgLight_Refresh(u8* obj);                                               // 0x80172E84
void*  SgLight_Create(s32 a, const void* b);                                  // 0x80172F70
void   SgList_Remove(void* p);                                               // 0x801731C8
void   fn_801732B0(u8* p);                                                 // 0x801732B0
s32    fn_80174C2C(u8* p);                                                 // 0x80174C2C
void   VideoMode_Init(void);                                                  // 0x80188D24

void   TextureRelease(void* tex);                                          // 0x80184028

extern s32  gTextureLoadCounter;           // 0x805FB4B0
extern s32  lbl_805FB4B4;           // 0x805FB4B4

extern void* lbl_805FB528;          // 0x805FB528
extern void* lbl_805FB52C;          // 0x805FB52C

extern u8*  gDefaultLight;           // 0x805FB5DC (default light)
extern s32  gFrameTimeRingIndex;           // 0x805FB5E0 (frame-time ring index)
extern s32  gFrameTimeRingCount;           // 0x805FB5E4 (frame-time ring count)
extern u32  gStatsPrevTimeHi;           // 0x805FB5E8 (previous timer, high word)
extern u32  gStatsPrevTimeLo;           // 0x805FB5EC (previous timer, low word)
extern u8   gStatsTimer[];         // 0x805FB5F0 (timer)

extern u8   lbl_8040ADD0[];         // 0x8040ADD0

extern u8   gFrameStats[];         // 0x80412998 (frame stats, 2 x 0x44 + ring at +0xD8)

}

extern "C" {

// 0x80157494
// Reads the table of 16-bit pairs at lbl_8040ADD0+0x18 (size from fn_8014ACCC) and interleaves
// it into the back buffer lbl_805FB52C (4 rows of 0xC0 bytes per pass, 9 passes), then swaps the
// two buffers lbl_805FB528 / lbl_805FB52C.
void fn_80157494(void) {
    s32 sp10 = 0;
    s32 spC = 0;
    fn_8014ACCC(4, *(u8*)(lbl_8040ADD0 + 0x9), *(u16*)lbl_8040ADD0, *(u16*)(lbl_8040ADD0 + 0x2), &sp10, &spC, 0, 0);
    u8* src = *(u8**)(lbl_8040ADD0 + 0x18);
    DCInvalidateRange(src, sp10);
    u8* base = (u8*)lbl_805FB52C;
    for (s32 pass = 0; pass < 9; pass++) {
        u8* row0 = base;
        u8* row1 = base + 0xC0;
        u8* row2 = base + 0x180;
        u8* row3 = base + 0x240;
        for (s32 k = 0; k < 0xC; k++) {
            for (s32 j = 0; j < 4; j++) {
                *(u16*)(row0 + j * 4)     = *(u16*)(src + 0x00 + j * 2);
                *(u16*)(row0 + j * 4 + 2) = *(u16*)(src + 0x20 + j * 2);
                *(u16*)(row1 + j * 4)     = *(u16*)(src + 0x08 + j * 2);
                *(u16*)(row1 + j * 4 + 2) = *(u16*)(src + 0x28 + j * 2);
                *(u16*)(row2 + j * 4)     = *(u16*)(src + 0x10 + j * 2);
                *(u16*)(row2 + j * 4 + 2) = *(u16*)(src + 0x30 + j * 2);
                *(u16*)(row3 + j * 4)     = *(u16*)(src + 0x18 + j * 2);
                *(u16*)(row3 + j * 4 + 2) = *(u16*)(src + 0x38 + j * 2);
            }
            row0 += 0x10;
            row1 += 0x10;
            row2 += 0x10;
            row3 += 0x10;
            src += 0x40;
        }
        base += 0x300;
    }
    void* tmp = lbl_805FB528;
    lbl_805FB528 = lbl_805FB52C;
    lbl_805FB52C = tmp;
}

// 0x80169AA8
// Releases every entry of the four resource lists (+0x28, +0x10, +0x4, +0x1C) that is owned by
// arg0: unlinks it and drops its refcount, freeing it when the count reaches zero.
void fn_80169AA8(u8* arg0) {
    u8* node = *(u8**)(arg0 + 0x28);
    while (node != NULL) {
        u8* item = node - 0x4;
        node = *(u8**)node;
        if (*(s32*)(item + 0x10) == 1) {
            u8* o = *(u8**)(item + 0xC);
            u8* owner = (o != NULL) ? o - 0x28 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x4);
                s32 rc = *(s32*)(item + 0x10) - 1;
                *(s32*)(item + 0x10) = rc;
                if (rc == 0) {
                    fn_801732B0(item);
                }
            }
        }
    }
    node = *(u8**)(arg0 + 0x10);
    while (node != NULL) {
        u8* item = node - 0x10;
        node = *(u8**)node;
        if (*(s32*)(item + 0x4) == 1) {
            u8* o = *(u8**)(item + 0x18);
            u8* owner = (o != NULL) ? o - 0x10 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x10);
                fn_80174C2C(item);
            }
        }
    }
    node = *(u8**)(arg0 + 0x4);
    while (node != NULL) {
        u8* item = node - 0x28;
        node = *(u8**)node;
        if (*(s32*)(item + 0x24) == 1) {
            u8* o = *(u8**)(item + 0x30);
            u8* owner = (o != NULL) ? o - 0x4 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x28);
                s32 rc = *(s32*)(item + 0x24) - 1;
                *(s32*)(item + 0x24) = rc;
                if (rc == 0) {
                    TextureRelease(item);
                }
            }
        }
    }
    node = *(u8**)(arg0 + 0x1C);
    while (node != NULL) {
        u8* item = node - 0x4;
        node = *(u8**)node;
        if (*(s32*)(item + 0x10) == 1) {
            u8* o = *(u8**)(item + 0xC);
            u8* owner = (o != NULL) ? o - 0x1C : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x4);
                s32 rc = *(s32*)(item + 0x10) - 1;
                *(s32*)(item + 0x10) = rc;
                if (rc == 0) {
                    fn_8016A2B8(item);
                }
            }
        }
    }
}

// 0x8016DFF0
// Frame-stat/lighting init: creates the "defaultLight" object and sets its fields, clears the
// two stats blocks at gFrameStats (+0x00 and +0x50), then twice rolls the frame-time ring
// (delta of the 64-bit timer, clamped to 0x7FFFFFFF) and shifts the stats block at +0x50 into
// +0x94, taking the two counters gTextureLoadCounter/B4.
// (The original also fills unused stack locals with the same default values; omitted.)
void fn_8016DFF0(void) {
    VideoMode_Init();
    gDefaultLight = (u8*)SgLight_Create(0, "defaultLight");   // string at 0x80376BC4
    *(f32*)(gDefaultLight + 0x20) = 0.0f;
    *(f32*)(gDefaultLight + 0x24) = 0.0f;
    *(f32*)(gDefaultLight + 0x28) = 0.0f;
    *(f32*)(gDefaultLight + 0x38) = -0.0f;
    *(f32*)(gDefaultLight + 0x3C) = -0.0f;
    *(f32*)(gDefaultLight + 0x40) = -1.0f;
    *(f32*)(gDefaultLight + 0x44) = 0.5f;
    *(f32*)(gDefaultLight + 0x48) = 0.5f;
    *(f32*)(gDefaultLight + 0x4C) = 0.5f;
    *(f32*)(gDefaultLight + 0x50) = 1.0f;
    SgLight_Refresh(gDefaultLight);

    *(f32*)(gFrameStats + 0x4C) = 0.0f;
    u8* cur = gFrameStats + 0x50;
    u8* prev = gFrameStats + 0x94;
    *(f32*)(gFrameStats + 0x00) = 0.0f;
    *(f32*)(gFrameStats + 0x04) = 0.0f;
    *(f32*)(gFrameStats + 0x08) = 0.0f;
    *(f32*)(gFrameStats + 0x0C) = 0.0f;
    *(f32*)(gFrameStats + 0x10) = 0.4f;
    *(f32*)(gFrameStats + 0x14) = 0.4f;
    *(f32*)(gFrameStats + 0x18) = 0.4f;
    *(f32*)(gFrameStats + 0x1C) = 1.0f;
    *(f32*)(gFrameStats + 0x20) = 0.0f;
    *(f32*)(gFrameStats + 0x24) = 0.0f;
    *(f32*)(gFrameStats + 0x28) = 0.0f;
    *(f32*)(gFrameStats + 0x2C) = 1.0f;
    *(f32*)(gFrameStats + 0x30) = 0.0f;
    *(f32*)(gFrameStats + 0x34) = 0.0f;
    *(f32*)(gFrameStats + 0x38) = 0.0f;
    *(f32*)(gFrameStats + 0x3C) = 0.0f;
    *(f32*)(gFrameStats + 0x40) = 0.0f;
    *(f32*)(gFrameStats + 0x44) = 0.0f;
    *(f32*)(gFrameStats + 0x48) = 0.0f;
    *(f32*)(gFrameStats + 0x4C) = 10.0f;
    for (s32 n = 0; n < 2; n++) {
        u64 t = TimeStamp_ElapsedMicros(gStatsTimer);
        u32 lo = (u32)t;
        u32 hi = (u32)(t >> 32);
        u64 d = t - (((u64)gStatsPrevTimeHi << 32) | gStatsPrevTimeLo);
        s32 delta = (s32)(u32)d;
        if (d > 0x7FFFFFFFull) {
            delta = 0x7FFFFFFF;
        }
        gStatsPrevTimeLo = lo;
        s32 idx = gFrameTimeRingIndex + 1;
        gStatsPrevTimeHi = hi;
        gFrameTimeRingIndex = idx;
        if (idx >= 0x20) {
            idx = 0;
            gFrameTimeRingIndex = 0;
        }
        *(s32*)(gFrameStats + 0xD8 + idx * 4) = delta;
        if (gFrameTimeRingCount < 0x20) {
            gFrameTimeRingCount += 1;
        }
        // Shift the current block (+0x50) into the previous block (+0x94); words +0x38/+0x40 are
        // replaced by the two global counters (the original copies them first, then overwrites).
        *(s32*)(prev + 0x00) = *(s32*)(cur + 0x00);
        for (s32 o = 0x4; o <= 0x34; o += 4) {
            *(s32*)(prev + o) = *(s32*)(cur + o);
        }
        *(s32*)(prev + 0x3C) = *(s32*)(cur + 0x3C);
        *(s32*)(prev + 0x38) = gTextureLoadCounter;
        *(s32*)(prev + 0x40) = lbl_805FB4B4;
        gTextureLoadCounter = 0;
        lbl_805FB4B4 = 0;
        memset(cur, 0, 0x44);
    }
}

}  // extern "C"
