#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/math.h"
#include "revolution.h"
#include "engine/rend.h"
#include "game/character.h"
#include <stdint.h>
#include <stdio.h>
#include "game/node_ref.h"
#include "system/sys.h"
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" s32 gScreenWidth;         // 0x805F9388

extern "C++" s32 gScreenHeight;        // 0x805F938C

extern "C" {
u32 OSGetTick(void);

extern f32 gHomeButtonIconQuad[];   // quad corners (4 x,y pairs)

extern f32 gHomeButtonIconTransform[];   // 3x4 transform

extern u8 lbl_805F98B8[];

extern s32 gHomeButtonIconFadeState;

extern u32 gHomeButtonIconFadeStart;

extern u8* lbl_805FBA78;

extern u8 gHomeButtonIconFade;

void  ShadowDepthTest_Disable(void);                                       // 0x801542DC

void  UIRenderModule_DrawQuad(void* gx, void* a, u8* b, u8* c);            // 0x80195A58

s32   UIRenderModule_BeginFrame(void* gx);                                   // 0x8019600C

s32   UIRenderModule_EndFrame(void* gx);                                   // 0x801960E4

extern u8  gHomeButtonIconFadeQuad[];          // 0x804FD9E0 (fade quad vertices, 0x18 bytes each)

extern void* gUiRenderModule;          // 0x805FB658

void*  MEMAllocFromAllocator(MEMAllocator* allocator, u32 size);

u8     SCGetAspectRatio(void);                                        // 0x8026A9D8: 1 = 16:9

u8     SCGetLanguage(void);

u32    VIGetTvFormat(void);

void   FrameCallbacks_Add(u8* cb);                                           // 0x80142878 (register per-frame callback)

s32    FileStream_Open(u8* file, const char* name, const char* mode);     // 0x80146808

s32    FileStream_Read(u8* file, void* buf, s32 size);                    // 0x80146930

void   FileStream_Close(u8* file);                                         // 0x801469FC

s32    FileStream_GetSize(u8* file);                                         // 0x80146A58

void   HBMCreate(u8* p);                                            // 0x802C8AB4

void   HBMSetAdjustFlag(s32 v);                                            // 0x802C8DE4

void   HBMCreateSound(u8* a, u8* buf, s32 size);                         // 0x802C8E00

void   fn_801FB0D8(void);                                             // 0x801FB0D8 (sound callback)

char*  strcat(char* d, const char* s);

char*  strcpy(char* d, const char* s);

extern const u8 lbl_80349010[];          // 0x80349010 ("HomeButton2/")

extern const char gHomeButtonArchiveSuffixes[];        // 0x80386528 (home button archive suffixes, 0x10 apart per language)

extern "C" MEMAllocator gSysAllocator;        // 0x803F2870

extern u8  lbl_804FB860[];               // 0x804FB860 (home button data record)

extern u8  gHomeMenuPadRecords[];               // 0x804FB8A0 (4 records of 0x10)

extern const char lbl_805F98AC[];        // 0x805F98AC ("rb")

extern u8* gHomeButtonLayoutArchive;                 // 0x805FBA24 (home button layout archive)

extern u8* gHomeButtonWorkMemory;                 // 0x805FBA28 (home button work memory)

extern s32 gHomeButtonAllocBytes;                 // 0x805FBA2C (bytes allocated by the home button loader)

BOOL  PadButtonPressedEdge(s32 button);                                    // 0x80147554

s32   PadChannelState_Get(s32 chan);                                      // 0x801481FC

u32   HomeButtonIcon_IsVisible(void);                                          // 0x801FCA24

void  Audio_PauseForHomeMenu(void);                                          // 0x802030A8

extern s32  gAudioOverride;           // 0x805FBA30

extern void (*lbl_805FBA1C)(void);  // 0x805FBA1C

extern s8   gHomeMenuOpen;           // 0x805FBA34
}

// Defined in C++ files (no extern "C" there).
void VideoGX_Init(void);                 // 0x8015D530

void VideoGX_Release(void);                 // 0x8015DDEC

extern "C" {
void   fn_8015D578(void);                                         // 0x8015D578

void   VideoGX_PresentFrame(void);                                         // 0x8015D5A4

void   PlayTimeStopwatch_Toggle(s32 a);                                        // 0x801F0668

void   Audio_ResumeFromHomeMenu(void);                                         // 0x80203184

s32    HBMInit(void);                                         // 0x802C8C04

s32    HBMCalc(u8* p);                                        // 0x802C8C38

s32    HBMDraw(void);                                         // 0x802C8C88

s32    HBMStartBlackOut(void);                                         // 0x802C8DF4

s32    HBMUpdateSound(void);                                         // 0x802C8E04

extern s32  lbl_805F98A8;       // 0x805F98A8

extern void (*gHomeMenuQuitCallback)(void);   // 0x805FBA20 (callback run when the home menu asks to quit)

void  PSMTXIdentity(f32* mtx);                                        // 0x80248050

void  C_MTXOrtho(f32* mtx, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);   // 0x8024849C

void  GXSetVtxDesc(s32 a, s32 b);                                    // 0x8024A3A4

void  GXClearVtxDesc(void);                                            // 0x8024A7E4

void  GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);              // 0x8024A818

void  GXSetNumTexGens(s32 a);                                           // 0x8024AE74

void  GXSetCullMode(s32 a);                                           // 0x8024BB64

void  GXSetNumChans(s32 a);                                           // 0x8024C2F0

void  GXSetTevOp(s32 a, s32 b);                                    // 0x8024D508

void  GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);                      // 0x8024DA08

void  GXSetNumTevStages(s32 a);                                           // 0x8024DB64

void  GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);                      // 0x8024DED8

void  GXSetZMode(s32 a, s32 b, s32 c);                             // 0x8024DF80

void  GXSetProjection(f32* mtx, s32 a);                                 // 0x8024E1D0

void  GXLoadPosMtxImm(f32* mtx, s32 a);                                 // 0x8024E280

void  GXSetCurrentMtx(s32 a);                                           // 0x8024E328

s32   WPADProbe(s32 chan, u32* out);                              // 0x802728A4

s32   KPADRead(s32 chan, u8* buf, s32 len);                      // 0x8027F504

extern u8   gHomeMenuPadBuffers[];       // 0x804FB8E0 (4 pad buffers of 0x840)
}

// Loads one home button archive: opens `path`, reads it into a 32-byte aligned allocation and adds the
// allocation size to the running total. Returns the buffer (NULL when the file can't be opened);
// *readSize receives the read result.
static u8* LoadHomeArc(u8* file, const char* path, s32* readSize) {
    u8* buf;
    if (FileStream_Open(file, path, lbl_805F98AC) == 0) {
        buf = NULL;
    } else {
        s32 size = FileStream_GetSize(file);
        s32 alloc = (size + 0x1F) & ~0x1F;
        buf = (u8*)MEMAllocFromAllocator(&gSysAllocator, (u32)alloc);
        s32 r = FileStream_Read(file, buf, size);
        FileStream_Close(file);
        gHomeButtonAllocBytes += alloc;
        if (readSize != NULL) *readSize = r;
    }
    return buf;
}

extern "C" {
// 0x801FB10C
// Sets up the 2D screen state: GX/video init calls, a view matrix and an orthographic projection
// (wider for 16:9).
void HomeMenu_Setup2D(void) {
    f32 proj[16];
    f32 view[12];
    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetZMode(1, 3, 1);
    GXSetCurrentMtx(3);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 3);
    GXSetCullMode(0);
    if (SCGetAspectRatio() == 1) {
        C_MTXOrtho(proj, 228.0f, -228.0f, -416.0f, 416.0f, 0.0f, 500.0f);
    } else {
        C_MTXOrtho(proj, 228.0f, -228.0f, -304.0f, 304.0f, 0.0f, 500.0f);
    }
    GXSetProjection(proj, 1);
}

// 0x801FB254
// D-pad direction bits (0xC003) nudge a 2D stick vector by 1/28.4 (cardinal) or by the diagonal
// step (0.7071 of it); the result is clamped to [-1, 1]. Returns 0 if no direction is held.
s32 HomeMenu_DpadToStick(u32 dirs, f32* v) {
    const f32 kStep = 0.03515625f;
    const f32 kDiag = 0.024858983f;
    switch (dirs & 0xC003) {
    case 0x1:    v[1] = v[1] - kStep; break;
    case 0x2:    v[0] = v[0] - kStep; break;
    case 0x4000: v[1] = v[1] + kStep; break;
    case 0x8000: v[0] = v[0] + kStep; break;
    case 0x3:    v[1] = v[1] - kDiag; v[0] = v[0] - kDiag; break;
    case 0x8001: v[1] = v[1] - kDiag; v[0] = v[0] + kDiag; break;
    case 0x4002: v[1] = v[1] + kDiag; v[0] = v[0] - kDiag; break;
    case 0xC000: v[1] = v[1] + kDiag; v[0] = v[0] + kDiag; break;
    default: return 0;
    }
    f32 x = v[0];
    f32 cx = 1.0f;
    if (!(x > 1.0f)) { cx = -1.0f; if (!(x < -1.0f)) cx = x; }
    f32 y = v[1];
    f32 cy = 1.0f;
    v[0] = cx;
    if (!(y > 1.0f)) { cy = -1.0f; if (!(y < -1.0f)) cy = y; }
    v[1] = cy;
    return 1;
}

// 0x801FB3F8
// Polls the four pad channels: reads status and the 0x840-byte pad buffer, and for connected
// pads (status 0, -2..-4 or -7) updates the record's stick position (+4/+8, clamped to +-1);
// if nothing moved and the pad reports a positive value at +0x5E, takes the position at +0x20/+0x24.
void HomeMenu_PollPads(void) {
    u32 sp8[4];
    s32 sp28[4];
    for (s32 i = 0; i < 4; i++) {
        u8* rec = gHomeMenuPadRecords + i * 0x10;
        u8* buf = gHomeMenuPadBuffers + i * 0x840;
        sp28[i] = WPADProbe(i, &sp8[i]);
        *(u32*)(rec + 0xC) = sp8[i];
        s32 st = sp28[i];
        KPADRead(i, buf, 0x10);
        if (st == 0 || st == -7 || (st >= -4 && st <= -2)) {
            *(u8**)(rec + 0x0) = buf;
            memset(buf + 0x60, 0, 0x24);
            s32 r = HomeMenu_DpadToStick(*(u32*)(*(u8**)(rec + 0x0) + 0x60), (f32*)(rec + 4));
            u8* b = *(u8**)(rec + 0x0);
            f32 dx = *(f32*)(b + 0x6C) / 28.444445f;
            f32 dy = *(f32*)(b + 0x70) / 28.444445f;
            if (dx > 1.0f) dx = 1.0f;
            else if (dx < -1.0f) dx = -1.0f;
            if (dy > 1.0f) dy = 1.0f;
            else if (dy < -1.0f) dy = -1.0f;
            s32 moved;
            if (dx == 0.0f && dy == 0.0f) {
                moved = 0;
            } else {
                f32 nx = *(f32*)(rec + 0x4) + dx;
                if (nx > 1.0f) nx = 1.0f;
                else if (nx < -1.0f) nx = -1.0f;
                *(f32*)(rec + 0x4) = nx;
                f32 ny = *(f32*)(rec + 0x8) - dy;
                if (ny > 1.0f) ny = 1.0f;
                else if (ny < -1.0f) ny = -1.0f;
                *(f32*)(rec + 0x8) = ny;
                moved = 1;
            }
            if ((r | moved) == 0) {
                u8* b2 = *(u8**)(rec + 0x0);
                if (*(s8*)(b2 + 0x5E) > 0) {
                    *(f32*)(rec + 0x4) = *(f32*)(b2 + 0x20);
                    *(f32*)(rec + 0x8) = *(f32*)(*(u8**)(rec + 0x0) + 0x24);
                }
            }
        } else {
            *(u8**)(rec + 0x0) = NULL;
        }
    }
}

// 0x801FB624
// Home-menu loop: runs the frame steps until the menu closes (exit request or a choice), then
// reports the choice through gSysEventCallback (1 -> event 2, 2 -> event 1) or gHomeMenuQuitCallback + Audio_ResumeFromHomeMenu.
void HomeMenu_RunLoop(void) {
    PlayTimeStopwatch_Toggle(1);
    VideoGX_Init();
    HBMInit();
    s32 choice;
    s32 exitMode;
    do {
        HomeMenu_PollPads();
        choice = HBMCalc(gHomeMenuPadRecords);
        HBMUpdateSound();
        fn_8015D578();
        HomeMenu_Setup2D();
        HBMDraw();
        VideoGX_PresentFrame();
        exitMode = (s32)SysGetExitMode();
        if (exitMode != 0 || lbl_805F98A8 == 0) HBMStartBlackOut();
    } while (choice == -1 && exitMode == 0 && lbl_805F98A8 != 0);
    lbl_805F98A8 = 1;
    VideoGX_Release();
    if (exitMode == 0) {
        if (choice == 1) {
            if (gSysEventCallback) gSysEventCallback(2);
        } else if (choice == 2) {
            if (gSysEventCallback) gSysEventCallback(1);
        } else {
            if (gHomeMenuQuitCallback) gHomeMenuQuitCallback();
            Audio_ResumeFromHomeMenu();
        }
    }
    PlayTimeStopwatch_Toggle(0);
}

// 0x801FB760
// Home-button check: if any pad pressed the home button (0x108B + 0x1000*chan, or +0x1E on chan type 8),
// pauses audio and rumble, runs the home menu loop (HomeMenu_RunLoop), then unpauses rumble.
void HomeButton_Check(void) {
    if (gAudioOverride != 0 || SysGetRequestedExitMode() != 0) return;
    if (HomeButtonIcon_IsVisible() != 0) return;
    s32 pressed = 0;
    s32 button = 0x108B;
    for (s32 chan = 0; chan < 4; chan++) {
        s32 type = PadChannelState_Get(chan);
        if (type != 0 && PadButtonPressedEdge(button) != 0) pressed = 1;
        if (type == 8 && PadButtonPressedEdge(button + 0x1E) != 0) pressed = 1;
        button += 0x1000;
    }
    if (pressed == 0) return;
    if (lbl_805FBA1C != NULL) lbl_805FBA1C();
    Audio_PauseForHomeMenu();
    for (s32 c = 0; c < 4; c++) PauseRumble(c);
    gHomeMenuOpen = 1;
    HomeMenu_RunLoop();
    gHomeMenuOpen = 0;
    for (s32 c = 0; c < 4; c++) UnpauseRumble(c);
}

// 0x801FB87C
// Loads the Home Button menu data: the language archive plus four fixed archives from "HomeButton2/",
// registers the layout / sound / message buffers in the HBM record, allocates its work memory and the
// 0x1D128-byte archive memory, sets the aspect adjustment from the TV format, and registers the
// per-frame update.
void HomeButtonInit(void) {
    char path[0x80];
    u8 file[0x60];
    s32 readSize = 0;
    u8* buf;
    gHomeButtonAllocBytes = 0;
    for (s32 i = 0; i < 4; i++) {
        *(f32*)(gHomeMenuPadRecords + i * 0x10 + 0x4) = 0.0f;
        *(f32*)(gHomeMenuPadRecords + i * 0x10 + 0x8) = 0.0f;
        *(s32*)(gHomeMenuPadRecords + i * 0x10 + 0xC) = 0;
    }
    const char* dir = (const char*)lbl_80349010;
    strcpy(path, dir);
    u32 lang = SCGetLanguage();
    *(u32*)(lbl_804FB860 + 0x1C) = lang;
    if (lang > 6) {
        *(s32*)(lbl_804FB860 + 0x1C) = 0;
        strcat(path, gHomeButtonArchiveSuffixes);
    } else {
        strcat(path, gHomeButtonArchiveSuffixes + lang * 0x10);
    }
    buf = LoadHomeArc(file, path, NULL);
    *(u8**)(lbl_804FB860 + 0x0) = buf;

    strcpy(path, dir);
    strcat(path, gHomeButtonArchiveSuffixes + 0x70);
    buf = LoadHomeArc(file, path, NULL);
    *(u8**)(lbl_804FB860 + 0x4) = buf;

    strcpy(path, dir);
    strcat(path, gHomeButtonArchiveSuffixes + 0x80);
    buf = LoadHomeArc(file, path, NULL);
    *(u8**)(lbl_804FB860 + 0x8) = buf;

    strcpy(path, dir);
    strcat(path, gHomeButtonArchiveSuffixes + 0x8C);
    buf = LoadHomeArc(file, path, &readSize);
    if (buf != NULL) *(s32*)(lbl_804FB860 + 0x28) = readSize;
    *(u8**)(lbl_804FB860 + 0xC) = buf;
    *(void**)(lbl_804FB860 + 0x14) = (void*)fn_801FB0D8;
    *(s32*)(lbl_804FB860 + 0x18) = 0;
    *(s32*)(lbl_804FB860 + 0x20) = 0;

    strcpy(path, dir);
    strcat(path, gHomeButtonArchiveSuffixes + 0x98);
    buf = LoadHomeArc(file, path, NULL);
    gHomeButtonLayoutArchive = buf;

    u8* mem = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x80000);
    gHomeButtonAllocBytes = gHomeButtonAllocBytes + 0x80000;
    *(u8**)(lbl_804FB860 + 0x10) = mem;
    *(s32*)(lbl_804FB860 + 0x2C) = 0x80000;
    *(s32*)(lbl_804FB860 + 0x3C) = 0;
    *(s32*)(lbl_804FB860 + 0x24) = 0;
    *(f32*)(lbl_804FB860 + 0x34) = 1.3684211f;
    *(f32*)(lbl_804FB860 + 0x38) = 1.0f;
    u32 fmt = VIGetTvFormat();
    if (fmt == 1) {
        *(f32*)(lbl_804FB860 + 0x30) = 1.2f;
    } else if (fmt == 0 || fmt == 5) {
        *(f32*)(lbl_804FB860 + 0x30) = 1.0f;
    }
    HBMCreate(lbl_804FB860);
    if (SCGetAspectRatio() == 1) HBMSetAdjustFlag(1);
    else HBMSetAdjustFlag(0);

    gHomeButtonWorkMemory = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x1D128);
    gHomeButtonAllocBytes = gHomeButtonAllocBytes + 0x1D128;
    HBMCreateSound(gHomeButtonLayoutArchive, gHomeButtonWorkMemory, 0x1D128);
    FrameCallbacks_Add((u8*)HomeButton_Check);
}

// 0x801FC0A0
// Screen fade timer: state 1 fades the alpha in over 250 ms, state 2 holds for 1000 ms, state 3
// fades out over 250 ms (alpha is a byte; time in ms since the state started).
void HomeButtonIcon_UpdateFade(void) {
    if (gHomeButtonIconFadeState == 0) {
        return;
    }
    u32 ticks = OSGetTick() - gHomeButtonIconFadeStart;
    f32 t = (f32)(ticks / (OS_TIMER_CLOCK / 1000));
    switch (gHomeButtonIconFadeState) {
    case 1:
        gHomeButtonIconFade = (u8)(s32)(255.9f * (t / 250.0f));     // lbl_806002E4 / lbl_806002E8
        if (t >= 250.0f) {
            gHomeButtonIconFadeStart = OSGetTick();
            gHomeButtonIconFadeState = 2;
            gHomeButtonIconFade = 0xFF;
        }
        break;
    case 2:
        gHomeButtonIconFade = 0xFF;
        if (t >= 1000.0f) {                                   // lbl_806002EC
            gHomeButtonIconFadeStart = OSGetTick();
            gHomeButtonIconFadeState = 3;
        }
        break;
    case 3:
        gHomeButtonIconFade = (u8)(s32)(255.9f * ((250.0f - t) / 250.0f));
        if (t >= 250.0f) {
            gHomeButtonIconFade = 0;
            gHomeButtonIconFadeState = 0;
        }
        break;
    }
}
}

// 0x801FC1E4
extern "C" void HomeButtonIcon_SetEnabled(s32 a3) {
    *(u8*)lbl_805F98B8 = (u8)a3;
}

extern "C" {
// 0x801FC1EC
// Draws the full-screen fade quad: with gHomeButtonIconFade (alpha byte) nonzero, sets the four vertex
// colours of gHomeButtonIconFadeQuad (stride 0x18, colour at +8) to white with alpha = byte / 255 and draws
// the quad through UIRenderModule_DrawQuad, then writes the two BP register commands.
void HomeButtonIcon_Draw(void) {
    if (gHomeButtonIconFade == 0) return;
    UIRenderModule_BeginFrame(gUiRenderModule);
    UIRenderModule_EndFrame(gUiRenderModule);
    ShadowDepthTest_Disable();
    f32 one = 1.0f;
    f32 alpha = (1.0f / 255.0f) * (f32)gHomeButtonIconFade;
    for (s32 i = 0; i < 4; i++) {
        s32 r = (s32)(255.0f * one);
        s32 g = (s32)(255.0f * one);
        s32 b = (s32)(255.0f * one);
        s32 a = (s32)(255.0f * alpha);
        if (r < 0) r = 0; else if (r > 0xFF) r = 0xFF;
        if (g < 0) g = 0; else if (g > 0xFF) g = 0xFF;
        if (b < 0) b = 0; else if (b > 0xFF) b = 0xFF;
        if (a < 0) a = 0; else if (a > 0xFF) a = 0xFF;
        u8* col = gHomeButtonIconFadeQuad + 8 + i * 0x18;
        col[0] = (u8)r;
        col[1] = (u8)g;
        col[2] = (u8)b;
        col[3] = (u8)a;
    }
    UIRenderModule_DrawQuad(gUiRenderModule, lbl_805FBA78, (u8*)gHomeButtonIconTransform, gHomeButtonIconFadeQuad);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x80000005u;
}

// 0x801FCA38
// Starts the fade/zoom widget once: records the tick, clamps the centre (x, y) so the sprite
// (size read from the u16 pair at +4/+6 of lbl_805FBA78) stays inside the 82.4% x 78.8% safe area,
// and fills the 3x4 transform at gHomeButtonIconTransform and the four corners at gHomeButtonIconQuad.
// Returns 1 when started, 0 when already running or not ready.
s32 HomeButtonIcon_Show(f32 x, f32 y) {
    if (gHomeButtonIconFadeState != 0 || lbl_805FBA78 == NULL || lbl_805F98B8[0] == 0) return 0;
    gHomeButtonIconFadeState = 1;
    gHomeButtonIconFadeStart = OSGetTick();
    gHomeButtonIconFade = 0;

    u16 sizeW = *(u16*)(lbl_805FBA78 + 0x4);
    u16 sizeH = *(u16*)(lbl_805FBA78 + 0x6);
    f32 halfW = (f32)(sizeW >> 1);
    f32 halfH = (f32)(sizeH >> 1);
    f32 screenW = (f32)gScreenWidth;
    f32 screenH = (f32)gScreenHeight;
    f32 marginX = (screenW - 0.824f * screenW) * 0.5f;
    f32 marginY = (screenH - 0.788f * screenH) * 0.5f;

    f32 minX = marginX + halfW;
    if (x < minX) {
        x = minX;
    } else {
        f32 maxX = (screenW - marginX) - halfW;
        if (x > maxX) x = maxX;
    }
    f32 minY = marginY + halfH;
    if (y < minY) {
        y = minY;
    } else {
        f32 maxY = (screenH - marginY) - halfH;
        if (y > maxY) y = maxY;
    }

    f32 left = x - halfW;
    f32 top = y - halfH;
    f32 h16 = (f32)sizeH;
    f32 w16 = (f32)sizeW;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 z8 = zero * one;
    f32 z4 = zero * h16;
    f32 zC = zero * w16;
    f32 right = x + halfW;
    f32 bottom = y + halfH;

    gHomeButtonIconTransform[0] = one * w16;
    gHomeButtonIconTransform[1] = z4;
    gHomeButtonIconTransform[2] = z8;
    gHomeButtonIconTransform[3] = zC;
    gHomeButtonIconTransform[4] = one * h16;
    gHomeButtonIconTransform[5] = z8;
    gHomeButtonIconTransform[6] = zC;
    gHomeButtonIconTransform[7] = z4;
    gHomeButtonIconTransform[8] = one * one;
    gHomeButtonIconTransform[9] = zC + left;
    gHomeButtonIconTransform[10] = z4 + top;
    gHomeButtonIconTransform[11] = z8 + zero;

    gHomeButtonIconQuad[0] = left;
    gHomeButtonIconQuad[1] = top;
    gHomeButtonIconQuad[2] = right;
    gHomeButtonIconQuad[3] = top;
    gHomeButtonIconQuad[4] = right;
    gHomeButtonIconQuad[5] = bottom;
    gHomeButtonIconQuad[6] = left;
    gHomeButtonIconQuad[7] = bottom;
    return 1;
}
}

#include "revolution.h"   // MEMAllocator, MEMFreeToAllocator

extern f32 lbl_806002DC;            // 0x806002DC (float constant, value not verified)

extern f32 lbl_806002E0;            // 0x806002E0 (float constant, value not verified)

extern "C" {
// 0x801FC038
// Stores the argument in lbl_805FBA78 and writes the float constants lbl_806002DC /
// lbl_806002E0 into fixed offsets of the 0x60-byte block at gHomeButtonIconFadeQuad.
void HomeButtonIcon_Init(u32 arg0) {
    (*(u32*)&lbl_805FBA78) = arg0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x0) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x4) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0xC) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x10) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x14) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x18) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x1C) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x24) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x28) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x2C) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x30) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x34) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x3C) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x40) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x44) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x48) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x4C) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x54) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x58) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x5C) = lbl_806002E0;
}
}

extern void* lbl_805FBA18;          // 0x805FBA18 (callback pointer)

typedef void (*VoidFn)(void);

extern "C" {
u64  TimeStamp_ElapsedMicros(u8* timer);                                    // 0x801425DC (64-bit timer read)

void Rend_ResetFrameState(s32 a);                                        // 0x8015BBC0

extern u8 gRendThreadState[];                                       // render thread state

extern u8 gPlayTimeTimer[];                                       // timer object

extern u32 gPlayTimeHi;                                        // accumulated time, high word

extern u32 gPlayTimeLo;                                        // accumulated time, low word

extern u8 gPlayTimeRunning;                                         // timer running flag

extern u32 gPlayTimeStartHi;                                        // start stamp, high word

extern u32 gPlayTimeStartLo;                                        // start stamp, low word

extern u8     sRendThread[];            // 0x8040AEA8

extern s32    sRendQueueWrite;             // 0x805FB560 (render ring write index)

void RendQueue_PushType4(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value);  // 0x8015E7C8
}

extern "C" {
// 0x8015D578
// Runs RendQueue_PushType4 on the render thread state, then Rend_ResetFrameState(0).
void fn_8015D578(void) {
    RendQueue_PushType4(gRendThreadState, 0, 0, 0, 0 /* stale regs */);
    Rend_ResetFrameState(0);
}

// 0x8015E7C8
// Pushes a type-4 record (value, value) into the 0x40-entry render request ring. Only r7
// (value) is an input; r3..r6 are overwritten before use (same shape as RendQueue_PushType2).
void RendQueue_PushType4(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 4;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = value;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x801F0668
// Starts/stops the play-time stopwatch: on start remember the 64-bit timer stamp, on stop add
// the elapsed ticks to the 64-bit total.
void PlayTimeStopwatch_Toggle(s32 enable) {
    if (enable != 0) {
        if (gPlayTimeRunning == 0) {
            u64 t = TimeStamp_ElapsedMicros(gPlayTimeTimer);
            gPlayTimeStartLo = (u32)t;
            gPlayTimeStartHi = (u32)(t >> 32);
            gPlayTimeRunning = (u8)enable;
        }
    } else if (gPlayTimeRunning != 0) {
        u64 t = TimeStamp_ElapsedMicros(gPlayTimeTimer);
        u64 start = ((u64)gPlayTimeStartHi << 32) | (u64)gPlayTimeStartLo;
        u64 total = ((u64)gPlayTimeHi << 32) | (u64)gPlayTimeLo;
        total += t - start;
        gPlayTimeRunning = (u8)enable;
        gPlayTimeLo = (u32)total;
        gPlayTimeHi = (u32)(total >> 32);
    }
}

// 0x801FB0D8
// Calls the optional callback in lbl_805FBA18 when it is set.
void fn_801FB0D8(void) {
    if (lbl_805FBA18 != NULL) {
        ((VoidFn)lbl_805FBA18)();
    }
}
}

// 0x801FCA24
extern "C" u32 HomeButtonIcon_IsVisible(void) { return gHomeButtonIconFadeState != 0; }
