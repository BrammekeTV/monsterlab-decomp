// Small render-queue, UI stick, action and list helpers (draft_miss171).
// Functional rewrites checked against the asm; not byte-matching.
#include "types.h"
#include "revolution.h"

extern "C" {

void UIElement_UpdateTransform(void* obj);                                       // 0x8019C348

void HudSendEvent(void* mgr, s32 id, s32 a, s32 b);                 // 0x801BBB68
s32 TriggerDoAction(void* action, void* a1, void* a2);           // 0x801E0054 (returns r3)

extern void* gStringTable2;                                        // 0x805FB90C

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

// 0x8018D534
// Callback: forwards its first argument to UIElement_UpdateTransform and returns 0.
s32 UIElement_UpdateTransformCallback(void* obj) {
    UIElement_UpdateTransform(obj);
    return 0;
}

// 0x801BB434
// Event callback: if obj has flag 2 at +0x28 it forwards to HudSendEvent. Returns 1 for a
// NULL object or after forwarding, 0 otherwise.
s32 fn_801BB434(void* mgr, s32 id, s32 a, s32 b) {
    if (mgr == NULL) {
        return 1;
    }
    if ((*(s32*)((u8*)mgr + 0x28) & 2) != 0) {
        HudSendEvent(mgr, id, a, b);
        return 1;
    }
    return 0;
}

// 0x801BC41C
// Returns 1 when the action word at +8 has no type; otherwise fires it and returns the
// result of TriggerDoAction.
BOOL FSMTransition_CheckCondition(u8* arg0, u8* arg1) {
    u32 word = *(u32*)(arg0 + 0x8);
    if (((word >> 27) & 0xF) == 0) {
        return 1;
    }
    return FireActionWord(word, arg1);
}

}  // extern "C"
