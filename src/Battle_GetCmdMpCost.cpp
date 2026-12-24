extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/skill_funcs.h"

int Chara_GetSkill(int, int, int, int);

int Battle_GetCmdMpCost(Battle *battle, int side, int slot)
{
    if (slot < 0 || slot >= 6)
        return 0;
    int command = battle->side[side].cmd[slot];
    int result = 0;
    if (BattleCmd_IsSkill(command) && !battle->side[side].freeCmds[slot]) {
        int action = BattleCmd_GetSkillSlot(command);
        if (action != -1) {
            BattleUnit *unit = Battle_UnitAt(battle->units, side);
            int actor = (int)unit->actor;
            int value = Chara_GetSkill(actor, action, 1, 0);
            result = Skill_GetMpCost(value, (Actor *)actor, 0);
        }
    }
    return result;
}
}
