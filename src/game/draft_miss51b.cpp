// Small game-logic functions from 0x80053558-0x80074DA0 (effect/anim state resets, zone and
// distance checks, event dispatch, camera hookup). Verified against the asm.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" u8 gWorldState[];          // 0x803E6D00
extern "C++" void* gEventMgr;           // 0x805FB6C8

extern "C" {

void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC

s32 AttachedEffects_FindRecord(u8* p, u32 hash);                                            // 0x801EC880
void AttachedEffects_ReleaseRecord(u8* p, s32 idx);                                            // 0x801ECFA0

s32 Zones_SendEventFiltered(u8* world, u32 arg, s32 a, s32 b, s32 c, s32 d);             // 0x8012EB74

void Entity_Static_Update(u8* p, f32 dt);                                               // 0x8006F67C
}

extern "C" {

// 0x800596F0
void CharacterShowQuestGiverEffect(u8* arg0, s32 arg1) {
    s32 idx = (s32)(u32)AttachedEffects_FindRecord(arg0 + 0x94, 0xCC70BCDEu);
    if (idx >= 0) {
        AttachedEffects_ReleaseRecord(arg0 + 0x94, idx);
    }
    if (*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 1) {
        PlayAttachedParticleEffectAtEmitter(arg0, 0x9AD02496u, 0xCC70BCDEu);
    }
    if (arg1 != 0) {
        *(s32*)(arg0 + 0x9FC) = 1;
    }
}

// 0x8006E99C
s32 fn_8006E99C(u8* arg0, s32 arg1, s32 hash) {
    // arg1 (r4) is not read. Hashes 0x7B196480 and 0x16D9A0E9 select bit 5 of +0x1B0.
    s32 var = 0;
    if (hash == 0x7B196480 || hash == 0x16D9A0E9) {
        var = (*(u32*)(arg0 + 0x1B0) >> 5) & 1;
    }
    return var;
}

// 0x8006EC6C
void fn_8006EC6C(u8* arg0, s32 hash) {
    s32 val = 0;
    switch ((u32)hash) {
    case 0x76AB8424u:
        val = *(s32*)(arg0 + 0x168);
        break;
    case 0xD80BD679u:
        val = *(s32*)(arg0 + 0x16C);
        break;
    case 0xCCFAC817u:
        val = *(s32*)(arg0 + 0x168);
        break;
    }
    if (val == 0) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        u32 ev = *(u32*)(arg0 + 0x184 + i * 4);
        if (ev != 0) {
            if (ev + 0x69820000u == 0x2DB3u) {
                Zones_SendEventFiltered(gWorldState, (u32)val, 0, 0, 0, 0);
            } else {
                EventSendTo(gEventMgr, ev, arg0, (u32)val, 0, 0);
            }
        }
    }
}

}  // extern "C"
