// Small functions from the draft_miss683 batch (0x800CE6CC, 0x8010C608, 0x801F903C, 0x80197D98,
// 0x80197EC4, 0x801A820C, 0x801ACB7C, 0x801B6444, 0x8020821C, 0x8020832C, 0x8020890C).
#include "types.h"
#include "revolution.h"

// Globals with C++ linkage (defined or declared in C++ files, see the files named below).
extern "C++" void* gEventMgr;       // ai_states.cpp, camera_script.cpp
extern "C++" u8 gFlag805FB948;      // game_state.cpp (two-player mode flag)
extern "C++" s32 lbl_805FBB64;      // disc_error.cpp

extern "C" {
void CameraSetFov(void* camera, f32 fov);                                  // engine.cpp
void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b); // camera_script.cpp
void* EventPost(s32 id, void* sender);                                     // small_801Bc.cpp
s32 PlaySoundAt(void* sound, void* owner, const void* pos, int b);         // owner: asm proves a pointer, see report

void operator_delete(void* p);                                             // small_800Ec.cpp
void* memcpy(void* d, const void* s, unsigned long n);

void ExperimentBase_Delete(u8* p, s32 a);
u8* TrackPieceGroups_Delete(u8* p, s32 del);                 // small_8009d.cpp
u8* PathTrackRing_Delete(u8* p, s32 del);                 // small_800Cb.cpp
u8* Stitching_Objects_Delete(u8* p, s32 del);                 // return value unused by callers here
void Stitching_Objects_Clear(u8* p);
void Stitching_Aim_Shutdown(u8* p);                         // small_800Cc.cpp
u8* Stitching_TileGrid_Delete(u8* p, s32 del);                 // return value unused by callers here
void Stitching_TileGrid_Clear(u8* p);
void* Stitching_FindCamera(void);                     // asm passes arg0 in r3; the defs take no arguments
u8* fn_800D01C0(void);                           // src/leaf, takes no arguments
u32 Crc32Update(s32 seed, void* data, u32 len);  // camera_collision.cpp

void* MemAllocCounted(s32 n);                        // small_801Dc.cpp

void Movie_Shutdown(void);                          // src/leaf
void fn_801F38E8(s32 a);                         // disc_error.cpp
u32 fn_801F38F8(u8* a3);                         // src/leaf
void StatusFlags_Set(u32 button);                    // matchup.cpp
void* AudioListeners_Reset(void* v);                      // small_801Dc.cpp

s32 OSInitMutex(u8* p);
void OSLockMutex(u8* p);                         // small_8013.cpp
void OSUnlockMutex(u8* p);                         // small_8013.cpp
s32 OSTryLockMutex(u8* p);
void OSSleepTicks(s32 hi, u32 lo);                // small_8014.cpp
s32 WiiDriver_ThreadMain(u8* arg0, s32 arg_sp0);         // thread entry of WiiDriver_StartThread (cast to OSThreadFunc)
u8* fn_801ACB3C(u8* arg0, s32 arg1);            // destructor registered by fn_801ACB7C
void __register_global_object(void* obj, void (*dtor)(void*), void* handle);  // small_801Db.cpp

extern u8 lbl_8035F7B8[];
extern u8 lbl_8047C640[];                        // camera_collision.cpp
extern u8 gWiiDriverPacketRing[];
extern u8 gWiiDriverRingSync[];
extern u8 gConnectionLock[];                        // small_8013.cpp
extern u8 gNetLock[];                        // small_8013.cpp
extern u8 lbl_804133C0[];
extern u8 lbl_804133CC[];
extern f32 lbl_805FE590;
extern f32 lbl_806001DC;

extern u16 gWiiDriverRingCounter;
extern u16 lbl_805FBB44;
extern s32 lbl_805FB378;                         // small_8013.cpp
extern s32 lbl_805FB380;
extern s32 lbl_805FB384;                         // small_8013.cpp
extern u8 lbl_805FBB35;
extern s32 gConnectionNesting;                         // small_8013.cpp
extern s32 lbl_805FBB68;
extern s32 lbl_805FBB6C;
extern void* gVoiceSfxHandle;                       // small_801Dc.cpp
}

extern "C" {

// 0x800CE6CC
// Resets the object at arg0: stores its tag, resets the camera and event state, tears down the
// sub-objects, and frees arg0 when arg1 > 0. Returns arg0.
u8* Stitching_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = lbl_8035F7B8;
        CameraSetFov(lbl_8047C640, lbl_805FE590);
        EventSendTo(gEventMgr, 0x9B50E644u, NULL, 0x9B51AA64u, 0, 0);
        Stitching_TileGrid_Clear(arg0 + 0xA8);
        Stitching_Aim_Shutdown(*(u8**)(arg0 + 0xA4));
        (*(s32 (**)(u8*))(*(u8**)(arg0 + 0x30F4) + 0x10))(arg0 + 0x3020);
        (*(s32 (**)(u8*))(*(u8**)(arg0 + 0x3008) + 0x10))(arg0 + 0x2FFC);
        Stitching_Objects_Clear(arg0 + 0xF4);
        Stitching_FindCamera();
        fn_800D01C0();                           // r3 is Stitching_FindCamera's result here; the callee takes none
        PathTrackRing_Delete(arg0 + 0x3020, -1);
        TrackPieceGroups_Delete(arg0 + 0x2FFC, 0);           // arg0 is non-NULL here, so the asm always takes this call
        Stitching_Objects_Delete(arg0 + 0xF4, -1);
        Stitching_TileGrid_Delete(arg0 + 0xA8, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8010C608
// Path point by ring index: maps arg1 (0 .. count-1) to a 0x1C-byte entry of the ring at arg0+0xAF8.
// Returns NULL when the index is out of range or the ring is not valid.
u8* Stitching_PathRing_GetPoint(u8* arg0, s32 arg1) {
    u8* temp = arg0 + 0xAF8;
    s32 mode = *(s32*)(temp + 0x0);
    s32 start = *(s32*)(temp + 0x8);
    s32 end = *(s32*)(temp + 0xC);
    s32 len = *(s32*)(temp + 0x10);
    s32 wrap = *(s32*)(temp + 0x4);

    if (start < 0 || end < 0) {
        return NULL;
    }
    if (arg1 < 0) {
        return NULL;
    }
    {
        s32 span = end;
        if (span < start) {
            span += len;
        }
        if (arg1 >= (span - start) + 1) {
            return NULL;
        }
    }
    s32 idx;
    if (mode == 1) {
        if (wrap == 0) {
            idx = arg1 + start;
            if (idx >= len) {
                idx -= len;
            }
        } else {
            idx = end - arg1;
            if (idx < 0) {
                idx += len;
            }
        }
    } else if (wrap == 0) {
        idx = end - arg1;
        if (idx < 0) {
            idx += len;
        }
    } else {
        idx = arg1 + start;
        if (idx >= len) {
            idx -= len;
        }
    }
    return *(u8**)(temp + 0x14) + idx * 0x1C;
}

// 0x801F903C
// Sets the 26 floats at +0x2B4..+0x318 to farg0 when the vector arg1 is zero; otherwise sets the
// entry at +0x2B4 + 4*i to farg0 for every i whose 3-float record at +0xA8 + 12*i equals arg1.
void fn_801F903C(u8* arg0, f32* arg1, f32 farg0) {
    if (arg1[0] == lbl_806001DC && arg1[1] == lbl_806001DC && arg1[2] == lbl_806001DC) {
        for (s32 off = 0x2B4; off <= 0x318; off += 4) {
            *(f32*)(arg0 + off) = farg0;
        }
        return;
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x1E0); i++) {
        f32* ent = (f32*)(arg0 + 0xA8 + i * 0xC);
        if (arg1[0] == ent[0] && arg1[1] == ent[1] && arg1[2] == ent[2]) {
            *(f32*)(arg0 + 0x2B4 + i * 4) = farg0;
        }
    }
}

// 0x801ACB7C
// Static initializer: registers the global object lbl_804133CC with its destructor fn_801ACB3C.
void fn_801ACB7C(void) {
    __register_global_object(lbl_804133CC, (void (*)(void*))fn_801ACB3C, lbl_804133C0);
}

// 0x801B6444
// Plays the sound arg1 from the emitter arg0 (only when arg1 is not marked by bit 0 of +0x5).
// When the two-player flag is set, it also posts a sound event for the emitter's id.
void Entity_PlaySoundFromEmitter(u8* arg0, u8* arg1, s32 arg2) {
    if (arg1 != NULL && !(*(u8*)(arg1 + 0x5) & 1)) {
        if (gFlag805FB948 != 0 && !(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000u)) {
            if (fn_801F38F8(arg0) != 0) {
                u8* ev = (u8*)EventPost(0x73, arg0);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = -1;
                    *(u8**)(ev + 0x8) = arg1;
                    *(s32*)(ev + 0xC) = arg2;
                }
            } else if ((u32)(*(u32*)(arg0 + 0x30) + 0x10000u) != 0x0000FFFFu) {
                u8* ev = (u8*)EventPost(0x73, NULL);
                if (ev != NULL) {
                    *(s32*)(ev + 0x4) = *(s32*)(arg0 + 0x30);
                    *(u8**)(ev + 0x8) = arg1;
                    *(s32*)(ev + 0xC) = arg2;
                }
            }
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) {
                v = AudioListeners_Reset(v);
            }
            gVoiceSfxHandle = v;
        }
        PlaySoundAt(arg1, arg0, *(const void**)(arg0 + 0x4), arg2);
    }
}

// 0x8020821C
// Pops the oldest entry from the 0x400-byte record ring at gWiiDriverPacketRing (under the lock
// gWiiDriverRingSync): checks its CRC, copies its payload to dst and writes the payload size to *outSize.
// Returns 0 on success, -1 when the ring is empty, -2 on a bad record. arg0 (r3) is unused.
s32 WiiDriver_Receive(u8* arg0, u8* dst, u32* outSize) {
    if (lbl_805FBB44 == 0) {
        return -1;
    }
    u32 slotOff = (u32)(((s32)gWiiDriverRingCounter - (s32)lbl_805FBB44 + 1) % 129) << 10;
    u8* rec = gWiiDriverPacketRing + slotOff;
    OSLockMutex(gWiiDriverRingSync);
    lbl_805FBB44 = (u16)(lbl_805FBB44 - 1);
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
// thread is already running (lbl_805FBB64 or lbl_805FBB68), it only sets lbl_805FB384.
void WiiDriver_StartThread(u8* arg0) {
    u8* base = gWiiDriverPacketRing + 0x20000;
    if (lbl_805FBB64 != 0 || lbl_805FBB68 != 0) {
        Movie_Shutdown();
        lbl_805FB384 = 1;
        return;
    }
    fn_801F38E8(0);
    lbl_805FBB64 = 1;
    lbl_805FB380 = 0;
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
    lbl_805FBB6C = 1;
    OSLockMutex(base + 0x830);
    if (gConnectionNesting < 0) {
        gConnectionNesting = 0;
    }
    gConnectionNesting += 1;
    OSCreateThread((OSThread*)(gWiiDriverPacketRing + 0x21760), (OSThreadFunc)WiiDriver_ThreadMain, arg0,
                   gWiiDriverPacketRing + 0x21A78 + 0x2000, 0x2000, 0xE, 1);
    OSResumeThread((OSThread*)(gWiiDriverPacketRing + 0x21760));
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
                lbl_805FBB6C = 0;
                if (lbl_805FB378 == 0) {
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

}  // extern "C"
