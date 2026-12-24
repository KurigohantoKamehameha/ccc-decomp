#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_GetActionIdx(void)
{
    Battle *result = Battle_Get();
    if (result != 0) {
        return result->actionIdx;
    }
    return -1;
}
