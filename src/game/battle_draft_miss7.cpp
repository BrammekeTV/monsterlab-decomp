// Functions of src/game/draft_miss7.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Miscellaneous functions from the seventh "missing" draft batch: combat HUD action refresh,
// animation slot handles, UI element colors, button polling, camera/GX setup, shop/experiment
// chatter, drop-shadow style tuning curve, UI list unlink and a deleting destructor.
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct View;
extern "C++" void* gScreenSets;     // 0x805FB654
extern "C++" void UpdateAllZoneEntities(void);   // 0x80010228

typedef void (*VFnI)(void*, s32);
typedef void (*VFnP)(void*, void*);
typedef void (*VFnIdx)(void*, u32);                               // vtable slot with a u32 argument
typedef u8   (*SlotFn)(void*, s32, f32);                          // animation slot callback (entry +0x6C)

extern "C" {
void   CameraSetMatrix(void* camera, const f32 mtx[3][4]);       // 0x801D6814
void*  EventPost(s32 id, void* sender);                          // 0x801F3918
void   PadConsumeButtons(s32 chan, u32 mask);                    // 0x801B9BC4
u32    PadGetButtons(s32 chan);                                  // 0x801B9B40
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70
u32    RandomU32(void);                                          // 0x80143460
void*  ScreenSetFindElement(void* set, u32 hash);                // 0x80198F18
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
u32    StringHash(const char* s);                                // 0x80143A5C
s32    fn_8000C30C(u8* ctx);                                     // 0x8000C30C
s32    fn_8003F8D4(void);                                        // 0x8003F8D4
void   CharacterSetLimb(u8* p, s32 idx, void* elem);                  // 0x8004C718
s32 LimbPlayAnimHash(u8* arg0, u32 arg1, s32 arg2);              // 0x8004EED0
u8* fn_8005CAE8(u8* arg0, s32 arg1);                              // 0x8005CAE8
u8     fn_8006C65C(u8* obj);                                     // 0x8006C65C
s32    fn_8006C664(u8* obj);                                     // 0x8006C664
void   fn_8006C66C(u8* obj, s32 state);                          // 0x8006C66C
void   fn_8006C6AC(u8* obj);                                     // 0x8006C6AC
void*  fn_800E6228(void);                                        // 0x800E6228
u32    fn_80122E88(u32 button);                                  // 0x80122E88
void   Session_801514D4(void);                                  // 0x801514D4
void   Session_80154294(void);                                        // 0x80154294
void   Session_80154318(void);                                        // 0x80154318
u8*    fn_8015EC9C(u8* tbl, f32 a, f32 b);                       // 0x8015EC9C
void   UI_8018D2B8(const char* fmt, ...);                        // 0x8018D2B8
void   fn_8018D370(const char* fmt, ...);                        // 0x8018D370
void*  UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C
s32 UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);             // 0x8019BBA4
s32 Session_8019BC80(u8* arg0, u32 arg1);                          // 0x8019BC80
u32    InputButtonMask(void* obj, u32 flags);                        // 0x801B94F8
void   Session_801D6780(void);                                        // 0x801D6780
void   Session_801E93EC(void* list, void* entry);                     // 0x801E93EC
const char* FormatHashString(u32 hash);                               // 0x801EB708
u32 Session_801F2C10(u32 key);                                    // 0x801F2C10
void   Session_801F357C(void);                                        // 0x801F357C
void   Session_801F3BB8(void);                                        // 0x801F3BB8
BOOL   fn_801F5220(void);                                        // 0x801F5220
s32    Session_801F525C(void);                                        // 0x801F525C
u32    fn_8020A9A8(s32 handle);                                  // 0x8020A9A8
void   Session_8020B024(f32 v);                                       // 0x8020B024
void   Session_8020B078(f32 v);                                       // 0x8020B078
void   Fighter_Delete(u8* p, s32 del);                              // 0x8020E59C
u8*    fn_8020EA44(u8* p, s32 del);                              // 0x8020EA44
void   OwnedMonster_Delete(u8* p, s32 del);                              // 0x8020EB44
void   operator_delete(void* p);                                 // 0x801D426C

extern u8*  gBattle;                  // 0x805FBBB8
extern u8   gGame[];                  // 0x803B53A0
extern "C++" s32  gPartSlotState[];         // 0x803C52E0 (2 sides x 5 slots of 0x14 bytes' worth: last state per slot)
extern u8   gWorldState[];            // 0x803E6D00 (first word: pointer to the world tuning record)
extern const char lbl_80381868[];     // 0x80381868 (UI script log strings)
extern const char lbl_80382AB4[];     // 0x80382AB4 (log string)
extern u8   lbl_80355940[];           // 0x80355940 (4 chatter sound handles)
extern u8   lbl_80359038[];           // 0x80359038 (vtable)
extern u8   lbl_803C4298[];           // 0x803C4298 (+4: camera object with vtable)
extern u8   lbl_8040D500[];           // 0x8040D500 (shadow tuning curve)
extern u8   lbl_8047C640[];           // 0x8047C640 (camera)
extern u8   lbl_8047C7D8[];           // 0x8047C7D8 (input lock byte)
extern u8   lbl_805F9212;             // 0x805F9212 (copy filter value)
extern u32  lbl_805F9614;             // 0x805F9614
extern u8   gBattleScene[];           // 0x805FB014 (global object pointer)
extern u8*  lbl_805FB134;             // 0x805FB134 (experiment object)
extern u8   lbl_805FB50C;             // 0x805FB50C (GX shadow flags byte)
extern void* lbl_805FB538[];          // 0x805FB538 (frame buffer pointers)
extern u8   lbl_805FB89C[];           // 0x805FB89C (float result register)
extern u8*  lbl_805FB8D8;             // 0x805FB8D8 (animation slot table, 0x80 bytes per entry)
extern void* lbl_805FB964;            // 0x805FB964 (movie player)
extern s32  lbl_805FB970;             // 0x805FB970
extern s32  lbl_805FB974;             // 0x805FB974
extern "C++" View* gMainView;         // 0x805FB75C
}

// Animation slots are addressed by a 16-bit handle: low byte = table index (0xFF = invalid),
// high byte = generation (0 = invalid). Returns the 0x80-byte entry or NULL.
static inline u8* SlotFromHandle(u16 h) {
    u32 idx = h & 0xFF;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return lbl_805FB8D8 + (idx << 7);
    return NULL;
}

static const u32 kHashChatterC = 0x0FE1E172u;   // chatter sound C (no name known)

extern "C" {






// 0x800F4EB4
// During a battle (and outside the state that blocks it) asks the camera controller of the global
// object (+0x4D4, vtable slot 0x84) to play the camera animation a0.
void PlayCameraAnimation(u32 a0) {
    if (gBattle != NULL && *(u8*)(gGame + 0x24) == 0) {
        if (fn_8003F8D4() != 0 && *(s32*)(*(u8**)gBattleScene + 0x4F4) == 1) return;
        u8* g = *(u8**)gBattleScene;
        u8* cam = NULL;
        if (g != NULL) cam = *(u8**)(g + 0x4D4);
        if (cam != NULL) (*(VFnIdx*)(*(u8**)cam + 0x84))(cam, a0);
    }
}














}  // extern "C"
