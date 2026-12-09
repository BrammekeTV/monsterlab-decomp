#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

int SysSprintf(char* buf, const char* fmt, ...);

u8*  StridedArray_GetAt(u8* list, s32 index);                     // 0x8019552C
s32 fn_8022E438(u8* a);                                   // 0x8022E438

void* memset(void* p, int c, unsigned long n);

extern u8 gTextVarScratch[];
extern u8 lbl_805F874C[];
extern u8* gSaveSystem;
extern u8* gGameDb;

}

extern "C" {

// 0x801A51FC
s32 fn_801A51FC(u8* arg0) {
    s32 n;
    s32 i;
    s32 count;
    u8* ent;
    s32 v;

    n = 0;
    count = *(s32*)(arg0 + 0x13C) * *(s32*)(arg0 + 0x140);
    for (i = 0; i < count; i++) {
        ent = StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        v = (ent != NULL) ? *(s32*)ent : 0;
        if (v != 0) {
            n += 2;
        }
    }
    if (*(s32*)(arg0 + 0x1B4) != 0) {
        n += 1;
    }
    return n;
}

// 0x80052054
s8* fn_80052054(void) {
    s32 idx;
    u8* tbl;
    u8* e;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 c;

    memset(gTextVarScratch, 0, 0x80U);
    idx = fn_8022E438(*(u8**)((u8*)&gSaveSystem));
    if (idx != -1) {
        tbl = *(u8**)(*(u8**)(gGameDb + 0xC) + 0x4F00);
        e = tbl + idx * 0x10;
        v0 = *(s32*)(e + 0x0);
        v1 = *(s32*)(e + 0x4);
        v2 = *(s32*)(e + 0x8);
        v3 = *(s32*)(e + 0xC);
        c = *(s8*)(e + 0xB);   // the byte column at +0xB (asm: lbz 0x13(r1) of the copy)
        SysSprintf((char*)gTextVarScratch, (const char*)lbl_805F874C, c, v0, v1, v2, v3);
    }
    return (s8*)gTextVarScratch;
}

}  // extern "C"
