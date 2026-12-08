// Draft fixes (batch miss621): a segment-sweep helper, the part-action menu builder, the
// character teardown, a tree free and an effect-timer tick.
#include "types.h"
#include <math.h>
#include "game/part.h"

extern "C++" void* gEventMgr;   // 0x805FB6C8

extern "C" {
void   EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC

s32    TriggerDoAction(void* action, void* a1, void* a2);   // 0x801E0054

void   Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58
void   SpawnTableStartRespawnTimer(u8* arg);   // 0x800D7394

void   EffectTable_StopTrail(u8* mgr, u8* obj);   // 0x801C3E94 (asm ignores r3, ors 0xA into obj + 4)
void   ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);   // 0x801C83AC
void   fn_801E839C(u8* p);   // 0x801E839C
s32    AttachedEffects_FindRecord(u8* p, u32 hash);   // 0x801EC880
void   AttachedEffects_ReleaseRecord(u8* p, s32 idx);   // 0x801ECFA0
void   SoundVoiceHandle_Release(s32 handle);   // 0x8020A398

extern u8 gGame[];   // 0x803B53A0

extern u8 gParticleEffectMgr[];   // effect manager
extern u8 gEffectTable[];

extern f32 lbl_805FCEF8;
extern f32 lbl_805FD0E0;
extern f32 lbl_805FD300;

}

static const u32 kHashCC70BCDE = 0xCC70BCDEu;   // no name known
static const u32 kHash5F9EE3AD = 0x5F9EE3ADu;   // no name known

extern "C" {

// 0x8005382C
// Character teardown: removes `p` from the character table (gGame + 0x140), releases its effect,
// runs the exit actions, and for mode != 0 clears its slots and handle; mode 2 also fires the
// death-style actions, the 0x5F9EE3AD event (when the object has no pending state) and sets the
// finished flag.
void CharacterBase_Deactivate(u8* p, s32 mode) {
    u8** slots = (u8**)(gGame + 0x140);
    for (;;) {
        u8 cnt = *(u8*)(gGame + 0x13C);
        s32 i = 0;
        s32 idx = -1;
        for (; (u8)i < cnt; i++) {
            if (slots[(u8)i] == p) {
                idx = (u8)i;
                break;
            }
        }
        if (idx == -1) break;
        slots[idx] = NULL;
        if (idx == *(u8*)(gGame + 0x13C)) *(u8*)(gGame + 0x13C) = (u8)(idx - 1);
    }
    u8* inner = *(u8**)(p + 0x4);
    if (inner == NULL) return;
    if (*(u32*)(inner + 0x20) & 0x20000) return;
    u8* item = *(u8**)(p + 0x15C);
    if (item != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        *(u8**)(p + 0x15C) = NULL;
    }
    s32 hi = (s32)(u32)AttachedEffects_FindRecord(p + 0x94, kHashCC70BCDE);
    if (hi >= 0) AttachedEffects_ReleaseRecord(p + 0x94, hi);
    u8* owner = *(u8**)(p + 0x9C);
    if (owner != NULL && ((*(u32*)(owner + 0x84) >> 27) & 0xF)) TriggerDoAction(owner + 0x84, p, NULL);
    if ((*(u32*)(p + 0x54) >> 27) & 0xF) TriggerDoAction(p + 0x54, p, NULL);
    Entity_UnregisterOnDespawn(p, mode);
    if (mode == 0) return;
    u8* owner2 = *(u8**)(p + 0x9C);
    for (s32 i = 0; i < *(s32*)(owner2 + 0x114); i++) {
        u8* slot = *(u8**)(p + 0x81C + i * 4);
        if (slot != NULL) {
            EffectTable_StopTrail(gEffectTable, slot);
            *(u8**)(p + 0x81C + i * 4) = NULL;
        }
    }
    s32 handle = *(s32*)(p + 0x830);
    if (handle != -1) {
        SoundVoiceHandle_Release(handle);
        *(s32*)(p + 0x830) = -1;
    }
    *(f32*)(p + 0x834) = lbl_805FD300;
    if (mode != 2) return;
    inner = *(u8**)(p + 0x4);
    if (!(*(u32*)(inner + 0x20) & 0x08000000)) {
        u8* o = *(u8**)(p + 0x9C);
        if (o != NULL && ((*(u32*)(o + 0x78) >> 27) & 0xF)) TriggerDoAction(o + 0x78, p, NULL);
        if ((*(u32*)(p + 0x48) >> 27) & 0xF) TriggerDoAction(p + 0x48, p, NULL);
        *(u32*)(*(u8**)(p + 0x4) + 0x20) |= 0x08000000;
    }
    fn_801E839C(p + 0xFC);
    SpawnTableStartRespawnTimer(*(u8**)(p + 0x2C));
    inner = *(u8**)(p + 0x4);
    s32 st = *(s32*)(inner + 0x28);
    if (st == 0) {
        s32 ev = *(s32*)(p + 0xF8);
        if (ev != 0) EventSendTo(gEventMgr, (u32)ev, p, kHash5F9EE3AD, 0, 0);
        *(u32*)(p + 0x838) |= 0x80;
        return;
    }
    if (st != -1) {
        *(u32*)(p + 0x838) |= 0x80;
        *(u32*)(inner + 0x20) |= 0x20000;
    }
}

}  // extern "C"
