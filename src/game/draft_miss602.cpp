// Small functions in 0x8008xxxx-0x800Bxxxx (ray-scene checks, UI setup, event broadcast, vector helpers).
#include "types.h"
#include <math.h>

extern "C++" u8 gWorldState[];
extern "C++" s32 gZoneResourceSize;
extern "C++" void* gEventMgr;
extern "C++" void* gVoiceSfxHandle;

extern "C" {

void    EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32     PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                          // 0x80209E70

void*   MemAllocCounted(s32 n);                                                              // 0x801D40E0
u8*     AudioListeners_Reset(u8* v);                                                            // 0x80209814

// Returns the zone record: *(gWorldState)->0x1A4 plus gZoneResourceSize bytes.
static u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

// True for the three message hashes that trigger the EventSend in RobotEvolution_OnIntroExit.
static s32 IsEventKey(s32 v) {
    if (v == 0x0C898A89) return 1;
    if (v < 0x0C898A89) return v == (s32)0xB4CA5278U;
    return v == 0x5DB90DD2;
}

// 0x8008FEAC
// Walks the zone's entity list and sends the 0xF15918A6 event to entities whose message key matches,
// then creates the voice SFX handle once and plays the cue.
void RobotEvolution_OnIntroExit(void) {
    u8* z0 = ZoneRecord();
    s32 total = *(s32*)(z0 + 0x94) + *(s32*)(z0 + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* z = ZoneRecord();
        u8* ent;
        u8* rec;
        if (i < *(s32*)(z + 0x94)) {
            u8** arr = *(u8***)(z + 0x120);
            ent = arr[i];
            rec = *(u8**)(z + 0x8C) + i * 0x40;
        } else {
            s32 k = i - *(s32*)(z + 0x94);
            ent = *(u8**)(*(u8**)(z + 0x12C) + k * 4);
            rec = *(u8**)(z + 0x90) + k * 0x40;
        }
        if ((*(s32*)(rec + 0x1C) & 0x40) && ent != NULL) {
            u8* p9c = *(u8**)(ent + 0x9C);
            s32 key = (p9c != NULL) ? *(s32*)(p9c + 0x8) : 0;
            if (IsEventKey(key)) {
                EventSend(gEventMgr, ent, NULL, 0xF15918A6U, 0, 0, 1, 0);
            }
        }
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(0x58D10FEFU, 0, 0, 0, 0, 0);
}

}  // extern "C"
