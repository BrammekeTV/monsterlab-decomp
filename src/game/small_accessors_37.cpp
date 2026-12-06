// Tail-call helpers whose targets carry names (the trailing address comment on each prototype tells the
// lint which asm tail call it is), sixteenth round of leaves. The first three were dropped by mistake when
// small_accessors_34 was written (their leaf files were removed and the definitions never made it in); they
// are restored here.
#include "types.h"

extern "C" void Challenge_PlayChatter3(void);                    // 0x80023044
extern "C" void FighterDeleteSlotLink(u8*, s32, s32);            // 0x8020E668
extern "C" void AimMinigame_Update(u8*);                         // 0x8007FE30
extern "C" void AudioSetPaused(void*, int);                      // 0x801FF708
extern "C" s32  UIScreen_FixupNode(s32, u8*);                    // 0x8019914C
extern "C" s32  UIList_Realloc(u8*, void*, s32);                 // 0x80195608
extern "C" void CharacterSetLimbPart(u8*, s32, void*);           // 0x8004CAB4
extern "C" u8*  Limb_Delete(u8*, s32);                           // 0x8004E7D4
extern "C" u8*  Character_Delete(u8*, s32);                      // 0x8004B754
extern "C" void AiCharacter_Update(u8*, f32);                    // 0x8005DC04
extern "C" void CharacterBase_Update(u8*, f32);                  // 0x80053C2C
extern "C" void CharacterBase_Activate(u8*, s32);                // 0x800535F8
extern "C" void Challenge_PlayChatter0(void);                    // 0x80022E10
extern "C" void Challenge_PlayChatter1(void);                    // 0x80022F28
extern "C" void fn_801219F0(u8*, f32, f32);
extern "C" void fn_801384B0(u8*, s32, s32);
extern "C" void fn_801D9164(u8*, u8*, u8*, u8*);
extern "C" u8*  fn_8022E3DC(u8*);
extern "C" u8*  fn_80142500(void*);
extern "C" void fn_801D66C4(f32, f32);
extern u8 lbl_805FD790[];
extern u8* lbl_805FBBE0;
extern u8 lbl_805FB5F0[];
extern u8* lbl_805FB800;
extern f32 lbl_805FFD54;
extern u8* lbl_805FAFB0;

// 0x8004B5EC
extern "C" void fn_8004B5EC(u8* a3, s32 a4, u8* a5) { CharacterSetLimbPart(a3 - 0xC48, a4, a5); }  // lint:ok CharacterSetLimbPart is fn_8004CAB4 in the asm

// 0x800505E8
extern "C" u8* fn_800505E8(u8* a3, s32 a4) { return Limb_Delete(a3 - 0x264, a4); }  // lint:ok Limb_Delete is fn_8004E7D4 in the asm

// 0x8004E58C
extern "C" u8* fn_8004E58C(u8* a3, s32 a4) { return Character_Delete(a3 - 0xC48, a4); }  // lint:ok Character_Delete is fn_8004B754 in the asm

// 0x8003C7E8
extern "C" void fn_8003C7E8(u8* a3) {  // lint:ok Challenge_PlayChatter3 is fn_80023044 in the asm
    *(s32*)(a3 + 0x98C) = 0;
    Challenge_PlayChatter3();
}

// 0x8004C710
extern "C" void fn_8004C710(u8* a3, s32 a4, s32 a5) { FighterDeleteSlotLink(*(u8**)(a3 + 0xC4C), a4, a5); }  // lint:ok FighterDeleteSlotLink is fn_8020E668 in the asm

// The same code at two addresses: scale the aim value at +0xA8, then update the aim minigame.
// 0x8007E92C
extern "C" void fn_8007E92C(u8* a3) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a3 + 0xA8) * *(f32*)lbl_805FD790;
    AimMinigame_Update(a3);
}

// 0x8007E950
extern "C" void fn_8007E950(u8* a3) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a3 + 0xA8) * *(f32*)lbl_805FD790;
    AimMinigame_Update(a3);
}

// 0x801FF908
extern "C" void fn_801FF908(u8* a3, s32 a4) {
    a3[0x2B9] = (u8)a4;
    AudioSetPaused(a3, a4);
}

// 0x80199534
extern "C" s32 fn_80199534(u8* a3) { return UIScreen_FixupNode(*(s32*)a3, a3); }  // lint:ok UIScreen_FixupNode is fn_8019914C in the asm

// 0x80195564
extern "C" s32 fn_80195564(u8* a3, u8* a4) { return UIList_Realloc(a3, a4, *(s32*)a3 - 1); }  // lint:ok UIList_Realloc is fn_80195608 in the asm

// 0x8004B56C
extern "C" void fn_8004B56C(u8* a3, f32 f1) { AiCharacter_Update(a3, f1); }  // lint:ok AiCharacter_Update is fn_8005DC04 in the asm

// 0x8004CB18
extern "C" void fn_8004CB18(u8* a3, f32 f1) { CharacterBase_Update(a3, f1); }  // lint:ok CharacterBase_Update is fn_80053C2C in the asm

// 0x8005DB64
extern "C" void fn_8005DB64(u8* a3, s32 a4) { CharacterBase_Activate(a3, a4); }  // lint:ok CharacterBase_Activate is fn_800535F8 in the asm

// 0x801214D8
extern "C" void fn_801214D8(u8* a3, f32 f1, f32 f2) { fn_801219F0(a3, f1, f2); }

// 0x80131A18
extern "C" void fn_80131A18(u8* a3, s32 a4, s32 a5) { fn_801384B0(a3, a4, a5); }

// 0x801DA208
extern "C" void fn_801DA208(u8* a3, u8* a4, u8* a5, u8* a6) { fn_801D9164(a3, a4, a5, a6); }

// 0x80051EFC
extern "C" u8* fn_80051EFC(void) { return fn_8022E3DC(lbl_805FBBE0); }

// 0x8016E2FC
extern "C" u8* fn_8016E2FC(void) { return fn_80142500(lbl_805FB5F0); }

// 0x801D6780
extern "C" void fn_801D6780(void) {
    u8* p = lbl_805FB800;
    fn_801D66C4(*(f32*)(p + 8), *(f32*)(p + 12));
}

// 1 when the save block exists and the count at +0x10E8 is positive.
// 0x80117948
extern "C" s32 fn_80117948(void) {
    u8* p = lbl_805FBBE0;
    if (p == 0) return 0;
    if (*(s32*)(p + 0x10E8) <= 0) return 0;
    return 1;
}

// The next two start a chatter line when a count of the challenge object is even and above 1.
// 0x800258C0
extern "C" void fn_800258C0(void) {
    s32 n = *(s32*)(lbl_805FAFB0 + 0xC4);
    if (n % 2 != 0) return;
    if (n <= 1) return;
    Challenge_PlayChatter0();
}  // lint:ok Challenge_PlayChatter0 is fn_80022E10 in the asm

// 0x800258EC
extern "C" void fn_800258EC(void) {
    s32 n = *(s32*)(lbl_805FAFB0 + 0xAF0);
    if (n % 2 != 0) return;
    if (n <= 1) return;
    Challenge_PlayChatter1();
}  // lint:ok Challenge_PlayChatter1 is fn_80022F28 in the asm

// 0x801C9148
extern "C" void fn_801C9148(u8* a3, u8* a4, f32 f1) {
    f32 d = *(f32*)(a3 + 12) - *(f32*)(a3 + 8);
    *(f32*)a4 = d;
    f32 r = lbl_805FFD54 - *(f32*)a3;
    *(f32*)a4 = d * (lbl_805FFD54 / (f1 * r));
}
