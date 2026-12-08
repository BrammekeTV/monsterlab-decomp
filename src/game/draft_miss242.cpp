// World / session / entity-link functions (0x8001xxxx, 0x800Bxxxx, 0x8012xxxx, 0x8013xxxx).
#include "types.h"
#include <string.h>
#include "engine/math.h"

extern "C" {

void* EventPost(s32 id, void* sender);                            // 0x801F3918
u8*   GetGlobalSettings(void);                                    // 0x801D2BF8
void* IdPoolNext(void* pool);                                     // 0x801E6EB0

s32   WorldGetEntityZone(void* world, void* entity);              // 0x80132458

void  WorldPickFocusEntity(u8* w);                                         // 0x80130A38
void  WorldResolveSlotZones(u8* w);                                         // 0x80130B50
void  WorldComputeZoneDistances(u8* w, void* entity, s32 arg);                  // 0x80130FC8
void  WorldCheckZoneStreaming(u8* w);                                         // 0x80131500
void  WorldRefreshSlots(u8* w);                                         // 0x80131728

void  fn_80135220(void);                                          // 0x80135220
u8*   fn_80138864(u8* w, s32 idx);                                // 0x80138864
void  fn_801458B0(f32* quat, f32* a, f32* b);                     // 0x801458B0
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);       // 0x80146180
s32   fn_801C0830(u8* zone, u8* box, u8* pos);                    // 0x801C0830
s32   fn_801DA780(u8* a3);                                        // 0x801DA780
u8*   fn_801DA788(u8* a3, s32 i);                                 // 0x801DA788
BOOL  SirLoader_IsRequestDone(u8* obj, u32* handle);                          // 0x801E6BD0

BOOL  NetDriver_IsServerOrOffline(void);                                          // 0x801F5220

extern u8  lbl_80348F38[];   // 0x80348F38 (shader/overlay dispatch table)

}

extern u8  gSirLoader[];          // 0x8048A8F0
extern u8  gWorldState[];      // 0x803E6D00 (+0 holds the world pointer)

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

extern u32 gWorldLockFlag;       // 0x805FB9A4 (lock flag)

typedef u8*  (*FnP1)(void* self);
typedef s32  (*FnI3)(void* self, s32 a, s32 b);
typedef void (*OverlayFn)(void* h, s32 mode, u32 bits);

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// Number of entity slots: the sum of the 13 counters at +0x34..+0x64 of the global settings.
static s32 SlotCountAll(void) {
    s32 n = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) n += GS(off);
    return n;
}

static inline u32 F2U(f32 f) {
    union { f32 f; u32 u; } c;
    c.f = f;
    return c.u;
}

// Looks up the zone record for zone number z in the zone table `zones` (the world's data block).
// Zones inside the table's own range are found directly; otherwise the global settings'
// region sizes decide whether z is a valid zone number (NULL if not).
static u8* ZoneLookup(u8* zones, s32 z) {
    if (z > 0 && z <= *(s32*)(zones + 4)) {
        return *(u8**)(zones + 0x1A4) + z * gZoneResourceSize;
    }
    s32 c68 = GS(0x68), c6c = GS(0x6C), c70 = GS(0x70), c74 = GS(0x74);
    s32 c78 = GS(0x78), c7c = GS(0x7C), c80 = GS(0x80), c84 = GS(0x84), c88 = GS(0x88);
    s32 base6 = c68 + c6c + c70 + c74 + c78 + c7c;   // 68..7C
    s32 base7 = base6 + c80;                          // 68..80
    s32 base8 = base7 + c84;                          // 68..84
    bool hit = (c68 + 1 <= z && z <= base6)
            || (base7 + 1 <= z && z <= base7 + c84)
            || (base8 + 1 <= z && z <= base8 + c88)
            || (base6 + 1 <= z && z <= base6 + c80);
    if (!hit) return NULL;
    return *(u8**)(zones + 0x1A4) + z * gZoneResourceSize;
}

// Calls overlay dispatch entry for `item`'s type with parameter id and a float value.
static inline void OverlaySetFloat(u8* item, s32 id, f32 v) {
    OverlayFn fn = (OverlayFn) * (void**)(lbl_80348F38 + *(u8*)(item + 0xC) * 4 + 0x24);
    fn(*(void**)(item + 8), id, F2U(v));
}

// Pushes the record's two angle-derived axes and colours to every object of the entity's model.
static void EntityApplyRecord(u8* arg0, u8* rec) {
    u8* model = (*(FnP1*)(*(u8**)arg0 + 0xC))(arg0);
    Quat q;
    Vec3 fwd = { 0.0f, 0.0f, 1.0f };
    Vec3 up = { 0.0f, 1.0f, 0.0f };
    fn_801458B0((f32*)&q, (f32*)&fwd, (f32*)&up);
    Vec3 axisX = { 1.0f, 0.0f, 0.0f };
    fn_80146180(&q, &axisX, 0.63661975f * *(f32*)(rec + 0x18));
    Vec3 axisY = { 0.0f, 1.0f, 0.0f };
    fn_80146180(&q, &axisY, 0.63661975f * *(f32*)(rec + 0x1C));
    for (s32 i = 0; i < fn_801DA780(model); i++) {
        Vec3 v = QuatGetAxisY(&q);
        u8* part = fn_801DA788(model, i);
        *(f32*)(part + 0xA4) = v.x;
        *(f32*)(part + 0xA8) = v.y;
        *(f32*)(part + 0xAC) = v.z;
        if ((*(u32*)(rec + 0x828) & 3) != 3) continue;
        s32 off = 0;
        for (s32 j = 0; j < *(s32*)(*(u8**)(fn_801DA788(model, i) + 0x10) + 0x6C); j++, off += 8) {
            u8* item = *(u8**)(*(u8**)(fn_801DA788(model, i) + 0x10) + off + 0x70);
            if (item == NULL) continue;
            OverlaySetFloat(item, 0x135, *(f32*)(rec + 0x0));
            OverlaySetFloat(item, 0x136, *(f32*)(rec + 0x4));
            OverlaySetFloat(item, 0x137, *(f32*)(rec + 0x8));
            OverlaySetFloat(item, 0x138, 1.0f);
            if ((*(u32*)(rec + 0x828) & 2) == 2) {
                OverlaySetFloat(item, 0x13A, *(f32*)(rec + 0xC));
                OverlaySetFloat(item, 0x13B, *(f32*)(rec + 0x10));
                OverlaySetFloat(item, 0x13C, *(f32*)(rec + 0x14));
                OverlaySetFloat(item, 0x13D, 1.0f);
            }
        }
    }
}

extern "C" {

// 0x80010298
// Applies the world's light/colour records (0x82C bytes each, from world+0x1F8) to an entity's
// model: the first record flagged 0x10, else the record whose id list contains the entity's id.
void EntityUpdate(u8* arg0) {
    u8* world = *(u8**)gWorldState;
    s32 count = *(s32*)(world + 0x1A7C);
    u8* rec = world + 0x1F8;
    for (s32 i = 0; i < count; i++, rec += 0x82C) {
        if (*(u32*)(rec + 0x828) & 0x10) {
            EntityApplyRecord(arg0, rec);
            return;
        }
        s32 n = *(s32*)(rec + 0x824);
        for (s32 k = 0; k < n; k++) {
            if (*(u32*)(*(u8**)(arg0 + 0x9C) + 8) == *(u32*)(rec + 0x24 + k * 4)) {
                EntityApplyRecord(arg0, rec);
                return;
            }
        }
    }
}

// 0x80130418
// Per-frame world pre-update: re-ids stale entity slots, tracks the player's zone, runs the
// sub-updates and flags whether a nearby entity is still loading.
void WorldPreUpdate(void* world) {
    u8* w = (u8*)world;
    if (*(u8*)(w + 0x110) == 0) return;
    *(u32*)(w + 0xBC) &= ~1u;

    for (s32 i = 0; i < SlotCountAll(); i++) {
        u8* e = fn_80138864(w, i);
        if (e == NULL) break;
        u32 handle = *(u32*)(e + 0x20);
        if (SirLoader_IsRequestDone(gSirLoader, &handle)) {
            *(void**)(e + 0x20) = IdPoolNext(gSirLoader);
            if (*(s32*)(e + 4) == 1) *(s32*)(e + 4) = 2;
            else *(s32*)(e + 4) = 0;
        }
    }

    if (*(u8*)(w + 0x110) != 0) {
        void* ent = *(void**)(*(u8**)w + 8);
        s32 z = WorldGetEntityZone(w, ent);
        if (z > 0) {
            if (*(s32*)(w + 0x1A8) != z) {
                *(s32*)(w + 0x1A8) = z;
                *(u8**)(w + 0xE0) = ZoneLookup(*(u8**)w, z);
            }
            if (ent != NULL) *(void**)(*(u8**)w + 0xC) = ent;
            else WorldPickFocusEntity(w);
        }
    }

    fn_80135220();
    WorldResolveSlotZones(w);
    WorldComputeZoneDistances(w, *(void**)(*(u8**)w + 8), 0);
    WorldCheckZoneStreaming(w);
    WorldRefreshSlots(w);

    *(s32*)(w + 0x114) = 0;
    for (s32 i = 0; i < SlotCountAll(); i++) {
        u8* e = fn_80138864(w, i);
        if (e == NULL) continue;
        s32 zone = *(s32*)(e + 0x10);
        if (zone <= 0) continue;
        if (zone != *(s32*)(w + 0x1A8)
            && !(*(f32*)(*(u8**)(*(u8**)w + 0x1A4) + zone * gZoneResourceSize + 0x20) < 30.0f)) continue;
        if (*(s32*)(e + 8) != *(s32*)(e + 0x10) || *(s32*)(e + 4) != 6) {
            *(s32*)(w + 0x114) = 1;
            return;
        }
    }
}

// 0x8012CDFC
// Re-evaluates whether an entity is still linked into its zone: if its position is no longer
// inside any slot's zone box it is released (virtual 0x30 decides keep/drop) and the entity's
// state flags are cleared. Returns 1 when the entity was dropped via the virtual 0x30 path.
BOOL EntityRefreshLinks(void* entity) {
    u8* e = (u8*)entity;
    if (e == NULL) return 0;
    u8* d = *(u8**)(e + 4);
    if ((*(u32*)(d + 0x20) >> 10) & 1) return 0;
    if (*(s32*)(d + 0x28) <= 0) return 0;

    if (*(s32*)(gWorldState + 0x1A8) != -1 && !((*(u32*)(*(u8**)(e + 4) + 0x1C) >> 10) & 1)) {
        s32 i = 0;
        for (;; i++) {
            if (i >= SlotCountAll()) { i = -1; break; }
            u8* slot = *(u8**)(gWorldState + 0xB0) + i * 0x30;
            if (*(s32*)(slot + 4) != 6) continue;
            u8* zp = ZoneLookup(*(u8**)gWorldState, *(s32*)(slot + 8));
            if (zp != NULL && fn_801C0830(zp, zp + 0xC, e + 0xC8) != 0) break;
        }
        if (i == -1) return 0;
    }

    if (*(u32*)(e + 0xEC) != 0x6C938971u && NetDriver_IsServerOrOffline()) {
        u32 saved = gWorldLockFlag;
        gWorldLockFlag = 0;
        void* p = EventPost(0x79, e);
        if (p != NULL) *(s32*)((u8*)p + 4) = 0;
        gWorldLockFlag = saved;
    }

    if ((*(FnI3*)(*(u8**)e + 0x30))(e, 0, 0) != 0) {
        if ((*(FnP1*)(*(u8**)e + 0xC))(e) != NULL) {
            u8* p = (*(FnP1*)(*(u8**)e + 0xC))(e);
            *(u32*)(p + 8) &= 0xFFFFFFFDu;
        }
        d = *(u8**)(e + 4);
        *(u32*)(d + 0x20) &= 0xFFFDFCFCu;
        d = *(u8**)(e + 4);
        *(u32*)(d + 0x20) |= 0x400u;
        return 1;
    }
    if ((*(FnP1*)(*(u8**)e + 0xC))(e) != NULL) {
        u8* p = (*(FnP1*)(*(u8**)e + 0xC))(e);
        *(u32*)(p + 8) &= 0xFFFFFFFDu;
    }
    d = *(u8**)(e + 4);
    *(u32*)(d + 0x20) &= 0xFFFDF8FCu;
    return 0;
}

}  // extern "C"

extern "C" {

}  // extern "C"
