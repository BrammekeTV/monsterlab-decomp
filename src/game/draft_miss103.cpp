// Missing-function batch 103: movie-player command flush, UI/world helpers, rbtree erase fixup.
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" s32 gZoneResourceSize;    // 0x805FB94C

extern "C" {
u8* GetGlobalSettings(void);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);

int SysSprintf(char* buf, const char* fmt, ...);
void* EventPost(s32 id, void* sender);
void FriendListSort(BOOL a0);
void MatchupCleanup(void);
void HideAlertBox(void);
void SetResponse(u32 a3);
u64 fn_802FB094(u8* rec);                                    // own friend code
s32 fn_802E63E4(u8* rec, void* code, u32* state);            // 0x802E63E4
s32 fn_802E9AB0(u8* p, s32 a, s32 b, s32 c, void* cb, s32 d, s32 e, s32 f);
void NetSession_Start(s32 a, s32 b);                              // matchup callback
void FriendList_RefreshSlots(void);
void OSLockMutex(u8* p);
void OSUnlockMutex(u8* p);
s32 fn_801F525C(void);
void Movie_PumpPackets(void);
s32 fn_801F57C4(void);
void fn_801F57B8(void);
void fn_801F57AC(void);
void StickRead(s32 channel, f32* x, f32* y);   // 0x80147704
f32 PadRegReadFloat(s32 id);                      // 0x80147800: analogue value of input id
void* fn_801DA798(void* p);

s32 PropBlast_HitEntity(u8* self, s32 unused, u8** info);   // 0x801223C0
u8* fn_801ED684(u8* handle);
f64 fn_8033F1F8(f64 x);   // 0x8033F1F8, takes the ratio in f1, returns an angle in f1
f32 fn_8033F1FC(f32 y, f32 x);

extern u8 gWorldState[];
extern u8 gScriptCtx[];
extern u8 lbl_80375C48[];       // "Match Friend", "Match Anybody", "No idea!" at +0, +0x10, +0x20
extern u8 gNetLock[];       // connection lock object
extern u8 gNetPlayerData[];       // player data block
extern u32 gFriendSlotFlags[];      // per-slot state flags
extern u32 gAlertPlayerWord;
extern s32 gFriendListSortMode;
extern s32 lbl_805FB378;
extern s32 lbl_805FB97C;
extern const char gStrOffline[];   // "Offline"
extern const char gStrOnline[];   // "Online"
extern const char gStrPlaying[];   // "Playing"
extern const char gStrClient[];   // "Client"
extern const char gStrServer[];   // "Server"
extern u8 lbl_803E6C20[];
extern u8 gParticleEffectMgr[];

extern void* lbl_805FB964;
extern s32 lbl_805FB970;
extern s32 lbl_805FB974;

}

typedef s32 (*MovieFn0)(void*);

typedef void (*CamFloatFn)(void*, f32);

static u8* CamObj(void) { return *(u8**)(gScriptCtx + 0x4); }

// Sum of the 13 per-category entity counters (+0x34..+0x64) of the global settings.
static s32 SettingsEntityTotal(void) {
    u8* g = GetGlobalSettings();
    s32 sum = 0;
    for (s32 off = 0x34; off <= 0x64; off += 4) sum += *(s32*)(g + off);
    return sum;
}

// Input-source value helpers (dead zone 0.005): positive-only, negative-only, and dead-zoned.
static f32 InputPositive(f32 v) { return v > 0.005f ? v : 0.0f; }
static f32 InputNegative(f32 v) { return v >= -0.005f ? 0.0f : -v; }
static f32 InputNegativeStrict(f32 v) {
    if (v > -0.005f) v = 0.0f;
    return v < 0.0f ? -v : 0.0f;
}
static f32 InputDeadZone(f32 v) {
    if (v < 0.005f && v > -0.005f) v = 0.0f;
    return v;
}

// True when the movie/session object exists, is active and reports vtable slot 0x34 as set.
static BOOL SessionObjectReady(void) {
    if (lbl_805FB970 != 0 && lbl_805FB974 != 0 && lbl_805FB964 != NULL) {
        if ((*(MovieFn0*)(*(u8**)lbl_805FB964 + 0x34))(lbl_805FB964) != 0) return TRUE;
    }
    return FALSE;
}

struct MatchupStartArg {
    u8 slot;
    u8 pad[3];
    u32 state;
    u64 code;
};

extern "C" {

// 0x8001FCA8
// Updates one input source record: p[0] = source id (channel), p[8] = source kind, result stored
// as a float at +4. Kinds 0-13 are digital buttons (analogue value above 0.005 gives 1, else 0);
// 14-21 are stick half-axes (left/right/up/down for both sticks, giving the magnitude on that
// side); 22 does nothing; 23-26 are full stick axes with a 0.005 dead zone; 27 and 28 are the
// negated stick angle (atan2 of y and x).
void InputSource_Update(u8* p) {
    s32 channel = *(s32*)(p + 0x0);
    f32 x, y;
    switch (*(u32*)(p + 0x8)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        *(f32*)(p + 0x4) = PadRegReadFloat(channel) > 0.005f ? 1.0f : 0.0f;
        break;
    case 14:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegative(x);
        break;
    case 15:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(x);
        break;
    case 16:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegativeStrict(y);
        break;
    case 17:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(y);
        break;
    case 18:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegative(x);
        break;
    case 19:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(x);
        break;
    case 20:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputNegativeStrict(y);
        break;
    case 21:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputPositive(y);
        break;
    case 23:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(x);
        break;
    case 24:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(y);
        break;
    case 25:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(x);
        break;
    case 26:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = InputDeadZone(y);
        break;
    case 27:
    case 28:
        StickRead(channel, &x, &y);
        *(f32*)(p + 0x4) = -fn_8033F1FC(y, x);
        break;
    default:
        break;
    }
}

// 0x8013A0A4
// Matchup callback: slot a's connection event b (0 offline, 1 online, 2 playing, 3 match anybody,
// 4 match friend, 5 client, 6 server). Records the event name and slot state in gFriendSlotFlags[a]
// (0x10 offline, 2 online, 8 playing, 4 match friend), runs the matchup clean-up when the current
// slot goes offline/online, starts a match with a friend whose code matches our own, or answers
// an invitation when playing, then refreshes the friend list (or re-sorts it when gFriendListSortMode == 1).
void GetFriendStatusString(s32 a, s32 b) {
    char text[0x100];
    s32 slot = a;
    OSLockMutex(gNetLock);
    switch ((u32)b) {
    case 0:
        SysSprintf(text, gStrOffline);
        gFriendSlotFlags[slot] = 0x10;
        if (gAlertPlayerWord == (u32)slot && fn_801F57C4() != 0) {
            fn_801F57B8();
            MatchupCleanup();
        }
        break;
    case 1:
        SysSprintf(text, gStrOnline);
        gFriendSlotFlags[slot] = 2;
        if (gAlertPlayerWord == (u32)slot && fn_801F57C4() != 0) {
            fn_801F57B8();
            MatchupCleanup();
        }
        break;
    case 2:
        gFriendSlotFlags[slot] = 8;
        SysSprintf(text, gStrPlaying);
        if (SessionObjectReady() && gAlertPlayerWord != 0x40 && lbl_805FB378 != 0) {
            BOOL inCall = SessionObjectReady() && lbl_805FB97C != 0;
            if (inCall) {
                SetResponse(0x099E8EEDu);
                HideAlertBox();
            }
            if (fn_801F525C() == 0) Movie_PumpPackets();
            u8* ev = (u8*)EventPost(0x36, NULL);
            if (ev != NULL) {
                u64 own = fn_802FB094(gNetPlayerData);
                *(u32*)(ev + 0x8) = (u32)(own >> 32);
                *(u32*)(ev + 0xC) = (u32)own;
            }
        }
        break;
    case 3:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x10));
        break;
    case 4:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x0));
        gFriendSlotFlags[slot] = 4;
        if (!SessionObjectReady() && lbl_805FB378 == 0 && fn_801F57C4() == 0) {
            MatchupStartArg arg;
            arg.state = 0;
            arg.code = 0;
            u8* rec = gNetPlayerData + slot * 0xC + 0x40;
            fn_802E63E4(rec, NULL, &arg.state);
            if (arg.state == 8) fn_802E63E4(rec, &arg.code, &arg.state);
            if (arg.code == fn_802FB094(gNetPlayerData)) {
                gAlertPlayerWord = (u32)slot;
                fn_801F57AC();
                arg.slot = (u8)slot;
                fn_802E9AB0((u8*)&arg, 1, 2, 0, (void*)NetSession_Start, 0, 0, 0);
            }
        }
        break;
    case 5:
        SysSprintf(text, gStrClient);
        break;
    case 6:
        SysSprintf(text, gStrServer);
        break;
    default:
        SysSprintf(text, (const char*)(lbl_80375C48 + 0x20));
        break;
    }
    if (gFriendListSortMode == 1) {
        FriendListSort(1);
    } else {
        gFriendSlotFlags[slot] = gFriendSlotFlags[slot] | 1;
        FriendList_RefreshSlots();
    }
    OSUnlockMutex(gNetLock);
}

// 0x800E5684
// Recomputes the cached aim data of the record: unit vectors (+0x68, +0x74) from the vectors of the
// entities at +0xB0 / +0xB4, the direction from entity +0xA8 to entity +0xAC, its heading (+0x98)
// and pitch (+0x9C) angles, the point 0.8 along that direction from entity +0xA8 (+0x80), a zero
// vector (+0x8C) and the heading again at +0xA0. (Returns nothing; r3 is left over from a call.)
u8* fn_800E5684(u8* p) {
    u8* e = fn_801ED684(p + 0xB0);
    f32 vx = *(f32*)(e + 0x8), vy = *(f32*)(e + 0xC), vz = *(f32*)(e + 0x10);
    f32 inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x68) = vx * inv;
    *(f32*)(p + 0x6C) = vy * inv;
    *(f32*)(p + 0x70) = vz * inv;

    e = fn_801ED684(p + 0xB4);
    vx = *(f32*)(e + 0x8);
    vy = *(f32*)(e + 0xC);
    vz = *(f32*)(e + 0x10);
    inv = 1.0f / sqrtf(vz * vz + (vx * vx + vy * vy));
    *(f32*)(p + 0x74) = vx * inv;
    *(f32*)(p + 0x78) = vy * inv;
    *(f32*)(p + 0x7C) = vz * inv;

    u8* from = fn_801ED684(p + 0xA8);
    u8* to = fn_801ED684(p + 0xAC);
    f32 dx = *(f32*)(to + 0x8) - *(f32*)(from + 0x8);
    f32 dy = *(f32*)(to + 0xC) - *(f32*)(from + 0xC);
    f32 dz = *(f32*)(to + 0x10) - *(f32*)(from + 0x10);
    inv = 1.0f / sqrtf(dz * dz + (dx * dx + dy * dy));
    f32 ux = dx * inv, uy = dy * inv, uz = dz * inv;

    *(f32*)(p + 0x98) = fn_8033F1FC(uy, ux);
    f32 len2 = uz * uz + (ux * ux + uy * uy);
    f32 len = 0.0f;
    if (!(len2 <= 0.0f)) len = sqrtf(len2);
    if (len < 0.001f) {
        *(f32*)(p + 0x9C) = 0.0f;
        *(f32*)(p + 0x98) = 0.0f;
    } else {
        f32 ratio = uz / len;
        if (ratio < -1.0f) *(f32*)(p + 0x9C) = -3.1415927f;
        if (ratio > 1.0f) *(f32*)(p + 0x9C) = 3.1415927f;
        else *(f32*)(p + 0x9C) = (f32)fn_8033F1F8((f64)ratio);
    }

    u8* origin = fn_801ED684(p + 0xA8);
    f32 ox = *(f32*)(origin + 0x8), oy = *(f32*)(origin + 0xC), oz = *(f32*)(origin + 0x10);
    *(f32*)(p + 0x80) = ox + ux * 0.8f;
    *(f32*)(p + 0x84) = oy + uy * 0.8f;
    *(f32*)(p + 0x88) = oz + uz * 0.8f;
    *(f32*)(p + 0x8C) = 0.0f;
    *(f32*)(p + 0x90) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0xA0) = *(f32*)(p + 0x98);
    return origin;  // r3 is left holding the last lookup result; callers pass it on
}

// 0x801225F4
// Blast at pos: records pos in the 0x1C-byte blast slot lbl_803E6C20[clamp(power)-1] (slot 0 when
// power is outside 1..4), spawns the effect (when non-zero) and calls PropBlast_HitEntity on every
// entity (not `self`) of every zone (plus zone 0) whose flags (+0x1C & 0x50, +0x20 & 2) allow
// it and which is within the slot's radius (+0xC). Finally sets three camera values scaled by power.
void PropBlast_Trigger(u8* self, u8* pos, s32 effect, s8 power) {
    u8* slot;
    if (power > 0 && power <= 4) slot = lbl_803E6C20 + (power - 1) * 0x1C;
    else slot = lbl_803E6C20;
    if (slot != NULL) {
        *(f32*)(slot + 0x0) = *(f32*)(pos + 0x0);
        *(f32*)(slot + 0x4) = *(f32*)(pos + 0x4);
        *(f32*)(slot + 0x8) = *(f32*)(pos + 0x8);
    }
    if (effect != 0) {
        f32 fx[4];
        fx[0] = *(f32*)(pos + 0x0);
        fx[1] = *(f32*)(pos + 0x4);
        fx[2] = *(f32*)(pos + 0x8);
        fx[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, (u32)effect, fx, 0);
    }
    for (s32 zoneIdx = 0, off = 0; zoneIdx < SettingsEntityTotal() + 1; zoneIdx++, off += 0x30) {
        s32 zone = -1;
        if (zoneIdx == SettingsEntityTotal()) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xB0) + off;
            if (*(s32*)(e + 0x4) == 6) zone = *(s32*)(e + 0x8);
        }
        if (zone < 0) continue;
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        s32 total = *(s32*)(z + 0x94) + *(s32*)(z + 0x98);
        for (s32 i = 0, idx = 0; i < total; i++, idx += 4) {
            z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 first = *(s32*)(z + 0x94);
            u8* obj;
            if (i < first) obj = *(u8**)(*(u8**)(z + 0x120) + idx);
            else obj = *(u8**)(*(u8**)(z + 0x12C) + (i - first) * 4);
            if (obj == NULL || self == obj) continue;
            u8* data = *(u8**)(obj + 0x4);
            if ((*(u32*)(data + 0x1C) & 0x50) == 0) continue;
            if ((*(u32*)(data + 0x20) & 2) == 0) continue;
            f32 dx = *(f32*)(pos + 0x0) - *(f32*)(data + 0x0);
            f32 dy = *(f32*)(pos + 0x4) - *(f32*)(data + 0x4);
            f32 dz = *(f32*)(pos + 0x8) - *(f32*)(data + 0x8);
            f32 radius = *(f32*)(slot + 0xC);
            if (dz * dz + (dx * dx + dy * dy) < radius * radius) PropBlast_HitEntity(obj, zone, &self);
        }
    }
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA0))(CamObj(), 0.25f * (f32)power);
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA4))(CamObj(), 0.025f);
    (*(CamFloatFn*)(*(u8**)CamObj() + 0xA8))(CamObj(), 1.0f);
}

// 0x801D9164
// Writes the 3x4 transform of the object (matrix at *(obj+0x34), or the one fn_801DA798 returns
// when the object's kind at +4 is 3) from translation pos (3 floats), scale (3 floats) and
// quaternion quat (x, y, z, w): rows 0..2 are the rotation rows scaled by sx, sy, sz and
// the translation fills +0x24..+0x2C.
void RenderObject_SetTransform(u8* obj, u8* pos, u8* scale, u8* quat) {
    u8* dest = *(u8**)(obj + 0x34);
    if (*(s32*)(obj + 0x4) == 3) dest = (u8*)fn_801DA798(obj);

    f32 x = *(f32*)(quat + 0x0), y = *(f32*)(quat + 0x4), z = *(f32*)(quat + 0x8), w = *(f32*)(quat + 0xC);
    f32 ex = 2.0f * x, ey = 2.0f * y, ez = 2.0f * z;
    f32 xx = ex * x, yy = ey * y, zz = ez * z;
    f32 zy = ez * y, xw = ex * w;
    f32 r00 = 1.0f - (yy + zz);
    f32 r11 = 1.0f - (xx + zz);
    f32 r12 = zy + xw;
    f32 r21 = zy - xw;
    f32 r22 = 1.0f - (xx + yy);
    f32 yw = ey * w, zx = ez * x, zw = ez * w, yx = ey * x;
    f32 r02 = zx - yw;
    f32 r20 = zx + yw;
    f32 r01 = yx + zw;
    f32 r10 = yx - zw;

    f32 sx = *(f32*)(scale + 0x0), sy = *(f32*)(scale + 0x4), sz = *(f32*)(scale + 0x8);
    f32 tx = *(f32*)(pos + 0x0), ty = *(f32*)(pos + 0x4), tz = *(f32*)(pos + 0x8);
    f32 zero = 0.0f;

    *(f32*)(dest + 0x00) = (r20 * zero) + ((r00 * sx) + (r10 * zero));
    *(f32*)(dest + 0x04) = (r21 * zero) + ((r01 * sx) + (r11 * zero));
    *(f32*)(dest + 0x08) = (r22 * zero) + ((r02 * sx) + (r12 * zero));
    *(f32*)(dest + 0x0C) = (r20 * zero) + ((r00 * zero) + (r10 * sy));
    *(f32*)(dest + 0x10) = (r21 * zero) + ((r01 * zero) + (r11 * sy));
    *(f32*)(dest + 0x14) = (r22 * zero) + ((r02 * zero) + (r12 * sy));
    *(f32*)(dest + 0x18) = (r20 * sz) + ((r00 * zero) + (r10 * zero));
    *(f32*)(dest + 0x1C) = (r21 * sz) + ((r01 * zero) + (r11 * zero));
    *(f32*)(dest + 0x20) = (r22 * sz) + ((r02 * zero) + (r12 * zero));
    *(f32*)(dest + 0x24) = tx;
    *(f32*)(dest + 0x28) = ty;
    *(f32*)(dest + 0x2C) = tz;
}

}  // extern "C"
