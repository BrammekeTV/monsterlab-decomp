// Small functions from the draft_miss683 batch (0x800CE6CC, 0x8010C608, 0x801F903C, 0x80197D98,
// 0x80197EC4, 0x801A820C, 0x801ACB7C, 0x801B6444, 0x8020821C, 0x8020832C, 0x8020890C).
#include "types.h"
#include "revolution.h"

// Globals with C++ linkage (defined or declared in C++ files, see the files named below).
extern "C++" void* gEventMgr;       // ai_states.cpp, camera_script.cpp

extern "C" {
void CameraSetFov(void* camera, f32 fov);                                  // engine.cpp
void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b); // camera_script.cpp

void operator_delete(void* p);                                             // small_800Ec.cpp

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

void StatusFlags_Set(u32 button);                    // matchup.cpp

void OSLockMutex(u8* p);                         // small_8013.cpp

s32 OSTryLockMutex(u8* p);
void OSSleepTicks(s32 hi, u32 lo);                // small_8014.cpp

u8* fn_801ACB3C(u8* arg0, s32 arg1);            // destructor registered by fn_801ACB7C
void __register_global_object(void* obj, void (*dtor)(void*), void* handle);  // small_801Db.cpp

extern u8 lbl_8035F7B8[];
extern u8 gCamera[];                        // camera_collision.cpp

extern u8 gConnectionLock[];                        // small_8013.cpp
extern u8 gNetLock[];                        // small_8013.cpp
extern u8 lbl_804133C0[];
extern u8 lbl_804133CC[];
extern f32 lbl_805FE590;
extern f32 lbl_806001DC;

extern s32 lbl_805FB378;                         // small_8013.cpp

extern s32 lbl_805FBB6C;

}

extern "C" {

// 0x800CE6CC
// Resets the object at arg0: stores its tag, resets the camera and event state, tears down the
// sub-objects, and frees arg0 when arg1 > 0. Returns arg0.
u8* Stitching_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = lbl_8035F7B8;
        CameraSetFov(gCamera, lbl_805FE590);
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
