#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Dtor used by the 0x988-byte save slot array (SaveSnapshot_Delete is declared with a u8* return in another file).
#define SAVE_SLOT_DTOR ((void (*)(void*, s32))SaveSnapshot_Delete)
#define SAVE_SLOT_CTOR ((void (*)(void))SaveSnapshot_Init)

// save.cpp defines these with C++ linkage.
BOOL SaveFileExists(const char* dir, const char* file);  // 0x80011960
s32 SaveGameRead(const char* name, void* data, u32 size);  // asm also passes r6=1; the definition takes 3 args

extern "C" {

void fn_80142870(s32 a3);                        // 0x80142870
void fn_800D81AC(void* w);                       // 0x800D81AC
void* fn_801D40E0(s32 n);                        // 0x801D40E0
void* fn_801E9D18(void* p, u32 hash, s32 size);  // 0x801E9D18
BOOL fn_801E7460(u8* base, u16* id);             // 0x801E7460
s32 fn_801E9678(void* list, void* handle);       // 0x801E9678

u8* SaveSnapshot_Init(u8* p);                          // 0x8022ED60 (slot array ctor)
u8* SaveSnapshot_Delete(u8* p, s32 del);                 // 0x8022ED98 (slot array dtor)
void SaveRestoreFromSnapshot(u8* p);                         // 0x8022EDD8
void* fn_80123364(u8* p, s32 del);               // 0x80123364
void fn_8032F1E8(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8
void fn_8032F358(void* obj, void* cb);           // 0x8032F358
void __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0
s32 ZoneSlot_Release(u8* world, s32 slot);                        // 0x80138380

void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);

s32 SaveCurrentScoreSlot(u8* s);                 // 0x802255FC

extern "C++" void* gEventMgr;
extern u8 gGame[];

extern u8* lbl_805FB2D0;
extern u8* lbl_805FB8D8;
extern u8* lbl_805FBBE0;
extern u8 lbl_805FB2D5;
extern s32 lbl_805FB2C8;

extern const char lbl_805F8FD4[];
extern const char lbl_805F8FD8[];

// 0x801BBB0C
// Fires the pending event stored at +0x24 (if any) to the event manager, then clears it.
void RequestComplete(void* ctx, u32 request, u32 arg) {
    u8* p = (u8*)ctx;
    s32 ev = *(s32*)(p + 0x24);
    if (ev != 0) {
        EventSendTo(gEventMgr, (u32)ev, *(void**)(p + 0x10), 0x41618D7Bu, (int)request, (int)arg);
        *(s32*)(p + 0x24) = 0;
    }
}

// 0x801B8D34
// Looks up the waypoint-path record at +0xFC, finds the matching entry and resumes it.
void ResumeFollowingWaypointPath(void* a0) {
    u8* rec;
    u8* base;
    u8* node;
    u8* item;
    u16 id;
    u16 key;

    rec = (u8*)fn_801E9D18((u8*)a0 + 0xFC, 0x80B4120Fu, 0x70);
    if (rec == NULL) return;
    id = *(u16*)(rec + 0x7C);
    base = lbl_805FB8D8;
    key = id;
    if (fn_801E7460(base, &key) != 0) {
        node = base + (((u32)id << 7) & 0x7F80);
    } else {
        node = NULL;
    }
    item = (u8*)fn_801E9D18(node, 0x20CE505Du, 0xF8);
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

// 0x8012375C
// Returns whether a save file exists and its first slot is flagged in use (reads the save into a local buffer).
u32 SaveManager_CanLoadGame(void) {
    u8 buf[0x31C0];
    u8 flag;
    if (SaveFileExists(lbl_805F8FD4, lbl_805F8FD4) == 0 || lbl_805FB2D5 != 0) {
        return 0;
    }
    fn_8032F1E8(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    flag = buf[0xE00];
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
    return (s8)flag != 0;
}

extern "C" void PortModGrantLoaded(void);   // src/port/port_modgrant.cpp

// 0x80123C94
// Loads the save file into a local buffer and copies the current slot's data into the game state.
void SaveManager_LoadData(void) {
    u8 buf[0x31C0];
    s32 t;
    if (lbl_805FB2D5 != 0) return;
    fn_80142870(0);
    fn_8032F1E8(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    SaveRestoreFromSnapshot(buf + 0xB98 + lbl_805FB2C8 * 0x988);
    PortModGrantLoaded();   // PC port: parts that mods add
    t = *(s32*)(lbl_805FBBE0 + 0x6A8);
    if (t != 0) {
        *(s32*)(gGame + 0xD5F0) = t;
        fn_800D81AC(gGame + 0xD5F0);
    }
    fn_80142870(1);
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
}

// 0x8012423C
// Loads the save file into a freshly allocated temporary block (kept in lbl_805FB2D0).
void SaveManager_LoadDataToTmp(void) {
    u8* t;
    if (lbl_805FB2D5 != 0) return;
    if (lbl_805FB2D0 != NULL) {
        fn_8032F358(lbl_805FB2D0, (void*)fn_80123364);
    }
    t = (u8*)fn_801D40E0(0x31C0);
    if (t != NULL) {
        fn_8032F1E8(t + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    }
    lbl_805FB2D0 = t;
    SaveGameRead(lbl_805F8FD8, t, 0x31C0);
}

// 0x80123868
// Scans the save file's four slots for the first unused one; stores its index in lbl_805FB2C8.
s32 SaveManager_SelectFirstEmptySlot(void) {
    u8 buf[0x31C0];
    u8* p;
    s32 i;
    if (SaveFileExists(lbl_805F8FD4, lbl_805F8FD4) == 0) {
        lbl_805FB2C8 = 0;
        return 1;
    }
    fn_8032F1E8(buf + 0xB98, SAVE_SLOT_CTOR, SAVE_SLOT_DTOR, 0x988, 4);
    SaveGameRead(lbl_805F8FD8, buf, 0x31C0);
    p = buf;
    for (i = 0; i < 4; i++) {
        if ((s8)p[0xE00] == 0) {
            lbl_805FB2C8 = i;
            __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
            return 1;
        }
        p += 0x988;
    }
    __destroy_arr(buf + 0xB98, SAVE_SLOT_DTOR, 0x988, 4);
    return 0;
}

// 0x80131C28
// Releases the zone slot (tail call).
s32 ReleaseZoneSlot(u8* world, s32 slot) {
    return ZoneSlot_Release(world, slot);
}

}  // extern "C"
