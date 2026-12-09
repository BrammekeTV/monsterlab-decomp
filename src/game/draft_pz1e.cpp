// Assorted mid-sized functions: UI hash tree, move task init, list helpers, effect pool, UI text, ...
#include "types.h"

extern "C" {

u32 fn_80184278(u8* p);                                     // 0x80184278 (returns a size, see report)

u32   strlen(const char* s);

// 0x80173568
// Serialized size of the record: name length + 0x78 + 4 per entry, plus the first word of each
// entry's block at +0x74+i*8 (count at +0x6C), the word at *(+0x64) and the size of the block at +0x68.
s32 fn_80173568(u8* p) {
    s32 n = *(s32*)(p + 0x6c);
    s32 size = (s32)strlen(*(const char**)(p + 0x5c)) + ((n - 1) * 4 + 0x78) + 1;
    for (s32 i = 0; i < n; i++) {
        size += **(s32**)(p + 0x74 + i * 8);
    }
    s32* extra = *(s32**)(p + 0x64);
    if (extra != NULL) size += *extra;
    u8* blk = *(u8**)(p + 0x68);
    if (blk != NULL) size += (s32)fn_80184278(blk);
    return size;
}

}  // extern "C"
