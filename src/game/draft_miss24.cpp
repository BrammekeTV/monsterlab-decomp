#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

extern "C" {

void*   MemAllocCounted(s32 n);

u8* LabBookSetA_Init(u8* arg0);
u8* LabBookSetB_Init(u8* arg0);

void    ControlFlow_SetActive(s32 a);
void    GameFlow_RequestLevelChange(u8* p, s32 a, s32 b);                // 0x8000B7A8 (args from asm: gScriptCtx, 0x43, 0)

extern u8*        gLabBooksSections;
extern u8         lbl_805FB24C;

extern u8         gScriptCtx[];

}

extern "C" {

// 0x8000C7C8
void GameFlowSetControlFlowActive(void) {
    ControlFlow_SetActive(1);
}

// 0x8000CE0C
void GameFlowQuitGame(void) {
    GameFlow_RequestLevelChange(gScriptCtx, 0x43, 0);
}

// 0x8010FDA4
// Creates the lab book section table once (-1 counter, two sub-objects), then clears lbl_805FB24C.
void InitLabBooks(void) {
    if (gLabBooksSections == NULL) {
        u8* t = (u8*)MemAllocCounted(0xC);
        if (t != NULL) {
            *(s32*)(t + 0x0) = -1;
            *(u8**)(t + 0x4) = NULL;
            *(u8**)(t + 0x8) = NULL;
            u8* a = (u8*)MemAllocCounted(0x1C);
            if (a != NULL) {
                a = (u8*)LabBookSetA_Init(a);
            }
            *(u8**)(t + 0x4) = a;
            u8* b = (u8*)MemAllocCounted(0x20);
            if (b != NULL) {
                b = (u8*)LabBookSetB_Init(b);
            }
            *(u8**)(t + 0x8) = b;
        }
        gLabBooksSections = t;
    }
    lbl_805FB24C = 0;
}

}  // extern "C"
