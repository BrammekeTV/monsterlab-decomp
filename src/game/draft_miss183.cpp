// Part-picker (lightning table / Troublescope) updates, combat HUD, turret muzzle and the
// achievement counters kept in the save block.
#include "types.h"
#include "game/fp_convert.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct Locator;
extern "C++" u8* fn_801B55A8(u8* ent);               // 0x801B55A8: returns a count (as an integer value)

extern "C" {

void  LT_RefreshSlotHighlights(u8* mgr);                                 // 0x8001D4FC
void  LT_UpdateSlotPart(u8* mgr, s32 idx, u8* slot);              // 0x8001D718
void  CharacterSetLimb(u8* p, s32 idx, void* elem);              // 0x8004C718
void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3); // 0x8004D2C8
s32   CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b); // 0x8004D3F8

void  CharacterResolveLimbHandle(u8* p, s32 idx);                          // 0x8004DCEC

u8*   Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);               // 0x8004EDD0
void* LimbCreateSlot(void* id, void* part);                    // 0x8004FFB4

void  fn_801B55F4(u8* obj, u8* out, s32 idx);               // 0x801B55F4

void  MtxFromLocatorRotation(f32 out[12], const void* rot); // 0x80143CA8

void  QuatFromMtx(Quat* out, const f32 m[12]);              // 0x801456E4

Locator* WorldFindLocator(void* world, u32 hash);           // 0x8012AA50

extern u8   gWorldState[];       // 0x803E6D00
extern s32  gCombatPartZoneLoaded[];      // 0x803C4E28 (combat part zone-loaded flags)
extern u8*  lbl_805FAF78;        // 0x805FAF78 (lightning / operating table manager)

extern s32  lbl_805FB034;        // 0x805FB034 (number of combat part zones)

}

typedef u8* (*ObjGetFn)(u8*);

extern "C" {

// 0x8001E954
// Finishes the part loading of the lightning table: when every zone is loaded, attaches the
// loaded part of each of the five slots (clears flags on the slot object, shows it) and parks the
// pointer entity at the "hanging" locator, then resets the zone flags.
void UpdatePartLoading(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        LT_UpdateSlotPart(lbl_805FAF78, i, NULL);
    }
    for (i = 0; i < lbl_805FB034; i++) {
        if (gCombatPartZoneLoaded[i] == 0) return;
    }
    for (i = 0; i < 5; i++) {
        s32 off = i * 4;
        s32 soff = i * 0x1A4;
        CharacterResolveLimbHandle(*(u8**)lbl_805FAF78, i);
        void* ent = *(void**)(*(u8**)lbl_805FAF78 + off + 0xC6C);
        if (ent != NULL) {
            *(void**)(lbl_805FAF78 + soff + 0x1A4) = LimbCreateSlot(ent, *(void**)(lbl_805FAF78 + off + 0x92C));
            u8* slot = lbl_805FAF78 + soff + 8;
            s32 count = *(s32*)(slot + 0x198);
            s32 sel;
            if (count > 0 && *(s32*)(slot + 0x194) < count) {
                sel = *(s32*)(slot + *(s32*)(slot + 0x194) * 4);
            } else {
                sel = -1;
            }
            if (sel >= 0) {
                u8* body = *(u8**)(*(u8**)lbl_805FAF78 + off + 0xC50);
                if (body != NULL) *(u8*)(body + 0x28C) = 0;
                CharacterSetLimb(*(u8**)lbl_805FAF78, i, NULL);
                CharacterSetLimb(*(u8**)lbl_805FAF78, i, *(void**)(lbl_805FAF78 + soff + 0x1A4));
                u8* obj = *(u8**)(lbl_805FAF78 + soff + 0x1A8);
                if ((*(ObjGetFn*)(*(u8**)obj + 0xC))(obj) != NULL) {
                    u8* c = (*(ObjGetFn*)(*(u8**)obj + 0xC))(obj);
                    *(u32*)(c + 8) &= ~2u;
                }
                *(u32*)(*(u8**)(obj + 4) + 0x20) &= ~2u;
                *(u32*)(*(u8**)(*(u8**)(lbl_805FAF78 + soff + 0x1A8) + 4) + 0x20) |= 0x8000;
                Entity_CompositeCharacterPart_SetActive(*(u8**)(*(u8**)lbl_805FAF78 + off + 0xC50), 1, 0);
                u8* body2 = *(u8**)(*(u8**)lbl_805FAF78 + off + 0xC50);
                *(u32*)(body2 + 0x15C) |= 0x400000;
            }
            *(void**)(*(u8**)lbl_805FAF78 + off + 0xC6C) = NULL;
            u8* mgr = lbl_805FAF78;
            if (*(u8**)mgr != NULL) {
                u8* loc = (u8*)WorldFindLocator(gWorldState, 0x42BCE9A5u);
                if (loc != NULL) {
                    f32* dst = *(f32**)(*(u8**)mgr + 4);
                    f32 rot[15];
                    f32 m[12];
                    dst[0] = *(f32*)(loc + 0x8);
                    dst[1] = *(f32*)(loc + 0xC);
                    dst[2] = *(f32*)(loc + 0x10);
                    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
                    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
                    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
                    m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
                    rot[0] = *(f32*)(loc + 0x14) * 0.63661975f;
                    rot[1] = *(f32*)(loc + 0x18) * 0.63661975f;
                    rot[2] = *(f32*)(loc + 0x1C) * 0.63661975f;
                    rot[3] = 0.0f; rot[4] = 0.0f; rot[5] = 0.0f; rot[6] = 0.0f; rot[7] = 0.0f;
                    rot[8] = 1.0f; rot[9] = 0.0f; rot[10] = 1.0f; rot[11] = 0.0f; rot[12] = 1.0f;
                    rot[13] = 0.0f; rot[14] = 0.0f;
                    MtxFromLocatorRotation(m, rot);
                    QuatFromMtx((Quat*)(*(u8**)(*(u8**)mgr + 4) + 0xC), m);
                }
                *(u32*)(*(u8**)(*(u8**)mgr + 4) + 0x20) |= 0x8000;
                *(u8*)(*(u8**)mgr + 0xC83) = 0;
            }
            CharacterQueueLimbAnim(*(u8**)lbl_805FAF78, "hanging", 0, 1);
            if (lbl_805FAF78 != NULL) {
                u8* chr = *(u8**)lbl_805FAF78;
                if (chr != NULL) CharacterPlayLimbAnim(chr, "hanging", 0, 1);
            }
            *(u8*)(lbl_805FAF78 + 0xA8C) = 1;
            if (i == *(s32*)(lbl_805FAF78 + 0xA80)) LT_RefreshSlotHighlights(lbl_805FAF78);
        }
    }
    *(u8*)(lbl_805FAF78 + 0xA8C) = 1;
    for (i = 0; i < lbl_805FB034; i++) gCombatPartZoneLoaded[i] = 0;
    lbl_805FB034 = 0;
}

// 0x800EBE74
// Turret: sets the muzzle orientation from a locator (a1: u16 flags, u8 index, u32 value stored at
// +0x178). The locator matrix (from the entity's locator list or the record at +0x98, 0xC8 each)
// is rotated by the entity's quaternion and written back as a quaternion at +0x17C.
void TurretSetMuzzle(void* a0, u32 /*0x30*/ a1) {
    u8* obj = (u8*)a0;
    u8* args = (u8*)(uintptr_t)a1;
    f32 m[12];
    s32 have;
    if (!(*(u32*)(*(u8**)(obj + 4) + 0x1C) & 0x40)) return;
    u16 flags = *(u16*)args;
    s32 idx = (flags & 1) ? *(u8*)(args + 2) : -1;
    if (idx != -1) {
        if ((intptr_t)idx < (intptr_t)fn_801B55A8(obj)) {
            fn_801B55F4(obj, (u8*)m, idx);
            have = 1;
        } else {
            have = 0;
        }
    } else {
        s32 j = (flags & 2) ? *(u8*)(args + 2) : -1;
        if (j != -1) {
            u8* rec = *(u8**)(obj + 0x98) + j * 0xC8;
            have = 1;
            for (s32 k = 0; k < 12; k++) m[k] = *(f32*)(rec + 0x38 + k * 4);
        } else {
            have = 0;
        }
    }
    if (have != 0) {
        u8* ent = *(u8**)(obj + 4);
        f32 qy = *(f32*)(ent + 0x10);
        f32 qz = *(f32*)(ent + 0x14);
        f32 qx = *(f32*)(ent + 0xC);
        f32 qw = *(f32*)(ent + 0x18);
        f32 y2 = 2.0f * qy;
        f32 z2 = 2.0f * qz;
        f32 x2 = 2.0f * qx;
        f32 yy = y2 * qy;
        f32 zz = z2 * qz;
        f32 zw = z2 * qw;
        f32 xy = y2 * qx;
        f32 yw = y2 * qw;
        f32 r10 = xy - zw;
        f32 r00 = 1.0f - (yy + zz);
        f32 r01 = xy + zw;
        f32 zx = z2 * qx;
        f32 xx = x2 * qx;
        f32 r20 = zx + yw;
        f32 r02 = zx - yw;
        f32 xw = x2 * qw;
        f32 yz = z2 * qy;
        f32 r22 = 1.0f - (xx + yy);
        f32 r11 = 1.0f - (xx + zz);
        f32 r12 = yz + xw;
        f32 r21 = yz - xw;
        f32 out[12];
        out[0] = (r20 * m[2]) + ((r00 * m[0]) + (r10 * m[1]));
        out[3] = (r20 * m[5]) + ((r00 * m[3]) + (r10 * m[4]));
        out[9] = 0.0f + ((r20 * m[11]) + ((r00 * m[9]) + (r10 * m[10])));
        out[10] = 0.0f + ((r21 * m[11]) + ((r01 * m[9]) + (r11 * m[10])));
        out[11] = 0.0f + ((r22 * m[11]) + ((r02 * m[9]) + (r12 * m[10])));
        out[1] = (r21 * m[2]) + ((r01 * m[0]) + (r11 * m[1]));
        out[4] = (r21 * m[5]) + ((r01 * m[3]) + (r11 * m[4]));
        out[2] = (r22 * m[2]) + ((r02 * m[0]) + (r12 * m[1]));
        out[7] = (r21 * m[8]) + ((r01 * m[6]) + (r11 * m[7]));
        out[6] = (r20 * m[8]) + ((r00 * m[6]) + (r10 * m[7]));
        out[5] = (r22 * m[5]) + ((r02 * m[3]) + (r12 * m[4]));
        out[8] = (r22 * m[8]) + ((r02 * m[6]) + (r12 * m[7]));
        QuatFromMtx((Quat*)(obj + 0x17C), out);
        *(u32*)(obj + 0x178) = *(u32*)args;
    }
}

}  // extern "C"

extern "C" {

}  // extern "C"
