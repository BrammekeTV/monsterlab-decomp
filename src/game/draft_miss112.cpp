// Misc decompiled functions: effect-pool entry unlink, part-slot init, lightning tower, matchup/inspect UI, level preload, ...
#include <math.h>
#include <stdint.h>

#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {

BOOL  SaveFileExists(const char* dir, const char* file);              // 0x80011960

}

extern "C" {

void  PartSetDef(PartInstance* p, s32 def);                            // 0x8021D43C
void  PartSetDefect(u8* p, s32 d);                                     
void  PartSetEnhancement(u8* p, s32 e);
void  PartSetHealth(PartInstance* p, s32 hp);
void  PartSetQuality(PartInstance* p, s32 q);
void  PartSetTier(PartInstance* p, u8 tier);

s32   SpecPower(const u8* spec);                                       // 0x8021B25C

void* memset(void* p, int c, unsigned long n);

extern u8*  lbl_805FB8D8;          // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C)

extern f32  lbl_80600020;          // 0x80600020 (0.0f)

}

// Returns the effect-pool record for a handle (low byte = index, high byte = generation), or NULL.
static u8* PoolRecord(u16 h) {
    u8 idx = (u8)h;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return lbl_805FB8D8 + ((u32)idx << 7);
    return NULL;
}

extern "C" {

// 0x801E93EC
// Unlinks an effect-pool entry from the doubly linked list (head at +0, tail at +2, count at +4;
// entry links at +0x78/+0x7A, own handle at +0x7C), clears the pool record and returns its index
// to the free list.
void fn_801E93EC(u8* list, u8* entry) {
    if (*(u16*)(list + 6) & 1) return;
    u16 h = *(u16*)(entry + 0x7C);
    u16 head = *(u16*)(list + 0);
    if (h == head) {
        if (head == *(u16*)(list + 2)) {
            *(u16*)(list + 2) = 0xFFFF;
            *(u16*)(list + 0) = 0xFFFF;
        } else {
            u8* next = PoolRecord(*(u16*)(entry + 0x78));
            *(u16*)(next + 0x7A) = 0xFFFF;
            *(u16*)(list + 0) = *(u16*)(next + 0x7C);
        }
    } else if (h == *(u16*)(list + 2)) {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        *(u16*)(prev + 0x78) = 0xFFFF;
        *(u16*)(list + 2) = *(u16*)(prev + 0x7C);
    } else {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        u8* next = PoolRecord(*(u16*)(entry + 0x78));
        *(u16*)(prev + 0x78) = *(u16*)(next + 0x7C);
        *(u16*)(next + 0x7A) = *(u16*)(prev + 0x7C);
    }
    u8* pool = lbl_805FB8D8;
    s32 valid = 0;
    if ((u8)h < 0xFF && ((h >> 8) & 0xFF) != 0 && *(u16*)(pool + ((u32)(u8)h << 7) + 0x7C) == h) valid = 1;
    if (valid) {
        u32 off = ((u32)h << 7) & 0x7F80;
        memset(pool + off, 0, 0x64);
        u8* rec = pool + off;
        *(s32*)(rec + 0x64) = 0;
        *(s32*)(rec + 0x68) = 0;
        *(s32*)(rec + 0x6C) = 0;
        *(f32*)(rec + 0x70) = lbl_80600020;
        *(u16*)(rec + 0x78) = 0xFFFF;
        *(u16*)(rec + 0x7A) = 0xFFFF;
        *(u16*)(rec + 0x7C) = 0xFFFF;
        *(s32*)(rec + 0x74) = 0;
        *(u8*)(rec + 0x7E) = 0;
        *(u8*)(rec + 0x7F) = 0;
        if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
            s32 n = *(s32*)(pool + 0x837C) + 1;
            *(s32*)(pool + 0x837C) = n;
            *(s32*)(pool + 0x7F80 + n * 4) = (u8)h;
        }
    }
    *(u16*)(list + 4) = (u16)(*(u16*)(list + 4) - 1);
}

// 0x8020EDF0
// Initializes the five part slots of an opponent record from a spec: calls virtual +0xC first,
// fills each slot's inline PartInstance (def, quality, tier, defect, enhancement), sets every
// part to full health, then copies the id, the two flags and the spec power.
void Opponent_InitPartSlots(u8* dst, u8* src) {
    struct SlotSrc { u8 def, quality, tier, defect, enh; };
    static const SlotSrc kSlots[5] = {
        {0x14, 0x35, 0x3F, 0x20, 0x44},
        {0x2C, 0x42, 0x41, 0x24, 0x43},
        {0x30, 0x38, 0x37, 0x10, 0x39},
        {0x1C, 0x34, 0x36, 0x18, 0x40},
        {0x0C, 0x3D, 0x3C, 0x28, 0x3E},
    };
    typedef void (*Fn)(u8*);
    (*(Fn*)(*(u8**)dst + 0xC))(dst);
    for (s32 i = 0; i < 5; i++) {
        const SlotSrc& s = kSlots[i];
        if (*(s32*)(src + s.def) != -1) {
            u8* inst = dst + 0x4C + i * 0x30;
            *(u8**)(dst + 4 + i * 4) = inst;
            PartSetDef((PartInstance*)inst, *(s32*)(src + s.def));
            PartSetQuality(*(PartInstance**)(dst + 4 + i * 4), *(s8*)(src + s.quality));
            PartSetTier(*(PartInstance**)(dst + 4 + i * 4), *(u8*)(src + s.tier));
            PartSetDefect(*(u8**)(dst + 4 + i * 4), *(s32*)(src + s.defect));
            if (*(u8*)(src + s.enh) != 0) {
                PartDef def;
                PartDbGetDef(&def, gGameDb, *(s32*)(src + s.def));
                PartSetEnhancement(*(u8**)(dst + 4 + i * 4), def.unk20);
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        PartInstance* p = *(PartInstance**)(dst + 4 + i * 4);
        if (p != NULL && p->defIndex != -1) {
            PartSetHealth(*(PartInstance**)(dst + 4 + i * 4), PartGetMaxHealth(p));
        }
    }
    *(s32*)(dst + 0x44) = *(s32*)(src + 0x8);
    *(u8*)(dst + 0x48) = (*(u8*)(src + 0x3A) == 0);
    *(u8*)(dst + 0x49) = (*(u8*)(src + 0x3B) == 0);
    *(s32*)(dst + 0x18) = SpecPower(src);
}

}  // extern "C"
