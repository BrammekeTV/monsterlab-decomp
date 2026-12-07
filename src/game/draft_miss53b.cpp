// Miscellaneous game-object constructors, state updaters and helpers (0x8008xxxx-0x800Axxxx).
// Verified against the asm with tools/dump.sh.
#include "types.h"

extern "C++" u8    gScriptCtx[];             // object table (+0x38 used)

extern "C++" u8    lbl_8035CBA8[];             // vtable
extern "C++" u8    lbl_8035CCA0[];             // vtable
extern "C++" u8    lbl_8035CDE8[];             // vtable

// ExWorldTrackItem_Construct is defined in small_800C.cpp with C++ linkage, so it is declared outside extern "C".
u8*   ExWorldTrackItem_Construct(u8* p, s32 a, void* params, s32 b);            // 0x800C5E90 (base ctor)

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);            // 0x800690D4 (base ctor)

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                                 // 0x801F61AC
u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                // 0x801F9544

}

extern "C" {

// 0x8009C2C8
void* AstralAvatar_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)p = lbl_8035CBA8;
    *(s32*)(p + 0x264) = 0;
    ScreenspacePositionDetector_Construct(p + 0x268, *(s32*)(gScriptCtx + 0x38));
    SpikeRecognizer_Construct(p + 0x324, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(p + 0x3E8) = 0.0f;
    *(f32*)(p + 0x3EC) = 0.0f;
    *(u8*)(p + 0x3F0) = 0;
    *(f32*)(p + 0x3F4) = 1.0f;
    *(s32*)(p + 0x3F8) = 0;
    *(s32*)(p + 0x3FC) = 0;
    *(s32*)(p + 0x400) = 0;
    u8* src = *(u8**)(p + 0x4);
    *(f32*)(p + 0x3D8) = *(f32*)(src + 0xC);
    *(f32*)(p + 0x3DC) = *(f32*)(src + 0x10);
    *(f32*)(p + 0x3E0) = *(f32*)(src + 0x14);
    *(f32*)(p + 0x3E4) = *(f32*)(src + 0x18);
    return obj;
}

// 0x8009D834
void* AstralObstacle_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    ExWorldTrackItem_Construct(p, a, params, b);
    *(void**)p = lbl_8035CCA0;
    *(f32*)(p + 0x274) = 0.0f;
    *(u8*)(p + 0x278) = 0;
    return obj;
}

// 0x8009E164
void* AstralPickUp_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    ExWorldTrackItem_Construct(p, a, params, b);
    *(void**)p = lbl_8035CDE8;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 12.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(s32*)(p + 0x29C) = -1;
    return obj;
}

}  // extern "C"
