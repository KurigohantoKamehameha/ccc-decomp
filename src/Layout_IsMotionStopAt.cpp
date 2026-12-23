#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Layout_IsMotionStopAt(void *arg0, s32 arg1) {
    if (arg1 == M2C_FIELD(arg0, s32 *, 8)) {
        return Layout_IsMotionStop(arg0);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
