// Tutorial / part-selection callbacks (LT_*) and object kill helpers (KillX), verified against asm.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

void UpdateAllZoneEntities(void);  // 0x80010228 (C++ linkage, defined in game_flow.cpp)

extern "C" {

void Prop_ClearHighlight(u8* obj);                    // 0x8006C6AC
void fn_8006CB54(u8* out, u8* obj);           // 0x8006CB54 (writes a vec3)
void PathKillNodeEffect(u8* rec, s32 junction);      // 0x800D5BD4
void SpawnTableRemove(s32 handle);                 // 0x800D7288
u8*  ObjDbLookup(void* db, s32 id);           // 0x800D39BC
u8*  ObjRefDtor(u8* ref, s32 flags);          // 0x800D50D0
s32  WorldGetPhase(void* world);              // 0x800D83A8

// Globals
extern u8   gGame[];                          // 0x803B53A0
extern void* gObjDb;                          // 0x805FB180
extern u8*  lbl_805FAF78;                     // 0x805FAF78 (part-selection state pointer)

extern f32  lbl_805FC894;                     // 0x805FC894 (float constant, 1.0f)
}

extern "C" {

// 0x800FB490
// Kills an entity: calls its virtual at +0x58, then sets the 0x80 flag on its sub-record at +0x4.
void KillEntity(void* a0) {
    u8* obj = (u8*)a0;
    if (obj != NULL) {
        SpawnTableRemove(*(s32*)(obj + 0x2C));
        (*(void (**)(u8*))(*(u8**)obj + 0x58))(obj);
        u8* sub = *(u8**)(obj + 0x4);
        *(s32*)(sub + 0x20) = *(s32*)(sub + 0x20) | 0x80;
    }
}

// 0x8001D3F4
// Clears the highlight state of the five part slots and refreshes the zone entities.
void KillHighlights(void) {
    u8* hl = lbl_805FAF78;
    if (hl == NULL) return;
    *(s32*)(hl + 0xA80) = -1;
    for (s32 i = 0; i < 5; i++) {
        u8* a = *(u8**)(*(u8**)hl + i * 4 + 0xC50);
        if (a != NULL) Prop_ClearHighlight(a);
        u8* b = *(u8**)(hl + i * 0x1A4 + 0x1A8);
        if (b != NULL) {
            Prop_ClearHighlight(b);
            f32 v[4];
            fn_8006CB54((u8*)v, b);
            v[3] = lbl_805FC894;
            u8* d = *(u8**)(b + 0x90);
            *(f32*)(d + 0x38) = v[0];
            *(f32*)(d + 0x3C) = v[1];
            *(f32*)(d + 0x40) = v[2];
            *(f32*)(d + 0x44) = v[3];
        }
    }
    UpdateAllZoneEntities();
}

// 0x800E9818
// When the world is in phase 2, copies the object at a1 and runs PathKillNodeEffect on it for junction a0.
void KillParticleAtJunction(u32 a0, u32 a1) {
    s32 ref[0x101];  // 0x404-byte object copy
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* rec = ObjDbLookup(gObjDb, (s32)a1);
        for (s32 i = 0; i < 0x101; i++) ref[i] = ((s32*)rec)[i];
        PathKillNodeEffect((u8*)ref, (s32)a0);
        ObjRefDtor((u8*)ref, -1);
    }
}

// 0x800F1A88
// Tail call: if the target is non-null, calls its virtual at +0x58 on it.
void KillProp(u32 a0) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (obj == NULL) return;
    (*(void (**)(u8*))(*(u8**)obj + 0x58))(obj);
}

}  // extern "C"
