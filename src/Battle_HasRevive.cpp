#include "game/battle.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Battle_HasRevive(Battle *battle)
{
    s32 var_a1;

    var_a1 = 0;
    if ((battle->revived[0] != 0) || (battle->revived[1] != 0)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
