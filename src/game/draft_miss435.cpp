// Tail-call stubs in the audio/stream code (0x80201A94-0x8020A68C), skipped by the draft pipeline.
#include "types.h"
#include "revolution.h"

extern "C" {

void fn_80235110(void* a, s32 b);                           // 0x80235110 (library)

// 0x802062F0
// Forwards the current 0x30-byte record's pointer (+0x11C) and the word at +0x17C to fn_80235110.
void fn_802062F0(u8* p) {
    s32 idx = *(s32*)(p + 0x114);
    fn_80235110(*(void**)(p + idx * 0x30 + 0x11C), *(s32*)(p + 0x17C));
}

}
