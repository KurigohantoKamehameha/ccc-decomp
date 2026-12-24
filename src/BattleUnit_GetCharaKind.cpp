#include "game/battle_unit.h"

extern "C" int Chara_GetKind(int);

extern "C" int BattleUnit_GetCharaKind(BattleUnit *unit)
{
    if (!(((int)unit->actor) != 0)) {
        return -1;
    }
    int result = Chara_GetKind(((int)unit->actor));
    return result;
}
