// Misc decompiled functions: ray-test spawn positions, grid placement, world size, alert lookup,
// zone teardown, vector/matrix orthogonalisation helpers.
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
u32   AlertGetLastError(void);                                  // 0x801D3F3C

void* EventPost(s32 id, void* sender);                          // 0x801F3918

void  fn_8003DA7C(void);                                        // 0x8003DA7C

u32   ObjDbClearCounts(void* db);                                    // 0x800D3D50 (clears three counters of the object database)
void  PathCheckFullyConnected(void* db);                                    // 0x800D3D6C
void  ObjDbAddPath(void* db, u8* p);                             // 0x800D41F4
void  ObjDbAddNode(void* db, u8* p);                             // 0x800D424C

void  fn_801070B0(s32 a);                                       // 0x801070B0
void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                       // 0x8012F8B8
void  Zone_TeardownObjects(u8* self, u8* zones);                         // 0x8012FD0C
void  fn_8012FFA4(void);                                        // 0x8012FFA4
void  fn_80140B30(void);                                        // 0x80140B30

void  RenderObjectWorld_Construct(u8* p);                                       // 0x801DA81C
void  fn_801DB160(u8* p);                                       // 0x801DB160
void  fn_801E7E28(void* p);                                     // 0x801E7E28
s32   AttachedEffects_FindRecord(u8* p, u32 hash);                             // 0x801EC880

void  StatusFlags_Set(u32 button);                                  // 0x801F5724
void  fn_801F5814(s32 a);                                       // 0x801F5814

void  OSLockMutex(u8* p);                                       // 0x8023A5B0
void  OSUnlockMutex(u8* p);                                       // 0x8023A68C

void  DWC_CloseAllConnectionsHard(s32 counter);                                 // 0x802E9CBC

extern u8    gGame[];             // 0x803B53A0

extern void* gObjDb;              // 0x805FB180

extern u8    gConnectionLock[];      // 0x80556AB0
extern u8    gNetPlayerData[];      // 0x80556E80 (table of 64-bit ids, stride 0x20 at +0x350)
extern s32   gInvitedFriendCodeHi;        // 0x805FB388
extern s32   gInvitedFriendCodeLo;        // 0x805FB38C
extern s32   gConnectionNesting;        // 0x805FBB48
extern u8*   gSaveSystem;        // 0x805FBBE0 (save block pointer)

}

extern "C++" u32 Net_IsUiScreenPushed(void);    // 0x80141C38 (C++ linkage, small_8014.cpp)
extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

// Marks the object's body (+4) as moved: sets the four dirty flags at +0x20.
static inline void MarkMoved(u8* obj) {
    u8* body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x8000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x4000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
}

extern "C" {

// 0x800CD9F0
// Lays out a 3x3 grid of child objects (obj+4..) around the position at pos: spacing comes from
// the first child's +0x264/+0x26C, which are filled for every child from the distance to its
// 0xC8026704 marker (x2).
void Stitching_TileGrid_Layout(u8* obj, f32* pos) {
    s32 i;
    for (i = 0; i < 9; i++) {
        u8* c = *(u8**)(obj + 4 + i * 4);
        *(f32*)(c + 0x264) = 0.0f;
        *(f32*)(c + 0x268) = 0.0f;
        *(f32*)(c + 0x26C) = 0.0f;
        s32 idx = AttachedEffects_FindRecord(c + 0x94, 0xC8026704u);
        if (idx > -1) {
            u8* base = *(u8**)(c + 4);
            u8* rec = *(u8**)(c + 0x98) + idx * 0xC8;
            f32 dx = *(f32*)(rec + 0x5C) - *(f32*)(base + 0x0);
            f32 dz = *(f32*)(rec + 0x64) - *(f32*)(base + 0x8);
            *(f32*)(c + 0x264) = dx * 2.0f;
            *(f32*)(c + 0x26C) = dz * 2.0f;
            *(f32*)(c + 0x268) = 0.0f;
        }
    }
    u8* first = *(u8**)(obj + 4);
    f32 stepX = *(f32*)(first + 0x264);
    f32 stepZ = *(f32*)(first + 0x26C);
    s32 row;
    for (row = 0; row < 3; row++) {
        s32 col;
        for (col = 0; col < 3; col++) {
            u8* c = *(u8**)(obj + 4 + (row + col * 3) * 4);
            u8* p = *(u8**)(c + 4);
            *(f32*)(p + 0x0) = pos[0] + (f32)(row - 1) * stepX;
            *(f32*)(p + 0x4) = pos[1] + 0.0f;
            *(f32*)(p + 0x8) = pos[2] + (f32)(col - 1) * stepZ;
            MarkMoved(c);
            *(u8**)(obj + 0x28 + row * 0xC + col * 4) = c;
        }
    }
}

// 0x8013006C
// Tears down the loaded world: frees the zone resources, the two owned objects (+0x1B0, +0x1BC),
// releases each zone's +0x50 resource, and (when the object DB is live and not in mode gGame+0xFE0)
// re-registers the world's two object lists with it.
void WorldUnloadLevel(u8* self) {
    fn_8012FFA4();
    Zone_TeardownObjects(self, *(u8**)(*(u8**)self + 0x1A4));
    fn_801E7E28(*(void**)(*(u8**)self + 0x1C8));
    u8* obj = **(u8***)(*(u8**)self + 0x1B0);
    if (obj != NULL) {
        RenderObjectWorld_Construct(obj);
        fn_801DB160(obj);
    }
    obj = **(u8***)(*(u8**)self + 0x1BC);
    if (obj != NULL) {
        RenderObjectWorld_Construct(obj);
        fn_801DB160(obj);
    }
    s32 i;
    for (i = 0; i <= *(s32*)(*(u8**)self + 4); i++) {
        u8* res = *(u8**)(*(u8**)(*(u8**)self + 0x1A4) + i * gZoneResourceSize + 0x50);
        if (res != NULL) Entity_ConstructByType(res, 1, 0);
    }
    fn_801070B0(0);
    if (gObjDb != NULL && *(s32*)(gGame + 0xFE0) == 0) {
        ObjDbClearCounts(gObjDb);
        for (i = 0; i < *(s32*)(*(u8**)self + 0x30); i++) {
            ObjDbAddNode(gObjDb, *(u8**)(*(u8**)(*(u8**)self + 0x2C) + i * 4));
        }
        for (i = 0; i < *(s32*)(*(u8**)self + 0x3C); i++) {
            ObjDbAddPath(gObjDb, *(u8**)(*(u8**)(*(u8**)self + 0x38) + i * 4));
        }
        PathCheckFullyConnected(gObjDb);
    }
    fn_8003DA7C();
}

// 0x8013A4A0
// Handles a 64-bit session id (hi, lo): if it is already in the 64-entry id table the alert
// error state decides between a retry prompt and an error event; otherwise the id is processed
// under the busy counter.
void fn_8013A4A0(s32 hi, s32 lo) {
    BOOL found = FALSE;
    u8* e = gNetPlayerData + 0x350;
    s32 i;
    for (i = 0; i < 64; i++, e += 0x20) {
        u32 eh = *(u32*)e;
        u32 el = *(u32*)(e + 4);
        if ((el | eh) != 0 && ((el ^ (u32)lo) | (eh ^ (u32)hi)) == 0) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        if ((AlertGetLastError() + 0x0A100000u == 0x817Au ||
             AlertGetLastError() + 0x76320000u == 0x136Au) &&
            Net_IsUiScreenPushed() == 0) {
            if (*(s32*)(gSaveSystem + 0x10E8) == 0) {
                fn_801F5814(1);
                StatusFlags_Set(0x400);
                EventPost(0x4B, NULL);
                return;
            }
            StatusFlags_Set(0x800);
            gInvitedFriendCodeLo = lo;
            gInvitedFriendCodeHi = hi;
            return;
        }
        EventPost(0x4F, NULL);
        fn_80140B30();
        return;
    }
    OSLockMutex(gConnectionLock);
    s32 counter = gConnectionNesting;
    gConnectionNesting = counter + 1;
    DWC_CloseAllConnectionsHard(counter);
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting = gConnectionNesting - 1;
}

// 0x801443B0
// Gram-Schmidt: orthonormalises the three row vectors of the 3x3 matrix at m (rows at +0, +0xC,
// +0x18), keeping row 0's direction.
void fn_801443B0(f32* m) {
    f32 x0 = m[0], y0 = m[1], z0 = m[2];
    f32 inv0 = 1.0f / sqrtf(z0 * z0 + (x0 * x0 + y0 * y0));  // original: frsqrte, two Newton steps
    x0 *= inv0;
    y0 *= inv0;
    z0 *= inv0;
    f32 d1 = z0 * m[5] + (x0 * m[3] + y0 * m[4]);
    m[0] = x0;
    m[1] = y0;
    m[2] = z0;
    f32 x1 = m[3] - x0 * d1;
    f32 y1 = m[4] - y0 * d1;
    f32 z1 = m[5] - z0 * d1;
    m[3] = x1;
    m[4] = y1;
    m[5] = z1;
    f32 inv1 = 1.0f / sqrtf(z1 * z1 + (x1 * x1 + y1 * y1));
    f32 d2 = z0 * m[8] + (x0 * m[6] + y0 * m[7]);
    f32 x2 = m[6] - x0 * d2;
    f32 y2 = m[7] - y0 * d2;
    f32 z2 = m[8] - z0 * d2;
    m[6] = x2;
    m[7] = y2;
    m[8] = z2;
    x1 *= inv1;
    y1 *= inv1;
    z1 *= inv1;
    m[3] = x1;
    m[4] = y1;
    m[5] = z1;
    f32 d3 = z1 * z2 + (x1 * x2 + y1 * y2);
    x2 -= x1 * d3;
    y2 -= y1 * d3;
    z2 -= z1 * d3;
    m[6] = x2;
    m[7] = y2;
    m[8] = z2;
    f32 inv2 = 1.0f / sqrtf(z2 * z2 + (x2 * x2 + y2 * y2));
    m[6] = x2 * inv2;
    m[7] = y2 * inv2;
    m[8] = z2 * inv2;
}

}  // extern "C"
