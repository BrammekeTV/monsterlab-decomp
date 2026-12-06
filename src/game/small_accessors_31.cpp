// Tail-call wrappers, second batch: objects of the middle of the code, each handing its arguments on
// unchanged to a shared routine.
#include "types.h"

extern "C" void app_StopMusic(void);
extern "C" void Prop_Update(u8*, f32);
extern "C" void ExperimentBase_Reset(u8*);
extern "C" void ExperimentBase_UpdateHints(u8*, f32);
extern "C" void fn_8008751C(u8*);
extern "C" void fn_800C15D8(u8*);
extern "C" void fn_800C1768(void);
extern "C" void fn_800C1B78(u8*);
extern "C" void fn_800C1D44(u8*);
extern "C" void fn_800C4118(u8*);
extern "C" void fn_800C45C4(u8*);
extern "C" void fn_801B4520(u8*);

// 0x80063058
extern "C" void fn_80063058(u8* a3) {
    fn_801B4520(a3);
}

// 0x8006CD6C
extern "C" void Hazard_Update(u8* a3, f32 f1) {
    Prop_Update(a3, f1);
}

// 0x8006F698
extern "C" void fn_8006F698(u8* a3) {
    fn_801B4520(a3);
}

// 0x80076274
extern "C" void SpiritDrums_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x80079E18
extern "C" void fn_80079E18(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x80079F60
extern "C" void fn_80079F60(void) {
    app_StopMusic();
}

// 0x80079F64
extern "C" void fn_80079F64(void) {
    app_StopMusic();
}

// 0x8007E340
extern "C" void BrainToss_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x80087BF8
extern "C" void fn_80087BF8(u8* a3) {
    fn_8008751C(a3);
}

// 0x80095158
extern "C" void fn_80095158(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x8009A7C0
extern "C" void fn_8009A7C0(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x8009B230
extern "C" void fn_8009B230(u8* a3) {
    fn_800C45C4(a3);
}

// 0x8009B234
extern "C" void fn_8009B234(u8* a3) {
    fn_800C15D8(a3);
}

// 0x8009B238
extern "C" void fn_8009B238(void) {
    fn_800C1768();
}

// 0x8009B23C
extern "C" void fn_8009B23C(u8* a3) {
    fn_800C1B78(a3);
}

// 0x8009B240
extern "C" void fn_8009B240(u8* a3) {
    fn_800C1D44(a3);
}

// 0x800A1BE4
extern "C" void fn_800A1BE4(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x800C4220
extern "C" void fn_800C4220(u8* a3) {
    fn_800C15D8(a3);
}

// 0x800C8E50
extern "C" void fn_800C8E50(u8* a3) {
    fn_800C4118(a3);
}

// 0x800D162C
extern "C" void fn_800D162C(u8* a3) {
    ExperimentBase_Reset(a3);
}

// 0x800D1630
extern "C" void fn_800D1630(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}
