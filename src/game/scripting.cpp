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
s32 ScriptType_GetWordCount(s32 t);                      // 0x801DC430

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
            *(s32*)(a + 0xC) = *(s32*)(a + 0xC) + ScriptType_GetWordCount(t);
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

extern u8        gScriptHookFallback[];      // 0x805FB890 (fallback hook handler pointer)

extern const char lbl_80385BD8[];     // 0x80385BD8 ("Hook Parameters failed NULL check for HOOK%03d\n")

extern "C" {
void  GameLog(int level, int category, const char* fmt, ...);        // 0x8000B2F0

f32   fn_801D0354(u32 bits);                                         // 0x801D0354 (u32 bits -> f32)

u32   F32ToBits(f32 v);                                            // 0x801D0340 (f32 -> u32 bits)

s32   TriggerDoAction(void* action, void* a1, void* a2);            // 0x801E0054

BOOL  ScriptDispatchEngine(s32 func, u32 sig, u32* args, u32* result); // 0x801E03AC

void  PortHookCall(const u32* pc, u32 funcIdx, const u32* args, u32 count, u32 result);   // port_runtime.cpp: PORT_HOOK_TRACE

void  PortHookJump(const u32* pc, u32 op, u32 a, u32 b, s32 taken);                         // port_runtime.cpp: PORT_HOOK_TRACE

u32   ScriptAction_IsHeader(u8* code);                                         // 0x801E2368 (first word has opcode 1)

u32   ExtractBits(u32 value, u32 width, u32 shift);                  // 0x801E2380 (bit field extract)

u32   ScriptAction_GetJumpOffset(s32 word);                                         // 0x801E239C (signed 12-bit jump offset)

u32   ScriptFunc_GetType(u32 idx);                                          // 0x801E23B0 (gScriptFuncs[idx].type, 0 if idx == -1)

s32   fn_801E23D8(s32 type);                                         // 0x801E23D8 (gScriptSigs[type] kind)

void  ScriptFunc_CallSig8B(u32 idx, void* a);                                 // 0x801E2400 (tail call gScriptFuncs[idx].fn(a))

s32   ScriptSig_GetWordCount(u32 type);                                         // 0x801E2420 (gScriptSigs[type] argument count)

s32   ScriptSig_GetArgMask(u32 type);                                         // 0x801E2448 (gScriptSigs[type] pointer-argument mask)

s32   ScriptHook_ResolveArgs(u32* out, u32 count, u32 mask, void* obj, void* a2); // 0x801E2470 (resolve hook arguments)

void  ScriptFunc_CallSig4A(u32 idx, u32 a, void* b);                          // 0x801E2724 (tail call gScriptFuncs[idx].fn(a, b))

void  ScriptFunc_CallSig54(u32 idx, u32 a, void* b);                          // 0x801E2748 (tail call gScriptFuncs[idx].fn(a, b))

void  ScriptFunc_CallSig47(u32 idx, u32 a, u32 b, void* c);                   // 0x801E276C (tail call gScriptFuncs[idx].fn(a, b, c))

void  ScriptFunc_CallSig53(u32 idx, u32 a, u32 b, void* c);                   // 0x801E2794 (tail call gScriptFuncs[idx].fn(a, b, c))
}

typedef u32 (*HookFallbackFn)(u32 func, u32 sig, u32* args, u32* extra);

// Pops two ints (top -> hi, below -> lo) and clears both slots.
static void PopTwoInts(u32*& sp, s32& lo, s32& hi) {
    hi = (s32)sp[-1];
    sp[-1] = 0;
    lo = (s32)sp[-2];
    sp -= 2;
    sp[0] = 0;
}

// Pops two floats (top -> hi, below -> lo) and clears both slots.
static void PopTwoFloats(u32*& sp, f32& lo, f32& hi) {
    hi = fn_801D0354(sp[-1]);
    sp[-1] = 0;
    sp -= 2;
    lo = fn_801D0354(sp[0]);
    sp[0] = 0;
}

extern "C" {
// 0x801E1BD4
// Hook script interpreter: runs a word-coded program (opcode in bits 0-7, length in bits 8-15)
// with a small value stack. Returns the result register.
ScriptValue ScriptHook_Run(u8* obj, u8* a2, u32* pc) {
    u32 stack[64];
    u32* sp = stack;

    if (ScriptAction_IsHeader((u8*)pc) == 0) {
        return 0;
    }
    if (pc == NULL) {
        return 0;
    }
    while ((ExtractBits(*pc, 8, 0) & 0xFF) != 0xFF) {
        u32 word = *pc;
        u32 op = ExtractBits(word, 8, 0) & 0xFF;
        u32 len = ExtractBits(word, 8, 8) & 0xFF;

        if (op == 0x16) {
            // Call a script function through its signature.
            u32 funcIdx = ExtractBits(word, 12, 16);
            u32 type = ScriptFunc_GetType(funcIdx);
            if (fn_801E23D8((s32)type) == -2) {
                u32 buf[9];
                switch (type) {
                case 0x47:
                case 0x4A:
                case 0x53:
                case 0x54: {
                    u32 n = (u32)ScriptSig_GetWordCount((s32)type) - 1;
                    memcpy(buf, pc, (n + 1) * 4);
                    s32 mask = ScriptSig_GetArgMask((s32)type);
                    if (mask != 0) {
                        ScriptHook_ResolveArgs(&buf[1], n, (u32)mask, obj, a2);
                    }
                    if (type == 0x4A) {
                        ScriptFunc_CallSig4A(funcIdx, buf[1], pc + 2);
                    } else if (type == 0x54) {
                        ScriptFunc_CallSig54(funcIdx, buf[1], pc + 2);
                    } else if (type == 0x47) {
                        ScriptFunc_CallSig47(funcIdx, buf[1], buf[2], pc + 3);
                    } else if (type == 0x53) {
                        ScriptFunc_CallSig53(funcIdx, buf[1], buf[2], pc + 3);
                    }
                    pc += len;
                    continue;
                }
                case 0x8B:
                    ScriptFunc_CallSig8B(funcIdx, pc + 1);
                    pc += len;
                    continue;
                default:
                    // Unknown special type: the original leaves the pc unchanged.
                    continue;
                }
            }
            u32 count = (u32)ScriptSig_GetWordCount((s32)type);
            if (count > 8) {
                count = 8;
            }
            u32 args[9];
            memcpy(args, pc, (count + 1) * 4);
            s32 ok = 1;
            s32 mask = ScriptSig_GetArgMask((s32)type);
            if (mask != 0) {
                ok = ScriptHook_ResolveArgs(&args[1], count, (u32)mask, obj, a2);
            }
            if (ok == 0) {
                GameLog(4, 3, lbl_80385BD8, funcIdx);
                pc += len;
                continue;
            }
            if (ScriptDispatchEngine((s32)funcIdx, type, args, (u32*)((u8*)&gScriptResultRegister)) == 0) {
                HookFallbackFn fallback = *(HookFallbackFn*)gScriptHookFallback;
                if (fallback != NULL) {
                    u32 extra = 0;
                    *(u32*)((u8*)&gScriptResultRegister) = fallback(funcIdx, type, args, &extra);
                }
            }
            PortHookCall(pc, funcIdx, args + 1, count, *(u32*)((u8*)&gScriptResultRegister));   // PORT_HOOK_TRACE
            pc += len;
            continue;
        }
        if (op > 0x1B) {
            pc += 1;
            continue;
        }

        switch (op) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 21:
            pc += len;
            break;
        case 4:  // unconditional jump
            pc += (s32)ScriptAction_GetJumpOffset((s32)word);
            break;
        case 5:  // jump if the result register is zero
            PortHookJump(pc, 5, *(u32*)((u8*)&gScriptResultRegister), 0, *(u32*)((u8*)&gScriptResultRegister) == 0);
            if (*(u32*)((u8*)&gScriptResultRegister) == 0) {
                pc += (s32)ScriptAction_GetJumpOffset((s32)word);
            } else {
                pc += len;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11: {  // integer compare-and-jump (lo = value below the top, hi = top)
            s32 lo, hi;
            PopTwoInts(sp, lo, hi);
            bool jump = false;
            PortHookJump(pc, op, (u32)lo, (u32)hi, -1);
            switch (op) {
            case 6:  jump = (lo == hi); break;
            case 7:  jump = (lo != hi); break;
            case 8:  jump = (lo > hi);  break;
            case 9:  jump = (lo < hi);  break;
            case 10: jump = (lo >= hi); break;
            default: jump = (lo <= hi); break;
            }
            if (jump) {
                pc += (s32)ScriptAction_GetJumpOffset((s32)word);
            } else {
                pc += len;
            }
            break;
        }
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17: {  // float compare-and-jump
            f32 lo, hi;
            PopTwoFloats(sp, lo, hi);
            bool jump = false;
            switch (op) {
            case 12: jump = (lo == hi); break;
            case 13: jump = (lo != hi); break;
            case 14: jump = (lo > hi);  break;
            case 15: jump = (lo < hi);  break;
            case 16: jump = (lo >= hi); break;
            default: jump = (lo <= hi); break;
            }
            if (jump) {
                pc += (s32)ScriptAction_GetJumpOffset((s32)word);
            } else {
                pc += len;
            }
            break;
        }
        case 18:  // push int immediate
            *sp++ = pc[1];
            pc += len;
            break;
        case 19:  // push float immediate
            *sp++ = F32ToBits(*(f32*)(pc + 1));
            pc += len;
            break;
        case 20: {  // int -> float on top of stack
            s32 v = (s32)sp[-1];
            sp[-1] = 0;
            sp[-1] = F32ToBits((f32)v);
            pc += len;
            break;
        }
        case 23: {  // run a trigger action
            u32 action = pc[1];
            *(u32*)((u8*)&gScriptResultRegister) = (u32)TriggerDoAction(&action, obj, a2);
            pc += len;
            break;
        }
        case 24:  // push result register
            *sp++ = *(u32*)((u8*)&gScriptResultRegister);
            pc += len;
            break;
        case 25: {  // pop into result register
            u32 v = sp[-1];
            pc += len;
            sp -= 1;
            *sp = 0;
            *(u32*)((u8*)&gScriptResultRegister) = v;
            break;
        }
        case 26:  // push result register as float bits
            *sp++ = F32ToBits(fn_801D0354(*(u32*)((u8*)&gScriptResultRegister)));
            pc += len;
            break;
        case 27: {  // pop float into result register as int
            sp -= 1;
            f32 f = fn_801D0354(*sp);
            pc += len;
            *sp = 0;
            *(u32*)((u8*)&gScriptResultRegister) = (u32)(s32)f;
            break;
        }
        default:
            pc += 1;
            break;
        }
    }
    return (ScriptValue) * (u32*)((u8*)&gScriptResultRegister);
}
}

extern "C" {
extern u8   lbl_805FB874[];

extern u8   lbl_805FB878[];

s32   RegisterScriptFunc(const char* name, s32 type, void* fn);  // 0x801DC91C
}

extern "C++" {
struct ScriptCtx;

void acquire_camera_semaphore(ScriptCtx* ctx);

void release_camera_semaphore(ScriptCtx* ctx);

void set_igc_mode(ScriptCtx* ctx);

void set_igc_mode_from_sensor_param(ScriptCtx* ctx);

void clear_igc_mode(ScriptCtx* ctx);

void SetCameraMode(ScriptCtx* ctx);

void set_camera_mode_from_sensor_type(ScriptCtx* ctx);

void clear_camera_mode(ScriptCtx* ctx);

void set_camera_location(ScriptCtx* ctx);

void end_trigger_camera(ScriptCtx* ctx);

void send_event(ScriptCtx* ctx);

void send_request(ScriptCtx* ctx);

void send_request_complete(ScriptCtx* ctx);

void ping(void);

void broadcast_on_done_event(ScriptCtx* ctx);

void set_camera_location_from_sensor_param(ScriptCtx* ctx);

void set_timeout_from_sensor_param(ScriptCtx* ctx);

BOOL should_igc_abort(ScriptCtx* ctx);

BOOL special_camera_done_slerping(ScriptCtx* ctx);

void set_interp_timer(ScriptCtx* ctx);

void fixed_camera_return(ScriptCtx* ctx);

void force_fixed_camera_return(ScriptCtx* ctx);
}

extern "C++" const char lbl_805F8DE8[];    // name string

extern "C" {
void    Entity_PlayLoopingSound(u8* obj, void* a1, s32 a2, s32 a3);                          // 0x801B6878
}

typedef void (*VcallObjArgFlag)(u8*, void*, s32, s32);

extern "C" {
// 0x800195A4
// Registers the camera script callbacks (names are the callback identifiers).
void RegisterCameraScriptFuncs(void) {
    RegisterScriptFunc("acquire_camera_semaphore", 0x4E, (void*)acquire_camera_semaphore);
    RegisterScriptFunc("release_camera_semaphore", 0x4E, (void*)release_camera_semaphore);
    RegisterScriptFunc("set_igc_mode", 0x4E, (void*)set_igc_mode);
    RegisterScriptFunc("set_igc_mode_from_sensor_param", 0x4E, (void*)set_igc_mode_from_sensor_param);
    RegisterScriptFunc("clear_igc_mode", 0x4E, (void*)clear_igc_mode);
    RegisterScriptFunc("SetCameraMode", 0x4E, (void*)SetCameraMode);
    RegisterScriptFunc("set_camera_mode_from_sensor_type", 0x4E, (void*)set_camera_mode_from_sensor_type);
    RegisterScriptFunc("clear_camera_mode", 0x4E, (void*)clear_camera_mode);
    RegisterScriptFunc("set_camera_location", 0x4E, (void*)set_camera_location);
    RegisterScriptFunc("end_trigger_camera", 0x4E, (void*)end_trigger_camera);
    RegisterScriptFunc("send_event", 0x4E, (void*)send_event);
    RegisterScriptFunc("send_request", 0x4E, (void*)send_request);
    RegisterScriptFunc("send_request_complete", 0x4E, (void*)send_request_complete);
    RegisterScriptFunc("ping", 0x4E, (void*)ping);
    RegisterScriptFunc("broadcast_on_done_event", 0x4E, (void*)broadcast_on_done_event);
    RegisterScriptFunc("set_camera_location_from_sensor_param", 0x4E, (void*)set_camera_location_from_sensor_param);
    RegisterScriptFunc("set_timeout_from_sensor_param", 0x4E, (void*)set_timeout_from_sensor_param);
    RegisterScriptFunc("should_igc_abort", 0x1D, (void*)should_igc_abort);
    RegisterScriptFunc("special_camera_done_slerping", 0x1D, (void*)special_camera_done_slerping);
    RegisterScriptFunc("set_interp_timer", 0x4E, (void*)set_interp_timer);
    RegisterScriptFunc("fixed_camera_return", 0x4E, (void*)fixed_camera_return);
    RegisterScriptFunc("force_fixed_camera_return", 0x4E, (void*)force_fixed_camera_return);
}

// 0x800EF70C
// Returns a state code for the object's kind byte (+0x7F): 2 for kinds 0x08/0x10/0x40, else 3.
// Kind 0x20 first calls a vfunc (or Entity_PlayLoopingSound when the name hash at +4 matches).
s32 ScriptSound_LoopCallback(u8* arg0) {
    u8 kind = *(u8*)(arg0 + 0x7F);
    if (kind == 0x20) {
        u8* obj = *(u8**)(arg0 + 0x68);
        if (*(u32*)(arg0 + 4) == StringHash(lbl_805F8DE8)) {
            Entity_PlayLoopingSound(obj, *(void**)arg0, 0, 0);
        } else {
            VcallObjArgFlag vf = *(VcallObjArgFlag*)(*(u8**)obj + 0xA4);
            vf(obj, *(void**)arg0, 0, 0);
        }
        return 3;
    }
    if (kind == 0x08 || kind == 0x10 || kind == 0x40) {
        return 2;
    }
    return 3;
}

// Float to its 32-bit pattern (no conversion).
// 0x801D0340
u32 F32ToBits(f32 v) {
    return *(u32*)&v;
}

// 32-bit pattern to float (no conversion).
// 0x801D0354
f32 fn_801D0354(u32 bits) {
    return *(f32*)&bits;
}

// 0x801DC3AC
// Returns 1 unless kind is not 0xF/0x10 and the hook at lbl_805FB874 rejects it.
s32 fn_801DC3AC(s32 kind) {
    s32 result = 1;
    void* hook;

    if (kind != 0xF && kind != 0x10) {
        s32 ok = 0;
        hook = *(void**)lbl_805FB874;
        if (hook != NULL && ((s32 (*)(s32))hook)(kind) != 0) {
            ok = 1;
        }
        if (ok == 0) {
            result = 0;
        }
    }
    return result;
}

// 0x801DC4D4
// Returns 1 for a fixed set of kinds; any other kind asks the hook at lbl_805FB878.
s32 fn_801DC4D4(s32 kind) {
    s32 result = 0;

    switch (kind) {
    case 0x2: case 0x3: case 0x4: case 0x5: case 0x6:
    case 0x11: case 0x20: case 0x28: case 0x2A:
        result = 1;
        break;
    default:
        if (*(void**)lbl_805FB878 != NULL && ((s32 (*)(s32))*(void**)lbl_805FB878)(kind) != 0) {
            result = 1;
        }
        break;
    }
    return result;
}
}

// 0x801E2368
// Returns 1 when the low byte of the word at +0x0 is 1, else 0.
extern "C" u32 ScriptAction_IsHeader(u8* a3) {
    return (*(u32*)(a3 + 0x0) & 0xFFu) == 1u ? 1u : 0u;
}

extern "C" {
// Extracts a bit field: width bits starting at bit shift, moved down to bit 0.
// Shift amounts use the PowerPC rules (low 6 bits, 32..63 gives 0).
// 0x801E2380
u32 ExtractBits(u32 value, u32 width, u32 shift) {
    u32 mask = (PpcSlw(1u, width) - 1u);
    mask = PpcSlw(mask, shift);
    return PpcSrw(value & mask, shift);
}
}

// 0x8010CD18
extern "C" BOOL Thunk_ScriptDispatch(s32 a3, s32 a4, u8* a5, u8* a6) {
    return ScriptDispatch(a3, (u32)a4, (u32*)a5, (u32*)a6);
}

// 0x801DC58C
extern "C" void fn_801DC58C(s32 a3) {
    *(s32*)lbl_805FB874 = a3;
}

// 0x801DC594
extern "C" void fn_801DC594(s32 a3) {
    *(s32*)lbl_805FB878 = a3;
}

// 0x801E0318
extern "C" void ScriptHook_SetFallback(s32 a3) {
    *(s32*)gScriptHookFallback = a3;
}
