// Tail-call wrappers of the first-half engine and UI objects: each one hands its arguments on to a shared
// routine (the same few targets recur because the objects share a base). Functions that return a value
// return the target's result.
#include "types.h"

extern "C" u8* fn_80030368(u8*);
extern "C" void fn_80021F2C(u8*, f32);
extern "C" void fn_800222F0(void);
extern "C" void fn_800222F4(u8*);
extern "C" void fn_8002238C(void);
extern "C" void fn_80022390(void);
extern "C" void fn_80022394(void);
extern "C" void fn_800223D4(void);
extern "C" void fn_800223D8(void);
extern "C" void fn_800223DC(u8*);
extern "C" void fn_800223EC(void);
extern "C" void fn_80030554(u8*, f32);
extern "C" void fn_8003056C(u8*);

// 0x80023D70
extern "C" void fn_80023D70(u8* a3, f32 f1) {
    fn_80021F2C(a3, f1);
}

// 0x80024BC4
extern "C" void fn_80024BC4(u8* a3) {
    fn_800222F4(a3);
}

// 0x80024BC8
extern "C" void fn_80024BC8(void) {
    fn_80022394();
}

// 0x80024BCC
extern "C" void fn_80024BCC(void) {
    fn_80022390();
}

// 0x80024BD0
extern "C" void fn_80024BD0(void) {
    fn_800223D8();
}

// 0x80024BD4
extern "C" void fn_80024BD4(void) {
    fn_8002238C();
}

// 0x80024BD8
extern "C" void fn_80024BD8(void) {
    fn_800223D4();
}

// 0x80027954
extern "C" void fn_80027954(u8* a3, f32 f1) {
    fn_80021F2C(a3, f1);
}

// 0x80027C6C
extern "C" void fn_80027C6C(u8* a3) {
    fn_800222F4(a3);
}

// 0x80027CD8
extern "C" void fn_80027CD8(void) {
    fn_80022390();
}

// 0x8002896C
extern "C" void fn_8002896C(void) {
    fn_800222F0();
}

// 0x80028970
extern "C" void fn_80028970(u8* a3) {
    fn_800223DC(a3);
}

// 0x80029160
extern "C" void fn_80029160(void) {
    fn_800223EC();
}

// 0x80029164
extern "C" void fn_80029164(u8* a3) {
    fn_800222F4(a3);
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
extern "C" void fn_80029170(void) {
    fn_80022394();
}

// 0x80029174
extern "C" void fn_80029174(void) {
    fn_800223D4();
}

// 0x80029178
extern "C" void fn_80029178(void) {
    fn_800223D8();
}

// 0x8002FA64
extern "C" void fn_8002FA64(void) {
    fn_800222F0();
}

// 0x8002FCCC
extern "C" void fn_8002FCCC(u8* a3) {
    fn_800222F4(a3);
}

// 0x8002FCD0
extern "C" void fn_8002FCD0(void) {
    fn_80022394();
}

// 0x800306DC
extern "C" void fn_800306DC(u8* a3) {
    fn_8003056C(a3);
}

// 0x8003074C
extern "C" void fn_8003074C(u8* a3, f32 f1) {
    fn_80030554(a3, f1);
}

// 0x80030750
extern "C" u8* fn_80030750(u8* a3) {
    return fn_80030368(a3);
}

// 0x8003082C
extern "C" void fn_8003082C(u8* a3) {
    fn_8003056C(a3);
}

// 0x8003089C
extern "C" void fn_8003089C(u8* a3, f32 f1) {
    fn_80030554(a3, f1);
}

// 0x800308A0
extern "C" u8* fn_800308A0(u8* a3) {
    return fn_80030368(a3);
}

// 0x8003097C
extern "C" void fn_8003097C(u8* a3) {
    fn_8003056C(a3);
}

// 0x800309EC
extern "C" void fn_800309EC(u8* a3, f32 f1) {
    fn_80030554(a3, f1);
}

// 0x800309F0
extern "C" u8* fn_800309F0(u8* a3) {
    return fn_80030368(a3);
}

// 0x80030AA8
extern "C" void fn_80030AA8(u8* a3) {
    fn_8003056C(a3);
}

// 0x80030B68
extern "C" u8* fn_80030B68(u8* a3) {
    return fn_80030368(a3);
}

// 0x800317A0
extern "C" void fn_800317A0(u8* a3, f32 f1) {
    fn_80021F2C(a3, f1);
}

// 0x800317A4
extern "C" void fn_800317A4(void) {
    fn_800222F0();
}

// 0x80031F04
extern "C" void fn_80031F04(u8* a3) {
    fn_800222F4(a3);
}

// 0x80031F08
extern "C" void fn_80031F08(void) {
    fn_80022394();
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
extern "C" void fn_8003438C(u8* a3) {
    fn_800223DC(a3);
}

// 0x80034390
extern "C" void fn_80034390(u8* a3, f32 f1) {
    fn_80021F2C(a3, f1);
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
extern "C" void fn_8003A1C8(u8* a3, f32 f1) {
    fn_80021F2C(a3, f1);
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
extern "C" void fn_8003A278(u8* a3) {
    fn_800222F4(a3);
}
