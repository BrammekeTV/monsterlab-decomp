// Miscellaneous functions from the seventh "missing" draft batch: combat HUD action refresh,
// animation slot handles, UI element colors, button polling, camera/GX setup, shop/experiment
// chatter, drop-shadow style tuning curve, UI list unlink and a deleting destructor.
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void*  EventPost(s32 id, void* sender);                          // 0x801F3918
void   PadConsumeButtons(s32 chan, u32 mask);                    // 0x801B9BC4
u32    PadGetButtons(s32 chan);                                  // 0x801B9B40

u32    StringHash(const char* s);                                // 0x80143A5C
s32    fn_8000C30C(u8* ctx);                                     // 0x8000C30C

s32 LimbPlayAnimHash(u8* arg0, u32 arg1, s32 arg2);              // 0x8004EED0

void*  fn_800E6228(void);                                        // 0x800E6228
u32    ButtonToMask(u32 button);                                  // 0x80122E88

u32    InputButtonMask(void* obj, u32 flags);                        // 0x801B94F8

u32 EventQueue_InsertSorted(u32 key);                                    // 0x801F2C10
void   Net_PumpPackets(void);                                        // 0x801F357C
void   Net_SubmitCurrentPacket(void);                                        // 0x801F3BB8
BOOL   NetDriver_IsServerOrOffline(void);                                        // 0x801F5220
s32    Net_HasCurrentPacket(void);                                        // 0x801F525C

extern u8   gScriptCtx[];           // 0x803C4298 (+4: camera object with vtable)

extern u8   gInputLock[];           // 0x8047C7D8 (input lock byte)

extern s32 gScriptResultRegister;           // 0x805FB89C (float result register)

extern void* gNetDriver;            // 0x805FB964 (network driver)
extern s32  gNetActive;             // 0x805FB970
extern s32  gNetEnabled;             // 0x805FB974

}

extern "C" {

// 0x8004F398
// Plays the named reaction on the limb.
void LimbPlayReaction(void* limb, const char* name, BOOL special) {
    LimbPlayAnimHash((u8*)limb, StringHash(name), special);
}

// 0x80122FA0
// Returns the subset of button mask a0 (mapped through the active pad profile) that was just
// pressed, consuming those buttons. 0 while input is locked.
u32 /*0x06*/ WasButtonPressed(u32 /*0x36*/ a0) {
    u32 mask;
    if (*gInputLock != 0) return 0;
    if (fn_8000C30C(gScriptCtx) != 0) return 0;
    void* prof = fn_800E6228();
    if (prof != NULL) {
        mask = ButtonToMask(a0);
    } else {
        mask = InputButtonMask(prof, a0);
    }
    u32 hit = mask & PadGetButtons(0);
    if (hit != 0) PadConsumeButtons(0, mask);
    return hit;
}

// 0x801E1BA4
// Returns the script float result register.
f32 fGetResultRegister(void) {
    return *(f32*)((u8*)&gScriptResultRegister);
}

// 0x8000B6A0
// While the movie player is ready: when NetDriver_IsServerOrOffline reports a pending skip, decrements the counter
// at +0x134 (arg1 != 0) or +0x130; otherwise (unless in state 6 / byte 0x43) pauses and posts event 0x65.
void fn_8000B6A0(u8* arg0, s32 arg1) {
    BOOL ready = FALSE;
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
        (*(s32 (**)(void*))(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) {
        ready = TRUE;
    }
    if (ready) {
        if (NetDriver_IsServerOrOffline() != 0) {
            if (arg1 != 0) {
                *(s32*)(arg0 + 0x134) = *(s32*)(arg0 + 0x134) - 1;
                return;
            }
            *(s32*)(arg0 + 0x130) = *(s32*)(arg0 + 0x130) - 1;
            return;
        }
        if (*(s32*)(arg0 + 0x18) != 6 || *(u8*)(arg0 + 0x1D) != 0x43) {
            if (Net_HasCurrentPacket() == 0) Net_PumpPackets();
            if (EventPost(0x65, NULL) == NULL) EventQueue_InsertSorted(-0x5FC00);
            Net_SubmitCurrentPacket();
        }
    }
}

}  // extern "C"
