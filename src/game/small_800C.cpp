// Small functions in 0x800Cxxxx.
#include "types.h"

extern "C" {
void  operator_delete(void* p);                                 // 0x801D426C
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                                       // 0x800690D4 (base ctor)
u8*  GameEntity_Delete(u8* p, s32 del);                              // 0x80062CE0 (base dtor)
void  TrackRing_Construct(u8* p);                                       // 0x800C2670
void  TrackRing_Init(u8* p, u8* owner);                            // 0x800C2760
void  TrackRing_Clear(u8* p);                                       // 0x800C28C4
void  TrackPiece_GetEntryMatrix(void* out, void* arg);                        // 0x800C1798
void  SegmentRing_Append(u8* obj, s32 v, void* tmp);                   // 0x8010BB64
void  SegmentRing_Construct(u8* a3);                                      // 0x8010B4AC
void  SegmentRing_Clear(u8* a3);                                      // 0x8010BB54
}

extern u8 gExWorldTileVtable[];   // 0x8035ED2C (vtable)
extern u8 gExWorldWireTileVtable[];   // 0x8035EE40 (vtable)
extern u8 gExWorldWireTrackVtable[];   // 0x8035EF18 (vtable)
extern u8 gExWorldCurvedTileVtable[];   // 0x8035EF58 (vtable)
extern u8 gExWorldCurvedTrackVtable[];   // 0x8035F038 (vtable)
extern u8 gExWorldTrackItemVtable[];   // 0x8035F078 (vtable)
extern u8 gStitchingBugVtable[];   // 0x8035F148 (vtable)
extern f32 lbl_805FE3E0;    // 0x805FE3E0
extern f32 lbl_805FE3F0;    // 0x805FE3F0

// 0x800C0B54
// Zeroes 18 words at offsets 0x00..0x44 of the record.
void fn_800C0B54(u8* p) {
    *(s32*)(p + 0x00) = 0;
    *(s32*)(p + 0x04) = 0;
    *(s32*)(p + 0x08) = 0;
    *(s32*)(p + 0x0c) = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x2c) = 0;
    *(s32*)(p + 0x30) = 0;
    *(s32*)(p + 0x34) = 0;
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3c) = 0;
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x44) = 0;
}

// 0x800C11A4
// Cross product: out = a x b (3-component f32 vectors).
extern "C" void Vec3Cross(f32* out, const f32* a, const f32* b) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

// 0x800C13D8
// Constructor: base init, then sets vtable and clears the trailing fields.
u8* TrackPiece_Construct(u8* p, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(p, a, params, b);
    *(s32*)(p + 0x264) = -1;
    *(u8**)(p + 0x0)   = gExWorldTileVtable;
    *(s32*)(p + 0x268) = -1;
    *(u8*)(p + 0x26c)  = 0;
    *(u8*)(p + 0x26d)  = 0;
    return p;
}

// 0x800C142C
// Deleting destructor: base dtor on p, then free if del > 0.
u8* TrackPiece_Delete(u8* p, s32 del) {
    if (p) {
        GameEntity_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800C2720
// Deleting wrapper: frees p if del > 0 (no base dtor call).
u8* TrackRing_Delete(u8* p, s32 del) {
    if (p && del > 0) operator_delete(p);
    return p;
}

// 0x800C407C
// Constructor: base init, sets vtable and clears the field at +0x2A0.
extern "C" u8* PathTrackPiece_Construct(u8* p, s32 a, void* params, s32 b) {
    TrackPiece_Construct(p, a, params, b);
    *(u8**)(p + 0x0)   = gExWorldWireTileVtable;
    *(s32*)(p + 0x2a0) = 0;
    return p;
}

// 0x800C40C0
// Deleting destructor: base dtor (TrackPiece_Delete) on p, then free if del > 0.
extern "C" u8* PathTrackPiece_Delete(u8* p, s32 del) {
    if (p) {
        TrackPiece_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800C42B8
// Constructor: base init, sets vtable at +0 and then calls the sub-object init at +0xD8.
u8* PathTrackRing_Construct(u8* p) {
    TrackRing_Construct(p);
    *(u8**)(p + 0xd4) = gExWorldWireTrackVtable;
    SegmentRing_Construct(p + 0xd8);
    return p;
}

// 0x800C444C
// Calls base cleanup, then the sub-object cleanup at +0xD8.
void PathTrackRing_Clear(u8* p) {
    TrackRing_Clear(p);
    SegmentRing_Clear(p + 0xd8);
}

// 0x800C44C0
// Reads the field at +0x2A0 of src, builds a temp from arg, and forwards both to the sub-object at +0xD8.
void PathTrackRing_OnPieceAdded(u8* p, u8* src, void* arg) {
    u8 tmp[0x30];  // a 3x4 matrix (TrackPiece_GetEntryMatrix writes 12 floats)
    s32 v = *(s32*)(src + 0x2a0);
    TrackPiece_GetEntryMatrix(tmp, arg);
    SegmentRing_Append(p + 0xd8, v, tmp);
}

// 0x800C4530
// Constructor: base init, then sets vtable.
extern "C" u8* LineTrackPiece_Construct(u8* p, s32 a, void* params, s32 b) {
    TrackPiece_Construct(p, a, params, b);
    *(u8**)(p + 0x0) = gExWorldCurvedTileVtable;
    return p;
}

// 0x800C456C
// Deleting destructor: base dtor (TrackPiece_Delete) on p, then free if del > 0.
extern "C" u8* LineTrackPiece_Delete(u8* p, s32 del) {
    if (p) {
        TrackPiece_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800C52B4
// Constructor: base init (TrackRing_Construct), then sets vtable at +0xD4.
extern "C" u8* DistanceTrackRing_Construct(u8* p) {
    TrackRing_Construct(p);
    *(u8**)(p + 0xd4) = gExWorldCurvedTrackVtable;
    return p;
}

// 0x800C52F0
// Deleting destructor: base dtor (TrackRing_Delete) on p, then free if del > 0.
extern "C" u8* DistanceTrackRing_Delete(u8* p, s32 del) {
    if (p) {
        TrackRing_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800C5348
// Init: base init (TrackRing_Init), then sets float at +0xD8 to the default constant.
void DistanceTrackRing_Init(u8* p, u8* owner) {
    TrackRing_Init(p, owner);
    *(f32*)(p + 0xd8) = lbl_805FE3E0;
}

// 0x800C537C
// Init: base init (TrackRing_Clear), then sets float at +0xD8 to the default constant.
void DistanceTrackRing_Clear(u8* p) {
    TrackRing_Clear(p);
    *(f32*)(p + 0xd8) = lbl_805FE3E0;
}

// 0x800C5458
// Calls virtual slot 0xD0 on obj with v, then subtracts v from the float at +0xD8.
void DistanceTrackRing_OnPieceDropped(u8* p, u8* obj, f32 v) {
    u8* vt = *(u8**)obj;
    void (*vfn)(u8*, f32) = *(void (**)(u8*, f32))(vt + 0xd0);
    vfn(obj, v);
    *(f32*)(p + 0xd8) = *(f32*)(p + 0xd8) - v;
}

// 0x800C5E90
// Constructor: base init, sets float at +0x264, vtable, and clears flags at +0x268/+0x26C/+0x270.
u8* ExWorldTrackItem_Construct(u8* p, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(p, a, params, b);
    *(f32*)(p + 0x264) = lbl_805FE3F0;
    *(u8**)(p + 0x0)   = gExWorldTrackItemVtable;
    *(u8*)(p + 0x268)  = 0;
    *(s32*)(p + 0x26c) = 0;
    *(u8*)(p + 0x270)  = 0;
    return p;
}

// 0x800C5EE4
// Deleting destructor: base dtor on p, then free if del > 0.
u8* ExWorldTrackItem_Delete(u8* p, s32 del) {
    if (p) {
        GameEntity_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800C5F84
// Constructor: base init, sets vtable and the int at +0x268 to -1.
extern "C" u8* Stitching_Bug_Construct(u8* p, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(p, a, params, b);
    *(u8**)(p + 0x0)   = gStitchingBugVtable;
    *(s32*)(p + 0x268) = -1;
    return p;
}
