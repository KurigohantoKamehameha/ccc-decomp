extern "C" {

#include "game/battle.h"

extern int Battle_GetCmdMpCost(Battle *, int, int);
extern int Chara_GetMp(int);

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
    int base = Chara_GetMp(character);
    BattleSide *sides = battle->side;
    return extra + (base - sides[index].mpUsed);
}

}
