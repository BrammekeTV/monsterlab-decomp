// Misc. game helpers (shovel/puzzle/welding state, object setup, zone/effect utilities).
// Verified against the asm at 0x80023840-0x800E4FC4 (see each function).

#include "types.h"

extern "C" {

// Callees (addresses as in symbols.txt; signatures from the defining file where one exists).
void BufferFree(void* p);                                  // 0x801D4980

s32 WorldGetPhase(void* world);                            // 0x800D83A8

BOOL Conversation_IsActiveOrPending(void);

void SpawnTableUpdate(u8* p, f32 farg0);                        // 0x800D6E90
void PathCamera_BuildSegments(u8* obj, void* a1, s32 a2);               // 0x800D8D00

// Globals (addresses as in symbols.txt).
extern u8 gGame[];

extern u8* gSpawnTable;                                   // global object pointer

extern u8 gScriptCtx[];                                  // level info block

// 0x800D6E14
void fn_800D6E14(f32 farg0) {
    if (gSpawnTable != NULL && WorldGetPhase(gGame + 0xD5F0) == 2 &&
        *(s32*)(gScriptCtx + 0x18) == 5 && Conversation_IsActiveOrPending() == 0) {
        SpawnTableUpdate(gSpawnTable, farg0);
    }
}

// 0x800D85CC
u8* fn_800D85CC(u8* arg0, s32 arg1) {
    if (arg1 != 0) {
        *(s32*)(arg0 + 0x4) = 0;
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0xC) = 0;
        *(s32*)(arg0 + 0x10) = 0;
        *(s32*)(arg0 + 0x14) = 0;
        *(s32*)(arg0 + 0x18) = 0;
        *(s32*)(arg0 + 0x1C) = 0;
        *(s32*)(arg0 + 0x20) = 0;
    }
    *(s32*)(arg0 + 0x24) = 0;
    return arg0;
}

// 0x800D8FC4
s32 PathCamera_RebuildSegments(u8* arg0, void* arg1, s32 arg2) {
    u8* temp = *(u8**)(arg0 + 0x8);
    s32 (*vfn)(u8*);

    if (temp != NULL) {
        BufferFree(temp);
        *(void**)(arg0 + 0x8) = NULL;
    }
    PathCamera_BuildSegments(arg0, arg1, arg2);
    vfn = *(s32 (**)(u8*))(*(u8**)arg0 + 0x94);
    return vfn(arg0);
}

}  // extern "C"
