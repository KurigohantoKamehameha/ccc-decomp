#include "game/battle_cmd_funcs.h"

int BattleCmd_IsSkill(int p0)
{
    return (((p0 < 21) ^ 1) & (p0 < 34));
}
