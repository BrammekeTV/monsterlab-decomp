#include <string.h>
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u32 StringHash(const char* s);

void UIDebugLog(const char* fmt, ...);                                     // 0x8018D370 (debug log)

void* UIEngineAlloc(s32 size, const char* file, void* tag, s32 line);         // 0x8018D428 (alloc)

s32 UIHashTree_Load(void* table, u32 hash, void* entry);                        // 0x8018E208

char* Path_GetFileName(char* s);                                                 // 0x801D8ADC

extern const char gStrUIAssetMgrSource[];   // 0x803828C8 (source file name for the allocator)

extern const char gUIStrBadEntryKind[];   // 0x80382970 (bad entry kind message)

extern char lbl_805F93F0[];         // 0x805F93F0 (empty string / allocation tag)
}

extern "C" s32 gCurrentMemPool;            // 0x805F95F8 (current allocation pool index)

// C++ linkage globals and functions (defined in C++ translation units).
extern "C++" void* gScreenSets;                  // 0x805FB654

extern "C" {
void* UIHashTree_Find(void* table, u32 hash);        // 0x8018E8D8

int   SysSprintf(char* buf, const char* fmt, ...);            // 0x80142EF8

void  UILogDebugf(const char* fmt, ...);                      // 0x8018D2B8 (debug log)

void* UIAssetMgr_LoadTexture(void* unused, const char* name);              // 0x80196CCC (loads texture, returns it)

u8*   fn_80196D04(void* obj, const char* name, const char* arg); // 0x80196D04

u8*   UIFont_Create(void* obj, const char* name, s32 flag);     // 0x80196D0C

extern void* gUiRenderModule;              // 0x805FB658 (global render object)

extern void* gFontList;              // 0x805FB660

void* UIAssetMgr_BuildPath(void* obj, s32 kind, char* name, char* arg);  // 0x8019B1C8
}

extern "C" {
// 0x8019AEAC
// Looks up a child by name hash. For slots 0 and 1 it first scans the three gScreenSets
// entries by name; otherwise (or on a miss) it looks in the table at arg0 + 0x18 + 4*slot.
// Returns the found object's +0xCC sub-block, or NULL.
void* UIAssetMgr_FindFont(u8* arg0, u32 arg1, s32 arg2) {
    u32 slot;
    u8* found = NULL;
    s32 hit = 0;

    switch (arg2) {
    case 0:
        slot = 0;
        break;
    case 1:
        slot = 1;
        break;
    default:
        slot = 6;
        break;
    }
    if (slot <= 1u) {
        s32 i;
        for (i = 0; i < 3; i++) {
            u8* base = (u8*)gScreenSets;
            u8* entry = *(u8**)(base + i * 4 + 0x14);
            if (arg1 == StringHash((const char*)Path_GetFileName((char*)(entry + 4)))) {
                found = *(u8**)(base + i * 4 + 0x14);
                hit = 1;
                break;
            }
        }
    }
    if (!hit) {
        found = (u8*)UIHashTree_Find(*(void**)(arg0 + slot * 4 + 0x18), arg1);
    }
    if (found != NULL) {
        return found + 0xCC;
    }
    return NULL;
}

// 0x8019B088
// Creates a named entry (0xD0 bytes) of the given kind (0..4) in the table at obj + 0x18 + kind*4:
// name at +4, optional second string at +0x68, handle from UIAssetMgr_BuildPath at +0xCC. Allocates from
// the pool index stored at obj+0. Returns the entry.
void* UIAssetMgr_Load(u8* obj, s32 kind, char* name, char* arg) {
    s32 savedPool = gCurrentMemPool;
    gCurrentMemPool = *(s32*)obj;
    void* handle = UIAssetMgr_BuildPath(obj, kind, name, arg);
    u8* e = (u8*)UIEngineAlloc(0xD0, gStrUIAssetMgrSource, lbl_805F93F0, 0x19E);
    *(s32*)e = kind;
    if (kind >= 0 && kind < 5) {
        *(void**)(e + 0xCC) = handle;
    } else {
        UIDebugLog(gUIStrBadEntryKind, kind);
    }
    strncpy((char*)(e + 4), name, 0x63);
    *(u8*)(e + 0x67) = 0;
    if (arg != NULL) {
        strncpy((char*)(e + 0x68), arg, 0x63);
        *(u8*)(e + 0xCB) = 0;
    } else {
        strcpy((char*)(e + 0x68), lbl_805F93F0);
    }
    UIHashTree_Load(*(void**)(obj + 0x18 + kind * 4), StringHash(Path_GetFileName(name)), e);
    gCurrentMemPool = savedPool;
    return e;
}

// 0x8019B1C8
// UI asset loader (UIAssetMgr.cpp): kind 0/1 -> UIFont_Create(flag 0/1), 2 -> UIAssetMgr_LoadTexture,
// 4 -> fn_80196D04, 3 -> logs an unsupported-kind error with the "dir\name" path, other kinds log.
void* UIAssetMgr_BuildPath(void* obj, s32 kind, char* name, char* arg) {
    char buf[0xD0];
    u8* result = NULL;
    switch (kind) {
    case 0:
        result = UIFont_Create(gFontList, name, 0);
        break;
    case 1:
        result = UIFont_Create(gFontList, name, 1);
        break;
    case 2:
        result = (u8*)UIAssetMgr_LoadTexture(gUiRenderModule, name);
        break;
    case 3:
        if (arg != NULL) {
            SysSprintf(buf, "%s\\%s", arg, name);
        } else {
            SysSprintf(buf, "%s", name);   // r5 still holds name
        }
        UILogDebugf(gStrUIAssetMgrSource + 0xCC, buf);
        UIDebugLog(gStrUIAssetMgrSource + 0xF4);
        break;
    case 4:
        result = fn_80196D04(gUiRenderModule, name, arg);
        break;
    default:
        UIDebugLog(gStrUIAssetMgrSource + 0xA8, kind);
        break;
    }
    return result;
}
}

extern "C" {
void TextureSlot_Init(void* p);                                              // 0x801BA638

extern u8 gUIReapFontVtable[];              // vtable of the font object

extern u8 lbl_803821C0[];              // source-file name string

extern s32 lbl_805F93A8;               // heap tag for the font allocation
}

// 0x80196D04
// Returns no object: the original leaves 0 in r3. The arguments are unused here.
extern "C" u8* fn_80196D04(void* obj, const char* name, const char* arg) {
    (void)obj;
    (void)name;
    (void)arg;
    return 0;
}

extern "C" {
// Sets the vtable of a font object, allocates its 0x20-byte payload and runs the
// font init on it. Returns the object. name and tag are only passed on to the
// init in the original, and the callee does not read them (see TextureSlot_Init).
// 0x80196E98
u8* UIReapFont_Create(u8* obj, const char* name, void* tag) {
    u8* p;
    (void)name;
    (void)tag;

    *(u8**)obj = gUIReapFontVtable;
    p = (u8*)UIEngineAlloc(0x20, (const char*)lbl_803821C0, &lbl_805F93A8, 0x1F);
    *(u8**)(obj + 0x8) = p;
    if (p != NULL) {
        TextureSlot_Init(p);
    }
    *(u8**)(obj + 0x8) = p;
    return obj;
}
}
