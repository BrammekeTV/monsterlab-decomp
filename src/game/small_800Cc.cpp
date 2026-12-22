// Small functions in 0x800C8E54-0x800CD67C: vector helpers, object ctors/dtors,
// ring-buffer count, reticle quality tier, tagged-slot checks.
#include "types.h"
#include <math.h>

// The header declares the script callbacks with C linkage so the definition below matches.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  operator_delete(void* p);                                   // 0x801D426C
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);             // 0x800690D4 (base ctor)
void  TrackPieceGroups_Construct(u8* p);                                         // 0x800C20FC (base ctor, sets vtable at +0xC)
void  TrackPieceGroups_Free(u8* p);                                         // 0x800C2388 (base cleanup)
u8*   GameEntity_Delete(u8* p, s32 del);                                // 0x80062CE0 (deleting dtor)
u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                                // 0x801F94EC (deleting dtor)
u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                // 0x801F6238 (deleting dtor)
u8*   MotionRecognizers_GetList(void);                                          // 0x801B3308
void  PtrArray_Remove(u8* p, u8* key);                                // 0x801B3378
void  Stitching_Tile_CollectGuides(u8* p);                                         // 0x800C954C
void  Stitching_Item_AssignTile(u8* item, u8* base);                            // 0x800C72B4
void  Stitching_Item_ReturnToPool(u8* item, u8* other);                           // 0x800C72C4
void  Stitching_Reticle_Reset(u8* p);                                         // 0x800CC29C
void  KPADSetPosParam(s32 a, f32 b, f32 c);                           // 0x8027D270
}

// Vtables and globals.
extern u8  gStapleVtable[];       // 0x8035F55C (vtable)
extern u8  gStaplerReticleVtable[];       // 0x8035F46C (vtable)
extern u8  gStitchingTileSetPoolVtable[];       // 0x8035F76C (vtable)
extern u32 lbl_8035F640[];       // 0x8035F640 (7 pairs of u32 tags)
extern u32 lbl_805F8C70;         // 0x805F8C70 (tag)
extern u32 lbl_805F8C80[];       // 0x805F8C80 (two tags: [0] at 805F8C80, [1] at 805F8C84)
extern f32 lbl_805FE4B8;         // 0x805FE4B8 (float constant)
extern f32 lbl_805FE510;         // 0x805FE510 (float constant)
extern f32 lbl_805FE514;         // 0x805FE514 (float constant)
extern f32 lbl_805FE51C;         // 0x805FE51C (quality threshold)
extern f32 lbl_805FE520;         // 0x805FE520 (quality threshold)
extern f32 lbl_805FE524;         // 0x805FE524 (quality threshold)

extern "C" {

// 0x800C8E54
// Stores a and b into the object's two fields (+0x5AC, +0x398) after calling its virtual slot 0xBC, then runs Stitching_Tile_CollectGuides.
void Stitching_Tile_Setup(u8* p, s32 a, s32 b) {
    typedef void (*VFn)(u8*);
    (*(VFn*)(*(u8**)p + 0xbc))(p);
    *(s32*)(p + 0x5ac) = a;
    *(s32*)(p + 0x398) = b;
    Stitching_Tile_CollectGuides(p);
}

// 0x800C94B0
// Adds item to the first free slot of the 50-entry table at +0x39C, then calls Stitching_Item_AssignTile(item, p).
void Stitching_Tile_AddItem(u8* p, u8* item) {
    if (item == 0) return;
    void** slots = (void**)(p + 0x39c);
    for (s32 i = 0; i < 50; ++i) {
        if (slots[i] == 0) {
            slots[i] = item;
            return Stitching_Item_AssignTile(item, p);
        }
    }
}

// 0x800C9500
// Removes item from the 50-entry table at +0x39C (clears its slot), then calls Stitching_Item_ReturnToPool(item, item).
void Stitching_Tile_RemoveItem(u8* p, u8* item) {
    if (item == 0) return;
    void** slots = (void**)(p + 0x39c);
    for (s32 i = 0; i < 50; ++i) {
        if (slots[i] == item) {
            slots[i] = 0;
            return Stitching_Item_ReturnToPool(item, item);
        }
    }
}

// 0x800C98A8
// Ring-buffer count: with head at +0xB00 and tail at +0xB04 (size at +0xB08), returns the number of
// entries from tail to head inclusive, or 0 if either index is negative.
s32 Stitching_PathRing_Count(u8* p) {
    s32 a = *(s32*)(p + 0xb00);
    if (a < 0) return 0;
    s32 b = *(s32*)(p + 0xb04);
    if (b < 0) return 0;
    if (b < a) b += *(s32*)(p + 0xb08);
    return b - a + 1;
}

// 0x800CA938
// Vec3 add: out = a + b. Also sets the int at +0xC to 0 and the flag byte at +0x10 to 0.
void StitchingVec_Add(u8* out, u8* a, u8* b) {
    f32 x = *(f32*)(a + 0x0) + *(f32*)(b + 0x0);
    f32 y = *(f32*)(a + 0x4) + *(f32*)(b + 0x4);
    f32 z = *(f32*)(a + 0x8) + *(f32*)(b + 0x8);
    *(s32*)(out + 0xc) = 0;
    *(u8*)(out + 0x10) = 0;
    *(f32*)(out + 0x0) = x;
    *(f32*)(out + 0x4) = y;
    *(f32*)(out + 0x8) = z;
}

// 0x800CA9B0
// Vec3 divide: out = v / *div. Sets the int at +0xC to 3 and the flag byte at +0x10 to 0.
void StitchingVec_Div(u8* out, u8* v, u8* div) {
    f32 d = *(f32*)div;
    f32 x = *(f32*)(v + 0x0) / d;
    f32 y = *(f32*)(v + 0x4) / d;
    f32 z = *(f32*)(v + 0x8) / d;
    *(s32*)(out + 0xc) = 3;
    *(u8*)(out + 0x10) = 0;
    *(f32*)(out + 0x0) = x;
    *(f32*)(out + 0x4) = y;
    *(f32*)(out + 0x8) = z;
}

// 0x800CAA00
// Vec3 length. Returns lbl_805FE4B8 when the squared length is <= that constant, else sqrt(x*x+y*y+z*z).
f32 StitchingVec_Length(u8* v) {
    f32 x = *(f32*)(v + 0x0);
    f32 y = *(f32*)(v + 0x4);
    f32 z = *(f32*)(v + 0x8);
    f32 sq = (x * x + y * y) + z * z;
    if (sq <= lbl_805FE4B8) return lbl_805FE4B8;
    return sqrtf(sq);
}

// 0x800CAA70
// Vec3 subtract: out = a - b. Also sets the int at +0xC to 0 and the flag byte at +0x10 to 0.
void StitchingVec_Sub(u8* out, u8* a, u8* b) {
    f32 x = *(f32*)(a + 0x0) - *(f32*)(b + 0x0);
    f32 y = *(f32*)(a + 0x4) - *(f32*)(b + 0x4);
    f32 z = *(f32*)(a + 0x8) - *(f32*)(b + 0x8);
    *(s32*)(out + 0xc) = 0;
    *(u8*)(out + 0x10) = 0;
    *(f32*)(out + 0x0) = x;
    *(f32*)(out + 0x4) = y;
    *(f32*)(out + 0x8) = z;
}

// 0x800CC108
// Constructor: base init (Entity_Prop_Construct), vtable at +0x0, clears the flag byte at +0x264 and three floats at +0x268.
void* Staple_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    f32 zero = lbl_805FE510;
    *(void**)(p + 0x0) = (void*)gStapleVtable;
    *(u8*)(p + 0x264) = 0;
    *(f32*)(p + 0x268) = zero;
    *(f32*)(p + 0x26c) = zero;
    *(f32*)(p + 0x270) = zero;
    return p;
}

// 0x800CC168
// Deleting destructor: on a non-null p, runs GameEntity_Delete(p, 0), then frees p when del > 0. Returns p.
u8* Staple_Delete(u8* p, s32 del) {
    if (p) {
        GameEntity_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800CC1C8
// Constructor: base init (Entity_Prop_Construct), vtable at +0x0, clears +0x264..+0x26C, sets the floats at +0x278 and +0x280..+0x288 to the zero constant, clears two flag bytes at +0x27C/+0x27D.
void* Stitching_Reticle_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    f32 zero = lbl_805FE510;
    *(s32*)(p + 0x264) = 0;
    *(void**)(p + 0x0) = (void*)gStaplerReticleVtable;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26c) = 0;
    *(f32*)(p + 0x278) = zero;
    *(u8*)(p + 0x27c) = 0;
    *(u8*)(p + 0x27d) = 0;
    *(f32*)(p + 0x280) = zero;
    *(f32*)(p + 0x284) = zero;
    *(f32*)(p + 0x288) = zero;
    return p;
}

// 0x800CC23C
// Deleting destructor: on a non-null p, runs GameEntity_Delete(p, 0), then frees p when del > 0. Returns p.
u8* Stitching_Reticle_Delete(u8* p, s32 del) {
    if (p) {
        GameEntity_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800CC680
// Maps the reticle's last staple value (float at +0x278) to a quality tier: 0 if it is >= the first threshold,
// 1 and 2 for the next two thresholds, 3 above the zero constant, otherwise 4. Returns 0 for a null object.
s32 Stitching_Reticle_GetLastStapleQuality(void* a0) {
    u8* p = (u8*)a0;
    if (p == 0) return 0;
    f32 q = *(f32*)(p + 0x278);
    if (q >= lbl_805FE51C) return 0;
    if (q >= lbl_805FE520) return 1;
    if (q >= lbl_805FE524) return 2;
    if (!(q <= lbl_805FE510)) return 3;
    return 4;
}

// 0x800CC7D4
// Deleting destructor: on a non-null p, destroys the members at +0x334 (DirectionalSpikeRecognizer_Delete) and +0x278 (ScreenspacePositionDetector_Delete),
// runs the base dtor GameEntity_Delete(p, 0), then frees p when del > 0. Returns p.
u8* Stitching_Aim_Delete(u8* p, s32 del) {
    if (p) {
        DirectionalSpikeRecognizer_Delete(p + 0x334, -1);
        ScreenspacePositionDetector_Delete(p + 0x278, -1);
        GameEntity_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800CCA88
// Cleanup: frees the object at +0x274 (Stitching_Reticle_Reset) and clears the pointer, then resets the two
// lists at +0x278 and +0x334 through PtrArray_Remove and runs KPADSetPosParam(0, lbl_805FE510, lbl_805FE514).
void Stitching_Aim_Shutdown(u8* p) {
    if (*(u8**)(p + 0x274) != 0) {
        Stitching_Reticle_Reset(*(u8**)(p + 0x274));
        *(s32*)(p + 0x274) = 0;
    }
    u8* h = MotionRecognizers_GetList();
    PtrArray_Remove(h, p + 0x278);
    h = MotionRecognizers_GetList();
    PtrArray_Remove(h, p + 0x334);
    KPADSetPosParam(0, lbl_805FE510, lbl_805FE514);
}

// 0x800CD43C
// Constructor: base init (TrackPieceGroups_Construct), vtable at +0xC, clears +0x10, +0x18, +0x1C and sets +0x20 to -1.
u8* Stitching_TileGroups_Construct(u8* p) {
    TrackPieceGroups_Construct(p);
    *(void**)(p + 0xc) = (void*)gStitchingTileSetPoolVtable;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1c) = 0;
    *(s32*)(p + 0x20) = -1;
    return p;
}

// 0x800CD4B4
// Cleanup: base cleanup TrackPieceGroups_Free, then clears the int at +0x10.
void Stitching_TileGroups_Free(u8* p) {
    TrackPieceGroups_Free(p);
    *(s32*)(p + 0x10) = 0;
}

// 0x800CD4E8
// Returns 1 if the global tag lbl_805F8C70 equals the tag at +8 of the object at +0x9C (0 if that pointer is null), else 0.
s32 fn_800CD4E8(u8* p) {
    u8* sub = *(u8**)(p + 0x9c);
    u32 tag = 0;
    if (sub != 0) tag = *(u32*)(sub + 0x8);
    if (lbl_805F8C70 == tag) return 1;
    return 0;
}

// 0x800CD51C
// Returns 1 if the object's tag at +0x9C -> +8 matches either entry of any of the 7 pairs in lbl_8035F640, else 0.
s32 fn_800CD51C(u8* p) {
    u32* tbl = lbl_8035F640;
    for (s32 i = 0; i < 7; ++i) {
        u8* sub = *(u8**)(p + 0x9c);
        u32 tag = 0;
        if (sub != 0) tag = *(u32*)(sub + 0x8);
        if (tbl[0] == tag) return 1;
        sub = *(u8**)(p + 0x9c);
        tag = 0;
        if (sub != 0) tag = *(u32*)(sub + 0x8);
        if (tbl[1] == tag) return 1;
        tbl += 2;
    }
    return 0;
}

// 0x800CD67C
// Returns 1 if the object's tag at +0x9C -> +8 matches lbl_805F8C80 or lbl_805F8C84, else 0.
s32 fn_800CD67C(u8* p) {
    u8* sub = *(u8**)(p + 0x9c);
    u32 tag = 0;
    if (sub != 0) tag = *(u32*)(sub + 0x8);
    if (lbl_805F8C80[0] == tag) return 1;
    sub = *(u8**)(p + 0x9c);
    tag = 0;
    if (sub != 0) tag = *(u32*)(sub + 0x8);
    if (lbl_805F8C80[1] == tag) return 1;
    return 0;
}

}  // extern "C"
