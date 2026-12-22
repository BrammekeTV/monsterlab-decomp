#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"
#include "game/fp_convert.h"
#include "engine/math.h"

extern "C++" u8* gSaveSystem;

typedef void (*VFn)(void* self, ...);

typedef u8* (*VFnPtr)(void* self, ...);

extern "C" {
void   LabReleasePart(u8* inv, PartInstance* p);

void TextureRelease(void* tex);                              // 0x80184028

s32 IdNameRecord_Reset(void* h);                                    // 0x801098DC

s32 fn_80109A0C(void* h);                                    // 0x80109A0C

extern u8* gPartsBookEnhancementImage;        // 0x805FB298

extern u8* gPartsBookDefectImage;        // 0x805FB29C

extern u8* gPartsBookInstalledImage;        // 0x805FB2A0
}

extern "C" {
// 0x8011AAC0
// Releases the texture and handle references held by each 0x60-byte record (count at +0x25A4).
void PartsBook_Close(u8* arg0) {
    s32 i;
    u8* rec = arg0;
    gPartsBookEnhancementImage = NULL;
    gPartsBookDefectImage = NULL;
    gPartsBookInstalledImage = NULL;
    for (i = 0; i < *(s32*)(arg0 + 0x25A4); i++) {
        u8* t;
        void* h;

        t = *(u8**)(rec + 0x1C);
        if (t != NULL) {
            s32 rc = *(s32*)(t + 0x24) - 1;
            *(s32*)(t + 0x24) = rc;
            if (rc == 0) {
                TextureRelease(t);
            }
            *(u8**)(rec + 0x1C) = NULL;
        }

        h = *(void**)(rec + 0x20);
        if (h != NULL) {
            if (fn_80109A0C(h) == 0) {
                IdNameRecord_Reset(h);
            } else {
                s32 rc = *(s32*)((u8*)h + 0x24) - 1;
                *(s32*)((u8*)h + 0x24) = rc;
                if (rc == 0) {
                    TextureRelease(h);
                }
            }
            *(void**)(rec + 0x20) = NULL;
        }

        t = *(u8**)(rec + 0x2C);
        if (t != NULL) {
            s32 rc = *(s32*)(t + 0x24) - 1;
            *(s32*)(t + 0x24) = rc;
            if (rc == 0) {
                TextureRelease(t);
            }
            *(u8**)(rec + 0x2C) = NULL;
        }

        h = *(void**)(rec + 0x30);
        if (h != NULL) {
            if (fn_80109A0C(h) == 0) {
                IdNameRecord_Reset(h);
            }
            *(void**)(rec + 0x30) = NULL;
        }

        t = *(u8**)(rec + 0x38);
        if (t != NULL) {
            s32 rc = *(s32*)(t + 0x24) - 1;
            *(s32*)(t + 0x24) = rc;
            if (rc == 0) {
                TextureRelease(t);
            }
            *(u8**)(rec + 0x38) = NULL;
        }

        h = *(void**)(rec + 0x3C);
        if (h != NULL) {
            if (fn_80109A0C(h) == 0) {
                IdNameRecord_Reset(h);
            }
            *(void**)(rec + 0x3C) = NULL;
        }

        rec += 0x60;
    }
}

// Sets the slot at +0x2CB0 to arg1 steps further, wrapped into 0..5 (with a skip over 3
// in the direction of the step), and derives the displayed index at +4 from it.
// 0x8011BCF8
void PartsBook_IncrementBodyPart(u8* arg0, s32 arg1) {
    s32 v = *(s32*)(arg0 + 0x2CB0) + arg1;
    s32 dir = (arg1 >= 0) ? 1 : -1;
    v = ((v % 6) + 6) % 6;
    if (v == 3) v += dir;
    *(s32*)(arg0 + 0x2CB0) = v;
    if (v == 5) {
        *(s32*)(arg0 + 0x4) = 1;
    } else if (v >= 3) {
        *(s32*)(arg0 + 0x4) = v + 1;
    } else {
        *(s32*)(arg0 + 0x4) = v + 2;
    }
    *(s32*)(arg0 + 0x25A0) = 0;
}

// 0x8011C22C
// Releases the current lab part and calls the object's vtable slots 0x10 and 0xC when the index is valid.
u8* PartsBook_RemoveCurrentPart(u8* arg0) {
    s32 idx = *(s32*)(arg0 + 0x259C);
    u8* ret = arg0;

    if (idx < *(s32*)(arg0 + 0x2CA8)) {
        u8* base = gSaveSystem;
        u8* el = *(u8**)(arg0 + idx * 4 + 0x25A8);
        s32 k = *(s32*)(el + 0x54);

        LabReleasePart(base + 0xA30, *(PartInstance**)(base + k * 4 + 0xA58));
        (*(VFn*)(*(u8**)arg0 + 0x10))(arg0);
        ret = (*(VFnPtr*)(*(u8**)arg0 + 0xC))(arg0);
    }
    return ret;
}
}

#include <math.h>
#include <stdint.h>

extern "C" {
void  PartsBook_FillRecord(u8* a, u8* b);                                // 0x8011B060

extern u8  gPartsBookTextureLoaded[];       // 0x805FB2A4 (byte flag)
}

extern "C" {
// 0x8011A9E0
// Resets the list header, copies the record count from the save block (+0x10EC), and for each
// record calls PartsBook_FillRecord with the block entry at +0xA58 and the record slot; then clears flags.
void PartsBook_Open(u8* arg0, s32 arg_sp0) {
    *(s32*)(arg0 + 0x4) = 5;
    *(s32*)(arg0 + 0x2CB0) = 5;
    *(s32*)(arg0 + 0x2CAC) = 3;
    *(s32*)(arg0 + 0x4) = 1;
    u8* rec = arg0;
    u8* dst = arg0 + 0x1C;
    s32 i = 0;
    s32 off = 0;
    u8* save = *(u8**)((u8*)&gSaveSystem);
    *(s32*)(arg0 + 0x25A4) = *(s32*)(save + 0x10EC);
    *(s32*)(arg0 + 0x2DE0) = 0;
    while (i < *(s32*)(arg0 + 0x25A4)) {
        u8* blk = *(u8**)(*(u8**)((u8*)&gSaveSystem) + off + 0xA58);
        PartsBook_FillRecord(blk, dst);
        *(s32*)(rec + 0x70) = i;
        off += 4;
        dst += 0x60;
        rec += 0x60;
        i += 1;
    }
    *(s32*)(arg0 + 0x8) = 5;
    *(s32*)(arg0 + 0x25A0) = 0;
    gPartsBookTextureLoaded[0] = 0;
    *(s32*)(arg0 + 0x2DE4) = -1;
}
}
