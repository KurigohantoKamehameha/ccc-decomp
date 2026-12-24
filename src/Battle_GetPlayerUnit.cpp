#include "game/battle.h"
#include "game/battle_funcs.h"

BattleUnit *Battle_GetPlayerUnit(int arg0)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit **units = battle->units;
        return units[0];
    }
    return 0;
}
