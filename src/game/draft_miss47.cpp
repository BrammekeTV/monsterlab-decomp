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

void*  EventPost(s32 id, void* sender);                             // 0x801F3918

s32    PlaySoundAt(void* sound, void* owner, const void* pos, int b); // 0x80209ABC

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0
int    SysSprintf(char* buf, const char* fmt, ...);
s32 TriggerDoAction(void* action, void* a1, void* a2);           // 0x801E0054

void   fn_80150148(void);
void   Fog_Disable(void);
void   ShadowDepthTest_Disable(void);
void   ShadowDepthWrite_Enable(void);

void   LightningTree_Free(u8* list, u8* item);

void   Camera_SetAspect(f32 a, f32 b);
void   Camera_RestoreSavedAspect(void);
void   NodePool_FreeItem(void* list, void* item);
void   Movie_PumpPackets(void);

void   NetDriver_SetServerMode(s32 flag);
s32    fn_801F525C(void);

void   NetDriver_SetConnected(void* arg);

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

extern u8   gCamera[];
extern u8   gParticleEffectMgr[];

extern u8   lbl_803F1068[];

extern char gStrEndTest[];
extern u8   gNetLock[];
extern u8   gNetPlayerData[];

extern u32 gAlertPlayerWord;
extern u32  gViewMatrixMode;

extern s32  lbl_805FB23C;

extern u8*  lbl_805FB488;
extern u8   gGXShadowFlags;

extern "C" u8*  gMainView;

}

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

// 0x8012112C
// Resets the main camera: identity matrix, default projection, clears a view flag, and sends two
// fixed GX register writes before and after the camera helpers.
void MainCamera_Reset(void) {
    fn_80150148();
    Camera_RestoreSavedAspect();
    Camera_SetAspect(0.5f, 1000.0f);
    *(s32*)(gMainView + 0x188) = 0;
    gViewMatrixMode = 0;
    f32 m[3][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    CameraSetMatrix(gCamera, m);
    Fog_Disable();
    gGXShadowFlags &= ~8;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    ShadowDepthTest_Disable();
    ShadowDepthWrite_Enable();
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
        if ((u32)(*(s32*)&gAlertPlayerWord) != 0x40) {
            u64 mine = fn_802FB094(gNetPlayerData);
            u8* ent = gNetPlayerData + ((*(s32*)&gAlertPlayerWord) << 5);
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
    const char* a = (nameA != 0) ? (const char*)(arg0 + 0x4) : (const char*)(((u8*)gStrEndTest) + 0xC);
    const char* b = (*(s8*)(arg0 + 0x104) != 0) ? (const char*)(arg0 + 0x104) : (const char*)(((u8*)gStrEndTest) + 0x34);
    SysSprintf((char*)(arg0 + 0x204), (const char*)(((u8*)gStrEndTest) + 0x1E0), (char*)(arg0 + 0x458), a, b);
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
