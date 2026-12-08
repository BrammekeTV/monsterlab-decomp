// World slot / zone distance helpers, minigame object setup and world reset (0x8008, 0x800A-0x800B,
// 0x8001, 0x8012-0x8013).
#include <string.h>

#include "types.h"
#include "engine/math.h"
#include "game/character.h"

typedef u8*  (*GetObjFn)(void* self);              // vtable + 0x10 in the wrestling prop
typedef s32  (*CheckFn)(void* self);               // vtable + 0xF0 on characters

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                                // 0x801AC2FC

void  CharacterFaceDirection(Character* c, const Vec3* dir, BOOL now);     // 0x8005B650

Vec3  PathGetDirection(PathFollower* p);                                   // 0x800D5724
void  PropPlayAnim(void* prop, int a, int b, BOOL once);                   // 0x80069350

u32   StringHash(const char* s);                                           // 0x801EB704

void  CharacterSetMonster(u8* c, u8* monster);
void  fn_80053550(u8* ent, s32 a);                                         // 0x80053550

u32   PathFindNextStop(void* path, s32 a);                                      // 0x800D63CC

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                        // 0x801EC880

}

extern u8  gGame[];                  // 0x803B53A0

extern u8* gSaveSystem;              // 0x805FBBE0

extern "C" {

// 0x800B7F8C
// Starts the arm-extension attack: stores the start position at +0x2D4, the two slot indices
// (looked up by hash) at +0x290/+0x294 and the id at +0x298, plays "wrestling_arm_extension" if
// the model has an animation set, and initialises the motion state from the distance between
// the two slots' x coordinates.
void fn_800B7F8C(u8* self, s32 id, u32 hashA, u32 hashB) {
    u8* pos = *(u8**)(self + 0x4);
    u8* model;
    u8* slots;
    f32 dx;
    f32 len2;
    f32 len;
    f32 dist;

    *(f32*)(self + 0x2D4) = *(f32*)(pos + 0x0);
    *(f32*)(self + 0x2D8) = *(f32*)(pos + 0x4);
    *(f32*)(self + 0x2DC) = *(f32*)(pos + 0x8);
    *(u32*)(self + 0x290) = (u32)AttachedEffects_FindRecord(self + 0x94, hashA);
    model = *(u8**)(self + 0x9C);
    *(u32*)(self + 0x294) = (u32)AttachedEffects_FindRecord(self + 0x94, hashB);
    *(s32*)(self + 0x298) = id;
    *(f32*)(self + 0x27C) = 1.0f;
    *(f32*)(self + 0x280) = 0.0f;
    *(f32*)(self + 0x284) = 0.0f;
    *(f32*)(self + 0x288) = 1.0f;
    if (model != NULL && *(void**)(model + 0x48) != NULL) {
        u8* r;
        u8* a;
        u8* b;
        PropPlayAnim(self, AnimSetFindClip(*(void**)(model + 0x48), StringHash("wrestling_arm_extension")), 0, 1);
        r = (*(GetObjFn*)(*(u8**)self + 0x10))(self);
        a = *(u8**)r;
        b = *(u8**)(a + 0x14);
        *(s32*)(b + 0x20) = 1;
    }
    slots = *(u8**)(self + 0x98);
    dx = *(f32*)(slots + *(s32*)(self + 0x290) * 0xC8 + 0x5C) - *(f32*)(slots + *(s32*)(self + 0x294) * 0xC8 + 0x5C);
    len2 = dx * dx;
    len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
    dist = fabsf(len);
    *(f32*)(self + 0x2B4) = 0.0f;
    *(f32*)(self + 0x2B0) = 0.7f;
    *(f32*)(self + 0x2AC) = dist;
    *(f32*)(self + 0x2A0) = dist;
    *(f32*)(self + 0x29C) = dist;
    *(f32*)(self + 0x2B8) = 0.0f;
    *(f32*)(self + 0x2C8) = 0.0f;
    *(f32*)(self + 0x2CC) = 0.0f;
    *(f32*)(self + 0x2D0) = 0.0f;
    *(u8*)(self + 0x2E8) = 0;
    *(f32*)(self + 0x2EC) = 0.0f;
    *(u8*)(self + 0x2C4) = 0;
}

// 0x800130E8
// Per-frame update of a scripted character while its record in the game table is active: copies
// the saved state, snaps to the path waypoint, advances the path counter, and fires the combat /
// junction teleport hooks. Always returns 1.
s32 fn_800130E8(u8* self, s32 a, s32 b) {
    s32 idx = *(s32*)(gGame + 0xFDC);
    if (*(u32*)(*(u8**)(self + 0x4) + 0x1C) & 0x10) {
        if (*(void**)(self + 0x2C) == *(void**)(gGame + 0x10000 + idx * 4 - 0x5738)) {
            void* path;
            fn_80053550(self, *(s32*)(gGame + 0x10000 + idx * 4 - 0x54B8));
            memcpy(self + 0x87C, gGame + 0x10000 + idx * 0x1C - 0x56E8, 0x1C);
            path = *(void**)(self + 0xA00);
            if (path != NULL) {
                Vec3* p;
                u8* pos;
                Vec3 dir;
                if (PathAtWaypoint((PathFollower*)path)) PathSetMoving((PathFollower*)*(void**)(self + 0xA00), 0);
                p = PathGetPosition((PathFollower*)*(void**)(self + 0xA00));
                pos = *(u8**)(self + 0x4);
                *(f32*)(pos + 0x0) = p->x;
                *(f32*)(pos + 0x4) = p->y;
                *(f32*)(pos + 0x8) = p->z;
                dir = PathGetDirection((PathFollower*)*(void**)(self + 0xA00));
                CharacterFaceDirection((Character*)self, &dir, 1);
            }
            path = *(void**)(self + 0xA00);
            if (path != NULL && !PathAtWaypoint((PathFollower*)path)) {
                if (*(u8*)(self + 0x894) == 0) {
                    *(s32*)(self + 0x88C) = *(s32*)(self + 0x88C) + 1;
                } else {
                    s32 v = *(s32*)(self + 0x88C) - 1;
                    *(s32*)(self + 0x88C) = v;
                    if (v < 0) {
                        s32 k = *(s32*)(self + 0x880);
                        if (k == 0) {
                            *(s32*)(self + 0x88C) = *(s32*)(self + 0x890) - 1;
                        } else if ((u32)(k - 1) <= 1u) {
                            *(s32*)(self + 0x88C) = 0;
                        }
                    }
                }
            }
            if (*(u32*)(*(u8**)(self + 0x4) + 0x1C) & 0x2000) {
                u32 fl = *(u32*)(*(u8**)(self + 0x4) + 0x20);
                if (!(fl & 0x80) &&
                    (*(void**)(self + 0x2C) != *(void**)(gSaveSystem + 0x130) || *(s32*)(gSaveSystem + 0x138) == 2) &&
                    (fl & 0x800) && (*(CheckFn*)(*(u8**)self + 0xF0))(self) == 0) {
                    CharacterSetMonster(self, gGame + 0x10000 + idx * 0x13C - 0x5468);
                }
                if ((void*)self == *(void**)(gGame + 0x10000 - 0x29EC) && *(s32*)(gSaveSystem + 0x138) == 2) {
                    u32 j = PathFindNextStop(*(void**)(self + 0xA00), 0);
                    if (j != 0) TeleportPlayerToJunction(j);
                }
            }
            *(s32*)(gGame + 0xFDC) = *(s32*)(gGame + 0xFDC) + 1;
            *(u32*)(*(u8**)(self + 0x4) + 0x20) &= 0xFFDFFFFFu;
        }
    }
    return 1;
}

}  // extern "C"
