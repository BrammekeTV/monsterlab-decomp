// Brain toss minigame (0x8007E57C..0x800857A8): per-frame update, stick handling, prop setup,
// aim target roll and prop hand-off.
#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  AimMinigame_Update(u8* g);                                 // 0x8007FE30

void  MtxFromLocatorRotation(f32 out[12], const void* rot);     // 0x80143CA8

void  Vec3Copy(Vec3* out, const Vec3* v);                        // 0x80052640
f32   Vec3GetX(const Vec3* v);
f32   Vec3GetY(const Vec3* v);
void  Vec3Negate(Vec3* out, const Vec3* v);
void  Vec3NormalizeTo(Vec3* out, const Vec3* v);                 // 0x80055D9C
void  Vec3SetZ(Vec3* v, f32 z);
void  Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);          // 0x80053370
BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408
void  fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);               // 0x800359F4
void  fn_80052638(void);                                      // 0x80052638 (empty leaf)
void  fn_800526D0(u8* out);                                      // 0x800526D0 (matrix identity)
u8*   fn_800526DC(u8* c);                                        // 0x800526DC
void  Mtx34Copy(u8* dst, const u8* src);                       // 0x8005535C
void  fn_800554DC(u8* out, const u8* a, const u8* b);            // 0x800554DC
f32   Vec3AngleBetween(const Vec3* a, const Vec3* b);                 // 0x8005B4A4 (dot)
void  Mtx34Invert(u8* out, u8* in);                              // 0x8005C204 (matrix inverse)

f32   Vec3LengthSafe(Vec3* v);                                      // 0x8007DD7C
u8*   fn_8007DD0C(u8* table, s32 idx);                           // 0x8007DD0C
s32   fn_8007DD38(u8* table, u32 key);                           // 0x8007DD38
u8*   fn_8007E0B8(u8* base, s32 idx);                            // 0x8007E0B8

void  Mtx43_Translate(u8* mtx, u8* node);                            // 0x8007FD98
void  Mtx43_Copy(u8* out, u8* mtx);                             // 0x8007FDCC

u8*   BrainTossFindTurntableLocator(void);                                         // 0x80081A34

void* fn_801B50FC(u8* p);                                        // 0x801B50FC (object transform matrix)

extern u8   gWorldState[];        // 0x803E6D00 (first word: world block pointer)
extern u8   gScriptCtx[];       // 0x803C4298 (+0x4: object, +0x38: pad channel)

}

typedef void (*VoidFn)(u8*);

static const f32 kHalfPi = 1.5707964f;

extern "C" {

// 0x8007FA1C
// Finds the target-zone record (key 0x38425456) in the loaded zones, then builds the aim frame:
// axes at +0x90/+0x9C, angle limits at +0xAC/+0xB0, range at +0xB4, and the two locator
// matrices at +0x2BC/+0x2EC, then runs the aim minigame update.
void BrainToss_SetupCamera(u8* arg0) {
    f32 mA[12];
    f32 mB[12];
    f32 mC[12];
    f32 mD[12];
    f32 mE[12];
    f32 mF[12];
    f32 mG[12];
    Vec3 sp74, sp68, sp50, sp44, sp38, sp2C, sp20, sp14, sp8;
    f32 sp5C[3];
    u8* zone;
    s32 i = 0;

    while (i <= *(s32*)(*(u8**)gWorldState + 0x4) && *(u8**)(arg0 + 0x8C) == NULL) {
        if (ZoneIsLoaded(gWorldState, i)) {
            zone = fn_8007E0B8(*(u8**)gWorldState + 0x1A4, i);
            for (s32 j = 0; j < *(u8*)(zone + 0xAC); j++) {
                u8* e = *(u8**)(*(u8**)(zone + 0xA8) + j * 4);
                if (*(s32*)(e + 0x8) == 0 && *(u32*)(e + 0x4) == 0x38425456u) {
                    *(u8**)(arg0 + 0x8C) = e;
                    break;
                }
            }
        }
        i++;
    }
    u8* ref = BrainTossFindTurntableLocator();
    u8* world = *(u8**)gWorldState;
    u8* lo = fn_8007DD0C(world, fn_8007DD38(world, 0x064FA84Bu));
    world = *(u8**)gWorldState;
    u8* hi = fn_8007DD0C(world, fn_8007DD38(world, 0xBD7D6A9Cu));
    world = *(u8**)gWorldState;
    u8* base = fn_8007DD0C(world, fn_8007DD38(world, 0x834C7963u));
    u8* rec = *(u8**)(arg0 + 0x8C);
    Vec3Sub(&sp68, (Vec3*)(*(u8**)(rec + 0x58) + 8), (Vec3*)(*(u8**)(rec + 0x5C) + 8));
    Vec3Copy((Vec3*)(arg0 + 0x9C), &sp68);
    Vec3SetZ((Vec3*)(arg0 + 0x9C), 0.0f);
    f32 negX = -Vec3GetX((Vec3*)(arg0 + 0x9C));
    fn_800359F4((u8*)sp5C, Vec3GetY((Vec3*)(arg0 + 0x9C)), negX, 0.0f);
    Vec3Copy((Vec3*)(arg0 + 0x90), (Vec3*)sp5C);
    u8* lvlObj = *(u8**)(gScriptCtx + 0x4);
    (*(VoidFn*)(*(u8**)lvlObj + 0x10))(lvlObj);
    fn_80052638();
    Vec3Sub(&sp50, (Vec3*)(hi + 8), (Vec3*)(ref + 8));
    Vec3Copy(&sp74, &sp50);
    Vec3Negate(&sp44, (Vec3*)(arg0 + 0x9C));
    *(f32*)(arg0 + 0xAC) = kHalfPi * Vec3AngleBetween(&sp44, &sp74);
    Vec3Sub(&sp38, (Vec3*)(lo + 8), (Vec3*)(ref + 8));
    Vec3Copy(&sp74, &sp38);
    Vec3Negate(&sp2C, (Vec3*)(arg0 + 0x9C));
    *(f32*)(arg0 + 0xB0) = kHalfPi * Vec3AngleBetween(&sp2C, &sp74);
    *(f32*)(arg0 + 0xB4) = 3.0f * Vec3LengthSafe((Vec3*)(arg0 + 0x90));
    Vec3NormalizeTo(&sp20, (Vec3*)(arg0 + 0x90));
    Vec3Copy((Vec3*)(arg0 + 0x90), &sp20);
    Vec3NormalizeTo(&sp14, (Vec3*)(arg0 + 0x9C));
    Vec3Copy((Vec3*)(arg0 + 0x9C), &sp14);
    Vec3Sub(&sp8, (Vec3*)fn_800526DC(*(u8**)(arg0 + 0x1F4)), (Vec3*)(base + 8));
    Vec3Copy((Vec3*)(arg0 + 0x2B0), &sp8);
    fn_800526D0((u8*)mA);
    MtxFromLocatorRotation(mA, ref + 0x14);
    Mtx43_Translate((u8*)mA, ref + 8);
    fn_800526D0((u8*)mB);
    MtxFromLocatorRotation(mB, base + 0x14);
    Mtx43_Translate((u8*)mB, base + 8);
    Mtx34Invert((u8*)mC, (u8*)mA);
    Mtx34Copy((u8*)mA, (u8*)mC);
    fn_800554DC((u8*)mD, (u8*)mA, (u8*)mB);
    Mtx34Copy(arg0 + 0x2BC, (u8*)mD);
    Mtx43_Copy((u8*)mE, (u8*)fn_801B50FC(*(u8**)(arg0 + 0x1F4)));
    Mtx34Invert((u8*)mF, (u8*)mB);
    Mtx34Copy((u8*)mB, (u8*)mF);
    fn_800554DC((u8*)mG, (u8*)mB, (u8*)mE);
    Mtx34Copy(arg0 + 0x2EC, (u8*)mG);
    AimMinigame_Update(arg0);
}

}  // extern "C"
