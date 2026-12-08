// Small tail-call wrappers that the draft pipeline skipped (jump-through / forwarding stubs).
#include <stdarg.h>
#include <stdio.h>
#include "types.h"
#include "revolution.h"

extern u8  gScriptCtx[];   // 0x803C4298 (level info block; +4 = camera controller)
extern u8* gSgMem;     // 0x805FB608 (global object pointer)
extern void* gSubtitleTable;   // 0x805FB704 (table of 0x10-byte records; +8 = array of string pointers)
extern u8  lbl_80412BC0[];   // 0x80412BC0 (static table)
extern s32 lbl_805FB628;     // 0x805FB628
extern s32 lbl_805FB62C;     // 0x805FB62C
extern s32 lbl_805FB630;     // 0x805FB630

extern "C" {
void fn_80187798(u8* table, const char* text, s32 len, s32 a, s32 b, s32 c); // 0x80187798

void AiCharacterJumpTo(u8* p, s32* a, s32 v);                                             // 0x80061A98

}

extern "C" {

// 0x800E7868
// Tail-calls slot 0x94 of the camera controller (level info block +4) with the controller as argument.
void WarpCamera(void) {
    u8* cam = *(u8**)(gScriptCtx + 0x4);
    (*(void (**)(u8*))(*(u8**)cam + 0x94))(cam);
}

// 0x801036E4
// Copies the first word of a1 to a local and passes it to AiCharacterJumpTo. The asm leaves the third
// argument (r5) as whatever the caller had in it; 0 here.
void JumpTo(u8* a0, s32* a1) {
    s32 copy = *a1;
    AiCharacterJumpTo(a0, &copy, 0);
}

// 0x8017385C
// Clears +0x60 of the record, then tail-calls the free function at +4 of the heap object (gSgMem).
void fn_8017385C(void* p) {
    *(s32*)((u8*)p + 0x60) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x801C6618
// String lookup: entry b of the string array of record a in the table at gSubtitleTable.
const char* Subtitles_GetLine(s32 a, s32 b) {
    u8* rec = (u8*)gSubtitleTable + a * 0x10;
    return ((const char**)*(void**)(rec + 0x8))[b];
}

// 0x80188F00
// printf-style debug text: formats into a 0x100-byte buffer with vsprintf and hands the text and
// its length plus three state words to fn_80187798.
void ScreenText_Printf(const char* fmt, ...) {
    char buf[0x100];
    va_list va;
    va_start(va, fmt);
    s32 n = vsprintf(buf, fmt, va);
    va_end(va);
    fn_80187798(lbl_80412BC0, buf, n, lbl_805FB628, lbl_805FB62C, lbl_805FB630);
}

}
