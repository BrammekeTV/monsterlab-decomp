// UI system batch: menu list navigation, text colour runs, pad word builder, GX overlay setup,
// UI event dispatcher, hit tests between part lists.
#include "types.h"
#include "revolution.h"

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern "C" {

void*  ObjAlloc(u32 size);                                         // 0x801D4414

s32    Skeleton_FindBoneByHash(u8* p, s32 key);                                // 0x8018BDE0

void*  EntityHandle_Resolve(void* anim, s32 a);                             // 0x801B7198
void   fn_801B7484(u8* self, u8* a, u8* b, s32 idx, f32* d, f32* e);  // 0x801B7484

void*  World_FindEntityByHandle(s32 id);                                        // 0x801F4B6C
void*  EventPost(s32 id, void* sender);                            // 0x801F3918
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
u8*    AnimSetGetClip(void* set, s32 index);                       // 0x801AC164
s32    AnimSet_BindSubAnim(u8* p, u8* obj, u8* target);                    // 0x801AC51C
void   fn_801B1778(void* p, s32 a);                                // 0x801B1778
void   Entity_PlayLoopingSound(u8* obj, void* a1, s32 a2, s32 a3);             // 0x801B6878
void   Entity_StopLoopingSound(u8* p);                                         // 0x801B69F8

// 0x801B5420
// Tries to start a path/probe effect for object a: the object's vfunc 0x10 yields a lookup source;
// Skeleton_FindBoneByHash(src, c) must be >= 0. Allocates a 0x2C-byte record (flag byte +0x1C = f), then
// fn_801B7484 fills it in. Returns 1 when started, 0 otherwise.
s32 fn_801B5420(u8* a, u8* b, s32 c, f32* d, f32* e, s32 f) {
    typedef u8* (*SrcFn)(u8*);
    SrcFn src = *(SrcFn*)(*(u8**)a + 0x10);
    if (src(a) == NULL) {
        return 0;
    }
    if (Skeleton_FindBoneByHash(src(a), c) < 0) {
        return 0;
    }
    u8* rec = (u8*)ObjAlloc(0x2C);
    if (rec == NULL) {
        return 0;
    }
    *(u8*)(rec + 0x1C) = (u8)f;
    fn_801B7484(rec, a, b, Skeleton_FindBoneByHash(src(a), c), d, e);
    return 1;
}

// 0x801B5D94
// UI object event dispatcher: obj (+4 body: +0..8 position, +0xC..0x18 orientation, +0x20 flags,
// +0x24 f32, +0x28 value, +0x39 byte; +0x8C child ctl, +0x9C owner, +0xB0 child list with next
// at +8 and the child object at +4), ev (+0 u32, type = bits 20..26 i.e. (ev0 >> 20) & 0x7F).
// Types: 0x62 set value, 0x63/0x7A vfunc 0x18, 0x6B/0x6C send event, 0x71 Entity_StopLoopingSound, 0x72
// Entity_PlayLoopingSound, 0x73 vfunc 0xA4, 0x75/0x76 set transform, 0x77 spawn, 0x78 set flag 0x200,
// 0x79 vfunc 0x30, 0x7B activate/deactivate, 0x7D play clip.
void Entity_HandleEvent(u8* obj, u8* ev) {
    u32 type = (*(u32*)ev >> 20) & 0x7F;
    switch (type) {
    case 0x78: {
        u8* body = *(u8**)(obj + 4);
        u32 fl = *(u32*)(body + 0x20);
        if (fl & 0x100) {
            *(u32*)(body + 0x20) = fl | 0x200;
        }
        break;
    }
    case 0x6B: {
        u32 id = *(u32*)(ev + 8);
        void* found = EntityHandle_Resolve(&id, 1);
        EventSend(gEventMgr, obj, found, *(u32*)(ev + 4), *(s32*)(ev + 0xC), *(s32*)(ev + 0x10), 1, 1);
        break;
    }
    case 0x6C:
        EventSend(gEventMgr, obj, obj, *(u32*)(ev + 4), 0, 0, 1, 0);
        break;
    case 0x75:
    case 0x76: {
        f32 x = *(f32*)(ev + 4);
        f32 y = *(f32*)(ev + 8);
        f32 z = *(f32*)(ev + 0xC);
        u8* body = *(u8**)(obj + 4);
        *(f32*)(body + 0) = x;
        *(f32*)(body + 4) = y;
        *(f32*)(body + 8) = z;
        f32 q3 = *(f32*)(ev + 0x1C);
        f32 q2 = *(f32*)(ev + 0x18);
        f32 q1 = *(f32*)(ev + 0x14);
        f32 q0 = *(f32*)(ev + 0x10);
        body = *(u8**)(obj + 4);
        *(f32*)(body + 0xC) = q0;
        *(f32*)(body + 0x10) = q1;
        *(f32*)(body + 0x14) = q2;
        *(f32*)(body + 0x18) = q3;
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
        break;
    }
    case 0x7D: {
        u8* set = *(u8**)(*(u8**)(obj + 0x9C) + 0x48);
        if (set != NULL) {
            typedef u8* (*GetFn)(u8*);
            u8* who = (*(GetFn*)(*(u8**)obj + 0x10))(obj);
            u8* clip = AnimSetGetClip(set, *(s32*)(ev + 4));
            AnimSet_BindSubAnim(clip, who, obj);
            *(u8*)(*(u8**)(obj + 4) + 0x39) = (u8)*(u32*)(ev + 4);
        }
        break;
    }
    case 0x77: {
        f32 pos[3];
        pos[0] = *(f32*)(ev + 4);
        pos[1] = *(f32*)(ev + 8);
        pos[2] = *(f32*)(ev + 0xC);
        void* found = NULL;
        if (*(u32*)(ev + 0x20) & 0x80000) {
            u32 id = *(u32*)(ev + 0x20);
            found = EntityHandle_Resolve(&id, 1);
        }
        if (found == NULL) {
            found = World_FindEntityByHandle(*(s32*)(ev + 0x24));
        }
        u8* body = *(u8**)(obj + 4);
        if (*(u32*)(body + 0x20) & 0x4000000) {
            *(f32*)(body + 0x24) = *(f32*)(ev + 0x1C);
        }
        typedef void (*SpawnFn)(u8*, void*, u32, u32, f32*, f32);
        (*(SpawnFn*)(*(u8**)obj + 0x50))(obj, found, *(u32*)(ev + 0x10), *(u32*)(ev + 0x14), pos,
                                          *(f32*)(ev + 0x18));
        break;
    }
    case 0x79: {
        typedef void (*Fn30)(u8*, s32, s32);
        (*(Fn30*)(*(u8**)obj + 0x30))(obj, 0, *(u32*)(ev + 4) != 0);
        break;
    }
    case 0x7B: {
        typedef u8* (*GetCtl)(u8*);
        typedef void (*CtlFn)(u8*, u8*, u8*, u8*);
        typedef void (*SetFn)(u8*, s32);
        if (obj != NULL) {
            u8* body = *(u8**)(obj + 4);
            if (*(u32*)(body + 0x20) & 0x8000) {
                u8* ctl = (*(GetCtl*)(*(u8**)obj + 0xC))(obj);
                body = *(u8**)(obj + 4);
                *(u32*)(body + 0x20) &= ~0x8000u;
                if (ctl != NULL) {
                    (*(CtlFn*)(*(u8**)ctl + 0x14))(ctl, body, obj + 8, body + 0xC);
                }
            }
            u8* c = *(u8**)(obj + 0x8C);
            if (c != NULL && (*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x4000)) {
                fn_801B1778(c, 0);
            }
            for (u8* ch = *(u8**)(obj + 0xB0); ch != NULL; ch = *(u8**)(ch + 8)) {
                u8* co = *(u8**)(ch + 4);
                if (co != NULL) {
                    u8* cc = *(u8**)(co + 0x8C);
                    if (cc != NULL && (*(u32*)(*(u8**)(co + 4) + 0x20) & 0x4000)) {
                        fn_801B1778(cc, 0);
                    }
                }
            }
        }
        if (*(u32*)(ev + 4) != 0) {
            (*(SetFn*)(*(u8**)obj + 0x14))(obj, 1);
        } else {
            (*(SetFn*)(*(u8**)obj + 0x14))(obj, 0);
        }
        if (obj != NULL) {
            u8* body = *(u8**)(obj + 4);
            if (*(u32*)(body + 0x20) & 0x8000) {
                u8* ctl = (*(GetCtl*)(*(u8**)obj + 0xC))(obj);
                body = *(u8**)(obj + 4);
                *(u32*)(body + 0x20) &= ~0x8000u;
                if (ctl != NULL) {
                    (*(CtlFn*)(*(u8**)ctl + 0x14))(ctl, body, obj + 8, body + 0xC);
                }
            }
            u8* c = *(u8**)(obj + 0x8C);
            if (c != NULL && (*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x4000)) {
                fn_801B1778(c, 0);
            }
            for (u8* ch = *(u8**)(obj + 0xB0); ch != NULL; ch = *(u8**)(ch + 8)) {
                u8* co = *(u8**)(ch + 4);
                if (co != NULL) {
                    u8* cc = *(u8**)(co + 0x8C);
                    if (cc != NULL && (*(u32*)(*(u8**)(co + 4) + 0x20) & 0x4000)) {
                        fn_801B1778(cc, 0);
                    }
                }
            }
        }
        break;
    }
    case 0x63:
    case 0x7A: {
        typedef void (*Fn18)(u8*, u32);
        (*(Fn18*)(*(u8**)obj + 0x18))(obj, *(u32*)(ev + 4));
        break;
    }
    case 0x73: {
        typedef void (*FnA4)(u8*, u32, u32);
        (*(FnA4*)(*(u8**)obj + 0xA4))(obj, *(u32*)(ev + 8), *(u32*)(ev + 0xC));
        break;
    }
    case 0x72:
        Entity_PlayLoopingSound(obj, *(void**)(ev + 8), 0, 0);
        break;
    case 0x71:
        Entity_StopLoopingSound(obj);
        break;
    case 0x62: {
        u8* body = *(u8**)(obj + 4);
        u32 val = *(u32*)(ev + 4);
        if (!(*(u32*)(body + 0x20) & 0x4000000)) {
            u8* p = (u8*)EventPost(0x62, obj);
            if (p != NULL) {
                *(u32*)(p + 4) = val;
            }
        }
        body = *(u8**)(obj + 4);
        if (body != NULL) {
            *(u32*)(body + 0x28) = val;
        }
        break;
    }
    default:
        break;
    }
}

}  // extern "C"
