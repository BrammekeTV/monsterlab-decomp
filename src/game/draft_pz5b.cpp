// Misc helpers: render ring push, UI image ctor, interpolate task init, handle table, pad
// connect callback, model loop, file loader, text tag parser (draft_pz5b).
// Functional rewrites checked against the asm; not byte-matching.
#include <string.h>
#include "types.h"
#include "revolution.h"

typedef u8* (*AllocFn)(s32 size, const char* tag);

extern "C" {
void  FileStream_Close(u8* file);                                     // 0x801469FC
s32   FileStream_Open(u8* file, const char* name, const char* mode); // 0x80146808
s32   FileStream_Read(u8* file, void* buf, s32 size);                // 0x80146930
s32   FileStream_GetSize(u8* file);                                     // 0x80146A58
void  RenderObjectWorld_AddModel(u8* a3, u8* a4);                               // 0x8018430C

s32   fn_801DA780(u8* a3);                                       // 0x801DA780
u8*   fn_801DA788(u8* a3, s32 i);                                // 0x801DA788

extern u8     sRendThread[];            // 0x8040AEA8

extern const char lbl_805F96B0[];       // 0x805F96B0 (file mode string)

extern s32    sRendQueueWrite;             // 0x805FB560 (render ring write index)

}

extern "C" {

// 0x8015E7C8
// Pushes a type-4 record (value, value) into the 0x40-entry render request ring. Only r7
// (value) is an input; r3..r6 are overwritten before use (same shape as RendQueue_PushType2).
void fn_8015E7C8(void* unusedR3, s32 unusedR4, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 4;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = value;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x801DA91C
// For a model-like obj (type at +4 == 3) with slot+0x4C set, calls RenderObjectWorld_AddModel(slot+0x4C, item)
// for every item 0..fn_801DA780(obj)-1.
void fn_801DA91C(u8* slot, u8* obj) {
    if (*(s32*)(obj + 0x4) == 3 && *(s32*)(slot + 0x4C) != 0 && obj != NULL && fn_801DA780(obj) > 0) {
        for (s32 i = 0; i < fn_801DA780(obj); i++) {
            u8* item = fn_801DA788(obj, i);
            u8* h = *(u8**)(slot + 0x4C);
            if (h != NULL) {
                RenderObjectWorld_AddModel(h, item);
            }
        }
    }
}

// 0x801EBEFC
// Loads a whole text file: opens it ("rt"), stores the size in *outSize, allocates size+1 bytes
// through alloc (first word = alloc fn (size, path)), reads, NUL-terminates. Returns the buffer
// or NULL.
u8* LoadTextFile(const char* path, s32* outSize, void* alloc) {
    u8 file[0x68];
    u8* buf = NULL;
    if (FileStream_Open(file, path, lbl_805F96B0) == 0) {
        return NULL;
    }
    s32 size = FileStream_GetSize(file);
    *outSize = size;
    if (size != 0) {
        buf = (*(AllocFn*)alloc)(size + 1, path);
        FileStream_Read(file, buf, *outSize);
        buf[*outSize] = 0;
    }
    FileStream_Close(file);
    return buf;
}

}  // extern "C"
