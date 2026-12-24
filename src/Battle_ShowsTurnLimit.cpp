#include "game/battle.h"

extern "C" int Battle_IsAutoBattle(int);

extern "C" int Battle_ShowsTurnLimit(void)
{
    Battle *r0 = Battle_Get();
    if (r0 == 0) {
        return 0;
    }
    if (r0->turnLimit <= 0) {
        return 0;
    }
    int r1 = Battle_IsAutoBattle(r0->turnLimit);
    if (r1 != 0) {
        return 0;
    }
    return 1;
}
