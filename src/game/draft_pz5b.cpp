// Misc helpers: render ring push, UI image ctor, interpolate task init, handle table, pad
// connect callback, model loop, file loader, text tag parser (draft_pz5b).
// Functional rewrites checked against the asm; not byte-matching.
#include <string.h>
#include "types.h"
#include "revolution.h"

typedef u8* (*AllocFn)(s32 size, const char* tag);

typedef void (*TagFn)(u8* rec, u8* text);

extern "C" {
void  FileStream_Close(u8* file);                                     // 0x801469FC
s32   FileStream_Open(u8* file, const char* name, const char* mode); // 0x80146808
s32   FileStream_Read(u8* file, void* buf, s32 size);                // 0x80146930
s32   FileStream_GetSize(u8* file);                                     // 0x80146A58
void  RenderObjectWorld_AddModel(u8* a3, u8* a4);                               // 0x8018430C

s32   fn_801DA780(u8* a3);                                       // 0x801DA780
u8*   fn_801DA788(u8* a3, s32 i);                                // 0x801DA788
s32   fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)
s32   WPADControlSpeaker(s32 chan, s32 a, void* cb);                    // 0x802737A8
void  fn_80202E24(s32 chan, s32 result);                         // 0x80202E24

extern u8     sRendThread[];            // 0x8040AEA8

extern u8     gTextTagTable[];           // 0x80385F58 (text tag table, 0x10-byte entries)
extern u8     lbl_8051E680[];           // 0x8051E680 (0x28-byte pad records)

extern const char lbl_805F96B0[];       // 0x805F96B0 (file mode string)
extern s32    gTextTagCount;             // 0x805F9738 (text tag table count)
extern s32    sRendQueueWrite;             // 0x805FB560 (render ring write index)

extern s32    lbl_805FBAC8;             // 0x805FBAC8
extern void*  lbl_805FBACC;             // 0x805FBACC
extern s32    lbl_805FBAD0;             // 0x805FBAD0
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

// 0x8016056C
// Looks up a handle in a 32-slot table (0x1C-byte entries, slot = handle & 0x1F, entry word 0 must
// equal the handle). For a type-1 entry, copies the 3 floats of v to +0x10 and sets the dirty flag
// +0xC when they differ. Returns the entry or NULL.
u8* EffectHandlePool_Find(u8* table, s32 handle, f32* v) {
    u8* e;
    if (handle == 0) {
        e = NULL;
    } else {
        e = table + ((u32)handle & 0x1F) * 0x1C;
        if (*(u32*)e != (u32)handle) {
            e = NULL;
        }
    }
    if (e == NULL) return e;
    if (*(s16*)(e + 0x4) != 1) return e;
    if (*(f32*)(e + 0x10) == v[0] && *(f32*)(e + 0x14) == v[1] && *(f32*)(e + 0x18) == v[2]) {
        return e;
    }
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    *(f32*)(e + 0x10) = x;
    *(f32*)(e + 0x14) = y;
    *(f32*)(e + 0x18) = z;
    *(s32*)(e + 0xC) = 1;
    return e;
}

// 0x80202EFC
// Pad connect result callback: result 0 resets the channel record (state 1 -> 2) and requests the
// next step via WPADControlSpeaker; any other result except -1 queues a deferred retry (lbl_805FBAC8..D0).
void fn_80202EFC(s32 chan, s32 result) {
    if (result == 0) {
        u8* rec = lbl_8051E680 + chan * 0x28;
        if (*(s32*)(rec + 0x24) == 1) {
            *(u8*)rec = 1;
            *(s32*)(rec + 0x24) = 2;
            memset(rec + 1, 0, 0x20);
            WPADControlSpeaker(chan, 4, (void*)fn_80202E24);
        }
    } else if (result != -1) {
        lbl_805FBAC8 = 5;
        lbl_805FBACC = (void*)fn_80202EFC;
        lbl_805FBAD0 = 1;
    }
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

// 0x801F00DC
// Parses a text line in place: "[Tag...]" sequences matching the tag table (gTextTagTable, 0x10-byte
// entries: name, id, parse fn, skip) are removed from the text and recorded in the 0xC-byte records
// at table (id, offset into the stripped text, parse fn output); the list ends with id -1.
void StringTable_ParseLineTags(u8* self, u8* line, u8* table) {
    u8* rec = table;
    u8* rd = line;
    u8* wr = line;
    if (rec == NULL) return;
    while ((s8)*rd != 0) {
        u8 c = *rd;
        if ((s8)c == 0x5B) {
            u8* ent = gTextTagTable;
            s32 off = (s32)(wr - line);
            rd += 1;
            for (s32 i = 0; i < gTextTagCount; i++) {
                const char* name = *(const char**)ent;
                u32 n = (u32)strlen(name);
                if (fn_80338A2C((const char*)rd, name, n) == 0) {
                    rd = rd + n + *(s32*)(ent + 0xC);
                    (*(TagFn*)(ent + 0x8))(rec, rd);
                    *(s32*)(rec + 0x0) = *(s32*)(ent + 0x4);
                    *(s32*)(rec + 0x4) = off;
                    rec += 0xC;
                    while (*rd != 0x5D) {
                        rd += 1;
                    }
                    rd += 1;
                }
                ent += 0x10;
            }
        } else {
            if (rd > wr) {
                *wr = c;
            }
            wr += 1;
            rd += 1;
        }
    }
    *(s32*)(rec + 0x4) = (s32)(wr - line);
    *(s32*)(rec + 0x0) = -1;
    *wr = 0;
}

}  // extern "C"
