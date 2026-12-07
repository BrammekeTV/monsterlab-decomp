// Missing functions batch 12: arm-wrestle arm movement, brain chunk updates, astral pickup,
// field-repair health assignment, battle HUD turn marker, limb loss sequence, misc script callbacks.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"

void  BrainChunk_UpdateFlight(u8* chunk, s32 a, f32 dt);                         // 0x80082474

void  BadgesBook_StepType(u8* badges, s32 type);                             // 0x8011CE04

extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

extern u8  gLabBooksSections[];           // 0x805FB248 (lab books section table pointer)

}

static const u32 kHashBadges = 0x880E941Cu;          // "badges"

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

// 0x80115D60
// Increments the given badge type if the lab books section table has an object that answers the
// "badges" query.
void Badges_IncType(s32 a0) {
    u8* table = *(u8**)gLabBooksSections;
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
