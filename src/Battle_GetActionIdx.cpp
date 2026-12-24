#include "game/battle.h"

extern "C" int Battle_GetActionIdx(void)
{
    Battle* result = Battle_Get();
    if (result != 0) {
        return result->actionIdx;
    }
    return -1;
}
