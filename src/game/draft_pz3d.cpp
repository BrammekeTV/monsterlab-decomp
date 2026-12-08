// Misc functions batch pz3d: weighted random pick, home-menu loop, grid layout, anim clip start,
// sound volume scale, sir load request, screen-set candidate callback, movie shutdown, ...
#include <math.h>
#include <stdint.h>

#include "types.h"
#include "engine/math.h"
#include "system/sys.h"

// Defined in C++ files (no extern "C" there).
void VideoGX_Init(void);                 // 0x8015D530
void VideoGX_Release(void);                 // 0x8015DDEC

extern "C" {

void*  EventPost(s32 id, void* sender);                           // 0x801F3918

u8*    Rend_AllocDLBytes(s32 n);                                        // 0x80044634
void   fn_800446BC(void* cam, s32 v);                             // 0x800446BC
void   GX_DisableCopyFilter(void);                                         // 0x8010AB3C
void   fn_80121434(u8* v, f32 a, f32 b);                          // 0x80121434
void   fn_8012145C(u8* v, f32 x, f32 y, f32 z);                   // 0x8012145C

void    fn_80151644(s32 a, s32 b, u8* quad);                       // 0x80151644
void    fn_80152620(s32 a, s32 b, u8* quad);                       // 0x80152620
void   fn_8015D578(void);                                         // 0x8015D578
void   VideoGX_PresentFrame(void);                                         // 0x8015D5A4
void   fn_8017493C(void* p);                                      // 0x8017493C
void   fn_80174A24(u8* p, u32 color);                             // 0x80174A24
void   fn_80174A70(u8* p, f32 x, f32 y, f32 z);                   // 0x80174A70
void*  AnimActor_PlaySlotClip(u8* b, u8* entry, s32 a, f32 x, f32 y, s32 c, s32 d);  // 0x8018B78C

u8* AnimActor_FindSlotByKey(u8* base, u32 key);                                        // 0x8018C48C

void   fn_8018C4D8(u8* p);                                        // 0x8018C4D8

u8*    PositionDetector_Construct(u8* p, s32 a);                                 // 0x801B35C8
void   fn_801BB338(u8* p, u32 color);                             // 0x801BB338
void fn_801CA7B0(u32 mode);                                     // 0x801CA7B0

void   PlayTimeStopwatch_Toggle(s32 a);                                        // 0x801F0668
void   fn_801F5E44(void);                                         // 0x801F5E44
void   fn_801F5E48(void* a, s32 b);                               // 0x801F5E48
void   fn_801F5E4C(void* a, s32 b);                               // 0x801F5E4C
void   HomeMenu_Setup2D(void);                                         // 0x801FB10C
void   HomeMenu_PollPads(void);                                         // 0x801FB3F8
void   Audio_ResumeFromHomeMenu(void);                                         // 0x80203184
s32    fn_802C8C04(void);                                         // 0x802C8C04
s32    fn_802C8C38(u8* p);                                        // 0x802C8C38
s32    fn_802C8C88(void);                                         // 0x802C8C88
s32    fn_802C8DF4(void);                                         // 0x802C8DF4
s32    fn_802C8E04(void);                                         // 0x802C8E04

extern u8   lbl_80386190[];     // 0x80386190 (vtable)
extern u8   gCamera[];     // 0x8047C640 (camera)
extern u8   lbl_804DD180[];     // 0x804DD180
extern u8   gMovieLock[];     // 0x804FB5E0
extern u8   gHomeMenuPadRecords[];     // 0x804FB8A0

extern f32  lbl_805F9820;       // 0x805F9820 (countdown float)

extern s32  lbl_805F98A8;       // 0x805F98A8
extern void* lbl_805FB964;      // 0x805FB964 movie player
extern void* gMovieCurrentTarget;      // 0x805FB968 (current target)
extern u32  lbl_805FB96C;       // 0x805FB96C
extern s32  lbl_805FB970;       // 0x805FB970 (movie player active flag)
extern s32  lbl_805FB974;       // 0x805FB974
extern s32  lbl_805FB978;       // 0x805FB978
extern s32  lbl_805FB97C;       // 0x805FB97C
extern s32  lbl_805FB994;       // 0x805FB994
extern s32  gLockDepth;       // 0x805FB9D8
extern s32  lbl_805FB9EC;       // 0x805FB9EC

extern s32  lbl_805FBB64;       // 0x805FBB64
extern s32  lbl_805FBB68;       // 0x805FBB68
extern s32  lbl_805FBB6C;       // 0x805FBB6C
extern void (*gHomeMenuQuitCallback)(void);   // 0x805FBA20 (callback run when the home menu asks to quit)
}

extern "C" {

// 0x801F70AC
// Constructor: base init (PositionDetector_Construct), vtable, direction (0,-1,0) normalised at +0x90, zero +0x9C/+0xA0/+0xA4.
u8* TiltDetector_Construct(u8* p, s32 a) {
    PositionDetector_Construct(p, a);
    *(void**)p = (void*)lbl_80386190;
    f32 x = 0.0f, y = -1.0f, z = 0.0f;
    f32 len2 = y * y + x * x + z * z;
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        nx = x * inv;
        ny = y * inv;
        nz = z * inv;
    }
    *(f32*)(p + 0x90) = nx;
    *(f32*)(p + 0x94) = ny;
    *(f32*)(p + 0x98) = nz;
    *(s32*)(p + 0x9c) = 0;
    *(f32*)(p + 0xa0) = 0.0f;
    *(u8*)(p + 0xa4)  = 0;
    return p;
}

// 0x801FB624
// Home-menu loop: runs the frame steps until the menu closes (exit request or a choice), then
// reports the choice through gSysEventCallback (1 -> event 2, 2 -> event 1) or gHomeMenuQuitCallback + Audio_ResumeFromHomeMenu.
void HomeMenu_RunLoop(void) {
    PlayTimeStopwatch_Toggle(1);
    VideoGX_Init();
    fn_802C8C04();
    s32 choice;
    s32 exitMode;
    do {
        HomeMenu_PollPads();
        choice = fn_802C8C38(gHomeMenuPadRecords);
        fn_802C8E04();
        fn_8015D578();
        HomeMenu_Setup2D();
        fn_802C8C88();
        VideoGX_PresentFrame();
        exitMode = (s32)SysGetExitMode();
        if (exitMode != 0 || lbl_805F98A8 == 0) fn_802C8DF4();
    } while (choice == -1 && exitMode == 0 && lbl_805F98A8 != 0);
    lbl_805F98A8 = 1;
    VideoGX_Release();
    if (exitMode == 0) {
        if (choice == 1) {
            if (gSysEventCallback) gSysEventCallback(2);
        } else if (choice == 2) {
            if (gSysEventCallback) gSysEventCallback(1);
        } else {
            if (gHomeMenuQuitCallback) gHomeMenuQuitCallback();
            Audio_ResumeFromHomeMenu();
        }
    }
    PlayTimeStopwatch_Toggle(0);
}

// 0x801C5B0C
// Draws the 4-vertex quad of a node (stride 0x18 per vertex at +8: u, v, color, x, y, z). The flag at
// +4 bit 0 enables it; the textured path (byte at +6 of node->+0x6C) builds 0x18-byte vertices, the
// plain path 0x10-byte ones.
void fn_801C5B0C(u8* node) {
    if ((*(u32*)(node + 4) & 1) == 0) return;
    u8* def = *(u8**)node;
    fn_801CA7B0(*(u32*)(def + 0x74));
    GX_DisableCopyFilter();
    def = *(u8**)node;
    u8* tex = *(u8**)(def + 0x6c);
    s32 camArg = *(s32*)(def + 0x70);
    if (*(u8*)(tex + 6) != 0) {
        fn_800446BC(gCamera, camArg);
        u8* quad = Rend_AllocDLBytes(0x60);
        u8* v = quad;
        for (u32 i = 0; i < 4; i++) {
            fn_80121434(v, *(f32*)(node + 0x8), *(f32*)(node + 0xc));
            fn_801BB338(v, *(u32*)(node + 0x10));
            fn_8012145C(v, *(f32*)(node + 0x14), *(f32*)(node + 0x18), *(f32*)(node + 0x1c));
            node += 0x18;
            v += 0x18;
        }
        fn_80151644(0x98, 4, quad);
    } else {
        fn_800446BC(gCamera, 0);
        u8* quad = Rend_AllocDLBytes(0x40);
        u8* v = quad;
        for (u32 i = 0; i < 4; i++) {
            fn_80174A24(v, *(u32*)(node + 0x10));
            fn_80174A70(v, *(f32*)(node + 0x14), *(f32*)(node + 0x18), *(f32*)(node + 0x1c));
            node += 0x18;
            v += 0x10;
        }
        fn_80152620(0x98, 4, quad);
    }
}

// 0x801B82A8
// Sets the target's position (a4->+4 transform at +0/+4/+8) from the anim state: while the timer at
// +0x70 is still running (or +0x30 is set) it counts down by 4*+0x24 and offsets +0..+8 by the +0x18..
// vector scaled by sin(1.5708 * timer * +0x28); otherwise it uses the vector at +0xC. Sets the
// 0x10008000/0x4000 flag bits in the target (+0x20) and returns 3 (done) or the value at +0x2C.
s32 fn_801B82A8(u8* p, u8* a4) {
    s32 done = 0;
    f32 v0 = 0.0f, v1 = 0.0f, v2 = 0.0f;
    if (*(s32*)(p + 0x30) != 0 || !(*(f32*)(p + 0x70) >= *(f32*)(p + 0x24))) {
        f32 step = 4.0f * *(f32*)(p + 0x24);
        f32 t = *(f32*)(p + 0x70);
        if (t > step) *(f32*)(p + 0x70) = t - step;
        f32 s = sinf(1.5707964f * (*(f32*)(p + 0x70) * *(f32*)(p + 0x28)));
        f32 dx = *(f32*)(p + 0x18) * s;
        f32 dy = *(f32*)(p + 0x1c) * s;
        f32 dz = *(f32*)(p + 0x20) * s;
        v0 = *(f32*)(p + 0x0) + dx;
        v1 = *(f32*)(p + 0x4) + dy;
        v2 = *(f32*)(p + 0x8) + dz;
    } else {
        v0 = *(f32*)(p + 0xc);
        v1 = *(f32*)(p + 0x10);
        v2 = *(f32*)(p + 0x14);
        done = 1;
    }
    u8* t = *(u8**)(a4 + 4);
    *(f32*)(t + 0) = v0;
    *(f32*)(t + 4) = v1;
    *(f32*)(t + 8) = v2;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    if (done != 0) return 3;
    return *(s32*)(p + 0x2c);
}

typedef void (*DtorFn)(void* obj, s32 del);
typedef void (*StopFn)(void* obj);

// 0x801F31A8
// Movie shutdown: if the movie flag (lbl_805FB970) is set, clears the three pending bytes per 0x1E0
// record of lbl_804DD180 (decrementing the counter at +0x3C0 and flooring it at 0), resets the
// movie state globals. Then, if a movie player exists, stops it and deletes it unless a lock is held.
void Movie_Shutdown(void) {
    if (lbl_805FB970 != 0) {
        fn_801F5E4C(lbl_804DD180 + 0x3c4, 0);
        u8* rec = lbl_804DD180;
        for (s32 i = 0; i < 2; i++) {
            if (*(u8*)(rec + 0x94) != 0) {
                *(u8*)(rec + 0x94) = 0;
                s32 c = *(s32*)(lbl_804DD180 + 0x3c0) - 1;
                *(s32*)(lbl_804DD180 + 0x3c0) = c;
                if (c < 0) *(s32*)(lbl_804DD180 + 0x3c0) = 0;
            }
            if (*(u8*)(rec + 0x134) != 0) {
                *(u8*)(rec + 0x134) = 0;
                s32 c = *(s32*)(lbl_804DD180 + 0x3c0) - 1;
                *(s32*)(lbl_804DD180 + 0x3c0) = c;
                if (c < 0) *(s32*)(lbl_804DD180 + 0x3c0) = 0;
            }
            if (*(u8*)(rec + 0x1d4) != 0) {
                *(u8*)(rec + 0x1d4) = 0;
                s32 c = *(s32*)(lbl_804DD180 + 0x3c0) - 1;
                *(s32*)(lbl_804DD180 + 0x3c0) = c;
                if (c < 0) *(s32*)(lbl_804DD180 + 0x3c0) = 0;
            }
            rec += 0x1e0;
        }
        fn_801F5E48(lbl_804DD180 + 0x3c4, 0);
        fn_801F5E44();
        if (lbl_805FB970 != 0) {
            if (gLockDepth == 0) fn_801F5E4C(gMovieLock, 6);
            s32 locked = gLockDepth;
            gMovieCurrentTarget = NULL;
            if (locked == 0) fn_801F5E48(gMovieLock, 6);
        }
        fn_801F5E44();
        lbl_805FB974 = 0;
        lbl_805FB970 = 0;
        lbl_805FB978 = 0;
        lbl_805FB97C = 0;
        lbl_805FB96C = 0;
        lbl_805F9820 = -1.0f;
        lbl_805FB994 = 0;
    }
    void* mv = lbl_805FB964;
    if (mv != NULL) {
        lbl_805FBB6C = 0;
        if (lbl_805FBB64 == 0 && lbl_805FBB68 == 0) {
            (*(StopFn*)(*(u8**)mv + 0x14))(mv);
            mv = lbl_805FB964;
            if (mv != NULL) (*(DtorFn*)(*(u8**)mv + 0x8))(mv, 1);
            lbl_805FB964 = NULL;
            lbl_805FB9EC = 0;
        } else {
            lbl_805FB9EC = 1;
        }
    }
}

// 0x801AC944
// Starts (clip != NULL) or clears an anim clip slot: looks up the clip's track table entry for the
// obj's key (u16 at obj->+4->+0x32) and index clip+0x38, starts it with AnimActor_PlaySlotClip on b and stores
// the clip's +0 as the started object's +0x1C; or (clip == NULL) frees b's entry via AnimActor_FindSlotByKey.
// Posts event 0x7C (unless obj->+4->+0x20 bit 0x04000000 is set) carrying the clip id (+0x3C, or -1) and a.
// Returns 1 if a clip was started.
s32 UpperBodyAnims_SetClip(u8* clip, s32 a, u8* b, s32 c, u8* obj) {
    s32 started = 0;
    if (clip != NULL) {
        u16 key = *(u16*)(*(u8**)(obj + 4) + 0x32);
        u8* tbl = *(u8**)(clip + 0x34);
        u8* ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent == NULL) key = 0;
        s32 idx = *(s32*)(clip + 0x38);
        ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent != NULL && idx < *(s32*)(tbl + 0x1c) && idx >= 0) ent = *(u8**)(ent + idx * 4);
        else ent = NULL;
        if (ent != NULL) {
            u8* r = (u8*)AnimActor_PlaySlotClip(b, ent, *(s32*)(clip + 0xc), *(f32*)(clip + 0x1c), *(f32*)(clip + 0x20), a, c);
            if (r != NULL) {
                started = 1;
                *(f32*)(r + 0x1c) = *(f32*)clip;
            }
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = *(s32*)(clip + 0x3c);
                *(s32*)(ev + 8) = a;
            }
        }
    } else {
        u8* e = AnimActor_FindSlotByKey(b, (u32)a);  // r4 is still this function's own a
        if (e != NULL) {
            void* payload = *(void**)(e + 4);
            if (payload != NULL) fn_8017493C(payload);
            *(void**)(e + 4) = NULL;
            *(s32*)(e + 0) = -1;
            fn_8018C4D8(e);
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = -1;
                *(s32*)(ev + 8) = a;
            }
        }
    }
    return started;
}

}  // extern "C"
