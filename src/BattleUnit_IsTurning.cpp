#include "game/battle_unit.h"

typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleUnit_IsTurning(BattleUnit *unit)
{
    s32 temp_a1;
    s32 var_v0;

    temp_a1 = unit->turnMode;
    var_v0 = 0;
    if (((temp_a1 == 2) || (temp_a1 == 3)) && (unit->moveLength > 0)) {
        var_v0 = 1;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
