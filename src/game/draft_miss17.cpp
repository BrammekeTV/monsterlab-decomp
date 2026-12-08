// Small functions: combat HUD input toggles, character ground/flag helpers, collision checks,
// splash/books/monster cleanup, friend list floaty, name check (0x8001CD4C - 0x80140404).
#include "types.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32    WorldGetPhase(void* world);                                                             // 0x800D83A8
void   WorldSendEvent(void* world, s32 id, int a, int b, int c);                               // 0x800D87EC

void   LT_UpdateSlotPart(u8* mgr, s32 index, u8* slot);                                              // 0x8001D718
void   CharacterDamageAllParts(void* mon, s32 kind);                                                       // 0x8004DE74

s32    fn_80062C38(u8* a);                                                                     // 0x80062C38
void   Matchup_FreeMonsterEntries(void);                                                                      // 0x8013E2DC

extern u8          gGame[];               // 0x803B53A0

extern u8*         lbl_805FAF78;          // 0x805FAF78 (lightning manager)

extern u8*         gLabBooksSections;          // 0x805FB248 (lab books section table pointer)

extern u8*         gSaveSystem;          // 0x805FBBE0 (save block pointer)

extern f32         lbl_805FEB0C;          // 0.0f
extern f32         lbl_805FEB84;          // 5.0f
}

extern "C++" void* gEventMgr;     // 0x805FB6C8

#define WORLD   ((void*)(gGame + 0xD5F0))
#define PLAYER  (*(u8**)(gGame + 0xD614))

typedef void (*ObjFn)(u8*);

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
    *(s32*)(gSaveSystem + 0x100) = 0;
    WorldSendEvent(WORLD, (s32)a0, 0, 0, 1);
    return (u32)*(s32*)(gSaveSystem + 0x100);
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
