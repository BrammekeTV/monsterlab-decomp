// Functions of src/game/draft_pz5b.cpp that cannot share a file with the rest of map.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Misc helpers: render ring push, UI image ctor, interpolate task init, handle table, pad
// connect callback, model loop, file loader, text tag parser (draft_pz5b).
// Functional rewrites checked against the asm; not byte-matching.
#include <string.h>
#include "types.h"
#include "revolution.h"

typedef u8* (*AllocFn)(s32 size, const char* tag);
typedef void (*VFnObjS32)(u8* self, s32 a);
typedef void (*TagFn)(u8* rec, u8* text);

extern "C" {
void  FileStream_Close(u8* file);                                     // 0x801469FC
s32   FileStream_Open(u8* file, const char* name, const char* mode); // 0x80146808
s32   FileStream_Read(u8* file, void* buf, s32 size);                // 0x80146930
s32   FileStream_GetSize(u8* file);                                     // 0x80146A58
void  RenderObjectWorld_AddModel(u8* a3, u8* a4);                               // 0x8018430C
void* UIEngineAlloc(s32 size, const char* file, void* tag, s32 line); // 0x8018D428 (alloc)
void  UIElement_InitBase(void* obj);                                    // 0x8019B2F4 (UI element base init)
u8*   UIRenderModule_TopColor(u8* a3);                                       // 0x80196C9C
s32   UIImage_SetVertexColours(u8* obj, f32* colors);                         // 0x801A1238 (4 vertex colours)
s32   GetObj_54_801DA780(u8* a3);                                       // 0x801DA780
u8*   fn_801DA788(u8* a3, s32 i);                                // 0x801DA788
s32   fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)
s32   WPADControlSpeaker(s32 chan, s32 a, void* cb);                    // 0x802737A8
void  Audio_WpadSpeakerPlayCallback(s32 chan, s32 result);                         // 0x80202E24
s32   InterpolateQuaternionTask_Update_SLERP(u8* task, void* arg); // 0x801EA7F8
s32   InterpolateVector3Task_Update_LERP(u8* task, void* arg);     // 0x801EA134

extern u8     sRendThread[];            // 0x8040AEA8
extern u8     gScriptFuncs[];           // 0x80484230 (0xC-byte entries: type, fn, hash)
extern u8     gUIImageVtable[];           // 0x80382E2C (vtable)
extern const char gStrUIImageCpp[];       // 0x80382E20 ("UIImage.cpp")
extern u8     gTextTagTable[];           // 0x80385F58 (text tag table, 0x10-byte entries)
extern u8     gWpadSpeakerStates[];           // 0x8051E680 (0x28-byte pad records)
extern u8     gInterpQuatScriptIds[];           // 0x804DD0D4 (interpolate script ids)
extern u8     lbl_805F9438;             // 0x805F9438 (alloc tag)
extern const char lbl_805F96B0[];       // 0x805F96B0 (file mode string)
extern s32    gTextTagCount;             // 0x805F9738 (text tag table count)
extern s32    sRendQueueWrite;             // 0x805FB560 (render ring write index)
extern void*  gUiRenderModule;             // 0x805FB658 (global render object)
extern s32    lbl_805FB8E4;             // 0x805FB8E4
extern s32    gWpadSpeakerRetryDelay;             // 0x805FBAC8
extern void*  gWpadSpeakerRetryCallback;             // 0x805FBACC
extern s32    gWpadSpeakerRetryCommand;             // 0x805FBAD0
}

static const f32 kInv255 = 0.003921569f;

// Clamps to 0..255.
static inline s32 ClampByte(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

// Expands a packed colour (byte0 = low byte) into 4 identical vertex colours of 4 floats each.
static void ExpandColor(f32* out, u32 c) {
    f32 r = kInv255 * (f32)(u8)c;
    f32 g = kInv255 * (f32)(u8)(c >> 8);
    f32 b = kInv255 * (f32)(u8)(c >> 16);
    f32 a = kInv255 * (f32)(c >> 24);
    for (int i = 0; i < 4; i++) {
        out[i * 4 + 0] = r;
        out[i * 4 + 1] = g;
        out[i * 4 + 2] = b;
        out[i * 4 + 3] = a;
    }
}

extern "C" {










// 0x801EA62C
// Sets up a 2-keyframe interpolation task: copies 2 pairs of 4-float values (NULL -> 0,0,0,1) to
// +0x0..0x3F, mode (0 or 3 -> 2) at +0x44, 1/t at +0x40, update fn from the script table at +0x6C,
// ids at +0x48 / +0x50 (validated by script type 0x8A / 0xF), and t1/(1/t) at +0x70.
void InterpQuatTask_Setup(u8* task, u8** pts, s32 mode, s32 idA, s32 idB, f32 t, f32 t1) {
    u8* dst = task;
    *(s32*)(task + 0x4C) = 5;
    for (s32 k = 0; k < 2; k++) {
        u8* a = pts[k * 2 + 0];
        if (a != NULL) {
            *(f32*)(dst + 0x0) = *(f32*)(a + 0x0);
            *(f32*)(dst + 0x4) = *(f32*)(a + 0x4);
            *(f32*)(dst + 0x8) = *(f32*)(a + 0x8);
            *(f32*)(dst + 0xC) = *(f32*)(a + 0xC);
        } else {
            *(f32*)(dst + 0x0) = 0.0f;
            *(f32*)(dst + 0x4) = 0.0f;
            *(f32*)(dst + 0x8) = 0.0f;
            *(f32*)(dst + 0xC) = 1.0f;
        }
        u8* b = pts[k * 2 + 1];
        if (b != NULL) {
            *(f32*)(dst + 0x10) = *(f32*)(b + 0x0);
            *(f32*)(dst + 0x14) = *(f32*)(b + 0x4);
            *(f32*)(dst + 0x18) = *(f32*)(b + 0x8);
            *(f32*)(dst + 0x1C) = *(f32*)(b + 0xC);
        } else {
            *(f32*)(dst + 0x10) = 0.0f;
            *(f32*)(dst + 0x14) = 0.0f;
            *(f32*)(dst + 0x18) = 0.0f;
            *(f32*)(dst + 0x1C) = 1.0f;
        }
        dst += 0x20;
    }
    if (mode == 0 || mode == 3) {
        mode = 2;
    }
    *(s32*)(task + 0x44) = mode;
    if (t > -0.0001f && t < 0.0001f) {
        t = 0.0001f;
    }
    *(f32*)(task + 0x40) = 1.0f / t;
    s32 fnIdx = *(s32*)(gInterpQuatScriptIds + mode * 4);
    *(void**)(task + 0x6C) = *(void**)(gScriptFuncs + fnIdx * 0xC + 0x4);
    u32 typeA = (idA == -1) ? 0u : *(u32*)(gScriptFuncs + idA * 0xC);
    if (typeA != 0x8A) {
        idA = lbl_805FB8E4;
    }
    *(s32*)(task + 0x48) = idA;
    if (idB != -1) {
        u32 typeB = *(u32*)(gScriptFuncs + idB * 0xC);
        if (typeB != 0xF) {
            idB = -1;
        }
    }
    *(s32*)(task + 0x50) = idB;
    *(f32*)(task + 0x70) = t1 / *(f32*)(task + 0x40);
}

}  // extern "C"
