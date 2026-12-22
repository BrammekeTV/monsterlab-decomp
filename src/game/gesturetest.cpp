#include "types.h"
#include "engine/math.h"
#include "game/part.h"
#include <math.h>
#include <string.h>
#include <stdint.h>
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
int   SysSprintf(char* buf, const char* fmt, ...);                 // 0x80142EF8

void  ExperimentBase_Delete(u8* p, s32 a);                                   // 0x8006FAF4

u8*   MotionRecognizers_GetList(void);                                           // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                                 // 0x801B3378

void  operator_delete(void* p);                                    // 0x801D426C

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                 // 0x801F6238

u8*   MultidirectionalSpikeRecognizer_Delete(u8* p, s32 del);                                 // 0x801F858C

u8*   PlanarTiltDetector_Delete(u8* p, s32 del);                                 // 0x801F69B8

u8*   TiltDetector_Delete(u8* p, s32 del);                                 // 0x801F71E8

u8*   ThrowRecognizer_Delete(u8* p, s32 del);                                 // 0x801F7920

u8*   AxialDirectionSpikeRecognizer_Delete(u8* p, s32 del);                                 // 0x801F81E0

u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                                 // 0x801F94EC

u8*   SpikeRecognizer_Delete(u8* p, s32 del);                                 // 0x801F9598

u8*   ShakeRecognizer_Delete(u8* p, s32 del);                                 // 0x801F9C78

u8*   CyclicRotationRecognizer_Delete(u8* p, s32 del);                                 // 0x801FA048

u8*   DirectionalMotionRecognizer_Delete(u8* p, s32 del);                                 // 0x801FA8C8

u8*   DrumMotionRecognizer_Delete(u8* p, s32 del);                                 // 0x801FAB3C

void  GestureTest_SetOrthogonalDir(u8* p, f32* v);                                  // 0x801F6B78

void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);                         // 0x801F916C

extern u8  gEmptyExperimentVtable[];          // 0x8035FB30 (vtable)

extern f32 lbl_805FE5B8;            // 0x805FE5B8 (0.0)

extern f32 lbl_805FE5DC;            // 0x805FE5DC

extern f32 lbl_805FE5E0;            // 0x805FE5E0

extern f32 lbl_805FE5F4;            // 0x805FE5F4

void MultidirectionalSpikeRecognizer_SetTimeSpan(u8* p, f32 v);                             // 0x801F9164

void PtrListAddUnique(u8* p, u8* q);                             // 0x801B3310

typedef void (*VCallVec)(u8*, f32*);

u8*   ExperimentBase_Construct(u8* self, s32 n);                                         // 0x8006FA74 (base ctor, returns self)

u8*   ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                                      // 0x801F61AC

u8*   PlanarTiltDetector_Construct(u8* arg0, s32 arg1);                                      // 0x801F6848

void* TiltDetector_Construct(u8* p, s32 a);                                            // 0x801F70AC

u8*   ThrowRecognizer_Construct(u8* p, s32 a4);                                           // 0x801F7800

u8*   AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                           // 0x801F8110

void  MultidirectionalSpikeRecognizer_Construct(u8* p, s32 a4);                                           // 0x801F8238

void  DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                                            // 0x801F94B0

u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                           // 0x801F9544

u8*   ShakeRecognizer_Construct(u8* p, s32 a4);                                           // 0x801F9C2C

u8*   CyclicRotationRecognizer_Construct(u8* p, s32 a);                                            // 0x801F9D3C

u8*   DirectionalMotionRecognizer_Construct(u8* p, s32 a4);                                           // 0x801FA884

void  DrumMotionRecognizer_Construct(u8* p, s32 a);                                            // 0x801FAAE0
}

extern u8 gGestureSpikeNames[];   // 0x8035F898 (spike names "Multi Dir Spike", "Axial Dir Spike", ...; 0x10 apart)

extern u8 gScriptCtx[];   // 0x803C4298 (level info block, +0x38 passed to the sub-object constructors)

typedef void (*FnVec)(u8* self, f32* v);

extern "C" {
BOOL  PadButtonPressedEdge(s32 button);                              // 0x80147554

void  ScreenText_Queue(char* text, s32 x, s32 y, s32 a, s32 b, s32 c, f32 d, f32 e);  // 0x80121508 (draws a text line)

s32   Viewport_GetWidth(void);                                        // 0x80156A80 (screen width)

extern s32 gScreenHeight;      // 0x805F938C

extern s32 gScreenWidth;       // 0x805F9388

extern "C" u8  sSirHeader[];     // 0x803C2A20 (+0x820: flag byte)

extern const char lbl_805F8CB0[];   // 0x805F8CB0 ("%s")
}

extern "C" void ExperimentBase_Reset(u8*);

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" {
void GestureTest_PickOrthogonalDir(u8* arg0);  // 0x800D28B8

void GestureTest_Init(u8* p);  // 0x800D0DC0

void GestureTest_Unregister(u8* arg0);  // 0x800D14F0

void GestureTest_DrawOverlay(u8* arg0, f32 dt);  // 0x800D1D3C

void GestureTest_FormatRecognizer(u8* arg0, u8* arg1, f32 farg0);  // 0x800D2B1C

const char* GestureTest_DirectionName(u8* p, f32* v);  // 0x800D2D38

// Dot of the vectors in ring-buffer slots (+0x180, +0x184) of 12-byte vectors at +0x188 is
// close to zero.
static inline u8* RingSlotZeroDot(u8* arg0) {
    s32 i = *(s32*)(arg0 + 0x180) + 1;
    *(s32*)(arg0 + 0x180) = i;
    if (i >= 6) {
        *(s32*)(arg0 + 0x180) = 0;
    }
    u8* a = arg0 + *(s32*)(arg0 + 0x180) * 0xC;
    u8* b = arg0 + *(s32*)(arg0 + 0x184) * 0xC;
    f32 d = (*(f32*)(b + 0x188) * *(f32*)(a + 0x188)) + (*(f32*)(b + 0x18C) * *(f32*)(a + 0x18C));
    d = (*(f32*)(b + 0x190) * *(f32*)(a + 0x190)) + d;
    if (d > lbl_805FE5DC && d < lbl_805FE5E0) {
        return a;
    }
    return NULL;
}
}

// True when the three floats equal the normalized axis vector.
static bool DirIs(const f32* d, f32 x, f32 y, f32 z) {
    Vec3 n = Vec3Normalized(Vec3{ x, y, z });
    return d[0] == n.x && d[1] == n.y && d[2] == n.z;
}

extern "C" {
// Slot ring (6 vectors of 12 bytes at +0x188): true when the vector in slot [+0x180] is
// near-orthogonal (dot within +-0.0001) to the vector in slot [+0x184].
static bool RingSlotsOrtho(u8* p) {
    u8* a = p + *(s32*)(p + 0x180) * 0xC;
    u8* b = p + *(s32*)(p + 0x184) * 0xC;
    f32 d = (*(f32*)(b + 0x188) * *(f32*)(a + 0x188)) + (*(f32*)(b + 0x18C) * *(f32*)(a + 0x18C));
    d = (*(f32*)(b + 0x190) * *(f32*)(a + 0x190)) + d;
    return d > -0.0001f && d < 0.0001f;
}

// Advances the slot index [+0x180] (wrapping at 6) up to three times until the slots are
// near-orthogonal, then feeds that slot's vector to the members at +0x150C and +0x2908; when none
// qualifies, falls back to GestureTest_PickOrthogonalDir.
static void RingAdvanceAndFeed(u8* p) {
    s32 n;
    for (n = 0; n < 3; n++) {
        s32 i = *(s32*)(p + 0x180) + 1;
        *(s32*)(p + 0x180) = i;
        if (i >= 6) *(s32*)(p + 0x180) = 0;
        if (RingSlotsOrtho(p)) {
            u8* slot = p + *(s32*)(p + 0x180) * 0xC;
            f32 v[3];
            v[0] = *(f32*)(slot + 0x188);
            v[1] = *(f32*)(slot + 0x18C);
            v[2] = *(f32*)(slot + 0x190);
            GestureTest_SetOrthogonalDir(p + 0x150C, v);
            GestureTest_SetOrthogonalDir(p + 0x2908, v);
            return;
        }
    }
    GestureTest_PickOrthogonalDir(p);
}
}

// Normalizes (x, y, z) into out; a zero-length vector gives (0, 0, 0).
static void Normalize3(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = (z * z) + ((x * x) + (y * y));
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

// Cycle-vector helpers of GestureTest_UpdateGame: six vec3 at +0x188, current index +0x180, chosen index +0x184.
static void CycleStep(u8* p, s32 off) {
    s32 i = *(s32*)(p + off) + 1;
    *(s32*)(p + off) = i;
    if (i >= 6) {
        *(s32*)(p + off) = 0;
    }
}

// Dot product of the chosen vector (+0x184) with the current one (+0x180) is near zero.
static BOOL CycleOrthogonal(u8* p) {
    f32* a = (f32*)(p + 0x188 + *(s32*)(p + 0x180) * 0xC);
    f32* b = (f32*)(p + 0x188 + *(s32*)(p + 0x184) * 0xC);
    f32 d = (b[2] * a[2]) + ((b[0] * a[0]) + (b[1] * a[1]));
    return d > lbl_805FE5DC && d < lbl_805FE5E0;
}

// Feeds the current vector to the members at +0x150C and +0x2908.
static void CycleFeed(u8* p) {
    f32 v[3];
    f32* a = (f32*)(p + 0x188 + *(s32*)(p + 0x180) * 0xC);
    v[0] = a[0];
    v[1] = a[1];
    v[2] = a[2];
    GestureTest_SetOrthogonalDir(p + 0x150C, v);
    GestureTest_SetOrthogonalDir(p + 0x2908, v);
}

// Steps the current index up to three times until its vector is near-orthogonal to the chosen
// one and feeds it; falls back to GestureTest_PickOrthogonalDir when none is.
static void CycleFindOrthogonal(u8* p) {
    for (s32 n = 0; n < 3; n++) {
        CycleStep(p, 0x180);
        if (CycleOrthogonal(p)) {
            CycleFeed(p);
            return;
        }
    }
    GestureTest_PickOrthogonalDir(p);
}

extern "C" {
// Debug overlay helpers for GestureTest_DrawOverlay.
static void DbgText(const char* text, s32 x, s32 y, f32 size) {
    ScreenText_Queue((char*)text, x, y, -1, 1, 0, size, 0.0f);
}

// One "recognized / none" line: when the flag byte at flagOff is set and the float at valOff is positive
// it is copied to dstOff; the line shows the yes-text or the no-text.
static void DbgGestureLine(u8* o, s32 flagOff, s32 valOff, s32 dstOff, const char* yes, const char* no,
                           char* buf, s32 x, s32 y) {
    if (*(u8*)(o + flagOff) != 0) {
        f32 v = *(f32*)(o + valOff);
        if (v > 0.0f) *(f32*)(o + dstOff) = v;
    }
    if (*(u8*)(o + flagOff) != 0) {
        SysSprintf(buf, yes);
    } else {
        SysSprintf(buf, no);
    }
    DbgText(buf, x, y, 40.0f);
}
}

extern "C" {
// 0x800D02C0
// Constructor of the spike-pit object: base ctor, vtable, smears the byte at +0x8E over +0x8C/+0x8D and
// every triple in +0x8F..+0x17C, builds 2 x 11 sub-objects (+0x1D0..), six named spike slots (each
// with a zeroed position/direction and its name written by SysSprintf) and the six axis directions
// (+0x188..+0x1C4). Returns the object.
u8* GestureTest_Construct(u8* self) {
    ExperimentBase_Construct(self, 2);

    u8 b = *(u8*)(self + 0x8E);
    *(u8**)(self + 0x4) = gEmptyExperimentVtable;
    *(u8*)(self + 0x8D) = b;
    *(u8*)(self + 0x8C) = b;

    // Every triple takes the value of its last byte (the original unrolls this by 8).
    u8* end = self + 0x17C;
    for (u8* q = self + 0x8F; q < end; q += 3) {
        u8 v = q[2];
        q[1] = v;
        q[0] = v;
    }

    *(s32*)(self + 0x180) = -1;
    *(s32*)(self + 0x184) = -1;

    s32 info = *(s32*)(gScriptCtx + 0x38);
    CyclicRotationRecognizer_Construct(self + 0x1D0, info);
    DirectionalMotionRecognizer_Construct(self + 0x2D0, info);
    DrumMotionRecognizer_Construct(self + 0x384, info);
    MultidirectionalSpikeRecognizer_Construct(self + 0x444, info);
    AxialDirectionSpikeRecognizer_Construct(self + 0x8C8, info);
    DirectionalSpikeRecognizer_Construct(self + 0xD4C, info);
    ThrowRecognizer_Construct(self + 0x11D0, info);
    SpikeRecognizer_Construct(self + 0x12F4, info);
    ShakeRecognizer_Construct(self + 0x13A8, info);
    TiltDetector_Construct(self + 0x1464, info);
    PlanarTiltDetector_Construct(self + 0x150C, info);
    CyclicRotationRecognizer_Construct(self + 0x15CC, info);
    DirectionalMotionRecognizer_Construct(self + 0x16CC, info);
    DrumMotionRecognizer_Construct(self + 0x1780, info);
    MultidirectionalSpikeRecognizer_Construct(self + 0x1840, info);
    AxialDirectionSpikeRecognizer_Construct(self + 0x1CC4, info);
    DirectionalSpikeRecognizer_Construct(self + 0x2148, info);
    ThrowRecognizer_Construct(self + 0x25CC, info);
    SpikeRecognizer_Construct(self + 0x26F0, info);
    ShakeRecognizer_Construct(self + 0x27A4, info);
    TiltDetector_Construct(self + 0x2860, info);
    PlanarTiltDetector_Construct(self + 0x2908, info);
    ScreenspacePositionDetector_Construct(self + 0x29C8, info);

    // Six spike slots: a name string at the slot start (written by SysSprintf), five zeroed floats at
    // +0x200 and a zeroed int at +0x214; the three names repeat (offsets 0, 0x10, 0x20 in gGestureSpikeNames).
    static const s32 kSlotBase[6] = {0x2B84, 0x2E9C, 0x31B4, 0x34CC, 0x37E4, 0x3AFC};
    static const s32 kNameOff[6] = {0x0, 0x10, 0x20, 0x0, 0x10, 0x20};
    for (s32 i = 0; i < 6; i++) {
        u8* slot = self + kSlotBase[i];
        *(s32*)(slot + 0x214) = 0;
        *(f32*)(slot + 0x200) = 0.0f;
        *(f32*)(slot + 0x204) = 0.0f;
        *(f32*)(slot + 0x208) = 0.0f;
        *(f32*)(slot + 0x20C) = 0.0f;
        *(f32*)(slot + 0x210) = 0.0f;
        SysSprintf((char*)slot, (const char*)(gGestureSpikeNames + kNameOff[i]));
    }

    // The six axis directions: -Y, +Y, +X, -X, -Z, +Z (normalized).
    static const f32 kAxes[6][3] = {
        {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f},
        {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 1.0f},
    };
    static const s32 kAxisOff[6] = {0x188, 0x194, 0x1A0, 0x1AC, 0x1B8, 0x1C4};
    for (s32 i = 0; i < 6; i++) {
        f32 n[3];
        Normalize3(n, kAxes[i][0], kAxes[i][1], kAxes[i][2]);
        *(f32*)(self + kAxisOff[i] + 0) = n[0];
        *(f32*)(self + kAxisOff[i] + 4) = n[1];
        *(f32*)(self + kAxisOff[i] + 8) = n[2];
    }

    GestureTest_Init(self);
    return self;
}

// 0x800D0C40
// Deleting destructor: sets vtable, unregisters (GestureTest_Unregister), destroys the 23 embedded members
// back to front, runs the base cleanup, frees if del > 0.
u8* GestureTest_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(u8**)(arg0 + 0x4) = gEmptyExperimentVtable;
        GestureTest_Unregister(arg0);
        ScreenspacePositionDetector_Delete(arg0 + 0x29C8, -1);
        PlanarTiltDetector_Delete(arg0 + 0x2908, -1);
        TiltDetector_Delete(arg0 + 0x2860, -1);
        ShakeRecognizer_Delete(arg0 + 0x27A4, -1);
        SpikeRecognizer_Delete(arg0 + 0x26F0, -1);
        ThrowRecognizer_Delete(arg0 + 0x25CC, -1);
        DirectionalSpikeRecognizer_Delete(arg0 + 0x2148, -1);
        AxialDirectionSpikeRecognizer_Delete(arg0 + 0x1CC4, -1);
        MultidirectionalSpikeRecognizer_Delete(arg0 + 0x1840, -1);
        DrumMotionRecognizer_Delete(arg0 + 0x1780, -1);
        DirectionalMotionRecognizer_Delete(arg0 + 0x16CC, -1);
        CyclicRotationRecognizer_Delete(arg0 + 0x15CC, -1);
        PlanarTiltDetector_Delete(arg0 + 0x150C, -1);
        TiltDetector_Delete(arg0 + 0x1464, -1);
        ShakeRecognizer_Delete(arg0 + 0x13A8, -1);
        SpikeRecognizer_Delete(arg0 + 0x12F4, -1);
        ThrowRecognizer_Delete(arg0 + 0x11D0, -1);
        DirectionalSpikeRecognizer_Delete(arg0 + 0xD4C, -1);
        AxialDirectionSpikeRecognizer_Delete(arg0 + 0x8C8, -1);
        MultidirectionalSpikeRecognizer_Delete(arg0 + 0x444, -1);
        DrumMotionRecognizer_Delete(arg0 + 0x384, -1);
        DirectionalMotionRecognizer_Delete(arg0 + 0x2D0, -1);
        CyclicRotationRecognizer_Delete(arg0 + 0x1D0, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800D0DC0
// Resets the member records (flags to 1/0), steps the current-direction index
// [+0x184], finds a new orthogonal slot for the +0x180 index, broadcasts the current direction to
// the members at +0x1464/+0x150C/+0x2860/+0x2908 and re-registers all 23 members in the list.
void GestureTest_Init(u8* p) {
    f32 v[3];
    u8* cur;

    *(s32*)(p + 0x268) = 1;
    *(s32*)(p + 0x368) = 1;
    *(s32*)(p + 0x41C) = 1;
    *(s32*)(p + 0x4DC) = 1;
    *(s32*)(p + 0x960) = 1;
    *(s32*)(p + 0xDE4) = 1;
    *(s32*)(p + 0x1268) = 1;
    *(s32*)(p + 0x138C) = 1;
    *(s32*)(p + 0x1440) = 1;
    *(s32*)(p + 0x1500) = 1;
    *(s32*)(p + 0x15A8) = 1;
    *(s32*)(p + 0x1664) = 0;
    *(s32*)(p + 0x1764) = 0;
    *(s32*)(p + 0x1818) = 0;
    *(s32*)(p + 0x18D8) = 0;
    *(s32*)(p + 0x1D5C) = 0;
    MultidirectionalSpikeRecognizer_SetTimeSpan(p + 0x1CC4, 0.25f);
    s32 idx = *(s32*)(p + 0x184) + 1;
    *(s32*)(p + 0x21E0) = 0;
    *(s32*)(p + 0x2664) = 0;
    *(s32*)(p + 0x2788) = 0;
    *(s32*)(p + 0x283C) = 0;
    *(s32*)(p + 0x28FC) = 0;
    *(s32*)(p + 0x29A4) = 0;
    *(s32*)(p + 0x184) = idx;
    if (idx >= 6) *(s32*)(p + 0x184) = 0;

    if (!RingSlotsOrtho(p)) RingAdvanceAndFeed(p);

    cur = p + *(s32*)(p + 0x184) * 0xC;
    v[0] = *(f32*)(cur + 0x188);
    v[1] = *(f32*)(cur + 0x18C);
    v[2] = *(f32*)(cur + 0x190);
    (*(VCallVec*)(*(u8**)(p + 0x1464) + 0x10))(p + 0x1464, v);
    (*(VCallVec*)(*(u8**)(p + 0x150C) + 0x10))(p + 0x150C, v);
    (*(VCallVec*)(*(u8**)(p + 0x2860) + 0x10))(p + 0x2860, v);
    (*(VCallVec*)(*(u8**)(p + 0x2908) + 0x10))(p + 0x2908, v);

    RingAdvanceAndFeed(p);

    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1D0);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x2D0);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x384);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x444);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x8C8);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0xD4C);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x11D0);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x12F4);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x13A8);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1464);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x150C);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x15CC);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x16CC);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1780);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1840);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1CC4);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x2148);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x25CC);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x26F0);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x27A4);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x2860);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x2908);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x29C8);
}

// 0x800D14F0
// Removes the 23 embedded members from the global list (MotionRecognizers_GetList) in ascending offset order.
void GestureTest_Unregister(u8* arg0) {
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1D0);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x2D0);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x384);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x444);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x8C8);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0xD4C);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x11D0);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x12F4);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x13A8);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1464);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x150C);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x15CC);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x16CC);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1780);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1840);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1CC4);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x2148);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x25CC);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x26F0);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x27A4);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x2860);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x2908);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x29C8);
}
}

// 0x800D162C
extern "C" void GestureTest_Reset(u8* a3) {
    ExperimentBase_Reset(a3);
}

// 0x800D1630
extern "C" void GestureTest_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

extern "C" {
// 0x800D163C
// Debug/menu input: buttons 4 and 5 fire two game-flow signals; button 6 steps the chosen index
// (+0x184) and button 7 the current index (+0x180) through the six vec3 at +0x188 until a
// near-orthogonal pair is found and feeds it to +0x150C and +0x2908 (button 6 then sends the
// chosen vector to the four members +0x1464/+0x150C/+0x2860/+0x2908 through vtable +0x10).
// Always ends with GestureTest_DrawOverlay(dt).
void GestureTest_UpdateGame(u8* arg0, f32 dt) {
    if (PadButtonPressedEdge(4)) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
    } else if (PadButtonPressedEdge(5)) {
        GameFlowSignal((s32)0x117741C3u, 0, 0);
    } else if (PadButtonPressedEdge(6)) {
        CycleStep(arg0, 0x184);
        if (!CycleOrthogonal(arg0)) {
            CycleFindOrthogonal(arg0);
        }
        f32 v[3];
        f32* sel = (f32*)(arg0 + 0x188 + *(s32*)(arg0 + 0x184) * 0xC);
        v[0] = sel[0];
        v[1] = sel[1];
        v[2] = sel[2];
        (*(FnVec*)(*(u8**)(arg0 + 0x1464) + 0x10))(arg0 + 0x1464, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x150C) + 0x10))(arg0 + 0x150C, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x2860) + 0x10))(arg0 + 0x2860, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x2908) + 0x10))(arg0 + 0x2908, v);
    } else if (PadButtonPressedEdge(7)) {
        CycleFindOrthogonal(arg0);
    }
    GestureTest_DrawOverlay(arg0, dt);
}
}

// 0x800D1C80
extern "C" void GestureTest_BeginSuccess(u8* a3) { *(f32*)(a3 + 0x17C) = lbl_805FE5B8; }

// The same code at a second address.
// 0x800D1CC4
extern "C" void GestureTest_BeginFailure(u8* a3) { *(f32*)(a3 + 0x17C) = lbl_805FE5B8; }

extern "C" {
// 0x800D1D3C
// Debug overlay for the gesture-input test: draws two columns (Wii remote / Nunchuk) of recognizer
// state (cyclic direction, directional motion, drum, throw, spike, shake, tilt), the result of
// GestureTest_FormatRecognizer for each recognizer, the key help, the screen position of the plane normal and the
// two gravity/normal vectors. The flag byte at sSirHeader+0x820 is set while it draws.
void GestureTest_DrawOverlay(u8* arg0, f32 dt) {
    char buf[0x100];
    const char* str = (const char*)gGestureSpikeNames;
    s32 wasClear = 0;

    if (*(u8*)(sSirHeader + 0x820) == 0) {
        wasClear = 1;
        *(u8*)(sSirHeader + 0x820) = 1;
    }
    s32 xr = Viewport_GetWidth() / 4;
    s32 w = Viewport_GetWidth();
    s32 xl = (w * 4 - w) / 4;
    DbgText(str + 0x2C, xl, 0x28, 50.0f);
    DbgText(str + 0x38, xr, 0x28, 50.0f);

    s32 cyc = *(s32*)(arg0 + 0x1698);
    if (cyc == 1) {
        SysSprintf(buf, str + 0x48, *(f32*)(arg0 + 0x169C));
    } else if (cyc == 2) {
        SysSprintf(buf, str + 0x64, *(f32*)(arg0 + 0x169C));
    } else {
        SysSprintf(buf, str + 0x80, *(f32*)(arg0 + 0x169C));
    }
    DbgText(buf, xl, 0x41, 40.0f);
    cyc = *(s32*)(arg0 + 0x29C);
    if (cyc == 1) {
        SysSprintf(buf, str + 0x48, *(f32*)(arg0 + 0x2A0));
    } else if (cyc == 2) {
        SysSprintf(buf, str + 0x64, *(f32*)(arg0 + 0x2A0));
    } else {
        SysSprintf(buf, str + 0x80, *(f32*)(arg0 + 0x2A0));
    }
    DbgText(buf, xr, 0x41, 40.0f);

    // directional motion (+0x175C / +0x360)
    if (*(u8*)(arg0 + 0x175C) != 0) {
        f32 v = *(f32*)(arg0 + 0x1760);
        if (v > 0.0f) *(f32*)(arg0 + 0x16D4) = v;
    }
    if (*(u8*)(arg0 + 0x175C) != 0) {
        SysSprintf(buf, str + 0x9C, *(f32*)(arg0 + 0x1778), *(f32*)(arg0 + 0x177C));
    } else {
        SysSprintf(buf, str + 0xC4);
    }
    DbgText(buf, xl, 0x55, 40.0f);
    if (*(u8*)(arg0 + 0x360) != 0) {
        f32 v = *(f32*)(arg0 + 0x364);
        if (v > 0.0f) *(f32*)(arg0 + 0x2D8) = v;
    }
    if (*(u8*)(arg0 + 0x360) != 0) {
        SysSprintf(buf, str + 0x9C, *(f32*)(arg0 + 0x37C), *(f32*)(arg0 + 0x380));
    } else {
        SysSprintf(buf, str + 0xC4);
    }
    DbgText(buf, xr, 0x55, 40.0f);

    // drum motion (+0x1810 / +0x414)
    DbgGestureLine(arg0, 0x1810, 0x1814, 0x1788, str + 0xD8, str + 0xF0, buf, xl, 0x69);
    DbgGestureLine(arg0, 0x414, 0x418, 0x38C, str + 0xD8, str + 0xF0, buf, xr, 0x69);

    // GestureTest_FormatRecognizer text for the six recognizers
    GestureTest_FormatRecognizer(arg0 + 0x33CC, arg0 + 0x1840, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x33CC);
    DbgText(buf, xl, 0x7D, 40.0f);
    GestureTest_FormatRecognizer(arg0 + 0x2A84, arg0 + 0x444, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x2A84);
    DbgText(buf, xr, 0x7D, 40.0f);
    GestureTest_FormatRecognizer(arg0 + 0x36E4, arg0 + 0x1CC4, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x36E4);
    DbgText(buf, xl, 0x91, 40.0f);
    GestureTest_FormatRecognizer(arg0 + 0x2D9C, arg0 + 0x8C8, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x2D9C);
    DbgText(buf, xr, 0x91, 40.0f);
    GestureTest_FormatRecognizer(arg0 + 0x39FC, arg0 + 0x2148, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x39FC);
    DbgText(buf, xl, 0xA5, 40.0f);
    GestureTest_FormatRecognizer(arg0 + 0x30B4, arg0 + 0xD4C, dt);
    SysSprintf(buf, lbl_805F8CB0, arg0 + 0x30B4);
    DbgText(buf, xr, 0xA5, 40.0f);

    // throw, spike, shake
    DbgGestureLine(arg0, 0x265C, 0x2660, 0x25D4, str + 0x104, str + 0x118, buf, xl, 0xB9);
    DbgGestureLine(arg0, 0x1260, 0x1264, 0x11D8, str + 0x104, str + 0x118, buf, xr, 0xB9);
    DbgGestureLine(arg0, 0x2780, 0x2784, 0x26F8, str + 0x124, str + 0x138, buf, xl, 0xCD);
    DbgGestureLine(arg0, 0x1384, 0x1388, 0x12FC, str + 0x124, str + 0x138, buf, xr, 0xCD);
    DbgGestureLine(arg0, 0x2834, 0x2838, 0x27AC, str + 0x144, str + 0x158, buf, xl, 0xE1);
    DbgGestureLine(arg0, 0x1438, 0x143C, 0x13B0, str + 0x144, str + 0x158, buf, xr, 0xE1);

    // tilt and planar tilt
    SysSprintf(buf, str + 0x164, *(f32*)(arg0 + 0x2900));
    DbgText(buf, xl, 0xF5, 40.0f);
    SysSprintf(buf, str + 0x164, *(f32*)(arg0 + 0x1504));
    DbgText(buf, xr, 0xF5, 40.0f);
    SysSprintf(buf, str + 0x174, *(f32*)(arg0 + 0x29A8));
    DbgText(buf, xl, 0x109, 40.0f);
    SysSprintf(buf, str + 0x174, *(f32*)(arg0 + 0x15AC));
    DbgText(buf, xr, 0x109, 40.0f);

    // key help
    DbgText(str + 0x188, xr, 0x145, 50.0f);
    DbgText(str + 0x1A0, xl, 0x145, 50.0f);
    DbgText(str + 0x1B4, xr, 0x15E, 50.0f);
    DbgText(str + 0x1D0, xl, 0x15E, 50.0f);

    // screen position of the plane-normal pointer
    s32 xc = Viewport_GetWidth();
    xc = (xc + (s32)((u32)xc >> 31)) >> 1;
    f32 px = *(f32*)(arg0 + 0x2A58);
    f32 py = *(f32*)(arg0 + 0x2A5C);
    f32 hw = 0.5f * (f32)gScreenWidth;
    f32 hh = 0.5f * (f32)gScreenHeight;
    f32 sx = hw + hw * (*(f32*)(arg0 + 0x2A78) * px);
    f32 sy = hh + hh * (*(f32*)(arg0 + 0x2A7C) * py);
    SysSprintf(buf, str + 0x1F0, sx, sy);
    DbgText(buf, xc, 0x190, 40.0f);

    u8* g = arg0 + *(s32*)(arg0 + 0x184) * 0xC;
    SysSprintf(buf, str + 0x210, *(f32*)(g + 0x188), *(f32*)(g + 0x18C), *(f32*)(g + 0x190));
    DbgText(buf, xc, 0x1A9, 40.0f);
    g = arg0 + *(s32*)(arg0 + 0x180) * 0xC;
    SysSprintf(buf, str + 0x230, *(f32*)(g + 0x188), *(f32*)(g + 0x18C), *(f32*)(g + 0x190));
    DbgText(buf, xc, 0x1C2, 40.0f);

    if (wasClear != 0) {
        *(u8*)(sSirHeader + 0x820) = 0;
    }
}

// 0x800D28B8
// Advances the ring index up to three times until the new slot's vector is near-orthogonal to the
// slot at +0x184, then feeds that vector to the members at +0x150C and +0x2908; recurses if none.
void GestureTest_PickOrthogonalDir(u8* arg0) {
    f32 v[3];
    u8* slot = NULL;

    for (s32 n = 0; n < 3; n++) {
        slot = RingSlotZeroDot(arg0);
        if (slot != NULL) {
            v[0] = *(f32*)(slot + 0x188);
            v[1] = *(f32*)(slot + 0x18C);
            v[2] = *(f32*)(slot + 0x190);
            GestureTest_SetOrthogonalDir(arg0 + 0x150C, v);
            GestureTest_SetOrthogonalDir(arg0 + 0x2908, v);
            return;
        }
    }
    GestureTest_PickOrthogonalDir(arg0);
}

// 0x800D2B1C
// Debug text: tracks how long the vector from MultidirectionalSpikeRecognizer_PickDirection stays unchanged (+0x300 time, +0x304
// last-change time, +0x308 vector, +0x314 count) and formats it into the buffer at arg0.
void GestureTest_FormatRecognizer(u8* arg0, u8* arg1, f32 farg0) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 z[3];

    if (*(u8*)(arg1 + 0x90) != 0) {
        f32 f2 = *(f32*)(arg1 + 0x94);
        if (f2 > lbl_805FE5B8) {
            *(f32*)(arg1 + 0x8) = f2;
        }
    }
    if (*(u8*)(arg1 + 0x90) != 0) {
        MultidirectionalSpikeRecognizer_PickDirection(a, arg1, 0);
        s32 same = 0;
        if (*(f32*)(arg0 + 0x308) == a[0] && *(f32*)(arg0 + 0x30C) == a[1] && *(f32*)(arg0 + 0x310) == a[2]) {
            same = 1;
        }
        if (same != 0) {
            f32 t = *(f32*)(arg0 + 0x300) + farg0;
            *(s32*)(arg0 + 0x314) = *(s32*)(arg0 + 0x314) + 1;
            *(f32*)(arg0 + 0x300) = t;
        } else {
            *(s32*)(arg0 + 0x314) = 1;
            *(f32*)(arg0 + 0x300) = lbl_805FE5B8;
        }
        MultidirectionalSpikeRecognizer_PickDirection(b, arg1, 0);
        *(f32*)(arg0 + 0x308) = b[0];
        *(f32*)(arg0 + 0x30C) = b[1];
        *(f32*)(arg0 + 0x310) = b[2];
        *(f32*)(arg0 + 0x304) = *(f32*)(arg0 + 0x300);
        c[0] = b[0];
        c[1] = *(f32*)(arg0 + 0x30C);
        c[2] = *(f32*)(arg0 + 0x310);
        SysSprintf((char*)arg0, "%s: %s %d %0.03f %0.03f", (char*)(arg0 + 0x100), GestureTest_DirectionName(arg0, c),
                   *(s32*)(arg0 + 0x314), *(f32*)(arg0 + 0x300), *(f32*)(arg0 + 0x304));
        return;
    }
    f32 last = *(f32*)(arg0 + 0x304);
    f32 t = *(f32*)(arg0 + 0x300) + farg0;
    f32 diff = t - last;
    *(f32*)(arg0 + 0x300) = t;
    if (diff > lbl_805FE5F4) {
        SysSprintf((char*)arg0, "%s: None", (char*)(arg0 + 0x100));
        f32 zero = lbl_805FE5B8;
        *(s32*)(arg0 + 0x314) = 0;
        *(f32*)(arg0 + 0x304) = zero;
        z[2] = zero;
        z[1] = zero;
        z[0] = zero;
        *(f32*)(arg0 + 0x308) = zero;
        *(f32*)(arg0 + 0x30C) = zero;
        *(f32*)(arg0 + 0x310) = zero;
        return;
    }
    c[0] = *(f32*)(arg0 + 0x308);
    c[1] = *(f32*)(arg0 + 0x30C);
    c[2] = *(f32*)(arg0 + 0x310);
    SysSprintf((char*)arg0, "%s: %s %d %0.03f %0.03f", (char*)(arg0 + 0x100), GestureTest_DirectionName(arg0, c),
               *(s32*)(arg0 + 0x314), *(f32*)(arg0 + 0x300), *(f32*)(arg0 + 0x304));
}

// 0x800D2D38
// Name of the axis direction a vector points along ("Down", "Up", "Left", "Right", "Forward",
// "Back"); anything else is formatted into the buffer at +0x200 as "x y z" and returned.
const char* GestureTest_DirectionName(u8* p, f32* v) {
    if (DirIs(v, 0.0f, -1.0f, 0.0f)) return "Down";
    if (DirIs(v, 0.0f, 1.0f, 0.0f)) return "Up";
    if (DirIs(v, 1.0f, 0.0f, 0.0f)) return "Left";
    if (DirIs(v, -1.0f, 0.0f, 0.0f)) return "Right";
    if (DirIs(v, 0.0f, 0.0f, 1.0f)) return "Forward";
    if (DirIs(v, 0.0f, 0.0f, -1.0f)) return "Back";
    SysSprintf((char*)(p + 0x200), "%0.02f %0.02f %0.02f", v[0], v[1], v[2]);
    return (const char*)(p + 0x200);
}
}

// 0x800D33D8
extern "C" f32 GestureTest_GetMeter(void) {
    return lbl_805FE5B8;
}

#include "system/sys.h"

extern "C" {
// 0x801F6B78
// Normalizes v; if it is (nearly) perpendicular to the axis at +0x90, stores it at +0xA8 and stores the
// cross product (axis x v) at +0xB4.
void GestureTest_SetOrthogonalDir(u8* p, f32* v) {
    f32 x = v[0], y = v[1], z = v[2];
    f32 sq = (z * z) + ((x * x) + (y * y));
    f32 nx, ny, nz;
    if (sq == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 r = 1.0f / sqrtf(sq);
        nx = x * r;
        ny = y * r;
        nz = z * r;
    }
    f32 ax = *(f32*)(p + 0x90), ay = *(f32*)(p + 0x94), az = *(f32*)(p + 0x98);
    f32 dot = (az * nz) + ((ax * nx) + (ay * ny));
    if (dot > -0.0001f && dot < 0.0001f) {
        *(f32*)(p + 0xA8) = nx;
        *(f32*)(p + 0xAC) = ny;
        *(f32*)(p + 0xB0) = nz;
        *(f32*)(p + 0xB4) = ny * az - nz * ay;
        *(f32*)(p + 0xB8) = nz * ax - nx * az;
        *(f32*)(p + 0xBC) = nx * ay - ny * ax;
    }
}
}

// 0x801F9164
// Stores f1 at +0x3F4.
extern "C" void MultidirectionalSpikeRecognizer_SetTimeSpan(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x3F4) = f1;
}
