// Round 37 of leaves: the last small script functions with their own branching: pause-quit flag, comment
// timer, tracked meat chunk, quest and castle flags, and the SLERP / LERP interpolation task switches.
// script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" s32 InterpolateVector3Task_Update_LERP(u8*, void*);
extern "C" s32 InterpolateQuaternionTask_Update_SLERP(u8*, void*);

extern u8* gCurrentExperiment;

extern u8 gScriptFuncs[];
extern u8 gInterpVec3ScriptIds[];
extern u8 gInterpQuatScriptIds[];
extern f32 lbl_805FD5D8;

// 0x80022DDC
void SetQuitPauseGame(void) {
    u8* t = gCurrentExperiment;
    if (t == 0) return;
    if (*(s32*)t != 0) return;
    *(u8*)(t + 0x81) = 1;
}

// The asm stores through r3 = 0 unless the object's tag is 1, i.e. to address 0x88 (a quirk of the original).
// 0x80070134
void ResetCommentTimer(void) {
    u8* t = gCurrentExperiment;
    u8* p = t;
    if (t != 0 && *(s32*)t != 1) p = 0;
    *(f32*)(p + 0x88) = lbl_805FD5D8;
}

// 0x801EA320
extern "C" s32 InterpolateVector3Task_Update_SLERP(u8* a3, u8* a4) {
    *(u32*)(a3 + 0x34) = 1;
    *(u32*)(a3 + 0x6C) = *(u32*)(gScriptFuncs + *(s32*)(gInterpVec3ScriptIds + 4) * 12 + 4);
    return InterpolateVector3Task_Update_LERP(a3, a4);
}

// 0x801EA7C8
extern "C" s32 InterpolateQuaternionTask_Update_LERP(u8* a3, u8* a4) {
    *(u32*)(a3 + 0x44) = 2;
    *(u32*)(a3 + 0x6C) = *(u32*)(gScriptFuncs + *(s32*)(gInterpQuatScriptIds + 8) * 12 + 4);
    return InterpolateQuaternionTask_Update_SLERP(a3, a4);
}
