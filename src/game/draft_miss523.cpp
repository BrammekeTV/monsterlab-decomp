#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void operator_delete(void* p);

u8* SphereGraph_Delete(u8* p, s32 del);

u8* TrackPieceGroups_Delete(u8* p, s32 del);
u8* PathTrackRing_Delete(u8* p, s32 del);
}

extern "C" {

// 0x8009E888
// Deleting destructor: base cleanup on arg0 + 0xC, frees arg0 when arg1 > 0.
u8* CIDynamic_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        SphereGraph_Delete(arg0 + 0xC, -1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009FD74
// Deleting destructor: TrackPieceGroups_Delete on arg0, frees arg0 when arg1 > 0.
u8* BuzzsawTileSetPool_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        TrackPieceGroups_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009FDCC
// Deleting destructor: PathTrackRing_Delete on arg0, frees arg0 when arg1 > 0.
u8* BuzzsawTrack_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        PathTrackRing_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
