#include <string.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/part.h"
#include "game/node_ref.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32      fn_8033B1C0(const char* name, u8* entry);                // 0x8033B1C0

int SysSprintf(char* buf, const char* fmt, ...);

s32 SgAnimData_CalcSize(u8* p);                                              // 0x8016A324

s32 fn_80173568(u8* p);                                              // 0x80173568

s32 SgMaterial_CalcSize(u8* p);                                              // 0x80175088

u32 Texture_GetMemorySize(u8* p);                                               // 0x8018409C

extern const char lbl_80376850[];            // 0x80376850 (format strings)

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

void*  IdPoolNext(void* pool);                                                                  // 0x801E6EB0

void   SirFinishLoad(void* loader, void** handle);                                              // 0x801E6C44

void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);                 // 0x801E6138

u32    StringHash(const char* s);                                                               // 0x801EB704

s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2);                                                // 0x8016B5E0

u8*    ChunkReader_ReadTexture(u8* obj, s32 a, const char* name);                                           // 0x8016B724

char*  Path_GetFileName(char* s);                                                                    // 0x801D8ADC

s32    SirLoader_GetFileSize(u8* pool, const char* name, u32 hash);                                       // 0x801E5F48

extern u8          gSirLoader[];                // 0x8048A8F0

extern u8          gTextureSlots[];           // 0x803C75C8 (0x7D0 records of 0x40 bytes)

extern "C" MEMAllocator gSysAllocator;            // 0x803F2870

extern const char  gStrSharedTexture[];           // 0x8036C8DC (name for the ".sir" format)

extern const char  gSirNameFormat[];           // 0x805F8EB8 (".sir" file name format)

extern const char  gIdNameFormat[];           // 0x805F8EDC (id-name buffer format)

extern u8*         gTextureLoadBuffer;             // 0x805FB220 (texture load buffer)

extern u8*         lbl_805FB224;             // 0x805FB224

extern u8          gTextureLoadInProgress;             // 0x805FB228

extern s32         gTextureLoadSlot;             // 0x805FB22C

extern s32         gNextTextureSlot;             // 0x805FB230

extern s32         gTextureSlotsInUse;             // 0x805FB234

extern u8*         gTextureCache;             // 0x805FB5A8 (texture manager)

extern "C" u8* PortModIcon(const char* name);   // PC port
}

extern void* gTextureCacheSecond;              // 0x805FB5AC second list head

extern "C" {
void   TextureRelease(void* tex);                                    // 0x80184028

void   SgList_Remove(void* p);                                         // 0x801731C8

void   SgList_Append(u8* list, u8* node);                              // 0x8017323C

void* ScreenSetsCurrent(void* sets);                                // 0x8018D1E4

s32   fn_80109A0C(s32 id);                                            // 0x80109A0C

s32   IdNameRecord_Reset(s32 a0);                                          // 0x801098DC

BOOL  ScreenSet_HasScreen(void* set, void* w);                              // 0x80198C34

void* ScreenSetFindWidget(void* set, u32 hash);                     // 0x80198E34
}

extern "C++" void* gScreenSets;   // 0x805FB654

extern void* gQuestCounterState;        // 0x805FB1C8 (state record pointer)

extern "C" {
u8*    BuildWiiTextureFileName(char* path, const char* name);                // 0x801D8D80 (texture file load)

void   UIElement_PlayUIAnim(u32 element, u32 anim);

void   UIImage_SetTexture(u32 a0, BOOL a1);                            // 0x80191B68

void   UIScreen_PopScreen(u32 hash);

void   UIScreen_Push(u32 hash);

void   TexturePopup_UpdateCounter(u8* self);                                          // 0x800E6684

void   PartInfoPanel_Refresh(u8* self);                                          // 0x800E6CD0

void   SaveRemoveNotice(u8* p, u32 id);
}

extern u8*          gSaveSystem;             // save block pointer

extern "C" {
s32 TextureLoadQueue_Poll(void* slot);  // 0x80109600

extern u8  gTexAddressTable[];     // 0x80348950 (0x20-byte records, u32 at +0)

extern u8  lbl_80348A10[];     // 0x80348A10 (0x20-byte records, s32 at +0)

extern s32 gCachedTexImageAddr[8];    // 0x8040ADF0

extern s32 gCachedTlutIndex[8];    // 0x8040AE10

extern s32 gTextureLoadCounter;       // 0x805FB4B0

void   SgOwner_ReleaseAll(void* p);                                                    // 0x8016992C

extern u8*  gSgMem;          // global object pointer

extern u8*  lbl_805FB5B0;           // 0x805FB5B0
}

typedef u8* (*AllocFn)(s32 size, s32 a, s32 b, const char* name, s32 c);

extern "C" {
s32   Image_InitHeader(u8* target, s32 w, s32 h, s32 fmt, s32 a, s32 b, const char* name);  // 0x801499F8

void* fn_80150DD4(void);                                                // 0x80150DD4

void Rend_SubmitDLAndWaitIdle(void);                                                 // 0x80151014

void Rend_WaitIdle(void);                                                 // 0x80151244

extern s32 gFrameBufferWidth;               // stride element count

extern s32 gFrameBufferHeight;               // row count

void TextureOwner_ReleaseSlot(u8* arg0, u8* arg1);  // 0x8016964C

u8* TextureCache_FindByName(const char* name);  // 0x8016A08C

// Walks one texture list (node link at +0, name at node+0x35 with node = link - 0x28) and returns
// the first node whose name matches, or NULL.
static u8* SearchTextureList(u8* cur, const char* name) {
    while (cur != NULL) {
        u8* node = cur - 0x28;
        if (fn_8033B1C0(name, node + 0x35) == 0) {
            return node;
        }
        cur = *(u8**)cur;
    }
    return NULL;
}
}

// Writes one BP register through the write-gather pipe (opcode 0x61 then the 32-bit word).
static inline void GxBp(u32 v) {
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = v;
}

extern "C" {
// 0x800E6468
// Per-frame update of the on-screen texture/photo widget 0x353388F2: pops it when nothing is
// queued (count at gSaveSystem+0x8E8 <= 0 and +0x11 clear, releasing the held texture), else
// pushes it, advances the timer at +0x14, plays the 0x9C543022 transition animation or calls
// PartInfoPanel_Refresh once the timer passes 1.0 and swaps in a freshly loaded texture from TextureLoadQueue_Poll.
void TexturePopup_Update(u8* self, f32 dt) {
    TexturePopup_UpdateCounter(self);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* widget = ScreenSetFindWidget(set, 0x353388F2u);
    s32 queued = *(s32*)(gSaveSystem + 0x8E8);
    if (queued <= 0 && *(u8*)(self + 0x11) == 0) {
        if (widget != NULL && ScreenSet_HasScreen(set, widget) != 0 && UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            u8* tex = *(u8**)self;
            if (tex != NULL) {
                s32 rc = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = rc;
                if (rc == 0) TextureRelease(tex);
                *(u8**)self = NULL;
            }
            UIScreen_PopScreen(0x353388F2u);
        }
    } else if (widget != NULL && queued > 0) {
        BOOL shown = ScreenSet_HasScreen(set, widget);
        if (shown == 0) {
            UIScreen_Push(0x353388F2u);
            shown = ScreenSet_HasScreen(set, widget);
        }
        if (shown != 0 && UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            f32 t = *(f32*)(self + 0x14) + dt;
            *(f32*)(self + 0x14) = t;
            if (t > 1.0f) {
                if (*(u8*)(self + 0x11) != 0) {
                    UIElement_PlayUIAnim(0x24542991u, 0x9C543022u);
                    *(u8*)(self + 0x11) = 0;
                    *(f32*)(self + 0x14) = 0.0f;
                    SaveRemoveNotice(gSaveSystem, *(u32*)(self + 0x24));
                } else {
                    PartInfoPanel_Refresh(self);
                }
            }
            if (*(u8**)(self + 4) != NULL && fn_80109A0C(*(s32*)(self + 4)) == 0 && *(u8*)(self + 0x11) != 0) {
                *(f32*)(self + 0x14) = 0.0f;
                if (TextureLoadQueue_Poll(self + 4) != 0) {
                    u8* tex = *(u8**)(self + 4);
                    *(u8**)self = tex;
                    *(u8**)(self + 4) = NULL;
                    UIImage_SetTexture(0x5881687Au, (BOOL)(intptr_t)tex);
                    UIElement_PlayUIAnim(0x24542991u, 0x5C877396u);
                }
            }
        }
    }
}

// 0x800E6A84
// Closes the popup screen if open, clears the flag bytes (+0x11, and +0x10 if arg0), drops the
// texture reference at +0 and releases the handle at +4.
void TexturePopup_Close(s32 arg0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* w = ScreenSetFindWidget(set, 0x353388F2u);
        if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
            UIElement_Reset(0x24542991u);
            UIImage_SetTexture(0x5881687Au, 0);
            UIScreen_PopScreen(0x353388F2u);
        }
    }
    if (*(u8*)((u8*)gQuestCounterState + 0x11) != 0) *(u8*)((u8*)gQuestCounterState + 0x11) = 0;
    if (arg0 != 0) *(u8*)((u8*)gQuestCounterState + 0x10) = 0;
    u8* tex = *(u8**)gQuestCounterState;
    if (tex != NULL) {
        s32 rc = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = rc;
        if (rc <= 0 && rc == 0) TextureRelease(tex);
        *(u8**)gQuestCounterState = NULL;
    }
    u8* rec = (u8*)gQuestCounterState;
    tex = *(u8**)rec;
    if (tex != NULL) {
        s32 rc = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = rc;
        if (rc <= 0 && rc == 0) TextureRelease(tex);
        *(u8**)rec = NULL;
    }
    if (*(s32*)(rec + 0x4) != 0) {
        if (fn_80109A0C(*(s32*)(rec + 0x4)) == 0) IdNameRecord_Reset(*(s32*)(rec + 0x4));
        *(s32*)(rec + 0x4) = 0;
    }
}

// 0x80109330
// Looks up a shared texture by name: returns the cached one (bumping its refcount at +0x24) or,
// on a miss, loads "<shared>.sir" into the shared buffer (initialising the 0x7D0-entry id table and
// buffer on first use) and registers the new texture with the texture manager.
void* TextureLoadShared(const char* name) {
    char path1[0x80];
    char path2[0x80];
    u8   obj[12];
    void* handle;

    u32 hash = StringHash(name);
    SysSprintf(path1, gSirNameFormat, gStrSharedTexture);
    s32 id = SirLoader_GetFileSize(gSirLoader, path1, hash);
    char* shortName = Path_GetFileName((char*)name);
    u8* tex = TextureCache_FindByName(shortName);
    if (tex != NULL) {
        *(s32*)(tex + 0x24) = *(s32*)(tex + 0x24) + 1;
        return tex;
    }
    // PC port: a name shared_texture.sir does not have (a mod's part has no picture on the disc) is not loaded:
    // SirLoad would find no entry and crash. NULL makes the callers ask for their placeholder picture.
    if (id == 0) return PortModIcon(shortName);   // but a mod can bring the picture (port_modicon.cpp)
    if (gTextureLoadBuffer == NULL) {
        gNextTextureSlot = 1;
        u8* rec = gTextureSlots;
        gTextureLoadSlot = 1;
        gTextureSlotsInUse = 0;
        gTextureLoadInProgress = 0;
        for (s32 i = 0; i < 0x7D0; i++) {
            *(void**)rec = IdPoolNext(gSirLoader);
            *(s32*)(rec + 0x4) = 0;
            *(s32*)(rec + 0x38) = 0;
            SysSprintf((char*)(rec + 8), gIdNameFormat);
            *(s32*)(rec + 0x3C) = 0;
            rec += 0x40;
        }
        if (gTextureLoadBuffer == NULL) {
            u8* buf = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0xC0000);
            lbl_805FB224 = buf;
            gTextureLoadBuffer = buf;
        }
    }
    u8* dst = gTextureLoadBuffer;
    SysSprintf(path2, gSirNameFormat, gStrSharedTexture);
    void* loaded = SirLoad(gSirLoader, path2, dst, 0xC0000, (s32)hash);
    BOOL ok;
    if (loaded == (void*)-1) {
        ok = FALSE;
    } else {
        handle = loaded;
        SirFinishLoad(gSirLoader, &handle);
        ok = TRUE;
    }
    if (ok) {
        CheckWiiFileVersion(obj, gTextureLoadBuffer, id);
        tex = ChunkReader_ReadTexture(obj, 0, shortName);
        if (tex != NULL) TextureOwner_ReleaseSlot(gTextureCache, tex);
    }
    return tex;
}

// 0x8015A144
// Copy the primary block (+0x14 bytes to +0x18) and the strided block (+0xD count x +0xE stride to +0x1C)
// from *arg1, advance *arg1 with 4-byte alignment, then flush both destinations.
void TextureRecord_ReadBlocks(u8* arg0, u8** arg1) {
    u32 size;
    u32 len;
    u8 count;
    u8* next;

    size = *(u32*)(arg0 + 0x14);
    memcpy(*(void**)(arg0 + 0x18), *arg1, size);
    next = *arg1 + size;
    *arg1 = next;
    count = *(u8*)(arg0 + 0xD);
    if (count != 0) {
        len = (u32)*(u8*)(arg0 + 0xE) * count;
        memcpy(*(void**)(arg0 + 0x1C), next, len);
        *arg1 = *arg1 + len;
    }
    *arg1 = (u8*)(((uintptr_t)*arg1 + 3) & ~(uintptr_t)3);
    DCFlushRange(*(void**)(arg0 + 0x18), *(u32*)(arg0 + 0x14));
    if (count != 0) {
        DCFlushRange(*(void**)(arg0 + 0x1C), (u32)*(u8*)(arg0 + 0xE) * count);
    }
}

// 0x8015A39C
// Programs the GX copy/texture state from a 0x20-byte descriptor: size, format, address
// (re-sent only when the address or the shadow word changed), optional second image.
void Texture_ProgramGX(u8* arg0) {
    GxBp(0xFE000060u);
    GxBp(((u32)*(u8*)(arg0 + 0x12) << 5) | 0x80000000u);
    if ((u32)gCachedTexImageAddr[0] != *(u32*)(arg0 + 0x18) || gCachedTlutIndex[0] != 0) {
        gTextureLoadCounter = gTextureLoadCounter + 1;
        gCachedTexImageAddr[0] = *(s32*)(arg0 + 0x18);
        gCachedTlutIndex[0] = 0;
        u8 tex = *(u8*)(arg0 + 0x13);
        s32 second = *(s32*)(lbl_80348A10 + tex * 0x20);
        GxBp((((u32)*(u8*)(arg0 + 0xF) - 1) & 0xF) << 12 | 0x84000000u);
        GxBp(((u32)*(u16*)(arg0 + 0x4) - 1) | (((u32)*(u16*)(arg0 + 0x6) - 1) << 10) |
             ((u32)*(u8*)(arg0 + 0x10) << 20) | 0x88000000u);
        GxBp((*(u32*)(gTexAddressTable + tex * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
        if (second >= 0) {
            GxBp(((u32)second >> 5) | 0x900D0000u | 0x8000u);
        } else {
            GxBp(0x90000000u);
        }
        GxBp(((*(u32*)(arg0 + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
        if (*(u8*)(arg0 + 0xD) != 0) {
            GxBp(((u32)*(u8*)(arg0 + 0x11) << 10) | 0x98000200u);
            GxBp(0xFEFFFF00u);
            GxBp(0x0F000000u);
            GxBp(((*(u32*)(arg0 + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
            GxBp((((u32)*(u8*)(arg0 + 0xD) << 9) & 0xFFFFFC00u) | 0x65000200u);
            GxBp(0xFEFFFF00u);
            GxBp(0x0F000000u);
        }
    }
    GxBp(((u32)*(u16*)(arg0 + 0x4) - 1) | 0x30000000u);
    GxBp(((u32)*(u16*)(arg0 + 0x6) - 1) | 0x31000000u);
}

// 0x8015AAE8
// Frees the two owned blocks at +0x18 and +0x1C (the latter only when the flag at +0xD is set)
// and clears the low flag bit at +0xB.
void Texture_FreeBlocks(void* arg0) {
    u8* p = (u8*)arg0;
    void* a = *(void**)(p + 0x18);
    if (a != NULL) {
        gRendMem->free(a);
    }
    *(void**)(p + 0x18) = NULL;
    if (*(u8*)(p + 0xD) != 0) {
        gRendMem->free(*(void**)(p + 0x1C));
        *(void**)(p + 0x1C) = NULL;
    }
    *(u8*)(p + 0xB) &= 0xFE;
}

// Copies the current slice of the row buffer into dst, one row every arg2 bytes.
// arg0 is unused by the original.
// 0x8015DE90
void TextureCopyJob_CopySlice(void* arg0, u8* arg1, s32 arg2) {
    s32 i = 0;
    s32 off = 0;
    (void)arg0;

    Rend_SubmitDLAndWaitIdle();
    Rend_WaitIdle();
    while (i < gFrameBufferHeight) {
        u8* src = (u8*)fn_80150DD4();
        memcpy(arg1 + off, src + i * gFrameBufferWidth * 2, gFrameBufferWidth * 2);
        off += arg2;
        i += 1;
    }
}

// 0x8016964C
// Reference-counted release of a slot: moves the owner's entry at arg1+0x28 out of the list
// when the owner changes, frees the owner once its count reaches zero, then re-registers.
void TextureOwner_ReleaseSlot(u8* arg0, u8* arg1) {
    u8* cur = *(u8**)(arg1 + 0x30);
    u8* owner = (cur != NULL) ? cur - 4 : NULL;

    if (owner != arg0) {
        *(s32*)(arg1 + 0x24) = *(s32*)(arg1 + 0x24) + 1;
        if (owner != NULL) {
            u8* cur2 = *(u8**)(arg1 + 0x30);
            u8* owner2 = (cur2 != NULL) ? cur2 - 4 : NULL;
            if (owner2 == owner) {
                SgList_Remove(arg1 + 0x28);
                s32 count = *(s32*)(arg1 + 0x24) - 1;
                *(s32*)(arg1 + 0x24) = count;
                if (count == 0) {
                    TextureRelease(arg1);
                }
            }
        }
        SgList_Append(arg0 + 4, arg1 + 0x28);
    }
}

// 0x80169770
// Walk the list headed at arg0+4 (link at node+0, entry at node-0x28, name at entry+0x35) and return the entry matching name, or NULL.
u8* TextureList_FindByName(u8* arg0, const char* name) {
    u8* node = *(u8**)(arg0 + 0x4);
    while (node != NULL) {
        u8* entry = node - 0x28;
        if (fn_8033B1C0(name, entry + 0x35) == 0) {
            return entry;
        }
        node = *(u8**)node;
    }
    return NULL;
}

// 0x80169C6C
// Debug dump of the lists of a resource manager: for each entry of its four lists it runs the
// per-entry pass (Texture_GetMemorySize / SgAnimData_CalcSize / SgMaterial_CalcSize / fn_80173568) and, when arg1 is 0,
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
        Texture_GetMemorySize(item);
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
        SgAnimData_CalcSize(item);
        if (arg1 == 0) {
            SysSprintf(buf108, lbl_80376850 + 0x78, s, count, total);
        }
    }
    for (u8* n = *(u8**)(arg0 + 0x10); n != NULL; n = *(u8**)n) {
        SgMaterial_CalcSize(n - 0x10);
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

// 0x8016A08C
// Looks a texture up by name in the main list, then in the second list if it is a different list.
u8* TextureCache_FindByName(const char* name) {
    u8* found = SearchTextureList(*(u8**)(gTextureCache + 0x4), name);
    if ((found == NULL) && ((u8*)gTextureCache != (u8*)gTextureCacheSecond)) {
        found = SearchTextureList(*(u8**)((u8*)gTextureCacheSecond + 0x4), name);
    }
    return found;
}

// 0x8016A14C
// Allocates (0x34 bytes, align 0x10, via the allocator object's function at +0) and clears two
// list-head records (tag 0x42) into gTextureCacheSecond / lbl_805FB5B0; the texture manager pointer
// gTextureCache ends up pointing at gTextureCacheSecond.
void TextureCache_Create(void) {
    typedef u8* (*AllocFn)(s32, s32, s32, s32, s32);
    gTextureCache = NULL;
    u8* t = (*(AllocFn*)gSgMem)(0x34, 0x10, 0, 0, 0);
    for (s32 o = 0x4; o <= 0x30; o += 4) {
        *(s32*)(t + o) = 0;
    }
    *(s32*)t = 0x42;
    gTextureCacheSecond = t;
    if (lbl_805FB5B0 == NULL) {
        u8* t2 = (*(AllocFn*)gSgMem)(0x34, 0x10, 0, 0, 0);
        for (s32 o = 0x4; o <= 0x30; o += 4) {
            *(s32*)(t2 + o) = 0;
        }
        *(s32*)t2 = 0x42;
        lbl_805FB5B0 = t2;
    }
    gTextureCache = (u8*)gTextureCacheSecond;
}

// 0x8016A254
// Detaches the global object at gTextureCacheSecond, releases it, clears its first word and calls the
// destructor slot (+4) of gSgMem.
void TextureCache_Release(void) {
    void* obj = gTextureCacheSecond;
    gTextureCache = NULL;
    gTextureCacheSecond = NULL;
    SgOwner_ReleaseAll(obj);
    *(s32*)obj = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(obj, gSgMem);
}

// 0x801840E4
// Reads a texture record from a data stream (cursor *cur): skips the entry (size + name), returns
// NULL if TextureList_FindByName already knows the name, else allocates and fills a 0x38+ record.
u8* TextureRecord_ReadFromStream(u8* arg0, u8** cur, const char* nameOverride) {
    u8* start = *cur;
    s32 size = *(s32*)start;
    const char* name = (const char*)(start + 4);
    *cur = (u8*)name;
    *cur = *cur + strlen(name) + 1;
    if (nameOverride != NULL) name = nameOverride;
    if (arg0 != NULL && TextureList_FindByName(arg0, name) != 0) {
        *cur = start + size;
        return NULL;
    }
    u8* p = *cur;
    u8 fmt = p[0];
    u8 a = p[1];
    u8 b = p[2];
    u8 flag = p[3];
    u8* q = (u8*)(((uintptr_t)(p + 7)) & ~(uintptr_t)3);
    u16 w = *(u16*)q;
    u16 h = *(u16*)(q + 2);
    *cur = q + 4;
    u8* rec = (*(AllocFn*)gSgMem)((s32)strlen(name) + 0x38, 0x10, 0x14, name, 0);
    strcpy((char*)(rec + 0x35), name);
    *(s32*)(rec + 0x0) = 0x54;
    *(s32*)(rec + 0x24) = 1;
    *(s32*)(rec + 0x28) = 0;
    *(s32*)(rec + 0x2C) = 0;
    *(s32*)(rec + 0x30) = 0;
    *(u8*)(rec + 0x34) = 0;
    Image_InitHeader(rec + 4, w, h, fmt, a, b, name);
    *(u8*)(rec + 0x34) = flag;
    TextureRecord_ReadBlocks(rec + 4, cur);
    return rec;
}

// 0x801D8E80
// Loads a texture by name: builds "textures/<name>", takes the file part after the last slash and
// looks it up in the texture cache (bumping the reference count). Otherwise it loads the file
// (retrying once) and registers it. Then the same with "_0" appended. Returns the texture or NULL.
void* TextureLoad(const char* name) {
    char path[0x100];
    strcpy(path, "textures/");   // 0x80384420
    strcat(path, name);
    s32 n = (s32)strlen(path);
    const char* file = path;
    for (s32 i = n; i >= 0; i--) {
        char c = path[i];
        if (c == '\\' || c == '/') {
            file = path + i + 1;
            break;
        }
    }

    u8* tex = TextureCache_FindByName(file);
    if (tex != NULL) {
        *(s32*)(tex + 0x24) += 1;
        return tex;
    }
    tex = BuildWiiTextureFileName(path, file);
    if (tex != NULL) {
        TextureOwner_ReleaseSlot(gTextureCache, tex);
        return tex;
    }
    tex = BuildWiiTextureFileName(path, file);
    if (tex != NULL) {
        TextureOwner_ReleaseSlot(gTextureCache, tex);
        return tex;
    }

    strcat(path, "_0");   // 0x805F961C
    tex = TextureCache_FindByName(file);
    if (tex != NULL) {
        *(s32*)(tex + 0x24) += 1;
        return tex;
    }
    tex = BuildWiiTextureFileName(path, file);
    if (tex != NULL) {
        TextureOwner_ReleaseSlot(gTextureCache, tex);
        return tex;
    }
    tex = BuildWiiTextureFileName(path, file);
    if (tex != NULL) {
        TextureOwner_ReleaseSlot(gTextureCache, tex);
        return tex;
    }
    return NULL;
}
}

void   Image_RowsToTilesAndFlush(u8* p, u32 unused4, u32 flush);                  // 0x8015A2E8

extern "C" {
u8*    Image_GetLinearLevel(u8* p, s32 a, s32* out, s32 b);                  // 0x8015A210

s32    VideoGX_GetFrameBufferSize(RendVideo* v, s32* a, s32* b, s32* c);   // 0x8015DE74

void   TextureCopyJob_CopySlice(void* v, u8* a, s32 b);                     // 0x8015DE90

void   YuyvRowToRgb(RendVideo* v, u8* a, u8* b, s32 c, s32 d);       // 0x8015DF1C

extern u8 lbl_805F98B0;             // 0x805F98B0

extern u8 gTextureCopyJobActive;             // 0x805FBA38

extern u8* gTextureCopyJobTexture;            // 0x805FBA3C

extern s32 (*lbl_805FBA40)(void);   // 0x805FBA40

extern s32 (*lbl_805FBA44)(void);   // 0x805FBA44

extern s32 (*lbl_805FBA48)(void);   // 0x805FBA48

extern s32 (*lbl_805FBA4C)(void);   // 0x805FBA4C

extern s32 gTextureCopyJobSliceCount;            // 0x805FBA50

extern s32 gTextureCopyJobSlice;            // 0x805FBA54

extern u8* gTextureCopyJobPixels;            // 0x805FBA58

extern s32 lbl_805FBA5C;            // 0x805FBA5C

extern s32 lbl_805FBA60;            // 0x805FBA60

extern s32 lbl_805FBA64;            // 0x805FBA64

extern s32 lbl_805FBA68;            // 0x805FBA68
}

extern "C" {
// 0x801FBE68
// Incremental texture-copy job (state gTextureCopyJobActive): on the first step runs the optional
// callbacks and sets up the copy (VideoGX_GetFrameBufferSize / Image_GetLinearLevel / TextureCopyJob_CopySlice), then copies one slice
// of the rows per call (slice gTextureCopyJobSlice of gTextureCopyJobSliceCount) with YuyvRowToRgb, and on the last
// slice finishes (Image_RowsToTilesAndFlush) and clears the job. A callback returning 0 aborts the step.
void TextureCopyJob_Step(void) {
    if (gTextureCopyJobActive == 0) {
        return;
    }
    if (gTextureCopyJobSlice == 0) {
        if (lbl_805FBA40 != NULL && lbl_805FBA40() == 0) {
            return;
        }
        u8* tex = gTextureCopyJobTexture + 4;
        u8 fmt = *(u8*)(tex + 0x9);
        lbl_805FBA60 = fmt;
        s32 sp8 = 0;
        VideoGX_GetFrameBufferSize(&gVideo, &sp8, &lbl_805FBA64, &lbl_805FBA68);
        gTextureCopyJobPixels = Image_GetLinearLevel(tex, 0, &lbl_805FBA5C, 0);
        TextureCopyJob_CopySlice(&gVideo, gTextureCopyJobPixels, (u16)lbl_805FBA5C);
        if (lbl_805FBA44 != NULL && lbl_805FBA44() == 0) {
            return;
        }
    }
    s32 row = 0;
    s32 end = lbl_805FBA68;
    if (gTextureCopyJobSliceCount > 0) {
        if (gTextureCopyJobSlice == 0) {
            end = 0;
        } else if (gTextureCopyJobSliceCount > 1) {
            s32 per = end / gTextureCopyJobSliceCount;
            row = per * (gTextureCopyJobSlice - 1);
            if (gTextureCopyJobSlice != gTextureCopyJobSliceCount) {
                end = per * gTextureCopyJobSlice;
            }
        }
    }
    while (row < end) {
        u8* p = gTextureCopyJobPixels + row * lbl_805FBA5C;
        YuyvRowToRgb(&gVideo, p, p, lbl_805FBA64, lbl_805FBA60);
        row++;
    }
    if (lbl_805FBA48 != NULL && lbl_805FBA48() == 0) {
        return;
    }
    if (gTextureCopyJobSlice == gTextureCopyJobSliceCount) {
        lbl_805F98B0 = 1;
        gTextureCopyJobActive = 0;
        Image_RowsToTilesAndFlush(gTextureCopyJobTexture + 4, 0, 1);
        if (lbl_805FBA4C != NULL && lbl_805FBA4C() == 0) {
            return;
        }
        gTextureCopyJobTexture = NULL;
    }
    gTextureCopyJobSlice = gTextureCopyJobSlice + 1;
}
}

extern u8 gSgPassTypeFuncs[];

extern "C" {
u32 fn_80184278(u8* p);                                     // 0x80184278 (returns a size, see report)

u32   strlen(const char* s);
}

extern "C" void RendQueue_WaitIdle(void);

// 0x80151244
extern "C" void Rend_WaitIdle(void) { RendQueue_WaitIdle(); }

extern "C" {
// 0x8016A324
// Byte size of a record: string at +0x34 plus a kind-dependent header, rounded to 16 bytes, plus
// count * 8 entries, and the product of the fields at +0x28 and +0x1C.
s32 SgAnimData_CalcSize(u8* p) {
    s32 kind = *(s32*)(p + 0x14);
    s32 len = (s32)strlen((const char*)(p + 0x34));
    s32 a = (len + 0x38) & ~3;
    s32 k1 = (kind == 1) ? 4 : ((kind == 0) ? 0x18 : 0);
    s32 b = (a + k1 + 3) & ~3;
    s32 m = (kind == 1) ? 8 : ((kind == 0) ? 4 : 0);
    s32 count = *(s32*)(p + 0x18);
    s32 c = (b + count * m + 3) & ~3;
    s32 d = c + count * 8;
    s32 f = (d + 0xF) & ~0xF;
    return f + *(s32*)(p + 0x28) * *(s32*)(p + 0x1C);
}
}

// 0x8016A768
extern "C" u32 fn_8016A768(u8* a3) {
    u32 count = *(u32*)(a3 + 0xC);
    u32 head = ((count << 2) + 0x37) & ~0xFu;
    return head + *(u32*)(a3 + 0x18) * count;
}

extern "C" {
// 0x80173568
// Serialized size of the record: name length + 0x78 + 4 per entry, plus the first word of each
// entry's block at +0x74+i*8 (count at +0x6C), the word at *(+0x64) and the size of the block at +0x68.
s32 fn_80173568(u8* p) {
    s32 n = *(s32*)(p + 0x6c);
    s32 size = (s32)strlen(*(const char**)(p + 0x5c)) + ((n - 1) * 4 + 0x78) + 1;
    for (s32 i = 0; i < n; i++) {
        size += **(s32**)(p + 0x74 + i * 8);
    }
    s32* extra = *(s32**)(p + 0x64);
    if (extra != NULL) size += *extra;
    u8* blk = *(u8**)(p + 0x68);
    if (blk != NULL) size += (s32)fn_80184278(blk);
    return size;
}

// 0x80175088
// Total size: name at +0x80, eight optional slots at +0x3C/+0x5C, the slot at +0x7C, plus a
// dispatch through the overlay table gSgPassTypeFuncs indexed by the byte at +0xC.
s32 SgMaterial_CalcSize(u8* p) {
    typedef s32 (*SizeFn)(u8*);
    s32 acc = (s32)strlen((const char*)(p + 0x80)) + 0x84;
    s32 i;
    for (i = 0; i < 8; i++) {
        u8* sub;
        if (*(s32*)(p + 0x3C + i * 4) != 0) acc += 0x30;
        sub = *(u8**)(p + 0x5C + i * 4);
        if (sub != NULL) acc += (s32)fn_8016A768(sub);
    }
    if (*(u8**)(p + 0x7C) != NULL) acc += (s32)fn_8016A768(*(u8**)(p + 0x7C));
    {
        u8 idx = *(u8*)(p + 0xC);
        SizeFn fn = (SizeFn)*(void**)(gSgPassTypeFuncs + (idx << 2) + 0x6C);
        return acc + fn(*(u8**)(p + 0x8));
    }
}
}

// 0x801EE4FC
extern "C" s32 fn_801EE4FC(u8* a3) {
    return *(s32*)(a3 + 0x4);
}
