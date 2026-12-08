// Misc functions (script arg validation, line parsing, list teardown, small math) from the missing-function batch 352.
#include "types.h"
#include "engine/math.h"

extern "C" {

f32    cosf(f32 x);                                                            // 0x8033EC98 (MSL)
f32    sinf(f32 x);                                                            // 0x8033F0A4 (MSL)
s32    World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);  // 0x80138C40

extern u8 gWorldState[];      // 0x803E6D00
extern u8 lbl_80348F38[];     // 0x80348F38 (dispatch tables: +0x24 set, +0x30 get, indexed by type byte * 4)

typedef s32 (*TblGetFn)(void* obj, s32 key);
typedef void (*TblSetFn)(void* obj, s32 key, s32 val);

// 0x8003EA7C
// Initialises the 26-byte record slot for a new entry: bumps the count at key 0x3C, then writes
// the default values of the per-entry keys through the type's setter table.
void fn_8003EA7C(u8* arg0) {
    if (arg0 != NULL) {
        u8* tbl = lbl_80348F38 + *(u8*)(arg0 + 0xC) * 4;
        s32 n = (*(TblGetFn*)(tbl + 0x30))(*(void**)(arg0 + 0x8), 0x3C);
        s32 base;
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), 0x3C, n + 1);
        base = n * 0x1A;
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x158, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x160, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x161, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x162, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x163, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x164, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x165, 0xF);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x15C, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x169, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16A, 0);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16B, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16C, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16D, 7);
        (*(TblSetFn*)(tbl + 0x24))(*(void**)(arg0 + 0x8), base + 0x16E, 6);
    }
}

// 0x800DE2AC
// Height of the ground below an actor's next position (negative = distance down), 0 if none.
f32 Actor_GroundHeightBelow(u8* arg0) {
    f32 hit[0x1B];
    u8* h = (u8*)hit;
    f32 a[3];
    f32 b[3];
    f32 res;
    f32 dx, dy, dz;
    u8* pos;

    if (arg0 == NULL) {
        return 0.0f;
    }
    pos = *(u8**)(arg0 + 0x4);
    if (*(u8*)(pos + 0x34) != 4) {
        return 0.0f;
    }
    dz = *(f32*)(arg0 + 0x858) + *(f32*)(arg0 + 0x84C);
    res = -1.0f;
    if (dz > -1.0f) {
        return 0.0f;
    }
    a[0] = *(f32*)(pos + 0x0);
    a[1] = *(f32*)(pos + 0x4);
    a[2] = *(f32*)(pos + 0x8);
    dx = *(f32*)(arg0 + 0x850) + *(f32*)(arg0 + 0x844);
    dy = *(f32*)(arg0 + 0x854) + *(f32*)(arg0 + 0x848);
    dz = *(f32*)(arg0 + 0x858) + *(f32*)(arg0 + 0x84C);
    b[0] = a[0] + dx * 50.0f;
    b[1] = a[1] + dy * 50.0f;
    b[2] = a[2] + dz * 50.0f;
    *(f32*)(h + 0x00) = 0.0f;
    *(f32*)(h + 0x04) = 0.0f;
    *(f32*)(h + 0x08) = 0.0f;
    *(f32*)(h + 0x0C) = 0.0f;
    *(f32*)(h + 0x10) = 0.0f;
    *(f32*)(h + 0x14) = 0.0f;
    *(f32*)(h + 0x18) = 0.0f;
    *(f32*)(h + 0x1C) = 0.0f;
    *(f32*)(h + 0x20) = 0.0f;
    *(f32*)(h + 0x24) = 0.0f;
    *(f32*)(h + 0x28) = 0.0f;
    *(f32*)(h + 0x2C) = 0.0f;
    *(f32*)(h + 0x30) = 0.0f;
    *(f32*)(h + 0x34) = 0.0f;
    *(f32*)(h + 0x38) = 0.0f;
    *(f32*)(h + 0x3C) = 0.0f;
    *(s32*)(h + 0x50) = 0;
    *(s32*)(h + 0x54) = 1;
    *(s32*)(h + 0x58) = 0;
    *(s32*)(h + 0x5C) = 0;
    *(s32*)(h + 0x60) = 0;
    *(s32*)(h + 0x64) = 0;
    *(s32*)(h + 0x68) = 0;
    if (World_SegmentQuery((u8*)gWorldState, a, b, (u8*)hit, NULL, 0, 0) != 0) {
        res = a[2] - *(f32*)(h + 0x8);
    }
    if (res >= 0.0f) {
        res = 0.0f;
    }
    return res;
}

// 0x801A9A94
// Rotates vector arg2 by the three Euler angles (quarter turns) at arg1+0x17C/0x180/0x184,
// writing xyz to arg0 and copying w.
void Emitter_RotateByEuler(f32* arg0, u8* arg1, f32* arg2) {
    f32 v[3];
    f32 c, s;
    f32 ang;
    f32 x, y, z;

    v[0] = arg2[0];
    ang = 1.5707964f * *(f32*)(arg1 + 0x17C);
    v[1] = arg2[1];
    v[2] = arg2[2];
    c = cosf(ang);
    s = sinf(ang);
    y = v[1] * c + v[2] * -s;
    z = v[2] * c + v[1] * s;
    v[2] = z;
    v[1] = y;
    ang = 1.5707964f * *(f32*)(arg1 + 0x180);
    c = cosf(ang);
    s = sinf(ang);
    z = v[2] * c + v[0] * -s;
    x = v[0] * c + v[2] * s;
    v[0] = x;
    v[2] = z;
    ang = 1.5707964f * *(f32*)(arg1 + 0x184);
    c = cosf(ang);
    s = sinf(ang);
    arg0[3] = arg2[3];
    arg0[2] = v[2];
    y = v[1] * c + v[0] * s;
    x = v[0] * c + v[1] * -s;
    arg0[1] = y;
    arg0[0] = x;
    v[1] = y;
    v[0] = x;
}

// 0x801CE944
// Scales the 0x10C..0x138 float block by 1/256 and sets +0x1E4 to the longest of the three
// vectors there plus the length of the vector at +0x8C.
void fn_801CE944(u8* arg0) {
    f32 k = 0.00390625f;
    f32 x0, y0, z0;
    f32 len0 = 0.0f;
    f32 len1 = 0.0f;
    f32 len2 = 0.0f;
    f32 len3 = 0.0f;
    f32 sq;
    f32 a, b, c;

    x0 = *(f32*)(arg0 + 0x10C) * k;
    y0 = *(f32*)(arg0 + 0x110) * k;
    z0 = *(f32*)(arg0 + 0x114) * k;
    sq = z0 * z0 + (x0 * x0 + y0 * y0);
    *(f32*)(arg0 + 0x10C) = x0;
    *(f32*)(arg0 + 0x110) = y0;
    *(f32*)(arg0 + 0x114) = z0;
    *(f32*)(arg0 + 0x118) = *(f32*)(arg0 + 0x118) * k;
    *(f32*)(arg0 + 0x11C) = *(f32*)(arg0 + 0x11C) * k;
    *(f32*)(arg0 + 0x120) = *(f32*)(arg0 + 0x120) * k;
    *(f32*)(arg0 + 0x124) = *(f32*)(arg0 + 0x124) * k;
    *(f32*)(arg0 + 0x128) = *(f32*)(arg0 + 0x128) * k;
    *(f32*)(arg0 + 0x12C) = *(f32*)(arg0 + 0x12C) * k;
    *(f32*)(arg0 + 0x130) = *(f32*)(arg0 + 0x130) * k;
    *(f32*)(arg0 + 0x134) = *(f32*)(arg0 + 0x134) * k;
    *(f32*)(arg0 + 0x138) = *(f32*)(arg0 + 0x138) * k;
    if (!(sq <= 0.0f)) {
        len0 = sqrtf(sq);
    }

    a = *(f32*)(arg0 + 0x11C);
    b = *(f32*)(arg0 + 0x120);
    c = *(f32*)(arg0 + 0x124);
    sq = c * c + (a * a + b * b);
    if (!(sq <= 0.0f)) {
        len1 = sqrtf(sq);
    }

    a = *(f32*)(arg0 + 0x12C);
    b = *(f32*)(arg0 + 0x130);
    c = *(f32*)(arg0 + 0x134);
    sq = c * c + (a * a + b * b);
    if (!(sq <= 0.0f)) {
        len2 = sqrtf(sq);
    }

    if (!(len0 > len1)) {
        len0 = len1;
    }
    *(f32*)(arg0 + 0x1E4) = len0;
    if (!(len0 > len2)) {
        len0 = len2;
    }

    a = *(f32*)(arg0 + 0x8C);
    b = *(f32*)(arg0 + 0x90);
    c = *(f32*)(arg0 + 0x94);
    sq = c * c + (a * a + b * b);
    *(f32*)(arg0 + 0x1E4) = len0;
    if (!(sq <= 0.0f)) {
        len3 = sqrtf(sq);
    }
    *(f32*)(arg0 + 0x1E4) = *(f32*)(arg0 + 0x1E4) + len3;
}

}  // extern "C"
