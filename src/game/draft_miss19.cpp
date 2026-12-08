// Mixed small functions: monster limb damage, texture lookup, name entry, event manager timers,
// rocket spawn, UI slot cleanup (0x8004DE74 - 0x801ED314).
#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void*        SpawnHelperAttached(void* a, void* owner, void* b);   // 0x8000C508 (C++ linkage, game_spawn.cpp)

extern "C++" void*        gScreenSets;     // 0x805FB654

extern "C" {

void*  ScreenSetFindWidget(void* set, u32 hash);                                                // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                                           // 0x8018D1E4

BOOL   fn_8013E464(void);                                                                       // 0x8013E464

BOOL   ScreenSet_HasScreen(void* set, void* w);                                                         // 0x80198C34

extern u8          gWorldState[];            // 0x803E6D00

extern f32         lbl_80345FC0[];           // 0x80345FC0 (3 floats)

extern s32         lbl_805FB038;             // 0x805FB038 (number of combat part zones)

extern u8*         gNameEntryState;             // 0x805FB2B8 name entry state (0x18 bytes)

// 0x80142358
// True when the HUD has the widget 0x28DCC9E9 but the other widget (0x1B6732BB) does not report
// a state, no combat part zones remain and fn_8013E464 is false.
BOOL fn_80142358(void) {
    BOOL result = FALSE;
    BOOL a = FALSE;
    BOOL b = FALSE;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* wa = ScreenSetFindWidget(set, 0x1B6732BBu);
        void* wb = ScreenSetFindWidget(set, 0x28DCC9E9u);
        if (wa != NULL) a = ScreenSet_HasScreen(set, wa);
        if (wb != NULL) b = TRUE;
    }
    if (lbl_805FB038 <= 0 && !a && b && !fn_8013E464()) result = TRUE;
    return result;
}

// 0x801425DC
// Timer: keeps the stored timestamp (u64 at +0) from running up to 60000000 ticks ahead of the
// current time, then returns the elapsed time since it in milliseconds.
u64 TimeStamp_ElapsedMicros(u8* timer) {
    // The timer's time is stored the way the PowerPC wrote it: high word at +0, low word at +4
    // (TimerReset, TimeStamp_SetNow); a native u64 here would read the words swapped.
    OSTime now = OSGetTime();
    OSTime last = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    if ((u64)(last - now) < 60000000ull) {
        *(u32*)(timer + 4) = (u32)now;
        *(u32*)(timer + 0) = (u32)((u64)now >> 32);
    }
    OSTime stored = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    OSTime elapsed = now - stored;
    return (u64)(((s64)elapsed * 8) / (s64)(OSGetBusClock() / 4 / 125000));
}

// 0x80120B48
// Name entry: appends the character (or, for NUL, deletes the last one) in the name buffer
// (max 0xF characters; a full buffer overwrites the last one). Ignored while locked (+0x14)
// and for a leading space.
void EnterName_AddLetter(const char* a0) {
    u8* st = gNameEntryState;
    if (*(u8*)(st + 0x14) != 0) return;
    s32 n = *(s32*)(st + 0x10);
    if (n == 0 && *a0 == 0x20) return;
    if (st == NULL) return;
    u8 raw = (u8)*a0;
    if ((s8)raw != 0) {
        if (n < 0xF) {
            s32 cur = *(s32*)(st + 0x10);
            gNameEntryState[cur] = raw;
            *(s32*)(st + 0x10) = cur + 1;
            gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
            return;
        }
        st[n - 1] = raw;
        return;
    }
    if (n > 0) {
        *(s32*)(st + 0x10) = *(s32*)(st + 0x10) - 1;
        gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
    }
}

// 0x80120C24
// Name entry: adds a space unless the entry is locked.
void EnterName_AddSpace(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0x20;
        EnterName_AddLetter(&c);
    }
}

// 0x80120BE8
// Name entry: deletes the last character unless the entry is locked.
void EnterName_DelLetter(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0;
        EnterName_AddLetter(&c);
    }
}

// 0x800F88AC
// Fires a rocket at an entity: aims from the default muzzle point (or from just above the
// target when its flag bit is set) to the target's position, spawns the helper and stores the
// direction vector at +0x1AC of the spawned object.
void FireRocketAtEntity(void* a0) {
    if (a0 == NULL) return;
    u8* world = *(u8**)gWorldState;
    void* owner = *(void**)(world + 0x78);
    if (owner == NULL) return;
    u8* ent = (u8*)a0;
    u8* pos = *(u8**)(ent + 0x4);
    f32 target[3];
    f32 origin[3];
    target[0] = *(f32*)(pos + 0x0);
    target[1] = *(f32*)(pos + 0x4);
    target[2] = *(f32*)(pos + 0x8);
    origin[0] = lbl_80345FC0[0];
    origin[1] = lbl_80345FC0[1];
    origin[2] = lbl_80345FC0[2];
    if ((*(u32*)(*(u8**)(ent + 0x4) + 0x1C) >> 13) & 1) {
        origin[0] = target[0];
        origin[1] = target[1];
        origin[2] = (f32)(10.0 + (f64)target[2]);
    }
    f32 args[9];   // origin, direction, direction (passed to the spawn call as a block)
    f32 dx = target[0] - origin[0];
    f32 dy = target[1] - origin[1];
    f32 dz = target[2] - origin[2];
    args[3] = dx;
    args[4] = dy;
    args[5] = dz;
    args[6] = dx;
    args[7] = dy;
    args[8] = dz;
    args[0] = origin[0];
    args[1] = origin[1];
    args[2] = origin[2];
    u8* spawned = (u8*)SpawnHelperAttached(args, owner, target);
    if (spawned != NULL) {
        *(f32*)(spawned + 0x1AC) = args[6];
        *(f32*)(spawned + 0x1B0) = args[7];
        *(f32*)(spawned + 0x1B4) = args[8];
    }
}

}  // extern "C"
