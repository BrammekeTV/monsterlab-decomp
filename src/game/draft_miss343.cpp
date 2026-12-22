#include "types.h"
#include "revolution.h"

extern "C" {

void*  memset(void* p, int c, unsigned long n);

void   NodePool_ForEachFree(u8* a, void* fn, u8* entry);         // 0x801EBC74
s32    NodePool_ForEachUsed(u8* a, void* fn, u8* entry);         // 0x801EBBE0
void   ParticleDef_Prepare(u8* p);                              // 0x801CE944
f32    fn_801A9114(s32 n);                              // 0x801A9114

void   SgLight_SetColor(s32 h, u8* a, u8* b, f32 c);         // 0x80184AB0

u8*    SgLightPool_Alloc(u8* a);                              // 0x80183FA0

extern u8  gEffectEntryBufferUsed[];

extern u8* gTaskTable;

extern u8  gSgDrawQueue[];

extern u8  gScriptFuncs[];

extern f32 lbl_80600020;

}

// Resets the 0xFF-entry record table at base to its default state and records the table as current.
static void InitRecordTable(u8* base) {
    *(s32*)(base + 0x837C) = 0xFE;
    *(s32*)(base + 0x8380) = 1;
    for (s32 i = 0; i < 0xFF; i++) {
        u8* rec = base + i * 0x80;
        memset(rec, 0, 0x64);
        *(s32*)(rec + 0x64) = 0;
        *(s32*)(rec + 0x68) = 0;
        *(s32*)(rec + 0x6C) = 0;
        *(f32*)(rec + 0x70) = lbl_80600020;
        *(u16*)(rec + 0x78) = 0xFFFF;
        *(u16*)(rec + 0x7A) = 0xFFFF;
        *(u16*)(rec + 0x7C) = 0xFFFF;
        *(s32*)(rec + 0x74) = 0;
        *(u8*)(rec + 0x7E) = 0;
        *(u8*)(rec + 0x7F) = 0;
        *(s32*)(base + 0x7F80 + i * 4) = 0xFE - i;
    }
}

extern "C" {

// 0x801BC870
void EffectEntryBuffers_Reset(void) {
    memset(gEffectEntryBufferUsed, 0, 0x100);
}

// 0x801C767C
void ParticleLibrary_Init(u8* arg0) {
    memset(arg0, 0, 0xC);
    memset(arg0 + 0xC, 0, 0xC);
    s32 off = 0;
    for (s32 i = 0; i < *(s32*)arg0; i++) {
        ParticleDef_Prepare(*(u8**)(arg0 + 0x4) + off);
        off += 0x1F4;
    }
}

// 0x801CE424
f32 Emitter_GetScale(u8* arg0) {
    s32 t = *(s32*)(arg0 + 0x74);
    if (t != 0) {
        f32 scale = fn_801A9114(t);
        return *(f32*)(*(u8**)(arg0 + 0x70) + 0x14) * scale;
    }
    return *(f32*)(*(u8**)(arg0 + 0x70) + 0x14);
}

// 0x801DAFEC
void RenderObjectWorld_SubmitLight(u8* arg0, f32* arg1, f32* arg2, u8* arg3) {
    if (*(s32*)(arg0 + 0x4C) != 0) {
        u8* p = SgLightPool_Alloc(gSgDrawQueue);
        if (p != NULL) {
            *(f32*)(p + 0xC) = arg2[0];
            *(f32*)(p + 0x10) = arg2[1];
            *(f32*)(p + 0x14) = arg2[2];
            *(f32*)(p + 0x18) = arg2[3];
            *(f32*)(p + 0x0) = arg1[0];
            f32 f1 = arg1[1];
            *(f32*)(p + 0x4) = f1;
            *(f32*)(p + 0x8) = arg1[2];
            SgLight_SetColor(*(s32*)(arg0 + 0x4C), arg3, p, f1);
        }
    }
}

// 0x801DB248
void fn_801DB248(u8* arg0) {
    u8* arr = *(u8**)(arg0 + 0x0);
    u32 count = *(u32*)(arg0 + 0x4);
    for (u32 i = 0; i < count; i++) {
        u8* e = arr + i * 0x2C;
        s32 idx = *(s32*)(e + 0x10);
        if (idx != -1) {
            void* fn = *(void**)(gScriptFuncs + idx * 0xC + 0x4);
            NodePool_ForEachFree(*(u8**)(e + 0x4), fn, e);
            NodePool_ForEachUsed(*(u8**)(e + 0x4), fn, e);
        }
    }
}

// 0x801E74AC
void TaskTable_Init(u8* arg0) {
    InitRecordTable(arg0);
    gTaskTable = arg0;
}

// 0x801E7574
void TaskTable_Shutdown(u8* arg0) {
    InitRecordTable(arg0);
    gTaskTable = arg0;
}

}  // extern "C"
