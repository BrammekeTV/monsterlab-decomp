// PC port test aid: plays the Stitch-O-Matic for the scripted playthrough. No original code.
#include <math.h>
#include <stdint.h>

#include "types.h"

BOOL PortInputDriverActive(s32 frame);
extern u8* gCurrentExperiment;   // 0x805FB134 (src/game/minigame.cpp): the running challenge
extern u8 gStitchingVtable[];        // the Stitch-O-Matic's vtable (src/game/stitching.cpp)
void PortInputDriverStitch(BOOL on, f32 x, f32 y, f32 roll, BOOL swing);
extern s32 gScreenWidth;         // 0x805F9388
extern s32 gScreenHeight;        // 0x805F938C
extern "C" {
void ScreenPointToWorld(f32* out, f64 t, f32 x, f32 y, u8* cam, f32* nearOut, f32* farOut);  // 0x80073B68
void Quat_GetMatrixAxis(f32* out, u8* quat);   // 0x801455E0
u8*  StitchingItem_AsStaple(u8* item);         // 0x800C73EC
}

// The Stitch-O-Matic's control profile (port_input.cpp) is on while its staple gun is out.
int PortStitchProfileActive(void) {
    u8* c = gCurrentExperiment;
    u8* aim = (c != NULL && *(u8**)(c + 4) == gStitchingVtable) ? *(u8**)(c + 0xA4) : NULL;
    return aim != NULL && *(u8**)(aim + 0x274) != NULL;
}

// The test driver in the Stitch-O-Matic (the input script's "driver FROM-TO" windows): it points the gun at the guide nearest the
// middle of the screen that it has not stapled yet, twists the remote until the staple lies the guide's way, and swings the Nunchuk.
void PortStitchDriver(s32 frame) {
    // all the state in one block of a fixed size: a new field keeps the program's data where it was (savestates)
    static union {
        struct {
            f32 roll;
            s32 swingLeft, cool;
            u8* done[64];
            u32 doneNext;
            u8* shot;         // the guide of the swing under way: held until the gun has fired
            u8* shotLink;     // the preview staple at the start of that swing (the gun takes a new one when it fires)
            s32 shotFrames;
        } s;
        u8 room[1024];
    } mem;
    f32& sRollNow = mem.s.roll;
    s32& sSwingLeft = mem.s.swingLeft;
    s32& sCool = mem.s.cool;
    u8** sDone = mem.s.done;
    u32& sDoneNext = mem.s.doneNext;
    u8*& sShot = mem.s.shot;
    u8*& sShotLink = mem.s.shotLink;
    s32& sShotFrames = mem.s.shotFrames;
    u8* c = gCurrentExperiment;
    u8* aim = (c != NULL && *(u8**)(c + 4) == gStitchingVtable) ? *(u8**)(c + 0xA4) : NULL;
    u8* gun = aim != NULL ? *(u8**)(aim + 0x274) : NULL;
    u8* cam = aim != NULL ? *(u8**)(aim + 0x7C8) : NULL;
    if (!PortInputDriverActive(frame) || gun == NULL || cam == NULL) {
        PortInputDriverStitch(FALSE, 0.0f, 0.0f, 0.0f, FALSE);
        return;
    }
    // the screen -> ground mapping of this frame, from three points (the camera looks straight down)
    f32 cx = 0.5f * gScreenWidth, cy = 0.5f * gScreenHeight;
    f32 o[3], ux[3], uy[3];
    f64 depth = *(f32*)(aim + 0x7CC);
    ScreenPointToWorld(o, depth, cx, cy, cam, NULL, NULL);
    ScreenPointToWorld(ux, depth, cx + 100.0f, cy, cam, NULL, NULL);
    ScreenPointToWorld(uy, depth, cx, cy + 100.0f, cam, NULL, NULL);
    f32 a = (ux[0] - o[0]) / 100.0f, b = (uy[0] - o[0]) / 100.0f;
    f32 d = (ux[2] - o[2]) / 100.0f, e = (uy[2] - o[2]) / 100.0f;
    f32 det = a * e - b * d;
    if (det == 0.0f) return;
    u8* list = c + 0xF4;
    u8* guide = NULL;
    f32 gx = cx, gy = cy, best = 1.0e18f;
    for (s32 i = 0; i < *(s32*)(list + 0x1788); i++) {
        u8* item = list + 0x7E4 + i * 0x14;
        s32 st = *(s32*)(item + 0x10);
        u8* ent = *(u8**)(item + 4);
        if ((st != 2 && st != 3 && st != 5) || ent == NULL) continue;
        BOOL done = FALSE;
        for (s32 k = 0; k < 64; k++) if (sDone[k] == ent) done = TRUE;
        if (done) continue;
        const f32* pos = *(const f32**)(ent + 4);
        f32 wx = pos[0] - o[0], wz = pos[2] - o[2];
        f32 sx = (e * wx - b * wz) / det, sy = (a * wz - d * wx) / det;
        if (fabsf(sx) > cx * 0.8f || fabsf(sy) > cy * 0.8f) continue;
        if (sx * sx + sy * sy < best) { best = sx * sx + sy * sy; guide = ent; gx = cx + sx; gy = cy + sy; }
    }
    if (sCool > 0) sCool--;
    if (sShot != NULL) {
        if (*(u8**)(gun + 0x268) != sShotLink) {          // fired
            sDone[sDoneNext++ % 64] = sShot;
            sShot = NULL;
            sSwingLeft = 0;
        } else if (++sShotFrames > 60) {
            sShot = NULL;                                   // the shake was not seen: swing again
        }
    }
    // the staple lies a little off the gun's own point
    u8* held = *(u8**)(gun + 0x268);
    u8* preview = held != NULL ? (u8*)(uintptr_t)StitchingItem_AsStaple(held) : NULL;
    f32 offX = 0.0f, offZ = 0.0f;
    if (preview != NULL) {
        offX = (*(f32**)(preview + 4))[0] - (*(f32**)(gun + 4))[0];
        offZ = (*(f32**)(preview + 4))[2] - (*(f32**)(gun + 4))[2];
    }
    if (sShot != NULL) guide = sShot;
    if (guide != NULL) {
        const f32* pos = *(const f32**)(guide + 4);
        f32 wx = pos[0] - offX - o[0], wz = pos[2] - offZ - o[2];
        gx = cx + (e * wx - b * wz) / det;
        gy = cy + (a * wz - d * wx) / det;
    }
    f32 err = 10.0f;
    if (guide != NULL) {
        u8* link = *(u8**)(gun + 0x268);
        u8* staple = link != NULL ? (u8*)(uintptr_t)StitchingItem_AsStaple(link) : NULL;
        if (staple != NULL) {
            f32 va[3], vb[3];
            Quat_GetMatrixAxis(va, *(u8**)(staple + 4) + 0xC);
            Quat_GetMatrixAxis(vb, *(u8**)(guide + 4) + 0xC);
            err = atan2f(vb[2], vb[0]) - atan2f(va[2], va[0]);
            while (err > 1.5707964f) err -= 3.1415927f;
            while (err < -1.5707964f) err += 3.1415927f;
            sRollNow -= err / 6.0f;            // the staple turns three times as far as the remote
            if (sRollNow > 1.0471976f) sRollNow -= 1.0471976f;     // a staple turned half round is the same
            if (sRollNow < -1.0471976f) sRollNow += 1.0471976f;
        }
        const f32* g = *(const f32**)(gun + 4);
        const f32* t = *(const f32**)(guide + 4);
        f32 dx = g[0] + offX - t[0], dz = g[2] + offZ - t[2];
        if (sShot == NULL && sCool == 0 && dx * dx + dz * dz < 0.09f && fabsf(err) < 0.12f) {
            sSwingLeft = 32;          // a whole up-and-down of the shake
            sCool = 40;
            sShot = guide;
            sShotLink = held;
            sShotFrames = 0;
        }
    }
    f32 kx = *(f32*)(aim + 0x328), ky = *(f32*)(aim + 0x32C);   // the pointer detector's scale
    if (kx == 0.0f || ky == 0.0f) return;
    PortInputDriverStitch(TRUE, (gx - cx) / cx / kx, (gy - cy) / cy / ky, sRollNow, sSwingLeft > 0);
    if (sSwingLeft > 0) sSwingLeft--;
}
