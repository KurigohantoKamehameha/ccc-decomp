#include "game/battle.h"

#ifdef __cplusplus
extern "C" {
#endif
int BattleEffect_GetFieldSlot();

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
