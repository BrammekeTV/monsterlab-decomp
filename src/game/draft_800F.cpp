// Junction / exploration setup functions in 0x800Fxxxx.
#include "types.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* CharacterFind(s32 id);                              // 0x800E876C

u8*   ObjDbLookup(void* db, s32 id);
u8*   ObjRefDtor(u8* ref, s32 flags);

void  ScopedLockCtor(u8* l);
void  ScopedLockDtor(u8* l, s32 flags);

void* fn_800D59A4(u8* ref, s32 i);

extern void* gObjDb;                                      // 0x805FB180

}

// Object reference record (0x404 bytes) copied onto the stack from the object database.
struct ObjRefBuf { s32 w[0x101]; };

typedef s32 (*VFn1)(void* self, s32 a);

extern "C" {

// 0x800F058C
// For each of the junction's 3 occupants: arg1 set -> clear the 0x80 flag (enable via vtable +0x14
// under a scoped lock if flag 0x200000 is set, else set 0x800); arg1 clear -> disable via vtable +0x18
// under a scoped lock, then set 0x80.
void fn_800F058C(s32 arg0, s32 arg1) {
    if (gObjDb != NULL) {
        ObjRefBuf ref = *(ObjRefBuf*)ObjDbLookup(gObjDb, arg0);
        for (u8 i = 0; i < 3; i++) {
            s32 id = (s32)(intptr_t)fn_800D59A4((u8*)&ref, i);
            if (id == 0) continue;
            u8* c = (u8*)CharacterFind(id);
            if (arg1 != 0) {
                if (c != NULL) {
                    u8* def = *(u8**)(c + 4);
                    u32 flags = *(u32*)(def + 0x20);
                    if (flags & 0x200000) {
                        u8 lock[4];
                        ScopedLockCtor(lock);
                        (*(VFn1*)(*(u8**)c + 0x14))(c, 1);
                        ScopedLockDtor(lock, -1);
                    } else {
                        *(u32*)(def + 0x20) = flags | 0x800;
                    }
                    def = *(u8**)(c + 4);
                    *(u32*)(def + 0x20) &= 0xFFFFFF7F;
                }
            } else {
                if (c != NULL) {
                    u8 lock[4];
                    ScopedLockCtor(lock);
                    (*(VFn1*)(*(u8**)c + 0x18))(c, 0);
                    ScopedLockDtor(lock, -1);
                    u8* def = *(u8**)(c + 4);
                    *(u32*)(def + 0x20) |= 0x80;
                }
            }
        }
        ObjRefDtor((u8*)&ref, -1);
    }
}

}  // extern "C"
