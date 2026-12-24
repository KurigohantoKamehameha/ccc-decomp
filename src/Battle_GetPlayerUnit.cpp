#include "game/battle.h"

extern "C" BattleUnit *Battle_GetPlayerUnit(int arg0)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit **units = battle->units;
        return units[0];
    }
    return 0;
}
