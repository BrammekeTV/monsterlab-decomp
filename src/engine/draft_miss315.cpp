// Drafts miss315: camera-facing beam draw (0x801D82AC), camera matrix selection (0x801D5850),
// line-strip vertex upload for the two draw modes (0x801E2BB4 / 0x801E32E4) and the catalog
// loader start-up (0x801E54E4).
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

void* MemAllocDefault(u32 size);                                // 0x801D4650
void* MemAllocSmall(u32 size);                                  // 0x801D41CC
void* ObjAlloc(u32 size);                                       // 0x801D4414
int   SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EF8

void  ZoneLog(void* loader, const char* fmt, ...);              // 0x801D7340

void* MemAllocCounted(s32 n);                                       // 0x801D40E0

u8*   AsyncFile_AllocRecord(u8* pool);                                    // 0x801E4B98
s32   AsyncFile_QueueOpen(u8* pool, u8* rec, const char* name, const char* mode); // 0x801E4BE4
s32   AsyncFileQueue_PushType3(u8* pool, void* rec);                         // 0x801E4E20
s32   AsyncFile_QueueRead(u8* pool, void* rec, u8* buf, u32 size, s32 b); // 0x801E4FE0
void  AsyncFile_DrainFinished(u8* pool, s32* handle);                       // 0x801E5220

extern u8  gAsyncFileQueue[];     // 0x8048A8B4 (async read queue)

extern u32 gSirInvalidHandle;       // 0x805F969C (invalid-handle sentinel)

}

extern "C" {

// 0x801E54E4
// Catalog loader start-up: allocates the loader's buffer and its 8 per-slot tables, reads the catalog
// file (name) into buf through the async queue, copies the catalog's two record tables
// (0x18-byte and 0x40-byte entries) into the loader and opens a stream handle for each named entry.
void SirLoader_Startup(u8* arg0, const char* arg1, u8* arg2, u32 arg3, u32 arg4) {
    s32 mode;
    s32 handle;
    char name[0x100];

    void* mem = MemAllocDefault(0x4400);
    *(void**)(arg0 + 0x4) = mem;
    *(void**)(arg0 + 0x1C) = mem;
    *(s32*)(arg0 + 0x18) = 0x80;
    *(s32*)(arg0 + 0x14) = -1;
    *(s32*)(arg0 + 0x10) = -1;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    *(u8*)(arg0 + 0x0) = 1;
    u8* tbl = (u8*)MemAllocSmall(0x20);
    *(u8**)(arg0 + 0x48C) = tbl;
    for (s32 i = 0; i < 8; i++) {
        *(u8*)(arg0 + 0x2C + i * 0x40) = 0;
        *(u8*)(arg0 + 0x22C + i * 0x40) = 0;
        *(s32*)(arg0 + 0x42C + i * 4) = 0;
        *(s32*)(arg0 + 0x44C + i * 4) = 0;
        *(s32*)(arg0 + 0x46C + i * 4) = 0;
        *(u32*)(*(u8**)(arg0 + 0x48C) + i * 4) = gSirInvalidHandle;
    }
    ZoneLog(arg0, "Check catalog exists");
    ZoneLog(arg0, "Read catalog...");
    *(void**)(arg0 + 0x7B4) = MemAllocCounted(0x1C);

    u8* rec = AsyncFile_AllocRecord(gAsyncFileQueue);
    AsyncFile_QueueOpen(gAsyncFileQueue, rec, arg1, "r");
    AsyncFile_QueueRead(gAsyncFileQueue, rec, arg2, arg4, 0);
    handle = AsyncFileQueue_PushType3(gAsyncFileQueue, rec);
    AsyncFile_DrainFinished(gAsyncFileQueue, &handle);

    s32 n1 = *(s32*)(arg2 + 0x8);
    u8* src1 = arg2 + 0x40;
    u8* hdr = *(u8**)(arg0 + 0x7B4);
    u8* src2 = src1 + n1 * 0x18;
    if (n1 != 0) {
        *(s32*)(hdr + 0x4) = n1;
        mode = 1;
        *(s32*)(hdr + 0x8) = mode;
        if (mode == 2) {
            *(void**)(hdr + 0x0) = ObjAlloc(*(s32*)(hdr + 0x4) * 0x18);
        } else if (mode == 1) {
            *(void**)(hdr + 0x0) = MemAllocDefault(*(s32*)(hdr + 0x4) * 0x18);
        }
        u32 off = 0;
        for (u32 i = 0; i < *(u32*)(arg2 + 0x8); i++) {
            u8* d = *(u8**)(hdr + 0x0) + off;
            off += 0x18;
            *(u32*)(d + 0x0) = *(u32*)(src1 + 0x0);
            *(u32*)(d + 0x4) = *(u32*)(src1 + 0x4);
            *(u32*)(d + 0x8) = *(u32*)(src1 + 0x8);
            *(u32*)(d + 0xC) = *(u32*)(src1 + 0xC);
            *(u32*)(d + 0x10) = *(u32*)(src1 + 0x10);
            *(u32*)(d + 0x14) = *(u32*)(src1 + 0x14);
            src1 += 0x18;
        }
    }

    s32 n2 = *(s32*)(arg2 + 0xC);
    if (n2 != 0) {
        *(s32*)(hdr + 0x10) = n2;
        mode = 1;
        *(s32*)(hdr + 0x14) = mode;
        if (mode == 2) {
            *(void**)(hdr + 0xC) = ObjAlloc(*(u32*)(hdr + 0x10) << 6);
        } else if (mode == 1) {
            *(void**)(hdr + 0xC) = MemAllocDefault(*(u32*)(hdr + 0x10) << 6);
        }
        u32 off = 0;
        for (u32 i = 0; i < *(u32*)(arg2 + 0xC); i++) {
            u8* d = *(u8**)(hdr + 0xC) + off;
            *(u32*)(d + 0x0) = *(u32*)(src2 + 0x0);
            *(u32*)(d + 0x4) = *(u32*)(src2 + 0x4);
            for (s32 k = 8; k < 0x40; k++) d[k] = src2[k];
            src2 += 0x40;
            off += 0x40;
        }
    }

    *(s32*)(hdr + 0x18) = *(s32*)(arg2 + 0x10);
    s32 n3 = *(s32*)(*(u8**)(arg0 + 0x7B4) + 0x10);
    *(s32*)(arg0 + 0x7AC) = n3;
    mode = 1;
    *(s32*)(arg0 + 0x7B0) = mode;
    if (mode == 2) {
        *(void**)(arg0 + 0x7A8) = ObjAlloc(n3 * 4);
    } else if (mode == 1) {
        *(void**)(arg0 + 0x7A8) = MemAllocDefault(n3 * 4);
    }
    for (s32 i = 0; i < n3; i++) {
        *(u8**)(*(u8**)(arg0 + 0x7A8) + i * 4) = NULL;
        u8* ent = *(u8**)(*(u8**)(arg0 + 0x7B4) + 0xC) + i * 0x40 + 0x8;
        if ((s8)*ent != 0) {
            SysSprintf(name, "Streams/%s", ent);
            u8* srec = AsyncFile_AllocRecord(gAsyncFileQueue);
            *(u8**)(*(u8**)(arg0 + 0x7A8) + i * 4) = srec;
            s32 h = AsyncFile_QueueOpen(gAsyncFileQueue, *(u8**)(*(u8**)(arg0 + 0x7A8) + i * 4), name, "r");
            if (h == -1) {
                *(u8**)(*(u8**)(arg0 + 0x7A8) + i * 4) = NULL;
            } else {
                handle = h;
                AsyncFile_DrainFinished(gAsyncFileQueue, &handle);
            }
        }
    }
    ZoneLog(arg0, "VerifyCatalogConsistency()");
    ZoneLog(arg0, "VolumeAsyncMgr Init finished");
}

}  // extern "C"
