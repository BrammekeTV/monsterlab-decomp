#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {
extern u8 gGame[];
extern u8 gWorldState[];

extern void* gEventMgr;

extern "C" u8 sSirHeader[];
extern u8 gScriptCtx[];
extern u8 gEffectHandlePool[];
extern u8 gFrameFx[];
extern u8 gEffectEntryList[];

extern s32 gScriptResultRegister;

extern void* gCombatContext;
extern void* lbl_805FB6D0;

}

extern "C" {

void fn_8004CEE8(void*);
void fn_800D8114(u8* world);
u8* fn_800D85CC(u8* arg0, s32 arg1);
void ConversationHud_ShowInfo(s32 flag);
void fn_801214E4(void* p);
void fn_801B9E7C(u8* a3);
s32 fn_801BA4A0(u8* a3);
void fn_801BDA0C(void* a0);
void TaskList_RunAndFree(u8* p);
void TexturePopup_Close(s32);
u8* EffectHandlePool_FreeAll(u8* arg0);
void FrameFx_RequestStopAll(u8* p);
void fn_801BB478(u8* p, s32 a1);

void Audio_ResetVoiceRecords(void);

s32 TriggerDoAction(void* action, void* a1, void* a2);

// 0x801E1BBC
void fSetResultRegister(f32 a0) {
    *(f32*)((u8*)&gScriptResultRegister) = a0;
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
    TaskList_RunAndFree((u8*)arg0 + 0x40);
    TexturePopup_Close(1);
    EffectHandlePool_FreeAll(gEffectHandlePool);
    FrameFx_RequestStopAll(gFrameFx);
    flags = *(u32*)(gScriptCtx + 0x3C);
    if ((flags >> 8) & 1) {
        TriggerDoAction(*(u8**)gWorldState + 0xA0, NULL, NULL);
        *(u32*)(gScriptCtx + 0x3C) = *(u32*)(gScriptCtx + 0x3C) & 0xFFFFFEFFu;
    }
}

// 0x8001B164
void Hud_PopConversation(u8* arg0) {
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
void CombatContext_Destroy(void) {
    void* obj = gCombatContext;

    if (obj != NULL) {
        ((void (*)(void*, s32))(*(void**)(*(u8**)obj + 0x8)))(obj, 1);
        gCombatContext = NULL;
    }
}

}  // extern "C"
