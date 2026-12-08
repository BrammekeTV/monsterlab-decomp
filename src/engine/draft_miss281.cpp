// Small engine functions in 0x801Fxxxx / 0x8020xxxx (string replace, fade task, audio callbacks).
#include "types.h"

extern "C" {
char* fn_80338BC0(char* s, const char* sub);                    // 0x80338BC0 (strstr)
u32   strlen(const char* s);

// 0x801F0448
// Replaces the first occurrence of `pattern` in `text` with `repl` (in place). Returns 1 if replaced.
s32 String_ReplaceFirst(char* text, const char* pattern, const char* repl) {
    s32 ok;
    char* dst;
    char* tail;
    char* end;
    if (text == NULL || *text == 0 || pattern == NULL || *pattern == 0) {
        return 0;
    }
    ok = 0;
    dst = fn_80338BC0(text, pattern);
    if (dst != NULL) {
        tail = dst + strlen(pattern);
        end = text + strlen(text);
        while (*repl != 0) {
            *dst++ = *repl++;
        }
        while (tail < end && *tail != 0) {
            *dst++ = *tail++;
        }
        ok = 1;
        *dst = 0;
    }
    return ok;
}

}  // extern "C"
