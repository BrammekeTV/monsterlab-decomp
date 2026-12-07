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

extern u8   lbl_805F98C1;           // 0x805F98C1

extern u8*  gDspDataAligned[2];        // 0x805FBB80 (aligned DSP data per slot)

extern u8*  gDspDataRaw[2];        // 0x805FBB88 (raw DSP allocation per slot)

extern s32  lbl_805FBB90;           // 0x805FBB90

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

void  fn_8020B068(s32 a3);                                        // 0x8020B068

extern f32  gMusicVolumeScale;           // 0x805F81F0 (music volume/scale)
}

extern "C++" void  MusicRequest(const char* name, u8 loop);   // 0x8000FA04

extern "C" {
extern u8   gVoiceSlots[];            // 0x8051E6A8 (sound voices, 0x114 each)

extern u8   gSoundTable[];            // 0x80524E28 (sound table entries, 0x58 each, 0x60 of them)

extern s32  gUnpausedLoopVoices;              // 0x805FBABC (count of unpaused looping voices)

extern s32  gAudioBusy;              // 0x805FBAE0 (audio busy flag)

s32 Music_StartByName(const char* name, s32 flag);                                         // 0x8020AB5C

extern char gMusicNameBuffer[];              // 0x80559CF8 (music name buffer, 0x80 bytes)

extern f32 lbl_805F9970;                 // 0x805F9970

extern f32 lbl_805F9974;                 // 0x805F9974

extern f32 gMusicLevelClamped;                 // 0x805F9978

extern f32 lbl_805F997C;                 // 0x805F997C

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

s32    fn_801E5F48(u8* pool, const char* name, u32 hash);

extern const char gSirNameFormat[];

extern const char lbl_8036C8B8[];

extern const char lbl_8036C8C8[];

extern u8  gSoundVoiceRecords[];

extern u8  lbl_803865F0[];          // 0x803865F0 (string table)

extern const char lbl_805F98E4[];   // 0x805F98E4 (".dsp")

extern u8  lbl_805FBAA4;            // 0x805FBAA4

extern u8* lbl_805FBB94;            // 0x805FBB94

extern u8* lbl_805FBB98;            // 0x805FBB98

extern u32 lbl_805FBB9C;            // 0x805FBB9C

s32   fn_800DB944(f32* out, u8* obj);                           // 0x800DB944

void* EntityHandle_Resolve(void* anim, s32 a);                           // 0x801B7198
}

extern f32 lbl_806004F4;              // 0x806004F4 (upper volume bound)

extern "C" {
void SoundVoice_SetVolume(u8* audio, s32 id, f32 v);                      // 0x8020001C (tail call target, return type assumed void)
}

extern "C" f32 fn_801FFC48(void);  // 0x801FFC48

extern "C" f32 fn_801FFF1C(void);  // 0x801FFF1C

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
    fn_8020B068(flag);
}

// 0x80109278
// Loads a named shared voice file into dst; returns the pool id when the name is not registered.
void* VoiceLoadShared(u8* name, void* dst, s32 size) {
    char buf[0x80];
    u32 hash;
    s32 found;

    IdPoolNext(gSirLoader);
    hash = StringHash((const char*)name);
    found = fn_801E5F48(gSirLoader, lbl_8036C8C8, hash);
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
// Loads "<name>.dsp" for music stream 'slot' (0/1) into an aligned buffer. With lbl_805F98C1 set the file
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
    if (lbl_805F98C1 != 0) {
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
    lbl_805FBB90 = 0x10020;
    u8* mem = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x10020);
    gDspDataRaw[slot] = mem;
    if (mem == NULL) return -1;
    memset(mem, 0, lbl_805FBB90);
    u8* aligned = (u8*)(((uintptr_t)gDspDataRaw[slot] + 0x1F) & ~(uintptr_t)0x1F);
    *(u8**)(gMusicStreamBlocks + slot * 4 + 0x94) = aligned;
    gDspDataAligned[slot] = aligned;
    *(u16*)(gMusicStreamBlocks + 0x78) = 0;
    *(s32*)(gMusicStreamBlocks + 0x7C) = 0;
    if (lbl_805F98C1 != 0) {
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
    if (lbl_805F98C1 != 0) {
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
    lbl_805FBB9C = 0x10020;
    lbl_805FBB98 = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0x10020u);
    if (lbl_805FBB98 == NULL) return -1;
    memset(lbl_805FBB98, 0, lbl_805FBB9C);
    s32 size = *(s32*)(gMusicStreamBlocks + 0xF4);
    *(s16*)(gMusicStreamBlocks + 0x138) = 0;
    u8* aligned = (u8*)(((uintptr_t)lbl_805FBB98 + 0x1F) & ~(uintptr_t)0x1F);
    lbl_805FBB94 = aligned;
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
    if (lbl_805F9974 >= lbl_806004F0) {
        strncpy(gMusicNameBuffer, name, 0x7F);
        gMusicNameBuffer[0x7F] = 0;
    } else {
        if (volume <= lbl_806004F0) return 0;
        lbl_805F9970 = volume;
        lbl_805F9974 = volume;
        strncpy(gMusicNameBuffer, name, 0x7F);
        gMusicNameBuffer[0x7F] = 0;
        lbl_805F997C = gMusicLevelClamped;
    }
    return 1;
}
}

// 0x8020B05C
extern "C" f32 AudioGetMusicVolume(void) {
    return fn_801FFC48();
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
extern "C" f32 fn_8020B154(void) {
    return fn_801FFF1C();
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
    if (fn_800DB944(lst, arg1) == 0) {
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
extern "C" void fn_801FFC50(u8*, s32);
extern "C" void fn_802014D4(u8*, s32);
extern "C" void fn_801FCFB4(u8*);
extern u8 lbl_805FBBA0[];

// 0x8020A680
extern "C" void fn_8020A680(void) { Audio_StopUnprotectedSlots(gAudio); }

// 0x8020B068
extern "C" void fn_8020B068(s32 a3) { fn_801FFC50(gAudio, a3); }

// 0x8020B1D4
extern "C" void fn_8020B1D4(s32 a3, s32 a4) { fn_802014D4(gAudio, a4); }

// Stores its argument in the cell lbl_805FBBA0 and then runs fn_801FCFB4 on the audio object.
// 0x80208CF0
extern "C" void fn_80208CF0(s32 a3) {
    *(s32*)lbl_805FBBA0 = a3;
    fn_801FCFB4(gAudio);
}

extern "C" void fn_802005EC(u8*, u32, s32);

// 0x8020B1C8
extern "C" void AudioPlaySoundByHash(s32 a3, s32 a4, s32 a5) { fn_802005EC(gAudio, a4, a5); }
