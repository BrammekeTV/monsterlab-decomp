// Miscellaneous functions from the eighth "missing" draft batch: reaction names for limbs, prop
// hit handling and state steps, HUD tint pushes, small object-array helpers, conversation HUD
// hooks, effect spawn/despawn and a callback-table removal.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

typedef void (*VisFn)(void*, s32);                 // object vtable slot (self, arg)

extern "C" {

void*  EventPost(s32 id, void* sender);                                   // 0x801F3918

s32    PlaySoundAt(u8* sound, s32 owner, u8* pos, s32 b);     // 0x80209ABC

void   ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

s32    fn_80063D6C(u8* self, u8* a, void* pos, u8* b, s32 c, s32 d, s32 e);   // 0x80063D6C
void   fn_800645C8(u8* self, void* pos);                                  // 0x800645C8
void   ProjectileAnimate(u8* self, s32 a, s32 b, s32 c);                        // 0x800653F4

void*  MemAllocCounted(s32 n);                                                // 0x801D40E0

u32    fn_801F38F8(u8* a3);                                               // 0x801F38F8
u8*    AudioListeners_Reset(u8* v);                                              // 0x80209814

extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level

extern void* gVoiceSfxHandle;                   // 0x805FBBAC (voice SFX handle)

// 0x80065200
// Prop hit: runs the hit test under the lock, plays the hit sound, calls the prop's vtable +0x14
// handler and posts an event with the prop's two vectors. Returns 0 when the test fails, else 1.
s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6) {
    ScopedLock lock;

    ScopedLockCtor(&lock);
    if (fn_80063D6C(arg0, arg1, arg2, arg3, arg4, arg5, arg6) == 0) {
        ScopedLockDtor(&lock, -1);
        return 0;
    }
    fn_800645C8(arg0, arg2);
    u8* snd = *(u8**)(*(u8**)(arg0 + 0x228) + 0x108);
    if (snd != NULL) {
        if (*(u8*)(snd + 0x5) & 1) {
            if (*(s32*)(arg0 + 0x250) < 0) {
                if (gVoiceSfxHandle == NULL) {
                    void* v = MemAllocCounted(1);
                    if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                    gVoiceSfxHandle = v;
                }
                *(s32*)(arg0 + 0x250) = PlaySoundAt((u8*)(*(u8**)(*(u8**)(arg0 + 0x228) + 0x108)), (s32)arg0, (u8*)(*(void**)(arg0 + 0x4)), 0);
            }
        } else {
            PlaySoundAt((u8*)snd, (s32)NULL, (u8*)(*(void**)(arg0 + 0x4)), 0);
        }
    }
    (*(VisFn*)(*(u8**)arg0 + 0x14))(arg0, 0);
    s32 x = *(s32*)(*(u8**)(arg0 + 0x228) + 0x10);
    if (x != 0) {
        ProjectileAnimate(arg0, x, 1, 1);
    }
    ScopedLockDtor(&lock, -1);
    if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev;
        if (*(u8**)(arg0 + 0x23C) != NULL && fn_801F38F8(*(u8**)(arg0 + 0x23C)) != 0) {
            ev = (u8*)EventPost(0, *(u8**)(arg0 + 0x23C));
        } else {
            ev = (u8*)EventPost(0, NULL);
        }
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = *(f32*)(arg0 + 0x194);
            *(f32*)(ev + 0x8) = *(f32*)(arg0 + 0x198);
            *(f32*)(ev + 0xC) = *(f32*)(arg0 + 0x19C);
            *(f32*)(ev + 0x10) = *(f32*)(arg0 + 0x1AC);
            *(f32*)(ev + 0x14) = *(f32*)(arg0 + 0x1B0);
            *(f32*)(ev + 0x18) = *(f32*)(arg0 + 0x1B4);
            *(u8**)(ev + 0x1C) = *(u8**)(arg0 + 0x228);
            *(s32*)(ev + 0x20) = *(s32*)(arg0 + 0x30);
        }
    }
    return 1;
}

// 0x8010720C
// Returns the word at +4 of level `arg0`'s 0x20-byte level record, or 0 for ids >= 0x43.
u32 fn_8010720C(u32 arg0) {
    if (arg0 < 0x43u) {
        return *(u32*)(gLevelFlags + ((arg0 & 0xFF) << 5) + 0x4);
    }
    return 0;
}

}  // extern "C"
