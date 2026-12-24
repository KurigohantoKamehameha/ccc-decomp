#include "game/battle_unit_funcs.h"

float BattleUnit_GetHpPercent(const float &hp, const float &maxHp)
{
    if (hp < maxHp)
        return (hp / maxHp) * 100.0f;
    return 100.0f;
}
