// Missing-function batch 103: movie-player command flush, UI/world helpers, rbtree erase fixup.
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" s32 gZoneResourceSize;    // 0x805FB94C

extern "C" {
u8* GetGlobalSettings(void);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);

s32 PropBlast_HitEntity(u8* self, s32 unused, u8** info);   // 0x801223C0
u8* fn_801ED684(u8* handle);
f64 fn_8033F1F8(f64 x);   // 0x8033F1F8, takes the ratio in f1, returns an angle in f1
f32 fn_8033F1FC(f32 y, f32 x);

extern u8 gWorldState[];
extern u8 gScriptCtx[];

extern u8 lbl_803E6C20[];
extern u8 gParticleEffectMgr[];

}

typedef void (*CamFloatFn)(void*, f32);

static u8* CamObj(void) { return *(u8**)(gScriptCtx + 0x4); }

// Sum of the 13 per-category entity counters (+0x34..+0x64) of the global settings.
static s32 SettingsEntityTotal(void) {
    u8* g = GetGlobalSettings();
    s32 sum = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) sum += *(s32*)(g + off);
    return sum;
}

extern "C" {

// 0x800E5684
// Recomputes the cached aim data of the record: unit vectors (+0x68, +0x74) from the vectors of the
// entities at +0xB0 / +0xB4, the direction from entity +0xA8 to entity +0xAC, its heading (+0x98)
// and pitch (+0x9C) angles, the point 0.8 along that direction from entity +0xA8 (+0x80), a zero
// vector (+0x8C) and the heading again at +0xA0. (Returns nothing; r3 is left over from a call.)
u8* fn_800E5684(u8* p) {
    u8* e = fn_801ED684(p + 0xB0);
    f32 vx = *(f32*)(e + 0x8), vy = *(f32*)(e + 0xC), vz = *(f32*)(e + 0x10);
    f32 inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x68) = vx * inv;
    *(f32*)(p + 0x6C) = vy * inv;
    *(f32*)(p + 0x70) = vz * inv;

    e = fn_801ED684(p + 0xB4);
    vx = *(f32*)(e + 0x8);
    vy = *(f32*)(e + 0xC);
    vz = *(f32*)(e + 0x10);
    inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x74) = vx * inv;
    *(f32*)(p + 0x78) = vy * inv;
    *(f32*)(p + 0x7C) = vz * inv;

    u8* from = fn_801ED684(p + 0xA8);
    u8* to = fn_801ED684(p + 0xAC);
    f32 dx = *(f32*)(to + 0x8) - *(f32*)(from + 0x8);
    f32 dy = *(f32*)(to + 0xC) - *(f32*)(from + 0xC);
    f32 dz = *(f32*)(to + 0x10) - *(f32*)(from + 0x10);
    inv = 1.0f / sqrtf(dz * dz + (dx * dx + dy * dy));
    f32 ux = dx * inv, uy = dy * inv, uz = dz * inv;

    *(f32*)(p + 0x98) = fn_8033F1FC(uy, ux);
    f32 len2 = uz * uz + (ux * ux + uy * uy);
    f32 len = 0.0f;
    if (!(len2 <= 0.0f)) len = sqrtf(len2);
    if (len < 0.001f) {
        *(f32*)(p + 0x9C) = 0.0f;
        *(f32*)(p + 0x98) = 0.0f;
    } else {
        f32 ratio = uz / len;
        if (ratio < -1.0f) *(f32*)(p + 0x9C) = -3.1415927f;
        if (ratio > 1.0f) *(f32*)(p + 0x9C) = 3.1415927f;
        else *(f32*)(p + 0x9C) = (f32)fn_8033F1F8((f64)ratio);
    }

    u8* origin = fn_801ED684(p + 0xA8);
    f32 ox = *(f32*)(origin + 0x8), oy = *(f32*)(origin + 0xC), oz = *(f32*)(origin + 0x10);
    *(f32*)(p + 0x80) = ox + ux * 0.8f;
    *(f32*)(p + 0x84) = oy + uy * 0.8f;
    *(f32*)(p + 0x88) = oz + uz * 0.8f;
    *(f32*)(p + 0x8C) = 0.0f;
    *(f32*)(p + 0x90) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0xA0) = *(f32*)(p + 0x98);
    return origin;  // r3 is left holding the last lookup result; callers pass it on
}

// 0x801225F4
// Blast at pos: records pos in the 0x1C-byte blast slot lbl_803E6C20[clamp(power)-1] (slot 0 when
// power is outside 1..4), spawns the effect (when non-zero) and calls PropBlast_HitEntity on every
// entity (not `self`) of every zone (plus zone 0) whose flags (+0x1C & 0x50, +0x20 & 2) allow
// it and which is within the slot's radius (+0xC). Finally sets three camera values scaled by power.
void PropBlast_Trigger(u8* self, u8* pos, s32 effect, s8 power) {
    u8* slot;
    if (power > 0 && power <= 4) slot = lbl_803E6C20 + (power - 1) * 0x1C;
    else slot = lbl_803E6C20;
    if (slot != NULL) {
        *(f32*)(slot + 0x0) = *(f32*)(pos + 0x0);
        *(f32*)(slot + 0x4) = *(f32*)(pos + 0x4);
        *(f32*)(slot + 0x8) = *(f32*)(pos + 0x8);
    }
    if (effect != 0) {
        f32 fx[4];
        fx[0] = *(f32*)(pos + 0x0);
        fx[1] = *(f32*)(pos + 0x4);
        fx[2] = *(f32*)(pos + 0x8);
        fx[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, (u32)effect, fx, 0);
    }
    for (s32 zoneIdx = 0, off = 0; zoneIdx < SettingsEntityTotal() + 1; zoneIdx++, off += 0x30) {
        s32 zone = -1;
        if (zoneIdx == SettingsEntityTotal()) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xB0) + off;
            if (*(s32*)(e + 0x4) == 6) zone = *(s32*)(e + 0x8);
        }
        if (zone < 0) continue;
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        s32 total = *(s32*)(z + 0x94) + *(s32*)(z + 0x98);
        for (s32 i = 0, idx = 0; i < total; i++, idx += 4) {
            z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 first = *(s32*)(z + 0x94);
            u8* obj;
            if (i < first) obj = *(u8**)(*(u8**)(z + 0x120) + idx);
            else obj = *(u8**)(*(u8**)(z + 0x12C) + (i - first) * 4);
            if (obj == NULL || self == obj) continue;
            u8* data = *(u8**)(obj + 0x4);
            if ((*(u32*)(data + 0x1C) & 0x50) == 0) continue;
            if ((*(u32*)(data + 0x20) & 2) == 0) continue;
            f32 dx = *(f32*)(pos + 0x0) - *(f32*)(data + 0x0);
            f32 dy = *(f32*)(pos + 0x4) - *(f32*)(data + 0x4);
            f32 dz = *(f32*)(pos + 0x8) - *(f32*)(data + 0x8);
            f32 radius = *(f32*)(slot + 0xC);
            if (dz * dz + (dx * dx + dy * dy) < radius * radius) PropBlast_HitEntity(obj, zone, &self);
        }
    }
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA0))(CamObj(), 0.25f * (f32)power);
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA4))(CamObj(), 0.025f);
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA8))(CamObj(), 1.0f);
}

}  // extern "C"
