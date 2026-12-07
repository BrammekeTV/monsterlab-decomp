#include "types.h"
#include "revolution.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "game/part.h"
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32  FSMTransition_AllowsState(u8* a, s32 b);                                    // 0x801BC4C4

extern u8    lbl_80383EE8[];                                       // 0x80383EE8

extern u8    lbl_80383F20[];                                       // 0x80383F20

extern u8    lbl_80383F58[];                                       // 0x80383F58

extern u8    lbl_80383F90[];                                       // 0x80383F90

extern u8    lbl_80383FC4[];                                       // 0x80383FC4

void    fn_801DFEA8(u8* p, s32 a, s32 b);                // 0x801DFEA8 (script FSM set bit)

void    fn_801DFF74(u8* p, u32 idx, f32 v);              // 0x801DFF74 (asm: idx < 0x20, stores f1)

void    fn_801DFFCC(u8* p, s32 a, s32 b);                // 0x801DFFCC (script FSM add int)

extern u8         gDefaultFsmTable[];
}

extern "C" s32 fn_801DFF00(u8*, u32);

extern "C" u8* fn_801DFF3C(u8*, s32, s32);

extern "C" s32 fn_801DFF54(u8*, s32);

extern "C" f32 fn_801DFF9C(u8*, u32);

extern "C" void fn_801E0004(u8*, u32, f32);

extern "C" {
void FSM_FixupVtables(void* obj);  // 0x801BC5F0
}

extern "C" {
// 0x80106E38
// Script FSM set-bit: target is ctx->+0x58 when set, else the global FSM block gDefaultFsmTable.
void FSM_SetBit(ScriptCtx* a0, u32 a1, s32 a2) {
    u8* t = (a0 != NULL) ? *(u8**)((u8*)a0 + 0x58) : NULL;
    if (t == NULL) t = gDefaultFsmTable;
    fn_801DFEA8(t, (s32)a1, a2);
}
}

// 0x80106E5C
s32 FSM_GetBit(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF00(t != 0 ? t : gDefaultFsmTable, a4);
}

// 0x80106E80
void FSM_SetInt(ScriptCtx* a3, u32 a4, s32 a5) {  // lint:ok callers ignore the result of fn_801DFF3C
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    fn_801DFF3C(t != 0 ? t : gDefaultFsmTable, (s32)a4, a5);
}

// 0x80106EA4
s32 FSM_GetInt(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF54(t != 0 ? t : gDefaultFsmTable, (s32)a4);
}

extern "C" {
// 0x80106EC8
// Script FSM set-float: same target selection as FSM_SetBit.
void FSM_SetFloat(ScriptCtx* a0, u32 a1, f32 a2) {
    u8* t = (a0 != NULL) ? *(u8**)((u8*)a0 + 0x58) : NULL;
    if (t == NULL) t = gDefaultFsmTable;
    fn_801DFF74(t, a1, a2);
}
}

// 0x80106EEC
f32 FSM_GetFloat(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return fn_801DFF9C(t != 0 ? t : gDefaultFsmTable, a4);
}

extern "C" {
// 0x80106F10
// Script FSM add-int: same target selection as FSM_SetBit.
void FSM_AddToInt(ScriptCtx* a0, u32 a1, s32 a2) {
    u8* t = (a0 != NULL) ? *(u8**)((u8*)a0 + 0x58) : NULL;
    if (t == NULL) t = gDefaultFsmTable;
    fn_801DFFCC(t, (s32)a1, a2);
}
}

// 0x80106F34
void FSM_AddToFloat(ScriptCtx* a3, u32 a4, f32 f1) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    fn_801E0004(t != 0 ? t : gDefaultFsmTable, a4, f1);
}

extern "C" {
// 0x801BC574
// Points the object's target slot at the static block and runs the setup on it. Returns the object.
void* FSM_Fixup(void* arg0) {
    *(void**)((u8*)arg0 + 0x34) = lbl_80383F58;
    FSM_FixupVtables(arg0);
    return arg0;
}

// 0x801BC5F0
// Initialises the object's pointer slots: obj+0x34 gets a static block, each entry of the
// array at obj+0 gets a static pointer, and each entry of the pointer array at obj+0x10
// gets a static block chosen by its type (0..4).
void FSM_FixupVtables(void* obj) {
    u8* o = (u8*)obj;
    *(void**)(o + 0x34) = lbl_80383F58;
    u8* base = *(u8**)o;
    s32 count = *(s32*)(o + 0x4);
    for (s32 i = 0, off = 0; i < count; i++, off += 0x30) {
        u8* elt = base + off;
        if (elt != NULL) {
            *(void**)elt = lbl_80383F90;
        }
    }
    s32 count2 = *(s32*)(o + 0x1C);
    for (s32 i = 0, off = 0; i < count2; i++, off += 4) {
        u8* node = *(u8**)(*(u8**)(o + 0x10) + off);
        s32 type = *(s32*)(node + 0x8);
        if (type == 0) {
            if (node != NULL) {
                *(void**)node = lbl_80383FC4;
            }
        } else if (type == 2) {
            if (node != NULL) {
                *(void**)node = lbl_80383F58;
            }
        } else if (type == 3) {
            if (node != NULL) {
                *(void**)node = lbl_80383F20;
            }
        } else if (type == 4) {
            if (node != NULL) {
                *(void**)node = lbl_80383EE8;
            }
        }
    }
}

// 0x801BC6F0
// Looks up the entry with key id in the table at base+0x20 (count at +0x2C) and returns its
// value if FSMTransition_AllowsState(value, sub) is 0; NULL otherwise.
u8* FSM_FindGlobalTransition(u8* base, s32 sub, s32 id) {
    s32 count = *(s32*)(base + 0x2C);
    for (s32 i = 0, off = 0; i < count; i++, off += 0xC) {
        u8* arr = *(u8**)(base + 0x20);
        if (*(s32*)(arr + off) == id && FSMTransition_AllowsState(*(u8**)(arr + off + 0x4), sub) == 0) {
            return *(u8**)(arr + off + 0x4);
        }
    }
    return NULL;
}
}
