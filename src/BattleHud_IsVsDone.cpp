#include "game/funcs.h"
#include "game/protos.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleHud_IsVsDone(void *arg0) {
    s32 var_v0;

    var_v0 = 1;
    if (M2C_FIELD(arg0, s32 *, 0x90C) != -1) {
        var_v0 = Layout_IsMotionStop(((void *)((s8 *)arg0 + 0x360))) != 0;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
