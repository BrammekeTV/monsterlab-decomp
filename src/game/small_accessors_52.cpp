// Round 36 of leaves: the remaining small script and shim functions: script-table registrations, label
// getters, ingredient selection forwards, UI de-init, fader and allocator shims. script_callbacks.h gives
// them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" void RegisterGameScriptSigs(void);

extern "C" void SysInit(void);
extern "C" void DCFlushRange(void*, u32);
extern "C" void* fn_80330D80(s32);
extern "C" void fn_80330E20(void*);

extern "C" BOOL DVDInit(void);

extern "C" void fn_801B6AA4(u8*);

extern "C" void BufferFree(void*);
extern "C" u32 RngNext(void*);

// 0x80106884
extern "C" void Thunk_RegisterGameScriptSigs(void) {
    RegisterGameScriptSigs();
}

// Shims.
// 0x80142E90
extern "C" void Thunk_SysInit(void) {
    SysInit();
}

// 0x80142ED0
extern "C" void FlushDataCache(u8* a3, s32 a4) {
    DCFlushRange(a3, (u32)a4);
}

// 0x80146A74
extern "C" void Thunk_DVDInit(void) {  // lint:ok callers ignore the result of DVDInit
    DVDInit();
}

// 0x801732A4
extern "C" void* SgMemDefault_Malloc(s32 a3) {
    return fn_80330D80(a3);
}

// 0x801732AC
extern "C" void SgMemDefault_Free(u8* a3) {
    fn_80330E20(a3);
}

// 0x801DB4BC
void PrintResult(void) {  // lint:ok callers ignore the result of GetResultRegister
    GetResultRegister();
}

// 0x801DB4C0
void PrintFResult(void) {  // lint:ok callers ignore the result of fGetResultRegister
    fGetResultRegister();
}

// 0x801DDECC
void PrintPosition(void* a3) {
    if (a3 == 0) return;
    fn_801B6AA4((u8*)a3);
}

// 0x801EE138
extern "C" void fn_801EE138(u8* a3) {
    BufferFree(a3);
}

// 0x80204474
extern "C" void fn_80204474(u8* a3) {
    BufferFree(a3);
}

// 0x8022123C
extern "C" u32 Thunk_RngNext(u8* a3) {
    return RngNext(a3);
}
