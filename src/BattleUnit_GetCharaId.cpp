#include "game/battle_unit.h"

extern "C" int BattleUnit_GetCharaId(BattleUnit *unit)
{
    return unit->charaId;
}
