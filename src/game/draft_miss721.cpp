#include "types.h"

// Script callback prototypes (UIEvent_SendToAllScreens, SetPartSelected, TimedRumble, ...).
extern "C" {
#include "game/script_callbacks.h"
}

typedef s32 (*VFnIFF)(void* self, s32 a, f32 f1, f32 f2);  // vtable slot (self, int, float, float)

extern "C" {
u8*     XNonInventoryMonster_Construct(u8* arg0);                   // 0x8020EAD4 (element ctor passed to __construct_array)
void    OwnedMonster_Delete(u8* p, s32 del);             // 0x8020EB44 (element dtor passed to __construct_array)
void    __construct_array(u8* arr, u8* (*ctor)(u8*), void (*dtor)(u8*, s32), s32 size, s32 count);  // 0x8032F1E8
u8*     fn_80007A8C(u8* p, s32 del);             // 0x80007A8C (global object dtor)
void    fn_80052504(u8* p);                      // 0x80052504
u8*     SaveCtor(u8* s);                         // 0x80222228
u8*     fn_8021818C(u8* a);               // 0x8021818C
void    fn_800D7F24(u8* p);                      // 0x800D7F24

void    Challenge_StartTimer(u8* p, f32 v);               // 0x800223F0

void*   ScreenSetFindElement(void* set, u32 hash);
void*   ScreenSetsCurrent(void* sets);

int     SysSprintf(char* buf, const char* fmt, ...);
void    __register_global_object(void* obj, void (*dtor)(void*), void* handle);
extern "C++" void* gScreenSets;

extern u8    gGame[];
extern u8    lbl_803C29D8[];                     // 12-byte float vector
extern u8    lbl_803B5390[];                     // global object handle
extern f32   lbl_805FC600;                       // float constant (0.0)
extern f32   lbl_805FC604;                       // float constant (1.0)

void    Challenge_PlayStartVoice(void);
void    FieldRepairSlot_Start(u8* p, u8 flag, u8* target, s32 arg3, f32 scale);  // 0x8002C63C (float in f1, after the integer registers)
u32     StringHash(const char* s);
extern u8  lbl_80357748[];                       // float table + format strings
extern u8  lbl_805F83E0[];                       // byte table (indices per element slot)
extern f32 lbl_805FCBB4;                         // float constant (1000.0)
}

extern "C" {

// 0x80007814
// Init of the global game-state block gGame: clears the state words and the 256-entry
// table at +0x1C4, sets the global float vector, builds the two sub-object tables and
// registers the global object destructor.
void Game_InitState(void) {
    s32 i;
    u8* base = gGame + 0x5C8;

    *(u8*)(gGame + 0x13C) = 0;
    for (i = 0x140; i <= 0x1BC; i += 4) *(s32*)(gGame + i) = 0;
    *(f32*)(lbl_803C29D8 + 0) = lbl_805FC600;
    *(f32*)(lbl_803C29D8 + 4) = lbl_805FC604;
    *(f32*)(lbl_803C29D8 + 8) = lbl_805FC600;
    *(u8*)(gGame + 0x1C0) = 0;
    for (i = 0; i < 255; i++) *(s32*)(gGame + 0x1C4 + i * 4) = 0; // asm clears 255 entries (index u8-wrapped), the 256th is left alone

    for (u8* p = gGame + 0xA918; p < gGame + 0xAB48; p += 0x1C) fn_80052504(p);
    __construct_array(gGame + 0xAB98, XNonInventoryMonster_Construct, OwnedMonster_Delete, 0x13C, 0x14);
    SaveCtor(base + 0xBEA8);
    *(s32*)(base + 0xBE94) = 1;
    fn_8021818C(gGame + 0xD570); // asm also passes base+0x10000 in r4 (ignored by callee)
    fn_800D7F24(gGame + 0xD5F0);
    __register_global_object(gGame, (void (*)(void*))fn_80007A8C, lbl_803B5390);
}

// 0x8002CBFC
// Screen-driven setup of the object's UI element sets: looks up the element for each of the
// five part slots (with its float offset and byte index), caches the element pointers and
// their positions, forces the X of each cached element, then copies the slot positions
// into the sub-objects and updates them.
void FieldRepair_Start(u8* obj) {
    u8* set;
    u8* el;
    u8* e5;
    u8* e6;
    u8* q;
    u8* sub;
    char buf[0x100];   // asm: 0x100 bytes at sp+0x18; the names are up to 34 characters ("fr_paper_doll_sparks_particle_%d")
    s32 i;

    Challenge_PlayStartVoice();
    Challenge_StartTimer(obj, *(f32*)(obj + 0xBC));
    set = (u8*)ScreenSetsCurrent(gScreenSets);

    e6 = (u8*)ScreenSetFindElement(set, 0xF92AEDD9u);
    e5 = (u8*)ScreenSetFindElement(set, 0xF190AAEFu);
    FieldRepairSlot_Start(obj + 0xF8, lbl_805F83E0[0], e5, (s32)(intptr_t)e6, *(f32*)(lbl_80357748 + 0x0));

    e6 = (u8*)ScreenSetFindElement(set, 0x24106BEEu);
    e5 = (u8*)ScreenSetFindElement(set, 0xD56BDF97u);
    FieldRepairSlot_Start(obj + 0x198, lbl_805F83E0[4], e5, (s32)(intptr_t)e6, *(f32*)(lbl_80357748 + 0x10));

    e6 = (u8*)ScreenSetFindElement(set, 0xCF9F95F2u);
    e5 = (u8*)ScreenSetFindElement(set, 0x5B354D6Cu);
    FieldRepairSlot_Start(obj + 0x148, lbl_805F83E0[2], e5, (s32)(intptr_t)e6, *(f32*)(lbl_80357748 + 0x8));

    e6 = (u8*)ScreenSetFindElement(set, 0xCA398B22u);
    e5 = (u8*)ScreenSetFindElement(set, 0x6BD28D6Cu);
    FieldRepairSlot_Start(obj + 0x170, lbl_805F83E0[3], e5, (s32)(intptr_t)e6, *(f32*)(lbl_80357748 + 0xC));

    e6 = (u8*)ScreenSetFindElement(set, 0xD9C5BBCCu);
    e5 = (u8*)ScreenSetFindElement(set, 0xAB7B1FF9u);
    FieldRepairSlot_Start(obj + 0x120, lbl_805F83E0[1], e5, (s32)(intptr_t)e6, *(f32*)(lbl_80357748 + 0x4));

    *(void**)(obj + 0xF4) = ScreenSetFindElement(set, 0xA33E6DBFu);

    for (i = 0; i < 5; i++) {
        SysSprintf(buf, (const char*)(lbl_80357748 + 0x14), i);
        el = (u8*)ScreenSetFindElement(set, StringHash(buf));
        *(void**)(obj + 0x1CC + i * 4) = el;
        *(f32*)(obj + 0x1E0 + i * 12) = *(f32*)(el + 0x68);
        *(f32*)(obj + 0x1E4 + i * 12) = *(f32*)(el + 0x6C);
        *(f32*)(obj + 0x1E8 + i * 12) = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = lbl_805FCBB4;
    }

    for (i = 0; i < 3; i++) {
        SysSprintf(buf, (const char*)(lbl_80357748 + 0x38), i);
        el = (u8*)ScreenSetFindElement(set, StringHash(buf));
        *(void**)(obj + 0x1C0 + i * 4) = el;
    }

    *(void**)(obj + 0x3D4) = ScreenSetFindElement(set, 0x82BC0ED5u);

    q = obj;
    for (i = 0; i < 5; i++) {
        sub = *(u8**)(q + 0x114);
        *(f32*)(sub + 0x68) = *(f32*)(q + 0xF8);
        *(f32*)(sub + 0x6C) = *(f32*)(q + 0xFC);
        *(f32*)(sub + 0x70) = *(f32*)(q + 0x100);
        sub = *(u8**)(q + 0x114);
        (*(VFnIFF*)(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x18, *(f32*)(q + 0xFC), *(f32*)(q + 0xF8));
        q += 0x28;
    }
}

}  // extern "C"
