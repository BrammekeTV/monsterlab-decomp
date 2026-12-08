// Reactor / zone-trigger object updates, screen-ray unprojection and the leak-plate controller.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void* PhysicsBodyGet(void* handle);                                                          // 0x801B1840

BOOL ZoneIsLoaded(void* world, s32 zone);                                                    // 0x8012F408

u8* AnimSet_FindActiveRecordByHash(u8* table, u32 hash, s32 key);                                               // 0x801ABF0C
u8* AnimSet_FindNextRecordByHash(u8* table, u32 hash, s32 key, u8* prev);                                     // 0x801AC024

extern u8 gWorldState[];       // 0x803E6D00

extern f32 lbl_805FD300;  // 0.0f
extern f32 lbl_805FD304;  // 1.0f
extern f32 lbl_805FD348;  // 0.8f

static const u32 kHashTableA = 0xFC17C3F3u;
static const u32 kHashTableB = 0x5AE1E03Eu;

// 0x80059A88
// Decides whether the target at +0x6BC is out of range of this object (distance versus the two
// radii plus 0.8). Out of range sets flag 4 and a velocity along the +0xB0 scale; otherwise it
// clears the flag, zeroes the velocity and stores the product of the table-B multipliers at +0xE8.
void CharacterUpdateTargetRange(u8* p) {
    if (*(u32*)(p + 0x838) & 0x8000) return;
    u8** ref = *(u8***)(p + 0xA4);
    if (ref == NULL) return;
    u8* obj = *ref;
    if (obj == NULL) return;

    s32 idx = *(s32*)(obj + 0x4);
    u8* entry = NULL;
    if (idx > -1) entry = **(u8***)obj + idx * 0x30;
    s32 v = 0;
    if (entry != NULL) v = *(s32*)(entry + 0x4);
    if (v == 0) return;

    u8* table = *(u8**)(p + 0x84);
    u8* hit = NULL;
    f32 scale = lbl_805FD304;
    if (table != NULL) scale = *(f32*)(table + 0x8);
    if (table != NULL) hit = AnimSet_FindActiveRecordByHash(table, kHashTableA, (s32)(*(u8**)(p + 0xA0)));

    bool far = false;
    if (hit != NULL) {
        u8* target = *(u8**)(p + 0x6BC);
        if (target == NULL) {
            far = true;
        } else if (!ZoneIsLoaded(gWorldState, *(s32*)(p + 0x6C0))) {
            far = true;
        } else {
            f32 tp[3];
            f32 tr;
            if (*(u32*)(*(u8**)(target + 0x4) + 0x1C) & 0x10) {
                u8* body = *(u8**)(target + 0x8C);
                if (body != NULL && PhysicsBodyGet(body) != NULL) {
                    u8* b = (u8*)PhysicsBodyGet(*(u8**)(target + 0x8C));
                    tp[0] = *(f32*)(b + 0x14);
                    tp[1] = *(f32*)(b + 0x18);
                    tp[2] = *(f32*)(b + 0x1C);
                } else {
                    tp[0] = *(f32*)(target + 0x18);
                    tp[1] = *(f32*)(target + 0x1C);
                    tp[2] = *(f32*)(target + 0x20);
                }
                target = *(u8**)(p + 0x6BC);
                body = *(u8**)(target + 0x8C);
                if (body != NULL && PhysicsBodyGet(body) != NULL) {
                    tr = *(f32*)((u8*)PhysicsBodyGet(*(u8**)(target + 0x8C)) + 0x3C);
                } else {
                    tr = *(f32*)(target + 0x14);
                }
            } else {
                tp[0] = *(f32*)(target + 0x18);
                tr = *(f32*)(target + 0x14);
                tp[1] = *(f32*)(target + 0x1C);
                tp[2] = *(f32*)(target + 0x20);
            }

            f32 sp[3];
            u8* body = *(u8**)(p + 0x8C);
            if (body != NULL && PhysicsBodyGet(body) != NULL) {
                u8* b = (u8*)PhysicsBodyGet(*(u8**)(p + 0x8C));
                sp[0] = *(f32*)(b + 0x14);
                sp[1] = *(f32*)(b + 0x18);
                sp[2] = *(f32*)(b + 0x1C);
            } else {
                sp[0] = *(f32*)(p + 0x18);
                sp[1] = *(f32*)(p + 0x1C);
                sp[2] = *(f32*)(p + 0x20);
            }

            f32 dx = tp[0] - sp[0];
            f32 dy = tp[1] - sp[1];
            f32 dz = tp[2] - sp[2];
            f32 dist = lbl_805FD300;
            f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
            if (!(d2 <= 0.0f)) dist = sqrtf(d2);

            f32 sr;
            body = *(u8**)(p + 0x8C);
            if (body != NULL && PhysicsBodyGet(body) != NULL) {
                sr = *(f32*)((u8*)PhysicsBodyGet(*(u8**)(p + 0x8C)) + 0x3C);
            } else {
                sr = *(f32*)(p + 0x14);
            }
            far = dist > lbl_805FD348 + (tr + sr);
        }
    }

    if (far) {
        f32 zero = lbl_805FD300;
        f32 one = lbl_805FD304;
        *(u32*)(p + 0x838) |= 4;
        f32 k = *(f32*)(hit + 0x10) * *(f32*)(*(u8**)(p + 0xA0) + 0xB0);
        *(f32*)(p + 0x63C) = zero * k;
        *(f32*)(p + 0x640) = one * k;
        *(f32*)(p + 0x644) = zero * k;
        return;
    }

    f32 zero = lbl_805FD300;
    *(u32*)(p + 0x838) &= 0xFFFFFFFBu;
    *(f32*)(p + 0x63C) = zero;
    *(f32*)(p + 0x640) = zero;
    *(f32*)(p + 0x644) = zero;
    if (table != NULL) {
        u8* e = AnimSet_FindActiveRecordByHash(table, kHashTableB, (s32)(*(u8**)(p + 0xA0)));
        while (e != NULL) {
            scale *= *(f32*)(e + 0x10);
            e = AnimSet_FindNextRecordByHash(table, kHashTableB, (s32)(*(u8**)(p + 0xA0)), e);
        }
    }
    *(f32*)(*(u8**)(p + 0xA0) + 0xE8) = scale;
}

}  // extern "C"
