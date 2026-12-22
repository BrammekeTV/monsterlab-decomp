// Tail-call wrappers with a little setup, and small object helpers, fifteenth round of leaves: functions that
// adjust a field or step to an inner object and then call a shared routine, list cursors, a bump allocator and
// two accessors with a fallback constant. The 32-bit arguments of the pitch calls are name hashes, left as
// numbers until they are named.
#include "types.h"

extern "C" void SegmentRing_PopFront(u8*, s32);

extern "C" void FollowCamera_TurnBehindPlayer(u8*);

extern "C" void fn_801B1778(u8*, s32);
extern "C" s32  fn_8019555C(u8*);

// 0x800C44A0
extern "C" void PathTrackRing_OnPieceDropped(u8* a3, u8* a4) {
    if (a4 == 0) return;
    u8* d = *(u8**)(a4 + 0x2A0);
    SegmentRing_PopFront(a3 + 0xD8, *(s32*)(d + 0x24) - 1);
}

// 0x800DE4DC
extern "C" void GameCamera_TurnBehindPlayer(u8* a3) { FollowCamera_TurnBehindPlayer(a3 + 0x68); }

// 0x801B7020
extern "C" void fn_801B7020(u8* a3) {
    if (*(s32*)(a3 + 0x8C) == 0) return;
    u8* inner = *(u8**)(a3 + 4);
    *(u32*)(inner + 0x20) = *(u32*)(inner + 0x20) | 0x4000u;
    fn_801B1778(*(u8**)(a3 + 0x8C), 1);
}

// 0x801A3A10
extern "C" s32 fn_801A3A10(u8* a3) {
    u8* p = *(u8**)(a3 + 0x15C);
    if (p == 0) return 0;
    return fn_8019555C(p);
}
