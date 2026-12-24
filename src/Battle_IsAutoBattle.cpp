#include "game/battle.h"

extern "C" int Battle_IsAutoBattle(void)
{
    Battle *result = Battle_Get();
    if (result == 0) {
        return 0;
    }
    if ((result->flags & 0x40) == 0) {
        return 0;
    }
    return 1;
}
