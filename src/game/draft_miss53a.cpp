// Helpers and small world/zone/record accessors (0x80007C54 .. 0x80083C80). Verified against the asm.
#include "types.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern ScriptFunc gScriptFuncs[];
extern u8 gWorldState[];          // first word is a pointer to the world object (zone table at +0x1A4)
extern "C++" s32 gZoneResourceSize;

extern "C" {
void* ObjAlloc(u32 size);
BOOL ZoneIsLoaded(void* world, s32 zone);

void NodePool_FreeItem(void* list, void* item);
s32 Skeleton_FindBoneByHash(u8* p, s32 key);
u8* fn_8018A3EC(u8* p);
void* fn_80070400(u8* obj);
s32 Entity_Reset(u8* self, s32 a, s32 b, u8* c);
void Entity_Activate(u8* self, s32 arg1);
void Game_RegisterHandle(u8* p, u32 handle);
void fn_801B7410(void* self, void* p4, void* p5, s32 p6, f32* pos);

s32 fn_8007919C(void);
s32 RobotEvolutionExperiment_RegisterScripts(void);

extern u8* gProjectileSlots[16];      // per-slot record pointers
extern s32 gProjectileSlotInUse[16];      // per-slot "in use" flags
extern s32 gCombatPartZoneLoaded[];        // per-slot flags set by CombatPartZone_MarkLoaded

}

extern "C" {

// 0x801C668C
u8* fn_801C668C(u8* arg0) {
    s32 loaded = 0;
    if (arg0[0] != 0xFF && ZoneIsLoaded(gWorldState, (s32)arg0[1]) != 0) {
        loaded = 1;
    }
    if (loaded != 0) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (s32)arg0[1] * gZoneResourceSize;
        return *(u8**)(zone + 0xBC) + (s32)arg0[0] * 0x3C;
    }
    return NULL;
}

// 0x801B5338
s32 fn_801B5338(u8* arg0, u8* arg1, u32 arg2, f32* arg3, u8 arg4) {
    // Slot 0x10 of the object's vtable, called on arg0 (result is the key's owner handle).
    if ((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0) == NULL) {
        return 0;
    }
    if (Skeleton_FindBoneByHash((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0), (s32)arg2) < 0) {
        return 0;
    }
    u8* obj = (u8*)ObjAlloc(0x2C);
    if (obj != NULL) {
        s32 idx = Skeleton_FindBoneByHash((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0), (s32)arg2);
        fn_801B7410(obj, arg0, arg1, idx, arg3);
        *(u8*)(obj + 0x1C) = arg4;
        return 1;
    }
    return 0;
}

// 0x801DB398
void fn_801DB398(u8* arg0, u32 arg1, u8* arg2) {
    u32 count = *(u32*)(arg0 + 0x4);
    u8* table = *(u8**)arg0;
    u8* hit = NULL;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(table + i * 0x2C) == arg1) {
            hit = table + i * 0x2C;
            break;
        }
    }
    if (hit != NULL && *(u8**)(hit + 0x4) != NULL) {
        s32 script = *(s32*)(hit + 0x14);
        if (script != -1) {
            ScriptFunc* e = &gScriptFuncs[script];
            ((void (*)(u8*, u8*, ScriptFunc*))e->fn)(arg2, hit, e);
        }
        NodePool_FreeItem(*(u8**)(hit + 0x4), arg2);
    }
}

// 0x80007C54
u8* fn_80007C54(void) {
    for (s32 i = 0; i < 16; i++) {
        if (gProjectileSlotInUse[i] != 0) {
            if (gProjectileSlots[i] != NULL) {
                fn_8018A3EC(gProjectileSlots[i]);
            }
            return gProjectileSlots[i];
        }
    }
    return NULL;
}

// arg0 is never read (r3 is overwritten before use); arg1 is the slot index.
// 0x8003DB60
void CombatPartZone_MarkLoaded(u8* arg0, s32 arg1) {
    gCombatPartZoneLoaded[arg1] = 1;
}

// Clears the 0x42-byte per-object record at p (used by 80062DC4 and 80062EA8).
static void ClearRecord(u8* p) {
    for (s32 off = 0; off <= 0x3C; off += 4) {
        *(s32*)(p + off) = 0;
    }
    *(u8*)(p + 0x40) = 0xFF;
    *(u8*)(p + 0x41) = 0;
}

// 0x80062DC4
void GameEntity_Reset(u8* arg0, s32 arg1, s32 arg2) {
    u8* rec = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xB8))(arg0);
    if (rec != NULL) {
        ClearRecord(rec);
    }
    *(u32*)(arg0 + 0x14C) = 0xDC1BFEC5u;
    u8* owner = *(u8**)(arg0 + 0x4);
    *(u8*)(arg0 + 0x150) = 1;
    *(s32*)(arg0 + 0x154) = -1;
    *(s32*)(owner + 0x20) |= 0x200000;
    Entity_Reset(arg0, arg1, arg2, owner);
}

// 0x80062EA8
s32 GameEntity_Activate(u8* arg0, s32 arg1) {
    u8* rec = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xB8))(arg0);
    if (rec != NULL) {
        ClearRecord(rec);
        Game_RegisterHandle(rec, (u32)(uintptr_t)arg0);  // lint:ok 32-bit slot handle compare; revisit with the x64 layout
    }
    Entity_Activate(arg0, arg1);
    return 0;
}

// 0x8006FBB8
s32 RegisterExperimentScriptFuncs(void) {
    fn_8007919C();
    return RobotEvolutionExperiment_RegisterScripts();
}

// 0x8007A598
void fn_8007A598(u8* arg0) {
    *(f32*)(arg0 + 0x1C) = 80.0f;
    *(f32*)(arg0 + 0x20) = 80.0f;
    u8* tex = (u8*)fn_80070400(*(u8**)arg0);
    *(u8**)(arg0 + 0x4) = tex;
    f32 w = *(f32*)(arg0 + 0x1C);
    f32 h = *(f32*)(arg0 + 0x20);
    f32 halfW = 0.5f * w;
    f32 halfH = 0.5f * h;
    *(f32*)(arg0 + 0x28) = (f32)*(u16*)(tex + 0x4) / w;
    *(f32*)(arg0 + 0xC) = -halfW * 0.01f;
    *(f32*)(arg0 + 0x10) = -halfH * 0.01f;
    *(f32*)(arg0 + 0x14) = halfW * 0.01f;
    *(f32*)(arg0 + 0x18) = halfH * 0.01f;
    *(f32*)(arg0 + 0x24) = (f32)*(u16*)(tex + 0x6) / h;
}

// 0x8007CFAC
f32 fn_8007CFAC(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0x10);
}

// 0x8007CFD8
f32 fn_8007CFD8(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0xC);
}

// 0x80083C80
void BrainHead_GoToTrapDoorImpl(u8* arg0) {
    u8* world = *(u8**)gWorldState;
    s32 total = *(s32*)(*(u8**)(world + 0x1A4) + gZoneResourceSize + 0x94)
              + *(s32*)(*(u8**)(world + 0x1A4) + gZoneResourceSize + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* zone = *(u8**)(world + 0x1A4) + gZoneResourceSize;
        s32 countA = *(s32*)(zone + 0x94);
        u8* item;
        u8* ent;
        if (i < countA) {
            item = (*(u8***)(zone + 0x120))[i];
            ent = *(u8**)(zone + 0x8C) + i * 0x40;
        } else {
            item = (*(u8***)(zone + 0x12C))[i - countA];
            ent = *(u8**)(zone + 0x90) + (i - countA) * 0x40;
        }
        if ((*(u32*)(ent + 0x1C) & 0x40) && item != NULL) {
            u8* p9c = *(u8**)(item + 0x9C);
            u32 id = (p9c != NULL) ? *(u32*)(p9c + 0x8) : 0u;
            if ((u32)(id + 0x03CB0000u) == 0x0000E14Cu) {
                u8* pos = *(u8**)(item + 0x4);
                *(f32*)(arg0 + 0x274) = *(f32*)(pos + 0x0);
                *(f32*)(arg0 + 0x278) = *(f32*)(pos + 0x4);
                *(f32*)(arg0 + 0x27C) = 0.0f;
                return;
            }
        }
    }
}

}  // extern "C"
