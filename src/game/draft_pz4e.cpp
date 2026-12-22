// Missing functions batch pz4e: animation track blend, ray vs sphere / box tests, interpolation
// task setup, compound-task creation, audio fade finish, sound-name dispatch, ...
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

void  SleepMicroseconds(int unused, u32 us);                                      // 0x80142818
u32   StringHash(const char* s);
void  FlushDataCache(u8* base, s32 size);                                            // 0x80142ED0

s32 PlayEffectTask_Update(u8* arg0);                                           // 0x801B8474 (task update callback; signature not checked)
void  EntityHandle_Pack(u8* p, u8* target);                                             // 0x801B72A0

s32   ZoneEffectsTask_Callback(u8* p, f32 dt);                                                 // 0x800E2F10
BOOL  Task_IsValidId(u8* base, u16* id);                                             // 0x801E7460
void  TaskList_AddHead(u8* out, u8* slot, u8* obj, u8* anim);                          // 0x801E86FC
void  TaskList_AddTail(void* out, void* list, void* owner, void* anim);                // 0x801E8D74
s32   TaskList_RemoveHandle(void* list, void* handle);                                      // 0x801E9678
void* TaskList_FindByKey(void* p, u32 hash, s32 size);                                   // 0x801E9D18
u8* InterpVec3Task_Init(u8* task);                                                      // 0x801E9E50
void  InterpVec3Task_Setup(u8* task, u8** pts, s32 a, s32 b, s32 c, s32 d, s32 e, f32 t0, f32 t1);  // 0x801E9EE4
f32   SafeReciprocal(const u8* task);                                                // 0x801EA350
u8* InterpQuatTask_Init(u8* task);                                                      // 0x801EA59C
void  InterpQuatTask_Setup(u8* task, u8** pts, s32 a, s32 b, s32 c, f32 t0, f32 t1);       // 0x801EA62C

void  Audio_FreeSlotByHandle(u8* audio, s32 handle);                                         // 0x801FF2A8
void  Audio_SetMasterVolume(f32 v);                                                         // 0x801FF910
void  Audio_SetVoiceVolumeScale(f32 v);                                                         // 0x801FFC58

void  fn_802044B8(u8* p, f32 v);                                                  // 0x802044B8
void  fn_80209810(void);                                                          // 0x80209810

extern u8   lbl_80413400[];            // 0x80413400

extern u8   gVoiceSlots[];            // 0x8051E6A8 (sound voices, 0x228 each)
extern u8   gSoundTable[];            // 0x80524E28 (sound table entries, 0x58 each, 0x60 of them)

extern f32  lbl_805F98D4;              // 0x805F98D4
extern u8   gHashCompoundTaskCached;              // 0x805FB1B8 (CompoundTask hash cached)
extern s32  gInvalidEntityHandle;              // 0x805FB6B8
extern u8   gMoviePlayer[];            // 0x805FB7E8
extern u8*  gTaskTable;              // 0x805FB8D8 (effect pool: 0x80-byte entries)

extern s32  sDiscRetraceFlag;              // 0x805FBA88
extern s32  gAudioBusy;              // 0x805FBAE0 (audio busy flag)
extern s32  gSoundSlotSerial;              // 0x805FBAE4
extern f32  gMusicDuckSavedSfxScale;              // 0x805FBAEC
extern f32  gMusicDuckSavedMasterVolume;              // 0x805FBAF0
extern f32  lbl_805FBAF4;              // 0x805FBAF4
extern s32  gMusicDuckActive;              // 0x805FBAF8
extern u32  gHashCompoundTask;              // 0x806010F0 (hash of "CompoundTask")

// Spawns the "CompoundTask" effect on obj: builds a position task (obj+4 position -> from, or the
// origin) in slot of the effect pool, then, with a nonzero extra quaternion, a second task from
// the object's quaternion (obj+4 +0xC) to extra. col is a 4-byte colour (b, b, u16), id a handle
// value, dur the duration.
// 0x801B8DDC
void fn_801B8DDC(void* objp, f32* from, u8* extra, s32 a3, u8* col, s32 id, f32 dur) {
    u8* obj = (u8*)objp;
    u8 T1[0x80];
    u8 T2[0x80];
    u8 T3[0x80];
    u8 T4[0x80];
    u8* pts[4];
    f32 endPos[3];
    f32 startPos[3];
    u8 res[4];
    u8 buf[4];

    memset(T1, 0, 0x64);
    *(s32*)(T1 + 0x64) = 0;
    *(s32*)(T1 + 0x68) = 0;
    *(void**)(T1 + 0x6C) = (void*)ZoneEffectsTask_Callback;
    *(f32*)(T1 + 0x70) = 0.0f;
    *(u16*)(T1 + 0x78) = 0xFFFF;
    *(u16*)(T1 + 0x7A) = 0xFFFF;
    *(u16*)(T1 + 0x7C) = 0xFFFF;
    *(s32*)(T1 + 0x74) = 0;
    T1[0x7E] = 0;
    T1[0x7F] = 0;
    if ((s8)gHashCompoundTaskCached == 0) {
        gHashCompoundTask = StringHash("CompoundTask");
        gHashCompoundTaskCached = 1;
    }
    *(u32*)(T1 + 0x64) = gHashCompoundTask;

    InterpVec3Task_Init(T2);
    u8* pose = *(u8**)(obj + 0x4);
    endPos[0] = *(f32*)(pose + 0x0);
    endPos[1] = *(f32*)(pose + 0x4);
    endPos[2] = *(f32*)(pose + 0x8);
    startPos[0] = 0.0f;
    startPos[1] = 0.0f;
    startPos[2] = 0.0f;
    if (from != NULL) {
        startPos[0] = from[0];
        startPos[1] = from[1];
        startPos[2] = from[2];
    }
    pts[0] = (u8*)endPos;
    pts[1] = (u8*)startPos;
    pts[2] = NULL;
    pts[3] = NULL;

    memset(T3, 0, 0x64);
    *(s32*)(T3 + 0x64) = 0;
    *(s32*)(T3 + 0x68) = 0;
    *(void**)(T3 + 0x6C) = (void*)PlayEffectTask_Update;
    *(f32*)(T3 + 0x70) = 0.0f;
    *(u16*)(T3 + 0x78) = 0xFFFF;
    *(u16*)(T3 + 0x7A) = 0xFFFF;
    *(u16*)(T3 + 0x7C) = 0xFFFF;
    *(s32*)(T3 + 0x74) = 0;
    T3[0x7E] = 0;
    T3[0x7F] = 0;

    u8* p = (u8*)TaskList_FindByKey(obj + 0xFC, 0x7EB9DC41u, 0xF8);
    if (p != NULL) {
        u16 v = *(u16*)(p + 0x7C);
        TaskList_RemoveHandle(obj + 0xFC, &v);
    }
    *(u32*)(T1 + 0x64) = 0x7EB9DC41u;
    TaskList_AddTail(res, obj + 0xFC, obj, T1);
    u16 handle = *(u16*)res;
    u16 hv = handle;
    u8* pool = gTaskTable;
    u8* slot;
    if (Task_IsValidId(pool, &hv)) {
        slot = pool + ((u32)(handle & 0xFF) << 7);
    } else {
        slot = NULL;
    }
    if (slot == NULL) {
        return;
    }
    InterpVec3Task_Setup(T2, pts, 1, *(s32*)lbl_80413400, a3, 1, -1, dur, 0.0f);
    *(u32*)(T2 + 0x64) = 0x79E5C42Fu;
    TaskList_AddTail(res, slot, obj, T2);

    *(s32*)buf = gInvalidEntityHandle;
    u16 colHalf = *(u16*)(col + 2);
    u8 col1 = col[1];
    u8 col0 = col[0];
    EntityHandle_Pack(buf, obj);
    *(u16*)(T3 + 0x0) = handle;
    *(s32*)(T3 + 0x4) = *(s32*)buf;
    *(u16*)(T3 + 0xA) = colHalf;
    T3[0x9] = col1;
    T3[0x8] = col0;
    *(s32*)(T3 + 0xC) = id;
    TaskList_AddTail(res, slot, obj, T3);

    if (extra != NULL) {
        f32 qEnd[4];
        f32 qStart[4];
        u8* qpts[4];
        InterpQuatTask_Init(T4);
        u8* pose2 = *(u8**)(obj + 0x4);
        qEnd[0] = *(f32*)(pose2 + 0xC);
        qEnd[1] = *(f32*)(pose2 + 0x10);
        qEnd[2] = *(f32*)(pose2 + 0x14);
        qEnd[3] = *(f32*)(pose2 + 0x18);
        qStart[0] = *(f32*)(extra + 0x0);
        qStart[1] = *(f32*)(extra + 0x4);
        qStart[2] = *(f32*)(extra + 0x8);
        qStart[3] = *(f32*)(extra + 0xC);
        qpts[0] = (u8*)qEnd;
        qpts[1] = (u8*)qStart;
        qpts[2] = NULL;
        qpts[3] = NULL;
        f32 scale = SafeReciprocal(T2);
        InterpQuatTask_Setup(T4, qpts, 2, *(s32*)(lbl_80413400 + 4), -1, scale, 0.0f);
        *(u32*)(T4 + 0x64) = 0x9762A28Eu;
        TaskList_AddHead(res, slot, obj, T4);
    }
}

// Clamps v to [0, 1] (NaN becomes 0), as the original's compare chain does.
static f32 Clamp01(f32 v) {
    if (!(v >= 0.0f)) {
        return 0.0f;
    }
    if (!(v <= 1.0f)) {
        return 1.0f;
    }
    return v;
}

// Scales the +0x28 value (from +0x24) of each of the 0x2F voice pairs whose object (+0xC / +0x120
// of each 0x228 record) is in state 6 or 7 by volume f.
static void ApplyVoiceScale(f32 f) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    lbl_805F98D4 = f;
    u8* rec = gVoiceSlots + 0x228;
    for (s32 i = 0; i < 0x2F; i++) {
        u8* v = *(u8**)(rec + 0xC);
        if (v != NULL && (u32)(*(s32*)(v + 0x14) - 6) <= 1u) {
            *(s32*)(v + 0x28) = (s32)((f32)*(s32*)(v + 0x24) * f);
        }
        v = *(u8**)(rec + 0x120);
        if (v != NULL && (u32)(*(s32*)(v + 0x14) - 6) <= 1u) {
            *(s32*)(v + 0x28) = (s32)((f32)*(s32*)(v + 0x24) * f);
        }
        rec += 0x228;
    }
    gAudioBusy = saved;
}

// Audio fade/shutdown step: releases every active entry of the sound table, clears the audio
// counters at +0x2B0/+0x2B4, then flushes sDiscRetraceFlag and waits (1 ms sleeps) until it becomes
// nonzero. If a volume change was pending (gMusicDuckActive) the three volumes (gMusicDuckSavedSfxScale,
// gMusicDuckSavedMasterVolume, lbl_805FBAF4) are clamped to [0, 1] and applied. Finally clears gSoundSlotSerial.
// The original returns the leftover r3 (the argument); the value is unused.
// 0x802000F0
void Audio_ReleaseAllSounds(u8* audio) {
    s32 saved = gAudioBusy;
    gAudioBusy = 1;
    u8* ent = gSoundTable;
    for (s32 i = 0; i < 0x60; i++) {
        if (*(s32*)(ent + 0x10) != 0) {
            Audio_FreeSlotByHandle(audio, *(s32*)(ent + 0x0));
        }
        ent += 0x58;
    }
    gAudioBusy = saved;
    *(s32*)(audio + 0x2B0) = 0;
    *(s32*)(audio + 0x2B4) = 0;
    sDiscRetraceFlag = 0;
    FlushDataCache((u8*)&sDiscRetraceFlag, 4);
    while (sDiscRetraceFlag == 0) {
        SleepMicroseconds(0, 1000);
    }
    if (gMusicDuckActive != 0) {
        gMusicDuckActive = 0;
        f32 v = Clamp01(gMusicDuckSavedSfxScale);
        fn_802044B8(gMoviePlayer, v);
        if (gMusicDuckActive != 0) {
            gMusicDuckSavedSfxScale = v;
        } else {
            Audio_SetVoiceVolumeScale(v);
            ApplyVoiceScale(Clamp01(v));
        }
        f32 v1 = Clamp01(gMusicDuckSavedMasterVolume);
        if (gMusicDuckActive != 0) {
            gMusicDuckSavedMasterVolume = v1;
        } else {
            Audio_SetMasterVolume(v1);
        }
        f32 v2 = Clamp01(lbl_805FBAF4);
        if (gMusicDuckActive != 0) {
            lbl_805FBAF4 = v2;
        } else {
            ApplyVoiceScale(Clamp01(v2));
        }
    }
    gSoundSlotSerial = 0;
    fn_80209810();
}

}  // extern "C"
