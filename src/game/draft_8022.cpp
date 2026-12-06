// Menu slot binding, CRC32, MT seeding and notice queue helpers in 0x8022xxxx.
#include "types.h"
#include "game/part.h"

extern "C" {

u32   StrLength(const char* s);
u16   fn_8021F448(void* p);                                     // 0x8021F448: u16 count at (*(p+4))+0xA
void fn_8021F8D8(u8* arg0);                              // 0x8021F8D8
void  fn_8021FB28(void);                                        // 0x8021FB28: returns 0
void  fn_8021FF94(void* p, void* v);                            // 0x8021FF94: stores v at +0x14
void  fn_8021FF9C(void* p, void* v);                            // 0x8021FF9C: stores v at +0x18

void* fn_802209CC(void* dst, s32 val, u32 n);                   // 0x802209CC (tail call memset)
s32   fn_80221288(const char* a, const char* b, u32 n);         // 0x80221288 (tail call string compare)
extern const char* lbl_80389188[4];                             // 0x80389188
extern const char* lbl_805FA0E4;                                // 0x805FA0E4
extern u32 lbl_803497F0[];                                      // 0x803497F0 (CRC32 table)
u64   __shl2i(s32, s32, s32);                                   // 0x8032F9A0
u64   __shr2u(s32, s32, s32);                                   // 0x8032F9C4

// 0x80220188
// Binds the menu entries named by the strings at +0x8 (char 2 = row, char 3 = 'a'+column) to the
// 3x4 slot table at +0x20; marks handled entries in `handled`.
void fn_80220188(u8* arg0, u8* handled, u32 arg2) {
    u8 flags[3];
    s32 i;
    s32 off = 0;
    fn_802209CC(arg0 + 0x20, 0, 0x30);
    *(u8**)(arg0 + 0x50) = 0;
    fn_802209CC(flags, 0, 3);
    for (i = 0; i < (s32)fn_8021F448(*(void**)arg0); i++, off += 0x20) {
        if (*(s32*)(*(u8**)(arg0 + 0x8) + i * 4) != 0) {
            u32 k = 4;
            u32 j;
            for (j = 0; j < 4; j++) {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_80389188[j], StrLength(lbl_80389188[j])) == 0) {
                    k = j;
                    break;
                }
            }
            if ((s32)k < 4) {
                const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                s32 col = (s8)s[3] - 0x61;
                if ((u32)((s8)s[2] - 0x30) == arg2) {
                    flags[col] = 1;
                    *(u8**)(arg0 + k * 0xC + col * 4 + 0x20) = *(u8**)(arg0 + 0x4) + off;
                } else {
                    fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)fn_8021FB28);
                }
                handled[i] = 1;
            } else {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_805FA0E4, StrLength(lbl_805FA0E4)) == 0) {
                    const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                    if ((s8)s[2] - 0x30 == 0) {
                        *(u8**)(arg0 + 0x50) = *(u8**)(arg0 + 0x4) + off;
                    } else {
                        fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)fn_8021FB28);
                    }
                    handled[i] = 1;
                }
            }
        }
    }
    fn_8021FF9C(*(void**)(arg0 + 0x50), arg0 + 0x406C);
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u8* v = arg0 + 0x5C;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC, v += 0x1004) {
            fn_8021FF9C(*(void**)(slot + 0x20), v);
        }
    }
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == 0) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else        fn_8021FF94(*(void**)(slot + 0x20), (void*)fn_8021FB28);
        }
    }
}

// 0x80220404
// Same slot binding as fn_80220188 without the handled flags, then reset the panel via fn_8021F8D8.
void fn_80220404(u8* arg0, u32 arg1) {
    s32 i;
    s32 off = 0;
    for (i = 0; i < (s32)fn_8021F448(*(void**)arg0); i++, off += 0x20) {
        if (*(s32*)(*(u8**)(arg0 + 0x8) + i * 4) != 0) {
            u32 k = 4;
            u32 j;
            for (j = 0; j < 4; j++) {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_80389188[j], StrLength(lbl_80389188[j])) == 0) {
                    k = j;
                    break;
                }
            }
            if ((s32)k < 4) {
                const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                s32 col = (s8)s[3] - 0x61;
                if ((u32)((s8)s[2] - 0x30) == arg1) {
                    *(u8**)(arg0 + k * 0xC + col * 4 + 0x20) = *(u8**)(arg0 + 0x4) + off;
                } else {
                    fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)fn_8021FB28);
                }
            }
        }
    }
    fn_8021FF9C(*(void**)(arg0 + 0x50), arg0 + 0x406C);
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u8* v = arg0 + 0x5C;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC, v += 0x1004) {
            fn_8021FF9C(*(void**)(slot + 0x20), v);
        }
    }
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == 0) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else        fn_8021FF94(*(void**)(slot + 0x20), (void*)fn_8021FB28);
        }
    }
    fn_8021F8D8(arg0);
    *(s32*)(arg0 + 0x5070) = 0;
}

// 0x802205F0
// Highlights row `arg1` (selected callback) and gives the other rows the empty callback.
void fn_802205F0(u8* arg0, u32 arg1) {
    u32 i;
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == arg1) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else           fn_8021FF94(*(void**)(slot + 0x20), (void*)fn_8021FB28);
        }
    }
}

// 0x80220890
// CRC32 (reflected, table at lbl_803497F0) over `len` bytes; 0 if buf is null.
u32 fn_80220890(const u8* buf, s32 len) {
    u32 crc = 0xFFFFFFFFu;
    if (buf == 0) return 0;
    if (len > 0) {
        s32 i;
        for (i = 0; i < len; i++) {
            crc = (crc >> 8) ^ lbl_803497F0[(crc ^ buf[i]) & 0xFF];
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

// 0x80220A8C
// Seeds a 624-word Mersenne-twister-style state at p (seed stored at +0x9C4 if nonzero, index 0x270 at +0x9C0).
void fn_80220A8C(u8* p, s32 seed) {
    u32 s;
    s32 i;
    if (seed != 0) *(s32*)(p + 0x9C4) = seed;
    s = *(u32*)(p + 0x9C4);
    for (i = 0; i < 0x270; i++) {
        u32 w = s & 0xFFFF0000u;
        s = s * 0x10DCDu + 1;
        w |= s >> 16;
        *(u32*)(p + i * 4) = w;
        s = s * 0x10DCDu + 1;
    }
    *(s32*)(p + 0x9C0) = 0x270;
    *(u32*)(p + 0x9C4) = s + 1;
}

}  // extern "C"
