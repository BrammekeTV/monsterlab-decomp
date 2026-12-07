// Small functions: combat HUD input toggles, character ground/flag helpers, collision checks,
// splash/books/monster cleanup, friend list floaty, name check (0x8001CD4C - 0x80140404).
#include "types.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*  AnimSetGetClip(void* set, s32 index);                                                  // 0x801AC164

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void   TextureRelease(void* tex);                                                              // 0x80184028

s32    WorldGetPhase(void* world);                                                             // 0x800D83A8
void   WorldSendEvent(void* world, s32 id, int a, int b, int c);                               // 0x800D87EC
u8*    fn_80021750(void);                                                                      // 0x80021750

void   LT_UpdateSlotPart(u8* mgr, s32 index, u8* slot);                                              // 0x8001D718
void   CharacterDamageAllParts(void* mon, s32 kind);                                                       // 0x8004DE74

s32    fn_80062C38(u8* a);                                                                     // 0x80062C38
void   Matchup_FreeMonsterEntries(void);                                                                      // 0x8013E2DC
void   AnimActor_Update(u8* obj, f32 t);                                                            // 0x8018A948
void   AnimPlayerRestart(void* p);                                                                   // 0x8018C3D0

void*  EntityHandle_Resolve(void* anim, s32 a);                                                         // 0x801B7198

s32    fn_801ED538(u8* a3);                                                                    // 0x801ED538

extern u8          gGame[];               // 0x803B53A0

extern u8          lbl_803C4298[];        // 0x803C4298 (+4: object with vtable)

extern u8*         lbl_805FAF78;          // 0x805FAF78 (lightning manager)

extern void*       gSplashScreenSlots[];        // 0x805FB208 (splash textures)
extern u8*         gLabBooksSections;          // 0x805FB248 (lab books section table pointer)

extern u8*         lbl_805FBBE0;          // 0x805FBBE0 (save block pointer)

extern f32         lbl_805FEA50;          // 1.0f
extern f32         lbl_805FEA54;          // 0.0f
extern f32         lbl_805FEB0C;          // 0.0f
extern f32         lbl_805FEB84;          // 5.0f
}

extern "C++" void* gEventMgr;     // 0x805FB6C8

#define WORLD   ((void*)(gGame + 0xD5F0))
#define PLAYER  (*(u8**)(gGame + 0xD614))

typedef u8*  (*GetObjFn)(u8*);
typedef void (*ObjFn)(u8*);
typedef void (*ObjIntFn)(u8*, s32);
typedef void (*ObjHashFn)(u8*, u32, s32, s32);

extern "C" {

// 0x8001CD4C
// Resets the 5 lightning slots: sets each slot's +0x198 to (+0x1A0 - 1), then re-initialises it.
void ClearMonster(void) {
    s32 off = 0;
    for (s32 i = 0; i < 5; i++) {
        u8* slot = lbl_805FAF78 + off;
        *(s32*)(slot + 0x198) = *(s32*)(slot + 0x1A0) - 1;
        LT_UpdateSlotPart(lbl_805FAF78, i, slot);
        off += 0x1A4;
    }
}

// 0x800E4E80
// Plays clip `clip` on the animation of the object at +0x58, flags the clip (+0xC |= 0x10000),
// resets the playing state and clears the link at +0x78.
void CIAnimatedProp_PlayClip(u8* obj, s32 clip) {
    u8* cam = *(u8**)(lbl_803C4298 + 4);
    (*(ObjFn*)(*(u8**)cam + 0x10))(cam);
    s32 handle = fn_801ED538(obj + 0x58);
    u8* anim = (u8*)EntityHandle_Resolve(&handle, 0);
    u8* c = (u8*)AnimSetGetClip(*(void**)(*(u8**)(anim + 0x9C) + 0x48), clip);
    *(u32*)(c + 0xC) |= 0x10000;
    (*(ObjIntFn*)(*(u8**)anim + 0x80))(anim, clip);
    u8* inst = (*(GetObjFn*)(*(u8**)anim + 0x10))(anim);
    AnimPlayerRestart(inst);
    AnimActor_Update(inst, lbl_805FEA54);
    u8* link = *(u8**)(obj + 0x78);
    if (link != NULL) {
        *(f32*)(link + 0x44) = lbl_805FEA50;
        *(u8*)(*(u8**)(obj + 0x78) + 0x54) = 0;
        *(u8**)(obj + 0x78) = NULL;
    }
    *(u8*)(obj + 0x54) = 1;
    *(f32*)(obj + 0x44) = lbl_805FEA50;
}

// 0x800EF880
// Copies the checkpoint memory-card block sent (a0->+8) into the game state.
void CheckpointMCSentCallback(u32 a0) {
    memcpy(gGame + 0xFD8, *(void**)((u8*)(uintptr_t)a0 + 8), 0xB470);
}

// 0x800EF89C
// Copies the received checkpoint memory-card block (a0->+8) into the game state.
void CheckpointMCReceivedCallback(u32 a0) {
    memcpy(gGame + 0xFD8, *(void**)((u8*)(uintptr_t)a0 + 8), 0xB470);
}

// 0x800EFF24
// Returns 1 when the value at +0xC0 of the minigame object has run out (rock crushed).
s32 CheckRockCrushed(void) {
    return *(s32*)(fn_80021750() + 0xC0) <= 0;   // cntlzw + rlwnm: zero or negative
}

// 0x800F8AA4
// Hazard touched by an entity: damages/hurts the player on contact (events + reaction kind).
void CheckHazardCollision(void* a0, void* a1) {
    u8* hz = (u8*)a0;
    u8* who = (u8*)a1;
    if (hz == NULL || who == NULL) return;
    u32 flags = *(u32*)(*(u8**)(hz + 0x4) + 0x1C);
    if ((flags & 0x8000) && who != PLAYER && *(s32*)(hz + 0x26C) == 2) {
        EventSend(gEventMgr, who, NULL, 0xDFFBED46u, 0, 0, 0, 0);
    }
    if ((*(u32*)(*(u8**)(hz + 0x4) + 0x1C) & 0x8000) && who == PLAYER && WorldGetPhase(WORLD) == 2) {
        if (*(s32*)(hz + 0x270) != 0) {
            u32 ev = 0;
            if (*(s32*)(hz + 0x268) == 1 && *(f32*)(who + 0xC88) <= lbl_805FEB0C) {
                ev = 0xEA2CD18Cu;
                *(f32*)(who + 0xC88) = lbl_805FEB84;
                CharacterDamageAllParts(who, 5);
            }
            if (*(s32*)(hz + 0x26C) == 2) ev = 0xFBB68D5Au;
            if (ev != 0) EventSend(gEventMgr, who, NULL, ev, 0, 0, 0, 0);
        }
    } else if ((*(u32*)(*(u8**)(hz + 0x4) + 0x1C) & 0x20) && who == PLAYER && WorldGetPhase(WORLD) == 2) {
        if (*(f32*)(who + 0xC88) <= lbl_805FEB0C) {
            s32 k = fn_80062C38(hz);
            if (k == 0 || k == 1) {
                CharacterDamageAllParts(who, 0xA);
            } else if (k == 2) {
                CharacterDamageAllParts(who, 2);
                (*(void (**)(u8*, u32, s32, s32))(*(u8**)hz + 0xA8))(hz, 0x100C6FC7u, 0, 0);
            } else {
                CharacterDamageAllParts(who, 2);
            }
            *(f32*)(who + 0xC88) = lbl_805FEB84;
            EventSend(gEventMgr, who, NULL, 0xEA2CD18Cu, 0, 0, 0, 0);
        }
        EventSend(gEventMgr, hz, NULL, 0x874A902Bu, 0, 0, 0, 0);
    }
}

// 0x800F8D7C
// Obstacle touched during phase 2: the player hitting it signals the obstacle; anything else
// with flag 0x10 gets the generic hit event.
void CheckObstacleCollision(void* a0, void* a1) {
    if (a0 == NULL || a1 == NULL) return;
    if (WorldGetPhase(WORLD) != 2) return;
    if (a1 == (void*)PLAYER) {
        EventSend(gEventMgr, a0, NULL, 0x4686D8CDu, 0, 0, 0, 0);
        return;
    }
    if (*(u32*)(*(u8**)((u8*)a1 + 0x4) + 0x1C) & 0x10) {
        EventSend(gEventMgr, a1, NULL, 0xDFFBED46u, 0, 0, 0, 0);
    }
}

// 0x800F973C
// Clears the save block's +0x100 answer, sends the world event `id`, and returns the answer.
u32 CheckQuestInterrupt(u32 a0) {
    *(s32*)(lbl_805FBBE0 + 0x100) = 0;
    WorldSendEvent(WORLD, (s32)a0, 0, 0, 1);
    return (u32)*(s32*)(lbl_805FBBE0 + 0x100);
}

// 0x800FA950
// Drops the reference on splash texture slot a0 (0 or 1), releasing it when the count hits 0.
void CleanupSplashScreen(BOOL a0) {
    if ((u32)a0 < 2) {
        u8* tex = (u8*)gSplashScreenSlots[a0];
        if (tex != NULL) {
            s32 cnt = *(s32*)(tex + 0x24) - 1;
            *(s32*)(tex + 0x24) = cnt;
            if (cnt == 0) TextureRelease(tex);
            gSplashScreenSlots[a0] = NULL;
        }
    }
}

// 0x8010FF1C
// Closes the currently open lab book (virtual slot 0x10 of the open section) and marks none open.
void CloseBooks(void) {
    u8* tbl = gLabBooksSections;
    if (tbl == NULL) return;
    s32 idx = *(s32*)tbl;
    if (idx == -1) return;
    u8* obj = *(u8**)(tbl + 4 + idx * 4);
    (*(ObjFn*)(*(u8**)obj + 0x10))(obj);
    *(s32*)gLabBooksSections = -1;
}

// 0x80140404
void CleanupMonsters(void) {
    Matchup_FreeMonsterEntries();
}

}  // extern "C"
