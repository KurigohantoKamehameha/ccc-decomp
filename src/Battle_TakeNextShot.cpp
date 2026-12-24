#include "game/battle.h"
#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Battle_TakeNextShot(Battle *battle)
{
    int temp_v0;

    temp_v0 = battle->forcedShot;
    battle->forcedShot = -1;
    return temp_v0;
}

#ifdef __cplusplus
}
#endif
