#include "types.h"
#include "game/fp_convert.h"

// Globals defined in C++ files (C++ linkage).
extern "C++" void* gEventMgr;   // 0x805FB6C8 (ai_states.cpp)

extern "C" {

s32    Experiment_GetGrade(void* ray);                                       // 0x80070458

void   ExWorldTrackItem_Reset(u8* p);                                            // 0x800C5F50

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d); // 0x801BA190

extern f32 lbl_80346428[];        // 0x80346428 (float divisor table)

}

extern "C" {

typedef u8* (*GetFn)(u8*);

// 0x8009DA24
// Divides the float at +0xB0 of the sub-object returned by virtual slot 0x10 by a table entry.
void AstralObstacle_Reset(u8* arg0) {
    u8* sub = (*(GetFn*)(*(u8**)arg0 + 0x10))(arg0);
    if (sub != NULL) {
        *(f32*)(sub + 0xB0) = *(f32*)(sub + 0xB0) / lbl_80346428[Experiment_GetGrade(sub)];
    }
    ExWorldTrackItem_Reset(arg0);
}

// 0x8008BA14
// Bumps the counter at +0x4CC, clears the flag at +0x264 when set, then sends an event to gEventMgr
// (tail call) if the state at +0x35C is 0x32.
void fn_8008BA14(u8* arg0) {
    s32 flag;
    s32 ok;

    *(s32*)(arg0 + 0x4CC) = *(s32*)(arg0 + 0x4CC) + 1;
    flag = *(s32*)(arg0 + 0x264);
    if (flag == 1) {
        *(s32*)(arg0 + 0x264) = 0;
    }
    ok = (*(s32*)(arg0 + 0x35C) == 0x32);
    if (ok == 0) {
        return;
    }
    EventSend(gEventMgr, arg0, NULL, 0x4C3FEC1Cu, 0, 0, 1, 0);
}

}  // extern "C"
