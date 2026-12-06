// Assorted small functions from 0x8002BFDC - 0x80138864 (object helpers, path link-up, aim direction).
#include <math.h>
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   ChoiceInit(u8* c);                                         // 0x8020F36C
void   EulerToQuat(Quat* out, const Vec3* euler);                 // 0x80145B00
u8*    GetGlobalSettings(void);                                   // 0x801D2BF8

void*  LimbSpawnForPart(void* part, s32 slot, s32 def, s32 flag, s32 a);   // 0x8003DDE8
void*  LimbCreateSlot(void* id, void* part);                         // 0x8004FFB4

s32    fn_801B5510(u8* a, u8* b, s32 c, f32* v, s32 d);           // 0x801B5510

u32    fn_801EC880(u8* p, u32 hash);                              // 0x801EC880
u8*    fn_801F06FC(void);                                         // 0x801F06FC (returns the world params block)

void   operator_delete(void* p);                                  // 0x801D426C

extern u8  gWorldState[];                                         // 0x803E6D00
extern f32 lbl_805FCB80;                                          // 0.0f

extern f32 lbl_805FE510;                                          // 0.0f
extern f32 lbl_805FE514;                                          // 1.0f
extern f32 lbl_805FE518;                                          // 2/pi

extern "C++" s32 gZoneResourceSize;                               // 0x805FB94C

}

extern "C" {

// 0x8002BFDC
// Zeroes the fields at +4..+0x30 (two Vec3 and five more floats); returns the object.
u8* PathSegment_Init(u8* p) {
    f32 z = lbl_805FCB80;
    *(f32*)(p + 0x4)  = z;
    *(f32*)(p + 0x8)  = z;
    *(f32*)(p + 0xC)  = z;
    *(f32*)(p + 0x10) = z;
    *(f32*)(p + 0x14) = z;
    *(f32*)(p + 0x18) = z;
    *(f32*)(p + 0x1C) = z;
    *(f32*)(p + 0x20) = z;
    *(f32*)(p + 0x24) = z;
    *(f32*)(p + 0x28) = z;
    *(f32*)(p + 0x2C) = z;
    *(f32*)(p + 0x30) = z;
    return p;
}

// 0x8002C040
// Deleting destructor: frees the object when del > 0.
u8* PathSegment_Delete(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}

// 0x8003DA7C
// Walks the world param list and bumps each entry's value at +8 to (id + 1) when the id at +0xC
// lies within the global settings' summed count ranges.
void fn_8003DA7C(void) {
    s32 i = 0;
    s32 off = 0;
    u8* list = **(u8***)(fn_801F06FC() + 0x8);   // the level header: part list at +0x44, count +0x48
    while (i < *(s32*)(list + 0x48) && *(s32*)(*(u8**)(list + 0x44) + off) != 0) {
        u32 id = *(u32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0xC) & 0xFFFF;
        if (*(s32*)(GetGlobalSettings() + 0x68) + 1 <= (s32)id) {
            s32 a = *(s32*)(GetGlobalSettings() + 0x68);
            s32 b = *(s32*)(GetGlobalSettings() + 0x7C);
            s32 c = *(s32*)(GetGlobalSettings() + 0x6C);
            s32 d = *(s32*)(GetGlobalSettings() + 0x70);
            s32 e = *(s32*)(GetGlobalSettings() + 0x74);
            s32 f = *(s32*)(GetGlobalSettings() + 0x78);
            if ((s32)id <= f + (e + (d + (c + (b + a))))) {
                *(s32*)(*(u8**)(*(u8**)(list + 0x44) + off) + 0x8) = id + 1;
            }
        }
        off += 4;
        i++;
    }
}

// 0x8003DFCC
// Builds the part for the given args and registers it (forwarding the caller's own arguments).
void* LimbSpawnWithSlot(u8* part, s32 slot, s32 def, s32 flag, s32 a) {
    return LimbCreateSlot(LimbSpawnForPart(part, slot, def, flag, a), part);
}

// 0x8003FB24
// Constructor: clears the state fields, inits the choice at +0x8C, and points ten link slots
// (every 0xC bytes from +0) back at the object.
u8* DebugActionMenu_Init(u8* p) {
    *(s32*)(p + 0x84) = 0;
    *(u8*)(p + 0x88) = 0;
    ChoiceInit(p + 0x8C);
    *(u8*)(p + 0x98) = 0;
    *(u8**)(p + 0x0)  = p;
    *(u8**)(p + 0xC)  = p;
    *(u8**)(p + 0x18) = p;
    *(u8**)(p + 0x24) = p;
    *(u8**)(p + 0x30) = p;
    *(u8**)(p + 0x3C) = p;
    *(u8**)(p + 0x48) = p;
    *(u8**)(p + 0x54) = p;
    *(u8**)(p + 0x60) = p;
    *(u8**)(p + 0x6C) = p;
    return p;
}

// 0x800CD020
// Finds the zone object with id 0xF8772B70 (stapling_reticleA), makes it the active one at
// arg0+0x274, tags it, rebuilds its transform, looks up its two node hashes and links it back.
void fn_800CD020(u8* arg0) {
    f32 zero = lbl_805FE510;
    f32 one = lbl_805FE514;
    f32 k = lbl_805FE518;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    s32 i = 0;
    while (i < *(s32*)(*(u8**)gWorldState + 0x4)) {
        s32 j = 0;
        s32 off = 0;
        while (j < *(s32*)(zone + 0x98)) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + off);
            u8* info = *(u8**)(obj + 0x9C);
            s32 id = info != NULL ? *(s32*)(info + 0x8) : 0;
            if (id == (s32)0xF8772B70u) {  // "stapling_reticleA"
                *(u8**)(arg0 + 0x274) = obj;
                *(u32*)(obj + 0xF0) = 0xD9D1E8B2u;
                *(u32*)(obj + 0xF4) = 0x757B006Fu;
                u8* o = *(u8**)(arg0 + 0x274);
                *(u32*)(o + 0x15C) |= 0x400000;
                u8* o2 = *(u8**)(arg0 + 0x274);
                u8* xf = *(u8**)(o2 + 0x4);
                *(f32*)(xf + 0x0) = *(f32*)(o2 + 0xC8);
                *(f32*)(xf + 0x4) = *(f32*)(o2 + 0xCC);
                *(f32*)(xf + 0x8) = *(f32*)(o2 + 0xD0);
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x10000000;
                f32 q[4];
                f32 e[3];
                q[0] = zero;
                q[1] = zero;
                q[2] = zero;
                q[3] = one;
                u8* o3 = *(u8**)(arg0 + 0x274);
                e[0] = *(f32*)(o3 + 0xD4) * k;
                e[1] = *(f32*)(o3 + 0xD8) * k;
                e[2] = *(f32*)(o3 + 0xDC) * k;
                EulerToQuat((Quat*)q, (const Vec3*)e);
                u8* o4 = *(u8**)(arg0 + 0x274);
                u8* xf2 = *(u8**)(o4 + 0x4);
                *(f32*)(xf2 + 0xC) = q[0];
                *(f32*)(xf2 + 0x10) = q[1];
                *(f32*)(xf2 + 0x14) = q[2];
                *(f32*)(xf2 + 0x18) = q[3];
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x10000000;
            }
            j++;
            off += 4;
        }
        i++;
    }
    u8* obj = *(u8**)(arg0 + 0x274);
    *(u32*)(obj + 0x264) = *(u32*)(arg0 + 0x7C4);
    *(s32*)(obj + 0x270) = -1;
    *(s32*)(obj + 0x274) = -1;
    *(u32*)(obj + 0x270) = fn_801EC880(obj + 0x94, 0x5B6F7FB7u);
    *(u32*)(obj + 0x274) = fn_801EC880(obj + 0x94, 0x985CF4A4u);
    if (*(u8*)(obj + 0x27D) == 0) {
        *(f32*)(obj + 0x280) = *(f32*)(obj + 0x8);
        *(f32*)(obj + 0x284) = *(f32*)(obj + 0xC);
        *(f32*)(obj + 0x288) = *(f32*)(obj + 0x10);
        *(u8*)(obj + 0x27D) = 1;
    }
    f32 s = lbl_805FE514;
    f32 sx = *(f32*)(obj + 0x280) * s;
    f32 sy = *(f32*)(obj + 0x284) * s;
    f32 sz = *(f32*)(obj + 0x288) * s;
    *(f32*)(obj + 0x8) = sx;
    *(f32*)(obj + 0xC) = sy;
    *(f32*)(obj + 0x10) = sz;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    u8* active = *(u8**)(arg0 + 0x274);
    if (arg0 != NULL) {
        *(u8**)(active + 0x26C) = arg0;
        f32 z = lbl_805FE510;
        u8* node = *(u8**)(active + 0x98) + *(s32*)(active + 0x274) * 0xC8;
        f32 v[3];
        v[0] = *(f32*)(node + 0x2C) + (*(f32*)(node + 0x20) * z + (*(f32*)(node + 0x8) * z + *(f32*)(node + 0x14) * z));
        v[1] = *(f32*)(node + 0x30) + (*(f32*)(node + 0x24) * z + (*(f32*)(node + 0xC) * z + *(f32*)(node + 0x18) * z));
        v[2] = *(f32*)(node + 0x34) + (*(f32*)(node + 0x28) * z + (*(f32*)(node + 0x10) * z + *(f32*)(node + 0x1C) * z));
        if (fn_801B5510(active, arg0, *(s32*)(node + 0x4), v, 1) != 0) {
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= 0xFFFFFFFEu;
        }
    }
}

// 0x80138864
// Returns element idx (0x30 bytes each, array at +0xB0) when idx is below the sum of the global
// settings' thirteen count fields, else NULL.
u8* fn_80138864(u8* obj, s32 idx) {
    s32 ok = 0;
    if (idx >= 0) {
        s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
        s32 b = *(s32*)(GetGlobalSettings() + 0x34);
        s32 c = *(s32*)(GetGlobalSettings() + 0x50);
        s32 d = *(s32*)(GetGlobalSettings() + 0x54);
        s32 e = *(s32*)(GetGlobalSettings() + 0x58);
        s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
        s32 g = *(s32*)(GetGlobalSettings() + 0x60);
        s32 h = *(s32*)(GetGlobalSettings() + 0x64);
        s32 i = *(s32*)(GetGlobalSettings() + 0x38);
        s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
        s32 k = *(s32*)(GetGlobalSettings() + 0x40);
        s32 l = *(s32*)(GetGlobalSettings() + 0x44);
        s32 m = *(s32*)(GetGlobalSettings() + 0x48);
        if (idx < m + (l + (k + (j + (i + (h + (g + (f + (e + (d + (c + (b + a))))))))))))
            ok = 1;
    }
    if (ok != 0) return *(u8**)(obj + 0xB0) + idx * 0x30;
    return NULL;
}

}  // extern "C"
