#include "game/battle_cmd_funcs.h"

int BattleCmd_IsAttack(int p0)
{
    return ((unsigned int)(p0 ^ 1) < 1);
}
