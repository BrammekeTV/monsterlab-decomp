// Functions from the draft_miss365 batch (0x80184604, 0x80184AB0, 0x801873C0, 0x80208D00,
// 0x8020DEA0): light colour accumulation, a display-list draw record, the listener-relative
// camera angles and the part-action target filter.
#include "types.h"
#include "revolution.h"
#include "game/part.h"
#include <math.h>

extern "C" u8 sRendDLs[];   // 0x80401108 (display-list records, 0x94 bytes each)

extern "C" {

void  Rend_NextDisplayList(void);                                           // 0x8014DE68
s32   DisplayList_BytesWritten(void* p);                                        // 0x8015BA30

void  fn_80185C98(f32* out, u8* src, s32 n, s32 idx);              // 0x80185C98
void  Sg_BuildFlaggedTransforms(f32* out, u8* src, s32 n, s32 idx);              // 0x80185F1C
void  Sg_BuildScaledTransforms(f32* out, u8* src, s32 n, s32 idx);              // 0x80186E1C
void  Sg_SkinVertices(s32 n, u8* p, s32 arg, s32 flags);               // 0x801870AC

extern u8  gSgDrawStats[];    // 0x804129E8 (draw statistics)
extern u8  gSkinnedViewMatrix[];    // 0x80401000

extern s32 sRendCurDL;      // 0x805FB4BC (current viewport index)
extern s32 sRendRecording;      // 0x805FB4C0 (display-list recording flag)
extern s32 sRendDLFlushedEnd;      // 0x805FB4C8 (render budget)
}

extern "C" {

// 0x801873C0
// Draws a recorded mesh: flushes if over the render budget, loads the XF matrices for the
// vertex format (flags 0x20 / 0x40 / 0x60), calls the display list and updates the statistics.
void Sg_DrawRecordedMesh(u8* arg0, s32 arg1, s32 arg2) {
    f32 m[21];

    if (sRendRecording != 0 && (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0) > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
    }
    s32 flags = *(s32*)(arg0 + 0xC) & 0x60;
    if (arg1 != 0) {
        Sg_SkinVertices(*(s32*)(arg0 + 0x1C), arg0 + 0x28, arg1, flags);
    } else if (flags == 0x20) {
        fn_80185C98(m, gSkinnedViewMatrix, 1, 0);
        GXWGFifo._u8 = 0x10;
        GXWGFifo._u16 = 8;
        GXWGFifo._u16 = 0x400;
        for (s32 i = 0; i < 9; i++) GXWGFifo._f32 = m[i];
    } else if (flags == 0x40) {
        Sg_BuildFlaggedTransforms(m, gSkinnedViewMatrix, 1, 0);
        GXWGFifo._u8 = 0x10;
        GXWGFifo._u16 = 0xB;
        GXWGFifo._u16 = 0x78;
        for (s32 i = 0; i < 12; i++) GXWGFifo._f32 = m[i];
    } else if (flags == 0x60) {
        Sg_BuildScaledTransforms(m, gSkinnedViewMatrix, 1, 0);
        GXWGFifo._u8 = 0x10;
        GXWGFifo._u16 = 0xB;
        GXWGFifo._u16 = 0x78;
        for (s32 i = 0; i < 12; i++) GXWGFifo._f32 = m[i];
        GXWGFifo._u8 = 0x10;
        GXWGFifo._u16 = 8;
        GXWGFifo._u16 = 0x400;
        for (s32 i = 12; i < 21; i++) GXWGFifo._f32 = m[i];
    }
    GXWGFifo._u8 = 0x40;
    GXWGFifo._u32 = (u32)(size_t)(arg0 + *(s32*)(arg0 + 0x18));   // display-list address
    GXWGFifo._u32 = *(u32*)(arg0 + 0x24);                         // display-list size
    if (arg1 != 0) {
        *(s32*)(gSgDrawStats + 0x14) += 1;
        *(s32*)(gSgDrawStats + 0x18) += *(s32*)(arg0 + 0x4);
        *(s32*)(gSgDrawStats + 0x1C) += *(s32*)(arg0 + 0x8);
        return;
    }
    *(s32*)(gSgDrawStats + 0x24) += 1;
    *(s32*)(gSgDrawStats + 0x28) += *(s32*)(arg0 + 0x4);
    *(s32*)(gSgDrawStats + 0x2C) += *(s32*)(arg0 + 0x8);
}

}  // extern "C"
