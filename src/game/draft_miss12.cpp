// Missing functions batch 12: arm-wrestle arm movement, brain chunk updates, astral pickup,
// field-repair health assignment, battle HUD turn marker, limb loss sequence, misc script callbacks.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/part.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
#include "game/script_callbacks.h"

s32   RaySceneTest(void* ray);                                       // 0x80070458 (ignores its argument)

void  ScopedLockCtor(ScopedLock* l);                                 // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                      // 0x801F53B0

u8*   fn_8006FBDC(void);                                             // 0x8006FBDC
void  fn_800712B4(void);                                             // 0x800712B4
void  fn_800712B8(void);                                             // 0x800712B8
void  BrainChunk_UpdateFlight(u8* chunk, s32 a, f32 dt);                         // 0x80082474

void  BadgesBook_StepType(u8* badges, s32 type);                             // 0x8011CE04

extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

extern u8  lbl_805FB248[];           // 0x805FB248 (lab books section table pointer)

extern const u32 lbl_805FDDC0[];     // 0x805FDDC0 (pickup sound ids)
extern const f32 lbl_80346398[];     // 0x80346398
extern const f32 lbl_803462E8[];     // 0x803462E8
extern const f32 lbl_803463A8[];     // 0x803463A8

}

static const u32 kHashBadges = 0x880E941Cu;          // "badges"

static const u32 kHashAstralAvatar = 0x64073331u;    // "astral_avatar"

extern "C++" {

}

extern "C" {

// 0x801035C8
// True when the entity's altitude (+0x7D4) is below the given height.
s32 AltitudeLessThan(u32 /*0x2F*/ a0, f32 a1) {
    return *(f32*)((u8*)(uintptr_t)a0 + 0x7D4) < a1;
}

// 0x800EC7EC
// True when one of the three anim slots at +0xA0 plays the given anim and has finished
// (flag 0x10 set, flag 0x20000 clear).
s32 AnimDoneUB(void* a0, u32 a1) {
    for (s32 i = 0; i < 3; i++) {
        u8* slot = *(u8**)((u8*)a0 + 0xA0);
        if (slot != NULL && a1 == *(u32*)(slot + i * 0x24 + 4)) {
            s32 flags = *(s32*)(slot + i * 0x24 + 0x18);
            if (!(flags & 0x20000) && (flags & 0x10)) return 1;
        }
    }
    return 0;
}

// 0x801035DC
// Forwards to the object's virtual method at +0x90 (set percent complete) if there is an object.
void AnimSetPercentComplete(void* a0, f32 a1) {
    if (a0 == NULL) return;
    (*(void (**)(void*, f32))(*(u8**)a0 + 0x90))(a0, a1);
}

// 0x8018BE78
// Current time of the anim held in the first slot, or 0 when there is none.
f32 AnimGetTime(void* anim) {
    u8* a = *(u8**)anim;
    if (a != NULL) {
        u8* data = *(u8**)(a + 0x14);
        if (*(s32*)(data + 0x14) != 0) return *(f32*)(data + 0x24);
    }
    return 0.0f;
}

// 0x8009E600
// Astral avatar picked up a pickup (kind at +0x29C: 0 = energy, 1 = health): plays the sound,
// deactivates the pickup, then adds the table amount to the player's stat (clamped) and records the pickup.
void AstralPickUpCollisionCallback(void* a0, void* a1) {
    u8* pickup = (u8*)a0;
    u8* other = *(u8**)((u8*)a1 + 0x9C);
    s32 id = 0;
    if (other != NULL) id = *(s32*)(other + 8);
    if ((u32)id != kHashAstralAvatar) return;

    PlayExperimentSound(NULL, lbl_805FDDC0[*(s32*)(pickup + 0x29C)], 0);
    *(u8*)(pickup + 0x270) = 0;
    *(u8*)(pickup + 0x268) = 1;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(void (**)(u8*, s32))(*(u8**)pickup + 0x18))(pickup, 0);
    ScopedLockDtor(&lock, -1);

    u8* player = fn_8006FBDC();
    s32 kind = *(s32*)(pickup + 0x29C);
    if (kind == 0) {
        f32 amount = lbl_80346398[RaySceneTest(NULL)];
        u8* stats = *(u8**)(player + 0x198);
        f32 v = *(f32*)(stats + 0x3E8) + amount;
        f32 limit = lbl_803462E8[RaySceneTest(NULL)];
        f32 result;
        if (0.0f < limit) {
            if (v < 0.0f) {
                result = 0.0f;
            } else {
                result = v > limit ? limit : v;
            }
        } else {
            if (v < limit) {
                result = limit;
            } else {
                result = v > 0.0f ? 0.0f : v;
            }
        }
        *(f32*)(stats + 0x3E8) = result;
    } else if (kind == 1) {
        f32 amount = lbl_803463A8[RaySceneTest(NULL)];
        if (amount > 0.0f) {
            fn_800712B8();
        } else if (amount < 0.0f) {
            fn_800712B4();
        }
        f32 v = *(f32*)(player + 0x1C0) + amount;
        f32 result;
        if (v < 0.0f) {
            result = 0.0f;
        } else {
            result = v > 100.0f ? 100.0f : v;
        }
        *(f32*)(player + 0x1C0) = result;
    }
    s32 k = *(s32*)(pickup + 0x29C);
    *(s32*)(player + 0x98) = k;
    *(f32*)(player + 0x90) = (k != -1) ? 3.0f : -1.0f;
}

// 0x80115D60
// Increments the given badge type if the lab books section table has an object that answers the
// "badges" query.
void Badges_IncType(s32 a0) {
    u8* table = *(u8**)lbl_805FB248;
    u8* obj = NULL;
    if (table != NULL) obj = *(u8**)(table + 8);
    u8* badges = NULL;
    if (obj != NULL) badges = (*(u8* (**)(u8*, u32))(*(u8**)obj + 0x28))(obj, kHashBadges);
    if (badges != NULL) BadgesBook_StepType(badges, a0);
}

// 0x8008345C
// Bounce state update: clears the timer at +0x2B8 and runs the shared brain chunk update with dt.
void BrainChunkUpdateBounce(u32 /*0x56*/ a0) {
    u8* chunk = (u8*)(uintptr_t)a0;
    *(s32*)(chunk + 0x2B8) = 0;
    BrainChunk_UpdateFlight(chunk, 1, *(f32*)(gWorldState + 0xC));
}

}  // extern "C"
