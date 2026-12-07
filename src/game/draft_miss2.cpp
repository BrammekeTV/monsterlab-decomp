// Miscellaneous functions from the second "missing" draft batch: audio pause, prop state and
// animation, UI screen script callbacks, UIText, effect lookup, camera matrix, small allocator.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/view.h"
#include "game/character.h"

typedef void (*VFn)(void*);

extern "C" {
// script_callbacks.h is not included: its SetPropState / PlayCharacterAnimation take u32 for pointers.
void  BufferFree(void* p);                                       // 0x801D4980

void* EventPost(s32 id, void* sender);                           // 0x801F3918

s32   PlaySoundAt(void* sound, int a, const void* pos, int b);   // 0x80209ABC
void  PropPlayFx(void* prop, void* fx);                          // 0x801254F8

int   SysSprintf(char* buf, const char* fmt, ...);               // 0x80142EFC
s32 TriggerDoAction(void* action, void* a1, void* a2);         // 0x801E0054
BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408

void  Prop_SetState(u8* prop, u32 state, f32 t);                   // 0x800699E4
void  Prop_Kill(u8* prop);                                     // 0x80069EEC
void  PropBlast_Trigger(u8* prop, u8* data, s32 a, s32 b);             // 0x801225F4
void  fn_8012F33C(u8* p);                                        // 0x8012F33C
void  Basis_Orthonormalize(f32* m);                                       // 0x80144C60
void  fn_80154294(void);                                         // 0x80154294
void  fn_80154318(void);                                         // 0x80154318
void  fn_8016E304(void* cam);                                    // 0x8016E304
void  fn_8016FB20(void* cam);                                    // 0x8016FB20
void  CameraStack_Pop(void* cam);                                    // 0x80170044
void  AnimActor_Destroy(void* p);                                      // 0x8018A78C
void  AnimActor_Update(u8* obj, f32 t);                               // 0x8018A948
void  AnimPlayerRestart(void* p);                                      // 0x8018C3D0

s32 AnimSet_BindSubAnim(u8* p, u8* obj, u8* target);                     // 0x801AC51C
void  fn_801ACB98(void* p);                                      // 0x801ACB98
void  EntityGroups_Free(void* p);                                      // 0x801B1668
void  fn_801C83AC(u8* mgr, u8* item);                            // 0x801C83AC
void  fn_801C849C(u8* mgr, u8* item);                            // 0x801C849C
void* MemAllocCounted(s32 n);                                        // 0x801D40E0
void  Camera_BuildViewMatrix(void* cam, const f32* mtx);                    // 0x801D6A4C
void  fn_801E839C(u8* p);                                        // 0x801E839C

void* fn_801EEB20(u8* pool, u32 size);                           // 0x801EEB20
void  fn_801EF070(u8* pool, void* p);                            // 0x801EF070
void  EffectRows_FreeAllItems(void* p);                                      // 0x801ED130
void  SoundVoiceHandle_Release(s32 handle);                                   // 0x8020A398

void* AudioListeners_Reset(void* v);                                      // 0x80209814
BOOL SpawnEffectAtPos(u8* mgr, u8* effect, const f32* pos, u8** owner);   // 0x801C81D8

extern "C++" s32   gZoneResourceSize;  // 0x805FB94C
extern "C++" View* gMainView;          // 0x805FB75C
extern u8   gWorldState[];             // 0x803E6D00

extern u8   gParticleEffectMgr[];            // 0x8047C760 (effect manager)
extern u8   lbl_8047CAC0[];            // 0x8047CAC0 (small-block pool)
extern u8   gCameraMatrixCopy[];            // 0x8047D318 (camera matrix copy, 12 floats)

extern u8   gGXCopyFilter;              // 0x805F9212 (copy filter value)
extern u32  gViewMatrixMode;              // 0x805F9614

extern u8   gGXShadowFlags;              // 0x805FB50C (GX shadow flags byte)
extern void* gCurrentCamera;             // 0x805FB5F8
extern s32  gAllocCountHi;              // 0x805FB7B0 (alloc count, high word)
extern s32  gAllocCountLo;              // 0x805FB7B4 (alloc count, low word)
extern s32  gFreeCountHi;              // 0x805FB7B8 (free count, high word)
extern s32  gFreeCountLo;              // 0x805FB7BC (free count, low word)
extern s32  gAllocBytesHi;              // 0x805FB7C0 (allocated bytes, high word)
extern s32  gAllocBytesLo;              // 0x805FB7C4 (allocated bytes, low word)
extern u8   lbl_805FB7A8[];            // 0x805FB7A8 (flags, second word at +4: spare pool enabled)

extern void* gVoiceSfxHandle;             // 0x805FBBAC (voice SFX handle)
extern void* lbl_805FB964;             // 0x805FB964 (movie player)
extern s32  lbl_805FB970;              // 0x805FB970 (movie player active flag)

}

extern "C" {

// 0x80069350
// Starts anim `anim` (clamped to >= 0) of the prop's anim def table. a2 != 0 sets prop flag 0x80
// and clears bit 2 of the sub-object flags, otherwise the reverse; a3 != 0 also clears bit 4 of the
// animation object's +0xF0 and calls AnimPlayerRestart. Logs (into a stack buffer) when the table or
// the anim is missing.
void PropPlayAnim(u8* prop, s32 anim, s32 a2, s32 a3) {
    char buf[0x58];
    u8* def = *(u8**)(prop + 0x9C);
    u8* table = *(u8**)(def + 0x48);
    if (table == NULL) {
        SysSprintf(buf, "ERROR - attempt to animate prop (%s) without anim def table ...\n", prop + 0x108);
        return;
    }
    if (anim < 0) anim = 0;
    u8* clip = *(u8**)(table + 0xC) + anim * 0x44;
    if (clip == NULL) {
        SysSprintf(buf, "ERROR - unable to find anim [%d] for prop (%s) ...\n", anim, prop + 0x108);
        return;
    }
    *(u8*)(*(u8**)(prop + 0x4) + 0x39) = (u8)anim;
    *(u32*)(prop + 0x15C) &= ~1u;
    AnimSet_BindSubAnim(clip, *(u8**)(prop + 0xA0), prop);
    if (a2 != 0) {
        *(u32*)(prop + 0x15C) |= 0x80;
        *(u32*)(*(u8**)(prop + 0x4) + 0x2C) &= ~2u;
        *(s32*)(*(u8**)(prop + 0xA0) + 0xF0) = 0;
    } else {
        *(u32*)(prop + 0x15C) &= ~0x80u;
        *(u32*)(*(u8**)(prop + 0x4) + 0x2C) |= 2;
        *(s32*)(*(u8**)(prop + 0xA0) + 0xF0) = 8;
    }
    if (a3 != 0) {
        u8* a = *(u8**)(prop + 0xA0);
        *(u32*)(a + 0xF0) &= ~0x10u;
        AnimPlayerRestart(*(void**)(prop + 0xA0));
    }
    AnimActor_Update(*(u8**)(prop + 0xA0), 0.0f);   // lbl_805FD4E8
}

// 0x801452A8
// Y axis (second column) of the rotation quaternion. (The original also builds the full matrix
// in dead stack slots.)
Vec3 QuatGetAxisY(const Quat* q) {
    f32 x = q->x, y = q->y, z = q->z, w = q->w;
    f32 x2 = 2.0f * x;
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    f32 xx = x2 * x;
    f32 zz = z2 * z;
    f32 xw = x2 * w;
    f32 zy = z2 * y;
    f32 yx = y2 * x;
    f32 zw = z2 * w;
    Vec3 r;
    r.z = zy + xw;
    r.y = 1.0f - (xx + zz);
    r.x = yx - zw;
    return r;
}

// 0x801D6814
// Stores the 3x4 camera matrix into gCameraMatrixCopy and applies it to the main view. Unless
// gViewMatrixMode is set (then Camera_BuildViewMatrix does it), the matrix is rearranged (rotation rows swapped
// into Basis_Orthonormalize's layout), negated in the 2x3 axis blocks, copied into the view at +0x00..+0x2C
// and fn_8016E304 is run. Afterwards the view is refreshed and two BP register writes are sent.
void CameraSetMatrix(void* camera, const f32 mtx[3][4]) {
    const f32* m = (const f32*)mtx;
    f32 v[12];
    for (s32 i = 0; i < 12; i++) v[i] = m[i];
    f32* dst = (f32*)gCameraMatrixCopy;
    for (s32 i = 0; i < 12; i++) dst[i] = v[i];
    u8* cam = (u8*)gMainView;
    if (gViewMatrixMode != 0) {
        Camera_BuildViewMatrix(cam, dst);
    } else {
        f32 t[12];
        t[0] = v[3];  t[1] = v[4];  t[2] = v[5];
        t[3] = v[6];  t[4] = v[7];  t[5] = v[8];
        t[6] = v[0];  t[7] = v[1];  t[8] = v[2];
        t[9] = v[9];  t[10] = v[10]; t[11] = v[11];
        Basis_Orthonormalize(t);
        t[0] = -t[0]; t[1] = -t[1]; t[2] = -t[2];
        t[6] = -t[6]; t[7] = -t[7]; t[8] = -t[8];
        f32* out = (f32*)cam;
        for (s32 i = 0; i < 12; i++) out[i] = t[i];
        fn_8016E304(cam);
    }
    if (gCurrentCamera != NULL) CameraStack_Pop(gMainView);
    fn_8016FB20(gMainView);
    fn_80154294();
    fn_80154318();
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x410004A0u;
    gGXShadowFlags |= 8;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
}

// 0x801D41CC
// Small-block allocator: bumps the 64-bit allocation count and byte total, then allocates from
// the primary pool, falling back to the spare pool (pool + 0x394) when enabled.
void* MemAllocSmall(u32 size) {
    u32 cntLo = (u32)gAllocCountLo;
    u32 cntHi = (u32)gAllocCountHi;
    u32 newCntLo = cntLo + 1;
    u32 newCntHi = cntHi + (newCntLo < cntLo ? 1u : 0u);
    u32 byteLo = (u32)gAllocBytesLo;
    u32 byteHi = (u32)gAllocBytesHi;
    u32 newByteLo = byteLo + size;
    u32 newByteHi = byteHi + (newByteLo < byteLo ? 1u : 0u);
    gAllocCountLo = (s32)newCntLo;
    gAllocCountHi = (s32)newCntHi;
    gAllocBytesLo = (s32)newByteLo;
    gAllocBytesHi = (s32)newByteHi;
    void* p = fn_801EEB20(lbl_8047CAC0, size);
    if (p == NULL && *(s32*)(lbl_805FB7A8 + 4) != 0) {
        p = fn_801EEB20(lbl_8047CAC0 + 0x394, size);
    }
    return p;
}

// 0x801D4340
// Small-block free: bumps the 64-bit free count, ignores NULL, and releases p to whichever pool
// (primary, or spare at +0x394 when enabled) owns the address range.
void MemFreeSmall(void* p) {
    u32 cntLo = (u32)gFreeCountLo;
    u32 cntHi = (u32)gFreeCountHi;
    u32 newLo = cntLo + 1;
    gFreeCountLo = (s32)newLo;
    gFreeCountHi = (s32)(cntHi + (newLo < cntLo ? 1u : 0u));
    if (p == NULL) return;
    u8* a = (u8*)p;
    if (a >= *(u8**)(lbl_8047CAC0 + 0x37C) - 0x10 && a < *(u8**)(lbl_8047CAC0 + 0x384)) {
        fn_801EF070(lbl_8047CAC0, p);
        return;
    }
    if (*(s32*)(lbl_805FB7A8 + 4) == 0) return;
    if (a >= *(u8**)(lbl_8047CAC0 + 0x710) - 0x10 && a < *(u8**)(lbl_8047CAC0 + 0x718)) {
        fn_801EF070(lbl_8047CAC0 + 0x394, p);
    }
}

// 0x8006BB3C
// Script callback: sets prop state `state` (byte at sub+0x35). Posts event 0x1F unless the sub flag
// 0x04000000 is set. If the state changes: state 0 with a2 == 0 plays the def's fx and sound,
// releases the effect and sound handle; otherwise only releases them. A state below the limit at
// +0x1A4 triggers the enter/leave actions and Prop_SetState (returns 1); otherwise Prop_Kill runs.
// Returns the old state when unchanged or out of range.
ScriptValue SetPropState(u8* prop, u32 state, s32 a2) {
    u8* sub = *(u8**)(prop + 0x4);
    if (!(*(u32*)(sub + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x1F, prop);
        if (ev != NULL) {
            *(u32*)(ev + 0x4) = state;
            *(s32*)(ev + 0x8) = a2;
        }
    }
    u8 old = *(u8*)(*(u8**)(prop + 0x4) + 0x35);
    if (old == state) return (ScriptValue)old;

    if (a2 == 0) {
        u8* def = *(u8**)(prop + 0x9C);
        if (def != NULL) {
            void* fx = *(void**)(def + 0xB4);
            if (fx != NULL) PropPlayFx(prop, fx);
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = AudioListeners_Reset(v);
                gVoiceSfxHandle = v;
            }
            PlaySoundAt(*(void**)(def + 0xB8), 0, *(u8**)(prop + 0x4), 0);
            s8 volume = (s8)*(u8*)(def + 0xC0);
            if (volume > 0) PropBlast_Trigger(prop, *(u8**)(prop + 0x4), 0, volume);
            u8* item = *(u8**)(prop + 0xA8);
            if (item != NULL) {
                fn_801C849C(gParticleEffectMgr, item);
                *(void**)(prop + 0xA8) = NULL;
            }
            EffectRows_FreeAllItems(prop + 0x94);
            s32 handle = *(s32*)(prop + 0xAC);
            if (handle != -1) {
                SoundVoiceHandle_Release(handle);
                *(s32*)(prop + 0xAC) = -1;
            }
        }
    } else {
        u8* item = *(u8**)(prop + 0xA8);
        if (item != NULL) {
            fn_801C849C(gParticleEffectMgr, item);
            *(void**)(prop + 0xA8) = NULL;
        }
        s32 handle = *(s32*)(prop + 0xAC);
        if (handle != -1) {
            SoundVoiceHandle_Release(handle);
            *(s32*)(prop + 0xAC) = -1;
        }
    }

    if (state < *(u32*)(prop + 0x1A4)) {
        f32 t = 0.0f;   // lbl_805FD4E8
        if (*(s32*)(prop + 0xA0) != 0) {
            t = (f32)*(u8*)(*(u8**)(prop + 0x4) + 0x38) / 255.0f;   // lbl_805FD4F0
        }
        u8* def = *(u8**)(prop + 0x9C);
        if (def != NULL && ((*(u32*)(def + 0x94) >> 27) & 0xF)) TriggerDoAction(def + 0x94, prop, NULL);
        if ((*(u32*)(prop + 0x64) >> 27) & 0xF) TriggerDoAction(prop + 0x64, prop, NULL);
        Prop_SetState(prop, state, t);
        def = *(u8**)(prop + 0x9C);
        if (def != NULL && ((*(u32*)(def + 0x98) >> 27) & 0xF)) TriggerDoAction(def + 0x98, prop, NULL);
        if ((*(u32*)(prop + 0x68) >> 27) & 0xF) TriggerDoAction(prop + 0x68, prop, NULL);
        *(f32*)(*(u8**)(prop + 0x4) + 0x24) = *(f32*)(*(u8**)(prop + 0x9C) + 0x24);
        *(f32*)(prop + 0x158) = *(f32*)(*(u8**)(prop + 0x9C) + 0x24);
        return 1;
    }
    Prop_Kill(prop);
    return (ScriptValue)old;
}

// 0x801B4520
// Tears down an object's owned resources: base cleanup of the sub-record at +0xFC, then free the
// buffers at +0x8C, +0x90 (virtual slot 0x10 first), +0xA4, release the item at +0xA8 and the
// handle at +0xAC (-1 when none), destroy and free every node of the list at +0xB0 (node +4 is
// the object, virtual slot 0x40, node +8 the next), run fn_8012F33C, free +0xA0 and clear +4.
void Entity_Teardown(u8* arg0) {
    fn_801E839C(arg0 + 0xFC);
    if (*(void**)(arg0 + 0x8C) != NULL) {
        EntityGroups_Free(*(void**)(arg0 + 0x8C));
        BufferFree(*(void**)(arg0 + 0x8C));
        *(void**)(arg0 + 0x8C) = NULL;
    }
    void* obj = *(void**)(arg0 + 0x90);
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x10))(obj);
        BufferFree(*(void**)(arg0 + 0x90));
        *(void**)(arg0 + 0x90) = NULL;
    }
    if (*(void**)(arg0 + 0xA4) != NULL) {
        fn_801ACB98(*(void**)(arg0 + 0xA4));
        BufferFree(*(void**)(arg0 + 0xA4));
        *(void**)(arg0 + 0xA4) = NULL;
    }
    u8* item = *(u8**)(arg0 + 0xA8);
    if (item != NULL) {
        fn_801C83AC(gParticleEffectMgr, item);
        *(void**)(arg0 + 0xA8) = NULL;
    }
    s32 handle = *(s32*)(arg0 + 0xAC);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(arg0 + 0xAC) = -1;
    }
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* cur = node;
        node = *(u8**)(cur + 0x8);
        void* o = *(void**)(cur + 0x4);
        (*(VFn*)(*(u8**)o + 0x40))(o);
        BufferFree(o);
        BufferFree(cur);
    }
    *(void**)(arg0 + 0xB0) = NULL;
    fn_8012F33C(arg0);
    if (*(void**)(arg0 + 0xA0) != NULL) {
        AnimActor_Destroy(*(void**)(arg0 + 0xA0));
        BufferFree(*(void**)(arg0 + 0xA0));
        *(void**)(arg0 + 0xA0) = NULL;
    }
    if (*(s32*)(arg0 + 0x4) != 0) *(s32*)(arg0 + 0x4) = 0;
}

// 0x801B7198
// Resolves a packed 20-bit handle (word at arg0) to a pointer in the world's zone resources:
// bit 19 = valid, bit 18 selects the table (+0x94 count / +0x120 array, or +0x98 / +0x12C),
// the zone index is bits 16-17 (or bits 7-15 when those are 3) and the entry index bits 2-15
// (or bits 2-6). Returns NULL when invalid, the zone is not loaded or the index is out of range.
void* EntityHandle_Resolve(void* arg0, s32 arg1) {
    u32 w = *(u32*)arg0;
    if (!((w >> 19) & 1)) return NULL;
    u32 mode = (w >> 16) & 3;
    u32 zone = mode;
    if (mode == 3) zone = (w >> 7) & 0x1FF;
    s32 index = (w >> 2) & 0x3FFF;
    if (mode == 3) index = (w >> 2) & 0x1F;
    if (*(u8*)(gWorldState + 4) != 0 && ZoneIsLoaded(gWorldState, (s32)zone) != 0) {
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;   // the world block's zone resources
        if ((w >> 18) & 1) {
            if (index < *(s32*)(z + 0x94)) return *(void**)(*(u8**)(z + 0x120) + index * 4);
        } else {
            if (index < *(s32*)(z + 0x98)) return *(void**)(*(u8**)(z + 0x12C) + index * 4);
        }
    }
    return NULL;
}

// 0x801C80E0
// Looks up the effect record with id `effect` in the manager's effect table (manager +0x1C ->
// table +0x10, count +0xC, 0xEC bytes per record, id in the first word; binary search when the
// table byte +0x14 says it is sorted, else linear) and spawns it at pos. Does nothing when the
// id is not found. (The asm returns SpawnEffectAtPos' pointer, or 0; declared void like its callers.)
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner) {
    if (effect == 0) return 0;
    u8* db = *(u8**)((u8*)fxMgr + 0x1C);
    s32 count = *(s32*)(db + 0xC);
    s32 found;
    if (*(u8*)(db + 0x14) != 0) {
        s32 lo = -1;
        s32 hi = count;
        while (hi - lo > 1) {
            s32 mid = (hi + lo) / 2;
            u32 key = *(u32*)(*(u8**)(db + 0x10) + mid * 0xEC);
            if (effect <= key) hi = mid;
            if (effect > key) lo = mid;
        }
        // The original reads the record at `hi` even when hi == count; that is guarded here.
        if (hi < count && effect == *(u32*)(*(u8**)(db + 0x10) + hi * 0xEC)) found = hi;
        else found = -1;
    } else {
        found = -1;
        for (s32 i = 0; i < count; i++) {
            if (effect == *(u32*)(*(u8**)(db + 0x10) + i * 0xEC)) {
                found = i;
                break;
            }
        }
    }
    u8* rec = NULL;
    if (found >= 0) rec = *(u8**)(db + 0x10) + found * 0xEC;
    if (rec == NULL) return 0;
    return SpawnEffectAtPos((u8*)fxMgr, (u8*)rec, pos, owner);
}

// 0x801F5220
// While networking is on, returns the network driver virtual slot 0x38 (server or offline);
// otherwise 1.
BOOL NetDriver_IsServerOrOffline(void) {
    if (lbl_805FB970 != 0) {
        return (*(BOOL (**)(void*))(*(u8**)lbl_805FB964 + 0x38))(lbl_805FB964);
    }
    return 1;
}

}  // extern "C"
