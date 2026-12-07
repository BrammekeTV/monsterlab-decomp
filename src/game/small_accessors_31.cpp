// Tail-call wrappers, second batch: objects of the middle of the code, each handing its arguments on
// unchanged to a shared routine.
#include "types.h"

extern "C" void app_StopMusic(void);
extern "C" void Prop_Update(u8*, f32);
extern "C" void ExperimentBase_Reset(u8*);
extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void TrackPiece_Reset(u8*);
extern "C" void fn_800C1768(void);
extern "C" void TrackPiece_Activate(u8*);
extern "C" void TrackPiece_Deactivate(u8*);
extern "C" void PathTrackPiece_Init(u8*);
extern "C" void LineTrackPiece_Init(u8*);
extern "C" void Entity_Teardown(u8*);

// 0x80063058
extern "C" void Entity_Game_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

// 0x8006CD6C
extern "C" void Hazard_Update(u8* a3, f32 f1) {
    Prop_Update(a3, f1);
}

// 0x8006F698
extern "C" void Entity_Static_Teardown(u8* a3) {
    Entity_Teardown(a3);
}

// 0x80079F60
extern "C" void fn_80079F60(void) {
    app_StopMusic();
}

// 0x80079F64
extern "C" void fn_80079F64(void) {
    app_StopMusic();
}

// 0x8009B230
extern "C" void Entity_AstralTile_Init(u8* a3) {
    LineTrackPiece_Init(a3);
}

// 0x8009B234
extern "C" void Entity_AstralTile_Reset(u8* a3) {
    TrackPiece_Reset(a3);
}

// 0x8009B238
extern "C" void fn_8009B238(void) {
    fn_800C1768();
}

// 0x8009B23C
extern "C" void Entity_AstralTile_Activate(u8* a3) {
    TrackPiece_Activate(a3);
}

// 0x8009B240
extern "C" void Entity_AstralTile_Deactivate(u8* a3) {
    TrackPiece_Deactivate(a3);
}

// 0x800C4220
extern "C" void PathTrackPiece_Reset(u8* a3) {
    TrackPiece_Reset(a3);
}

// 0x800C8E50
extern "C" void Stitching_Tile_Init(u8* a3) {
    PathTrackPiece_Init(a3);
}

// 0x800D162C
extern "C" void GestureTest_Reset(u8* a3) {
    ExperimentBase_Reset(a3);
}

// 0x800D1630
extern "C" void GestureTest_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}
