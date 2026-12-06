// Game code from the m2c draft batch miss55 (verified against the asm).
// Functions: script registration, base-class constructors, tree lookup, small helpers.
#include "types.h"

extern "C" {
s32  RegisterScriptFunc(const char* name, s32 type, void* fn);  // 0x801DC91C

s32  RaySceneTest(void* ray);

void fn_800690D4(u8* p, s32 a, void* params, s32 b);            // 0x800690D4 (base ctor)

s32  CheckBugSound(void);
void ResetCounter(void);

}

extern u8  lbl_80357504[];       // script name "CheckBugSound"
extern u8  lbl_80357514[];       // script name "ResetCounter"

extern u8  lbl_8035D950[];       // object vtable

extern u8  lbl_8035DC48[];       // object vtable

extern f32 lbl_80346CB0[];       // f32 table indexed by RaySceneTest
extern f32 lbl_805FB168;         // mutable float global

extern "C" {

// 0x801DA788
u8* fn_801DA788(u8* arg0, s32 arg1) {
    return *(u8**)(*(u8**)(arg0 + 0x58) + arg1 * 4);
}

// 0x8002917C
s32 RegisterBugCatchingScriptFuncs(void) {
    RegisterScriptFunc((const char*)lbl_80357504, 0x1D, (void*)CheckBugSound);
    return RegisterScriptFunc((const char*)lbl_80357514, 0x4E, (void*)ResetCounter);
}

// 0x800A50B4
// Looks up the key (*keyPtr) in the ordered tree rooted at head+4 (node: left +0, right +4,
// key s32 +0xC). Writes the lower bound (first node >= key) to out[0] and the upper bound
// (first node > key) to out[1]; both are the header slot head+4 when there is none.
void fn_800A50B4(u8** out, u8* head, s32* keyPtr) {
    s32 key = 0;  // read inside the loop, as the original does (an empty tree never touches keyPtr)
    u8* node = *(u8**)(head + 0x4);
    u8* after = head + 0x4;

    while (node != NULL) {
        key = *keyPtr;
        s32 nodeKey = *(s32*)(node + 0xC);
        if (key < nodeKey) {
            after = node;
            node = *(u8**)(node + 0x0);
        } else if (nodeKey < key) {
            node = *(u8**)(node + 0x4);
        } else {
            break;
        }
    }
    if (node == NULL) {
        out[0] = after;
        out[1] = after;
        return;
    }

    u8* first = node;
    u8* lo = *(u8**)(node + 0x0);
    while (lo != NULL) {
        if (*(s32*)(lo + 0xC) >= key) {
            first = lo;
            lo = *(u8**)(lo + 0x0);
        } else {
            lo = *(u8**)(lo + 0x4);
        }
    }

    u8* hi = *(u8**)(node + 0x4);
    while (hi != NULL) {
        if (key < *(s32*)(hi + 0xC)) {
            after = hi;
            hi = *(u8**)(hi + 0x0);
        } else {
            hi = *(u8**)(hi + 0x4);
        }
    }
    out[0] = first;
    out[1] = after;
}

// 0x800AA5A0
// Moves the value at +0x724 by the table entry selected by RaySceneTest (sign from arg1),
// clamped to +-50. Also sets the field at +0x15C to 2.
void GrowJuice_KnockAim(u8* arg0, s32 arg1) {
    const f32 limit = 50.0f;
    *(f32*)(arg0 + 0x15C) = 2.0f;
    f32 sign = (arg1 != 0) ? -1.0f : 1.0f;
    s32 idx = RaySceneTest(arg0);
    f32 value = *(f32*)(arg0 + 0x724) + lbl_80346CB0[idx] * sign;
    if (value < -limit) {
        value = -limit;
    } else if (value > limit) {
        value = limit;
    }
    *(f32*)(arg0 + 0x724) = value;
}

// 0x800AAEE8
// Constructor: base ctor, vtable lbl_8035D950, zeroes the float fields 0x264..0x284 and the
// integer fields 0x290/0x294. Returns the object.
void* fn_800AAEE8(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    fn_800690D4(p, a, params, b);
    *(f32*)(p + 0x264) = 0.0f;
    *(void**)(p + 0x0) = lbl_8035D950;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(s32*)(p + 0x290) = 0;
    *(s32*)(p + 0x294) = 0;
    return p;
}

}  // extern "C"
