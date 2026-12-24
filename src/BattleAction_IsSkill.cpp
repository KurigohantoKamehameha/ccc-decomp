#include "game/battle_action_funcs.h"

int BattleAction_IsSkill(int p0)
{
    return (((p0 < 20) ^ 1) & (p0 < 31));
}
