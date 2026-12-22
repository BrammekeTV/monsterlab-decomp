// Save-block bookkeeping / battle part helpers (0x8020xxxx, 0x8022xxxx).
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"

extern "C" void PortSoundLogRecord(const void* snd, s32 result);   // PC port (port_sound_log.cpp)
extern "C" {
u64   __shl2i(s32, s32, s32);                                   // 0x8032F9A0
u64   __shr2u(s32, s32, s32);                                   // 0x8032F9C4

u8*   fn_80208CE8(void);                                        // 0x80208CE8
void  Audio_SetMasterVolumeClamped(u8* audio, f32 v);                            // 0x801FFC04
s32   Music_StartByName(const char* name, s32 flag);                  // 0x8020AB5C
void  Audio_FreeSlotByHandle(u8* audio, s32 handle);                       // 0x801FF2A8 (audio voice release)
void  VoiceUpdateDistanceVolume(u8* voice, u8* arg);                          // 0x8020B1E0
s32 SoundVoiceRecord_Compare(u8* pa, u8* pb);                                        // 0x8020B548 (sort comparator)
void  fn_80336FE0(void* base, s32 n, s32 size, void* cmp);      // 0x80336FE0 (sort)
f64   fn_8033F20C(f64 x, f64 y);                                // 0x8033F20C (pow)
u32   RandomU32(void);                                          // 0x80143460
BOOL  ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408
void* EntityHandle_Resolve(void* anim, s32 a);                           // 0x801B7198
s32   Audio_PlayOnZoneChecked(u8* audio, void* desc);                       // 0x801FF154
s32   Audio_PlayOnZone(u8* audio, void* desc);                       // 0x801FF090
s32   Audio_StartSound(u8* audio, void* desc, s32 c);                // 0x801FE52C
void  Audio_SetSlotCallback(u8* audio, s32 handle, s32 v);                // 0x801FF6A4
void  Audio_UpdateMusicDuck(u8* audio, f32 a, f32 b);                     // 0x801FD95C

extern u8   gAudio[];                                           // audio manager
extern u8   gWorldState[];                                      // 0x803E6D00
extern u8   gMusicNameBuffer[];                                     // 0x80559CF8 (music name buffer)
extern u8   gSoundVoiceRecords[];                                     // 0x80559D78 (0x28-byte audio voice records)
extern s32  gAudioIdentityTable[];                                     // 0x8055C578 (voice order table, 256 entries)
extern f32  gMusicFadeDuration;                                       // 0x805F9970
extern f32  gMusicFadeTimeLeft;                                       // 0x805F9974
extern f32  gMusicLevelClamped;                                       // 0x805F9978
extern f32  gMusicFadeStartLevel;                                       // 0x805F997C
extern s32  gInvalidEntityHandle;                                       // 0x805FB6B8
extern u8   lbl_805FBBA8;                                       // 0x805FBBA8
extern u8   lbl_805FBBB1;                                       // 0x805FBBB1
extern u8   gMusicLoaded;                                       // 0x805FBBB3 (music enabled flag)
}

static const f32 kU32ToUnit = 2.3283064e-10f;   // 1 / 2^32

// Sound description handed to the audio manager.
struct VoiceDesc {
    s32 id;           // 0x00
    u8* obj;          // 0x04
    void* owner;      // 0x08
    f32 pitch;        // 0x0C
    f32 vol;          // 0x10
    s32 arg3;         // 0x14
    s32 flags;        // 0x18
    f32 f24;          // 0x1C
    u8 b28;           // 0x20
    u8 b29;           // 0x21
    f32 minDist;      // 0x24
    f32 maxDist;      // 0x28
};

// Frees the voice (if started) and clears the 0x28-byte voice record `v`.
static inline void VoiceClear(u8* v) {
    s32 h = *(s32*)(v + 0x14);
    if (h != -1) {
        Audio_FreeSlotByHandle(gAudio, h);
        *(s32*)(v + 0x14) = -1;
    }
    *(s32*)(v + 0x0) = 0;
    *(s32*)(v + 0x4) = gInvalidEntityHandle;
    *(f32*)(v + 0x8) = 0.0f;
    *(f32*)(v + 0xC) = 0.0f;
    *(f32*)(v + 0x10) = 0.0f;
    *(s32*)(v + 0x14) = -1;
    *(f32*)(v + 0x18) = 0.0f;
    *(s32*)(v + 0x24) = 0;
    *(s32*)(v + 0x20) = 0;
    *(s32*)(v + 0x1C) = -1;
}

static inline f32 Clamp01(f32 v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

extern "C" {

// 0x8020B5E8
// Per-frame audio update: fades the music volume, updates/clears the 256 voice records (records
// bound to an unloaded zone are dropped), sorts the voice order, starts up to 64 of the active
// voices that have no handle yet (random sound variant, volume and pitch jitter), pushes their
// volumes, frees every voice past the last active one, then ticks the audio manager.
void AudioUpdate(u8* arg0, f32 farg0, f32 farg1) {
    s32 i;
    s32 last = 0;
    u8* obj = fn_80208CE8();
    if (*(s32*)(obj + 0x8) != 0) {
        u8* o = fn_80208CE8();
        (*(void (**)(u8*))(o + 0x8))(o);
    }
    if (gMusicFadeTimeLeft >= 0.0f) {
        f32 t = gMusicFadeTimeLeft - farg1;
        gMusicFadeTimeLeft = t;
        if (t >= 0.0f) {
            gMusicLevelClamped = Clamp01(gMusicFadeStartLevel * (t / gMusicFadeDuration));
            Audio_SetMasterVolumeClamped(gAudio, gMusicLevelClamped);
        } else {
            gMusicLoaded = 0;
            Music_StartByName((const char*)gMusicNameBuffer, lbl_805FBBA8);
            gMusicLevelClamped = Clamp01(gMusicFadeStartLevel);
            Audio_SetMasterVolumeClamped(gAudio, gMusicLevelClamped);
        }
    }
    for (i = 0; i < 0x100; i++) {
        u8* v = gSoundVoiceRecords + i * 0x28;
        if (*(s32*)v != 0) {
            if ((*(s32*)(v + 0x24) & 2) && lbl_805FBBB1 == 0) {
                u32 w = *(u32*)(v + 0x4);
                u32 zone = (w >> 16) & 3;
                if (zone == 3) zone = (w >> 7) & 0x1FF;
                if (ZoneIsLoaded(gWorldState, (s32)zone) == 0) {
                    VoiceClear(gSoundVoiceRecords + ((i | 0x0AB00000) & 0xFFFFF) * 0x28);
                    continue;
                }
            }
            VoiceUpdateDistanceVolume(v, arg0);
        }
    }
    fn_80336FE0(gAudioIdentityTable, 0x100, 4, (void*)SoundVoiceRecord_Compare);
    for (i = 0; i < 0x40; i++) {
        s32 idx = gAudioIdentityTable[i];
        u8* v = gSoundVoiceRecords + idx * 0x28;
        if (*(f32*)(v + 0x18) != 0.0f) {
            last = i;
            if (*(s32*)(v + 0x14) == -1) {
                u8* snd = *(u8**)v;
                if (snd != NULL) {
                    f32 base = (f32)*(u8*)(snd + 6);
                    f32 jitter = (f32)*(u8*)(snd + 7);
                    u32 pick = FloatToU32(0.0f + (((f32)*(u8*)(snd + 4) - 0.0f) * (kU32ToUnit * (f32)RandomU32())));
                    u8* ent = snd + pick * 0x30;
                    f32 e = 2.0f + 12.0f * (base / 255.0f);
                    if (e < 2.0f) e = 2.0f;
                    else if (e > 14.0f) e = 14.0f;
                    f32 j = jitter / 255.0f;
                    f32 pw = (f32)fn_8033F20C(2.0, (f64)e) / 4096.0f;
                    f32 nj = -j;
                    s32 flags = *(s32*)(v + 0x24);
                    VoiceDesc d;
                    d.id = 0;
                    d.obj = NULL;
                    d.owner = NULL;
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
                    d.minDist = (f32)*(u8*)(ent + 0x15);
                    d.maxDist = (f32)*(u8*)(ent + 0x16);
                    d.pitch = *(f32*)(ent + 8);
                    d.vol = pw + (nj + ((j - nj) * (kU32ToUnit * (f32)RandomU32())));
                    d.arg3 = *(s32*)(v + 0x1C);
                    d.b28 = *(u8*)(ent + 0x2D);
                    d.flags = (s32)*(u8*)(ent + 0x14);
                    d.f24 = *(f32*)(ent + 0x10);
                    d.b29 = *(u8*)(ent + 0x2E);
                    if (flags & 2) {
                        s32 key = *(s32*)(v + 0x4);
                        d.owner = EntityHandle_Resolve(&key, 0);
                        if (d.owner != NULL) {
                            *(s32*)(v + 0x14) = Audio_PlayOnZoneChecked(gAudio, &d);
                        } else {
                            VoiceClear(gSoundVoiceRecords + ((idx | 0x0AB00000) & 0xFFFFF) * 0x28);
                        }
                    } else if (flags & 1) {
                        d.obj = v + 8;
                        *(s32*)(v + 0x14) = Audio_PlayOnZone(gAudio, &d);
                    } else {
                        *(s32*)(v + 0x14) = Audio_StartSound(gAudio, &d, 0);
                    }
                    PortSoundLogRecord(snd, *(s32*)(v + 0x14));   // PC port: PORT_SOUND_LOG
                }
            }
            s32 h = *(s32*)(v + 0x14);
            if (h != -1) Audio_SetSlotCallback(gAudio, h, *(s32*)(v + 0x20));
        }
    }
    for (i = last + 1; i < 0x100; i++) {
        u8* v = gSoundVoiceRecords + gAudioIdentityTable[i] * 0x28;
        s32 h = *(s32*)(v + 0x14);
        if (h != -1) {
            Audio_FreeSlotByHandle(gAudio, h);
            *(s32*)(v + 0x14) = -1;
        }
    }
    Audio_UpdateMusicDuck(gAudio, farg0, farg1);
}

}  // extern "C"
