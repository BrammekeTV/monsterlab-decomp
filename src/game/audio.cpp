#include <stdint.h>
#include "game/fp_convert.h"
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"
#include "system/sys.h"
#include "game/part.h"
#include "engine/math.h"
#include <math.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "engine/view.h"
#include "game/character.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   DCFlushRange(void* addr, u32 size);

void   GameLog(int level, int category, const char* fmt, ...);

void*  MEMAllocFromAllocator(MEMAllocator* allocator, u32 size);

s32    FileStream_Open(u8* file, const char* name, const char* mode);

s32    FileStream_Read(u8* file, void* buf, s32 size);

s32    FileStream_GetSize(u8* file);

void   fn_80203DE8(u8* audio, u8* state);

s32    DVDOpen(char* path, u8* p);


char*  strcat(char* dst, const char* src);

u32    strlen(const char* s);

char*  strncpy(char* dst, const char* src, size_t n);

extern "C" MEMAllocator gSysAllocator;   // 0x803F2870

extern u8   gMusicStreamBlocks[];         // 0x8051DAD0 (two music stream blocks, 0xC0 each)

extern u8   gMusicStreamFromDisc;           // 0x805F98C1

extern s32 gDspDataAligned[2];        // 0x805FBB80 (aligned DSP data per slot)

extern u8*  gDspDataRaw[2];        // 0x805FBB88 (raw DSP allocation per slot)

extern s32  gDspBufferSize;           // 0x805FBB90

u8* fn_80208CE8(void);                                          // 0x80208CE8

s32 SoundVoice_Alloc(u8* a, s32 b, u8* c, s32 d);                    // 0x802099B8

s32 Audio_PlayOnZoneChecked(u8* audio, void* desc);                         // 0x801FF154

s32 Audio_PlayOnZone(u8* audio, void* desc);                         // 0x801FF090

s32 Audio_StartSound(u8* audio, void* desc, s32 c);                  // 0x801FE52C

u32 RandomU32(void);                                            // 0x80143460
}

extern u8 gAudio[];

extern u8 gSfxMuted[];

extern "C" {
void PortSoundLogPlay(const void* snd, s32 result);     // PC port (port_sound_log.cpp)

struct SoundDesc {
    s32 id;
    void* obj;
    s32 handle;
    f32 pitch;
    f32 vol;
    s32 arg3;
    s32 flags;
    f32 f24;
    u8 b28;
    u8 b29;
    f32 minDist;
    f32 maxDist;
};

static s32 PlaySoundAtBody(u8* arg0, s32 arg1, u8* arg2, s32 arg3);

extern u8  gListenerForward[];           // 0x8055C9A8 (Vec3 listener forward vectors, 12 bytes per id)

extern u8  gListenerUp[];           // 0x8055C9D8 (Vec3 listener up vectors, 12 bytes per id)

void  app_SetMusicLoops(s32 a3);                                        // 0x8020B068

extern f32  gMusicVolumeScale;           // 0x805F81F0 (music volume/scale)
}

extern "C++" void  MusicRequest(const char* name, u8 loop);   // 0x8000FA04

extern "C" {
extern u8   gVoiceSlots[];            // 0x8051E6A8 (sound voices, 0x114 each)

extern u8   gSoundTable[];            // 0x80524E28 (sound table entries, 0x58 each, 0x60 of them)

extern s32  gUnpausedLoopVoices;              // 0x805FBABC (count of unpaused looping voices)

extern s32  gAudioBusy;              // 0x805FBAE0 (audio busy flag)

s32 Music_StartByName(const char* name, s32 flag);                                         // 0x8020AB5C

extern u8 gMusicNameBuffer[];              // 0x80559CF8 (music name buffer, 0x80 bytes)

extern f32 gMusicFadeDuration;                 // 0x805F9970

extern f32 gMusicFadeTimeLeft;                 // 0x805F9974

extern f32 gMusicLevelClamped;                 // 0x805F9978

extern f32 gMusicFadeStartLevel;                 // 0x805F997C

extern f32 lbl_806004F0;                 // 0x806004F0 (zero constant used by MusicPlay)

extern u8 gMusicLoaded;                  // 0x805FBBB3 (music enabled flag)
}

// Virtual call signatures used by the sound dispatchers below (vtable slot at 0xA4 / 0xA8 / 0xAC).
typedef void (*SoundFn3)(void* self, u32 a1, s32 a2);

typedef void (*SoundGroupFn4)(void* self, u32 a1, s32 a2, s32 a3);

typedef void (*SoundGroupFn5)(void* self, u32 a1, s32 a2, s32 a3, s32 a4);

extern "C++" u8 gSirLoader[];

extern "C" {
void*  IdPoolNext(void* pool);                                 // 0x801E6EB0

u32    StringHash(const char* s);                              // 0x801EB704

int    SysSprintf(char* buf, const char* fmt, ...);

void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);

s32    SirLoader_GetFileSize(u8* pool, const char* name, u32 hash);

extern const char gSirNameFormat[];

extern const char lbl_8036C8B8[];

extern const char lbl_8036C8C8[];

extern u8  gSoundVoiceRecords[];

extern u8  lbl_803865F0[];          // 0x803865F0 (string table)

extern const char lbl_805F98E4[];   // 0x805F98E4 (".dsp")

extern u8  lbl_805FBAA4;            // 0x805FBAA4

extern u8* gVoiceStreamBuffer;            // 0x805FBB94

extern u8* gVoiceStreamBufferRaw;            // 0x805FBB98

extern u32 gVoiceStreamBufferSize;            // 0x805FBB9C

s32   CameraObject_GetPosition(f32* out, u8* obj);                           // 0x800DB944

void* EntityHandle_Resolve(void* anim, s32 a);                           // 0x801B7198
}

extern f32 lbl_806004F4;              // 0x806004F4 (upper volume bound)

extern "C" {
void SoundVoice_SetVolume(u8* audio, s32 id, f32 v);                      // 0x8020001C (tail call target, return type assumed void)
}

extern "C" f32 Audio_GetMasterVolume(void);  // 0x801FFC48

extern "C" f32 AudioSfx_GetVolumeScale(void);  // 0x801FFF1C

extern "C" {
static s32 PlaySoundAtBody(u8* arg0, s32 arg1, u8* arg2, s32 arg3) {
    if (arg0 == NULL || *(u8**)arg0 == NULL || *(s32*)fn_80208CE8() == 0) return -1;
    u8* hdr = *(u8**)arg0;
    if (hdr != NULL && *(u16*)(hdr + 0xC) != 0) return SoundVoice_Alloc(arg0, arg1, arg2, arg3);
    if (gSfxMuted[0] != 0) return -1;
    f32 jitter = (f32)*(u8*)(arg0 + 7);
    s32 count = *(u8*)(arg0 + 4);
    u32 idx;
    if (count > 0) {
        if ((s32)*(u8*)(arg0 + 0x17) <= count) {
            f32 hi = ((f32)count + *(f32*)(fn_80208CE8() + 4)) - 1.0f;
            f32 f = 0.0f + ((hi - 0.0f) * (2.3283064e-10f * (f32)RandomU32()));
            if (f > (f32)(count - 1)) idx = *(u8*)(arg0 + 0x17);
            else if (f < (f32)*(u8*)(arg0 + 0x17)) idx = FloatToU32(f);
            else idx = FloatToU32(f) + 1;
            *(u8*)(arg0 + 0x17) = (u8)idx;
        } else {
            idx = FloatToU32(0.0f + (((f32)count - 0.0f) * (2.3283064e-10f * (f32)RandomU32())));
        }
    } else {
        idx = 0;
    }
    u8* ent = arg0 + idx * 0x30;
    f32 vol = 0.0f;
    f32 base = 1.2f * ((f32)*(u8*)(ent + 6) / 255.0f);
    if (!(base < 0.0f)) {
        f32 v = 1.2f;
        if (!(base > 1.2f)) v = 1.2f * ((f32)*(u8*)(ent + 6) / 255.0f);
        vol = v;
    }
    jitter = jitter / 255.0f;
    f32 nj = -jitter;
    f32 finalVol = vol + (nj + ((jitter - nj) * (2.3283064e-10f * (f32)RandomU32())));
    if (*(s32*)ent == 0) return -1;
    SoundDesc d;
    d.id = 0;
    d.obj = NULL;
    d.handle = 0;
    d.pitch = 1.0f;
    d.vol = 1.0f;
    d.arg3 = 0;
    d.flags = 0;
    d.f24 = 0.0f;
    d.b28 = 0;
    d.b29 = 0;
    d.minDist = 5.0f;
    d.maxDist = 30.0f;
    d.id = *(s32*)ent;
    d.handle = arg1;
    d.obj = arg2;
    d.minDist = (f32)*(u8*)(ent + 0x15);
    d.maxDist = (f32)*(u8*)(ent + 0x16);
    d.pitch = *(f32*)(ent + 8);
    d.vol = finalVol;
    d.arg3 = arg3;
    d.b28 = *(u8*)(ent + 0x2D);
    d.flags = (s32)*(u8*)(ent + 0x14);
    d.f24 = *(f32*)(ent + 0x10);
    d.b29 = *(u8*)(ent + 0x2E);
    if (arg1 != 0) return Audio_PlayOnZoneChecked(gAudio, &d);
    if (arg2 != NULL) return Audio_PlayOnZone(gAudio, &d);
    return Audio_StartSound(gAudio, &d, 0);
}
}

extern "C" {
// 0x8000FBA0
// Script callback: starts the music track (or stinger) for a name hash; scale <= 0 means 1.0.
void app_PlayMusic(u32 a0, f32 a1) {
    s32 flag;
    if (a1 <= 0.0f) a1 = 1.0f;
    gMusicVolumeScale = a1;
    flag = 1;
    switch (a0) {
    case 0x7CFB34EF: MusicRequest("Sounds/Music/Music_Welding1a32kMST", 1); break;
    case 0xEB6B9947: MusicRequest("Sounds/Music/region_music_castle", 1); break;
    case 0x45CEA8D2: MusicRequest("Sounds/Music/castle_music_LightningTower", 1); break;
    case 0x1E14BA78: MusicRequest("Sounds/Music/region_music_mhartiland", 1); break;
    case 0x3FE60C78: MusicRequest("Sounds/Music/region_music_junkyard", 1); break;
    case 0xE1351891: MusicRequest("Sounds/Music/region_music_neverglades", 1); break;
    case 0x25C22B0E: MusicRequest("Sounds/Music/region_music_wildwoods", 1); break;
    case 0x06C4EEAD: MusicRequest("Sounds/Music/MusicProtonSlingshot", 1); break;
    case 0x02DFC379:
    case 0x95F4DBAB: MusicRequest("Sounds/Music/music_experiment_grow_juice", 1); break;
    case 0x74B93DC2: MusicRequest("Sounds/Music/experiment_RobotEvolution", 1); break;
    case 0xA4308887: MusicRequest("Sounds/Music/music_experiment_brain_toss", 1); break;
    case 0xEC22BE9E: MusicRequest("Sounds/Music/experiment_ReactorLeak", 1); break;
    case 0xADA72C85:
    case 0x8D4B9D04: MusicRequest("Sounds/Music/experiment_BuzzSaw", 1); break;
    case 0x05F60DC3:
    case 0x82C91C02: MusicRequest("Sounds/Music/experiment_Elemental_Mystic", 1); break;
    case 0xA34C55ED: MusicRequest("Sounds/Music/music_experiment_02", 1); break;
    case 0xF3278DFC: MusicRequest("Sounds/Music/Music_CastleExterior32kMST", 1); break;
    case 0x9B19ACD1: MusicRequest("Sounds/Music/MusicGraveyard", 1); break;
    case 0xB7B512C0: MusicRequest("Sounds/Music/MusicVillage", 1); break;
    case 0x68BAEC35: MusicRequest("Sounds/Music/challenge_angry_mob", 1); break;
    case 0x92AE284A: MusicRequest("Sounds/Music/challenge_tree_shaking", 1); break;
    case 0x6DBCBC22: MusicRequest("Sounds/Music/challenge_digging", 1); break;
    case 0xDA5AD4E1: MusicRequest("Sounds/Music/challenge_box_breaker", 1); break;
    case 0x1DE8B64E: MusicRequest("Sounds/Music/Music_Village1aMST", 1); break;
    case 0x5CC14310: MusicRequest("Sounds/Music/Music_Graveyard1aMST", 1); break;
    case 0x7B794FF5: MusicRequest("Sounds/Music/challenge_ancient_puzzle", 1); break;
    case 0xA750E8D9: MusicRequest("Sounds/Music/challenge_bug_smasher", 1); break;
    case 0x6D0FCFD5: MusicRequest("Sounds/Music/challenge_mining", 1); break;
    case 0x6E59E316: MusicRequest("Sounds/Music/challenge_alloy_sweeper", 1); break;
    case 0x49D29DC3: MusicRequest("Sounds/Music/challenge_field_repair", 1); break;
    case 0x48012811: MusicRequest("Sounds/Music/challenge_sewer_scooper", 1); break;
    case 0xE300AE91: flag = 0; MusicRequest("Sounds/Music/stinger_success_01", 1); break;
    case 0x4C1E65E6: flag = 0; MusicRequest("Sounds/Music/stinger_fail_01", 1); break;
    case 0x06BE5C73: flag = 1; MusicRequest("Sounds/Music/combat_music_Boss", 1); break;
    case 0x98A15A88: flag = 1; MusicRequest("Sounds/Music/combat_music_Gen", 1); break;
    }
    app_SetMusicLoops(flag);
}

// 0x80109278
// Loads a named shared voice file into dst; returns the pool id when the name is not registered.
void* VoiceLoadShared(u8* name, void* dst, s32 size) {
    char buf[0x80];
    u32 hash;
    s32 found;

    IdPoolNext(gSirLoader);
    hash = StringHash((const char*)name);
    found = SirLoader_GetFileSize(gSirLoader, lbl_8036C8C8, hash);
    if (found == 0) {
        return IdPoolNext(gSirLoader);
    }
    SysSprintf(buf, gSirNameFormat, lbl_8036C8B8);
    return SirLoad(gSirLoader, buf, dst, (u32)size, (s32)hash);
}

// 0x801DDE3C
void PlaySoundFX(void* a0, u32 a1, s32 a2) {
    (void)a2;
    if (a0 == NULL) return;
    (*(SoundFn3*)(*(u8**)a0 + 0xA4))(a0, a1, 0);
}

// 0x801DDE5C
void PlaySoundFXWithEffect(void* a0, u32 a1, s32 a2) {
    if (a0 == NULL) return;
    *(u8*)((u8*)(uintptr_t)a1 + 0x2E) = (u8)a2;
    (*(SoundFn3*)(*(u8**)a0 + 0xA4))(a0, a1, 0);
}

// 0x801DDE80
void PlaySoundGroupFX(void* a0, u32 a1, s32 a2) {
    if (a0 == NULL) return;
    (*(SoundGroupFn4*)(*(u8**)a0 + 0xA8))(a0, a1, 0, a2);
}

// 0x801DDEA4
void PlaySoundGroupFXWithEffect(void* a0, u32 a1, s32 a2, s32 a3) {
    if (a0 == NULL) return;
    (*(SoundGroupFn5*)(*(u8**)a0 + 0xAC))(a0, a1, 0, a2, a3);
}

// 0x801FF708
// Pauses (arg1 != 0) or resumes every active voice in the sound table. Pausing bumps the pause
// counter at +0x2B0 and stamps it into each voice's +0x110; resuming drops the counter and releases
// voices stamped with a higher value. Looping voices (+0xFC and +0xFD) adjust gUnpausedLoopVoices, and
// the voice state at +8 is remapped (4->3, 5->2, 0->1 when pausing; 1->0, 2->5, 3->4 on resume).
void AudioSetPaused(u8* arg0, s32 arg1) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    *(u8*)(arg0 + 0x2B8) = (u8)arg1;
    if (arg1 != 0) {
        *(s32*)(arg0 + 0x2B0) = *(s32*)(arg0 + 0x2B0) + 1;
        u8* entry = gSoundTable;
        s32 loops = gUnpausedLoopVoices;
        for (s32 i = 0; i < 0x60; i++, entry += 0x58) {
            if (*(s32*)(entry + 0x0) == -1) continue;
            u8* v = gVoiceSlots + *(s32*)(entry + 0x8) * 0x114;
            if (*(s32*)(v + 0x110) != 0) continue;
            *(s32*)(v + 0x110) = *(s32*)(arg0 + 0x2B0);
            if (*(u8*)(v + 0xFC) != 0 && *(u8*)(v + 0xFD) != 0) {
                loops -= 1;
                *(u8*)(v + 0xFD) = 0;
                gUnpausedLoopVoices = loops;
                if (loops < 0) {
                    gUnpausedLoopVoices = 0;
                    loops = 0;
                }
            }
            s32 state = *(s32*)(v + 0x8);
            if (state == 4)      *(s32*)(v + 0x8) = 3;
            else if (state == 5) *(s32*)(v + 0x8) = 2;
            else if (state == 0) *(s32*)(v + 0x8) = 1;
        }
    } else {
        s32 count = *(s32*)(arg0 + 0x2B0);
        if (count > 0) *(s32*)(arg0 + 0x2B0) = count - 1;
        u8* entry = gSoundTable;
        s32 loops = gUnpausedLoopVoices;
        for (s32 i = 0; i < 0x60; i++, entry += 0x58) {
            if (*(s32*)(entry + 0x0) == -1) continue;
            u8* v = gVoiceSlots + *(s32*)(entry + 0x8) * 0x114;
            if (!((u32)*(s32*)(arg0 + 0x2B0) < *(u32*)(v + 0x110))) continue;
            *(s32*)(v + 0x110) = 0;
            if (*(u8*)(v + 0xFC) != 0 && *(u8*)(v + 0xFD) == 0) {
                loops += 1;
                *(u8*)(v + 0xFD) = 1;
                gUnpausedLoopVoices = loops;
            }
            s32 state = *(s32*)(v + 0x8);
            if (state == 1)      *(s32*)(v + 0x8) = 0;
            else if (state == 2) *(s32*)(v + 0x8) = 5;
            else if (state == 3) *(s32*)(v + 0x8) = 4;
        }
    }
    gAudioBusy = saved;
}

// 0x80203664
// Loads "<name>.dsp" for music stream 'slot' (0/1) into an aligned buffer. With gMusicStreamFromDisc set the file
// is opened through DVDOpen instead. Returns 0 on success, -1 on failure.
s32 MusicLoadAsync(u8* audio, const char* name, s32 slot) {
    char buf[0x80];
    s32 room = 0x7F - (s32)strlen(".dsp");
    strncpy(buf, name, room - 1);
    buf[room - 1] = 0;
    strcat(buf, ".dsp");
    if (*(s32*)(gMusicStreamBlocks + 0xB4) != 0) {
        fn_80203DE8(audio, gMusicStreamBlocks);
    }
    GameLog(1, 2, "SOUNDDEBUG: LoadMusicAsync %s\n", buf);
    GameLog(1, 2, "SOUNDDEBUG: Trying to stream %s\n", buf);
    u8* file = NULL;
    if (gMusicStreamFromDisc != 0) {
        if (slot == 0) {
            if (DVDOpen(buf, gMusicStreamBlocks) == 0) return -1;
        } else if (slot == 1) {
            if (DVDOpen(buf, gMusicStreamBlocks + 0x3C) == 0) return -1;
        } else {
            return -1;
        }
    } else {
        file = (slot != 0) ? audio + 0x20 : audio + 0x1C8;
        FileStream_Open(file + 0x1C, buf, "rb");
        s32 size = FileStream_GetSize(file + 0x1C);
        *(s32*)(file + 0x7C) = size;
        *(s32*)(file + 0x14) = 0;
        *(s32*)(file + 0x10) = 0;
        *(s32*)(file + 0x18) = 0;
        if (size == 0) return -1;
        *(u8*)(file + 0x8) = 1;
    }
    gDspBufferSize = 0x10020;
    u8* mem = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x10020);
    gDspDataRaw[slot] = mem;
    if (mem == NULL) return -1;
    memset(mem, 0, gDspBufferSize);
    u8* aligned = (u8*)(((uintptr_t)gDspDataRaw[slot] + 0x1F) & ~(uintptr_t)0x1F);
    *(u8**)(gMusicStreamBlocks + slot * 4 + 0x94) = aligned;
    ((u8**)gDspDataAligned)[slot] = aligned;
    *(u16*)(gMusicStreamBlocks + 0x78) = 0;
    *(s32*)(gMusicStreamBlocks + 0x7C) = 0;
    if (gMusicStreamFromDisc != 0) {
        *(s32*)(gMusicStreamBlocks + 0x80) = *(s32*)(gMusicStreamBlocks + 0x34);
    } else {
        *(s32*)(gMusicStreamBlocks + 0x80) = *(s32*)(file + 0x7C);
    }
    *(s32*)(gMusicStreamBlocks + 0x84) = 0;
    s32 length = *(s32*)(gMusicStreamBlocks + 0x80);
    if (length > 0x10000) length = 0x10000;
    u32 head = (u32)length & 0xFFFFFFE0u;          // bytes read into the buffer, 32-byte aligned
    u32 rest = 0x10000 - head;
    u8* dst = *(u8**)(gMusicStreamBlocks + slot * 4 + 0x94);
    memset(dst + head, 0, rest);
    DCFlushRange(dst + head, rest);
    if (gMusicStreamFromDisc != 0) {
        if (slot == 1) {
            *(s32*)(gMusicStreamBlocks + 0xB4) = 7;
        }
    } else {
        FileStream_Read(file + 0x1C, *(u8**)(gMusicStreamBlocks + slot * 4 + 0x94), (s32)head);
    }
    return 0;
}

// 0x8020390C
// Opens the DSP file "<prefix><name>.dsp" and (re)allocates the 0x10020-byte stream buffer,
// aligned to 32 bytes, zero-filling the unread tail. Returns 1, or -1 on failure.
s32 MusicLoad(u8* arg0, u8* arg1) {
    char buf[0x80];
    strcpy(buf, (const char*)(lbl_803865F0 + 0x5B8));
    strcat(buf, (const char*)arg1);
    strcat(buf, lbl_805F98E4);
    if (lbl_805FBAA4 != 0 && *(s32*)(gMusicStreamBlocks + 0x174) != 0) {
        fn_80203DE8(arg0, gMusicStreamBlocks + 0xC0);
        while (*(volatile s32*)(gMusicStreamBlocks + 0x174) != 0) {
            WAIT_FOR_INTERRUPT();
        }
    }
    GameLog(1, 2, (const char*)(lbl_803865F0 + 0x5C8), buf);
    GameLog(1, 2, (const char*)(lbl_803865F0 + 0x594), buf);
    if (DVDOpen(buf, gMusicStreamBlocks + 0xC0) == 0) return -1;
    gVoiceStreamBufferSize = 0x10020;
    gVoiceStreamBufferRaw = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x10020u);
    if (gVoiceStreamBufferRaw == NULL) return -1;
    memset(gVoiceStreamBufferRaw, 0, gVoiceStreamBufferSize);
    s32 size = *(s32*)(gMusicStreamBlocks + 0xF4);
    *(s16*)(gMusicStreamBlocks + 0x138) = 0;
    u8* aligned = (u8*)(((uintptr_t)gVoiceStreamBufferRaw + 0x1F) & ~(uintptr_t)0x1F);
    gVoiceStreamBuffer = aligned;
    *(u8**)(gMusicStreamBlocks + 0x154) = aligned;
    *(s32*)(gMusicStreamBlocks + 0x13C) = 0;
    *(s32*)(gMusicStreamBlocks + 0x140) = size;
    *(s32*)(gMusicStreamBlocks + 0x144) = 0;
    s32 chunk = 0x10000;
    if (size <= 0x10000) chunk = size;
    s32 head = chunk & ~0x1F;
    u32 rest = (u32)(0x10000 - head);
    u8* tail = *(u8**)(gMusicStreamBlocks + 0x154) + head;
    memset(tail, 0, rest);
    DCFlushRange(*(u8**)(gMusicStreamBlocks + 0x154) + head, rest);
    *(s32*)(gMusicStreamBlocks + 0x174) = 7;
    return 1;
}

// 0x80209ABC
// Picks a random variant from a sound table (entries of 0x30 bytes), randomizes volume
// and submits it to the audio manager (positional by handle, by object, or global).
s32 PlaySoundAt(u8* arg0, s32 arg1, u8* arg2, s32 arg3) {
    s32 r = PlaySoundAtBody(arg0, arg1, arg2, arg3);
    PortSoundLogPlay(arg0, r);   // PC port: PORT_SOUND_LOG
    return r;
}

// 0x8020AA3C
// Sets listener id's forward vector.
void AudioSetListenerFwd(s32 id, const Vec3* v) {
    f32* dst = (f32*)(gListenerForward + id * 12);
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
}

// 0x8020AA68
// Sets listener id's up vector.
void AudioSetListenerUp(s32 id, const Vec3* v) {
    f32* dst = (f32*)(gListenerUp + id * 12);
    dst[0] = v->x;
    dst[1] = v->y;
    dst[2] = v->z;
}

// 0x8020AA94
// Queues a music track name. When music is enabled and the current fade value is non-negative
// the name is copied; otherwise the fade timers are set first. Returns 1 when the name was taken.
s32 MusicPlay(const char* name, u8 loop, f32 volume) {
    if (name == NULL) return 0;
    if (gMusicLoaded == 0) return Music_StartByName(name, loop);   // r4 is passed on as it came: the stereo flag
    if (gMusicFadeTimeLeft >= lbl_806004F0) {
        strncpy(((char*)gMusicNameBuffer), name, 0x7F);
        ((char*)gMusicNameBuffer)[0x7F] = 0;
    } else {
        if (volume <= lbl_806004F0) return 0;
        gMusicFadeDuration = volume;
        gMusicFadeTimeLeft = volume;
        strncpy(((char*)gMusicNameBuffer), name, 0x7F);
        ((char*)gMusicNameBuffer)[0x7F] = 0;
        gMusicFadeStartLevel = gMusicLevelClamped;
    }
    return 1;
}
}

// 0x8020B05C
extern "C" f32 AudioGetMusicVolume(void) {
    return Audio_GetMasterVolume();
}

extern "C" {
// 0x8020B0AC
// Clamps the volume v to [lbl_806004F0, lbl_806004F4] (NaN passes through, as the original compares do).
// Voice handles tagged 0x0AB (top 12 bits) with index < 0x100 store the volume in their record's
// object (+0x08) and, unless that voice is paused or muted or has no id, forward it to the audio manager.
// Any other handle is forwarded to the audio manager directly.
void SoundSetVolume(s32 id, f32 v) {
    f32 c;
    u32 idx;
    u8* rec;
    u8* obj;
    s32 flags;
    s32 voiceId;

    if (v < lbl_806004F0) {
        c = lbl_806004F0;
    } else if (v > lbl_806004F4) {
        c = lbl_806004F4;
    } else {
        c = v;
    }

    if (((u32)id & 0xFFF00000u) != 0x0AB00000u) {
        SoundVoice_SetVolume(gAudio, id, c);
        return;
    }
    idx = (u32)id & 0xFFFFFu;
    if (idx >= 0x100) return;

    rec = gSoundVoiceRecords + idx * 0x28;
    obj = *(u8**)rec;
    if (obj == NULL) return;
    *(f32*)(obj + 0x8) = c;

    flags = *(s32*)(rec + 0x24);
    if ((flags & 0x2) != 0) return;
    if ((flags & 0x1) != 0) return;

    voiceId = *(s32*)(rec + 0x14);
    if (voiceId == -1) return;
    SoundVoice_SetVolume(gAudio, voiceId, c);
}
}

// 0x8020B154
extern "C" f32 Audio_GetSfxVolume(void) {
    return AudioSfx_GetVolumeScale();
}

extern "C" {
// 0x8020B1E0
// Sets the sound source's volume (+0x18) from its distance to the listener: full inside the
// near radius (+0x15 of the config), fading to zero at the far radius (+0x16).
void VoiceUpdateDistanceVolume(u8* arg0, u8* arg1) {
    f32 pos[3];
    f32 lst[3];
    f32 tgt[3];
    f32 d[3];
    f32 len;
    s32 anim;

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    if (arg1 != NULL) {
        pos[0] = *(f32*)(arg1 + 0x0);
        pos[1] = *(f32*)(arg1 + 0x4);
        pos[2] = *(f32*)(arg1 + 0x8);
    }
    if (CameraObject_GetPosition(lst, arg1) == 0) {
        *(f32*)(arg0 + 0x18) = 0.0f;
        return;
    }
    if (arg1 == NULL) {
        pos[0] = lst[0];
        pos[1] = lst[1];
        pos[2] = lst[2];
    }
    lst[0] = pos[0];
    lst[1] = pos[1];
    lst[2] = pos[2];
    u32 flags = *(u32*)(arg0 + 0x24);
    if (flags & 2) {
        anim = *(s32*)(arg0 + 0x4);
        u8* a = (u8*)EntityHandle_Resolve(&anim, 0);
        if (a != NULL) {
            f32* p = *(f32**)(a + 0x4);
            tgt[0] = p[0];
            tgt[1] = p[1];
            tgt[2] = p[2];
        } else {
            tgt[0] = lst[0];
            tgt[1] = lst[1];
            tgt[2] = lst[2];
        }
    } else if (flags & 1) {
        tgt[0] = *(f32*)(arg0 + 0x8);
        tgt[1] = *(f32*)(arg0 + 0xC);
        tgt[2] = *(f32*)(arg0 + 0x10);
    } else {
        *(f32*)(arg0 + 0x18) = 500.0f * *(f32*)(*(u8**)arg0 + 0x8);
        return;
    }
    d[0] = tgt[0] - lst[0];
    d[1] = tgt[1] - lst[1];
    d[2] = tgt[2] - lst[2];
    f32 lenSq = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    len = 0.0f;
    if (lenSq > 0.0f) {
        len = sqrtf(lenSq);  // original: frsqrte with two Newton steps
    }
    u8* cfg = *(u8**)arg0;
    u8 nearR = *(u8*)(cfg + 0x15);
    u8 farR = *(u8*)(cfg + 0x16);
    f32 nearF = (f32)nearR;
    f32 lenSqR = len * len;
    f32 lo;
    f32 hi;
    if (lenSqR < nearF * nearF) {
        lo = ((nearF - len) / nearF) * 0.5f;
        hi = 1.0f - lo;
    } else if (lenSqR < (f32)farR * (f32)farR) {
        lo = 0.0f;
        hi = 1.0f - ((len - nearF) / (f32)((s32)farR - (s32)nearR));
    } else {
        *(f32*)(arg0 + 0x18) = 0.0f;
        return;
    }
    *(f32*)(arg0 + 0x18) = *(f32*)(cfg + 0x8) * (lo + (hi - lo));
}

// Comparator over two indices into the 0x28-byte voice records at gSoundVoiceRecords: orders by the
// record's flag, then by the float at +0x18; returns -1, 0 or 1.
// 0x8020B548
s32 SoundVoiceRecord_Compare(u8* pa, u8* pb) {
    u8* recA = gSoundVoiceRecords + *(s32*)pa * 0x28;
    u8* recB = gSoundVoiceRecords + *(s32*)pb * 0x28;
    s32 flagA = *(s32*)(recA + 0x0);
    if (flagA != 0 && *(s32*)(recB + 0x0) == 0) {
        return -1;
    }
    if (flagA == 0 && *(s32*)(recB + 0x0) != 0) {
        return 1;
    }
    f32 fa = *(f32*)(recA + 0x18);
    f32 fb = *(f32*)(recB + 0x18);
    if (fa > fb) {
        return -1;
    }
    if (fa < fb) {
        return 1;
    }
    if (recA == recB) {
        return 1;
    }
    return 0;
}
}

// The next four hand the audio system object (gAudio) to an audio routine.
extern "C" void Audio_StopUnprotectedSlots(u8*);
extern "C" void Audio_SetMusicLoops(u8*, s32);
extern "C" void Audio_ClearReverb(u8*, s32);
extern "C" void AudioSystemInit(u8*);
extern u8 lbl_805FBBA0[];

// 0x8020A680
extern "C" void fn_8020A680(void) { Audio_StopUnprotectedSlots(gAudio); }

// 0x8020B068
extern "C" void app_SetMusicLoops(s32 a3) { Audio_SetMusicLoops(gAudio, a3); }

// 0x8020B1D4
extern "C" void Sound_ClearReverb(s32 a3, s32 a4) { Audio_ClearReverb(gAudio, a4); }

// Stores its argument in the cell lbl_805FBBA0 and then runs AudioSystemInit on the audio object.
// 0x80208CF0
extern "C" void fn_80208CF0(s32 a3) {
    *(s32*)lbl_805FBBA0 = a3;
    AudioSystemInit(gAudio);
}

extern "C" void PlaySoundByHash(u8*, u32, s32);

// 0x8020B1C8
extern "C" void AudioPlaySoundByHash(s32 a3, s32 a4, s32 a5) { PlaySoundByHash(gAudio, a4, a5); }

#include "game/node_ref.h"
#include <stdlib.h>
#include "revolution.h"   // MEMAllocator, MEMFreeToAllocator
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer

extern "C" {
void  fn_8025E014(void* data, u8* ctx);                         // 0x8025E014

void  fn_8025D7D0(void* data, u8* ctx);                         // 0x8025D7D0

void  fn_8025F284(void* data, u8* ctx);                         // 0x8025F284

void  fn_8025E7F8(void* data, u8* ctx);                         // 0x8025E7F8

extern u8   gSoundMode;       // 0x805FBA9C (platform/mode, 2 = alternate)

void   FileStream_Close(u8* file);

s32    MusicLoadAsync(u8* audio, const char* name, s32 flag);    // 0x80203664

void   DspVoice_SetupFromHeader(u8* data, u8* voice, s32 flag);           // 0x80203340

void   fn_80202CA8(void);                                      // 0x80202CA8

s32    AXAcquireVoice(s32 priority, void* cb, void* ctx);        // 0x80258024

void   AXRegisterAuxACallback(void* cb, void* p);                         // 0x80258904

void   AXRegisterAuxBCallback(void* cb, void* p);                         // 0x80258968

void   fn_8025B65C(void* p);                                   // 0x8025B65C

void   AXFXReverbHiExpShutdown(void* p);                                   // 0x8025B72C

void   fn_8025C52C(void* p);                                   // 0x8025C52C

void   fn_8025C5FC(void* p);                                   // 0x8025C5FC

void   fn_801FCDB4(void* a, u8* b);                                    // 0x801FCDB4

s32    AXARTInitSound(u8* p, s32 handle, s32 a);                  // 0x80263FEC

s32    AXARTAddSound(u8* p);                                     // 0x80264020

s32    AXARTInitArtPanning(u8* p);                                     // 0x80264508

s32    AXARTInitArtPitch(u8* p);                                     // 0x80264524

s32    AXARTInitArtVolume(u8* p);                                     // 0x80264538

s32    AXARTInitArtAuxAVolume(u8* p);                                     // 0x8026454C

s32    AXARTInitArtAuxBVolume(u8* p);                                     // 0x80264560

s32    AXARTInitArtAuxCVolume(u8* p);                                     // 0x80264574

s32    AXARTAddArticulator(u8* p, u8* q);                              // 0x80264A14

f64    fn_8033F204(f64 x);                                     // 0x8033F204 (natural log)


extern u8   lbl_804FDAA0[];         // 0x804FDAA0

extern u8   lbl_805F98C0;           // 0x805F98C0

extern f32  gMasterVolume;           // 0x805F98C4

extern u32  gMusicLoops;           // 0x805F98E0

extern const char lbl_805F98EC[];   // 0x805F98EC ("rb")

extern f32  lbl_80600320;  // 0x80600320

extern f32  lbl_80600354;  // 0x80600354

extern f32  lbl_80600358;  // 0x80600358

extern f32  lbl_8060035C;  // 0x8060035C

extern f32  lbl_80600388;  // 0x80600388

extern f32  lbl_8060038C;  // 0x8060038C

extern f32  lbl_80600390;  // 0x80600390

extern f32  lbl_80600394;  // 0x80600394

extern f32  lbl_80600398;  // 0x80600398

extern f32  lbl_8060039C;  // 0x8060039C

extern f32  lbl_806003A0;  // 0x806003A0

extern f32  lbl_806003A4;  // 0x806003A4

extern f32  lbl_806003A8;  // 0x806003A8

extern f32  lbl_806003AC;  // 0x806003AC

extern f32  lbl_806003B0;  // 0x806003B0

extern f32  lbl_806003B4;  // 0x806003B4

extern f32  lbl_806003B8;  // 0x806003B8

extern f32  lbl_806003BC;  // 0x806003BC

extern f32  lbl_806003C0;  // 0x806003C0

extern f32  lbl_806003C4;  // 0x806003C4

extern f32  lbl_806003C8;  // 0x806003C8

extern f32  lbl_806003CC;  // 0x806003CC

extern f32  lbl_806003D0;  // 0x806003D0

s32    OSDisableInterrupts(void);                              // 0x802393C4

s32    OSRestoreInterrupts(s32 level);                         // 0x802393EC

s32    DVDGetDriveStatus(void);                                // 0x8025394C

u8*    TimeStamp_SetNow(void* p);                                   // 0x80142500

f32    TimerReset(u8* timer);                                  // 0x80142744

void   FlushDataCache(u8* base, s32 size);                        // 0x80142ED0

s32    FileStream_Seek(u8* p, s32 a, s32 b);                       // 0x8014698C

BOOL   SirLoader_IsRequestDone(u8* obj, u32* handle);

void   fn_802019C4(u8* voice);                                 // 0x802019C4

void   Audio_PollPadConnection(void);                                      // 0x80203220

void   DVDClose(u8* p);

void   fn_80253A48(u8* p, s32 a);                              // 0x80253A48

void   AXFreeVoice(u8* voice);                                 // 0x80257FA8

void   AXSetVoicePriority(u8* voice, u32 a);                          // 0x802581A4

void   AXSetVoiceState(u8* voice, s32 a);                          // 0x8025ACF0

void   fn_8025B390(void);                                      // 0x8025B390

void   fn_8025B398(void);                                      // 0x8025B398

void   MIXReleaseChannel(u8* voice);                                 // 0x80262194

void   MIXMute(u8* voice);                                 // 0x80262320

void   MIXUnMute(u8* voice);                                 // 0x80262344

s32    MIXIsMute(u8* voice);                                 // 0x80262368

void   AXARTServiceSounds(void);                                      // 0x80263FAC

void   AXARTRemoveSound(u8* p);

void   MIXUpdateSettings(void);                                      // 0x802623A8

s32    WPADProbe(s32 chan, u32* out);

s32    WPADControlSpeaker(s32 chan, s32 a, void* cb);

f64    fn_8033F20C(f64 x, f64 y);                              // 0x8033F20C (pow)

extern s32  gInvalidEntityHandle;           // 0x805FB6B8

extern s32  sDiscRetraceFlag;           // 0x805FBA88

extern s32  gSoundLoadSoundId;           // 0x805FBA8C

extern void* gSoundLoadBuffer;          // 0x805FBA90

extern void* gSoundLoadHandle;          // 0x805FBA94 (id from gSirLoader)

extern s32  lbl_805FBA98;           // 0x805FBA98

extern s32  gLastDvdDriveStatus;           // 0x805FBAA0 (last DVD drive status)

extern s32  gDiscErrorActive;           // 0x805FBAB0

extern s32  gDvdDriveNotReady;           // 0x805FBAB4

extern s8   lbl_805FBAC4;           // 0x805FBAC4

extern s32  gWpadSpeakerRetryDelay;           // 0x805FBAC8

extern void* gWpadSpeakerRetryCallback;          // 0x805FBACC

extern s32  gWpadSpeakerRetryCommand;           // 0x805FBAD0

extern s8   lbl_805FBB00;           // 0x805FBB00

extern u8   lbl_805FBB08[];         // 0x805FBB08 (timer)

void   Vec3Fill(u8* vec, f32 v);                              // 0x8008CE28

extern s32  gAudioIdentityTable[];          // 0x8055C578 (256-entry identity table)

extern u8   gListenerPosValid[];          // 0x805FBBB4 (listener-position valid flag per id)

extern u8  gTextureSlots[];

extern s32 gTextureLoadSlot;

extern s32 gNextTextureSlot;

extern s32 gTextureSlotsInUse;

extern u8  gTextureLoadInProgress;

extern u8* gTextureLoadBuffer;

extern u8* lbl_805FB224;

extern const char gIdNameFormat[];

s32   DVDReadAsync(u8* fileInfo, void* addr, s32 len, s32 offset, void* cb, s32 prio);

s32   SoundVoice_UpdatePosition(u8* obj, f32* a, f32* b, f32* c, f32 t);         // 0x802097CC (vcall slot 0x54)

s32   AXARTRemoveArticulator(u8* list, u8* item);                             // 0x80264A24 (unlink item from list)

extern f32 lbl_805F98CC;            // 0x805F98CC

void  MusicStream_OnBlockRead(u8* audio, u8* state);                        // 0x80201AD8

s32   AXSetVoiceSrcType(u8* voice, s32 a);                            // 0x8025AC30

void  AXSetVoiceType(u8* voice, s32 a);                            // 0x8025AD60 (two arguments; r5 is not read)

s32   AXSetVoiceAddr(u8* voice, u16* p);                           // 0x8025B0A4

s32   AXSetVoiceAdpcm(u8* voice, u16* p);                           // 0x8025B19C

s32   AXSetVoiceSrc(u8* voice, u16* p);                           // 0x8025B234

s32   AXSetVoiceAdpcmLoop(u8* voice, u16* p);                           // 0x8025B330

void  MIXInitChannel(u8* voice, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);  // 0x80260AD4 (9th argument on the stack)

extern s32  lbl_805FBAA8;           // 0x805FBAA8

void   AudioStreams_Shutdown(u8* audio);

void   Audio_SetMasterVolumeClamped(u8* audio, f32 v);

void Audio_ReleaseAllSounds(u8* audio);                                      // 0x802000F0
}

extern u8  lbl_805F98B0[];          // 0x805F98B0 (flag byte, set by Audio_ResetState)

extern f32 lbl_805F98D0;            // 0x805F98D0 (last clamped level, see Audio_SetVoiceLevelClamped)

extern u8  gTextureCopyJobActive[];          // 0x805FBA38

extern u8  gTextureCopyJobTexture[];          // 0x805FBA3C

extern u8  gTextureCopyJobSliceCount[];          // 0x805FBA50

extern u8  gTextureCopyJobSlice[];          // 0x805FBA54

extern s32 gTextureCopyJobPixels;            // 0x805FBA58

extern s32 lbl_805FBA5C;            // 0x805FBA5C

extern s32 lbl_805FBA60;            // 0x805FBA60

extern s32 lbl_805FBA64;            // 0x805FBA64

extern s32 lbl_805FBA68;            // 0x805FBA68

extern void* lbl_805FBADC;          // 0x805FBADC (buffer freed by Audio_Teardown)

extern u8  lbl_805FBAB8;            // 0x805FBAB8 (flag byte cleared by Audio_Teardown)

extern u8  gAudioAlarm[];          // 0x8051E600 (object passed to fn_80234418)

extern u8  gWpadSpeakerStates[];          // 0x8051E680 (0x28-byte records)

extern "C" {
// Callee prototypes (C linkage, matching their definitions elsewhere).
void  BufferFree(void* p);                                       // 0x801D4980

void  fn_80234418(void* p);                                      // 0x80234418

void  AXQuit(void);                                         // 0x80257C88 (return value unused)

void  MIXQuit(void);                                         // 0x80260AB0 (return value unused)

void  AXARTQuit(void);                                         // 0x80263F4C (return value unused)

void  EntityHandle_Pack(u8* anim, u8* target);                          // 0x801B72A0

void   fn_802044B8(u8* p, f32 v);                                   // 0x802044B8

extern f32 lbl_805F98D4;            // 0x805F98D4

extern u8 gMoviePlayer[];           // 0x805FB7E8

extern f32 gMusicDuckSavedSfxScale;            // 0x805FBAEC

extern s32 gMusicDuckActive;            // 0x805FBAF8

extern f32 gSfxVolumeScale;               // float scale constant

extern f32 lbl_80600370;               // 32768.0 style scale constant


void  AXFXReverbHiExpInit(u8* p);                                           // 0x8025B4C0

void  fn_8025C36C(u8* p);                                           // 0x8025C36C

void  fn_8025D2E0(u8* p);                                           // 0x8025D2E0

void  fn_8025DC3C(u8* p);                                           // 0x8025DC3C

void  fn_8025E3E4(u8* p);                                           // 0x8025E3E4

void  fn_8025EE54(u8* p);                                           // 0x8025EE54

void   UIEvent_SendToAllScreens(u32 a0);

extern char lbl_803875D0[];          // 0x803875D0 (log strings)

extern u8   lbl_805FBBA8;            // 0x805FBBA8

void Audio_FreeSlotByHandle(u8* self, s32 handle);  // 0x801FF2A8

void MusicStream_RefillSecondHalf(u8* arg0, u8* arg1);  // 0x80201BD4

// Releases a sound-table slot (0x58 bytes) and the voice it points at: clears the voice's back
// reference, drops the animation link at +0x44 and resets the slot to its idle values.
// Inlined at two places in the original audio update.
static void SoundSlotFree(u8* p, u8* voices) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (p == NULL || *(s32*)(p + 0x0) == -1) {
        gAudioBusy = saved;
        return;
    }
    s32 voiceIdx = *(s32*)(p + 0x8);
    if (voiceIdx != -1) {
        *(s32*)(voices + voiceIdx * 0x114 + 0xC) = 0;
    }
    u32 anim = *(u32*)(p + 0x44);
    u8* a = (u8*)EntityHandle_Resolve(&anim, 0);
    if (a != NULL && *(s32*)(a + 0xAC) == *(s32*)(p + 0x0)) {
        *(s32*)(a + 0xAC) = -1;
    }
    *(s32*)(p + 0x0) = -1;
    *(s32*)(p + 0x4) = -1;
    *(s32*)(p + 0x8) = -1;
    *(s32*)(p + 0xC) = 0;
    *(s32*)(p + 0x10) = 0;
    *(s32*)(p + 0x14) = -1;
    *(s32*)(p + 0x44) = gInvalidEntityHandle;
    *(s32*)(p + 0x4C) = 0;
    *(s32*)(p + 0x50) = 0;
    *(s32*)(p + 0x30) = 0;
    *(f32*)(p + 0x34) = 0.0f;
    *(s32*)(p + 0x54) = 0;
    gAudioBusy = saved;
}

// Fills the 0x7D0-entry id table (0x40 bytes each) and resets the table flags.
// arg5 is the caller's r5 (not set in these functions), passed on to SysSprintf.
static void ResetIdTable(s32 arg5) {
    u8* rec = gTextureSlots;
    s32 i = 0;

    gNextTextureSlot = 1;
    gTextureLoadSlot = 1;
    gTextureSlotsInUse = 0;
    gTextureLoadInProgress = 0;
    do {
        *(void**)(rec + 0x0) = IdPoolNext(gSirLoader);
        *(s32*)(rec + 0x4) = 0;
        *(s32*)(rec + 0x38) = 0;
        SysSprintf((char*)(rec + 0x8), gIdNameFormat, arg5);
        i += 1;
        *(s32*)(rec + 0x3C) = 0;
        rec += 0x40;
    } while (i < 0x7D0);
}
}

// Voice slot i of the table (stride 0x114): the voice object pointer at +0xC.
static inline u8* SlotVoice(s32 i) {
    return *(u8**)(gVoiceSlots + i * 0x114 + 0xC);
}

// Frees a voice record: unlinks it from its parent slot, clears the animation back-reference and
// resets every field to "unused" (-1 / 0).
static void ReleaseVoice(u8* v, s32 saved) {
    if (v == NULL || *(s32*)(v + 0x0) == -1) {
        gAudioBusy = saved;
        return;
    }
    s32 parent = *(s32*)(v + 0x8);
    if (parent != -1) {
        *(u8**)(gVoiceSlots + parent * 0x114 + 0xC) = NULL;
    }
    s32 sp8 = *(s32*)(v + 0x44);
    u8* anim = (u8*)EntityHandle_Resolve(&sp8, 0);
    if (anim != NULL && *(s32*)(anim + 0xAC) == *(s32*)(v + 0x0)) {
        *(s32*)(anim + 0xAC) = -1;
    }
    *(s32*)(v + 0x0) = -1;
    *(s32*)(v + 0x4) = -1;
    *(s32*)(v + 0x8) = -1;
    *(s32*)(v + 0xC) = 0;
    *(s32*)(v + 0x10) = 0;
    *(s32*)(v + 0x14) = -1;
    *(s32*)(v + 0x44) = gInvalidEntityHandle;
    *(s32*)(v + 0x4C) = 0;
    *(s32*)(v + 0x50) = 0;
    *(s32*)(v + 0x30) = 0;
    *(f32*)(v + 0x34) = 0.0f;
    *(s32*)(v + 0x54) = 0;
    gAudioBusy = saved;
}

extern "C" {
// Console physical address of a cached pointer (the DSP and the stream code work in these).
static inline u32 PhysAddr(const void* p) {
    intptr_t addr = (intptr_t)p;
    return (u32)addr + 0x80000000u;
}
}

// Finds the slot entry for a 32-bit id: the high half is the slot index (0..0x5F), the low
// half must match the id stored at the start of that entry. Returns NULL for -1 and misses.
static u8* FindSlotEntry(s32 id) {
    s32 idx;
    u8* e;

    if (id == -1) {
        return NULL;
    }
    idx = id >> 16;
    if (idx < 0 || idx >= 0x60) {
        return NULL;
    }
    e = gSoundTable + idx * 0x58;
    if ((u16)id != (u16)*(s32*)e) {
        return NULL;
    }
    return e;
}

extern "C" {
// Scales a sound voice's +0x28 from its +0x24 by f (only for voice types other than 2..7).
static void ScaleVoiceVolume(u8* v, f32 f) {
    if (v == NULL) return;
    s32 t = *(s32*)(v + 0x14);
    s32 ok = 1;
    if (t == 2) ok = 0;
    if ((u32)(t - 6) <= 1u) ok = 0;
    if ((u32)(t - 3) <= 2u) ok = 0;
    if (ok == 0) return;
    *(s32*)(v + 0x28) = (s32)((f32)*(s32*)(v + 0x24) * f);
}
}

extern "C" {
// 0x80109A20
// Resets the voice id table and allocates the 0xC0000-byte block on first use.
void VoiceIdTable_Init(s32 arg5) {
    ResetIdTable(arg5);
    if (gTextureLoadBuffer == NULL) {
        u8* p = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0xC0000);
        lbl_805FB224 = p;
        gTextureLoadBuffer = p;
    }
}

// 0x80109AE0
// Resets the voice id table and frees the block allocated by VoiceIdTable_Init.
void VoiceIdTable_Shutdown(s32 arg5) {
    ResetIdTable(arg5);
    if (gTextureLoadBuffer != NULL) {
        MEMFreeToAllocator(&gSysAllocator, lbl_805FB224);
        gTextureLoadBuffer = NULL;
        lbl_805FB224 = NULL;
    }
}

// 0x801FBE04
// Resets the audio state flags and counters to their idle values.
void Audio_ResetState(void) {
    *(u8*)lbl_805F98B0 = 1;
    *(u8*)gTextureCopyJobActive = 0;
    *(s32*)gTextureCopyJobTexture = 0;
    *(s32*)gTextureCopyJobSliceCount = 0;
    *(s32*)gTextureCopyJobSlice = 0;
    gTextureCopyJobPixels = 0;
    lbl_805FBA5C = 0;
    lbl_805FBA60 = 0;
    lbl_805FBA64 = 0;
    lbl_805FBA68 = 0;
}

// 0x801FCD9C
// Aux bus callback of the delay effect (AX passes the three bus buffers and the effect record).
void AudioFx_DelayAuxCallback(void* data, u8* ctx) {
    if (gSoundMode == 2) {
        fn_8025E014(data, ctx);
        return;
    }
    fn_8025D7D0(data, ctx);
}

// 0x801FCDCC
// Aux bus callback of the chorus effect.
void AudioFx_ChorusAuxCallback(void* data, u8* ctx) {
    if (gSoundMode == 2) {
        fn_8025F284(data, ctx);
        return;
    }
    fn_8025E7F8(data, ctx);
}

// 0x801FD1F0
// Tears down the audio resources, if the object at arg0 is flagged as active.
// The original also has a branch that would call WPADControlSpeaker with a 5 stored into
// gWpadSpeakerStates+0x24, but it tests the constant 0 and is never taken, so it is omitted.
void Audio_Teardown(void* arg0) {
    u8* self = (u8*)arg0;
    s32 prev;

    prev = gAudioBusy;
    gAudioBusy = 1;
    if (*(u8*)(self + 0x2AC) == 0) {
        gAudioBusy = prev;
        return;
    }
    if (lbl_805FBAB8 != 0) {
        fn_80234418(gAudioAlarm);
        lbl_805FBAB8 = 0;
    }
    *(s32*)(gWpadSpeakerStates + 0x24) = 0;
    AXARTQuit();
    MIXQuit();
    AXQuit();
    BufferFree(lbl_805FBADC);
    lbl_805FBADC = NULL;
    MEMFreeToAllocator(&gSysAllocator, gSoundLoadBuffer);
    gSoundLoadBuffer = NULL;
    *(u8*)(self + 0x2AC) = 0;
    gAudioBusy = prev;
}

// 0x801FD2D4
// Loads "<name>.dsp" into an aligned buffer for DSP slot 'flag' (0/1). Returns 0 on success, -1 on failure.
s32 Music_LoadDsp(u8* audio, const char* name, s32 flag) {
    char buf[0x80];
    if (lbl_805F98C0 != 0) return MusicLoadAsync(audio, name, flag);
    s32 room = 0x7F - (s32)strlen(lbl_805F98E4);
    strncpy(buf, name, room - 1);
    buf[room - 1] = 0;
    strcat(buf, lbl_805F98E4);
    u8* v = (flag != 0) ? audio + 0x20 : audio + 0x1C8;
    FileStream_Open(v + 0x1C, buf, lbl_805F98EC);
    s32 size = FileStream_GetSize(v + 0x1C);
    *(s32*)(v + 0x7C) = size;
    if (size == 0) return -1;
    gDspBufferSize = size + 0x20;
    u8* mem = (u8*)MEMAllocFromAllocator(&gSysAllocator, (u32)(size + 0x20));
    gDspDataRaw[flag] = mem;
    if (mem == NULL) return -1;
    memset(mem, 0, gDspBufferSize);
    ((u8**)gDspDataAligned)[flag] = (u8*)(((uintptr_t)gDspDataRaw[flag] + 0x1F) & ~(uintptr_t)0x1F);
    s32 got = FileStream_Read(v + 0x1C, ((u8**)gDspDataAligned)[flag], size);
    FileStream_Close(v + 0x1C);
    return (got != size) ? -1 : 0;
}

// 0x801FD420
// Starts DSP voice 'idx': acquires an AX voice, sets up its parameter blocks (volume from the
// level at gMasterVolume in dB, 'pan' byte at +0x58) and marks the audio slot as playing.
// Returns 1 on success. (The original leaves a stale value in r3 on the early-out paths; 0 here.)
s32 Music_StartDspVoice(u8* audio, s32 idx, s32 pan) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (lbl_805F98C0 != 0 && *(s32*)(gMusicStreamBlocks + 0xB4) != 0) {
        gAudioBusy = saved;
        return 0;
    }
    if (idx == -1) {
        gAudioBusy = saved;
        return 0;
    }
    u8* v = gVoiceSlots + idx * 0x114;
    s32 silent = 0;
    *(u8*)(v + 0xFE) = 0;
    *(u8*)(v + 0x105) = 0;
    *(s32*)(v + 0x100) = 0x1F;
    s32 handle = AXAcquireVoice(0x1F, (void*)fn_80202CA8, v);
    *(s32*)(v + 0x0) = handle;
    if (handle == 0) {
        gAudioBusy = saved;
        return 0;
    }
    *(s32*)(v + 0xC) = 0;
    AXARTInitSound(v + 0x10, *(s32*)(v + 0x0), *(s32*)(((u8**)gDspDataAligned)[idx] + 0x8));
    AXARTInitArtVolume(v + 0x68);
    AXARTAddArticulator(v + 0x10, v + 0x68);
    f32 level = gMasterVolume;
    if (level > -0.0001f && level < 0.0001f) silent = 1;
    f32 db;
    if (silent != 0) {
        db = -1000.0f;
    } else {
        f32 ln2 = (f32)fn_8033F204(2.0);
        f32 ratio = (f32)fn_8033F204(10.0) / ln2;
        f32 ln2b = (f32)fn_8033F204(2.0);
        db = (30.0f * ((f32)fn_8033F204((f64)level) / ln2b)) / ratio;
    }
    s32 att = (s32)(10.0f * db);
    if (att < -0x8000) att = -0x8000;
    else if (att > 0x7FFF) att = 0x7FFF;
    *(s32*)(v + 0x70) = att << 16;
    AXARTInitArtPanning(v + 0x50);
    AXARTAddArticulator(v + 0x10, v + 0x50);
    AXARTInitArtPitch(v + 0x5C);
    AXARTAddArticulator(v + 0x10, v + 0x5C);
    *(s32*)(v + 0x64) = 0x10000;
    *(u8*)(v + 0x58) = (u8)pan;
    AXARTInitArtAuxAVolume(v + 0x88);
    AXARTAddArticulator(v + 0x10, v + 0x88);
    *(s32*)(v + 0x90) = 0xFC400000;
    AXARTInitArtAuxBVolume(v + 0x94);
    AXARTAddArticulator(v + 0x10, v + 0x94);
    *(s32*)(v + 0x9C) = 0xFC400000;
    AXARTInitArtAuxCVolume(v + 0xA0);
    AXARTAddArticulator(v + 0x10, v + 0xA0);
    *(s32*)(v + 0xA8) = 0xFC400000;
    *(u8*)(v + 0xFE) = 1;
    *(u8*)(v + 0x105) = 0;
    AXARTAddSound(v + 0x10);
    if (lbl_805F98C0 != 0) {
        if (idx == 0) {
            *(s32*)(gMusicStreamBlocks + idx * 4 + 0x8C) = *(s32*)(v + 0x0);
            *(u8*)(audio + 0x28) = 1;
        } else if (idx == 1) {
            *(s32*)(gMusicStreamBlocks + idx * 4 + 0x8C) = *(s32*)(v + 0x0);
            *(u8*)(audio + 0x28) = 1;
        }
    } else {
        *(u16*)(((u8**)gDspDataAligned)[idx] + 0xC) = (u16)gMusicLoops;
        DspVoice_SetupFromHeader(((u8**)gDspDataAligned)[idx], *(u8**)(v + 0x0), gMusicLoops != 0);
        *(u8*)(audio + 0x28) = 1;
        *(u8*)(audio + 0x29) = 1;
    }
    *(s32*)(v + 0x4) = 1;
    *(s32*)(v + 0x8) = 0;
    gAudioBusy = saved;
    return 1;
}

// 0x801FD904
// Counts down the timer at +0x2B4; once it reaches zero, sets the done flag at +0x29
// (unless the global flag is set and the state block's value is not 2).
void MusicStream_TickDoneTimer(u8* arg0) {
    if (*(s32*)(arg0 + 0x2B4) > 0) {
        *(s32*)(arg0 + 0x2B4) = *(s32*)(arg0 + 0x2B4) - 1;
    }
    if (*(s32*)(arg0 + 0x2B4) != 0) {
        return;
    }
    if (gMusicStreamFromDisc != 0) {
        if (*(u32*)(gMusicStreamBlocks + 0xB4) != 2) {
            return;
        }
        *(u8*)(arg0 + 0x29) = 1;
    } else {
        *(u8*)(arg0 + 0x29) = 1;
    }
}

// 0x801FE308
// Finds a free voice slot for a new voice of the kind in *(arg0 + 0x14): kind 1 takes the slot
// at which more than 6 free ones were counted, other kinds the first free slot; kind 2 with no
// free slot evicts the first non-type-2 voice. Returns the slot index or -1.
s32 Audio_FindFreeVoiceSlot(u8* arg0) {
    s32 kind = *(s32*)(arg0 + 0x14);
    s32 r3 = -1;
    if (kind == 1) {
        s32 freeCount = 0;
        for (s32 i = 2; i < 96; i++) {
            if (SlotVoice(i) == NULL) {
                freeCount += 1;
                if (freeCount > 6) {
                    r3 = i;
                    break;
                }
            }
        }
    } else {
        for (s32 i = 2; i < 96; i++) {
            if (SlotVoice(i) == NULL) {
                r3 = i;
                break;
            }
        }
    }
    if (r3 == -1 && kind == 2) {
        for (s32 i = 2; i < 96; i++) {
            u8* v = SlotVoice(i);
            if (v == NULL || *(s32*)(v + 0x14) != 2) {
                s32 saved = gAudioBusy;
                u8* victim = SlotVoice(i);
                gAudioBusy = 1;
                ReleaseVoice(victim, saved);
                return i;
            }
        }
    }
    return r3;
}

// 0x801FF21C
// Finds the slot whose +0xC field equals arg1 and stops its handle (Audio_FreeSlotByHandle).
void Audio_StopSlotByOwner(u8* arg0, u8* arg1) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    if (arg1 != NULL) {
        for (i = 0; i < 0x60; i++) {
            u8* e = gSoundTable + i * 0x58;
            if (*(u8**)(e + 0xC) == arg1) {
                Audio_FreeSlotByHandle(arg0, *(s32*)e);
                break;
            }
        }
    }
    gAudioBusy = prev;
}

// 0x801FF2A8
// Frees a sound slot by handle (index in the high half, serial in the low half): detaches the owner handle,
// stops the voice, and resets the slot record.
void Audio_FreeSlotByHandle(u8* self, s32 handle) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (handle == -1) {
        gAudioBusy = saved;
        return;
    }
    u8* ent;
    s32 hi = handle >> 16;
    if (hi < 0 || hi >= 0x60) {
        ent = NULL;
    } else {
        ent = gSoundTable + hi * 0x58;
        if ((s32)(u16)handle == (s32)(u16) * (u32*)ent) {
        } else {
            ent = NULL;
        }
    }
    if (ent == NULL) {
        gAudioBusy = saved;
        return;
    }
    s32 tmp = *(s32*)(ent + 0x44);
    u8* owner = (u8*)EntityHandle_Resolve(&tmp, 0);
    if (owner != NULL && *(s32*)(owner + 0xac) == handle) {
        *(s32*)(owner + 0xac) = -1;
    }
    s32 voice = *(s32*)(ent + 0x8);
    if (voice != -1) {
        *(s32*)(gVoiceSlots + voice * 0x114 + 0x4) = 4;
    } else {
        s32 saved2 = gAudioBusy;
        gAudioBusy = 1;
        if (ent == NULL || *(s32*)(ent + 0x0) == -1) {
            gAudioBusy = saved2;
        } else {
            s32 v2 = *(s32*)(ent + 0x8);
            if (v2 != -1) {
                *(s32*)(gVoiceSlots + v2 * 0x114 + 0xc) = 0;
            }
            s32 tmp2 = *(s32*)(ent + 0x44);
            u8* owner2 = (u8*)EntityHandle_Resolve(&tmp2, 0);
            if (owner2 != NULL && *(s32*)(owner2 + 0xac) == *(s32*)(ent + 0x0)) {
                *(s32*)(owner2 + 0xac) = -1;
            }
            *(s32*)(ent + 0x0) = -1;
            *(s32*)(ent + 0x4) = -1;
            *(s32*)(ent + 0x8) = -1;
            *(s32*)(ent + 0xc) = 0;
            *(s32*)(ent + 0x10) = 0;
            *(s32*)(ent + 0x14) = -1;
            *(s32*)(ent + 0x44) = gInvalidEntityHandle;
            *(s32*)(ent + 0x4c) = 0;
            *(s32*)(ent + 0x50) = 0;
            *(s32*)(ent + 0x30) = 0;
            *(f32*)(ent + 0x34) = 0.0f;
            *(s32*)(ent + 0x54) = 0;
            gAudioBusy = saved2;
        }
    }
    gAudioBusy = saved;
}

// 0x801FF47C
// Stops every active slot (non-zero +0x10) through Audio_FreeSlotByHandle.
void Audio_StopAllSlots(u8* arg0) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    for (i = 0; i < 0x60; i++) {
        u8* e = gSoundTable + i * 0x58;
        if (*(s32*)(e + 0x10) != 0) {
            Audio_FreeSlotByHandle(arg0, *(s32*)e);
        }
    }
    gAudioBusy = prev;
}

// 0x801FF500
// Like Audio_StopAllSlots, but skips slots whose +0x50 flags have bit 0x200 set.
void Audio_StopUnprotectedSlots(u8* arg0) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    for (i = 0; i < 0x60; i++) {
        u8* e = gSoundTable + i * 0x58;
        if (*(s32*)(e + 0x10) != 0 && (*(s32*)(e + 0x50) & 0x200) == 0) {
            Audio_FreeSlotByHandle(arg0, *(s32*)e);
        }
    }
    gAudioBusy = prev;
}

// 0x801FF590
// Releases every sound voice in the sound table whose record zone (signed halfword +0xE) equals
// zone. gAudioBusy is held at 1 while it runs.
void Audio_ReleaseZoneSounds(u8* audio, s32 zone) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    u8* entry = gSoundTable;
    for (s32 i = 0; i < 0x60; i++, entry += 0x58) {
        if (*(s32*)(entry + 0x10) != 0) {
            u8* rec = *(u8**)(entry + 0xC);
            if (rec != NULL && zone == *(s16*)(rec + 0xE)) {
                Audio_FreeSlotByHandle(audio, *(s32*)entry);
            }
        }
    }
    gAudioBusy = saved;
}

// 0x801FF620
// Returns 1 if the slot identified by arg1 exists and its +0x8 value is not -1, else 0.
s32 Audio_IsSlotActive(u8* arg0, s32 arg1) {
    u8* e;

    (void)arg0;
    e = FindSlotEntry(arg1);
    if (e == NULL) {
        return 0;
    }
    return (*(s32*)(e + 0x8) != -1) ? 1 : 0;
}

// 0x801FF6A4
// Stores arg2 as the callback pointer (+0x54) of the slot identified by arg1.
void Audio_SetSlotCallback(u8* arg0, s32 arg1, u8* arg2) {
    u8* e;

    (void)arg0;
    e = FindSlotEntry(arg1);
    if (e != NULL) {
        *(void**)(e + 0x54) = arg2;
    }
}

// 0x801FFC58
// Sets the global volume scale (clamped to 0..1) and rescales the +0x28 volume of every sound voice
// from index 2 (94 voices, two per 0x228 step) from its +0x24 base; keeps gAudioBusy set meanwhile.
void Audio_SetVoiceVolumeScale(f32 v) {
    f32 f = 0.0f;
    if (v >= 0.0f) {
        f = 1.0f;
        if (v <= 1.0f) f = v;
    }
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    gSfxVolumeScale = f;
    u8* p = gVoiceSlots + 0x228;
    for (s32 i = 0; i < 0x2f; i++) {
        ScaleVoiceVolume(*(u8**)(p + 0xc), f);
        ScaleVoiceVolume(*(u8**)(p + 0x120), f);
        p += 0x228;
    }
    gAudioBusy = saved;
}

// 0x801FFDB0
// Sets the master volume fraction (clamped to 0..1): forwards it to fn_802044B8 and, when
// gMusicDuckActive is clear, to Audio_SetVoiceVolumeScale and every sound voice of type 6/7 (scales its +0x28 from
// its +0x24); otherwise just remembers it in gMusicDuckSavedSfxScale.
void Audio_SetMasterVolumeFraction(u8* audio, f32 vol) {
    (void)audio;  // unused by the asm (callers pass the audio manager)
    f32 v = 0.0f;
    if (!(vol < 0.0f)) {
        v = 1.0f;
        if (!(vol > 1.0f)) {
            v = vol;
        }
    }
    fn_802044B8(gMoviePlayer, v);
    if (gMusicDuckActive != 0) {
        gMusicDuckSavedSfxScale = v;
        return;
    }
    Audio_SetVoiceVolumeScale(v);
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    lbl_805F98D4 = v;
    u8* e = gVoiceSlots + 0x228;
    for (s32 i = 0; i < 0x2F; i++) {
        u8* a = *(u8**)(e + 0xC);
        if (a != NULL && (u32)(*(s32*)(a + 0x14) - 6) <= 1u) {
            *(s32*)(a + 0x28) = (s32)((f32)*(s32*)(a + 0x24) * v);
        }
        u8* b = *(u8**)(e + 0x120);
        if (b != NULL && (u32)(*(s32*)(b + 0x14) - 6) <= 1u) {
            *(s32*)(b + 0x28) = (s32)((f32)*(s32*)(b + 0x24) * v);
        }
        e += 0x228;
    }
    gAudioBusy = saved;
}

// 0x801FFF24
// Clamps arg farg0 to [lbl_80600354, lbl_80600358], stores it in lbl_805F98D0, and rescales
// the level of the 0x2F pairs of records in gVoiceSlots (type-2 entries at +0x24 -> +0x28).
void Audio_SetVoiceLevelClamped(u8* arg0, f32 farg0) {
    f32 v;
    s32 prev;
    u8* p;
    s32 i;

    (void)arg0;
    if (farg0 < lbl_80600354) {
        v = lbl_80600354;
    } else if (farg0 > lbl_80600358) {
        v = lbl_80600358;
    } else {
        v = farg0;
    }
    prev = gAudioBusy;
    gAudioBusy = 1;
    lbl_805F98D0 = v;
    p = gVoiceSlots + 0x228;
    for (i = 0; i < 0x2F; i++) {
        u8* a = *(u8**)(p + 0xC);
        u8* b;
        if (a != NULL && *(s32*)(a + 0x14) == 2) {
            *(s32*)(a + 0x28) = (s32)((f32)*(s32*)(a + 0x24) * v);
        }
        b = *(u8**)(p + 0x120);
        if (b != NULL && *(s32*)(b + 0x14) == 2) {
            *(s32*)(b + 0x28) = (s32)((f32)*(s32*)(b + 0x24) * v);
        }
        p += 0x228;
    }
    gAudioBusy = prev;
}

// Clamps farg0 to [lbl_80600354, lbl_80600358], then stores it as a 15-bit fixed value at
// +0x24 on the matching voice record (entry with first word == arg1, found within 0x5E
// records of gVoiceSlots+0x228), and rescales it into +0x28. audio is unused (r3).
// 0x8020001C
void SoundVoice_SetVolume(u8* audio, s32 arg1, f32 farg0) {
    f32 clamped;
    s32 saved;
    u8* var_r3;
    s32 ctr;
    (void)audio;

    if (farg0 < lbl_80600354) {
        clamped = lbl_80600354;
    } else if (farg0 > lbl_80600358) {
        clamped = lbl_80600358;
    } else {
        clamped = farg0;
    }

    saved = gAudioBusy;
    gAudioBusy = 1;
    var_r3 = gVoiceSlots + 0x228;
    ctr = 0x5E;
    do {
        if (var_r3 != NULL && *(u8**)(var_r3 + 0xC) != NULL && *(s32*)(*(u8**)(var_r3 + 0xC)) == arg1) {
            u8* rec = *(u8**)(var_r3 + 0xC);
            *(s32*)(rec + 0x24) = (s32)(lbl_80600370 * clamped);
            *(s32*)(rec + 0x28) = (s32)((f32)*(s32*)(rec + 0x24) * gSfxVolumeScale);
            break;
        }
        var_r3 += 0x114;
        ctr -= 1;
    } while (ctr != 0);
    gAudioBusy = saved;
}

// 0x80200494
// Sets a sound voice's volume ramp (voice slot index at +8): stores the target params, the
// delta from the old value, and a 0..23 step derived from where `pos` falls in the range at
// +0x3C..+0x40 (only in its upper half).
void SoundVoice_SetVolumeRamp(u8* obj, f32 a, f32 b, f32 c, f32 d) {
    u8* voice = gVoiceSlots + (*(u32*)(obj + 0x8) * 0x114);
    f32 old = *(f32*)(voice + 0x34);
    s32 level = OSDisableInterrupts();
    *(f32*)(voice + 0x2C) = a;
    *(f32*)(voice + 0x30) = b;
    u32 step = 0;
    *(f32*)(voice + 0x34) = d;
    *(f32*)(voice + 0x38) = old - d;
    *(s32*)(voice + 0x3C) = 1;
    f32 lo = *(f32*)(obj + 0x3C);
    f32 hi = *(f32*)(obj + 0x40);
    f32 rel = c - lo;
    f32 range = hi - lo;
    f32 mid = (f32)((f64)lo + 0.5 * (f64)range);
    if (range > 0.0f && rel > mid) {
        step = FloatToU32(23.0f * ((rel - mid) / range));
        if (step > 0x17u) step = 0x17;
    }
    *(u32*)(voice + 0x80) = step;
    *(s32*)(voice + 0x84) = 1;
    OSRestoreInterrupts(level);
}

// 0x80200920
// Loads reverb preset 'a' (1..12; 0 = leave as is) into the effect block for slot 'idx' and then
// enables (a != 0, with callback fn_801FCDB4) or clears the effect.
void Audio_SetReverbPreset(void* p, s32 a, s32 idx) {
    u8* r;
    u8 mode = gSoundMode;
    u8* base = lbl_804FDAA0 + 0x20000;
    if (mode == 2) r = (idx == 0) ? base + 0x210 : base + 0x4A0;
    else           r = (idx == 0) ? base + 0x728 : base + 0x968;
    switch ((u32)a) {
    case 1:
        *(s32*)(r + 0x110) = 5;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_8060038C;
        *(s32*)(r + 0x11C) = 0;
        *(f32*)(r + 0x120) = lbl_8060035C;
        *(f32*)(r + 0x124) = lbl_80600320;
        *(f32*)(r + 0x128) = lbl_80600320;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_80600354;
        *(f32*)(r + 0x134) = lbl_80600320;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 2:
        *(s32*)(r + 0x110) = 7;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_80600388;
        *(s32*)(r + 0x11C) = 0;
        *(f32*)(r + 0x120) = lbl_80600394;
        *(f32*)(r + 0x124) = lbl_80600320;
        *(f32*)(r + 0x128) = lbl_80600398;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_8060039C;
        *(f32*)(r + 0x134) = lbl_80600320;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 3:
        *(s32*)(r + 0x110) = 0;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_80600354;
        *(s32*)(r + 0x11C) = 1;
        *(f32*)(r + 0x120) = lbl_80600320;
        *(f32*)(r + 0x124) = lbl_80600320;
        *(f32*)(r + 0x128) = lbl_806003A0;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003A4;
        *(f32*)(r + 0x134) = lbl_806003A8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 4:
        *(s32*)(r + 0x110) = 6;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_8060038C;
        *(s32*)(r + 0x11C) = 1;
        *(f32*)(r + 0x120) = lbl_80600394;
        *(f32*)(r + 0x124) = lbl_80600320;
        *(f32*)(r + 0x128) = lbl_806003AC;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003B0;
        *(f32*)(r + 0x134) = lbl_806003A8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 5:
        *(s32*)(r + 0x110) = 4;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_806003B4;
        *(s32*)(r + 0x11C) = 2;
        *(f32*)(r + 0x120) = lbl_80600320;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_8060039C;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003A8;
        *(f32*)(r + 0x134) = lbl_806003A8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 6:
        *(s32*)(r + 0x110) = 5;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_806003BC;
        *(s32*)(r + 0x11C) = 2;
        *(f32*)(r + 0x120) = lbl_80600358;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_8060039C;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003A8;
        *(f32*)(r + 0x134) = lbl_806003A8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 7:
        *(s32*)(r + 0x110) = 7;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_8060038C;
        *(s32*)(r + 0x11C) = 3;
        *(f32*)(r + 0x120) = lbl_8060035C;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_8060039C;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003B0;
        *(f32*)(r + 0x134) = lbl_806003C0;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 8:
        *(s32*)(r + 0x110) = 3;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_806003BC;
        *(s32*)(r + 0x11C) = 3;
        *(f32*)(r + 0x120) = lbl_806003C4;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_8060039C;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003A8;
        *(f32*)(r + 0x134) = lbl_806003C8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 9:
        *(s32*)(r + 0x110) = 4;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_806003B4;
        *(s32*)(r + 0x11C) = 4;
        *(f32*)(r + 0x120) = lbl_806003C4;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_8060039C;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003C0;
        *(f32*)(r + 0x134) = lbl_806003C8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 10:
        *(s32*)(r + 0x110) = 6;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_806003BC;
        *(s32*)(r + 0x11C) = 4;
        *(f32*)(r + 0x120) = lbl_80600394;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_806003A8;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003A8;
        *(f32*)(r + 0x134) = lbl_806003C8;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 11:
        *(s32*)(r + 0x110) = 7;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_80600388;
        *(s32*)(r + 0x11C) = 5;
        *(f32*)(r + 0x120) = lbl_806003CC;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_80600398;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_80600320;
        *(f32*)(r + 0x134) = lbl_80600320;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    case 12:
        *(s32*)(r + 0x110) = 7;
        *(f32*)(r + 0x114) = lbl_80600388;
        *(f32*)(r + 0x118) = lbl_80600388;
        *(s32*)(r + 0x11C) = 5;
        *(f32*)(r + 0x120) = lbl_806003D0;
        *(f32*)(r + 0x124) = lbl_806003B8;
        *(f32*)(r + 0x128) = lbl_806003A8;
        *(f32*)(r + 0x12C) = lbl_80600390;
        *(f32*)(r + 0x130) = lbl_806003C0;
        *(f32*)(r + 0x134) = lbl_80600320;
        *(s32*)(r + 0x138) = 0;
        *(s32*)(r + 0x13C) = 0;
        *(f32*)(r + 0x140) = lbl_80600358;
        *(f32*)(r + 0x144) = lbl_80600354;
        break;
    default:
        break;
    }
    if (a != 0) {
        if (mode == 2) fn_8025C52C(r);
        else           fn_8025B65C(r);
        if (idx == 0) AXRegisterAuxACallback((void*)fn_801FCDB4, r);
        else          AXRegisterAuxBCallback((void*)fn_801FCDB4, r);
    } else {
        if (mode == 2) fn_8025C5FC(r);
        else           AXFXReverbHiExpShutdown(r);
        if (idx == 0) AXRegisterAuxACallback(NULL, NULL);
        else          AXRegisterAuxBCallback(NULL, NULL);
    }
}

// 0x8020151C
// Per-frame update of one voice: derives the two fixed-point dB gains (+0xC0, +0x70 of its slot)
// from the pan/volume fields, fades the voice out and frees its list entries once quiet.
// Returns 1 when the voice is finished.
s32 Audio_UpdateVoiceGains(u8* arg0) {
    f32 sp10, spC, sp8;
    if (arg0 == NULL) return 0;
    if (*(s32*)(arg0 + 0x8) == -1) return 1;

    sp8 = *(f32*)(arg0 + 0x38);
    sp10 = 0.5f;
    spC = 0.5f;
    s32 r31 = SoundVoice_UpdatePosition(arg0, &sp10, &spC, &sp8, *(f32*)(arg0 + 0x38));
    u8* slot = gVoiceSlots + *(s32*)(arg0 + 0x8) * 0x114;
    if (*(u8*)(slot + 0xFC) != 0) {
        f32 f30 = (f32)fn_8033F20C(10.0, (f64)(((f32)(*(s32*)(slot + 0x70) >> 16) / 10.0f) / 30.0f));
        if (f30 > -0.0001f && f30 < 0.0001f) f30 = 0.0f;
        f32 f1 = (f32)fn_8033F20C(10.0, (f64)(((f32)(*(s32*)(slot + 0x4C) >> 16) / 10.0f) / 30.0f));
        if (f1 > -0.0001f && f1 < 0.0001f) f1 = 0.0f;
        f32 f28 = f30 * f1;
        if (*(u8*)(slot + 0x105) != 0) {
            f32 f31 = f28 * lbl_805F98CC;
            f32 db;
            if (f31 > -0.0001f && f31 < 0.0001f) {
                db = -1000.0f;
            } else {
                f32 ln2 = (f32)fn_8033F204(2.0);
                f32 q = (f32)fn_8033F204(10.0) / ln2;
                f32 ln2b = (f32)fn_8033F204(2.0);
                db = (30.0f * ((f32)fn_8033F204((f64)f31) / ln2b)) / q;
            }
            s32 g = (s32)(10.0f * db);
            if (g < -0x8000) g = -0x8000;
            else if (g > 0x7FFF) g = 0x7FFF;
            *(s32*)(slot + 0xC0) = g << 16;
            if (f28 < 0.1f) {
                s32 saved = gAudioBusy;
                gAudioBusy = 1;
                AXARTRemoveArticulator(slot + 0x10, slot + 0xB8);
                AXARTRemoveArticulator(slot + 0x10, slot + 0xAC);
                *(u8*)(slot + 0xFC) = 0;
                if (*(u8*)(slot + 0xFD) != 0) {
                    s32 n = gUnpausedLoopVoices - 1;
                    gUnpausedLoopVoices = n;
                    if (n < 0) gUnpausedLoopVoices = 0;
                    *(u8*)(slot + 0xFD) = 0;
                }
                gAudioBusy = saved;
            } else if (*(u8*)(slot + 0xFD) == 0) {
                *(u8*)(slot + 0xFD) = 1;
                gUnpausedLoopVoices += 1;
            }
        }
    }
    *(u8*)(slot + 0x105) = (u8)(*(u8*)(slot + 0x105) + 1);
    if (r31 == 1) return 1;

    f32 s = sp8;
    *(f32*)(arg0 + 0x38) = s;
    *(s32*)(gVoiceSlots + *(s32*)(arg0 + 0x8) * 0x114 + 0x64) = (s32)(1200.0f * (10.0f * (s - 1.0f))) << 16;
    f32 vol = (f32)*(s32*)(arg0 + 0x28);
    f32 f28 = vol / 32768.0f;
    *(f32*)(arg0 + 0x2C) = vol;
    if (!(*(s32*)(arg0 + 0x50) & 0x200)) {
        s32 kind = *(s32*)(arg0 + 0x14);
        if (kind != 3 && kind != 4 && kind != 5 && f28 < 0.01f) return 1;
    }
    f32 db;
    if (f28 > -0.0001f && f28 < 0.0001f) {
        db = -1000.0f;
    } else {
        f32 ln2 = (f32)fn_8033F204(2.0);
        f32 q = (f32)fn_8033F204(10.0) / ln2;
        f32 ln2b = (f32)fn_8033F204(2.0);
        db = (30.0f * ((f32)fn_8033F204((f64)f28) / ln2b)) / q;
    }
    s32 g = (s32)(10.0f * db);
    if (g < -0x8000) g = -0x8000;
    else if (g > 0x7FFF) g = 0x7FFF;
    *(s32*)(gVoiceSlots + *(s32*)(arg0 + 0x8) * 0x114 + 0x70) = g << 16;
    return 0;
}

// 0x80201A94
// DVD read callback: which of the two music stream blocks was the file info embedded in?
// Calls MusicStream_OnBlockRead for that block; ignores any other file.
void MusicStream_ReadCallbackA(s32 result, u8* fileInfo) {
    u8* base = gMusicStreamBlocks;
    if (fileInfo == base + 0x3C) {
        MusicStream_OnBlockRead(gAudio, base);
    } else if (fileInfo == base + 0xFC) {
        MusicStream_OnBlockRead(gAudio, base + 0xC0);
    }
}

// 0x80201B94
// DVD read callback (second variant): the file info is the stream block itself.
void MusicStream_ReadCallbackB(s32 result, u8* fileInfo) {
    u8* base = gMusicStreamBlocks;
    if (fileInfo == base) {
        MusicStream_RefillSecondHalf(gAudio, base);
    } else if (fileInfo == base + 0xC0) {
        MusicStream_RefillSecondHalf(gAudio, base + 0xC0);
    }
}

// 0x80201BD4
// Refills the second half of the audio stream buffer: zero-pads past the data that was read,
// starts the DVD read (or the synchronous read when no disc is attached), updates the
// remaining/offset counters and, at the very start, primes the loop info for the voice.
void MusicStream_RefillSecondHalf(u8* arg0, u8* arg1) {
    u16 loop[3];
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (*(u8**)(arg1 + 0x94) == NULL ||
        (*(u8**)(arg1 + 0x98) == NULL && *(s32*)(arg1 + 0xA0) == 2)) {
        *(s32*)(arg1 + 0xB8) = 0;
        gAudioBusy = saved;
        return;
    }
    if (*(s32*)(arg1 + 0xA0) == 2) {
        s32 remain = *(s32*)(arg1 + 0x80);
        u8* dst = *(u8**)(arg1 + 0x98) + *(s32*)(arg1 + 0xA4);
        s32 n = 0x8000;
        if (remain <= 0x8000) n = remain;
        s32 len = n & ~0x1F;
        u32 pad = 0x8000 - len;
        u8* padPtr = dst + len;
        memset(padPtr, 0, pad);
        DCFlushRange(padPtr, pad);
        if (gMusicStreamFromDisc != 0) {
            DVDReadAsync(arg1 + 0x3C, dst, len, *(s32*)(arg1 + 0x84), (void*)MusicStream_ReadCallbackA, 2);
        } else {
            FileStream_Read(arg0 + 0x1E4, dst, len);
            DCFlushRange(dst, (u32)len);
            // Both tests are address-of-member checks in the original and fold to constants.
            if ((gMusicStreamBlocks + 0x3C) == NULL) {
                MusicStream_OnBlockRead(gAudio, gMusicStreamBlocks);
            } else if ((gMusicStreamBlocks + 0xFC) == NULL) {
                MusicStream_OnBlockRead(gAudio, gMusicStreamBlocks + 0xC0);
            }
        }
        *(s32*)(arg1 + 0x80) -= len;
        *(s32*)(arg1 + 0x84) += len;
    }
    if (*(s32*)(arg1 + 0xA4) == 0 && *(u8**)(arg1 + 0x8C) != NULL) {
        loop[0] = **(u8**)(arg1 + 0x94);
        loop[1] = 0;
        loop[2] = 0;
        AXSetVoiceAdpcmLoop(*(u8**)(arg1 + 0x8C), loop);
    }
    if (*(s32*)(arg1 + 0xA0) == 1) {
        MusicStream_OnBlockRead(gAudio, arg1);
    }
    gAudioBusy = saved;
}

// 0x80201D9C
// Refills the next block of a DSP stream buffer: zero-fills the unread tail (up to 0x8000
// bytes), reads the next chunk (async from disc or through the file layer) and advances the
// stream bookkeeping.
void MusicStream_RefillNextBlock(u8* arg0, u8* arg1) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (arg1 == NULL) {
        gAudioBusy = saved;
        return;
    }
    u8* base = *(u8**)(arg1 + 0x94);
    if (base == NULL) {
        *(s32*)(arg1 + 0xB8) = 0;
        gAudioBusy = saved;
        return;
    }
    s32 remain = *(s32*)(arg1 + 0x80);
    u8* buf = base + *(s32*)(arg1 + 0xA4);
    *(s32*)(arg1 + 0xBC) = 0;
    *(s32*)(arg1 + 0xB8) = 1;
    s32 chunk = 0x8000;
    if (remain <= 0x8000) chunk = remain;
    chunk &= ~0x1F;
    u32 rest = (u32)(0x8000 - chunk);
    u8* tail = buf + chunk;
    memset(tail, 0, rest);
    DCFlushRange(tail, rest);
    if (gMusicStreamFromDisc != 0) {
        DVDReadAsync(arg1, buf, chunk, *(s32*)(arg1 + 0x84), (void*)MusicStream_ReadCallbackB, 2);
    } else {
        FileStream_Read(arg0 + 0x3C, buf, chunk);
        DCFlushRange(buf, (u32)chunk);
        u8* st = gMusicStreamBlocks;
        if (st == NULL) {
            MusicStream_RefillSecondHalf(gAudio, st);
        } else {
            st += 0xC0;
            if (st == NULL) MusicStream_RefillSecondHalf(gAudio, st);
        }
    }
    if (*(s32*)(arg1 + 0xA0) == 1) {
        *(s32*)(arg1 + 0x80) = *(s32*)(arg1 + 0x80) - chunk;
        *(s32*)(arg1 + 0x84) = *(s32*)(arg1 + 0x84) + chunk;
    }
    if (((*(s32*)(arg1 + 0x80) - chunk) & ~0x1F) == 0) {
        if (chunk != 0) {
            // physical (uncached-to-physical) address of the end of the chunk
            *(u8**)(arg1 + 0x88) = (u8*)((uintptr_t)(buf + chunk) + 0x80000000u);
        }
        *(s32*)(arg1 + 0x7C) = *(s32*)(arg1 + 0x7C) + 1;
    }
    gAudioBusy = saved;
}

// 0x80201F38
// Per-frame audio update (runs as a callback with interrupts off): tracks the DVD drive status,
// steps the two music-stream state machines (buffer refill, loop wrap, stop), retires finished
// sound-table slots, steps the 0x60 voices (start, stop, free) and refreshes per-voice volume.
void Audio_FrameCallback(void) {
    u8* base = lbl_804FDAA0 + 0x20000;                 // 0x8051DAA0
    u8* voices = gVoiceSlots;
    s32 irq = OSDisableInterrupts();
    if (gAudioBusy != 0) {
        OSRestoreInterrupts(irq);
        return;
    }
    if (lbl_805FBB00 == 0) {
        TimeStamp_SetNow(lbl_805FBB08);
        lbl_805FBB00 = 1;
    }
    fn_8025B398();
    fn_8025B390();
    TimerReset(lbl_805FBB08);
    if (lbl_805FBAC4 != 0) {
        if (WPADProbe(0, NULL) == 0) {
            lbl_805FBAC4 = 0;
            Audio_PollPadConnection();
        }
    }
    if (gWpadSpeakerRetryDelay > 0) {
        gWpadSpeakerRetryDelay--;
    } else if (gWpadSpeakerRetryCallback != NULL) {
        WPADControlSpeaker(0, gWpadSpeakerRetryCommand, gWpadSpeakerRetryCallback);
        gWpadSpeakerRetryCallback = NULL;
    }

    // Drive status: 0..2 are the "ready" states (jump table), everything else counts as paused.
    gLastDvdDriveStatus = DVDGetDriveStatus();
    s32 driveBusy = (gLastDvdDriveStatus >= 0 && gLastDvdDriveStatus <= 2) ? 0 : 1;
    gDvdDriveNotReady = driveBusy;
    gDiscErrorActive = driveBusy;

    // The two music streams.
    for (s32 i = 0; i < 2; i++) {
        u8* s = gMusicStreamBlocks + i * 0xC0;
        u32 state = *(u32*)(s + 0xB4);
        if (state > 8) continue;
        switch (state) {
        case 0:
        case 1:
            break;
        case 7:
            if (*(s32*)(s + 0xB8) != 0) break;
            if (gDvdDriveNotReady != 0) break;
            *(s32*)(s + 0x80) = *(s32*)(s + 0x34);
            *(s32*)(s + 0x84) = 0;
            *(s32*)(s + 0xA4) = 0;
            *(s32*)(s + 0xBC) = 0;
            MusicStream_RefillNextBlock(gAudio, s);
            *(s32*)(s + 0xB4) = 8;
            break;
        case 8:
            if (gDvdDriveNotReady != 0) {
                *(s32*)(s + 0xB4) = 7;
                break;
            }
            if (*(s32*)(s + 0xB8) != 0) break;
            if (*(s32*)(s + 0xBC) == 0) break;
            *(s32*)(s + 0xB4) = 0;
            if (*(s32*)(s + 0x9C) != 0) break;
            Music_StartDspVoice(gAudio, 0, 0);
            Music_StartDspVoice(gAudio, 1, 0x7F);
            break;
        case 2: {
            // Playing: work out the DSP read position and refill / wrap the ring buffer.
            u8* voice = *(u8**)(s + 0x8C);
            u32 pos = ((u32)*(u16*)(voice + 0xA2) << 16) | *(u16*)(voice + 0xA4);
            *(u32*)(s + 0xB0) = pos;
            u32 fmt = *(u16*)(s + 0x78);
            if (fmt == 0xA) {
                *(u32*)(s + 0xB0) = *(u32*)(s + 0xB0) << 1;
            } else if (fmt == 0) {
                *(u32*)(s + 0xB0) = *(u32*)(s + 0xB0) >> 1;
            }
            u32 cur = *(u32*)(s + 0xB0);
            bool hitEnd = false;
            if (*(s32*)(s + 0x7C) != 0) {
                u32 prev = *(u32*)(s + 0xAC);
                u32 mark = *(u32*)(s + 0x88);
                if (cur < prev) {
                    hitEnd = (prev < mark) || (mark <= cur);
                } else {
                    hitEnd = (prev < cur) && (prev < mark) && (mark <= cur);
                }
            }
            if (hitEnd) {
                // The stream reached its end mark: stop it.
                if (gMusicLoops != 0 && *(s32*)(s + 0x9C) == 0) {
                    if (*(s32*)(s + 0xB8) != 0) {
                        fn_80253A48(s, 0);
                        fn_80253A48(s + 0x3C, 0);
                    }
                    *(s32*)(s + 0xB4) = 5;
                    *(u8*)(gAudio + 0x29) = 0;
                    if (gMusicStreamFromDisc != 0) {
                        *(s32*)(s + 0x80) = *(s32*)(s + 0x34);
                    } else {
                        *(s32*)(s + 0x80) = *(s32*)(gAudio + 0x9C);
                        FileStream_Seek(gAudio + 0x3C, 0, 0);
                        FileStream_Seek(gAudio + 0x1E4, 0, 0);
                    }
                    *(s32*)(s + 0x7C) = 0;
                    *(s32*)(s + 0x84) = 0;
                } else {
                    fn_80203DE8(gAudio, s);
                }
                u8* v0 = *(u8**)(s + 0x8C);
                if (v0 != NULL) AXSetVoiceState(v0, 0);
                u8* v1 = *(u8**)(s + 0x90);
                if (v1 != NULL) AXSetVoiceState(v1, 0);
                break;
            }
            u32 prev = *(u32*)(s + 0xAC);
            if (cur < prev) {
                // Play position wrapped around the ring buffer: refill the half just played.
                if (*(s32*)(s + 0xB8) != 0) break;
                if (gDvdDriveNotReady != 0) break;
                *(s32*)(s + 0xA4) = 0x8000;
                MusicStream_RefillNextBlock(gAudio, s);
                *(u32*)(s + 0xAC) = *(u32*)(s + 0xB0);
            } else {
                u32 half = *(u32*)(s + 0xA8);
                if (prev < half && cur >= half) {
                    // Crossed the half-way mark: refill the first half.
                    if (*(s32*)(s + 0xB8) != 0) break;
                    if (gDvdDriveNotReady != 0) break;
                    *(s32*)(s + 0xA4) = 0;
                    MusicStream_RefillNextBlock(gAudio, s);
                    *(u32*)(s + 0xAC) = *(u32*)(s + 0xB0);
                } else {
                    *(u32*)(s + 0xAC) = cur;
                }
            }
            break;
        }
        case 5:
            if (*(s32*)(s + 0xB8) != 0) break;
            if (gDvdDriveNotReady != 0) break;
            if (DVDGetDriveStatus() != 0) break;
            memset(*(u8**)(s + 0x94), 0, 0x10000);
            memset(*(u8**)(s + 0x98), 0, 0x10000);
            DCFlushRange(*(u8**)(s + 0x94), 0x10000);
            DCFlushRange(*(u8**)(s + 0x98), 0x10000);
            *(s32*)(s + 0x84) = 0;
            *(s32*)(s + 0xA4) = 0;
            *(s32*)(s + 0xBC) = 0;
            MusicStream_RefillNextBlock(gAudio, s);
            *(s32*)(s + 0xB4) = 6;
            break;
        case 6: {
            if (gDvdDriveNotReady != 0) {
                *(s32*)(s + 0xB4) = 5;
                break;
            }
            if (*(s32*)(s + 0xB8) != 0) break;
            if (*(s32*)(s + 0xBC) == 0) break;
            *(u32*)(s + 0xAC) = *(u32*)(s + 0xA8);
            // Point both DSP voices at the two stream buffers and restart them.
            for (s32 ch = 0; ch < 2; ch++) {
                u8* buf = *(u8**)(s + 0x94 + ch * 4);
                u8* voice = *(u8**)(s + 0x8C + ch * 4);
                uintptr_t bufPtr = (uintptr_t)buf;
                u32 addr = *(u32*)(buf + 0x18) + (((u32)bufPtr + 0x80000000u) << 1) + 0xC0;
                *(u16*)(voice + 0xA2) = (u16)(addr >> 16);
                *(u16*)(voice + 0xA4) = (u16)addr;
                *(u32*)(voice + 0x1C) |= 0x400;
            }
            AXSetVoiceState(*(u8**)(s + 0x8C), 1);
            AXSetVoiceState(*(u8**)(s + 0x90), 1);
            *(u8*)(gAudio + 0x29) = 1;
            *(s32*)(s + 0xB4) = 2;
            break;
        }
        case 3: {
            u8* v0 = *(u8**)(s + 0x8C);
            if (v0 != NULL) MIXReleaseChannel(v0);
            u8* v1 = *(u8**)(s + 0x90);
            if (v1 != NULL) MIXReleaseChannel(v1);
            *(s32*)(s + 0xB4) = 4;
            break;
        }
        case 4:
            if (*(s32*)(s + 0xB8) != 0 && gDvdDriveNotReady == 0) break;
            if (gMusicStreamFromDisc != 0) {
                DVDClose(s);
                DVDClose(s + 0x3C);
            } else {
                FileStream_Close(gAudio + 0x3C);
                FileStream_Close(gAudio + 0x1E4);
            }
            *(s32*)(s + 0xB4) = 0;
            break;
        }
    }

    // Pending sound request: when the queued id changes, hand the new request to the mixer.
    uintptr_t nextId = (uintptr_t)IdPoolNext(gSirLoader);
    uintptr_t curId = (uintptr_t)gSoundLoadHandle;
    if (curId != nextId) {
        u32 handle = (u32)curId;
        if (SirLoader_IsRequestDone(gSirLoader, &handle) != 0) {
            *(void**)(*(u8**)(base + 0x0) + 0x4) = gSoundLoadBuffer;
            s32 want = gSoundLoadSoundId;
            if (want != 0) {
                s32 saved = gAudioBusy;
                gAudioBusy = 1;
                for (s32 i = 0; i < 0x60; i++) {
                    u8* slot = gSoundTable + i * 0x58;
                    if (*(s32*)(slot + 0xC) == want) {
                        Audio_FreeSlotByHandle(gAudio, *(s32*)slot);
                        gAudioBusy = saved;
                        goto requestDone;
                    }
                }
                gAudioBusy = saved;
            }
        requestDone:
            gSoundLoadSoundId = *(s32*)(base + 0x0);
            Audio_StartSound(gAudio, base, lbl_805FBA98);
            gSoundLoadHandle = IdPoolNext(gSirLoader);
        }
    }

    // Sound-table slots: free the ones whose voice is gone, step the ones with a voice.
    for (s32 i = 0; i < 0x60; i++) {
        u8* slot = gSoundTable + i * 0x58;
        if (*(s32*)(slot + 0x10) == 0) continue;
        s32 voiceIdx = *(s32*)(slot + 0x8);
        if (voiceIdx == -1) {
            SoundSlotFree(slot, voices);
        } else {
            u8* v = voices + voiceIdx * 0x114;
            fn_802019C4(v);
            if (*(s32*)(v + 0x8) != 0) continue;
            if (*(s32*)(slot + 0x10) == 8) continue;
            if (Audio_UpdateVoiceGains(slot) != 0) {
                *(s32*)(voices + *(s32*)(slot + 0x8) * 0x114 + 0x4) = 4;
            }
        }
    }

    // The first two voices carry the music streams: start or stop their DSP voices.
    if (*(s8*)(gAudio + 0x28) != 0) {
        if (*(s8*)(gAudio + 0x29) != 0 && gDvdDriveNotReady == 0) {
            for (s32 i = 0; i < 2; i++) {
                u8* v = voices + i * 0x114;
                u8* h = *(u8**)v;
                if (h == NULL) continue;
                if (*(u16*)(h + 0x38) == 0) {
                    MIXUnMute(h);
                    AXSetVoiceState(*(u8**)v, 1);
                }
                if (gMusicLoops != 0) continue;
                u8* hh = *(u8**)v;
                u32 cur = ((u32)*(u16*)(hh + 0xA2) << 16) | *(u16*)(hh + 0xA4);
                u32 end = ((u32)*(u16*)(hh + 0x9E) << 16) | *(u16*)(hh + 0xA0);
                if (end - cur <= 0x7C) {
                    *(u8*)(gAudio + 0x29) = 0;
                }
            }
        } else {
            for (s32 i = 0; i < 2; i++) {
                u8* v = voices + i * 0x114;
                u8* h = *(u8**)v;
                if (h != NULL && *(u16*)(h + 0x38) == 1) {
                    MIXMute(h);
                    AXSetVoiceState(*(u8**)v, 0);
                }
            }
        }
    }

    // Voice state machine (0x60 voices): 1 = start, 2 -> 3, 3/4 = wait for the DSP to finish, then free.
    s32 finished = 0;
    for (u32 i = 0; i < 0x60; i++) {
        u8* v = voices + i * 0x114;
        u8* h = *(u8**)v;
        if (h == NULL) continue;
        if (*(s32*)(v + 0xC) == 0) continue;
        s32 vs = *(s32*)(v + 0x4);
        if (vs == 2) {
            *(s32*)(v + 0x4) = 3;
        } else if (vs == 1) {
            AXSetVoiceState(h, 1);
            *(s32*)(v + 0x4) = 2;
        } else if (vs == 4) {
            finished = 1;
        } else if (vs == 3) {
            if (*(u16*)(h + 0x38) == 0) finished = 1;
        }
        if (finished != 0) {
            if (MIXIsMute(*(u8**)v) == 0) {
                MIXMute(*(u8**)v);
            }
        }
        if (finished != 0) {
            if (MIXIsMute(*(u8**)v) != 0) {
                if (i > 1) {
                    AXSetVoiceState(*(u8**)v, 0);
                    if (*(u8*)(v + 0xFE) != 0 || *(u8*)(v + 0xFC) != 0) {
                        AXARTRemoveSound(v + 0x10);
                    }
                    if (*(u8*)(v + 0xFC) != 0) {
                        if (*(u8*)(v + 0xFD) != 0) {
                            gUnpausedLoopVoices--;
                            if (gUnpausedLoopVoices < 0) gUnpausedLoopVoices = 0;
                            *(u8*)(v + 0xFD) = 0;
                        }
                        *(u8*)(v + 0xFC) = 0;
                    }
                    AXFreeVoice(*(u8**)v);
                    *(u8**)v = NULL;
                    *(s32*)(v + 0x4) = 0;
                    SoundSlotFree(*(u8**)(v + 0xC), voices);
                    *(s32*)(v + 0xC) = 0;
                } else {
                    AXSetVoiceState(*(u8**)v, 0);
                    AXFreeVoice(*(u8**)v);
                    *(u8**)v = NULL;
                    *(s32*)(v + 0x4) = 0;
                }
                finished = 0;
            }
        }
    }

    // Volume refresh for the sound voices (index 2 and up): level in 1/10 dB from +0x4C to a 1..31 gain.
    for (u32 i = 2; i < 0x60; i++) {
        u8* v = voices + i * 0x114;
        if (*(u8**)v == NULL) continue;
        s32 level = *(s32*)(v + 0x4C) >> 16;
        f32 x = (f32)level;
        f32 exponent = (x / 10.0f) / 30.0f;
        f32 amp = (f32)fn_8033F20C(10.0, (f64)exponent);
        if (amp > -0.0001f && amp < 0.0001f) amp = 0.0f;
        u32 gain = *(u32*)(v + 0x100) * FloatToU32(amp);
        if (gain < 1) gain = 1;
        else if (gain > 0x1F) gain = 0x1F;
        AXSetVoicePriority(*(u8**)v, gain);
    }
    AXARTServiceSounds();
    MIXUpdateSettings();
    OSRestoreInterrupts(irq);
    sDiscRetraceFlag = 1;
    FlushDataCache((u8*)&sDiscRetraceFlag, 4);
}

// 0x80202B8C
// Voice callback: clears the voice's active flag, stops its list entry and frees its voice
// record.
void SoundVoice_OnFinished(u8* arg0) {
    u8* v = *(u8**)(arg0 + 0x14);
    if (v == NULL) return;
    *(s32*)(v + 0x0) = 0;
    if (*(u8*)(v + 0xFE) != 0) {
        AXARTRemoveSound(v + 0x10);
    }
    u8* parent = *(u8**)(v + 0xC);
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    ReleaseVoice(parent, saved);
}

// 0x80203184
// Unpauses the audio; counts down gAudio+0x2B4; at 0 sets the flag byte gAudio+0x29 (when
// gMusicStreamFromDisc is set only if gMusicStreamBlocks+0xB4 == 2). Then sets lbl_805FBAC4.
void Audio_ResumeFromHomeMenu(void) {
    AudioSetPaused(gAudio, 0);
    if (*(s32*)(gAudio + 0x2B4) > 0) *(s32*)(gAudio + 0x2B4) = *(s32*)(gAudio + 0x2B4) - 1;
    if (*(s32*)(gAudio + 0x2B4) == 0) {
        if (gMusicStreamFromDisc != 0) {
            if (*(u32*)(gMusicStreamBlocks + 0xB4) == 2u) gAudio[0x29] = 1;
        } else {
            gAudio[0x29] = 1;
        }
    }
    lbl_805FBAC4 = 1;
}

// 0x80203ABC
// Starts the stream voices: sets up the buffer addresses, programs each voice (address, loop
// and coefficient blocks, sample-rate ratio), then marks the stream as running.
void MusicStream_StartVoices(u8* arg0, u8* arg1) {
    u16 src[7];
    u16 addr[8];
    u16 coef[20];

    if (arg1 == NULL) return;
    if (*(s32*)(arg1 + 0xB4) != 0) return;
    s32 remain = *(s32*)(arg1 + 0x80);
    s32 n = 0x10000;
    *(s32*)(arg1 + 0xB4) = 1;
    if (remain <= 0x10000) n = remain;
    if ((remain & ~0x1F) == 0) {
        *(u32*)(arg1 + 0x88) = PhysAddr(*(u8**)(arg1 + 0x94)) + (u32)(n & ~0x1F);
        *(s32*)(arg1 + 0x7C) += 1;
    }
    u32 half = PhysAddr(*(u8**)(arg1 + 0x94)) + 0x8000;
    *(u32*)(arg1 + 0xA8) = half;
    *(u32*)(arg1 + 0xAC) = half;
    if (*(u8**)(arg1 + 0x8C) == NULL ||
        (*(u8**)(arg1 + 0x90) == NULL && *(s32*)(arg1 + 0xA0) == 2)) {
        fn_80203DE8(arg0, arg1);
        return;
    }
    u8* slot = arg1;
    for (s32 i = 0; i < *(s32*)(arg1 + 0xA0); i++) {
        u8* hdr = *(u8**)(slot + 0x94);
        if (hdr != NULL) {
            u8* voice = *(u8**)(slot + 0x8C);
            u32 base = PhysAddr(hdr) << 1;
            u32 endAddr = base + 0x1FFFF;
            u32 curAddr = base + *(u32*)(hdr + 0x18) + 0xC0;
            u32 startAddr = base + 2;
            MIXInitChannel(voice, 0, 0, -0x388, -0x388, -0x388, 0, 0x7F, 0);
            addr[0] = 1;
            addr[1] = 0;
            addr[2] = (u16)(startAddr >> 16);
            addr[3] = (u16)startAddr;
            addr[4] = (u16)(endAddr >> 16);
            addr[5] = (u16)endAddr;
            addr[6] = (u16)(curAddr >> 16);
            addr[7] = (u16)curAddr;
            for (s32 k = 0; k < 20; k++) {
                coef[k] = *(u16*)(hdr + 0x1C + k * 2);
            }
            u32 ratio = FloatToU32(65536.0f * ((f32) * (u32*)(hdr + 0x8) / 32000.0f));
            src[0] = (u16)(ratio >> 16);
            src[1] = (u16)ratio;
            src[2] = 0;
            src[3] = 0;
            src[4] = 0;
            src[5] = 0;
            src[6] = 0;
            AXSetVoiceType(voice, 1);
            AXSetVoiceAdpcm(voice, coef);
            AXSetVoiceAddr(voice, addr);
            AXSetVoiceSrcType(voice, 1);
            AXSetVoiceSrc(voice, src);
            if (*(u32*)(arg1 + 0x9C) == 1U) {
                AXSetVoiceState(voice, 1);
            }
        }
        slot += 4;
    }
    u32 mode = *(u32*)(arg1 + 0x9C);
    *(s32*)(arg1 + 0xB4) = 2;
    if (mode == 0) {
        *(u8*)(arg0 + 0x29) = 1;
        *(u8*)(arg0 + 0x1D1) = 1;
    } else if (mode == 1) {
        lbl_805FBAA8 = 1;
    }
}

// 0x80203E8C
// Fills the default parameter blocks of two effect objects (at +0x206D0.. and +0x20910..) and
// initialises them through two different init paths depending on gSoundMode == 2.
void Audio_InitEffectDefaults(void) {
    u8* base = lbl_804FDAA0 + 0x20000;
    u8* a = base + 0x6D0;
    u8* b = base + 0x910;
    u8* c = base + 0x728;
    u8* d = base + 0x968;
    u8* e = base + 0x870;
    u8* f = base + 0xAB0;

    *(f32*)(a + 0x3C) = 80.0f;
    *(f32*)(a + 0x38) = 100.0f;
    *(f32*)(a + 0x40) = 0.6f;
    *(f32*)(a + 0x44) = 1.0f;
    *(s32*)(a + 0x48) = 0;
    *(s32*)(a + 0x4C) = 0;
    *(f32*)(a + 0x50) = 1.0f;
    *(f32*)(a + 0x54) = 0.0f;
    *(f32*)(e + 0x80) = 30.0f;
    *(f32*)(e + 0x84) = 0.3f;
    *(f32*)(e + 0x88) = 0.5f;
    *(f32*)(e + 0x8C) = 0.1f;
    *(s32*)(e + 0x90) = 0;
    *(s32*)(e + 0x94) = 0;
    *(f32*)(e + 0x98) = 1.0f;
    *(f32*)(e + 0x9C) = 0.0f;
    *(s32*)(c + 0x110) = 5;
    *(f32*)(c + 0x114) = 0.05f;
    *(f32*)(c + 0x118) = 0.02f;
    *(s32*)(c + 0x11C) = 2;
    *(f32*)(c + 0x120) = 1.0f;
    *(f32*)(c + 0x124) = 0.6f;
    *(f32*)(c + 0x128) = 0.4f;
    *(f32*)(c + 0x12C) = 0.1f;
    *(f32*)(c + 0x130) = 0.3f;
    *(f32*)(c + 0x134) = 0.3f;
    *(s32*)(c + 0x138) = 0;
    *(s32*)(c + 0x13C) = 0;
    *(f32*)(c + 0x140) = 1.0f;
    *(f32*)(c + 0x144) = 0.0f;
    *(f32*)(b + 0x3C) = 80.0f;
    *(f32*)(b + 0x38) = 100.0f;
    *(f32*)(b + 0x40) = 0.6f;
    *(f32*)(b + 0x44) = 1.0f;
    *(s32*)(b + 0x48) = 0;
    *(s32*)(b + 0x4C) = 0;
    *(f32*)(b + 0x50) = 1.0f;
    *(f32*)(b + 0x54) = 0.0f;
    *(f32*)(f + 0x80) = 30.0f;
    *(f32*)(f + 0x84) = 0.3f;
    *(f32*)(f + 0x88) = 0.5f;
    *(f32*)(f + 0x8C) = 0.1f;
    *(s32*)(f + 0x90) = 0;
    *(s32*)(f + 0x94) = 0;
    *(f32*)(f + 0x98) = 1.0f;
    *(f32*)(f + 0x9C) = 0.0f;
    *(s32*)(d + 0x110) = 5;
    *(f32*)(d + 0x114) = 0.05f;
    *(f32*)(d + 0x118) = 0.02f;
    *(s32*)(d + 0x11C) = 2;
    *(f32*)(d + 0x120) = 1.0f;
    *(f32*)(d + 0x124) = 0.6f;
    *(f32*)(d + 0x128) = 0.4f;
    *(f32*)(d + 0x12C) = 0.1f;
    *(f32*)(d + 0x130) = 0.3f;
    *(f32*)(d + 0x134) = 0.3f;
    *(s32*)(d + 0x138) = 0;
    *(s32*)(d + 0x13C) = 0;
    *(f32*)(d + 0x140) = 1.0f;
    *(f32*)(d + 0x144) = 0.0f;
    if (gSoundMode == 2) {
        fn_8025DC3C(base + 0x1B0);
        fn_8025EE54(base + 0x388);
        fn_8025C36C(base + 0x210);
        fn_8025DC3C(base + 0x440);
        fn_8025EE54(base + 0x618);
        fn_8025C36C(base + 0x4A0);
    } else {
        fn_8025D2E0(a);  // r3 left over from the first block address
        fn_8025E3E4(e);
        AXFXReverbHiExpInit(c);
        fn_8025D2E0(b);
        fn_8025E3E4(f);
        AXFXReverbHiExpInit(d);
    }
    *(s32*)(base + 0xB50) = 0;
    *(s32*)(base + 0xB54) = 0;
    *(s32*)(base + 0xB58) = 0;
}

// 0x80209814
// Fills the 256-entry identity table, then resets three vectors and the valid flag for each of
// the four listener slots. Returns its argument.
u8* AudioListeners_Reset(u8* p) {
    for (s32 i = 0; i < 256; i++) gAudioIdentityTable[i] = i;
    for (s32 i = 0; i < 4; i++) {
        f32 a[3], b[3], c[3];
        Vec3Fill((u8*)a, 0.0f);
        Vec3Fill((u8*)b, 0.0f);
        Vec3Fill((u8*)c, 0.0f);
        gListenerPosValid[i] = 0;
    }
    return p;
}

// 0x802099B8
// Allocates a 0x28-byte voice record (first free slot of 256) for a sound; returns handle 0x0AB00000|index or -1.
s32 SoundVoice_Alloc(u8* arg0, s32 arg1, u8* arg2, s32 arg3) {
    u8* r = gSoundVoiceRecords;
    s32 i = 0;
    while (i < 0x100 && *(s32*)r != 0) {
        r += 0x28;
        i += 1;
    }
    if (i >= 0x100) return -1;
    u8* rec = gSoundVoiceRecords + i * 0x28;
    *(s32*)rec = (s32)(intptr_t)arg0;  // lint:ok  (32-bit slot in the original layout)
    *(s32*)(rec + 0x1C) = arg3;
    if (arg1 != 0) {
        s32 sp8 = gInvalidEntityHandle;
        EntityHandle_Pack((u8*)&sp8, (u8*)(intptr_t)arg1);
        *(s32*)(rec + 0x4) = sp8;
        *(s32*)(rec + 0x24) = 2;
    } else if (arg2 != NULL) {
        *(f32*)(rec + 0x8) = *(f32*)(arg2 + 0x0);
        *(f32*)(rec + 0xC) = *(f32*)(arg2 + 0x4);
        *(f32*)(rec + 0x10) = *(f32*)(arg2 + 0x8);
        *(s32*)(rec + 0x24) = 1;
    } else {
        *(s32*)(rec + 0x24) = 0;
    }
    *(s32*)(rec + 0x14) = -1;
    return i | 0x0AB00000;
}

// 0x8020A398
// Releases an audio voice handle. Handles tagged 0x0AB00000 index a voice record: the record's
// voice (+0x14) is released and the record is reset. Other non-negative handles are released directly.
void SoundVoiceHandle_Release(s32 handle) {
    if ((handle & 0xFFF00000) == 0x0AB00000) {
        u32 off = (u32)(handle & 0xFFFFF) * 0x28;
        u8* rec = gSoundVoiceRecords + off;
        if (*(s32*)(rec + 0x14) != -1) {
            Audio_FreeSlotByHandle(gAudio, *(s32*)(rec + 0x14));
            *(s32*)(rec + 0x14) = -1;
        }
        *(s32*)(rec + 0x0) = 0;
        *(s32*)(rec + 0x4) = gInvalidEntityHandle;
        *(f32*)(rec + 0x8) = 0.0f;
        *(f32*)(rec + 0xC) = 0.0f;
        *(f32*)(rec + 0x10) = 0.0f;
        *(s32*)(rec + 0x14) = -1;
        *(f32*)(rec + 0x18) = 0.0f;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x20) = 0;
        *(s32*)(rec + 0x1C) = -1;
        return;
    }
    if (handle >= 0) Audio_FreeSlotByHandle(gAudio, handle);
}

// 0x8020A474
// Releases a sound: when the sound has a handle count, finds its voice record (0x28 bytes, 0x100 of
// them), stops the voice and resets the record; then tells the audio manager to release it.
void SoundVoice_ReleaseSound(u8* arg0) {
    if (arg0 != NULL && *(u16*)(arg0 + 0xC) != 0) {
        u8* ent = gSoundVoiceRecords;
        for (s32 i = 0; i < 0x100; i++) {
            u8* owner = *(u8**)ent;
            if (owner != NULL && *(u8**)owner == arg0) {
                s32 off = (((u32)i | 0x0AB00000u) & 0xFFFFFu) * 0x28;
                u8* rec = gSoundVoiceRecords + off;
                s32 handle = *(s32*)(rec + 0x14);
                if (handle != -1) {
                    Audio_FreeSlotByHandle(gAudio, handle);
                    *(s32*)(rec + 0x14) = -1;
                }
                *(void**)(gSoundVoiceRecords + off) = NULL;
                *(s32*)(rec + 0x4) = gInvalidEntityHandle;
                *(f32*)(rec + 0x8) = 0.0f;               // lbl_806004F0
                *(f32*)(rec + 0xC) = 0.0f;
                *(f32*)(rec + 0x10) = 0.0f;
                *(s32*)(rec + 0x14) = -1;
                *(f32*)(rec + 0x18) = 0.0f;
                *(s32*)(rec + 0x24) = 0;
                *(s32*)(rec + 0x20) = 0;
                *(s32*)(rec + 0x1C) = -1;
                break;
            }
            ent += 0x28;
        }
    }
    if (arg0 != NULL) {
        Audio_StopSlotByOwner(gAudio, arg0);
    }
}

// 0x8020A6C8
// Audio reset: applies the pending master volume, releases and clears all 256 voice records,
// rebuilds the 256-entry identity table, then calls the mixer reset.
void Audio_ResetVoiceRecords(void) {
    f32 v = 0.0f;
    if (gMusicFadeDuration >= 0.0f) {
        f32 x = gMusicFadeStartLevel;
        if (!(x < 0.0f)) {
            v = 1.0f;
            if (!(x > 1.0f)) v = x;
        }
        gMusicLevelClamped = v;
        Audio_SetMasterVolumeClamped(gAudio, v);
        gMusicFadeTimeLeft = -1.0f;
        gMusicFadeDuration = -1.0f;
    }
    AudioStreams_Shutdown(gAudio);
    u8* rec2 = gSoundVoiceRecords;
    gMusicLoaded = 0;
    for (s32 i = 0; i < 0x100; i++) {
        u8* rec = gSoundVoiceRecords + (((u32)i | 0x0AB00000) & 0xFFFFF) * 0x28;
        s32 handle = *(s32*)(rec + 0x14);
        if (handle != -1) {
            Audio_FreeSlotByHandle(gAudio, handle);
            *(s32*)(rec + 0x14) = -1;
        }
        *(s32*)(rec + 0x0) = 0;
        *(s32*)(rec + 0x4) = gInvalidEntityHandle;
        *(f32*)(rec + 0x8) = 0.0f;
        *(f32*)(rec + 0xC) = 0.0f;
        *(f32*)(rec + 0x10) = 0.0f;
        *(s32*)(rec + 0x14) = -1;
        *(f32*)(rec + 0x18) = 0.0f;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x20) = 0;
        *(s32*)(rec + 0x1C) = -1;
        if (rec2 != NULL) {
            *(s32*)(rec2 + 0x0) = 0;
            *(s32*)(rec2 + 0x4) = gInvalidEntityHandle;
            *(f32*)(rec2 + 0x8) = 0.0f;
            *(f32*)(rec2 + 0xC) = 0.0f;
            *(f32*)(rec2 + 0x10) = 0.0f;
            *(s32*)(rec2 + 0x14) = -1;
            *(f32*)(rec2 + 0x18) = 0.0f;
            *(s32*)(rec2 + 0x24) = 0;
            *(s32*)(rec2 + 0x20) = 0;
            *(s32*)(rec2 + 0x1C) = -1;
        }
        rec2 += 0x28;
    }
    for (s32 i = 0; i < 0x100; i++) gAudioIdentityTable[i] = i;
    Audio_ReleaseAllSounds(gAudio);
}

// 0x8020AB5C
// Starts music by name: flag == 0 loads one voice from `name`, flag != 0 loads the stereo pair
// `name_L` / `name_R`. If a track is already playing it is only queued (name copied to
// gMusicNameBuffer, fade state reset). Returns 1 on success or when queued, 0 on failure.
s32 Music_StartByName(const char* name, s32 flag) {
    if (gMusicFadeDuration >= 0.0f) {
        f32 v = gMusicFadeStartLevel;
        f32 c = 0.0f;
        if (v >= 0.0f) {
            c = 1.0f;
            if (v <= 1.0f) c = v;
        }
        gMusicLevelClamped = c;
        Audio_SetMasterVolumeClamped(gAudio, c);
        gMusicFadeTimeLeft = -1.0f;
        gMusicFadeDuration = -1.0f;
    }
    AudioStreams_Shutdown(gAudio);
    gMusicLoaded = 0;
    lbl_805FBBA8 = (u8)flag;
    if (name == NULL || *(s32*)fn_80208CE8() == 0) return 0;
    if (gMusicLoaded != 0) {
        // (The original also has a recursive call here for gMusicLoaded == 0; it is unreachable.)
        if (gMusicFadeTimeLeft >= 0.0f) {
            strncpy(((char*)gMusicNameBuffer), name, 0x7f);
            ((char*)gMusicNameBuffer)[0x7f] = 0;
        } else {
            gMusicFadeDuration = 1.0f;
            gMusicFadeTimeLeft = 1.0f;
            strncpy(((char*)gMusicNameBuffer), name, 0x7f);
            ((char*)gMusicNameBuffer)[0x7f] = 0;
            gMusicFadeStartLevel = gMusicLevelClamped;
        }
        return 1;
    }
    const u32 kMusicLoadedEvent = 0xB83DCF32u;   // hash not resolved by tools/hashes.py
    if (flag == 0) {
        char buf[0x80];
        strncpy(buf, name, 0x7b);
        buf[0x7b] = 0;
        if (Music_LoadDsp(gAudio, buf, 0) == 0) {
            Music_StartDspVoice(gAudio, 0, 0x40);
            GameLog(1, 2, lbl_803875D0 + 0x20, name);
            UIEvent_SendToAllScreens(kMusicLoadedEvent);
            gMusicLoaded = 1;
            gMusicFadeDuration = -1.0f;
            gMusicFadeTimeLeft = -1.0f;
            return 1;
        }
        GameLog(4, 2, lbl_803875D0 + 0x38, name);
        return 0;
    }
    char buf[0x80];
    strncpy(buf, name, 0x79);
    buf[0x79] = 0;
    strcat(buf, "_L");
    if (Music_LoadDsp(gAudio, buf, 0) != 0) {
        GameLog(4, 2, lbl_803875D0 + 0x38, buf);
        return 0;
    }
    GameLog(1, 2, lbl_803875D0 + 0x58, buf);
    strncpy(buf, name, 0x79);
    buf[0x79] = 0;
    strcat(buf, "_R");
    if (Music_LoadDsp(gAudio, buf, 1) == 0) {
        Music_StartDspVoice(gAudio, 0, 0);
        Music_StartDspVoice(gAudio, 1, 0x7f);
        UIEvent_SendToAllScreens(kMusicLoadedEvent);
        gMusicLoaded = 1;
        gMusicFadeDuration = -1.0f;
        gMusicFadeTimeLeft = -1.0f;
        return 1;
    }
    GameLog(4, 2, lbl_803875D0 + 0x38, buf);
    return 0;
}
}

extern f32          gMusicDuckSavedMasterVolume;                // 0x805FBAF0

extern "C" {
void   Audio_SetMasterVolume(f32 v);                                       // 0x801FF910
}


// 0x801FF908
extern "C" void Audio_SetSfxSuspended(u8* a3, s32 a4) {
    a3[0x2B9] = (u8)a4;
    AudioSetPaused(a3, a4);
}

extern "C" {
// 0x801FFC04
// Clamps v to [0, 1]; if the gMusicDuckActive flag is set stores it in gMusicDuckSavedMasterVolume, otherwise
// passes it on to Audio_SetMasterVolume.
void Audio_SetMasterVolumeClamped(u8* audio, f32 v) {
    (void)audio;   // r3 is not used by the original
    f32 c;
    if (v < 0.0f) c = 0.0f;
    else if (v <= 1.0f) c = v;
    else c = 1.0f;
    if (gMusicDuckActive != 0) {
        gMusicDuckSavedMasterVolume = c;
        return;
    }
    Audio_SetMasterVolume(c);
}
}

// 0x801FFC48
extern "C" f32 Audio_GetMasterVolume(void) {
    return gMasterVolume;
}

extern "C" {
extern s32  gUnpausedLoopVoicesSaved;       // 0x805FBAC0

void  fn_8025C650(void* a, u8* b);                             // 0x8025C650

void  fn_8025B780(void* a, u8* b);                             // 0x8025B780

s32    AXSetVoiceMix(u8* voice, u16* p);                         // 0x8025ADAC

s32    AXSetVoiceRmtOn(u8* voice, s32 a);                          // 0x8025B3A0


extern f32 lbl_80600334;

extern f32 lbl_8060034C;

void operator_delete(void* p);

extern u8 lbl_805FBAD4;         // 0x805FBAD4

extern u8 lbl_805FBAD5;         // 0x805FBAD5

extern f32 lbl_805FBAD8;        // 0x805FBAD8
}

extern s32 lbl_805FBAAC;              // 0x805FBAAC

extern "C" {
void MIXSetFader(s32 handle, s32 code);                          // 0x80262384 (args from asm, return ignored)

void OSReport(const char* fmt, ...);

void WPADSetDataFormat(s32 chan, s32 a);                              // 0x80272AB0

extern s8 gHomeMenuOpen;

void  Audio_SetReverbPreset(void* p, s32 a, s32 idx);                                       // 0x80200920

extern s32  lbl_8051E5F0[];            // 0x8051E5F0 (s32 table)

void   AudioFx_DelayAuxCallback(void* data, u8* ctx);                                               // 0x801FCD9C (callback)

void   AudioFx_ChorusAuxCallback(void* data, u8* ctx);                                               // 0x801FCDCC (callback)

void   fn_8025D5A4(u8* p);                                                // 0x8025D5A4

void   fn_8025D724(u8* p);                                                // 0x8025D724

void   fn_8025DE60(u8* p);                                                // 0x8025DE60

void   fn_8025DF84(u8* p);                                                // 0x8025DF84

void   fn_8025E640(u8* p);                                                // 0x8025E640

void   fn_8025E768(u8* p);                                                // 0x8025E768

void   fn_8025F0CC(u8* p);                                                // 0x8025F0CC

void   fn_8025F1F4(u8* p);                                                // 0x8025F1F4

void Audio_SetDelayPreset(void* p, s32 a, s32 idx);  // 0x80200F34

void Audio_SetChorusPreset(void* p, s32 a, s32 idx);  // 0x80201190
}

extern "C" {
// 0x801FCDB4
// Tail call into the platform-specific variant (mode 2 = alternate).
void fn_801FCDB4(void* a, u8* b) {
    if (gSoundMode == 2) {
        fn_8025C650(a, b);
    } else {
        fn_8025B780(a, b);
    }
}

// 0x801FCDE4
// Resets the object's state fields and the 12-entry table at gVoiceSlots (stride 0x8A0).
void AudioSystem_ResetState(u8* arg0) {
    u8* p;
    s32 i;

    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0xFD) = 0;
    *(u8*)(arg0 + 0x1D1) = 0;
    *(s32*)(arg0 + 0x20) = -1;
    *(s32*)(arg0 + 0x24) = -1;
    *(u8*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x38) = 0;
    *(s32*)(arg0 + 0xF0) = 0;
    *(s32*)(arg0 + 0xF4) = -1;
    *(s32*)(arg0 + 0xF8) = -1;
    *(u8*)(arg0 + 0xFC) = 0;
    *(s32*)(arg0 + 0x100) = 0;
    *(s32*)(arg0 + 0x104) = 0;
    *(s32*)(arg0 + 0x108) = 0;
    *(s32*)(arg0 + 0x10C) = 0;
    *(s32*)(arg0 + 0x1C4) = 0;
    *(s32*)(arg0 + 0x1C8) = -1;
    *(s32*)(arg0 + 0x1CC) = -1;
    *(u8*)(arg0 + 0x1D0) = 0;
    *(s32*)(arg0 + 0x1D4) = 0;
    *(s32*)(arg0 + 0x1D8) = 0;
    *(s32*)(arg0 + 0x1DC) = 0;
    *(s32*)(arg0 + 0x1E0) = 0;
    *(s32*)(arg0 + 0x298) = 0;
    *(s32*)(arg0 + 0x29C) = -1;
    *(s32*)(arg0 + 0x2A0) = -1;
    *(s32*)(arg0 + 0x2A4) = -1;
    *(u8*)(arg0 + 0x2A8) = 0;
    lbl_805FBAD4 = 0;
    lbl_805FBAD5 = 0;
    lbl_805FBAD8 = 0.5f;
    *(u8*)(arg0 + 0x2AC) = 0;
    *(s32*)(arg0 + 0x2BC) = 0;
    *(s32*)(arg0 + 0x2C0) = 0;

    p = gVoiceSlots;
    for (i = 0; i < 12; i++) {
        *(u8*)(p + 0xFC) = 0;
        *(s32*)(p + 0xC) = 0;
        *(s32*)(p + 0x0) = 0;
        *(u8*)(p + 0xFE) = 0;
        *(u8*)(p + 0x105) = 0;
        *(s32*)(p + 0x110) = 0;
        *(u8*)(p + 0x210) = 0;
        *(s32*)(p + 0x120) = 0;
        *(s32*)(p + 0x114) = 0;
        *(u8*)(p + 0x212) = 0;
        *(u8*)(p + 0x219) = 0;
        *(s32*)(p + 0x224) = 0;
        *(u8*)(p + 0x324) = 0;
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x228) = 0;
        *(u8*)(p + 0x326) = 0;
        *(u8*)(p + 0x32D) = 0;
        *(s32*)(p + 0x338) = 0;
        *(u8*)(p + 0x438) = 0;
        *(s32*)(p + 0x348) = 0;
        *(s32*)(p + 0x33C) = 0;
        *(u8*)(p + 0x43A) = 0;
        *(u8*)(p + 0x441) = 0;
        *(s32*)(p + 0x44C) = 0;
        *(u8*)(p + 0x54C) = 0;
        *(s32*)(p + 0x45C) = 0;
        *(s32*)(p + 0x450) = 0;
        *(u8*)(p + 0x54E) = 0;
        *(u8*)(p + 0x555) = 0;
        *(s32*)(p + 0x560) = 0;
        *(u8*)(p + 0x660) = 0;
        *(s32*)(p + 0x570) = 0;
        *(s32*)(p + 0x564) = 0;
        *(u8*)(p + 0x662) = 0;
        *(u8*)(p + 0x669) = 0;
        *(s32*)(p + 0x674) = 0;
        *(u8*)(p + 0x774) = 0;
        *(s32*)(p + 0x684) = 0;
        *(s32*)(p + 0x678) = 0;
        *(u8*)(p + 0x776) = 0;
        *(u8*)(p + 0x77D) = 0;
        *(s32*)(p + 0x788) = 0;
        *(u8*)(p + 0x888) = 0;
        *(s32*)(p + 0x798) = 0;
        *(s32*)(p + 0x78C) = 0;
        *(u8*)(p + 0x88A) = 0;
        *(u8*)(p + 0x891) = 0;
        *(s32*)(p + 0x89C) = 0;
        p += 0x8A0;
    }
    lbl_805F98C0 = 1;
    gMusicStreamFromDisc = 1;
    lbl_805FBAA4 = 0;
}

// Deleting destructor (no base dtor): frees the block when del > 0, returns p.
// 0x801FCF74
u8* fn_801FCF74(u8* p, s32 del) {
    if ((p != NULL) && (del > 0)) {
        operator_delete(p);
    }
    return p;
}
}

// 0x801FD8EC
// Clears the byte at +0x29 and counts the word at +0x2B4 up by one.
extern "C" void fn_801FD8EC(u8* a3) {
    s32 count = *(s32*)(a3 + 0x2B4);
    *(u8*)(a3 + 0x29) = 0;
    *(s32*)(a3 + 0x2B4) = count + 1;
}

// 0x801FFF1C
extern "C" f32 AudioSfx_GetVolumeScale(void) {
    return gSfxVolumeScale;
}

extern "C" {
// Sound-name dispatch: maps a name hash to (voice group, index) and starts it with the matching
// per-group helper (Audio_SetReverbPreset / Audio_SetDelayPreset / Audio_SetChorusPreset). Clears the pending flag for slot idx
// first (starting index 0 with Audio_SetReverbPreset when it was set). Unknown hashes leave group 0 and do nothing.
// 0x802005EC
void PlaySoundByHash(u8* p, u32 hash, s32 idx) {
    static const struct {
        u32 hash;
        s32 sub;
        s32 group;
    } kNames[] = {
        {0xDE309136u, 1, 1},  {0x4739C08Cu, 2, 1},  {0x329117F6u, 3, 1},  {0x8019C3C1u, 4, 1},
        {0x88A768AFu, 5, 1},  {0xA5237C5Fu, 6, 1},  {0x6F0A7224u, 7, 1},  {0x225157C4u, 8, 1},
        {0xE1B7910Bu, 9, 1},  {0x061A8B80u, 10, 1}, {0x59E612ABu, 11, 1}, {0x78C25129u, 12, 1},
        {0x287B8FAAu, 1, 2},  {0xB172DE10u, 2, 2},  {0xAE087CDCu, 3, 2},  {0x0516C72Bu, 4, 2},
        {0x9C1F9691u, 5, 2},  {0x5A6F665Bu, 1, 3},  {0xC36637E1u, 2, 3},  {0xB4610777u, 3, 3},
        {0x24764266u, 4, 3},  {0xBD7F13DCu, 5, 3},  {0xD09175D0u, 6, 3},  {0x4998246Au, 7, 3},
        {0x5F2E4F5Bu, 8, 3},  {0xC6271EE1u, 9, 3},
    };
    s32 sub = 0;
    s32 group = 0;
    for (u32 i = 0; i < sizeof(kNames) / sizeof(kNames[0]); i++) {
        if (hash == kNames[i].hash) {
            sub = kNames[i].sub;
            group = kNames[i].group;
            break;
        }
    }
    if (lbl_8051E5F0[idx] != 0) {
        Audio_SetReverbPreset(p, 0, idx);
        lbl_8051E5F0[idx] = 0;
    }
    switch (group) {
    case 1:
        Audio_SetReverbPreset(p, sub, idx);
        break;
    case 2:
        Audio_SetDelayPreset(p, sub, idx);
        break;
    case 3:
        Audio_SetChorusPreset(p, sub, idx);
        break;
    }
}

// 0x80200F34
// Sets the 3D audio/camera parameters of record slot idx (record picked by gSoundMode == 2 and
// idx) for preset a (1..5; others leave the values alone), then applies them through the
// platform setup call (a != 0 with the callback, a == 0 with none). p is unused.
void Audio_SetDelayPreset(void* p, s32 a, s32 idx) {
    u8* r;
    u32 mode = gSoundMode;
    u8* base = lbl_804FDAA0 + 0x20000;
    if (mode == 2) {
        r = (idx == 0) ? base + 0x1b0 : base + 0x440;
    } else {
        r = base + 0x910;
        if (idx == 0) r = base + 0x6d0;
    }
    f32 va = 0.0f, vb = 0.0f, vc = 0.0f, vd = 0.0f;
    bool set = true;
    switch (a) {
    case 1: va = 80.0f;   vb = 100.0f;  vc = 0.6f; vd = 1.0f; break;
    case 2: va = 40.0f;   vb = 100.0f;  vc = 0.5f; vd = 0.4f; break;
    case 3: va = 1500.0f; vb = 1500.0f; vc = 0.5f; vd = 0.5f; break;
    case 4: va = 0.1f;    vb = 100.0f;  vc = 0.6f; vd = 1.0f; break;
    case 5: va = 0.5f;    vb = 100.0f;  vc = 0.6f; vd = 0.7f; break;
    default: set = false; break;
    }
    if (set) {
        *(f32*)(r + 0x3c) = va;
        *(f32*)(r + 0x38) = vb;
        *(f32*)(r + 0x40) = vc;
        *(f32*)(r + 0x44) = vd;
        *(s32*)(r + 0x48) = 0;
        *(s32*)(r + 0x4c) = 0;
        *(f32*)(r + 0x50) = 1.0f;
        *(f32*)(r + 0x54) = 0.0f;
    }
    if (a != 0) {
        if (mode == 2) fn_8025DE60(r); else fn_8025D5A4(r);
        if (idx == 0) AXRegisterAuxACallback((void*)AudioFx_DelayAuxCallback, r);
        else          AXRegisterAuxBCallback((void*)AudioFx_DelayAuxCallback, r);
    } else {
        if (mode == 2) fn_8025DF84(r); else fn_8025D724(r);
        if (idx == 0) AXRegisterAuxACallback(NULL, NULL);
        else          AXRegisterAuxBCallback(NULL, NULL);
    }
}

// 0x80201190
// Same as Audio_SetDelayPreset for the second record set (+0x80..+0x9C of each record): presets 1..9 fill
// six floats; preset 0 and anything above 9 leave the record alone. p is unused.
void Audio_SetChorusPreset(void* p, s32 a, s32 idx) {
    u8* r;
    u32 mode = gSoundMode;
    u8* base = lbl_804FDAA0 + 0x20000;
    if (mode == 2) {
        r = (idx == 0) ? base + 0x388 : base + 0x618;
    } else {
        r = base + 0xab0;
        if (idx == 0) r = base + 0x870;
    }
    if ((u32)a <= 9 && a != 0) {
        static const f32 kPresets[10][6] = {
            { 0.0f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            { 20.0f, 0.6f, 0.1f, 0.0f, 1.0f, 0.0f },
            { 30.0f, 0.3f, 0.5f, 0.1f, 1.0f, 0.0f },
            { 40.0f, 0.1f, 1.5f, 0.0f, 1.0f, 0.0f },
            { 0.8f,  0.9f, 0.5f, 0.9f, 1.0f, 0.0f },
            { 0.3f,  0.9f, 2.0f, 0.8f, 1.0f, 0.0f },
            { 30.0f, 0.1f, 0.5f, 0.7f, 1.0f, 0.0f },
            { 40.0f, 0.8f, 1.0f, 0.8f, 1.0f, 0.0f },
            { 40.0f, 0.8f, 1.5f, 0.0f, 1.0f, 0.0f },
            { 50.0f, 1.0f, 2.0f, 0.3f, 1.0f, 0.0f },
        };
        const f32* k = kPresets[a];
        *(f32*)(r + 0x80) = k[0];
        *(f32*)(r + 0x84) = k[1];
        *(f32*)(r + 0x88) = k[2];
        *(f32*)(r + 0x8c) = k[3];
        *(s32*)(r + 0x90) = 0;
        *(s32*)(r + 0x94) = 0;
        *(f32*)(r + 0x98) = k[4];
        *(f32*)(r + 0x9c) = k[5];
    }
    if (a != 0) {
        if (mode == 2) fn_8025F0CC(r); else fn_8025E640(r);
        if (idx == 0) AXRegisterAuxACallback((void*)AudioFx_ChorusAuxCallback, r);
        else          AXRegisterAuxBCallback((void*)AudioFx_ChorusAuxCallback, r);
    } else {
        if (mode == 2) fn_8025F1F4(r); else fn_8025E768(r);
        if (idx == 0) AXRegisterAuxACallback(NULL, NULL);
        else          AXRegisterAuxBCallback(NULL, NULL);
    }
}

// One step of a small state machine: state word at +0x8 selects a swap of the values at +0x64, +0x70, +0x108, +0x10C.
// 0x802019C4
void fn_802019C4(u8* arg0) {
    switch (*(s32*)(arg0 + 0x8)) {
    case 1: {
        *(s32*)(arg0 + 0x10C) = *(s32*)(arg0 + 0x70);
        s32 r = (s32)(lbl_8060034C * lbl_80600334);
        s32 v;
        if (r < -0x8000) {
            v = -0x8000;
        } else if (r <= 0x7FFF) {
            v = r;
        } else {
            v = 0x7FFF;
        }
        *(s32*)(arg0 + 0x70) = (s32)((u32)v << 16);
        *(s32*)(arg0 + 0x8) = 2;
        return;
    }
    case 2:
        *(s32*)(arg0 + 0x108) = *(s32*)(arg0 + 0x64);
        *(s32*)(arg0 + 0x64) = (s32)0xD1200000u;
        *(s32*)(arg0 + 0x8) = 3;
        return;
    case 4:
        *(s32*)(arg0 + 0x8) = 5;
        *(s32*)(arg0 + 0x64) = *(s32*)(arg0 + 0x108);
        return;
    case 5:
        *(s32*)(arg0 + 0x8) = 0;
        *(s32*)(arg0 + 0x70) = *(s32*)(arg0 + 0x10C);
        return;
    default:
        return;
    }
}

// 0x80201AD8
// Audio voice update: while the busy flag is set, pushes the current sample byte of the
// state's source into the voice (when the state is in mode 2 and not looping), then clears
// the pending flags of the state.
void MusicStream_OnBlockRead(u8* audio, u8* state) {
    u16 params[3];
    s32 saved;
    u8* src;

    saved = gAudioBusy;
    gAudioBusy = 1;
    src = *(u8**)(state + 0x98);
    if (src == 0 && *(s32*)(state + 0xA0) == 2) {
        *(s32*)(state + 0xB8) = 0;
        gAudioBusy = saved;
        return;
    }
    if (*(s32*)(state + 0xA0) == 2 && *(s32*)(state + 0xA4) == 0 && *(u8**)(state + 0x90) != 0) {
        params[0] = *src;
        params[1] = 0;
        params[2] = 0;
        AXSetVoiceAdpcmLoop(*(u8**)(state + 0x90), params);
    }
    *(s32*)(state + 0xBC) = 1;
    *(s32*)(state + 0xB8) = 0;
    gAudioBusy = saved;
}
}

// 0x80202CA8
extern "C" void fn_80202CA8(void) {}

extern "C" {
// 0x80202E24
// Audio channel callback: result 0 = finished (restore voice count), otherwise re-arm self.
void Audio_WpadSpeakerPlayCallback(s32 chan, s32 result) {
    if (result == 0) {
        u8* rec = gWpadSpeakerStates + chan * 0x28;
        s32 saved;
        if (*(s32*)(rec + 0x24) == 2) {
            *(s32*)(rec + 0x24) = 3;
        }
        if ((&gUnpausedLoopVoices)[chan] == 0) {
            saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(chan, 2, 0) == 0) {
                (&gUnpausedLoopVoicesSaved)[chan] = (&gUnpausedLoopVoices)[chan];
            }
            gAudioBusy = saved;
        }
    } else if (result != -1) {
        gWpadSpeakerRetryDelay = 5;
        gWpadSpeakerRetryCallback = (void*)Audio_WpadSpeakerPlayCallback;
        gWpadSpeakerRetryCommand = 4;
    }
}

// 0x80202EFC
// Pad connect result callback: result 0 resets the channel record (state 1 -> 2) and requests the
// next step via WPADControlSpeaker; any other result except -1 queues a deferred retry (gWpadSpeakerRetryDelay..D0).
void Audio_WpadSpeakerResultCallback(s32 chan, s32 result) {
    if (result == 0) {
        u8* rec = gWpadSpeakerStates + chan * 0x28;
        if (*(s32*)(rec + 0x24) == 1) {
            *(u8*)rec = 1;
            *(s32*)(rec + 0x24) = 2;
            memset(rec + 1, 0, 0x20);
            WPADControlSpeaker(chan, 4, (void*)Audio_WpadSpeakerPlayCallback);
        }
    } else if (result != -1) {
        gWpadSpeakerRetryDelay = 5;
        gWpadSpeakerRetryCallback = (void*)Audio_WpadSpeakerResultCallback;
        gWpadSpeakerRetryCommand = 1;
    }
}

// 0x80202FFC
// Pad connect callback (chan, status): logs, and on connect (status >= 0) with gHomeMenuOpen clear
// resets the channel and requests the connect result via Audio_WpadSpeakerResultCallback.
void Audio_WpadConnectCallback(s32 chan, s32 status) {
    const char* what = "connect";
    if (status < 0) what = "disconnect";
    OSReport("ConnectCallback(%d) : %s\n", chan, what);
    if (status >= 0 && gHomeMenuOpen == 0) {
        WPADSetDataFormat(chan, 0);
        u8* rec = gWpadSpeakerStates + chan * 0x28;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x24) = 1;
        WPADControlSpeaker(chan, 1, (void*)Audio_WpadSpeakerResultCallback);
    }
}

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

// 0x80203DE8
// Resets per-object counters from the state at arg1+0x9C; on state 1 also clears two globals.
// When the flag lbl_805F98C0 is set, flushes pending entries (MIXSetFader) and sets arg1+0xB4 to 3.
void fn_80203DE8(u8* arg0, u8* arg1) {
    s32 state;

    if (arg1 == NULL) return;
    state = *(s32*)(arg1 + 0x9C);
    if (state == 0) {
        *(u8*)(arg0 + 0x29) = 0;
        *(u8*)(arg0 + 0x28) = 0;
        *(u8*)(arg0 + 0x1D1) = 0;
        *(u8*)(arg0 + 0x1D0) = 0;
    } else if ((u32)state == 1) {
        lbl_805FBAAC = 0;
        lbl_805FBAA8 = 0;
    }
    if (lbl_805F98C0 != 0) {
        if (*(s32*)(arg1 + 0x8C) != 0) {
            MIXSetFader(*(s32*)(arg1 + 0x8C), -0x3C0);
        }
        if (*(s32*)(arg1 + 0x90) != 0) {
            MIXSetFader(*(s32*)(arg1 + 0x90), -0x3C0);
        }
        *(s32*)(arg1 + 0xB4) = 3;
    }
}

// 0x8020AF2C
// Stops the music: when the fade timer (gMusicFadeDuration) is non-negative, applies the clamped target
// level (0..1) immediately and cancels the fade; then stops the audio manager's music.
void StopMusic(void) {
    if (gMusicFadeDuration >= 0.0f) {
        f32 v = gMusicFadeStartLevel;
        f32 c = 0.0f;
        if (v >= 0.0f) {
            c = 1.0f;
            if (v <= 1.0f) c = v;
        }
        gMusicLevelClamped = c;
        Audio_SetMasterVolumeClamped(gAudio, c);
        gMusicFadeTimeLeft = -1.0f;
        gMusicFadeDuration = -1.0f;
    }
    AudioStreams_Shutdown(gAudio);
    gMusicLoaded = 0;
}
}

#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo

extern "C" {
void  OSCreateAlarm(u8* alarm);                                   // 0x802340C4

void  Audio_AlarmCallback(void);                                           // 0x80202CAC (alarm callback)

void  Audio_WpadSpeakerResultCallback(s32 chan, s32 result);                           // 0x80202EFC (pad connect result callback)

void  OSSetPeriodicAlarm(u8* alarm, u32 a, OSTime start, OSTime period, void* handler, u32 extra); // 0x80234394

void  fn_8020A958(u8* p);                                               // 0x8020A958

void  fn_80052638(void);                                              // 0x80052638

void  __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c);     // 0x8032F1E8

void   AIInit(u8* stack);

void   AXInit(void);

void*  MemAllocDefault(u32 size);

OSTime OSGetTime(void);

u32    OSGetBusClock(void);

void   Pad_SetConnectCallback(void* cb);                                    // 0x80147988

void   Audio_FrameCallback(void);                                        // 0x80201F38 (callback)

void Audio_WpadConnectCallback(s32 chan, s32 status);                                        // 0x80202FFC (callback)

void   Audio_InitEffectDefaults(void);                                        // 0x80203E8C

s32    AXSetMode(s32 a);                                       // 0x80259418

void*  AXRegisterCallback(void* cb);                                    // 0x80259B2C

s32    MIXInit(void);                                        // 0x8026099C

s32    MIXSetSoundMode(s32 a);                                       // 0x80260AC4

s32    AXARTInit(void);                                        // 0x80263F18

s32    AXARTSet3DDopplerScale(f32 a);                                       // 0x80264CC8

s32    AXARTSet3DDistanceScale(f32 a);                                       // 0x80264CD0

u8     SCGetSoundMode(void);                                        // 0x8026AC14

}

extern "C" {
// 0x801FCFB4
// Audio bring-up on the audio object: once only (flag at +0x2AC), allocates the sound heap
// and scratch buffer, resets the audio state block, initializes AI/AX, picks the output mode
// from SCGetSoundMode, installs callbacks, starts the periodic alarm and clears the object fields.
void AudioSystemInit(u8* audio) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    if (*(u8*)(audio + 0x2AC) != 0) {
        gAudioBusy = saved;
        return;
    }
    gSoundLoadSoundId = 0;
    gSoundLoadBuffer = MEMAllocFromAllocator(&gSysAllocator, 0x60000);
    lbl_805FBADC = MemAllocDefault(0x100);
    memset(lbl_805FBADC, 0, 0x100);
    DCFlushRange(lbl_805FBADC, 0x100);
    gDspDataAligned[0] = 0;
    gDspDataRaw[0] = NULL;
    gDspDataAligned[1] = 0;
    gDspDataRaw[1] = NULL;
    *(s32*)(gMusicStreamBlocks + 0x9C) = 0;
    *(s32*)(gMusicStreamBlocks + 0x15C) = 1;
    *(s32*)(gMusicStreamBlocks + 0x160) = 1;
    gSoundLoadHandle = IdPoolNext(gSirLoader);
    AIInit(NULL);
    AXInit();
    MIXInit();
    AXARTInit();
    gSoundMode = SCGetSoundMode();
    switch (gSoundMode) {
    case 0:
        AXSetMode(0);
        MIXSetSoundMode(0);
        break;
    case 1:
        AXSetMode(0);
        MIXSetSoundMode(1);
        break;
    case 2:
        AXSetMode(2);
        MIXSetSoundMode(3);
        break;
    }
    AXRegisterCallback((void*)Audio_FrameCallback);
    Audio_InitEffectDefaults();
    u8 started = lbl_805FBAB8;
    gUnpausedLoopVoices = 0;
    gWpadSpeakerStates[0] = 0;
    *(s32*)(gWpadSpeakerStates + 0x24) = 0;
    gUnpausedLoopVoicesSaved = 0;
    lbl_805FBAC4 = 0;
    if (started == 0) {
        OSCreateAlarm(gAudioAlarm);
        OSTime now = OSGetTime();
        u32 timer = OSGetBusClock() >> 2;
        u32 ms = (u32)(((u64)0x431BDE83u * timer) >> 32) >> 15;
        u32 period = (u32)(((u64)0x10624DD3u * (u32)(ms * 0x65B9ABu)) >> 32) >> 9;
        OSSetPeriodicAlarm(gAudioAlarm, ms, now, (OSTime)period, (void*)Audio_AlarmCallback, 0x10624DD3u);
        lbl_805FBAB8 = 1;
    }
    Pad_SetConnectCallback((void*)Audio_WpadConnectCallback);
    AXARTSet3DDopplerScale(20.0f);
    AXARTSet3DDistanceScale(40.0f);
    *(s32*)(audio + 0x2B0) = 0;
    *(s32*)(audio + 0x2B4) = 0;
    *(u8*)(audio + 0x2B9) = 0;
    *(u8*)(audio + 0x2B8) = 0;
    *(u8*)(audio + 0x2AC) = 1;
    gAudioBusy = saved;
}

// 0x801FD730
// Audio shutdown: clears two flag bytes on arg0, waits for pending audio work, then stops and frees
// both streams (channels 0 and 1) with the busy flag gAudioBusy raised.
void AudioStreams_Shutdown(u8* arg0) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0x28) = 0;
    gAudioBusy = saved;
    if (lbl_805F98C0 != 0 && *(s32*)(gMusicStreamBlocks + 0xB4) != 0) {
        fn_80203DE8(gAudio, gMusicStreamBlocks);
        while (*(volatile s32*)(gMusicStreamBlocks + 0xB4) != 0) {
            WAIT_FOR_INTERRUPT();
        }
    }
    s32 saved2 = gAudioBusy;
    gAudioBusy = 1;
    if (gDspDataAligned[0] != 0) {
        if (*(s32*)(gVoiceSlots + 0x0) != 0) {
            if (*(u8*)(gVoiceSlots + 0xFE) != 0) {
                AXARTRemoveSound(gVoiceSlots + 0x10);
            }
            *(s32*)(gMusicStreamBlocks + 0x8C) = 0;
            AXFreeVoice(*(u8**)(gVoiceSlots + 0x0));
            *(s32*)(gVoiceSlots + 0x0) = 0;
            *(s32*)(gVoiceSlots + 0x4) = 0;
        }
        if (gDspDataRaw[0] != NULL) {
            MEMFreeToAllocator(&gSysAllocator, gDspDataRaw[0]);
        }
        gDspDataAligned[0] = 0;
        gDspDataRaw[0] = NULL;
        *(s32*)(gMusicStreamBlocks + 0x94) = 0;
    }
    if (gDspDataAligned[1] != 0) {
        if (*(s32*)(gVoiceSlots + 0x114) != 0) {
            if (*(u8*)(gVoiceSlots + 0x212) != 0) {
                AXARTRemoveSound(gVoiceSlots + 0x124);
            }
            *(s32*)(gMusicStreamBlocks + 0x90) = 0;
            AXFreeVoice(*(u8**)(gVoiceSlots + 0x114));
            *(s32*)(gVoiceSlots + 0x114) = 0;
            *(s32*)(gVoiceSlots + 0x118) = 0;
        }
        if (gDspDataRaw[1] != NULL) {
            MEMFreeToAllocator(&gSysAllocator, gDspDataRaw[1]);
        }
        gDspDataAligned[1] = 0;
        gDspDataRaw[1] = NULL;
        *(s32*)(gMusicStreamBlocks + 0x98) = 0;
    }
    gAudioBusy = saved2;
    gDspBufferSize = 0;
}

// 0x80203220
// Polls the pad connection: on a fresh connect starts the callback, and (once) creates the
// periodic audio-tick alarm; otherwise flags a pad error.
void Audio_PollPadConnection(void) {
    s32 err = 0;
    s32 r = WPADProbe(0, NULL);
    if (r == 0) {
        if (*(s32*)(gWpadSpeakerStates + 0x24) == 6) {
            *(s32*)(gWpadSpeakerStates + 0x24) = 0;
            *(s32*)(gWpadSpeakerStates + 0x24) = 1;
            WPADControlSpeaker(0, 1, (void*)Audio_WpadSpeakerResultCallback);
        }
    } else if (r != -1) {
        err = 1;
    }
    if (err == 0) {
        if (lbl_805FBAB8 == 0) {
            OSCreateAlarm(gAudioAlarm);
            OSTime now = OSGetTime();
            u32 timer = OSGetBusClock() >> 2;
            u32 ms = (u32)(((u64)0x431BDE83u * timer) >> 32) >> 15;
            u32 period = (u32)(((u64)0x10624DD3u * (u32)(ms * 0x65B9ABu)) >> 32) >> 9;
            OSSetPeriodicAlarm(gAudioAlarm, ms, now, (OSTime)period, (void*)Audio_AlarmCallback, 0x10624DD3u);
            lbl_805FBAB8 = 1;
        }
    } else {
        (*(u8*)&lbl_805FBAC4) = 1;
    }
}

// 0x8020BC50
// Sets up the four object pools inside gMusicNameBuffer (element size and count per pool).
void AudioPools_StaticInit(void) {
    __construct_array(gMusicNameBuffer + 0x80, (void (*)(void))fn_8020A958, (void (*)(void*, s32))0, 0x28, 0x100);
    __construct_array(gMusicNameBuffer + 0x2C80, (void (*)(void))fn_80052638, (void (*)(void*, s32))0, 0xC, 4);
    __construct_array(gMusicNameBuffer + 0x2CB0, (void (*)(void))fn_80052638, (void (*)(void*, s32))0, 0xC, 4);
    __construct_array(gMusicNameBuffer + 0x2CE0, (void (*)(void))fn_80052638, (void (*)(void*, s32))0, 0xC, 4);
}
}

extern "C" {
u8*   GetGlobalSettings(void);                                    // 0x80143A04

s32   PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);    // 0x80209ABC

s32   ZoneIsLoaded(void* world, s32 zone);

void* MemAllocCounted(s32 n);                                         // 0x801D40E0

extern u8   gWorldState[];          // 0x803E6D00

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)
}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C

extern "C" {
void PortSoundLogGroup(u32 hash, const void* group);   // PC port (port_sound_log.cpp)

u8*     AudioListeners_Reset(u8* v);

// Callees and small externs (prototypes copied from their definitions where they exist).

s32   AXRmtGetSamples(s32 a, u8* buf, s32 len);                         // 0x80259B70

s32   AXRmtAdvancePtr(s32 a);                                           // 0x80259C34

void  WENCGetEncodeData(u8* dst, s32 a, u8* src, s32 len, u8* out);       // 0x8026B174

s32   WPADCanSendStreamData(s32 a);                                           // 0x80274F80

s32   WPADSendStreamData(s32 a, u8* buf, s32 len);                         // 0x80275004

extern u8   lbl_8051E630[];       // 0x8051E630 (0x28-byte buffer)

// Lazily creates the shared voice SFX handle (gVoiceSfxHandle) on first use.
static void VoiceSfxEnsureHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

extern "C" {
// 0x8010FA4C
// Plays sound a0 on the voice channel. Returns 0 without playing if the sound is flagged (bit 0
// of +0x5).
s32 PlaySoundEffect(u32 a0) {
    u8* snd = (u8*)(uintptr_t)a0;
    if (snd != NULL && (snd[0x5] & 1)) return 0;
    VoiceSfxEnsureHandle();
    return PlaySoundAt((u8*)snd, 0, NULL, 0);
}

// 0x8010FAC8
// Like PlaySoundEffect, but first stores a1 (low byte) at +0x2E of the sound.
s32 PlaySoundEffectWithEffect(u32 a0, s32 a1) {
    u8* snd = (u8*)(uintptr_t)a0;
    if (snd != NULL) {
        if (snd[0x5] & 1) return 0;
        snd[0x2E] = (u8)a1;
    }
    VoiceSfxEnsureHandle();
    return PlaySoundAt((u8*)snd, 0, NULL, 0);
}

// 0x80202CAC
// Audio alarm callback: re-syncs the saved voice count (pause/resume) under the busy flag,
// reads a 0x28-byte block and, when record 0 is active, advances its state machine.
void Audio_AlarmCallback(void) {
    s32 did = 0;
    if (gUnpausedLoopVoices != gUnpausedLoopVoicesSaved) {
        if (gUnpausedLoopVoices == 0) {
            s32 saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(0, 2, 0) == 0) gUnpausedLoopVoicesSaved = gUnpausedLoopVoices;
            gAudioBusy = saved;
        } else if (gUnpausedLoopVoices >= 1 && gUnpausedLoopVoicesSaved == 0) {
            s32 saved = gAudioBusy;
            gAudioBusy = 1;
            if (WPADControlSpeaker(0, 3, 0) == 0) gUnpausedLoopVoicesSaved = gUnpausedLoopVoices;
            gAudioBusy = saved;
        }
    }
    if (AXRmtGetSamples(0, lbl_8051E630, 0x28) == 0x28) {
        did = 1;
        if (*(u8*)gWpadSpeakerStates != 0) {
            u8 sp8[0x14];
            s32 level = OSDisableInterrupts();
            if (WPADCanSendStreamData(0) != 0) {
                s32 st = *(s32*)(gWpadSpeakerStates + 0x24);
                if (st == 3 || st == 4) {
                    s32 flag = 1;
                    if (st == 3) {
                        *(s32*)(gWpadSpeakerStates + 0x24) = 4;
                        flag = 0;
                    }
                    WENCGetEncodeData(gWpadSpeakerStates + 1, flag, lbl_8051E630, 0x28, sp8);
                    WPADSendStreamData(0, sp8, 0x14);
                }
            }
            OSRestoreInterrupts(level);
        }
    }
    if (did != 0) AXRmtAdvancePtr(0x28);
}

// Pauses the audio manager and does the per-frame audio housekeeping: bumps its pause
// counter, drops the looping voice count (and remembers it when it was zero), clamps
// the gWpadSpeakerStates record to 6 and releases the pending object.
// 0x802030A8
void Audio_PauseForHomeMenu(void) {
    s32 saved;

    AudioSetPaused(gAudio, 1);
    *(u8*)(gAudio + 0x29) = 0;
    *(s32*)(gAudio + 0x2B4) = *(s32*)(gAudio + 0x2B4) + 1;
    if (gUnpausedLoopVoices == 0) {
        saved = gAudioBusy;
        gAudioBusy = 1;
        if (WPADControlSpeaker(0, 2, 0) == 0) {
            gUnpausedLoopVoicesSaved = gUnpausedLoopVoices;
        }
        gAudioBusy = saved;
    }
    if (*(s32*)(gWpadSpeakerStates + 0x24) > 0) {
        *(s32*)(gWpadSpeakerStates + 0x24) = 6;
    }
    if (lbl_805FBAB8 != 0) {
        fn_80234418(gAudioAlarm);
        lbl_805FBAB8 = 0;
    }
}

// 0x80209E70
// Plays the sound with the given id: searches the current zone, then the type-6 entries of the
// world list, then the remaining zones for the sound group, picks a random variation, sets its
// volume byte and plays it. Returns -1 if the sound id is unknown.
s32 PlaySound(u32 hash, s32 a, s32 posArg, s32 b, s32 unused, s32 vol) {
    const void* pos = (const void*)posArg;
    u8* grp = NULL;
    s32 n;
    s32 lim;
    s32 i;
    n = *(s32*)(GetGlobalSettings() + 0x4c);
    n += *(s32*)(GetGlobalSettings() + 0x34);
    n += *(s32*)(GetGlobalSettings() + 0x50);
    n += *(s32*)(GetGlobalSettings() + 0x54);
    n += *(s32*)(GetGlobalSettings() + 0x58);
    n += *(s32*)(GetGlobalSettings() + 0x5c);
    n += *(s32*)(GetGlobalSettings() + 0x60);
    n += *(s32*)(GetGlobalSettings() + 0x64);
    n += *(s32*)(GetGlobalSettings() + 0x38);
    n += *(s32*)(GetGlobalSettings() + 0x3c);
    n += *(s32*)(GetGlobalSettings() + 0x40);
    n += *(s32*)(GetGlobalSettings() + 0x44);
    n += *(s32*)(GetGlobalSettings() + 0x48);
    if (*(s32*)(gWorldState + 0xb4) == 0) n = 0;
    if (ZoneIsLoaded(gWorldState, 0)) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1a4);
        if (zone) {
            grp = *(u8**)(zone + 0x110);
            while (grp && *(u32*)grp != hash) grp = *(u8**)(grp + 0x34);
        }
    }
    u8* ent = *(u8**)(gWorldState + 0xb0);
    for (i = 0; i < n && grp == NULL; i++, ent += 0x30) {
        if (*(s32*)(ent + 4) == 6) {
            grp = *(u8**)(*(u8**)(ent + 0x28) + 0x110);
            while (grp && *(u32*)grp != hash) grp = *(u8**)(grp + 0x34);
        }
    }
    if (grp == NULL) {
        s32 z = *(s32*)(GetGlobalSettings() + 0x6c);
        z = *(s32*)(GetGlobalSettings() + 0x68) + z;
        z += *(s32*)(GetGlobalSettings() + 0x70);
        z += *(s32*)(GetGlobalSettings() + 0x74);
        z += *(s32*)(GetGlobalSettings() + 0x78);
        z += *(s32*)(GetGlobalSettings() + 0x7c);
        z += 1;
        s32 t0 = *(s32*)(GetGlobalSettings() + 0x68);
        s32 t1 = *(s32*)(GetGlobalSettings() + 0x88);
        s32 t2 = *(s32*)(GetGlobalSettings() + 0x6c);
        t1 += t0;
        s32 t3 = *(s32*)(GetGlobalSettings() + 0x70);
        t1 = t2 + t1;
        s32 t4 = *(s32*)(GetGlobalSettings() + 0x74);
        t1 = t3 + t1;
        s32 t5 = *(s32*)(GetGlobalSettings() + 0x78);
        t4 = t4 + t1;
        s32 t6 = *(s32*)(GetGlobalSettings() + 0x7c);
        t5 = t5 + t4;
        s32 t7 = *(s32*)(GetGlobalSettings() + 0x80);
        t5 = t6 + t5;
        lim = *(s32*)(GetGlobalSettings() + 0x84) + (t7 + t5);
        for (; z <= lim && grp == NULL; z++) {
            if (ZoneIsLoaded(gWorldState, z)) {
                u8* zone = *(u8**)(*(u8**)gWorldState + 0x1a4) + z * gZoneResourceSize;
                if (zone) {
                    grp = *(u8**)(zone + 0x110);
                    while (grp && *(u32*)grp != hash) grp = *(u8**)(grp + 0x34);
                }
            }
        }
    }
    PortSoundLogGroup(hash, grp);   // PC port: PORT_SOUND_LOG
    if (grp == NULL) return -1;
    u32 cnt = *(u32*)(grp + 0x2c);
    u8* snd;
    if (cnt == 0) {
        snd = NULL;
    } else {
        u32 idx = FloatToU32((f32)cnt * (2.3283064e-10f * (f32)RandomU32()));
        if (idx == cnt) idx -= 1;
        *(u32*)(grp + 0x30) = idx;
        snd = *(u8**)(grp + 4 + idx * 4);
    }
    if (snd) *(u8*)(snd + 0x2e) = (u8)vol;
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h) {
            for (s32 j = 0; j < 0x80; j++) gAudioIdentityTable[j] = j;
            for (s32 j = 0; j < 4; j++) {
                u8 v0[12], v1[12], v2[12];
                Vec3Fill(v0, 0.0f);
                Vec3Fill(v1, 0.0f);
                Vec3Fill(v2, 0.0f);
                gListenerPosValid[j] = 0;
            }
        }
        gVoiceSfxHandle = h;
    }
    return PlaySoundAt((u8*)snd, a, (u8*)pos, b);
}
}

extern "C" {
extern u8   gScriptCtx[];               // 0x803C4298 (level info block)

void  SoundVoice_SetVolumeRamp(u8* obj, f32 a, f32 b, f32 c, f32 d);         // 0x80200494 (args in f1..f4, none in r4)

extern f32  gCameraAngleOverride;           // 0x805F9968 (camera angle override, 90.0 = unset)

f64   fn_8033F1F4(f64 x);                                          // 0x8033F1F4 (acos)

extern u8  gListenerPos[];    // 0x8055C978 (Vec3 listener positions, 12 bytes per id)

void        Audio_StopAllSlots(u8* audio);                         // 0x801FF47C

extern f32 gScreenWidthScale;                      // 0x805FBA80 (screen width scale)

extern f32 lbl_80600314;                      // 0x80600314 (float constant)
}

// gScreenWidth is declared at file scope with C++ linkage in catch_minigame.cpp.
extern "C++" s32 gScreenWidth;

extern "C" {
void  __register_global_object(void* obj, void (*dtor)(void*), void* handle);    // 0x8032EFC8

void  fn_801B4028(u8* p);                   // asm passes one pointer (leaf decl says void(void))

void  fn_801BF36C(u8* p);

void  fn_801C37F4(u8* p);

void  fn_801C7614(u8* p);

void  fn_801C763C(u8* p);

void  AudioSystem_ResetState(u8* p);

u8*   fn_801FCF74(u8* p, s32 del);

void  fn_8020441C(u8* p);

u8*   fn_801EF894(u8* p);

u8*   fn_801D57FC(u8* p, s32 del);

u8*   fn_80204430(u8* p, s32 del);

extern u8  lbl_8047C630[];                  // global object block

extern f32 lbl_805FFE90;

extern f32 lbl_805FFE94;

extern f32 lbl_805FFE98;

extern f32 lbl_805FFE9C;
}

extern f32 gMusicDuckLevel;

extern f32 lbl_80600488;

extern f32 lbl_8060048C;

extern "C" s32 PlaySound(u32, s32, s32, s32, s32, s32);

extern "C" void SoundVoiceHandle_Release(s32);


extern u8 gSfxPaused;

extern s32 gLoopingGroupSoundHandle;

// Normalizes in[0..2] into out[0..2]; a zero-length vector gives zeros (original: frsqrte plus two
// Newton steps).
static void Normalize3(const f32* in, f32* out) {
    f32 l2 = (in[0] * in[0] + in[1] * in[1]) + in[2] * in[2];
    if (l2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(l2);
        out[0] = in[0] * inv;
        out[1] = in[1] * inv;
        out[2] = in[2] * inv;
    }
}

// Clamped arccos converted to the original's angle units (acos * 2/pi * pi/2 = radians).
static f32 AngleFromDot(f32 d) {
    f32 c = d;
    if (d < -1.0f) c = -1.0f;
    else if (d > 1.0f) c = 1.0f;
    return 1.5707964f * (0.63661975f * (f32)fn_8033F1F4((f64)c));
}

extern "C" {
// 0x800DB944
// Copies the position (3 floats) of the current entry of the level info block into arg0.
// Returns 1 when a block is present, 0 otherwise.
s32 CameraObject_GetPosition(f32* out, u8* obj) {
    u8* p = *(u8**)(gScriptCtx + 0x4);
    if (p == NULL) {
        return 0;
    }
    p = *(u8**)(p + 0x4);
    out[0] = *(f32*)(p + 0x0);
    out[1] = *(f32*)(p + 0x4);
    out[2] = *(f32*)(p + 0x8);
    return 1;
}
}

// 0x801B62A4
// Returns the word at +0x4 of a3, or 0 when a3 is NULL.
extern "C" s32 fn_801B62A4(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return *(s32*)(a3 + 0x4);
}

// 0x801B62C8
// Returns the halfword at +0x32 of the object that the pointer at +0x4 refers to.
extern "C" u32 fn_801B62C8(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0x32);
}

extern "C" {
// 0x801D56A4
// Initializes the global object block at lbl_8047C630 (+0x10 subobject) and registers its
// destructors and sub-objects with the global-constructor runtime.
void fn_801D56A4(void) {
    u8* base = lbl_8047C630;
    u8* o = base + 0x10;

    *(f32*)(o + 0xBC) = lbl_805FFE90;
    *(s32*)(o + 0xC4) = 0;
    *(f32*)(base + 0x10) = lbl_805FFE94;
    *(f32*)(o + 0x4) = lbl_805FFE94;
    *(f32*)(o + 0x8) = lbl_805FFE94;
    *(f32*)(o + 0xC) = lbl_805FFE94;
    *(f32*)(o + 0x1C) = lbl_805FFE90;
    *(f32*)(o + 0x20) = lbl_805FFE90;
    *(f32*)(o + 0x24) = lbl_805FFE90;
    *(f32*)(o + 0x28) = lbl_805FFE90;
    *(f32*)(o + 0x2C) = lbl_805FFE90;
    *(f32*)(o + 0x30) = lbl_805FFE90;
    *(f32*)(o + 0x34) = lbl_805FFE90;
    *(f32*)(o + 0x38) = lbl_805FFE90;
    *(f32*)(o + 0x3C) = lbl_805FFE90;
    *(u8*)(o + 0x40) = 0;
    *(f32*)(o + 0x50) = lbl_805FFE90;
    *(f32*)(o + 0x54) = lbl_805FFE90;
    *(f32*)(o + 0x58) = lbl_805FFE90;
    *(f32*)(o + 0x5C) = lbl_805FFE90;
    *(f32*)(o + 0x60) = lbl_805FFE98;
    *(f32*)(o + 0x64) = lbl_805FFE9C;
    *(f32*)(o + 0x68) = lbl_805FFE9C;
    *(s32*)(o + 0x78) = 0;
    *(s32*)(o + 0x70) = 0;
    *(s32*)(o + 0x80) = 0;
    __register_global_object(o, (void (*)(void*))fn_801D57FC, base);
    fn_801C7614(base + 0x100);
    fn_801C763C(base + 0x130);
    fn_801BF36C(base + 0x160);
    fn_801C37F4(base + 0x17C);
    fn_801B4028(base + 0x1A8);
    AudioSystem_ResetState(base + 0x1C0);
    __register_global_object(base + 0x1C0, (void (*)(void*))fn_801FCF74, base + 0x1B4);
    fn_8020441C(gMoviePlayer);
    __register_global_object(gMoviePlayer, (void (*)(void*))fn_80204430, base + 0x484);
    __construct_array(base + 0x490, (void (*)(void))fn_801EF894, (void (*)(void*, s32))0, 0x394, 2);
}
}

// 0x801DC1AC
void PlayGlobalSound(u32 a3) {  // lint:ok callers ignore the result of PlaySoundAt
    PlaySoundAt((u8*)((void*)(uintptr_t)a3), 0, 0, 0);
}

// 0x801DC1BC
void PlayGlobalSoundWithEffect(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySoundAt
    *(u8*)((u8*)(uintptr_t)a3 + 0x2E) = (u8)a4;
    PlaySoundAt((u8*)((void*)(uintptr_t)a3), 0, 0, 0);
}

// 0x801DC224
void PlayGlobalGroupSound_NoLoad(u32 a3) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, 0);
}

// 0x801DC298
void StopGlobalLoopingGroupSound(void) {
    if (gLoopingGroupSoundHandle == -1) return;
    SoundVoiceHandle_Release(gLoopingGroupSoundHandle);
}

// 0x801DC2AC
void PlayGlobalGroupSoundWithEffect_NoLoad(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, a4 & 0xFF);
}

extern "C" {
// Stores the half-width-style scale: screen width times a float constant.
// 0x801FCD64
void UpdateScreenWidthScale(void) {
    gScreenWidthScale = (f32)gScreenWidth * lbl_80600314;
}
}

// 0x802044B8
// Stores f1 at +0x0.
extern "C" void fn_802044B8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x80208CE8
extern "C" u8* fn_80208CE8(void) { return *(u8**)lbl_805FBBA0; }

extern "C" {
// 0x80208D00
// Orients the object (arg0) towards the nearest valid listener: picks the listener closest to
// the object, builds yaw / pitch angles from its forward and up vectors plus a distance-based
// strength (log scale), then calls SoundVoice_SetVolumeRamp with them.
void fn_80208D00(u8* arg0, void* arg1, void* arg2) {
    if (arg0 == NULL || arg1 == NULL || arg2 == NULL) {
        return;
    }
    f32* pos = (f32*)gListenerPos;
    f32* fwdTab = (f32*)gListenerForward;
    f32 ox = *(f32*)(arg0 + 0x18);
    f32 oy = *(f32*)(arg0 + 0x1C);
    f32 oz = *(f32*)(arg0 + 0x20);

    f32 fwd[3] = {fwdTab[0], fwdTab[1], fwdTab[2]};
    f32 dir[3] = {ox - pos[0], oy - pos[1], oz - pos[2]};
    s32 best = 0;
    for (s32 i = 1; i < 4; i++) {
        if (gListenerPosValid[i] != 0) {
            f32* p = pos + i * 3;
            f32 d[3] = {ox - p[0], oy - p[1], oz - p[2]};
            f32 bestL2 = (dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2];
            f32 newL2 = (d[0] * d[0] + d[1] * d[1]) + d[2] * d[2];
            if (newL2 < bestL2) {
                best = i;
                fwd[0] = fwdTab[i * 3 + 0];
                fwd[1] = fwdTab[i * 3 + 1];
                fwd[2] = fwdTab[i * 3 + 2];
                dir[0] = d[0];
                dir[1] = d[1];
                dir[2] = d[2];
            }
        }
    }

    // Distance and unit direction to the listener (negative squared length leaves the length at 0).
    f32 l2 = (dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2];
    f32 dist = 0.0f;
    if (l2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        if (l2 > 0.0f) {
            dist = sqrtf(l2);
        }
        f32 inv = 1.0f / dist;
        dir[0] *= inv;
        dir[1] *= inv;
        dir[2] *= inv;
    }

    f32 fn_[3];
    Normalize3(fwd, fn_);
    f32 up[3];
    Normalize3((f32*)(gListenerUp + best * 12), up);

    // right = fwd x up, up2 = right x fwd
    f32 right[3] = {fn_[1] * up[2] - fn_[2] * up[1], fn_[2] * up[0] - fn_[0] * up[2],
                    fn_[0] * up[1] - fn_[1] * up[0]};
    f32 up2[3] = {right[1] * fn_[2] - right[2] * fn_[1], right[2] * fn_[0] - right[0] * fn_[2],
                  right[0] * fn_[1] - right[1] * fn_[0]};

    // Yaw: direction with its up2 component removed, angle to forward.
    f32 dotUp = dir[2] * up2[2] + (dir[0] * up2[0] + dir[1] * up2[1]);
    f32 flat[3] = {dir[0] - up2[0] * dotUp, dir[1] - up2[1] * dotUp, dir[2] - up2[2] * dotUp};
    f32 n1[3];
    Normalize3(flat, n1);
    f32 yaw = AngleFromDot(fn_[2] * n1[2] + (fn_[0] * n1[0] + fn_[1] * n1[1]));
    if (fn_[0] * n1[1] - fn_[1] * n1[0] > 0.0f) {
        yaw = -yaw;
    }

    // Pitch: direction with its right component removed, angle to forward.
    f32 dotRight = dir[2] * right[2] + (dir[0] * right[0] + dir[1] * right[1]);
    f32 flat2[3] = {dir[0] - right[0] * dotRight, dir[1] - right[1] * dotRight,
                    dir[2] - right[2] * dotRight};
    f32 n2[3];
    Normalize3(flat2, n2);
    f32 pitch = AngleFromDot(fn_[2] * n2[2] + (fn_[0] * n2[0] + fn_[1] * n2[1]));
    if (fn_[0] * n2[1] - fn_[1] * n2[0] > 0.0f) {
        pitch = -pitch;
    }

    // Strength from the distance between the object's range limits (+0x3C near, +0x40 far).
    f32 nearD = *(f32*)(arg0 + 0x3C);
    f32 t = 1.0f + (-1.0f * ((dist - nearD) / (*(f32*)(arg0 + 0x40) - nearD)));
    f32 s = 0.0f;
    if (t >= 0.0f) {
        s = (t <= 1.0f) ? t : 1.0f;
    }
    f32 strength;
    if (s > -0.0001f && s < 0.0001f) {
        strength = 400.0f;
    } else {
        f32 ln2a = (f32)fn_8033F204(2.0);
        f32 base = (f32)fn_8033F204((f64)2.718281f) / ln2a;
        f32 ln2b = (f32)fn_8033F204(2.0);
        f32 lg = ((f32)fn_8033F204((f64)s) / ln2b) / base;
        strength = 40.0f * ((10.0f * lg) / -6.0f);
        if (strength > 400.0f) strength = 400.0f;
    }
    SoundVoice_SetVolumeRamp(arg0, yaw, pitch, dist, strength);
}

// 0x802095B0
// Computes the camera-relative orientation for a listener slot of type 1/4..7 (sets the two
// output scales and calls SoundVoice_SetVolumeRamp with the angle) or fetches a position for type 3.
// Returns 1 if an argument or lookup is missing, else 0.
s32 fn_802095B0(u8* arg0, void* arg1, void* arg2, void* arg3) {
    f32* outA = (f32*)arg1;
    f32* outB = (f32*)arg2;
    s32 sp8;

    if (arg0 == NULL || arg1 == NULL || arg2 == NULL || arg3 == NULL) {
        return 1;
    }
    s32 type = *(s32*)(arg0 + 0x10);
    if (type == 1 || (u32)(type - 4) <= 3U) {
        f32 angle = 0.0f;
        if (gCameraAngleOverride != 90.0f) {
            angle = gCameraAngleOverride;
        } else {
            switch (gSoundMode) {
            case 1:
                angle = 45.0f;
                break;
            case 2:
                angle = 60.0f;
                break;
            }
        }
        switch (type) {
        case 1:
            *outA = 0.5f;
            *outB = 0.5f;
            break;
        case 4:
        case 6:
            SoundVoice_SetVolumeRamp(arg0, 0.017453292f * -angle, 0.0f, 1.0f, 0.0f);
            *outA = 1.0f;
            *outB = 0.0f;
            break;
        case 5:
        case 7:
            if (gSoundMode == 0) {
                SoundVoice_SetVolumeRamp(arg0, 0.017453292f * angle, 0.0f, 10000.0f, 0.0f);
            } else {
                SoundVoice_SetVolumeRamp(arg0, 0.017453292f * angle, 0.0f, 1.0f, 0.0f);
            }
            *outA = 0.0f;
            *outB = 1.0f;
            break;
        }
    } else {
        if (type == 3) {
            sp8 = *(s32*)(arg0 + 0x44);
            u8* anim = (u8*)EntityHandle_Resolve(&sp8, 0);
            if (anim == NULL) return 1;
            f32* pos = *(f32**)(anim + 0x4);
            if (pos == NULL) return 1;
            *(f32*)(arg0 + 0x18) = pos[0];
            *(f32*)(arg0 + 0x1C) = pos[1];
            *(f32*)(arg0 + 0x20) = pos[2];
        }
        if ((u32)(*(s32*)(arg0 + 0x10) - 2) <= 1U) {
            fn_80208D00(arg0, arg1, arg2);
        }
    }
    return 0;
}

// 0x802097CC
// Calls the object's override function pointer (+0x54) if set, else the default fn_802095B0.
s32 SoundVoice_UpdatePosition(u8* obj, f32* a, f32* b, f32* c, f32 t) {
    typedef s32 (*Override)(u8*, f32*, f32*, f32*, f32);
    Override fn = *(Override*)(obj + 0x54);
    if (fn) return fn(obj, a, b, c, t);
    return fn_802095B0(obj, a, b, c);
}
}

// 0x802097E4
extern "C" void Audio_SetMusicDuckLevel(f32 f1) {
    f32 lo = lbl_80600488;
    if (!(f1 < lo)) {
        f32 hi = lbl_8060048C;
        if (!(f1 > hi)) {
            gMusicDuckLevel = f1;
            return;
        }
        gMusicDuckLevel = hi;
        return;
    }
    gMusicDuckLevel = lo;
}

// 0x80209810
extern "C" void fn_80209810(void) {}

extern "C" {
// 0x8020A59C
void StopAllSFX(void) {
    f32 zero = lbl_806004F0;
    s32 i;
    for (i = 0; i < 0x100; i++) {
        u8* rec = gSoundVoiceRecords + i * 0x28;
        if (*(s32*)rec == 0) {
            continue;
        }
        if (*(s32*)(rec + 0x14) != -1) {
            Audio_FreeSlotByHandle(gAudio, *(s32*)(rec + 0x14));
            *(s32*)(rec + 0x14) = -1;
        }
        *(s32*)(rec + 0x0) = 0;
        *(s32*)(rec + 0x4) = gInvalidEntityHandle;
        *(f32*)(rec + 0x8) = zero;
        *(f32*)(rec + 0xC) = zero;
        *(f32*)(rec + 0x10) = zero;
        *(s32*)(rec + 0x14) = -1;
        *(f32*)(rec + 0x18) = zero;
        *(s32*)(rec + 0x20) = 0;
        *(s32*)(rec + 0x24) = 0;
        *(s32*)(rec + 0x1C) = -1;
    }
    Audio_StopAllSlots(gAudio);
}
}

// 0x8020A69C
void PauseSFX(u32 a3) {
    gSfxPaused = (u8)a3;
    AudioSetPaused(gAudio, (int)a3);
}

extern "C" void fn_802041B0(u8* p);

extern "C" {
void  fn_8020415C(u8* a3);                       // 0x8020415C

void  fn_8020418C(u8* a3);                       // 0x8020418C

extern f32 lbl_80600348;                         // 0x80600348 (float constant)
}

extern u8 lbl_80412BF8[];

// 0x8018E0C0
extern "C" u8* fn_8018E0C0(void) { return fn_801EF894(lbl_80412BF8); }

extern "C" {
// 0x801DDE14
void PlayLoopingSoundGroupFXWithEffect(void* a0, u32 a1, s32 a2, s32 a3) {
    if (a0 == NULL) return;
    (*(SoundGroupFn5*)(*(u8**)a0 + 0xAC))(a0, a1, 1, a2, a3);
}

// 0x80204080
// Initializes the global id pool slot and the two 0x20000-byte tables in lbl_804FDAA0 (their
// element constructors are fn_8020415C, fn_8020418C and fn_802041B0).
void fn_80204080(void) {
    u8* base = lbl_804FDAA0;
    u8* r31 = base + 0x20000;

    gSoundLoadHandle = IdPoolNext(gSirLoader);
    *(s32*)(r31 + 0x0) = 0;
    *(s32*)(r31 + 0x4) = 0;
    *(s32*)(r31 + 0x8) = 0;
    *(f32*)(r31 + 0xC) = lbl_80600358;
    *(f32*)(r31 + 0x10) = lbl_80600358;
    *(s32*)(r31 + 0x14) = 0;
    *(s32*)(r31 + 0x18) = 0;
    *(f32*)(r31 + 0x1C) = lbl_80600354;
    *(u8*)(r31 + 0x20) = 0;
    *(u8*)(r31 + 0x21) = 0;
    *(f32*)(r31 + 0x24) = lbl_806003D0;
    *(f32*)(r31 + 0x28) = lbl_80600348;
    __construct_array(r31 + 0x30, (void (*)(void))fn_8020415C, (void (*)(void*, s32))0, 0xC0, 2);
    __construct_array(base + 0x20C08, (void (*)(void))fn_8020418C, (void (*)(void*, s32))0, 0x114, 0x60);
    __construct_array(base + 0x27388, (void (*)(void))fn_802041B0, (void (*)(void*, s32))0, 0x58, 0x60);
}
}
