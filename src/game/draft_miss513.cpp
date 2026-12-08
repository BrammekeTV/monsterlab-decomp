#include "types.h"
#include "game/fp_convert.h"

// Globals defined in C++ files (C++ linkage).
extern "C++" void* gEventMgr;   // 0x805FB6C8 (ai_states.cpp)

extern "C" {

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d); // 0x801BA190

}

extern "C" {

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
