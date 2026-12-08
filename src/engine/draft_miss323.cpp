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

void   GameLog(int level, int category, const char* fmt, ...);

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
void   fn_80150148(void);
void   fn_80150DEC(void);
void   fn_80151014(void);
void   fn_80151244(void);

void   fn_8015D578(void);
void   VideoGX_PresentFrame(void);

void   ScreenText_DrawAtlas(u8* p);
void   fn_80188ED4(s32 a);

s32    Subtitles_Load(const char* name);                          // 0x801C63E4
void   fn_801C64E8(void);                                      // 0x801C64E8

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

s32    AXSetVoiceSrcType(u8* voice, s32 a);                          // 0x8025AC30
void   AXSetVoiceType(u8* voice, s32 a);                   // 0x8025AD60
s32    AXSetVoiceMix(u8* voice, u16* p);                         // 0x8025ADAC

s32    AXSetVoiceAddr(u8* voice, u16* p);                         // 0x8025B0A4
s32    AXSetVoiceAdpcm(u8* voice, u16* p);                         // 0x8025B19C
s32    AXSetVoiceSrc(u8* voice, u16* p);                         // 0x8025B234
s32    AXSetVoiceAdpcmLoop(u8* voice, u16* p);                         // 0x8025B330
s32    AXSetVoiceRmtOn(u8* voice, s32 a);                          // 0x8025B3A0

s32    fn_802B47A0(s32 a, s32* b);                             // 0x802B47A0
s32    fn_802B4A1C(u8* bink, u8* p);                           // 0x802B4A1C
s32    fn_802B4B14(u8* bink, u8* p);                           // 0x802B4B14
u8*    fn_802B4B30(const char* path, u32 flags);               // 0x802B4B30
s32    fn_802B5C6C(u8* bink);                                  // 0x802B5C6C
s32    fn_802B61D0(u8* bink);                                  // 0x802B61D0
s32    fn_802B625C(u8* bink);                                  // 0x802B625C
s32    fn_802B6574(u8* bink, s32 a, s32 b);                    // 0x802B6574
s32    fn_802B6798(u8* bink);                                  // 0x802B6798
s32    fn_802B6950(u8* bink);                                  // 0x802B6950
s32    fn_802B6C60(u8* bink, s32 a, s32 b);                    // 0x802B6C60

void*  memset(void* p, int c, unsigned long n);
char*  strcat(char* dst, const char* src);
char*  strcpy(char* d, const char* s);

extern u8   lbl_80526F28[];         // 0x80526F28 (movie player state)
extern s32  gScreenHeight;          // 0x805F938C
extern s32  gScreenWidth;           // 0x805F9388

extern u8   gDiscAttentionCallback[];         // 0x805FB470 (function-pointer slot, called with 0)
extern "C" s32  lbl_805FB51C;           // 0x805FB51C
extern s32  lbl_805FB630;           // 0x805FB630

extern void* lbl_805FBADC;          // 0x805FBADC

extern u8*  gCurrentBinkHandle;           // 0x805FBB18 (current Bink handle)

}

extern "C" {

// 0x80203340
// Fills the DSP voice's parameter blocks from a Wii .dsp header (ADPCM/PCM8/PCM16 format, start/loop/
// end addresses in DSP nibble units, ADPCM coefficients, pitch ratio from the sample rate / 32000).
// 'streamed' (or a header loop flag) selects the header's own loop address instead of the shared
// buffer at lbl_805FBADC.
void DspVoice_SetupFromHeader(u8* hdr, u8* voice, s32 streamed) {
    u16 addrBlk[8];      // 0x20: loop flag, format, loop/end/current addresses (hi, lo)
    u16 loopBlk[3];      // 0x08: ADPCM loop state (predictor scale, history 1, history 2)
    u16 srcBlk[7];       // 0x10: pitch ratio (hi, lo), then zeroed counters
    u16 coefBlk[20];     // 0x60: ADPCM coefficients
    u16 zeroBlk[24];     // 0x30

    addrBlk[0] = *(u16*)(hdr + 0xC);
    u16 fmt = *(u16*)(hdr + 0xE);
    addrBlk[1] = fmt;
    if (fmt != 0xA && fmt != 0x19 && fmt != 0) {
        GameLog(4, 2, "Invalid WiiDSP data - not PCM16, PCM8, or ADPCM. Did you perhaps just add a 32-bit PCM sound?");
        return;
    }
    // Physical address of the sample data, in DSP units (2 per byte), 0x60 bytes past the header.
    uintptr_t hdrPtr = (uintptr_t)hdr;
    u32 dataBase = (u32)hdrPtr + 0x80000060u;
    u32 loopAddr;
    loopBlk[0] = 0;
    loopBlk[1] = 0;
    loopBlk[2] = 0;
    if (addrBlk[0] != 0 || streamed != 0) {
        addrBlk[0] = 1;
        loopBlk[0] = *(u16*)(hdr + 0x44);
        loopBlk[1] = *(u16*)(hdr + 0x46);
        loopBlk[2] = *(u16*)(hdr + 0x48);
        loopAddr = *(u32*)(hdr + 0x10) + dataBase * 2;
    } else {
        uintptr_t sharedPtr = (uintptr_t)lbl_805FBADC;
        loopAddr = (((u32)sharedPtr + 0x80000000u) << 1) + 2;
    }
    addrBlk[2] = (u16)(loopAddr >> 16);
    addrBlk[3] = (u16)loopAddr;
    u32 endAddr = *(u32*)(hdr + 0x14) + dataBase * 2;
    addrBlk[5] = (u16)endAddr;
    addrBlk[4] = (u16)(endAddr >> 16);
    u32 curAddr = *(u32*)(hdr + 0x18) + dataBase * 2;
    addrBlk[7] = (u16)curAddr;
    addrBlk[6] = (u16)(curAddr >> 16);
    for (s32 i = 0; i < 20; i++) {
        coefBlk[i] = *(u16*)(hdr + 0x1C + i * 2);
    }
    u32 ratio = FloatToU32(65536.0f * ((f32)*(u32*)(hdr + 0x8) / 32000.0f));
    srcBlk[1] = (u16)ratio;
    srcBlk[0] = (u16)(ratio >> 16);
    srcBlk[2] = 0;
    srcBlk[3] = 0;
    srcBlk[4] = 0;
    srcBlk[5] = 0;
    srcBlk[6] = 0;
    AXSetVoiceType(voice, 0);  // the asm passes only r3/r4
    AXSetVoiceAddr(voice, addrBlk);
    AXSetVoiceAdpcm(voice, coefBlk);
    AXSetVoiceAdpcmLoop(voice, loopBlk);
    AXSetVoiceRmtOn(voice, 0);
    AXSetVoiceSrcType(voice, 1);
    AXSetVoiceSrc(voice, srcBlk);
    // The original copies 24 halfwords from the voice (+0x3C..) and then clears them before the call.
    memset(zeroBlk, 0, 0x30);
    AXSetVoiceMix(voice, zeroBlk);
}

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
    lbl_805FB630 = 0xFF64FFFF;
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
        fn_802B47A0(1, &soundTrack);
        gCurrentBinkHandle = fn_802B4B30(path, 0x104400);
        if (gCurrentBinkHandle == NULL) retry = 1;
        if (gCurrentBinkHandle != NULL) {
            fn_802B6C60(gCurrentBinkHandle, 0, (s32)(32768.0f * *(f32*)player));
            s32 hadVideo = (lbl_805FB51C != 0);
            if (lbl_805FB51C != 0) {
                RendClear(5, 0, 0, 1.0f);
                fn_80150148();
                HomeButtonIcon_UpdateFade();
                HomeButtonIcon_Draw();
                RendEndFrame();
            }
            VideoGX_Init();
            fn_802B4A1C(gCurrentBinkHandle, lbl_80526F28 + 0x100);
            if (Movie_AllocPlaneTextures(lbl_80526F28) != 0) {
                fn_802B4B14(gCurrentBinkHandle, lbl_80526F28 + 0x100);
                fn_802B6574(gCurrentBinkHandle, startFrame, 0);
                aborted = 0;
                for (;;) {
                    // Decode until the frame is ready.
                    Movie_WaitDrawSync(lbl_80526F28);
                    fn_802B5C6C(gCurrentBinkHandle);
                    bool failed = false;
                    while (fn_802B61D0(gCurrentBinkHandle) != 0) {
                        fn_802B625C(gCurrentBinkHandle);
                        if (*(s32*)(gCurrentBinkHandle + 0x1C) != 0) {
                            startFrame = *(s32*)(gCurrentBinkHandle + 0xC);
                            retry = 1;
                            failed = true;
                            break;
                        }
                        fn_802B5C6C(gCurrentBinkHandle);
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
                    } while (fn_802B6950(gCurrentBinkHandle) != 0);
                    if (done != 0) break;
                    if (*(u32*)(gCurrentBinkHandle + 0xC) == *(u32*)(gCurrentBinkHandle + 0x8)) break;
                    fn_802B625C(gCurrentBinkHandle);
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
                        fn_80150148();
                        HomeButtonIcon_UpdateFade();
                        HomeButtonIcon_Draw();
                        RendEndFrame();
                    }
                    fn_80150DEC();
                    fn_80151014();
                    fn_80151244();
                }
                RendBeginFrame();
                if (aborted == 0) SetRenderEnabled(1);
            }
            fn_802B6798(gCurrentBinkHandle);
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
    if (subtitles != 0) fn_801C64E8();
    fn_80188ED4(0);
    ScreenText_DrawAtlas(NULL);
    return 0;
}

}
