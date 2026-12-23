#include "game/battle.h"

extern "C" BattleUnit *func_0884C6D0(void)
{
    Battle *battle = Battle_Get();
    if (battle) {
        BattleUnit **units = battle->units;
        return units[0];
    }
    return 0;
}
