// PC port test aid: plays Bug Mashing (the BugCatching challenge) for the scripted playthrough. No original code.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "types.h"

BOOL PortInputDriverActive(s32 frame);
void PortInputDriverStitch(BOOL on, f32 x, f32 y, f32 roll, BOOL swing);
extern void* gBugCatching;       // the running Bug Mashing (src/game/bugcatch.cpp), NULL when there is none
extern s32 gScreenWidth;         // 0x805F9388
extern s32 gScreenHeight;        // 0x805F938C

// The test driver in Bug Mashing (the input script's "driver FROM-TO" windows). The bugs walk the screen (straight
// targets: 30 slots of 0x128 bytes at +0xA4, the position at +0x2C/+0x30 in screen units, state at +0x18: 3 and 4
// walking); the hand follows the pointer while it is up (hand states 0 and 2) and squashes what is inside its rectangle when it
// lands (state 4). The driver points the hand at where the nearest walking bug will be when the hand lands, swings the
// Nunchuk once the hand is there, and leaves bugs alone that walk next to a curved target (squashing one costs bugs).
// Called after the stitching driver: it only takes the remote while a Bug Mashing runs.
void PortBugMashDriver(s32 frame) {
    // all the state in one block of a fixed size: a new field keeps the program's data where it was (savestates)
    static union {
        struct {
            f32 lastX[32], lastY[32];
            s32 seen[32];
            s32 swingLeft, cool, lead;
            u8* target;
            s32 downAt;
        } s;
        u8 room[1024];
    } mem;
    u8* g = (u8*)gBugCatching;
    u8* hand = g != NULL ? *(u8**)(g + 0xA0) : NULL;
    if (!PortInputDriverActive(frame) || g == NULL || hand == NULL || *(u8**)(g + 0xA4) == NULL || g[0xAC] != 0) {
        mem.s.target = NULL;
        return;
    }
    static BOOL log = getenv("PORT_BUG_LOG") != NULL;
    if (mem.s.lead == 0) mem.s.lead = 14;
    f32 halfW = 0.5f * gScreenWidth, halfH = 0.5f * gScreenHeight;
    f32 kx = *(f32*)(hand + 0x588), ky = *(f32*)(hand + 0x58C);
    if (kx == 0.0f || ky == 0.0f) return;
    f32 hx = halfW + halfW * kx * *(f32*)(hand + 0x568), hy = halfH + halfH * ky * *(f32*)(hand + 0x56C);
    s32 n = *(s32*)(g + 0xC0);
    if (n > 32) n = 32;
    s32 handState = *(s32*)(hand + 0x4C);
    if (handState == 4 && log)
        fprintf(stderr, "[bugmash] frame %d: hand lands at %.0f,%.0f (%d frames after the swing), %d squashed\n", (int)frame,
                hx, hy, (int)(frame - mem.s.downAt), (int)*(s32*)(g + 0xB4));
    // where each walking bug will be in `lead` frames
    f32 px[32], py[32];
    BOOL ok[32];
    for (s32 i = 0; i < n; i++) {
        u8* e = *(u8**)(g + 0xA4) + i * 0x128;
        s32 st = *(s32*)(e + 0x18);
        f32 x = *(f32*)(e + 0x2C), y = *(f32*)(e + 0x30);
        ok[i] = FALSE;
        if (st == 3 || st == 4) {
            if (mem.s.seen[i] == frame - 1) {
                px[i] = x + (x - mem.s.lastX[i]) * mem.s.lead;
                py[i] = y + (y - mem.s.lastY[i]) * mem.s.lead;
                ok[i] = px[i] > 40.0f && px[i] < 2.0f * halfW - 40.0f && py[i] > 40.0f && py[i] < 2.0f * halfH - 40.0f;
            }
            mem.s.seen[i] = frame;
        }
        mem.s.lastX[i] = x;
        mem.s.lastY[i] = y;
    }
    // the curved targets: not to be squashed
    s32 m = *(s32*)(g + 0xC4);
    for (s32 i = 0; i < n; i++) {
        if (!ok[i]) continue;
        for (s32 j = 0; j < m && *(u8**)(g + 0xA8) != NULL; j++) {
            u8* c = *(u8**)(g + 0xA8) + j * 0x12C;
            s32 st = *(s32*)(c + 0x18);
            f32 dx = *(f32*)(c + 0x2C) - px[i], dy = *(f32*)(c + 0x30) - py[i];
            if ((st == 3 || st == 4) && dx * dx + dy * dy < 90.0f * 90.0f) ok[i] = FALSE;
        }
    }
    if (mem.s.cool > 0) mem.s.cool--;
    // keep the bug the hand is after while it can still be reached, else take the one nearest the hand
    s32 pick = -1;
    for (s32 i = 0; i < n; i++)
        if (ok[i] && *(u8**)(g + 0xA4) + i * 0x128 == mem.s.target) pick = i;
    if (pick < 0) {
        f32 best = 1.0e18f;
        for (s32 i = 0; i < n; i++) {
            if (!ok[i]) continue;
            f32 dx = px[i] - hx, dy = py[i] - hy;
            if (dx * dx + dy * dy < best) { best = dx * dx + dy * dy; pick = i; }
        }
    }
    f32 ax = hx, ay = hy;
    if (pick >= 0) {
        mem.s.target = *(u8**)(g + 0xA4) + pick * 0x128;
        ax = px[pick];
        ay = py[pick];
        f32 dx = ax - hx, dy = ay - hy;
        if (handState != 1 && handState != 4 && mem.s.swingLeft == 0 && mem.s.cool == 0 && dx * dx + dy * dy < 20.0f * 20.0f) {
            mem.s.swingLeft = 32;       // a whole up-and-down of the shake
            mem.s.cool = 50;
            mem.s.downAt = frame;
        }
    }
    PortInputDriverStitch(TRUE, (ax - halfW) / halfW / kx, (ay - halfH) / halfH / ky, 0.0f, mem.s.swingLeft > 0);
    if (mem.s.swingLeft > 0) mem.s.swingLeft--;
}
