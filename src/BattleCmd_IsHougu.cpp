#include "game/battle_cmd_funcs.h"

int BattleCmd_IsHougu(int p0)
{
    return (((p0 < 32) ^ 1) & (p0 < 34));
}
