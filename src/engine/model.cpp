#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "revolution.h"
#include "game/fp_convert.h"
#include "engine/rend.h"
#include <stddef.h>
#include "game/part.h"
#include "game/node_ref.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0

void  Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                    // 0x801B55F4

void  Basis_FromDirection(u8* obj, const f32* v, f32* out, f32 s);       // 0x801C9DF0

void  ParticleEmitter_SetDirection(u8* obj, const f32* v);                        // 0x801CA004

void* fn_801DA798(void* p);                                      // 0x801DA798

extern u8  gParticleEffectMgr[];       // 0x8047C760 (effect manager)
}

typedef void* (*VirtGetFn)(void*);

extern "C" {
void     SgGeometry_Destroy(u8* p);                                      // 0x801732B0

void     fn_8017385C(void* p);                                    // 0x8017385C

void     SgAnimPlayer_Destroy(void* p);                                    // 0x8017493C

u8*      RenderObjectWorld_FromModelList(u8* p);                                      // 0x801842B0

void     RenderObjectWorld_RemoveModel(u8* owner, u8* node);                        // 0x80184414
}

extern u8*        gSgMem;      // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (p, heap))

extern "C" {
void   ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                  // 0x801C83AC

void   fn_801C849C(u8* mgr, u8* item);                  // 0x801C849C

void  ParticleEmitter_InitDirection(u8* obj, const f32* v);                         // 0x801CA30C

void  BufferFree(void* p);

void* MemAllocDefault(u32 size);                              // 0x801D4650

void* ObjAlloc(u32 size);                                     // 0x801D4414

u8*   SgModel_Clone(u8* p);                                     // 0x801725C8

void   Camera_RestoreSavedAspect(void);                                       // 0x801D6780

extern u8   gCamera[];        // 0x8047C640 (counters)

extern f32  lbl_805FFF50;          // 0x805FFF50

extern f32  lbl_805FFF54;          // 0x805FFF54

extern f32  lbl_805FFF58;          // 0x805FFF58
}

extern "C" void RenderObject_SetTransform(u8*, u8*, u8*, u8*);

// Result = B * M for 3x3 + translation matrices stored as 4 rows of 3 floats (M = parent/bone
// matrix, B = local matrix); translation row also adds M's translation.
static void MtxConcat43(const f32* m, const f32* b, f32* r) {
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 3; j++) {
            f32 v = m[6 + j] * b[3 * i + 2] + (m[j] * b[3 * i] + m[3 + j] * b[3 * i + 1]);
            if (i == 3) v = m[9 + j] + v;
            r[3 * i + j] = v;
        }
    }
}

extern "C" {
// 0x80172708
// Tear down a node: detach from its owner, release sub-objects at +0x4, +0x10, +0x38, +0xB0, clear counters, then free it.
void RenderObjectModel_Teardown(u8* arg0) {
    u8* tmp;
    s32 rc;

    tmp = RenderObjectWorld_FromModelList(*(u8**)(arg0 + 0xC0));
    if (tmp != NULL) {
        RenderObjectWorld_RemoveModel(tmp, arg0);
    }
    if (*(void**)(arg0 + 0x4) != NULL) {
        fn_8017385C(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
    tmp = *(u8**)(arg0 + 0x10);
    if (tmp != NULL) {
        rc = *(s32*)(tmp + 0x10) - 1;
        *(s32*)(tmp + 0x10) = rc;
        if (rc == 0) {
            SgGeometry_Destroy(tmp);
        }
        *(void**)(arg0 + 0x10) = NULL;
    }
    if (*(void**)(arg0 + 0x38) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x38), gSgMem);
        *(void**)(arg0 + 0x38) = NULL;
    }
    if (*(u8**)(arg0 + 0xB0) != NULL) {
        SgAnimPlayer_Destroy(*(void**)(arg0 + 0xB0));
        *(void**)(arg0 + 0xB0) = NULL;
    }
    *(s32*)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
}
}

// 0x801DA208
extern "C" void RenderObjectModel_SetTransform(u8* a3, u8* a4, u8* a5, u8* a6) { RenderObject_SetTransform(a3, a4, a5, a6); }

extern "C" {
// 0x801DA280
// Releases the child array at +0x58: clears matching back-references, calls RenderObjectModel_Teardown on
// each entry, frees both buffers and zeroes the count at +0x48.
void RenderObjectModel_Release(u8* arg0) {
    u8* arr = *(u8**)(arg0 + 0x58);
    if (arr != NULL) {
        u8* key = *(u8**)(*(u8**)arr + 0xB0);
        s32 i = 0;
        s32 off = 0;
        while (i < *(s32*)(arg0 + 0x54)) {
            u8* elem = *(u8**)(*(u8**)(arg0 + 0x58) + off);
            u8* ev = *(u8**)(elem + 0xB0);
            if (i != 0 && ev != NULL && ev == key) {
                *(u8**)(elem + 0xB0) = NULL;
            }
            RenderObjectModel_Teardown(elem);
            off += 4;
            i += 1;
        }
        BufferFree(*(void**)(arg0 + 0x58));
        *(u8**)(arg0 + 0x58) = NULL;
        *(s32*)(arg0 + 0x54) = 0;
        BufferFree(*(void**)(arg0 + 0x5C));
        *(u8**)(arg0 + 0x5C) = NULL;
    }
    *(s32*)(arg0 + 0x48) = 0;
}

// 0x801DA34C
// Per-frame step of an animation key track (stored as callback by RenderObjectModel_BindKeyTracks): a = owner,
// b = track entry. Returns 0 when the entry is not live for this owner, else 1.
s32 RenderObjectModel_StepKeyTrack(u8* a, u8* b) {
    u32 flags = *(u32*)(b + 8);
    if (!(flags & 2)) return 0;
    if (flags & 0x80) return 1;
    if (*(u8**)(*(u8**)(b + 0x58) + *(s32*)(b + 0x50) * 4) != a) return 0;

    f32 w = *(f32*)(b + 0x44);
    f32 zero = lbl_805FFF50;
    s32 hasSub = *(s32*)(a + 0xB0) != 0;
    f32 k0 = *(f32*)(b + 0x38);
    f32 k1 = *(f32*)(b + 0x3C);
    f32 k2 = *(f32*)(b + 0x40);
    f32 k3 = *(f32*)(b + 0x44);
    f32 dist = *(f32*)(a + 0x20);
    if (w <= zero) return 0;

    u8* src = NULL;
    if (*(f32*)(b + 0x28) >= zero) {
        if (flags & 0x40) {
            *(u32*)(b + 8) = flags & ~0x40u;
            *(f32*)(b + 0x1C) = *(f32*)(b + 0x1C) + *(f32*)(a + 0x3C);
            *(f32*)(b + 0x20) = *(f32*)(b + 0x20) + *(f32*)(a + 0x40);
            *(f32*)(b + 0x24) = *(f32*)(b + 0x24) + *(f32*)(a + 0x44);
            *(f32*)(b + 0x28) = *(f32*)(b + 0x28) + *(f32*)(a + 0x48);
        }
        src = b + 0x1C;
    } else if (*(f32*)(b + 0x18) >= zero) {
        src = b + 0xC;
    }
    if (src != NULL && *(f32*)(src + 0xC) > lbl_805FFF50) {
        *(f32*)(a + 0x3C) = *(f32*)(src + 0x0);
        *(f32*)(a + 0x40) = *(f32*)(src + 0x4);
        *(f32*)(a + 0x44) = *(f32*)(src + 0x8);
        *(f32*)(a + 0x48) = *(f32*)(src + 0xC);
    }
    *(f32*)(a + 0x9C) = *(f32*)(b + 0x30);
    *(f32*)(a + 0x4C) = k0;
    *(f32*)(a + 0x50) = k1;
    *(f32*)(a + 0x54) = k2;
    *(f32*)(a + 0x58) = k3;
    *(u32*)(a + 0xA0) = *(u32*)(b + 0x2C);
    if (hasSub) {
        *(s32*)(gCamera + 0x80) += 1;
        u8* o = *(u8**)(a + 0x10);
        *(s32*)(gCamera + 0x84) += (o != NULL) ? *(s32*)(o + 0x18) : 0;
    } else {
        *(s32*)(gCamera + 0x78) += 1;
        u8* o = *(u8**)(a + 0x10);
        *(s32*)(gCamera + 0x7C) += (o != NULL) ? *(s32*)(o + 0x18) : 0;
    }
    if (*(f32*)(b + 0x28) >= lbl_805FFF50) *(f32*)(b + 0x28) = lbl_805FFF54;
    if (dist > lbl_805FFF58) Camera_RestoreSavedAspect();
    *(u32*)(b + 8) |= 0x10;
    return 1;
}

// 0x801DA5F4
// Copies the object array of `src` (+0x54 count, +0x58 objects, +0x5C their +4 field) into `dst`:
// allocates both arrays (mode 1: MemAllocDefault, mode 2: ObjAlloc), clones each object and hooks
// RenderObjectModel_StepKeyTrack / dst into it. Calls virtual slot +0x10 of dst first.
void RenderObjectModel_CopyTracks(u8* dst, u8* src, s32 mode) {
    (*(void (**)(u8*))(*(u8**)dst + 0x10))(dst);
    *(u32*)(dst + 0x8) |= 8;
    s32 n = *(s32*)(src + 0x54);
    if (n != 0) {
        *(s32*)(dst + 0x54) = n;
        if (mode == 1) {
            *(void**)(dst + 0x58) = MemAllocDefault(n * 4);
            *(void**)(dst + 0x5c) = MemAllocDefault(*(s32*)(dst + 0x54) * 4);
        } else if (mode == 2) {
            *(void**)(dst + 0x58) = ObjAlloc(n * 4);
            *(void**)(dst + 0x5c) = ObjAlloc(*(s32*)(dst + 0x54) * 4);
        }
        for (s32 i = 0, off = 0; i < *(s32*)(dst + 0x54); i++, off += 4) {
            *(u8**)(*(u8**)(dst + 0x58) + off) = NULL;
            *(u8**)(*(u8**)(dst + 0x5c) + off) = NULL;
        }
        for (s32 i = 0, off = 0; i < *(s32*)(dst + 0x54); i++, off += 4) {
            u8* obj = SgModel_Clone(*(u8**)(*(u8**)(src + 0x58) + off));
            *(u8**)(*(u8**)(dst + 0x58) + off) = obj;
            *(u8**)(*(u8**)(dst + 0x5c) + off) = *(u8**)(*(u8**)(*(u8**)(dst + 0x58) + off) + 0x4);
            u8* o = *(u8**)(*(u8**)(dst + 0x58) + off);
            *(void**)(o + 0x30) = (void*)RenderObjectModel_StepKeyTrack;
            *(u8**)(o + 0x34) = dst;
        }
        if (*(s32*)(dst + 0x54) > 0) {
            *(s32*)(dst + 0x4c) = *(s32*)(*(u8**)(*(u8**)(dst + 0x58)) + 0xb0);
        }
    }
}

// 0x801EC080
// Per-frame update of the attached effects of an object: arg0 = manager (count at +0, array of
// 0xC8-byte records at +4), arg1 = the owning object. For every record it computes the world
// matrix (record local matrix at +8 times the bone matrix, written to +0x38), starts pending
// effects in the 8 slots (ids at +0x68, instances at +0x88, started flags at +0xA8), and moves
// each instance's emitters to the record position and orientation.
void AttachedEffects_Update(u8* arg0, u8* arg1) {
    for (s32 n = 0, off = 0; n < *(s32*)arg0; n++, off += 0xC8) {
        u8* rec = *(u8**)(arg0 + 4) + off;
        s32 bone = *(s32*)(rec + 4);
        if (bone >= 0) {
            f32 loc[12];
            Entity_GetBoneMatrix(arg1, (u8*)loc, bone);
            MtxConcat43(loc, (const f32*)(rec + 8), (f32*)(rec + 0x38));
        } else {
            const f32* m = (const f32*)fn_801DA798((*(VirtGetFn*)(*(u8**)arg1 + 0xC))(arg1));
            MtxConcat43(m, (const f32*)(rec + 8), (f32*)(rec + 0x38));
        }

        for (s32 k = 0, ko = 0; k < 8; k++, ko += 4) {
            rec = *(u8**)(arg0 + 4) + off;
            u8* slot = rec + ko;
            if (*(u32*)(slot + 0x68) != 0 && *(u8**)(slot + 0x88) == NULL && *(s32*)(slot + 0xA8) == 0) {
                f32 pos[4];
                pos[0] = *(f32*)(rec + 0x5C);
                pos[1] = *(f32*)(rec + 0x60);
                pos[2] = *(f32*)(rec + 0x64);
                pos[3] = 0.0f;
                SpawnEffectAt(gParticleEffectMgr, *(u32*)(slot + 0x68), pos, (u8**)(slot + 0x88));
                *(s32*)(*(u8**)(arg0 + 4) + (ko + off) + 0xA8) = 1;
            }

            rec = *(u8**)(arg0 + 4) + off;
            u8* eff = *(u8**)(rec + ko + 0x88);
            if (eff != NULL) {
                f32 px = *(f32*)(rec + 0x5C);
                f32 py = *(f32*)(rec + 0x60);
                f32 pz = *(f32*)(rec + 0x64);
                f32 pw = 0.0f;
                u8* it = eff;
                for (s32 i = 0; i < *(s32*)(eff + 0xC); i++, it += 4) {
                    u8* child = *(u8**)(it + 0x14);
                    if (child != NULL) {
                        *(f32*)(child + 0x10) = px;
                        *(f32*)(child + 0x14) = py;
                        *(f32*)(child + 0x18) = pz;
                        *(f32*)(child + 0x1C) = pw;
                    }
                }

                rec = *(u8**)(arg0 + 4) + off;
                f32 q[4];
                f32 out[12];   // Basis_FromDirection writes a 3x4 basis
                q[0] = *(f32*)(rec + 0x44);
                q[1] = *(f32*)(rec + 0x48);
                q[2] = *(f32*)(rec + 0x4C);
                q[3] = 0.0f;
                Basis_FromDirection(*(u8**)(*(u8**)(*(u8**)(arg0 + 4) + (off + ko) + 0x88) + 0x14), q, out, pz);

                rec = *(u8**)(arg0 + 4) + off;
                f32 a = *(f32*)(rec + 0x44);
                eff = *(u8**)(rec + ko + 0x88);
                f32 b = *(f32*)(rec + 0x48);
                f32 c = *(f32*)(rec + 0x4C);
                f32 v[4];
                v[0] = a;
                v[1] = b;
                v[2] = c;
                v[3] = 0.0f;
                s32 nearZero = 0;
                if (a <= 0.0001f && a >= -0.0001f && b <= 0.0001f && b >= -0.0001f &&
                    c <= 0.0001f && c >= -0.0001f && 0.0f <= 0.0001f && 0.0f >= -0.0001f) {
                    nearZero = 1;
                }
                if (nearZero != 0) {
                    // No orientation: use the +Z axis.
                    it = eff;
                    for (s32 i = 0; i < *(s32*)(eff + 0xC); i++, it += 4) {
                        if (*(u8**)(it + 0x14) != NULL) {
                            f32 axis[4];
                            axis[0] = 0.0f;
                            axis[1] = 0.0f;
                            axis[2] = 1.0f;
                            axis[3] = 0.0f;
                            ParticleEmitter_SetDirection(*(u8**)(it + 0x14), axis);
                        }
                    }
                } else {
                    it = eff;
                    for (s32 i = 0; i < *(s32*)(eff + 0xC); i++, it += 4) {
                        u8* child = *(u8**)(it + 0x14);
                        if (child != NULL) ParticleEmitter_SetDirection(child, v);
                    }
                }
            }
        }
    }
}

// 0x801EC880
// Finds the index of the 0xC8-byte entry (array at +4, count at +0) whose first word equals key.
// Returns -1 when none matches.
s32 AttachedEffects_FindRecord(u8* tbl, u32 key) {
    s32 n = *(s32*)tbl;
    u32 off = 0;
    s32 idx = 0;
    for (; n > 0; n--) {
        if (key == *(u32*)(*(u8**)(tbl + 0x4) + off)) return idx;
        off += 0xC8;
        idx++;
    }
    return -1;
}

// 0x801EC8C4
// Starts effect `effect` in the first free effect slot (of 8) of record idx in the manager,
// positions its children at the record position and applies the record orientation to them.
void AttachedEffects_Start(u8* mgr, s32 idx, u32 effect) {
    if (idx < 0 || idx >= *(s32*)mgr) return;
    s32 k;
    u8* rec = *(u8**)(mgr + 4) + idx * 0xc8;
    for (k = 0; k < 8; k++) {
        if (*(u8**)(rec + 0x88 + k * 4) == NULL) break;
    }
    if (k == 8) {
        // No free slot: drop slot 0
        if (idx >= 0 && idx < *(s32*)mgr) {
            rec = *(u8**)(mgr + 4) + idx * 0xc8;
            u8* old = *(u8**)(rec + 0x88);
            if (old) {
                fn_801C849C(gParticleEffectMgr, old);
                *(u32*)(*(u8**)(mgr + 4) + idx * 0xc8 + 0x88) = 0;
                *(u32*)(*(u8**)(mgr + 4) + idx * 0xc8 + 0x68) = 0;
                *(u32*)(*(u8**)(mgr + 4) + idx * 0xc8 + 0xa8) = 0;
            } else if (*(u32*)(rec + 0x68) != 0) {
                *(u32*)(rec + 0x68) = 0;
                *(u32*)(*(u8**)(mgr + 4) + idx * 0xc8 + 0xa8) = 0;
            }
        }
        k = 0;
    }
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    *(u32*)(rec + 0x68 + k * 4) = effect;
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    *(s32*)(rec + 0xa8 + k * 4) = 1;
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    f32 pos[4];
    pos[0] = *(f32*)(rec + 0x5c);
    pos[1] = *(f32*)(rec + 0x60);
    pos[2] = *(f32*)(rec + 0x64);
    pos[3] = 0.0f;
    SpawnEffectAt(gParticleEffectMgr, *(u32*)(rec + 0x68 + k * 4), pos, (u8**)(rec + 0x88 + k * 4));
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    u8* eff = *(u8**)(rec + 0x88 + k * 4);
    if (eff == NULL) return;
    f32 px = *(f32*)(rec + 0x5c);
    f32 py = *(f32*)(rec + 0x60);
    f32 pz = *(f32*)(rec + 0x64);
    f32 pw = 0.0f;
    for (s32 i = 0; i < *(s32*)(eff + 0xc); i++) {
        u8* child = *(u8**)(eff + 0x14 + i * 4);
        if (child) {
            *(f32*)(child + 0x10) = px;
            *(f32*)(child + 0x14) = py;
            *(f32*)(child + 0x18) = pz;
            *(f32*)(child + 0x1c) = pw;
        }
    }
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    f32 q[4];
    f32 out[12];   // Basis_FromDirection writes a 3x4 basis (the orientation matrix), not four floats
    q[0] = *(f32*)(rec + 0x44);
    q[1] = *(f32*)(rec + 0x48);
    q[2] = *(f32*)(rec + 0x4c);
    q[3] = 0.0f;
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    Basis_FromDirection(*(u8**)(*(u8**)(rec + 0x88 + k * 4) + 0x14), q, out, 0.0f);
    rec = *(u8**)(mgr + 4) + idx * 0xc8;
    eff = *(u8**)(rec + 0x88 + k * 4);
    f32 a = *(f32*)(rec + 0x44);
    f32 b = *(f32*)(rec + 0x48);
    f32 c = *(f32*)(rec + 0x4c);
    f32 d = 0.0f;
    f32 v[4];
    v[0] = a;
    v[1] = b;
    v[2] = c;
    v[3] = d;
    s32 inRange = 0;
    if (a <= 0.0001f && a >= -0.0001f && b <= 0.0001f && b >= -0.0001f &&
        c <= 0.0001f && c >= -0.0001f && d <= 0.0001f && d >= -0.0001f) {
        inRange = 1;
    }
    if (inRange) {
        // Orientation is (near) zero: use the identity orientation.
        for (s32 i = 0; i < *(s32*)(eff + 0xc); i++) {
            u8* child = *(u8**)(eff + 0x14 + i * 4);
            if (child) {
                f32 id[4];
                id[0] = 0.0f;
                id[1] = 0.0f;
                id[2] = 1.0f;
                id[3] = 0.0f;
                ParticleEmitter_InitDirection(child, id);
            }
        }
    } else {
        for (s32 i = 0; i < *(s32*)(eff + 0xc); i++) {
            u8* child = *(u8**)(eff + 0x14 + i * 4);
            if (child) ParticleEmitter_InitDirection(child, v);
        }
    }
}

// 0x801ECDE8
// Removes the effect in slot with id a from the record idx of the effect list p (count at +0,
// records of 0xC8 bytes at +4: slot pointers at +0x88, ids at +0x68, extras at +0xA8, 8 slots).
// A live slot is released through the effect manager (immediate if non-zero); an empty slot just
// clears its id.
void AttachedEffects_RemoveById(u8* p, s32 idx, u32 a, s32 immediate) {
    if (idx < 0 || idx >= *(s32*)(p + 0x0)) return;
    s32 off = idx * 0xC8;
    u8* rec = *(u8**)(p + 0x4) + off;
    s32 found = -1;
    for (s32 k = 0; k < 8; k++) {
        if (*(s32*)(rec + 0x88 + k * 4) != 0 && a == *(u32*)(rec + 0x68 + k * 4)) found = k;
    }
    if (found == -1) return;

    s32 so = found * 4;
    u8* slot = *(u8**)(p + 0x4) + off + so;
    u8* item = *(u8**)(slot + 0x88);
    if (item != NULL) {
        if (immediate != 0) ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        else fn_801C849C(gParticleEffectMgr, item);
        *(s32*)(*(u8**)(p + 0x4) + off + so + 0x88) = 0;
        *(s32*)(*(u8**)(p + 0x4) + off + so + 0x68) = 0;
        *(s32*)(*(u8**)(p + 0x4) + off + so + 0xA8) = 0;
        return;
    }
    if (*(s32*)(slot + 0x68) != 0) {
        *(s32*)(slot + 0x68) = 0;
        *(s32*)(*(u8**)(p + 0x4) + off + so + 0xA8) = 0;
    }
}

// 0x801ECFA0
// Releases the 8 effect handles of the given entry (0xC8-byte entries, base at +4, count at +0):
// each non-null handle at +0x88 is returned to the effect manager and the slots cleared.
void AttachedEffects_ReleaseRecord(u8* arg0, s32 arg1) {
    if (arg1 >= 0 && arg1 < *(s32*)arg0) {
        s32 base = arg1 * 0xC8;
        s32 off = 0;
        for (s32 i = 0; i < 8; i++) {
            u8* h = *(u8**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x88);
            if (h != NULL) {
                ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, h);
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x88) = NULL;
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x68) = NULL;
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0xA8) = NULL;
            }
            off += 4;
        }
    }
}

// 0x801ED050
// For each entry of the list at +0x4 (count at +0, 0xC8-byte stride, 8 slots of
// 4 bytes), releases the item at +0x88 into the effect manager (or detaches it
// when flag is 0) and clears the item's +0x88, +0x68 and +0xA8 fields.
void AttachedEffects_ReleaseAll(u8* p, s32 flag) {
    s32 count = *(s32*)p;
    s32 base = 0;
    for (s32 i = 0; i < count; i++, base += 0xC8) {
        if (i < 0) {
            continue;
        }
        for (s32 k = 0; k < 8; k++) {
            u8* item = *(u8**)(*(u8**)(p + 0x4) + base + k * 4 + 0x88);
            if (item != NULL) {
                if (flag != 0) {
                    ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
                } else {
                    fn_801C849C(gParticleEffectMgr, item);
                }
                *(s32*)(*(u8**)(p + 0x4) + base + k * 4 + 0x88) = 0;
                *(s32*)(*(u8**)(p + 0x4) + base + k * 4 + 0x68) = 0;
                *(s32*)(*(u8**)(p + 0x4) + base + k * 4 + 0xA8) = 0;
            }
        }
    }
}

// 0x801ED1F8
// Searches `count` records (stride 0xC8, array at +4) for a u32 equal to `key` in the 8 words
// at record+0x68..0x84. Returns 1 if found, else 0.
s32 AttachedEffects_HasEffect(u8* arg0, u32 key) {
    s32 count = *(s32*)arg0;
    u8* rec = *(u8**)(arg0 + 4);
    for (s32 i = 0; i < count; i++) {
        for (s32 k = 0; k < 8; k++) {
            if (key == *(u32*)(rec + 0x68 + k * 4)) return 1;
        }
        rec += 0xC8;
    }
    return 0;
}
}

#include <math.h>

extern "C" {
extern f32 lbl_80384460[4];                  // 0x80384460 (vec4 constant)

extern u8  lbl_80348FF0[];

extern f32 lbl_805FFF08;

extern f32 lbl_805FFF0C;

void     SgList_Remove(void* p);                                                         // 0x801731C8

void SgList_Append(u8* list, u8* node);  // 0x8017323C
}

typedef void (*FreeFn)(void* p, void* heap);

extern "C" {

void  SgLight_Destroy(void* p);                                                           // 0x80173164
}

extern u8 gRenderObjectVtable[];

extern "C" {
void RenderObjectWorld_AddModelEx(void* arg0, void* arg1, s32 arg2);  // 0x80184314

void RenderObjectWorld_AddLightEx(void* arg0, void* arg1, s32 arg2);  // 0x80184490
}

extern "C" {
// 0x8016D818
// Release the three owned blocks at +0x18, +0x1C, +0x20 through the heap, then free arg0 itself.
void RenderObjectWorld_Free(u8* arg0) {
    if (*(u8**)(arg0 + 0x18) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x18), gSgMem);
        *(void**)(arg0 + 0x18) = NULL;
    }
    if (*(u8**)(arg0 + 0x1C) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x1C), gSgMem);
        *(void**)(arg0 + 0x1C) = NULL;
    }
    if (*(u8**)(arg0 + 0x20) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x20), gSgMem);
        *(void**)(arg0 + 0x20) = NULL;
    }
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
}
}

// 0x801842B0
// Returns the pointer 4 bytes before a3 (the header of a block), or NULL when a3 is NULL.
extern "C" u8* RenderObjectWorld_FromModelList(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return a3 - 0x4;
}

// 0x801842C8
// Returns the pointer 16 bytes before a3 (the header of a block), or NULL when a3 is NULL.
extern "C" u8* RenderObjectWorld_FromLightList(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return a3 - 0x10;
}

// 0x8018430C
extern "C" void RenderObjectWorld_AddModel(u8* a3, u8* a4) { RenderObjectWorld_AddModelEx(a3, a4, 0); }

extern "C" {
// 0x80184314
// Membership update of node+0xB8 in the list at arg0+4. The current owner (node+0xC0 - 4) is detached first when it
// is the list being updated; bit 2 of node+0xC mirrors whether the node is in the list (flag arg2 selects it).
void RenderObjectWorld_AddModelEx(void* arg0, void* arg1, s32 arg2) {
    u8* node = (u8*)arg1;
    u8* owner = *(u8**)(node + 0xC0);
    u8* prev = (owner != NULL) ? owner - 0x4 : NULL;
    s32 inList = (*(s32*)(node + 0xC) & 0x4) != 0;

    if (prev == (u8*)arg0 && ((arg2 != 0) == inList)) {
        return;
    }
    if (prev != NULL) {
        SgList_Remove(node + 0xB8);
        if (*(s32*)(node + 0xC) & 0x4) {
            *(s32*)(prev + 0x38) = *(s32*)(prev + 0x38) - 1;
        }
    }
    SgList_Append((u8*)arg0 + 0x4, node + 0xB8);
    if (arg2 != 0) {
        *(s32*)(node + 0xC) = *(s32*)(node + 0xC) | 0x4;
    } else {
        *(s32*)(node + 0xC) = *(s32*)(node + 0xC) & ~0x4;
    }
}
}

// 0x80184488
extern "C" void RenderObjectWorld_AddLight(u8* a3, u8* a4) { RenderObjectWorld_AddLightEx(a3, a4, 0); }

extern "C" {
// 0x80184490
// Same as RenderObjectWorld_AddModelEx for the second list: owner at node+0xC (owner - 0x10), flag halfword at +0x12, node at +4, list at arg0+0x10.
void RenderObjectWorld_AddLightEx(void* arg0, void* arg1, s32 arg2) {
    u8* node = (u8*)arg1;
    u8* owner = *(u8**)(node + 0xC);
    u8* prev = (owner != NULL) ? owner - 0x10 : NULL;
    s32 inList = (*(s16*)(node + 0x12) & 0x4) != 0;

    if (prev == (u8*)arg0 && ((arg2 != 0) == inList)) {
        return;
    }
    if (prev != NULL) {
        SgList_Remove(node + 0x4);
        if (*(s16*)(node + 0x12) & 0x4) {
            *(s32*)(prev + 0x3C) = *(s32*)(prev + 0x3C) - 1;
        }
    }
    SgList_Append((u8*)arg0 + 0x10, node + 0x4);
    if (arg2 != 0) {
        *(s16*)(node + 0x12) = (s16)(*(s16*)(node + 0x12) | 0x4);
    } else {
        *(s16*)(node + 0x12) = (s16)(*(s16*)(node + 0x12) & ~0x4);
    }
}

// 0x80185B4C
// Tears down a screen-set object: releases all nodes of the lists at +4 and +0x10 (decrementing the
// counters at +0x38/+0x3C), the object at +0x1C, then frees the object itself.
void RenderObjectWorld_Teardown(u8* arg0) {
    u8* n;
    while ((n = *(u8**)(arg0 + 0x4)) != NULL) {
        u8* node = n - 0xB8;
        if (*(s32*)(node + 0xC) & 4) {
            RenderObjectModel_Teardown(node);
        } else {
            u8* link = *(u8**)(node + 0xC0);
            u8* owner = (link != NULL) ? link - 4 : NULL;
            if (owner == arg0) {
                SgList_Remove(node + 0xB8);
                if (*(s32*)(node + 0xC) & 4) {
                    *(s32*)(arg0 + 0x38) = *(s32*)(arg0 + 0x38) - 1;
                }
            }
        }
    }
    *(s32*)(arg0 + 0x38) = 0;
    while ((n = *(u8**)(arg0 + 0x10)) != NULL) {
        u8* node = n - 4;
        if (*(s16*)(n + 0xE) & 4) {
            SgLight_Destroy(node);
        } else {
            u8* link = *(u8**)(node + 0xC);
            u8* owner = (link != NULL) ? link - 0x10 : NULL;
            if (owner == arg0) {
                SgList_Remove(node + 4);
                if (*(s16*)(node + 0x12) & 4) {
                    *(s32*)(arg0 + 0x3C) = *(s32*)(arg0 + 0x3C) - 1;
                }
            }
        }
    }
    *(s32*)(arg0 + 0x3C) = 0;
    if (*(s32*)(arg0 + 0x1C) != 0) {
        RenderObjectWorld_Free(arg0);
        *(s32*)(arg0 + 0x1C) = 0;
    }
    *(s32*)(arg0 + 0x0) = 0;
    (*(FreeFn*)(gSgMem + 4))(arg0, gSgMem);
}
}

// 0x801D9028
extern "C" void RenderObject_Construct(u8* a3) { *(void**)a3 = gRenderObjectVtable; }

extern "C" {
// 0x801D90A0
// Resets the transform record: type 2 at +0x8, unit scale at +0x38..+0x44, the constant
// quad from lbl_80348FF0 at +0xC..+0x18 and +0x1C..+0x28, and zeroes +0x2C/+0x34.
void RenderObject_Init(u8* arg0) {
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x8) = 2;
    *(f32*)(arg0 + 0x38) = lbl_805FFF08;
    *(f32*)(arg0 + 0x3C) = lbl_805FFF08;
    *(f32*)(arg0 + 0x40) = lbl_805FFF08;
    *(f32*)(arg0 + 0x44) = lbl_805FFF08;
    f32 c0 = *(f32*)(lbl_80348FF0 + 0x0);
    f32 c1 = *(f32*)(lbl_80348FF0 + 0x4);
    f32 c2 = *(f32*)(lbl_80348FF0 + 0x8);
    f32 c3 = *(f32*)(lbl_80348FF0 + 0xC);
    *(f32*)(arg0 + 0x1C) = c0;
    *(f32*)(arg0 + 0x20) = c1;
    *(f32*)(arg0 + 0x24) = c2;
    *(f32*)(arg0 + 0x28) = c3;
    *(f32*)(arg0 + 0xC) = c0;
    *(f32*)(arg0 + 0x10) = c1;
    *(f32*)(arg0 + 0x14) = c2;
    *(f32*)(arg0 + 0x18) = c3;
    *(s32*)(arg0 + 0x2C) = 0;
    *(f32*)(arg0 + 0x30) = lbl_805FFF0C;
}

// 0x801D9164
// Writes the 3x4 transform of the object (matrix at *(obj+0x34), or the one fn_801DA798 returns
// when the object's kind at +4 is 3) from translation pos (3 floats), scale (3 floats) and
// quaternion quat (x, y, z, w): rows 0..2 are the rotation rows scaled by sx, sy, sz and
// the translation fills +0x24..+0x2C.
void RenderObject_SetTransform(u8* obj, u8* pos, u8* scale, u8* quat) {
    u8* dest = *(u8**)(obj + 0x34);
    if (*(s32*)(obj + 0x4) == 3) dest = (u8*)fn_801DA798(obj);

    f32 x = *(f32*)(quat + 0x0), y = *(f32*)(quat + 0x4), z = *(f32*)(quat + 0x8), w = *(f32*)(quat + 0xC);
    f32 ex = 2.0f * x, ey = 2.0f * y, ez = 2.0f * z;
    f32 xx = ex * x, yy = ey * y, zz = ez * z;
    f32 zy = ez * y, xw = ex * w;
    f32 r00 = 1.0f - (yy + zz);
    f32 r11 = 1.0f - (xx + zz);
    f32 r12 = zy + xw;
    f32 r21 = zy - xw;
    f32 r22 = 1.0f - (xx + yy);
    f32 yw = ey * w, zx = ez * x, zw = ez * w, yx = ey * x;
    f32 r02 = zx - yw;
    f32 r20 = zx + yw;
    f32 r01 = yx + zw;
    f32 r10 = yx - zw;

    f32 sx = *(f32*)(scale + 0x0), sy = *(f32*)(scale + 0x4), sz = *(f32*)(scale + 0x8);
    f32 tx = *(f32*)(pos + 0x0), ty = *(f32*)(pos + 0x4), tz = *(f32*)(pos + 0x8);
    f32 zero = 0.0f;

    *(f32*)(dest + 0x00) = (r20 * zero) + ((r00 * sx) + (r10 * zero));
    *(f32*)(dest + 0x04) = (r21 * zero) + ((r01 * sx) + (r11 * zero));
    *(f32*)(dest + 0x08) = (r22 * zero) + ((r02 * sx) + (r12 * zero));
    *(f32*)(dest + 0x0C) = (r20 * zero) + ((r00 * zero) + (r10 * sy));
    *(f32*)(dest + 0x10) = (r21 * zero) + ((r01 * zero) + (r11 * sy));
    *(f32*)(dest + 0x14) = (r22 * zero) + ((r02 * zero) + (r12 * sy));
    *(f32*)(dest + 0x18) = (r20 * sz) + ((r00 * zero) + (r10 * zero));
    *(f32*)(dest + 0x1C) = (r21 * sz) + ((r01 * zero) + (r11 * zero));
    *(f32*)(dest + 0x20) = (r22 * sz) + ((r02 * zero) + (r12 * zero));
    *(f32*)(dest + 0x24) = tx;
    *(f32*)(dest + 0x28) = ty;
    *(f32*)(dest + 0x2C) = tz;
}

// 0x801D957C
// Copies the vec4 constant at lbl_80384460 into +0x48, +0x58 (and the +0x48 slot again),
// clears the flag bits at +0x6C bit 0x80 and +0x74 bits 0xE0, and zeroes the int at +0x70.
void RenderObjectDebug_Init(u8* arg0) {
    f32 v[4];

    v[0] = lbl_80384460[0];
    v[1] = lbl_80384460[1];
    v[2] = lbl_80384460[2];
    v[3] = lbl_80384460[3];
    *(s32*)(arg0 + 0x70) = 0;
    *(u8*)(arg0 + 0x6C) = (u8)(*(u8*)(arg0 + 0x6C) & 0x7F);
    *(f32*)(arg0 + 0x58) = v[0];
    *(f32*)(arg0 + 0x5C) = v[1];
    *(f32*)(arg0 + 0x60) = v[2];
    *(f32*)(arg0 + 0x64) = v[3];
    if (!(*(u8*)(arg0 + 0x74) & 0x80)) {
        *(f32*)(arg0 + 0x48) = v[0];
        *(f32*)(arg0 + 0x4C) = v[1];
        *(f32*)(arg0 + 0x50) = v[2];
        *(f32*)(arg0 + 0x54) = v[3];
    }
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x58);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x5C);
    *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x60);
    *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x64);
    *(u8*)(arg0 + 0x74) = (u8)(*(u8*)(arg0 + 0x74) & 0x1F);
}

// 0x801D964C
// Builds a 3x4 transform from a quaternion (arg3), scale (arg2) and position (arg1) and stores it
// at the matrix at +0x34 of arg0, plus the X scale at +0x68. The 4x4 temporaries on the stack come
// from the original matrix multiplies (identity/zero terms kept so the arithmetic matches).
void RenderObjectDebug_SetTransform(u8* arg0, u8* arg1, u8* arg2, u8* arg3) {
    f32 sp124, sp120, sp11C, sp118, sp114, sp110, sp10C, sp108, sp104, sp100, spFC, spF8;
    f32 spF4, spF0, spEC, spE8, spE4, spE0, spDC, spD8, spD4, spD0, spCC, spC8;
    f32 spC4, spC0, spBC, spB8, spB4, spB0, spAC, spA8, spA4, spA0, sp9C, sp98;
    f32 sp94, sp90, sp8C, sp88, sp84, sp80, sp7C, sp78, sp74, sp70, sp6C, sp68;
    f32 sp64, sp60, sp5C, sp58, sp54, sp50, sp4C, sp48, sp44, sp40, sp3C, sp38;
    f32 sp34, sp30, sp2C, sp28, sp24, sp20, sp1C, sp18, sp14, sp10, spC, sp8;
    f32 temp_f0_2, temp_f0_3, temp_f10, temp_f10_2, temp_f10_3, temp_f11, temp_f11_2, temp_f11_3, temp_f11_4;
    f32 temp_f12, temp_f12_2, temp_f13, temp_f1, temp_f1_2, temp_f1_3, temp_f1_4, temp_f21;
    f32 temp_f22, temp_f22_2, temp_f23, temp_f23_2, temp_f23_3, temp_f24, temp_f24_2, temp_f25;
    f32 temp_f29, temp_f0, temp_f2, temp_f2_2, temp_f2_3, temp_f2_4, temp_f2_5, temp_f30, temp_f31;
    f32 temp_f3, temp_f3_2, temp_f3_3, temp_f4, temp_f4_2, temp_f4_3, temp_f5, temp_f5_2;
    f32 temp_f6, temp_f6_2, temp_f6_3, temp_f7, temp_f7_2, temp_f7_3, temp_f8, temp_f8_2, temp_f8_3;
    f32 temp_f9, temp_f9_2, temp_f9_3;
    u8* temp_r4;
    u8* temp_r5;

    temp_f2 = 1.0f;
    temp_f29 = *(f32*)(arg2 + 0x0);
    temp_f30 = temp_f2 * temp_f29;
    sp40 = 0.0f;
    temp_f31 = temp_f2 * *(f32*)(arg2 + 0x4);
    temp_f13 = temp_f2 * *(f32*)(arg2 + 0x8);
    sp3C = 0.0f;
    sp38 = 1.0f;
    sp98 = 1.0f;
    sp9C = 0.0f;
    spA0 = 0.0f;
    sp4C = 0.0f;
    sp44 = 0.0f;
    sp48 = 1.0f;
    spA4 = 0.0f;
    spA8 = 1.0f;
    spAC = 0.0f;
    sp54 = 0.0f;
    sp50 = 0.0f;
    sp58 = 1.0f;
    spB0 = 0.0f;
    spB4 = 0.0f;
    spB8 = 1.0f;
    sp64 = 0.0f;
    sp60 = 0.0f;
    sp5C = 0.0f;
    spBC = 0.0f;
    spC0 = 0.0f;
    spC4 = 0.0f;
    spCC = 0.0f;
    spD0 = 0.0f;
    spD4 = 0.0f;
    spDC = 0.0f;
    spE0 = 0.0f;
    spE4 = 0.0f;
    spEC = 0.0f;
    spF0 = 0.0f;
    spF4 = 0.0f;
    spC8 = temp_f30;
    spD8 = temp_f31;
    spE8 = temp_f13;
    temp_f3 = *(f32*)(arg3 + 0x4);
    temp_f2_2 = *(f32*)(arg3 + 0x8);
    temp_f4 = 2.0f * temp_f3;
    temp_f8 = *(f32*)(arg3 + 0x0);
    temp_f0 = 2.0f * temp_f2_2;
    temp_f7 = *(f32*)(arg3 + 0xC);
    temp_f1 = 2.0f * temp_f8;
    sp34 = 0.0f;
    temp_f6 = temp_f4 * temp_f3;
    sp30 = 0.0f;
    temp_f5 = temp_f0 * temp_f2_2;
    temp_f11 = temp_f0 * temp_f7;
    sp2C = 0.0f;
    temp_f10 = temp_f4 * temp_f8;
    sp11C = 0.0f;
    temp_f25 = temp_f4 * temp_f7;
    temp_f22 = temp_f10 - temp_f11;
    sp120 = 0.0f;
    temp_f23 = 1.0f - (temp_f6 + temp_f5);
    temp_f12 = temp_f10 + temp_f11;
    sp124 = 0.0f;
    temp_f9 = temp_f0 * temp_f8;
    temp_f24 = temp_f1 * temp_f8;
    sp8 = temp_f23;
    temp_f8_2 = temp_f9 + temp_f25;
    spF8 = temp_f23;
    temp_f11_2 = temp_f9 - temp_f25;
    sp14 = temp_f22;
    temp_f7_2 = temp_f1 * temp_f7;
    spC = temp_f12;
    temp_f10_2 = 1.0f - (temp_f24 + temp_f5);
    temp_f6_2 = 1.0f - (temp_f24 + temp_f6);
    sp10 = temp_f11_2;
    temp_f4_2 = temp_f22 * 0.0f;
    spFC = temp_f12;
    temp_f5_2 = temp_f8_2 * 0.0f;
    sp100 = temp_f11_2;
    temp_f2_3 = temp_f23 * 0.0f;
    temp_f1_2 = temp_f0 * temp_f3;
    sp18 = temp_f10_2;
    temp_f23_2 = temp_f5_2 + ((temp_f23 * temp_f30) + temp_f4_2);
    sp104 = temp_f22;
    temp_f9_2 = temp_f1_2 + temp_f7_2;
    temp_f7_3 = temp_f1_2 - temp_f7_2;
    sp108 = temp_f10_2;
    temp_f3_2 = temp_f5_2 + (temp_f2_3 + (temp_f22 * temp_f31));
    sp20 = temp_f8_2;
    sp1C = temp_f9_2;
    sp10C = temp_f9_2;
    sp24 = temp_f7_3;
    sp28 = temp_f6_2;
    sp110 = temp_f8_2;
    sp114 = temp_f7_3;
    sp118 = temp_f6_2;
    sp68 = temp_f23_2;
    sp74 = temp_f3_2;
    temp_r5 = *(u8**)(arg0 + 0x34);
    temp_f21 = temp_f10_2 * 0.0f;
    temp_f24_2 = temp_f9_2 * 0.0f;
    *(f32*)(temp_r5 + 0x0) = temp_f23_2;
    temp_f23_3 = temp_f12 * 0.0f;
    temp_f1_3 = temp_f7_3 * 0.0f;
    temp_f0_2 = temp_f6_2 * 0.0f;
    temp_f22_2 = temp_f1_3 + ((temp_f12 * temp_f30) + temp_f21);
    temp_f10_3 = temp_f0_2 + ((temp_f11_2 * temp_f30) + temp_f24_2);
    temp_f2_4 = temp_f2_3 + temp_f4_2;
    *(f32*)(temp_r5 + 0x4) = temp_f22_2;
    temp_f11_3 = temp_f11_2 * 0.0f;
    *(f32*)(temp_r5 + 0x8) = temp_f10_3;
    temp_f12_2 = temp_f23_3 + temp_f21;
    temp_f4_3 = temp_f11_3 + temp_f24_2;
    *(f32*)(temp_r5 + 0xC) = temp_f3_2;
    sp6C = temp_f22_2;
    temp_f11_4 = temp_f1_3 + (temp_f23_3 + (temp_f10_2 * temp_f31));
    sp70 = temp_f10_3;
    temp_f8_3 = temp_f0_2 + (temp_f11_3 + (temp_f9_2 * temp_f31));
    temp_f9_3 = (temp_f8_2 * temp_f13) + temp_f2_4;
    *(f32*)(temp_r5 + 0x10) = temp_f11_4;
    *(f32*)(temp_r5 + 0x14) = temp_f8_3;
    *(f32*)(temp_r5 + 0x18) = temp_f9_3;
    temp_f6_3 = (temp_f7_3 * temp_f13) + temp_f12_2;
    temp_f2_5 = (temp_f6_2 * temp_f13) + temp_f4_3;
    sp80 = temp_f9_3;
    temp_f3_3 = 0.0f + (temp_f5_2 + temp_f2_4);
    *(f32*)(temp_r5 + 0x1C) = temp_f6_3;
    temp_f1_4 = 0.0f + (temp_f1_3 + temp_f12_2);
    temp_f0_3 = 0.0f + (temp_f0_2 + temp_f4_3);
    *(f32*)(temp_r5 + 0x20) = temp_f2_5;
    *(f32*)(temp_r5 + 0x24) = temp_f3_3;
    *(f32*)(temp_r5 + 0x28) = temp_f1_4;
    *(f32*)(temp_r5 + 0x2C) = temp_f0_3;
    temp_r4 = *(u8**)(arg0 + 0x34);
    sp8C = temp_f3_3;
    *(f32*)(temp_r4 + 0x24) = *(f32*)(arg1 + 0x0);
    *(f32*)(temp_r4 + 0x28) = *(f32*)(arg1 + 0x4);
    *(f32*)(temp_r4 + 0x2C) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0x68) = temp_f29;
    sp78 = temp_f11_4;
    sp84 = temp_f6_3;
    sp90 = temp_f1_4;
    sp7C = temp_f8_3;
    sp88 = temp_f2_5;
    sp94 = temp_f0_3;
}
}

// 0x801D9AD4
// Clears the word at +0x48 and the byte at +0x50.
extern "C" void RenderObjectLight_Init(u8* a3) {
    *(s32*)(a3 + 0x48) = 0;
    *(u8*)(a3 + 0x50) = 0;
}

extern "C" {
u8*      RenderObjectWorld_FromLightList(u8* a);                                 // 0x801842C8

void     RenderObjectWorld_RemoveLight(u8* a, u8* b);                          // 0x80184590
}

extern "C" {
// 0x8017385C
// Clears +0x60 of the record, then tail-calls the free function at +4 of the heap object (gSgMem).
void fn_8017385C(void* p) {
    *(s32*)((u8*)p + 0x60) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x801DAA74
// If the owner pointer at a+0x4C matches the owner of b's node (+0x48) and the node type at
// +0x10 is 1 or 2, calls RenderObjectWorld_RemoveLight on them.
void RenderObjectWorld_RemoveObjectLight(u8* a, u8* b) {
    u8* owner;
    u8* node;
    s16 type;

    owner = *(u8**)(a + 0x4C);
    if (owner == NULL) {
        return;
    }
    node = *(u8**)(b + 0x48);
    if (node == NULL) {
        return;
    }
    if (RenderObjectWorld_FromLightList(*(u8**)(node + 0xC)) != owner) {
        return;
    }
    type = *(s16*)(node + 0x10);
    if (type == 1 || type == 2) {
        RenderObjectWorld_RemoveLight(owner, node);
    }
}
}
