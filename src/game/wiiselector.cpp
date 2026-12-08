#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {
extern u8 gScriptCtx[];

extern u8* gEventTargetList;
}

extern "C" {
u8* World_FindObjectKind15(u32 a0);

u8* fn_800E5684(u8* p);

void* World_FindEntityType16(void);
}

extern "C++" void* gEventMgr;                   // 0x805FB6C8

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d); // 0x801BA190

// Queues event 0x7E57AD29 for the entry at world+count*4 (count at +0x104, max 0x40), then sets the
// count to 0x40.
static void SendQueuedEvent(u8* world) {
    s32 count = *(s32*)(world + 0x104);
    if (count >= 0x40) return;
    void* target = (void*)(uintptr_t)*(u32*)(world + count * 4);
    EventSend(gEventMgr, target, NULL, 0x7E57AD29u, 0, 0, 1, 1);
    *(s32*)(world + 0x104) = 0x40;
}
}

extern "C" {
// 0x8012642C
void WiiSelectorSetUpCameraView(void) {
    u8* cam;
    u8* obj;
    u8* view;

    if (gEventTargetList != NULL) {
        cam = (u8*)World_FindEntityType16();
        if (cam != NULL) {
            *(u8*)(cam + 0x54) = 1;
            view = World_FindObjectKind15((u32)(uintptr_t)fn_800E5684(cam))  /* lint:ok r3 passthrough */;
            if (view != NULL) {
                *(u8*)(view + 0x54) = 0;
            }
            obj = *(u8**)(gScriptCtx + 0x4);
            ((void (*)(void*))(*(void**)(*(u8**)obj + 0x10)))(obj);
        }
    }
}

// 0x8012660C
void WiiSelector_SetPaused(s32 v) {
    u8* world = gEventTargetList;
    *(s32*)(world + 0x14C) = v;
    if (v == 0) return;
    SendQueuedEvent(world);
}

// 0x80126684
void WiiSelector_SetActive(s32 v) {
    u8* world = gEventTargetList;
    *(s32*)(world + 0x148) = v;
    if (v != 0) {
        *(s32*)(world + 0x14C) = 0;
        return;
    }
    SendQueuedEvent(world);
}
}

// 0x8012670C
extern "C" s32 WiiSelector_IsActive(void) { return *(s32*)(gEventTargetList + 0x148); }
