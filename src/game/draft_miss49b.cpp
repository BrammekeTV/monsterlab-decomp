#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {
extern u8 gGame[];
extern u8 gWorldState[];

extern void* gEventMgr;
extern u8* gBattle;
extern "C" u8 sSirHeader[];
extern u8 gScriptCtx[];
extern u8 gEffectHandlePool[];
extern u8 gFrameFx[];
extern u8 gEffectEntryList[];

extern u8 lbl_805FB030[];
extern u8 gScriptResultRegister[];

extern void* lbl_805FB010;
extern void* lbl_805FB6D0;

extern s32 lbl_803582E0[];
extern void* lbl_80358470[];
extern u32 lbl_80358488[];
extern void* gVictoryShotHiddenUI[];

}

extern "C" {

void NodeRef_GetPosition(f32* out, u8* a1);
BOOL StatusFlags_Test(s32 flags);

void fn_8004CEE8(void*);
void fn_800D8114(u8* world);
u8* fn_800D85CC(u8* arg0, s32 arg1);
void ConversationHud_ShowInfo(s32 flag);
void fn_801214E4(void* p);
s32 fn_801B9E7C(u8* a3);
s32 fn_801BA4A0(u8* a3);
void fn_801BDA0C(void* a0);
void fn_801E839C(u8* p);
void TexturePopup_Close(s32);
u8* EffectHandlePool_FreeAll(u8* arg0);
void FrameFx_RequestStopAll(u8* p);
void fn_801BB478(u8* p, s32 a1);
s32 WPADProbe(s32 chan, u32* out);
s32 fn_80272B64(s32 chan, u8* out);

void Audio_ResetVoiceRecords(void);
void Fader_Start(u8 a, f32 b);
s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);
void FaderSetTargetColour(f32 a0, f32 a1, f32 a2);

s32 TriggerDoAction(void* action, void* a1, void* a2);

// 0x8013FE60
ScriptValue WasPacketDelivered(void) {
    return (ScriptValue)(StatusFlags_Test(1) == 1);
}

// 0x800ECA30
s32 WithinRangeOf(void* a0, u32 a1, f32 a2) {
    f32 v[3];
    u8* pos;
    f32 dx;
    f32 dy;
    f32 dz;

    NodeRef_GetPosition(v, (u8*)(uintptr_t)a1);
    pos = *(u8**)((u8*)a0 + 0x4);
    dx = *(f32*)(pos + 0x0) - v[0];
    dy = *(f32*)(pos + 0x4) - v[1];
    dz = *(f32*)(pos + 0x8) - v[2];
    return ((dx * dx + dy * dy) + dz * dz) <= (a2 * a2);
}

// 0x801E1BBC
void fSetResultRegister(f32 a0) {
    *(f32*)gScriptResultRegister = a0;
}

// 0x80009748
void fn_80009748(void* arg0, u8 arg1) {
    u32 flags;

    (void)arg0;
    (void)arg1;
    fn_8004CEE8(0);
    app_StopMusic();
    Audio_ResetVoiceRecords();
    fn_800D8114(gGame + 0xD5F0);
    fn_800D85CC(gGame + 0xD5F0, 0);
    ConversationHud_ShowInfo(0);
    fn_801214E4(sSirHeader + 0x10);
    fn_801B9E7C((u8*)gEventMgr);
    fn_801BA4A0((u8*)lbl_805FB6D0);
    fn_801BDA0C(gEffectEntryList);
    fn_801E839C((u8*)arg0 + 0x40);
    TexturePopup_Close(1);
    EffectHandlePool_FreeAll(gEffectHandlePool);
    FrameFx_RequestStopAll(gFrameFx);
    flags = *(u32*)(gScriptCtx + 0x3C);
    if ((flags >> 8) & 1) {
        TriggerDoAction(*(u8**)gWorldState + 0xA0, NULL, NULL);
        *(u32*)(gScriptCtx + 0x3C) = *(u32*)(gScriptCtx + 0x3C) & 0xFFFFFEFFu;
    }
}

// 0x8000C314
void fn_8000C314(u8* arg0) {
    u32 sp8;
    u8 sp10[0x18];   // WPADInfo

    sp8 = 0;
    if (WPADProbe(0, &sp8) == 0 && fn_80272B64(0, sp10) == 0 && *(u32*)(sp10 + 0xC) != 0) {
        *(s32*)(arg0 + 0x154) = 1;
    }
}

// 0x8001B164
void fn_8001B164(u8* arg0) {
    s32 count;
    u8* table;

    count = *(s32*)(arg0 + 0x0);
    if (count == 0) {
        *(u8*)(arg0 + 0x430) = 0;
        return;
    }
    count -= 1;
    *(s32*)(arg0 + 0x0) = count;
    table = *(u8**)(arg0 + 0x24);
    fn_801BB478(*(u8**)table, 0);
    *(void**)table = *(void**)(arg0 + count * 4 + 0x4);
    *(void**)(arg0 + count * 4 + 0x4) = NULL;
    *(u8*)(arg0 + 0x430) = 0;
}

// 0x8003E354
void fn_8003E354(void) {
    void* obj = lbl_805FB010;

    if (obj != NULL) {
        ((void (*)(void*, s32))(*(void**)(*(u8**)obj + 0x8)))(obj, 1);
        lbl_805FB010 = NULL;
    }
}

// 0x8003F858
u32 fn_8003F858(void) {
    u32 result = 0;
    s32 i;

    if (gBattle == NULL) {
        return 0;
    }
    if (lbl_805FB030[0] != 0) {
        for (i = 0; i < 6; i++) {
            if ((s32)gScriptCtx[0x1C] == lbl_803582E0[i]) {
                result = lbl_80358488[i];
                break;
            }
        }
    }
    if (result == 0) {
        return 0x38EE8A9Cu;
    }
    return result;
}

// 0x8003F7DC
void* fn_8003F7DC(void) {
    void* result = NULL;
    s32 i;

    if (gBattle == NULL) {
        return NULL;
    }
    if (lbl_805FB030[0] != 0) {
        for (i = 0; i < 6; i++) {
            if ((s32)gScriptCtx[0x1C] == lbl_803582E0[i]) {
                result = lbl_80358470[i];
                break;
            }
        }
    }
    if (result == NULL) {
        return (void*)(uintptr_t)0x0B8025EFu;
    }
    return result;
}

// 0x80042B30
void VictoryShot_FlashAndRestoreUI(void) {
    s32 i;
    u8* obj;

    FaderSetTargetColour(1.0f, 1.0f, 1.0f);
    Fader_Start(1, 0.08f);
    PlaySound(0x4AE3C760u, 0, 0, 0, 0, 0);
    for (i = 0; i < 0x96; i++) {
        obj = (u8*)gVictoryShotHiddenUI[i];
        if (obj != NULL) {
            ((void (*)(void*, s32))(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 2);
            gVictoryShotHiddenUI[i] = NULL;
        }
    }
}

}  // extern "C"
