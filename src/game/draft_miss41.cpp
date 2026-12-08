// Functions from the miss41 draft batch, rewritten and checked against the asm.
#include "types.h"
#include <math.h>
#include <string.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

// Callees and globals used by this file.
s32       GetRegion(void);

int       SysSprintf(char* buf, const char* fmt, ...);
void*     TextureLoadShared(const char* name);

void*     TaskList_FindByKey(void* p, u32 hash, s32 size);
BOOL      Task_IsValidId(u8* base, u16* id);

void      fn_801EAE20(u8* p, f32 v);

const char* SplashScreen_BuildAssetName(u32 a0, s32 lang, s32 flag);

extern "C++" s32   gTextLanguage;

extern void* gSplashScreenSlots[];
extern u8*   lbl_805FB8D8;

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;   // "FollowWaypointPath"

// 0x801B6DB0
// Sets (a1 != 0) or clears bit 0x2 in the render flags of object a0 and its sub-record at +4.
void SetRenderFlag(void* a0, u32 a1) {
    u8* obj = (u8*)a0;
    if (a1 != 0) {
        if ((*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* t = (u8*)(*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj);
            *(s32*)(t + 0x8) |= 2;
        }
        u8* sub = *(u8**)(obj + 0x4);
        *(s32*)(sub + 0x20) |= 2;
        return;
    }
    if ((*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj) != NULL) {
        u8* t = (u8*)(*(void* (**)(u8*))(*(u8**)obj + 0xC))(obj);
        *(s32*)(t + 0x8) &= ~2;
    }
    u8* sub = *(u8**)(obj + 0x4);
    *(s32*)(sub + 0x20) &= ~2;
}

// Table entry for the waypoint record at node+0x7C (NULL when the id is not in the table).
static u8* WaypointTableEntry(u8* node) {
    u16 id = *(u16*)(node + 0x7C);
    u16 key = id;
    u8* table = lbl_805FB8D8;
    if (!Task_IsValidId(table, &key)) {
        return NULL;
    }
    return table + (((s32)id << 7) & 0x7F80);
}

// 0x801B8A68
// Sets the speed a1 on the waypoint path found under object a0 (two-level lookup).
void SetWaypointPathSpeed(void* a0, f32 a1) {
    u8* node = (u8*)TaskList_FindByKey((u8*)a0 + 0xFC, kHashFollowWaypointPath, 0x70);
    if (node == NULL) {
        return;
    }
    u8* entry = WaypointTableEntry(node);
    node = (u8*)TaskList_FindByKey(entry, 0x9028DA4Eu, 0x78);
    if (node != NULL) {
        u8* entry2 = WaypointTableEntry(node);
        fn_801EAE20(entry2, a1);
    }
}

// 0x800FA860
// Builds the splash screen texture path for index a0 (region-dependent) and stores the texture
// in slot a1 (only slots 0..2).
void SetupSplashScreen(u32 a0, BOOL a1) {
    char buf[0x10C];   // stack space r1+0x8..r1+0x113
    if ((u32)a1 <= 2u) {
        s32 isDefaultRegion = (GetRegion() == 0);
        SysSprintf(buf, "%s", "ui/msa_legal/");
        strcat(buf, SplashScreen_BuildAssetName(a0, gTextLanguage, isDefaultRegion));
        gSplashScreenSlots[a1] = TextureLoadShared(buf);
    }
}

}  // extern "C"
