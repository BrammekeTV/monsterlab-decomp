// Missing functions batch 192: file wrapper open, conversation intro, part/limb setup helpers.
#include <math.h>
#include <string.h>

#include "types.h"
#include "game/character.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VFnI)(u8*, s32);
typedef void (*VFnIF)(u8*, s32, f32);
typedef void (*VFnF)(u8*, f32);
typedef void (*VFnPP)(u8*, f32*, f32*);

extern "C" {
f32 AnimGetLength(void* anim);                                  // 0x8021EB4C
f32 AnimGetTime(void* anim);                                    // 0x8021EB44

void* CharacterFind(s32 id);                                    // 0x800E876C
void ExplorationPromptClear(BOOL animate);
void HudShowConversation(void* hud, s32 conversation);

void ScopedLockCtor(ScopedLock* l);                             // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                  // 0x801F53B0

void* ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34
void ScreenSetsActivate(void* sets, u32 hash);                  // 0x8018CD8C
void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

void UISetText(void* el, const char* text, s32 a);              // 0x8019EFC8
s32 UISetTexture(u8* el, s32 tex);                              // 0x801A11FC
void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC
s32 WorldGetPhase(void* world);                                 // 0x800D83A8

void PartInit(u8* p);                                           // 0x8021D320
void PartDestroy(u8* p, s32 del);                               // 0x8021D374
void fn_8001AFCC(u8* p);                                         // 0x8001AFCC

void Battle_ReapplyStoredFighters(void);                                         // 0x8003E0A4
u8* BattleScene_Init(u8* p);                                         // 0x80040824
void BattleScene_Start(u8* arg0, u8* arg1, u8* arg2);                         // 0x80040ACC
u8* AttackSequence_Init(u8* p);                                         // 0x800497F4
s32 fn_800508D0(void);                                          // 0x800508D0
void ConversationAimCamera(void);                                         // 0x800508EC
void ConversationCameraUpdate(f32 a0);                                       // 0x80050EB0
u8* Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);                     // 0x8004EDD0
u8* Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                         // 0x8005CA88
void* World_FindEntityType16(void);                                        // 0x800E60BC
void* QuestFormatIconName(s8 arg0);                                          // 0x8011ECCC
u8*  fn_801265F4(void);                                         // 0x801265F4
void EventTargetList_FireNext(void);                                         // 0x80126808
void fn_801458B0(f32* quat, f32* a, f32* b);                    // 0x801458B0
s32 FileStream_NormalizePath(u8* p, const char* path);                       // 0x80146A7C
s32 DvdStream_Seek(u8* p, s32 mode, s32 val);                      // 0x80146DD8

void UIText_NextPage(void* el);                                      // 0x8019DB14
u32 UIText_IsLastPageShown(void* el);                                      // 0x8019DC10
s32 fn_8019DC48(void* el);                                      // 0x8019DC48
s32 fn_8019DC50(void* el);                                      // 0x8019DC50

void* MemAllocCounted(s32 n);                                       // 0x801D40E0
u8* XNonInventoryMonster_Construct(u8* arg0);                                      // 0x8020EAD4
void BattleIntroOutro_BaseInit(u8* p);                                         // 0x8020F2A4
s32 BattleAddListener(u8* battle, u8* x);                             // 0x80213130
void BattleSetIntroOutro(u8* battle, u8* x);                             // 0x80213150

void __construct_array(void* arr, void (*ctor)(void), void (*dtor)(void), s32 size, s32 count);
void* UTF8ToUCS2String(const char* path, const char* mode);          // 0x80333D50 (fopen)
s32 fn_80334290(void* obj);                                     // 0x80334290
void fn_80334458(void* obj, s32 x, s32 y);                      // 0x80334458
char* fn_80338BC0(char* s, const char* sub);                    // 0x80338BC0 (strstr)

extern u8 gGame[];
extern u8 gWorldState[];
extern u8 lbl_80347A78[];
extern u8 lbl_80347E10[];
extern const char lbl_80355530[];

extern s32 lbl_803582E0[];
extern u8 lbl_803598A0[];
extern u8 gScriptCtx[];
extern s32 gCombatPartZoneLoaded[];
extern f32 lbl_805F8738;
extern const char lbl_805F873C[];
extern u8 lbl_805F91E0[];
extern const char lbl_805F91E8[];
extern f32 lbl_805F9408;
extern "C" u8 gCurrentMemPool[];
extern u8* lbl_805FB010;
extern u8* gBattleScene;
extern u8* gStoredFighterA;
extern u8* gStoredFighterB;
extern u8 lbl_805FB024;
extern u8 lbl_805FB025;
extern u8 lbl_805FB030[];
extern s32 lbl_805FB038;
extern u8* gActiveConversation;
extern u8 gConversationStarted;
extern u8 gPlayerOptionFlag;
extern u8 lbl_805FB0E3[];
extern u8 lbl_805FB0E4;
extern s32 lbl_805FB0E8;
extern s32 gPendingConversationId;
extern u32 gConversationFlags;
extern u8* gConversationTextWidget;
extern u8* gConversationBoxText;

extern f32 lbl_803475E0[];
extern f32 lbl_805FEB0C;
}
extern "C++" void CharacterSetMode(Character* c, u32 hash);  // 0x80016284

extern "C++" void* gScreenSets;                                 // 0x805FB654
extern "C++" u8* gBattle;                                       // 0x805FBBB8
extern "C++" u8* gSaveSystem;                                   // 0x805FBBE0
extern "C++" s32 gZoneResourceSize;                             // 0x805FB94C

extern "C" {

// 0x80146808
// Opens a file (path, mode) through the stdio wrapper and stores the handle at +4 and its
// size at +8; in the alternate mode (global == 1, mode lacks 'w') it uses the sub-reader at +0xC.
s32 FileStream_Open(u8* p, const char* path, const char* mode) {
    s32 kind = *(s32*)lbl_805F91E0;
    s32 size;
    *(s32*)(p + 0x0) = kind;
    *(void**)(p + 0x4) = NULL;
    if (kind == 1 && fn_80338BC0((char*)mode, lbl_805F91E8) == NULL) {
        return FileStream_NormalizePath(p + 0xC, path);
    }
    void* fp = UTF8ToUCS2String(path, mode);
    *(void**)(p + 0x4) = fp;
    if (fp == NULL) {
        return 0;
    }
    if (fp != NULL) {
        fn_80334458(fp, 0, 2);
        size = fn_80334290(*(void**)(p + 0x4));
    } else if (*(s32*)(p + 0x0) == 1) {
        size = DvdStream_Seek(p + 0xC, 2, 0);
    } else {
        size = 0;
    }
    void* fp2 = *(void**)(p + 0x4);
    *(s32*)(p + 0x8) = size;
    if (fp2 != NULL) {
        fn_80334458(fp2, 0, 0);
        fn_80334290(*(void**)(p + 0x4));
    } else if (*(s32*)(p + 0x0) == 1) {
        DvdStream_Seek(p + 0xC, 0, 0);
    }
    return 1;
}

// Shared tail of the conversation intro cases: when the world is in phase 2, clears the
// five fighter slots' state, un-flags the current object and the game-state flag bit.
static void ConversationIntroResetFighters(void) {
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        u8* g = *(u8**)(gGame + 0xD614);
        if (*(u32*)(*(u8**)(g + 0x4) + 0x1C) & 0x2000) {
            u8* slot = g;
            for (s32 i = 0; i < 5; i++) {
                u8* f = *(u8**)(slot + 0xC50);
                if (f != NULL) {
                    Entity_CompositeCharacterPart_SetActive(f, 0, 0);
                }
                slot += 4;
            }
        }
        if ((*(u8*(**)(u8*))(*(u8**)g + 0xC))(g) != NULL) {
            u8* o = (*(u8*(**)(u8*))(*(u8**)g + 0xC))(g);
            *(u32*)(o + 0x8) &= 0xFFFFFFFD;
        }
        u8* st = *(u8**)(g + 0x4);
        *(u32*)(st + 0x20) &= 0xFFFFFFFD;
    }
}

// 0x800F7938
// Plays the intro for a conversation type: cases 0/1 reset the fighters and call
// ConversationCameraUpdate, case 2/4/default call ConversationAimCamera, case 3 sets the portrait texture of the
// conversation screen from a (key -> row) table, case 5 does nothing.
void Wii_PlayConversationIntro(BOOL a0) {
    switch (a0) {
    case 0:
    case 1:
        ConversationIntroResetFighters();
        ConversationCameraUpdate(lbl_805FEB0C);
        break;
    case 2:
    case 4:
        ConversationIntroResetFighters();
        ConversationAimCamera();
        break;
    case 3: {
        s32 tbl[22];
        memcpy(tbl, lbl_80347E10, 0x58);
        s32 row = 0xD;
        for (s32 i = 0; i < 0xB;) {
            if ((u32)tbl[i * 2] == (u32)fn_800508D0()) {
                row = tbl[i * 2 + 1];
                break;
            }
            i++;
        }
        u8* ent = *(u8**)(gGameDb->data + 0x8930) + row * 8;
        s32 tex = (s32)(intptr_t)QuestFormatIconName(*(s8*)(ent + 0x4));  // lint:ok 32-bit slot
        void* set = ScreenSetsCurrent(gScreenSets);
        if (set != NULL) {
            void* w = ScreenSetFindWidget(set, 0xBEF77BAEu);
            if (w != NULL) {
                void* c = UIWidgetFindChild(w, 0x5881687Au);
                if (c != NULL) {
                    UISetTexture((u8*)c, tex);
                }
            }
            UIEvent_SendToScreen(0x240C8EE2u, 0xBEF77BAEu);
        }
        break;
    }
    case 5:
        break;
    default:
        ConversationAimCamera();
        break;
    }
    u8* o = (u8*)World_FindEntityType16();
    if (o != NULL) {
        *(u8*)(o + 0x54) = 0;
    }
}

// 0x8001B20C
// Constructor for the lab character record: clears fields, builds the 5 parts, resets the
// zone-object pointers (+0x1A8, +0x34C, +0x4F0, +0x694, +0x838) and slot ids.
u8* OperatingTable_Init(u8* p) {
    *(s32*)(p + 0x0) = 0;
    *(u8*)(p + 0x4) = 0;
    __construct_array(p + 0x83C, (void (*)(void))PartInit, (void (*)(void))PartDestroy, 0x30, 5);
    XNonInventoryMonster_Construct(p + 0x940);
    *(s32*)(p + 0xA7C) = 0;
    *(s32*)(p + 0xA80) = -1;
    *(s32*)(p + 0xA84) = -1;
    *(s32*)(p + 0xA88) = -1;
    *(u8*)(p + 0xA8C) = 0;
    *(s32*)(p + 0xA90) = 0;
    *(s32*)(p + 0xAD4) = 0;
    *(s32*)(p + 0xAD8) = -1;
    *(s32*)(p + 0xADC) = 0;
    *(s32*)(p + 0xAE0) = 0;
    *(s32*)(p + 0xAE4) = 0;
    *(s32*)(p + 0xBF8) = 0;
    *(u8*)(p + 0xBFC) = 0;
    *(s32*)(p + 0xC00) = 0;
    *(u8*)(p + 0xC18) = 1;
    *(u8*)(p + 0xC19) = 1;
    *(s32*)(p + 0xC44) = 0;
    *(s32*)(p + 0x1A4) = 0;
    *(s32*)(p + 0x1A8) = 0;
    *(s32*)(p + 0x92C) = 0;
    *(s32*)(p + 0xC04) = 0;
    *(s32*)(p + 0x348) = 0;
    *(s32*)(p + 0x34C) = 0;
    *(s32*)(p + 0x930) = 0;
    *(s32*)(p + 0xC08) = 0;
    *(s32*)(p + 0x4EC) = 0;
    *(s32*)(p + 0x4F0) = 0;
    *(s32*)(p + 0x934) = 0;
    *(s32*)(p + 0xC0C) = 0;
    *(s32*)(p + 0x690) = 0;
    *(s32*)(p + 0x694) = 0;
    *(s32*)(p + 0x938) = 0;
    *(s32*)(p + 0xC10) = 0;
    *(s32*)(p + 0x834) = 0;
    *(s32*)(p + 0x838) = 0;
    *(s32*)(p + 0x93C) = 0;
    *(s32*)(p + 0xC14) = 0;
    return p;
}

// 0x8001BA70
// Finds the lab character, then scans the zone's object list for flagged objects (bit 0x40)
// whose name matches one of five known names and stores them in the record.
void* OperatingTable_FindZoneObjects(u8* p) {
    void* ch = CharacterFind(0x4CF9FE5B);
    s32 off = 0;
    for (s32 i = 0;; i++) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        if (i >= *(s32*)(zone + 0x98)) {
            break;
        }
        u8* o = *(u8**)(*(u8**)(zone + 0x12C) + off);
        if (*(u32*)(*(u8**)(o + 0x4) + 0x1C) & 0x40) {
            if (strcmp((char*)(o + 0x108), lbl_80355530) == 0) {
                *(u8**)(p + 0x1A8) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x10) == 0) {
                *(u8**)(p + 0x4F0) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x24) == 0) {
                *(u8**)(p + 0x694) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x38) == 0) {
                *(u8**)(p + 0x838) = o;
            } else if (strcmp((char*)(o + 0x108), lbl_80355530 + 0x50) == 0) {
                *(u8**)(p + 0x34C) = o;
            }
        }
        off += 4;
    }
    return ch;
}

// Marks the object's transform (at +4) dirty: ORs the four update flags into +0x20.
static void ObjTransformDirty(u8* o) {
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
}

// 0x8003CF7C
// Per-frame update of the two-fighter camera object: (once all slots are filled and the
// scene is active) on the first frame builds the camera/battle objects, aims the camera at the
// midpoint of the two fighters, then ticks the camera object with dt.
void fn_8003CF7C(f32 dt) {
    if (lbl_805FB025 == 0) {
        return;
    }
    for (s32 i = 0; i < lbl_805FB038; i++) {
        if (gCombatPartZoneLoaded[i] == 0) {
            return;
        }
    }
    if (lbl_805FB024 == 0) {
        Battle_ReapplyStoredFighters();
        u8* g = *(u8**)(gGame + 0xD614);
        if (*(u32*)(g + 0x2C) == 0xC595F858u) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VFnI*)(*(u8**)g + 0x18))(g, 1);
            ScopedLockDtor(&lock, -1);
        }
        if (gScriptCtx[0x1C] != 0x1C) {
            u8* obj = (u8*)MemAllocCounted(0x4F8);
            if (obj != NULL) {
                obj = BattleScene_Init(obj);
            }
            gBattleScene = obj;
            BattleScene_Start(obj, gStoredFighterA, gStoredFighterB);
        } else if (gBattle != NULL) {
            u8* a = (u8*)MemAllocCounted(0x48);
            u8* a2 = a;
            if (a != NULL) {
                a2 = AttackSequence_Init(a);
            }
            BattleAddListener(gBattle, a2);
            u8* b = (u8*)MemAllocCounted(4);
            u8* b2 = b;
            if (b != NULL) {
                BattleIntroOutro_BaseInit(b);
                b2 = b;
            }
            BattleSetIntroOutro(gBattle, b2);
        }
        u8* f1 = *(u8**)(gStoredFighterA + 0x1C);
        if (f1 != NULL) f1 -= 0xC48;
        (*(VFnIF*)(*(u8**)f1 + 0x20))(f1, 0, 0.0f);
        u8* f2 = *(u8**)(gStoredFighterB + 0x1C);
        if (f2 != NULL) f2 -= 0xC48;
        (*(VFnIF*)(*(u8**)f2 + 0x20))(f2, 0, 0.0f);

        u8* o2 = *(u8**)(gStoredFighterB + 0x1C);
        if (o2 != NULL) o2 -= 0xC48;
        u8* pos2 = *(u8**)(o2 + 0x4);
        u8* o1 = *(u8**)(gStoredFighterA + 0x1C);
        f32 x2 = *(f32*)(pos2 + 0x0);
        f32 y2 = *(f32*)(pos2 + 0x4);
        f32 z2 = *(f32*)(pos2 + 0x8);
        if (o1 != NULL) o1 -= 0xC48;
        u8* pos1 = *(u8**)(o1 + 0x4);
        f32 x1 = *(f32*)(pos1 + 0x0);
        f32 y1 = *(f32*)(pos1 + 0x4);
        f32 z1 = *(f32*)(pos1 + 0x8);
        f32 dx = x2 - x1;
        f32 dy = y2 - y1;
        f32 dz = z2 - z1;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 dir[3];
        if (len2 == 0.0f) {
            dir[0] = 0.0f;
            dir[1] = 0.0f;
            dir[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            dir[0] = dx * inv;
            dir[1] = dy * inv;
            dir[2] = dz * inv;
        }
        f32 mx = (x2 + x1) / 2.0f;
        f32 my = (y2 + y1) / 2.0f;
        f32 mz = (z2 + z1) / 2.0f;
        u8* cam = *(u8**)(gBattleScene + 0x4D4);
        u8* t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0x0) = mx;
        *(f32*)(t + 0x4) = my;
        *(f32*)(t + 0x8) = mz;
        ObjTransformDirty(cam);
        f32 up[3];
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        f32 quat[4];
        fn_801458B0(quat, dir, up);
        cam = *(u8**)(gBattleScene + 0x4D4);
        t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0xC) = quat[0];
        *(f32*)(t + 0x10) = quat[1];
        *(f32*)(t + 0x14) = quat[2];
        *(f32*)(t + 0x18) = quat[3];
        ObjTransformDirty(cam);
        if (lbl_805FB030[0] != 0) {
            for (s32 i = 0; i < 6; i++) {
                if (gScriptCtx[0x1C] == lbl_803582E0[i]) {
                    f32 k = lbl_803475E0[i];
                    f32 ox = dir[0] * k;
                    f32 oy = dir[1] * k;
                    f32 oz = dir[2] * k;
                    f32 tx = x2 + ox;
                    f32 ty = y2 + oy;
                    f32 tz = z2 + oz;
                    u8* o = *(u8**)(gStoredFighterB + 0x1C);
                    if (o != NULL) o -= 0xC48;
                    u8* tp = *(u8**)(o + 0x4);
                    *(f32*)(tp + 0x0) = tx;
                    *(f32*)(tp + 0x4) = ty;
                    *(f32*)(tp + 0x8) = tz;
                    ObjTransformDirty(o);
                    break;
                }
            }
        }
    }
    if (lbl_805FB010 != NULL) {
        (*(VFnF*)(*(u8**)lbl_805FB010 + 0xC))(lbl_805FB010, dt);
    }
}

// Rotates the vector (a, 0, 0) by the quaternion stored at t+0xC (x, y, z, w), result in out.
static void TransformRotateAxisX(u8* t, f32 a, f32* out) {
    f32 qx = *(f32*)(t + 0xC);
    f32 qy = *(f32*)(t + 0x10);
    f32 qz = *(f32*)(t + 0x14);
    f32 qw = *(f32*)(t + 0x18);
    f32 zero = 0.0f;
    f32 w0 = qw * zero;
    f32 x0 = qx * zero;
    f32 y0 = qy * zero;
    f32 z0 = qz * zero;
    f32 tx = (y0 + ((qw * a) + x0)) - z0;
    f32 tw = ((w0 - (qx * a)) - y0) - z0;
    f32 ty = (qz * a) + (y0 + (w0 - x0));
    f32 tz = z0 + ((w0 + x0) - (qy * a));
    f32 cx = -qx;
    f32 cy = -qy;
    f32 cz = -qz;
    out[0] = ((ty * cz) + ((tw * cx) + (tx * qw))) - (tz * cy);
    out[1] = (tz * cx) + ((ty * qw) + ((tw * cy) - (tx * cz)));
    out[2] = (tz * qw) + (((tw * cz) + (tx * cy)) - (ty * cx));
}

// 0x800508EC
// Camera shot for the conversation: looks up the shot offsets (table keyed by the object's
// record id, 16 entries of key + 5 floats) and aims the camera at the lab object: eye = object
// position + its Y axis (rotated by the offset) * distance, target = object position shifted.
void ConversationAimCamera(void) {
    struct ShotEntry {
        u32 key;
        f32 v[5];
    };
    ShotEntry tbl[16];
    memcpy(tbl, lbl_80347A78, 0x180);
    u8* obj = gActiveConversation;
    if (obj == NULL) {
        return;
    }
    u8* t = *(u8**)(obj + 0x4);
    f32 pos[3];
    pos[0] = *(f32*)(t + 0x0);
    pos[1] = *(f32*)(t + 0x4);
    pos[2] = *(f32*)(t + 0x8);
    Vec3 ay = QuatGetAxisY((const Quat*)(*(u8**)(obj + 0x4) + 0xC));
    f32 v0 = tbl[0].v[0];
    f32 v1 = tbl[0].v[1];
    f32 v2 = tbl[0].v[2];
    f32 v3 = tbl[0].v[3];
    f32 v4 = tbl[0].v[4];
    for (s32 i = 0; i < 16; i++) {
        u8* rec = *(u8**)(obj + 0x9C);
        u32 key = (rec != NULL) ? *(u32*)(rec + 0x8) : 0;
        if (tbl[i].key == key) {
            v4 = tbl[i].v[4];
            v0 = tbl[i].v[0];
            v1 = tbl[i].v[1];
            v2 = tbl[i].v[2];
            v3 = tbl[i].v[3];
            break;
        }
    }
    t = *(u8**)(obj + 0x4);
    f32 r[3];
    TransformRotateAxisX(t, -v0, r);
    f32 sx = ay.x + r[0];
    f32 sy = ay.y + r[1];
    f32 sz = ay.z + r[2];
    f32 len2 = (sz * sz) + ((sx * sx) + (sy * sy));
    f32 dir[3];
    if (len2 == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        dir[0] = sx * inv;
        dir[1] = sy * inv;
        dir[2] = sz * inv;
    }
    f32 eye[3];
    eye[0] = (dir[0] * v4) + pos[0];
    eye[1] = (dir[1] * v4) + pos[1];
    eye[2] = v1 + ((dir[2] * v4) + pos[2]);
    t = *(u8**)(obj + 0x4);
    f32 r2[3];
    TransformRotateAxisX(t, -v2, r2);
    pos[2] = v3 + (pos[2] + r2[2]);
    pos[1] = pos[1] + r2[1];
    pos[0] = pos[0] + r2[0];
    u8* cam = gScriptCtx + 0;
    cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnI*)(*(u8**)cam + 0xC))(cam, 6);
    (*(VFnPP*)(*(u8**)cam + 0x2C))(cam, eye, pos);
    (*(VFnF*)(*(u8**)cam + 0x30))(cam, 0.7f);
    fn_801265F4();
}

extern "C" void PortModPopupTick(void);   // PC port: port_modpopup.cpp

// 0x80051940
// Per-frame update of the conversation overlay: creates the text widget when the screen is
// available, advances/skips the dialogue page on button 1, and runs the intro-animation,
// outro-animation and pop-screen state machines.
void ConversationUpdate(f32 dt) {
    PortModPopupTick();   // PC port: pages of mods in the game's popup boxes (port_modpopup.cpp)
    if (gConversationStarted != 0) {
        if (gConversationTextWidget == NULL) {
            void* w = ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu);
            s32 ok = 0;
            if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL
                && *(s32*)(gSaveSystem + 0xA1C) == 0 && lbl_805FB0E4 != 0
                && WorldGetPhase(gGame + 0xD5F0) != 4) {
                ok = 1;
            }
            if (ok != 0) {
                gConversationTextWidget = (u8*)UIWidgetFindChild(w, 0xF8F01FECu);
                UISetText(gConversationTextWidget, lbl_805F873C, 0);
                if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                    ScreenSetsActivate(gScreenSets, 0x7A1060A7u);
                }
                if (gPendingConversationId != 0) {
                    HudShowConversation(*(void**)(gGame + 0xD634), gPendingConversationId);
                    gPendingConversationId = 0;
                    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                        ExplorationPromptClear(1);
                    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
                        EventTargetList_FireNext();
                        u8* s = *(u8**)((u8*)gScreenSets + 0x88);
                        if (s != NULL) {
                            u8* w2 = (u8*)ScreenSetFindWidget(s, 0xE7667FBEu);
                            if (w2 != NULL) {
                                (*(VFnI*)(*(u8**)(w2 + 0x138) + 0x30))(w2, 2);
                            }
                        }
                    }
                }
            }
        }
        if (gConversationTextWidget != NULL && fn_8019DC48(gConversationTextWidget) > 1 && WasButtonPressed(1) != 0) {
            f32 pos = *(f32*)(gConversationTextWidget + 0x14C);
            if (*(u32*)(gConversationTextWidget + 0x64) & 0x10000) {
                pos *= lbl_805F9408;
            }
            if (fn_8019DC48(gConversationTextWidget) > 1) {
                s32 n = fn_8019DC48(gConversationTextWidget);
                s32 last = fn_8019DC50(gConversationTextWidget) / n;
                if (pos >= (f32)last) {
                    UIText_NextPage(gConversationTextWidget);
                    goto sendEvent;
                }
            }
            *(f32*)(gConversationTextWidget + 0x14C) = 1.0f + ((f32)*(s32*)(gConversationTextWidget + 0x150) / lbl_805F9408);
        sendEvent:
            UIEvent_SendToElement(0xEA6C53A1u, 0xF8F01FECu);
        }
        if (gPlayerOptionFlag != 0 && UIElement_IsUIAnimPlaying(0x246D223Fu) == 0) {
            UIActivationGrid_SetEnabled(1);
            gPlayerOptionFlag = 0;
        }
        if (((gConversationFlags >> 1) & 1) && lbl_805FB0E8 != 0 && gActiveConversation != NULL) {
            u8* d = gActiveConversation;
            f32 len = AnimGetLength((*(void* (**)(u8*))(*(u8**)d + 0x10))(d));
            f32 t = AnimGetTime((*(void* (**)(u8*))(*(u8**)gActiveConversation + 0x10))(gActiveConversation));
            if (t / len >= 1.0f) {
                d = gActiveConversation;
                if (*(u32*)(*(u8**)(d + 0x4) + 0x1C) & 0x10) {
                    (*(VFnI*)(*(u8**)d + 0x84))(d, lbl_805FB0E8);
                } else {
                    (*(VFnI*)(*(u8**)d + 0x88))(d, lbl_805FB0E8);
                }
                gConversationFlags &= 0xFFFFFFFD;
            }
        }
    }
    if (lbl_805F8738 >= 0.0f) {
        if (UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            lbl_805F8738 = lbl_805F8738 - dt;
        }
        if (lbl_805F8738 <= 0.0f) {
            lbl_805F8738 = -1.0f;
            UIElement_PlayUIAnim(0x24542991u, 0x9C543022u);
        }
    }
    if (lbl_805FB0E3[0] != 0 && gConversationStarted == 0) {
        if (UIElement_IsUIAnimPlaying(0x3BD6A2A1u) == 0 && gConversationBoxText != NULL
            && WasButtonPressed(1) != 0) {
            f32 pos = *(f32*)(gConversationBoxText + 0x14C);
            if (*(u32*)(gConversationBoxText + 0x64) & 0x10000) {
                pos *= lbl_805F9408;
            }
            if (UIText_IsLastPageShown(gConversationBoxText) != 0) {
                lbl_805FB0E3[0] = 0;
            } else {
                if (fn_8019DC48(gConversationBoxText) > 1) {
                    s32 n = fn_8019DC48(gConversationBoxText);
                    s32 last = fn_8019DC50(gConversationBoxText) / n;
                    if (pos >= (f32)last) {
                        UIText_NextPage(gConversationBoxText);
                        goto doneInput;
                    }
                }
                *(f32*)(gConversationBoxText + 0x14C) =
                    1.0f + ((f32)*(s32*)(gConversationBoxText + 0x150) / lbl_805F9408);
            }
        }
    doneInput:
        if (lbl_805FB0E3[0] == 0) {
            if (WorldGetPhase(gGame + 0xD5F0) == 2) {
                UnPauseAllExplorationCharacters();
            }
            UIElement_PlayUIAnim(0x3BD6A2A1u, 0xC54D0D97u);
        }
    } else if (lbl_805FB0E3[0] == 0 && gConversationBoxText != NULL
               && UIElement_IsUIAnimPlaying(0x3BD6A2A1u) == 0) {
        UIScreen_PopScreen(0xBEF77BAEu);
        gConversationBoxText = NULL;
    }
}

// 0x80052530
// Constructor of the experiment machine object: runs the base constructor, installs the
// vtable, clears state, and optionally snapshots the transform position into +0x74C.
u8* ExperimentMachine_Construct(u8* p, s32 a1, u8* a2, s32 a3) {
    Entity_Dynamic_Construct(p, a1, a2, a3);
    *(void**)(p + 0x0) = lbl_803598A0;
    *(s32*)(p + 0x87C) = 0;
    *(s32*)(p + 0x880) = 0;
    *(s32*)(p + 0x884) = 0;
    *(s32*)(p + 0x888) = 0;
    *(s32*)(p + 0x88C) = 0;
    *(s32*)(p + 0x890) = 0;
    *(u8*)(p + 0x894) = 1;
    *(u8*)(p + 0x895) = 0;
    XNonInventoryMonster_Construct(p + 0x898);
    u8* t = *(u8**)(p + 0x4);
    if (t != NULL) {
        *(u32*)(t + 0x1C) |= 0x10;
        *(u8*)(*(u8**)(p + 0x4) + 0x34) = 4;
    }
    if (a2 != NULL) {
        t = *(u8**)(p + 0x4);
        *(f32*)(p + 0x74C) = *(f32*)(t + 0x0);
        *(f32*)(p + 0x750) = *(f32*)(t + 0x4);
        *(f32*)(p + 0x754) = *(f32*)(t + 0x8);
        if (a3 != 0) {
            *(f32*)(t + 0x24) = *(f32*)(p + 0x5F4);
        }
    }
    if (*(s32*)gCurrentMemPool == -1) {
        CharacterSetMode((Character*)p, *(u32*)(*(u8**)(p + 0x9C) + 0x8));
        fn_8001AFCC(p + 0x170);
    }
    *(s32*)(p + 0x830) = -1;
    return p;
}

}  // extern "C"
