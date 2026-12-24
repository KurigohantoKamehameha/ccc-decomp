#include "game/battle_action_funcs.h"

int BattleAction_GetSkillSlot(int p0)
{
    int ret = -1;
    int r0 = BattleAction_IsSkill(p0);
    if (r0 != 0) {
        ret = (p0 - 20);
    }
    return ret;
}
