// Draft fixes (miss665): UI element update, collision shape overlap tests, hit-plane sweeps, error text lookup.
#include <math.h>

#include "types.h"

extern "C" {

extern f32 lbl_806001DC;    // 0x806001DC (0.0)
extern f32 lbl_80600258;    // 0x80600258 (0.0)

}

extern "C" {

// 0x801F8764
// Walks the hit-plane ring buffer (count +0xC, head +0x10, 0x84-byte entries at +4, ids at +8) from
// index while the entry position (plus start) stays on the near side of the plane, then keeps
// walking while it is past threshold f1, summing |distance| into *outT. Returns the number of
// entries stepped, or -1 if none was found or the entry id equals *outU (otherwise stored there).
s32 fn_801F8764(u8* list, s32 mode, f32* normal, s32 index, f32* outT, u32* outU, f32* start, f32 f1) {
    f32 px, py, pz;
    s32 n;
    *outT = lbl_806001DC;
    n = *(s32*)(list + 0xc);
    while (index < n) {
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % n) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        if (normal[2] * pz + (normal[0] * px + normal[1] * py) > f1) break;
        index++;
    }
    n = *(s32*)(list + 0xc);
    if (index == n) return -1;
    u32 id = ((u32*)*(u8**)(list + 0x8))[(*(s32*)(list + 0x10) + index) % n];
    if (*outU == id) return -1;
    *outU = id;
    s32 first = index;
    while (index < *(s32*)(list + 0xc)) {
        s32 cnt = *(s32*)(list + 0xc);
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % cnt) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        f32 d = normal[2] * pz + (normal[0] * px + normal[1] * py);
        if (d < f1) break;
        index++;
        *outT += fabsf(d);
    }
    n = *(s32*)(list + 0xc);
    if (index >= n) index = n - 1;
    return index - first;
}

// 0x801FA0A8
// Same ring-buffer walk as fn_801F8764 but on |distance| to the plane and without the id check:
// skips entries closer than f1, then counts entries at least f1 away (summing |distance| into
// *outT). Returns that count, or -1 if the whole ring was skipped.
s32 fn_801FA0A8(u8* list, s32 mode, f32* plane, s32 index, f32* outT, f32* start, f32 f1) {
    f32 px, py, pz;
    s32 n;
    *outT = lbl_80600258;
    n = *(s32*)(list + 0xc);
    while (index < n) {
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % n) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        if (fabsf(plane[2] * pz + (plane[0] * px + plane[1] * py)) > f1) break;
        index++;
    }
    if (index == *(s32*)(list + 0xc)) return -1;
    s32 first = index;
    while (index < *(s32*)(list + 0xc)) {
        s32 cnt = *(s32*)(list + 0xc);
        u8* e = *(u8**)(list + 0x4) + ((*(s32*)(list + 0x10) + index) % cnt) * 0x84;
        if (mode == 0) {
            px = *(f32*)(e + 0xc);
            py = *(f32*)(e + 0x10);
            pz = *(f32*)(e + 0x14);
        } else {
            px = *(f32*)(e + 0x68);
            py = *(f32*)(e + 0x6c);
            pz = *(f32*)(e + 0x70);
        }
        px += start[0];
        py += start[1];
        pz += start[2];
        f32 d = plane[2] * pz + (plane[0] * px + plane[1] * py);
        if (fabsf(d) < f1) break;
        index++;
        *outT += fabsf(d);
    }
    return index - first;
}

}  // extern "C"
