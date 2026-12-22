// Misc engine/UI functions (batch pz1d): video projection setup, UI string tidy, anim callbacks,
// pool free-list builder, event ring copy.
#include <string.h>

#include "types.h"
#include "engine/rend.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern "C" {

extern ScriptFunc gScriptFuncs[];       // 0x80484230

}

typedef void (*ScriptCbC)(u8*, u8*, u8*);

extern "C" {

// 0x801EB5B0
// Anim/task callback by event type at +0x7F. Type 16: copies the vec3 at +0 and calls script
// function [+0x20] with (&vec, arg1, self); then, if the index at +0x24 is not -1, copies the
// vec4 at +0xC and calls that function with (&vec4, arg1, self); returns 1. Type 32: returns 3 if
// +0x1C > 0 and +0x70 > +0x1C, else 1. Other types return 1.
s32 PauseAnim_Callback(u8* arg0, u8* arg1) {
    switch (*(u8*)(arg0 + 0x7F)) {
    case 16: {
        f32 v3[3];
        v3[0] = *(f32*)(arg0 + 0x0);
        v3[1] = *(f32*)(arg0 + 0x4);
        v3[2] = *(f32*)(arg0 + 0x8);
        ((ScriptCbC)gScriptFuncs[*(s32*)(arg0 + 0x20)].fn)((u8*)v3, arg1, arg0);
        s32 idx = *(s32*)(arg0 + 0x24);
        if (idx != -1) {
            f32 v4[4];
            v4[0] = *(f32*)(arg0 + 0xC);
            v4[1] = *(f32*)(arg0 + 0x10);
            v4[2] = *(f32*)(arg0 + 0x14);
            v4[3] = *(f32*)(arg0 + 0x18);
            ((ScriptCbC)gScriptFuncs[idx].fn)((u8*)v4, arg1, arg0);
        }
        return 1;
    }
    case 32: {
        f32 a = *(f32*)(arg0 + 0x1C);
        if (a > 0.0f && *(f32*)(arg0 + 0x70) > a) return 3;
        return 1;
    }
    default:
        return 1;
    }
}

}  // extern "C"
