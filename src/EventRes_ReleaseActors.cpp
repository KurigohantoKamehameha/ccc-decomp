#include "game/actor_funcs.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FieldEffect_DeleteByTarget(s32);

void EventRes_ReleaseActors(void *arg0) {
    s32 temp_a0;
    s32 var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = arg0;
    do {
        temp_a0 = M2C_FIELD(var_s0, s32 *, 0x2B90);
        if (temp_a0 >= 0) {
            FieldEffect_DeleteByTarget(Actor_FindById(temp_a0));
        }
        var_s1 += 1;
        var_s0 += 8;
    } while (var_s1 < 0xA);
}

#ifdef __cplusplus
}
#endif
