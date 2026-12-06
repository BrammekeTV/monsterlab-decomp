// Mixed small/medium functions: battle scene setup (0x8004xxxx), camera pickup/blend helpers
// (0x8008xxxx), robot evolution lab handlers (0x8008F1F8 / 0x8009133C), shell record setup
// (0x80097xxx) and astral-zone object setup (0x80099D08).
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VCallIntFn)(void* obj, s32 a);         // vtable +0x14 / +0x18
typedef s32  (*VGetIntFn)(void* obj);                 // vtable +0x34 / +0xBC

extern "C" {

void* MemAllocSmall(u32 size);                                                  // 0x801D41CC

void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);               // 0x80145EE8

void  ScopedLockCtor(ScopedLock* l);                                            // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                                 // 0x801F53B0

void AstralAvatar_SetParams(u8* p, u8* arg1);                                    // 0x8009C414

extern u8  gWorldState[];          // 0x803E6D00

}

extern "C++" s32   gZoneResourceSize;      // 0x805FB94C

static const u32 kHashAstralAvatar  = 0x64073331u;  // "astral_avatar"
static const u32 kHashAstralPickup  = 0xEAE9C331u;  // "astral_pickupA"
static const u32 kHashAstralCurved  = 0x05B0C2D7u;  // "astral_curvedA"

// Hamilton product a*b in the engine's operation order.
static inline Quat QuatMulRaw(const Quat& a, const Quat& b) {
    Quat r;
    r.x = ((a.y * b.z) + ((a.w * b.x) + (a.x * b.w))) - (a.z * b.y);
    r.y = (a.z * b.x) + ((a.y * b.w) + ((a.w * b.y) - (a.x * b.z)));
    r.z = (a.z * b.w) + (((a.w * b.z) + (a.x * b.y)) - (a.y * b.x));
    r.w = (((a.w * b.w) - (a.x * b.x)) - (a.y * b.y)) - (a.z * b.z);
    return r;
}

// Flags the scene node (obj+4) as moved/rotated so it gets re-uploaded (four flag ors).
static inline void NodeMarkDirty(u8* obj) {
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
}

static inline u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

static inline s32 ZoneEntryCount(void) {
    u8* res = ZoneRecord();
    return *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
}

// Object and flag record of zone entry i (first the static list, then the dynamic one).
static inline void ZoneEntry(s32 i, u8** obj, u8** rec) {
    u8* res = ZoneRecord();
    s32 first = *(s32*)(res + 0x94);
    if (i < first) {
        *obj = ((u8**)*(u8**)(res + 0x120))[i];
        *rec = *(u8**)(res + 0x8C) + i * 0x40;
    } else {
        s32 j = i - first;
        *obj = ((u8**)*(u8**)(res + 0x12C))[j];
        *rec = *(u8**)(res + 0x90) + j * 0x40;
    }
}

// Script object type hash (info at +0x9C, hash at +8), 0 if there is no info block.
static inline u32 ObjTypeHash(u8* obj) {
    u8* info = *(u8**)(obj + 0x9C);
    return info != NULL ? *(u32*)(info + 0x8) : 0;
}

extern "C" {

// 0x80099D08
// Astral zone setup: counts the pickup objects, allocates the pickup list, then binds the avatar
// (scaled 5x, handed to AstralAvatar_SetParams), collects the pickups (hidden) and turns the curved
// objects; finally sends flagged helper objects far away.
void AstralRift_SetupZone(u8* arg0) {
    *(s32*)(arg0 + 0x1A0) = 0;
    s32 total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            if (ObjTypeHash(obj) == kHashAstralPickup) *(s32*)(arg0 + 0x1A0) += 1;
        }
    }
    if (*(s32*)(arg0 + 0x1A0) > 0) *(void**)(arg0 + 0x19C) = MemAllocSmall(*(s32*)(arg0 + 0x1A0) * sizeof(void*));

    s32 np = 0;
    total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if (!(*(u32*)(rec + 0x1C) & 0x40) || obj == NULL) continue;
        u32 type = ObjTypeHash(obj);
        if (type == kHashAstralAvatar) {
            *(u8**)(arg0 + 0x198) = obj;
            u8* node = *(u8**)(obj + 4);
            *(f32*)(node + 0) = 0.0f;
            *(f32*)(node + 4) = 0.0f;
            *(f32*)(node + 8) = 0.0f;
            NodeMarkDirty(obj);
            u8* av = *(u8**)(arg0 + 0x198);
            *(f32*)(av + 0x8) = 5.0f;
            *(f32*)(av + 0xC) = 5.0f;
            *(f32*)(av + 0x10) = 5.0f;
            NodeMarkDirty(av);
            AstralAvatar_SetParams(*(u8**)(arg0 + 0x198), arg0);
        } else if (type == kHashAstralPickup) {
            u8** list = *(u8***)(arg0 + 0x19C);
            list[np] = obj;
            *(u32*)(list[np] + 0x15C) |= 0x400000;
            u8* o = (*(u8***)(arg0 + 0x19C))[np];
            ScopedLock sl;
            ScopedLockCtor(&sl);
            (*(VCallIntFn*)(*(u8**)o + 0x18))(o, 0);
            ScopedLockDtor(&sl, -1);
            u8* o2 = (*(u8***)(arg0 + 0x19C))[np];
            np++;
            *(u8*)(o2 + 0x270) = 0;
        } else if (type == kHashAstralCurved) {
            Vec3 axis = { 0.0f, 1.0f, 0.0f };
            Quat r;
            QuatFromAxisAngle(&r, &axis, 0.5f);
            u8* node = *(u8**)(obj + 4);
            Quat a = { *(f32*)(node + 0xC), *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
            Quat m = QuatMulRaw(r, a);
            *(f32*)(node + 0xC)  = m.x;
            *(f32*)(node + 0x10) = m.y;
            *(f32*)(node + 0x14) = m.z;
            *(f32*)(node + 0x18) = m.w;
            NodeMarkDirty(obj);
        }
    }

    total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x20000) && obj != NULL) {
            (*(VGetIntFn*)(*(u8**)obj + 0xBC))(obj);
            u8* node = *(u8**)(obj + 4);
            *(f32*)(node + 0) = -20.0f;
            *(f32*)(node + 4) = -20.0f;
            *(f32*)(node + 8) = -20.0f;
            NodeMarkDirty(obj);
        }
    }
}

}  // extern "C"
