extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

int BattleUnit_Mp(int index)
{
    Battle *battle = Battle_Get();
    if (!battle) {
        return 0;
    }
    BattleUnit *unit = Battle_UnitAt(battle->units, index);
    if (!unit) {
        return 0;
    }
    int character = (int)unit->actor;
    int extra = Battle_GetCmdMpCost(battle, index, battle->actionIdx);
    int base = Chara_GetMp((Actor *)character);
    BattleSide *sides = battle->side;
    return extra + (base - sides[index].mpUsed);
}
}
