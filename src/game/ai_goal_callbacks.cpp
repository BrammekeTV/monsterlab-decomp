// AI goal script callbacks in 0x801038xx-0x801039xx: the monster AI's goal setters (SetGoal,
// SetPersistentGoal, KillGoal, ...), movement commands (SetVelocity, SetFleeGoal, JumpToTarget,
// SimpleProjectile, RequestMeleeAttack, ...) and target queries (WithinRangeOfTarget,
// TargetIsLeft, ...). Each one takes the monster as its first argument (u32 a3) and passes it on
// to the implementation at the address given in the comment; the arguments are forwarded
// unchanged, so the behaviour is that of the original tail calls.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
// Implementations (hand-decompiled elsewhere in src/game).
s32  AiCharacterChooseGuard(u8* p);                       // 0x80062470  ChooseGuard target
s32  AiCharacterClearLineToTarget(u8* p, f32 r);                // 0x80060C90  line-to-target check
void AiCharacterJumpToTarget(u8* p);                       // 0x80061CC0  jump to target
void AiCharacterKillGoal(u8* p, u32 goal);             // 0x80060004  remove the current goal
void AiCharacterKillPersistentGoal(u8* p, u32 goal);             // 0x8005F4F8  remove the persistent goal
void AiCharacterMultiCountAction(u8* p, s32 hash, s32 flag);   // 0x80061FDC  multi-count action
s32  AiCharacterNavTargetIsLeft(u8* p);                       // 0x80062A98  navigation target is to the left
s32  AiCharacterRequestMeleeAttack(u8* p);                       // 0x80062398  request a melee attack
s32  AiCharacterRequestRangedAttack(u8* p);                       // 0x80062174  request a ranged attack
void AiCharacterSetFleeGoal(u8* p, f32 a, f32 b);         // 0x80060920  set the flee goal
void AiCharacterSetGoal(u8* p, s32 goal, f32 prio);   // 0x80060198  set a goal
void AiCharacterSetGoalWithTarget(u8* p, s32 goal, s32 target, f32 prio); // 0x8006023C  set a goal with a target
void AiCharacterSetGuardGoal(u8* p, s32 value, f32 extra, f32 prio); // 0x8006066C  set the guard goal
void AiCharacterSetPersistentGoal(u8* p, u32 goal, f32 prio);   // 0x8005F81C  set a persistent goal
void AiCharacterSetPersistentGoalWithTarget(u8* p, s32 extra, u32 goal, f32 prio); // 0x8005FAAC  persistent goal with a target
void AiCharacterSetVelocity(u8* p, f32 vx, f32 vy);       // 0x800619A4  set the velocity
void AiCharacterFireSimpleProjectile(u8* p, u8* owner);            // 0x80061844  fire a simple projectile
s32  AiCharacterTargetIsFarBelow(u8* p);                       // 0x800623D4  target is far below
s32  AiCharacterTargetIsLeft(u8* p);                       // 0x800629E8  target is to the left
s32  AiCharacterWithinAngleOfNav(u8* p, f32 deg);              // 0x800612B8  within an angle of the navigation target
s32  AiCharacterWithinAngleOfTarget(u8* p, f32 deg);              // 0x80061024  within an angle of the target
s32  AiCharacterWithinJumpRange(u8* p);                       // 0x80061770  within jump range
s32  AiCharacterWithinRangeOfTarget(u8* p, f32 radius);           // 0x80060FA8  within range of the target
}

// Monster pointer from a script argument (the script passes the object address as an integer).
static inline u8* AiMonster(u32 a) { return (u8*)(uintptr_t)a; }

// 0x80103608
s32 ChooseGuard(u32 a3, f32 f1) {
    // f1 is not read by the implementation; it is passed through untouched.
    return AiCharacterChooseGuard(AiMonster(a3));
}

// 0x8010360C
s32 ClearLineToTarget(u32 a3, f32 f1) {
    return AiCharacterClearLineToTarget(AiMonster(a3), f1);
}

// 0x80103748
void JumpToTarget(u32 a3) {
    AiCharacterJumpToTarget(AiMonster(a3));
}

// 0x8010374C
void KillGoal(u32 a3, u32 a4) {
    AiCharacterKillGoal(AiMonster(a3), a4);
}

// 0x80103750
void KillPersistentGoal(u32 a3, u32 a4) {
    AiCharacterKillPersistentGoal(AiMonster(a3), a4);
}

// 0x80103754
void MultiCountAction(u32 a3, u32 a4, s32 a5) {
    AiCharacterMultiCountAction(AiMonster(a3), (s32)a4, a5);
}

// 0x80103758
s32 NavTargetIsLeft(u32 a3) {
    return AiCharacterNavTargetIsLeft(AiMonster(a3));
}

// 0x80103898
s32 RequestMeleeAttack(u32 a3, f32 f1) {
    // f1 is not read by the implementation; it is passed through untouched.
    return AiCharacterRequestMeleeAttack(AiMonster(a3));
}

// 0x8010389C
s32 RequestRangedAttack(u32 a3, f32 f1) {
    // f1 is not read by the implementation; it is passed through untouched.
    return AiCharacterRequestRangedAttack(AiMonster(a3));
}

// 0x801038E8
void SetFleeGoal(u32 a3, f32 f1, f32 f2) {
    AiCharacterSetFleeGoal(AiMonster(a3), f1, f2);
}

// 0x801038EC
void SetGoal(u32 a3, u32 a4, f32 f1) {
    AiCharacterSetGoal(AiMonster(a3), (s32)a4, f1);
}

// 0x801038F0
void SetGoalWithTarget(u32 a3, void* a4, u32 a5, f32 f1) {
    AiCharacterSetGoalWithTarget(AiMonster(a3), (s32)(uintptr_t)a4, (s32)a5, f1); // lint:ok (32-bit Win32 build: the target is an address)
}

// 0x80103904
void SetGuardGoal(u32 a3, void* a4, f32 f1, f32 f2) {
    AiCharacterSetGuardGoal(AiMonster(a3), (s32)(uintptr_t)a4, f1, f2); // lint:ok (32-bit Win32 build: the target is an address)
}

// 0x80103918
void SetPersistentGoal(u32 a3, u32 a4, f32 f1) {
    AiCharacterSetPersistentGoal(AiMonster(a3), a4, f1);
}

// 0x8010391C
void SetPersistentGoalWithTarget(u32 a3, void* a4, u32 a5, f32 f1) {
    AiCharacterSetPersistentGoalWithTarget(AiMonster(a3), (s32)(uintptr_t)a4, a5, f1); // lint:ok (32-bit Win32 build: the target is an address)
}

// 0x80103974
void SetVelocity(u32 a3, f32 f1, f32 f2) {
    AiCharacterSetVelocity(AiMonster(a3), f1, f2);
}

// 0x801039A4
void SimpleProjectile(u32 a3, u32 a4) {
    AiCharacterFireSimpleProjectile(AiMonster(a3), AiMonster(a4));
}

// 0x801039A8
s32 TargetIsFarBelow(u32 a3) {
    return AiCharacterTargetIsFarBelow(AiMonster(a3));
}

// 0x801039AC
s32 TargetIsLeft(u32 a3) {
    return AiCharacterTargetIsLeft(AiMonster(a3));
}

// 0x801039B0
s32 WithinAngleOfNav(u32 a3, f32 f1) {
    return AiCharacterWithinAngleOfNav(AiMonster(a3), f1);
}

// 0x801039B4
s32 WithinAngleOfTarget(u32 a3, f32 f1) {
    return AiCharacterWithinAngleOfTarget(AiMonster(a3), f1);
}

// 0x801039B8
s32 WithinJumpRange(u32 a3) {
    return AiCharacterWithinJumpRange(AiMonster(a3));
}

// 0x801039BC
s32 WithinRangeOfTarget(u32 a3, f32 f1) {
    return AiCharacterWithinRangeOfTarget(AiMonster(a3), f1);
}
