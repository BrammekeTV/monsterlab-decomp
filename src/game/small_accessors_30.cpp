// Tail-call wrappers of the first-half engine and UI objects: each one hands its arguments on to a shared
// routine (the same few targets recur because the objects share a base). Functions that return a value
// return the target's result.
#include "types.h"

extern "C" void Challenge_UpdateHints(u8*, f32);
extern "C" void fn_800222F0(void);
extern "C" void Challenge_StopTimer(u8*);
extern "C" void fn_8002238C(void);
extern "C" void fn_80022390(void);
extern "C" void Challenge_ClearResult(void);
extern "C" void fn_800223D4(void);
extern "C" void fn_800223D8(void);
extern "C" void Challenge_ResetHintTimer(u8*);
extern "C" void fn_800223EC(void);

// 0x8002896C
extern "C" void fn_8002896C(void) {
    fn_800222F0();
}

// 0x80028970
extern "C" void BugCatching_ResetHintTimer(u8* a3) {
    Challenge_ResetHintTimer(a3);
}

// 0x80029160
extern "C" void fn_80029160(void) {
    fn_800223EC();
}

// 0x80029164
extern "C" void BugCatching_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80029168
extern "C" void fn_80029168(void) {
    fn_8002238C();
}

// 0x8002916C
extern "C" void fn_8002916C(void) {
    fn_80022390();
}

// 0x80029170
extern "C" void BugCatching_ClearResult(void) {
    Challenge_ClearResult();
}

// 0x80029174
extern "C" void fn_80029174(void) {
    fn_800223D4();
}

// 0x80029178
extern "C" void fn_80029178(void) {
    fn_800223D8();
}

// 0x800317A0
extern "C" void GemMining_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

// 0x800317A4
extern "C" void fn_800317A4(void) {
    fn_800222F0();
}

// 0x80031F04
extern "C" void GemMining_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80031F08
extern "C" void GemMining_ClearResult(void) {
    Challenge_ClearResult();
}

// 0x80031F0C
extern "C" void fn_80031F0C(void) {
    fn_80022390();
}

// 0x80031F10
extern "C" void fn_80031F10(void) {
    fn_800223D8();
}

// 0x80031F14
extern "C" void fn_80031F14(void) {
    fn_8002238C();
}

// 0x80031F18
extern "C" void fn_80031F18(void) {
    fn_800223D4();
}

// 0x80034388
extern "C" void fn_80034388(void) {
    fn_80022390();
}

// 0x8003438C
extern "C" void DropCatch_ResetHintTimer(u8* a3) {
    Challenge_ResetHintTimer(a3);
}

// 0x80034390
extern "C" void DropCatch_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

// 0x800344B0
extern "C" void fn_800344B0(void) {
    fn_800223D8();
}

// 0x8003A09C
extern "C" void fn_8003A09C(void) {
    fn_80022390();
}

// 0x8003A1C8
extern "C" void TomatoSlap_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

// 0x8003A268
extern "C" void fn_8003A268(void) {
    fn_800223D4();
}

// 0x8003A26C
extern "C" void fn_8003A26C(void) {
    fn_8002238C();
}

// 0x8003A270
extern "C" void fn_8003A270(void) {
    fn_800222F0();
}

// 0x8003A274
extern "C" void fn_8003A274(void) {
    fn_800223D8();
}

// 0x8003A278
extern "C" void TomatoSlap_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}
