#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void FileBuf_Release(void *arg0) {
    s32 temp_a1;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_a1 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_a1 & 1) {
            M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_a1 & ~1);
            FileRef_Free(arg0);
        }
    }
}

#ifdef __cplusplus
}
#endif
