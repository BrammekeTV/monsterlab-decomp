// Small render-queue, UI stick, action and list helpers (draft_miss171).
// Functional rewrites checked against the asm; not byte-matching.
#include "types.h"
#include "revolution.h"

extern "C" {

void UIElement_UpdateTransform(void* obj);                                       // 0x8019C348

void HudSendEvent(void* mgr, s32 id, s32 a, s32 b);                 // 0x801BBB68
s32 TriggerDoAction(void* action, void* a1, void* a2);           // 0x801E0054 (returns r3)

void fn_801BF714(u8* node);                               // 0x801BF714

extern u8    sRendThread[];                                        // 0x8040AEA8
extern s32   sRendQueueWrite;                                         // 0x805FB560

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

// 0x8015E6D0
// Pushes a type-2 record (frame, value) into the 0x40-entry render request ring.
// Only r4 (frame) and r7 (value) are inputs; r3, r5, r6 are overwritten before use.
void RendQueue_PushType2(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 2;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = frame;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x8015E74C
// Same as RendQueue_PushType2 with record type 3.
void RendQueue_PushType3(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 3;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = frame;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x8017387C
// Loads a 3-float vector from arg1's data block (offset at +8); if arg1 has a transform
// matrix (+0x1C), writes the transformed vector (3x3 rows plus translation) instead.
void fn_8017387C(f32* out, u8* arg1) {
    u8* src = *(u8**)(arg1 + 0x14);
    u8* xf = *(u8**)(arg1 + 0x1C);
    s32 off = *(s32*)(src + 0x8);
    f32 x = *(f32*)(src + off);
    f32 y = *(f32*)(src + off + 0x4);
    f32 z = *(f32*)(src + off + 0x8);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    if (xf != NULL) {
        f32 nx = *(f32*)(xf + 0x24) + ((*(f32*)(xf + 0x0) * x + *(f32*)(xf + 0xC) * y) + *(f32*)(xf + 0x18) * z);
        f32 ny = *(f32*)(xf + 0x28) + ((*(f32*)(xf + 0x4) * x + *(f32*)(xf + 0x10) * y) + *(f32*)(xf + 0x1C) * z);
        f32 nz = *(f32*)(xf + 0x2C) + ((*(f32*)(xf + 0x8) * x + *(f32*)(xf + 0x14) * y) + *(f32*)(xf + 0x20) * z);
        out[0] = nx;
        out[1] = ny;
        out[2] = nz;
    }
}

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

// 0x801BC098
// Fires the action packed in state's word +0x10 when its type field is non-zero.
void FSMState_Update(u8* state, u8* hud) {
    u32 word = *(u32*)(state + 0x10);
    if (((word >> 27) & 0xF) != 0) {
        FireActionWord(word, hud);
    }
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

// 0x801BE3A4
// For each of the object's entries (0x70 bytes, count at +0xC, array at +0x10), walks the
// intrusive list at entry+0x68 -> +0x14 (nodes are stored 8 bytes past their link word)
// and calls fn_801BF714 on every node.
void fn_801BE3A4(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0xC);
    u8* ent = *(u8**)(arg0 + 0x10);
    for (s32 i = 0; i < count; i++, ent += 0x70) {
        u8* head = *(u8**)(*(u8**)(ent + 0x68) + 0x14);
        u8* node = head != NULL ? head + 0x8 : NULL;
        while (node != NULL) {
            u8* raw = *(u8**)(node - 0x4);
            u8* next = raw != NULL ? raw + 0x8 : NULL;
            fn_801BF714(node);
            node = next;
        }
    }
}

}  // extern "C"
