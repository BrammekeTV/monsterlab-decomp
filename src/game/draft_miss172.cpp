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

extern "C++" u8* fn_801B55A8(u8* ent);        // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern "C" {

void EntitySyncTransform(void* entity, int a);                        // 0x801B4F4C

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

void fn_8005263C(f32* q);                                             // 0x8005263C
u8* fn_800526D4(u8* a3);                                              // 0x800526D4
u8* fn_800526DC(u8* a3);                                             // 0x800526DC
void fn_80053208(u8* a3);                                              // 0x80053208
u32 fn_800533A4(u8* a3);                                              // 0x800533A4
void fn_80054484(Vec3* out, const Vec3* a, const Vec3* b);            // 0x80054484
void QuatMultiply(f32* out, f32* a, f32* b);                           // 0x80054530
void QuatNormalize(f32* q);                                             // 0x8005484C
void fn_80054AC0(u8* obj, const Vec3* v);                             // 0x80054AC0
void Mtx34TransformPoint(f32* out, u8* mtx, const Vec3* v);                   // 0x80055828
void fn_800557B4(u8* out);                                            // 0x800557B4
void fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);                     // 0x800359F4

s32 SpawnEffectAtVec3(void* fxMgr, u32 hash, const f32* v, u8** out);      // 0x80064568
s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6); // 0x80065200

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
void fn_80082BE0(u8* a3, u8* a4);                                      // 0x80082BE0
void fn_80082C04(u8* obj, f32* v);                                    // 0x80082C04
void fn_80082D88(u8* obj, f32* v);                                    // 0x80082D88
void fn_80082F0C(u8* a3, f32 f1);                                     // 0x80082F0C
void fn_80082F20(u8* a3, u8* a4);                                      // 0x80082F20
u8* fn_80082F3C(u8* a3);                                              // 0x80082F3C
void fn_80082F44(u8* a3, u8* a4);                                      // 0x80082F44
void fn_80082F68(f32* out, f32* in);                                  // 0x80082F68
s32 BrainChunk_CollideWithHead(u8* obj, u8* arg);                                    // 0x80082F9C
s32 BrainChunk_CollideWithChunk(u8* obj, s32 arg);                                    // 0x80083314
void BrainTargetGetMouthPos(f32* out, u8* ctx);                                  // 0x80084D3C

void fn_80142ED0(u8* base, s32 size);                                 // 0x80142ED0
void Mtx3FromAxisAngle(u8* mtx, const Vec3* axis, f32 angle);               // 0x80144624
void Rend_NextDisplayList(void);                                               // 0x8014DE68
void fn_80154398(void);                                               // 0x80154398
s32 DisplayList_BytesWritten(void* dl);                                            // 0x8015BA30
s32 fn_8016A324(u8* p);                                              // 0x8016A324
s32 fn_80173568(u8* p);                                              // 0x80173568
s32 fn_80175088(u8* p);                                              // 0x80175088
u32 fn_8018409C(u8* p);                                               // 0x8018409C

void fn_801B55F4(u8* obj, u8* out, s32 idx);                          // 0x801B55F4
void fn_801B6F34(u8* p);                                              // 0x801B6F34

void AttachedEffects_Update(u8* a, u8* b);                                       // 0x801EC080
u32 AttachedEffects_FindRecord(u8* p, u32 hash);                                     // 0x801EC880

s32 fn_802FA554(u8* rec);                                             // 0x802FA554
s32 fn_802FABA4(u8* rec);                                             // 0x802FABA4

extern u8 gTexAddressTable[];                    // 0x80348950
extern u8 lbl_80348A10[];                    // 0x80348A10
extern u32 gTexFormatTable;                     // 0x80348AD0
extern u8 lbl_80375C48[];                    // 0x80375C48
extern u8 lbl_80400FF0[];                    // 0x80400FF0
extern u8 lbl_80401108[];                    // 0x80401108 (display-list ring, 0x94 bytes each)
extern u8 gParticleEffectMgr[];                    // 0x8047C760
extern u8 gNetPlayerData[];                    // 0x80556E80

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

extern const char lbl_80376850[];            // 0x80376850 (format strings)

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

// 0x8013AFF0
// Refreshes the four lab-select slot widgets: for each slot whose dirty flag is set, clears it
// and shows/hides the child widgets and texts according to the slot's save state.
void FriendList_RefreshSlots(void) {
    typedef void (*WidgetFn)(void*, s32);
    u8* set = *(u8**)((u8*)gScreenSets + 0x88);
    if (set == NULL) return;
    u8* page = (u8*)ScreenSetFindWidget(set, 0x9DE0B3FEu);
    if (page == NULL) return;
    for (s32 i = 0; i < 4; i++) {
        s32 slot = (s32)gFriendDisplayOrder[gFriendListIndex + i];
        u32 flags = gFriendSlotFlags[slot];
        if (!(flags & 1)) continue;
        gFriendSlotFlags[slot] = flags & ~1u;
        u8* w0 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x48 + i * 4));
        u8* w1 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x58 + i * 4));
        u8* w2 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x68 + i * 4));
        u8* w3 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x78 + i * 4));
        u8* w4 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x88 + i * 4));
        u8* w5 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xB8 + i * 4));
        u8* w6 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xC8 + i * 4));
        u8* w7 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0x98 + i * 4));
        u8* w8 = (u8*)UIWidgetFindChild(page, *(u32*)(lbl_80375C48 + 0xA8 + i * 4));
        if (!w0 || !w1 || !w2 || !w3 || !w4 || !w5 || !w6 || !w7 || !w8) continue;
        u8* rec = gNetPlayerData + slot * 0xC + 0x40;
        if (fn_802FABA4(rec) == 0) {
            (*(WidgetFn*)(*(u8**)(w3 + 0x138) + 0x30))(w3, 2);
            (*(WidgetFn*)(*(u8**)(w2 + 0x138) + 0x2C))(w2, 2);
            continue;
        }
        (*(WidgetFn*)(*(u8**)(w5 + 0x138) + 0x30))(w5, 2);
        (*(WidgetFn*)(*(u8**)(w4 + 0x138) + 0x30))(w4, 2);
        (*(WidgetFn*)(*(u8**)(w6 + 0x138) + 0x30))(w6, 2);
        (*(WidgetFn*)(*(u8**)(w8 + 0x138) + 0x30))(w8, 2);
        if (fn_802FA554(rec) == 0) {
            UISetText(w0, (const char*)(gNetPlayerData + slot * 0x20 + 0x340), 1);
            UISetText(w1, lbl_805F9068, 1);
            u8* st = (u8*)gStringTable;
            const char* str;
            if (*(u8**)st != NULL && *(u32*)(st + 0xC) > 0x68Au) {
                str = *(const char**)(*(u8**)st + 0x1A28);
            } else {
                str = gEmptyString;
            }
            UISetText(w7, str, 1);
            (*(WidgetFn*)(*(u8**)(w8 + 0x138) + 0x2C))(w8, 2);
        } else {
            UISetText(w0, lbl_805F9068, 1);
            UISetText(w1, (const char*)(gNetPlayerData + slot * 0x20 + 0x340), 1);
            UISetText(w7, lbl_805F9068, 1);
            u32 f = gFriendSlotFlags[slot];
            if (f & 2) {
                (*(WidgetFn*)(*(u8**)(w4 + 0x138) + 0x2C))(w4, 2);
            } else if (f & 0x10) {
                (*(WidgetFn*)(*(u8**)(w5 + 0x138) + 0x2C))(w5, 2);
            } else if ((f & 4) || (f & 8)) {
                (*(WidgetFn*)(*(u8**)(w6 + 0x138) + 0x2C))(w6, 2);
            }
        }
        (*(WidgetFn*)(*(u8**)(w2 + 0x138) + 0x30))(w2, 2);
        (*(WidgetFn*)(*(u8**)(w3 + 0x138) + 0x2C))(w3, 2);
    }
}

// 0x800446BC
// Switches the GX state for drawing into a render target (arg1 = target descriptor) or, with
// arg1 NULL, restores the normal state; emits BP/XF writes to the write-gather pipe.
void fn_800446BC(u8* arg0, u8* arg1) {
    if (arg1 != NULL) {
        if (sRendRecording != 0 &&
            DisplayList_BytesWritten(lbl_80401108 + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
            Rend_NextDisplayList();
        }
        if (!(gGXShadowFlags & 2)) {
            u8 fl = gGXShadowFlags | 2;
            gGXShadowFlags = fl;
            if (fl & 1) {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0x400);
                GxXfWrite(0x1010, 0x441);
                GxBpWrite(0x283C0000);
                GxBpWrite(0xC008F2A4);
                GxBpWrite(0xC108E6F0);
                GxBpWrite(0xC208F80F);
                GxBpWrite(0xC308F070);
            } else {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0);
                GxXfWrite(0x100E, 0x442);
                GxXfWrite(0x1010, 0x442);
                GxBpWrite(0x28380040);
                GxBpWrite(0xC008F8AF);
                GxBpWrite(0xC108F2F0);
            }
        }
        GxBpWrite(0xFE000060);
        GxBpWrite((u32)*(u8*)(arg1 + 0x16) << 5 | 0x80000000);
        u32 w1c = *(u32*)(arg1 + 0x1C);
        if (gCachedTexImageAddr != w1c || gCachedTlutIndex != 0) {
            gTextureLoadCounter += 1;
            gCachedTexImageAddr = *(u32*)(arg1 + 0x1C);
            u32 hw = gTexFormatTable;
            gCachedTlutIndex = 0;
            GxBpWrite((((u32)*(u8*)(arg1 + 0x13) - 1) & 0xF) << 12 | 0x84000000);
            u32 fmt = *(u8*)(arg1 + 0x17);
            u32 v88 = (u32)*(u8*)(arg1 + 0x14) << 20 | 0x88000000 |
                      (((u32)*(u16*)(arg1 + 0xA) - 1) << 10) | ((u32)*(u16*)(arg1 + 0x8) - 1);
            GxBpWrite(v88);
            GxBpWrite((*(u32*)(gTexAddressTable + fmt * 0x20) >> 5) | 0x8C0D0000 | 0x8000);
            s32 alt = *(s32*)(lbl_80348A10 + fmt * 0x20);
            if (alt >= 0) {
                GxBpWrite(((u32)alt >> 5) | 0x900D0000 | 0x8000);
            } else {
                GxBpWrite(0x90000000);
            }
            GxBpWrite(((*(u32*)(arg1 + 0x1C) >> 5) & 0xFFFFFF) | 0x94000000);
            if (*(u8*)(arg1 + 0x11) != 0) {
                u32 hi = (hw >> 9) & 0x3FF;
                u32 v98 = ((hi | 0x98000000) & ~0x3FC00u) | (((u32)*(u8*)(arg1 + 0x15) << 10) & 0x3FC00);
                GxBpWrite(v98);
                GxBpWrite(0xFEFFFF00);
                GxBpWrite(0x0F000000);
                GxBpWrite(((*(u32*)(arg1 + 0x20) >> 5) & 0xFFFFFF) | 0x64000000);
                GxBpWrite(((hi | 0x65000000) & ~0x1FC00u) |
                          ((((u32)*(u8*)(arg1 + 0x11) >> 1) << 10) & 0x1FC00));
                GxBpWrite(0xFEFFFF00);
                GxBpWrite(0x0F000000);
            }
        }
        GxBpWrite(((u32)*(u16*)(arg1 + 0x8) - 1) | 0x30000000);
        GxBpWrite(((u32)*(u16*)(arg1 + 0xA) - 1) | 0x31000000);
        return;
    }
    if (gGXShadowFlags & 2) {
        u8 fl = gGXShadowFlags;
        gGXShadowFlags = fl & ~2;
        if (fl & 1) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0x1010, 0x441);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008F2A4);
            GxBpWrite(0xC108E6F0);
            return;
        }
        GxBpWrite(0xFE00000F);
        GxBpWrite(0);
        GxXfWrite(0x103F, 0);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0);
        GxXfWrite(0x100E, 0x442);
        GxXfWrite(0x1010, 0x442);
        GxBpWrite(0x28380000);
        GxBpWrite(0xC008FFFA);
        GxBpWrite(0xC108FFD0);
    }
}
// 0x80078BB8
// Builds the per-slot table of a 0x258-based record array: for each of arg0[0x8c] requested
// (a, b) pairs, finds b in the owner's list at +0xFD4 (stride 0x50 per a), sets up its record
// through WeldingPlate_Init (once per pair), then points arg0[0x90+i] at the record and passes a
// 50.0 / total-count value to fn_8007D2BC.
void Welding_BuildPlates(u8* arg0) {
    s32 spE8[0x14];   // per-request b index
    s32 sp98[0x14];   // per-request a index
    s32 sp138[0x3C];  // record slot per (a, b), -1 = unset
    s32 sp48[0x14];   // per-record counts
    char sp8[0x40];
    Welding_PickRandomPlates(arg0, spE8, sp98);
    memset(sp138, 0xFF, 0xF0);
    s32 count = *(s32*)(arg0 + 0x8C);
    *(s32*)(arg0 + 0x254) = 0;
    for (s32 i = 0; i < count; i++) sp48[i] = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        s32 a = sp98[i];
        s32 b = spE8[i];
        if (sp138[a * 0x14 + b] != -1) continue;
        s32 found = -1;
        for (s32 k = 0; k < 20; k++) {
            if (b == *(s32*)(arg0 + a * 0x50 + 0xFD4 + k * 4)) {
                found = k;
                break;
            }
        }
        if (found < 0) SysSprintf(sp8, lbl_8035ABC0, b, a);
        u8* base = arg0 + a * 0x50 + found * 4;
        u8* rec = arg0 + a * 0xF0 + found * 0xC;
        s32 n = WeldingPlate_Init(arg0 + (*(s32*)(arg0 + 0x254) << 6) + 0x258,
                            *(s32*)(base + 0x854), *(s32*)(base + 0x764), *(s32*)(base + 0x944),
                            rec + 0xA34, rec + 0xD04);
        s32 slot = *(s32*)(arg0 + 0x254);
        sp138[a * 0x14 + b] = slot;
        sp48[slot] += n;
        *(s32*)(arg0 + 0x254) = *(s32*)(arg0 + 0x254) + 1;
    }
    s32 total = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        s32 slot = sp138[sp98[i] * 0x14 + spE8[i]];
        *(u8**)(arg0 + 0x90 + i * 4) = arg0 + (slot << 6) + 0x258;
        total += sp48[sp138[sp98[i] * 0x14 + spE8[i]]];
    }
    total += WeldingPlate_Init(arg0 + 0x1D0, *(s32*)(arg0 + 0x10C8), *(s32*)(arg0 + 0x10C4),
                         *(s32*)(arg0 + 0x10CC), arg0 + 0x10D0, arg0 + 0x10DC);
    total += WeldingPlate_Init(arg0 + 0x210, *(s32*)(arg0 + 0x10EC), *(s32*)(arg0 + 0x10E8),
                         *(s32*)(arg0 + 0x10F0), arg0 + 0x10F4, arg0 + 0x1100);
    fn_8007D2BC(*(u8**)(arg0 + 0x760), lbl_805FD6A8 / (f32)total);
}
// 0x80082474
// Per-frame update of a chasing/steering entity: derives the offset to the player, steers the
// orientation, runs the optional pose/target logic, and finally writes the new position.
void BrainChunk_UpdateFlight(u8* arg0, s32 arg1, f32 farg0) {
    f32 spF8[3];
    Vec3 spEC;
    Vec3 spE0;
    f32 spD0[4];
    Vec3 spC0;
    f32 spB0[4];
    f32 spA0[4];
    Vec3 sp90;
    f32 sp84[3];
    f32 sp78[3];
    Vec3 sp6C;
    Vec3 sp60;
    f32 sp50[4];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp28[4];
    f32 sp18[4];
    u8* sp14;
    Scalar sp10;
    Scalar spC;
    Scalar sp8;
    f32 sp108[12];

    if (*(s32*)(arg0 + 0x264) == 2) {
        BrainTargetGetMouthPos(spF8, (u8*)(intptr_t)fn_8008294C(*(u8**)(arg0 + 0x2C0)));
        BrainChunk_SetupTossTo(arg0, spF8);
    }
    f32 t = *(f32*)(arg0 + 0x274);
    f32 lim = *(f32*)(arg0 + 0x27C);
    if (t >= lim) t = lim;
    BrainChunk_EvalArc(&spEC, arg0, t);
    u8* player = BrainTossFindTurntableLocator();
    Vec3Sub(&spE0, &spEC, (const Vec3*)(player + 8));
    Vec3SetZ(&spE0, lbl_805FD800);
    f32 dist = Vec3LengthSafe(&spE0);
    *(u8*)(arg0 + 0x2BD) = (dist >= fn_80082A04(*(u8**)(arg0 + 0x2C0)));
    if (fn_80082A0C(arg0, 2) == 0) {
        fn_8005263C(spD0);
        ScalarSet(&sp10, farg0);
        Vec3MulScalar(&spC0, (const Vec3*)(arg0 + 0x2A4), &sp10);
        fn_80082A20((u8*)spD0, Vec3GetX(&spC0));
        fn_80082A2C((u8*)spD0, Vec3GetY(&spC0));
        fn_80082A38((u8*)spD0, Vec3GetZ(&spC0));
        fn_80082A44((u8*)spD0, lbl_805FD800);
        fn_80082A50((u8*)spB0, (u8*)(uintptr_t)fn_800533A4(arg0));
        QuatMultiply(spA0, spD0, spB0);
        ScalarSet(&spC, lbl_805FD808);
        Vec4Scale(spA0, &spC);
        Vec4Add(spB0, spA0);
        QuatNormalize(spB0);
        fn_80082B20(arg0, spB0);
    }
    fn_801B6F34(arg0);
    s32 handled = 0;
    if (*(f32*)(arg0 + 0x274) >= *(f32*)(arg0 + 0x278) && arg1 == 0) {
        handled = BrainChunk_CollideWithHead(arg0, (u8*)(intptr_t)fn_8008294C(*(u8**)(arg0 + 0x2C0)));
        if (handled == 0) {
            handled = BrainChunk_CollideWithChunk(arg0, fn_80082B88(*(u8**)(arg0 + 0x2C0)));
        }
    }
    if ((*(f32*)(arg0 + 0x274) >= *(f32*)(arg0 + 0x27C) || *(u8*)(arg0 + 0x2BD) != 0) && handled == 0) {
        *(s32*)(arg0 + 0x2B8) = 2;
        if (*(u8*)(arg0 + 0x2BD) != 0 || fn_80082A0C(arg0, 1) == 0) {
            Vec3SetZ(&spEC, lbl_805FD82C);
            if (*(u8*)(arg0 + 0x2BD) != 0) {
                ScalarSet(&sp8, lbl_805FD830 * fn_80082A04(*(u8**)(arg0 + 0x2C0)));
                Vec3NormalizeTo(&sp60, &spE0);
                Vec3MulScalar(&sp6C, &sp60, &sp8);
                fn_80054484(&sp90, (const Vec3*)(player + 8), &sp6C);
                Vec3SetX(&spEC, Vec3GetX(&sp90));
                Vec3SetY(&spEC, Vec3GetY(&sp90));
                Vec3SetZ(&spEC, Vec3GetZ((const Vec3*)(intptr_t)fn_800526DC(arg0)));
                if (fn_80082A0C(arg0, 1) != 0) {
                    BrainChunk_SetState(arg0, 0);
                }
            }
            fn_80081E24(arg0, (f32*)&spEC);
            fn_80053208((u8*)sp50);
            fn_80082B20(arg0, sp50);
            EntitySyncTransform(arg0, 0);
            AttachedEffects_Update(arg0 + 0x94, arg0);
            u32 idx = AttachedEffects_FindRecord(arg0 + 0x94, 0x8E78D2A9u);
            sp14 = NULL;
            u32 hash = 0x0B478219u;
            u8* entry = *(u8**)(arg0 + 0x98) + idx * 0xC8;
            if (*(s32*)(arg0 + 0x264) == 3) hash = 0xC467864Eu;
            SpawnEffectAtVec3(gParticleEffectMgr, hash, (const f32*)fn_800526D4(entry + 0x38), &sp14);
            fn_80054AC0(sp14, (const Vec3*)fn_800526D4(entry + 0x38));
            fn_800359F4((u8*)sp84, lbl_805FD800, lbl_805FD824, lbl_805FD800);
            fn_80082C04(sp14, sp84);
            fn_80082D88(sp14, sp84);
            if (*(u8*)(arg0 + 0x2BD) != 0) {
                fn_800557B4((u8*)sp108);
                fn_80082F0C((u8*)sp44, lbl_805FD824);
                Mtx3FromAxisAngle((u8*)sp108, (const Vec3*)sp44, lbl_805FD834);
                for (s32 i = 0; i < *(s32*)(sp14 + 0x10); i++) {
                    u8* e = *(u8**)(sp14 + 0x14 + i * 4);
                    if (e != NULL) {
                        fn_80082F20((u8*)sp38, fn_80082F3C(*(u8**)(e + 0x5C)));
                        Mtx34TransformPoint(sp78, (u8*)sp108, (const Vec3*)sp38);
                        fn_80082BE0((u8*)sp18, (u8*)sp78);
                        fn_80082F68(sp28, sp18);
                        fn_80082F44(e, (u8*)sp28);
                    }
                }
            }
            fn_80082114(arg0);
            return;
        }
        fn_80081E24(arg0, (f32*)&spEC);
        return;
    }
    fn_80081E24(arg0, (f32*)&spEC);
}

// 0x800ECCCC
// Launches a projectile helper from self towards target: picks the start position from one of
// the locator records selected by info (or self's own position), jitters the aim direction by a
// random angle when spread is non-zero, rotates it by the helper's pitch and hands it to
// Prop_OnHit with its speed scale.
void Projectile_LaunchAtTarget(u8* arg0, void* owner, u8* target, u8* info, s32 flags1, s32 flags2, f32 spread) {
    typedef s32 (*TargetCheckFn)(void*);
    typedef u8* (*TargetPosFn)(void*, u8*, u8*);
    f32 aim[3];        // sp80
    f32 start[3];      // sp74
    f32 dir[3];        // sp5C
    f32 loc[12];       // sp90: locator record (+0x24..+0x2C = position)
    u8* helper = (u8*)SpawnHelper(owner, target);
    if (helper == NULL) return;
    u16 infoFlags = *(u16*)info;
    f32 pitch = *(f32*)(*(u8**)(helper + 0x228) + 0xD8);
    aim[0] = lbl_805FEB0C;
    aim[1] = lbl_805FEB0C;
    aim[2] = lbl_805FEB0C;
    s32 idx = (infoFlags & 1) ? (s32)*(u8*)(info + 2) : -1;
    s32 haveLoc;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(arg0)) {
            fn_801B55F4(arg0, (u8*)loc, idx);
            haveLoc = 1;
        } else {
            haveLoc = 0;
        }
    } else {
        idx = (infoFlags & 2) ? (s32)*(u8*)(info + 2) : -1;
        if (idx != -1) {
            u8* e = *(u8**)(arg0 + 0x98) + idx * 0xC8;
            haveLoc = 1;
            for (s32 i = 0; i < 12; i++) loc[i] = *(f32*)(e + 0x38 + i * 4);
        } else {
            haveLoc = 0;
        }
    }
    if (haveLoc != 0) {
        start[0] = loc[9];
        start[1] = loc[10];
        start[2] = loc[11];
    } else {
        start[0] = *(f32*)(arg0 + 0x18);
        start[1] = *(f32*)(arg0 + 0x1C);
        start[2] = *(f32*)(arg0 + 0x20);
    }
    if (target == NULL) return;
    if ((*(TargetCheckFn*)(*(u8**)target + 0x4C))(target) != 0 &&
        !(*(u32*)(*(u8**)(target + 0x4) + 0x1C) & 0x20)) {
        return;
    }
    f32* tp = (f32*)(*(TargetPosFn*)(*(u8**)target + 0x44))(target, arg0 + 0x18, arg0);
    aim[0] = tp[0];
    aim[1] = tp[1];
    aim[2] = tp[2];
    s32 noSpread = 0;
    if (spread > lbl_805FEB54 && spread < lbl_805FEB58) noSpread = 1;
    if (noSpread == 0) {
        // random direction in the XY plane, scaled by spread
        f32 ang = lbl_805FEB0C + lbl_805FEB5C * (lbl_805FEB1C * (f32)RandomU32());
        f32 sn = sinf(lbl_805FEB50 * ang);
        f32 cs = cosf(lbl_805FEB50 * ang);
        aim[0] += cs * spread;
        aim[1] += sn * spread;
        aim[2] += lbl_805FEB0C * spread;
    }
    f32 dx = aim[0] - start[0];
    f32 dy = aim[1] - start[1];
    f32 dz = aim[2] - start[2];
    aim[0] = dx;
    aim[1] = dy;
    aim[2] = dz;
    Vec3 n;
    if (dz * dz + (dx * dx + dy * dy) == 0.0f) {
        n.x = 0.0f;
        n.y = 0.0f;
        n.z = 0.0f;
    } else {
        n = Vec3Normalized(Vec3{ dx, dy, dz });
    }
    dir[0] = n.x;
    dir[1] = n.y;
    dir[2] = n.z;
    if (pitch != lbl_805FEB0C) {
        f32 ang = lbl_805FEB50 * pitch;
        f32 cs = cosf(ang);
        f32 sn = sinf(ang);
        f32 x = dir[0];
        f32 y = dir[1];
        f32 z = dir[2];
        dir[0] = x * cs + lbl_805FEB0C * sn;
        dir[1] = y * cs + lbl_805FEB0C * sn;
        dir[2] = z * cs + lbl_805FEB04 * sn;
    }
    f32 speed = *(f32*)(*(u8**)(helper + 0x228) + 0xB8);
    dir[0] *= speed;
    dir[1] *= speed;
    dir[2] *= speed;
    Prop_OnHit(helper, (u8*)start, dir, arg0, 0, flags1 | 0x4000, flags2 | 0x4000);
}

// Display list i of the ring (0x94 bytes each) and its submission record (0x14 bytes each).
static RendDL* DlAt(s32 i) { return (RendDL*)(lbl_80401108 + i * 0x94); }
static RendDLRecord* DlRecAt(s32 i) { return (RendDLRecord*)(lbl_80400FF0 + 0xAEC + i * 0x14); }

// 0x80154974
// Resets the GX matrix scratch area (identity at +0xE8, +0xB8; copy +0x58 -> +0x88), makes
// sure the current display list has room (closing it, submitting it and opening the next one
// when it does not), uploads the transposed +0x88 matrix as an XF matrix and re-identities +0xB8.
void fn_80154974(void) {
    static const s32 kTranspose[12] = { 0, 3, 6, 9, 1, 4, 7, 10, 2, 5, 8, 11 };
    f32* m58 = (f32*)(lbl_80400FF0 + 0x58);
    f32* m88 = (f32*)(lbl_80400FF0 + 0x88);
    f32* mE8 = (f32*)(lbl_80400FF0 + 0xE8);
    f32* m10 = (f32*)(lbl_80400FF0 + 0x10);
    f32* mB8 = (f32*)(lbl_80400FF0 + 0xB8);
    for (s32 i = 0; i < 12; i++) mE8[i] = (i % 4 == 0) ? 1.0f : 0.0f;  // 3x4 identity
    for (s32 i = 0; i < 12; i++) m88[i] = m58[i];
    if (DisplayList_BytesWritten(DlAt(sRendCurDL)) + 0x10FC > sRendDLFlushedEnd) {
        if (sRendRecording != 0) {
            RendDLEnd(DlAt(sRendCurDL));
            s32 rest = 0x24000 - sRendDLFlushedEnd;
            if (rest != 0) {
                fn_80142ED0(RendDLGetBase(DlAt(sRendCurDL)) + sRendDLFlushedEnd, rest);
            }
            if (sRendDeferSubmit != 0) {
                sRendDeferCount += 1;
            } else {
                RendThreadSubmitDL(DlRecAt(sRendCurDL), sRendKeepDLs == 0);
            }
            sRendRecording = 0;
            sRendDLCursor = NULL;
            sRendDLCapacity = 0;
            sRendDLFlushedEnd = 0;
            sRendDLBytesLeft = 0;
            if (sRendKeepDLs != 0) sRendKeptDLCount += 1;
            s32 next = sRendCurDL + 1;
            sRendCurDL = next;
            if (next >= 0x11) sRendCurDL = 0;
            if (sRendDeferSubmit != 0 && RendHasFreeDL() == 0 && sRendDeferSubmit != 0) {
                RendThreadSync();
                s32 head = sRendDeferHead;
                s32 count = sRendDeferCount;
                while (count > 0) {
                    RendThreadSubmitDL(DlRecAt(head), sRendKeepDLs == 0);
                    head = sRendDeferHead + 1;
                    sRendDeferHead = head;
                    if (head >= 0x11) {
                        sRendDeferHead = 0;
                        head = 0;
                    }
                    count = sRendDeferCount - 1;
                    sRendDeferCount = count;
                }
                sRendDeferSubmit = 0;
                sRendDeferHead = 0;
                sRendDeferCount = 0;
            }
            RendWaitFreeDL();
            RendDLBegin(DlAt(sRendCurDL), DlRecAt(sRendCurDL));
            sRendRecording = 1;
            sRendDLCapacity = 0x24000;
            sRendDLFlushedEnd = 0x24000;
            sRendDLBytesLeft = 0;
            sRendDLCursor = RendDLGetBase(DlAt(sRendCurDL));
            sRendDLBalance -= 1;
        }
        DisplayList_BytesWritten(DlAt(sRendCurDL));
    }
    // transpose the 3x4 matrix at +0x88 into +0x10 and upload it as XF matrix 0 (12 words)
    f32 t[12];
    for (s32 i = 0; i < 12; i++) t[i] = m88[kTranspose[i]];
    for (s32 i = 0; i < 12; i++) m10[i] = t[i];
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0xB;
    GXWGFifo._u16 = 0;
    for (s32 i = 0; i < 12; i++) GXWGFifo._f32 = m10[i];
    for (s32 i = 0; i < 12; i++) mB8[i] = (i % 4 == 0) ? 1.0f : 0.0f;
    fn_80154398();
}

// Bits per pixel of a GX texture format (0 for formats without a plain size).
static s32 TexFmtBits(u32 fmt) {
    static const u8 kBits[25] = { 16, 16, 16, 32, 4, 8, 0, 0, 4, 8, 8, 4, 8,
                                  8, 4, 4, 8, 8, 16, 16, 16, 16, 32, 16, 32 };
    return fmt > 0x18 ? 0 : kBits[fmt];
}

// 0x8014ACCC
// Computes the size of a texture image of format fmt (0..0x18) and size w x h: rounds w/h up to
// the format's block size, then returns the row stride (outStride), total byte size (outSize)
// and the rounded dimensions. mode selects the layout variant (0..6; others use the default).
// A non-positive w or h zeroes all outputs.
void fn_8014ACCC(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH) {
    s32 stride;
    s32 size;
    if (w < 1 || h < 1) {
        if (outStride) *outStride = 0;
        if (outSize) *outSize = 0;
        if (outW) *outW = 0;
        if (outH) *outH = 0;
        return;
    }
    switch (mode > 6 ? 0 : mode) {
    case 1:
        if ((u32)fmt <= 10) {
            switch (fmt) {
            case 0: case 1: case 2: w = (w + 7) & ~7; break;
            case 3: w = (w + 3) & ~3; break;
            case 4: w = (w + 0x1F) & ~0x1F; break;
            case 5: w = (w + 0xF) & ~0xF; break;
            case 8: w = (w + 7) & ~7; h = (h + 3) & ~3; break;
            case 9: case 10: w = (w + 3) & ~3; h = (h + 3) & ~3; break;
            default: break;
            }
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = stride * h;
        break;
    case 4:
        if ((u32)(fmt - 5) <= 0x12) {
            switch (fmt - 5) {
            case 0: case 11: case 12:
                w = (w + 7) & ~7;
                h = (h + 3) & ~3;
                break;
            case 3: case 6: case 10:
                w = (w + 7) & ~7;
                h = (h + 7) & ~7;
                break;
            case 13: case 14: case 17: case 18:
                w = (w + 3) & ~3;
                h = (h + 3) & ~3;
                break;
            default:
                break;
            }
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = (stride * h + 0x1F) & ~0x1F;
        break;
    case 5:
        if (fmt >= 8 && fmt < 0xB) {
            w = (w + 0x7F) & ~0x7F;
            h = (h + 0x7F) & ~0x7F;
        } else {
            w = (w + 0x1F) & ~0x1F;
            h = (h + 0x1F) & ~0x1F;
        }
        if ((u32)(fmt - 8) <= 2) {
            stride = ((w / 4) * (fmt == 8 ? 8 : 0x10) + 0xFF) & ~0xFF;
            size = (h / 4) * stride;
        } else {
            s32 bits = TexFmtBits((u32)fmt);
            stride = (((w * bits + 4) / 8) + 0xFF) & ~0xFF;
            w = bits != 0 ? (stride * 8) / bits : 0;
            size = stride * h;
        }
        break;
    default:
        // modes 0, 2, 3, 6 and everything above 6 share the plain layout
        if (fmt >= 8 && fmt < 0xB) {
            w = (w + 3) & ~3;
            h = (h + 3) & ~3;
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = stride * h;
        break;
    }
    if (outStride) *outStride = stride;
    if (outSize) *outSize = size;
    if (outW) *outW = w;
    if (outH) *outH = h;
}

// 0x80169C6C
// Debug dump of the lists of a resource manager: for each entry of its four lists it runs the
// per-entry pass (fn_8018409C / fn_8016A324 / fn_80175088 / fn_80173568) and, when arg1 is 0,
// formats a description line into a local buffer.
void TextureDescribe(u8* arg0, s32 arg1) {
    char buf208[0x100];
    char buf108[0x100];
    char buf8[0x100];
    for (u8* n = *(u8**)(arg0 + 0x4); n != NULL; n = *(u8**)n) {
        u8* item = n - 0x28;
        const char* s1 = lbl_805F9260;
        switch (*(u8*)(n - 0x1A)) {
        case 0x10: s1 = lbl_805F9264; break;
        case 0x20: s1 = lbl_805F926C; break;
        case 0x08: s1 = lbl_805F9274; break;
        case 0x04: s1 = lbl_805F927C; break;
        default: break;
        }
        const char* s2 = lbl_805F9260;
        switch (*(u8*)(item + 0xD)) {
        case 0: case 19: s2 = lbl_805F9284; break;
        case 1: case 20: s2 = lbl_805F9290; break;
        case 2: case 21: s2 = lbl_805F9298; break;
        case 4: case 11: s2 = lbl_80376850 + 0x0; break;
        case 5: s2 = lbl_80376850 + 0xC; break;
        case 8: s2 = lbl_805F92A0; break;
        case 9: s2 = lbl_805F92A8; break;
        case 10: s2 = lbl_805F92B0; break;
        case 12: s2 = lbl_80376850 + 0x18; break;
        case 13: s2 = lbl_80376850 + 0x28; break;
        case 14: case 15: case 17: s2 = lbl_80376850 + 0x38; break;
        case 16: case 18: s2 = lbl_80376850 + 0x48; break;
        case 23: s2 = lbl_805F92B8; break;
        default: break;
        }
        const char* s3 = lbl_805F9260;
        if ((s32)*(u8*)(item + 0x11) * 8 > 0) {
            switch (*(u8*)(item + 0x10)) {
            case 0: case 5: s3 = lbl_805F92C0; break;
            case 1: s3 = lbl_805F92C8; break;
            case 2: s3 = lbl_805F92D0; break;
            case 3: s3 = lbl_805F92D8; break;
            case 4: s3 = lbl_80376850 + 0x58; break;
            case 6: s3 = lbl_805F92E0; break;
            case 7: case 8: s3 = lbl_805F92E8; break;
            default: break;
            }
        }
        fn_8018409C(item);
        if (arg1 == 0) {
            SysSprintf(buf208, lbl_80376850 + 0x68, (s32)*(u16*)(item + 0x4), (s32)*(u16*)(item + 0x6),
                       (s32)*(u8*)(item + 0x13), s1, s2, s3);
        }
    }
    for (u8* n = *(u8**)(arg0 + 0x1C); n != NULL; n = *(u8**)n) {
        u8* item = n - 0x4;
        const char* s = lbl_805F9260;
        s32 kind = *(s32*)(n + 0x10);
        if (kind == 1) {
            s = lbl_805F92F4;
        } else if (kind >= 0) {
            s = lbl_805F92F0;
        }
        s32 count = *(s32*)(item + 0x18);
        s32 total = 0;
        for (s32 i = 0; i < count; i++) {
            total += *(s32*)(item + *(s32*)(item + 0x24) + i * 8 + 4);
        }
        fn_8016A324(item);
        if (arg1 == 0) {
            SysSprintf(buf108, lbl_80376850 + 0x78, s, count, total);
        }
    }
    for (u8* n = *(u8**)(arg0 + 0x10); n != NULL; n = *(u8**)n) {
        fn_80175088(n - 0x10);
    }
    for (u8* n = *(u8**)(arg0 + 0x28); n != NULL; n = *(u8**)n) {
        u8* item = n - 0x4;
        fn_80173568(item);
        if (arg1 == 0) {
            const char* s = lbl_805F9300;
            switch (*(s32*)(item + 0x60)) {
            case 1: s = lbl_805F9308; break;
            case 2: s = lbl_805F9310; break;
            case 3: s = lbl_805F9318; break;
            default: break;
            }
            SysSprintf(buf8, lbl_80376850 + 0x90, s, *(s32*)(item + 0x1C), *(s32*)(item + 0x18));
        }
    }
}
}
