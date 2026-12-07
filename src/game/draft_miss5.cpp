// Miscellaneous functions from the fifth "missing" draft batch: combat/exploration HUD, character
// reaction and ground handling, lightning inventory, pad queries, waypoint path following, heap init.
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/character.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;

typedef void (*VFn)(void*);

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;  // "FollowWaypointPath"

extern "C" {

s32   GetRegion(void);                                            // 0x8001425C

u32   StringHash(const char* s);                                  // 0x801EB704
int   SysSprintf(char* buf, const char* fmt, ...);                // 0x80142EFC

void* TextureLoadShared(const char* name);                              // 0x80109330 (texture lookup by name)

u8*   fn_801B3308(void);                                          // 0x801B3308
void  PtrListAddUnique(u8* p, u8* q);                                  // 0x801B3310

void* MemAllocCounted(s32 n);                                         // 0x801D40E0
s32   ZoneEffectsTask_Callback(u8* p, f32 dt);                                 // 0x800E2F10
s32   Task_IsValidId(u8* table, u16* handle);                        // 0x801E7460 (is the handle live?)
void  TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74
s32 fn_801E9678(void* list, void* handle);                           // 0x801E9678
void* TaskList_FindByKey(void* p, u32 hash, s32 size);                   // 0x801E9D18
void  fn_801EAA5C(u8* anim);                                      // 0x801EAA5C
void  fn_801EAAEC(u8* anim, u8* rec, u8* obj, u8* col, s32 a5, s32 a6, s32 a7, s32 a8,
                  f32 f1, f32 f2, s32 s0, s32 s1, u8* s2, s32 s3, s32 s4, s32 s5);   // 0x801EAAEC
void  fn_801ED554(u8* out, u8* color);                            // 0x801ED554
void* fn_801EEB20(u8* heap, u32 size);                            // 0x801EEB20
void  fn_801EF070(u8* heap, void* p);                             // 0x801EF070
u8*   AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                 // 0x801F8110

}

extern StringTable* gStringTable;          // 0x805FB910
extern StringTable* gStringTable2;         // 0x805FB90C

extern const char gEmptyString[];          // 0x805F8200 (empty string)

extern u8   lbl_803C4298[];                // 0x803C4298
extern u8   lbl_80413400[];                // 0x80413400 (pointer-sized results)
extern u32  gPadWords[];                // 0x80413410 (pad button word, 4 channels)
extern u32  gPadButtonWords[];                // 0x80413420 (pad button word, 4 channels)
extern u8*  lbl_805FAF78;                  // 0x805FAF78 (lightning manager)

extern u8   gHashCompoundTaskCached;                  // 0x805FB1B8 (CompoundTask hash cached)
extern const char* gDefectText;           // 0x805FB258 (last enhancement text)

extern u8   gDefaultNodeRef[];                // 0x805FB710 (color)
extern u8*  lbl_805FB8D8;                  // 0x805FB8D8 (animation slot table, 0x80 bytes per entry)
extern u8*  lbl_805FBBE0;                  // 0x805FBBE0 (save block pointer)
extern u32  gHashCompoundTask;                  // 0x806010F0 (hash of "CompoundTask")

// Loads a string from a string table: pointer array at +0, entry count at +0xC.
static const char* StringTableEntry(StringTable* t, u32 idx, const char* fallback) {
    u8* tab = (u8*)t;
    const char** arr = *(const char***)(tab + 0x0);
    if (arr != NULL && idx < *(u32*)(tab + 0xc)) return arr[idx];
    return fallback;
}

extern "C" {

// 0x8004CD28
// Creates the two per-player control objects of a character (slots at +0xC64) if missing.
// With flag set the new object also gets a lower speed (+0x94) and gain (+0x3EC).
void ControlsLock(u8* arg0, s32 arg1) {
    for (s32 i = 0; i < 2; i++) {
        u8* slot = arg0 + i * 4;
        if (*(s32*)(slot + 0xC64) != 0) continue;

        u8* o = (u8*)MemAllocCounted(0x484);
        if (o != NULL) o = AxialDirectionSpikeRecognizer_Construct(o, *(s32*)(lbl_803C4298 + 0x38));
        *(u8**)(slot + 0xC64) = o;
        *(s32*)(o + 0x98) = i;
        if (arg1 != 0) {
            *(f32*)(*(u8**)(slot + 0xC64) + 0x94) = 0.2f;
            *(f32*)(*(u8**)(slot + 0xC64) + 0x3EC) = 0.1f;
        }
        o = *(u8**)(slot + 0xC64);
        *(f32*)(o + 0x9C) = 0.0f;
        *(f32*)(o + 0xA0) = -1.0f;
        *(f32*)(o + 0xA4) = 0.0f;
        PtrListAddUnique(fn_801B3308(), *(u8**)(slot + 0xC64));
    }
}

// 0x80116870
// Texture of an enhancement icon: "ui/msa_enhancements/enhancement_icon%03d" with the number
// from the record, falling back to the temp icon. Also stores the record's description
// text (looked up through the string tables) in gDefectText.
void* EnhancementGetTexture(s32 arg0) {
    u8* rec = *(u8**)(gGameDb->data + 0x3610) + arg0 * 0x24;
    char numbered[0x100];
    char path[0x100];

    u32 textHash = *(u32*)(rec + 0x8);
    SysSprintf(numbered, "enhancement_icon%03d", (s32)(s8)*(u8*)(rec + 0x20));
    strcpy(path, "ui/msa_enhancements/");
    strcat(path, numbered);
    void* tex = TextureLoadShared(path);

    s32 id = TextIdFromHash(textHash);
    const char* text;
    if (id == -1) {
        text = "Not found";
    } else if ((id & 0x80000000) && gStringTable2 != NULL) {
        text = StringTableEntry(gStringTable2, (u32)id & 0x7FFFFFFFu, gEmptyString);
    } else {
        text = StringTableEntry(gStringTable, (u32)id, gEmptyString);
    }
    gDefectText = text;

    if (tex == NULL) {
        strcpy(path, "ui/msa_enhancements/");
        strcat(path, "enhance_icon_temp");
        tex = TextureLoadShared(path);
    }
    return tex;
}

// 0x801B8734
// Script callback FollowWaypointPath: starts the owner following its waypoint path with a
// tinted animation. Does nothing but a virtual refresh (slot 0xB0) when the owner is flagged
// (+0x4 -> +0x20 bit 0x04000000). a1 is a pointer to a color (a pointer in the original
// 32-bit build, the header types it u32), a2 the speed factor.
void FollowWaypointPath(void* a0, u32 /*0x17*/ a1, f32 a2) {
    u8* obj = (u8*)a0;
    u8* col = (u8*)(uintptr_t)a1;

    u8 tmpl[0x80];                                 // animation template (cleared, then filled)
    memset(tmpl, 0, 0x64);
    *(u32*)(tmpl + 0x64) = 0;
    *(s32*)(tmpl + 0x68) = 0;
    *(f32*)(tmpl + 0x70) = 0.0f;
    *(u16*)(tmpl + 0x78) = 0xFFFF;
    *(u16*)(tmpl + 0x7A) = 0xFFFF;
    *(u16*)(tmpl + 0x7C) = 0xFFFF;
    *(s32*)(tmpl + 0x74) = 0;
    *(u8*)(tmpl + 0x7E) = 0;
    *(u8*)(tmpl + 0x7F) = 0;
    *(void**)(tmpl + 0x6C) = (void*)ZoneEffectsTask_Callback;
    if ((s8)gHashCompoundTaskCached == 0) {
        gHashCompoundTask = StringHash("CompoundTask");
        gHashCompoundTaskCached = 1;
    }
    *(u32*)(tmpl + 0x64) = gHashCompoundTask;

    u8 tint[4];
    fn_801ED554(tint, col);
    u8 anim[0x80];
    fn_801EAA5C(anim);

    s32 r0 = *(s32*)(lbl_80413400 + 0x0);
    s32 r1 = *(s32*)(lbl_80413400 + 0x4);
    s32 r2 = *(s32*)(lbl_80413400 + 0x8);

    if (*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000u) {
        (*(VFn*)(*(u8**)obj + 0xB0))(obj);
        return;
    }

    u8* entry = (u8*)TaskList_FindByKey(obj + 0xFC, kHashFollowWaypointPath, 0xF8);
    if (entry != NULL) {
        u16 v = *(u16*)(entry + 0x7C);
        fn_801E9678(obj + 0xFC, &v);
    }
    *(u32*)(tmpl + 0x64) = kHashFollowWaypointPath;
    u8 handleBuf[4];
    TaskList_AddTail(handleBuf, obj + 0xFC, obj, tmpl);
    u16 handle = *(u16*)handleBuf;
    u8* table = lbl_805FB8D8;
    u16 handleCopy = handle;
    u8* rec = Task_IsValidId(table, &handleCopy) ? table + ((u32)(handle & 0xFF) << 7) : NULL;
    if (rec == NULL) return;

    u8* sub = *(u8**)(obj + 4);
    if (col[1] == *(u16*)(sub + 0x32)) {
        f32 t = 8.0f * a2;
        sub[0x3A] = (u8) * (u16*)(tint + 2);
        f32 v = 0.0f;
        if (!(t < 0.0f)) {
            v = 255.0f;
            if (!(t > 255.0f)) v = t;
        }
        *(u8*)(*(u8**)(obj + 4) + 0x3B) = (u8)(s32)v;
    }

    u8 tail[4];
    tail[0] = gDefaultNodeRef[0];
    tail[1] = gDefaultNodeRef[1];
    *(u16*)(tail + 2) = *(u16*)(gDefaultNodeRef + 2);
    u8 head[4];
    head[0] = tint[0];
    head[1] = tint[1];
    *(u16*)(head + 2) = *(u16*)(tint + 2);

    fn_801EAAEC(anim, rec, obj, head, 1, r0, -1, 2, a2, 0.0f,
                r1, -1, tail, 1, r2, *(s32*)(lbl_80413400 + 0xC));
    *(u32*)(anim + 0x64) = 0x9028DA4Eu;
    u8 handleBuf2[4];
    TaskList_AddTail(handleBuf2, rec, obj, anim);
    (*(VFn*)(*(u8**)obj + 0xB0))(obj);
}

// 0x801EF8DC
// Initializes a heap record (size 0x394) over the block at base+0x10, once: sets the
// block bounds and the "init" tag, then frees the whole block into the free list.
// Returns 1 when it initialized, 0 when the heap was already set up.
s32 HeapInit(u8* arg0, u8* arg1, u32 arg2) {
    u8* start = arg1 + 0x10;
    if (*(u32*)(arg0 + 0x390) == 0x696E6974u) return 0;

    memset(arg0, 0, 0x394);
    s32 size = (s32)arg2 - 0x10;
    u8* end = start + size;
    *(s32*)(arg0 + 0x380) = size;
    *(u8**)(arg0 + 0x37C) = start;
    *(u8**)(arg0 + 0x384) = end;
    *(u8**)(arg0 + 0x388) = end;
    *(u32*)(arg0 + 0x390) = 0x696E6974u;  // "init"
    fn_801EF070(arg0, fn_801EEB20(arg0, 1));
    return 1;
}

// 0x801409A8
// Script callback IsThisPAL: true when the region is not 0 (NTSC).
ScriptValue IsThisPAL(void) {
    return GetRegion() != 0;
}

// 0x8001E49C
// Script callback LightningGetInventoryPartID: id of the part in the selected lightning inventory
// slot (looked up in the save block), or -1.
s32 LightningGetInventoryPartID(void) {
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return -1;
    u8* inv = mgr + *(s32*)(mgr + 0xA80) * 0x1A4 + 0x8;
    if (*(s32*)(inv + 0x198) > 0) {
        s32 sel = *(s32*)(inv + 0x190);
        if (sel >= 0) {
            s32 part = *(s32*)(inv + sel * 4);
            if (part >= 0) {
                return **(s32**)(lbl_805FBBE0 + part * 4 + 0xA58);
            }
        }
    }
    return -1;
}

// 0x8001E44C
// Script callback LightningGetInventoryPos: inventory index stored in the selected slot, or -1.
s32 LightningGetInventoryPos(void) {
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return -1;
    u8* inv = mgr + *(s32*)(mgr + 0xA80) * 0x1A4 + 0x8;
    s32 count = *(s32*)(inv + 0x198);
    if (count > 0) {
        s32 sel = *(s32*)(inv + 0x190);
        if (sel < count) {
            return *(s32*)(inv + sel * 4);
        }
    }
    return -1;
}

// 0x801B9B40
// Pad buttons newly pressed on channel arg0 (0..3), 0 for other channels.
u32 PadGetButtons(s32 arg0) {
    if (arg0 < 0 || arg0 >= 4) return 0;
    return gPadButtonWords[arg0];
}

// 0x801B9B98
// Pad buttons currently held on channel arg0 (0..3), 0 for other channels.
u32 PadGetHeld(s32 arg0) {
    if (arg0 < 0 || arg0 >= 4) return 0;
    return gPadWords[arg0];
}

// 0x8022127C
// Tail call to strcpy.
char* StrCopy(char* dst, const char* src) {
    return strcpy(dst, src);
}

}  // extern "C"
