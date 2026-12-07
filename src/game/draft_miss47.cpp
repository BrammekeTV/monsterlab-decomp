// Missing functions: UI/lab helpers in 0x8012xxxx-0x8014xxxx, string/log record init, audio reset.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "revolution.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   CameraSetMatrix(void* camera, const f32 mtx[3][4]);          // 0x801D6814
void*  CharacterFind(s32 id);                                       // 0x800E876C
void*  EventPost(s32 id, void* sender);                             // 0x801F3918

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);      // 0x80209E70
s32    PlaySoundAt(void* sound, void* owner, const void* pos, int b); // 0x80209ABC
void*  ScreenSetFindElement(void* set, u32 hash);                   // 0x80198F18
void*  ScreenSetsCurrent(void* sets);                               // 0x8018D1E4
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0
int    SysSprintf(char* buf, const char* fmt, ...);
s32 TriggerDoAction(void* action, void* a1, void* a2);           // 0x801E0054

s32    __cvt_fp2signed(s32 v);                                      // 0x80332ED0 (integer abs)
void   LimbRelease(u8* p);
void   CharacterSetLimb(u8* p, s32 idx, void* elem);
void   CharacterSetMonster(u8* c, u8* monster);
void*  CharacterBuildFighter(void* c, s32 a, s32 b);
void   CharacterResolveLimbHandle(u8* p, s32 idx);
u8*    Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);
void*  LimbCreateSlot(void* id, void* part);
void   fn_80116EF0(u8* p, s32 a);

BOOL   fn_80142358(void);
void   FriendList_RefreshSlots(void);                                           // 0x8013AFF0
void   fn_80150148(void);
void   fn_801514F0(void);
void   fn_801542DC(void);
void   fn_80154318(void);

s32    UIEntity_SwapEntity(void* obj, void* data);
void   LightningTree_Free(u8* list, u8* item);
void*  MemAllocCounted(s32 n);
void   Camera_SetAspect(f32 a, f32 b);
void   fn_801D6780(void);
void   NodePool_FreeItem(void* list, void* item);
void   Movie_PumpPackets(void);
s32    fn_801F38F0(void);                                           // 0x801F38F0
void   NetDriver_SetServerMode(s32 flag);
s32    fn_801F525C(void);
BOOL   StatusFlags_Test(s32 flags);
void   NetDriver_SetConnected(void* arg);
void   fn_801F57B8(void);
s32    fn_801F57E0(f32 dt);
void   AudioStreams_Shutdown(u8* audio);
void   Audio_FreeSlotByHandle(u8* audio, s32 handle);
void   fn_801FFC04(u8* audio, f32 v);
void Audio_ReleaseAllSounds(u8* audio);                                      // 0x802000F0
void*  AudioListeners_Reset(void* v);
void   Opponent_InitPartSlots(u8* dst, u8* src);
void   fn_80220A0C(s32 a);
void   OSLockMutex(u8* p);
void   OSUnlockMutex(u8* p);
s32    fn_802E9EE0(void);                                           // 0x802E9EE0
u8     fn_802E9F3C(void);                                           // 0x802E9F3C
s32    fn_802F79BC(u8 idx, u8* buf, s32 size);                      // 0x802F79BC
u64    fn_802FB094(u8* rec);
void   fclose(void* obj);
void*  UTF8ToUCS2String(const char* path, const char* mode);             // 0x80333D50 (fopen)
s32    fn_8033ADCC(s32* out);                                       // 0x8033ADCC (time)
void   operator_delete(void* p);                                    // 0x801D426C

extern u8   gAudio[];
extern u8   gCamera[];
extern u8   gParticleEffectMgr[];
extern u8   gCombatPartZoneLoaded[];
extern u8   lbl_803F0D10[];
extern u8   lbl_803F1068[];
extern u8   lbl_803F20C4[];
extern u8   gMatchupMonsterPreset[];
extern u8   gStrEndTest[];
extern u8   gNetLock[];
extern u8   gNetPlayerData[];
extern u8   gSoundVoiceRecords[];
extern s32  gAudioIdentityTable[];
extern s32  gAlertPlayerWord;
extern u32  gViewMatrixMode;
extern f32  lbl_805F9970;
extern f32  lbl_805F9974;
extern f32  gMusicLevelClamped;
extern f32  lbl_805F997C;
extern s32  lbl_805FB034;
extern s32  lbl_805FB038;
extern s32  lbl_805FB23C;
extern s32  gFriendListScrollActive;
extern s32  gFriendListIndex;
extern u8   sMatchupRemoteReady;
extern u8*  sMatchupRemotePreview;
extern u8*  lbl_805FB3CC;
extern void* lbl_805FB3D0;
extern s32  lbl_805FB3D4;
extern u8   lbl_805FB3DC;
extern u8   lbl_805FB3DD;
extern s32  sMatchupRemoteDelay;
extern s32  lbl_805FB3EC;
extern s32  lbl_805FB440;
extern u8   lbl_805FB444;
extern s32  lbl_805FB448;
extern s32  lbl_805FB44C;
extern u8   lbl_805FB454;
extern u8*  lbl_805FB488;
extern u8   gGXShadowFlags;
extern s32  lbl_805FB6B8;
extern "C" u8*  gMainView;
extern f32  gFrameTime;
extern void* lbl_805FB964;
extern void* gVoiceSfxHandle;
extern u8   gMusicLoaded;
}
extern "C++" void* gScreenSets;                                      // 0x805FB654

typedef s32 (*VSlotFn)(void* self, s32 arg);

static const u32 kHashMenuHighlight = 0x6719867Eu;  // "ui_general_menu_highlight"

static const u32 kHashMatGoo        = 0x1B164D9Cu;  // "gOo"
static const u32 kHashMatGrass      = 0x5F595D43u;  // "grass"
static const u32 kHashMatWater      = 0x0C67D66Au;  // "water"
static const u32 kHashMatWood       = 0x0A08F4B9u;  // "wood"
static const u32 kHashMatMetal      = 0x37363679u;  // "metal"
static const u32 kHashMatTile       = 0x401A44B0u;  // "TILE"
static const u32 kHashMatDirt       = 0xAEF20C02u;  // "dirt"
static const u32 kHashMatDefault    = 0xDC1BFEC5u;  // "default"

extern "C" {

// 0x801BDA0C
// Walks a four-level tree of 6-slot node tables hanging off the world's list (arg0+4 -> +0x14),
// handing each leaf item to LightningTree_Free and freeing each table node through its owner's list.
void fn_801BDA0C(u8* arg0) {
    u8* root = *(u8**)(*(u8**)(arg0 + 0x4) + 0x14);
    u8* n = root ? root + 8 : NULL;
    while (n != NULL) {
        u8* next = *(u8**)(n - 4);
        u8* nextN = next ? next + 8 : NULL;
        u8* p24 = n;
        for (s32 i = 0; i < 6; i++) {
            u8* a = *(u8**)(p24 + 0x4);
            if (a != NULL) {
                u8* p23 = a;
                for (s32 j = 0; j < 6; j++) {
                    u8* b = *(u8**)(p23 + 0x4);
                    if (b != NULL) {
                        u8* p22 = b;
                        for (s32 k = 0; k < 6; k++) {
                            u8* c = *(u8**)(p22 + 0x4);
                            if (c != NULL) {
                                u8* p21 = c;
                                for (s32 l = 0; l < 6; l++) {
                                    u8* item = *(u8**)(p21 + 0x4);
                                    if (item != NULL) LightningTree_Free(arg0, item);
                                    p21 += 4;
                                }
                                NodePool_FreeItem(*(void**)(*(u8**)c + 0x68), c);
                            }
                            p22 += 4;
                        }
                        NodePool_FreeItem(*(void**)(*(u8**)b + 0x68), b);
                    }
                    p23 += 4;
                }
                NodePool_FreeItem(*(void**)(*(u8**)a + 0x68), a);
            }
            p24 += 4;
        }
        NodePool_FreeItem(*(void**)(*(u8**)n + 0x68), n);
        n = nextN;
    }
}

// 0x8020A6C8
// Audio reset: applies the pending master volume, releases and clears all 256 voice records,
// rebuilds the 256-entry identity table, then calls the mixer reset.
void Audio_ResetVoiceRecords(void) {
    f32 v = 0.0f;
    if (lbl_805F9970 >= 0.0f) {
        f32 x = lbl_805F997C;
        if (!(x < 0.0f)) {
            v = 1.0f;
            if (!(x > 1.0f)) v = x;
        }
        gMusicLevelClamped = v;
        fn_801FFC04(gAudio, v);
        lbl_805F9974 = -1.0f;
        lbl_805F9970 = -1.0f;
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
        *(s32*)(rec + 0x4) = lbl_805FB6B8;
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
            *(s32*)(rec2 + 0x4) = lbl_805FB6B8;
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

// 0x8012112C
// Resets the main camera: identity matrix, default projection, clears a view flag, and sends two
// fixed GX register writes before and after the camera helpers.
void MainCamera_Reset(void) {
    fn_80150148();
    fn_801D6780();
    Camera_SetAspect(0.5f, 1000.0f);
    *(s32*)(gMainView + 0x188) = 0;
    gViewMatrixMode = 0;
    f32 m[3][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    CameraSetMatrix(gCamera, m);
    fn_801514F0();
    gGXShadowFlags &= ~8;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    fn_801542DC();
    fn_80154318();
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x410004A0u;
}

// 0x80121C90
// Impact handler: maps the last hit material to a sound/effect slot, plays the sound, spawns the
// hit effect at the contact position and fires the matching trigger action.
void Impact_PlaySoundAndEffect(u8* arg0, u8* arg1, u8* arg2, f32* arg3) {
    s32 slot;
    switch (GetLastMatTypeHit(arg1)) {
    case kHashMatGoo:     slot = 1; break;
    case kHashMatGrass:   slot = 2; break;
    case kHashMatWater:   slot = 3; break;
    case kHashMatWood:    slot = 4; break;
    case 0xB5CE36F5u:     slot = 5; break;
    case kHashMatMetal:   slot = 6; break;
    case kHashMatTile:    slot = 7; break;
    case kHashMatDirt:    slot = 8; break;
    case 0x1A811CBEu:     slot = 9; break;
    case kHashMatDefault: slot = 0xF; break;
    default:              slot = 0xF; break;
    }
    s32 idx = (slot == 0xF) ? 0 : slot;
    if (*(u8*)(arg0 + 0x57) != 0) {
        PlaySoundAt(*(void**)(arg0 + idx * 4 + 0x90), arg2, arg2 != NULL ? NULL : arg3, 0);
    }
    f32 pos[4];
    pos[0] = arg3[0];
    pos[1] = arg3[1];
    pos[2] = arg3[2];
    pos[3] = 0.0f;
    SpawnEffectAt(gParticleEffectMgr, *(u32*)(arg0 + idx * 4 + 0x68), pos, 0);
    if (arg2 != NULL) {
        if (((*(u32*)(arg0 + 0x60) >> 27) & 0xF) != 0) TriggerDoAction(arg0 + 0x60, arg1, arg2);
    } else if (((*(u32*)(arg0 + 0x64) >> 27) & 0xF) != 0) {
        TriggerDoAction(arg0 + 0x64, arg1, NULL);
    }
}

// 0x8013A780
// Starts the multiplayer/online session when neither argument is set: reads each other
// player's 0x1000-byte block, and if the stored code is below our own, seeds the RNG and posts
// event 0x3D with a random 0-5 value; otherwise sets the alternate state.
void NetSession_Start(s32 arg0, s32 arg1) {
    OSLockMutex(gNetLock);
    s32 off = 0;
    lbl_805FB23C = 0;
    if (arg0 == 0 && arg1 == 0) {
        s32 i = 0;
        while (i < fn_802E9EE0()) {
            if (i != (s32)fn_802E9F3C()) {
                u8* buf = lbl_803F1068 + off;
                off += 0x1000;
                fn_802F79BC((u8)i, buf, 0x1000);
            }
            i++;
        }
        NetDriver_SetConnected((void*)1);
        bool start = false;
        if ((u32)gAlertPlayerWord != 0x40) {
            u64 mine = fn_802FB094(gNetPlayerData);
            u8* ent = gNetPlayerData + (gAlertPlayerWord << 5);
            u64 stored = ((u64)*(u32*)(ent + 0x350) << 32) | *(u32*)(ent + 0x354);
            start = stored < mine;
        }
        if (start) {
            NetDriver_SetServerMode(1);
            srand((u32)fn_8033ADCC(NULL));
            if (fn_801F525C() == 0) Movie_PumpPackets();
            u8* ev = (u8*)EventPost(0x3D, NULL);
            if (ev != NULL) {
                lbl_805FB23C = rand() % 6;
                *(s32*)(ev + 0x4) = lbl_805FB23C;
            }
            fn_80220A0C(0);
        } else {
            NetDriver_SetServerMode(0);
            fn_80220A0C(1);
        }
    }
    OSUnlockMutex(gNetLock);
}

// 0x8013ADD8
// Steps the list index (gFriendListIndex) by dir (-1 / +1), clamped to 0..0x3C, and marks the four
// table entries at the new position as dirty; refreshes the UI when the index changed.
void FriendList_Scroll(s32 arg0) {
    u8* base = lbl_803F0D10;
    u32 old = (u32)gFriendListIndex;
    if (arg0 == -1) {
        if (old != 0) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = AudioListeners_Reset(v);
                gVoiceSfxHandle = v;
            }
            PlaySound(kHashMenuHighlight, 0, 0, 0, 0, 0);
            s32 idx = gFriendListIndex - 1;
            gFriendListIndex = idx;
            for (s32 k = 0; k < 4; k++) {
                s32 e = *(s32*)(base + 0x120 + (idx + k) * 4);
                *(u32*)(base + 0x220 + e * 4) |= 1;
            }
            FriendList_RefreshSlots();
        } else {
            gFriendListScrollActive = 0;
        }
    } else if (arg0 == 1) {
        if (old < 0x3C) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = AudioListeners_Reset(v);
                gVoiceSfxHandle = v;
            }
            PlaySound(kHashMenuHighlight, 0, 0, 0, 0, 0);
            s32 idx = gFriendListIndex + 1;
            gFriendListIndex = idx;
            for (s32 k = 0; k < 4; k++) {
                s32 e = *(s32*)(base + 0x120 + (idx + k) * 4);
                *(u32*)(base + 0x220 + e * 4) |= 1;
            }
            FriendList_RefreshSlots();
        } else {
            gFriendListScrollActive = 0;
        }
    }
    if ((u32)gFriendListIndex != old) fn_80116EF0(base + 0x32C, gFriendListIndex);
}

// 0x8013DE7C
// Leaves the creature preview: if no zone-loaded flag is clear, drops the preview parts back
// to the character, clears the flag list, re-enables the four hit-test groups.
void CreaturePreview_Leave(void) {
    if (lbl_805FB3DD != 0 && Creatures_GetCreatureLoaded() != 0) {
        s32* flags = (s32*)gCombatPartZoneLoaded;
        s32 n = lbl_805FB034;
        if (n > 0) {
            for (s32 i = 0; i < n; i++) {
                if (flags[i] == 0) return;
            }
        }
        for (s32 i = 0; i < 5; i++) {
            CharacterResolveLimbHandle(lbl_805FB3CC, i);
            u8* part = *(u8**)(lbl_805FB3CC + 0xC6C + i * 4);
            if (part != NULL) {
                void* p2 = LimbCreateSlot(part, *(void**)(lbl_803F20C4 + 4 + i * 4));
                if (p2 != NULL) {
                    CharacterSetLimb(lbl_805FB3CC, i, NULL);
                    CharacterSetLimb(lbl_805FB3CC, i, p2);
                    u8* obj = *(u8**)(lbl_805FB3CC + 0xC50 + i * 4);
                    if (obj != NULL) {
                        Entity_CompositeCharacterPart_SetActive(obj, 0, 0);
                        u8* obj2 = *(u8**)(lbl_805FB3CC + 0xC50 + i * 4);
                        *(u32*)(obj2 + 0x15C) |= 0x400000;
                    }
                }
                *(void**)(lbl_805FB3CC + 0xC6C + i * 4) = NULL;
            }
        }
        for (s32 i = 0; i < lbl_805FB034; i++) flags[i] = 0;
        lbl_805FB034 = 0;
        lbl_805FB038 = 0;
        if (sMatchupRemotePreview != NULL) {
            UIEntity_SwapEntity(sMatchupRemotePreview, lbl_805FB3CC);
            (*(VSlotFn*)(*(u8**)(sMatchupRemotePreview + 0x138) + 0x2C))(sMatchupRemotePreview, 0x18);
            sMatchupRemoteDelay = 5;
        }
        lbl_805FB3DD = 0;
        sMatchupRemoteReady = 1;
        UIGroup_EnableHitTest(0x4DD41D3Du);
        UIGroup_EnableHitTest(0x4D2C3770u);
        UIGroup_EnableHitTest(0x7CC42DEDu);
        UIGroup_EnableHitTest(0x38569AA8u);
    }
}

// 0x8013E0EC
// Enters the creature preview: disables the four hit-test groups, finds the preview element and
// character, clears old parts, and loads the preview creature setup.
void CreaturePreview_Enter(void) {
    if (lbl_805FB3DC == 1 && lbl_805FB3DD == 0) {
        UIGroup_DisableHitTest(0x4DD41D3Du);
        UIGroup_DisableHitTest(0x4D2C3770u);
        UIGroup_DisableHitTest(0x7CC42DEDu);
        UIGroup_DisableHitTest(0x38569AA8u);
        lbl_805FB3D4 = 0;
        void* set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            sMatchupRemotePreview = (u8*)ScreenSetFindElement(set, 0x6530D136u);
            if (sMatchupRemotePreview != NULL) {
                UIEntity_SwapEntity(sMatchupRemotePreview, NULL);
                (*(VSlotFn*)(*(u8**)(sMatchupRemotePreview + 0x138) + 0x30))(sMatchupRemotePreview, 0x1A);
            }
            if (lbl_805FB3CC != NULL) {
                for (s32 i = 0; i < 5; i++) {
                    u8* obj = *(u8**)(lbl_805FB3CC + 0xC50 + i * 4);
                    CharacterSetLimb(lbl_805FB3CC, i, NULL);
                    LimbRelease(obj);
                }
            }
            lbl_805FB3CC = (u8*)CharacterFind(0x3E5D2A8E);
            if (lbl_805FB3CC != NULL) {
                Opponent_InitPartSlots(lbl_803F20C4, gMatchupMonsterPreset);
                *(s32*)(lbl_803F20C4 + 0x44) = 0x39;
                CharacterSetMonster(lbl_805FB3CC, lbl_803F20C4);
                lbl_805FB3D0 = CharacterBuildFighter(lbl_805FB3CC, 1, 1);
            }
        }
        lbl_805FB3DC = 0;
        lbl_805FB3EC = 0;
        lbl_805FB3DD = 1;
    }
}

// 0x8014210C
// Online-session poll: ticks the connection through the object's virtual status call (vtable
// +0x58) and, on an error state, shows the alert box that matches the error code.
void NetError_PollAndAlert(void) {
    if (lbl_805FB964 != NULL && fn_80142358() != 0 && fn_801F38F0() == 0) {
        if (StatusFlags_Test(2) != 0) return;
        if (fn_801F57E0(gFrameTime) == 0) {
            fn_801F57B8();
            MatchupCleanup();
        }
        typedef u8 (*StatusFn)(void* self, s32* mode, s32* code);
        lbl_805FB444 = (*(StatusFn*)(*(u8**)lbl_805FB964 + 0x58))(lbl_805FB964, &lbl_805FB440, &lbl_805FB448);
        if (lbl_805FB444 != 0 && lbl_805FB440 < 7 && lbl_805FB440 >= 3) {
            MultiplayerCleanup();
        }
        if (lbl_805FB444 == 1 && lbl_805FB44C == 0) {
            lbl_805FB44C = 1;
            s32 c = __cvt_fp2signed(lbl_805FB448);
            if ((c >= 0x4E86 && c <= 0x4E8D) || (c >= 0x4E8F && c <= 0x5207)) {
                ShowAlertBox(0x8554F56Cu);
            } else if (c == 0x4E85 || (c >= 0x59D8 && c <= 0x5DBF)) {
                ShowAlertBox(0x0FDD8F3Au);
            } else if (c == 0x4E8E) {
                ShowAlertBox(0x8F2E6505u);
            } else if (c == 0x7148) {
                ShowAlertBox(0x0D84AA48u);
            } else if (c == 0x7149) {
                ShowAlertBox(0x340550DDu);
            } else if (c == 0x4E84 || (c >= 0xC350 && c <= 0xEA5F)) {
                ShowAlertBox(0xEB4BCABFu);
            } else if ((u32)(c - 0x10000) == 0x3A2Eu) {
                ShowAlertBox(0xD48D7CA1u);
            } else if (lbl_805FB440 == 7) {
                ShowAlertBox(0xBD65120Au);
            } else if ((u32)(lbl_805FB440 - 3) <= 3u) {
                ShowAlertBox(0xC0189F1Eu);
            } else if (c < 0x7918 || c > 0x7CFF) {
                ShowAlertBox(0x5A9872D0u);
            } else {
                ShowAlertBox(0x5639D127u);
            }
        }
        if (lbl_805FB454 == 1) {
            lbl_805FB454 = 0;
            UIScreen_PopScreen(0x28DCC9E9u);
        }
    }
}

// 0x80143158
// Initializes a log/file record: clears state fields, default path "./", and the month and
// weekday abbreviation tables. Returns the record.
u8* LogFile_Init(u8* arg0) {
    *(s32*)(arg0 + 0x304) = 0;
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x104) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0x308) = 0;
    strcpy((char*)(arg0 + 0x458), "./");
    strcpy((char*)(arg0 + 0x30C), "Jan");
    strcpy((char*)(arg0 + 0x310), "Feb");
    strcpy((char*)(arg0 + 0x314), "Mar");
    strcpy((char*)(arg0 + 0x318), "Apr");
    strcpy((char*)(arg0 + 0x31C), "May");
    strcpy((char*)(arg0 + 0x320), "Jun");
    strcpy((char*)(arg0 + 0x324), "Jul");
    strcpy((char*)(arg0 + 0x328), "Aug");
    strcpy((char*)(arg0 + 0x32C), "Sep");
    strcpy((char*)(arg0 + 0x330), "Oct");
    strcpy((char*)(arg0 + 0x334), "Nov");
    strcpy((char*)(arg0 + 0x338), "Dec");
    strcpy((char*)(arg0 + 0x33C), "Sun");
    strcpy((char*)(arg0 + 0x340), "Mon");
    strcpy((char*)(arg0 + 0x344), "Tue");
    strcpy((char*)(arg0 + 0x348), "Wed");
    strcpy((char*)(arg0 + 0x34C), "Thu");
    strcpy((char*)(arg0 + 0x350), "Fri");
    strcpy((char*)(arg0 + 0x354), "Sat");
    return arg0;
}

// 0x80143350
// (Re)opens the log file: closes any open file, builds the path from the directory (+0x458) and
// the two names (+4, +0x104), opens it ("wt" when flag bit 0 is set, else "at"). Returns 1 on a
// usable record, 0 if either name is empty.
s32 TestLog_OpenFile(u8* arg0) {
    if (*(void**)(arg0 + 0x0) != NULL) {
        fclose(*(void**)(arg0 + 0x0));
        *(void**)(arg0 + 0x0) = NULL;
    }
    s8 nameA = *(s8*)(arg0 + 0x4);
    s32 ok = (nameA != 0 && *(s8*)(arg0 + 0x104) != 0) ? 1 : 0;
    if (ok == 0) return 0;
    const char* a = (nameA != 0) ? (const char*)(arg0 + 0x4) : (const char*)(gStrEndTest + 0xC);
    const char* b = (*(s8*)(arg0 + 0x104) != 0) ? (const char*)(arg0 + 0x104) : (const char*)(gStrEndTest + 0x34);
    SysSprintf((char*)(arg0 + 0x204), (const char*)(gStrEndTest + 0x1E0), (char*)(arg0 + 0x458), a, b);
    if (*(u32*)(arg0 + 0x308) & 1) {
        *(void**)(arg0 + 0x0) = UTF8ToUCS2String((const char*)(arg0 + 0x204), "wt");
    } else {
        *(void**)(arg0 + 0x0) = UTF8ToUCS2String((const char*)(arg0 + 0x204), "at");
    }
    if (*(void**)(arg0 + 0x0) != NULL) *(s32*)(arg0 + 0x304) = 2;
    return 1;
}

// 0x8014474C
// Converts the rotation matrix at arg0 (columns at +0/+0x10/+0x20) to a unit quaternion at
// arg1 (x,y,z,w), picking the largest diagonal term, then normalizes with two rsqrt steps.
void fn_8014474C(u8* arg0, f32* arg1) {
    f32 a = *(f32*)(arg0 + 0x0);
    f32 b = *(f32*)(arg0 + 0x10);
    f32 c = *(f32*)(arg0 + 0x20);
    f32 tr = c + (a + b);
    f32 x, y, z, w;
    if (a >= b && a >= c && a >= tr) {
        f32 t = (a - b) - c;
        y = *(f32*)(arg0 + 0xC) + *(f32*)(arg0 + 0x4);
        x = 1.0f + t;
        z = *(f32*)(arg0 + 0x18) + *(f32*)(arg0 + 0x8);
        w = *(f32*)(arg0 + 0x1C) - *(f32*)(arg0 + 0x14);
    } else if (b >= c && b >= tr) {
        f32 t = (b - a) - c;
        x = *(f32*)(arg0 + 0xC) + *(f32*)(arg0 + 0x4);
        y = 1.0f + t;
        z = *(f32*)(arg0 + 0x1C) + *(f32*)(arg0 + 0x14);
        w = *(f32*)(arg0 + 0x8) - *(f32*)(arg0 + 0x18);
    } else if (c >= tr) {
        f32 t = (c - a) - b;
        x = *(f32*)(arg0 + 0x18) + *(f32*)(arg0 + 0x8);
        y = *(f32*)(arg0 + 0x1C) + *(f32*)(arg0 + 0x14);
        z = 1.0f + t;
        w = *(f32*)(arg0 + 0xC) - *(f32*)(arg0 + 0x4);
    } else {
        f32 t = c + (a + b);
        x = *(f32*)(arg0 + 0x1C) - *(f32*)(arg0 + 0x14);
        y = *(f32*)(arg0 + 0x8) - *(f32*)(arg0 + 0x18);
        z = *(f32*)(arg0 + 0xC) - *(f32*)(arg0 + 0x4);
        w = 1.0f + t;
    }
    if (w > 0.0f) {
        arg1[0] = -x;
        arg1[1] = -y;
        arg1[2] = -z;
        arg1[3] = w;
    } else {
        arg1[0] = x;
        arg1[1] = y;
        arg1[2] = z;
        arg1[3] = -w;
    }
    f32 q0 = arg1[0];
    f32 q1 = arg1[1];
    f32 q2 = arg1[2];
    f32 q3 = arg1[3];
    f32 sq = q3 * q3 + (q2 * q2 + (q0 * q0 + q1 * q1));
    f32 inv = 1.0f / sqrtf(sq);  // original: frsqrte with two Newton steps
    arg1[0] = q0 * inv;
    arg1[1] = q1 * inv;
    arg1[2] = q2 * inv;
    arg1[3] = q3 * inv;
}

// 0x80146FD8
// Base destructor: unregisters the object from the global table at lbl_805FB488 (count at +0xA0,
// pointers from +0x20, compacting the list) when its id (u16 at +0) is nonzero, then frees if
// del > 0. Returns the object.
u8* fn_80146FD8(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (*(s32*)(arg0 + 0x4) != 0) {
            u16 id = *(u16*)(arg0 + 0x0);
            *(s32*)(arg0 + 0x4) = 0;
            *(s32*)(arg0 + 0x8) = 1;
            s32 found = (id != 0);
            if (found) {
                s32 f = 0;
                u8* t = lbl_805FB488;
                if (t != NULL) {
                    u32 n = *(u32*)(t + 0xA0);
                    for (u32 i = 0; i < n; i++) {
                        if (*(u8**)(t + 0x20 + i * 4) == arg0) {
                            f = 1;
                            break;
                        }
                    }
                }
                found = (f != 0);
            }
            if (found && lbl_805FB488 != NULL) {
                u8* t = lbl_805FB488;
                u32 n = *(u32*)(t + 0xA0);
                for (u32 i = 0; i < n; i++) {
                    if (*(u8**)(t + 0x20 + i * 4) == arg0) {
                        u8* slot = t + i * 4;
                        *(void**)(slot + 0x20) = NULL;
                        *(u32*)(t + 0xA0) = *(u32*)(t + 0xA0) - 1;
                        while (i < *(u32*)(t + 0xA0)) {
                            *(void**)(slot + 0x20) = *(void**)(slot + 0x24);
                            i++;
                            slot += 4;
                        }
                        *(void**)(t + *(u32*)(t + 0xA0) * 4 + 0x20) = NULL;
                        break;
                    }
                }
            }
        }
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

}  // extern "C"
