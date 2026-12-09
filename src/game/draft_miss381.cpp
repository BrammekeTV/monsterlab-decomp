#include "types.h"
#include "revolution.h"

extern "C" {

}

extern "C" {

// 0x8016F6FC
// Returns 1 when *arg0 <= *arg1 (ordered compare).
s32 fn_8016F6FC(f32* arg0, f32* arg1) {
    return *arg0 <= *arg1;
}

}  // extern "C"
