#include <math.h>
#include "types.h"
#include "game/clip_ring.h"
#include <string.h>
#include "engine/math.h"
#include "game/part.h"
#include <stdint.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u32 RandomU32(void);                                              // 0x80143460

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

extern void* gLab;                   // 0x805FBBC8

extern u8 gScriptCtx[];            // level info block

extern u8 gTracingChallengeVtable[];

extern s32 lbl_80347620[];

extern s32 lbl_805FAF9C;

extern s32 gChallengeMusicHash;

extern u8* gSaveSystem;

// Data
extern s32 lbl_8034760C[];   // 0x8034760C

extern s32 lbl_80347698[];   // 0x80347698

void  operator_delete(void* p);

u8*   Challenge_Delete(u8* p, s32 del);

void  PtrArray_Remove(u8* p, u8* key);

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);
}

typedef void (*VFnVoidS32)(u8*, s32);

extern "C" {
u32     StringHash(const char* s);

void*   ScreenSetsCurrent(void* sets);

void*   ScreenSetFindElement(void* set, u32 hash);

void    UISlideshow_Unpause(u8* el);

void    UIParticleEffect_SetVisible(u8* obj, s32 a1);

extern "C++" void* gScreenSets;
}

typedef void (*VFnMode)(u8* self, s32 mode);

extern "C" {
void UISlideshow_SetPaused(u8* el);                                                   // 0x801A2510

f32 cosf(f32 x);

f32 sinf(f32 x);

extern f32 lbl_805FCEBC;   // 0x805FCEBC

extern f32 lbl_805FCED0;   // 0x805FCED0

extern f32 lbl_805FCEE0;   // 0x805FCEE0

extern f32 lbl_805FCEE4;   // 0x805FCEE4

extern f32 lbl_80347670[]; // 0x80347670
}

// Globals defined in C++ files: C++ linkage (see small_8002b.cpp).
extern "C++" void* gVoiceSfxHandle;           // 0x805FBBAC (voice SFX handle)

extern "C" {
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70

void  TimedRumble(s32 a0, f32 a1, u32 a2);                          // script_callbacks.h

void* MemAllocCounted(s32 n);                                           // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                         // 0x80209814

void  SoundVoiceHandle_Release(s32 handle);                                      // 0x8020A398

extern f32 lbl_805FCEC4;   // 0x805FCEC4 (float constant, rumble strength)

extern f32 lbl_80347684[];

extern f32 lbl_805FCEF8;
extern f32 lbl_805FD0E0;
extern f32 lbl_805FD300;

extern f32 lbl_805FCEC0;            // 1.0

extern f32 lbl_805FCEC8;            // 32.0

extern f32 lbl_805FCECC;            // 3.0
}

typedef void (*VFn2)(u8* obj, s32 a);                       // vtable slot: (obj, mask)

typedef s32 (*VFnHit)(u8* obj, s32 a, f32 x, f32 y);        // vtable slot 0x38 of a UI element

extern "C" {
void CatchMinigame_UpdateBase(void* g, f32 dt);                 // 0x800224C4

s32 UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);                  // 0x8019BBA4

void UIImage_SetAlphaHitTest(u8* el, u32 v);                                // 0x801A1ABC

void UIParticleEffect_Restart(u8* obj, s32 flag);                            // 0x801A8E80

extern f32 lbl_80347634[];          // 0x80347634

extern f32 lbl_80347648[];          // 0x80347648

extern f32 lbl_8034765C[];          // 0x8034765C
}

typedef void (*FnObjS32)(void* self, s32 a);

extern "C" {
int    SysSprintf(char* buf, const char* fmt, ...);

void   UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8

void   GameFlowSignal(s32 id, s32 a, s32 b);                     // 0x8000C7F4

void   StopRumble(s32 chan);                                     // small_801Bb.cpp

extern const char lbl_805F8498[];   // format string
}

typedef s32 (*VFnI)(void* self, s32 a);          // vtable slot taking (self, int)

typedef s32 (*VFnIF)(void* self, s32 a, f32 f);  // vtable slot taking (self, int, float)

extern "C" {
void*   UIAnim_FindByName(void* set, u32 hash);        // 0x80198F1C

void    Challenge_StartTimer(u8* p, f32 v);               // 0x800223F0

extern u32   gCursorElementHash;                       // screen element hash

extern f32   lbl_805FCEB8;                       // float constant (-1000.0)

extern f32   lbl_803475F8[];                     // float table indexed by state


u32   Image_GetPixel(u8* hdr, s32 x, s32 y);                    // 0x8015B82C

ScriptValue fn_801A1208(u8* el);                             // 0x801A1208

extern const char lbl_80357F38[];   // 0x80357F38 "Image_%d"

void ScrubImage_MoveBrush(u8* arg0, u8* arg1);  // 0x80036EE0

void ScrubImage_MarkStroke(u8* obj, f32* to, f32* from);  // 0x80037058

void ScrubChallenge_BuildImageList(u8* p);  // 0x80037FB4

void ScrubChallenge_PickImage(u8* arg0);  // 0x80038248

void ScrubChallenge_AdvanceImage(u8* p);  // 0x800383A0

s32 ScrubChallenge_RemoveImageEntry(u8* arg0, s32 arg1, s32 arg2);  // 0x800381B8
}

// Sends mode 2 through the slot-0x30 virtual of the sub-vtable stored at +0x138.
static void SetObjMode2(u8* obj) {
    (*(VFnMode*)(*(u8**)(obj + 0x138) + 0x30))(obj, 2);
}

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Lazily creates the voice SFX handle (gVoiceSfxHandle) the first time a sound is played.
static inline void EnsureVoiceHandle() {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

// Releases the sound handle stored at p (if any) and marks the slot as free (-1).
static inline void ReleaseHandle(s32* p) {
    if (*p != -1) {
        SoundVoiceHandle_Release(*p);
        *p = -1;
    }
}

extern "C" {
// 0x800367CC
// Initialises a bit-mask image: clears the 0x800-byte mask at +4 and the counters, then looks up
// the screen-set element "Image_<arg2>" (+0x810), reads its pixel header and sets one bit per
// transparent pixel (row (0x7F - a) * 4, column word (b / 32) * 0x200, bit 0x80000000 >> (b & 31));
// opaque pixels are counted in the float at +0x818. Finally selects "Image_<arg3>" as the element.
void ScrubImage_Init(u8* p, s32 arg1, s32 arg2, s32 arg3) {
    char name[32];
    *(s32*)(p + 0x820) = arg1;
    *(u8**)(p + 0x810) = NULL;
    *(s32*)(p + 0x814) = 0;
    *(f32*)(p + 0x818) = 0.0f;
    *(f32*)(p + 0x81C) = 0.0f;
    *(f32*)(p + 0x824) = 0.0f;
    *(s32*)(p + 0x828) = 0;
    *(f32*)(p + 0x82C) = 0.0f;
    *(s32*)(p + 0x830) = 0;
    memset(p + 4, 0, 0x800);
    f32 v = *(f32*)p;
    *(f32*)(p + 0x804) = v;
    *(f32*)(p + 0x808) = v;
    *(f32*)(p + 0x80C) = 0.0f;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    SysSprintf(name, lbl_80357F38, arg2);
    u8* el = (u8*)ScreenSetFindElement(set, StringHash(name));
    *(u8**)(p + 0x810) = el;
    if (el != NULL) {
        fn_801A1208(el);
        u8* hdr = (u8*)fn_801A1208(*(u8**)(p + 0x810)) + 4;
        for (s32 a = 0; a < (s32)*(u16*)(hdr + 2); a++) {
            for (s32 b = 0; b < (s32)*(u16*)(hdr + 0); b++) {
                if ((Image_GetPixel(hdr, a, b) >> 24) == 0) {
                    u8* w = p + ((b / 32) << 9) + (0x7F - a) * 4;
                    *(u32*)(w + 4) |= 0x80000000u >> (b & 31);
                } else {
                    *(f32*)(p + 0x818) = *(f32*)(p + 0x818) + 1.0f;
                }
            }
        }
    }
    if (arg2 != arg3) {
        SysSprintf(name, lbl_80357F38, arg3);
        *(u8**)(p + 0x810) = (u8*)ScreenSetFindElement(set, StringHash(name));
    }
}

// 0x80036998
// Per-frame update of the target probe at +0x810 (called with the owner in arg1): accumulates
// the timers at +0x824/+0x82C, and on a hit releases the lock and plays the select sound;
// otherwise plays the lock sounds and the pad rumble.
void ScrubImage_Update(u8* arg0, u8* arg1, f32 farg0) {
    if (*(s32*)(arg0 + 0x830) != 0) {
        *(f32*)(arg0 + 0x82C) = farg0 + *(f32*)(arg0 + 0x82C);
    }
    if (*(s32*)(arg0 + 0x828) != 0) {
        *(f32*)(arg0 + 0x824) = farg0 + *(f32*)(arg0 + 0x824);
    }
    u8* target = *(u8**)(arg0 + 0x810);
    if (target == NULL) {
        return;
    }
    u8* p158 = *(u8**)(arg1 + 0x158);
    u8* vt = *(u8**)(target + 0x138);
    s32 hit = ((s32 (*)(void*, s32, f32, f32))(*(void**)(vt + 0x38)))(
        target, 0, *(f32*)(p158 + 0x68), *(f32*)(p158 + 0x6C));
    if (hit != 0) {
        *(s32*)(arg0 + 0x830) = 0;
        *(s32*)(arg0 + 0x828) = 0;
        *(f32*)(arg0 + 0x824) = lbl_805FCEBC;
        if (*(s32*)(arg1 + 0xA60) != -1) {
            SoundVoiceHandle_Release(*(s32*)(arg1 + 0xA60));
            *(s32*)(arg1 + 0xA60) = -1;
        }
        if (*(s32*)(arg1 + 0xA5C) == -1) {
            EnsureVoiceSfx();
            *(s32*)(arg1 + 0xA5C) = PlaySound(0xCE6B0ACFu, 0, 0, 0, 1, 0);
        }
        ScrubImage_MoveBrush(arg0, *(u8**)(arg1 + 0x158) + 0x68);
        return;
    }
    *(s32*)(arg0 + 0x830) = 1;
    *(s32*)(arg0 + 0x828) = 1;
    if (*(s32*)(arg1 + 0xA5C) == -1) {
        EnsureVoiceSfx();
        *(s32*)(arg1 + 0xA5C) = PlaySound(0xCE6B0ACFu, 0, 0, 0, 1, 0);
    }
    if (*(s32*)(arg1 + 0xA60) == -1) {
        EnsureVoiceSfx();
        *(s32*)(arg1 + 0xA60) = PlaySound(0x04ED2607u, 0, 0, 0, 1, 0);
    }
    TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FCEC4, 4);
}

// 0x80036B90
// Marks the bitmap cells within a radius (table lbl_80347684[+0x820], clamped 0..32) of the grid
// point arg1: 4 blocks of 128 rows x 32 columns (bits), counting each newly set bit in the float at +0x81C.
void ScrubImage_MarkCircle(u8* arg0, f32* arg1) {
    s32 x = (s32)arg1[0];
    s32 y = (s32)arg1[1];
    f32 t = lbl_80347684[*(s32*)(arg0 + 0x820)];
    f32 rad = lbl_805FCEBC;
    if (t < lbl_805FCEBC) {
    } else {
        rad = lbl_805FCEC8;
        if (t > rad) {
        } else {
            rad = t;
        }
    }
    s32 row = (s32)((f32)y - rad);
    for (; (f32)row < (f32)y + rad; row++) {
        s32 col32 = x % 32;
        s32 blk = x / 32;
        // clamp the block index to 0..3
        f32 fb = (f32)blk;
        f32 cb;
        if (fb < lbl_805FCEBC) cb = lbl_805FCEBC;
        else if (fb > lbl_805FCECC) cb = lbl_805FCECC;
        else cb = (f32)blk;
        s32 b = (s32)cb;
        // clamp the row to 0..127
        f32 fr = (f32)row;
        f32 cr;
        if (fr < lbl_805FCEBC) cr = lbl_805FCEBC;
        else if (fr > lbl_805FCED0) cr = lbl_805FCED0;
        else cr = (f32)row;
        s32 r4 = (s32)cr * 4;
        for (s32 c = (s32)((f32)col32 - rad); (f32)c <= (f32)col32 + rad; c++) {
            u32* word = (u32*)(arg0 + (b << 9) + r4 + 4);
            s32 bit = c;
            if (c < 0) {
                // spill into the previous block
                s32 pb = b - 1;
                f32 fp = (f32)pb;
                f32 cp;
                if (fp > lbl_805FCEBC) cp = (f32)pb;
                else cp = lbl_805FCEBC;
                word = (u32*)(arg0 + ((s32)cp << 9) + r4 + 4);
                if (b - 1 < 0) bit = 0;
            }
            if (bit > 0x1F) {
                // spill into the next block
                s32 nb = b + 1;
                f32 fn = (f32)nb;
                f32 cn;
                if (fn < lbl_805FCECC) cn = (f32)nb;
                else cn = lbl_805FCECC;
                word = (u32*)(arg0 + ((s32)cn << 9) + r4 + 4);
                if (b + 1 > 3) bit = 0x1F;
            }
            u32 mask = 0x80000000u >> ((bit + 0x20) % 32);
            if ((mask & *word) == 0) {
                *(f32*)(arg0 + 0x81C) = *(f32*)(arg0 + 0x81C) + lbl_805FCEC0;
            }
            *word |= mask;
        }
    }
}

// 0x80036EE0
// Projects the point arg1 into the camera frame at +0x810, fills the 3 vector slots at +0x804 and sets the flag at +0x814.
void ScrubImage_MoveBrush(u8* arg0, u8* arg1) {
    u8* cam = *(u8**)(arg0 + 0x810);
    f32 dx = *(f32*)(arg1 + 0x0) - *(f32*)(cam + 0x68);
    f32 dy = *(f32*)(arg1 + 0x4) - *(f32*)(cam + 0x6C);
    f32 dz = *(f32*)(arg1 + 0x8) - lbl_805FCEBC;
    f32 c = cosf(lbl_805FCEE0);
    f32 s = sinf(lbl_805FCEE0);
    f32 ns = -s;
    f32 dxc = dx * c;
    f32 dys = dy * ns;
    f32 A = lbl_805FCED0 + (dy * c + dx * s);   // y component before halving
    f32 B = lbl_805FCED0 + (dxc + dys);          // x component before halving
    f32 pt[3];
    pt[0] = B * lbl_805FCEE4;
    pt[1] = A * lbl_805FCEE4;
    pt[2] = dz * lbl_805FCEE4;
    ScrubImage_MarkStroke(arg0, (f32*)(arg0 + 0x804), pt);
    *(f32*)(arg0 + 0x804) = pt[0];
    *(f32*)(arg0 + 0x808) = pt[1];
    *(f32*)(arg0 + 0x80C) = pt[2];
    f32 ratio = *(f32*)(arg0 + 0x81C) / *(f32*)(arg0 + 0x818);
    *(s32*)(arg0 + 0x814) = (ratio > lbl_80347670[*(s32*)(arg0 + 0x820)]) ? 1 : 0;
}

// 0x80037058
// Steps along the segment from `from` to `to` in units of half the object's radius (table
// lbl_80347684, indexed by obj + 0x820), calling ScrubImage_MarkCircle on each sample point, far end first.
// Does nothing unless to.x > obj.x.
void ScrubImage_MarkStroke(u8* obj, f32* to, f32* from) {
    ScrubImage_MarkCircle(obj, from);
    if (to[0] > *(f32*)(obj + 0x0)) {
        f32 dx = to[0] - from[0];
        f32 dy = to[1] - from[1];
        f32 dz = to[2] - from[2];
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = 0.0f;
        if (!(len2 <= 0.0f)) len = sqrtf(len2);   // original: frsqrte with two Newton steps
        s32 n = (s32)(len / (lbl_805FCEF8 * lbl_80347684[*(s32*)(obj + 0x820)]));
        for (; n >= 0; n--) {
            f32 p[3];
            if (len2 == 0.0f) {
                p[0] = 0.0f;
                p[1] = 0.0f;
                p[2] = 0.0f;
            } else {
                f32 inv = 1.0f / sqrtf(len2);
                p[0] = dx * inv;
                p[1] = dy * inv;
                p[2] = dz * inv;
            }
            p[0] = (f32)n * p[0];
            p[1] = (f32)n * p[1];
            p[2] = (f32)n * p[2];
            p[0] = p[0] + to[0];
            p[1] = p[1] + to[1];
            p[2] = p[2] + to[2];
            ScrubImage_MarkCircle(obj, p);
        }
    }
}

// 0x80037324
// Constructor of a variant-selecting controller object (hash 0x8F13FF01): picks a variant index
// (from gLab+0x64, or from the state at gSaveSystem+0x108, random for -1/43), sets the matching
// global hash lbl_805FAF9C, and finishes via ScrubChallenge_BuildImageList.
u8* ScrubChallenge_Construct(u8* p) {
    Challenge_Init(p, 9, 0x8F13FF01);
    *(void**)(p + 4) = gTracingChallengeVtable;
    ScreenspacePositionDetector_Construct(p + 0x90, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x14C) = 0;
    *(s32*)(p + 0x150) = 0;
    *(s32*)(p + 0x154) = 0;
    *(s32*)(p + 0x158) = 0;
    *(s32*)(p + 0x15C) = 0;
    *(s32*)(p + 0x160) = 0;
    *(s32*)(p + 0x16C) = 0;
    *(f32*)(p + 0x170) = -1000.0f;
    *(s32*)(p + 0x9A4) = 1;
    *(s32*)(p + 0x9A8) = -1;
    *(f32*)(p + 0x9AC) = 0.0f;
    *(s32*)(p + 0x9B0) = 0;
    *(s32*)(p + 0xA44) = 0;
    *(s32*)(p + 0xA48) = 0;
    *(s32*)(p + 0xA54) = 0;
    *(s32*)(p + 0xA58) = 0;
    *(s32*)(p + 0xA5C) = -1;
    *(s32*)(p + 0xA60) = -1;
    *(s32*)(p + 0xA64) = 0;
    *(f32*)(p + 0xA68) = 0.0f;
    *(f32*)(p + 0xA6C) = 0.0f;
    *(f32*)(p + 0xA70) = 0.0f;
    *(f32*)(p + 0xA74) = 0.0f;
    gChallengeMusicHash = 0x6E59E316;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x90);
    fn_80075264(p, 0x3DA);
    *(s32*)(p + 8) = 0x101C;
    *(s32*)(p + 0xC) = 0x101D;
    *(u32*)(p + 0x30) = 0x8BE1ED07u;
    *(u32*)(p + 0x34) = 0x12E8BCBDu;
    *(s32*)(p + 0x9A8) = *(s32*)((u8*)gLab + 0x64);
    if (*(s32*)(p + 0x9A8) == -1) {
        *(s32*)(p + 0x9A8) = -1;
    }
    if (*(s32*)(p + 0x9A8) == -1) {
        s32 v;
        switch (*(s32*)(gSaveSystem + 0x108)) {
        case -1:
        case 0x2B:
            v = (s32)(RandomU32() % 5);
            break;
        case 5:
            v = 2;
            break;
        case 1:
            v = 1;
            break;
        default:
            v = 0;
            break;
        }
        *(s32*)(p + 0x9A8) = v;
    }
    s32 idx = *(s32*)(p + 0x9A8);
    if (idx == 1) {
        lbl_805FAF9C = 0x7A27B25C;
    } else if (idx > 1 && idx < 5) {
        lbl_805FAF9C = 0x7ED50A98;
    } else {
        lbl_805FAF9C = 0x782022D6;
    }
    idx = *(s32*)(p + 0x9A8);
    *(s32*)(p + 0x164) = idx;
    *(s32*)(p + 0x168) = lbl_80347620[idx];
    ScrubChallenge_BuildImageList(p);  // r4/r5 unused in callee
    return p;
}

// 0x8003755C
// Deleting destructor for the variant that also clears the global lab's +0x64 field.
u8 * ScrubChallenge_Delete(u8 * p, s32 del) {
    if (p != NULL) {
        *(void**)(p + 0x4) = gTracingChallengeVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x90);
        if (gLab != NULL) {
            *(s32*)((u8*)gLab + 0x64) = -1;
        }
        ScreenspacePositionDetector_Delete(p + 0x90, -1);
        Challenge_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800375F0
// Refresh of the HUD element set: when the refresh flag at +0x9A4 is set, re-finds the UI
// elements in the current screen set, updates the stored peak values and the "n/m" text,
// sets the scale/position of the marker element and clears the flag.
void ScrubChallenge_Start(u8* a) {
    u8* obj;
    u8* el;
    char buf[16];

    if (*(s32*)(a + 0x9A4) != 0) {
        ScrubChallenge_PickImage(a);
        obj = *(u8**)(a + 0x980);
        (*(VFnI*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 2);

        el = (u8*)ScreenSetsCurrent(gScreenSets);
        gCursorElementHash = 0x8F972075u;
        if (el != NULL) {
            u8* set = el;
            *(void**)(a + 0x154) = ScreenSetFindElement(set, 0x0C0A089Au);
            *(void**)(a + 0x158) = ScreenSetFindElement(set, 0x8F972075u);
            *(void**)(a + 0x15C) = UIAnim_FindByName(set, 0xAF06E673u);
            *(void**)(a + 0x160) = UIAnim_FindByName(set, 0xDFA821B1u);
            *(void**)(a + 0x150) = ScreenSetFindElement(set, 0x728D86D2u);
            *(void**)(a + 0xA44) = ScreenSetFindElement(set, 0x79E9F640u);
            *(void**)(a + 0xA48) = ScreenSetFindElement(set, 0xB66AE04Eu);
            *(void**)(a + 0xA4C) = UIAnim_FindByName(set, 0xBC12E349u);
            *(void**)(a + 0xA50) = UIAnim_FindByName(set, 0x9437A55Au);

            el = (u8*)ScreenSetFindElement(set, 0x5A8E07B5u);
            *(void**)(a + 0xA64) = el;
            if (el != NULL) {
                if (*(f32*)(a + 0xA6C) == lbl_805FCEBC && *(f32*)(a + 0xA70) == lbl_805FCEBC &&
                    *(f32*)(a + 0xA74) == lbl_805FCEBC) {
                    *(f32*)(a + 0xA6C) = *(f32*)(el + 0x68);
                    *(f32*)(a + 0xA70) = *(f32*)(el + 0x6C);
                    *(f32*)(a + 0xA74) = *(f32*)(el + 0x70);
                    *(f32*)(a + 0xA68) = *(f32*)(el + 0x74);
                }
                obj = *(u8**)(a + 0xA64);
                *(f32*)(obj + 0x74) = lbl_805FCEBC;
                *(f32*)(obj + 0x68) = lbl_805FCEB8;
                obj = *(u8**)(a + 0xA64);
                (*(VFnIF*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x38, lbl_805FCEBC);
            }
        }

        UIElement_AttachAnimPlayer(*(u8**)(a + 0x980), *(u8**)(a + 0x160), 0xA);

        el = *(u8**)(a + 0x150);
        if (el != NULL) {
            SysSprintf(buf, lbl_805F8498, *(s32*)(a + 0x16C), *(s32*)(a + 0x168));
            UISetText(el, buf, 1);
            (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
        }

        Challenge_StartTimer(a, lbl_803475F8[*(s32*)(a + 0x164)]);
        *(s32*)(a + 0x9A4) = 0;
    }
}

// 0x80037850
// Catch-minigame per-frame update: grab/release input (buttons 1 and 2) with the hand sound,
// hand scale and position tracking, success/fail timers and the exit when the level scrolls out.
void ScrubChallenge_Update(u8* arg0, f32 farg0) {
    CatchMinigame_UpdateBase(arg0, farg0);
    if (*(s32*)(arg0 + 0x14C) != 0 && *(u8**)(arg0 + 0x154) != NULL) {
        UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x154), 1);
        u8* hand = *(u8**)(arg0 + 0x154);
        (*(VFn2*)(*(u8**)(hand + 0x138) + 0x2C))(hand, 2);
    }
    if (*(s32*)(arg0 + 0x14C) != 0) {
        s32 released = 0;
        if (WasButtonReleased(1) != 0 || WasButtonReleased(2) != 0) released = 1;
        s32 holding = (released == 0);
        *(s32*)(arg0 + 0x14C) = holding;
        if (!holding) {
            ReleaseHandle((s32*)(arg0 + 0xA5C));
            EnsureVoiceHandle();
            PlaySound(0x742575F9u, 0, 0, 0, 0, 0);
        }
    }
    if (*(s32*)(arg0 + 0x14C) == 0) {
        s32 pressed = 0;
        if (WasButtonPressed(1) != 0 || WasButtonPressed(2) != 0) pressed = 1;
        *(s32*)(arg0 + 0x14C) = pressed;
        if (pressed != 0) {
            EnsureVoiceHandle();
            PlaySound(0x96DF0B06u, 0, 0, 0, 0, 0);
        }
    }
    if (*(s32*)(arg0 + 0x14C) != 0) {
        *(s32*)(arg0 + 0x9B0) = 1;
        *(f32*)(arg0 + 0x9AC) = lbl_805FCEBC;
        ScrubImage_Update(arg0 + 0x170, arg0, farg0);
        f32 progress = *(f32*)(arg0 + 0x988);
        if (progress > lbl_805FCEBC) {
            f32 ratio = *(f32*)(arg0 + 0x98C) / progress;
            u8* fx = *(u8**)(arg0 + 0xA64);
            *(f32*)(fx + 0x74) = *(f32*)(arg0 + 0xA68) * (ratio / lbl_80347670[*(s32*)(arg0 + 0x164)]);
            f32 px = *(f32*)(arg0 + 0xA6C);
            f32 py = *(f32*)(arg0 + 0xA70);
            f32 pz = *(f32*)(arg0 + 0xA74);
            fx = *(u8**)(arg0 + 0xA64);
            *(f32*)(fx + 0x68) = px;
            *(f32*)(fx + 0x6C) = py;
            *(f32*)(fx + 0x70) = pz;
            fx = *(u8**)(arg0 + 0xA64);
            (*(VFn2*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
        }
        if (*(u8**)(arg0 + 0x154) != NULL) {
            UIImage_SetAlphaHitTest(*(u8**)(arg0 + 0x980), 0);
            u8* hit = *(u8**)(arg0 + 0x980);
            u8* target = *(u8**)(arg0 + 0x158);
            if ((*(VFnHit*)(*(u8**)(hit + 0x138) + 0x38))(hit, 0, *(f32*)(target + 0x68),
                                                            *(f32*)(target + 0x6C)) != 0) {
                *(f32*)(*(u8**)(arg0 + 0x154) + 0x68) = *(f32*)(*(u8**)(arg0 + 0x158) + 0x68);
                *(f32*)(*(u8**)(arg0 + 0x154) + 0x6C) = *(f32*)(*(u8**)(arg0 + 0x158) + 0x6C);
            } else {
                UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x154), 0);
            }
            UIImage_SetAlphaHitTest(*(u8**)(arg0 + 0x980), 1);
            u8* hand = *(u8**)(arg0 + 0x154);
            (*(VFn2*)(*(u8**)(hand + 0x138) + 0x2C))(hand, 0x18);
        }
    } else {
        if (*(s32*)(arg0 + 0x9B0) != 0) {
            *(f32*)(arg0 + 0x9AC) = *(f32*)(arg0 + 0x9AC) + farg0;
        }
        UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x154), 0);
        f32 base = *(f32*)(arg0 + 0x170);
        *(f32*)(arg0 + 0x974) = base;
        *(f32*)(arg0 + 0x978) = base;
        *(f32*)(arg0 + 0x97C) = lbl_805FCEBC;
    }
    if (*(s32*)(arg0 + 0x984) != 0) {
        s32 score = *(s32*)(arg0 + 0x16C);
        *(s32*)(arg0 + 0xA54) = 1;
        *(s32*)(arg0 + 0x16C) = score + 1;
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0xA44), *(u8**)(arg0 + 0xA4C), 0xA);
        u8* el = *(u8**)(arg0 + 0xA44);
        (*(VFn2*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        PlaySound(0xD813918Fu, 0, 0, 0, 0, 0);
        ScrubChallenge_AdvanceImage(arg0);
    }
    s32 failed = 0;
    if (*(s32*)(arg0 + 0x9B0) != 0 && *(f32*)(arg0 + 0x9AC) > lbl_80347634[*(s32*)(arg0 + 0x164)]) {
        failed = 1;
    }
    if (failed == 0) {
        if (*(s32*)(arg0 + 0x998) != 0 && *(f32*)(arg0 + 0x994) > lbl_80347648[*(s32*)(arg0 + 0x990)]) {
            failed = 1;
        }
        if (failed == 0) {
            if (*(s32*)(arg0 + 0x9A0) != 0 &&
                *(f32*)(arg0 + 0x99C) > lbl_8034765C[*(s32*)(arg0 + 0x990)]) {
                failed = 1;
            }
        }
    }
    if (failed != 0) {
        *(s32*)(arg0 + 0xA58) = 1;
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0xA48), *(u8**)(arg0 + 0xA4C), 0xA);
        u8* el = *(u8**)(arg0 + 0xA48);
        (*(VFn2*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        PlaySound(0x1E4A1327u, 0, 0, 0, 0, 0);
        ScrubChallenge_AdvanceImage(arg0);
        ReleaseHandle((s32*)(arg0 + 0xA5C));
        ReleaseHandle((s32*)(arg0 + 0xA60));
    }
    u8* el = *(u8**)(arg0 + 0xA48);
    if (*(s32*)(el + 0x10) == 0) {
        if (*(s32*)(arg0 + 0xA58) != 0) {
            *(s32*)(arg0 + 0xA58) = 0;
            UIElement_AttachAnimPlayer(el, *(u8**)(arg0 + 0xA50), 0xA);
        } else {
            (*(VFn2*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
    el = *(u8**)(arg0 + 0xA44);
    if (*(s32*)(el + 0x10) == 0) {
        if (*(s32*)(arg0 + 0xA54) != 0) {
            *(s32*)(arg0 + 0xA54) = 0;
            UIElement_AttachAnimPlayer(el, *(u8**)(arg0 + 0xA50), 0xA);
        } else {
            (*(VFn2*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
    if (*(f32*)(arg0 + 0x6C) < lbl_805FCEBC) {
        GameFlowSignal(0x117741C3, 0, 0);
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        ReleaseHandle((s32*)(arg0 + 0xA60));
        ReleaseHandle((s32*)(arg0 + 0xA5C));
        if (*(s32*)(arg0 + 0x14C) != 0) {
            EnsureVoiceHandle();
            PlaySound(0x742575F9u, 0, 0, 0, 0, 0);
        }
        UIParticleEffect_Restart(*(u8**)(arg0 + 0x154), 0);
        u8* hand = *(u8**)(arg0 + 0x154);
        (*(VFn2*)(*(u8**)(hand + 0x138) + 0x30))(hand, 2);
    }
}

// 0x80037EA0
// Clears the "AnimatedBackground" element if it is in the current screen set, zeroes +0x14C, and sends
// mode 2 to the object at +0x154.
void ScrubChallenge_ClearBackground(u8* p) {
    u32 hash = StringHash("AnimatedBackground");
    void* el = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), hash);
    if (el != NULL) UISlideshow_SetPaused((u8*)el);
    u8* obj = *(u8**)(p + 0x154);
    *(s32*)(p + 0x14C) = 0;
    SetObjMode2(obj);
}

// 0x80037F28
// Stops the AnimatedBackground element and tells the object at +0x154 to change to mode 2, then to mode 0.
void ScrubChallenge_StopBackground(u8* arg0) {
    void* sets = gScreenSets;
    u32 hash = StringHash("AnimatedBackground");
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(sets), hash);
    if (el != NULL) {
        UISlideshow_Unpause(el);
    }
    u8* obj = *(u8**)(arg0 + 0x154);
    (*(VFnVoidS32*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 2);
    UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x154), 0);
}

// 0x80037FB4
// Sets up the selection list for a mode: mode 4/2 get one fixed entry, modes 0/1/3 get a count
// clamped from a per-character table, then mode 3 additionally calls ScrubChallenge_RemoveImageEntry for table entries
// that fit the count.
void ScrubChallenge_BuildImageList(u8* p) {
    s32 mode = *(s32*)(p + 0x9A8);
    *(s32*)(p + 0xA40) = -1;
    if (mode == 4) {
        *(s32*)(p + 0x9B4) = 9;
        *(s32*)(p + 0x9F0) = 8;
        *(u8*)(p + 0xA2C) = 0;
        *(s32*)(p + 0xA3C) = 1;
        return;
    }
    if (mode == 2) {
        *(s32*)(p + 0x9B4) = 0;
        *(s32*)(p + 0x9F0) = 0;
        *(u8*)(p + 0xA2C) = 0;
        *(s32*)(p + 0xA3C) = 1;
        return;
    }
    s32 n = lbl_8034760C[*(s32*)(p + 0x164)];
    s32 maxN;
    switch (mode) {
    case 0: maxN = 0xC; break;
    case 1: maxN = 4; break;
    case 3: maxN = 0xA; break;
    default: maxN = -1; break;
    }
    s32 count;
    if (maxN < 0) {
        count = 0;
    } else if (n < 0) {
        count = 0;
    } else {
        count = (n > maxN) ? maxN : n;
    }
    *(s32*)(p + 0xA3C) = count;
    for (s32 i = 0; i < *(s32*)(p + 0xA3C); i++) {
        *(s32*)(p + 0x9B4 + i * 4) = i;
        *(s32*)(p + 0x9F0 + i * 4) = i;
        *(u8*)(p + 0xA2C + i) = 0;
    }
    count = *(s32*)(p + 0xA3C);
    if (*(s32*)(p + 0x9A8) == 3) {
        for (s32 k = 0; k < 3; k++) {
            s32 v = lbl_80347698[k];
            if (v < count) ScrubChallenge_RemoveImageEntry(p, v, v);  // mr r5, r4
        }
    }
}

// Removes the entry matching (arg1, arg2) from the array at +0x9B4 / +0x9F0 (count at +0xA3C),
// shifting the rest down. Returns 1 when an entry was removed, 0 otherwise.
// 0x800381B8
s32 ScrubChallenge_RemoveImageEntry(u8* arg0, s32 arg1, s32 arg2) {
    s32 count = *(s32*)(arg0 + 0xA3C);
    s32 i;
    for (i = 0; i < count; i++) {
        if (arg1 == *(s32*)(arg0 + i * 4 + 0x9B4) && arg2 == *(s32*)(arg0 + i * 4 + 0x9F0)) {
            s32 j = i;
            while (j < *(s32*)(arg0 + 0xA3C) - 1) {
                *(s32*)(arg0 + j * 4 + 0x9B4) = *(s32*)(arg0 + j * 4 + 0x9B8);
                *(s32*)(arg0 + j * 4 + 0x9F0) = *(s32*)(arg0 + j * 4 + 0x9F4);
                *(u8*)(arg0 + j + 0xA2C) = *(u8*)(arg0 + j + 0xA2D);
                j += 1;
            }
            *(s32*)(arg0 + 0xA3C) = *(s32*)(arg0 + 0xA3C) - 1;
            return 1;
        }
    }
    return 0;
}

// 0x80038248
// Picks one free slot (flag byte at +0xA2C) at random, avoiding the last pick, resets the
// flags when none is free, and initialises the picked entry via ScrubImage_Init.
// NOTE: ScrubImage_Init argument types are guessed from the lwz loads.
void ScrubChallenge_PickImage(u8* arg0) {
    s32 freeCount = 0;
    s32 total = *(s32*)(arg0 + 0xA3C);
    for (s32 i = 0; i < total; i++) {
        if (*(u8*)(arg0 + 0xA2C + i) == 0) {
            freeCount += 1;
        }
    }
    if (freeCount == 0) {
        for (s32 i = 0; i < *(s32*)(arg0 + 0xA3C); i++) {
            *(u8*)(arg0 + 0xA2C + i) = 0;
        }
        freeCount = *(s32*)(arg0 + 0xA3C);
    }
    s32 cand = freeCount;
    s32 pick = (s32)(RandomU32() % (u32)cand);
    if (cand == *(s32*)(arg0 + 0xA3C) && cand != 1 && *(s32*)(arg0 + 0xA40) == pick) {
        s32 t = pick + cand - 1;
        if (RandomU32() & 1) {
            t = pick + 1;
        }
        pick = t % cand;
    }
    s32 n = *(s32*)(arg0 + 0xA3C);
    for (s32 i = 0; i < n; i++) {
        if (*(u8*)(arg0 + 0xA2C + i) == 0) {
            if (pick == 0) {
                ScrubImage_Init(arg0 + 0x170, *(s32*)(arg0 + 0x164),
                            *(s32*)(arg0 + i * 4 + 0x9B4), *(s32*)(arg0 + i * 4 + 0x9F0));
                *(u8*)(arg0 + 0xA2C + i) = 1;
                *(s32*)(arg0 + 0xA40) = i;
                return;
            }
            pick -= 1;
        }
    }
}

// 0x800383A0
// Resets the battle-screen state and starts the matching sound or the UI text update.
void ScrubChallenge_AdvanceImage(u8* p) {
    *(s32*)(p + 0x9B0) = 0;
    *(f32*)(p + 0x9AC) = lbl_805FCEBC;
    *(s32*)(p + 0x14C) = 0;
    u8* obj = *(u8**)(p + 0xA64);
    *(f32*)(obj + 0x74) = lbl_805FCEBC;
    ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x1A);

    u8* o154 = *(u8**)(p + 0x154);
    UIParticleEffect_Restart(o154, 0);
    o154 = *(u8**)(p + 0x154);
    ((FnObjS32)(*(void**)(*(u8**)(o154 + 0x138) + 0x30)))(o154, 2);

    UIElement_AttachAnimPlayer(*(u8**)(p + 0x980), *(u8**)(p + 0x15C), 10);
    if (*(s32*)(p + 0x16C) == *(s32*)(p + 0x168)) {
        GameFlowSignal((s32)0xC608C842, 0, 0);
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        if (*(s32*)(p + 0xA60) != -1) {
            SoundVoiceHandle_Release(*(s32*)(p + 0xA60));
            *(s32*)(p + 0xA60) = -1;
        }
        if (*(s32*)(p + 0xA5C) != -1) {
            SoundVoiceHandle_Release(*(s32*)(p + 0xA5C));
            *(s32*)(p + 0xA5C) = -1;
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x742575F9, 0, 0, 0, 0, 0);
    } else {
        ScrubChallenge_PickImage(p);
        u8* o980 = *(u8**)(p + 0x980);
        ((FnObjS32)(*(void**)(*(u8**)(o980 + 0x138) + 0x2C)))(o980, 2);
        UIElement_AttachAnimPlayer(*(u8**)(p + 0x980), *(u8**)(p + 0x160), 10);
    }

    if (*(u8**)(p + 0x150) != NULL) {
        char buf[0x20];
        SysSprintf(buf, lbl_805F8498, *(s32*)(p + 0x16C), *(s32*)(p + 0x168));
        UISetText(*(void**)(p + 0x150), buf, 1);
        u8* o150 = *(u8**)(p + 0x150);
        ((FnObjS32)(*(void**)(*(u8**)(o150 + 0x138) + 0x2C)))(o150, 0x18);
    }
}
}

extern "C" {
extern f32 lbl_803C4DE8[4];
}

extern "C" {
// 0x80038558
// Sets the vector at lbl_803C4DE8 to (c0, c1, c0).
void fn_80038558(void) {
    lbl_803C4DE8[0] = lbl_805FCEBC;
    lbl_803C4DE8[1] = lbl_805FCEC0;
    lbl_803C4DE8[2] = lbl_805FCEBC;
}
}
