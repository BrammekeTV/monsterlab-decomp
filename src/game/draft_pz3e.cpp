// Mixed functions from 0x8017xxxx-0x8020xxxx: orientation helpers, particle/effect records,
// HUD event scan, audio bring-up, heap realloc, disc read state machine.
#include <math.h>
#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo

extern u8  gWorldState[];               // 0x803E6D00 (first word points at the world data)

extern u8  gAsyncFileQueue[];              // 0x8048A8B4 (disc request queue: ring buffer + callbacks)

extern u8  lbl_805FBB10[];              // 0x805FBB10 (flag, see fn_802041F4)
extern u8  lbl_805FBB11[];              // 0x805FBB11

extern "C" {

s32    DVDGetDriveStatus(void);                                  // 0x8025394C
s32    DVDReadAsync(u8* fileInfo, void* addr, s32 len, s32 offset, void* cb, s32 prio);

void   HudSendEvent(void* mgr, s32 id, s32 a, s32 b);            // 0x801BBB68
s32    HudEvalTrigger(void* cond, u8* hud, s32 a);                  // 0x801BBE40
s32    FSMTransition_AllowsState(u8* a, s32 b);                                // 0x801BC4C4

void   fn_802041F4(s32 a3);                                      // 0x802041F4 (read-done callback)

s32    DVDOpen(char* path, u8* p);                           // 0x8024F1E8
void   DVDClose(u8* p);                                       // 0x8024F494

}

static const u32 kHashTimeout = 0xBE048B88u;   // "Timeout"

// Normalize with 1/sqrt (original: frsqrte with two Newton steps); zero stays zero.
static inline void Normalize3(f32* out, const f32* v) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (len2 == 0.0f) {
        out[0] = 0.0f; out[1] = 0.0f; out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = v[0] * inv; out[1] = v[1] * inv; out[2] = v[2] * inv;
    }
}

extern "C" {

// 0x801BB8A0
// Scans the HUD's event table of the current entry for a triggered record: the "Timeout" event
// fires once when the countdown at +0x4C has run out; other records fire when their condition
// (and optional second condition) holds. Then does the same over the owner's shared records
// whose key differs from the current entry's key. Stops at the first record that fires with
// no pending work (+0x10 == 0).
void HudCheckEventTriggers(u8* hud) {
    s32 i = 0;
    s32 off = 0;
    for (;;) {
        s32 idx = *(s32*)(hud + 0x4);
        u8* ent = idx <= -1 ? NULL : *(u8**)(*(u8**)hud) + idx * 0x30;
        if (i >= *(s32*)(ent + 0x2C)) break;
        idx = *(s32*)(hud + 0x4);
        ent = idx > -1 ? *(u8**)(*(u8**)hud) + idx * 0x30 : NULL;
        u32 flags = *(u32*)(hud + 0x28);
        u8* recs = *(u8**)(ent + 0x20);
        s32 id = *(s32*)(recs + off);
        u8* rec = recs + off;
        if (!(flags & 0x100) && (u32)id == kHashTimeout && *(f32*)(hud + 0x4C) <= 0.0f) {
            *(f32*)(hud + 0x4C) = 0.0f;
            *(u32*)(hud + 0x28) = flags | 0x100;
            HudSendEvent(hud, id, 0, 0);
            if (*(s32*)(*(u8**)(rec + 0x8) + 0x10) == 0) return;
        } else if (HudEvalTrigger(rec + 4, hud, 0) != 0) {
            u32 second = *(u32*)(*(u8**)(rec + 0x8) + 0x8);
            s32 ok = 1;
            if ((second >> 27) & 0xF) ok = HudEvalTrigger(&second, hud, 0);
            if (ok != 0) {
                HudSendEvent(hud, id, 0, 0);
                if (*(s32*)(*(u8**)(rec + 0x8) + 0x10) == 0) return;
            }
        }
        off += 0xC;
        i++;
    }
    {
        s32 idx = *(s32*)(hud + 0x4);
        u8* ent = idx > -1 ? *(u8**)(*(u8**)hud) + idx * 0x30 : NULL;
        s32 key = *(s32*)(ent + 0x4);
        u8* owner = *(u8**)hud;
        s32 j = 0;
        off = 0;
        while (j < *(s32*)(owner + 0x2C)) {
            u8* rec = *(u8**)(owner + 0x20) + off;
            if (FSMTransition_AllowsState(*(u8**)(rec + 0x4), key) == 0 && HudEvalTrigger(rec + 8, hud, 0) != 0) {
                HudSendEvent(hud, *(s32*)(rec + 0x0), 0, 0);
                if (*(s32*)(*(u8**)(rec + 0x4) + 0x10) == 0) return;
            }
            off += 0xC;
            j++;
            owner = *(u8**)hud;
        }
    }
}

// 0x801C9DF0
// Builds an orthonormal basis from the direction v: out[3..5] = normalized v, out[0..2] =
// v x up, out[6..8] = (v x up) x v, out[9..11] = 0. up is +Y, or +Z when v is (anti)parallel
// to the default (0,0,1) up. The extra float argument is unused.
void Basis_FromDirection(u8* /*unused*/ obj, const f32* v, f32* out, f32 /*unused*/ s) {
    f32 n[3];
    f32 up[3] = { 0.0f, 0.0f, 1.0f };
    Normalize3(n, v);
    f32 d = up[2] * n[2] + (up[0] * n[0] + up[1] * n[1]);
    d = (f32)fabs(d) - 1.0f;
    if (d > -0.0001f && d < 0.0001f) {
        up[0] = 0.0f; up[1] = 1.0f; up[2] = 0.0f;
    }
    f32 cx = n[1] * up[2] - n[2] * up[1];
    f32 cy = n[2] * up[0] - n[0] * up[2];
    f32 cz = n[0] * up[1] - n[1] * up[0];
    f32 dx = cy * n[2] - cz * n[1];
    f32 dy = cz * n[0] - cx * n[2];
    f32 dz = cx * n[1] - cy * n[0];
    out[3] = n[0];
    out[4] = n[1];
    out[0] = cx;
    out[1] = cy;
    out[2] = cz;
    out[5] = n[2];
    out[6] = dx;
    out[7] = dy;
    out[8] = dz;
    out[9] = 0.0f;
    out[10] = 0.0f;
    out[11] = 0.0f;
}

// 0x80204210
// Steps one disc read request e (state at +0, sub-state at +4): state 0 opens the file
// (DVDOpen), state 1 starts the async read and then polls the drive status (calling the
// queue's error callbacks at gAsyncFileQueue+0x24 / +0x28), state 3 closes the file. Returns 1 when
// the request is finished, 0 while pending; a request pending for more than 0x14 steps is
// aborted through the callback at gAsyncFileQueue+0x24.
// Callers pass extra (s32, f32) arguments that are ignored.
s32 DiscRead_StepRequest(u8* e) {
    typedef void (*CbName)(u8*, s32);
    typedef void (*CbFile)(u8*, u8*);
    u8* rec = *(u8**)(e + 0xC);
    switch (*(s32*)(e + 0x0)) {
    case 0:
        if (*(s32*)(e + 0x4) == 1) {
            if (DVDOpen((char*)(rec + 1), rec + 0x128) != 0) return 1;
            *(s32*)(e + 0x8) += 1;
            return 0;
        }
        break;
    case 1:
        if (*(s32*)(e + 0x4) == 1) {
            lbl_805FBB11[0] = 0;
            lbl_805FBB10[0] = 1;
            if (DVDReadAsync(rec + 0x128, *(void**)(e + 0x10), *(s32*)(e + 0x14),
                             *(s32*)(e + 0x18) << 11, (void*)fn_802041F4, 2) != 0) {
                *(s32*)(e + 0x4) = 2;
            } else {
                (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
            }
        } else if (*(s32*)(e + 0x4) == 2) {
            if (lbl_805FBB10[0] != 0) {
                u32 idx = (u32)(DVDGetDriveStatus() + 1);
                if (idx <= 12) {
                    if (idx == 0) {
                        // status -1 (fatal error)
                        (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
                    } else if (idx == 5 || idx == 7 || idx == 12) {
                        // status 4 (no disc), 6 (wrong disc), 11 (retry)
                        (*(CbFile*)(gAsyncFileQueue + 0x28))(rec + 1, rec + 0x128);
                    }
                }
            }
            if (lbl_805FBB10[0] == 0) return 1;
        }
        break;
    case 3:
        if (*(s32*)(e + 0x4) == 1) {
            DVDClose(rec + 0x128);
            return 1;
        }
        break;
    default:
        break;
    }
    if (*(s32*)(e + 0x8) > 0x14) {
        (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
        return 1;
    }
    return 0;
}

}  // extern "C"
