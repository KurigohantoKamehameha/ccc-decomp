#include "game/battle_cmd_funcs.h"

int BattleCmd_IsBreak(int p0)
{
    return ((unsigned int)(p0 ^ 2) < 1);
}
