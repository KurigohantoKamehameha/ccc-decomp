extern "C" {

#include "game/battle.h"

extern int func_088343BC(Battle *, int, int);
extern int func_088270A0(int);

int BattleUnit_Hp(int index)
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
    int extra = func_088343BC(battle, index, battle->actionIdx);
    int base = func_088270A0(character);
    BattleSide *sides = battle->side;
    return extra + (base - sides[index].f50);
}

}
