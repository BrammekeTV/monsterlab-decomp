// Small functions from draft miss511 (fixed against the asm).
#include "types.h"
#include "game/part.h"

typedef void (*VFnMode)(u8* self, s32 mode);

// Sends mode 2 through the slot-0x30 virtual of the sub-vtable stored at +0x138.
static void SetObjMode2(u8* obj) {
    (*(VFnMode*)(*(u8**)(obj + 0x138) + 0x30))(obj, 2);
}

extern "C" {

s32 Experiment_GetGrade(void* ray);                                                // 0x80070458
void __register_global_object(void* obj, void (*dtor)(void*), void* handle); // 0x8032EFC8

u8* fn_80146EEC(u8* p);                                                     // 0x80146EEC
void fn_80146FB8(u8* p);                                                    // 0x80146FB8
void fn_80147130(u8* p);                                                    // 0x80147130

void fn_801F5540(void);                                                     // 0x801F5540
u8* fn_801F5D34(u8* p, s32 del);                                            // 0x801F5D34
u8* fn_801F5D8C(u8* p, s32 del);                                            // 0x801F5D8C
u8* fn_801F5DE4(u8* p, s32 del);                                            // 0x801F5DE4

void OSLockMutex(u8* p);                                                    // 0x8023A5B0
void OSUnlockMutex(u8* p);                                                    // 0x8023A68C
s32 fn_802E6528(s32* args, s32 a, s32 b, s32 c, s32 d);                     // 0x802E6528
void fn_802E9CBC(s32 counter);                                              // 0x802E9CBC
s32 fn_802EB534(void);                                                      // 0x802EB534

extern const f32 lbl_803460B8[];                                            // 0x803460B8

extern u8 lbl_804FB718[];                                                   // 0x804FB718 (global object)
extern u8 gConnectionLock[];                                                   // 0x80556AB0 (lock)
extern s32 lbl_805FB994;                                                    // 0x805FB994
extern u32 lbl_805FB9F0;                                                    // 0x805FB9F0
extern f32 lbl_805FBB3C;                                                    // 0x805FBB3C
extern f32 lbl_80600480;                                                    // 0x80600480 (float constant)
extern f32 lbl_805FE178;                                                    // 0x805FE178 (float constant, 0.0)

}

extern "C" {

// 0x800B4874
// Sends mode 2 to the four objects held at +0xA38, +0xA3C, +0xA40 and +0xA44.
void ArmWrestle_OnGameplayExit(u8* p) {
    SetObjMode2(*(u8**)(p + 0xA38));
    SetObjMode2(*(u8**)(p + 0xA3C));
    SetObjMode2(*(u8**)(p + 0xA40));
    SetObjMode2(*(u8**)(p + 0xA44));
}

// 0x800B6510
// Drains +0x2F4 by delta = m * farg0, where m is farg1 or, when farg1 is the 0 constant, a table value
// picked by Experiment_GetGrade. Adds delta to +0x2F0 and clamps +0x2F4 at 0.
void fn_800B6510(u8* p, f32 farg0, f32 farg1) {
    f32 m = farg1;
    if (farg1 == lbl_805FE178) {
        m = lbl_803460B8[Experiment_GetGrade(p)];
    }
    f32 delta = m * farg0;
    f32 left = *(f32*)(p + 0x2F4) - delta;
    *(f32*)(p + 0x2F4) = left;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) + delta;
    if (left < lbl_805FE178) {
        *(f32*)(p + 0x2F4) = lbl_805FE178;
    }
}

// 0x801F5CAC
// Sets the shared handle to -1, initializes the three global objects inside lbl_804FB718 and registers
// their destructors.
void fn_801F5CAC(void) {
    lbl_805FB9F0 = (u32)-1;
    fn_80146EEC(lbl_804FB718 + 0x10);
    __register_global_object(lbl_804FB718 + 0x10, (void (*)(void*))fn_801F5D34, lbl_804FB718);
    fn_80146FB8(lbl_804FB718 + 0xD4);
    __register_global_object(lbl_804FB718 + 0xD4, (void (*)(void*))fn_801F5D8C, lbl_804FB718 + 0xC8);
    fn_80147130(lbl_804FB718 + 0x110);
    __register_global_object(lbl_804FB718 + 0x110, (void (*)(void*))fn_801F5DE4, lbl_804FB718 + 0x100);
}

// 0x80208C1C
// Takes the lock gConnectionLock when the byte at +0xB0 is 0, runs fn_802E9CBC on the result of fn_802EB534,
// releases the lock if it was taken, sends a zeroed two-word block to fn_802E6528, and clears two globals.
void WiiDriver_CloseConnections(u8* p) {
    s32 took = 0;
    s32 args[2];
    if (*(u8*)(p + 0xB0) == 0) {
        OSLockMutex(gConnectionLock);
        took = 1;
    }
    fn_802E9CBC(fn_802EB534());
    if (took != 0) {
        OSUnlockMutex(gConnectionLock);
    }
    args[0] = 0;
    args[1] = 0;
    // r5..r7 are not set in this function (stale), so they are passed as 0.
    fn_802E6528(args, 8, 0, 0, 0);
    fn_801F5540();
    lbl_805FB994 = 0;
    lbl_805FBB3C = lbl_80600480;
}

}  // extern "C"
