// Misc decompiled functions: RNG (Mersenne Twister), matrix stack push, fade quad draw,
// character facing, ... Verified against the asm (tools/dump.sh).
#include <math.h>
#include <string.h>

#include "revolution.h"
#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/character.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  EntitySyncTransform(void* entity, int a);                // 0x801B4F4C

u32   StringHash(const char* s);

void  LT_RefreshSlotHighlights(u8* mgr);                                    // 0x8001D4FC
void  LimbRelease(u8* p);                                      // 0x8003DCE0
void* LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);   // 0x8003DDE8
void  CharacterSetLimb(u8* p, s32 idx, u8* elem);                 // 0x8004C718
BOOL  CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);    // 0x8004D3F8
u8*   Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);                  // 0x8004EDD0

void  fn_801443B0(f32* m);                                     // 0x801443B0 (matrix op, result unused)
void  fn_8014474C(u8* src, f32* out);                          // 0x8014474C

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);            // 0x80145F9C

void  fn_8016A2B8(u8* p);                                      // 0x8016A2B8
void  AnimTrack_ResolveKeyPointers(u8* p);                                      // 0x8016A3F8
void  AnimTrack_SeekKeys(u8* p);                                      // 0x8016A43C
void  AnimPose_Reset(u8* p);                                      // 0x8016A570
void  AnimPose_Copy(u8* player, u8* track);                      // 0x8016B478
u8*   AnimPose_Alloc(s32 a, s32 b);                             // 0x8016B50C

void  AnimActor_Update(u8* obj, f32 t);                             // 0x8018A948
f32   AnimActor_AlignPhase(u8* obj, f32* a, f32* b);                    // 0x8018AF28

void  fn_801B55F4(u8* obj, u8* out, s32 idx);                  // 0x801B55F4

extern const char lbl_80355530[];   // 0x80355530
extern const char gStrHanging[];   // 0x805F8270 ("hanging")
extern s32 gCombatPartZoneLoaded[];          // 0x803C4E28

extern u32 gRngMag01[];          // 0x805FA0F0 (MT19937 mag01 table)
extern u8* lbl_805FAF78;            // 0x805FAF78
extern s32 lbl_805FB034;            // 0x805FB034

extern u8* gSaveSystem;            // 0x805FBBE0

}

extern "C" {

extern "C" {
void AnimTrack_Sample(u8* a);  // 0x8016A788
}

// 0x80220C8C
// Mersenne Twister (MT19937) step. State: 624 words at +0, position at +0x9C0 (0x271 = not
// seeded yet, seed in +0x9C4, which is expanded with an LCG first), tempered output.
u32 RngNext(void* rng) {
    u32* mt = (u32*)rng;
    s32 pos = *(s32*)((u8*)rng + 0x9C0);
    if (pos >= 0x270) {
        if (pos == 0x271) {
            u32 seed = *(u32*)((u8*)rng + 0x9C4);
            for (s32 i = 0; i < 0x270; i++) {
                mt[i] = seed & 0xFFFF0000u;
                seed = seed * 0x10DCDu + 1;
                mt[i] |= seed >> 16;
                seed = seed * 0x10DCDu + 1;
            }
            *(s32*)((u8*)rng + 0x9C0) = 0x270;
            *(u32*)((u8*)rng + 0x9C4) = seed + 1;
        }
        for (s32 i = 0; i < 0x26F; i++) {
            u32 y = (mt[i] & 0x80000000u) | (mt[i + 1] & 0x7FFFFFFFu);
            u32 m = (i < 227) ? mt[i + 397] : mt[i - 227];
            mt[i] = m ^ (y >> 1) ^ gRngMag01[y & 1];
        }
        u32 y = (mt[0x26F] & 0x80000000u) | (mt[0] & 0x7FFFFFFFu);
        *(s32*)((u8*)rng + 0x9C0) = 0;
        mt[0x26F] = mt[396] ^ (y >> 1) ^ gRngMag01[y & 1];
    }
    pos = *(s32*)((u8*)rng + 0x9C0);
    *(s32*)((u8*)rng + 0x9C0) = pos + 1;
    u32 y = mt[pos];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680u;
    y ^= (y << 15) & 0xEFC60000u;
    return y ^ (y >> 18);
}

typedef void* (*MgrVFn0)(void*);
typedef void* (*MgrVFn1)(void*, s32);
typedef void (*MgrVFn2)(void*, s32, void*);

// Unhooks the part at mgr slot idx: resets the part pointer, re-registers the part's template
// (virtual slot 0xCC), and un-hangs the figure ("hanging" anim) when present.
static void LightningSlotClear(u8* mgr, s32 idx) {
    s32 off = idx * 4;
    CharacterSetLimb(*(u8**)mgr, idx, NULL);
    u8* obj = *(u8**)(mgr + off + 0xC04);
    if (obj != NULL) {
        CharacterSetLimb(*(u8**)mgr, idx, (u8*)((*(MgrVFn0*)(*(u8**)obj + 0xCC))(obj)));
        u8* t = *(u8**)(*(u8**)mgr + off + 0xC50);
        if (t != NULL) Entity_CompositeCharacterPart_SetActive(t, 0, 1);
        if (lbl_805FAF78 != NULL) {
            u8* x = *(u8**)lbl_805FAF78;
            if (x != NULL) (s32)CharacterPlayLimbAnim(x, gStrHanging, 0, 1);
        }
    }
}

// 0x8001D718
// Updates the lightning/operating-table manager for slot idx: refreshes the hit-test flag of the
// three table buttons from gCombatPartZoneLoaded (all parts loaded), and when the slot's selection index
// (+0x198) differs from the applied one (+0x19C) swaps the slot's part: the old one is released
// (unless it is one of the five preset parts), the new one is created with LimbSpawnForPart and the
// slot object's flags updated (bit 1 cleared/set, 0x8000 set). Slot stride 0x1A4, list at +8.
void LT_UpdateSlotPart(u8* mgr, s32 idx, u8* slot) {
    s32 allLoaded = 1;
    for (s32 i = 0; i < lbl_805FB034; i++) {
        if (gCombatPartZoneLoaded[i] == 0) allLoaded = 0;
    }
    lbl_805FAF78[0xA8C] = (u8)allLoaded;
    u8 v = lbl_805FAF78[0xA8C];
    if (v != 0 && lbl_805FAF78[0xC18] == 0) {
        lbl_805FAF78[0xC18] = 1;
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x60), lbl_805FAF78[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x6C), lbl_805FAF78[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x78), lbl_805FAF78[0xC18]);
    } else if (v == 0 && lbl_805FAF78 != NULL) {
        lbl_805FAF78[0xC18] = 0;
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x60), lbl_805FAF78[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x6C), lbl_805FAF78[0xC18]);
        UIElement_SetDoHitTest(StringHash(lbl_80355530 + 0x78), lbl_805FAF78[0xC18]);
    }

    u8* sl = mgr + idx * 0x1A4;
    s32 cnt = *(s32*)(sl + 0x1A0);
    s32 cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
    s32 prev = (cnt > 0 && *(s32*)(sl + 0x19C) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x19C) * 4) : -1;
    if (cur == prev) return;

    s32 ok = 1;
    for (s32 i = 0; i < lbl_805FB034; i++) {
        if (gCombatPartZoneLoaded[i] == 0) ok = 0;
    }
    if (cnt <= 0) return;
    if (ok != 0) {
        uintptr_t w = (uintptr_t) * (void**)(*(u8**)mgr + idx * 4 + 0xC6C);
        if (w != 0 && w < 0x3E8) ok = 0;
    }
    if (ok == 0) return;

    s32 off = idx * 4;
    u8* old = *(u8**)(*(u8**)mgr + off + 0xC50);
    if (old != NULL) {
        *(s32*)(sl + 0x1A4) = 0;
        LightningSlotClear(mgr, idx);
        s32 release = 1;
        if (old == *(u8**)(mgr + 0xC04)) release = 0;
        if (old == *(u8**)(mgr + 0xC08)) release = 0;
        if (old == *(u8**)(mgr + 0xC0C)) release = 0;
        if (old == *(u8**)(mgr + 0xC10)) release = 0;
        if (old == *(u8**)(mgr + 0xC14)) release = 0;
        if (release != 0) {
            LimbRelease(old);
            if (*(s32*)(sl + 0x1A4) != 0) *(s32*)(sl + 0x1A4) = 0;
        }
        (*(MgrVFn1*)(*(u8**)(mgr + 0x940) + 0x18))(mgr + 0x940, idx);
    }

    cnt = *(s32*)(sl + 0x1A0);
    cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
    if (cur >= 0) {
        cur = (cnt > 0 && *(s32*)(sl + 0x198) < cnt) ? *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) : -1;
        u8* tbl = gSaveSystem + 0xA58;
        u8* part = *(u8**)(tbl + cur * 4);
        s32 def;
        if (cnt > 0 && *(s32*)(sl + 0x198) >= 0 && *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) >= 0) {
            def = **(s32**)(tbl + *(s32*)(sl + 8 + *(s32*)(sl + 0x198) * 4) * 4);
        } else {
            def = -1;
        }
        *(void**)(*(u8**)mgr + off + 0xC6C) = LimbSpawnForPart(part, idx, def, 0, 0);
        (*(MgrVFn2*)(*(u8**)(mgr + 0x940) + 0x14))(mgr + 0x940, idx, part);
        *(s32*)(mgr + off + 0x92C) = *(s32*)(mgr + off + 0x944);
        u8* obj = *(u8**)(sl + 0x1A8);
        if ((*(MgrVFn0*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* r = (u8*)(*(MgrVFn0*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(r + 8) &= 0xFFFFFFFDu;
        }
        *(u32*)(*(u8**)(obj + 4) + 0x20) &= 0xFFFFFFFDu;
        *(u32*)(*(u8**)(*(u8**)(sl + 0x1A8) + 4) + 0x20) |= 0x8000;
    } else {
        *(s32*)(sl + 0x1A4) = 0;
        LightningSlotClear(mgr, idx);
        u8* obj = *(u8**)(sl + 0x1A8);
        if ((*(MgrVFn0*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* r = (u8*)(*(MgrVFn0*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(r + 8) |= 2;
        }
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 2;
        *(u32*)(*(u8**)(*(u8**)(sl + 0x1A8) + 4) + 0x20) |= 0x8000;
        if (lbl_805FAF78 != NULL) LT_RefreshSlotHighlights(lbl_805FAF78);
    }
    lbl_805FAF78[0xA8C] = 0;
    *(s32*)(sl + 0x19C) = *(s32*)(sl + 0x198);
}

// Binds track `src` to player `dst`: takes a reference on src, drops the old track (freeing it
// at zero), clamps the length to dst's limit (+0xC), rewinds and re-evaluates the pose.
static void AnimPlayerBind(u8* dst, u8* src) {
    *(s32*)(src + 0x10) = *(s32*)(src + 0x10) + 1;
    u8* old = *(u8**)(dst + 0x14);
    if (old != NULL) {
        s32 c = *(s32*)(old + 0x10) - 1;
        *(s32*)(old + 0x10) = c;
        if (c == 0) fn_8016A2B8(old);
    }
    *(u8**)(dst + 0x14) = src;
    s32 n = *(s32*)(src + 0x18);
    if (*(s32*)(dst + 0xC) < n) n = *(s32*)(dst + 0xC);
    *(s32*)(dst + 0x10) = n;
    *(f32*)(dst + 0x24) = 0.0f;
    *(s32*)(dst + 0x1C) = 0;
    AnimPose_Reset(dst);
    AnimTrack_ResolveKeyPointers(dst);
    AnimTrack_Sample(dst);
}

// 0x8018B2CC
// Starts animation `clip` on the animated object `obj` (flags a, extra word b stored at +0xEC,
// blend speed d stored at +0xA8; c is the blend time added to the previous speed). Creates the
// two track players (+0x74/+0x78) on first use. With a current track (state +0x14 of +0x14)
// it either crossfades from it (flag bit 0x10000 clear and the time differs) or restarts it;
// flag bit 0 additionally aligns the new clip's phase to the pose pair at +0xA0/+0xA4 via
// AnimActor_AlignPhase. Clears flag 0x10 at the end.
void AnimActor_PlayClip(u8* obj, u8* clip, s32 a, s32 b, f32 c, f32 d) {
    if (clip == NULL) return;
    u8* state = *(u8**)obj;
    if (state == NULL) return;
    f32 oldSpeed = *(f32*)(obj + 0xA8);
    *(s32*)(obj + 0xEC) = b;
    *(f32*)(obj + 0xDC) = 0.0f;
    *(f32*)(obj + 0xE0) = 0.0f;
    *(f32*)(obj + 0xE4) = 0.0f;
    *(f32*)(obj + 0xC0) = 0.0f;
    *(f32*)(obj + 0xC4) = 0.0f;
    *(f32*)(obj + 0xC8) = 0.0f;
    *(f32*)(obj + 0xCC) = 0.0f;
    *(f32*)(obj + 0xD0) = 0.0f;
    *(f32*)(obj + 0xD4) = 0.0f;
    *(s32*)(obj + 0xF0) = a;
    *(f32*)(obj + 0xA8) = d;
    u8* cur = *(u8**)(*(u8**)(state + 0x14) + 0x14);
    if (*(u8**)(obj + 0x74) == NULL) {
        *(u8**)(obj + 0x74) = AnimPose_Alloc((s32)NULL, *(s32*)(state + 8));
        *(u8**)(obj + 0x78) = AnimPose_Alloc((s32)NULL, *(s32*)(*(u8**)obj + 8));
    }
    u8* pl = *(u8**)(obj + 0x74);
    if (pl == NULL || *(u8**)(obj + 0x78) == NULL) return;

    if (cur != NULL) {
        if (*(u32*)(obj + 0xF0) & 0x10000) {
            *(f32*)(obj + 0xAC) = 0.0f;
        } else {
            f32 diff = *(f32*)(obj + 0x9C) - *(f32*)(obj + 0xAC);
            s32 near = 0;
            if (diff > -0.0001f && diff < 0.0001f) near = 1;
            s32 reset = 1;
            if (near != 0) {
                f32 v = *(f32*)(obj + 0x9C);
                s32 tiny = 0;
                if (v > -0.0001f && v < 0.0001f) tiny = 1;
                reset = tiny;
            }
            if (reset) {
                AnimPlayerBind(pl, cur);
                AnimPose_Copy(*(u8**)(obj + 0x74), *(u8**)(*(u8**)obj + 0x14));
            }
            *(f32*)(obj + 0xAC) = c + oldSpeed;
        }
        *(f32*)(obj + 0x9C) = *(f32*)(obj + 0xAC);
        if (*(u32*)(obj + 0xF0) & 1) {
            f32 pa[3];
            f32 pb[3];
            u8* ea = *(u8**)(*(u8**)obj + 4) + *(s32*)(obj + 0xA0) * 0x30;
            pa[0] = *(f32*)(ea + 0x24);
            pa[1] = *(f32*)(ea + 0x28);
            pa[2] = *(f32*)(ea + 0x2C);
            u8* eb = *(u8**)(*(u8**)obj + 4) + *(s32*)(obj + 0xA4) * 0x30;
            pb[0] = *(f32*)(eb + 0x24);
            pb[1] = *(f32*)(eb + 0x28);
            pb[2] = *(f32*)(eb + 0x2C);
            u8* tp = *(u8**)(*(u8**)obj + 0x14);
            AnimPlayerBind(tp, clip);
            f32 ph = AnimActor_AlignPhase(obj, pa, pb);
            tp = *(u8**)(*(u8**)obj + 0x14);
            f32 oldT = *(f32*)(tp + 0x24);
            if (ph < 0.0f) {
                u8* trk = *(u8**)(tp + 0x14);
                while (ph < 0.0f) ph += *(f32*)(trk + 0x20);
            }
            u8* trk2 = *(u8**)(tp + 0x14);
            while (ph > *(f32*)(trk2 + 0x20)) ph -= *(f32*)(trk2 + 0x20);
            *(f32*)(tp + 0x24) = ph;
            *(s32*)(tp + 0x1C) = 0;
            if (ph < oldT) AnimTrack_ResolveKeyPointers(tp);
            AnimTrack_SeekKeys(tp);
            AnimTrack_Sample(tp);
            AnimActor_Update(obj, 0.0f);
        } else {
            AnimPlayerBind(*(u8**)(*(u8**)obj + 0x14), clip);
        }
    } else {
        AnimPlayerBind(*(u8**)(*(u8**)obj + 0x14), clip);
    }
    *(u32*)(obj + 0xF0) &= 0xFFFFFFEFu;
}

// Sets the three entity update flag pairs used after moving a linked entity and syncs it.
static void LinkSyncEntity(u8* a) {
    u8* pa = *(u8**)(a + 4);
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x10000000;
    pa = *(u8**)(a + 4);
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x10000000;
}

// 0x801B75AC
// Makes the entity at +4 follow the source entity at +0 (attachment / bone index +0xC; -1 =
// the entity's own transform). Copies position (plus the offset vector +0x10 transformed by the
// bone matrix, and +0x20 added when mode byte +0x1D is 1) and, when +0x1D is 0, the rotation
// (optionally slerped towards the bone rotation when +0x1C is set), then marks the target's
// transform dirty and syncs it.
void fn_801B75AC(void* sp) {
    u8* a = (u8*)sp;
    u8* dstEnt = *(u8**)(a + 4);
    if (dstEnt == NULL) return;
    u8* srcEnt = *(u8**)a;
    if (srcEnt == NULL) return;
    s32 bone = *(s32*)(a + 0xC);
    if (bone > -1) {
        f32 m[12];
        f32 q[4];
        f32 qa[4];
        fn_801B55F4(srcEnt, (u8*)m, bone);
        fn_801443B0(m);
        fn_8014474C((u8*)m, q);
        u8* dq = *(u8**)(*(u8**)(a + 4) + 4);
        qa[0] = *(f32*)(dq + 0xC);
        qa[1] = *(f32*)(dq + 0x10);
        qa[2] = *(f32*)(dq + 0x14);
        qa[3] = *(f32*)(dq + 0x18);
        f32 dot = qa[3] * q[3] + (qa[2] * q[2] + (qa[0] * q[0] + qa[1] * q[1]));
        if (dot > 1.0f) dot = 1.0f;
        if (dot < 0.0f) {
            q[0] = q[0] * -1.0f;
            q[1] = q[1] * -1.0f;
            q[2] = q[2] * -1.0f;
            q[3] = q[3] * -1.0f;
        }
        if (*(u8*)(a + 0x1C) != 0) {
            f32 s[4];
            fn_80145F9C(s, qa, q, 0.05f);
            f32 len2 = s[3] * s[3] + (s[2] * s[2] + (s[0] * s[0] + s[1] * s[1]));
            f32 inv = 1.0f / sqrtf(len2);
            s[0] = s[0] * inv;
            s[1] = s[1] * inv;
            s[2] = s[2] * inv;
            s[3] = s[3] * inv;
            if (*(u8*)(a + 0x1D) == 0) {
                u8* t = *(u8**)(*(u8**)(a + 4) + 4);
                *(f32*)(t + 0xC) = s[0];
                *(f32*)(t + 0x10) = s[1];
                *(f32*)(t + 0x14) = s[2];
                *(f32*)(t + 0x18) = s[3];
            }
        } else if (*(u8*)(a + 0x1D) == 0) {
            u8* t = *(u8**)(*(u8**)(a + 4) + 4);
            *(f32*)(t + 0xC) = q[0];
            *(f32*)(t + 0x10) = q[1];
            *(f32*)(t + 0x14) = q[2];
            *(f32*)(t + 0x18) = q[3];
        }
        f32 ox = *(f32*)(a + 0x10);
        f32 oy = *(f32*)(a + 0x14);
        f32 oz = *(f32*)(a + 0x18);
        f32 px = m[9] + ((m[6] * oz) + ((m[0] * ox) + (m[3] * oy)));
        f32 py = m[10] + ((m[7] * oz) + ((m[1] * ox) + (m[4] * oy)));
        f32 pz = m[11] + ((m[8] * oz) + ((m[2] * ox) + (m[5] * oy)));
        if (*(u8*)(a + 0x1D) == 1) {
            px = px + *(f32*)(a + 0x20);
            py = py + *(f32*)(a + 0x24);
            pz = pz + *(f32*)(a + 0x28);
        }
        u8* t = *(u8**)(*(u8**)(a + 4) + 4);
        *(f32*)(t + 0x0) = px;
        *(f32*)(t + 0x4) = py;
        *(f32*)(t + 0x8) = pz;
        LinkSyncEntity(a);
        EntitySyncTransform(*(u8**)(a + 4), 0);
        u8* ent = *(u8**)(a + 4);
        u8* tr = *(u8**)(ent + 4);
        *(f32*)(ent + 0x18) = *(f32*)(tr + 0x0);
        *(f32*)(ent + 0x1C) = *(f32*)(tr + 0x4);
        *(f32*)(ent + 0x20) = *(f32*)(tr + 0x8);
        return;
    }
    if (*(u8*)(a + 0x1D) == 0) {
        u8* st = *(u8**)(srcEnt + 4);
        u8* dt = *(u8**)(dstEnt + 4);
        *(f32*)(dt + 0xC) = *(f32*)(st + 0xC);
        *(f32*)(dt + 0x10) = *(f32*)(st + 0x10);
        *(f32*)(dt + 0x14) = *(f32*)(st + 0x14);
        *(f32*)(dt + 0x18) = *(f32*)(st + 0x18);
    }
    u8* sp2 = *(u8**)(*(u8**)a + 4);
    u8* dp2 = *(u8**)(*(u8**)(a + 4) + 4);
    *(f32*)(dp2 + 0x0) = *(f32*)(sp2 + 0x0);
    *(f32*)(dp2 + 0x4) = *(f32*)(sp2 + 0x4);
    *(f32*)(dp2 + 0x8) = *(f32*)(sp2 + 0x8);
    LinkSyncEntity(a);
    EntitySyncTransform(*(u8**)(a + 4), 0);
}


}  // extern "C"
