#include "game/battle.h"
#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int Battle_IsHouguFieldOver(Battle *battle)
{
    int temp_v0;
    int var_a0;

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
