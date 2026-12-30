#include "game/battle_action_funcs.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_state_funcs.h"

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

int BattleMotion_IsLoop(int id)
{
    int r;
    switch (id) {
    case 3:
    case 4:
    case 0x3E9:
    case 0x3EA:
    case 0x3F0:
    case 0x4BB:
    case 0x5E7:
    case 0x6A4:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

int BattleState_IsSameLoop(int p0, int p1)
{
    if (p0 != 8) {
        return 0;
    }
    if (p1 != 8) {
        return 0;
    }
    return 1;
}
