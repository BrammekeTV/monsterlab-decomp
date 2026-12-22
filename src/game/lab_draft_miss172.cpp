// Functions of src/game/draft_miss172.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Drafted functions: save reset, lab-select UI refresh, and assorted 0x80xxxxxx helpers.
#include <string.h>

#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/part.h"

typedef f32 Scalar;

extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;
extern "C++" void* gScreenSets;               // 0x805FB654
extern "C++" StringTable* gStringTable;       // 0x805FB910
extern "C++" u8 gFlag805FB948;                // 0x805FB948 (two-player mode?)
extern "C++" u8* Entity_GetBoneCount(u8* ent);        // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern "C" {
void* CharacterFind(s32 id);                                          // 0x800E876C
void EntitySyncTransform(void* entity, int a);                        // 0x801B4F4C
void LabInventoryReset(u8* inv);                                      // lab_inventory.cpp
u32 RandomU32(void);                                                  // 0x80143460
void* ScreenSetFindWidget(void* set, u32 hash);                       // 0x80198E34
void* SpawnHelper(void* owner, void* target);                         // 0x8000C478
int SysSprintf(char* buf, const char* fmt, ...);
void UISetText(void* el, const char* text, s32 a);                    // 0x8019EFC8
void* UIWidgetFindChild(void* widget, u32 hash);                      // 0x80199AEC
f32 Vec3GetX(const Vec3* v);
f32 Vec3GetY(const Vec3* v);
f32 Vec3GetZ(const Vec3* v);
void Vec3MulScalar(Vec3* out, const Vec3* v, const Scalar* s);        // 0x80053224
void Vec3NormalizeTo(Vec3* out, const Vec3* v);                       // 0x80055D9C
void Vec3SetX(Vec3* v, f32 x);
void Vec3SetY(Vec3* v, f32 y);
void Vec3SetZ(Vec3* v, f32 z);
void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);                // 0x80053370
void ScalarSet(Scalar* out, f32 v);

u8* Entity_CompositeCharacterEnemy_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8004B498
void Entity_CompositeCharacter_Construct(u8* p, s32 type, u8* rec, s32 reset);                                              // 0x8004B604
u8* Entity_CompositeCharacterPart_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x8004E684
u8* ExperimentMachine_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x80052530
void fn_8005263C(f32* q);                                             // 0x8005263C
u8* Mtx43_GetTranslation(u8* a3);                                              // 0x800526D4
u8* fn_800526DC(u8* a3);                                             // 0x800526DC
void QuatSetIdentity(u8* a3);                                              // 0x80053208
u32 fn_800533A4(u8* a3);                                              // 0x800533A4
void Vec3Add(Vec3* out, const Vec3* a, const Vec3* b);            // 0x80054484
void QuatMultiply(f32* out, f32* a, f32* b);                           // 0x80054530
void QuatNormalize(f32* q);                                             // 0x8005484C
void ParticleEffect_SetPosition(u8* obj, const Vec3* v);                             // 0x80054AC0
void Mtx34TransformPoint(f32* out, u8* mtx, const Vec3* v);                   // 0x80055828
void Mtx43SetIdentity(u8* out);                                            // 0x800557B4
void Rend_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);                     // 0x800359F4
u8* Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8005CA88
u8* Entity_Enemy_Construct(u8* p, s32 a, void* b, s32 c);                        // 0x8005CC30
u8* Entity_Light_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x8006307C
u8* Entity_Projectile_Construct(u8* p, s32 type, u8* rec, s32 reset);                                               // 0x800636BC
s32 SpawnEffectAtVec3(void* fxMgr, u32 hash, const f32* v, u8** out);      // 0x80064568
s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6); // 0x80065200
void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                  // 0x800690D4
u8* Entity_Hazard_Prop_Construct(u8* obj, s32 a1, void* a2, s32 a3);                   // 0x8006CCC4
u8* Entity_Challenge_Projector_Construct(u8* obj, s32 a, void* params, s32 b);                 // 0x8006CFA4
u8* Entity_Sensor_Construct(u8* p, s32 type, u8* rec, s32 reset);                        // 0x8006D2D0
u8* Entity_Static_Construct(u8* p, s32 type, u8* rec, s32 reset);                                            // 0x8006F61C
u8* Entity_Trigger_Script_Construct(u8* p, s32 type, u8* rec, s32 reset);                        // 0x8006F6BC
void Welding_PickRandomPlates(u8* obj, s32* outB, s32* outA);                      // 0x800782AC
s32 WeldingPlate_Init(u8* rec, s32 a, s32 b, s32 c, u8* d, u8* e);          // 0x8007C5FC
void fn_8007D2BC(u8* a3, f32 f1);                                     // 0x8007D2BC
f32 Vec3LengthSafe(Vec3* v);                                             // 0x8007DD7C
u8* BrainTossFindTurntableLocator(void);                                                // 0x80081A34
void fn_80082114(u8* a3);                                              // 0x80082114
void BrainChunk_SetupTossTo(u8* obj, f32* v);                                    // 0x80082120
void fn_80081E24(u8* obj, f32* v);                                    // 0x80081E24
s32 fn_8008294C(u8* a3);                                              // 0x8008294C
void BrainChunk_EvalArc(Vec3* out, u8* obj, f32 t);                          // 0x80082954
f32 fn_80082A04(u8* a3);                                              // 0x80082A04
u32 fn_80082A0C(u8* a3, s32 a4);                                      // 0x80082A0C
void fn_80082A20(u8* a3, f32 f1);                                     // 0x80082A20
void fn_80082A2C(u8* a3, f32 f1);                                     // 0x80082A2C
void fn_80082A38(u8* a3, f32 f1);                                     // 0x80082A38
void fn_80082A44(u8* a3, f32 f1);                                     // 0x80082A44
void fn_80082A50(u8* a3, u8* a4);                                      // 0x80082A50
void Vec4Scale(f32* v, f32* s);                                     // 0x80082A74
void Vec4Add(f32* a, f32* b);                                     // 0x80082AC4
void fn_80082B20(u8* self, f32* src);                                 // 0x80082B20
s32 fn_80082B88(u8* a3);                                              // 0x80082B88
void BrainChunk_SetState(u8* obj, s32 idx);                                   // 0x80082B90
void Vec4FromVec3ZeroW(u8* a3, u8* a4);                                      // 0x80082BE0
void ParticleEffect_InitDirection(u8* obj, f32* v);                                    // 0x80082C04
void ParticleEffect_SetDirection(u8* obj, f32* v);                                    // 0x80082D88
void fn_80082F0C(u8* a3, f32 f1);                                     // 0x80082F0C
void View_80082F20(u8* a3, u8* a4);                                      // 0x80082F20
u8* fn_80082F3C(u8* a3);                                              // 0x80082F3C
void fn_80082F44(u8* a3, u8* a4);                                      // 0x80082F44
void Vec4Negate(f32* out, f32* in);                                  // 0x80082F68
s32 BrainChunk_CollideWithHead(u8* obj, u8* arg);                                    // 0x80082F9C
s32 BrainChunk_CollideWithChunk(u8* obj, s32 arg);                                    // 0x80083314
void BrainTargetGetMouthPos(f32* out, u8* ctx);                                  // 0x80084D3C
void* fn_801088C0(void* a0, u32 a1, void* a2);                        // 0x801088C0
u8* SharedTexture_FindOrRegister(char* name, s32 flags);                               // 0x801094F4
void FlushDataCache(u8* base, s32 size);                                 // 0x80142ED0
void Mtx3FromAxisAngle(u8* mtx, const Vec3* axis, f32 angle);               // 0x80144624
void Rend_NextDisplayList(void);                                               // 0x8014DE68
void Rend_80154398(void);                                               // 0x80154398
s32 DisplayList_BytesWritten(void* dl);                                            // 0x8015BA30
s32 SgAnimData_CalcSize(u8* p);                                              // 0x8016A324
s32 fn_80173568(u8* p);                                              // 0x80173568
s32 SgMaterial_CalcSize(u8* p);                                              // 0x80175088
u32 Texture_GetMemorySize(u8* p);                                               // 0x8018409C
void* FSM_Fixup(void* p);                                           // 0x801BC574
u8* Entity_Construct(u8* arg0, s32 layer, u8* ent, s32 reset);                                              // 0x801B4334
void Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                          // 0x801B55F4
void fn_801B6F34(u8* p);                                              // 0x801B6F34
void RenderObjectDebug_Construct(u8* p);                                              // 0x801D94CC
void RenderObjectLight_Construct(u8* p);                                              // 0x801D9A24
void RenderObjectModel_Construct(u8* p);                                              // 0x801DA1CC
void RenderObjectModel_BindKeyTracks(u8* p);                                              // 0x801DA7C8
void RenderObjectWorld_Construct(u8* p);                                              // 0x801DA81C
void fn_801DB160(u8* p);                                              // 0x801DB160
void AttachedEffects_Update(u8* a, u8* b);                                       // 0x801EC080
s32 AttachedEffects_FindRecord(u8* p, u32 hash);                                     // 0x801EC880
void fn_8012F6B0(u8* p);                                              // 0x8012F6B0
s32 DWC_IsBuddyFriendData(u8* rec);                                             // 0x802FA554
s32 DWC_IsValidFriendData(u8* rec);                                             // 0x802FABA4

extern void* gStringTable2;                  // 0x805FB90C
extern u8 gTexAddressTable[];                    // 0x80348950
extern u8 lbl_80348A10[];                    // 0x80348A10
extern u32 gTexFormatTable[];                     // 0x80348AD0
extern u8 lbl_80375C48[];                    // 0x80375C48
extern u8 gRendMatrices[];                    // 0x80400FF0
extern "C" u8 sRendDLs[];                    // 0x80401108 (display-list ring, 0x94 bytes each)
extern u8 gParticleEffectMgr[];                    // 0x8047C760
extern u8 gNetPlayerData[];                    // 0x80556E80
extern u8 gScriptCtx[];                    // 0x803C4298
extern u32 gFriendDisplayOrder[];                   // 0x803F0E30
extern u32 gFriendSlotFlags[];                   // 0x803F0F30
extern u32 gCachedTexImageAddr;                     // 0x8040ADF0
extern s32 gCachedTlutIndex;                     // 0x8040AE10
extern s32 gFriendListIndex;                     // 0x805FB35C
extern s32 gTextureLoadCounter;                     // 0x805FB4B0
extern s32 sRendCurDL;                     // 0x805FB4BC (DL being recorded)
extern s32 sRendRecording;                     // 0x805FB4C0
extern s32 sRendDLCapacity;                     // 0x805FB4C4
extern s32 sRendDLFlushedEnd;                     // 0x805FB4C8
extern s32 sRendDLBytesLeft;                     // 0x805FB4CC
extern u8* sRendDLCursor;                     // 0x805FB4D0
extern s32 sRendDeferSubmit;                     // 0x805FB4D4
extern s32 sRendDeferHead;                     // 0x805FB4D8
extern s32 sRendDeferCount;                     // 0x805FB4DC
extern s32 sRendKeepDLs;                     // 0x805FB4E0
extern s32 sRendKeptDLCount;                     // 0x805FB4E8
extern s32 sRendDLBalance;                     // 0x805FB4EC
extern u8 gGXShadowFlags;                      // 0x805FB50C (GX shadow flags byte)
extern u8* gSaveSystem;                     // 0x805FBBE0 (save block pointer)
extern f32 lbl_805FD6A8;                     // 0x805FD6A8
extern f32 lbl_805FD800;                     // 0x805FD800 (0.0f)
extern f32 lbl_805FD808;                     // 0x805FD808
extern f32 lbl_805FD824;                     // 0x805FD824
extern f32 lbl_805FD82C;                     // 0x805FD82C
extern f32 lbl_805FD830;                     // 0x805FD830
extern f32 lbl_805FD834;                     // 0x805FD834
extern f32 lbl_805FEB04;                     // 0x805FEB04 (1.0f)
extern f32 lbl_805FEB0C;                     // 0x805FEB0C (0.0f)
extern f32 lbl_805FEB1C;                     // 0x805FEB1C
extern f32 lbl_805FEB50;                     // 0x805FEB50
extern f32 lbl_805FEB54;                     // 0x805FEB54
extern f32 lbl_805FEB58;                     // 0x805FEB58
extern f32 lbl_805FEB5C;                     // 0x805FEB5C
extern const char lbl_8035ABC0[];            // 0x8035ABC0 (format)
extern const char gStrNotFound[];            // 0x80354800
extern const char gStrNotFoundUpper[];            // 0x8035480C
extern const char lbl_8036D060[];            // 0x8036D060 (format strings)
extern const char lbl_80376850[];            // 0x80376850 (format strings)
extern const char* gStrIngredientIconDir;             // 0x805F8F10
extern const char lbl_805F8F14[];            // 0x805F8F14 ("%d")
extern const char gEmptyString[];            // 0x805F8200 (empty string)
extern const char lbl_805F9068[];            // 0x805F9068
extern const char lbl_805F9260[];            // 0x805F9260
extern const char lbl_805F9264[];            // 0x805F9264
extern const char lbl_805F926C[];            // 0x805F926C
extern const char lbl_805F9274[];            // 0x805F9274
extern const char lbl_805F927C[];            // 0x805F927C
extern const char lbl_805F9284[];            // 0x805F9284
extern const char lbl_805F9290[];            // 0x805F9290
extern const char lbl_805F9298[];            // 0x805F9298
extern const char lbl_805F92A0[];            // 0x805F92A0
extern const char lbl_805F92A8[];            // 0x805F92A8
extern const char lbl_805F92B0[];            // 0x805F92B0
extern const char lbl_805F92B8[];            // 0x805F92B8
extern const char lbl_805F92C0[];            // 0x805F92C0
extern const char lbl_805F92C8[];            // 0x805F92C8
extern const char lbl_805F92D0[];            // 0x805F92D0
extern const char lbl_805F92D8[];            // 0x805F92D8
extern const char lbl_805F92E0[];            // 0x805F92E0
extern const char lbl_805F92E8[];            // 0x805F92E8
extern const char lbl_805F92F0[];            // 0x805F92F0
extern const char lbl_805F92F4[];            // 0x805F92F4
extern const char lbl_805F9300[];            // 0x805F9300
extern const char lbl_805F9308[];            // 0x805F9308
extern const char lbl_805F9310[];            // 0x805F9310
extern const char lbl_805F9318[];            // 0x805F9318

// Write-gather pipe helpers: BP register write (0x61 + word) and XF register write.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = value;
}

static void GxXfWrite(u16 addr, u32 value) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = addr;
    GXWGFifo._u32 = value;
}



// Record accessor with the original's clamp quirk: an index outside [0, count] yields the
// table itself instead of an entry.
static u8* SpawnRecord(u8* tbl, s32 idx) {
    s32 count = *(s32*)(tbl + 0x320);
    s32 c = idx < 0 ? 0 : (idx > count ? count : idx);
    return idx != c ? tbl : tbl + idx * 0x28;
}

// Looks up the display string for a text id (id -1 = "not found"), using the high-bit table
// gStringTable2 for ids with bit 31 set and gStringTable otherwise.
static const char* IngredientText(s32 id) {
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        u8* t2 = (u8*)gStringTable2;
        const char** arr = *(const char***)t2;
        u32 i = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && i < *(u32*)(t2 + 0xC)) return arr[i];
        return gEmptyString;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)t;
    if (arr != NULL && (u32)id < *(u32*)(t + 0xC)) return arr[id];
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}

// Finds the icon for ingredient/database entry idx of kind type (0: table 0x4F00, 1: table
// 0x5328): formats its path, retrying with the fallback format if it is not found.
static u8* IngredientIcon(s32 type, s32 idx, char* buf) {
    u8* data = gGameDb->data;
    if (type == 0) {
        u8* r = *(u8**)(data + 0x4F00) + idx * 0x10;
        SysSprintf(buf, lbl_8036D060 + 0x14, gStrIngredientIconDir, (s32)*(s8*)(r + 0xA), *(s32*)(r + 4),
                   *(s32*)(r + 0));
        u8* icon = SharedTexture_FindOrRegister(buf, 0);
        if (icon == NULL) {
            SysSprintf(buf, lbl_8036D060 + 0x2C, gStrIngredientIconDir);
            icon = SharedTexture_FindOrRegister(buf, 0);
        }
        return icon;
    }
    if (type == 1) {
        u8* r = *(u8**)(data + 0x5328) + idx * 0x18;
        SysSprintf(buf, lbl_8036D060 + 0x4C, gStrIngredientIconDir, (s32)*(s8*)(r + 0x12), *(s32*)(r + 0xC),
                   *(s32*)(r + 8), *(s32*)(r + 4), *(s32*)(r + 0));
        u8* icon = SharedTexture_FindOrRegister(buf, 0);
        if (icon == NULL) {
            SysSprintf(buf, lbl_8036D060 + 0x2C, gStrIngredientIconDir);
            icon = SharedTexture_FindOrRegister(buf, 0);
        }
        return icon;
    }
    return NULL;
}

// 0x8011813C
// Builds the ingredient list entries (0x20 bytes each from arg0, count at +0x34) from the 0x69
// save records that match the list kind arg0[0x28] (and arg0[0x20] where it applies).
void IngredientsBook_BuildIconTextures(u8* arg0) {
    char buf[0x100];
    *(s32*)(arg0 + 0x34) = 0;
    for (s32 i = 0; i < 0x69; i++) {
        u8* rec = gSaveSystem + i * 0xC;
        s32 type = *(s32*)(rec + 0xBE8);
        if (type != *(s32*)(arg0 + 0x28)) continue;
        if (type == 1) {
            u8* d = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(rec + 0xBEC) * 0x18;
            s32 want = *(s32*)(arg0 + 0x20);
            if (*(s32*)(d + 0xC) != want && want != 3) continue;
        }
        if (*(u8*)(rec + 0xBF0) == 0) continue;
        if (type == 0) {
            u8* e = arg0 + (*(s32*)(arg0 + 0x34) << 5);
            u8* d = *(u8**)(gGameDb->data + 0x4F00) + *(s32*)(rec + 0xBEC) * 0x10;
            *(s32*)(e + 0x38) = -1;
            *(s32*)(e + 0x3C) = *(s32*)(rec + 0xBE8);
            *(u32*)(e + 0x4C) = *(u32*)(d + 4);
            *(const char**)(e + 0x50) = IngredientText(TextIdFromHash(*(u32*)(d + 4)));
            *(u8**)(e + 0x48) = IngredientIcon(*(s32*)(rec + 0xBE8), *(s32*)(rec + 0xBEC), buf);
        } else if (type == 1) {
            u8* d = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(rec + 0xBEC) * 0x18;
            u8* e = arg0 + (*(s32*)(arg0 + 0x34) << 5);
            *(s32*)(e + 0x38) = *(s32*)(d + 0xC);
            *(s32*)(e + 0x3C) = *(s32*)(rec + 0xBE8);
            *(u32*)(e + 0x4C) = *(u32*)(d + 4);
            *(const char**)(e + 0x50) = IngredientText(TextIdFromHash(*(u32*)(d + 4)));
            *(u8**)(e + 0x48) = IngredientIcon(*(s32*)(rec + 0xBE8), *(s32*)(rec + 0xBEC), buf);
        }
        u8* e = arg0 + (*(s32*)(arg0 + 0x34) << 5);
        *(s32*)(e + 0x40) = *(s32*)(rec + 0xBEC);
        SysSprintf((char*)(e + 0x54), lbl_805F8F14, (s32)*(u8*)(rec + 0xBF0));
        *(s32*)(arg0 + 0x34) = *(s32*)(arg0 + 0x34) + 1;
    }
}
// Display list i of the ring (0x94 bytes each) and its submission record (0x14 bytes each).
static RendDL* DlAt(s32 i) { return (RendDL*)(sRendDLs + i * 0x94); }
static RendDLRecord* DlRecAt(s32 i) { return (RendDLRecord*)(gRendMatrices + 0xAEC + i * 0x14); }


// Bits per pixel of a GX texture format (0 for formats without a plain size).
static s32 TexFmtBits(u32 fmt) {
    static const u8 kBits[25] = { 16, 16, 16, 32, 4, 8, 0, 0, 4, 8, 8, 4, 8,
                                  8, 4, 4, 8, 8, 16, 16, 16, 16, 32, 16, 32 };
    return fmt > 0x18 ? 0 : kBits[fmt];
}


}
