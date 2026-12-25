#include "game/battle_action_funcs.h"

int BattleAction_IsSkill(int p0)
{
    return (((p0 < 20) ^ 1) & (p0 < 31));
}

int BattleAction_IsBreak(int p0)
{
    return (((p0 < 12) ^ 1) & (p0 < 15));
}

int BattleAction_IsGuard(int p0)
{
    return (((p0 < 15) ^ 1) & (p0 < 18));
}

int BattleAction_GetSkillSlot(int p0)
{
    int ret = -1;
    int r0 = BattleAction_IsSkill(p0);
    if (r0 != 0) {
        ret = (p0 - 20);
    }
    return ret;
}
