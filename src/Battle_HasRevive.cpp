#include "game/battle.h"
#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Battle_HasRevive(Battle *battle)
{
    int var_a1;

    var_a1 = 0;
    if ((battle->revived[0] != 0) || (battle->revived[1] != 0)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

#ifdef __cplusplus
}
#endif
