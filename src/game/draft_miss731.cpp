// Catch-minigame style screen objects in 0x8002xxxx - 0x8003xxxx (float-heavy).
#include <math.h>

#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void* ScreenSetFindElement(void* set, u32 hash);                 // 0x80198F18
void* ScreenSetsCurrent(void* sets);                             // 0x8018D1E4
u32   StringHash(const char* s);                                 // 0x801EB704
int   SysSprintf(char* buf, const char* fmt, ...);               // 0x80142EF8
void  CatchMinigame_UpdateBase(void* g, f32 dt);                 // 0x800224C4
void  Challenge_ResetHintTimer(u8* p);                                        // 0x800223DC

void  Pickaxe_SetSprayElement(u8* p, u8* obj);                               // 0x80032E44
void  Pickaxe_SetGems(u8* p, s32 a, u8* b);                          // 0x80032EB0

void  Gem_SetElements(u8* a, u8* b, u8* c);                          // 0x800336DC
void  Gem_Hide(u8* p);                                        // 0x80033958

void* MemAllocCounted(s32 n);                                        // 0x801D40E0

u8*   Pickaxe_Init(u8* arg0, u8* arg1, f32* arg2, f32* arg3);     // 0x80032208
}

extern "C++" void* gEventMgr;    // 0x805FB6C8
extern "C++" void* gScreenSets;  // 0x805FB654

extern u8  lbl_80347A10[];       // 0x80347A10 ("gem99" scratch name buffer init)

typedef void (*ElemVFn)(u8*, s32);

extern "C" {

// 0x800317A8
// Init of the dig minigame: looks up the "rock", "pickaxe", "spray", gem and progress-meter screen
// elements, builds the pickaxe object (0x5C0 bytes), pairs each gem with its shatter element and
// sends the start event.
void GemMining_FindElements(u8* arg0) {
    Challenge_ResetHintTimer(arg0);
    void* set = ScreenSetsCurrent(gScreenSets);
    u8* rock = (u8*)ScreenSetFindElement(set, StringHash("rock"));
    (*(ElemVFn*)(*(u8**)(rock + 0x138) + 0x2C))(rock, 0x1A);
    f32 pos[2];
    f32 end[2];
    f32 x = *(f32*)(rock + 0x68);
    f32 y = *(f32*)(rock + 0x6C);
    pos[0] = x;
    pos[1] = y;
    end[0] = x + *(f32*)(rock + 0x74);
    end[1] = y + *(f32*)(rock + 0x78);
    u8* pick = (u8*)ScreenSetFindElement(set, StringHash("pickaxe"));
    (*(ElemVFn*)(*(u8**)(pick + 0x138) + 0x2C))(pick, 0x1A);
    u8* obj = (u8*)MemAllocCounted(0x5C0);
    if (obj != NULL) obj = Pickaxe_Init(obj, pick, pos, end);
    *(u8**)(arg0 + 0xCC) = obj;
    Pickaxe_SetSprayElement(*(u8**)(arg0 + 0xCC), (u8*)ScreenSetFindElement(set, StringHash("spray")));
    Pickaxe_SetGems(*(u8**)(arg0 + 0xCC), *(s32*)(arg0 + 0xA8), *(u8**)(arg0 + 0xC0));
    s32 i = 0;
    s32 off = 0;
    char name[32];
    for (s32 k = 0; k < 10; k++) name[k] = (char)lbl_80347A10[k];
    while (i < *(s32*)(arg0 + 0xA8)) {
        SysSprintf(name, "gem%02d", i + 1);
        u8* gem = (u8*)ScreenSetFindElement(set, StringHash(name));
        SysSprintf(name, "gemshatterB%02d", i + 1);
        Gem_SetElements(*(u8**)(arg0 + 0xC0) + off, gem, (u8*)ScreenSetFindElement(set, StringHash(name)));
        Gem_Hide(*(u8**)(arg0 + 0xC0) + off);
        off += 0x60;
        i += 1;
    }
    *(f32*)(arg0 + 0xD4) = 2.0f;
    void* set2 = ScreenSetsCurrent(gScreenSets);
    *(u8**)(arg0 + 0xAC) = (u8*)ScreenSetFindElement(set2, StringHash("ProgressMeter"));
    if (*(f32*)(arg0 + 0xB4) == 0.0f && *(f32*)(arg0 + 0xB8) == 0.0f && *(f32*)(arg0 + 0xBC) == 0.0f) {
        u8* m = *(u8**)(arg0 + 0xAC);
        *(f32*)(arg0 + 0xB4) = *(f32*)(m + 0x68);
        *(f32*)(arg0 + 0xB8) = *(f32*)(m + 0x6C);
        *(f32*)(arg0 + 0xBC) = *(f32*)(m + 0x70);
        *(f32*)(arg0 + 0xB0) = *(f32*)(m + 0x74);
    }
    *(f32*)(*(u8**)(arg0 + 0xAC) + 0x74) = 0.0f;
    *(f32*)(*(u8**)(arg0 + 0xAC) + 0x68) = 700.0f;
    u8* m = *(u8**)(arg0 + 0xAC);
    (*(ElemVFn*)(*(u8**)(m + 0x138) + 0x2C))(m, 0x18);
    CatchMinigame_UpdateBase(arg0, 0.0f);
    EventSend(gEventMgr, *(void**)(arg0 + 0x90), NULL, 0xF15918A6u, 0, 0, 1, 0);
}

}  // extern "C"
