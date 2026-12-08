// Mixed 0x800B..0x801A functions: gauge/steer state machine, camera quaternion step, follow-camera
// yaw easing, trail ring-buffer fill, badge inventory list build and a 2D hit-test on an image.
#include <math.h>
#include "types.h"
#include "game/part.h"

struct StringTable {
    const char** strings;   // 0x00
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C++" StringTable* gStringTable;       // 0x805FB910
extern "C++" StringTable* gStringTable2;      // 0x805FB90C

extern "C" {

u32  SaveHasBadge(u8* s, u32 badge);                                 // 0x80223308
int  SysSprintf(char* buf, const char* fmt, ...);

s32  CameraMode_Update(u8* p, f32 dt);                                     // 0x800DECD8
void CameraInfluence_AveragePitch(u8* p, f32 a, f32 b);                               // 0x800E2E48
u8*  SharedTexture_FindOrRegister(char* name, s32 flags);                             // 0x801094F4
s32  fn_80109A0C(s32 id);                                            // 0x80109A0C

void NodeRef_GetPosition(f32* out, u8* a1);                                  // 0x801ED788
f32  Atan2Safe(f32 farg0, f32 farg1);                              // 0x801F60F8

extern u8 gScriptCtx[];                   // 0x803C4298 (+8: camera object)
extern const char gStrNotFound[];           // 0x80354800 "Not found"
extern const char gStrNotFoundUpper[];           // 0x8035480C "NOT FOUND"
extern const char gEmptyString[];           // 0x805F8200 (empty string)
extern const char* gBadgeIconPrefix;            // 0x805F8F50 (icon path prefix)
extern u8* gSaveSystem;                    // 0x805FBBE0 (save block pointer)
extern u8 lbl_805FB2A8;                     // 0x805FB2A8
}

// Resolve a string id; bit 31 selects the secondary table.
static const char* BadgeText(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        u32 index = (u32)id & 0x7FFFFFFF;
        if (gStringTable2->strings != NULL && index < gStringTable2->count) return gStringTable2->strings[index];
        return gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) return gStringTable->strings[(u32)id];
    return id == -1 ? gStrNotFoundUpper : gEmptyString;
}

// Clamp to [-2pi, 2pi], wrap into [-pi, pi], clamp again.
static f32 NormalizeYaw(f32 a) {
    f32 v;
    if (a < -6.2831855f)      v = -6.2831855f;
    else if (a > 6.2831855f)  v = 6.2831855f;
    else                      v = a;
    if (v < -3.1415927f)      v += 6.2831855f;
    else if (v > 3.1415927f)  v -= 6.2831855f;
    if (v < -3.1415927f)      return -3.1415927f;
    if (v > 3.1415927f)       return 3.1415927f;
    return v;
}

extern "C" {

// 0x800E3920
// Eases the follow camera's yaw (+0xB4) toward the bearing to this object, clamped per step.
s32 CITrackTarget_Update(u8* arg0, f32 farg0) {
    if (CameraMode_Update(arg0, farg0) == 0) return 0;
    if (*(u8*)(arg0 + 0x55) != 0) {
        u8* cam = *(u8**)(gScriptCtx + 8);
        f32 pos[3];
        f32 d[3];
        f32 n[3];
        NodeRef_GetPosition(pos, arg0 + 0x68);
        d[0] = pos[0] - *(f32*)(cam + 0x98);
        d[1] = pos[1] - *(f32*)(cam + 0x9C);
        d[2] = pos[2] - *(f32*)(cam + 0xA0);
        f32 len2 = (d[2] * d[2]) + ((d[0] * d[0]) + (d[1] * d[1]));
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            n[0] = d[0] * inv;
            n[1] = d[1] * inv;
            n[2] = d[2] * inv;
        }
        f32 yaw = NormalizeYaw(Atan2Safe(n[1], n[0]));
        cam = *(u8**)(gScriptCtx + 8);
        f32 diff = NormalizeYaw(yaw - *(f32*)(cam + 0xB4));
        f32 dead = *(f32*)(arg0 + 0x58);
        f32 a = fabsf(diff);
        if (dead > 0.0f && a > 0.0001f) {
            if (a < dead)        diff = 0.0f;
            else if (diff < 0.0f) diff += dead;
            else                 diff -= dead;
        }
        f32 rate = (100.0f * *(f32*)(arg0 + 0x5C)) * *(f32*)(arg0 + 0x44);
        f32 step = diff * rate * farg0;
        if (step < -10.0f)      step = -10.0f;
        else if (step > 10.0f)  step = 10.0f;
        cam = *(u8**)(gScriptCtx + 8);
        f32* yawAcc = (f32*)(cam + 0xB8);
        s32 apply = 0;
        if (step > 0.0f) {
            if (*yawAcc < 3.0f * step) apply = 1;
        } else {
            if (*yawAcc > 3.0f * step) apply = 1;
        }
        if (apply != 0) *yawAcc = *yawAcc + step;
        CameraInfluence_AveragePitch(*(u8**)(gScriptCtx + 8) + 0x68, *(f32*)(arg0 + 0x60), *(f32*)(arg0 + 0x44));
    }
    return 0;
}

// 0x8011C7A0
// Builds the badge inventory list: one 0x1C-byte row per owned badge (name, description,
// category, icon), plus per-category owned/total counters.
void BadgesBook_Open(u8* arg0) {
    s32 i = 0;
    s32 off = 0;
    *(s32*)(arg0 + 0x4) = 3;
    *(s32*)(arg0 + 0x8) = 4;
    *(s32*)(arg0 + 0x12F0) = 0;
    *(s32*)(arg0 + 0x12F4) = 3;
    *(s32*)(arg0 + 0x4) = 1;
    *(s32*)(arg0 + 0x12F8) = 0;
    *(s32*)(arg0 + 0x12FC) = 0;
    *(s32*)(arg0 + 0x1300) = 0;
    *(s32*)(arg0 + 0x1304) = 0;
    *(s32*)(arg0 + 0x1308) = 0;
    *(s32*)(arg0 + 0x130C) = 0;
    *(s32*)(arg0 + 0x1310) = 0;
    *(s32*)(arg0 + 0x1314) = 0;
    while (i < *(s32*)(gGameDb->data + 0x10AC)) {
        u8* ent = *(u8**)(gGameDb->data + 0x10A8) + off;
        s32 id    = *(s32*)(ent + 0x0);
        u32 hash1 = *(u32*)(ent + 0x4);
        u32 hash2 = *(u32*)(ent + 0x8);
        s32 cat   = *(s32*)(ent + 0xC);
        if (SaveHasBadge(gSaveSystem, (u32)i) != 0) {
            u8* row = arg0 + *(s32*)(arg0 + 0x12F0) * 0x1C;
            char path[0x58];
            *(u32*)(row + 0x1C) = hash1;
            *(const char**)(row + 0x20) = BadgeText(TextIdFromHash(hash1));
            *(u32*)(row + 0x24) = hash2;
            *(const char**)(row + 0x28) = BadgeText(TextIdFromHash(hash2));
            *(s32*)(row + 0x2C) = cat;
            u8* rec = *(u8**)(gGameDb->data + 0x10A8) + id * 0x18;
            SysSprintf(path, "%sinventory_badge_%03d", gBadgeIconPrefix, (int)*(s16*)(rec + 0x14));
            u8* icon = SharedTexture_FindOrRegister(path, 0);
            if (icon == NULL) {
                SysSprintf(path, "%sinventory_badge_placeholder", gBadgeIconPrefix);
                icon = SharedTexture_FindOrRegister(path, 0);
            }
            *(u8**)(row + 0x34) = icon;
            if (fn_80109A0C((s32)(intptr_t)icon) != 0) {
                *(u8**)(row + 0x30) = *(u8**)(row + 0x34);
                *(u8**)(row + 0x34) = NULL;
            }
            *(s32*)(arg0 + 0x12F0) = *(s32*)(arg0 + 0x12F0) + 1;
            *(s32*)(arg0 + cat * 8 + 0x12FC) = *(s32*)(arg0 + cat * 8 + 0x12FC) + 1;
            *(s32*)(arg0 + 0x1314) = *(s32*)(arg0 + 0x1314) + 1;
        }
        off += 0x18;
        i++;
        *(s32*)(arg0 + cat * 8 + 0x12F8) = *(s32*)(arg0 + cat * 8 + 0x12F8) + 1;
        *(s32*)(arg0 + 0x1310) = *(s32*)(arg0 + 0x1310) + 1;
    }
    lbl_805FB2A8 = 0;
}

}  // extern "C"

extern "C" {

}  // extern "C"
