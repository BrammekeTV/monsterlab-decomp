#include "game/clip_ring.h"
#include "types.h"
#include <math.h>
#include <string.h>
#include "game/part.h"
#include "engine/math.h"
#include <stdint.h>
#include <stddef.h>
extern "C" {
#include "game/script_callbacks.h"
}

typedef u8*  (*VFnRetPtr)(u8* self);            // virtual slot returning a pointer

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                      // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);         // 0x80069350

void  CastleSaw_PropMap_GetOrInsert(u8* p, s32 hash);                              // 0x800A43C0

void  fn_800A660C(u8* p);                                        // 0x800A660C

void  operator_delete(void* p);                                  // 0x801D426C

extern u8   gWorldState[];          // 0x803E6D00 (holds a pointer to the world block; +0xC frame delta)

extern "C++" s32  gZoneResourceSize;      // 0x805FB94C

extern f32  lbl_805FDE78;           // 0x805FDE78 (x offset)

static const u32 kHashSawBlade      = 0xF543EFD5u;  // "saw_bladeA"

static const u32 kHashSawTrack01    = 0x05C5F486u;  // "saw_track_01A"

static const u32 kHashSawTrackStart = 0xEEA13AE2u;  // "saw_track_startA"

static const u32 kHashSawTrackEnd   = 0xA93CF6ECu;  // "saw_track_endA"

static const u32 kHashSawRollers    = 0xC2B3381Eu;  // "saw_rollersA"

static const u32 kHashSawArm01      = 0x124C6C9Bu;  // "saw_arm_01A"
}

typedef void (*VFnSelf)(u8* self);              // virtual slot taking only the object

typedef void (*VFnDelta)(u8* self, f32 dt);     // virtual slot taking a time delta

static const u32 kHashSawObstacle01A = 0xAB868DB8u;  // "saw_obstacle_01A"

static const u32 kHashSawSlow01A = 0x8D6957B0u;      // "saw_slow_01A"

static const u32 kHashSawGate01A = 0x677E3F1Bu;      // "saw_gate_01A"

extern "C" {
void  EntitySyncTransform(void* entity, int a);                               // 0x801B4F4C

void  Prop_Update(u8* p, f32 delta);                                          // 0x8006AADC

u8*   fn_8006FBDC(void);                                                      // 0x8006FBDC

u8*   SawPathTree_FindInsertPos(u8* p, s32* keyp, void** outNode, u8* outLeft, u8* outAll); // 0x800A5B4C

u8*   SawPathTree_InsertNode(u8* tree, u8* hint, u8 left, u8 all, void* val);            // 0x800A59BC

void  TrackPiece_Activate(u8* p);                                                     // 0x800C1B78

void  TrackPiece_Deactivate(u8* p);                                                     // 0x800C1D44

BOOL  Entity_Detach(void* unused, u8* obj);                                     // 0x801B50B0

s32   Entity_AttachToBone(u8* obj, u8* target, u32 hash, f32* vec, u8 flag);          // 0x801B5338

void  AttachedEffects_Update(u8* a, u8* b);                                              // 0x801EC080

void  CastleSaw_TreeEqualRange(u8** out, u8* tree, u32* key);                              // 0x800A3638

extern u32  lbl_805F8B38;     // 0x805F8B38 (lookup key)

extern u8*  gSawPathTree;     // 0x805FB160 (tree)

extern u8*  gSawObstacleTree;     // 0x805FB164 (tree)

extern f32  lbl_805FDE90;     // 0x805FDE90
}

typedef void (*VFnSelfFloat)(u8* self, f32 v);        // virtual slot with one float argument

typedef void (*VFnGetVecF)(f32* out, u8* self, f32 a, f32 b);  // same, with two float arguments

typedef void (*VFnVec2)(u8* self, f32* a, f32* b);    // virtual slot taking two vec3 pointers

typedef void (*VFnVec1)(u8* self, f32* a);            // virtual slot taking one vec3 pointer

extern "C" {
f64 fn_8033F1F4(f64 x);                                          // 0x8033F1F4

extern u8 gScriptCtx[];    // 0x803C4298
}

typedef void (*VFnF32)(void* self, f32 a);             // virtual slot (self, float)

typedef void (*VFnOutSelf)(f32* out, void* self);      // virtual slot (out vec3, self)

extern "C" {
BOOL  PadButtonHeld(s32 button);                                   // 0x801474EC

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);     // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                     // 0x80070458 (ignores its argument)

void  fn_801458B0(f32* quat, f32* a, f32* b);                      // 0x801458B0

void* MemAllocCounted(s32 n);                                          // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                        // 0x80209814

extern f32 lbl_80346AA8[];         // 0x80346AA8 (f32 table indexed by Experiment_GetGrade)

extern u8 kSawBladeMaxPower[];         // 0x80346AB8

extern f32 lbl_80346AC8[];         // 0x80346AC8

extern f32 lbl_80346AD8[];         // 0x80346AD8

extern f32 lbl_80346AE8[];         // 0x80346AE8

extern f32 gSawBladePowerFraction;           // 0x805FB168

extern void* gVoiceSfxHandle;         // 0x805FBBAC (voice SFX handle)

u8*   WiiInputHistory_Get(s32 idx);                                      // 0x801483BC

extern f32 lbl_80346B68[];     // 0x80346B68 (thresholds)

extern f32 lbl_80346B8C[];     // 0x80346B8C (values matching the thresholds)

void  TreeNodeFreeSubtree(u8* self, u8* node);                            // 0x8006F794

void  ExperimentBase_Delete(u8* p, s32 a);                                  // 0x8006FAF4

void  CastleSaw_PropMap_DestroyNode(u8* self, u8* node);                            // 0x800A23FC

u8*   TrackPieceGroups_Delete(u8* p, s32 del);                                // 0x800C210C

u8*   PathTrackRing_Delete(u8* p, s32 del);                                // 0x800C42FC

void  SoundVoiceHandle_Release(s32 handle);                                    // 0x8020A398

extern u8  gBuzzSawExperimentVtable[];          // 0x8035CF88 (vtable)

extern u8* gCastleSaw;            // 0x805FB158
}

typedef void (*FreeFieldFn)(u8*, u8*);

extern f32 lbl_805FDEB0;                // float constant

extern f32 lbl_805FDEB4;                // float constant

extern "C" {
s32   AttachedEffects_FindRecord(u8* p, u32 hash);                        // 0x801EC880

void  fn_801ECD1C(u8* p, s32 idx, s32 immediate);          // 0x801ECD1C

void  KPADSetHoriParam(s32 chan, f32 a, f32 b);                 // 0x8027D28C
}

// Virtual slot signatures used by the objects below.
typedef s32 (*VFnS32)(u8* self);

typedef u8* (*VFnPtr)(u8* self);

extern "C" {
u8*  GameEntity_Delete(u8* p, s32 del);                  // 0x80062CE0 (base dtor)

typedef u8* (*PtrRetFn)(u8*);

typedef void (*VoidFn)(u8*);

u32 RandomU32(void);                    // 0x80143460

void SawPathTree_EqualRange(u8** out, u8* tree, s32* key);   // 0x800A50B4

void AttachedEffects_Start(u8* p, u32 a, u32 b);                           // 0x801EC8C4

void SawBlade_CheckObstacles(u8* a, u8* b);                                  // 0x800A71F0

void  AnimPlayer_SetTimeFraction(u8* p, f32 t);                                    // 0x8018BEA4
}

extern s32   lbl_80346A78[];         // 3 weights per difficulty

extern s32   lbl_80346A84[];

extern s32   lbl_80346A90[];

extern s32   lbl_80346A9C[];

extern "C" {
typedef void (*VCallOut)(f32* out, u8* self);

typedef u8* (*VCallRetPtr)(u8* self);

extern f32 lbl_805FDE40;     // 0.0f

extern f32 lbl_805FDE48;     // -11.0f

extern f32 lbl_805FDE4C;     // 8.0f

extern f32 lbl_805FDE50;     // 1.0f

extern f32 lbl_805FDE68;     // -1.0f

extern f32 lbl_805FDE6C;     // 2/pi

extern f32 lbl_805FDE70;     // pi/2
}

typedef void (*SlotFn_i)(u8*, s32);

typedef void (*SlotFn_vv)(u8*, f32*, f32*);

typedef void (*SlotFn_vp)(u8*, f32*);

typedef void (*SlotFn_f)(u8*, f32);

typedef void (*QueryFn)(f32*, u8*, f32, f32);

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);

extern "C" void app_PlayMusic(u32, f32);

extern void* gEventMgr;

extern "C" {
void CastleSaw_TreeFreeAll(void*, u8*);  // 0x800A2E70

void CastleSaw_TreeFreeSubtree(u8* self, u8* node);  // 0x800A3188

void SawBlade_Shutdown(u8* arg0);  // 0x800A6630

void SawPath_Register(u8* arg0, u8* arg1, s32 arg2);  // 0x800A3CAC

void SawPath_PlaceAt(u8* arg0, u8* arg1);  // 0x800A3E08

u8* CastleSaw_PickRandomPath(u8* arg0, u32 arg1);  // 0x800A4EE4

void SawPath_ReleaseObstacles(u8* arg0);  // 0x800A424C

void SawPath_AssignObstacles(u8* arg0, u8* arg1);  // 0x800A3F2C

s32 CastleSaw_RollPathDifficulty(void);  // 0x800A5164

f32 SawBlade_ReadTilt(void);  // 0x800A6F00

// Sets the "position written / dirty" flag bits on a transform block (0x20 word), one load/store each.
static void SetMoveFlags(u8* t) {
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(t + 0x4) + 0x20) |= 0x10000000;
}
}

// Red-black tree node used by CastleSaw_TreeInsertFixup: left at +0, right at +4, parent pointer with the colour
// in bit 0 (1 = red) at +8.
static inline u8*& NodeLeft(u8* n) { return *(u8**)(n + 0x0); }

static inline u8*& NodeRight(u8* n) { return *(u8**)(n + 0x4); }

static inline uintptr_t& NodeWord(u8* n) { return *(uintptr_t*)(n + 0x8); }

static inline u8* NodeParent(u8* n) { return (u8*)(NodeWord(n) & ~(uintptr_t)1); }

static inline BOOL NodeIsRed(u8* n) { return (NodeWord(n) & 1) == 1; }

static inline void NodeSetBlack(u8* n) { NodeWord(n) &= ~(uintptr_t)1; }

static inline void NodeSetRed(u8* n) { NodeWord(n) |= 1; }

// Left rotation of x around its right child y.
static void NodeRotateLeft(u8* x, u8* y) {
    NodeRight(x) = NodeLeft(y);
    u8* c = NodeLeft(y);
    if (c != NULL) NodeWord(c) = (uintptr_t)x | (NodeWord(c) & 1);
    NodeWord(y) = (NodeWord(y) & 1) | (NodeWord(x) & ~(uintptr_t)1);
    u8* pp = NodeParent(x);
    if (x == NodeLeft(pp)) NodeLeft(pp) = y;
    else NodeRight(pp) = y;
    NodeLeft(y) = x;
    NodeWord(x) = (uintptr_t)y | (NodeWord(x) & 1);
}

// Right rotation of x around its left child y.
static void NodeRotateRight(u8* x, u8* y) {
    NodeLeft(x) = NodeRight(y);
    u8* c = NodeRight(y);
    if (c != NULL) NodeWord(c) = (uintptr_t)x | (NodeWord(c) & 1);
    NodeWord(y) = (NodeWord(y) & 1) | (NodeWord(x) & ~(uintptr_t)1);
    u8* pp = NodeParent(x);
    if (x == NodeLeft(pp)) NodeLeft(pp) = y;
    else NodeRight(pp) = y;
    NodeRight(y) = x;
    NodeWord(x) = (uintptr_t)y | (NodeWord(x) & 1);
}

// Frees a fixed-depth binary tree (children at +0 and +4): at depth 0 the two fields are
// handed to freeField, then the node is deleted (children first).
static void FreeTreeNode(u8* cont, u8* n, s32 depth, FreeFieldFn freeField) {
    if (depth == 0) {
        u8* a = *(u8**)(n + 0x0);
        if (a != NULL) freeField(cont, a);
        u8* b = *(u8**)(n + 0x4);
        if (b != NULL) freeField(cont, b);
    } else {
        u8* l = *(u8**)(n + 0x0);
        if (l != NULL) FreeTreeNode(cont, l, depth - 1, freeField);
        u8* r = *(u8**)(n + 0x4);
        if (r != NULL) FreeTreeNode(cont, r, depth - 1, freeField);
    }
    operator_delete(n);
}

// Same shape, but every node (leaf too) also runs CastleSaw_TreeFreeAll on its sub-tree at +0xC first.
static void FreeTreeNodeSub(u8* cont, u8* n, s32 depth) {
    if (depth == 0) {
        u8* a = *(u8**)(n + 0x0);
        if (a != NULL) CastleSaw_PropMap_DestroyNode(cont, a);
        u8* b = *(u8**)(n + 0x4);
        if (b != NULL) CastleSaw_PropMap_DestroyNode(cont, b);
    } else {
        u8* l = *(u8**)(n + 0x0);
        if (l != NULL) FreeTreeNodeSub(cont, l, depth - 1);
        u8* r = *(u8**)(n + 0x4);
        if (r != NULL) FreeTreeNodeSub(cont, r, depth - 1);
    }
    CastleSaw_TreeFreeAll(cont, n + 0xc);
    operator_delete(n);
}

// In-order successor in a tree whose nodes hold left +0, right +4 and parent +8 (low bit = colour).
static u8* TreeNext(u8* n) {
    if (*(u8**)(n + 4) != NULL) {
        n = *(u8**)(n + 4);
        while (*(u8**)n != NULL) n = *(u8**)n;
        return n;
    }
    for (;;) {
        u8* parent = (u8*)((uintptr_t) * (u8**)(n + 8) & ~(uintptr_t)1);
        bool done = (n == *(u8**)parent);
        n = parent;
        if (done) return n;
    }
}

extern "C" {
// 0x8009FE24
// Deleting destructor of the zone object: restores the vtable, releases the two audio
// handles, drops the zone-slot flags, frees the three owned tree containers (+0xCE8, +0xCD8
// with its inner tree at +0x10), destroys the members at +0xC74 and +0x8C, and frees the
// object when del > 0.
u8* CastleSaw_Delete(u8* arg0, s32 arg1) {
    typedef void (*VFn)(u8*);
    if (arg0 != NULL) {
        *(u8**)(arg0 + 0x4) = gBuzzSawExperimentVtable;
        gCastleSaw = NULL;
        SoundVoiceHandle_Release(*(s32*)(arg0 + 0xcf8));
        SoundVoiceHandle_Release(*(s32*)(arg0 + 0xcfc));
        if (*(u8**)(arg0 + 0xc8c) != NULL) {
            SawBlade_Shutdown(*(u8**)(arg0 + 0xc8c));
            *(u8**)(arg0 + 0xc8c) = NULL;
        }
        (*(VFn*)(*(u8**)(arg0 + 0x160) + 0x10))(arg0 + 0x8c);

        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1a4) + gZoneResourceSize;
        for (s32 i = 0; i < *(s32*)(zone + 0x98); i++) {
            u8* obj = (*(u8***)(zone + 0x12c))[i];
            u8* p = *(u8**)(obj + 0x4);
            *(u32*)(p + 0x20) = *(u32*)(p + 0x20) | 1;
        }

        // Tree container at +0xCE8 (root at +0xCEC): 4 levels, leaf fields freed by TreeNodeFreeSubtree.
        u8* root1 = *(u8**)(arg0 + 0xcec);
        if (root1 != NULL) FreeTreeNode(arg0 + 0xce8, root1, 3, TreeNodeFreeSubtree);

        // Container at +0xCD8 (root at +0xCDC).
        u8* root2 = *(u8**)(arg0 + 0xcdc);
        if (root2 != NULL) {
            u8* l = *(u8**)(root2 + 0x0);
            if (l != NULL) FreeTreeNodeSub(arg0 + 0xcd8, l, 2);
            u8* r = *(u8**)(root2 + 0x4);
            if (r != NULL) FreeTreeNodeSub(arg0 + 0xcd8, r, 2);
            // Inner container at root2+0x10 (root at root2+0x14), leaf fields freed by CastleSaw_TreeFreeSubtree.
            u8* root3 = *(u8**)(root2 + 0x14);
            if (root3 != NULL) FreeTreeNode(root2 + 0x10, root3, 3, CastleSaw_TreeFreeSubtree);
            operator_delete(root2);
        }

        TrackPieceGroups_Delete(arg0 + 0xc74, 0);
        PathTrackRing_Delete(arg0 + 0x8c, 0);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x800A076C
// Places the camera/guide pair: queries the ground vector below the actor, turns the offset
// pair by the angle between the ground vector and the up axis, then publishes both points.
void CastleSaw_SetupCamera(u8* arg0) {
    u8* a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_i*)(*(u8**)a + 0x50))(a, 0);
    a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_i*)(*(u8**)a + 0xC))(a, 6);

    f32 p44[3];   // sp44
    f32 p38[3];   // sp38
    p44[0] = lbl_805FDE40; p44[1] = lbl_805FDE48; p44[2] = lbl_805FDE4C;
    p38[0] = lbl_805FDE40; p38[1] = lbl_805FDE4C; p38[2] = lbl_805FDE40;

    // Query slot at +0x28 of the table stored at +0x160: (out, pos, -11.0f, 0.0f); the two
    // floats are what the original still holds in f1/f2 at the call.
    f32 v[3];
    (*(QueryFn*)(*(u8**)(arg0 + 0x160) + 0x28))(v, arg0 + 0x8C, lbl_805FDE48, lbl_805FDE40);

    f32 up[3];
    f32 right[3];
    up[0] = lbl_805FDE40; up[1] = lbl_805FDE50; up[2] = lbl_805FDE40;
    right[0] = lbl_805FDE50; right[1] = lbl_805FDE40; right[2] = lbl_805FDE40;

    f32 len1 = lbl_805FDE40;
    f32 sq1 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    f32 dotUp = v[2] * up[2] + (v[0] * up[0] + v[1] * up[1]);
    if (!(sq1 <= lbl_805FDE40)) len1 = sqrtf(sq1);

    f32 len2 = lbl_805FDE40;
    f32 sq2 = up[2] * up[2] + (up[0] * up[0] + up[1] * up[1]);
    if (!(sq2 <= lbl_805FDE40)) len2 = sqrtf(sq2);

    f32 ang = lbl_805FDE40;
    f32 prod = len1 * len2;
    if (!(prod <= ang)) {
        f32 c = dotUp / prod;
        // clamp to [-1, 1]
        c = (c < lbl_805FDE68) ? lbl_805FDE68 : ((c > lbl_805FDE50) ? lbl_805FDE50 : c);
        ang = lbl_805FDE6C * (f32)fn_8033F1F4((f64)c);
    }
    f32 dotRight = v[2] * right[2] + (v[0] * right[0] + v[1] * right[1]);
    if (dotRight > lbl_805FDE40) ang = -ang;

    // Rotate the 2D offset pairs (+0x38: x/y at [0],[1]; +0x44: x/y at [0],[1]) by the angle.
    f32 a1 = lbl_805FDE70 * ang;
    f32 c1 = cosf(a1);
    f32 s1 = sinf(a1);
    f32 n38_0 = p38[0] * c1 + p38[1] * (-s1);
    f32 n38_1 = p38[1] * c1 + p38[0] * s1;
    p38[0] = n38_0;
    p38[1] = n38_1;
    f32 a2 = lbl_805FDE70 * ang;
    f32 c2 = cosf(a2);
    f32 s2 = sinf(a2);
    f32 n44_1 = p44[1] * c2 + p44[0] * s2;
    f32 n44_0 = p44[0] * c2 + p44[1] * (-s2);
    p44[1] = n44_1;
    p44[0] = n44_0;

    f32 w[3];
    ClipRingPoint(w, arg0 + 0x8C);

    p38[0] = p38[0] + w[0];
    p38[1] = p38[1] + w[1];
    p38[2] = p38[2] + w[2];
    p44[0] = p44[0] + w[0];
    p44[1] = p44[1] + w[1];
    p44[2] = p44[2] + w[2];

    *(f32*)(arg0 + 0xC94) = p44[0];
    *(f32*)(arg0 + 0xC98) = p44[1];
    *(f32*)(arg0 + 0xC9C) = p44[2];
    *(f32*)(arg0 + 0xCA0) = p38[0];
    *(f32*)(arg0 + 0xCA4) = p38[1];
    *(f32*)(arg0 + 0xCA8) = p38[2];

    a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_vv*)(*(u8**)a + 0x2C))(a, p44, p38);
    a = *(u8**)(gScriptCtx + 4);
    (*(SlotFn_vp*)(*(u8**)a + 0x1C))(a, p44);
    a = *(u8**)(gScriptCtx + 8);
    (*(SlotFn_f*)(*(u8**)a + 0x98))(a, lbl_805FDE40);
}

// 0x800A0BAC
// Aims the boss prop's camera pair: takes the sub-object's direction vector, computes its angle
// to the +Y axis (signed by the +X dot), rotates two reference offsets by it in the XY plane,
// translates them by the sub-object position, stores them at +0xC94/+0xCA0 and hands them to the
// two global objects (slots 0x2C/0x1C on the first, 0x98 on the second).
void CastleSaw_AimCamera(u8* p) {
    f32 a[3] = { 0.0f, -11.0f, 8.0f };   // sp44
    f32 b[3] = { 0.0f, 8.0f, 0.0f };     // sp38
    f32 v[3];                            // sp2C
    f32 t[3];                            // sp8
    f32 up[3] = { 0.0f, 1.0f, 0.0f };
    f32 fwd[3] = { 1.0f, 0.0f, 0.0f };
    // f1/f2 still hold -11.0 / 0.0 here
    (*(VFnGetVecF*)(*(u8**)(p + 0x160) + 0x28))(v, p + 0x8C, -11.0f, 0.0f);
    f32 lenV2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    f32 dot = v[2] * 0.0f + (v[0] * 0.0f + v[1] * up[1]);
    f32 lenV = (lenV2 > 0.0f) ? sqrtf(lenV2) : 0.0f;
    f32 lenU2 = up[2] * up[2] + (up[0] * up[0] + up[1] * up[1]);
    f32 lenU = (lenU2 > 0.0f) ? sqrtf(lenU2) : 0.0f;
    f32 den = lenV * lenU;
    f32 ang = 0.0f;
    if (!(den <= 0.0f)) {
        f32 c = dot / den;
        c = (c < -1.0f) ? -1.0f : ((c > 1.0f) ? 1.0f : c);
        ang = 0.63661975f * (f32)fn_8033F1F4((f64)c);
    }
    if (v[0] * fwd[0] + v[1] * fwd[1] + v[2] * fwd[2] > 0.0f) ang = -ang;
    f32 th = 1.5707964f * ang;
    f32 c1 = cosf(th);
    f32 s1 = sinf(th);
    f32 nbx = b[0] * c1 + b[1] * (-s1);
    f32 nby = b[1] * c1 + b[0] * s1;
    b[0] = nbx;
    b[1] = nby;
    th = 1.5707964f * ang;
    f32 c2 = cosf(th);
    f32 s2 = sinf(th);
    f32 nax = a[0] * c2 + a[1] * (-s2);
    f32 nay = a[1] * c2 + a[0] * s2;
    a[1] = nay;
    a[0] = nax;
    ClipRingPoint(t, p + 0x8C);
    b[0] += t[0];
    b[1] += t[1];
    b[2] += t[2];
    a[0] += t[0];
    a[1] += t[1];
    a[2] += t[2];
    *(f32*)(p + 0xC94) = a[0];
    *(f32*)(p + 0xC98) = a[1];
    *(f32*)(p + 0xC9C) = a[2];
    *(f32*)(p + 0xCA0) = b[0];
    *(f32*)(p + 0xCA4) = b[1];
    *(f32*)(p + 0xCA8) = b[2];
    u8* g1 = *(u8**)(gScriptCtx + 4);
    (*(VFnVec2*)(*(u8**)g1 + 0x2C))(g1, a, b);
    (*(VFnVec1*)(*(u8**)g1 + 0x1C))(g1, a);
    u8* g2 = *(u8**)(gScriptCtx + 8);
    (*(VFnSelfFloat*)(*(u8**)g2 + 0x98))(g2, 0.0f);
}

// 0x800A0FB4
// Scans the zone's entity list and stores the saw-blade, rollers and arm props (and the track
// pieces' extra data) into the boss object, then calls fn_800A660C on the blade.
void CastleSaw_FindProps(u8* p) {
    s32 i = 0;
    s32 off = 0;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    while (i < *(s32*)(zone + 0x98)) {
        u8* ent = *(u8**)(*(u8**)(zone + 0x12C) + off);
        u8* def = *(u8**)(ent + 0x9C);
        u32 hash = def != NULL ? *(u32*)(def + 0x8) : 0;
        switch (hash) {
        case kHashSawBlade:
            *(u8**)(p + 0xC8C) = ent;
            break;
        case kHashSawTrack01:
        case kHashSawTrackStart:
        case kHashSawTrackEnd: {
            (*(VFnRetPtr*)(*(u8**)ent + 0xBC))(ent);
            u8* d = *(u8**)(ent + 0x9C);
            CastleSaw_PropMap_GetOrInsert(p + 0xCD8, d != NULL ? *(s32*)(d + 0x8) : 0);
            break;
        }
        case kHashSawRollers: {
            *(u8**)(p + 0xCAC) = ent;
            *(u32*)(ent + 0x15C) |= 0x600000;
            u8* d = *(u8**)(*(u8**)(p + 0xCAC) + 0x9C);
            if (d != NULL) {
                u8* set = *(u8**)(d + 0x48);
                if (set != NULL) {
                    PropPlayAnim(*(u8**)(p + 0xCAC), AnimSetFindClip(set, (s32)0xE7CC3CFAu), 0, 1);
                    u8* roller = *(u8**)(p + 0xCAC);
                    u8* o = (*(VFnRetPtr*)(*(u8**)roller + 0x10))(roller);
                    *(s32*)(*(u8**)(*(u8**)o + 0x14) + 0x20) = 1;
                }
            }
            break;
        }
        case kHashSawArm01: {
            *(u8**)(p + 0xCD4) = ent;
            u8* o = (*(VFnRetPtr*)(*(u8**)ent + 0xC))(ent);
            if (o != NULL) {
                o = (*(VFnRetPtr*)(*(u8**)ent + 0xC))(ent);
                *(u32*)(o + 0x8) &= 0xFFFFFFFDu;
            }
            *(u32*)(*(u8**)(ent + 0x4) + 0x20) &= 0xFFFFFFFDu;
            break;
        }
        default:
            break;
        }
        off += 4;
        i += 1;
    }
    fn_800A660C(*(u8**)(p + 0xC8C));
}

// 0x800A11F4
// Scans the zone's saw-path objects (count +0x98, list +0x12C) and tells SawPath_Register the difficulty
// of each recognised path name: 0 = easy ("saw_path_NN_eA"), 1 = medium (mA), 2 = hard (hA).
void CastleSaw_RegisterPaths(u8* arg0) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    for (s32 i = 0; i < *(s32*)(zone + 0x98); i++) {
        u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        u8* info = *(u8**)(obj + 0x9C);
        if (info != NULL) {
            u32 hash = *(u32*)(info + 0x8);
            switch (hash) {
            case 0x60412C4Bu:  // "saw_path_01_eA"
            case 0x72F483A5u:  // "saw_path_02_eA"
            case 0xCA48E4C0u:  // "saw_path_03_eA"
            case 0x579FDC79u:  // "saw_path_04_eA"
            case 0xEF23BB1Cu:  // "saw_path_05_eA"
            case 0xFD9614F2u:  // "saw_path_06_eA"
            case 0x452A7397u:  // "saw_path_07_eA"
            case 0x1D4963C1u:  // "saw_path_08_eA"
            case 0xA5F504A4u:  // "saw_path_09_eA"
            case 0xE59D629Eu:  // "saw_path_10_eA"
            case 0x5D2105FBu:  // "saw_path_11_eA"
            case 0x4F94AA15u:  // "saw_path_12_eA"
            case 0xF728CD70u:  // "saw_path_13_eA"
            case 0x6AFFF5C9u:  // "saw_path_14_eA"
            case 0xD24392ACu:  // "saw_path_15_eA"
            case 0xC0F63D42u:  // "saw_path_16_eA"
            case 0x784A5A27u:  // "saw_path_17_eA"
            case 0x20294A71u:  // "saw_path_18_eA"
            case 0x98952D14u:  // "saw_path_19_eA"
            case 0xA23D184Eu:  // "saw_path_20_eA"
                SawPath_Register(obj, arg0 + 0xCD8, 0);
                break;
            case 0xA898A643u:  // "saw_path_01_mA"
            case 0xBA2D09ADu:  // "saw_path_02_mA"
            case 0x02916EC8u:  // "saw_path_03_mA"
            case 0x9F465671u:  // "saw_path_04_mA"
            case 0x27FA3114u:  // "saw_path_05_mA"
            case 0x354F9EFAu:  // "saw_path_06_mA"
            case 0x8DF3F99Fu:  // "saw_path_07_mA"
            case 0xD590E9C9u:  // "saw_path_08_mA"
            case 0x6D2C8EACu:  // "saw_path_09_mA"
            case 0x2D44E896u:  // "saw_path_10_mA"
            case 0x95F88FF3u:  // "saw_path_11_mA"
            case 0x874D201Du:  // "saw_path_12_mA"
            case 0x3FF14778u:  // "saw_path_13_mA"
            case 0xA2267FC1u:  // "saw_path_14_mA"
            case 0x1A9A18A4u:  // "saw_path_15_mA"
            case 0x082FB74Au:  // "saw_path_16_mA"
            case 0xB093D02Fu:  // "saw_path_17_mA"
            case 0xE8F0C079u:  // "saw_path_18_mA"
            case 0x504CA71Cu:  // "saw_path_19_mA"
            case 0x6AE49246u:  // "saw_path_20_mA"
                SawPath_Register(obj, arg0 + 0xCD8, 1);
                break;
            case 0xD5EF5206u:  // "saw_path_01_hA"
            case 0xC75AFDE8u:  // "saw_path_02_hA"
            case 0x7FE69A8Du:  // "saw_path_03_hA"
            case 0xE231A234u:  // "saw_path_04_hA"
            case 0x5A8DC551u:  // "saw_path_05_hA"
            case 0x48386ABFu:  // "saw_path_06_hA"
            case 0xF0840DDAu:  // "saw_path_07_hA"
            case 0xA8E71D8Cu:  // "saw_path_08_hA"
            case 0x105B7AE9u:  // "saw_path_09_hA"
            case 0x50331CD3u:  // "saw_path_10_hA"
            case 0xE88F7BB6u:  // "saw_path_11_hA"
            case 0xFA3AD458u:  // "saw_path_12_hA"
            case 0x4286B33Du:  // "saw_path_13_hA"
            case 0xDF518B84u:  // "saw_path_14_hA"
            case 0x67EDECE1u:  // "saw_path_15_hA"
            case 0x7558430Fu:  // "saw_path_16_hA"
            case 0xCDE4246Au:  // "saw_path_17_hA"
            case 0x9587343Cu:  // "saw_path_18_hA"
            case 0x2D3B5359u:  // "saw_path_19_hA"
            case 0x17936603u:  // "saw_path_20_hA"
                SawPath_Register(obj, arg0 + 0xCD8, 2);
                break;
            }
        }
    }
}

// 0x800A1850
// Moves the arm prop to the target's position shifted by lbl_805FDE78 in x, marks it, and starts its
// anim clip 0xECFDEE97.
void CastleSaw_PlaceArm(u8* p, u8* target) {
    u8* tpos = *(u8**)(target + 0x4);
    u8* arm = *(u8**)(p + 0xCD4);
    f32 x = *(f32*)(tpos + 0x0);
    f32 y = *(f32*)(tpos + 0x4);
    f32 z = *(f32*)(tpos + 0x8);
    u8* xf = *(u8**)(arm + 0x4);
    *(f32*)(xf + 0x0) = lbl_805FDE78 + x;
    *(f32*)(xf + 0x4) = y;
    *(f32*)(xf + 0x8) = z;
    SetMoveFlags(arm);
    u8* arm2 = *(u8**)(p + 0xCD4);
    u8* o = (*(VFnRetPtr*)(*(u8**)arm2 + 0xC))(arm2);
    if (o != NULL) {
        o = (*(VFnRetPtr*)(*(u8**)arm2 + 0xC))(arm2);
        *(u32*)(o + 0x8) |= 2;
    }
    *(u32*)(*(u8**)(arm2 + 0x4) + 0x20) |= 2;
    u8* d = *(u8**)(*(u8**)(p + 0xCD4) + 0x9C);
    if (d != NULL) {
        u8* set = *(u8**)(d + 0x48);
        if (set != NULL) {
            PropPlayAnim(*(u8**)(p + 0xCD4), AnimSetFindClip(set, (s32)0xECFDEE97u), 0, 1);
        }
    }
}
}

// 0x800A19B0
extern "C" void CastleSaw_StartMusic(void) {
    app_PlayMusic(0x8D4B9D04, lbl_805FDE50);
}

// 0x800A1BE4
extern "C" void CastleSaw_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x800A23E4
extern "C" f32 CastleSaw_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0xCF4);
}

extern "C" {
// 0x800A2AEC
// Red-black insert fixup: colours node red, then recolours/rotates up the tree until the parent is
// black or the root is reached, and finally paints the (possibly new) root black.
void CastleSaw_TreeInsertFixup(u8* node, u8* root) {
    NodeSetRed(node);
    while (node != root && NodeIsRed(NodeParent(node))) {
        u8* p = NodeParent(node);
        u8* g = NodeParent(p);
        u8* uncle = NodeLeft(g);
        if (p == uncle) {
            uncle = NodeRight(g);
            if (uncle != NULL && NodeIsRed(uncle)) {
                NodeSetBlack(p);
                NodeSetBlack(uncle);
                node = NodeParent(NodeParent(node));
                NodeSetRed(node);
                continue;
            }
            u8* sib = NodeRight(p);
            if (node == sib) {
                node = p;
                if (root == p) root = sib;
                NodeRotateLeft(p, sib);
            }
            NodeSetBlack(NodeParent(node));
            u8* g2 = NodeParent(NodeParent(node));
            NodeSetRed(g2);
            u8* l = NodeLeft(g2);
            if (root == g2) root = l;
            NodeRotateRight(g2, l);
        } else {
            if (uncle != NULL && NodeIsRed(uncle)) {
                NodeSetBlack(p);
                NodeSetBlack(uncle);
                node = NodeParent(NodeParent(node));
                NodeSetRed(node);
                continue;
            }
            u8* sib = NodeLeft(p);
            if (node == sib) {
                node = p;
                if (root == p) root = sib;
                NodeRotateRight(p, sib);
            }
            NodeSetBlack(NodeParent(node));
            u8* g2 = NodeParent(NodeParent(node));
            NodeSetRed(g2);
            u8* r = NodeRight(g2);
            if (root == g2) root = r;
            NodeRotateLeft(g2, r);
        }
    }
    NodeSetBlack(root);
}

// 0x800A2E70
// Frees every node of the tree rooted at tree+8 (post-order, children first).
void CastleSaw_TreeFreeAll(void* unused, u8* tree) {
    if (tree != NULL) {
        u8* root = *(u8**)(tree + 0x8);
        if (root != NULL) CastleSaw_TreeFreeSubtree(tree + 0x4, root);
    }
}

// 0x800A3188
// Recursively frees the subtree at `node`: left child, right child, then the node itself.
void CastleSaw_TreeFreeSubtree(u8* self, u8* node) {
    u8* l = *(u8**)(node + 0x0);
    if (l != NULL) CastleSaw_TreeFreeSubtree(self, l);
    u8* r = *(u8**)(node + 0x4);
    if (r != NULL) CastleSaw_TreeFreeSubtree(self, r);
    operator_delete(node);
}

// 0x800A355C
// Init: base init, picks a linked object from the tree, binds it, resets the anim-state flag.
void SawTrack_BindPath(u8* arg0) {
    f32 vec[3];
    u8* out[2];

    TrackPiece_Activate(arg0);
    u8* link = *(u8**)(arg0 + 0x9C);
    u32 key = link ? *(u32*)(link + 0x8) : 0;
    u8* obj = CastleSaw_PickRandomPath(gSawPathTree, key);
    *(u8**)(arg0 + 0x2A4) = obj;
    if (obj != NULL) {
        vec[2] = lbl_805FDE90;
        vec[1] = lbl_805FDE90;
        vec[0] = lbl_805FDE90;
        Entity_AttachToBone(arg0, *(u8**)(arg0 + 0x2A4), 0x206114EFu, vec, 0);
        SawPath_PlaceAt(*(u8**)(arg0 + 0x2A4), arg0);
    }
    CastleSaw_TreeEqualRange(out, gSawObstacleTree, &lbl_805F8B38);
    u8* r = (*(VFnRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
    *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 0;
    if (fn_8006FBDC() != NULL) {
        CastleSaw_PlaceArm(fn_8006FBDC(), arg0);
    }
}

// 0x800A36E8
// Teardown: plays the clip from the anim set, flags the component, releases the linked object.
void SawTrack_ReleasePath(u8* arg0) {
    u8* link = *(u8**)(arg0 + 0x9C);
    if (link != NULL) {
        u8* set = *(u8**)(link + 0x48);
        if (set != NULL) {
            PropPlayAnim(arg0, AnimSetFindClip(set, (s32)0xECFDEE97u), 0, 1);
            u8* r = (*(VFnRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
            *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 1;
        }
    }
    u8* obj = *(u8**)(arg0 + 0x2A4);
    if (obj != NULL) {
        Entity_Detach(arg0, obj);
        SawPath_ReleaseObstacles(*(u8**)(arg0 + 0x2A4));
    }
    TrackPiece_Deactivate(arg0);
}

// 0x800A381C
// Update: sets flag 1 on each list item's transform, runs base + virtual update, clears the flag.
void SawTrack_Update(u8* arg0, f32 dt) {
    for (u8* n = *(u8**)(arg0 + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* item = *(u8**)(n + 0x4);
        if (item != NULL) {
            u8* t = *(u8**)(item + 0x4);
            *(u32*)(t + 0x20) |= 1;
        }
    }
    Prop_Update(arg0, dt);
    (*(VFnDelta*)(*(u8**)arg0 + 0x74))(arg0, dt);
    for (u8* n = *(u8**)(arg0 + 0xB0); n != NULL; n = *(u8**)(n + 0x8)) {
        u8* item = *(u8**)(n + 0x4);
        if (item != NULL) {
            u8* t = *(u8**)(item + 0x4);
            *(u32*)(t + 0x20) &= ~1u;
        }
    }
}

// 0x800A39A4
// Sorts the entries (0xC8 bytes each) of the table at +0x98 into three index lists by name hash:
// list at +0x298 (count +0x268), list at +0x270 (count +0x264), list at +0x2C0 (count +0x26C).
void SawPath_SortEntries(u8* p) {
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(p + 0x94)) {
        u32 h = *(u32*)(*(u8**)(p + 0x98) + off);
        switch (h) {
        case 0x1DF09979:
        case 0x4638E534:
        case 0x4F8EA91F:
        case 0x48E36D06:
        case 0x313FD5A2:
        case 0x38899989:
        case 0xD1EA3CBC:
        case 0xD687F8A5:
        case 0xA6ED0C2A:
        case 0xA180C833:
            *(s32*)(p + *(s32*)(p + 0x268) * 4 + 0x298) = i;
            *(s32*)(p + 0x268) = *(s32*)(p + 0x268) + 1;
            break;
        case 0x4E0165E5:
        case 0x47B729CE:
        case 0x39065573:
        case 0x40DAEDD7:
        case 0x30B01958:
        case 0xD9D3BC6D:
        case 0xEC2C42BB:
        case 0xDEBE7874:
        case 0xAED48CFB:
        case 0xA9B948E2:
            *(s32*)(p + *(s32*)(p + 0x264) * 4 + 0x270) = i;
            *(s32*)(p + 0x264) = *(s32*)(p + 0x264) + 1;
            break;
        case 0x56321026:
        case 0x515FD43F:
        case 0x2658E4A9:
        case 0x213520B0:
        case 0xC1E0C9AE:
        case 0x14B60A4E:
        case 0xC8568585:
        case 0xB83C710A:
        case 0xBF51B513:
        case 0xB6E7F938:
            *(s32*)(p + *(s32*)(p + 0x26C) * 4 + 0x2C0) = i;
            *(s32*)(p + 0x26C) = *(s32*)(p + 0x26C) + 1;
            break;
        }
        off += 0xC8;
        i += 1;
    }
}

// 0x800A3CAC
// Looks up each 0xC8-byte record's key in the tree; on the first hit inserts a value there.
// Then finishes with SawPath_SortEntries and clears flags on the prop.
void SawPath_Register(u8* arg0, u8* arg1, s32 arg2) {
    struct { s32 key; u8* obj; } sp10[3];
    void* spC;
    u8 sp8, sp9;

    u8* end = arg1 + 4;
    s32 count = *(s32*)(arg0 + 0x94);
    for (s32 i = 0, off = 0; i < count; i++, off += 0xC8) {
        u8* tbl = *(u8**)(arg0 + 0x98);
        u8* best = end;
        u8* cur = *(u8**)(arg1 + 4);
        while (cur != NULL) {
            if (*(u32*)(cur + 0xC) >= *(u32*)(tbl + off)) {
                best = cur;
                cur = *(u8**)(cur + 0x0);
            } else {
                cur = *(u8**)(cur + 0x4);
            }
        }
        if (best == end || *(u32*)(tbl + off) < *(u32*)(best + 0xC)) best = end;
        if (best != end) {
            sp10[0].key = arg2;
            sp10[0].obj = arg0;
            sp10[1].key = arg2;
            sp10[1].obj = arg0;
            sp10[2].key = arg2;
            sp10[2].obj = arg0;
            u8* node = best + 0x10;
            u8* hint = SawPathTree_FindInsertPos(node, &sp10[0].key, &spC, &sp8, &sp9);
            SawPathTree_InsertNode(node, hint, sp8, sp9, sp10);
            break;
        }
    }
    SawPath_SortEntries(arg0);
    *(u32*)(arg0 + 0x15C) |= 0x400000;
    if ((*(VFnRetPtr*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* r = (*(VFnRetPtr*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(r + 0x8) &= ~2u;
    }
    u8* t = *(u8**)(arg0 + 0x4);
    *(u32*)(t + 0x20) &= ~3u;
}

// 0x800A3E08
// Copies position (3 floats) and orientation (4 floats) from arg1's transform into arg0's,
// marks it dirty, syncs the entity, then runs AttachedEffects_Update and SawPath_AssignObstacles.
void SawPath_PlaceAt(u8* arg0, u8* arg1) {
    u8* src = *(u8**)(arg1 + 0x4);
    u8* dst = *(u8**)(arg0 + 0x4);
    *(f32*)(dst + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(dst + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(dst + 0x8) = *(f32*)(src + 0x8);
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    src = *(u8**)(arg1 + 0x4);
    dst = *(u8**)(arg0 + 0x4);
    *(f32*)(dst + 0xC) = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u8*)(arg0 + 0x364) = 1;
    EntitySyncTransform(arg0, 0);
    AttachedEffects_Update(arg0 + 0x94, arg0);
    SawPath_AssignObstacles(arg0, arg1);
}

// 0x800A3F2C
// For each of three groups, looks up the saw-type hash in the tree and assigns the first matching
// unclaimed entry to every slot (flag byte at +0x264 clear), then sorts the +0x338 entries by x.
void SawPath_AssignObstacles(u8* arg0, u8* arg1) {
    (void)arg1;
    u8* tree = gSawObstacleTree;
    u8* slotBase = arg0;
    u8* countBase = arg0;
    for (s32 g = 0; g < 3; g++, countBase += 4, slotBase += 0x28) {
        u32 key = 0;
        switch (g) {
        case 0: key = kHashSawObstacle01A; break;
        case 1: key = kHashSawSlow01A; break;
        case 2: key = kHashSawGate01A; break;
        }
        u8* slot = slotBase;
        for (s32 j = 0; j < *(s32*)(countBase + 0x264); j++, slot += 4) {
            u8* range[2];
            CastleSaw_TreeEqualRange(range, tree, &key);
            u8* node = range[0];
            u8* endNode = range[1];
            while (node != endNode) {
                u8* obj = *(u8**)(node + 0x10);
                if (*(u8*)(obj + 0x264) == 0) {
                    *(u8**)(slot + 0x2E8) = obj;
                    (*(VFnSelf*)(*(u8**)obj + 0xBC))(obj);
                    break;
                }
                // advance to the next node
                u8* right = *(u8**)(node + 0x4);
                if (right != NULL) {
                    u8* n = right;
                    while (*(u8**)n != NULL) n = *(u8**)n;
                    node = n;
                } else {
                    u8* parent = (u8*)((uintptr_t)*(u8**)(node + 0x8) & ~(uintptr_t)1);
                    while (node != *(u8**)parent) {
                        node = parent;
                        parent = (u8*)((uintptr_t)*(u8**)(node + 0x8) & ~(uintptr_t)1);
                    }
                    node = parent;
                }
            }
        }
    }

    // sort the +0x338 entries (and their +0x2C0 indices) ascending by x of entry->+4
    u8* pi = arg0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x26C); i++, pi += 4) {
        f32* v = *(f32**)(*(u8**)(pi + 0x338) + 0x4);
        f32 mx = v[0], my = v[1], mz = v[2];
        u8* pj = arg0 + (i + 1) * 4;
        for (s32 j = i + 1; j < *(s32*)(arg0 + 0x26C); j++, pj += 4) {
            u8* ent = *(u8**)(pj + 0x338);
            f32* w = *(f32**)(ent + 0x4);
            f32 x = w[0], y = w[1], z = w[2];
            if (x < mx) {
                u8* tmp = *(u8**)(pi + 0x338);
                mx = x;
                *(u8**)(pi + 0x338) = ent;
                *(u8**)(pj + 0x338) = tmp;
                s32 t = *(s32*)(pi + 0x2C0);
                my = y;
                *(s32*)(pi + 0x2C0) = *(s32*)(pj + 0x2C0);
                mz = z;
                *(s32*)(pj + 0x2C0) = t;
            }
        }
        (void)my;
        (void)mz;
    }
    *(s32*)(arg0 + 0x360) = 0;
}

// 0x800A415C
// Update: base update, then for each slot places its object at the record's position, marks the
// transform dirty and syncs it.
void SawPath_Update(u8* arg0, f32 dt) {
    Prop_Update(arg0, dt);
    u8* slotBase = arg0;
    u8* countBase = arg0;
    for (s32 g = 0; g < 3; g++, countBase += 4, slotBase += 0x28) {
        u8* slot = slotBase;
        for (s32 j = 0; j < *(s32*)(countBase + 0x264); j++, slot += 4) {
            u8* obj = *(u8**)(slot + 0x2E8);
            u8* t = *(u8**)(obj + 0x4);
            u8* rec = *(u8**)(arg0 + 0x98) + *(s32*)(slot + 0x270) * 0xC8;
            *(f32*)(t + 0x0) = *(f32*)(rec + 0x5C);
            *(f32*)(t + 0x4) = *(f32*)(rec + 0x60);
            *(f32*)(t + 0x8) = *(f32*)(rec + 0x64);
            *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
            EntitySyncTransform(*(u8**)(slot + 0x2E8), 0);
        }
    }
}

// Tears down the three sub-object slots: each slot's object gets its virtual 0xC0 call and is
// cleared. The vtable at +0x0 is used to fetch the owned child before the flag at +0x8 is cleared.
// 0x800A424C
void SawPath_ReleaseObstacles(u8* arg0) {
    if ((*(PtrRetFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* o = (*(PtrRetFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(o + 0x8) &= ~2;
    }
    u8* t4 = *(u8**)(arg0 + 0x4);
    *(s32*)(t4 + 0x20) &= ~2;
    *(u8*)(arg0 + 0x364) = 0;
    for (s32 i = 0; i < 3; i++) {
        u8* base = arg0 + 0x28 * i;
        for (s32 j = 0; j < *(s32*)(arg0 + 4 * i + 0x264); j++) {
            u8* obj = *(u8**)(base + 4 * j + 0x2E8);
            (*(VoidFn*)(*(u8**)obj + 0xC0))(obj);
            *(u8**)(base + 4 * j + 0x2E8) = NULL;
        }
    }
}

// 0x800A4EE4
// Picks a random active object (byte +0x364 == 0) from the inner tree of the entry with key
// arg1 in the tree arg0 (node: left +0, right +4, parent +8, key +0xC, inner tree +0x10).
// Returns NULL when there is no such entry or no active object.
u8* CastleSaw_PickRandomPath(u8* arg0, u32 arg1) {
    u8* hdr = arg0 + 4;
    u8* best = hdr;
    for (u8* n = *(u8**)(arg0 + 4); n != NULL;) {
        if (*(u32*)(n + 0xC) >= arg1) {
            best = n;
            n = *(u8**)(n + 0x0);
        } else {
            n = *(u8**)(n + 0x4);
        }
    }
    if (best == hdr || arg1 < *(u32*)(best + 0xC)) best = hdr;
    s32 count = 0;
    s32 key = CastleSaw_RollPathDifficulty();
    u8* range[2];
    SawPathTree_EqualRange(range, best + 0x10, &key);
    for (u8* n = range[0]; n != range[1]; n = TreeNext(n)) {
        if (*(u8*)(*(u8**)(n + 0x10) + 0x364) == 0) count++;
    }
    if (count == 0) return NULL;
    u32 pick = RandomU32() % (u32)count;
    SawPathTree_EqualRange(range, best + 0x10, &key);
    s32 idx = 0;
    for (u8* n = range[0]; n != range[1]; n = TreeNext(n)) {
        u8* obj = *(u8**)(n + 0x10);
        if (*(u8*)(obj + 0x364) == 0) {
            if (idx == (s32)pick) return obj;
            idx++;
        }
    }
    return NULL;
}

// 0x800A5164
// Weighted random pick of 0, 1 or 2 using three weights chosen by Experiment_GetGrade() (a 0..3
// selector, argument ignored): roll in [0, w0+w1+w2); below w0 -> 0, else 1 or 2 by w1.
s32 CastleSaw_RollPathDifficulty(void) {
    s32 w0 = 0, w1 = 0, w2 = 0;
    const s32* t = NULL;
    switch (Experiment_GetGrade(NULL)) {
        case 0: t = lbl_80346A78; break;
        case 1: t = lbl_80346A84; break;
        case 2: t = lbl_80346A90; break;
        case 3: t = lbl_80346A9C; break;
    }
    if (t != NULL) {
        w0 = t[0];
        w1 = t[1];
        w2 = t[2];
    }
    s32 roll = (s32)(RandomU32() % (u32)(w2 + (w0 + w1)));
    if (roll < w0) {
        return 0;
    }
    s32 r4 = roll - w0;
    u32 ca = (u32)r4 >= (u32)w1;
    return (s32)(((u32)w1 >> 31) - ((u32)r4 >> 31) - 1 + ca) + 2;
}

// 0x800A5C2C
// Sets the two flag bytes at +0x264/+0x265, ORs 2 into the record returned by the slot-0xC virtual (when
// the slot-0xC check says yes), ORs 2 into +0x20 of the sub-object at +4, and ORs 0x600000 into +0x15C.
void SawObstacle_Activate(u8* p) {
    *(u8*)(p + 0x264) = 1;
    *(u8*)(p + 0x265) = 1;
    if ((*(VFnS32*)(*(u8**)p + 0xC))(p) != 0) {
        u8* rec = (*(VFnPtr*)(*(u8**)p + 0xC))(p);
        *(s32*)(rec + 0x8) |= 2;
    }
    u8* sub = *(u8**)(p + 0x4);
    *(s32*)(sub + 0x20) |= 2;
    *(s32*)(p + 0x15C) |= 0x600000;
}

// 0x800A65AC
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* SawBlade_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800A6630
// Resets the global float state, stops the handle at +0x28C and clears the widget value at +0x94.
void SawBlade_Shutdown(u8* arg0) {
    KPADSetHoriParam(0, lbl_805FDEB0, lbl_805FDEB4);
    SoundVoiceHandle_Release(*(s32*)(arg0 + 0x28C));
    u8* p = arg0 + 0x94;
    fn_801ECD1C(p, (s32)(u32)AttachedEffects_FindRecord(p, 0xAEB44737U), 0);
}

// 0x800A6694
// Creates the voice SFX handle gVoiceSfxHandle once, then plays the cue and stores its
// handle at +0x28C.
s32 SawBlade_StartSound(u8* arg0) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) {
            v = (void*)AudioListeners_Reset((u8*)v);
        }
        gVoiceSfxHandle = v;
    }
    s32 handle = PlaySound(0xF03E563E, 0, 0, 0, 0, 0);
    *(s32*)(arg0 + 0x28C) = handle;
    return handle;
}

// 0x800A6704
// Sets up the camera/target object at +4 of arg0 from the entity arg1: position = entity
// position (+ (0,0,1)), orientation = look-at of the entity's vector (via vtable slots at
// *(arg1+0xD4) 0x20/0x24/0x28), marks it dirty, copies the position into +0x278 and clears
// the state fields; finally sets KPADSetHoriParam(0, 0.1, 0.8).
void SawBlade_Place(u8* arg0, u8* arg1) {
    f32 off[3] = {0.0f, 0.0f, 1.0f};
    f32 pos[3], dir[3], quat[4], a[3], b[3];
    u8* vt = *(u8**)(arg1 + 0xD4);
    ClipRingPoint(pos, arg1);
    f32 px = pos[0] + off[0];
    f32 py = pos[1] + off[1];
    f32 pz = pos[2] + off[2];
    u8* p = *(u8**)(arg0 + 4);
    *(f32*)(p + 0x0) = px;
    *(f32*)(p + 0x4) = py;
    *(f32*)(p + 0x8) = pz;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    (*(VCallOut*)(*(u8**)(arg1 + 0xD4) + 0x28))(dir, arg1);
    a[0] = dir[1];
    a[1] = -dir[0];
    a[2] = dir[2];
    b[0] = 0.0f;
    b[1] = 0.0f;
    b[2] = 1.0f;
    fn_801458B0(quat, a, b);
    p = *(u8**)(arg0 + 4);
    *(f32*)(p + 0xC) = quat[0];
    *(f32*)(p + 0x10) = quat[1];
    *(f32*)(p + 0x14) = quat[2];
    *(f32*)(p + 0x18) = quat[3];
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(f32*)(arg0 + 0x26C) = 0.0f;
    p = *(u8**)(arg0 + 4);
    *(f32*)(arg0 + 0x278) = *(f32*)(p + 0x0);
    *(f32*)(arg0 + 0x27C) = *(f32*)(p + 0x4);
    *(f32*)(arg0 + 0x280) = *(f32*)(p + 0x8);
    *(f32*)(arg0 + 0x264) = 0.0f;
    *(u8*)(arg0 + 0x274) = 0;
    KPADSetHoriParam(0, 0.1f, 0.8f);
}

// 0x800A68F8
// Aim-minigame power meter: the value at +0x264 drains over time (or is held up while the button is
// held or it is below the floor), is clamped to the per-mode tables, then drives the aimed
// object's transform: a rotation about the axis perpendicular to its direction and a position offset.
void SawBlade_UpdatePower(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    (void)arg2;
    f32 floorVal = *(f32*)(arg0 + 0x264);
    s32 idx = Experiment_GetGrade(arg0);
    if (floorVal > lbl_80346AC8[idx]) {
        idx = Experiment_GetGrade(NULL);
        floorVal = lbl_80346AC8[idx];
    }
    if (*(u8*)(arg0 + 0x274) != 0) {
        idx = Experiment_GetGrade(NULL);
        *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) - farg0 * lbl_80346AE8[idx];
        idx = Experiment_GetGrade(NULL);
        if (floorVal > lbl_80346AD8[idx]) {
            idx = Experiment_GetGrade(NULL);
            floorVal = lbl_80346AD8[idx];
        }
    } else {
        *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) - 10.0f * farg0;
    }
    if (*(f32*)(arg0 + 0x264) < floorVal) {
        *(f32*)(arg0 + 0x264) = floorVal;
    }
    BOOL held = PadButtonHeld(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0x108F);
    s32 charge = 0;
    if (held != 0) {
        charge = 1;
    } else {
        idx = Experiment_GetGrade(NULL);
        if (*(f32*)(arg0 + 0x264) < lbl_80346AC8[idx]) charge = 1;
    }
    if (charge != 0) {
        if (0.0f == *(f32*)(arg0 + 0x264)) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0xC34E71F0u, 0, 0, 0, 0, 0);
        }
        idx = Experiment_GetGrade(NULL);
        *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) + farg0 * lbl_80346AA8[idx];
        idx = Experiment_GetGrade(NULL);
        if (*(f32*)(arg0 + 0x264) >= ((f32*)kSawBladeMaxPower)[idx]) {
            idx = Experiment_GetGrade(NULL);
            *(f32*)(arg0 + 0x264) = ((f32*)kSawBladeMaxPower)[idx];
        }
    }
    u8* vt = *(u8**)(arg1 + 0xD4);
    f32 step = *(f32*)(arg0 + 0x264) * farg0;
    f32 dir[3];
    (*(VFnOutSelf*)(vt + 0x28))(dir, arg1);
    (*(VFnF32*)(*(u8**)(arg1 + 0xD4) + 0x1C))(arg1, step);
    f32 from[3];
    f32 to[3];
    f32 quat[4];
    from[0] = dir[1];
    from[1] = -dir[0];
    from[2] = dir[2];
    to[0] = 0.0f;
    to[1] = 0.0f;
    to[2] = 1.0f;
    fn_801458B0(quat, from, to);
    u8* xf = *(u8**)(arg0 + 0x4);
    *(f32*)(xf + 0xC) = quat[0];
    *(f32*)(xf + 0x10) = quat[1];
    *(f32*)(xf + 0x14) = quat[2];
    *(f32*)(xf + 0x18) = quat[3];
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    f32 spin = SawBlade_ReadTilt();
    *(f32*)(arg0 + 0x268) = spin;
    idx = Experiment_GetGrade(NULL);
    f32 ratio = *(f32*)(arg0 + 0x264) / ((f32*)kSawBladeMaxPower)[idx];
    f32 lo = 0.1f;
    if (ratio >= 0.1f) lo = ratio;
    f32 hi = 0.8f;
    if (!(lo > 0.8f)) hi = lo;
    f32 ang = *(f32*)(arg0 + 0x26C) + farg0 * (*(f32*)(arg0 + 0x268) * ((hi - 0.1f) / 0.7f));
    *(f32*)(arg0 + 0x26C) = ang;
    f32 c1 = 7.0f;
    if (!(ang > 7.0f)) c1 = ang;
    *(f32*)(arg0 + 0x26C) = c1;
    f32 c2 = -7.0f;
    if (c1 >= -7.0f) c2 = c1;
    *(f32*)(arg0 + 0x26C) = c2;
    // axis = dir x (0,0,1), normalized
    f32 ax = dir[1] * 1.0f - dir[2] * 0.0f;
    f32 ay = dir[2] * 0.0f - dir[0] * 1.0f;
    f32 az = dir[0] * 0.0f - dir[1] * 0.0f;
    f32 len2 = az * az + (ax * ax + ay * ay);
    f32 nx, ny, nz;
    if (0.0f == len2) {
        nz = 0.0f;
        ny = 0.0f;
        nx = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        nx = ax * inv;
        ny = ay * inv;
        nz = az * inv;
    }
    f32 sx = nx * c2;
    f32 sy = ny * c2;
    f32 sz = nz * c2;
    f32 base[3];
    ClipRingPoint(base, arg1);
    xf = *(u8**)(arg0 + 0x4);
    *(f32*)(arg0 + 0x278) = *(f32*)(xf + 0x0);
    f32 px = sx + base[0];
    f32 py = sy + base[1];
    f32 pz = sz + base[2];
    *(f32*)(arg0 + 0x27C) = *(f32*)(xf + 0x4);
    *(f32*)(arg0 + 0x280) = *(f32*)(xf + 0x8);
    *(f32*)(xf + 0x0) = px + 0.0f;
    *(f32*)(xf + 0x4) = py + 0.0f;
    *(f32*)(xf + 0x8) = pz + 1.0f;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    EntitySyncTransform(arg0, 0);
    AttachedEffects_Update(arg0 + 0x94, arg0);
    if (*(f32*)(arg0 + 0x264) < 0.2f) {
        *(s32*)(arg0 + 0x288) = 3;
    } else if (*(u8*)(arg0 + 0x274) != 0) {
        *(s32*)(arg0 + 0x288) = 1;
    } else {
        *(s32*)(arg0 + 0x288) = 0;
    }
    idx = Experiment_GetGrade(NULL);
    gSawBladePowerFraction = *(f32*)(arg0 + 0x264) / ((f32*)kSawBladeMaxPower)[idx];
}

// 0x800A6F00
// Reads the current history entry (0x84-byte ring at +4) of the controller selected by gScriptCtx+0x38,
// takes -value at +0x14 clamped to [-1, 1], and returns the signed table value of the highest threshold
// in lbl_80346B68 that its magnitude exceeds (0 if none). Returns 0 with no history.
f32 SawBlade_ReadTilt(void) {
    f32 sp[6];
    u8* ctl = WiiInputHistory_Get(*(s32*)(gScriptCtx + 0x38));
    if (*(s32*)(ctl + 0x14) == 0) {
        return 0.0f;
    }
    s32 head = *(s32*)(ctl + 0x10);
    s32 cap = *(s32*)(ctl + 0xC);
    u8* e = *(u8**)(ctl + 0x4) + (head % cap) * 0x84;
    f32 y = *(f32*)(e + 0x14);
    f32 x = *(f32*)(e + 0x10);
    f32 neg = -y;
    f32 z = *(f32*)(e + 0xC);
    sp[0] = z;
    sp[1] = x;
    sp[2] = y;
    sp[3] = z;
    sp[4] = x;
    sp[5] = y;
    f32 c = -1.0f;
    if (!(neg < -1.0f)) c = neg;
    f32 v = 1.0f;
    if (!(c > 1.0f)) v = c;
    f32 r = 0.0f;
    for (s32 i = 8; i >= 0; i--) {
        if ((f32)fabs(v) > lbl_80346B68[i]) {
            r = lbl_80346B8C[i];
            break;
        }
    }
    if (v < 0.0f) r = -r;
    return r;
}

// 0x800A7020
void SawBlade_Update(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    SawBlade_UpdatePower(arg0, arg1, arg2, farg0);
    SawBlade_CheckObstacles(arg0, arg1);
}

// 0x800A7064
// Per-frame update: the timer at +0x264 falls by 100*dt (min 0) and shifts the x position of
// the object at +4 by timer*dt (old position saved to +0x278..); then syncs the transform and
// advances the gauge at +0x270 by dt * (timer / table[Experiment_GetGrade()]).
void SawBlade_UpdateOnArm(u8* arg0, f32 farg0) {
    *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) - 100.0f * farg0;
    if (*(f32*)(arg0 + 0x264) < 0.0f) {
        *(f32*)(arg0 + 0x264) = 0.0f;
    }
    u8* p = *(u8**)(arg0 + 4);
    f32 x = *(f32*)(p + 0x0);
    f32 y = *(f32*)(p + 0x4);
    f32 z = *(f32*)(p + 0x8);
    f32 nx = *(f32*)(arg0 + 0x264) * farg0 + x;
    *(f32*)(arg0 + 0x278) = x;
    *(f32*)(arg0 + 0x27C) = *(f32*)(p + 0x4);
    *(f32*)(arg0 + 0x280) = *(f32*)(p + 0x8);
    *(f32*)(p + 0x0) = nx;
    *(f32*)(p + 0x4) = y;
    *(f32*)(p + 0x8) = z;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    EntitySyncTransform(arg0, 0);
    AttachedEffects_Update(arg0 + 0x94, arg0);
    gSawBladePowerFraction = *(f32*)(arg0 + 0x264) / ((f32*)kSawBladeMaxPower)[Experiment_GetGrade(NULL)];
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 step = dt * (*(f32*)(arg0 + 0x264) / ((f32*)kSawBladeMaxPower)[Experiment_GetGrade(NULL)]);
    *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x270) + step;
    u8* r = (*(VCallRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
    AnimPlayer_SetTimeFraction(r, *(f32*)(arg0 + 0x270));
}
}

// 0x800A71C8
extern "C" void SawBlade_SendEvent(u8* a3, s32 a4) {
    EventSend(gEventMgr, a3, (void*)0, a4, 0, 0, 1, 0);
}

extern "C" {
// 0x800A76B4
// Per-frame update: picks one of three animation clips from the animation set at
// *(arg0+0x9C)+0x48 (hashes 0x3E5CA6BC idle, 0x9A89E014 when +0x268 < 0, 0xD6F786CC otherwise
// when |+0x268| > 0.1 * table[Experiment_GetGrade()]), restarts the animation if it changed, then
// advances the gauge at +0x270 by dt * (+0x264 / table[Experiment_GetGrade()]).
void SawBlade_UpdateAnim(u8* arg0) {
    u8* info = *(u8**)(arg0 + 0x9C);
    void* set = *(void**)(info + 0x48);
    u8 clipA = (u8)AnimSetFindClip(set, (s32)0x3E5CA6BCu);
    u8 clipB = (u8)AnimSetFindClip(set, (s32)0x9A89E014u);
    u8 clipC = (u8)AnimSetFindClip(set, (s32)0xD6F786CCu);
    f32 av = *(f32*)(arg0 + 0x268);
    f32 mag = av < 0.0f ? -av : av;
    u8 clip = clipA;
    if (mag > 0.1f * lbl_80346B8C[Experiment_GetGrade(NULL)]) {
        if (*(f32*)(arg0 + 0x268) < 0.0f) clip = clipB;
        else clip = clipC;
    }
    if (clip != *(u8*)(*(u8**)(arg0 + 4) + 0x39) && *(void**)(info + 0x48) != NULL) {
        PropPlayAnim(arg0, clip, 1, 0);
        u8* r = (*(VCallRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
        *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 1;
    }
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 step = dt * (*(f32*)(arg0 + 0x264) / ((f32*)kSawBladeMaxPower)[Experiment_GetGrade(NULL)]);
    *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x270) + step;
    u8* r2 = (*(VCallRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
    AnimPlayer_SetTimeFraction(r2, *(f32*)(arg0 + 0x270));
}

// 0x800A7828
// When the requested state at +0x288 differs from the current one at +0x284, sends the
// matching cue for the new state to the sub-object at +0x94, then adopts the new state.
void SawBlade_UpdateStateCue(u8* arg0) {
    if (*(s32*)(arg0 + 0x288) == *(s32*)(arg0 + 0x284)) {
        return;
    }
    u8* sub = arg0 + 0x94;
    u32 hash = (u32)AttachedEffects_FindRecord(sub, 0xAEB44737u);
    fn_801ECD1C(sub, (s32)hash, 0);
    switch (*(s32*)(arg0 + 0x288)) {
    case 0:
        AttachedEffects_Start(sub, hash, 0x49D0C130u);
        break;
    case 1:
        AttachedEffects_Start(sub, hash, 0x074B1D43u);
        break;
    case 2:
        AttachedEffects_Start(sub, hash, 0xA42B7C2Cu);
        break;
    default:
        break;
    }
    *(s32*)(arg0 + 0x284) = *(s32*)(arg0 + 0x288);
}

// 0x800A791C
// Returns the value at +0x264 divided by the table entry selected by Experiment_GetGrade.
f32 SawBlade_GetPowerRatio(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    f32 value = *(f32*)(arg0 + 0x264);
    return value / ((f32*)kSawBladeMaxPower)[idx];
}
}

extern "C" {
void CastleSaw_TreeInsertFixup(u8* node, u8* root);                // 0x800A2AEC

void  SawBlade_UpdateOnArm(u8* p, f32 dt);                                // 0x800A7064

void  SawBlade_UpdateNeedle(u8* p);                                        // 0x800A75C8

s32   Skeleton_FindBoneByHash(u8* p, s32 key);                               // 0x8018BDE0

f32   fn_8018BE30(u8* p, f32 t);                                 // 0x8018BE30

u8*   fn_8018C39C(u8* p, s32 idx);                               // 0x8018C39C

s32   fn_80336BF8(u8* file, const char* fmt, ...);               // 0x80336BF8

void  fn_8033B09C(void);                                         // 0x8033B09C

extern u8   __files[];              // 0x803B4978

extern f32  lbl_80346B18[];         // 0x80346B18 (vec3 offset)

extern f32  lbl_803C6C20[];         // 0x803C6C20 (vec3 offset)

extern f32  lbl_805FDE84;           // 0x805FDE84 (time limit)

extern f32  lbl_805FDE88;           // 0x805FDE88 (threshold)

extern s8   lbl_805FB15C;           // 0x805FB15C

void  PathTrackPiece_Init(u8* p);                                                     // 0x800C4118

void CastleSaw_PropMap_Assign(u8* dst, u8* src);  // 0x800A53B8

void CastleSaw_PropMap_CopySubtree(u8* arg0, u8* arg1, u8* arg2, s32 arg3);  // 0x800A5828
}

// Post-order delete of the top four levels of a std::map tree (root = depth 0); children of the
// depth-3 nodes go through CastleSaw_TreeFreeSubtree.
static void EraseSlice(u8* tree, u8* n, s32 depth) {
    if (n == NULL) return;
    for (s32 k = 0; k < 2; k++) {
        u8* c = *(u8**)(n + k * 4);
        if (depth < 3) {
            EraseSlice(tree, c, depth + 1);
        } else if (c != NULL) {
            CastleSaw_TreeFreeSubtree(tree, c);
        }
    }
    operator_delete(n);
}

extern "C" {
// Frees a leaf-level tree node of the camera-shape tree: recurses into its children, then the
// payload and the node (levels 1 to 3 below the root were inlined by the compiler).
static void FreeShapeNodeL3(u8* self, u8* n) {
    if (n == NULL) return;
    u8* c = *(u8**)(n + 0);
    if (c != NULL) {
        CastleSaw_PropMap_DestroyNode(self, c);
    }
    c = *(u8**)(n + 4);
    if (c != NULL) {
        CastleSaw_PropMap_DestroyNode(self, c);
    }
    CastleSaw_TreeFreeAll(self, n + 0xC);
    operator_delete(n);
}

static void FreeShapeNodeL2(u8* self, u8* n) {
    if (n == NULL) return;
    FreeShapeNodeL3(self, *(u8**)(n + 0));
    FreeShapeNodeL3(self, *(u8**)(n + 4));
    CastleSaw_TreeFreeAll(self, n + 0xC);
    operator_delete(n);
}

static void FreeShapeNodeL1(u8* self, u8* n) {
    if (n == NULL) return;
    FreeShapeNodeL2(self, *(u8**)(n + 0));
    FreeShapeNodeL2(self, *(u8**)(n + 4));
    CastleSaw_TreeFreeAll(self, n + 0xC);
    operator_delete(n);
}

// Second tree (rooted at +0x14): the deepest nodes pass their children to CastleSaw_TreeFreeSubtree.
static void FreeIndexNodeD3(u8* self2, u8* n) {
    if (n == NULL) return;
    u8* c = *(u8**)(n + 0);
    if (c != NULL) CastleSaw_TreeFreeSubtree(self2, c);
    c = *(u8**)(n + 4);
    if (c != NULL) CastleSaw_TreeFreeSubtree(self2, c);
    operator_delete(n);
}

static void FreeIndexNodeD2(u8* self2, u8* n) {
    if (n == NULL) return;
    FreeIndexNodeD3(self2, *(u8**)(n + 0));
    FreeIndexNodeD3(self2, *(u8**)(n + 4));
    operator_delete(n);
}

static void FreeIndexNodeD1(u8* self2, u8* n) {
    if (n == NULL) return;
    FreeIndexNodeD2(self2, *(u8**)(n + 0));
    FreeIndexNodeD2(self2, *(u8**)(n + 4));
    operator_delete(n);
}
}

extern "C" {
// 0x800A1F08
// Resets the +0xD00 timer, puts the arm prop at the blade's position plus the lbl_80346B18 offset
// and starts its anim clip 0x0312511A.
void CastleSaw_BeginSuccess(u8* p) {
    *(f32*)(p + 0xD00) = lbl_805FDE40;
    u8* blade = *(u8**)(*(u8**)(p + 0xC8C) + 0x4);
    u8* arm = *(u8**)(p + 0xCD4);
    f32 x = *(f32*)(blade + 0x0);
    f32 y = *(f32*)(blade + 0x4);
    f32 z = *(f32*)(blade + 0x8);
    u8* xf = *(u8**)(arm + 0x4);
    *(f32*)(xf + 0x0) = x + lbl_80346B18[0];
    *(f32*)(xf + 0x4) = y + lbl_80346B18[1];
    *(f32*)(xf + 0x8) = z + lbl_80346B18[2];
    SetMoveFlags(arm);
    u8* d = *(u8**)(*(u8**)(p + 0xCD4) + 0x9C);
    if (d != NULL) {
        u8* set = *(u8**)(d + 0x48);
        if (set != NULL) {
            PropPlayAnim(*(u8**)(p + 0xCD4), AnimSetFindClip(set, 0x0312511A), 0, 1);
        }
    }
}

// 0x800A2020
// Per-frame while the arm is out: counts +0xD00 up (signal at the limit), then either drags the blade
// along with the arm until its anim passes the threshold, or snaps the blade to the arm's bone.
void CastleSaw_UpdateSuccess(u8* p, f32 dt) {
    f32 t = *(f32*)(p + 0xD00) + dt;
    *(f32*)(p + 0xD00) = t;
    if (t >= lbl_805FDE84) {
        GameFlowSignal((s32)0x88C6E941u, 0, 0);
    }
    if (lbl_805FB15C == 0) lbl_805FB15C = 1;
    if (*(u8*)(p + 0xCC8) != 0) {
        SawBlade_UpdateOnArm(*(u8**)(p + 0xC8C), dt);
        SawBlade_UpdateNeedle(*(u8**)(p + 0xC8C));
        u8* bpos = *(u8**)(*(u8**)(p + 0xC8C) + 0x4);
        u8* arm = *(u8**)(p + 0xCD4);
        f32 x = *(f32*)(bpos + 0x0);
        f32 y = *(f32*)(bpos + 0x4);
        f32 z = *(f32*)(bpos + 0x8);
        u8* xf = *(u8**)(arm + 0x4);
        *(f32*)(xf + 0x0) = x + lbl_80346B18[0];
        *(f32*)(xf + 0x4) = y + lbl_80346B18[1];
        *(f32*)(xf + 0x8) = z + lbl_80346B18[2];
        SetMoveFlags(arm);
        u8* arm2 = *(u8**)(p + 0xCD4);
        u8* o = (*(VFnRetPtr*)(*(u8**)arm2 + 0x10))(arm2);
        if (fn_8018BE30(o, lbl_805FDE40) > lbl_805FDE88) {
            *(u8*)(p + 0xCC8) = 0;
            u8* arm3 = *(u8**)(p + 0xCD4);
            u8* bpos2 = *(u8**)(*(u8**)(p + 0xC8C) + 0x4);
            *(f32*)(p + 0xCBC) = *(f32*)(bpos2 + 0x0);
            *(f32*)(p + 0xCC0) = *(f32*)(bpos2 + 0x4);
            *(f32*)(p + 0xCC4) = *(f32*)(bpos2 + 0x8);
            u8* obj = (*(VFnRetPtr*)(*(u8**)arm3 + 0x10))(arm3);
            u8* bone = fn_8018C39C(obj, Skeleton_FindBoneByHash(obj, 0x3FD0CD13));
            *(f32*)(p + 0xCBC) = *(f32*)(p + 0xCBC) - *(f32*)(bone + 0x24);
            *(f32*)(p + 0xCC0) = *(f32*)(p + 0xCC0) - *(f32*)(bone + 0x28);
            *(f32*)(p + 0xCC4) = *(f32*)(p + 0xCC4) - *(f32*)(bone + 0x2C);
        }
    } else {
        u8* arm = *(u8**)(p + 0xCD4);
        u8* obj = (*(VFnRetPtr*)(*(u8**)arm + 0x10))(arm);
        u8* bone = fn_8018C39C(obj, Skeleton_FindBoneByHash(obj, 0x3FD0CD13));
        u8* blade = *(u8**)(p + 0xC8C);
        f32 x = *(f32*)(bone + 0x24) + lbl_803C6C20[0];
        f32 y = *(f32*)(bone + 0x28) + lbl_803C6C20[1];
        u8* xf = *(u8**)(blade + 0x4);
        *(f32*)(xf + 0x0) = x;
        f32 z = *(f32*)(bone + 0x2C) + lbl_803C6C20[2];
        *(f32*)(xf + 0x4) = y;
        *(f32*)(xf + 0x8) = z;
        SetMoveFlags(blade);
    }
}
}

// 0x800A22E8
extern "C" void CastleSaw_BeginFailure(u8* a3) {
    f32 t0 = lbl_805FDE40;
    *(f32*)(a3 + 0xd00) = t0;
}

extern "C" {
// 0x800A23FC
// Destroys a node of the two-tree structure: frees the subtrees at +0 and +4 (each node gives
// its payload at +0xC to CastleSaw_TreeFreeAll before it is deleted), then the second tree rooted at
// +0x14 (its leaves go to CastleSaw_TreeFreeSubtree with self2 = node+0x10), then the node itself.
void CastleSaw_PropMap_DestroyNode(u8* self, u8* node) {
    FreeShapeNodeL1(self, *(u8**)(node + 0));
    FreeShapeNodeL1(self, *(u8**)(node + 4));

    // The asm tests (node + 0xC) and (node + 0x10) against NULL; both are always true.
    u8* root = *(u8**)(node + 0x14);
    if (root != NULL) {
        u8* self2 = node + 0x10;
        FreeIndexNodeD1(self2, *(u8**)(root + 0));
        FreeIndexNodeD1(self2, *(u8**)(root + 4));
        operator_delete(root);
    }
    operator_delete(node);
}

// 0x800A29BC
// std::map-style node insert: allocates a 0x14-byte node under `parent` (left if `left` else right),
// copies the 8-byte value, bumps the count, rebalances via CastleSaw_TreeInsertFixup and optionally records it as root.
u8* CastleSaw_TreeInsertNode(u8* tree, u8* parent, s32 left, s32 setRoot, s32* value) {
    if ((u32)(*(s32*)tree + 0x10000) == 0xFFFFu) {
        fn_80336BF8(__files + 0xA0, "tree::insert length error");
        fn_8033B09C();
    }
    u8* node = (u8*)MemAllocCounted(0x14);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    u8* guard = node;
    *(s32*)(node + 0xC) = value[0];
    *(s32*)(node + 0x10) = value[1];
    *(s32*)(node + 0x4) = 0;
    guard = NULL;
    *(s32*)(node + 0x0) = 0;
    *(u8**)(node + 0x8) = parent;
    if (left != 0) {
        *(u8**)(parent + 0x0) = node;
    } else {
        *(u8**)(parent + 0x4) = node;
    }
    s32 count = *(s32*)tree;
    *(s32*)tree = count + 1;
    CastleSaw_TreeInsertFixup(node, *(u8**)(tree + 0x4));
    if (setRoot != 0) *(u8**)(tree + 0x8) = node;
    if (guard != NULL) operator_delete(guard);
    return node;
}

// 0x800A3638
// Equal-range lookup in a tree: out[0] = first node with key, out[1] = first node past it (or end).
void CastleSaw_TreeEqualRange(u8** out, u8* tree, u32* key) {
    u8* node = *(u8**)(tree + 4);
    u8* upper = tree + 4;
    u32 k = 0;
    while (node != NULL) {
        u32 nk = *(u32*)(node + 0xC);
        k = *key;
        if (k < nk) {
            upper = node;
            node = *(u8**)(node + 0x0);
        } else if (nk < k) {
            node = *(u8**)(node + 0x4);
        } else {
            u8* left = *(u8**)(node + 0x0);
            u8* right = *(u8**)(node + 0x4);
            while (left != NULL) {
                if (*(u32*)(left + 0xC) >= k) {
                    node = left;
                    left = *(u8**)(left + 0x0);
                } else {
                    left = *(u8**)(left + 0x4);
                }
            }
            while (right != NULL) {
                if (k < *(u32*)(right + 0xC)) {
                    upper = right;
                    right = *(u8**)(right + 0x0);
                } else {
                    right = *(u8**)(right + 0x4);
                }
            }
            out[0] = node;
            out[1] = upper;
            return;
        }
    }
    out[0] = upper;
    out[1] = upper;
}

// 0x800A3790
// Base state init, then plays the clip from the anim set and flags the component.
void SawTrack_Init(u8* arg0) {
    PathTrackPiece_Init(arg0);
    u8* link = *(u8**)(arg0 + 0x9C);
    if (link != NULL) {
        u8* set = *(u8**)(link + 0x48);
        if (set != NULL) {
            PropPlayAnim(arg0, AnimSetFindClip(set, (s32)0xECFDEE97u), 0, 1);
            u8* r = (*(VFnRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
            *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 1;
        }
    }
}

// 0x800A50B4
// Looks up the key (*keyPtr) in the ordered tree rooted at head+4 (node: left +0, right +4,
// key s32 +0xC). Writes the lower bound (first node >= key) to out[0] and the upper bound
// (first node > key) to out[1]; both are the header slot head+4 when there is none.
void SawPathTree_EqualRange(u8** out, u8* head, s32* keyPtr) {
    s32 key = 0;  // read inside the loop, as the original does (an empty tree never touches keyPtr)
    u8* node = *(u8**)(head + 0x4);
    u8* after = head + 0x4;

    while (node != NULL) {
        key = *keyPtr;
        s32 nodeKey = *(s32*)(node + 0xC);
        if (key < nodeKey) {
            after = node;
            node = *(u8**)(node + 0x0);
        } else if (nodeKey < key) {
            node = *(u8**)(node + 0x4);
        } else {
            break;
        }
    }
    if (node == NULL) {
        out[0] = after;
        out[1] = after;
        return;
    }

    u8* first = node;
    u8* lo = *(u8**)(node + 0x0);
    while (lo != NULL) {
        if (*(s32*)(lo + 0xC) >= key) {
            first = lo;
            lo = *(u8**)(lo + 0x0);
        } else {
            lo = *(u8**)(lo + 0x4);
        }
    }

    u8* hi = *(u8**)(node + 0x4);
    while (hi != NULL) {
        if (key < *(s32*)(hi + 0xC)) {
            after = hi;
            hi = *(u8**)(hi + 0x0);
        } else {
            hi = *(u8**)(hi + 0x4);
        }
    }
    out[0] = first;
    out[1] = after;
}

// 0x800A526C
// Red-black tree insert: allocates a 0x1C-byte node (key copied to +0xC, payload at +0x10),
// links it under 'parent' (left if isLeft, else right), bumps the count, rebalances against the
// root, and optionally records it as the head (tree +0xC).
u8* CastleSaw_PropMap_InsertNode(u8* tree, u8* parent, s32 isLeft, s32 setHead, u8* key) {
    u8* guard;
    u8* node;
    u8* sub;
    if ((u32)(*(s32*)tree + 0x10000) == 0xFFFFu) {
        fn_80336BF8(__files + 0xA0, "tree::insert length error");
        fn_8033B09C();
    }
    node = (u8*)MemAllocCounted(0x1C);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    guard = node;
    sub = node + 0xC;
    if (sub != NULL) {
        *(s32*)(node + 0xC) = *(s32*)key;
        *(s32*)(sub + 0x4) = 0;
        *(s32*)(sub + 0x8) = 0;
        *(u8**)(sub + 0xC) = sub + 8;
        CastleSaw_PropMap_Assign(sub + 4, key + 4);
    }
    node = guard;
    *(s32*)(node + 0x4) = 0;
    guard = NULL;
    *(s32*)(node + 0x0) = 0;
    if (node + 8 != NULL) *(u8**)(node + 8) = parent;
    if (isLeft != 0) *(u8**)(parent + 0x0) = node;
    else             *(u8**)(parent + 0x4) = node;
    *(s32*)tree = *(s32*)tree + 1;
    CastleSaw_TreeInsertFixup(node, *(u8**)(tree + 4));
    if (setHead != 0) *(u8**)(tree + 0xC) = node;
    if (guard != NULL) operator_delete(guard);
    return node;
}

// 0x800A53B8
// std::map assignment from another map: copies the source root node and its subtrees into a
// temporary tree (CastleSaw_PropMap_CopySubtree), swaps it into *dst, then erases the old contents. The erase is
// unrolled three levels deep in the original; deeper subtrees go through CastleSaw_TreeFreeSubtree.
void CastleSaw_PropMap_Assign(u8* dst, u8* src) {
    if (*(u8**)(src + 4) == NULL) return;
    u8* node = (u8*)MemAllocCounted(0x14);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    u8 tmp[0x10];
    u8* srcRoot = *(u8**)(src + 4);
    // the value copy at node + 0xC is guarded by a never-null address test in the asm
    *(s32*)(node + 0xC) = *(s32*)(srcRoot + 0xC);
    *(s32*)(node + 0x10) = *(s32*)(srcRoot + 0x10);
    *(s32*)(tmp + 0) = 0;
    *(u8**)(tmp + 4) = NULL;
    *(u8**)(tmp + 8) = tmp + 4;
    *(u8**)(node + 4) = NULL;
    *(u8**)(node + 0) = NULL;
    *(uintptr_t*)(node + 8) = (uintptr_t)(tmp + 4) | (*(uintptr_t*)(node + 8) & 1);
    if (*(u32*)(*(u8**)(src + 4) + 8) & 1) {
        *(uintptr_t*)(node + 8) = *(uintptr_t*)(node + 8) | 1;
    } else {
        *(uintptr_t*)(node + 8) = *(uintptr_t*)(node + 8) & ~(uintptr_t)1;
    }
    *(s32*)(tmp + 0) = 1;
    *(u8**)(tmp + 4) = node;
    *(u8**)(tmp + 8) = node;
    srcRoot = *(u8**)(src + 4);
    if (*(s32*)(srcRoot + 4) != 0) CastleSaw_PropMap_CopySubtree(tmp, node, srcRoot, 0);
    srcRoot = *(u8**)(src + 4);
    if (*(s32*)(srcRoot + 0) != 0) CastleSaw_PropMap_CopySubtree(tmp, *(u8**)(tmp + 4), srcRoot, 1);
    if (dst != tmp) {
        s32 w0 = *(s32*)(dst + 0);
        *(s32*)(dst + 0) = *(s32*)(tmp + 0);
        *(s32*)(tmp + 0) = w0;
        u8* w1 = *(u8**)(dst + 4);
        *(u8**)(dst + 4) = *(u8**)(tmp + 4);
        *(u8**)(tmp + 4) = w1;
        u8* w2 = *(u8**)(dst + 8);
        *(u8**)(dst + 8) = *(u8**)(tmp + 8);
        *(u8**)(tmp + 8) = w2;
        u8* r = *(u8**)(dst + 4);
        if (r != NULL) {
            *(uintptr_t*)(r + 8) = (uintptr_t)(dst + 4) | (*(uintptr_t*)(r + 8) & 1);
        } else {
            *(u8**)(dst + 8) = dst + 4;
        }
        r = *(u8**)(tmp + 4);
        if (r != NULL) {
            *(uintptr_t*)(r + 8) = (uintptr_t)(tmp + 4) | (*(uintptr_t*)(r + 8) & 1);
        } else {
            *(u8**)(tmp + 8) = tmp + 4;
        }
    }
    EraseSlice(tmp, *(u8**)(tmp + 4), 0);
}

// 0x800A5828
// Recursive tree copy (std::map-style): clones the child of src on the given side (1 = +0, 0 = +4)
// under dst, copying the 8-byte value (+0xC) and the colour bit (+8 bit 0), then recurses into
// both children of the source node.
void CastleSaw_PropMap_CopySubtree(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    u8* node = (u8*)MemAllocCounted(0x14);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    *(s32*)(node + 0x4) = 0;
    *(s32*)(node + 0x0) = 0;
    u8* guard = node;
    *(u8**)(node + 0x8) = (u8*)((uintptr_t)arg1 | (*(u32*)(node + 0x8) & 1));
    u8* parent;
    u8* src;
    if (arg3 != 0) {
        u8* from = *(u8**)(arg2 + 0x0);
        *(s32*)(node + 0xC) = *(s32*)(from + 0xC);
        *(s32*)(node + 0x10) = *(s32*)(from + 0x10);
        *(u8**)(arg0 + 0x8) = guard;
        *(u8**)(arg1 + 0x0) = guard;
        parent = guard;
        guard = NULL;
        src = *(u8**)(arg2 + 0x0);
    } else {
        u8* from = *(u8**)(arg2 + 0x4);
        *(s32*)(node + 0xC) = *(s32*)(from + 0xC);
        *(s32*)(node + 0x10) = *(s32*)(from + 0x10);
        *(u8**)(arg1 + 0x4) = guard;
        parent = guard;
        guard = NULL;
        src = *(u8**)(arg2 + 0x4);
    }
    if (*(u32*)(src + 0x8) & 1) *(u32*)(parent + 0x8) |= 1;
    else *(u32*)(parent + 0x8) &= ~1u;
    *(s32*)(arg0 + 0x0) = *(s32*)(arg0 + 0x0) + 1;
    if (*(s32*)(src + 0x4) != 0) CastleSaw_PropMap_CopySubtree(arg0, parent, src, 0);
    if (*(s32*)(src + 0x0) != 0) CastleSaw_PropMap_CopySubtree(arg0, parent, src, 1);
    if (guard != NULL) operator_delete(guard);
}

// 0x800A59BC
// std::map-style node insert (as CastleSaw_TreeInsertNode for another tree type): allocates a 0x14-byte
// node under `parent` (left if `left` else right), copies the 8-byte value, bumps the count,
// rebalances via CastleSaw_TreeInsertFixup and optionally records it as root.
u8* SawPathTree_InsertNode(u8* tree, u8* parent, u8 left, u8 setRoot, void* value) {
    if ((u32)(*(s32*)tree + 0x10000) == 0xFFFFu) {
        fn_80336BF8(__files + 0xA0, "tree::insert length error");
        fn_8033B09C();
    }
    u8* node = (u8*)MemAllocCounted(0x14);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    u8* guard = node;
    *(s32*)(node + 0xC) = ((s32*)value)[0];
    *(s32*)(node + 0x10) = ((s32*)value)[1];
    *(s32*)(node + 0x4) = 0;
    guard = NULL;
    *(s32*)(node + 0x0) = 0;
    *(u8**)(node + 0x8) = parent;
    if (left != 0) {
        *(u8**)(parent + 0x0) = node;
    } else {
        *(u8**)(parent + 0x4) = node;
    }
    s32 count = *(s32*)tree;
    *(s32*)tree = count + 1;
    CastleSaw_TreeInsertFixup(node, *(u8**)(tree + 0x4));
    if (setRoot != 0) *(u8**)(tree + 0x8) = node;
    if (guard != NULL) operator_delete(guard);
    return node;
}
}

extern "C" {
extern f32 lbl_805FDEA8;           // float constant
}

typedef u8* (*VFnObjRetPtr)(u8*);

extern "C" {
void  Buzzsaw_AddGateScore(u8* p);                                              // 0x800A17A0

typedef u8* (*PtrFn1)(u8*);

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

extern u8 gBuzzsawQuicksandVtable[];               // 0x8035D4C0 (vtable)

extern u8 gBuzzsawObstacleVtable[];               // 0x8035D5C8 (vtable)

extern u8 gBuzzsawItemVtable[];               // 0x8035D6D0 (vtable)
}

extern u8    gBuzzsawGateVtable[];        // 0x8035D3C0 (vtable)

extern "C" {
typedef u8* (*GetObjFn)(u8* self);
}

extern "C" void SawBlade_Place(u8*, u8*);

extern "C" {
// 0x8009FD74
// Deleting destructor: TrackPieceGroups_Delete on arg0, frees arg0 when arg1 > 0.
u8* BuzzsawTileSetPool_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        TrackPieceGroups_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009FDCC
// Deleting destructor: PathTrackRing_Delete on arg0, frees arg0 when arg1 > 0.
u8* BuzzsawTrack_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        PathTrackRing_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x800A1988
void PlaceSaw(void) {  // lint:ok the callee is SawBlade_Place in the asm
    SawBlade_Place(*(u8**)(gCastleSaw + 0xC8C), gCastleSaw + 0x8C);
}

extern "C" {
// 0x800A5D2C
// Sets the two flag bytes at +0x264/+0x265, lets the vtable slot 0xC return a sub-object and flags
// bit 2 on it, flags bit 2 on the object at +4, sets +0x266 and flags 0x600000 in +0x15C.
void BuzzsawQuicksand_Activate(u8* arg0) {
    *(u8*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x265) = 1;
    if ((*(PtrFn1*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* sub = (*(PtrFn1*)(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(sub + 0x8) = *(s32*)(sub + 0x8) | 2;
    }
    u8* obj = *(u8**)(arg0 + 0x4);
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 2;
    *(u8*)(arg0 + 0x266) = 1;
    *(s32*)(arg0 + 0x15C) = *(s32*)(arg0 + 0x15C) | 0x600000;
}
}

// 0x800A5DBC
extern "C" void BuzzsawQuicksand_OnBladeContact(u8* a3) {
    if (*(u8*)(a3 + 0x266) != 0) {
        *(u8*)(a3 + 0x266) = 0;
    }
}

extern "C" {
// 0x800A5DD4
// Constructor: base ctor, then twice (vtable gBuzzsawItemVtable, then gBuzzsawObstacleVtable): sets flags
// the 0x600000 flags set, clears bit 1 on the +0x8 flags of the vtable-slot-0xC object and the low two
// bits of the +0x4 record flags.
void* BuzzsawObstacle_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    typedef u8* (*VGet)(u8*);
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = gBuzzsawItemVtable;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    *(void**)arg0 = gBuzzsawObstacleVtable;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    return arg0;
}

// 0x800A5ED8
// Sets the two active flag bytes, marks the child objects, sets bit 0x600000 in +0x15C,
// sets a random prop state and marks flag +0x266.
void BuzzsawObstacle_Activate(u8* arg0) {
    *(u8*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x265) = 1;
    if ((*(VFnObjRetPtr*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* t = (*(VFnObjRetPtr*)(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(t + 0x8) |= 2;
    }
    {
        u8* t2 = *(u8**)(arg0 + 0x4);
        *(s32*)(t2 + 0x20) |= 2;
    }
    *(s32*)(arg0 + 0x15C) |= 0x600000;
    SetPropState(arg0, (u32)RandomU32() % (u32)*(s32*)(arg0 + 0x1A4), 0);
    *(u8*)(arg0 + 0x266) = 1;
}

// 0x800A6008
// Same as BuzzsawObstacle_Construct with final vtable gBuzzsawQuicksandVtable.
void* BuzzsawQuicksand_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    typedef u8* (*VGet)(u8*);
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = gBuzzsawItemVtable;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    *(void**)arg0 = gBuzzsawQuicksandVtable;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    return arg0;
}

// 0x800A610C
// Constructor: base ctor, then runs twice with two successive vtables (gBuzzsawItemVtable then
// gBuzzsawGateVtable): sets flags |= 0x600000 at +0x15C, hides the vtable-slot-0xC object and clears
// bit 1 (first pass also bit 0) of the flags at +0x20 of the object at +4.
void* BuzzsawGate_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = gBuzzsawItemVtable;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* v = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(v + 0x8) &= 0xFFFFFFFD;
    }
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) &= ~3u;
    *(void**)arg0 = gBuzzsawGateVtable;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* v = (*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(v + 0x8) &= 0xFFFFFFFD;
    }
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) &= 0xFFFFFFFD;
    return arg0;
}

// 0x800A6210
// Object setup: flags the two children (+0x4 and the first virtual child), sets the prop state to 0,
// resets the scale words at +0x8..+0x10 to the default constant and sets the draw flag bits.
void BuzzsawGate_Activate(u8* arg0) {
    *(u8*)(arg0 + 0x264) = 1;
    *(u8*)(arg0 + 0x265) = 1;
    if ((*(s32 (**)(u8*))(*(u8**)arg0 + 0xC))(arg0) != 0) {
        u8* t = (*(u8* (**)(u8*))(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(t + 0x8) |= 2;
    }
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 2;
    *(s32*)(arg0 + 0x15C) |= 0x600000;
    SetPropState(arg0, 0u, 0);
    *(f32*)(arg0 + 0x8) = lbl_805FDEA8;
    *(f32*)(arg0 + 0xC) = lbl_805FDEA8;
    *(f32*)(arg0 + 0x10) = lbl_805FDEA8;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(s32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
}

// 0x800A6304
// Clears flag +0x265, sets prop state 2, runs the two update calls, sends the event 0xA768564F to
// the event manager, creates the voice SFX handle once, and plays sound 0x9904AB9B.
void BuzzsawGate_OnBladeContact(u8* arg0) {
    void* var;

    *(u8*)(arg0 + 0x265) = 0;
    SetPropState(arg0, 2U, 0);
    Buzzsaw_AddGateScore(fn_8006FBDC());
    EventSend(gEventMgr, arg0, NULL, 0xA768564FU, 0, 0, 1, 0);
    if (gVoiceSfxHandle == NULL) {
        var = MemAllocCounted(1);
        if (var != NULL) {
            var = (void*)AudioListeners_Reset((u8*)var);
        }
        gVoiceSfxHandle = var;
    }
    PlaySound(0x9904AB9BU, 0, 0, 0, 0, 0);
}
}

typedef void (*UIAngleFn)(void*, s32, f32, f32);   // UI element (+0x138) vtable +0x2C

extern "C" {
void*  UIWidgetFindChild(void* widget, u32 hash);                         // 0x80199AEC

void*  ExperimentHud_FindWidget(void);                                                 // 0x80070F4C

static const u32 kHashBuzzsawNeedle = 0x1C42349Au;   // "Buzzsaw_needle"
}

extern "C" {
// 0x800A75C8
// Swings the HUD needle widget: maps the ratio at +0x264 (over the table entry) to an angle between
// -62.68 and 108.04 degrees (via 26.4 at the midpoint), stores it in radians and refreshes the widget.
void SawBlade_UpdateNeedle(u8* arg0) {
    u8* hud = (u8*)ExperimentHud_FindWidget();
    if (hud != NULL) {
        u8* needle = (u8*)UIWidgetFindChild(hud, kHashBuzzsawNeedle);
        f32 t = *(f32*)(arg0 + 0x264) / *(f32*)(kSawBladeMaxPower + Experiment_GetGrade(needle) * 4);
        f32 lo, hi, k;
        if (t > 0.5f) {
            lo = 26.4f;
            hi = 108.04f;
            k = (f32)(2.0 * ((f64)t - 0.5));
        } else {
            lo = -62.68f;
            k = 2.0f * t;
            hi = 26.4f;
        }
        *(f32*)(needle + 0x90) = 0.0f;
        *(f32*)(needle + 0x94) = 0.0f;
        f32 deg = lo + k * (hi - lo);
        *(f32*)(needle + 0x98) = 0.017453292f * deg;
        (*(UIAngleFn*)(*(u8**)(needle + 0x138) + 0x2C))(needle, 0x18, 0.0f, deg);
    }
}
}

extern "C" {
void  ExperimentBase_Reset(u8* p);                                        // 0x80070460

void  FloatStoreClamped(u8* p, f32 v);                                 // 0x80070FAC

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                          // 0x800712BC

void CastleSaw_AimCamera(u8* p);                                // 0x800A0BAC

s32   SawBlade_StartSound(u8* p);                                        // 0x800A6694 (returns a PlaySound handle)

void  SawBlade_Update(u8* a, u8* b, u8* c, f32 dt);                  // 0x800A7020

void  SawBlade_SendEvent(u8* p, s32 a);                                 // 0x800A71C8

void  SawBlade_UpdateAnim(u8* p);                                        // 0x800A76B4

void  SawBlade_UpdateStateCue(u8* p);                                        // 0x800A7828

f32   SawBlade_GetPowerRatio(u8* p);                                        // 0x800A791C

u8*   TrackRing_GetCurrentPiece(u8* p);                                        // 0x800C2FF0

extern f32  lbl_80346A58[];         // 0x80346A58 (f32 table indexed by Experiment_GetGrade)

extern f32  lbl_80346B28[];         // 0x80346B28 (f32 table indexed by Experiment_GetGrade)

extern f32  lbl_805FDE44;           // 0x805FDE44 (start value for +0xCF4)

extern f32  lbl_805FDE7C;           // 0x805FDE7C (scale)

extern f32  lbl_805FDE80;           // 0x805FDE80 (threshold)
}

typedef void (*VFnSelfArg)(u8* self, u8* arg);        // virtual slot with one pointer argument

extern "C++" u8* PathTrackRing_Construct(u8* p);  // 0x800C42B8 (defined in small_800C.cpp)

extern "C" {
u8* ExperimentBase_Construct(u8* p, s32 n);                                   // 0x8006FA74

void TrackPieceGroups_Construct(u8* p);                                         // 0x800C20FC

void TrackPieceGroups_Build(u8* p, u8* tbl, s32 n);                         // 0x800C2180

void CastleSaw_FindProps(u8* p);                                         // 0x800A0FB4

u8* CastleSaw_TreeFindInsertPos(u8* p, u32* keyp, void** outNode, u8* outLeft, u8* outAll);  // 0x800A3128

u8* CastleSaw_TreeInsertNode(u8* tree, u8* parent, s32 left, s32 setRoot, s32* value);    // 0x800A29BC

void CastleSaw_RegisterPaths(u8* p);                                         // 0x800A11F4

void fn_80075264(u8* p, s32 a);                                  // 0x80075264

extern u8 gBuzzsawTrackVtable[];    // 0x8035D020 (vtable)

extern u8 gBuzzsawTileSetPoolVtable[];    // 0x8035D080 (vtable)

extern u8 lbl_803C6C08[];    // 0x803C6C08

// Creates the shared voice SFX handle if it does not exist yet.
static void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

extern "C" {
// 0x8009F8E8
// Constructor of the saw-blade boss prop: base init (ExperimentBase_Construct), vtables and fields of the
// embedded sub-objects, then registers the zone objects of kinds A/B in the tree at +0xCE8 and
// clears per-zone flags before the final camera/offset setup.
u8* CastleSaw_Construct(u8* p) {
    struct KeyNode { u32 key; u8* node; };
    f32 vec[3];
    ExperimentBase_Construct(p, 2);
    u8* sub = p + 0x8C;
    *(void**)(p + 4) = gBuzzSawExperimentVtable;
    PathTrackRing_Construct(sub);
    *(void**)(sub + 0xD4) = gBuzzsawTrackVtable;
    *(s32*)(sub + 0xD0) = 1;
    u8* list = p + 0xC74;
    TrackPieceGroups_Construct(list);
    *(void**)(list + 0xC) = gBuzzsawTileSetPoolVtable;
    *(s32*)(list + 0x10) = 0;
    *(s32*)(list + 0x14) = 0;
    *(u8**)(p + 0xC8C) = NULL;
    *(f32*)(p + 0xC90) = 0.0f;       // lbl_805FDE40
    *(u8**)(p + 0xCAC) = NULL;
    *(f32*)(p + 0xCCC) = 0.0f;
    *(s32*)(p + 0xCD4) = 0;
    *(s32*)(p + 0xCD8) = 0;
    *(s32*)(p + 0xCDC) = 0;
    *(u8**)(p + 0xCE4) = p + 0xCD8 + 4;
    *(s32*)(p + 0xCE8) = 0;
    *(s32*)(p + 0xCEC) = 0;
    *(u8**)(p + 0xCF0) = p + 0xCE8 + 4;
    *(f32*)(p + 0xCF4) = 50.0f;      // lbl_805FDE44
    gCastleSaw = p;
    gSawPathTree = p + 0xCD8;
    gSawObstacleTree = p + 0xCE8;
    CastleSaw_FindProps(p);
    u8* world = *(u8**)gWorldState;
    u8* zone = *(u8**)(world + 0x1A4) + gZoneResourceSize;
    for (s32 j = 0; j < *(s32*)(zone + 0x98); j++) {
        u8* node = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
        u8* o = *(u8**)(node + 0x9C);
        u32 tag = (o != NULL) ? *(u32*)(o + 8) : 0;
        switch (tag) {
        case 0xAB868DB8u:
        case 0x8D6957B0u: {
            u8* t = (*(VFnRetPtr*)(*(u8**)node + 0xC))(node);
            if (t != NULL) {
                t = (*(VFnRetPtr*)(*(u8**)node + 0xC))(node);
                *(u32*)(t + 8) = *(u32*)(t + 8) & ~2u;
            }
            u8* sh = *(u8**)(node + 4);
            *(u32*)(sh + 0x20) = *(u32*)(sh + 0x20) & ~3u;
            o = *(u8**)(node + 0x9C);
            KeyNode kn;
            kn.key = (o != NULL) ? *(u32*)(o + 8) : 0;
            kn.node = node;
            void* outNode;
            u8 left, all;
            u8* parent = CastleSaw_TreeFindInsertPos(p + 0xCE8, &kn.key, &outNode, &left, &all);
            CastleSaw_TreeInsertNode(p + 0xCE8, parent, left, all, (s32*)&kn);
            break;
        }
        case 0x677E3F1Bu: {
            u8* t = (*(VFnRetPtr*)(*(u8**)node + 0xC))(node);
            if (t != NULL) {
                t = (*(VFnRetPtr*)(*(u8**)node + 0xC))(node);
                *(u32*)(t + 8) = *(u32*)(t + 8) & ~2u;
            }
            u8* sh = *(u8**)(node + 4);
            *(u32*)(sh + 0x20) = *(u32*)(sh + 0x20) & ~2u;
            o = *(u8**)(node + 0x9C);
            KeyNode kn;
            kn.key = (o != NULL) ? *(u32*)(o + 8) : 0;
            kn.node = node;
            void* outNode;
            u8 left, all;
            u8* parent = CastleSaw_TreeFindInsertPos(p + 0xCE8, &kn.key, &outNode, &left, &all);
            CastleSaw_TreeInsertNode(p + 0xCE8, parent, left, all, (s32*)&kn);
            break;
        }
        default:
            break;
        }
    }
    for (s32 z = 0; z <= *(s32*)(world + 4); z++) {
        u8 k = 0;
        u8* entries = *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize + 0xA0);
        while (k < *(u8*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize + 0xA4)) {
            u8* ent = entries + k * 0x4C;
            k++;
            *(u32*)(ent + 0x30) = *(u32*)(ent + 0x30) & ~1u;
        }
    }
    SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x2397C385u);
    CastleSaw_RegisterPaths(p);
    *(s32*)(p + 0xC84) = 1;
    TrackPieceGroups_Build(p + 0xC74, lbl_803C6C08, 3);
    (*(VFnSelfArg*)(*(u8**)(p + 0x160) + 0xC))(p + 0x8C, p + 0xC74);
    (*(VFnSelfFloat*)(*(u8**)(p + 0x160) + 0x14))(p + 0x8C, 0.0f);
    ClipRingPoint(vec, p + 0x8C);
    f32* tgt = *(f32**)(*(u8**)(p + 0xCAC) + 4);
    *(f32*)(p + 0xCB0) = tgt[0] - vec[0];
    *(f32*)(p + 0xCB4) = tgt[1] - vec[1];
    *(f32*)(p + 0xCB8) = tgt[2] - vec[2];
    *(s32*)(p + 0xCF8) = -1;
    *(s32*)(p + 0xCFC) = -1;
    fn_80075264(p, 0x3A2);
    *(s32*)(p + 0x8) = 0x2A8;
    *(s32*)(p + 0xC) = 0x2A9;
    *(u32*)(p + 0x30) = 0xFAB3B8A8u;
    *(u32*)(p + 0x34) = 0x63BAE912u;
    return p;
}

// 0x800A19C0
// Boss start state: signals the blade, starts the two voice sounds, picks the timer from the
// Experiment_GetGrade-indexed table, and places/animates the rollers relative to the boss.
void CastleSaw_Reset(u8* p) {
    f32 v[3];
    ExperimentBase_Reset(p);
    SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0xCA90298Eu);
    EnsureVoiceHandle();
    *(s32*)(p + 0xCF8) = PlaySound(0xE2DCC1BAu, 0, 0, 0, 0, 0);
    EnsureVoiceHandle();
    *(s32*)(p + 0xCFC) = PlaySound(0xE7E15D02u, 0, 0, 0, 0, 0);
    SawBlade_StartSound(*(u8**)(p + 0xC8C));
    f32 t = lbl_80346A58[Experiment_GetGrade(NULL)];
    *(f32*)(p + 0xCD0) = t;
    ExperimentHudSetCountdown(p, (s32)t, 0);
    u8* vt = *(u8**)(p + 0x160);
    ClipRingPoint(v, p + 0x8C);
    u8* roller = *(u8**)(p + 0xCAC);
    u8* xf = *(u8**)(roller + 0x4);
    *(f32*)(xf + 0x0) = *(f32*)(p + 0xCB0) + v[0];
    *(f32*)(xf + 0x4) = *(f32*)(p + 0xCB4) + v[1];
    *(f32*)(xf + 0x8) = *(f32*)(p + 0xCB8) + v[2];
    SetMoveFlags(roller);
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 phase = *(f32*)(p + 0xCCC) + dt * SawBlade_GetPowerRatio(*(u8**)(p + 0xC8C));
    *(f32*)(p + 0xCCC) = phase;
    if (phase > lbl_805FDE50) *(f32*)(p + 0xCCC) = phase - lbl_805FDE50;
    u8* r = *(u8**)(p + 0xCAC);
    AnimPlayer_SetTimeFraction((*(VFnRetPtr*)(*(u8**)r + 0x10))(r), *(f32*)(p + 0xCCC));
    EntitySyncTransform(*(u8**)(p + 0xCAC), 0);
}

// 0x800A1C2C
// Boss update: advances the +0xCF4 and +0xCD0 timers (signalling and notifying the blade when they
// run out), moves the blade/rollers while active, and refreshes the HUD timer.
void CastleSaw_UpdateGame(u8* p, f32 dt) {
    f32 v[3];
    f32 v2[3];
    // slot 0x14 is the clip ring's update (TrackRing_Update): it takes dt, still in f1 from the entry
    void* ray = (*(void*(**)(u8*, f32))(*(u8**)(p + 0x160) + 0x14))(p + 0x8C, dt);
    f32 t = *(f32*)(p + 0xCF4) + dt * lbl_80346B28[Experiment_GetGrade(ray)];
    *(f32*)(p + 0xCF4) = t;
    FloatStoreClamped(p, lbl_805FDE7C * t);
    if (*(f32*)(p + 0xCF4) <= lbl_805FDE40) {
        GameFlowSignal(0x117741C3, 0, 0);
        SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x50B782D3u);
    }
    if (*(f32*)(p + 0xCD0) <= lbl_805FDE40) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
        SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x50B782D3u);
    }
    if (*(u8*)(p + 0xCC8) != 0) {
        SawBlade_Update(*(u8**)(p + 0xC8C), p + 0x8C, p + 0xCE8, *(f32*)(gWorldState + 0xC));
        ClipRingPoint(v, p + 0x8C);
        ClipRingPoint(v2, p + 0x8C);
        u8* roller = *(u8**)(p + 0xCAC);
        u8* xf = *(u8**)(roller + 0x4);
        *(f32*)(xf + 0x0) = *(f32*)(p + 0xCB0) + v2[0];
        *(f32*)(xf + 0x4) = *(f32*)(p + 0xCB4) + v2[1];
        *(f32*)(xf + 0x8) = *(f32*)(p + 0xCB8) + v2[2];
        SetMoveFlags(roller);
        f32 delta = *(f32*)(gWorldState + 0xC);
        f32 phase = *(f32*)(p + 0xCCC) + delta * SawBlade_GetPowerRatio(*(u8**)(p + 0xC8C));
        *(f32*)(p + 0xCCC) = phase;
        if (phase > lbl_805FDE50) *(f32*)(p + 0xCCC) = phase - lbl_805FDE50;
        u8* r = *(u8**)(p + 0xCAC);
        AnimPlayer_SetTimeFraction((*(VFnRetPtr*)(*(u8**)r + 0x10))(r), *(f32*)(p + 0xCCC));
        EntitySyncTransform(*(u8**)(p + 0xCAC), 0);
        SawBlade_UpdateAnim(*(u8**)(p + 0xC8C));
    }
    SawBlade_UpdateStateCue(*(u8**)(p + 0xC8C));
    SawBlade_UpdateNeedle(*(u8**)(p + 0xC8C));
    CastleSaw_AimCamera(p);
    TrackRing_GetCurrentPiece(p + 0x8C);
    f32 left = *(f32*)(p + 0xCD0) - dt;
    *(f32*)(p + 0xCD0) = left;
    if (left < lbl_805FDE40) *(f32*)(p + 0xCD0) = lbl_805FDE40;
    f32 cur = *(f32*)(p + 0xCD0);
    ExperimentHudSetCountdown(p, (s32)cur, cur < lbl_805FDE80);
}

// 0x800A232C
// Resets the boss: +0xCF4 timer to lbl_805FDE44, clears +0xC88, runs two virtual slots on the
// sub-object, notifies the blade (0x9B51AA64) and reloads the +0xCD0 timer from the table.
void CastleSaw_ResetGame(u8* p) {
    *(f32*)(p + 0xCF4) = lbl_805FDE44;
    SawBlade_UpdateNeedle(*(u8**)(p + 0xC8C));
    *(s32*)(p + 0xC88) = 0;
    (*(VFnSelf*)(*(u8**)(p + 0x160) + 0x10))(p + 0x8C);
    (*(void (**)(u8*, u8*))(*(u8**)(p + 0x160) + 0xC))(p + 0x8C, p + 0xC74);
    SawBlade_SendEvent(*(u8**)(p + 0xC8C), 0x9B51AA64u);
    CastleSaw_AimCamera(p);
    f32 t = lbl_80346A58[Experiment_GetGrade(NULL)];
    *(f32*)(p + 0xCD0) = t;
    ExperimentHudSetCountdown(p, (s32)t, 0);
}
}

#include "revolution.h"

extern "C" {
void  BuzzsawGate_OnMissed(u8* p);                       // 0x800A63B4 (small_800A.cpp)
}

extern f32 lbl_805FDE98;          // 0x805FDE98 (float constant)

extern "C" {
extern f32 lbl_805FDEB8;
}

extern "C" void SoundVoiceHandle_SetCallback(s32, u8*);

extern "C" {
s32 SawBlade_SoundParamCallback(void* a0, void* a1, void* a2, f32* out);  // 0x800A7960
}

extern "C" {
// 0x800A4320
// Checks the current entry in the list at +0x338 against the value at arg1; when the
// test passes it calls BuzzsawGate_OnMissed on that entry and advances the index at +0x360.
s32 Buzzsaw_CheckMissedGate(u8* arg0, f32* arg1) {
    s32 idx = *(s32*)(arg0 + 0x360);

    if (idx < *(s32*)(arg0 + 0x26C)) {
        u8* elem = *(u8**)(arg0 + 0x338 + idx * 4);
        u8* rec = *(u8**)(elem + 0x4);

        if ((*arg1 - lbl_805FDE98) > *(f32*)(rec + 0x0)) {
            BuzzsawGate_OnMissed(elem);
            *(s32*)(arg0 + 0x360) = *(s32*)(arg0 + 0x360) + 1;
        }
    }
    return 0;
}
}

// 0x800A43A8
// Word at +0x2E8 of entry a5 in the row a4 of the table at a3 (40-byte rows).
extern "C" u8* Buzzsaw_GetPieceProp(u8* a3, s32 a4, s32 a5) {
    u8* entry = a3 + (u32)a4 * 0x28 + ((u32)a5 << 2);
    return *(u8**)(entry + 0x2E8);
}

// 0x800A4EBC
extern "C" void fn_800A4EBC(u8* a3, s32 a4, u8* a5) {
    u8* n = a3 + 4;
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(n + 4) = 0;
    *(u8**)(n + 8) = n + 4;
    CastleSaw_PropMap_Assign(n, a5);
}

// 0x800A660C
extern "C" void fn_800A660C(u8* a3) {
    *(s32*)(a3 + 0x28C) = -1;
    *(u32*)(a3 + 0x15C) |= 0x600000;
    SoundVoiceHandle_SetCallback(-1, (u8*)SawBlade_SoundParamCallback);
}

extern "C" {
// 0x800A7960
// Writes lbl_805FDEB4 + lbl_805FDEB8 * gSawBladePowerFraction to the float at the fourth argument.
s32 SawBlade_SoundParamCallback(void* a0, void* a1, void* a2, f32* out) {
    *out = lbl_805FDEB4 + lbl_805FDEB8 * gSawBladePowerFraction;
    return 0;
}
}

extern "C" {
extern u8 lbl_803C6C38[];

extern u8 lbl_803C6C58[];

extern u8 lbl_803C6C68[];

extern f32 lbl_805FDE94;

extern f32 lbl_805FDEAC;
}

// 0x800A1998
void SetSawInput(s32 a3) { gCastleSaw[0xCC8] = a3 != 0; }

extern "C" {
// 0x800A38D4
void fn_800A38D4(void) {
    f32 x = lbl_805FDE90, y = lbl_805FDE94;
    *(f32*)(lbl_803C6C38 + 0x0) = x;
    *(f32*)(lbl_803C6C38 + 0x4) = y;
    *(f32*)(lbl_803C6C38 + 0x8) = x;
}

// 0x800A6518
void fn_800A6518(void) {
    f32 x = lbl_805FDEAC, y = lbl_805FDEA8;
    *(f32*)(lbl_803C6C58 + 0x0) = x;
    *(f32*)(lbl_803C6C58 + 0x4) = y;
    *(f32*)(lbl_803C6C58 + 0x8) = x;
}

// 0x800A7980
void fn_800A7980(void) {
    f32 x = lbl_805FDEB0, y = lbl_805FDEB4;
    *(f32*)(lbl_803C6C68 + 0x0) = x;
    *(f32*)(lbl_803C6C68 + 0x4) = y;
    *(f32*)(lbl_803C6C68 + 0x8) = x;
}
}
