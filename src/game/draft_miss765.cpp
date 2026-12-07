// Hard leftovers: UIGrid scroll steps, UIGrid highlight flags, collision dispatch, angle helper,
// network-state name/poll.
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {

void Vec3Assign(Vec3* out, const Vec3* v);                                // 0x80053354
void Vec3Copy(Vec3* out, const Vec3* v);                                  // 0x80052640
void fn_80052638(void);                                                // 0x80052638 (empty leaf)
s32 fn_801AD47C(u8* a, u8* b, u8* c, u8* out, s32 flag, f32 margin);      // 0x801AD47C
s32 BoxBoxPenetration(u8* a, u8* ext, u8* rot, u8* b, u8* out, s32 flag, f32 margin); // 0x801AD6AC
s32 fn_801ADB44(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1); // 0x801ADB44
u8* fn_801ADF4C(u8* a3);                                                  // 0x801ADF4C
u8* fn_801ADF54(u8* a3);                                                  // 0x801ADF54
u8* fn_801ADF5C(u8* a3);                                                  // 0x801ADF5C
u8* fn_801ADF64(u8* a3);                                                  // 0x801ADF64
s32 RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist); // 0x801C2C60
s32 fn_801C3170(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist); // 0x801C3170
s32 fn_801F72F0(u8* arg0, f32* arg1, u8* arg2);                           // 0x801F72F0
f64 fn_8033F1F4(f64 x);                                                   // 0x8033F1F4 (MSL acos)
s32 fn_802EA048(void);                                                    // 0x802EA048
s32 fn_802E48B8(s32* a, s32* b);                                          // 0x802E48B8
void DWC_ClearError(void);                                                   // 0x802E4970
s32 fn_802E925C(void);                                                    // 0x802E925C
void fn_80320968(void);                                                   // 0x80320968
s32 fn_8032D3C0(s32 code);                                                // 0x8032D3C0

extern u8 gNetErrorText[];            // 0x80386ED0 (string block)
extern const char lbl_805F9938[];    // 0x805F9938 "INIT"
extern const char gStrLoginState[];    // 0x805F9940 "LOGIN:"
extern const char gStrOnlineState[];    // 0x805F9948 "ONLINE"
extern s32 lbl_805FBB4C;             // 0x805FBB4C
extern s32 lbl_805FBB50;             // 0x805FBB50
extern u8  lbl_805FBB54[];           // 0x805FBB54 (byte flag)
extern s32 lbl_805FBB58;             // 0x805FBB58
extern s32 lbl_805FBB5C;             // 0x805FBB5C

// 0x801AD248
// Collision test dispatch on the shape type at arg2+0xC (0 sphere-like, 4/7 oriented shapes,
// 5/6 segment/capsule tests). arg6 selects which out buffer (arg3 or arg1) the result goes to.
s32 CollisionPrimitive_Sphere_Collide(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, u8* arg5, s32 arg6) {
    Vec3 sp5C;
    Vec3 sp50[2];  // up to two hits
    Vec3 sp44;
    Vec3 sp38[2];
    Vec3 sp2C;
    Vec3 sp20;
    f32 sp18[2];
    f32 sp10[2];
    s32 spC;
    s32 sp8;
    u8* var_r30 = arg3;
    u8* a;
    u8* b;

    switch (*(s32*)(arg2 + 0xC)) {
    case 4:
        if (arg6 == 0) var_r30 = arg1;
        // Vec3Assign returns void; the original passes the leftover r3 (= &sp2C) on.
        Vec3Assign(&sp2C, (Vec3*)(arg2 + 0x3C));
        return fn_801AD47C(arg2 + 0x14, (u8*)&sp2C, arg0 + 0x14, var_r30, arg4, *(f32*)(arg0 + 0x3C));
    case 7:
        if (arg6 == 0) var_r30 = arg1;
        // Vec3Assign leftover r3 (= &sp20) is the second argument.
        Vec3Assign(&sp20, (Vec3*)(arg2 + 0x6C));
        return BoxBoxPenetration(arg2 + 0x14, (u8*)&sp20, arg2 + 0x3C, arg0 + 0x14, var_r30, arg4, *(f32*)(arg0 + 0x3C));
    case 0:
        a = (arg6 != 0) ? arg3 : arg1;
        return fn_801ADB44(arg2 + 0x14, arg0 + 0x14, a, arg4, arg5, *(f32*)(arg2 + 0x3C), *(f32*)(arg0 + 0x3C));
    case 5:
        fn_80052638();
        fn_80052638();
        b = fn_801ADF54(arg2);
        a = fn_801ADF4C(arg2);
        if (RayVsSphere(*(f32*)(arg0 + 0x3C), arg0 + 0x14, a, b, &spC, &sp50[0].x, sp18) != 0) {
            if (spC > 0) {
                Vec3Copy((Vec3*)arg3, &sp50[0]);
                *(f32*)(arg3 + 0x18) = sp18[0];
            }
            return 1;
        }
        return 0;
    case 6:
        fn_80052638();
        fn_80052638();
        b = fn_801ADF64(arg2);
        a = fn_801ADF5C(arg2);
        if (fn_801C3170(*(f32*)(arg0 + 0x3C), arg0 + 0x14, a, b, &sp8, &sp38[0].x, sp10) != 0) {
            if (sp8 > 0) {
                Vec3Copy((Vec3*)arg3, &sp38[0]);
                *(f32*)(arg3 + 0x18) = sp10[0];
            }
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

// 0x801F74C8
// Angle between the vector at +0x90 and the one from fn_801F72F0, stored as acos(cos) in
// (2/pi)*(pi/2) units at +0xA0 (0 if either vector is degenerate); +0xA4 is 1 when a valid
// vector was found, 0 when fn_801F72F0 flagged it invalid.
void TiltDetector_Update(u8* arg0) {
    f32 v[3];
    u8 flag = 0;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (fn_801F72F0(arg0, v, &flag) != 0) {
        if (flag != 0) {
            *(u8*)(arg0 + 0xA4) = 0;
            return;
        }
        f32 x = *(f32*)(arg0 + 0x90);
        f32 y = *(f32*)(arg0 + 0x94);
        *(u8*)(arg0 + 0xA4) = 1;
        f32 z = *(f32*)(arg0 + 0x98);
        f32 l1sq = z * z + (x * x + y * y);
        f32 dot = z * v[2] + (x * v[0] + y * v[1]);
        f32 len1 = 0.0f;
        if (!(l1sq <= 0.0f)) {
            // original: frsqrte with two Newton steps, then x * rsqrt(x)
            len1 = l1sq * (1.0f / sqrtf(l1sq));
        }
        f32 l2sq = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 len2 = 0.0f;
        if (!(l2sq <= 0.0f)) {
            len2 = l2sq * (1.0f / sqrtf(l2sq));
        }
        f32 ang = 0.0f;
        f32 prod = len1 * len2;
        if (!(prod <= 0.0f)) {
            f32 c = dot / prod;
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            ang = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0xA0) = 1.5707964f * ang;
    }
}

// 0x80207D40
// Name of the current network state (fn_802EA048): jump table of 7 strings, default at +0x50C.
const char* WiiDriver_GetStateName(void) {
    const char* r;
    u8* base = gNetErrorText;
    switch ((u32)fn_802EA048()) {
    case 0: r = lbl_805F9938; break;            // "INIT"
    case 1: r = (const char*)(base + 0x518); break;
    case 2: r = gStrLoginState; break;            // "LOGIN:"
    case 3: r = gStrOnlineState; break;            // "ONLINE"
    case 4: r = (const char*)(base + 0x528); break;
    case 5: r = (const char*)(base + 0x538); break;
    case 6: r = (const char*)(base + 0x544); break;
    default: r = (const char*)(base + 0x50C); break;
    }
    return r;
}

// 0x80208A54
// Network connection poll: error codes -0x1C/-0x31 (or a pending lbl_805FBB50) latch the
// "busy" flag and re-query; otherwise refreshes the cached state at +0xAC/+0xB8..0xC0 and runs
// the per-state action. Returns 1 while a connection is in progress (state not 0/1).
s32 WiiDriver_PollError(u8* arg0) {
    s32 code = lbl_805FBB4C;
    if (code == -0x1C || code == -0x31) {
        lbl_805FBB54[0] = 1;
        lbl_805FBB58 = fn_8032D3C0(code);
        return 1;
    }
    s32 pending = lbl_805FBB50;
    if (pending != 0) {
        lbl_805FBB54[0] = 1;
        lbl_805FBB58 = fn_8032D3C0(pending);
        return 1;
    }
    {
        s32 r = fn_802E48B8(&lbl_805FBB58, &lbl_805FBB5C);
        *(s32*)(arg0 + 0xAC) = r;
        if (r != *(s32*)(arg0 + 0xB8) || lbl_805FBB58 != *(s32*)(arg0 + 0xBC) ||
            lbl_805FBB5C != *(s32*)(arg0 + 0xC0)) {
            *(s32*)(arg0 + 0xB8) = *(s32*)(arg0 + 0xAC);
            *(s32*)(arg0 + 0xBC) = lbl_805FBB58;
            *(s32*)(arg0 + 0xC0) = lbl_805FBB5C;
            switch ((u32)lbl_805FBB5C) {
            case 0:
                lbl_805FBB54[0] = 0;
                break;
            case 1:
                lbl_805FBB54[0] = 0;
                DWC_ClearError();
                break;
            case 2:
                lbl_805FBB54[0] = 1;
                break;
            case 3:
                lbl_805FBB54[0] = 1;
                fn_802E925C();
                break;
            case 4:
                lbl_805FBB54[0] = 1;
                break;
            case 5:
                lbl_805FBB54[0] = 1;
                fn_80320968();
                break;
            case 6:
                lbl_805FBB54[0] = 1;
                fn_802E925C();
                fn_80320968();
                break;
            case 7:
                lbl_805FBB54[0] = 1;
                break;
            default:
                break;
            }
        }
    }
    if (*(s32*)(arg0 + 0xAC) != 0 && lbl_805FBB5C != 0 && lbl_805FBB5C != 1) {
        return 1;
    }
    return 0;
}

}  // extern "C"
