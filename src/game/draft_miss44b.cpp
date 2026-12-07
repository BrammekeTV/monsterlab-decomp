// Second half of the miss44 drafts: screen-set UI element helpers (UIActivationGrid_*,
// UIElement_*), Statistics display hook, NIS frame effects, the combat-leave check and the
// SFX voice table reset. Checked against the asm (sh tools/dump.sh <name>).
#include "types.h"

extern "C" {

s32         fn_8016195C(void* p, s32 a, s32 b, void* c);    // 0x8016195C
void        StatisticsBook_StepDisplay(void* p, s32 a);                    // 0x8011D69C
BOOL        StatusFlags_Test(s32 flags);                         // 0x801F56FC
BOOL        fn_80142358(void);                              // 0x80142358
u32         fn_80142468(void);                              // 0x80142468
u32         IsMultiPlayer(void);                            // src/game/small_800Fc.cpp
void        fn_801FF2A8(u8* audio, s32 handle);             // 0x801FF2A8 (audio voice release)
void        Audio_StopAllSlots(u8* audio);                         // 0x801FF47C
}

extern u8   lbl_805FB248[];                                 // 0x805FB248 (table pointer word)
extern u8   lbl_8040E5F0[];                                 // 0x8040E5F0 (frame effects object)
extern u8   lbl_80559D78[];                                 // 0x80559D78 (0x28-byte audio voice records)
extern s32  lbl_805FB6B8;                                   // 0x805FB6B8
extern f32  lbl_806004F0;                                   // 0x806004F0 (zero constant)

extern u8   gAudio[];

typedef void* (*HashGetFn)(void* self, u32 hash);           // vtable slot taking (object, hash)

static const u32 kHashStatistics = 0xE94C961Du;             // "Statistics"

extern "C" {

// 0x801139F0
void Statistics_IncDisplay(s32 a0) {
    u8* table = *(u8**)lbl_805FB248;
    void* found = NULL;
    if (table != NULL) {
        u8* sub = *(u8**)(table + 0x8);
        if (sub != NULL) {
            found = ((HashGetFn)(*(void**)(*(u8**)sub + 0x28)))(sub, kHashStatistics);
        }
    }
    if (found != NULL) {
        StatisticsBook_StepDisplay(found, a0);
    }
}

// 0x801DBBC0
void StartNISFrameFx(void) {
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
}

// 0x801DBC98
void StartNISTVStaticFrameFx(void) {
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x10, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
    fn_8016195C(lbl_8040E5F0, 0x12, 0, NULL);
}

// 0x801408F8
ScriptValue ShouldWeLeaveCombat(void) {
    s32 ok = 0;
    if (StatusFlags_Test(0x10) != 0 && fn_80142358() != 0) {
        ok = 1;
    }
    if (ok != 1) {
        if ((StatusFlags_Test(4) != 0 || StatusFlags_Test(8) != 0) && fn_80142358() != 0) {
            ok = 1;
        }
    }
    if (ok != 1) {
        if (fn_80142468() != 1) {
            return 0;
        }
    }
    return IsMultiPlayer() != 0 ? 1 : 0;
}

// 0x8020A59C
void StopAllSFX(void) {
    f32 zero = lbl_806004F0;
    s32 i;
    for (i = 0; i < 0x100; i++) {
        u8* rec = lbl_80559D78 + i * 0x28;
        if (*(s32*)rec == 0) {
            continue;
        }
        if (*(s32*)(rec + 0x14) != -1) {
            fn_801FF2A8(gAudio, *(s32*)(rec + 0x14));
            *(s32*)(rec + 0x14) = -1;
        }
        *(s32*)(rec + 0x0) = 0;
        *(s32*)(rec + 0x4) = lbl_805FB6B8;
        *(f32*)(rec + 0x8) = zero;
        *(f32*)(rec + 0xC) = zero;
        *(f32*)(rec + 0x10) = zero;
        *(s32*)(rec + 0x14) = -1;
        *(f32*)(rec + 0x18) = zero;
        *(s32*)(rec + 0x20) = 0;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x1C) = -1;
    }
    Audio_StopAllSlots(gAudio);
}

}  // extern "C"
