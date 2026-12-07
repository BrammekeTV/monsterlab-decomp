// Weapon / camera-aim functions in 0x8009xxxx-0x800Cxxxx (aim update, slot sync, bounce reflection).
#include "types.h"
#include "engine/math.h"

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);   // 0x80145EE8
s32   Experiment_GetGrade(void* ray);                                     // 0x80070458
u8*   fn_8006FBDC(void);                                           // 0x8006FBDC

void  ArmWrestle_PickHoldSlot(u8* p, s32 idx);                                 // 0x800B387C
void  fn_800B665C(u8* p, s32 v);                                   // 0x800B665C
void  fn_800B66D8(u8* p, s32 v);                                   // 0x800B66D8
u32   fn_800B66E0(u8* p, u8* slot, s32 idx);                       // 0x800B66E0
f32   fn_800B68B8(u8* p);                                          // 0x800B68B8
void  fn_800B7428(u8* p, s32 idx, s32 value);                      // 0x800B7428
void  ArmWrestleLightBase_UpdateTurn(u8* obj, f32 dt);                                // 0x800B9138
s32   fn_800B964C(u8* obj);                                        // 0x800B964C
f32   fn_800B9914(u8* obj);                                        // 0x800B9914
u32    fn_800B998C(u8* obj);                                        // 0x800B998C
void  fn_800B999C(u8* obj, s32 a, s32 b);                          // 0x800B999C
u32    fn_800B9A78(u8* obj);                                        // 0x800B9A78
void  fn_800C5F5C(void);                                           // 0x800C5F5C
s32   MysticBrewProjectile_SweepPointLists(u8* shape, u8* arg1, u8* pos, f32* normalOut, u8* flagOut);   // 0x800C0C30

const char* FormatHashString(u32 hash);                                 // 0x801EB708 (hash -> name for logs)

extern f32 lbl_80346208[];   // 0x80346208
extern s32 lbl_803463B8[];   // 0x803463B8
extern f32 lbl_803463F8[];   // 0x803463F8
extern f32 lbl_80346408[];   // 0x80346408

extern u32 lbl_80347DB8[];   // 0x80347DB8 (5 pairs: name hash, record id)

extern f32 lbl_805FDD78;     // 0.0
extern f32 lbl_805FDD80;     // -1.0
extern f32 lbl_805FDD90;     // 2/pi

extern f32 lbl_805FE108;     // 0.0
extern f32 lbl_805FE130;     // scale applied to the lbl_80346208 table
extern f32 lbl_805FE348;     // 0.0
extern f32 lbl_805FE354;     // 2.0
extern f32 lbl_805FE368;     // 0.4
extern f32 lbl_805FE36C;     // 0.6
extern f32 lbl_805FE370;     // 144.0
extern f32 lbl_805FE374;     // 12.0
}

extern "C++" void* gEventMgr;   // 0x805FB6C8

typedef u8* (*GetFn)(u8*);

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

extern "C" {

// 0x8009DA98
// Turns the aim quat by the difficulty-scaled spin rate (+0x274) and, while the aim is active,
// refreshes the length stored in each matching record of the owner's table.
void Entity_AstralPortal_UpdateMotion(u8* arg0, f32 dt) {
    fn_800C5F5C();
    u8* sceneObj = *(u8**)(fn_8006FBDC() + 0x198);
    if (!(*(f32*)(sceneObj + 0x3EC) >= lbl_805FDD78)) {
        f32 rate = *(f32*)(arg0 + 0x274);
        *(u32*)(arg0 + 0x15C) &= ~1u;
        // Experiment_GetGrade argument is a leftover register; the function ignores it.
        f32 lo = lbl_803463F8[Experiment_GetGrade(NULL)];
        f32 span = lbl_80346408[Experiment_GetGrade(NULL)] - lo;
        if (rate < lbl_805FDD78) span *= lbl_805FDD80;
        s32 cur = *(s32*)(*(u8**)(arg0 + 0x26C) + 0xE0);
        f32 den = (f32)lbl_803463B8[Experiment_GetGrade(NULL)];
        u8* xf = *(u8**)(arg0 + 0x4);
        Quat p;
        p.x = *(f32*)(xf + 0xC);
        p.y = *(f32*)(xf + 0x10);
        p.z = *(f32*)(xf + 0x14);
        p.w = *(f32*)(xf + 0x18);
        rate += span * ((f32)cur / den);
        f32 angle = lbl_805FDD90 * (rate * dt);
        Vec3 axis = QuatGetAxisY(&p);
        Quat q;
        QuatFromAxisAngle(&q, &axis, angle);
        // r = q * p
        f32 w = ((q.w * p.w - q.x * p.x) - q.y * p.y) - q.z * p.z;
        f32 x = (q.y * p.z + (q.w * p.x + q.x * p.w)) - q.z * p.y;
        f32 y = q.z * p.x + (q.y * p.w + (q.w * p.y - q.x * p.z));
        f32 z = q.z * p.w + ((q.w * p.z + q.x * p.y) - q.y * p.x);
        xf = *(u8**)(arg0 + 0x4);
        *(f32*)(xf + 0xC)  = x;
        *(f32*)(xf + 0x10) = y;
        *(f32*)(xf + 0x14) = z;
        *(f32*)(xf + 0x18) = w;
        MarkXformDirty(*(u8**)(arg0 + 0x4));
    } else {
        *(u32*)(arg0 + 0x15C) |= 1;
    }

    if (*(u8*)(arg0 + 0x278) != 0) {
        u8* ret = (*(GetFn*)(*(u8**)arg0 + 0x10))(arg0);
        u8* tbl = *(u8**)ret;            // record table: +4 records (0x30 each), +8 count, +0xC key pairs
        u8* groups = *(u8**)(arg0 + 0x8C);
        for (u32 i = 0; i < *(u32*)(groups + 0x10); i++) {
            u8* group = *(u8**)(*(u8**)(groups + 0xC) + i * 4);
            for (u32 j = 0; j < *(u32*)(group + 0x28); j++) {
                u8* ent = *(u8**)(*(u8**)(group + 0x24) + j * 4);
                if (*(s32*)(ent + 0xC) != 0) continue;
                s32 hash = *(s32*)(*(u8**)(ent + 0x8) + 0x8);
                if (hash == 0) continue;
                FormatHashString((u32)hash);
                for (s32 k = 0; k < 5; k++) {
                    u32* row = lbl_80347DB8 + k * 2;
                    u8* info = *(u8**)(ent + 0x8);
                    if (*(u32*)(info + 0x8) != row[0]) continue;
                    s32 n = *(s32*)(tbl + 0x8);
                    s32 idx = -1;
                    for (s32 m = 0; m < n; m++) {
                        if ((s32)row[1] == *(s32*)(*(u8**)(tbl + 0xC) + m * 8)) { idx = m; break; }
                    }
                    if (idx < 0) continue;
                    u8* recs = *(u8**)(tbl + 0x4);
                    u8* a = recs + idx * 0x30;
                    u8* b = recs + *(s32*)(ent + 0x34) * 0x30;
                    f32 dx = *(f32*)(b + 0x24) - *(f32*)(a + 0x24);
                    f32 dy = *(f32*)(b + 0x28) - *(f32*)(a + 0x28);
                    f32 dz = *(f32*)(b + 0x2C) - *(f32*)(a + 0x2C);
                    f32 len2 = dz * dz + (dx * dx + dy * dy);
                    f32 len = (len2 <= lbl_805FDD78) ? lbl_805FDD78 : sqrtf(len2);   // original: frsqrte, two Newton steps
                    *(f32*)(info + 0x24) = len;
                }
            }
        }
    }
}

// 0x800B4664
// Ticks the five hold-slot timers (+0xA8 object, +0xB0 hold timer, +0xB4 release timer), then
// picks the slot whose value is closest to the current target (within the difficulty-scaled
// window) and pushes the per-slot state to the owner's table at +0x94.
void ArmWrestle_UpdateHoldSlots(u8* arg0, f32 dt) {
    for (s32 i = 0; i < 5; i++) {
        u8* s = arg0 + i * 0x14;
        if (*(u8**)(s + 0xA8) == NULL) continue;
        f32 hold = *(f32*)(s + 0xB0);
        if (hold <= lbl_805FE108) {
            f32 rel = *(f32*)(s + 0xB4) - dt;
            *(f32*)(s + 0xB4) = rel;
            if (rel <= lbl_805FE108) ArmWrestle_PickHoldSlot(arg0, i);
            else fn_800B999C(*(u8**)(s + 0xA8), 0, 0);
        } else {
            *(f32*)(s + 0xB0) = hold - dt;
            fn_800B999C(*(u8**)(s + 0xA8), 1, 0);
        }
    }
    u8* tbl = *(u8**)(arg0 + 0x94);
    f32 target = fn_800B68B8(tbl);
    s32 bestId = -1;
    s32 bestSlot = -1;
    // Experiment_GetGrade argument is a leftover register; the function ignores it.
    s32 level = Experiment_GetGrade(NULL);
    if (level < 0) level = 0;
    else if (level > 3) level = 3;
    f32 best = lbl_805FE130 * lbl_80346208[level];
    for (s32 j = 0; j < 5; j++) {
        u8* s = arg0 + j * 0x14;
        u8* obj = *(u8**)(s + 0xA8);
        if (obj != NULL) {
            ArmWrestleLightBase_UpdateTurn(obj, dt);
            if (fn_800B9A78(*(u8**)(s + 0xA8)) != 0) {
                f32 d = (f32)fabs(fn_800B9914(*(u8**)(s + 0xA8)) - target);
                if (d < best) {
                    best = d;
                    bestId = fn_800B964C(*(u8**)(s + 0xA8));
                    bestSlot = j;
                }
            }
            if (fn_800B998C(*(u8**)(s + 0xA8)) != 0 || fn_800B964C(*(u8**)(s + 0xA8)) == 1) {
                fn_800B7428(*(u8**)(arg0 + 0x94), fn_800B964C(*(u8**)(s + 0xA8)), j);
            }
        }
        fn_800B66E0(*(u8**)(arg0 + 0x94), arg0 + 0xA8 + j * 0x14, j);
    }
    fn_800B665C(*(u8**)(arg0 + 0x94), bestId);
    fn_800B66D8(*(u8**)(arg0 + 0x94), bestSlot);
}

// 0x800C0168
// Bounce response for the active shape (index at +0): asks the shape for its contact normal,
// sends the hit/miss event to the matching listener, reflects the direction (arg2) about the
// normal into arg4 and blends in the shape's travel vector (+0x140..+0x154), capping the
// result at length 12.  Returns 1 when a contact was found.  *arg5 is set to 1 for shape 3.
s32 MysticBrewProjectile_Bounce(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, u8* arg5) {
    if (arg1 == NULL) return 0;
    *arg5 = 0;
    if (*(s32*)arg0 == 3) *arg5 = 1;
    u8 front = 1;
    Vec3 n;
    n.z = lbl_805FE348;
    n.y = lbl_805FE348;
    n.x = lbl_805FE348;
    if (MysticBrewProjectile_SweepPointLists(arg0 + *(s32*)arg0 * 0x48 + 0x14, arg1, arg3, &n.x, &front) == 0) return 0;

    void* listener = *(void**)(arg0 + *(s32*)arg0 * 4 + 0x4);
    if (front != 0) EventSend(gEventMgr, listener, NULL, 0xD69D8CB9u, 0, 0, 1, 0);
    else            EventSend(gEventMgr, listener, NULL, 0xFE41E291u, 0, 0, 1, 0);

    f32* d = (f32*)arg2;
    f32* out = (f32*)arg4;
    f32 dot = n.z * d[2] + (n.x * d[0] + n.y * d[1]);
    f32 px = n.x * dot;
    f32 py = n.y * dot;
    f32 pz = n.z * dot;
    f32 rx = d[0] - px * lbl_805FE354;
    f32 ry = d[1] - py * lbl_805FE354;
    f32 rz = d[2] - pz * lbl_805FE354;
    out[0] = rx;
    out[1] = ry;
    out[2] = rz;

    Vec3 v;
    v.x = *(f32*)(arg0 + 0x14C) - *(f32*)(arg0 + 0x140);
    v.y = *(f32*)(arg0 + 0x150) - *(f32*)(arg0 + 0x144);
    v.z = *(f32*)(arg0 + 0x154) - *(f32*)(arg0 + 0x148);
    if (front == 0) {
        v.x = -v.x;
        v.y = -v.y;
        v.z = -v.z;
    }
    f32 lv2 = v.z * v.z + (v.x * v.x + v.y * v.y);
    f32 lenV = (lv2 <= lbl_805FE348) ? lbl_805FE348 : sqrtf(lv2);   // original: frsqrte, two Newton steps
    f32 lo2 = out[2] * out[2] + (out[0] * out[0] + out[1] * out[1]);
    f32 lenO = (lo2 <= lbl_805FE348) ? lbl_805FE348 : sqrtf(lo2);
    if (lenV / (lenV + lenO) <= lbl_805FE368) {
        out[0] = out[0] + v.x;
        out[1] = out[1] + v.y;
        out[2] = out[2] + v.z;
    } else {
        f32 scale = (lbl_805FE368 * lenO) / lbl_805FE36C;
        Vec3 vn = Vec3Normalized(v);
        out[0] = out[0] + vn.x * scale;
        out[1] = out[1] + vn.y * scale;
        out[2] = out[2] + vn.z * scale;
    }
    f32 l2 = out[2] * out[2] + (out[0] * out[0] + out[1] * out[1]);
    if (l2 > lbl_805FE370) {
        Vec3 on = Vec3Normalized(Vec3{ out[0], out[1], out[2] });
        out[0] = on.x * lbl_805FE374;
        out[1] = on.y * lbl_805FE374;
        out[2] = on.z * lbl_805FE374;
    }
    return 1;
}

}  // extern "C"
