#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_TestFlags(int p0)
{
    Battle *result = Battle_Get();
    if (result == 0) {
        return 0;
    }
    return ((result->stateFlags & p0) != 0);
}
