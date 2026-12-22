// Misc functions (batch pz5c): sound-effect/anim helpers, bounding box, text markup, camera/music setup.
#include <math.h>
#include <string.h>
#include "types.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)
extern ScriptFunc gScriptFuncs[];                       // 0x80484230

extern "C" {

void*  MemAllocDefault(u32 size);                                         // 0x801D4650
void   BufferFree(void* p);                                               // 0x801D4980
s32    EventPacket_SizeForType(s32 idx);                                              // 0x801F5294
void   fn_801F4DFC(u8* entry);                                            // 0x801F4DFC
void   NetScriptCall_Init(u8* a3, s32 a4, s32 a5);                               // 0x801DFAC0 (r6-r8 are ignored by the callee)
void   NetScriptCall_Execute(u8* cmd, s32 mode);                                    // 0x801DFB58
void   fn_801DFE7C(s32 a);                                                // 0x801DFE7C (tail-jumps through a hook pointer)

extern u8   gNetOutgoingStream[];          // 0x804FB5A8
extern u8   gNetIncomingStream[];          // 0x804FB5C4

extern s32  gEventPacketSizes[];          // 0x80386064

extern void* gNetCurrentTarget;           // 0x805FB968
extern u32  gEventReceiveCurrentSize;            // 0x805FB9B4
extern u32  gEventReceiveTotalSize;            // 0x805FB9BC
extern u32  gEventReceivePeakSize;            // 0x805FB9C4
extern u32  lbl_805FB9CC;            // 0x805FB9CC
extern s32  lbl_805F9804;            // 0x805F9804
extern s32  lbl_805F9808;            // 0x805F9808

}

typedef void (*ScriptCbV)(void*);
typedef s32 (*ScriptCbP)(void*);

extern "C" {

// 0x801F1A48
// Bounding box of four points (x,y,z triples at +0x1C, +0x28, +0x34, +0x40): writes the center to
// center and the half extent (max - center) to half.
void BoundsOfFourPoints(u8* p, f32* center, f32* half) {
    f32 mn[3], mx[3];
    for (s32 i = 0; i < 3; i++) {
        f32 a = *(f32*)(p + 0x1c + i * 4);
        f32 b = *(f32*)(p + 0x28 + i * 4);
        f32 c = *(f32*)(p + 0x34 + i * 4);
        f32 d = *(f32*)(p + 0x40 + i * 4);
        f32 lo = (a < b) ? a : b;
        lo = (lo < c) ? lo : c;
        lo = (lo < d) ? lo : d;
        f32 hi = (a > b) ? a : b;
        hi = (hi > c) ? hi : c;
        hi = (hi > d) ? hi : d;
        mn[i] = lo;
        mx[i] = hi;
    }
    for (s32 i = 0; i < 3; i++) {
        f32 ctr = (mx[i] + mn[i]) * 0.5f;
        center[i] = ctr;
        half[i] = mx[i] - ctr;
    }
}

// 0x801F4E8C
// Processes one script/stream command word: bits 5-11 hold an id; its size (table lookup for ids
// 0x5F-0x7F, else a script function) is added to the running counters gEventReceiveCurrentSize/BC and the
// peak counters B9C4/B9CC. Then ids 0x65/0x66/0x6D-0x70 handle the two stream buffers
// (gNetIncomingStream / gNetOutgoingStream: start, append, finish) and any other id goes to the generic hook.
void Net_HandleEvent(u8* p) {
    if (lbl_805F9808 != -1) ((ScriptCbV)gScriptFuncs[lbl_805F9808].fn)(p);
    u32 id = (*(u32*)p >> 20) & 0x7f;
    u32 size = (u32)EventPacket_SizeForType((s32)id);
    u32 total = gEventReceiveCurrentSize + size;
    u32 other = gEventReceiveTotalSize + size;
    gEventReceiveCurrentSize = total;
    gEventReceiveTotalSize = other;
    if (total > gEventReceivePeakSize) gEventReceivePeakSize = total;
    if (total > lbl_805FB9CC) lbl_805FB9CC = total;
    switch (id) {
    case 0x70: {   // start buffer: header (id, total size, callbacks) then allocate storage
        s32 w4 = *(s32*)(p + 0x4);
        s32 w8 = *(s32*)(p + 0x8);
        s32 wc = *(s32*)(p + 0xc);
        s32 w10 = *(s32*)(p + 0x10);
        u8* b = gNetIncomingStream;
        if (*(s32*)b == 0) {
            u8* rec = (u8*)MemAllocDefault(0xc);
            *(u8**)(b + 0xc) = rec;
            *(s32*)(rec + 0x4) = w8;
            *(void**)(rec + 0x8) = MemAllocDefault((u32)w8);
            *(s32*)(*(u8**)(b + 0xc) + 0x0) = w4;
            *(s32*)(b + 0x14) = wc;
            *(s32*)(b + 0x18) = w10;
            *(s32*)(b + 0x8) = 0;
            *(s32*)(b + 0x0) = 1;
            *(s32*)(b + 0x10) = 0;
        }
        break;
    }
    case 0x6F: {   // append a chunk of w4 bytes; flag completion when the buffer is full
        s32 len = *(s32*)(p + 0x4);
        u8* b = gNetIncomingStream;
        if (*(s32*)b != 0) {
            u8* rec = *(u8**)(b + 0xc);
            memcpy(*(u8**)(rec + 0x8) + *(s32*)(b + 0x8), p + 0x8, (size_t)len);
            u32 fill = (u32)*(s32*)(b + 0x8) + (u32)len;
            *(u32*)(b + 0x8) = fill;
            if (fill == *(u32*)(*(u8**)(b + 0xc) + 0x4)) *(s32*)(b + 0x10) = 1;
        }
        break;
    }
    case 0x6D: {   // free the buffers: first one when w4 == 1, second one when w4 == 0
        u8* b = gNetIncomingStream;
        if (*(s32*)b != 0 && *(s32*)(p + 0x4) == 1) {
            BufferFree(*(void**)(*(u8**)(b + 0xc) + 0x8));
            BufferFree(*(void**)(b + 0xc));
            *(void**)(b + 0xc) = NULL;
            *(s32*)b = 0;
        }
        u8* b2 = gNetOutgoingStream;
        if (*(s32*)b2 != 0 && *(s32*)(p + 0x4) == 0) {
            BufferFree(*(void**)(*(u8**)(b2 + 0xc) + 0x8));
            BufferFree(*(void**)(b2 + 0xc));
            *(void**)(b2 + 0xc) = NULL;
            *(s32*)b2 = 0;
        }
        break;
    }
    case 0x6E: {   // finish the second buffer: run its callback (if any), then free it
        u8* b = gNetOutgoingStream;
        if (*(s32*)b != 0) {
            s32 cb = *(s32*)(b + 0x14);
            if (cb != -1) ((ScriptCbV)gScriptFuncs[cb].fn)(*(void**)(b + 0xc));
            BufferFree(*(void**)(*(u8**)(b + 0xc) + 0x8));
            BufferFree(*(void**)(b + 0xc));
            *(void**)(b + 0xc) = NULL;
            *(s32*)b = 0;
        }
        break;
    }
    case 0x66: {
        u8 cmd[0x18];
        NetScriptCall_Init(cmd, *(s32*)(p + 0x4), *(s32*)(p + 0x8));
        NetScriptCall_Execute(cmd, 4);
        break;
    }
    case 0x65:
        fn_801DFE7C(1);
        break;
    case 0x60: case 0x61: case 0x64: case 0x67: case 0x68: case 0x69: case 0x6A:
    case 0x74: case 0x7E:
        break;
    default: {
        s32 r = ((ScriptCbP)gScriptFuncs[lbl_805F9804].fn)(p);
        if (r == 0 && (intptr_t)gNetCurrentTarget == 3) fn_801F4DFC(p);
        break;
    }
    }
}

}
