// Decompiled functions: UI script callbacks, spawn helpers, lightning/laser, camera/NIS misc.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "game/character.h"
#include "engine/engine.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)

void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)

u8* EffectTable_SpawnByHash(u8* table, s32 key);                            // 0x801C3EA4
void  EffectBeam_Start(u8* a);                                   // 0x801C5C60

extern u8 gEffectTable[];
extern s32 gLaserLocators[];
extern s32 gLaserEffects[];

char* fn_80338BC0(char* s, const char* sub);                // 0x80338BC0 (MSL strstr)
void  RendBeginFrame(void);                                 // 0x8014F0A0
void  RendEndFrame(void);                                   // 0x801508AC
void  RendClear(int flags, int a, int b, f32 depth);        // 0x801534F0
void  Rend_ApplyPendingRenderMode(void);
void  HomeButtonIcon_UpdateFade(void);
void  HomeButtonIcon_Draw(void);
void  fn_80188ED4(s32 a);                                   // 0x80188ED4
void  ScreenText_DrawAtlas(u8* p);                                   // 0x80188E5C
void  ScreenText_MeasureString(const char* text, s32* w, s32* h);        // 0x80188EDC (text size)
void  ScreenText_Printf(const char* fmt, ...);                    // 0x80188F00

extern u8 gScreenSize[];                  // screen size record

extern const char gDefaultSystemMessage[];          // default system message
extern const char gSystemMessageLineSeparator[];          // line separator
extern const char gSystemMessageLineFormat[];          // line format
extern f32 lbl_80600078;
extern "C" s32 gRendFrameOpen;
extern s32 gScreenTextLineHeight;
extern s32 gScreenTextColor;
extern s32 gScreenTextX;
extern s32 gScreenTextY;
extern s32 gAudioOverride;
// @@DECLS@@
}
extern "C++" {
extern "C" void FrameCallbacks_RunAll(void);                                    // 0x80142970 (runs registered per-frame callbacks)

}

extern "C" {

extern "C" {

}

// 0x800EC45C
// Starts laser a1 (slot 0 or 1) on entity a0: posts event 0x27 (unless flagged 0x4000000), then
// for player-type entities (state flag 0x40 uses the global slots gLaserLocators/1E0, flag 0x20
// uses the slots in the entity at +0xC2C/+0xC34) stores the target word *a2 and lazily
// creates the laser effect (EffectTable_SpawnByHash with a3), then starts it (EffectBeam_Start).
void StartLaser(void* a0, s32 a1, u32 a2, u32 a3) {
    u8* e = (u8*)a0;
    if (!(*(s32*)(*(u8**)(e + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x27, e);
        if (ev != NULL) {
            *(s32*)(ev + 0x4) = a1;
            *(s32*)(ev + 0x8) = *(s32*)(uintptr_t)a2;
            *(u32*)(ev + 0xC) = a3;
        }
    }
    s32 flags = *(s32*)(*(u8**)(e + 0x4) + 0x1C);
    if (flags & 0x40) {
        if (a1 >= 0 && a1 < 2) {
            s32 had = gLaserEffects[a1];
            gLaserLocators[a1] = *(s32*)(uintptr_t)a2;
            if (had == 0) gLaserEffects[a1] = (s32)(intptr_t)EffectTable_SpawnByHash(gEffectTable, (s32)a3);  // lint:ok
            EffectBeam_Start((u8*)gLaserEffects[a1]);
        }
    } else if (flags & 0x20) {
        if (a1 >= 0 && a1 < 2) {
            u8* slot = e + a1 * 4;
            *(s32*)(slot + 0xC2C) = *(s32*)(uintptr_t)a2;
            if (*(s32*)(slot + 0xC34) == 0) *(s32*)(slot + 0xC34) = (s32)(intptr_t)EffectTable_SpawnByHash(gEffectTable, (s32)a3);  // lint:ok
            EffectBeam_Start(*(u8**)(slot + 0xC34));
        }
    }
}

// 0x801EE588
// Blocking system-message screen: shows text a0 (default gDefaultSystemMessage), one line per "\n"
// separator, centred on the screen, redrawing every frame until the callback a1 returns non-zero.
// Suspends the home-button state gAudioOverride while it runs and restores it afterwards.
void ShowSystemMessage(const char* a0, BOOL (*a1)(void)) {
    s32 savedHome = gAudioOverride;
    gAudioOverride = 0;
    const char* msg = a0;
    if (msg == NULL) msg = gDefaultSystemMessage;
    s32 wasRendering = 0;
    if (gRendFrameOpen != 0) {
        wasRendering = 1;
        Rend_ApplyPendingRenderMode();
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
    }
    s32 done = 0;
    while (done == 0) {
        char buf[0x400];
        RendBeginFrame();
        RendClear(7, (s32)0xFF000000, 0, lbl_80600078);
        Rend_ApplyPendingRenderMode();
        fn_80188ED4(2);
        ScreenText_DrawAtlas(NULL);
        strncpy(buf, msg, 0x400);
        buf[0x3FF] = 0;
        s32 lineH = gScreenTextLineHeight;
        s32 lines = 1;
        char* p = buf;
        while (p != NULL) {
            p = fn_80338BC0(p, gSystemMessageLineSeparator);
            if (p != NULL) {
                p += 1;
                lines += 1;
            }
        }
        gScreenTextColor = -1;
        char* cur = buf;
        s32 y = 0;
        for (s32 i = 0; i < lines; i++) {
            char* line = cur;
            cur = fn_80338BC0(line, gSystemMessageLineSeparator);
            if (cur != NULL) {
                *cur = 0;
                cur += 1;
            }
            s32 w, h;
            ScreenText_MeasureString(line, &w, &h);
            gScreenTextX = (*(s32*)gScreenSize - w) / 2;
            gScreenTextY = y + (*(s32*)(gScreenSize + 4) / 2 - h);
            ScreenText_Printf(gSystemMessageLineFormat, line);
            y += lineH;
        }
        ScreenText_DrawAtlas(NULL);
        fn_80188ED4(0);
        ScreenText_DrawAtlas(NULL);
        HomeButtonIcon_UpdateFade();
        HomeButtonIcon_Draw();
        RendEndFrame();
        if (a1() != 0) done = 1;
        FrameCallbacks_RunAll();
    }
    if (wasRendering) {
        RendBeginFrame();
        RendClear(7, (s32)0xFF000000, 0, lbl_80600078);
    }
    gAudioOverride = savedHome;
}

// @@APPEND@@
}  // extern "C"
