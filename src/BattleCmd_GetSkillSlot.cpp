#include "game/battle_cmd_funcs.h"

int BattleCmd_GetSkillSlot(int p0)
{
    int ret = -1;
    if (!((p0 < 21) != 0)) {
        if (!((p0 < 33) == 0)) {
            ret = (p0 - 21);
        }
    }
    return ret;
}
