extern "C" {
#include "game/battle.h"
int func_08855320(int);
int func_08855394(int index)
{
    Battle *battle = Battle_Get();
    int result = 0;
    if (battle) {
        int has = Battle_UnitAt(battle->units, index) != 0;
        if (has) {
            BattleUnit *unit = Battle_UnitAt(battle->units, index);
            result = func_08855320((int)unit->actor);
        }
    }
    return result;
}
}
