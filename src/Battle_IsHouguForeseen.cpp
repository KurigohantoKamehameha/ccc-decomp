#include "game/battle.h"
#include "game/battle_funcs.h"

extern "C" {
int Battle_IsHouguForeseen(void)
{
    Battle *b = Battle_Get();
    int r;
    if (!b || (b->flags & 0x40))
        return 0;
    r = 0;
    if (Battle_GetInfoRank(b, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1))
        r = 1;
    return r;
}
}
