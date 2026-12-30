#include "game/battle_action_funcs.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_state_funcs.h"

int BattleAction_IsSkill(int action)
{
    return action >= 20 && action < 31;
}

int BattleAction_IsBreak(int action)
{
    return action >= 12 && action < 15;
}

int BattleAction_IsGuard(int action)
{
    return action >= 15 && action < 18;
}

int BattleAction_GetSkillSlot(int action)
{
    int slot = -1;
    if (BattleAction_IsSkill(action))
        slot = action - 20;
    return slot;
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

int BattleState_IsSameLoop(int from, int to)
{
    if (from != 8)
        return 0;
    if (to != 8)
        return 0;
    return 1;
}
