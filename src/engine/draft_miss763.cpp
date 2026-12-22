// Drafts miss763: renderer-state records at 0x80176xxx-0x8017Axxx: property setter/getter pairs,
// the record stream reader/writer, and the GX state setup for drawing one record.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"

extern "C++" void ShadowDepthWrite_Disable(void);   // 0x80154358 (defined in small_8015.cpp)

extern "C" {
void GX_SetClearColor(f32* v);                                          // 0x80148D94
void fn_801487CC(const f32* a, const f32* b, const f32* c, const f32* d); // 0x801487CC
void GX_ResendVertexDesc(void);                                                 // 0x80149594

void fn_8015428C(s32 a);                                                // 0x8015428C

void Texture_ProgramGX(u8* a);                                                // 0x8015A39C (the call site also passes r4 = r31 + 4 and f1 = the width, which it ignores)

void SgPass0_UpdateOwnerClass(u8* p);                                                // 0x80176D18
void fn_801776C8(f32* m);                                               // 0x801776C8
void GX_LoadTextureState(u8* p);                                                // 0x80177748
u16  BlendOp_ToGlEnum(u32 idx);                                              // 0x80178CC4
s32  BlendOp_FromGlEnum(s32 id);                                               // 0x80178D2C
u16  BlendFactor_ToGlEnum(u32 idx);                                              // 0x80178DEC
s32  BlendFactor_FromGlEnum(s32 id);                                               // 0x80178E9C

extern u8   gGXCopyFilter;       // 0x805F9212 (copy filter value)

extern u8   gGXShadowFlags;       // 0x805FB50C (GX shadow flags byte)

extern s32  lbl_805FB5C0;       // 0x805FB5C0 (disables the record's pipeline when set)
extern f32* lbl_805FB5D4;       // 0x805FB5D4 (override matrix block: 20 floats, or NULL)
}

static inline f32 U2F(u32 v) { f32 f; memcpy(&f, &v, 4); return f; }
static inline u32 F2U(f32 f) { u32 v; memcpy(&v, &f, 4); return v; }
static inline s32 ClampS(s32 v, s32 lo, s32 hi) { return v < lo ? lo : (v > hi ? hi : v); }

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBp(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

extern "C" {

// 0x801767BC
// Property setter by index (0..0x1A): copies a float/bool/word value into the record. Float
// properties are raw 32-bit copies; the 0x4C and 0x54 properties also re-derive the owner's class
// and flag bytes (SgPass0_UpdateOwnerClass).
void SgPass0_SetProperty(u8* obj, u32 idx, s32 val) {
    switch (idx) {
    case 0x00: *(u8*)(obj + 0x04) = (val != 0); break;
    case 0x01: *(u8*)(obj + 0x05) = (val != 0); break;
    case 0x02: *(s32*)(obj + 0x08) = val; break;
    case 0x03: *(s32*)(obj + 0x0C) = val; break;
    case 0x04: *(s32*)(obj + 0x10) = val; break;
    case 0x05:
        *(s32*)(obj + 0x4C) = val;
        SgPass0_UpdateOwnerClass(obj);
        break;
    case 0x06: *(s32*)(obj + 0x18) = val; break;
    case 0x07: *(s32*)(obj + 0x1C) = val; break;
    case 0x08: *(s32*)(obj + 0x20) = val; break;
    case 0x09: *(s32*)(obj + 0x28) = val; break;
    case 0x0A: *(s32*)(obj + 0x2C) = val; break;
    case 0x0B: *(s32*)(obj + 0x30) = val; break;
    case 0x0C: *(s32*)(obj + 0x38) = val; break;
    case 0x0D: *(s32*)(obj + 0x3C) = val; break;
    case 0x0E: *(s32*)(obj + 0x40) = val; break;
    case 0x0F: *(s32*)(obj + 0x48) = val; break;
    case 0x10: *(s32*)(obj + 0x50) = val; break;
    case 0x11:
        *(s32*)(obj + 0x54) = val;
        SgPass0_UpdateOwnerClass(obj);
        break;
    case 0x12: *(u8*)(obj + 0x58) = (val != 0); break;
    case 0x13: *(u8*)(obj + 0x59) = (val != 0); break;
    case 0x14: *(u8*)(obj + 0x5A) = (val != 0); break;
    case 0x15: *(s32*)(obj + 0x5C) = val; break;
    case 0x16: *(s32*)(obj + 0x60) = val; break;
    case 0x17: *(u8*)(obj + 0x64) = (val != 0); break;
    case 0x18: *(u8*)(obj + 0x65) = (val != 0); break;
    case 0x19: *(u8*)(obj + 0x66) = (val != 0); break;
    case 0x1A: *(u8*)(obj + 0x67) = (val != 0); break;
    default: break;
    }
}

// 0x80176E20
// Draws one record: composes the record's 3x4 transform with the camera transform b (or loads
// camera b's second block when the record is disabled), selects the line pipeline for the owner,
// then applies the fog / blend / cull / copy-filter state selected by the record's mode fields.
void SgPass0_BeginDraw(u8* a, u8* b) {
    if (*(u8*)(a + 4) != 0) {
        f32 m[20];
        f32* bf = (f32*)b;
        m[0] = *(f32*)(a + 0x08);
        m[1] = *(f32*)(a + 0x0C);
        m[2] = *(f32*)(a + 0x10);
        m[3] = *(f32*)(a + 0x14);
        m[4] = *(f32*)(a + 0x18);
        m[5] = *(f32*)(a + 0x1C);
        m[6] = *(f32*)(a + 0x20);
        m[7] = *(f32*)(a + 0x24);
        m[8] = 1.0f;
        m[9] = 1.0f;
        m[10] = 1.0f;
        m[11] = *(f32*)(a + 0x4C);
        m[12] = *(f32*)(a + 0x28);
        m[13] = *(f32*)(a + 0x2C);
        m[14] = *(f32*)(a + 0x30);
        m[15] = *(f32*)(a + 0x34);
        m[16] = *(f32*)(a + 0x38);
        m[17] = *(f32*)(a + 0x3C);
        m[18] = *(f32*)(a + 0x40);
        m[19] = *(f32*)(a + 0x44);
        if (lbl_805FB5D4 != NULL) {
            for (s32 i = 0; i < 20; i++) m[i] = lbl_805FB5D4[i];
        }
        if (*(u8*)(a + 5) == 0) {
            m[16] = 0.0f;
            m[17] = 0.0f;
            m[18] = 0.0f;
            m[19] = 0.0f;
        }
        f32 va[4] = {m[0] * bf[0] + m[12], m[1] * bf[1] + m[13], m[2] * bf[2] + m[14],
                     m[3] * bf[3] + m[15]};
        f32 vb[4] = {m[4] * bf[4], m[5] * bf[5], m[6] * bf[6], m[7] * bf[7]};
        f32 vc[4] = {m[16], m[17], m[18], m[19]};
        f32 vd[4] = {m[8] * bf[4], m[9] * bf[5], m[10] * bf[6], m[11] * bf[7]};
        fn_801487CC(va, vb, vc, vd);
    } else {
        f32 bf[4] = {*(f32*)(b + 0x10), *(f32*)(b + 0x14), *(f32*)(b + 0x18), *(f32*)(b + 0x1C)};
        GX_SetClearColor((f32*)bf);
    }

    u8* owner = *(u8**)(a + 0);
    u8* r30 = *(u8**)(owner + 0x1C);
    u8* r31 = *(u8**)(owner + 0x20);
    if (*(u8**)(b + 0x64) != NULL) {
        r30 = *(u8**)(b + 0x64);
        r31 = NULL;
    }
    if (lbl_805FB5C0 != 0) {
        r30 = NULL;
        r31 = NULL;
    }
    if (r30 != NULL) {
        f32* xf = *(f32**)(owner + 0x3C);
        if (xf != NULL) fn_801776C8(xf);
        u8 c64 = *(u8*)(a + 0x64);
        u8 c65 = *(u8*)(a + 0x65);
        if (c64 == 0 || c65 == 0) {
            GxBp(0xFE00000F);
            GxBp(0x80000000u | (c64 != 0) | ((u32)(c65 != 0) << 2));
        }
        u8 c66 = *(u8*)(a + 0x66);
        u8 c67 = *(u8*)(a + 0x67);
        if (c66 == 0 || c67 == 0) {
            GxBp(0xFE000090);
            GxBp(0x80000000u | ((u32)(c66 != 0) << 7) | ((u32)(c67 != 0) << 4));
        }
        if (r31 != NULL) {
            // Width for the second image: max(a[0x50], b[0x60]), or lbl_805F9320 when it is >= 0.
            // Texture_ProgramGX ignores it (it takes only the descriptor), so it is not forwarded.
            Texture_ProgramGX(r30 + 4);
        } else {
            GX_LoadTextureState(r30 + 4);
        }
    } else {
        GX_ResendVertexDesc();
    }

    u32 mode = (u32)*(s32*)(a + 0x54);
    if (mode != 0 && mode <= 7) {
        static const u32 kTev[8] = {0, 0x41000420, 0x41000920, 0x41000360,
                                    0x410002A0, 0x41000420, 0x41000920, 0x41000100};
        GxBp(0xFE000FE0);
        GxBp(kTev[mode]);
    }
    if (*(u8*)(a + 0x58) == 0) ShadowDepthWrite_Disable();
    if (*(u8*)(a + 0x59) == 0) {
        GxBp(0xFE000018);
        GxBp(0x41000000);
    }
    if (*(u8*)(a + 0x5A) == 0) fn_8015428C(0);

    u32 z = (u32)*(s32*)(a + 0x5C);
    if (z != 5 && z <= 7) {
        static const u32 kZ[8] = {0x40000000, 0x4000000E, 0x40000004, 0x4000000A,
                                  0x40000002, 0, 0x40000008, 0x4000000C};
        GxBp(0xFE00000E);
        GxBp(kZ[z]);
    }

    switch (*(s32*)(a + 0x60)) {
    case 0:
        gGXShadowFlags = (u8)(gGXShadowFlags & ~8);
        GxBp(0xFE00C000);
        GxBp(0);
        break;
    case 1: {
        u8 flags = gGXShadowFlags;
        gGXCopyFilter = 1;
        if (flags & 8) {
            GxBp(0xFE00C000);
            GxBp(0x4000);
        }
        break;
    }
    default:
        break;
    }
}

// 0x80178FC0
// Property setter by id: 0x3A4 sets the state word, 0x3A5..0x3B6 are raw float copies, 0x3B7..0x476
// address eight 0x18-byte sub-records (24 properties each), 0x477..0x48C the trailing parameter
// block. Float values arrive as raw 32-bit words (val).
void PassParams_SetProperty(u8* obj, s32 idx, s32 val) {
    if (idx < 0x3A5) {
        if (idx == 0x3A4) *(s32*)(obj + 0x54) = val;
        return;
    }
    if (idx < 0x3B7) {
        static const u8 kOff[18] = {0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x20, 0x24,
                                    0x28, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C};
        *(s32*)(obj + kOff[idx - 0x3A5]) = val;
        return;
    }
    if (idx < 0x477) {
        s32 n = (idx - 0x3B7) / 0x18;
        u8* rec = obj + n * 0x18;
        u32 k = (u32)(idx - n * 0x18 - 0x3B7);
        f32 f = U2F((u32)val);
        u32 w;
        switch (k) {
        case 0: *(u16*)(rec + 0x58) = (u16)ClampS((s32)lrintf(256.0f * f), 0, 0xC00); break;
        case 1: *(u16*)(rec + 0x5A) = (u16)ClampS((s32)lrintf(256.0f * f), 0, 0xC00); break;
        case 2: *(u16*)(rec + 0x60) = (u16)((u32)lrintf(256.0f * f) & 0x1FFF); break;
        case 3: *(u8*)(rec + 0x62) = (u8)(val + 1); break;
        case 4: *(u8*)(rec + 0x63) = (u8)(val + 1); break;
        case 5: *(u8*)(rec + 0x64) = (u8)(val + 1); break;
        case 6:
            w = *(u32*)(rec + 0x5C) & 0xFF00FFFFu;
            *(u32*)(rec + 0x5C) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 16);
            break;
        case 7:
            w = *(u32*)(rec + 0x5C) & 0xFFFF00FFu;
            *(u32*)(rec + 0x5C) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 8);
            break;
        case 8:
            w = *(u32*)(rec + 0x5C) & 0xFFFFFF00u;
            *(u32*)(rec + 0x5C) = w | (u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF);
            break;
        case 9:
            w = *(u32*)(rec + 0x5C) & 0x00FFFFFFu;
            *(u32*)(rec + 0x5C) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 24);
            break;
        case 10: *(u8*)(rec + 0x65) = (u8)val; break;
        case 11: *(u8*)(rec + 0x66) = (u8)val; break;
        case 12: *(u8*)(rec + 0x67) = (u8)((*(u8*)(rec + 0x67) & 0xFE) | (val != 0 ? 0x01 : 0)); break;
        case 13: *(u8*)(rec + 0x67) = (u8)((*(u8*)(rec + 0x67) & ~0x02) | (val != 0 ? 0x02 : 0)); break;
        case 14: *(u8*)(rec + 0x67) = (u8)((*(u8*)(rec + 0x67) & ~0x04) | (val != 0 ? 0x04 : 0)); break;
        case 15:
            if (val == 0) *(u8*)(rec + 0x68) = 1;
            else if (val == 1) *(u8*)(rec + 0x68) = 2;
            else if (val == 2) *(u8*)(rec + 0x68) = 7;
            break;
        case 16:
            if (val == 0) *(u8*)(rec + 0x69) = 1;
            else if (val == 1) *(u8*)(rec + 0x69) = 2;
            else if (val == 2) *(u8*)(rec + 0x69) = 4;
            break;
        case 17:
            if (val == 0) *(u8*)(rec + 0x6A) = 1;
            else if (val == 1) *(u8*)(rec + 0x6A) = 2;
            break;
        case 18: *(u8*)(rec + 0x6B) = (u8)(val + 1); break;
        case 19: *(u8*)(rec + 0x6C) = (u8)val; break;
        case 20: *(u8*)(rec + 0x6D) = (u8)((*(u8*)(rec + 0x6D) & 0xFE) | (val != 0 ? 0x01 : 0)); break;
        case 21: *(u8*)(rec + 0x6D) = (u8)((*(u8*)(rec + 0x6D) & ~0x02) | (val != 0 ? 0x02 : 0)); break;
        case 22: *(u8*)(rec + 0x6D) = (u8)((*(u8*)(rec + 0x6D) & ~0x04) | (val != 0 ? 0x04 : 0)); break;
        case 23: *(u8*)(rec + 0x6D) = (u8)(*(u8*)(rec + 0x6D) | (val != 0 ? 0x08 : 0)); break;  // only sets
        default: break;
        }
        return;
    }
    u32 k = (u32)(idx - 0x477);
    if (k > 0x15) return;
    f32 f = U2F((u32)val);
    u32 w;
    switch (k) {
    case 0: *(s32*)(obj + 0x118) = val; break;
    case 1: {
        *(u8*)(obj + 0x136) = (u8)val;
        u8 v = (u8)val;
        u8* sub = *(u8**)(obj + 0x50);
        if (v == 2) *(u8*)(sub + 0xD) = 2;
        else if (v == 3) *(u8*)(sub + 0xD) = 3;
        else *(u8*)(sub + 0xD) = 1;
        *(u8*)(*(u8**)(obj + 0x50) + 0xE) = 1;
        break;
    }
    case 2: *(u16*)(obj + 0x11C) = BlendOp_ToGlEnum((u32)val); break;
    case 3: *(u16*)(obj + 0x11E) = BlendFactor_ToGlEnum((u32)val); break;
    case 4: *(u16*)(obj + 0x120) = BlendFactor_ToGlEnum((u32)val); break;
    case 5: *(u16*)(obj + 0x122) = BlendOp_ToGlEnum((u32)val); break;
    case 6: *(u16*)(obj + 0x124) = BlendFactor_ToGlEnum((u32)val); break;
    case 7: *(u16*)(obj + 0x126) = BlendFactor_ToGlEnum((u32)val); break;
    case 8:
        w = *(u32*)(obj + 0x128) & 0xFF00FFFFu;
        *(u32*)(obj + 0x128) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 16);
        break;
    case 9:
        w = *(u32*)(obj + 0x128) & 0xFFFF00FFu;
        *(u32*)(obj + 0x128) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 8);
        break;
    case 10:
        w = *(u32*)(obj + 0x128) & 0xFFFFFF00u;
        *(u32*)(obj + 0x128) = w | (u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF);
        break;
    case 11:
        w = *(u32*)(obj + 0x128) & 0x00FFFFFFu;
        *(u32*)(obj + 0x128) = w | ((u32)ClampS((s32)lrintf(255.0f * f), 0, 0xFF) << 24);
        break;
    case 12: *(u16*)(obj + 0x134) = (val != 0) ? (u16)(val + 0x14FF) : 0; break;
    case 13: *(u16*)(obj + 0x132) = (u16)(val + 0x200); break;
    case 14: *(u32*)(obj + 0x12C) = (*(u32*)(obj + 0x12C) & ~0x00010000u) | (val != 0 ? 0x00010000u : 0); break;
    case 15: *(u32*)(obj + 0x12C) = (*(u32*)(obj + 0x12C) & ~0x00000100u) | (val != 0 ? 0x00000100u : 0); break;
    case 16: *(u32*)(obj + 0x12C) = (*(u32*)(obj + 0x12C) & ~0x00000001u) | (val != 0 ? 0x00000001u : 0); break;
    case 17: *(u32*)(obj + 0x12C) = (*(u32*)(obj + 0x12C) & ~0x01000000u) | (val != 0 ? 0x01000000u : 0); break;
    case 18: *(u8*)(obj + 0x137) = (val != 0); break;
    case 19: {
        u32 r = 0x405;
        if (val == 0) r = 0;
        else if (val == 1) r = 0x404;
        else if (val == 2) r = 0x405;
        else if (val == 3) r = 0x408;
        *(u16*)(obj + 0x130) = (u16)r;
        break;
    }
    case 20: *(u8*)(obj + 0x138) = (val != 0); break;
    case 21: *(u8*)(obj + 0x139) = (val != 0); break;
    default: break;
    }
}

// 0x801799BC
// Property getter matching PassParams_SetProperty (same ids): returns the value as a raw 32-bit word (floats
// as their bit pattern; sub-record ids select one of eight 0x18-byte records). 0x3A3 reads 1.
u32 PassParams_GetProperty(u8* obj, s32 idx) {
    u32 r = 0;
    if (idx < 0x3A5) {
        if (idx == 0x3A4) return (u32) * (s32*)(obj + 0x54);
        if (idx >= 0x3A3) r = 1;
        return r;
    }
    if (idx < 0x3B7) {
        static const u8 kOff[18] = {0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x20, 0x24,
                                    0x28, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C};
        return *(u32*)(obj + kOff[idx - 0x3A5]);
    }
    if (idx < 0x477) {
        s32 n = (idx - 0x3B7) / 0x18;
        u8* rec = obj + n * 0x18;
        u32 k = (u32)(idx - n * 0x18 - 0x3B7);
        u32 w;
        switch (k) {
        case 0: r = F2U(0.00390625f * (f32)*(u16*)(rec + 0x58)); break;
        case 1: r = F2U(0.00390625f * (f32)*(u16*)(rec + 0x5A)); break;
        case 2: {
            u32 hi = (u32)*(u16*)(rec + 0x60) >> 12;
            s32 v = (s32)((~(hi - 1) & ~0xFFFu) | *(u16*)(rec + 0x5A));
            r = F2U(0.00390625f * (f32)v);
            break;
        }
        case 3: r = (u32)(*(u8*)(rec + 0x62) - 1); break;
        case 4: r = (u32)(*(u8*)(rec + 0x63) - 1); break;
        case 5: r = (u32)(*(u8*)(rec + 0x64) - 1); break;
        case 6: w = *(u32*)(rec + 0x5C); r = F2U((1.0f / 255.0f) * (f32)((w >> 16) & 0xFF)); break;
        case 7: w = *(u32*)(rec + 0x5C); r = F2U((1.0f / 255.0f) * (f32)((w >> 8) & 0xFF)); break;
        case 8: w = *(u32*)(rec + 0x5C); r = F2U((1.0f / 255.0f) * (f32)(w & 0xFF)); break;
        case 9: w = *(u32*)(rec + 0x5C); r = F2U((1.0f / 255.0f) * (f32)(w >> 24)); break;
        case 10: r = *(u8*)(rec + 0x65); break;
        case 11: r = *(u8*)(rec + 0x66); break;
        case 12: r = *(u8*)(rec + 0x67) & 1; break;
        case 13: r = (*(u8*)(rec + 0x67) >> 1) & 1; break;
        case 14: r = (*(u8*)(rec + 0x67) >> 2) & 1; break;
        case 15: {
            u8 c = *(u8*)(rec + 0x68);
            r = (c == 2) ? 1 : (c == 7) ? 2 : 0;
            break;
        }
        case 16: {
            u8 c = *(u8*)(rec + 0x69);
            r = (c == 2) ? 1 : (c == 4) ? 2 : 0;
            break;
        }
        case 17: r = (*(u8*)(rec + 0x6A) == 2) ? 1 : 0; break;
        case 18: r = (u32)(*(u8*)(rec + 0x6B) - 1); break;
        case 19: r = *(u8*)(rec + 0x6C); break;
        case 20: r = *(u8*)(rec + 0x6D) & 1; break;
        case 21: r = (*(u8*)(rec + 0x6D) >> 1) & 1; break;
        case 22: r = (*(u8*)(rec + 0x6D) >> 2) & 1; break;
        case 23: r = (*(u8*)(rec + 0x6D) >> 3) & 1; break;
        default: break;
        }
        return r;
    }
    u32 k = (u32)(idx - 0x477);
    if (k > 0x15) return 0;
    u32 w;
    switch (k) {
    case 0: r = *(u32*)(obj + 0x118); break;
    case 1: r = *(u8*)(obj + 0x136); break;
    case 2: r = (u32)BlendOp_FromGlEnum(*(u16*)(obj + 0x11C)); break;
    case 3: r = (u32)BlendFactor_FromGlEnum(*(u16*)(obj + 0x11E)); break;
    case 4: r = (u32)BlendFactor_FromGlEnum(*(u16*)(obj + 0x120)); break;
    case 5: r = (u32)BlendOp_FromGlEnum(*(u16*)(obj + 0x122)); break;
    case 6: r = (u32)BlendFactor_FromGlEnum(*(u16*)(obj + 0x124)); break;
    case 7: r = (u32)BlendFactor_FromGlEnum(*(u16*)(obj + 0x126)); break;
    case 8: w = *(u32*)(obj + 0x128); r = F2U((1.0f / 255.0f) * (f32)((w >> 16) & 0xFF)); break;
    case 9: w = *(u32*)(obj + 0x128); r = F2U((1.0f / 255.0f) * (f32)((w >> 8) & 0xFF)); break;
    case 10: w = *(u32*)(obj + 0x128); r = F2U((1.0f / 255.0f) * (f32)(w & 0xFF)); break;
    case 11: w = *(u32*)(obj + 0x128); r = F2U((1.0f / 255.0f) * (f32)(w >> 24)); break;
    case 12: {
        u32 v = *(u16*)(obj + 0x134);
        r = (v != 0) ? (v - 0x14FF) : 0;
        break;
    }
    case 13: r = (u32)(*(u16*)(obj + 0x132) - 0x200); break;
    case 14: r = (*(u32*)(obj + 0x12C) >> 16) & 1; break;
    case 15: r = (*(u32*)(obj + 0x12C) >> 8) & 1; break;
    case 16: r = *(u32*)(obj + 0x12C) & 1; break;
    case 17: r = (*(u32*)(obj + 0x12C) >> 24) & 1; break;
    case 18: r = (*(u8*)(obj + 0x137) != 0); break;
    case 19: r = 0; break;
    case 20: r = (*(u8*)(obj + 0x138) != 0); break;
    case 21: r = (*(u8*)(obj + 0x139) != 0); break;
    default: break;
    }
    return r;
}

}  // extern "C"
