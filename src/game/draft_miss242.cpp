// World / session / entity-link functions (0x8001xxxx, 0x800Bxxxx, 0x8012xxxx, 0x8013xxxx).
#include "types.h"
#include <string.h>
#include "engine/math.h"

extern "C" {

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

BOOL  SirLoader_IsRequestDone(u8* obj, u32* handle);                          // 0x801E6BD0

}

extern u8  gSirLoader[];          // 0x8048A8F0

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// Number of entity slots: the sum of the 13 counters at +0x34..+0x64 of the global settings.
static s32 SlotCountAll(void) {
    s32 n = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) n += GS(off);
    return n;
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

extern "C" {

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

}  // extern "C"

extern "C" {

}  // extern "C"
