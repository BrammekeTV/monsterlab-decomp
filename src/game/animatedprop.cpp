#include <stddef.h>
#include <stdint.h>
#include "types.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
BOOL   ZoneIsLoaded(void* world, s32 zone);                          // 0x8012F408

f32    fn_8018BE30(void* obj, f32 a);                                // 0x8018BE30

void*  EntityHandle_Resolve(void* anim, s32 a);                               // 0x801B7198

s32    NodeRef_GetHandle(u8* a3);                                          // 0x801ED538

u8*    NodeRef_GetZoneObject(u32 a0);                                          // 0x801ED6E4

extern u8  gWorldState[];            // 0x803E6D00 (holds a pointer to the world block)

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C

void*  AnimSetGetClip(void* set, s32 index);                                                  // 0x801AC164

void   AnimActor_Update(u8* obj, f32 t);                                                            // 0x8018A948

void   AnimPlayerRestart(void* p);                                                                   // 0x8018C3D0

extern u8          gScriptCtx[];        // 0x803C4298 (+4: object with vtable)

extern f32         lbl_805FEA50;          // 1.0f

extern f32         lbl_805FEA54;          // 0.0f
}

typedef u8*  (*GetObjFn)(u8*);

typedef void (*ObjFn)(u8*);

typedef void (*ObjIntFn)(u8*, s32);

// Finds the animated prop (object type 0xF) whose handle matches `prop`, searching every loaded
// zone. Returns NULL when there is none.
static u8* FindAnimatedPropByProp(u32 prop) {
    u8* world = *(u8**)gWorldState;
    for (s32 zone = 0; zone <= *(s32*)(world + 0x4); zone++) {
        if (!ZoneIsLoaded(gWorldState, zone)) continue;
        u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        for (s32 i = 0; i < *(u8*)(res + 0xAC); i++) {
            u8* obj = *(u8**)(*(u8**)(res + 0xA8) + i * 4);
            if (*(s32*)(obj + 0x8) == 0xF) {
                s32 h = NodeRef_GetHandle(obj + 0x58);
                if (EntityHandle_Resolve(&h, 0) == (void*)(uintptr_t)prop) return obj;
            }
        }
    }
    return NULL;
}

// Blend step shared by the by-id and by-prop variants: reads the blend position from the prop's
// animation (virtual slot 0x10, then fn_8018BE30); at 1.0 the blend ends, otherwise the two
// influences are set to 2*t and 2*(1-t).
static void UpdateInfluenceBlend(u8* p) {
    if (*(u8**)(p + 0x78) == NULL) return;
    s32 h = NodeRef_GetHandle(p + 0x58);
    u8* anim = (u8*)EntityHandle_Resolve(&h, 0);
    void* obj = (*(void* (**)(void*))(*(u8**)anim + 0x10))(anim);
    f32 t = fn_8018BE30(obj, 0.0f);
    if (t == 1.0f) {
        *(u8*)(*(u8**)(p + 0x78) + 0x54) = 0;
        *(u8**)(p + 0x78) = NULL;
        *(f32*)(p + 0x44) = 1.0f;
        return;
    }
    *(f32*)(p + 0x44) = 2.0f * t;
    *(f32*)(*(u8**)(p + 0x78) + 0x44) = 2.0f * (1.0f - t);
}

extern "C" {
// 0x800E4E80
// Plays clip `clip` on the animation of the object at +0x58, flags the clip (+0xC |= 0x10000),
// resets the playing state and clears the link at +0x78.
void CIAnimatedProp_PlayClip(u8* obj, s32 clip) {
    u8* cam = *(u8**)(gScriptCtx + 4);
    (*(ObjFn*)(*(u8**)cam + 0x10))(cam);
    s32 handle = NodeRef_GetHandle(obj + 0x58);
    u8* anim = (u8*)EntityHandle_Resolve(&handle, 0);
    u8* c = (u8*)AnimSetGetClip(*(void**)(*(u8**)(anim + 0x9C) + 0x48), clip);
    *(u32*)(c + 0xC) |= 0x10000;
    (*(ObjIntFn*)(*(u8**)anim + 0x80))(anim, clip);
    u8* inst = (*(GetObjFn*)(*(u8**)anim + 0x10))(anim);
    AnimPlayerRestart(inst);
    AnimActor_Update(inst, lbl_805FEA54);
    u8* link = *(u8**)(obj + 0x78);
    if (link != NULL) {
        *(f32*)(link + 0x44) = lbl_805FEA50;
        *(u8*)(*(u8**)(obj + 0x78) + 0x54) = 0;
        *(u8**)(obj + 0x78) = NULL;
    }
    *(u8*)(obj + 0x54) = 1;
    *(f32*)(obj + 0x44) = lbl_805FEA50;
}

// 0x800E4F84
void CIAnimatedProp_StartInfluenceBlend(u8* arg0) {
    u8* world;
    s32 zi;
    s32 k;
    s32 off;
    u8* zone;
    u8* e;

    *(void**)(arg0 + 0x78) = NULL;
    for (zi = 0; zi <= *(s32*)(*(u8**)gWorldState + 0x4); zi++) {
        if (ZoneIsLoaded(gWorldState, zi) != 0) {
            world = *(u8**)gWorldState;
            zone = *(u8**)(world + 0x1A4) + zi * gZoneResourceSize;
            off = 0;
            for (k = 0; k < *(u8*)(zone + 0xAC); k++) {
                e = *(u8**)(*(u8**)(zone + 0xA8) + off);
                if (e != arg0 && *(u8*)(e + 0x54) != 0) {
                    *(void**)(arg0 + 0x78) = e;
                    *(f32*)(e + 0x44) = lbl_805FEA50;
                    *(f32*)(arg0 + 0x44) = lbl_805FEA54;
                }
                off += 4;
            }
        }
    }
}

// 0x800E5154
// Enables clip a1 on the animated prop whose handle is a0 (searched through the loaded zones).
void CIAnimatedPropEnableByProp(u32 /*0x31*/ a0, u32 /*0x2B*/ a1) {
    u8* p = FindAnimatedPropByProp(a0);
    CIAnimatedProp_PlayClip(p, (s32)a1);
}

// 0x800E5238
// Starts the influence blend on the animated prop with entity id a0.
void CIAnimatedPropStartInfluenceBlend(u32 /*0x17*/ a0) {
    CIAnimatedProp_StartInfluenceBlend(NodeRef_GetZoneObject(a0));
}

// 0x800E525C
// Starts the influence blend on the animated prop whose handle is a0.
void CIAnimatedPropStartInfluenceBlendByProp(u32 /*0x31*/ a0) {
    CIAnimatedProp_StartInfluenceBlend(FindAnimatedPropByProp(a0));
}

// 0x800E5338
// Per-frame influence blend update of the animated prop with entity id a0.
void CIAnimatedPropUpdateInfluenceBlend(u32 /*0x17*/ a0) {
    UpdateInfluenceBlend(NodeRef_GetZoneObject(a0));
}

// 0x800E53E0
// Per-frame influence blend update of the animated prop whose handle is a0.
void CIAnimatedPropUpdateInfluenceBlendByProp(u32 /*0x31*/ a0) {
    UpdateInfluenceBlend(FindAnimatedPropByProp(a0));
}
}

extern "C" {
extern u8 lbl_803C70E0[];  // 0x803C70E0 (3-float record)
}

extern "C" {
// 0x800E5530
void fn_800E5530(void) {
    *(f32*)(lbl_803C70E0 + 0x0) = lbl_805FEA54;
    *(f32*)(lbl_803C70E0 + 0x4) = lbl_805FEA50;
    *(f32*)(lbl_803C70E0 + 0x8) = lbl_805FEA54;
}
}
