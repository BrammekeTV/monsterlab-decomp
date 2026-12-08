// Small functions from the draft_miss302 batch (0x800DB944, 0x801CA940, 0x801CCE08, 0x801CCF00,
// 0x801D7728, 0x801D7924, 0x801D81FC, 0x801DB1AC).
#include "types.h"
#include <math.h>

// Script function table entry (12 bytes): type, handler, hash.
struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes

extern "C++" ScriptFunc gScriptFuncs[];   // 0x80484230

extern "C" {

void NodePool_FreeItem(void* list, void* item);                               // 0x801EBA20
void DebugDraw_Arrow(u8* self, u8* node, u8* vec, s32 a, u8 b, f32 c, f32 d);  // 0x801D79D4
void Beam_Draw(u8* self, u8* node, u8* vec, u32 a, s32 b, f32 c, f32 d);  // 0x801D82AC
void NodePool_ForEachFree(u8* a, void* fn, u8* entry);                           // 0x801EBC74
s32  NodePool_ForEachUsed(u8* a, void* fn, s32 entry);                           // 0x801EBBE0

extern u8*  lbl_805FB81C;                 // 0x805FB81C (list head object)
extern u8*  lbl_805FB820;                 // 0x805FB820 (list head object)
extern u8*  lbl_805FB828;                 // 0x805FB828 (list head object)
extern u8   gScriptCtx[];               // 0x803C4298 (level info block)

}

extern "C" {

// 0x800DB944
// Copies the position (3 floats) of the current entry of the level info block into arg0.
// Returns 1 when a block is present, 0 otherwise.
s32 fn_800DB944(f32* out, u8* obj) {
    u8* p = *(u8**)(gScriptCtx + 0x4);
    if (p == NULL) {
        return 0;
    }
    p = *(u8**)(p + 0x4);
    out[0] = *(f32*)(p + 0x0);
    out[1] = *(f32*)(p + 0x4);
    out[2] = *(f32*)(p + 0x8);
    return 1;
}

// 0x801D7728
// Walks the node list hanging off lbl_805FB81C and calls NodePool_FreeItem on every node.
// arg0 is not used by the original.
void fn_801D7728(u8* arg0) {
    if (lbl_805FB81C == NULL) {
        return;
    }
    u8* head = *(u8**)(lbl_805FB81C + 0x14);
    u8* node = (head != NULL) ? head + 0x8 : NULL;
    while (node != NULL) {
        u8* raw = *(u8**)(node - 0x4);
        u8* next = (raw != NULL) ? raw + 0x8 : NULL;
        NodePool_FreeItem(lbl_805FB81C, node);
        node = next;
    }
}

// 0x801D7924
// Walks the node list hanging off lbl_805FB820 and runs DebugDraw_Arrow (with the node's fields)
// and then removes each node with NodePool_FreeItem.
void DebugArrow_DrawQueued(u8* arg0) {
    if (lbl_805FB820 == NULL) {
        return;
    }
    u8* head = *(u8**)(lbl_805FB820 + 0x14);
    u8* node = (head != NULL) ? head + 0x8 : NULL;
    while (node != NULL) {
        u8* raw = *(u8**)(node - 0x4);
        u8* next = (raw != NULL) ? raw + 0x8 : NULL;
        DebugDraw_Arrow(arg0, node, node + 0xC, *(s32*)(node + 0x20), *(u8*)(node + 0x24),
                    *(f32*)(node + 0x18), *(f32*)(node + 0x1C));
        NodePool_FreeItem(lbl_805FB820, node);
        node = next;
    }
}

// 0x801D81FC
// Same walk as DebugArrow_DrawQueued over the list at lbl_805FB828, calling Beam_Draw instead.
void fn_801D81FC(u8* arg0) {
    if (lbl_805FB828 == NULL) {
        return;
    }
    u8* head = *(u8**)(lbl_805FB828 + 0x14);
    u8* node = (head != NULL) ? head + 0x8 : NULL;
    while (node != NULL) {
        u8* raw = *(u8**)(node - 0x4);
        u8* next = (raw != NULL) ? raw + 0x8 : NULL;
        Beam_Draw(arg0, node, node + 0xC, *(s32*)(node + 0x20), *(u8*)(node + 0x24),
                    *(f32*)(node + 0x18), *(f32*)(node + 0x1C));
        NodePool_FreeItem(lbl_805FB828, node);
        node = next;
    }
}

// 0x801DB1AC
// Walks the table at arg0 (count at +4, base pointer at +0, 0x2C-byte entries) and, for every
// entry whose tag is not -1, calls NodePool_ForEachFree and NodePool_ForEachUsed with the script handler of that tag.
void TemplateTable_Teardown(u8* arg0) {
    u32 count = *(u32*)(arg0 + 0x4);
    u8* base = *(u8**)arg0;
    for (u32 i = 0; i < count; i++) {
        u8* entry = base + i * 0x2C;
        s32 tag = *(s32*)(entry + 0xC);
        if (tag != -1) {
            void* fnp = gScriptFuncs[tag].fn;
            NodePool_ForEachFree(*(u8**)(entry + 0x4), fnp, entry);
            NodePool_ForEachUsed(*(u8**)(entry + 0x4), fnp, (s32)(intptr_t)entry);
        }
    }
}

}  // extern "C"
