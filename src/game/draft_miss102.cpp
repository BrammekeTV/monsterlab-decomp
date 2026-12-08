// Misc decompiled functions: audio SoundAt, lab/UI helpers, EulerToQuat, lightning, ...
#include <stdint.h>
#include "game/fp_convert.h"

#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8* InventoryIcon_Lookup(u8* rec);                                       // 0x801186FC
BOOL SavePartTierSeen(u8* s, u32 part, s32 tier);               // progress.cpp
void* fn_8011AD88(void* def, s32 flag);                         // 0x8011AD88
void EntryComputeRequiredRank(u8* e);                           // monster.cpp
s32 LabExperimentGrade(u8* lab);                                // lab_object.cpp
void fn_801E93EC(u8* list, u8* entry);                          // 0x801E93EC
void* memset(void* p, int c, unsigned long n);
f32 cosf(f32 x);                                                // 0x8033EC98 (MSL)
f32 sinf(f32 x);                                                // 0x8033F0A4 (MSL)

}

extern void* gLab;                                              // 0x805FBBC8
extern u8 lbl_803E6B28[];                                       // 0x803E6B28 (list entry record: +0 kind, +4 index)
extern u8 lbl_803E6B34[];                                       // 0x803E6B34 (list entry record: +0 kind, +4 index)
extern u16 lbl_805FB268;                                        // 0x805FB268
extern s32 lbl_805F8F24;                                        // 0x805F8F24
extern s32 lbl_805FB26C;                                        // 0x805FB26C
extern s32 lbl_805FB270;                                        // 0x805FB270
extern s32 lbl_805FB274;                                        // 0x805FB274
extern s32 lbl_805FB278;                                        // 0x805FB278
extern s32 lbl_805FB27C;                                        // 0x805FB27C
extern s32 lbl_805FB280;                                        // 0x805FB280
extern void* lbl_805FB284;                                      // 0x805FB284
extern s32 lbl_805FB288;                                        // 0x805FB288
extern u8* gSaveSystem;                                        // 0x805FBBE0 (save block pointer)
extern u8* lbl_805FB8D8;                                        // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C)

extern "C" {

// 0x8011A04C
// Rebuilds the lab info-panel state for the selected list entries (a part at lbl_803E6B28 and
// an experiment at lbl_803E6B34): name text ids, icons, grade, quality percentage, tier text.
void fn_8011A04C(void) {
    lbl_805FB268 = 0;
    lbl_805F8F24 = -1;
    lbl_805FB26C = 0;
    lbl_805FB270 = 0;
    lbl_805FB274 = 0;
    lbl_805FB278 = 0;
    lbl_805FB27C = 0;
    lbl_805FB280 = 0;
    lbl_805FB284 = NULL;
    lbl_805FB288 = 0;
    s32 idxA = *(s32*)(lbl_803E6B28 + 4);
    if (idxA != -1 && *(s32*)(lbl_803E6B34 + 4) != -1) {
        s32 idxB = *(s32*)(lbl_803E6B34 + 4);
        u8* data = gGameDb->data;
        u32 part = *(u32*)((u8*)gLab + 0x58);
        u8* ea = *(u8**)(data + 0x4F00) + idxA * 0x10;
        u8* eb = *(u8**)(data + 0x5328) + idxB * 0x18;
        lbl_805FB26C = TextIdFromHash(*(u32*)(ea + 4));
        lbl_805FB270 = TextIdFromHash(*(u32*)(eb + 4));
        lbl_805FB27C = (s32)(intptr_t)InventoryIcon_Lookup(lbl_803E6B28);  // lint:ok 32-bit slot
        lbl_805FB280 = (s32)(intptr_t)InventoryIcon_Lookup(lbl_803E6B34);  // lint:ok 32-bit slot
        u8* ep = *(u8**)(gGameDb->data + 0x6C18) + part * 0x24;
        PartDef def;
        PartDbGetDef(&def, gGameDb, *(s32*)(ep + 0x20));
        u8 tierRaw = *(u8*)(eb + 0x13);
        s32 ti = (s8)tierRaw - 1;
        s16 pct[4];
        pct[0] = (s16)def.unk44;
        pct[1] = (s16)def.unk42;
        pct[2] = (s16)def.unk40;
        pct[3] = *(s16*)def.unk48;
        s16 pv = pct[ti];
        lbl_805FB268 = (u16)(((s8)def.unk4C[0] * pv) / 100);
        lbl_805F8F24 = LabExperimentGrade((u8*)gLab);
        if (SavePartTierSeen(gSaveSystem, part, tierRaw) != 0) {
            u32 names[4];
            names[0] = def.tierName[0];
            names[1] = def.tierName[1];
            names[2] = def.tierName[2];
            names[3] = def.tierName[3];
            lbl_805FB274 = TextIdFromHash(names[ti]);
            lbl_805FB284 = fn_8011AD88(&def, 0);
        }
        EntryComputeRequiredRank((u8*)gLab);
        return;
    }
    if (idxA != -1) {
        u8* ea = *(u8**)(gGameDb->data + 0x4F00) + idxA * 0x10;
        lbl_805FB26C = TextIdFromHash(*(u32*)(ea + 4));
        lbl_805FB27C = (s32)(intptr_t)InventoryIcon_Lookup(lbl_803E6B28);  // lint:ok 32-bit slot
        return;
    }
    if (*(s32*)(lbl_803E6B34 + 4) != -1) {
        u8* eb = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(lbl_803E6B34 + 4) * 0x18;
        lbl_805FB270 = TextIdFromHash(*(u32*)(eb + 4));
        lbl_805FB280 = (s32)(intptr_t)InventoryIcon_Lookup(lbl_803E6B34);  // lint:ok 32-bit slot
    }
}

typedef u8 (*PoolCb)(u8* self, void* arg, f32 dt);

// Resolves a pool handle (low byte = slot, high byte = generation) to its entry, or NULL.
static u8* PoolEntry(u16 h) {
    u8* pool = lbl_805FB8D8;
    u32 idx = h & 0xFF;
    if (idx < 0xFF && (h & 0xFF00) != 0) return pool + (idx << 7);
    return NULL;
}

// Runs a pool entry's callback once (state 0x40 while running, 0x80 when done).
static void PoolRun(u8* e) {
    e[0x7F] = 0x40;
    if (*(PoolCb*)(e + 0x6C) != NULL) {
        *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + 0.0f;
        e[0x7E] = (*(PoolCb*)(e + 0x6C))(e, *(void**)(e + 0x68), 0.0f);
    }
    e[0x7F] = 0x80;
}

// 0x801E839C
// Updates the effect list owned by arg0: runs every pending entry of its chain, hands finished
// ones to fn_801E93EC, then frees all pool entries owned by arg0 back to the free list.
void fn_801E839C(u8* arg0) {
    *(u16*)(arg0 + 6) = *(u16*)(arg0 + 6) & 0xFFFE;
    if (*(u16*)(arg0 + 4) != 0) {
        u8* e = PoolEntry(*(u16*)(arg0 + 0));
        while (e != NULL) {
            if (e[0x7F] != 0x80) PoolRun(e);
            e = PoolEntry(*(u16*)(e + 0x78));
        }
        u16 fl = *(u16*)(arg0 + 6) | 2;
        *(u16*)(arg0 + 6) = fl;
        if (!(fl & 1) && (fl & 2)) {
            e = PoolEntry(*(u16*)(arg0 + 0));
            while (e != NULL) {
                u8* next = PoolEntry(*(u16*)(e + 0x78));
                u8 st = e[0x7F];
                if (st == 0x40 && st != 0x80) PoolRun(e);
                if (st == 0x80) fn_801E93EC(arg0, e);
                e = next;
            }
            *(u16*)(arg0 + 6) = *(u16*)(arg0 + 6) & 0xFFFD;
        }
    }
    u8* pool = lbl_805FB8D8;
    if (pool != NULL) {
        u8* it = pool;
        for (s32 i = 0; i < 0xFF; i++) {
            if (it[0x7F] != 0 && *(u8**)(it + 0x74) == arg0) {
                it[0x7F] = 0x80;
                u16 h = *(u16*)(it + 0x7C);
                s32 valid = 0;
                s32 ok = 0;
                u32 idx = h & 0xFF;
                if (idx < 0xFF && (h & 0xFF00) != 0) ok = 1;
                if (ok != 0 && *(u16*)(pool + (idx << 7) + 0x7C) == h) valid = 1;
                if (valid != 0) {
                    u8* t = pool + ((u32)(h & 0xFF) << 7);
                    memset(t, 0, 0x64);
                    *(s32*)(t + 0x64) = 0;
                    *(s32*)(t + 0x68) = 0;
                    *(s32*)(t + 0x6C) = 0;
                    *(f32*)(t + 0x70) = 0.0f;
                    *(u16*)(t + 0x78) = 0xFFFF;
                    *(u16*)(t + 0x7A) = 0xFFFF;
                    *(u16*)(t + 0x7C) = 0xFFFF;
                    *(u8**)(t + 0x74) = NULL;
                    t[0x7E] = 0;
                    t[0x7F] = 0;
                    if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
                        s32 n = *(s32*)(pool + 0x837C) + 1;
                        *(s32*)(pool + 0x837C) = n;
                        *(s32*)(pool + n * 4 + 0x7F80) = (s32)(u8)h;
                    }
                }
            }
            it += 0x80;
        }
    }
}

static f32 WrapEuler(f32 v) {
    if (v > -0.0001f && v < 0.0001f) {
        v = 0.0f;
    } else if (v > 4.0f) {
        v = v - 4.0f;
    } else if (v < 0.0f) {
        v = 4.0f + v;
    }
    return v;
}

// 0x80145B00
// Euler angles (units of quarter turns, wrapped to 0..4) to a quaternion: builds the X, Y and Z
// half-angle quaternions and multiplies them as (Z * Y) * X.
void EulerToQuat(Quat* arg0, const Vec3* arg1) {
    f32 ax[3] = {1.0f, 0.0f, 0.0f};
    f32 ay[3] = {0.0f, 1.0f, 0.0f};
    f32 az[3] = {0.0f, 0.0f, 1.0f};

    f32 hx = 1.5707964f * (0.5f * WrapEuler(arg1->x));
    f32 cxw = cosf(hx);
    f32 sx = sinf(hx);
    f32 ax0 = sx * ax[0];
    f32 ax1 = sx * ax[1];
    f32 ax2 = sx * ax[2];

    f32 hy = 1.5707964f * (0.5f * WrapEuler(arg1->y));
    f32 cyw = cosf(hy);
    f32 sy = sinf(hy);
    f32 by0 = sy * ay[0];
    f32 by1 = sy * ay[1];
    f32 by2 = sy * ay[2];

    f32 hz = 1.5707964f * (0.5f * WrapEuler(arg1->z));
    f32 czw = cosf(hz);
    f32 sz = sinf(hz);
    f32 cz0 = sz * az[0];
    f32 cz1 = sz * az[1];
    f32 cz2 = sz * az[2];

    f32 tx = ((cz1 * by2) + ((czw * by0) + (cz0 * cyw))) - (cz2 * by1);
    f32 tw = (((czw * cyw) - (cz0 * by0)) - (cz1 * by1)) - (cz2 * by2);
    f32 ty = (cz2 * by0) + ((cz1 * cyw) + ((czw * by1) - (cz0 * by2)));
    f32 tz = (cz2 * cyw) + (((czw * by2) + (cz0 * by1)) - (cz1 * by0));

    arg0->x = ((ty * ax2) + ((tw * ax0) + (tx * cxw))) - (tz * ax1);
    arg0->y = (tz * ax0) + ((ty * cxw) + ((tw * ax1) - (tx * ax2)));
    arg0->z = (tz * cxw) + (((tw * ax2) + (tx * ax1)) - (ty * ax0));
    arg0->w = (((tw * cxw) - (tx * ax0)) - (ty * ax1)) - (tz * ax2);
}

// 0x801C4B90
// Trail/ribbon update: pushes the history (two Vec3 + one alpha per entry, shifted by two entries,
// at most 30 entries), then appends the new endpoints (arg1, arg2) and a distance-driven
// coordinate that ping-pongs between 0 and the limit; arg5 is the colour (alpha in the top byte).
void fn_801C4B90(u8* arg0, f32* arg1, f32* arg2, s32 arg3, s32 arg4, u32 arg5) {
    if (*(u32*)(arg0 + 4) & 2) return;
    if (*(u8*)(*(u8**)(*(u8**)arg0 + 0x6C) + 5) != 0) return;
    if (*(f32*)(arg0 + 0x390) <= 0.0f) {
        u32 n = *(u32*)(arg0 + 8);
        if (n >= 0x1E) n = 0x1E;
        for (s32 k = (s32)n - 1; k >= 0; k--) {
            u8* e = arg0 + k * 0x18;
            *(f32*)(e + 0x3C) = *(f32*)(e + 0xC);
            *(f32*)(e + 0x40) = *(f32*)(e + 0x10);
            *(u32*)(e + 0x44) = *(u32*)(e + 0x14);
            *(f32*)(e + 0x48) = *(f32*)(e + 0x18);
            *(f32*)(e + 0x4C) = *(f32*)(e + 0x1C);
            *(f32*)(e + 0x50) = *(f32*)(e + 0x20);
            *(f32*)(arg0 + k * 4 + 0x314) = *(f32*)(arg0 + k * 4 + 0x30C);
        }
        *(f32*)(arg0 + 0x390) = *(f32*)(arg0 + 0x390) + *(f32*)(*(u8**)arg0 + 0x50);
    }
    f32 x = arg1[0];
    f32 px = *(f32*)(arg0 + 0x48);
    *(f32*)(arg0 + 0x18) = x;
    f32 py = *(f32*)(arg0 + 0x4C);
    f32 dx = x - px;
    f32 y = arg1[1];
    f32 pz = *(f32*)(arg0 + 0x50);
    *(f32*)(arg0 + 0x1C) = y;
    f32 dy = y - py;
    f32 dist = 0.0f;
    f32 z = arg1[2];
    f32 dz = z - pz;
    *(f32*)(arg0 + 0x20) = z;
    *(f32*)(arg0 + 0x30) = arg2[0];
    f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    *(f32*)(arg0 + 0x34) = arg2[1];
    *(f32*)(arg0 + 0x38) = arg2[2];
    if (!(d2 <= 0.0f)) dist = sqrtf(d2);
    u32 flags = *(u32*)(arg0 + 4);
    f32 t;
    if (flags & 0x80) t = *(f32*)(arg0 + 0x3C) + (dist * *(f32*)(*(u8**)arg0 + 0x38));
    else if (flags & 0x40) t = *(f32*)(arg0 + 0x3C) - (dist * *(f32*)(*(u8**)arg0 + 0x38));
    else t = 0.0f;
    u8* def = *(u8**)arg0;
    if (t > *(f32*)(*(u8**)(def + 0x6C) + 0xC)) {
        *(u32*)(arg0 + 4) = (*(u32*)(arg0 + 4) & ~0x80u) | 0x40;
        f32 lim = *(f32*)(*(u8**)(def + 0x6C) + 0xC);
        t = lim - (t - lim);
    } else if (t < 0.0f) {
        t = -t;
        *(u32*)(arg0 + 4) = (*(u32*)(arg0 + 4) & ~0x40u) | 0x80;
    }
    f32 alpha = (f32)(arg5 >> 24);
    *(f32*)(arg0 + 0x24) = t;
    *(f32*)(arg0 + 0xC) = t;
    *(f32*)(arg0 + 0x10) = 0.0f;
    *(f32*)(arg0 + 0x28) = 1.0f;
    *(u32*)(arg0 + 0x2C) = arg5;
    *(u32*)(arg0 + 0x14) = arg5;
    *(f32*)(arg0 + 0x310) = alpha;
    *(f32*)(arg0 + 0x30C) = alpha;
    *(u32*)(arg0 + 8) = *(u32*)(arg0 + 8) + 2;
}

}  // extern "C"
