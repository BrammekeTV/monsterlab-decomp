// Small functions from the draft_miss222 batch: slot-array helpers, a controller reset,
// a world-entity lookup, and a few flag and state helpers.
#include "types.h"

extern "C" {
void  ChargeCallback_Init(u8* p, s32 a2);               // 0x8020F498 (small_8004.cpp)
void  MultidirectionalSpikeRecognizer_Construct(u8* p, s32 a4);               // 0x801F8238 (small_801F.cpp)
void  fn_801F8F34(u8* p, f32 v);                // 0x801F8F34 (small_801F.cpp)
void  fn_801F8FA0(u8* p, f32 v);                // 0x801F8FA0 (small_801F.cpp)
void  MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n);     // 0x801F8628

void  fn_800A63B4(u8* p);                       // 0x800A63B4 (small_800A.cpp)

}

extern u8 lbl_80358920[];         // 0x80358920 (vtable)
extern u8 gScriptCtx[];         // 0x803C4298 (level info block)

extern f32 lbl_805FD190;          // 0x805FD190 (float constant)
extern f32 lbl_805FD194;          // 0x805FD194 (float constant)
extern f32 lbl_805FD198;          // 0x805FD198 (float constant)
extern f32 lbl_805FD19C;          // 0x805FD19C (float constant)
extern f32 lbl_805FD1A0;          // 0x805FD1A0 (float constant)
extern f32 lbl_805FDE98;          // 0x805FDE98 (float constant)
extern f32 lbl_805FE208;          // 0x805FE208 (float constant)
extern f32 lbl_805FE20C;          // 0x805FE20C (float constant)

extern "C" {

// 0x8004421C
// Resets the controller sub-object at +0x48: sets the vtable, the two timers at +0x4CC/+0x4D0,
// the control bytes {-1, 0, 0}, a zero at +0xE0 and the float at +0xDC. Returns the record.
u8* PlayerChargeCallback_Init(u8* arg0, s32 arg1) {
    s8 ctl[3];

    ChargeCallback_Init(arg0, arg1);
    *(void**)arg0 = (void*)lbl_80358920;
    MultidirectionalSpikeRecognizer_Construct(arg0 + 0x48, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(arg0 + 0x4CC) = lbl_805FD190;
    *(f32*)(arg0 + 0x4D0) = lbl_805FD194;
    ctl[0] = -1;
    ctl[1] = 0;
    ctl[2] = 0;
    fn_801F8F34(arg0 + 0x48, lbl_805FD198);
    fn_801F8FA0(arg0 + 0x48, lbl_805FD19C);
    *(s32*)(arg0 + 0xE0) = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(arg0 + 0x48, ctl, 1);
    *(f32*)(arg0 + 0xDC) = lbl_805FD1A0;
    return arg0;
}

// 0x800A4320
// Checks the current entry in the list at +0x338 against the value at arg1; when the
// test passes it calls fn_800A63B4 on that entry and advances the index at +0x360.
s32 fn_800A4320(u8* arg0, f32* arg1) {
    s32 idx = *(s32*)(arg0 + 0x360);

    if (idx < *(s32*)(arg0 + 0x26C)) {
        u8* elem = *(u8**)(arg0 + 0x338 + idx * 4);
        u8* rec = *(u8**)(elem + 0x4);

        if ((*arg1 - lbl_805FDE98) > *(f32*)(rec + 0x0)) {
            fn_800A63B4(elem);
            *(s32*)(arg0 + 0x360) = *(s32*)(arg0 + 0x360) + 1;
        }
    }
    return 0;
}

// 0x800B999C
// Stores the flag byte at +0x2A9 (cleared when the byte at +0x2A8 is 0). When arg2 is set and
// a current entry exists, writes the chosen float (1.0 or 0.0 by the flag) to +0x2AC and to the
// entry's sub-record at +0x44.
void fn_800B999C(u8* arg0, s32 arg1, s32 arg2) {
    f32 v;
    s32 idx;
    u8* rec;
    u8* sub;

    *(u8*)(arg0 + 0x2A9) = (u8)arg1;
    if (*(u8*)(arg0 + 0x2A8) == 0) {
        *(u8*)(arg0 + 0x2A9) = 0;
    }
    if (arg2 == 0) return;

    if (*(u8*)(arg0 + 0x2A9) != 0) {
        v = lbl_805FE20C;
    } else {
        v = lbl_805FE208;
    }
    idx = *(s32*)(arg0 + 0x278);
    if (idx == -1) return;

    *(f32*)(arg0 + 0x2AC) = v;
    rec = *(u8**)(arg0 + 0x264 + idx * 4);
    sub = *(u8**)(rec + 0x90);
    *(f32*)(sub + 0x44) = v;
}

}  // extern "C"
