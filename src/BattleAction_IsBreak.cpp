#include "game/battle_action_funcs.h"

int BattleAction_IsBreak(int p0)
{
    return (((p0 < 12) ^ 1) & (p0 < 15));
}
