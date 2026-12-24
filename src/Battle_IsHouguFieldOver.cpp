#include "game/battle.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleEffect_GetFieldSlot();

s32 Battle_IsHouguFieldOver(Battle *battle)
{
    s32 temp_v0;
    s32 var_a0;

    temp_v0 = BattleEffect_GetFieldSlot();
    var_a0 = 0;
    if (((temp_v0 == 1) || (temp_v0 == 2)) && (battle->houguFieldTurns <= 0)) {
        var_a0 = 1;
    }
    return var_a0 & 0xFF;
}

#ifdef __cplusplus
}
#endif
