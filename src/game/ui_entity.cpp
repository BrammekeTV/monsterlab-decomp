#include "types.h"
#include "revolution.h"
#include <math.h>
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

s32         UIEntity_SwapEntity(void* obj, void* data);            // 0x801A3010

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)
}

typedef void (*VFnIF)(void*, s32, f32);

extern "C" {
u8*    fn_8018C8E4(void);                                       // 0x8018C8E4

void*  UIEngineAlloc(s32 size, const char* file, void* tag, s32 line); // 0x8018D428 (alloc)

void   UIElement_InitBase(void* obj);                                  // 0x8019B2F4 (UI element base init)

s32 UIElement_Update(u8* arg0, f32 farg0);                           // 0x8019B6CC (UI element base update)

void*  EntityHandle_Resolve(void* anim, s32 a);                          // 0x801B7198

void   EntityHandle_Pack(u8* anim, u8* a);                          // 0x801B72A0

extern const char gStrUIEntityCpp[];   // 0x80382F80 ("UIEntity.cpp")

extern const char lbl_80382F90[];   // 0x80382F90 (log message)

extern u8 gUIEntityVtable[];           // 0x803830B4 (vtable)

extern s32 lbl_805F9478;            // 0x805F9478
}

typedef void (*VFn)(void*);

typedef u8* (*VFnP)(void*);

extern "C" {
void   CameraSetMatrix(void* camera, const f32 mtx[3][4]);   // 0x801D6814

void   ShadowDepthTest_Enable(void);                                    // 0x80154294

void   View_PushCamera(void*);                                   // 0x8016FB20

void   CameraStack_Pop(void*);                                   // 0x80170044

s32    Skeleton_FindBoneByHash(u8* p, s32 key);                          // 0x8018BDE0

s32    UIRenderModule_BeginFrame(void* gx);                                // 0x8019600C

extern u8 gCamera[];           // 0x8047C640 (camera)

struct View;

extern "C" View* gMainView;             // 0x805FB75C

extern void* gUiRenderModule;          // 0x805FB658 (global render object)

void Quat_GetMatrixAxis(f32* out, u8* quat);                          // 0x801455E0

void fn_80146180(void* quat, const Vec3* axis, f32 angle);     // 0x80146180 (rotate quat about axis)

void QuatGetForward(Vec3* out, const Quat* q);                 // 0x801454CC

extern const char gUIStrEntityRootBoneNotFound[];   // 0x80383050 ("UIEntity : unable to locate root bone position ...")

extern const char gUIStrEntityOffsetBoneNotFound[];   // 0x80383084 ("UIEntity : unable to locate offset bone ...")
}

typedef u8* (*GetModelFn)(u8* self);

extern "C" {
void UIFree(void* p);                                      // 0x8018D4CC (free)

s32 UIEntity_SetBone(void* obj, u32 arg1);  // 0x801A30C0

s32 UIEntity_UpdateBones(u8* arg0);  // 0x801A31BC
}

// Element lookup using the log strings at gUIStringBlock +0x40 / +0x238.
static u8* FindElementA(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UILogDebugf(gUIStringBlock + 0x238, FormatHashString(hash));
        return NULL;
    }
    return el;
}

extern "C" {
// 0x80191874
// Sets the entity shown by a UIEntity element (type 2, subtype 1).
void UIEntity_SetEntity(u32 a0, BOOL a1) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 2) {
        UIDebugLog(gUIStringBlock + 0x3D0, FormatHashString(a0));
        return;
    }
    if (*(s32*)(el + 0x13C) != 1) {
        UIDebugLog(gUIStringBlock + 0x400, FormatHashString(a0));
        return;
    }
    UIEntity_SwapEntity(el, (void*)(uintptr_t)a1);
}

// 0x80191968
// Sets the offset bone of a UIEntity element (type 2, subtype 1).
void UIEntity_SetOffsetBone(u32 a0, u32 a1) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 2) {
        UIDebugLog(gUIStringBlock + 0x3D0, FormatHashString(a0));
        return;
    }
    if (*(s32*)(el + 0x13C) != 1) {
        UIDebugLog(gUIStringBlock + 0x400, FormatHashString(a0));
        return;
    }
    UIEntity_SetBone(el, a1);
}

// 0x801A2DDC
// UIEntity constructor: flag 1 at +0x13C, anim handle at +0x140 initialised to 0.
void* UIEntity_Create(void) {
    u8* o = (u8*)UIEngineAlloc(0x148, gStrUIEntityCpp, &lbl_805F9478, 0x24);
    if (o != NULL) {
        *(void**)(o + 0x138) = gUIEntityVtable;
    }
    UIElement_InitBase(o);
    *(s32*)(o + 0x60) = 2;
    *(s32*)(o + 0x13C) = 1;
    EntityHandle_Pack((u8*)(o + 0x140), 0);
    *(s32*)(o + 0x144) = 0;
    return o;
}

// 0x801A2E60
// Frees the pointer passed in (r3) and returns 0.
s32 UIEntity_Destroy(u8* arg0) {
    UIFree(arg0);
    return 0;
}

// 0x801A2E94
// UIEntity update: if the anim handle is empty, logs (when flag 2 is set) and returns;
// otherwise base update, copies the scale (+0x74..+0x7C) into the anim, runs its slot 0x20
// virtual and notifies UIEntity_UpdateBones when the global byte is set. Returns 0.
s32 UIEntity_Update(u8* arg0, f32 farg0) {
    if (EntityHandle_Resolve(arg0 + 0x140, 0) == NULL) {
        if (*(u32*)(arg0 + 0x64) & 2) {
            UILogDebugf(lbl_80382F90);
        }
        return 0;
    }
    UIElement_Update(arg0, farg0);
    u8* a = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
    *(f32*)(a + 0x8)  = *(f32*)(arg0 + 0x74);
    *(f32*)(a + 0xC)  = *(f32*)(arg0 + 0x78);
    *(f32*)(a + 0x10) = *(f32*)(arg0 + 0x7C);
    void* anim = EntityHandle_Resolve(arg0 + 0x140, 0);
    (*(VFnIF*)(*(u8**)anim + 0x20))(anim, 0, farg0);
    if (*fn_8018C8E4() != 0) {
        UIEntity_UpdateBones(arg0);
    }
    return 0;
}

// 0x801A2F78
// If the element has a child at +0x140: draws it into the main view with the screen-set camera and
// calls its first-vtable slot 0x34. Returns 0.
s32 UIEntity_Draw(u8* arg0) {
    if (EntityHandle_Resolve(arg0 + 0x140, 0) != NULL) {
        View_PushCamera(gMainView);
        ShadowDepthTest_Enable();
        *(s32*)((u8*)gMainView + 0x188) = 1;
        CameraSetMatrix(gCamera, (const f32(*)[4])((u8*)gScreenSets + 0x3C));
        void* child = EntityHandle_Resolve(arg0 + 0x140, 0);
        (*(VFn*)(*(u8**)child + 0x34))(child);
        CameraStack_Pop(gMainView);
        UIRenderModule_BeginFrame(gUiRenderModule);
    }
    return 0;
}

// 0x801A30C0
// Selects the bone/anchor hash at +0x144 on the child's model: resolves it with Skeleton_FindBoneByHash and
// logs + returns -1 when the child, its model or the hash is missing. Returns 0 on success.
s32 UIEntity_SetBone(void* obj, u32 arg1) {
    u8* arg0 = (u8*)obj;
    *(s32*)(arg0 + 0x144) = 0;
    void* child = EntityHandle_Resolve(arg0 + 0x140, 0);
    if (child == NULL) {
        UILogDebugf(gStrUIEntityCpp + 0x48);
    } else if ((*(VFnP*)(*(u8**)child + 0x10))(child) == NULL) {
        UIDebugLog(gStrUIEntityCpp + 0x88);
        return -1;
    }
    child = EntityHandle_Resolve(arg0 + 0x140, 0);
    u8* model = (*(VFnP*)(*(u8**)child + 0x10))(child);
    if (Skeleton_FindBoneByHash(model, (s32)arg1) <= -1) {
        UIDebugLog(gStrUIEntityCpp + 0xAC, FormatHashString(arg1));
        return -1;
    }
    *(u32*)(arg0 + 0x144) = arg1;
    return 0;
}

// 0x801A31BC
// UIEntity: places the anim's root node. Reads the base orientation/origin/matrix from the
// screen-set data (gScreenSets +0x20..+0x68), optionally subtracts the offset-bone displacement
// (bone index at +0x144), rotates the quat by the entity's three angles (+0x90..+0x98), and writes
// the resulting position and quat into the anim's node, flagging both as dirty. Returns 0.
s32 UIEntity_UpdateBones(u8* arg0) {
    f32 off[3];      // sp50: offset-bone displacement
    f32 scl[3];      // sp5C: entity scale (+0x68..+0x70)
    f32 quat[4];     // sp68
    f32 origin[3];   // sp78
    f32 m[12];       // spD0: 3x3 matrix rows (+ 3 unused floats)
    u8* base = *(u8**)&gScreenSets;
    u8* h;
    u8* node;

    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 0.0f;
    quat[0] = *(f32*)(base + 0x2C);
    quat[1] = *(f32*)(base + 0x30);
    quat[2] = *(f32*)(base + 0x34);
    quat[3] = *(f32*)(base + 0x38);
    origin[0] = *(f32*)(base + 0x20);
    origin[1] = *(f32*)(base + 0x24);
    origin[2] = *(f32*)(base + 0x28);
    for (s32 i = 0; i < 12; i++) m[i] = *(f32*)(base + 0x3C + i * 4);

    if (*(s32*)(arg0 + 0x144) != 0 &&
        (h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0),
         (*(GetModelFn*)(*(u8**)h + 0x10))(h) != NULL)) {
        h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
        u8* rootBones = *(u8**)(*(u8**)(*(GetModelFn*)(*(u8**)h + 0x10))(h) + 4);
        u8* r29 = rootBones + 0x24;
        if (r29 == NULL) {
            UILogDebugf(gUIStrEntityRootBoneNotFound);
            *(s32*)(arg0 + 0x144) = 0;
        } else {
            h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
            s32 idx = Skeleton_FindBoneByHash((*(GetModelFn*)(*(u8**)h + 0x10))(h), *(s32*)(arg0 + 0x144));
            if (idx <= -1) {
                UILogDebugf(gUIStrEntityOffsetBoneNotFound);
                *(s32*)(arg0 + 0x144) = 0;
            } else {
                h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
                u8* bones = *(u8**)(*(u8**)(*(GetModelFn*)(*(u8**)h + 0x10))(h) + 4);
                u8* r5 = bones + idx * 0x30 + 0x24;
                if (r5 == NULL) {
                    UILogDebugf(gUIStrEntityRootBoneNotFound);
                    *(s32*)(arg0 + 0x144) = 0;
                } else {
                    off[0] = *(f32*)(r5 + 0x0);
                    off[1] = *(f32*)(r5 + 0x4);
                    off[2] = *(f32*)(r5 + 0x8);
                    u8* t = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
                    off[0] = off[0] * *(f32*)(t + 0x8) - *(f32*)(r29 + 0x0);
                    off[1] = off[1] * *(f32*)(t + 0xC) - *(f32*)(r29 + 0x4);
                    off[2] = off[2] * *(f32*)(t + 0x10) - *(f32*)(r29 + 0x8);
                }
            }
        }
    } else {
        *(s32*)(arg0 + 0x144) = 0;
    }

    f32 k = 0.63661975f;
    f32 angX = k * *(f32*)(arg0 + 0x90);
    f32 angY = 2.0f + k * *(f32*)(arg0 + 0x94);
    f32 angZ = k * (-1.0f * *(f32*)(arg0 + 0x98));
    scl[0] = *(f32*)(arg0 + 0x68);
    scl[1] = *(f32*)(arg0 + 0x6C);
    scl[2] = *(f32*)(arg0 + 0x70);

    Vec3 axC;
    Vec3 fwd;
    Quat_GetMatrixAxis((f32*)&axC, (u8*)quat);
    QuatGetForward(&fwd, (const Quat*)quat);
    Vec3 axY = QuatGetAxisY((const Quat*)quat);
    fn_80146180(quat, &axY, angZ);
    fn_80146180(quat, &axC, angY);
    fn_80146180(quat, &fwd, angX);

    f32 a0 = m[0] * scl[0], a1 = m[1] * scl[0], a2 = m[2] * scl[0];
    f32 b0 = m[3] * scl[1], b1 = m[4] * scl[1], b2 = m[5] * scl[1];
    f32 c0 = m[6] * scl[2], c1 = m[7] * scl[2], c2 = m[8] * scl[2];
    f32 px = (b0 + a0 + c0 + origin[0]) - off[0];
    f32 py = (b1 + a1 + c1 + origin[1]) - off[1];
    f32 pz = (b2 + a2 + c2 + origin[2]) - off[2];

    h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
    node = *(u8**)(h + 4);
    *(f32*)(node + 0x0) = px;
    *(f32*)(node + 0x4) = py;
    *(f32*)(node + 0x8) = pz;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x10000000;

    h = (u8*)EntityHandle_Resolve(arg0 + 0x140, 0);
    node = *(u8**)(h + 4);
    *(f32*)(node + 0xC) = quat[0];
    *(f32*)(node + 0x10) = quat[1];
    *(f32*)(node + 0x14) = quat[2];
    *(f32*)(node + 0x18) = quat[3];
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(h + 4) + 0x20) |= 0x10000000;
    return 0;
}
}

extern "C" {
u8*    fn_801B70F8(u8* a3, s32 a4);                          // 0x801B70F8
}

extern "C" {
// 0x801A3010
// Swaps the child at +0x140: releases the old one (slot 0x3C, flag cleared via fn_801B70F8), then
// readies the new one (slot 0x38, fn_801B70F8 with 1) and stores it. Returns 0.
s32 UIEntity_SwapEntity(void* obj, void* data) {
    u8* arg0 = (u8*)obj;
    u8* arg1 = (u8*)data;
    if (EntityHandle_Resolve(arg0 + 0x140, 0) != NULL) {
        void* old = EntityHandle_Resolve(arg0 + 0x140, 0);
        (*(VFn*)(*(u8**)old + 0x3C))(old);
        fn_801B70F8((u8*)EntityHandle_Resolve(arg0 + 0x140, 0), 0);
    }
    if (arg1 != NULL) {
        (*(VFn*)(*(u8**)arg1 + 0x38))(arg1);
        fn_801B70F8(arg1, 1);
    }
    EntityHandle_Pack((u8*)(arg0 + 0x140), (u8*)arg1);
    return 0;
}
}

extern u8 lbl_805FB650[];

// 0x8018C8E4
extern "C" u8* fn_8018C8E4(void) {
    return *(u8**)lbl_805FB650;
}

// 0x801B70F8
// Sets the flag 0x80 in the word at +0x2C of the object at +0x4 when a4 is not 0, clears it otherwise. Returns
// that object.
extern "C" u8* fn_801B70F8(u8* a3, s32 a4) {
    u8* obj = *(u8**)(a3 + 0x4);
    u32 flags = *(u32*)(obj + 0x2C);
    if (a4 != 0) {
        flags |= 0x80u;
    } else {
        flags &= ~0x80u;
    }
    *(u32*)(obj + 0x2C) = flags;
    return obj;
}

// 0x8018C8EC
extern "C" void fn_8018C8EC(s32 a3) {
    *(s32*)lbl_805FB650 = a3;
}
