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

extern u8    gFSMChoiceNodeVtable[];                                       // 0x80383EE8

extern u8    gFSMActionNodeVtable[];                                       // 0x80383F20

extern u8    gFSMEmptyNodeVtable[];                                       // 0x80383F58

extern u8    gFSMStateVtable[];                                       // 0x80383F90

extern u8    gFSMNodeVtable[];                                       // 0x80383FC4

void    fn_801DFEA8(u8* p, s32 a, s32 b);                // 0x801DFEA8 (script FSM set bit)

void    fn_801DFF74(u8* p, u32 idx, f32 v);              // 0x801DFF74 (asm: idx < 0x20, stores f1)

void    LevelVars_AddToInt(u8* p, s32 a, s32 b);                // 0x801DFFCC (script FSM add int)

extern u8         gDefaultFsmTable[];
}

extern "C" s32 LevelVars_GetBit(u8*, u32);

extern "C" u8* fn_801DFF3C(u8*, u32, s32);

extern "C" s32 LevelVars_GetInt(u8*, u32);

extern "C" f32 LevelVars_GetFloat(u8*, u32);

extern "C" void LevelVars_AddToFloat(u8*, u32, f32);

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
    return LevelVars_GetBit(t != 0 ? t : gDefaultFsmTable, a4);
}

// 0x80106E80
void FSM_SetInt(ScriptCtx* a3, u32 a4, s32 a5) {  // lint:ok callers ignore the result of fn_801DFF3C
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    fn_801DFF3C(t != 0 ? t : gDefaultFsmTable, (s32)a4, a5);
}

// 0x80106EA4
s32 FSM_GetInt(ScriptCtx* a3, u32 a4) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    return LevelVars_GetInt(t != 0 ? t : gDefaultFsmTable, (s32)a4);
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
    return LevelVars_GetFloat(t != 0 ? t : gDefaultFsmTable, a4);
}

extern "C" {
// 0x80106F10
// Script FSM add-int: same target selection as FSM_SetBit.
void FSM_AddToInt(ScriptCtx* a0, u32 a1, s32 a2) {
    u8* t = (a0 != NULL) ? *(u8**)((u8*)a0 + 0x58) : NULL;
    if (t == NULL) t = gDefaultFsmTable;
    LevelVars_AddToInt(t, (s32)a1, a2);
}
}

// 0x80106F34
void FSM_AddToFloat(ScriptCtx* a3, u32 a4, f32 f1) {
    u8* t = (a3 != 0) ? *(u8**)((u8*)a3 + 0x58) : 0;
    LevelVars_AddToFloat(t != 0 ? t : gDefaultFsmTable, a4, f1);
}

extern "C" {
// 0x801BC574
// Points the object's target slot at the static block and runs the setup on it. Returns the object.
void* FSM_Fixup(void* arg0) {
    *(void**)((u8*)arg0 + 0x34) = gFSMEmptyNodeVtable;
    FSM_FixupVtables(arg0);
    return arg0;
}

// 0x801BC5F0
// Initialises the object's pointer slots: obj+0x34 gets a static block, each entry of the
// array at obj+0 gets a static pointer, and each entry of the pointer array at obj+0x10
// gets a static block chosen by its type (0..4).
void FSM_FixupVtables(void* obj) {
    u8* o = (u8*)obj;
    *(void**)(o + 0x34) = gFSMEmptyNodeVtable;
    u8* base = *(u8**)o;
    s32 count = *(s32*)(o + 0x4);
    for (s32 i = 0, off = 0; i < count; i++, off += 0x30) {
        u8* elt = base + off;
        if (elt != NULL) {
            *(void**)elt = gFSMStateVtable;
        }
    }
    s32 count2 = *(s32*)(o + 0x1C);
    for (s32 i = 0, off = 0; i < count2; i++, off += 4) {
        u8* node = *(u8**)(*(u8**)(o + 0x10) + off);
        s32 type = *(s32*)(node + 0x8);
        if (type == 0) {
            if (node != NULL) {
                *(void**)node = gFSMNodeVtable;
            }
        } else if (type == 2) {
            if (node != NULL) {
                *(void**)node = gFSMEmptyNodeVtable;
            }
        } else if (type == 3) {
            if (node != NULL) {
                *(void**)node = gFSMActionNodeVtable;
            }
        } else if (type == 4) {
            if (node != NULL) {
                *(void**)node = gFSMChoiceNodeVtable;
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

extern "C" {
s32 TriggerDoAction(void* action, void* a1, void* a2);           // 0x801E0054 (returns r3)

extern void* gStringTable2;                                        // 0x805FB90C

void operator_delete(void* p);                                   // 0x801D426C
}

// Resolves a packed action word: type 3 indexes the context's table (ctx+0x54), others pass through.
static u32 ResolveActionWord(u32 word, u8* ctx) {
    if (((word >> 27) & 0xF) != 3) {
        return word;
    }
    u32* table = *(u32**)(ctx + 0x54);
    u32 idx = word & 0x3FFFF;
    if (table != NULL && idx < table[0]) {
        return table[idx + 1];
    }
    return 0x3FFFF;
}

// Points gStringTable2 at the context's first sub-object, then fires the resolved action.
static s32 FireActionWord(u32 word, u8* ctx) {
    gStringTable2 = *(void**)(*(u8**)ctx + 0xC);
    u32 action = ResolveActionWord(word, ctx);
    return TriggerDoAction(&action, *(void**)(ctx + 0x10), NULL);
}

extern "C" {
// 0x801BC098
// Fires the action packed in state's word +0x10 when its type field is non-zero.
void FSMState_Update(u8* state, u8* hud) {
    u32 word = *(u32*)(state + 0x10);
    if (((word >> 27) & 0xF) != 0) {
        FireActionWord(word, hud);
    }
}

// 0x801BC1C0
// Looks up id in the table at +0x20 (count at +0x2C, 0xC-byte entries, key at +0)
// and returns that entry's value at +8, or NULL if not found.
u8* FSMState_FindTransition(u8* p, s32 id) {
    s32 count = *(s32*)(p + 0x2C);
    s32 i;
    for (i = 0; i < count; i++) {
        u8* arr = *(u8**)(p + 0x20);
        if ((u32)id == *(u32*)(arr + i * 0xC)) {
            return *(u8**)(arr + i * 0xC + 0x8);
        }
    }
    return NULL;
}

// 0x801BC350
// If state+0x14 is set, stores a pointer into the list entry selected by hud+8 (NULL if
// none); otherwise fires the action packed in state+0xC when its type field is non-zero.
void FSMState_Enter(u8* arg0, u8* arg1) {
    if (*(s32*)(arg0 + 0x14) != 0) {
        s32 idx = *(s32*)(arg1 + 0x8);
        u8* result = NULL;
        if (idx > -1) {
            result = *(u8**)(*(u8**)arg1) + idx * 0x30;
        }
        *(u8**)(arg0 + 0x4) = result;
        return;
    }
    u32 word = *(u32*)(arg0 + 0xC);
    if (((word >> 27) & 0xF) != 0) {
        FireActionWord(word, arg1);
    }
}

// 0x801BC7A8
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* FSMState_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}
