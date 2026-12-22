// Font blob helpers and misc 0x8017xxxx-0x8019xxxx engine code: font endian swap, glyph quad and
// string drawing, record parsing.
#include "types.h"
#include "revolution.h"
#include <math.h>

extern "C" {

void SgPass1_InitDefaults(void* p);                  // 0x8017A618
void WriteCursor_PushU16(u8* stream, s32 v);        // 0x80142E94 (writes a u16 at the stream cursor)
void WriteCursor_PushU32(u8* stream, s32 v);        // 0x80142EA8 (writes a u32 at the stream cursor)
void WriteCursor_PushF32(u8* stream, f32 v);        // 0x80142EBC (writes an f32 at the stream cursor)

extern u8* gSgMem;       // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (args, heap))
}

typedef void* (*HeapAllocFn)(u32, u32, u32, void*, u32, void*);

// Record stream reader: *s is the cursor.
static inline u32 RdU32(u8** s) { u32 v = *(u32*)*s; *s += 4; return v; }
static inline f32 RdF32(u8** s) { f32 v = *(f32*)*s; *s += 4; return v; }
static inline u16 RdU16(u8** s) { u16 v = *(u16*)*s; *s += 2; return v; }
static inline u8  RdU8(u8** s)  { u8 v = **s; *s += 1; return v; }
static inline u8  RdBool(u8** s) { return RdU32(s) != 0; }

// Record stream writer (the original calls these through the table at 0x80375E08).
static inline void WrU16(u8** s, u32 v) { WriteCursor_PushU16((u8*)s, (s32)v); }
static inline void WrU32(u8** s, u32 v) { WriteCursor_PushU32((u8*)s, (s32)v); }
static inline void WrF32(u8** s, f32 v) { WriteCursor_PushF32((u8*)s, v); }

extern "C" {

// 0x8017AD34
// Allocates a 0xD20-byte record from the heap and fills it from the record stream *s (fields are
// 32-bit words, flags are booleans stored as bytes, a few halfwords/bytes, then float groups);
// parent is stored at +0. Returns the new record.
void* SgPass1_CreateFromStream(u8* parent, u8** s) {
    u8* p = (u8*)(*(HeapAllocFn*)gSgMem)(0xD20, 0x10, 0x12, parent ? (void*)(parent + 0x80) : (void*)0, 0, gSgMem);
    *(u8**)p = parent;
    SgPass1_InitDefaults(p);
    *(u32*)(p + 0x4) = RdU32(s);
    *(u32*)(p + 0x8) = RdU32(s);
    *(u32*)(p + 0xC) = RdU32(s);
    u32 v10 = RdU32(s);
    s32 n4 = (s32)((v10 + 1) & ~1u);
    *(u32*)(p + 0x10) = v10;
    s32 c1 = *(s32*)(p + 0x4);
    s32 c3 = *(s32*)(p + 0x8);
    s32 n3 = (s32)((*(u32*)(p + 0xC) + 1) & ~1u);

    u8* q = p;
    for (s32 i = 0; i < c1; i++) {
        *(u32*)(q + 0x18) = RdU32(s);
        *(u32*)(q + 0x20) = RdU32(s);
        *(u8*)(q + 0x24) = RdBool(s);
        *(u8*)(q + 0x25) = (u8)RdU32(s);
        *(u32*)(q + 0x28) = RdU32(s);
        *(u32*)(q + 0x2C) = RdU32(s);
        *(u32*)(q + 0x30) = RdU32(s);
        *(u32*)(q + 0x34) = RdU32(s);
        *(u8*)(q + 0x40) = RdBool(s);
        *(u8*)(q + 0x41) = (u8)RdU32(s);
        *(u32*)(q + 0x44) = RdU32(s);
        *(u32*)(q + 0x48) = RdU32(s);
        *(u32*)(q + 0x4C) = RdU32(s);
        *(u32*)(q + 0x50) = RdU32(s);
        q += 0x48;
    }
    q = p;
    for (s32 i = 0; i < 8; i++) {
        *(u32*)(q + 0xA4) = RdU32(s);
        *(u32*)(q + 0xA8) = RdU32(s);
        *(u32*)(q + 0xAC) = RdU32(s);
        *(u32*)(q + 0xB0) = RdU32(s);
        *(u32*)(q + 0xB4) = RdU32(s);
        *(u32*)(q + 0xBC) = RdU32(s);
        *(u8*)(q + 0xB8) = RdU8(s);
        *(u8*)(q + 0xC0) = RdU8(s) != 0;
        *(u32*)(q + 0xC4) = RdU8(s);
        *s = (u8*)(((uintptr_t)*s + 3) & ~(uintptr_t)3);
        q += 0x24;
    }
    q = p;
    for (s32 i = 0; i < c3; i++) {
        *(u8*)(q + 0x1C4) = RdBool(s);
        *(u16*)(q + 0x1C6) = RdU16(s);
        *(u16*)(q + 0x1C8) = RdU16(s);
        *(u32*)(q + 0x1CC) = RdU32(s);
        *(u8*)(q + 0x1D0) = RdBool(s);
        *(u8*)(q + 0x1D1) = RdBool(s);
        *(u8*)(q + 0x1D2) = RdBool(s);
        *(u8*)(q + 0x1D3) = RdBool(s);
        *(u32*)(q + 0x1D4) = RdU32(s);
        *(u32*)(q + 0x1D8) = RdU32(s);
        *(u32*)(q + 0x1DC) = RdU32(s);
        *(u32*)(q + 0x1E0) = RdU32(s);
        *(u32*)(q + 0x1E4) = RdU32(s);
        *(u32*)(q + 0x1E8) = RdU32(s);
        *(u32*)(q + 0x1EC) = RdU32(s);
        *(u8*)(q + 0x1F0) = RdBool(s);
        *(u32*)(q + 0x1F4) = RdU32(s);
        q += 0x34;
    }
    q = p;
    for (s32 i = 0; i < 3; i++) {
        *(u32*)(q + 0x364) = RdU32(s);
        *(f32*)(q + 0x368) = RdF32(s);
        *(f32*)(q + 0x36C) = RdF32(s);
        *(f32*)(q + 0x370) = RdF32(s);
        *(f32*)(q + 0x374) = RdF32(s);
        q += 0x14;
    }
    q = p;
    for (s32 i = 0; i < 2; i++) {
        *(u32*)(q + 0x3A0) = RdU32(s);
        *(f32*)(q + 0x3A4) = RdF32(s);
        *(f32*)(q + 0x3A8) = RdF32(s);
        *(f32*)(q + 0x3AC) = RdF32(s);
        *(f32*)(q + 0x3B0) = RdF32(s);
        *(u32*)(q + 0x3B4) = RdU32(s);
        *(f32*)(q + 0x3B8) = RdF32(s);
        *(f32*)(q + 0x3BC) = RdF32(s);
        *(f32*)(q + 0x3C0) = RdF32(s);
        *(f32*)(q + 0x3C4) = RdF32(s);
        q += 0x28;
    }
    q = p;
    for (s32 i = 0; i < 2; i++) {
        for (s32 k = 0; k < 8; k++) *(u32*)(q + 0x3F0 + k * 4) = RdU32(s);
        q += 0x20;
    }
    q = p;
    for (s32 i = 0; i < n3; i++) {
        *(u8*)(q + 0x430) = RdBool(s);
        for (s32 k = 0x434; k <= 0x464; k += 4) *(u32*)(q + k) = RdU32(s);
        *(u8*)(q + 0x468) = RdBool(s);
        for (s32 k = 0x46C; k <= 0x488; k += 4) *(u32*)(q + k) = RdU32(s);
        *(u8*)(q + 0x48C) = RdBool(s);
        *(u32*)(q + 0x490) = RdU32(s);
        *(u32*)(q + 0x494) = RdU32(s);
        q += 0x68;
    }
    q = p;
    for (s32 i = 0; i < n4; i++) {
        *(u32*)(q + 0xAB0) = RdU32(s);
        *(u32*)(q + 0xAB4) = RdU32(s);
        *(u32*)(q + 0xAB8) = RdU32(s);
        *(u32*)(q + 0xABC) = RdU32(s);
        q += 0x10;
    }
    q = p;
    for (s32 i = 0; i < n3; i++) {
        *(u32*)(q + 0xAF0) = RdU32(s);
        *(u32*)(q + 0xAF4) = RdU32(s);
        *(u32*)(q + 0xAF8) = RdU32(s);
        *(u32*)(q + 0xAFC) = RdU32(s);
        *(u32*)(q + 0xB00) = RdU32(s);
        *(u32*)(q + 0xB04) = RdU32(s);
        *(u8*)(q + 0xB08) = RdBool(s);
        *(u8*)(q + 0xB09) = RdBool(s);
        *(u32*)(q + 0xB0C) = RdU32(s);
        q += 0x20;
    }
    *(f32*)(p + 0xCF0) = RdF32(s);
    *(u32*)(p + 0xCF4) = RdU32(s);
    *(u32*)(p + 0xCF8) = RdU32(s);
    *(u8*)(p + 0xCFC) = RdBool(s);
    *(u8*)(p + 0xCFD) = RdBool(s);
    *(u32*)(p + 0xD00) = RdU32(s);
    *(u32*)(p + 0xD04) = RdU32(s);
    *(u32*)(p + 0xD08) = RdU32(s);
    *(u32*)(p + 0xD0C) = RdU32(s);
    *(u8*)(p + 0xD10) = RdBool(s);
    *(u8*)(p + 0xD11) = RdBool(s);
    *(u8*)(p + 0xD12) = RdBool(s);
    *(u32*)(p + 0xD14) = RdU32(s);
    *(u32*)(p + 0xD18) = RdU32(s);
    *(u8*)(p + 0xD1C) = RdBool(s);
    return p;
}

// 0x80181FA8
// Writes the record built by SgPass1_CreateFromStream back to the record stream *s (same field order; flags
// and bytes widened to words, the 3 bytes at +0xB8/+0xC0/+0xC4 of each of the 8 entries written
// raw and zero-padded to a 4-byte boundary).
void SgPass1_Write(u8* p, u8** s) {
    WrU32(s, *(u32*)(p + 0x4));
    WrU32(s, *(u32*)(p + 0x8));
    WrU32(s, *(u32*)(p + 0xC));
    WrU32(s, *(u32*)(p + 0x10));
    s32 c1 = *(s32*)(p + 0x4);
    s32 c3 = *(s32*)(p + 0x8);
    s32 n3 = (s32)((*(u32*)(p + 0xC) + 1) & ~1u);
    s32 n4 = (s32)((*(u32*)(p + 0x10) + 1) & ~1u);

    u8* q = p;
    for (s32 i = 0; i < c1; i++) {
        WrU32(s, *(u32*)(q + 0x18));
        WrU32(s, *(u32*)(q + 0x20));
        WrU32(s, *(u8*)(q + 0x24));
        WrU32(s, *(u8*)(q + 0x25));
        WrU32(s, *(u32*)(q + 0x28));
        WrU32(s, *(u32*)(q + 0x2C));
        WrU32(s, *(u32*)(q + 0x30));
        WrU32(s, *(u32*)(q + 0x34));
        WrU32(s, *(u8*)(q + 0x40));
        WrU32(s, *(u8*)(q + 0x41));
        WrU32(s, *(u32*)(q + 0x44));
        WrU32(s, *(u32*)(q + 0x48));
        WrU32(s, *(u32*)(q + 0x4C));
        WrU32(s, *(u32*)(q + 0x50));
        q += 0x48;
    }
    q = p;
    for (s32 i = 0; i < 8; i++) {
        WrU32(s, *(u32*)(q + 0xA4));
        WrU32(s, *(u32*)(q + 0xA8));
        WrU32(s, *(u32*)(q + 0xAC));
        WrU32(s, *(u32*)(q + 0xB0));
        WrU32(s, *(u32*)(q + 0xB4));
        WrU32(s, *(u32*)(q + 0xBC));
        u8* cur = *s;
        cur[0] = *(u8*)(q + 0xB8);
        cur[1] = *(u8*)(q + 0xC0);
        cur[2] = (u8)*(u32*)(q + 0xC4);
        *s = cur + 3;
        while (((uintptr_t)*s & 3) != 0) {
            **s = 0;
            *s += 1;
        }
        q += 0x24;
    }
    q = p;
    for (s32 i = 0; i < c3; i++) {
        WrU32(s, *(u8*)(q + 0x1C4));
        WrU16(s, *(u16*)(q + 0x1C6));
        WrU16(s, *(u16*)(q + 0x1C8));
        WrU32(s, *(u32*)(q + 0x1CC));
        WrU32(s, *(u8*)(q + 0x1D0));
        WrU32(s, *(u8*)(q + 0x1D1));
        WrU32(s, *(u8*)(q + 0x1D2));
        WrU32(s, *(u8*)(q + 0x1D3));
        WrU32(s, *(u32*)(q + 0x1D4));
        WrU32(s, *(u32*)(q + 0x1D8));
        WrU32(s, *(u32*)(q + 0x1DC));
        WrU32(s, *(u32*)(q + 0x1E0));
        WrU32(s, *(u32*)(q + 0x1E4));
        WrU32(s, *(u32*)(q + 0x1E8));
        WrU32(s, *(u32*)(q + 0x1EC));
        WrU32(s, *(u8*)(q + 0x1F0));
        WrU32(s, *(u32*)(q + 0x1F4));
        q += 0x34;
    }
    q = p;
    for (s32 i = 0; i < 3; i++) {
        WrU32(s, *(u32*)(q + 0x364));
        WrF32(s, *(f32*)(q + 0x368));
        WrF32(s, *(f32*)(q + 0x36C));
        WrF32(s, *(f32*)(q + 0x370));
        WrF32(s, *(f32*)(q + 0x374));
        q += 0x14;
    }
    q = p;
    for (s32 i = 0; i < 4; i++) {
        WrU32(s, *(u32*)(q + 0x3A0));
        WrF32(s, *(f32*)(q + 0x3A4));
        WrF32(s, *(f32*)(q + 0x3A8));
        WrF32(s, *(f32*)(q + 0x3AC));
        WrF32(s, *(f32*)(q + 0x3B0));
        q += 0x14;
    }
    q = p;
    for (s32 i = 0; i < 4; i++) {
        WrU32(s, *(u32*)(q + 0x3F0));
        WrU32(s, *(u32*)(q + 0x3F4));
        WrU32(s, *(u32*)(q + 0x3F8));
        WrU32(s, *(u32*)(q + 0x3FC));
        q += 0x10;
    }
    q = p;
    for (s32 i = 0; i < n3; i++) {
        WrU32(s, *(u8*)(q + 0x430));
        for (s32 k = 0x434; k <= 0x464; k += 4) WrU32(s, *(u32*)(q + k));
        WrU32(s, *(u8*)(q + 0x468));
        for (s32 k = 0x46C; k <= 0x488; k += 4) WrU32(s, *(u32*)(q + k));
        WrU32(s, *(u8*)(q + 0x48C));
        WrU32(s, *(u32*)(q + 0x490));
        WrU32(s, *(u32*)(q + 0x494));
        q += 0x68;
    }
    q = p;
    for (s32 i = 0; i < n4; i++) {
        WrU32(s, *(u32*)(q + 0xAB0));
        WrU32(s, *(u32*)(q + 0xAB4));
        WrU32(s, *(u32*)(q + 0xAB8));
        WrU32(s, *(u32*)(q + 0xABC));
        q += 0x10;
    }
    q = p;
    for (s32 i = 0; i < n3; i++) {
        WrU32(s, *(u32*)(q + 0xAF0));
        WrU32(s, *(u32*)(q + 0xAF4));
        WrU32(s, *(u32*)(q + 0xAF8));
        WrU32(s, *(u32*)(q + 0xAFC));
        WrU32(s, *(u32*)(q + 0xB00));
        WrU32(s, *(u32*)(q + 0xB04));
        WrU32(s, *(u8*)(q + 0xB08));
        WrU32(s, *(u8*)(q + 0xB09));
        WrU32(s, *(u32*)(q + 0xB0C));
        q += 0x20;
    }
    WrF32(s, *(f32*)(p + 0xCF0));
    WrU32(s, *(u32*)(p + 0xCF4));
    WrU32(s, *(u32*)(p + 0xCF8));
    WrU32(s, *(u8*)(p + 0xCFC));
    WrU32(s, *(u8*)(p + 0xCFD));
    WrU32(s, *(u32*)(p + 0xD00));
    WrU32(s, *(u32*)(p + 0xD04));
    WrU32(s, *(u32*)(p + 0xD08));
    WrU32(s, *(u32*)(p + 0xD0C));
    WrU32(s, *(u8*)(p + 0xD10));
    WrU32(s, *(u8*)(p + 0xD11));
    WrU32(s, *(u8*)(p + 0xD12));
    WrU32(s, *(u32*)(p + 0xD14));
    WrU32(s, *(u32*)(p + 0xD18));
    WrU32(s, *(u8*)(p + 0xD1C));
}

}  // extern "C"

extern "C" {

}  // extern "C"
