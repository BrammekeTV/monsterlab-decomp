#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Dtor used by the 0x988-byte save slot array (SaveSnapshot_Delete is declared with a u8* return in another file).

extern "C" {

void* TaskList_FindByKey(void* p, u32 hash, s32 size);  // 0x801E9D18
BOOL Task_IsValidId(u8* base, u16* id);             // 0x801E7460
s32 fn_801E9678(void* list, void* handle);       // 0x801E9678

s32 SaveCurrentScoreSlot(u8* s);                 // 0x802255FC

extern u8* lbl_805FB8D8;

// 0x801B8D34
// Looks up the waypoint-path record at +0xFC, finds the matching entry and resumes it.
void ResumeFollowingWaypointPath(void* a0) {
    u8* rec;
    u8* base;
    u8* node;
    u8* item;
    u16 id;
    u16 key;

    rec = (u8*)TaskList_FindByKey((u8*)a0 + 0xFC, 0x80B4120Fu, 0x70);
    if (rec == NULL) return;
    id = *(u16*)(rec + 0x7C);
    base = lbl_805FB8D8;
    key = id;
    if (Task_IsValidId(base, &key) != 0) {
        node = base + (((u32)id << 7) & 0x7F80);
    } else {
        node = NULL;
    }
    item = (u8*)TaskList_FindByKey(node, 0x20CE505Du, 0xF8);
    if (item != NULL) {
        u16 key2 = *(u16*)(item + 0x7C);
        fn_801E9678(node, &key2);
    }
}

// 0x801DB494
// Empty function body: returns its first argument unchanged (blr).
s32 Return(s32 a0) {
    return a0;
}

}  // extern "C"
