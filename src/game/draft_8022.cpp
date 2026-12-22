// Menu slot binding, CRC32, MT seeding and notice queue helpers in 0x8022xxxx.
#include "types.h"
#include "game/part.h"

extern "C" {

s32   MidiEvent_RejectAll(void);                                        // 0x8021FB28: returns 0
void  fn_8021FF94(void* p, void* v);                            // 0x8021FF94: stores v at +0x14

u64   __shl2i(s32, s32, s32);                                   // 0x8032F9A0
u64   __shr2u(s32, s32, s32);                                   // 0x8032F9C4

// 0x802205F0
// Highlights row `arg1` (selected callback) and gives the other rows the empty callback.
void XSpiritDrumSongReader_SelectRow(u8* arg0, u32 arg1) {
    u32 i;
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == arg1) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else           fn_8021FF94(*(void**)(slot + 0x20), (void*)MidiEvent_RejectAll);
        }
    }
}

}  // extern "C"
