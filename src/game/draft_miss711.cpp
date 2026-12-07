// Small functions 0x80029D08 .. 0x800DEFB8 (draft miss711), verified against the asm.
#include "types.h"
#include "engine/math.h"

extern "C++" void* gEventMgr;
extern "C++" void* gScreenSets;
extern "C++" s32 gZoneResourceSize;
extern u8 gWorldState[];
extern void* gVoiceSfxHandle;
extern u8 lbl_805FB1A1;

extern const char lbl_80357950[];
extern const char lbl_805F83F8[];
extern const char lbl_805F8400[];
extern const char lbl_805F8408[];

extern f32 lbl_805FDA90;

extern f32 lbl_805FE7D0;
extern f32 lbl_805FE7D4;
extern f32 lbl_805FE7D8;
extern f32 lbl_805FE7DC;
extern f32 lbl_805FE7E0;

extern "C" {

void UIText_SetString_Int(u32 a0, s32 a1);
void UIElement_SetVisibleFlag(u32 a0, u32 a1);

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);
s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);
void PropPlayAnim(void* prop, int a, int b, BOOL once);
s32 AnimSetFindClip(void* set, s32 anim);

u32 StringHash(const char* s);
int SysSprintf(char* buf, const char* fmt, ...);
void* UIWidgetFindChild(void* widget, u32 hash);
void* ScreenSetFindElement(void* set, u32 hash);
void* ScreenSetsCurrent(void* sets);
void* ExperimentHud_FindWidget(void);
void ExperimentBase_Reset(u8* p);
void Challenge_ResetHintTimer(u8* p);

void CatchMinigame_CountResult(u8* g, s32 kind);
void CatchObject_Setup(u8* elem, void* found);

u32 AttachedEffects_FindRecord(u8* p, u32 hash);
void AttachedEffects_Start(u8* p, u32 a, u32 b);

void* MemAllocCounted(s32 n);
void* AudioListeners_Reset(void* v);
void RobotEvolution_ResetHud(u8* p);

void GrowJuiceWeaponBase_StartReload(u8* p);
s32 TrackPiece_PlaceAfter(s32 a, s32 b);

void fn_80145F9C(f32* out, f32* a, f32* b, f32 t);

// Voice handle for the sound effect: created on first use (see MemAllocCounted / AudioListeners_Reset).
static void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = AudioListeners_Reset(h);
        gVoiceSfxHandle = h;
    }
}

// Zone record of the current world block: *(world + 0x1A4) + gZoneResourceSize.
static u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

// 0x8002FA68
// Looks up the UI screen-set elements: the two header widgets, the ten per-slot widget
// groups (pointers stored in the five tables at 0xE44..0xEE4) and the four bottom-row widgets.
void CatchMinigame_FindElements(u8* p) {
    char buf[0x40];
    void* sets;
    s32 i;
    u8* elA = p + 0x55C;
    u8* elB = p + 0x9BC;
    u8* elC = p + 0x78C;
    u8* elD = p + 0xBEC;
    u8* elE = p + 0x2B4;

    Challenge_ResetHintTimer(p);
    sets = ScreenSetsCurrent(gScreenSets);
    *(void**)(p + 0x27C) = ScreenSetFindElement(sets, 0x22F1B404u);
    void* e278 = ScreenSetFindElement(sets, 0x728D86D2u);
    *(void**)(p + 0x278) = e278;
    UIText_SetString_Int(*(u32*)e278, 0);
    UIElement_SetVisibleFlag(*(u32*)e278, 1);
    CatchMinigame_CountResult(p, 0);

    for (i = 0; i < 10; i++) {
        SysSprintf(buf, lbl_80357950 + 0x40, i);
        CatchObject_Setup(elA, ScreenSetFindElement(sets, StringHash(buf)));
        *(void**)(p + 0xE6C + i * 4) = elA;

        SysSprintf(buf, lbl_80357950 + 0x4C, i);
        CatchObject_Setup(elB, ScreenSetFindElement(sets, StringHash(buf)));
        *(void**)(p + 0xEBC + i * 4) = elB;

        SysSprintf(buf, lbl_805F83F8, i);
        CatchObject_Setup(elC, ScreenSetFindElement(sets, StringHash(buf)));
        *(void**)(p + 0xE94 + i * 4) = elC;

        SysSprintf(buf, lbl_80357950 + 0x58, i);
        CatchObject_Setup(elD, ScreenSetFindElement(sets, StringHash(buf)));
        *(void**)(p + 0xEE4 + i * 4) = elD;

        SysSprintf(buf, lbl_805F8400, i);
        CatchObject_Setup(elE, ScreenSetFindElement(sets, StringHash(buf)));
        *(void**)(p + 0xE44 + i * 4) = elE;

        elA += 0x38;
        elB += 0x38;
        elC += 0x38;
        elD += 0x3C;
        elE += 0x44;
    }

    *(void**)(p + 0x294) = ScreenSetFindElement(sets, StringHash(lbl_805F8408));
    *(void**)(p + 0x298) = ScreenSetFindElement(sets, StringHash(lbl_80357950 + 0x64));
    *(void**)(p + 0x29C) = ScreenSetFindElement(sets, StringHash(lbl_80357950 + 0x70));
    *(void**)(p + 0x2A0) = ScreenSetFindElement(sets, StringHash(lbl_80357950 + 0x7C));
}

// 0x8008F918
// Plays the entry animation and cue sounds on the prop, then walks the zone object table and
// fires the matching script event for each flagged object.
void RobotEvolution_Reset(u8* p) {
    s32 i;
    ExperimentBase_Reset(p);
    *(f32*)(p + 0x8C) = lbl_805FDA90;

    u8* a = *(u8**)(p + 0xA4);
    u8* b = *(u8**)(a + 0x9C);
    if (b != NULL && *(void**)(b + 0x48) != NULL) {
        s32 clip = AnimSetFindClip(*(void**)(b + 0x48), 0x4FB7031E);
        PropPlayAnim(*(void**)(p + 0xA4), clip, 0, 1);
        EnsureVoiceHandle();
        PlaySound(0xCADC05A2u, 0, 0, 0, 0, 0);
        u8* sub = *(u8**)(p + 0xA4) + 0x94;
        u32 h = AttachedEffects_FindRecord(sub, 0xF3C07FC1u);
        AttachedEffects_Start(sub, h, 0xAF0DCAD7u);
    }
    EnsureVoiceHandle();
    PlaySound(0xD8D839DEu, 0, 0, 0, 0, 0);
    RobotEvolution_ResetHud(p);

    *(s32*)(p + 0x810) = 0;
    *(s32*)(p + 0x80C) = 0;
    *(s32*)(p + 0x814) = 0;

    u8* zone0 = ZoneRecord();
    s32 total = *(s32*)(zone0 + 0x94) + *(s32*)(zone0 + 0x98);
    s32 off = 0;
    s32 off4 = 0;
    for (i = 0; i < total; i++, off += 0x40, off4 += 4) {
        u8* z = ZoneRecord();
        u8* e;
        u8* obj;
        if (i < *(s32*)(z + 0x94)) {
            obj = *(u8**)(*(u8**)(z + 0x120) + off4);
            e = *(u8**)(z + 0x8C) + off;
        } else {
            s32 j = i - *(s32*)(z + 0x94);
            obj = *(u8**)(*(u8**)(z + 0x12C) + j * 4);
            e = *(u8**)(z + 0x90) + j * 0x40;
        }
        if ((*(u32*)(e + 0x1C) & 0x40) == 0) continue;
        if (obj == NULL) continue;

        u8* o9c = *(u8**)(obj + 0x9C);
        s32 v = (o9c != NULL) ? *(s32*)(o9c + 0x8) : 0;
        if (v == 0x5DB90DD2 || (v < 0x5DB90DD2 && v == 0x0C898A89)) {
            EventSend(gEventMgr, obj, NULL, 0xCA90298Eu, 0, 0, 1, 0);
        }
    }
}

// 0x800A8ED4
// Refreshes the two header widgets, then for each flagged zone object whose type code matches
// one of the known values sends the event (bit 0 of its flags is toggled around the send).
void GrowJuice_OnGameplayEnter(u8* p) {
    void* r18 = ExperimentHud_FindWidget();
    if (r18 != NULL) {
        *(void**)(p + 0x6A8) = UIWidgetFindChild(r18, 0x13902A64u);
        *(void**)(p + 0x6A4) = UIWidgetFindChild(r18, 0x7D3AC4FAu);
    }

    u8* zone0 = ZoneRecord();
    s32 total = *(s32*)(zone0 + 0x94) + *(s32*)(zone0 + 0x98);
    s32 off = 0;
    s32 off4 = 0;
    for (s32 i = 0; i < total; i++, off += 0x40, off4 += 4) {
        u8* z = ZoneRecord();
        u8* e;
        u8* obj;
        if (i < *(s32*)(z + 0x94)) {
            obj = *(u8**)(*(u8**)(z + 0x120) + off4);
            e = *(u8**)(z + 0x8C) + off;
        } else {
            s32 j = i - *(s32*)(z + 0x94);
            obj = *(u8**)(*(u8**)(z + 0x12C) + j * 4);
            e = *(u8**)(z + 0x90) + j * 0x40;
        }
        if ((*(u32*)(e + 0x1C) & 0x40) == 0) continue;
        if (obj == NULL) continue;

        // Type codes are compared as signed s32, as the asm does with cmpw.
        const s32 kA = 0x0BE4259C;
        const s32 kB = (s32)0xBAC5C3F2u;
        const s32 kC = (s32)0x861FD133u;
        const s32 kD = (s32)0xDCF3BBECu;
        const s32 kE = 0x7EABE956;
        const s32 kF = 0x6D3BDFAA;
        u8* o9c = *(u8**)(obj + 0x9C);
        s32 t = (o9c != NULL) ? *(s32*)(o9c + 0x8) : 0;
        bool hit;
        if (t == kA) {
            hit = true;
        } else if (t > kA) {
            hit = (t == kE) || (t < kE && t == kF);
        } else if (t == kB) {
            hit = true;
        } else if (t > kB) {
            hit = (t == kD);
        } else {
            hit = (t == kC);
        }
        if (!hit) continue;

        u8* q = *(u8**)(obj + 0x4);
        if ((*(u32*)(q + 0x20) & 1) == 0) {
            *(u32*)(q + 0x20) |= 1u;
            EventSend(gEventMgr, obj, NULL, 0xF15918A6u, 0, 0, 1, 0);
            u8* q2 = *(u8**)(obj + 0x4);
            *(u32*)(q2 + 0x20) &= ~1u;
        } else {
            EventSend(gEventMgr, obj, NULL, 0xF15918A6u, 0, 0, 1, 0);
        }
    }
    GrowJuiceWeaponBase_StartReload(*(u8**)(p + 0xB4));
}

// 0x800C3668
// Advances the ring of slots at +0x78 after the callback at +0x60 reports a count, updates the
// head/tail indices and notifies the object at +0xD4.
void fn_800C3668(u8* p) {
    u8* obj = *(u8**)(p + 0x60);
    s32 cnt = (*(s32 (**)(void*, void*))(*(u8**)(obj + 0xC) + 0x1C))(obj, p);
    s32 r29 = 0;
    s32 r5 = *(s32*)(p + 0x6C);

    if (!(r5 < 0 || *(s32*)(p + 0x70) < 0)) {
        s32 size = *(s32*)(p + 0x74);
        s32 ok = 0;
        if (r5 < size) {
            s32 hi = *(s32*)(p + 0x70);
            if (hi < r5) hi += size;
            ok = (r5 <= hi);
        }
        u8* slot = ok ? (*(u8**)(p + 0x78) + r5 * 4) : NULL;
        *(void**)(p + 0x7C) = slot;
        if (slot != NULL) r29 = *(s32*)slot;
    }

    TrackPiece_PlaceAfter(cnt, r29);
    if (cnt != 0) {
        s32 size = *(s32*)(p + 0x74);
        s32 cur = *(s32*)(p + 0x6C);
        s32 rem = (*(s32*)(p + 0x70) + 1) % size;
        u8* sl = NULL;
        if (cur != rem) {
            s32 prev = cur - 1;
            if (prev < 0) prev = size - 1;
            *(s32*)(p + 0x6C) = prev;
            if (*(s32*)(p + 0x70) < 0) {
                *(s32*)(p + 0x70) = prev;
                *(s32*)(p + 0x64) = 0;
            }
            s32 c5 = *(s32*)(p + 0x6C);
            if (c5 >= 0 && c5 < *(s32*)(p + 0x74)) {
                s32 adj = *(s32*)(p + 0x70);
                if (adj < c5) adj += size;
                if (c5 <= adj) sl = *(u8**)(p + 0x78) + c5 * 4;
            }
        }
        *(void**)(p + 0x7C) = sl;
        if (sl != NULL) *(s32*)sl = cnt;
    }

    *(s32*)(p + 0x4) = cnt;
    *(s32*)(p + 0x8) = *(s32*)(p + 0x8) + 1;
    (*(void (**)(void*, s32, s32))(*(u8**)(p + 0xD4) + 0x34))(p, cnt, r29);
}

// 0x800DEFB8
// Timed blend of two vectors: while the timer in +0x5C runs, blends the stored vectors with
// a cosine ease and renormalises the quaternion; afterwards copies the rest pose into a and b.
s32 CIFixed_DJ1_Update(u8* p, f32* a, f32* b, f32 dt) {
    if (lbl_805FB1A1 != 0) {
        f32 rem = *(f32*)(p + 0x5C) - dt;
        *(f32*)(p + 0x5C) = rem;
        if (rem > lbl_805FE7D0) {
            f32 t = rem / *(f32*)(p + 0x60);
            f32 cs = cosf(lbl_805FE7D4 * (lbl_805FE7D8 * t));
            f32 s = lbl_805FE7DC * (lbl_805FE7E0 + cs);
            f32 oneMinusS = lbl_805FE7E0 - s;
            f32 W = lbl_805FE7D0 * oneMinusS + s;
            f32 Q = lbl_805FE7E0 - W;

            f32 v9 = *(f32*)(p + 0xC) * W;
            f32 v8 = *(f32*)(p + 0x10) * W;
            f32 v6 = *(f32*)(p + 0x34) * Q;
            f32 v5 = *(f32*)(p + 0x38) * Q;
            f32 v7 = *(f32*)(p + 0x14) * W;
            f32 v4 = *(f32*)(p + 0x3C) * Q;
            a[0] = v6 + v9;
            a[1] = v5 + v8;
            a[2] = v4 + v7;

            f32 qv[4];
            fn_80145F9C(qv, (f32*)(p + 0x4C), (f32*)(p + 0x24), W);
            f32 n2 = qv[0] * qv[0] + qv[1] * qv[1] + qv[2] * qv[2] + qv[3] * qv[3];
            f32 inv = 1.0f / sqrtf(n2);
            for (s32 k = 0; k < 4; k++) qv[k] = qv[k] * inv;

            Vec3 ax = QuatGetAxisY((const Quat*)qv);
            b[0] = ax.x;
            b[1] = ax.y;
            b[2] = ax.z;
        } else {
            lbl_805FB1A1 = 0;
        }
    }
    if (lbl_805FB1A1 == 0) {
        a[0] = *(f32*)(p + 0xC);
        a[1] = *(f32*)(p + 0x10);
        a[2] = *(f32*)(p + 0x14);
        b[0] = *(f32*)(p + 0x18);
        b[1] = *(f32*)(p + 0x1C);
        b[2] = *(f32*)(p + 0x20);
    }
    return 1;
}
}
