#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void* gEventMgr;              // 0x805FB6C8

extern "C" {
void  BufferFree(void* p);                                                  // 0x801D4980
void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);
void  MemFreeSmall(void* p);

void  operator_delete(void* p);

void  ExperimentBase_Reset(u8* p);
void  ExperimentBase_UpdateHints(u8* p, f32 dt);
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);
void  GrowJuice_TriggerRandomLauncher(u8* p);
void  GrowJuiceSeed_Update(u8* p, f32 dt);                                           // arg0 read as a pointer slot

void  ArmWrestle_SetupHud(u8* p);
u8*   fn_800C6CA4(u8* p, s32 del);
void  fn_800C7620(u8* p);
u8*   fn_800C82C0(u8* p, s32 del);

extern f32 lbl_805FE11C;
extern f32 lbl_805FE15C;
extern f32 lbl_805FDF18;
extern f32 lbl_805FDF50;

extern u8  lbl_8037617C[];
}

extern "C" {

// 0x800C7540
// Deleting destructor: tears down the three 100-entry arrays, then the base, frees if del > 0.
u8 * fn_800C7540(u8 * p, s32 del) {
    if (p != NULL) {
        fn_800C7620(p);
        __destroy_arr(p + 0xFB4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x7E4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x14, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        fn_800C82C0(p, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800B41EC
// Starts the music, sends the two events and runs the state setup with the int part of +0x674 and a flag.
void ArmWrestle_Reset(u8 * p) {
    s32 n;

    app_PlayMusic(0xA34C55EDU, lbl_805FE11C);
    ExperimentBase_Reset(p);
    EventSendTo(gEventMgr, 0x016A38A5U, NULL, 0xCA90298EU, 0, 0);
    // fctiw of the float at +0x674 goes through the stack; the C cast truncates instead of rounding to nearest.
    n = (s32)*(f32*)(p + 0x674);
    ExperimentHudSetCountdown(p, n, *(f32*)(p + 0x674) < lbl_805FE15C);
    ArmWrestle_SetupHud(p);
}

// 0x80148498
// Resets a two-buffer record: frees both buffers, clears the count, frees the object if del > 0.
void * fn_80148498(u8 * p, s32 del) {
    if (p != NULL) {
        u8 * buf4 = *(u8**)(p + 0x4);
        *(void**)(p + 0x0) = lbl_8037617C;
        if (buf4 != NULL) {
            MemFreeSmall(buf4);
            *(void**)(p + 0x4) = NULL;
        }
        {
            u8 * buf8 = *(u8**)(p + 0x8);
            if (buf8 != NULL) {
                MemFreeSmall(buf8);
                *(void**)(p + 0x8) = NULL;
            }
        }
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801EE160
// Clears a buffer record; frees the buffer first when its flag bytes are set.
void * fn_801EE160(u8 * p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x0) != 0) {
            u8 * buf = *(u8**)(p + 0x4);
            if (buf != NULL && *(u8*)(p + 0x14) != 0) {
                BufferFree(buf);
            }
        }
        *(void**)(p + 0x4) = NULL;
        *(u8*)(p + 0x14) = 0;
        *(s32*)(p + 0x10) = 0;
        *(u8*)(p + 0x0) = 0;
        *(s32*)(p + 0x8) = 0;
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800A8E3C
// Ticks the float at +0x158 down by dt (reset to lbl_805FDF50 when it reaches lbl_805FDF18), then updates 14 pointer slots from +0xE0.
void GrowJuice_UpdateHints(u8 * p, f32 dt) {
    f32 v;
    s32 i;

    ExperimentBase_UpdateHints(p, dt);
    v = *(f32*)(p + 0x158) - dt;
    *(f32*)(p + 0x158) = v;
    if (v <= lbl_805FDF18) {
        *(f32*)(p + 0x158) = lbl_805FDF50;
        GrowJuice_TriggerRandomLauncher(p);
    }
    i = 0;
    do {
        GrowJuiceSeed_Update(*(u8**)(p + 0xE0 + i * 4), dt);
        i += 1;
    } while (i < 0xE);
}

}  // extern "C"
