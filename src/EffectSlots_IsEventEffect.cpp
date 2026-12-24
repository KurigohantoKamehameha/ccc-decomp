#include "game/funcs.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Event_HasEffectFile(s32, s32);

s32 EffectSlots_IsEventEffect(void *arg0)
{
    s32 temp_v0;
    s32 var_s0;
    s32 var_v0;

    temp_v0 = Event_Get();
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_s0 = 0;
        if (Event_HasEffectFile(temp_v0, *M2C_FIELD(arg0, s32 **, 8)) != 0) {
            var_s0 = 1;
        }
        var_v0 = var_s0;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
