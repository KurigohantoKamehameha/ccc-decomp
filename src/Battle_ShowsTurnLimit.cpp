#include "game/battle.h"
#include "game/battle_funcs.h"

int Battle_ShowsTurnLimit(void)
{
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    if (r0->turnLimit <= 0) {
        return 0;
    }
    int r1 = Battle_IsAutoBattle();
    if (r1 != 0) {
        return 0;
    }
    return 1;
}
