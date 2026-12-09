// Small UI, texture and list helpers (0x801A*, 0x801B*, 0x801C*, 0x801D*).
#include "types.h"

extern "C" {

s32    fn_8019555C(u8* list);                                  // 0x8019555C

void   fn_801EBDF0(u8* list, u8* node);                        // 0x801EBDF0
s32 FileBuffer_Load(u8* arg0, const char* name);                    // 0x801EE46C
void ReadCursor_Free(u8* arg0);                      // 0x801EE4B8
s32    fn_801EE504(u8* handle);                                // 0x801EE504
s32    fn_801EE4FC(u8* handle);                                // 0x801EE4FC
s32    CheckWiiFileVersion(u8* state, u8* data, s32 size);             // 0x8016B5E0
s32    ChunkReader_CurrentId(u8* state);                                 // 0x8016B6DC
void   ChunkReader_Next(u8* state);                                 // 0x8016B704
u8*    ChunkReader_ReadTexture(u8* state, s32 a, const char* name);        // 0x8016B724

char*  strcpy(char* d, char* s);
char*  strcat(char* d, const char* s);
}

extern "C" {

// 0x801C9178
// Removes a node from a list. obj holds a count at +0, a table of list pointers at +0xC and
// a parallel slot table at +8. If list is found in the table, its slot is cleared and every
// node of list is removed via fn_801EBDF0 (walking the next pointer at node+4).
void fn_801C9178(u8* obj, u8* list) {
    s32 count = *(s32*)(obj + 0x0);
    s32 found = -1;
    s32 i;
    for (i = 0; i < count; i++) {
        if (((u8**)*(u8**)(obj + 0xC))[i] == list) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        ((s32*)*(u8**)(obj + 0x8))[found] = 0;
        u8* cur = NULL;
        if (*(u8**)list != NULL) {
            cur = *(u8**)list + 8;
        }
        while (*(u8**)list != NULL) {
            u8* nextNode = *(u8**)(cur - 4);
            u8* nextCur = NULL;
            if (nextNode != NULL) {
                nextCur = nextNode + 8;
            }
            fn_801EBDF0(list, cur);
            cur = nextCur;
        }
    }
}

// 0x801D8D80
// Loads a .texture.wii file named after name (opened through FileBuffer_Load), then polls the
// texture loader until it reports done (state 3, returns the texture via ChunkReader_ReadTexture) or
// fails (returns NULL). fallbackName is passed to the loader as the texture name.
u8* fn_801D8D80(char* name, char* fallbackName) {
    char path[0x400];
    u8 handle[0x10];
    u8 state[0x10];
    s32 size;
    u8* tex;

    strcpy(path, name);
    strcat(path, ".texture.wii");
    if (FileBuffer_Load(handle, path) == 0) {
        return NULL;
    }
    size = fn_801EE504(handle);
    if (CheckWiiFileVersion(state, (u8*)fn_801EE4FC(handle), size) == 0) {
        return NULL;
    }
    for (;;) {
        if (ChunkReader_CurrentId(state) == 3) {
            tex = ChunkReader_ReadTexture(state, 0, fallbackName);
            ReadCursor_Free(handle);
            return tex;
        }
        if (ChunkReader_CurrentId(state) != 0) {
            ReadCursor_Free(handle);
            return NULL;
        }
        ChunkReader_Next(state);
    }
}

}  // extern "C"
