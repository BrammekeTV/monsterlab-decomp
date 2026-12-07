// Tail-call wrappers, second batch: objects of the middle of the code, each handing its arguments on
// unchanged to a shared routine.
#include "types.h"

extern "C" void app_StopMusic(void);
extern "C" void Prop_Update(u8*, f32);

extern "C" void TrackPiece_Reset(u8*);
extern "C" void fn_800C1768(void);

// 0x8006CD6C
extern "C" void Hazard_Update(u8* a3, f32 f1) {
    Prop_Update(a3, f1);
}

// 0x80079F60
extern "C" void fn_80079F60(void) {
    app_StopMusic();
}

// 0x80079F64
extern "C" void fn_80079F64(void) {
    app_StopMusic();
}

// 0x8009B238
extern "C" void fn_8009B238(void) {
    fn_800C1768();
}

// 0x800C4220
extern "C" void PathTrackPiece_Reset(u8* a3) {
    TrackPiece_Reset(a3);
}
