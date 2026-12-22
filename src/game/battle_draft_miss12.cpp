// Functions of src/game/draft_miss12.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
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

u32   EffectEmitter(void* db, s32 effect, s32 limb);                 // 0x800523B8
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70
Vec3  QuatGetAxisY(const Quat* q);                                   // 0x801452A8
s32   Experiment_GetGrade(void* ray);                                       // 0x80070458 (ignores its argument)
s32   RoundGetAttacker(void* round);                                 // 0x80214F48
void  ScopedLockCtor(ScopedLock* l);                                 // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                      // 0x801F53B0

f32   FieldRepairGetHealthPoints(s32 slot);                                         // 0x8002D524

void  Character_AttachLimbs(u8* chr);                                          // 0x8004B938
void  Character_DetachLimbs(u8* chr);                                          // 0x8004BA50
void  fn_8004C710(u8* chr, s32 a, s32 b);                            // 0x8004C710
void  CharacterRepairPart(u8* fighters, s32 slot, s32 delta);                // 0x8004E060
s32   CharacterGetPartHealth(u8* fighters, s32 slot);                           // 0x8004E2A4
s32   CharacterGetPartMaxHealth(u8* fighters, s32 slot);                           // 0x8004E2C4
u32   CharacterHasPart(u8* fighters, s32 slot);                           // 0x8004E2E4
void  LimbStartFall(u8* limb, s32 on);                                 // 0x8004F3E4
u8*   fn_8006FBDC(void);                                             // 0x8006FBDC
void  fn_800712B4(void);                                             // 0x800712B4
void  fn_800712B8(void);                                             // 0x800712B8
void  BrainChunk_UpdateFlight(u8* chunk, s32 a, f32 dt);                         // 0x80082474
void  BrainHand_GetHoldPos(f32* out, u8* obj);                                // 0x8008684C
void  BadgesBook_StepType(u8* badges, s32 type);                             // 0x8011CE04
void  Session_80146180(Quat* out, const Vec3* axis, f32 angle);           // 0x80146180
f32   Battle_8018BE30(u8* p, f32 t);                                     // 0x8018BE30
void  Game_SetTimeScale(f32 t);                                            // 0x801F0658
u8*   GameDb_FindPartLimbRow(GameDb* db, s32 key);                              // 0x80216658
void  SaveCountFullFieldRepairs(u8* save, s32 n);                                  // 0x80229030

extern u8  gGame[];                  // 0x803B53A0
extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

extern u8* gLabBooksSections;           // 0x805FB248 (lab books section table pointer)
extern u8* gSaveSystem;             // 0x805FBBE0 (save block pointer)

extern const s32 gLimbEmitterIds[];     // 0x80347A60 (limb index -> emitter id)
extern const u32 gEmitterIdHash[];     // 0x803881B4 (emitter id -> emitter)
extern const u32 lbl_805FDDC0[];     // 0x805FDDC0 (pickup sound ids)
extern const f32 lbl_80346398[];     // 0x80346398
extern const f32 lbl_803462E8[];     // 0x803462E8
extern const f32 lbl_803463A8[];     // 0x803463A8
extern const f32 lbl_803460B8[];     // 0x803460B8
extern const f32 lbl_803460C8[];     // 0x803460C8
extern const f32 lbl_803460D8[];     // 0x803460D8
extern u8  gListenerForward[];           // 0x8055C9A8 (Vec3 listener forward vectors, 12 bytes per id)
extern u8  gListenerUp[];           // 0x8055C9D8 (Vec3 listener up vectors, 12 bytes per id)
}

extern const u32 kAbilityEffects[];  // 0x80388258

static const u32 kHashBadges = 0x880E941Cu;          // "badges"

static const u32 kHashAstralAvatar = 0x64073331u;    // "astral_avatar"

// Defined in progress.cpp with C++ linkage.
struct SaveProgress;
extern "C++" {
u32  SaveGetFieldRepairRecord(SaveProgress* s);                      // 0x8022954C
void SaveSetFieldRepairRecord(SaveProgress* s, u32 points);          // 0x80229554
}

typedef u8* (*GetFn)(u8*);

// Flags on a scene object definition: position/orientation dirty bits (0x8000, 0x4000, 0x10000000).
static inline void MarkTransformDirty(u8* def) {
    *(u32*)(def + 0x20) |= 0x8000;
    *(u32*)(def + 0x20) |= 0x10000000;
    *(u32*)(def + 0x20) |= 0x4000;
    *(u32*)(def + 0x20) |= 0x10000000;
}

extern "C" {













// 0x8004A9DC
// A limb is lost during an attack sequence: updates the fighter's limb state, plays the camera and
// hit sounds and spawns the ability particle effects on the lost limb.
void AttackSequence_LoseLimb(void* seq, s32 side, void* part) {
    u8* partp = (u8*)part;
    u8* limb = *(u8**)(partp + 0x20);
    s32 limbIdx = *(s32*)(partp + 4);
    if (limb != NULL) limb -= 0x264;
    u8* chr = *(u8**)(*(u8**)(partp + 0x24) + 0x1C);
    if (chr != NULL) chr -= 0xC48;
    u8* chr2 = *(u8**)(chr + 0xC60);

    Character_DetachLimbs(chr);
    if (limbIdx == 4) {
        fn_8004C710(chr, 1, limbIdx);
    } else if (limbIdx != 1) {
        fn_8004C710(chr, 4, limbIdx);
    }
    Character_AttachLimbs(chr);
    *(s32*)(*(u8**)(partp + 0x28) + 0x28) = 1;
    if (side != RoundGetAttacker(*(void**)((u8*)seq + 4))) PlayCameraAnimation(0x95F2DC8Fu);
    PlaySound(0x66BB2D2Du, 0, 0, 0, 0, 0);
    LimbStartFall(limb, 1);
    Game_SetTimeScale(0.25f);

    u8* limbPart = (*(GetFn*)(*(u8**)limb + 0xCC))(limb);
    u8* list = GameDb_FindPartLimbRow(gGameDb, **(s32**)limbPart);
    if (list != NULL && *(s32*)((u8*)gGameDb + 0x10) == 1) {
        for (s32 i = 0; i < 3; i++) {
            u8* e = list + i * 4;
            if (*(s32*)(e + 0x1C) != -1) {
                s32 emitter = *(s32*)(e + 0x28);
                if (emitter != -1) {
                    PlayAttachedParticleEffectAtEmitter(limb, kAbilityEffects[*(s32*)(e + 0x1C)],
                                                        EffectEmitter(gGameDb, emitter, limbIdx));
                }
            }
        }
    }

    u8* chrPart = (*(GetFn*)(*(u8**)chr2 + 0xCC))(chr2);
    list = GameDb_FindPartLimbRow(gGameDb, **(s32**)chrPart);
    if (list != NULL) {
        s32 wanted = gLimbEmitterIds[limbIdx];
        for (s32 i = 0; i < 3; i++) {
            u8* e = list + i * 4;
            s32 effect = *(s32*)(e + 0x1C);
            if (effect != -1) {
                s32 emitter = *(s32*)(e + 0x28);
                if (emitter == wanted) {
                    PlayAttachedParticleEffectAtEmitter(limb, kAbilityEffects[effect], gEmitterIdHash[emitter]);
                }
            }
        }
    }
    SendNISSignal(0x2516A098u);
}







}  // extern "C"
