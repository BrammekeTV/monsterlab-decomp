// Mixed small functions: monster limb damage, texture lookup, name entry, event manager timers,
// rocket spawn, UI slot cleanup (0x8004DE74 - 0x801ED314).
#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*FreeFn)(void* p, void* heap);

extern "C++" void*        SpawnHelperAttached(void* a, void* owner, void* b);   // 0x8000C508 (C++ linkage, game_spawn.cpp)

extern "C++" void*        gScreenSets;     // 0x805FB654

extern "C" {

void*  IdPoolNext(void* pool);                                                                  // 0x801E6EB0

void*  ScreenSetFindWidget(void* set, u32 hash);                                                // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                                           // 0x8018D1E4
void   SirFinishLoad(void* loader, void** handle);                                              // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);                 // 0x801E6138
u32    StringHash(const char* s);                                                               // 0x801EB704
int    SysSprintf(char* buf, const char* fmt, ...);

BOOL   fn_8013E464(void);                                                                       // 0x8013E464
void   TextureOwner_ReleaseSlot(u8* mgr, u8* tex);                                                           // 0x8016964C
u8*    TextureCache_FindByName(const char* name);                                                           // 0x8016A08C (texture cache lookup)
void fn_8016A2B8(u8* p);                                                                       // 0x8016A2B8
s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2);                                                // 0x8016B5E0
u8*    fn_8016B724(u8* obj, s32 a, const char* name);                                           // 0x8016B724
void   fn_8017493C(void* p);                                                                    // 0x8017493C
void   AnimActor_InitSlots(void* p);                                                                    // 0x8018A5F4

BOOL   ScreenSet_HasScreen(void* set, void* w);                                                         // 0x80198C34
char*  fn_801D8ADC(char* s);                                                                    // 0x801D8ADC
s32    fn_801E5F48(u8* pool, const char* name, u32 hash);                                       // 0x801E5F48

extern u8          gSirLoader[];                // 0x8048A8F0
extern u8          gWorldState[];            // 0x803E6D00

extern f32         lbl_80345FC0[];           // 0x80345FC0 (3 floats)
extern u8          gTextureSlots[];           // 0x803C75C8 (0x7D0 records of 0x40 bytes)

extern "C" MEMAllocator gSysAllocator;            // 0x803F2870
extern const char  gStrSharedTexture[];           // 0x8036C8DC (name for the ".sir" format)

extern const char  gSirNameFormat[];           // 0x805F8EB8 (".sir" file name format)
extern const char  gIdNameFormat[];           // 0x805F8EDC (id-name buffer format)

extern s32         lbl_805FB038;             // 0x805FB038 (number of combat part zones)
extern u8*         gTextureLoadBuffer;             // 0x805FB220 (texture load buffer)
extern u8*         lbl_805FB224;             // 0x805FB224
extern u8          lbl_805FB228;             // 0x805FB228
extern s32         lbl_805FB22C;             // 0x805FB22C
extern s32         gNextTextureSlot;             // 0x805FB230
extern s32         gTextureSlotsInUse;             // 0x805FB234
extern u8*         gNameEntryState;             // 0x805FB2B8 name entry state (0x18 bytes)

extern u8*         gTextureCache;             // 0x805FB5A8 (texture manager)
extern u8*         gSgMem;             // 0x805FB608 (heap-like object, free function at +4)

extern "C" u8* PortModIcon(const char* name);   // PC port

// 0x80109330
// Looks up a shared texture by name: returns the cached one (bumping its refcount at +0x24) or,
// on a miss, loads "<shared>.sir" into the shared buffer (initialising the 0x7D0-entry id table and
// buffer on first use) and registers the new texture with the texture manager.
void* TextureLoadShared(const char* name) {
    char path1[0x80];
    char path2[0x80];
    u8   obj[12];
    void* handle;

    u32 hash = StringHash(name);
    SysSprintf(path1, gSirNameFormat, gStrSharedTexture);
    s32 id = fn_801E5F48(gSirLoader, path1, hash);
    char* shortName = fn_801D8ADC((char*)name);
    u8* tex = TextureCache_FindByName(shortName);
    if (tex != NULL) {
        *(s32*)(tex + 0x24) = *(s32*)(tex + 0x24) + 1;
        return tex;
    }
    // PC port: a name shared_texture.sir does not have (a mod's part has no picture on the disc) is not loaded:
    // SirLoad would find no entry and crash. NULL makes the callers ask for their placeholder picture.
    if (id == 0) return PortModIcon(shortName);   // but a mod can bring the picture (port_modicon.cpp)
    if (gTextureLoadBuffer == NULL) {
        gNextTextureSlot = 1;
        u8* rec = gTextureSlots;
        lbl_805FB22C = 1;
        gTextureSlotsInUse = 0;
        lbl_805FB228 = 0;
        for (s32 i = 0; i < 0x7D0; i++) {
            *(void**)rec = IdPoolNext(gSirLoader);
            *(s32*)(rec + 0x4) = 0;
            *(s32*)(rec + 0x38) = 0;
            SysSprintf((char*)(rec + 8), gIdNameFormat);
            *(s32*)(rec + 0x3C) = 0;
            rec += 0x40;
        }
        if (gTextureLoadBuffer == NULL) {
            u8* buf = (u8*)MEMAllocFromAllocator(&gSysAllocator, 0xC0000);
            lbl_805FB224 = buf;
            gTextureLoadBuffer = buf;
        }
    }
    u8* dst = gTextureLoadBuffer;
    SysSprintf(path2, gSirNameFormat, gStrSharedTexture);
    void* loaded = SirLoad(gSirLoader, path2, dst, 0xC0000, (s32)hash);
    BOOL ok;
    if (loaded == (void*)-1) {
        ok = FALSE;
    } else {
        handle = loaded;
        SirFinishLoad(gSirLoader, &handle);
        ok = TRUE;
    }
    if (ok) {
        CheckWiiFileVersion(obj, gTextureLoadBuffer, id);
        tex = fn_8016B724(obj, 0, shortName);
        if (tex != NULL) TextureOwner_ReleaseSlot(gTextureCache, tex);
    }
    return tex;
}

// 0x80142358
// True when the HUD has the widget 0x28DCC9E9 but the other widget (0x1B6732BB) does not report
// a state, no combat part zones remain and fn_8013E464 is false.
BOOL fn_80142358(void) {
    BOOL result = FALSE;
    BOOL a = FALSE;
    BOOL b = FALSE;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* wa = ScreenSetFindWidget(set, 0x1B6732BBu);
        void* wb = ScreenSetFindWidget(set, 0x28DCC9E9u);
        if (wa != NULL) a = ScreenSet_HasScreen(set, wa);
        if (wb != NULL) b = TRUE;
    }
    if (lbl_805FB038 <= 0 && !a && b && !fn_8013E464()) result = TRUE;
    return result;
}

// 0x801425DC
// Timer: keeps the stored timestamp (u64 at +0) from running up to 60000000 ticks ahead of the
// current time, then returns the elapsed time since it in milliseconds.
u64 fn_801425DC(u8* timer) {
    // The timer's time is stored the way the PowerPC wrote it: high word at +0, low word at +4
    // (TimerReset, fn_80142500); a native u64 here would read the words swapped.
    OSTime now = OSGetTime();
    OSTime last = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    if ((u64)(last - now) < 60000000ull) {
        *(u32*)(timer + 4) = (u32)now;
        *(u32*)(timer + 0) = (u32)((u64)now >> 32);
    }
    OSTime stored = ((u64)*(u32*)(timer + 0) << 32) | *(u32*)(timer + 4);
    OSTime elapsed = now - stored;
    return (u64)(((s64)elapsed * 8) / (s64)(OSGetBusClock() / 4 / 125000));
}

// Releases a pooled UI slot object: drops the refcount of its resource at +0x14 (calling
// fn_8016A2B8 when it reaches 0), clears the slot and frees it through the heap object.
static void FreeUiSlot(u8* obj) {
    u8* res = *(u8**)(obj + 0x14);
    if (res != NULL) {
        s32 rc = *(s32*)(res + 0x10) - 1;
        *(s32*)(res + 0x10) = rc;
        if (rc == 0) fn_8016A2B8(res);
        *(void**)(obj + 0x14) = NULL;
    }
    *(s32*)obj = 0;
    (*(FreeFn*)(gSgMem + 4))(obj, gSgMem);
}

// 0x8018A78C
// Destructor: frees the three 0x24-byte slots (each with an owned object at +0x1C) and the
// three extra slot objects at +0x74/+0x78/+0x7C, then runs the base destructor part.
void AnimActor_Destroy(u8* arg0) {
    u8* e = arg0;
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(e + 0x8) != 0) {
            fn_8017493C(*(void**)(e + 0x8));
            *(void**)(e + 0x8) = NULL;
            FreeUiSlot(*(u8**)(e + 0x1C));
            *(void**)(e + 0x1C) = NULL;
        }
        e += 0x24;
    }
    for (s32 off = 0x74; off <= 0x7C; off += 4) {
        u8* slot = *(u8**)(arg0 + off);
        if (slot != NULL) {
            FreeUiSlot(slot);
            *(void**)(arg0 + off) = NULL;
        }
    }
    AnimActor_InitSlots(arg0);
}

// 0x80120B48
// Name entry: appends the character (or, for NUL, deletes the last one) in the name buffer
// (max 0xF characters; a full buffer overwrites the last one). Ignored while locked (+0x14)
// and for a leading space.
void EnterName_AddLetter(const char* a0) {
    u8* st = gNameEntryState;
    if (*(u8*)(st + 0x14) != 0) return;
    s32 n = *(s32*)(st + 0x10);
    if (n == 0 && *a0 == 0x20) return;
    if (st == NULL) return;
    u8 raw = (u8)*a0;
    if ((s8)raw != 0) {
        if (n < 0xF) {
            s32 cur = *(s32*)(st + 0x10);
            gNameEntryState[cur] = raw;
            *(s32*)(st + 0x10) = cur + 1;
            gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
            return;
        }
        st[n - 1] = raw;
        return;
    }
    if (n > 0) {
        *(s32*)(st + 0x10) = *(s32*)(st + 0x10) - 1;
        gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
    }
}

// 0x80120C24
// Name entry: adds a space unless the entry is locked.
void EnterName_AddSpace(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0x20;
        EnterName_AddLetter(&c);
    }
}

// 0x80120BE8
// Name entry: deletes the last character unless the entry is locked.
void EnterName_DelLetter(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0;
        EnterName_AddLetter(&c);
    }
}

// 0x800F88AC
// Fires a rocket at an entity: aims from the default muzzle point (or from just above the
// target when its flag bit is set) to the target's position, spawns the helper and stores the
// direction vector at +0x1AC of the spawned object.
void FireRocketAtEntity(void* a0) {
    if (a0 == NULL) return;
    u8* world = *(u8**)gWorldState;
    void* owner = *(void**)(world + 0x78);
    if (owner == NULL) return;
    u8* ent = (u8*)a0;
    u8* pos = *(u8**)(ent + 0x4);
    f32 target[3];
    f32 origin[3];
    target[0] = *(f32*)(pos + 0x0);
    target[1] = *(f32*)(pos + 0x4);
    target[2] = *(f32*)(pos + 0x8);
    origin[0] = lbl_80345FC0[0];
    origin[1] = lbl_80345FC0[1];
    origin[2] = lbl_80345FC0[2];
    if ((*(u32*)(*(u8**)(ent + 0x4) + 0x1C) >> 13) & 1) {
        origin[0] = target[0];
        origin[1] = target[1];
        origin[2] = (f32)(10.0 + (f64)target[2]);
    }
    f32 args[9];   // origin, direction, direction (passed to the spawn call as a block)
    f32 dx = target[0] - origin[0];
    f32 dy = target[1] - origin[1];
    f32 dz = target[2] - origin[2];
    args[3] = dx;
    args[4] = dy;
    args[5] = dz;
    args[6] = dx;
    args[7] = dy;
    args[8] = dz;
    args[0] = origin[0];
    args[1] = origin[1];
    args[2] = origin[2];
    u8* spawned = (u8*)SpawnHelperAttached(args, owner, target);
    if (spawned != NULL) {
        *(f32*)(spawned + 0x1AC) = args[6];
        *(f32*)(spawned + 0x1B0) = args[7];
        *(f32*)(spawned + 0x1B4) = args[8];
    }
}

}  // extern "C"
