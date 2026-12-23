#include "game/battle.h"

extern "C" BattleUnit *Battle_GetPlayerUnit(void)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit **units = battle->units;
        return units[0];
    }
    return 0;
}
