#include "game/battle.h"
#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int Battle_StepCmdRollTimer(Battle *battle)
{
    int temp_a1;

    temp_a1 = battle->cmdRollFrame + 1;
    battle->cmdRollFrame = temp_a1;
    if (temp_a1 >= battle->cmdRollFrames) {
        battle->cmdRollFrame = 0;
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
