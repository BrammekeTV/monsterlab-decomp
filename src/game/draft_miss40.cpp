// Misc game functions from the miss40 batch: battle/match request helpers, script-callable
// setters for NIS and tutorial state, entity facing/transform callbacks, and the save banner.
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void   CharacterFaceDirection(Character* c, const Vec3* dir, BOOL now);  // 0x8005B650
void*  ChoiceDestroy(void* c, s32 del);                         // 0x8020F394
void   ChoiceInit(u8* c);
void*  EventPost(s32 id, void* sender);                         // 0x801F3918

void   StatusFlags_Clear(s32 flags);                                  // 0x801F5714
void   NetSession_Start(s32 a, s32 b);                                       // matchup callback
s32    fn_802E9AB0(u8* p, s32 a, s32 b, s32 c, void* cb, s32 d, s32 e, s32 f);
s32    fn_802E6528(s32* args, s32 a, s32 b, s32 c, s32 d);      // 0x802E6528, signature guessed by draft_batch
void   OSLockMutex(u8* p);                                      // 0x8023A5B0
void   OSUnlockMutex(u8* p);                                      // 0x8023A68C
f32    fn_800FB5B8(f32 a, f32 b);                               // 0x800FB5B8

// Globals (declared with the type each file loads them as)
extern u8*  gBattle;

extern u8   gAlertPlayer;
extern s32  gAlertPlayerWord;

extern u8   gConnectionLock[];
extern u8   gNetPlayerData[];
extern u8*  lbl_805FAF78;
extern u8   gSaveSystem[];         // holds the save block pointer
extern s32  lbl_805FB378;
extern s32  gConnectionNesting;

extern f32  lbl_805FD1E8;
extern f32  lbl_805FEB0C;
}

extern "C" {

// 0x8013BB68
// Starts a matchup request under the connection lock: when the request is accepted, copies the
// two player-data words for the matchup slot and sends them with fn_802E6528.
void SendMatchupRequest(void) {
    s32 args[2];
    s32 res;
    u8* slot;

    MatchupCleanup();
    OSLockMutex(gConnectionLock);
    gConnectionNesting += 1;
    res = fn_802E9AB0(&gAlertPlayer, 1, 2, 0, (void*)NetSession_Start, 0, 0, 0);
    if (res != 0) {
        slot = gNetPlayerData + (gAlertPlayer << 5);
        lbl_805FB378 = 1;
        args[1] = *(s32*)(slot + 0x354);
        gAlertPlayerWord = (s32)gAlertPlayer;
        args[0] = *(s32*)(slot + 0x350);
        fn_802E6528(args, 8, args[1], gAlertPlayer, 1);
    }
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
}

// 0x8013FDBC
// Sets the flag from StatusFlags_Clear and posts event 0x46 (rematch declined).
void SendRematchDeclined(void) {
    StatusFlags_Clear(1);
    EventPost(0x46, NULL);
}

// 0x8013FDF8
// Sets the flag from StatusFlags_Clear and posts event 0x4A (time is up).
void SendTimeIsUp(void) {
    StatusFlags_Clear(1);
    EventPost(0x4A, NULL);
}

// 0x8001CDB0
// Copies the monster's +0xA30 block entry (indexed by the current monster slot) into the save
// block's +0x114 field, when a save block exists and has a non-zero count at +0x10E8.
void SetCurrentMonster(void) {
    u8* save = *(u8**)gSaveSystem;
    if (lbl_805FAF78 != NULL && *(s32*)(save + 0x10E8) > 0) {
        s32 idx = *(s32*)(lbl_805FAF78 + 0xAD8);
        *(s32*)(save + 0x114) = *(s32*)(save + (idx << 2) + 0xA30);
    }
}

// 0x800489D4
// Starts the enemy tutorial action: builds a choice record (0x124, 0, 3), stores it in the battle
// tutorial block, sets the enemy action timer from the game data, then destroys the choice.
void SetEnemyTutorialAction(void) {
    u8 choice[0xC];
    u8* tut;
    u8* gdata;
    u8* row;

    ChoiceInit(choice);
    *(s32*)(choice + 0x0) = 0x124;
    *(u8*)(choice + 0x4)  = 0;
    *(s32*)(choice + 0x8) = 3;

    tut = *(u8**)(gBattle + 0xA04);
    *(s32*)(tut + 0x38) = 0x124;
    *(u8*)(tut + 0x3C)  = *(u8*)(choice + 0x4);
    *(s32*)(tut + 0x40) = *(s32*)(choice + 0x8);

    gdata = gGameDb->data;
    row = *(u8**)(gdata + 0x99D0);
    *(f32*)(gBattle + 0xAE0) = *(f32*)(row + 0xDC) - lbl_805FD1E8;
    *(s32*)(gBattle + 0xAE8) = 1;
    *(s32*)(gBattle + 0xAD8) = 1;
    ChoiceDestroy(choice, -1);
}

// 0x800FB66C
// Faces an entity toward (a1, a2) when its flag word (entity+0x4, +0x1C) has bit 0x10 set,
// then stores the turn angle computed by fn_800FB5B8 at +0xDC.
void SetEntityFacing(void* a0, f32 a1, f32 a2, u32 a3) {
    u8* ent = (u8*)a0;
    if (*(s32*)(*(u8**)(ent + 0x4) + 0x1C) & 0x10) {
        Vec3 dir;
        dir.x = a1;
        dir.y = a2;
        dir.z = lbl_805FEB0C;
        CharacterFaceDirection((Character*)a0, &dir, a3 != 0);
        *(f32*)(ent + 0xDC) = fn_800FB5B8(a2, a1);
    }
}

// 0x801B8658
// Copies the four orientation floats from the script argument block into the entity's
// transform (+0xC..+0x18) and sets the entity's update flags (+0x20).
void SetEntityOrientationCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0xC)  = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x10) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x14) = *(f32*)(src + 0x8);
    *(f32*)(ent + 0x18) = *(f32*)(src + 0xC);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

// 0x801B85B8
// Copies the three position floats from the script argument block into the entity's position
// (+0x0..+0x8) and sets the entity's update flags (+0x20).
void SetEntityPositionCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x8) = *(f32*)(src + 0x8);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

}  // extern "C"
