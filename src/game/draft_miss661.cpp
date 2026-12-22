// Catch minigame: fly/bug lane setup (BugCatching_Start), tomato-throw minigame update and setup
// (DropCatch_Update, DropCatch_MoveCatcher, TomatoSlap_SetupScreen), and the lane marker wobble (SkullPuzzle_Update).
#include "types.h"

typedef void (*ElemFn)(void*, s32);
typedef void (*ObjFn)(void*);

extern "C" {

void Print(const char* s);                                           // 0x801DB498

void CatchMinigame_UpdateBase(void* g, f32 dt);                      // 0x800224C4
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190
s32  PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);         // 0x80209E70

void* ScreenSetFindElement(void* set, u32 hash);                     // 0x80198F18
void* ScreenSetsCurrent(void* sets);                                 // 0x8018D1E4
void StickRead(s32 channel, f32* x, f32* y);                         // 0x80147704
u32  StringHash(const char* s);                                      // 0x801EB704
int  SysSprintf(char* buf, const char* fmt, ...);                    // 0x80142EF8

void Challenge_PlayStartVoice(void);                                              // 0x80021ECC
void Challenge_StartTimer(u8* p, f32 v);                                      // 0x800223F0
void Challenge_LatchCountdown(void* a0);                                          // 0x800225C8
void BugCatchTarget_Setup(u8* lane, void* el, void* e1, void* e2, s32 v);     // 0x800294BC
void BugCatchTarget_SetBounds(u8* lane, u8* p1, u8* p2, u8* box);                 // 0x800296C4
void fn_8002A178(u8* lane, void* v);                                 // 0x8002A178
u8*  BugCatchTarget_AddElement(u8* lane, void* el);                                // 0x8002A7F8
void BugCatchTarget_InitFramesPerStep(void);                                              // 0x8002A8CC
u8*  BugCatchHand_Init(u8* obj, void* el, s32 v, u8* p1, u8* p2, u8* box); // 0x8002B58C
void BugCatchHand_Reset(u8* obj);                                           // 0x8002BD60
void Vec2Array_PushBack(u8* box, f32* pt);                                  // 0x800311E8
void fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);                    // 0x800359F4

void UIParticleEffect_SetVisible(u8* obj, s32 a1);                                   // 0x801A8654

void* MemAllocCounted(s32 n);                                            // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                                          // 0x80209814

extern u8  gScriptCtx[];            // 0x803C4298
extern u8  gBugCatchingChatter2Played;              // 0x805FAFC4

extern f32 gDropCatchLastDirection;              // 0x805FAFFC
extern s32 lbl_805FB000;              // 0x805FB000 (frame counter)
extern f32 gDropCatchTiltDirection;              // 0x805FB004
extern void* gVoiceSfxHandle;            // 0x805FBBAC (voice SFX handle)

extern f32 lbl_805FCA38;              // 0x805FCA38 (0.0f)
extern f32 lbl_805FCA44;              // 0x805FCA44 (0.25f)
extern f64 lbl_805FCA48;              // 0x805FCA48 (0.5)
extern f32 lbl_805FCDBC;              // 0x805FCDBC (0.0f)
extern f32 lbl_805FCDD0;              // 0x805FCDD0 (114.0f)
extern f32 lbl_805FCDE0;              // 0x805FCDE0 (0.5f)
extern f32 lbl_805FCE14;              // 0x805FCE14 (1.0f)
extern f32 lbl_805FCE20;              // 0x805FCE20 (-1.0f)

extern f32 lbl_805FCE90;              // 0x805FCE90 (0.25f)
extern f32 lbl_805FCE9C;              // 0x805FCE9C (0.05f)
extern f32 lbl_805FCEA0;              // 0x805FCEA0 (-0.05f)
extern f32 lbl_805FCEA4;              // 0x805FCEA4 (526.0f)
extern f32 lbl_805FCEA8;              // 0x805FCEA8 (114.5f)
extern f32 lbl_805FCEAC;              // 0x805FCEAC (525.5f)
extern f32 lbl_805FCEB0;              // 0x805FCEB0 (0.3f)

}

extern "C++" void* gEventMgr;         // 0x805FB6C8
extern "C++" void* gScreenSets;       // 0x805FB654

static const u32 kHashBack = 0x5B5B2C83u;   // "back"

extern "C" {

// Creates the voice SFX handle on first use (MemAllocCounted, then AudioListeners_Reset if that returned non-NULL).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// 0x80028340
// One-time init of the catch screen: binds the "timer" and "back" elements, reads the marker
// positions ("Marker_%d" into the box at +0xF8), creates the hand-shadow object (+0xA0), builds
// the bug lanes ("bugS%d"/"bugSplat%d"/"bug%d"/"bug%dA", stride 0x128, array at +0xA4, count +0xC0)
// and fly lanes ("flyS%d"/"flySplat%d"/"fly%d", stride 0x12C, array at +0xA8, count +0xC4), the
// "leftmeter" bar (+0x98), then sends event 0xF15918A6 to the target at +0x90. Runs once (flag +0x11C).
void BugCatching_Start(u8* arg0) {
    Challenge_PlayStartVoice();
    if (*(s32*)(arg0 + 0x11C) != 0) return;

    char name[11];
    char buf[256];

    Challenge_StartTimer(arg0, (f32)*(s32*)(arg0 + 0xD8));
    void* set = ScreenSetsCurrent(gScreenSets);
    u8* back = (u8*)ScreenSetFindElement(set, kHashBack);
    *(f32*)(arg0 + 0xDC) = *(f32*)(back + 0x68);
    *(f32*)(arg0 + 0xE0) = *(f32*)(back + 0x6C);
    *(f32*)(arg0 + 0xE4) = *(f32*)(back + 0x68) + *(f32*)(back + 0x74);
    *(f32*)(arg0 + 0xE8) = *(f32*)(back + 0x6C) + *(f32*)(back + 0x78);
    for (s32 i = 0; i < 0xE; i++) {
        SysSprintf(name, "Marker_%d", i);
        u8* m = (u8*)ScreenSetFindElement(set, StringHash(name));
        Vec2Array_PushBack(*(u8**)(arg0 + 0xF8), (f32*)(m + 0x68));
    }
    BugCatchTarget_InitFramesPerStep();
    u8* shadow = (u8*)MemAllocCounted(0x5BC);
    if (shadow != NULL) {
        void* el = ScreenSetFindElement(set, StringHash("hand_shadow"));
        shadow = BugCatchHand_Init(shadow, el, *(s32*)(arg0 + 0xC8), arg0 + 0xDC, arg0 + 0xE4, *(u8**)(arg0 + 0xF8));
    }
    *(u8**)(arg0 + 0xA0) = shadow;
    BugCatchHand_Reset(shadow);

    u8* lane;
    s32 off = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0xC0); i++) {
        SysSprintf(buf, "bugS%d", i);
        void* e1 = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "bugSplat%d", i);
        void* e2 = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "bug%d", i);
        void* e0 = ScreenSetFindElement(set, StringHash(buf));
        lane = *(u8**)(arg0 + 0xA4) + off;
        BugCatchTarget_Setup(lane, e0, e1, e2, *(s32*)(arg0 + 0xC8));
        SysSprintf(buf, "bug%dA", i);
        void* ea = ScreenSetFindElement(set, StringHash(buf));
        BugCatchTarget_AddElement(*(u8**)(arg0 + 0xA4) + off, ea);
        BugCatchTarget_SetBounds(*(u8**)(arg0 + 0xA4) + off, arg0 + 0xDC, arg0 + 0xE4, *(u8**)(arg0 + 0xF8));
        fn_8002A178(*(u8**)(arg0 + 0xA4) + off, *(void**)(arg0 + 0xA0));
        lane = *(u8**)(arg0 + 0xA4) + off;
        (*(ObjFn*)(*(u8**)lane + 0x10))(lane);
        off += 0x128;
    }

    off = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0xC4); i++) {
        SysSprintf(buf, "flyS%d", i);
        void* e1 = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "flySplat%d", i);
        void* e2 = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "fly%d", i);
        u32 h = StringHash(buf);
        void* e0 = ScreenSetFindElement(set, h);
        u8* fly = (u8*)ScreenSetFindElement(set, h);
        BugCatchTarget_Setup(*(u8**)(arg0 + 0xA8) + off, e0, e1, e2, *(s32*)(arg0 + 0xC8));
        *(f32*)(fly + 0x154) = lbl_805FCA44;
        (*(ElemFn*)(*(u8**)(fly + 0x138) + 0x2C))(fly, 2);
        BugCatchTarget_SetBounds(*(u8**)(arg0 + 0xA8) + off, arg0 + 0xDC, arg0 + 0xE4, *(u8**)(arg0 + 0xF8));
        fn_8002A178(*(u8**)(arg0 + 0xA8) + off, *(void**)(arg0 + 0xA0));
        lane = *(u8**)(arg0 + 0xA8) + off;
        (*(ObjFn*)(*(u8**)lane + 0x10))(lane);
        off += 0x12C;
    }

    CatchMinigame_UpdateBase(arg0, lbl_805FCA38);
    if (*(u8*)(arg0 + 0xFC) == 0 && (s32)*(f32*)(arg0 + 0x6C) == 10 &&
        (f64)((f32)*(s32*)(arg0 + 0xB4) / (f32)*(s32*)(arg0 + 0xCC)) < lbl_805FCA48) {
        *(u8*)(arg0 + 0xFC) = 1;
        Challenge_LatchCountdown(arg0);
    }

    u8* meter = (u8*)ScreenSetFindElement(set, StringHash("leftmeter"));
    *(u8**)(arg0 + 0x98) = meter;
    f32 full = *(f32*)(meter + 0x74);
    *(f32*)(arg0 + 0x9C) = full;
    f32 w = (full * (f32)*(s32*)(arg0 + 0xB4)) / (f32)*(s32*)(arg0 + 0xCC);
    if (!(w < full)) w = full;
    *(f32*)(*(u8**)(arg0 + 0x98) + 0x74) = w;
    meter = *(u8**)(arg0 + 0x98);
    (*(ElemFn*)(*(u8**)(meter + 0x138) + 0x2C))(meter, 0x1A);

    u8* bk = (u8*)ScreenSetFindElement(set, StringHash("back"));
    *(u8**)(arg0 + 0x104) = bk;
    *(f32*)(arg0 + 0x108) = *(f32*)(bk + 0x68);
    *(f32*)(arg0 + 0x10C) = *(f32*)(bk + 0x6C);
    *(f32*)(arg0 + 0x110) = *(f32*)(bk + 0x70);
    gBugCatchingChatter2Played = 0;
    EventSend(gEventMgr, *(void**)(arg0 + 0x90), NULL, 0xF15918A6u, 0, 0, 1, 0);
    *(s32*)(arg0 + 0x11C) = 1;
}

// 0x80035DB8
// Moves the player's marker (+0x59C) from the stick: horizontal speed (+0x598) ramps up while the
// stick is held and decays when released (+0x590 deceleration, +0x5B8 while the hit state +0x5AC is
// active), x is kept in 114..526, y follows an arc over the hit-state timer (+0x5B4/+0x5B0), the
// z rotation (+0x98) is eased towards the target tilt, and the "hit the ground" element (+0x608) is
// placed and a sound played the first time the marker reaches the ground line.
void DropCatch_MoveCatcher(u8* arg0, f32 farg0) {
    char text[36];
    f32 stickX = lbl_805FCDBC;
    f32 stickY = lbl_805FCDBC;
    f32 tilt;       // f29
    f32 phase;      // f30
    f32 dirn;       // f31
    f32 arcT;       // f4

    f32 timer = *(f32*)(arg0 + 0x5B4) + farg0;
    *(f32*)(arg0 + 0x5B4) = timer;
    if (timer > *(f32*)(arg0 + 0x5B0)) {
        *(u8*)(arg0 + 0x5AC) = 0;
        *(f32*)(arg0 + 0x5B4) = lbl_805FCDBC;
    }

    u8* marker = *(u8**)(arg0 + 0x59C);
    *(f32*)(arg0 + 0x588) = *(f32*)(marker + 0x68);
    *(f32*)(arg0 + 0x58C) = *(f32*)(marker + 0x6C);
    if (*(s32*)(arg0 + 0x624) == 0) {
        StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &stickX, &stickY);
    }
    if (stickX <= lbl_805FCE9C) {
        if (stickX >= lbl_805FCEA0) stickX = lbl_805FCDBC;
    }

    f32 mag = stickX;
    if (mag < lbl_805FCDBC) {
        mag = -mag;
        *(s32*)(arg0 + 0x620) = 0;
        dirn = lbl_805FCE20;
    } else if (mag == lbl_805FCDBC) {
        dirn = gDropCatchLastDirection;
    } else {
        *(s32*)(arg0 + 0x620) = 0;
        dirn = lbl_805FCE14;
    }
    if (dirn != gDropCatchLastDirection) {
        EnsureVoiceSfx();
        PlaySound(0x72355C38u, 0, 0, 0, 0, 0);
    }

    u8 hitActive = *(u8*)(arg0 + 0x5AC);
    if (hitActive != 0) {
        *(f32*)(arg0 + 0x598) = *(f32*)(arg0 + 0x598) - *(f32*)(arg0 + 0x5B8) * farg0;
    } else if (lbl_805FCDBC == stickX) {
        *(f32*)(arg0 + 0x598) = *(f32*)(arg0 + 0x598) - *(f32*)(arg0 + 0x590) * farg0;
    } else {
        f32 spd = *(f32*)(arg0 + 0x598);
        f32 maxSpd = *(f32*)(arg0 + 0x594);
        // (the asm re-tests hitActive != 0 here; it is always 0 on this path)
        if (spd < maxSpd) {
            *(f32*)(arg0 + 0x598) = spd + farg0 * (mag * *(f32*)(arg0 + 0x590));
        }
    }
    f32 spd = *(f32*)(arg0 + 0x598);
    f32 maxSpd = *(f32*)(arg0 + 0x594);
    if (spd > maxSpd) {
        *(f32*)(arg0 + 0x598) = maxSpd;
    } else if (spd <= lbl_805FCDBC) {
        dirn = lbl_805FCDBC;
        *(f32*)(arg0 + 0x598) = lbl_805FCDBC;
        gDropCatchLastDirection = lbl_805FCDBC;
    }

    if (lbl_805FB000 % 30 == 0) {
        SysSprintf(text, "Last frame time: %f\n", (f64)farg0);
        // Print is a script callback declared with a u32 argument in script_callbacks.h; the asm
        // passes the buffer pointer, so it takes a string pointer.
        Print(text);
    }

    f32 px = *(f32*)(arg0 + 0x588);
    if (px > lbl_805FCDD0 && px < lbl_805FCEA4) {
        *(f32*)(arg0 + 0x588) = px + farg0 * (dirn * *(f32*)(arg0 + 0x598));
    }
    px = *(f32*)(arg0 + 0x588);
    if (px <= lbl_805FCDD0) {
        *(f32*)(arg0 + 0x588) = lbl_805FCEA8;
    } else if (px > lbl_805FCEA4) {
        *(f32*)(arg0 + 0x588) = lbl_805FCEAC;
    }

    hitActive = *(u8*)(arg0 + 0x5AC);
    f32 hitLen = *(f32*)(arg0 + 0x5B0);
    tilt = *(f32*)(arg0 + 0x5C0);
    f32 quarter = lbl_805FCE90 * hitLen;
    if (hitActive != 0) {
        f32 ht = *(f32*)(arg0 + 0x5B4);
        tilt = *(f32*)(arg0 + 0x5BC);
        if (ht <= quarter) {
            if (gDropCatchTiltDirection == lbl_805FCDBC) {
                if (dirn == lbl_805FCDBC) {
                    f32 z = *(f32*)(*(u8**)(arg0 + 0x59C) + 0x98);
                    gDropCatchTiltDirection = lbl_805FCE14;
                    if (z < lbl_805FCDBC) z = -z;  // fabs
                    if (z <= lbl_805FCEB0) {
                        f32 pos[3];  // scratch vector (uninitialised in the original)
                        fn_800359F4((u8*)pos, lbl_805FCDBC, lbl_805FCDBC, lbl_805FCDBC);
                    }
                } else {
                    gDropCatchTiltDirection = dirn;
                }
                *(f32*)(arg0 + 0x598) = *(f32*)(arg0 + 0x594);
            }
            phase = lbl_805FCDE0;
            arcT = *(f32*)(arg0 + 0x5B4) / quarter;
        } else {
            f32 tail = hitLen - quarter;
            if (ht >= tail) {
                phase = lbl_805FCDE0;
                tilt = lbl_805FCDBC;
                arcT = lbl_805FCE14 - (ht - tail) / quarter;
            } else {
                phase = lbl_805FCE14;
                arcT = phase;
            }
        }
        gDropCatchLastDirection = gDropCatchTiltDirection;
    } else {
        if (lbl_805FCDBC != gDropCatchTiltDirection) gDropCatchTiltDirection = lbl_805FCDBC;
        arcT = lbl_805FCDBC;
        phase = *(f32*)(arg0 + 0x598) / *(f32*)(arg0 + 0x594);
    }

    f32 ratio = *(f32*)(arg0 + 0x598) / *(f32*)(arg0 + 0x594);
    f32 amp = *(f32*)(arg0 + 0x5E4);
    f32 groundY = *(f32*)(arg0 + 0x5C8);
    f32 z = *(f32*)(marker + 0x70);
    f32 mx = *(f32*)(arg0 + 0x588);
    f32 baseY = *(f32*)(arg0 + 0x5CC);
    f32 one = lbl_805FCE14;
    f32 lift = arcT * amp;
    f32 peakY = (groundY - amp) + lbl_805FCDE0 * lift;
    *(f32*)(marker + 0x68) = mx;
    f32 my = baseY + (one - ratio) * (peakY - baseY);
    f32 groundLine = peakY - one;
    *(f32*)(marker + 0x6C) = my;
    *(f32*)(marker + 0x70) = z;

    u8* m2 = *(u8**)(arg0 + 0x59C);
    if (*(f32*)(m2 + 0x6C) > groundLine && *(s32*)(arg0 + 0x620) == 0) {
        u8* fx = *(u8**)(arg0 + 0x608);
        *(s32*)(arg0 + 0x620) = 1;
        f32 gy = *(f32*)(arg0 + 0x5C8);
        f32 gx = *(f32*)(m2 + 0x68);
        f32 gz = *(f32*)(fx + 0x70);
        UIParticleEffect_SetVisible(fx, 1);
        fx = *(u8**)(arg0 + 0x608);
        *(f32*)(fx + 0x68) = gx;
        *(f32*)(fx + 0x6C) = gy;
        *(f32*)(fx + 0x70) = gz;
        fx = *(u8**)(arg0 + 0x608);
        (*(ElemFn*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
        EnsureVoiceSfx();
        PlaySound(0xCEAF7619u, 0, 0, 0, 0, 0);
    }

    f32 target = dirn * (tilt * phase);
    u8* tm = *(u8**)(arg0 + 0x59C);
    f32 curZ = *(f32*)(tm + 0x98);
    f32 newZ;
    if (*(u8*)(arg0 + 0x5AC) != 0) {
        newZ = curZ + phase * ((tilt * gDropCatchTiltDirection) - curZ);
    } else {
        newZ = curZ + farg0 * (*(f32*)(arg0 + 0x5C4) * (target - curZ));
    }
    if (lbl_805FCDBC != tilt) {
        if (newZ < lbl_805FCDBC) {
            f32 lo = -tilt;
            if (newZ < lo) newZ = lo;
        } else if (newZ > tilt) {
            newZ = tilt;
        }
    }
    *(f32*)(tm + 0x98) = newZ;
    tm = *(u8**)(arg0 + 0x59C);
    (*(ElemFn*)(*(u8**)(tm + 0x138) + 0x2C))(tm, 0x18);
    gDropCatchLastDirection = dirn;
}

}  // extern "C"
