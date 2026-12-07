// Matchup screen helpers, game-flow quit/cleanup, and small lookups in 0x8001xxxx-0x801Exxxx.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"

// Globals (C++ linkage, as in the other src/ files).
extern u8   gGame[];                    // 0x803B53A0

extern void* gLab;                      // 0x805FBBC8

extern u8*  gTextureCache;               // 0x805FB5A8 texture manager (list head at +4)
extern void* gTextureCacheSecond;              // 0x805FB5AC second list head

extern "C" s32  lbl_805FAE8C;               // 0x805FAE8C (quit-to-menu flag)
extern u8   lbl_80383F58[];             // 0x80383F58
extern u8   gNetChunkSizeTable[];             // 0x8036CA20 (word table, 0x50 entries)

extern "C" {
#include "game/script_callbacks.h"

void   BufferFree(void* p);                                          // 0x801D4980
void   TextureRelease(void* tex);                                    // 0x80184028
void   fn_801731C8(void* p);                                         // 0x801731C8
void   fn_8017323C(u8* list, u8* node);                              // 0x8017323C
void FSM_FixupVtables(void* obj);                         // 0x801BC5F0
void   NodeRef_GetPosition(f32* out, u8* ref);                               // 0x801ED788
s32    fn_8033B1C0(const char* name, u8* entry);                     // 0x8033B1C0

}

extern "C" {

// 0x8016964C
// Reference-counted release of a slot: moves the owner's entry at arg1+0x28 out of the list
// when the owner changes, frees the owner once its count reaches zero, then re-registers.
void TextureOwner_ReleaseSlot(u8* arg0, u8* arg1) {
    u8* cur = *(u8**)(arg1 + 0x30);
    u8* owner = (cur != NULL) ? cur - 4 : NULL;

    if (owner != arg0) {
        *(s32*)(arg1 + 0x24) = *(s32*)(arg1 + 0x24) + 1;
        if (owner != NULL) {
            u8* cur2 = *(u8**)(arg1 + 0x30);
            u8* owner2 = (cur2 != NULL) ? cur2 - 4 : NULL;
            if (owner2 == owner) {
                fn_801731C8(arg1 + 0x28);
                s32 count = *(s32*)(arg1 + 0x24) - 1;
                *(s32*)(arg1 + 0x24) = count;
                if (count == 0) {
                    TextureRelease(arg1);
                }
            }
        }
        fn_8017323C(arg0 + 4, arg1 + 0x28);
    }
}

// Walks one texture list (node link at +0, name at node+0x35 with node = link - 0x28) and returns
// the first node whose name matches, or NULL.
static u8* SearchTextureList(u8* cur, const char* name) {
    while (cur != NULL) {
        u8* node = cur - 0x28;
        if (fn_8033B1C0(name, node + 0x35) == 0) {
            return node;
        }
        cur = *(u8**)cur;
    }
    return NULL;
}

// 0x8016A08C
// Looks a texture up by name in the main list, then in the second list if it is a different list.
u8* TextureCache_FindByName(const char* name) {
    u8* found = SearchTextureList(*(u8**)(gTextureCache + 0x4), name);
    if ((found == NULL) && ((u8*)gTextureCache != (u8*)gTextureCacheSecond)) {
        found = SearchTextureList(*(u8**)((u8*)gTextureCacheSecond + 0x4), name);
    }
    return found;
}

// 0x801BC574
// Points the object's target slot at the static block and runs the setup on it. Returns the object.
void* FSM_Fixup(void* arg0) {
    *(void**)((u8*)arg0 + 0x34) = lbl_80383F58;
    FSM_FixupVtables(arg0);
    return arg0;
}

// 0x801EC03C
// Clears the object's first word and frees its buffer at +4.
void EntityPart_FreeBuffer(u8* arg0) {
    *(s32*)(arg0 + 0x0) = 0;
    BufferFree(*(void**)(arg0 + 0x4));
    *(void**)(arg0 + 0x4) = NULL;
}

// 0x8000CDE8
// Flags that the game should quit to the main menu.
void GameFlowQuitToMainMenu(void) {
    lbl_805FAE8C = 1;
}

// 0x8010A634
// Script lookup into a word table of 0x50 entries; out-of-range index gives 0.
ScriptValue GameNetGetChunkSizeCallback(BOOL a0) {
    if ((u32)a0 <= 0x4FU) {
        return (ScriptValue)*(s32*)(gNetChunkSizeTable + (u32)a0 * 4);
    }
    return 0;
}

// 0x801DDD64
// Returns the state ID stored at +4 of the state entry for the current index (0 if none).
// The entry table is reached through two pointer loads from the script context.
u32 GetCurrentStateID(ScriptCtx* a0) {
    u8* ctx = (u8*)a0;
    u8* entry = NULL;

    if (ctx != NULL) {
        s32 idx = *(s32*)(ctx + 0x4);
        if (idx > -1) {
            u8* table = *(u8**)(*(u8**)ctx);
            entry = table + idx * 0x30;
        }
        if (entry != NULL) {
            return *(u32*)(entry + 0x4);
        }
        return 0U;
    }
    return 0U;
}

// 0x800ECADC
// Distance from the entity's position (at +4 of a0) to the point given by handle a1.
f32 GetDistanceTo(void* a0, u32 a1) {
    f32 ref[3];
    f32 dist = 0.0f;
    u8* pos;
    f32 dx, dy, dz, d2;

    NodeRef_GetPosition(ref, (u8*)(uintptr_t)a1);
    pos = *(u8**)((u8*)a0 + 0x4);
    dx = *(f32*)(pos + 0x0) - ref[0];
    dy = *(f32*)(pos + 0x4) - ref[1];
    dz = *(f32*)(pos + 0x8) - ref[2];
    d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (d2 > 0.0f) {
        dist = sqrtf(d2);
    }
    return dist;
}

// 0x800F92B0
// Distance from the entity's position (at +4 of a0) to the player's position (player at gGame+0xD614).
f32 GetDistanceToPlayer(void* a0) {
    f32 dist = 0.0f;
    u8* pos = *(u8**)((u8*)a0 + 0x4);
    u8* player = *(u8**)(gGame + 0xD614);
    u8* ppos = *(u8**)(player + 0x4);
    f32 dx, dy, dz, d2;

    dx = *(f32*)(pos + 0x0) - *(f32*)(ppos + 0x0);
    dy = *(f32*)(pos + 0x4) - *(f32*)(ppos + 0x4);
    dz = *(f32*)(pos + 0x8) - *(f32*)(ppos + 0x8);
    d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (d2 > 0.0f) {
        dist = sqrtf(d2);
    }
    return dist;
}

// 0x800FA52C
// Returns the experiment word at +0x78 of the lab object.
s32 GetExperimentMSP(void) {
    return *(s32*)((u8*)gLab + 0x78);
}

}  // extern "C"
