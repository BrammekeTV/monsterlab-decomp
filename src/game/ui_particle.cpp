#include "types.h"
#include <string.h>
#include <math.h>
#include "engine/math.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0

void        ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                                     // 0x801C83AC

extern u8  gParticleEffectMgr[];          // 0x8047C760 (effect manager)

typedef void* (*SpawnFn)(void*, u32, const f32*, void*);

typedef s32 (*VFn)(u8*, s32);
}

typedef void (*VCallFn)(void*, s32);

extern "C" {
void* UIEngineAlloc(s32 size, const char* file, void* tag, s32 line);

void UIElement_InitBase(void* obj);

extern const char gStrUIParticleEffectCpp[];  // 0x803836A8 ("UIParticleEffect.cpp")

extern const char gUIStrParticleAllocFailed[];  // 0x803836C0 (allocation failed message)

extern u8 gUIParticleEffectVtable[];          // 0x803836EC (UIParticleEffect vtable)

extern u8 lbl_805F94D0[];          // 0x805F94D0 (alloc tag)
}

extern "C++" void* gUIActiveCamera;    // 0x805FB680 (active camera)

extern "C++" s32   gScreenWidth;    // viewport width

extern "C++" s32   gScreenHeight;   // viewport height

extern "C" {
void  fn_8016E304(void* cam);                                 // 0x8016E304

void  Quat_GetMatrixAxis(f32* out, u8* quat);                        // 0x801455E0

void  QuatGetForward(Vec3* out, const Quat* q);               // 0x801454CC

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);   // 0x80146180

s32   Mtx3ToAngles(f32* mat, f32* out);                        // 0x801449A4 (3x3 matrix to euler angles)
}

typedef f32* (*VFnMat)(void*);

extern "C" {
void  fn_801C7E0C(u8* p, s32 del);                                              // 0x801C7E0C

u32   StringHash(const char* s);                                // 0x801EB704

void UIFree(void* p);                                        // 0x8018D4CC

void operator_delete(void* p);                                   // 0x801D426C

extern f32 lbl_805FFA38;

s32   UIElement_Update(u8* p, f32 dt);

void  ParticleEmitter_SetAngles(u8* e, f32* v);
}

typedef s32 (*VFnII)(u8*, s32);

extern "C" {
void UIParticleEffect_SetVisible(u8* p, s32 on);  // 0x801A8654

void UIParticleEffect_FindActive(u8* arg0);  // 0x801A904C

s32 UIParticleEffect_Unproject(u8* e, f32* pos, f32* out);  // 0x801A9174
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
// 0x80191A6C
// Activates/deactivates a UIParticleEffect element (type 2, subtype 3); active if a1 > 0.
void UIParticleEffect_SetActive(u32 a0, u32 /*0x06*/ a1) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 2) {
        UIDebugLog(gUIStringBlock + 0x3D0, FormatHashString(a0));
        return;
    }
    if (*(s32*)(el + 0x13C) != 3) {
        UIDebugLog(gUIStringBlock + 0x460, FormatHashString(a0));
        return;
    }
    UIParticleEffect_SetVisible(el, (s32)a1 > 0);
}

// 0x801A84F8
// Allocates and initializes a UIParticleEffect object; returns NULL on allocation failure.
u8* UIParticleEffect_Create(void) {
    u8* p = (u8*)UIEngineAlloc(0x18C, gStrUIParticleEffectCpp, lbl_805F94D0, 0x2C);
    if (p == NULL) {
        UIDebugLog(gUIStrParticleAllocFailed);
        return NULL;
    }
    *(void**)(p + 0x138) = gUIParticleEffectVtable;
    UIElement_InitBase(p);
    *(s32*)(p + 0x60) = 2;
    *(s32*)(p + 0x13C) = 3;
    *(s32*)(p + 0x140) = -1;
    *(s32*)(p + 0x178) = 0;
    (*(VCallFn*)(*(u8**)(p + 0x138) + 0x2C))(p, 0x20000);
    *(s32*)(p + 0x144) = 0;
    *(u8*)(p + 0x188) = 1;
    return p;
}

// 0x801A85C0
// Clears the per-item back pointer (+0x74) of every entry in the list at +0x178, frees the list
// through ParticleEffectMgr_ReleaseGroup, then calls UIFree on the object itself.
s32 UIParticleEffect_Destroy(u8* arg0) {
    UIParticleEffect_FindActive(arg0);
    if (*(u8**)(arg0 + 0x178) != NULL) {
        for (s32 i = 0; i < *(s32*)(*(u8**)(arg0 + 0x178) + 0xC); i++) {
            u8* item = *(u8**)(*(u8**)(arg0 + 0x178) + i * 4 + 0x14);
            if (item != NULL) {
                *(s32*)(item + 0x74) = 0;
            }
        }
    }
    ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
    *(void**)(arg0 + 0x178) = NULL;
    UIFree(arg0);
    return 0;
}

// 0x801A8654
// Shows/hides the graphic: on first show spawns the effect item, then toggles the visible flag on every part.
void UIParticleEffect_SetVisible(u8* p, s32 on) {
    f32 pos[3];
    f32 out[3];
    f32 args[4];

    *(u8*)(p + 0x188) = (u8)on;
    if (on != 0 && *(s32*)(p + 0x178) == 0) {
        UIParticleEffect_Unproject(p, pos, out);
        args[0] = pos[0];
        args[1] = pos[1];
        args[2] = pos[2];
        args[3] = 0.0f;
        ((SpawnFn)SpawnEffectAt)(gParticleEffectMgr, *(u32*)(p + 0x140), args, p + 0x178);
        u8* item = *(u8**)(p + 0x178);
        if (item != NULL) {
            *(u8*)(item + 8) = 0;
            u8* e = item;
            for (s32 i = 0; i < *(s32*)(item + 0xc); i++) {
                u32* part = *(u32**)(e + 0x14);
                if (part != NULL) {
                    *part &= 0xfffffffb;
                }
                e += 4;
            }
            s32 off = 0;
            for (s32 i = 0; i < *(s32*)(*(u8**)(p + 0x178) + 0xc); i++) {
                u8* part = *(u8**)(*(u8**)(p + 0x178) + off + 0x14);
                if (part != NULL) {
                    *(u8**)(part + 0x74) = p;
                    *(s32*)(*(u8**)(*(u8**)(p + 0x178) + off + 0x14) + 0x7c) = *(s32*)(gParticleEffectMgr + 0x24);
                }
                off += 4;
            }
        }
        (*(VFn*)(*(u8**)(p + 0x138) + 0x2c))(p, 0x10);
        (*(VFn*)(*(u8**)(p + 0x138) + 0x2c))(p, 2);
    }
    u8* item = *(u8**)(p + 0x178);
    if (item != NULL) {
        u8* e = item;
        for (s32 i = 0; i < *(s32*)(item + 0xc); i++) {
            u8* part = *(u8**)(e + 0x14);
            if (part != NULL) {
                if (on != 0) {
                    *(u32*)part |= 2;
                } else {
                    *(u32*)part &= 0xfffffffd;
                }
                if (on != 0) {
                    part = *(u8**)(e + 0x14);
                    *(f32*)(part + 0x20) = *(f32*)(part + 0x10);
                    *(f32*)(part + 0x24) = *(f32*)(part + 0x14);
                    *(f32*)(part + 0x28) = *(f32*)(part + 0x18);
                    *(f32*)(part + 0x2c) = *(f32*)(part + 0x1c);
                }
            }
            e += 4;
        }
    }
}

// 0x801A8860
// Clears the flag at +0 of every element in the list at +0x178 and drops the list; stores the string hash of arg1 at +0x140.
s32 UIParticleEffect_LoadAsset(u8* arg0, const char* arg1) {
    if (*(u8**)(arg0 + 0x178) != NULL) {
        UIParticleEffect_FindActive(arg0);
        u8* list = *(u8**)(arg0 + 0x178);
        if (list != NULL) {
            for (s32 i = 0; i < *(s32*)(list + 0xC); i++) {
                u8* elem = *(u8**)(list + 0x14 + i * 4);
                if (elem != NULL) {
                    *(s32*)(elem + 0x74) = 0;
                }
            }
        }
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
        *(u8**)(arg0 + 0x178) = NULL;
    }
    *(u32*)(arg0 + 0x140) = StringHash(arg1);
    return 0;
}

// 0x801A8910
// Same list walk as UIParticleEffect_Destroy, then frees the list and sets the status word at +0x140 to -1.
s32 UIParticleEffect_UnloadAsset(u8* arg0) {
    UIParticleEffect_FindActive(arg0);
    if (*(u8**)(arg0 + 0x178) != NULL) {
        for (s32 i = 0; i < *(s32*)(*(u8**)(arg0 + 0x178) + 0xC); i++) {
            u8* item = *(u8**)(*(u8**)(arg0 + 0x178) + i * 4 + 0x14);
            if (item != NULL) {
                *(s32*)(item + 0x74) = 0;
            }
        }
    }
    ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
    *(void**)(arg0 + 0x178) = NULL;
    *(s32*)(arg0 + 0x140) = -1;
    return 0;
}

// 0x801A89A4
// Refreshes the child list at +0x178: runs the update hook (+0x138 slot 0x30) when flag 0x10 is set,
// then writes the computed position into each entry and feeds the list to ParticleEmitter_SetAngles.
s32 UIParticleEffect_Update(u8* arg0, f32 farg0) {
    f32 pos[3];
    f32 out[3];
    f32 x;
    f32 y;
    f32 z;
    f32 c;
    u8* list;
    u8* vt;
    u32 k;

    if (*(u8**)(arg0 + 0x178) == NULL && ((*(s32*)(arg0 + 0x64) >> 1) & 1) == 0) {
        return 0;
    }
    UIElement_Update(arg0, farg0);
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        vt = *(u8**)(arg0 + 0x138);
        ((void (*)(u8*, s32))*(void**)(vt + 0x30))(arg0, 0x10);
        if (*(u8**)(arg0 + 0x178) != NULL) {
            UIParticleEffect_Unproject(arg0, pos, out);
            x = pos[0];
            y = pos[1];
            z = pos[2];
            c = lbl_805FFA38;
            list = *(u8**)(arg0 + 0x178);
            for (k = 0; k < (u32)*(s32*)(list + 0xC); k++) {
                u8* e = *(u8**)(list + 0x14 + k * 4);
                if (e != NULL) {
                    *(f32*)(e + 0x10) = x;
                    *(f32*)(e + 0x14) = y;
                    *(f32*)(e + 0x18) = z;
                    *(f32*)(e + 0x1C) = c;
                }
            }
            for (k = 0; k < (u32)*(s32*)(list + 0xC); k++) {
                u8* e = *(u8**)(list + 0x14 + k * 4);
                if (e != NULL) {
                    ParticleEmitter_SetAngles(e, out);
                }
            }
        }
    }
    return 0;
}

// 0x801A8AFC
// Releases the graphic's effect item: clears the owner back-pointer on each part and frees the item.
s32 UIParticleEffect_Release(u8* p) {
    UIParticleEffect_FindActive(p);
    if (*(u8**)(p + 0x178) != NULL) {
        s32 off = 0;
        for (s32 i = 0; i < *(s32*)(*(u8**)(p + 0x178) + 0xc); i++) {
            u8* part = *(u8**)(*(u8**)(p + 0x178) + off + 0x14);
            if (part != NULL) {
                *(s32*)(part + 0x74) = 0;
            }
            off += 4;
        }
    }
    ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(p + 0x178));
    *(u8**)(p + 0x178) = NULL;
    return 0;
}

// 0x801A8B88
// Sets flag bits in +0x64. If bit 2 is set: spawns the highlight effect (once) at the screen
// position and links its entries back to this object, then sets/clears bit 2 on every entry
// (copying +0x10..0x1C to +0x20..0x2C when the byte at +0x188 is set) and calls fn_801C7E0C on each.
void UIParticleEffect_SetFlags(u8* arg0, s32 arg1) {
    f32 args[4];
    f32 out[3];
    f32 pos[3];

    *(s32*)(arg0 + 0x64) = *(s32*)(arg0 + 0x64) | arg1;
    if (arg1 & 2) {
        if (*(s32*)(arg0 + 0x178) == 0 && *(s32*)(arg0 + 0x140) != -1) {
            UIParticleEffect_Unproject(arg0, pos, out);
            args[0] = pos[0];
            args[1] = pos[1];
            args[2] = pos[2];
            args[3] = 0.0f;
            SpawnEffectAt(gParticleEffectMgr, *(u32*)(arg0 + 0x140), args, (u8**)(arg0 + 0x178));
            u8* list = *(u8**)(arg0 + 0x178);
            if (list != NULL) {
                u8* cur = list;
                s32 i;
                *(u8*)(list + 0x8) = 0;
                for (i = 0; i < *(s32*)(list + 0xC); i++) {
                    s32* e = *(s32**)(cur + 0x14);
                    if (e != NULL) *e &= ~0x4;
                    cur += 4;
                }
                s32 off = 0;
                for (i = 0; i < *(s32*)(*(u8**)(arg0 + 0x178) + 0xC); i++) {
                    u8* e = *(u8**)(*(u8**)(arg0 + 0x178) + off + 0x14);
                    if (e != NULL) {
                        *(u8**)(e + 0x74) = arg0;
                        *(s32*)(*(u8**)(*(u8**)(arg0 + 0x178) + off + 0x14) + 0x7C) = *(s32*)(gParticleEffectMgr + 0x24);
                    }
                    off += 4;
                }
            }
            (*(VFnII*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x10);
        }
        u8* tbl = *(u8**)(arg0 + 0x178);
        if (tbl != NULL) {
            u8 flag = *(u8*)(arg0 + 0x188);
            u8* cur = tbl;
            s32 i;
            for (i = 0; i < *(s32*)(tbl + 0xC); i++) {
                u8* e = *(u8**)(cur + 0x14);
                if (e != NULL) {
                    if (flag != 0) {
                        *(u32*)e = *(u32*)e | 2;
                    } else {
                        *(u32*)e = *(u32*)e & ~2u;
                    }
                    if (flag != 0) {
                        e = *(u8**)(cur + 0x14);
                        *(f32*)(e + 0x20) = *(f32*)(e + 0x10);
                        *(f32*)(e + 0x24) = *(f32*)(e + 0x14);
                        *(f32*)(e + 0x28) = *(f32*)(e + 0x18);
                        *(f32*)(e + 0x2C) = *(f32*)(e + 0x1C);
                    }
                }
                cur += 4;
            }
            s32 off = 0;
            for (i = 0; i < *(s32*)(*(u8**)(arg0 + 0x178) + 0xC); i++) {
                u8* e = *(u8**)(*(u8**)(arg0 + 0x178) + off + 0x14);
                if (e != NULL) fn_801C7E0C(e, 1);
                off += 4;
            }
        }
    }
}

// 0x801A8DB4
// Clears the given flag bits in +0x64. If bit 2 is set, clears bit 1 in each entry of the
// table at +0x178 and calls fn_801C7E0C on every non-null entry.
void UIParticleEffect_ClearFlags(u8* arg0, s32 arg1) {
    u8* tbl;
    u8* cur;
    s32 i;

    *(s32*)(arg0 + 0x64) = *(s32*)(arg0 + 0x64) & ~arg1;
    if (arg1 & 0x2) {
        tbl = *(u8**)(arg0 + 0x178);
        if (tbl != NULL) {
            cur = tbl;
            for (i = 0; i < *(s32*)(tbl + 0xC); i++) {
                s32* e = *(s32**)(cur + 0x14);
                if (e != NULL) *e &= ~0x2;
                cur += 4;
            }
            for (i = 0; i < *(s32*)(*(u8**)(arg0 + 0x178) + 0xC); i++) {
                u8* e = *(u8**)(tbl + i * 4 + 0x14);
                if (e != NULL) fn_801C7E0C(e, 0);
            }
        }
    }
}

// 0x801A8E80
void UIParticleEffect_Restart(u8* arg0, s32 arg1) {
    f32 p8[3];
    f32 p14[3];
    f32 fx[4];

    if (arg1 == 0 && *(u8**)(arg0 + 0x178) != NULL) {
        UIParticleEffect_FindActive(arg0);
        {
            u8* L = *(u8**)(arg0 + 0x178);
            if (L != NULL) {
                s32 i;
                s32 off;
                for (i = 0, off = 0; i < *(s32*)(L + 0xC); i++, off += 4) {
                    u8* e = *(u8**)(L + off + 0x14);
                    if (e != NULL) {
                        *(s32*)(e + 0x74) = 0;
                    }
                }
            }
        }
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(arg0 + 0x178));
        *(u8**)(arg0 + 0x178) = NULL;
    }
    if (*(u8**)(arg0 + 0x178) == NULL && arg1 != 0 && (u32)(*(s32*)(arg0 + 0x140) + 0x10000) != 0xFFFFu) {
        UIParticleEffect_Unproject(arg0, p8, p14);
        fx[0] = p8[0];
        fx[1] = p8[1];
        fx[2] = p8[2];
        fx[3] = lbl_805FFA38;
        SpawnEffectAt(gParticleEffectMgr, (u32)*(s32*)(arg0 + 0x140), fx, (u8**)(arg0 + 0x178));
        {
            u8* L = *(u8**)(arg0 + 0x178);
            if (L != NULL) {
                s32 i;
                s32 off;
                *(u8*)(L + 0x8) = 0;
                for (i = 0, off = 0; i < *(s32*)(L + 0xC); i++, off += 4) {
                    u8* e = *(u8**)(L + off + 0x14);
                    if (e != NULL) {
                        *(u32*)e &= 0xFFFFFFFBu;
                    }
                }
                for (i = 0, off = 0; i < *(s32*)(L + 0xC); i++, off += 4) {
                    u8* e = *(u8**)(L + off + 0x14);
                    if (e != NULL) {
                        *(u8**)(e + 0x74) = arg0;
                        *(s32*)(e + 0x7C) = *(s32*)(gParticleEffectMgr + 0x24);
                    }
                }
            }
        }
        (*(void (**)(u8*, s32))(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x10);
    }
}

// 0x801A904C
// Scans the current screen set's effect lists for an active effect bound to arg0's group.
void UIParticleEffect_FindActive(u8* arg0) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        return;
    }
    s32 count = *(s32*)(set + 0x60);
    for (s32 i = 0; i < count; i++) {
        u8* owner = *(u8**)(set + 0x40 + i * 4);
        s32 n = *(s32*)(owner + 0x13C);
        for (s32 j = 0; j < n; j++) {
            u8* el = *(u8**)(*(u8**)(owner + 0x140) + j * 4);
            if (*(s32*)(el + 0x60) == 2 && *(s32*)(el + 0x13C) == 3 &&
                *(s32*)(el + 0x140) == *(s32*)(arg0 + 0x140) && *(s32*)(el + 0x178) != 0 &&
                (*(s32*)(el + 0x64) & 2)) {
                return;
            }
        }
    }
}

// 0x801A9174
// Unprojects the widget's screen position through the active camera. Writes the ray origin
// (near-plane point plus the normalized near-to-far direction scaled by e+0x70) to pos and the
// widget's world rotation (euler angles from the camera basis, widget +0x17C) to out.
// With widget flag 0x20000 the screen point is mapped through the camera's four frustum corner
// rows (offset by the parent chain, flag 0x40000 uses the parent's matrix); otherwise the
// position comes from the screen-set basis vectors. Returns 0.
s32 UIParticleEffect_Unproject(u8* e, f32* pos, f32* out) {
    u8* gs = (u8*)gScreenSets;
    f32 rotYaw = *(f32*)(e + 0x90);     // f31
    f32 rotPitch = *(f32*)(e + 0x94);   // f30
    if (gUIActiveCamera == NULL) {
        return 0;
    }
    u32 flags = *(u32*)(e + 0x64);
    if (flags & 0x20000) {
        *(s32*)((u8*)gUIActiveCamera + 0x188) = 1;
        fn_8016E304(gUIActiveCamera);
        u8* cam = (u8*)gUIActiveCamera;   // r28
        f32 x = *(f32*)(e + 0x68);
        f32 y = *(f32*)(e + 0x6C);
        f32 z = *(f32*)(e + 0x70);
        if (flags & 0x40000) {
            u8* parent = *(u8**)(e + 0x128);
            if (parent != NULL) {
                x = x + *(f32*)(parent + 0x9C);
                y = y + *(f32*)(parent + 0xA0);
            }
            // Parent's 3x4 world matrix (virtual slot 0x34).
            f32* m = (*(VFnMat*)(*(u8**)(parent + 0x138) + 0x34))(parent);
            f32 nx = m[9]  + ((m[6] * z) + ((m[0] * x) + (m[3] * y)));
            f32 ny = m[10] + ((m[7] * z) + ((m[1] * x) + (m[4] * y)));
            x = nx;
            y = ny;
        } else {
            // Rotate the offset by each ancestor's angle and add its position.
            for (u8* node = *(u8**)(e + 0x128); node != NULL; node = *(u8**)(node + 0x128)) {
                f32 a = 1.5707964f * (0.63661975f * *(f32*)(node + 0x98));
                f32 c = (f32)cosf(a);
                f32 s = (f32)sinf(a);
                f32 nx = ((x * c) + (y * -s)) + *(f32*)(node + 0x68);
                f32 ny = ((y * c) + (x * s)) + *(f32*)(node + 0x6C);
                y = ny;
                x = nx;
            }
        }
        // Normalised screen position -> bilinear blend of the camera frustum corners.
        f32 u = x / (f32)gScreenWidth;
        f32 v = y / (f32)gScreenHeight;
        f32 omu = (f32)(1.0 - (f64)u);
        f32 omv = (f32)(1.0 - (f64)v);
        f32 omu2 = 1.0f - u;
        f32 omv2 = 1.0f - v;
        f32 ez = *(f32*)(e + 0x70);
        // Near plane edge points A and B, blended by v into Q1.
        f32 ax = (*(f32*)(cam + 0x12C) * omu) + (*(f32*)(cam + 0x120) * u);
        f32 ay = (*(f32*)(cam + 0x130) * omu) + (*(f32*)(cam + 0x124) * u);
        f32 az = (*(f32*)(cam + 0x134) * omu) + (*(f32*)(cam + 0x128) * u);
        f32 bx = (*(f32*)(cam + 0x138) * omu) + (*(f32*)(cam + 0x144) * u);
        f32 by = (*(f32*)(cam + 0x13C) * omu) + (*(f32*)(cam + 0x148) * u);
        f32 bz = (*(f32*)(cam + 0x140) * omu) + (*(f32*)(cam + 0x14C) * u);
        f32 q1x = (ax * omv) + (bx * v);
        f32 q1y = (ay * omv) + (by * v);
        f32 q1z = (az * omv) + (bz * v);
        // Far plane edge points C and D, blended by v into Q2.
        f32 cx = (*(f32*)(cam + 0x15C) * omu2) + (*(f32*)(cam + 0x150) * u);
        f32 cy = (*(f32*)(cam + 0x160) * omu2) + (*(f32*)(cam + 0x154) * u);
        f32 cz = (*(f32*)(cam + 0x164) * omu2) + (*(f32*)(cam + 0x158) * u);
        f32 dx = (*(f32*)(cam + 0x168) * omu2) + (*(f32*)(cam + 0x174) * u);
        f32 dy = (*(f32*)(cam + 0x16C) * omu2) + (*(f32*)(cam + 0x178) * u);
        f32 dz = (*(f32*)(cam + 0x170) * omu2) + (*(f32*)(cam + 0x17C) * u);
        f32 q2x = (cx * omv2) + (dx * v);
        f32 q2y = (cy * omv2) + (dy * v);
        f32 q2z = (cz * omv2) + (dz * v);
        // Direction Q1 -> Q2, normalized (original: frsqrte with two Newton steps); zero stays zero.
        f32 rx = q2x - q1x;
        f32 ry = q2y - q1y;
        f32 rz = q2z - q1z;
        f32 len2 = (rz * rz) + ((rx * rx) + (ry * ry));
        f32 nxd = 0.0f;
        f32 nyd = 0.0f;
        f32 nzd = 0.0f;
        if (len2 != 0.0f) {
            f32 inv = 1.0f / sqrtf(len2);
            nxd = rx * inv;
            nyd = ry * inv;
            nzd = rz * inv;
        }
        pos[0] = (nxd * ez) + q1x;
        pos[1] = (nyd * ez) + q1y;
        pos[2] = (nzd * ez) + q1z;
        *(s32*)((u8*)gUIActiveCamera + 0x188) = 0;
    } else {
        f32 ex = *(f32*)(e + 0x68);
        f32 ey = *(f32*)(e + 0x6C);
        f32 ez = *(f32*)(e + 0x70);
        // Screen-set basis: origin at +0x20, three direction vectors at +0x3C/+0x48/+0x54.
        f32 px = (*(f32*)(gs + 0x48) * ey) + (*(f32*)(gs + 0x3C) * ex) + (*(f32*)(gs + 0x54) * ez);
        f32 py = (*(f32*)(gs + 0x4C) * ey) + (*(f32*)(gs + 0x40) * ex) + (*(f32*)(gs + 0x58) * ez);
        f32 pz = (*(f32*)(gs + 0x50) * ey) + (*(f32*)(gs + 0x44) * ex) + (*(f32*)(gs + 0x5C) * ez);
        pos[0] = *(f32*)(gs + 0x20) + px;
        pos[1] = *(f32*)(gs + 0x24) + py;
        pos[2] = *(f32*)(gs + 0x28) + pz;
        // Screen-set orientation quaternion at +0x2C rotated by the widget's yaw/pitch.
        Quat q;
        q.x = *(f32*)(gs + 0x2C);
        q.y = *(f32*)(gs + 0x30);
        q.z = *(f32*)(gs + 0x34);
        q.w = *(f32*)(gs + 0x38);
        Vec3 axisA;
        Vec3 axisB;
        f32 tmp[3];
        Quat_GetMatrixAxis(tmp, (u8*)&q);
        axisA.x = tmp[0];
        axisA.y = tmp[1];
        axisA.z = tmp[2];
        Vec3 fwd;
        QuatGetForward(&fwd, &q);
        axisB.x = fwd.x;
        axisB.y = fwd.y;
        axisB.z = fwd.z;
        fn_80146180(&q, &axisA, 0.63661975f * rotPitch);
        fn_80146180(&q, &axisB, 0.63661975f * rotYaw);
    }
    // Camera basis (right/up/forward negated as in the original) -> euler angles at e+0x17C.
    u8* cam = (u8*)gUIActiveCamera;
    f32 mat[9];
    mat[0] = -*(f32*)(cam + 0x18);
    mat[1] = -*(f32*)(cam + 0x1C);
    mat[2] = -*(f32*)(cam + 0x20);
    mat[3] = *(f32*)(cam + 0x0);
    mat[4] = *(f32*)(cam + 0x4);
    mat[5] = *(f32*)(cam + 0x8);
    mat[6] = *(f32*)(cam + 0xC);
    mat[7] = *(f32*)(cam + 0x10);
    mat[8] = *(f32*)(cam + 0x14);
    Mtx3ToAngles(mat, (f32*)(e + 0x17C));
    out[0] = *(f32*)(e + 0x17C);
    out[1] = *(f32*)(e + 0x180);
    out[2] = *(f32*)(e + 0x184);
    out[0] = *(f32*)(e + 0x17C);
    return 0;
}

// 0x801A9C14
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* UIParticleEffect_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}

extern "C" void UIElement_GetParentScale(u8*, u8*);

extern f32 lbl_805FFA3C;

// 0x801A883C
extern "C" void UIParticleEffect_GetParentScale(u8* a3, u8* a4) {
    if ((*(u32*)(a4 + 0x64) & 0x40000) == 0) {
        f32 v = lbl_805FFA3C;
        *(f32*)(a3 + 8) = v;
        *(f32*)(a3 + 4) = v;
        *(f32*)a3 = v;
        return;
    }
    UIElement_GetParentScale(a3, a4);
}

extern "C" {
// 0x801C7E0C
// Sets (on != 0) or clears bit 0x2 of the flags at p+0, then sets or clears bit 0x8 of +0x98 on
// every entry of the linked list reached from p+0x60 (entry link at -4 from the entry body).
void fn_801C7E0C(u8* p, s32 on) {
    if (on != 0) {
        *(s32*)p = *(s32*)p | 2;
    } else {
        *(s32*)p = *(s32*)p & ~2;
    }
    u8* head = *(u8**)(p + 0x60);
    u8* first = *(u8**)head;
    u8* obj = (first != NULL) ? first + 8 : NULL;
    while (obj != NULL) {
        u8* nextLink = *(u8**)(obj - 4);
        if (on != 0) {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) & ~8;
        } else {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) | 8;
        }
        obj = (nextLink != NULL) ? nextLink + 8 : NULL;
    }
}
}
