#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern f32 lbl_805FE540;    // 0x805FE540, float reset value

u8* Entity_Sensor_Delete(u8* p, s32 arg1);

void operator_delete(void* p);

void* CollisionPrimitive_Delete(u8* arg0, s32 arg1);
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

// 0x8006F71C
// Deleting destructor: Entity_Sensor_Delete on arg0, frees arg0 when arg1 > 0.
u8* Entity_Trigger_Script_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        Entity_Sensor_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009D6B8
// Deleting destructor: CollisionPrimitive_Delete (mode 0) on arg0, frees arg0 when arg1 > 0.
u8* CollisionPrimitive_Sphere_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        CollisionPrimitive_Delete(arg0, 0);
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

// 0x800CDC44
// Walks the count-prefixed pointer list at arg0: resets each object's floats at +0x264..+0x26C
// and clears its list slot, then sets the count to 0.
void Stitching_TileGrid_Clear(s32* arg0) {
    s32 i;

    for (i = 0; i < *arg0; i++) {
        u8* slot = (u8*)arg0 + 4 + i * 4;
        u8* obj = *(u8**)slot;

        *(f32*)(obj + 0x264) = lbl_805FE540;
        *(f32*)(obj + 0x268) = lbl_805FE540;
        *(f32*)(obj + 0x26C) = lbl_805FE540;
        *(s32*)slot = 0;
    }
    *arg0 = 0;
}

}  // extern "C"
