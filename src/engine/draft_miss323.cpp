// Audio / movie functions in 0x8020: audio frame update (stream + voice state machines), DSP voice
// setup from a .dsp header, music (.dsp) loading, and the Bink movie player.
#include <stdint.h>
#include "game/fp_convert.h"
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"
#include "system/sys.h"

extern "C++" s32 gTextLanguage;   // 0x805F81B4 (defined in game_flow.cpp)
extern "C" void FrameCallbacks_RunAll(void);   // 0x80142970
extern "C++" void VideoGX_Init(void);   // 0x8015D530 (C++ linkage, small_8015.cpp)
extern "C++" void VideoGX_Release(void);   // 0x8015DDEC (C++ linkage, small_8015.cpp)

extern "C" {

void   RendBeginFrame(void);
void   RendClear(int flags, int a, int b, f32 depth);
void   RendEndFrame(void);
void   SetRenderEnabled(int on);
s32    VideoGetHeight(RendVideo* video);
s32    VideoGetWidth(RendVideo* video);

s32    FileStream_Open(u8* file, const char* name, const char* mode);
s32    FileStream_Read(u8* file, void* buf, s32 size);
void   FileStream_Close(u8* file);

BOOL   PadButtonPressedEdge(s32 button);
void   Rend_ApplyPendingRenderMode(void);
void   Rend_SubmitCurrentDL(void);
void   Rend_SubmitDLAndWaitIdle(void);
void   Rend_WaitIdle(void);

void   fn_8015D578(void);
void   VideoGX_PresentFrame(void);

void   ScreenText_DrawAtlas(u8* p);
void   fn_80188ED4(s32 a);

s32    Subtitles_Load(const char* name);                          // 0x801C63E4
void   Subtitles_Free(void);                                      // 0x801C64E8

void   HomeButtonIcon_UpdateFade(void);
void   HomeButtonIcon_Draw(void);
void   Movie_DrawBackdrop(void);                                      // 0x801FC70C
s32    HomeButtonIcon_Show(f32 x, f32 y);

void   Movie_DrawSubtitles(u8* bink);                                  // 0x80204838
s32    Movie_AllocPlaneTextures(u8* state);                                 // 0x80205454
void   Movie_DrawFrameQuad(u8* state, f32 x, f32 y, f32 a, f32 b, f32 c, s32 w, s32 h, s32 flag);   // 0x80205894
void   fn_802062F0(u8* state);                                 // 0x802062F0
void   fn_8020506C(u8* p);
void   Movie_WaitDrawSync(u8* p);
void   GXSetCopyClear(u8* color, u32 z);

s32    BinkSetSoundTrack(s32 a, s32* b);                             // 0x802B47A0
s32    BinkGetFrameBuffersInfo(u8* bink, u8* p);                           // 0x802B4A1C
s32    BinkRegisterFrameBuffers(u8* bink, u8* p);                           // 0x802B4B14
u8*    BinkOpen(const char* path, u32 flags);               // 0x802B4B30
s32    BinkDoFrame(u8* bink);                                  // 0x802B5C6C
s32    BinkShouldSkip(u8* bink);                                  // 0x802B61D0
s32    BinkNextFrame(u8* bink);                                  // 0x802B625C
s32    BinkGoto(u8* bink, s32 a, s32 b);                    // 0x802B6574
s32    BinkClose(u8* bink);                                  // 0x802B6798
s32    BinkWait(u8* bink);                                  // 0x802B6950
s32    BinkSetVolume(u8* bink, s32 a, s32 b);                    // 0x802B6C60

char*  strcat(char* dst, const char* src);
char*  strcpy(char* d, const char* s);

extern u8   lbl_80526F28[];         // 0x80526F28 (movie player state)
extern s32  gScreenHeight;          // 0x805F938C
extern s32  gScreenWidth;           // 0x805F9388

extern u8   gDiscAttentionCallback[];         // 0x805FB470 (function-pointer slot, called with 0)
extern "C" s32  gRendFrameOpen;           // 0x805FB51C
extern s32  gScreenTextColor;           // 0x805FB630

extern u8*  gCurrentBinkHandle;           // 0x805FBB18 (current Bink handle)

}

extern "C" {

// 0x802049E0
// Plays the Bink movie 'path' full screen (player+0 is the volume 0..1). 'subtitleName' (may be NULL)
// is a base name whose ".txt" is loaded as subtitles. Any 'button' (or -1 for all controllers)
// skips it after 3 seconds unless 'duration' is non-zero; 'moreQueued' keeps the screen as is for
// the next movie; 'stopCb' is polled every frame and aborts when it returns non-zero. Retries up to
// 4 times if the file fails to open or read. Always returns 0.
s32 MoviePlay(u8* player, const char* path, const char* subtitleName, u32 unused, u8 moreQueued,
              s32 duration, s32 button, BOOL (*stopCb)(s32)) {
    (void)unused;
    char subPath[0x80];
    u8 file[0x60];
    u8 readBuf[4];
    u8 color[4];
    s32 soundTrack;

    fn_80188ED4(2);
    ScreenText_DrawAtlas(NULL);
    s32 subtitles = 0;
    gScreenTextColor = 0xFF64FFFF;
    if (subtitleName != NULL) {
        strcpy(subPath, subtitleName);
        strcat(subPath, ".txt");
        subtitles = Subtitles_Load(subPath);
    }
    s32 buttonHeld = 0x108B + button * 0x1000;       // PadButtonPressedEdge code used while the movie starts
    s32 buttonPressed = button * 0x10 + 4;           // code used for the skip check
    s32 attempt = 0;
    s32 retry = 1;
    s32 startFrame = 1;
    u32 aborted = 0;
    while (retry != 0) {
        if (duration != 0) startFrame = 1;
        retry = 0;
        // Soundtrack index from the text language.
        if (gTextLanguage == 0) soundTrack = 0;
        else if (gTextLanguage == 1) soundTrack = 1;
        else if (gTextLanguage == 3) soundTrack = 2;
        else if (gTextLanguage == 2) soundTrack = 3;
        else soundTrack = (gTextLanguage == 4) ? 4 : 0;
        BinkSetSoundTrack(1, &soundTrack);
        gCurrentBinkHandle = BinkOpen(path, 0x104400);
        if (gCurrentBinkHandle == NULL) retry = 1;
        if (gCurrentBinkHandle != NULL) {
            BinkSetVolume(gCurrentBinkHandle, 0, (s32)(32768.0f * *(f32*)player));
            s32 hadVideo = (gRendFrameOpen != 0);
            if (gRendFrameOpen != 0) {
                RendClear(5, 0, 0, 1.0f);
                Rend_ApplyPendingRenderMode();
                HomeButtonIcon_UpdateFade();
                HomeButtonIcon_Draw();
                RendEndFrame();
            }
            VideoGX_Init();
            BinkGetFrameBuffersInfo(gCurrentBinkHandle, lbl_80526F28 + 0x100);
            if (Movie_AllocPlaneTextures(lbl_80526F28) != 0) {
                BinkRegisterFrameBuffers(gCurrentBinkHandle, lbl_80526F28 + 0x100);
                BinkGoto(gCurrentBinkHandle, startFrame, 0);
                aborted = 0;
                for (;;) {
                    // Decode until the frame is ready.
                    Movie_WaitDrawSync(lbl_80526F28);
                    BinkDoFrame(gCurrentBinkHandle);
                    bool failed = false;
                    while (BinkShouldSkip(gCurrentBinkHandle) != 0) {
                        BinkNextFrame(gCurrentBinkHandle);
                        if (*(s32*)(gCurrentBinkHandle + 0x1C) != 0) {
                            startFrame = *(s32*)(gCurrentBinkHandle + 0xC);
                            retry = 1;
                            failed = true;
                            break;
                        }
                        BinkDoFrame(gCurrentBinkHandle);
                    }
                    if (failed) break;
                    fn_802062F0(lbl_80526F28);
                    fn_8015D578();
                    s32 movieW = *(s32*)(gCurrentBinkHandle + 0x0);
                    s32 movieH = *(s32*)(gCurrentBinkHandle + 0x4);
                    s32 screenW = VideoGetWidth(&gVideo);
                    s32 screenH = VideoGetHeight(&gVideo);
                    Movie_DrawFrameQuad(lbl_80526F28, (f32)((screenW - movieW) / 2), (f32)((screenH - movieH) / 2),
                                1.0f, 1.0f, 1.0f, movieW, movieH, 1);
                    if (subtitles != 0) Movie_DrawSubtitles(gCurrentBinkHandle);
                    BOOL held = 0;
                    if (button == -1) {
                        for (s32 i = 0; i < 4; i++) {
                            if (PadButtonPressedEdge(0x108B + i * 0x1000)) held = 1;
                        }
                    } else {
                        if (PadButtonPressedEdge(buttonHeld)) held = 1;
                    }
                    if (held != 0) {
                        HomeButtonIcon_Show((f32)gScreenWidth, (f32)gScreenHeight);
                    }
                    HomeButtonIcon_UpdateFade();
                    Movie_DrawBackdrop();
                    color[0] = 0;
                    color[1] = 0;
                    color[2] = 0;
                    color[3] = 0;
                    GXSetCopyClear(color, 0xFFFFFF);
                    VideoGX_PresentFrame();
                    FrameCallbacks_RunAll();
                    s32 done = 0;
                    // Present frames until the movie ends or is skipped.
                    do {
                        u32 rateNum = *(u32*)(gCurrentBinkHandle + 0x14);
                        u32 rateDen = *(u32*)(gCurrentBinkHandle + 0x18);
                        s32 frameNo = *(s32*)(gCurrentBinkHandle + 0x10);
                        f32 fps = (f32)rateNum / (f32)rateDen;
                        f32 seconds = (f32)frameNo / fps;
                        BOOL skip = 0;
                        if (seconds > 3.0f) {
                            if (button == -1) {
                                for (s32 i = 0; i < 4; i++) {
                                    if (PadButtonPressedEdge(4 + i * 0x10)) { skip = 1; break; }
                                }
                            } else {
                                skip = PadButtonPressedEdge(buttonPressed) != 0;
                            }
                        }
                        if (skip != 0 && duration == 0) {
                            done = 1;
                            break;
                        }
                        if (stopCb != NULL && stopCb(0) != 0) {
                            done = 1;
                            break;
                        }
                        if (SysGetExitMode() != 0) {
                            done = 1;
                            aborted = 1;
                            break;
                        }
                    } while (BinkWait(gCurrentBinkHandle) != 0);
                    if (done != 0) break;
                    if (*(u32*)(gCurrentBinkHandle + 0xC) == *(u32*)(gCurrentBinkHandle + 0x8)) break;
                    BinkNextFrame(gCurrentBinkHandle);
                    if (*(s32*)(gCurrentBinkHandle + 0x1C) != 0) {
                        retry = 1;
                        startFrame = *(s32*)(gCurrentBinkHandle + 0xC);
                        break;
                    }
                }
            }
            fn_8020506C(lbl_80526F28);
            VideoGX_Release();
            if (hadVideo != 0) {
                SetRenderEnabled(0);
                if (moreQueued == 0 || aborted == 1) {
                    for (s32 i = 0; i < 2; i++) {
                        RendBeginFrame();
                        RendClear(7, 0, 0, 1.0f);
                        Rend_ApplyPendingRenderMode();
                        HomeButtonIcon_UpdateFade();
                        HomeButtonIcon_Draw();
                        RendEndFrame();
                    }
                    Rend_SubmitCurrentDL();
                    Rend_SubmitDLAndWaitIdle();
                    Rend_WaitIdle();
                }
                RendBeginFrame();
                if (aborted == 0) SetRenderEnabled(1);
            }
            BinkClose(gCurrentBinkHandle);
            gCurrentBinkHandle = NULL;
        }
        if (retry != 0) {
            // The movie failed: check the file is readable (disc problem), else call the error callback.
            if (FileStream_Open(file, path, "rb") != 0) {
                FileStream_Read(file, readBuf, 1);
                FileStream_Close(file);
            } else {
                void* cb = *(void**)gDiscAttentionCallback;
                if (cb != NULL) ((void (*)(s32))cb)(0);
            }
        }
        attempt++;
        if (attempt > 3 && duration == 0) break;
    }
    if (subtitles != 0) Subtitles_Free();
    fn_80188ED4(0);
    ScreenText_DrawAtlas(NULL);
    return 0;
}

}
