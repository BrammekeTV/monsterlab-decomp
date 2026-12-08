#include "types.h"
#include <stdint.h>
#include "revolution.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "port/port.h"
#include "game/part.h"
#include "engine/engine.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Script table entry (same layout as src/engine/small_801Dc.cpp and script_dispatch.cpp).
struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes

extern "C++" ScriptFunc gScriptFuncs[];   // 0x80484230

extern "C" {
void* EntityHandle_Resolve(void* anim, s32 a);                        // 0x801B7198

s32   NodeRef_IsValid(u8* ref);                                  // 0x801ED368

void  fn_801EE078(u8* params, void* a, void* b);             // 0x801EE078

extern s32 gScriptResultRegister;     // 0x805FB89C (script result register, 32 bits)
}

static const u32 kHashThis   = 0xC87B6F93u;  // "this"

static const u32 kHashOther  = 0x2E0CF790u;  // "Other"

static const u32 kHashResult = 0xE3920695u;  // "Result"

static const u32 kHashNull   = 0x135E11FBu;  // "NULL"

extern "C" {
u32    StringHash(const char* s);                                // 0x801EB704

extern s32  gScriptFuncCapacity;            // 0x805F9650 (script table capacity)

extern s32  gScriptFuncCount;            // 0x805FB880 (script table entry count)
}

extern u8 gScriptSigs[];          // script signature table, 0x34 bytes per entry

extern "C" {
s32 fn_801DC430(s32 t);                      // 0x801DC430

s32 fn_801DC3AC(s32 t);                      // 0x801DC3AC

s32 fn_801DC4D4(s32 t);                      // 0x801DC4D4
}

// Original stores 32-bit script slots; the PC port keeps them 32 bits wide.
static u32 PtrSlot(const void* p) {
    return (u32)(uintptr_t)p;  // lint:ok
}

// 0x8000B97C
extern "C" void ScriptCtx_ClearResumeRequest(u8* a3) {
    *(u32*)(a3 + 0x148) &= ~2u;
}

extern "C" {
// 0x801DC658
// Finalizes a script signature record: +0xC = sum of per-type argument sizes (-2 on type 0xA),
// +8 = arg count clamped to 8, +0x10 = per-arg flag bits (0x10000<<i for type 0x10, 0x100<<i for
// 0x17, 1<<i when fn_801DC3AC, 0x01000000<<i when fn_801DC4D4), types are stored from +0x14.
void ScriptSigFinalize(u8* a) {
    *(s32*)(a + 0xC) = 0;
    u8* p = a;
    u32 i = 0;
    while (i < *(u32*)(a + 0x8) && *(s32*)(a + 0xC) != -2) {
        s32 t = *(s32*)(p + 0x14);
        if (t == 0xA) {
            *(s32*)(a + 0xC) = -2;
        } else {
            *(s32*)(a + 0xC) = *(s32*)(a + 0xC) + fn_801DC430(t);
        }
        p += 4;
        i++;
    }
    if (*(u32*)(a + 0x8) > 8) *(u32*)(a + 0x8) = 8;
    p = a;
    *(s32*)(a + 0x10) = 0;
    for (u32 k = 0; k < *(u32*)(a + 0x8); k++) {
        s32 t = *(s32*)(p + 0x14);
        if (t == 0x10) {
            *(s32*)(a + 0x10) |= 0x10000 << k;
        } else if (t == 0x17) {
            *(s32*)(a + 0x10) |= 0x100 << k;
        } else if (fn_801DC3AC(t) != 0) {
            *(s32*)(a + 0x10) |= 1 << k;
        }
        if (fn_801DC4D4(t) != 0) *(s32*)(a + 0x10) |= 0x01000000 << k;
        p += 4;
    }
}

// 0x801DC7D4
// Fills one entry of the script signature table (0x34 bytes, indexed by id) and finalizes it.
// Ignores ids >= 0x211 and argc > 8.
void ScriptSigDefine(u32 id, u32 ret, u32 argc, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4,
                     u32 a5, u32 a6, u32 a7) {
    if (id >= 0x211) return;
    if (argc > 8) return;
    u8* sig = gScriptSigs + id * 0x34;
    *(u32*)(sig + 0x0) = id;
    *(u32*)(sig + 0x4) = ret;
    *(u32*)(sig + 0x8) = argc;
    *(s32*)(sig + 0xC) = -1;
    *(u32*)(sig + 0x14) = a0;
    *(u32*)(sig + 0x18) = a1;
    *(u32*)(sig + 0x1C) = a2;
    *(u32*)(sig + 0x20) = a3;
    *(u32*)(sig + 0x24) = a4;
    *(u32*)(sig + 0x28) = a5;
    *(u32*)(sig + 0x2C) = a6;
    *(u32*)(sig + 0x30) = a7;
    ScriptSigFinalize(sig);
}

// 0x801DC91C
// Adds a script function to the table (hash of its name, signature type, code pointer).
// Returns its index, or -1 when the table is full; 0 when no name is given.
s32 RegisterScriptFunc(const char* name, s32 type, void* fn) {
    if (name == NULL) return 0;
    u32 hash = StringHash(name);
    s32 idx = -1;
    if ((u32)gScriptFuncCount < (u32)gScriptFuncCapacity) {
        idx = gScriptFuncCount;
        gScriptFuncCount++;
    }
    if (idx != -1) {
        ScriptFunc* f = &gScriptFuncs[idx];
        f->hash = hash;
        f->type = (u32)type;
        f->fn = fn;
    }
    return idx;
}

// Type of a script table entry; 0 when the index is -1 (no entry).
// 0x801E23B0
u32 ScriptFunc_GetType(u32 idx) {
    if (idx == 0xFFFFFFFFu) {
        return 0;
    }
    return gScriptFuncs[idx].type;
}

// 0x801E2400
// Tail call: gScriptFuncs[idx].fn(a).
void ScriptFunc_CallSig8B(u32 idx, void* a) {
    ((void (*)(void*))gScriptFuncs[idx].fn)(a);
}
}

// 0x801E2420
extern "C" s32 ScriptSig_GetWordCount(u32 a3) {
    if (a3 >= 0x211) return 0;
    return *(s32*)(gScriptSigs + a3 * 52 + 8);
}

// 0x801E2448
extern "C" s32 ScriptSig_GetArgMask(u32 a3) {
    if (a3 >= 0x211) return 0;
    return *(s32*)(gScriptSigs + a3 * 52 + 16);
}

extern "C" {
// 0x801E2470
// Resolves hook argument slots in place. Mask bits 0-7: object hash -> pointer ("this", "Other",
// "Result", "NULL" or a looked-up object; slot 0 must not resolve to null). Bits 8-15: resolve a
// reference through fn_801EE078/NodeRef_IsValid. Bits 16-23: take the first value stored behind the
// object's +0xA4 pointer. Bits 24-31: replace a "Result" hash with the result register.
// Returns 0 if a required slot failed to resolve.
s32 ScriptHook_ResolveArgs(u32* arg0, u32 arg1, u32 arg2, void* arg3, void* arg4) {
    u32* slots = arg0;
    s32 ok = 1;

    if ((u8)arg2 != 0) {
        for (u32 i = 0; i < arg1; i++) {
            if (arg2 & PpcSlw(1u, i)) {
                u32 h = slots[i];
                s32 isNull = 0;
                if (h == kHashThis) {
                    slots[i] = PtrSlot(arg3);
                } else if (h == kHashOther) {
                    slots[i] = PtrSlot(arg4);
                } else if (h == kHashResult) {
                    slots[i] = *(u32*)((u8*)&gScriptResultRegister);
                } else if (h == kHashNull) {
                    slots[i] = 0;
                    isNull = 1;
                } else {
                    u32 key = h;
                    slots[i] = PtrSlot(EntityHandle_Resolve(&key, 0));
                }
                if (i == 0 && slots[i] == 0 && isNull == 0) {
                    ok = 0;
                    break;
                }
            }
        }
    }

    if (ok != 0 && (arg2 & 0xFF00)) {
        for (u32 i = 0; i < arg1; i++) {
            if (arg2 & (0x100u << i)) {
                u32 ref = slots[i];
                fn_801EE078((u8*)&ref, arg3, arg4);
                if (NodeRef_IsValid((u8*)&ref) != 0) {
                    slots[i] = ref;
                } else {
                    ok = 0;
                    slots[i] = 0;
                }
            }
        }
    }

    if (ok != 0 && (arg2 & 0xFF0000)) {
        for (u32 i = 0; i < arg1; i++) {
            if (arg2 & (0x10000u << i)) {
                u32 h = slots[i];
                u8* obj;
                if (h == kHashThis) {
                    obj = (u8*)arg3;
                } else if (h == kHashOther) {
                    obj = (u8*)arg4;
                } else if (h == kHashResult) {
                    obj = *(u8**)((u8*)&gScriptResultRegister);
                } else {
                    u32 key = h;
                    obj = (u8*)EntityHandle_Resolve(&key, 0);
                }
                s32* p;
                if (obj != NULL && (p = *(s32**)(obj + 0xA4)) != NULL && *p != 0) {
                    slots[i] = (u32)*p;
                } else {
                    slots[i] = 0;
                }
                if (slots[i] == 0) {
                    ok = 0;
                    break;
                }
            }
        }
    }

    if (ok != 0 && (arg2 & 0xFF000000)) {
        for (u32 i = 0; i < arg1; i++) {
            if ((arg2 & (0x01000000u << i)) && slots[i] == kHashResult) {
                slots[i] = *(u32*)((u8*)&gScriptResultRegister);
            }
        }
    }
    return ok;
}

// 0x801E2724
// Tail call: gScriptFuncs[idx].fn(a, b).
void ScriptFunc_CallSig4A(u32 idx, u32 a, void* b) {
    ((void (*)(u32, void*))gScriptFuncs[idx].fn)(a, b);
}

// 0x801E2748
// Tail call: gScriptFuncs[idx].fn(a, b).
void ScriptFunc_CallSig54(u32 idx, u32 a, void* b) {
    ((void (*)(u32, void*))gScriptFuncs[idx].fn)(a, b);
}

// 0x801E276C
// Tail call: gScriptFuncs[idx].fn(a, b, c).
void ScriptFunc_CallSig47(u32 idx, u32 a, u32 b, void* c) {
    ((void (*)(u32, u32, void*))gScriptFuncs[idx].fn)(a, b, c);
}

// 0x801E2794
// Tail call: gScriptFuncs[idx].fn(a, b, c).
void ScriptFunc_CallSig53(u32 idx, u32 a, u32 b, void* c) {
    ((void (*)(u32, u32, void*))gScriptFuncs[idx].fn)(a, b, c);
}
}

// 0x801E27BC
extern "C" void ScriptResult_Clear(void) {
    *(s32*)((u8*)&gScriptResultRegister) = 0;
}

extern "C" {
s32    Script_CheckPointerArgs(u32 sig, s32 func, u32* args);              // 0x8010F880

BOOL   ScriptDispatch(s32 func, u32 sig, u32* args, u32* result);
}

extern "C" {
// 0x8010F7F8
// Dispatches script function func with signature sig when flag is set and the signature check passes.
u32 Script_DispatchChecked(s32 func, u32 sig, u32* args, s32 flag) {
    u32 result = 0;

    if (flag == 0) {
        return 0;
    }
    if (Script_CheckPointerArgs(sig, func, args + 1) != 0) {
        ScriptDispatch(func, sig, args, &result);
    }
    return result;
}
}
