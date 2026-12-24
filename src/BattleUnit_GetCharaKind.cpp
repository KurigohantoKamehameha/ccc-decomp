#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"

int BattleUnit_GetCharaKind(BattleUnit *unit)
{
    if (!(((int)unit->actor) != 0)) {
        return -1;
    }
    int result = Chara_GetKind(unit->actor);
    return result;
}
