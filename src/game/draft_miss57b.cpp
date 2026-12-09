// Misc. game helpers (shovel/puzzle/welding state, object setup, zone/effect utilities).
// Verified against the asm at 0x80023840-0x800E4FC4 (see each function).

#include "types.h"

extern "C" {

// Callees (addresses as in symbols.txt; signatures from the defining file where one exists).
void BufferFree(void* p);                                  // 0x801D4980

s32 WorldGetPhase(void* world);                            // 0x800D83A8

BOOL fn_800E6BD4(void);

u32 Token_IsMoving(u8* a3);                                    // 0x80076B9C
void SpawnTableUpdate(u8* p, f32 farg0);                        // 0x800D6E90
void PathCamera_BuildSegments(u8* obj, void* a1, s32 a2);               // 0x800D8D00
void HudShowConversation(void* hud, s32 conversation);     // 0x8001B0B8

// Globals (addresses as in symbols.txt).
extern u8 gGame[];

extern u8* lbl_805FAFD8;                                   // global object pointer
extern u8* gSpawnTable;                                   // global object pointer
extern u8* gSaveSystem;                                 // save block pointer
extern u8 gScriptCtx[];                                  // level info block

extern f32 lbl_805FCBB0;

// 0x8002DDC0
s32 StoppedSpinning(void) {
    u8* obj = lbl_805FAFD8;
    f32 v;

    if (obj == NULL) {
        return 0;
    }
    v = *(f32*)(obj + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    if (v > lbl_805FCBB0) {
        *(s32*)(obj + 0x90) = 1;
        return 0;
    }
    if (*(s32*)(obj + 0x90) != 0) {
        *(s32*)(obj + 0x90) = 0;
        return 1;
    }
    *(s32*)(obj + 0x90) = 0;
    return 0;
}

// 0x80075964
u8* fn_80075964(u8* arg0, s32 arg1) {
    u8* base = arg0 + arg1 * 0x50;
    u8* p = base;
    s32 i;

    for (i = 0; i < *(s32*)(arg0 + arg1 * 4 + 0x570); i++) {
        if (Token_IsMoving(*(u8**)(p + 0x3E0)) == 0) {
            return *(u8**)(base + i * 4 + 0x3E0);
        }
        p += 4;
    }
    return NULL;
}

// 0x8007C8CC
void fn_8007C8CC(f32* arg0, u8* arg1, f32* arg2) {
    u8* a = *(u8**)(arg1 + 0x8);
    u8* b = *(u8**)a;
    s32 n = *(s32*)(a + 0x24);
    u8* e = b + (n - 1) * 0x28;
    f32 x = arg2[0] - *(f32*)(b + 0xC);
    f32 y = arg2[1] - *(f32*)(b + 0x10);
    f32 z = arg2[2] - *(f32*)(b + 0x14);

    arg0[0] = *(f32*)(e + 0xC) + x;
    arg0[1] = *(f32*)(e + 0x10) + y;
    arg0[2] = *(f32*)(e + 0x14) + z;
}

// 0x800D6E14
void fn_800D6E14(f32 farg0) {
    if (gSpawnTable != NULL && WorldGetPhase(gGame + 0xD5F0) == 2 &&
        *(s32*)(gScriptCtx + 0x18) == 5 && fn_800E6BD4() == 0) {
        SpawnTableUpdate(gSpawnTable, farg0);
    }
}

// 0x800D816C
void fn_800D816C(u8* arg0, s32 arg1) {
    u8* hud = *(u8**)(arg0 + 0x44);

    if (*(s32*)(hud + 0x42C) == 0 && *(s32*)((u8*)(*(void**)&gSaveSystem) + 0xA1C) == 0 &&
        *(s32*)(arg0 + 0x28) != 4) {
        HudShowConversation(hud, arg1);
        return;
    }
    *(s32*)(arg0 + 0x38) = arg1;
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
